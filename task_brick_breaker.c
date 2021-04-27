/*
 * task_brick_breaker.c
 *
 *  Created on: Apr 26, 2021
 *      Author: Alex Do
 */

#include <main.h>
#include "tiles.h"
#include "levels.h"
#include "color_palettes.h"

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
 * Returns the minimum of two integers
 */
int min(int val1, int val2) {
    return (val1 > val2 ) ? val2 : val1;
}

/*
 * Returns the maximum of two integers
 */
int max(int val1, int val2) {
    return (val1 > val2 ) ? val1 : val2;
}

int clamp(int val, int min_val, int max_val) {
    return max(min_val, min(val, max_val));
}

void draw_paddle(uint8_t x, uint8_t y, uint8_t length, paddle_t *paddle, ColorPalette *paddleColors) {
    int i;
    lcd_draw_tile_abs(y, x, TILE_WIDTH, TILE_HEIGHT, paddle->img_end, false, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
    for(i = 1; i <= length; i++) {
        lcd_draw_tile_abs(y, x+(i*TILE_WIDTH), TILE_WIDTH, TILE_HEIGHT, paddle->img_body, false, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
    }
    lcd_draw_tile_abs(y, x+((i)*TILE_WIDTH), TILE_WIDTH, TILE_HEIGHT, paddle->img_end, true, paddleColors->bg_color, paddleColors->accent_color, paddleColors->primary_color, paddleColors->highlight_color, paddleColors->reflection_color);
}

void draw_ball(uint8_t x, uint8_t y, image_t *ball, ColorPalette *ballColors) {
    lcd_draw_tile_abs(y, x, TILE_WIDTH, TILE_HEIGHT, ball, false, ballColors->bg_color, ballColors->accent_color, ballColors->primary_color, ballColors->highlight_color, ballColors->reflection_color);
}

void draw_level(level_t *level) {
    int i;
    for(i = 0; i < 169; i++) {
        uint8_t brick_id = level->level_data[i];
        tile_t brick = bricks[brick_id - 1];
        ColorPalette *brick_colors = level->custom_colors[brick_id - 1] == NULL ? level->default_colors : level->custom_colors[brick_id - 1];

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
}


void Task_Brick_Breaker(void *pvParameters)
{
    uint8_t x = 64;
    uint8_t y = 118;

    const uint8_t LCD_BOUNDARY_LEFT = 24;
    const uint8_t LCD_BOUNDARY_RIGHT = 108;

    level_t level = levels[0];
    image_t *ball = balls[0];

    draw_level(&level);

    int8_t paddle_velocity = 0;


    // Draw the initial starting image of the spaceship.
    /*lcd_draw_image(
            x,
            y,
            paddleWidthPixels,
            paddleHeightPixels,
            paddleBitmaps,
            LCD_COLOR_BLUE,
            LCD_COLOR_BLACK
    );*/
    draw_paddle(x, y, 2, &paddles[0], &red_palette);

    draw_ball(64, 110, ball, &metal_palette);



    PADDLE_MSG_t msg;

    while(1) {
        xQueueReceive(Queue_Paddle, &msg, portMAX_DELAY);

        if (msg.cmd == PADDLE_CMD_LEFT) {
            if (x - 1 >= LCD_BOUNDARY_LEFT) {
                x -= 1;
                paddle_velocity = clamp(paddle_velocity - 1, -5, 5); // increase paddle velocity in negative direction until max speed reached
            }
        }
        else if (msg.cmd == PADDLE_CMD_RIGHT) {
            if (x + 1 <= LCD_BOUNDARY_RIGHT) {
                x += 1;
                paddle_velocity = clamp(paddle_velocity + 1, -5, 5); // increase paddle velocity in positive direction until max speed reached
            }
        }

        // draw new image
        /*lcd_draw_image(
                x,
                y,
                paddleWidthPixels,
                paddleHeightPixels,
                paddleBitmaps,
                LCD_COLOR_RED,
                LCD_COLOR_BLACK
        );*/
        draw_paddle(x, y, 2, &paddles[0], &red_palette);

        // Delay speed
        vTaskDelay(pdMS_TO_TICKS(10));
    }

}
