/*
 * task_sound.h
 *
 *  Created on: Apr 21, 2021
 *      Author: masonberres
 */

#ifndef TASK_SOUND_H_
#define TASK_SOUND_H_

#include "main.h"
#include "task_sound.h"
#include "sound.h"

extern TaskHandle_t Task_Sound_Handle;
extern QueueHandle_t Queue_Sound;

/*
 * Represents a sound for the task to play
 */
typedef struct {
    Note_t *sound;     // pointer to sound effect to play (array of notes)
    int sound_length;  // number of notes in the sound/array
} Msg_Sound;

void Task_Sound_Init(void);
void Task_Sound(void *pvParameters);

#endif /* TASK_SOUND_H_ */
