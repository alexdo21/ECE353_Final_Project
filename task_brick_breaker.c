/*
 * task_brick_breaker.c
 *
 *  Created on: Apr 26, 2021
 *      Author: Alex Do
 */

#include <task_brick_breaker.h>

#define LCD_BOUNDARY_LEFT  0
#define LCD_BOUNDARY_RIGHT  90
#define PADDLE_QUEUE_LEN  2

TaskHandle_t Task_Brick_Breaker_Handle;
QueueHandle_t Queue_Paddle;

void Task_Brick_Breaker_Init(void)
{
    Queue_Paddle = xQueueCreate(PADDLE_QUEUE_LEN,sizeof(PADDLE_MSG_t));

    // initialize the LCD
    Crystalfontz128x128_Init();
}

void draw_paddle(uint8_t x, uint8_t y, uint8_t length, paddle_t *paddle, ColorPalette *paddleColors) {
    int i;
    lcd_draw_tile_abs(y, x, TILE_WIDTH, TILE_HEIGHT, paddle->img_end, false, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
    for(i = 1; i <= length; i++) {
        lcd_draw_tile_abs(y, x+(i*TILE_WIDTH), TILE_WIDTH, TILE_HEIGHT, paddle->img_body, false, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
    }
    lcd_draw_tile_abs(y, x+((i)*TILE_WIDTH), TILE_WIDTH, TILE_HEIGHT, paddle->img_end, true, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
}

void draw_ball(uint8_t x, uint8_t y, ball_t *ball, ColorPalette *ballColors) {
    lcd_draw_tile_abs(y, x, TILE_WIDTH, TILE_HEIGHT, ball->img, false, ballColors->bg_color, ballColors->accent_color, ballColors->primary_color, ballColors->highlight_color, ballColors->reflection_color);
}

void draw_tile_direct_index(uint8_t i, level_t *level) {
    uint8_t brick_id = level->level_data[i];
    tile_t brick = bricks[brick_id];
    ColorPalette *brick_colors = level->custom_colors[brick_id] == NULL ? level->default_colors : level->custom_colors[brick_id];

    uint16_t bg_color = level->default_colors->bg_color;
    uint16_t accent_color = brick_colors->accent_color;
    uint16_t primary_color = brick_colors->primary_color;
    uint16_t highlight_color = brick_colors->highlight_color;
    uint16_t reflection_color = brick_colors->reflection_color;

    if(brick_id) {
        lcd_draw_tile((uint8_t) (i / 13), i % 13, TILE_WIDTH, TILE_HEIGHT, brick.damaged ? brick.img_damaged : brick.img, false, bg_color, accent_color, primary_color, highlight_color, reflection_color);
    } else {
        lcd_draw_bg_tile((uint8_t) (i / 13), i % 13, TILE_WIDTH, TILE_HEIGHT, bg_color);
    }
}

void draw_tile(uint8_t tile_y, uint8_t tile_x, level_t *level, live_level_t *live_level) {
    int i = tile_y * 13 + tile_x;
    uint8_t brick_id = level->level_data[i];
    tile_t brick = bricks[brick_id];
    live_tile_t live_brick = live_level->tile_state[i];
    ColorPalette *brick_colors = level->custom_colors[brick_id] == NULL ? level->default_colors : level->custom_colors[brick_id];

    uint16_t bg_color = level->default_colors->bg_color;
    uint16_t accent_color = brick_colors->accent_color;
    uint16_t primary_color = brick_colors->primary_color;
    uint16_t highlight_color = brick_colors->highlight_color;
    uint16_t reflection_color = brick_colors->reflection_color;

    if(brick_id) {
        lcd_draw_tile((uint8_t) (i / 13), i % 13, TILE_WIDTH, TILE_HEIGHT, live_brick.damaged ? brick.img_damaged : brick.img, false, bg_color, accent_color, primary_color, highlight_color, reflection_color);
    } else {
        lcd_draw_bg_tile((uint8_t) (i / 13), i % 13, TILE_WIDTH, TILE_HEIGHT, bg_color);
    }
}

void draw_level(level_t *level) {
    int i;
    for(i = 0; i < 169; i++) {
        draw_tile_direct_index(i, level);
    }
}


void Task_Brick_Breaker(void *pvParameters)
{
    // level
    level_t level = levels[0];
    live_level_t live_level;
    level_live_copy(&level, &live_level);
    draw_level(&level);

    // paddle
    paddle_t paddle = paddles[0];
    draw_paddle(paddle.x, paddle.y, paddle.length, &paddle, &red_palette);

    // ball
    ball_t ball = balls[0];
    draw_ball(ball.x, ball.y, &ball, &metal_palette);

    // sound
    Msg_Sound sound_msg = {.sound = &coin_sound[0], .sound_length = 2};
    //xQueueSendToBack(Queue_Sound, &sound_msg, 0);

    // wait for button to start game
    BUTTON_MSG_t btn_msg;
    xQueueReceive(Queue_Button, &btn_msg, portMAX_DELAY); // start game
    update_ball_velocity(&ball, NULL);

    PADDLE_MSG_t paddle_msg;
    while(1) {
        xQueueReceive(Queue_Paddle, &paddle_msg, portMAX_DELAY);

        if (paddle_msg.cmd == PADDLE_CMD_LEFT) {
            if (paddle.x - 1 >= LCD_BOUNDARY_LEFT) {
                paddle.x -= 1;
                paddle.velocity = clamp(paddle.velocity - 1, -5, 5); // increase paddle velocity in negative direction until max speed reached
            }
        }
        else if (paddle_msg.cmd == PADDLE_CMD_RIGHT) {
            if (paddle.x + 1 <= LCD_BOUNDARY_RIGHT) {
                paddle.x += 1;
                paddle.velocity = clamp(paddle.velocity + 1, -5, 5); // increase paddle velocity in positive direction until max speed reached
            }
        }


        collision_t collision;

        // Determine if there was a collision with a brick or wall
        calcCollision(10, 30, -5, -5, &level, &collision);

        if(collision.is_collision) {
            // if collision was with a brick (not wall)
            if(collision.is_brick) {
                int index = collision.tile_y * 13 + collision.tile_x;
                live_level.tile_state[index].damaged = true;
                live_level.tile_state[index].durability -= 1;

                if(live_level.tile_state[index].durability == 0) {
                    // brick was broken
                    level.level_data[index] = 0;
                }
                // redraw the tile (either damaged or gone)
                draw_tile(collision.tile_y, collision.tile_x, &level, &live_level);

                // Certain blocks can break without affecting the ball trajectory (coins, etc...)
                if(live_level.tile_state[index].base_tile->collision_enabled) {
                    // update ball velocity
                    update_ball_velocity(&ball, &collision);
                    // update ball position
                }

            //wall collision
            } else {
                if(collision.is_bottom) {
                    // you lose
                } else {
                    // update ball velocity
                    update_ball_velocity(&ball, &collision);
                    // update ball position
                }
            }
        }

        if(live_level.bricks_remaining == 0) {
            // winner
        }

        // Update paddle position on screen
        draw_paddle(paddle.x, paddle.y, paddle.length, &paddles[0], &red_palette);

        // Delay speed
        //vTaskDelay(pdMS_TO_TICKS(5));
    }

}
