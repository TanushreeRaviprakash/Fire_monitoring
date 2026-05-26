/**
 ******************************************************************************
 * @file    Flame_Sensor.hpp
 * @brief   Object-Oriented Driver for Flame Sensor with RTOS integration
 *
 * @note    This class provides an OOP-based interface to the flame sensor.
 *          It handles ADC acquisition, semaphore synchronization, and periodic
 *          task scheduling for real-time flame percentage measurement.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

#ifndef FLAME_SENSOR_HPP_
#define FLAME_SENSOR_HPP_

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#include "main.h"
#include "datatype.h"
#include "cmsis_os2.h"
#include <cstdint>

/* =================================================================================================
 *   Macro Definitions
 * =================================================================================================
 */
#define FLAME_TASK_STACK_SIZE    (1024U * 2U)   /**< Stack size for Flame sensor task (2 KB) */
#define FLAME_READ_INTERVAL_MS   2000U          /**< Interval between Flame sensor reads in ms */

/* =================================================================================================
 *   Enumerations
 * =================================================================================================
 */

/**
 * @brief Status codes for Flame sensor operations
 */
typedef enum {
    FLAME_OK = 0,                     /**< Operation successful */
    FLAME_ERROR_SEMAPHORE_CREATE,     /**< Failed to create semaphore */
    FLAME_ERROR_TASK_CREATE,          /**< Failed to create RTOS task */
    FLAME_ERROR_ADC_START,            /**< Failed to start ADC conversion */
    FLAME_ERROR_SEMAPHORE_TIMEOUT,    /**< Semaphore acquire timeout */
    FLAME_ERROR_QUEUE_SEND,           /**< Failed to send data to queue */
    FLAME_ERROR_SEMAPHORE_ACQUIRE     /**< Failed to acquire semaphore */
} FlameStatus_t;

/* =================================================================================================
 *   Class Definition
 * =================================================================================================
 */

/**
 * @class FlameSensor
 * @brief Encapsulates Flame sensor operations with RTOS support
 *
 * This class manages ADC sampling for the flame sensor,
 * task synchronization, and flame percentage calculation.
 * A singleton pattern ensures a single instance across the system.
 */
class FlameSensor {
public:
    osThreadId_t flameTaskHandle = nullptr; /**< RTOS task handle for flame sensor */
    BaseType_t Flame_status;                /**< RTOS status return value */
    TaskHandle_t Flame_task;                /**< FreeRTOS task handle */
    uint8_t flamePercentage = 0;            /**< Last computed flame intensity percentage */

    /**
     * @brief Access singleton instance of FlameSensor
     * @return Reference to FlameSensor instance
     */
    static FlameSensor& getInstance();

    /**
     * @brief Initialize Flame sensor and create RTOS task
     * @retval FlameStatus_t Status of initialization
     */
    FlameStatus_t init();

    /**
     * @brief Handle ADC conversion and update flame percentage
     */
    void handleADCConversion();

    /**
     * @brief Static RTOS task for Flame sensor
     * @param argument FreeRTOS task parameter (not used)
     */
    static void flameTask(void *argument);

private:
    /**
     * @brief Private constructor (singleton pattern)
     */
    FlameSensor() = default;

    osSemaphoreId_t flameSemaphore = nullptr; /**< Semaphore for ADC access */
    volatile uint16_t adcValue = 0;           /**< Latest ADC raw value */
};

/* =================================================================================================
 *   C-Accessible Wrappers
 * =================================================================================================
 */

extern "C" {
    /**
     * @brief ISR wrapper for ADC1 conversion complete callback
     */
    void Handle_ADC1_Conversion();

    /**
     * @brief C-compatible wrapper for initializing Flame sensor task
     * @retval FlameStatus_t Initialization result
     */
    FlameStatus_t Flame_Sensor_Task_Init();
}

#endif  // FLAME_SENSOR_HPP_

/**
 * @}
 */
