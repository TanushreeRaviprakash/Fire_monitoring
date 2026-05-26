/**
 ******************************************************************************
 * @file    Flame_Sensor.cpp
 * @brief   Implementation of FlameSensor class for ADC-based flame detection
 *
 * @note    This file defines the task logic, ADC handling, and RTOS integration
 *          for flame detection. Data is shared with Modbus registers and used
 *          to trigger alarms through the buzzer.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#include "Flame_Sensor.hpp"
#include "DHT_Sensor.hpp"
#include "task_handler.h"
#include <cstring>
#include <cstdio>
#include "modbus_slave.hpp"
#include "buzzer.hpp"
#include "MQ2_Sensor.hpp"
#include "mq2_sensor.h"

/* =================================================================================================
 *   External Handles
 * =================================================================================================
 */
extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart1;
extern char data_to_test[40];
extern char updated_time_date[40];
extern osThreadId_t mq2_task;

/* =================================================================================================
 *   Singleton Access
 * =================================================================================================
 */

FlameSensor& FlameSensor::getInstance() {
    static FlameSensor instance;
    return instance;
}

/* =================================================================================================
 *   Initialization
 * =================================================================================================
 */

FlameStatus_t FlameSensor::init() {
    // Create semaphore
    flameSemaphore = osSemaphoreNew(1, 0, NULL);
    if (flameSemaphore == nullptr) {
        return FLAME_ERROR_SEMAPHORE_CREATE;
    }

    // Define task attributes
    const osThreadAttr_t flameTaskAttributes = {
        .name = "flame_task",
        .stack_size = FLAME_TASK_STACK_SIZE,
        .priority = (osPriority_t) osPriorityNormal1,
    };

    // Create Flame sensor task
    flameTaskHandle = osThreadNew(flameTask, nullptr, &flameTaskAttributes);
    if (flameTaskHandle == nullptr) {
        return FLAME_ERROR_TASK_CREATE;
    }

    return FLAME_OK;
}

/* =================================================================================================
 *   ADC Handling
 * =================================================================================================
 */

/**
 * @brief Handle ADC conversion completion and update flame percentage
 */
void FlameSensor::handleADCConversion() {
    adcValue = HAL_ADC_GetValue(&hadc1);
    flamePercentage = 100 - (adcValue * 100 / 4095);  // Normalize to percentage
    osSemaphoreRelease(flameSemaphore);
}

/* =================================================================================================
 *   Task Implementation
 * =================================================================================================
 */

/**
 * @brief Flame sensor task for periodic ADC sampling and alarm control
 * @param argument Not used
 */
void FlameSensor::flameTask(void *argument) {
    FlameSensor& sensor = getInstance();
    FlameStatus_t status;

    while (1) {
        /* Start ADC conversion in interrupt mode */
        if (HAL_ADC_Start_IT(&hadc1) == HAL_OK) {
            status = FLAME_OK;
        } else {
            status = FLAME_ERROR_ADC_START;
            printf("FlameTask: ADC start failed\r\n");
            osDelay(FLAME_READ_INTERVAL_MS);
        }

        /* Wait for ADC conversion completion */
        if (osSemaphoreAcquire(sensor.flameSemaphore, osWaitForever) != osOK) {
            status = FLAME_ERROR_SEMAPHORE_ACQUIRE;
            printf("FlameTask: Semaphore acquire failed\r\n");
            continue;
        }

        /* Suspend other sensor tasks to avoid timing conflicts */
      osThreadSuspend(MQ2Sensor::mq2_task);
//        osThreadSuspend(mq2_task);
        osThreadSuspend(DHT22Sensor::getInstance().dht_task);

        /* Store flame percentage in shared memory and Modbus registers */
        std::memcpy(&data_to_test[0], &sensor.flamePercentage, 1);
        memcpy(&ModbusSlave::getInstance().Holding_Registers_Database[0], &sensor.flamePercentage, 1);
        memcpy(&ModbusSlave::getInstance().Holding_Registers_Database_1[0], &status, 1);

        /* Resume suspended tasks */
//        osThreadResume(DHT22Sensor::getInstance().dht_task);
//        osThreadResume(MQ2Sensor::mq2_task);
//        osThreadResume(mq2_task);

        /* Control buzzer based on flame intensity */
        if(data_to_test[0] > 15 && data_to_test[0] <= 50)
        {
            Buzzer::getInstance().lowWarning();
            osDelay(300);
        }
        else if (data_to_test[0] > 50 && data_to_test[0] <= 100) {
        	 Buzzer::getInstance().mediumWarning();
        	            osDelay(300);
        }
        else if  (updated_time_date[6] == 0x01)
		{
            Buzzer::getInstance().stop();
        }
//        else{
//		}

        osThreadResume(DHT22Sensor::getInstance().dht_task);
        osThreadResume(MQ2Sensor::mq2_task);
//        osThreadResume(mq2_task);


        /* Delay before next reading */
        osDelay(FLAME_READ_INTERVAL_MS);
    }
}

/* =================================================================================================
 *   C Wrappers
 * =================================================================================================
 */

extern "C" {

/**
 * @brief ISR wrapper for ADC1 conversion complete callback
 */
void Handle_ADC1_Conversion() {
    FlameSensor::getInstance().handleADCConversion();
}

/**
 * @brief Initialize Flame sensor task from C code
 * @retval FlameStatus_t Status of initialization
 */
FlameStatus_t Flame_Sensor_Task_Init() {
    return FlameSensor::getInstance().init();
}

} // extern "C"

/**
 * @}
 */
