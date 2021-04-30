/*
 * task_brick_breaker.c
 *
 *  Created on: Apr 26, 2021
 *      Author: Alex Do
 */

#include <task_brick_breaker.h>

#define PADDLE_QUEUE_LEN  2

TaskHandle_t Task_Brick_Breaker_Handle;
QueueHandle_t Queue_Paddle;

void Task_Brick_Breaker_Init(void)
{
    Queue_Paddle = xQueueCreate(PADDLE_QUEUE_LEN,sizeof(PADDLE_MSG_t));

    // initialize the LCD
    Crystalfontz128x128_Init();
}

/*
 * Draws the paddle at x,y screen coordinates with the specified paddle images and colors
 * x,y = left,top screen coordinates to draw at
 * length = number of tiles wide the paddle is (tile == 10px)
 */
void draw_paddle(uint8_t x, uint8_t y, uint8_t length, paddle_t *paddle, ColorPalette *paddleColors) {
    int i;
    lcd_draw_tile_abs(y, x, TILE_WIDTH, TILE_HEIGHT, paddle->img_end, false, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
    for(i = 1; i <= length; i++) {
        lcd_draw_tile_abs(y, x+(i*TILE_WIDTH), TILE_WIDTH, TILE_HEIGHT, paddle->img_body, false, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
    }
    lcd_draw_tile_abs(y, x+((i)*TILE_WIDTH), TILE_WIDTH, TILE_HEIGHT, paddle->img_end, true, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
}

/*
 * Draws the ball at x,y screen coordinates with the specified ball image and colors
 * x,y = left,top screen coordinates to draw at
 */
void draw_ball(uint8_t x, uint8_t y, image_t *ball, level_t *level, ColorPalette *ballColors) {
    lcd_draw_tile_abs(y, x, TILE_WIDTH, TILE_HEIGHT, ball, false, level->default_colors->bg_color, ballColors->accent_color, ballColors->primary_color, ballColors->highlight_color, ballColors->reflection_color);
}

/*
 * Draws the brick at the specified direct index (converted to row major order rather than [row][col]) of a static level
 * Uses color information specified by the level
 */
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

/*
 * Draws the brick at the specified tile coordinates of a static or live level
 * Uses color information specified by the level
 * Supports live tile data!!!
 */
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

/*
 * Draws all bricks in a static level to the screen
 * Done once at the beginning of a game
 */
void draw_level(level_t *level) {
    int i;
    for(i = 0; i < 169; i++) {
        draw_tile_direct_index(i, level);
    }
}

void explode_bricks(int index, level_t *level, live_level_t *live_level, collision_t *collision) {
    int l,m;
    // Destroy all the bricks around the explosion
    int index_explosion = index - 14; // start at the position to the top/left of the TNT brick
    for(l = 0; l < 3; l++) {
        for(m = 0; m < 3; m++) {
            level->level_data[index_explosion] = 0;
            live_level->bricks_remaining -= 1;
            index_explosion += 1;
        }
        index_explosion += 10; // jump to left column in explosion radius in next row
    }
    // explode bricks
    //lcd_draw_tile(collision->tile_y, collision->tile_x, 10, 10, &small_explosion, false, level->default_colors->bg_color, explosion_palette.accent_color, explosion_palette.primary_color, explosion_palette.highlight_color, explosion_palette.reflection_color);
    lcd_draw_big_tile(collision->tile_y-1, collision->tile_x-1, 30, 30, &big_explosion, false, level->default_colors->bg_color, explosion_palette.accent_color, explosion_palette.primary_color, explosion_palette.highlight_color, explosion_palette.reflection_color);
    vTaskDelay(pdMS_TO_TICKS(200));
    lcd_draw_big_tile(collision->tile_y-1, collision->tile_x-1, 30, 30, &big_explosion, true, level->default_colors->bg_color, explosion_palette.accent_color, explosion_palette.primary_color, explosion_palette.highlight_color, explosion_palette.reflection_color);
    vTaskDelay(pdMS_TO_TICKS(200));
    lcd_draw_big_tile(collision->tile_y-1, collision->tile_x-1, 30, 30, &big_explosion, false, level->default_colors->bg_color, explosion_palette.accent_color, explosion_palette.primary_color, explosion_palette.highlight_color, explosion_palette.reflection_color);
    vTaskDelay(pdMS_TO_TICKS(800));
    lcd_draw_bg_tile(3, 5, 30, 30, level->default_colors->bg_color);
}


void Task_Brick_Breaker(void *pvParameters)
{
    while(1) {

        bool game_over = false;

        uint8_t x = 65 - 20;
        uint8_t y = 118;

        const uint8_t LCD_BOUNDARY_LEFT = 0;
        const uint8_t LCD_BOUNDARY_RIGHT = 90;

        Game_Msg_t game_msg;

        xQueueReceive(Queue_Game_Start, &game_msg, portMAX_DELAY);

        level_t level = levels[game_msg.level];
        ColorPalette *default_colors = level.default_colors;
        live_level_t live_level;
        level_live_copy(&level, &live_level);
        draw_level(&level);

        // paddle
        paddle_t paddle = paddles[0];
        draw_paddle(paddle.x, paddle.y, paddle.length, &paddle, &red_palette);

        // ball
        ball_t ball = balls[0];
        draw_ball(ball.ball_x, ball.ball_y, &ball, &level, &metal_palette);

        // sound
        Msg_Sound sound_msg = {.sound = &coin_sound[0], .sound_length = 2};
        //xQueueSendToBack(Queue_Sound, &sound_msg, 0);

        // wait for button to start game
        //BUTTON_MSG_t btn_msg;
        //xQueueReceive(Queue_Button, &btn_msg, portMAX_DELAY); // start game
        update_ball_velocity(&ball, NULL);

        PADDLE_MSG_t paddle_msg;

        while(!game_over) {

            collision_t collision;

            paddle_msg.cmd = PADDLE_CMD_CENTER;
            xQueueReceive(Queue_Paddle, &paddle_msg, 0);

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

            // Update paddle position on screen
            draw_paddle(paddle.x, paddle.y, paddle.length, &paddle, default_colors);

            update_ball_position(&ball);
            draw_ball(ball.ball_x, ball.ball_y, ball.img, &level, &metal_palette);

            calcCollision_paddle(&ball, &paddle, &collision);
            if(collision.is_collision) {
                update_ball_velocity(&ball, &collision);
            }

            // Determine if there was a collision with a brick or wall
            calcCollision(ball.ball_x, ball.ball_y, ball.ball_vel_x, ball.ball_vel_y, &level, &collision);

            if(collision.is_collision) {
                // if collision was with a brick (not wall)
                if(collision.is_brick) {
                    int index = collision.tile_y * 13 + collision.tile_x;
                    live_level.tile_state[index].damaged = true;
                    live_level.tile_state[index].durability -= 1;

                    sound_msg = tile_sounds[live_level.tile_state[index].base_tile->sfx_index];
                    xQueueSendToBack(Queue_Sound, &sound_msg, 0); // ignore sound if queue is full

                    if(live_level.tile_state[index].durability == 0) {
                        // brick was broken
                        level.level_data[index] = 0;
                        live_level.bricks_remaining -= 1;

                        // check brick powerups
                        Powerup powerup = live_level.tile_state[index].base_tile->powerup;

                        //if(powerup != TNT) {

                        //}

                        switch(powerup) {
                            case COIN:
                                break;
                            case TNT:
                                explode_bricks(index, &level, &live_level, &collision);
                                break;
                        }
                    }
                    // redraw the tile (either damaged or gone)
                    draw_tile(collision.tile_y, collision.tile_x, &level, &live_level);

                    // Certain blocks can break without affecting the ball trajectory (coins, etc...)
                    if(live_level.tile_state[index].base_tile->collision_enabled) {
                        // update ball velocity
                        update_ball_velocity(&ball, &collision);
                    }
                } else {
                    //wall collision

                    if(collision.is_bottom) {
                        // you lose
                        //update_ball_velocity(&ball, &collision);
                        game_msg.result = LOSE;
                        game_over = true;
                        xQueueSendToBack(Queue_Game_Result, &game_msg, portMAX_DELAY);
                        //vTaskSuspend(Task_Brick_Breaker_Handle);
                    } else {
                        // update ball velocity
                        update_ball_velocity(&ball, &collision);
                    }
                }
            }

            if(live_level.bricks_remaining == 0) {
                // winner
                game_msg.result = WIN;
                game_over = true;
                xQueueSendToBack(Queue_Game_Result, &game_msg, portMAX_DELAY);
            }

            // Delay speed
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}
