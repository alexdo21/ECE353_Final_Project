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

/*
 * Exponential moving average function
 * Type of moving average that assigns higher weight to newer values
 */
float ema(float newVal, float oldAvg) {
    return 0.2 * newVal + 0.8 * oldAvg; // average over last 9 samples
}

/*
 * Initialize light sensor hardware and data queue
 */
void Task_Light_Sensor_Init(void) {
    // Initialize light sensor data queue
    Queue_Light_Sensor = xQueueCreate(QUEUE_LENGTH, sizeof(Msg_Light_Sensor));

    // Initialize light sensor and i2c
    i2c_init();
    opt3001_init();
}

 /******************************************************************************
 * Reads light sensor every 100 ms and publishes to data queue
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

        vTaskDelay(pdMS_TO_TICKS(100)); // every 0.1 second

    }
 }
