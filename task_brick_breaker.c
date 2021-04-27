/*
 * task_brick_breaker.c
 *
 *  Created on: Apr 26, 2021
 *      Author: Alex Do
 */

#include <main.h>

#define PADDLE_QUEUE_LEN  2

TaskHandle_t Task_Brick_Breaker_Handle;
QueueHandle_t Queue_Paddle;

void Task_Brick_Breaker_Init(void)
{
    Queue_Paddle = xQueueCreate(PADDLE_QUEUE_LEN,sizeof(PADDLE_MSG_t));

    // initialize the LCD
    Crystalfontz128x128_Init();
}


void Task_Brick_Breaker(void *pvParameters)
{
    uint8_t x = 64;
    uint8_t y = 120;

    const uint8_t LCD_BOUNDARY_LEFT = 24;
    const uint8_t LCD_BOUNDARY_RIGHT = 108;

    // Draw the initial starting image of the spaceship.
    lcd_draw_image(
            x,
            y,
            paddleWidthPixels,
            paddleHeightPixels,
            paddleBitmaps,
            LCD_COLOR_BLUE,
            LCD_COLOR_BLACK
    );

    PADDLE_MSG_t msg;

    while(1) {
        xQueueReceive(Queue_Paddle, &msg, portMAX_DELAY);

        if (msg.cmd == PADDLE_CMD_LEFT) {
            if (x - 1 >= LCD_BOUNDARY_LEFT) {
                x -= 1;
            }
        }
        else if (msg.cmd == PADDLE_CMD_RIGHT) {
            if (x + 1 <= LCD_BOUNDARY_RIGHT) {
                x += 1;
            }
        }

        // draw new image
        lcd_draw_image(
                x,
                y,
                paddleWidthPixels,
                paddleHeightPixels,
                paddleBitmaps,
                LCD_COLOR_BLUE,
                LCD_COLOR_BLACK
        );

        // Delay speed
        vTaskDelay(pdMS_TO_TICKS(10));
    }

}
