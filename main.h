/*
 * main.h
 *
 *  Created on: Oct 19, 2020
 *      Author: Joe Krachey
 */
/*
 * Mason Berres
 */
#ifndef MAIN_H_
#define MAIN_H_

#include "msp.h"
#include "msp432p401r.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* RTOS header files */
#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

/* ECE353 Includes */
#include "ece353_staff.h"
#include "task_light_sensor.h"
#include <task_accelerometer.h>
#include <task_sound.h>
#include <task_brick_breaker.h>
#include <task_button.h>

#include <i2c.h>
#include <lcd.h>
#include <paddle.h>

#endif /* MAIN_H_ */
