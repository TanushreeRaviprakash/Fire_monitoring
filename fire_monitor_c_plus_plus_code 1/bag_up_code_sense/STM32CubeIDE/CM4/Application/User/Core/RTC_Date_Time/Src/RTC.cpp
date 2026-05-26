/**
 ******************************************************************************
 * @file    RTC.cpp
 * @brief   Implementation file for managing RTC operations with FreeRTOS support.
 *
 * This module implements the RTCManager singleton class, providing initialization,
 * task management, and time/date manipulation for the STM32 RTC peripheral.
 * Thread-safety is ensured using FreeRTOS semaphores.
 *
 * @addtogroup RTC_Driver
 * @{
 ******************************************************************************
 */

/* ================================================================================================
 *   Include Files
 * ==============================================================================================*/
#include "RTC.hpp"
#include "DHT_Sensor.hpp"
#include "task_handler.h"
#include "sensor_task.h"
#include <cstring>
#include <cstdio>
#include "stm32h7xx_hal.h"
#include "modbus_slave.hpp"

/* ================================================================================================
 *   External Variables
 * ==============================================================================================*/
extern char data_to_test[40];
extern char txBuf[100];
uint8_t updated_time_date[40];
//extern uint8_t Holding_Registers_Database[50];
extern UART_HandleTypeDef huart1;
extern RTC_HandleTypeDef hrtc;

/* ================================================================================================
 *   Singleton Access
 * ==============================================================================================*/
/**
 * @brief Retrieve the singleton instance of RTCManager.
 * @return Reference to the single RTCManager object.
 */
RTCManager& RTCManager::getInstance() {
    static RTCManager instance;
    return instance;
}

/* ================================================================================================
 *   Initialization
 * ==============================================================================================*/
/**
 * @brief Initialize RTC-related resources such as semaphores.
 */
void RTCManager::init() {
    rtcSemaphore = osSemaphoreNew(1, 1, nullptr);
}

/* ================================================================================================
 *   FreeRTOS Task Management
 * ==============================================================================================*/
/**
 * @brief Start the RTC FreeRTOS task.
 *
 * This function initializes necessary resources and creates the RTC task
 * that handles periodic time/date retrieval and synchronization.
 */
void RTCManager::startTask() {
    init(); // ensure semaphore is created
    const osThreadAttr_t rtcTaskAttributes = {
        .name = "RTC_task",
        .stack_size = 1024 * 2,
        .priority = (osPriority_t) osPriorityNormal,
    };
    rtcTaskHandle = osThreadNew(taskEntryPoint, nullptr, &rtcTaskAttributes);
}

/**
 * @brief Static task entry point wrapper for FreeRTOS.
 * @param argument Not used.
 */
void RTCManager::taskEntryPoint(void* argument) {
    RTCManager::getInstance().taskLoop();
}

/**
 * @brief Main RTOS task loop for RTC management.
 *
 * The task retrieves the current time and date from the RTC at regular
 * intervals, updates shared buffers, and handles external requests to
 * update the RTC time/date.
 *
 * @note Uses FreeRTOS semaphores to ensure thread safety.
 */
void RTCManager::taskLoop() {
    RTC_TimeTypeDef time;
    RTC_DateTypeDef date;
    char msg[100];

    const char* weekDays[8] = {
        "", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    //    setTime(10, 0, 0);
    //    setDate(1, 24, 7, 25);

    while (1) {

        if (updated_time_date[5] == 0x01) {
            setTime(updated_time_date[0], updated_time_date[1], 00);
            setDate(1, updated_time_date[2], updated_time_date[3], updated_time_date[4]);
            updated_time_date[5] = 0x00;
        }

        if (osSemaphoreAcquire(rtcSemaphore, osWaitForever) == osOK) {
            getTime(&time);
            getDate(&date);
            osSemaphoreRelease(rtcSemaphore);

            snprintf(msg, sizeof(msg),
                     "Time: %02d:%02d:%02d Date: %02d/%02d/20%02d , Day: %s\r\n",
                     time.Hours, time.Minutes, time.Seconds,
                     date.Date, date.Month, date.Year, weekDays[date.WeekDay]);

            memcpy(&data_to_test[15], &time, sizeof(time));
            memcpy(&data_to_test[18], &date, sizeof(date));
        }
        osDelay(1000);
    }
}

/* ================================================================================================
 *   Time and Date Functions
 * ==============================================================================================*/
/**
 * @brief Set the RTC time.
 * @param hours   Hour value (0–23).
 * @param minutes Minute value (0–59).
 * @param seconds Second value (0–59).
 */
void RTCManager::setTime(uint8_t hours, uint8_t minutes, uint8_t seconds) {
    RTC_TimeTypeDef sTime = {0};
    sTime.Hours = hours;
    sTime.Minutes = minutes;
    sTime.Seconds = seconds;
    sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime.StoreOperation = RTC_STOREOPERATION_RESET;

    if (osSemaphoreAcquire(rtcSemaphore, osWaitForever) == osOK) {
        if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK) {
            Error_Handler();
        }
        osSemaphoreRelease(rtcSemaphore);
    }
}

/**
 * @brief Set the RTC date.
 * @param weekday Weekday (1 = Monday, 7 = Sunday).
 * @param date    Day of the month (1–31).
 * @param month   Month (1–12).
 * @param year    Last two digits of the year.
 */
void RTCManager::setDate(uint8_t weekday, uint8_t date, uint8_t month, uint8_t year) {
    RTC_DateTypeDef sDate = {0};
    sDate.WeekDay = weekday;
    sDate.Date = date;
    sDate.Month = month;
    sDate.Year = year;

    if (osSemaphoreAcquire(rtcSemaphore, osWaitForever) == osOK) {
        if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK) {
            Error_Handler();
        }
        osSemaphoreRelease(rtcSemaphore);
    }
}

/**
 * @brief Retrieve the RTC time.
 * @param sTime Pointer to structure where the time is stored.
 */
void RTCManager::getTime(RTC_TimeTypeDef* sTime) {
    HAL_RTC_GetTime(&hrtc, sTime, RTC_FORMAT_BIN);
}

/**
 * @brief Retrieve the RTC date.
 * @param sDate Pointer to structure where the date is stored.
 */
void RTCManager::getDate(RTC_DateTypeDef* sDate) {
    HAL_RTC_GetDate(&hrtc, sDate, RTC_FORMAT_BIN);
}

/* ================================================================================================
 *   C-Style Wrapper
 * ==============================================================================================*/
/**
 * @brief C-compatible entry point for starting the RTC task.
 *
 * Useful when the RTC task is started from C modules.
 */
extern "C" void RTC_C_Task(void) {
    RTCManager::getInstance().startTask();
}

/**
 * @}
 */
