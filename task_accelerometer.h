/*
 * task_accelerometer.h
 *
 *  Created on: Apr 21, 2021
 *      Author: Alex Do
 */

#ifndef TASK_ACCELEROMETER_H_
#define TASK_ACCELEROMETER_H_

#include "main.h"

#define VOLT_1P55  1924      // 0.99 /(3.3/4096)
#define VOLT_1P75  2172      // 2.31 /(3.3/4096)

extern TaskHandle_t Task_Accelerometer_Handle;
extern TaskHandle_t Task_Accelerometer_Timer_Handle;

void Task_Accelerometer_Init(void);
void Task_Accelerometer_Timer(void *pvParameters);
void Task_Accelerometer_Bottom_Half(void *pvParameters);
void ADC14_IRQHandler(void);

#endif /* TASK_ACCELEROMETER_H_ */
