/**
 ******************************************************************************
 * @file    buzzer.cpp
 * @brief   Source file for Buzzer driver with task-based control.
 *
 * This module provides an interface to control a buzzer connected to STM32
 * GPIO. It supports blocking beeps at configurable frequencies/durations,
 * as well as RTOS task-driven warning modes (low, medium, high).
 *
 * @addtogroup Actuator_Drivers
 * @{
 ******************************************************************************
 */

/* ================================================================================================
 *   Include Files
 * ==============================================================================================*/
#include "Buzzer.hpp"
#include "cmsis_os.h"
#include "DHT_Sensor.hpp"

/* ================================================================================================
 *   Internal Enums and Variables
 * ==============================================================================================*/

/**
 * @brief Buzzer operation modes for task-based control
 */
typedef enum {
    BUZZER_MODE_OFF = 0,   /**< Buzzer is off */
    BUZZER_MODE_LOW,       /**< Low warning beep */
    BUZZER_MODE_MEDIUM,    /**< Medium warning beep */
    BUZZER_MODE_HIGH       /**< High warning beep */
} BuzzerMode_t;

/** Current buzzer mode (updated by public API, used in buzzerTask loop) */
static volatile BuzzerMode_t buzzerMode = BUZZER_MODE_OFF;

/** RTOS task handle for buzzer task */
static osThreadId_t buzzerTaskHandle;

/** RTOS task attributes for buzzer task */
const osThreadAttr_t buzzerTask_attributes = {
    .name = "buzzerTask",
    .stack_size = 2048,
    .priority = (osPriority_t) osPriorityNormal,
};

/** Task status variables */
BaseType_t buzzer_status;
TaskHandle_t buzzer_task;

/* ================================================================================================
 *   Public Class Functions
 * ==============================================================================================*/

/**
 * @brief Get singleton instance of Buzzer class
 * @retval Buzzer& Reference to singleton instance
 */
Buzzer& Buzzer::getInstance() {
    static Buzzer instance;
    return instance;
}

/**
 * @brief Initialize buzzer GPIO and create buzzer task
 */
void Buzzer::init() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin = BUZZER_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);

    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);

    /* Create RTOS buzzer control task */
    buzzerTaskHandle = osThreadNew(Buzzer::buzzerTask, NULL, &buzzerTask_attributes);
}

/**
 * @brief Turn buzzer GPIO on
 */
void Buzzer::buzzer_on(void) {
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);
}

/**
 * @brief Turn buzzer GPIO off
 */
void Buzzer::buzzer_off(void) {
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

/**
 * @brief Generate a blocking beep at a given frequency and duration
 * @param freq_hz Frequency of beep in Hz
 * @param duration_ms Duration of beep in milliseconds
 */
void Buzzer::beep(uint32_t freq_hz, uint32_t duration_ms) {
    if (freq_hz < 50 || freq_hz > 10000) return;

    uint32_t half_period_us = 1000000 / (freq_hz * 2);
    uint32_t cycles = (freq_hz * duration_ms) / 1000;

    for (uint32_t i = 0; i < cycles; i++) {
        HAL_GPIO_TogglePin(BUZZER_PORT, BUZZER_PIN);
        DHT22Sensor::getInstance().delay_us(half_period_us);

        /* Yield occasionally to avoid starving RTOS */
        if ((i % 100) == 0 ) {
            osThreadYield();
        }
		if ((i & 0xFF) == 0) {
			osThreadYield();
		}
    }

    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

/**
 * @brief Set buzzer mode to low warning
 */
void Buzzer::lowWarning() {
    buzzerMode = BUZZER_MODE_LOW;
}

/**
 * @brief Set buzzer mode to medium warning
 */
void Buzzer::mediumWarning() {
    buzzerMode = BUZZER_MODE_MEDIUM;
}

/**
 * @brief Set buzzer mode to high warning
 */
void Buzzer::highWarning() {
    buzzerMode = BUZZER_MODE_HIGH;
}

/**
 * @brief Stop buzzer operation
 */
void Buzzer::stop() {
    buzzerMode = BUZZER_MODE_OFF;
}

/* ================================================================================================
 *   RTOS Task Function
 * ==============================================================================================*/

/**
 * @brief RTOS task for buzzer operation
 * @param argument Unused
 */
void Buzzer::buzzerTask(void *argument) {
    for (;;) {
        switch (buzzerMode) {
        case BUZZER_MODE_OFF:
            getInstance().buzzer_off();
            osDelay(50);
            break;

        case BUZZER_MODE_LOW:
            getInstance().beep(2000, 200);
            osDelay(200);
            break;

        case BUZZER_MODE_MEDIUM:
            getInstance().beep(3000, 200);
            osDelay(300);
            break;

        case BUZZER_MODE_HIGH:
            getInstance().beep(4000, 200);
            osDelay(200);
            break;

        default:
            getInstance().buzzer_off();
            osDelay(50);
            break;
        }
    }
}

/* ================================================================================================
 *   C Wrappers for C Compatibility
 * ==============================================================================================*/
extern "C" {

/**
 * @brief Initialize buzzer (C wrapper)
 */
void Buzzer_Init(void) {
    Buzzer::getInstance().init();
}

/**
 * @brief Generate blocking beep (C wrapper)
 */
void Buzzer_Beep(uint32_t freq_hz, uint32_t duration_ms) {
    Buzzer::getInstance().beep(freq_hz, duration_ms);
}

/**
 * @brief Set low warning mode (C wrapper)
 */
void Buzzer_Low_Warning(void) {
    Buzzer::getInstance().lowWarning();
}

/**
 * @brief Set medium warning mode (C wrapper)
 */
void Buzzer_Medium_Warning(void) {
    Buzzer::getInstance().mediumWarning();
}

/**
 * @brief Set high warning mode (C wrapper)
 */
void Buzzer_High_Warning(void) {
    Buzzer::getInstance().highWarning();
}

/**
 * @brief Stop buzzer (C wrapper)
 */
void buzzer_stop(void) {
    Buzzer::getInstance().stop();
}

} // extern "C"

/**
 * @}
 */
