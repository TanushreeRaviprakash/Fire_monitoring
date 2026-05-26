/**
 ******************************************************************************
 * @file    buzzer.hpp
 * @brief   Header file for Buzzer control using PWM and GPIO.
 *
 * This module provides an interface for controlling a buzzer using STM32 HAL.
 * It supports basic on/off control, frequency-based beeps, and predefined
 * warning patterns (low, medium, high). The buzzer is implemented as a singleton
 * class with both C++ and C linkage functions.
 *
 * @addtogroup Actuators
 * @{
 ******************************************************************************
 */

#ifndef BUZZER_HPP_
#define BUZZER_HPP_

/* ================================================================================================
 *   Include Files
 * ==============================================================================================*/
#include "main.h"

/* ================================================================================================
 *   Macro Definitions
 * ==============================================================================================*/
#define BUZZER_PORT     GPIOA
#define BUZZER_PIN      GPIO_PIN_11

/* ================================================================================================
 *   External Handles
 * ==============================================================================================*/
extern TIM_HandleTypeDef htim5;

/* ================================================================================================
 *   Buzzer Class Definition
 * ==============================================================================================*/
class Buzzer {
public:
    /**
     * @brief Get the singleton instance of the Buzzer.
     */
    static Buzzer& getInstance();

    /**
     * @brief Initialize the buzzer hardware (GPIO + Timer).
     */
    void init();

    /**
     * @brief Generate a beep with given frequency and duration.
     * @param freq_hz Frequency in Hz.
     * @param duration_ms Duration in milliseconds.
     */
    void beep(uint32_t freq_hz, uint32_t duration_ms);

    /**
     * @brief Trigger a low warning tone.
     */
    void lowWarning();

    /**
     * @brief Trigger a medium warning tone.
     */
    void mediumWarning();

    /**
     * @brief Trigger a high warning tone.
     */
    void highWarning();

    /**
     * @brief Stop the buzzer immediately.
     */
    void stop();

    /**
     * @brief Turn on the buzzer continuously.
     */
    void buzzer_on();

    /**
     * @brief Turn off the buzzer.
     */
    void buzzer_off();

    /**
     * @brief RTOS task function to handle buzzer actions.
     */
    static void buzzerTask(void *argument);

private:
    Buzzer() = default; ///< Private constructor for singleton
    void delayUs(uint16_t us); ///< Microsecond delay utility
};

/* ================================================================================================
 *   C Linkage Wrappers
 * ==============================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the buzzer.
 */
void Buzzer_Init(void);

/**
 * @brief Beep at a given frequency and duration.
 */
void Buzzer_Beep(uint32_t freq_hz, uint32_t duration_ms);

/**
 * @brief Trigger a low warning beep.
 */
void Buzzer_Low_Warning(void);

/**
 * @brief Trigger a medium warning beep.
 */
void Buzzer_Medium_Warning(void);

/**
 * @brief Trigger a high warning beep.
 */
void Buzzer_High_Warning(void);

/**
 * @brief Stop the buzzer.
 */
void buzzer_stop(void);

#ifdef __cplusplus
}
#endif

#endif /* BUZZER_HPP_ */
/** @} */ // end of Actuators
