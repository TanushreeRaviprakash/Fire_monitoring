/**
 ******************************************************************************
 * @file    rtc.hpp
 * @brief   Header file for managing Real-Time Clock (RTC) operations.
 *
 * This module provides a singleton-based class interface to configure, manage,
 * and read the RTC peripheral. It supports setting and retrieving time/date,
 * task creation for periodic RTC handling, and FreeRTOS synchronization
 * mechanisms.
 *
 * @addtogroup RTC_Manager
 * @{
 ******************************************************************************
 */

#ifndef APPLICATION_USER_CORE_RTC_DATE_TIME_INC_RTC_HPP_
#define APPLICATION_USER_CORE_RTC_DATE_TIME_INC_RTC_HPP_

/* ================================================================================================
 *   Include Files
 * ==============================================================================================*/
#include "main.h"
#include "cmsis_os.h"

/* ================================================================================================
 *   Class Definition
 * ==============================================================================================*/
/**
 * @class RTCManager
 * @brief Singleton class to manage RTC peripheral operations.
 *
 * This class encapsulates RTC initialization, task handling, and provides APIs
 * for setting and retrieving RTC time/date. It integrates with FreeRTOS
 * through tasks and semaphores for safe multi-threaded access.
 */
class RTCManager {
public:
    /**
     * @brief Get the singleton instance of RTCManager.
     * @return Reference to RTCManager instance.
     */
    static RTCManager& getInstance();

    /**
     * @brief Initialize the RTC peripheral and synchronization primitives.
     */
    void init();

    /**
     * @brief Start the RTC FreeRTOS task.
     */
    void startTask();

    /**
     * @brief Loop function executed inside the RTC task.
     */
    void taskLoop();

    /**
     * @brief Set RTC time.
     * @param hours    Hours (0–23).
     * @param minutes  Minutes (0–59).
     * @param seconds  Seconds (0–59).
     */
    void setTime(uint8_t hours, uint8_t minutes, uint8_t seconds);

    /**
     * @brief Set RTC date.
     * @param weekday  Day of the week (1–7).
     * @param date     Date (1–31).
     * @param month    Month (1–12).
     * @param year     Year (0–99).
     */
    void setDate(uint8_t weekday, uint8_t date, uint8_t month, uint8_t year);

    /**
     * @brief Retrieve current RTC time.
     * @param sTime Pointer to RTC_TimeTypeDef to store the result.
     */
    void getTime(RTC_TimeTypeDef* sTime);

    /**
     * @brief Retrieve current RTC date.
     * @param sDate Pointer to RTC_DateTypeDef to store the result.
     */
    void getDate(RTC_DateTypeDef* sDate);

private:
    RTCManager() = default;  /*!< Private constructor for singleton pattern */

    osSemaphoreId_t rtcSemaphore = nullptr; /*!< Semaphore for RTC synchronization */
    osThreadId_t rtcTaskHandle = nullptr;   /*!< Task handle for RTC task */

    /**
     * @brief Static entry point for RTC task (wrapper for taskLoop).
     * @param argument Task argument.
     */
    static void taskEntryPoint(void* argument);
};

/* ================================================================================================
 *   C Wrappers
 * ==============================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief C wrapper for RTC task entry.
 */
void RTC_C_Task(void);

#ifdef __cplusplus
}
#endif

#endif /* APPLICATION_USER_CORE_RTC_DATE_TIME_INC_RTC_HPP_ */

/**
 * @}
 */
