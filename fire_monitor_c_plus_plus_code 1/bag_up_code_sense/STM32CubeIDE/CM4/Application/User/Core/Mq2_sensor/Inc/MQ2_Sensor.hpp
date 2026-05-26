/**
 ***************************************************************************************************
 * @file    MQ2_Sensor.hpp
 * @brief   Header file for MQ-2 Gas Sensor (LPG, CO, Smoke) driver with FreeRTOS integration.
 *
 * This class handles initialization, calibration, ADC sampling, and computation of gas concentrations.
 * It supports RTOS task-based reading and provides UART debug output.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ***************************************************************************************************
 */

#ifndef MQ2_SENSOR_HPP
#define MQ2_SENSOR_HPP

/* ================================================================================================
 *   Include Files
 * ================================================================================================
 */
#include "main.h"
#include "cmsis_os2.h"
#include <cmath>
#include <cstring>
#include <cstdio>

/* ================================================================================================
 *   Configuration Defines
 * ================================================================================================
 */
#define RL_VALUE                  4.620   /*!< Load resistance in kilo ohms */
#define RO_CLEAN_AIR_FACTOR       9.83    /*!< Factor for sensor resistance in clean air */
#define CALIBRATION_SAMPLE_TIMES  10      /*!< Number of samples for calibration */
#define CALIBRATION_SAMPLE_INTERVAL 50    /*!< Interval between calibration samples (ms) */
#define READ_SAMPLE_TIMES         5       /*!< Number of ADC samples for reading */
#define READ_SAMPLE_INTERVAL      50      /*!< Interval between read samples (ms) */
#define READ_DELAY                10000   /*!< Delay between task reads (ms) */

/* ================================================================================================
 *   Enumerations
 * ================================================================================================
 */
enum class MQ2Status {
    OK = 0,                     /*!< Operation successful */
    ERROR_SEMAPHORE_CREATE,     /*!< Failed to create semaphore */
    ERROR_TASK_CREATE,          /*!< Failed to create task */
    ERROR_ADC_START,            /*!< Failed to start ADC conversion */
    ERROR_SEMAPHORE_ACQUIRE,    /*!< Failed to acquire semaphore */
    ERROR_QUEUE_SEND,           /*!< Failed to send data to queue */
    ERROR_NOT_CALIBRATED,       /*!< Sensor not calibrated */
    ERROR_RESISTANCE_CALC,      /*!< Resistance calculation error */
    INIT_FAIL                   /*!< General initialization failure */
};

/* ================================================================================================
 *   Class Declaration
 * ================================================================================================
 */
class MQ2Sensor {
public:
    /* Calibration Curves */
    float LPGCurve[3];          /*!< Curve coefficients for LPG gas */
    float COCurve[3];           /*!< Curve coefficients for CO gas */
    float SmokeCurve[3];        /*!< Curve coefficients for Smoke */

    /* Sensor Data */
    float Ro;                   /*!< Sensor resistance in clean air */
    float values[3];            /*!< Last measured values: [LPG, CO, Smoke] */
    int lastReadTime;           /*!< Timestamp of last reading */

    /* Peripheral Handles */
    ADC_HandleTypeDef* adcHandle;   /*!< Pointer to ADC handle */
    UART_HandleTypeDef* uartHandle; /*!< Pointer to UART handle */

    /* FreeRTOS Objects */
    static osSemaphoreId_t adcSemaphore; /*!< Semaphore for ADC synchronization */
    static osThreadId_t taskHandle;      /*!< Task handle for sensor task */
    static uint32_t adcValue;            /*!< Latest ADC conversion value */
    static osThreadId_t mq2_task;        /*!< MQ2 task ID */

    /* ============================================================================================
     *   Constructor & Public API
     * ============================================================================================
     */
    MQ2Sensor(ADC_HandleTypeDef* adc, UART_HandleTypeDef* uart);
    MQ2Status begin();
    void close();

    float readLPG();
    float readCO();
    float readSmoke();
    float* readAll(bool print = false);

    static void handleADCInterrupt();
    static MQ2Status startSensorTask();

private:
    /* ============================================================================================
     *   Internal Functions
     * ============================================================================================
     */
    float calculateResistance(int rawADC);
    float calibrateSensor();
    float readSensorRaw();
    float getPercentage(float* curve);

    bool isCalibrated() const;
    void printUART(const char* msg);

    static void taskFunction(void* argument);
};

#endif // MQ2_SENSOR_HPP

/**
 * @}
 */
