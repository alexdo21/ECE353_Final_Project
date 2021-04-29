/*
 * task_button.c
 *
 *  Created on: Apr 29, 2021
 *      Author: Alex Do
 */

#include <task_button.h>

TaskHandle_t Task_Button_Handle;
QueueHandle_t Queue_Button;

#define BUTTON_QUEUE_LEN  2

void Task_Button_Init(void)
{
    ece353_staff_init(true);
    Queue_Button = xQueueCreate(BUTTON_QUEUE_LEN,sizeof(BUTTON_MSG_t));

}

bool debounce_s1(void)
{
    static uint8_t debounce_state = 0x00;

    // Shift the de-bounce variable to the left
    debounce_state = debounce_state << 1;

    // If S1 is being pressed, set the LSBit of debounce_state to a 1;
    if(ece353_staff_MKII_S1())
    {
        debounce_state |= 0x01;
    }

    // If the de-bounce variable is equal to 0x7F, change the color of the tri-color LED.
    if(debounce_state == 0x7F)
    {
        return true;
    }
    else
    {
        return false;
    }

}

bool debounce_s2(void)
{
    static uint8_t debounce_state = 0x00;

    // Shift the de-bounce variable to the left
    debounce_state = debounce_state << 1;

    // If S1 is being pressed, set the LSBit of debounce_state to a 1;
    if(ece353_staff_MKII_S2())
    {
        debounce_state |= 0x01;
    }

    // If the de-bounce variable is equal to 0x7F, change the color of the tri-color LED.
    if(debounce_state == 0x7F)
    {
        return true;
    }
    else
    {
        return false;
    }

}

void Task_Button(void *pvParameters)
{
    BaseType_t status;
    BUTTON_MSG_t msg;

    while(1)
    {

        if(debounce_s2())
        {
            msg.btn_type = START;
            status = xQueueSendToBack(Queue_Button, &msg, portMAX_DELAY);
        }


        // Delay for 10mS using vTaskDelay
        // vTaskDelay(pdMS_TO_TICKS(10));
    }

}
