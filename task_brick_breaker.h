/*
 * task_brick_breaker.h
 *
 *  Created on: Apr 26, 2021
 *      Author: Alex Do
 */

#ifndef TASK_BRICK_BREAKER_H_
#define TASK_BRICK_BREAKER_H_

#include <main.h>
#include <game.h>
#include "tiles.h"
#include "levels.h"
#include "color_palettes.h"

typedef enum {
    PADDLE_CMD_LEFT,
    PADDLE_CMD_RIGHT,
    PADDLE_CMD_CENTER
} PADDLE_CMD_t;

typedef struct {
    PADDLE_CMD_t cmd;
    uint8_t     value;
} PADDLE_MSG_t;

extern TaskHandle_t Task_Brick_Breaker_Handle;
extern QueueHandle_t Queue_Paddle;

void Task_Brick_Breaker_Init(void);
void Task_Brick_Breaker(void *pvParameters);

#endif /* TASK_BRICK_BREAKER_H_ */
