///**
// ******************************************************************************
// * @file    flame_sensor.c
// * @brief   Source file for Flame Sensor handling using ADC and FreeRTOS.
// *
// * This module handles ADC conversion for the flame sensor, calculates flame percentage,
// * sends the result to a queue, and coordinates with other tasks (MQ2, DHT).
// *
// ******************************************************************************
// */

#include "flame_sensor.h"
#include "task_handler.h"
#include "sensor_task.h"
#include <stdio.h>
#include <string.h>
#include "cmsis_os2.h"  // CMSIS-RTOS2

/* ================================================================================================
 *   External Handles
 * ==============================================================================================*/
extern osMessageQueueId_t sensorQueue;

/* ================================================================================================
 *   Task and Semaphore
 * ==============================================================================================*/
osThreadId_t flame_task;
osSemaphoreId_t flame_semaphore;

const osThreadAttr_t flame_task_attributes = {
  .name = "flame_task",
  .stack_size = FLAME_TASK_STACK_SIZE,
  .priority = (osPriority_t) osPriorityNormal1,
};

extern osThreadId_t get_dht_task_handle(void);
//extern osThreadId_t get_mq2_task_handle(void);
extern osThreadId_t mq2_task;

/* ================================================================================================
 *   Internal Variables
 * ==============================================================================================*/
volatile uint16_t ADC_Value = 0;
uint8_t Flame_Percentage = 0;


/**
 * @brief ADC1 ISR callback handler — releases semaphore after conversion.
 */
void Handle_ADC1_Conversion() {
    ADC_Value = HAL_ADC_GetValue(&hadc1);
    Flame_Percentage = 100 - (ADC_Value * 100 / 4095);

    osSemaphoreRelease(flame_semaphore);  // Signal the task
}

/* ================================================================================================
 *   Flame Sensor RTOS Task
 * ==============================================================================================*/
static void FlameTask(void *argument)
{
    SensorData_t flame_data;
    FlameStatus_t status;

    while (1)
    {
        status = FLAME_OK;

        if (HAL_ADC_Start_IT(&hadc1) != HAL_OK) {
            status = FLAME_ERROR_ADC_START;
            printf("FlameTask: ADC start failed\r\n");
            osDelay(FLAME_READ_INTERVAL_MS);
            continue;
        }

        if (osSemaphoreAcquire(flame_semaphore, osWaitForever) != osOK) {
            status = FLAME_ERROR_SEMAPHORE_ACQUIRE;
            printf("FlameTask: Semaphore acquire failed\r\n");
            continue;
        }

        osThreadSuspend(mq2_task);
        osThreadSuspend(get_dht_task_handle());

        flame_data.flame_val = Flame_Percentage;
        flame_data.flags = flame_valid;

        memcpy(&data_to_test[0], &Flame_Percentage, 1);
        memcpy(&Holding_Registers_Database[0], &Flame_Percentage, 1);

        if (osMessageQueuePut(sensorQueue, &flame_data, 0, 0) != osOK) {
            status = FLAME_ERROR_QUEUE_SEND;
            printf("FlameTask: Queue send failed\r\n");
        }

        osThreadResume(mq2_task);
        osThreadResume(get_dht_task_handle());

        osSemaphoreRelease(flame_semaphore);  // Optionally release in task loop (safety)

        if (status != FLAME_OK) {
            // Optional: Set Modbus fault register, retry counter, or status flag here
            // e.g., Holding_Registers_Database[FAULT_REG_INDEX] |= FLAME_FAULT_MASK;
        }

        osDelay(FLAME_READ_INTERVAL_MS);
    }
}

/* ================================================================================================
 *   Public API
 * ==============================================================================================*/

FlameStatus_t Flame_Sensor_Task_Init(void) {
    flame_semaphore = osSemaphoreNew(1, 0, NULL);  // Binary semaphore
    if (flame_semaphore == NULL) {
        return FLAME_ERROR_SEMAPHORE_CREATE;
    }

    flame_task = osThreadNew(FlameTask, NULL, &flame_task_attributes);
    if (flame_task == NULL) {
        return FLAME_ERROR_TASK_CREATE;
    }

    return FLAME_OK;
}
