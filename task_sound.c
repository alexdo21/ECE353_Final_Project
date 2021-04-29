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

void Task_Sound_Init(void) {
    // Initialize sound queue
    Queue_Sound = xQueueCreate(QUEUE_LENGTH, sizeof(Msg_Sound));

    // Initialize the buzzer
    ece353_MKII_BUZR_Init(true);
}

 /******************************************************************************
 * Plays sound effects
 ******************************************************************************/
 void Task_Sound(void *pvParameters) {

    Msg_Sound msg;

    while(1) {

        // Wait for sound effect request to be received
        xQueueReceive(Queue_Sound, &msg, portMAX_DELAY);

        // Play received sound and then wait for next sound
        play_sound(msg.sound, msg.sound_length);
    }
 }
