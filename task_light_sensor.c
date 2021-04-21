/*
 * task_light_sensor.c
 *
 *  Created on: Apr 20, 2021
 *      Author: masonberres
 */

#include "main.h"
#include "task_light_sensor.h"

#define QUEUE_LENGTH 2

TaskHandle_t Task_Light_Sensor_Handle;
QueueHandle_t Queue_Light_Sensor;

float ema(float newVal, float oldAvg) {
    return 0.2 * newVal + 0.8 * oldAvg; // average over last 9 samples
}

void Task_Light_Sensor_Init(void) {
    // Initialize light sensor data queue
    // Queue_Space_Ship = xQueueCreate(QUEUE_LENGTH, sizeof(Msg_Light_Sensor));

    // Initialize light sensor and i2c
    i2c_init();
    opt3001_init();
}

 /******************************************************************************
 * Used to read light sensor every x ms and publishes to queue
 ******************************************************************************/
 void Task_Light_Sensor(void *pvParameters) {

    Msg_Light_Sensor msg;
    float avg_lux = opt3001_read_lux(); // prime average with first reading

    while(1) {

        float current_lux = opt3001_read_lux();
        float new_avg = ema(current_lux, avg_lux);

        msg.current_lux = current_lux;
        msg.smoothed_lux = new_avg;

        xQueueSendToBack(Queue_Light_Sensor, &msg, portMAX_DELAY);

        vTaskDelay(pdMS_TO_TICKS(1000)); // every 1 second

    }
 }
