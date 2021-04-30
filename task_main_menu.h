/*
 * task_main_menu.h
 *
 *  Created on: Apr 28, 2021
 *      Author: masonberres
 */

#ifndef TASK_MAIN_MENU_H_
#define TASK_MAIN_MENU_H_

#include <main.h>
#include <stdio.h>
#include <string.h>
#include <tiles.h>
#include <levels.h>

typedef enum {
    WIN,
    LOSE
} game_result_t;

typedef struct {
    uint8_t level;
    game_result_t result;
} Game_Msg_t;

extern TaskHandle_t Task_Main_Menu_Handle;
extern QueueHandle_t Queue_Game_Start;
extern QueueHandle_t Queue_Game_Result;

void Task_Main_Menu_Init(void);
void Task_Main_Menu(void *pvParameters);

#endif /* TASK_MAIN_MENU_H_ */
