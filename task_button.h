/*
 * task_button.h
 *
 *  Created on: Apr 29, 2021
 *      Author: Alex Do
 */

#ifndef TASK_BUTTON_H_
#define TASK_BUTTON_H_

#include <main.h>

extern TaskHandle_t Task_Button_Handle;
extern QueueHandle_t Queue_Button;

typedef enum {START} BUTTON_TYPE;

typedef struct {
    BUTTON_TYPE btn_type;
} BUTTON_MSG_t;

void Task_Button_Init(void);
bool debounce_s1(void);
bool debounce_s2(void);
void Task_Button(void *pvParameters);



#endif /* TASK_BUTTON_H_ */
