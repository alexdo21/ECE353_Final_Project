/*
 * task_sound.c
 *
 *  Created on: Apr 21, 2021
 *      Author: masonberres
 */

#include "task_sound.h"

#define QUEUE_LENGTH 2

TaskHandle_t Task_Sound_Handle;
QueueHandle_t Queue_Sound;

Note_t sound1[] =
{
    {61224,ONE_EIGTH,false},  // Tone, Time, Delay
    {30612,ONE_QUARTER,false}
};

void Task_Sound_Init(void) {
    // Initialize sound queue
    Queue_Sound = xQueueCreate(QUEUE_LENGTH, sizeof(Msg_Sound));

    // Initialize the buzzer
    ece353_MKII_BUZR_Init(true);
}

 /******************************************************************************
 * Used to read light sensor every x ms and publishes to queue
 ******************************************************************************/
 void Task_Sound(void *pvParameters) {

    Msg_Sound msg;

    msg.sound = &sound1[0];
    msg.sound_length = 2;

    while(1) {

        xQueueReceive(Queue_Sound, &msg, portMAX_DELAY);

        play_sound(msg.sound, msg.sound_length);
    }
 }
