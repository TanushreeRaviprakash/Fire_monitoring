/**
 ******************************************************************************
 * @file    flame_sensor.h
 * @brief   Header file for interfacing with the Flame Sensor via ADC.
 *
 * This module provides the interface and task to periodically read the flame
 * sensor data using STM32 HAL ADC. It includes functions for ADC conversion
 * handling and task creation for sensor reading and message queuing.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

#ifndef FLAME_SENSOR_H_
#define FLAME_SENSOR_H_

/* ================================================================================================
 *   Include Files
 * ==============================================================================================*/

#ifndef MAIN_H
#include "main.h"
#endif
#ifndef DATATYPES_H
#include "datatype.h"
#endif


/* =================================================================================================
 *   Macro Definitions
 * =================================================================================================
 */
#define FLAME_TASK_STACK_SIZE    (1024U * 2U)
#define FLAME_READ_INTERVAL_MS  2000U

/* ================================================================================================
 *   External Handles
 * ==============================================================================================*/
extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart1;
extern char data_to_test[40];
extern uint8_t Holding_Registers_Database[50];



/* ================================================================================================
 *   Status Enum
 * ==============================================================================================*/
typedef enum {
    FLAME_OK = 0,
    FLAME_ERROR_SEMAPHORE_CREATE,
    FLAME_ERROR_TASK_CREATE,
    FLAME_ERROR_ADC_START,
    FLAME_ERROR_SEMAPHORE_TIMEOUT,
	FLAME_ERROR_QUEUE_SEND,
	FLAME_ERROR_SEMAPHORE_ACQUIRE
} FlameStatus_t;

/* ================================================================================================
 *   Public Function Prototypes
 * ==============================================================================================*/
void Handle_ADC1_Conversion(void);
FlameStatus_t Flame_Sensor_Task_Init();

#endif
