/*
 * task_accelerometer.c
 *
 *  Created on: Apr 21, 2021
 *      Author: Alex Do
 */


#include <main.h>

TaskHandle_t Task_Accelerometer_Handle;
TaskHandle_t Task_Accelerometer_Timer_Handle;

volatile uint32_t BOARD_X_DIR = 0;
volatile uint32_t BOARD_Y_DIR = 0;
volatile uint32_t BOARD_Z_DIR = 0;

void Task_Accelerometer_Init(void)
{
    // Configure the X direction as an analog input pin.
    P6->SEL0 |= BIT1;
    P6->SEL1 |= BIT1;

    // Configure the Y direction as an analog input pin.
    P4->SEL0 |= BIT0;
    P4->SEL1 |= BIT0;

    // Configure the Z direction as an analog input pin.
    P4->SEL0 |= BIT2;
    P4->SEL1 |= BIT2;

    // Configure CTL0 to sample 16-times in pulsed sample mode.
    // NEW -- Indicate that this is a sequence of samples.
    ADC14->CTL0 = ADC14_CTL0_SHT0_2 | ADC14_CTL0_SHP | ADC14_CTL0_CONSEQ_1;

    // Configure CTL1 to return 12-bit values
    ADC14->CTL1 = ADC14_CTL1_RES_2;         // Use sampling timer, 12-bit conversion results

    // Associate the X direction analog signal with MEM[0]
    ADC14->MCTL[0] |= ADC14_MCTLN_INCH_14;

    // Associate the Y direction analog signal with MEM[1]
    // Indicate this is the end of a sequence.
    ADC14->MCTL[1] |= ADC14_MCTLN_INCH_13;

    // Associate the X direction analog signal with MEM[2]
    ADC14->MCTL[2] |= ADC14_MCTLN_INCH_11 | ADC14_MCTLN_EOS;

    // Enable interrupts AFTER a value is written into MEM[2].
    ADC14->IER0 |= ADC14_IER0_IE0 ;

    // Enable ADC Interrupt
    NVIC_EnableIRQ(ADC14_IRQn);

    // Interrupt priorities must NOT be set to 0.  It is preferred if they are set to a value that is > than 1 too.
    NVIC_SetPriority(ADC14_IRQn,2);

    // Turn ADC ON
    ADC14->CTL0 |= ADC14_CTL0_ON;
}

void Task_Accelerometer_Timer(void *pvParameters)
{
    while(1) {
        // Start ADC conversion
        ADC14->CTL0 |= ADC14_CTL0_SC | ADC14_CTL0_ENC;

        // Delay 5mS
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void Task_Accelerometer_Bottom_Half(void *pvParameters)
{
    PADDLE_CMD_t dir;
    PADDLE_MSG_t msg;

    while (1) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        if (BOARD_X_DIR < VOLT_1P60) {
            dir = PADDLE_CMD_LEFT;
        }
        else if(BOARD_X_DIR > VOLT_1P70) {
            dir = PADDLE_CMD_RIGHT;
        }
        else {
            dir = PADDLE_CMD_CENTER;
        }

        if (dir != PADDLE_CMD_CENTER) {
            msg.cmd = dir;
            msg.value = 1;
            xQueueSendToBack(Queue_Paddle, &msg, portMAX_DELAY);
        }

    }
}

void ADC14_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    // get value from ADC14 MEM reg
    BOARD_X_DIR = ADC14->MEM[0]; // tilt left/right
    BOARD_Y_DIR = ADC14->MEM[1]; // tilt forward/backward
    BOARD_Z_DIR = ADC14->MEM[2]; // right side up and upside down

    // Send a task notification to Task_Joystick_Bottom_Half
    vTaskNotifyGiveFromISR(Task_Accelerometer_Handle, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}




