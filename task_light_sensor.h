/*
 * task_light_sensor.h
 *
 *  Created on: Apr 20, 2021
 *      Author: masonberres
 */

#ifndef TASK_LIGHT_SENSOR_H_
#define TASK_LIGHT_SENSOR_H_

#include "main.h"
#include "opt3001.h"
#include "i2c.h"

extern TaskHandle_t Task_Light_Sensor_Handle;
extern QueueHandle_t Queue_Light_Sensor;

/*
 * Represents a light sensor reading
 */
typedef struct {
    float current_lux;  // current light sensor reading in lux units
    float smoothed_lux; // light sensor reading in lux smoothed by ema function (denoise)
} Msg_Light_Sensor;

void Task_Light_Sensor_Init(void);
void Task_Light_Sensor(void *pvParameters);

#endif /* TASK_LIGHT_SENSOR_H_ */
