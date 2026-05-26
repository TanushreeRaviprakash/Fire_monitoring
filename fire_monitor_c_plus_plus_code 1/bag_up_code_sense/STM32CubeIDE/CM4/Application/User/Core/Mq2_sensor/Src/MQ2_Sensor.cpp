/**
 ******************************************************************************
 * @file    MQ2_Sensor.cpp
 * @brief   Implementation file for MQ2 gas sensor driver
 *
 * @note    This file provides the implementation of the MQ2Sensor class,
 *          which handles initialization, calibration, gas concentration
 *          measurements (LPG, CO, Smoke), and RTOS task integration.
 *          It also interfaces with Modbus registers, UART debugging,
 *          and buzzer alarms.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

#include "MQ2_Sensor.hpp"
#include "sensor_task.h"
#include "task_handler.h"
#include "buzzer.hpp"
#include "modbus_slave.hpp"

/* ================================================================================================
 *   External Handles
 * ================================================================================================
 */
extern char data_to_test[40];          /**< Shared buffer for debugging/test output */
extern ADC_HandleTypeDef hadc2;        /**< ADC handle for MQ2 sensor */
extern UART_HandleTypeDef huart1;      /**< UART handle for debug prints */

/* ================================================================================================
 *   Static Class Members
 * ================================================================================================
 */
osSemaphoreId_t MQ2Sensor::adcSemaphore = nullptr;   /**< Semaphore for ADC conversion sync */
osThreadId_t   MQ2Sensor::mq2_task      = nullptr;   /**< MQ2 RTOS task handle */
uint32_t       MQ2Sensor::adcValue      = 0;         /**< Latest ADC conversion value */

/* ================================================================================================
 *   Constructor & Initialization
 * ================================================================================================
 */

/**
 * @brief Construct MQ2Sensor instance
 * @param adc   Pointer to ADC handle
 * @param uart  Pointer to UART handle
 */
MQ2Sensor::MQ2Sensor(ADC_HandleTypeDef* adc, UART_HandleTypeDef* uart)
    : adcHandle(adc), uartHandle(uart), Ro(-1.0f), lastReadTime(0) {
    LPGCurve[0] = 2.3f; LPGCurve[1] = 0.21f; LPGCurve[2] = -0.47f;
    COCurve[0] = 2.3f; COCurve[1] = 0.72f; COCurve[2] = -0.34f;
    SmokeCurve[0] = 2.3f; SmokeCurve[1] = 0.53f; SmokeCurve[2] = -0.44f;
    memset(values, 0, sizeof(values));
}

/**
 * @brief Initialize and calibrate MQ2 sensor
 * @retval MQ2Status Initialization status
 */
MQ2Status MQ2Sensor::begin() {
    Ro = calibrateSensor();
    if (Ro <= 0.0f) return MQ2Status::ERROR_RESISTANCE_CALC;

    char buffer[100];
    snprintf(buffer, sizeof(buffer), "Ro: %f kohm\r\n\r\n", Ro);
    printUART(buffer);
    osDelay(50);
    return MQ2Status::OK;
}

/**
 * @brief Close sensor and reset stored values
 */
void MQ2Sensor::close() {
    Ro = -1.0f;
    memset(values, 0, sizeof(values));
}

/* ================================================================================================
 *   Sensor Data Reading
 * ================================================================================================
 */

/**
 * @brief Read all gas concentrations (LPG, CO, Smoke)
 * @param print If true, print values via UART
 * @retval Pointer to values array [LPG, CO, Smoke]
 */
float* MQ2Sensor::readAll(bool print) {
    if (!isCalibrated()) return nullptr;

    values[0] = getPercentage(LPGCurve);
    values[1] = getPercentage(COCurve);
    values[2] = getPercentage(SmokeCurve);
    lastReadTime = HAL_GetTick();

    if (print) {
        char buffer[200];
        snprintf(buffer, sizeof(buffer),
                 "LPG: %.2f ppm | CO: %.2f ppm | Smoke: %.2f ppm\r\n",
                 values[0], values[1], values[2]);
        printUART(buffer);
    }
    return values;
}

/**
 * @brief Read LPG concentration
 * @retval LPG value in ppm
 */
float MQ2Sensor::readLPG() {
    if (!isCalibrated()) return 0.0f;
    if (HAL_GetTick() < (lastReadTime + READ_DELAY) && values[0] > 0)
        return values[0];
    return values[0] = getPercentage(LPGCurve);
}

/**
 * @brief Read CO concentration
 * @retval CO value in ppm
 */
float MQ2Sensor::readCO() {
    if (!isCalibrated()) return 0.0f;
    if (HAL_GetTick() < (lastReadTime + READ_DELAY) && values[1] > 0)
        return values[1];
    return values[1] = getPercentage(COCurve);
}

/**
 * @brief Read Smoke concentration
 * @retval Smoke value in ppm
 */
float MQ2Sensor::readSmoke() {
    if (!isCalibrated()) return 0.0f;
    if (HAL_GetTick() < (lastReadTime + READ_DELAY) && values[2] > 0)
        return values[2];
    return values[2] = getPercentage(SmokeCurve);
}

/* ================================================================================================
 *   Sensor Internals
 * ================================================================================================
 */

/**
 * @brief Calculate sensor resistance from ADC value
 * @param rawADC Raw ADC value
 * @retval Resistance in kΩ
 */
float MQ2Sensor::calculateResistance(int rawADC) {
    if (rawADC < 100) return 0.0f;
    float fADC = static_cast<float>(rawADC);
    return RL_VALUE * (4095.0f - fADC) / fADC;
}

/**
 * @brief Calibrate MQ2 sensor in clean air
 * @retval Ro calibration value
 */
float MQ2Sensor::calibrateSensor() {
    float val = 0.0f;
    for (int i = 0; i < CALIBRATION_SAMPLE_TIMES; ++i) {
        osSemaphoreAcquire(adcSemaphore, 0);
        HAL_ADC_Start_IT(&hadc2);
        osSemaphoreAcquire(adcSemaphore, osWaitForever);
        val += calculateResistance(adcValue);
        HAL_Delay(CALIBRATION_SAMPLE_INTERVAL);
    }
    val = val / CALIBRATION_SAMPLE_TIMES;
    return val / RO_CLEAN_AIR_FACTOR;
}

/**
 * @brief Perform one raw sensor read
 * @retval Sensor resistance
 */
float MQ2Sensor::readSensorRaw() {
    osSemaphoreAcquire(adcSemaphore, 0);
    HAL_ADC_Start_IT(&hadc2);
    osSemaphoreAcquire(adcSemaphore, osWaitForever);
    return calculateResistance(adcValue);
}

/**
 * @brief Convert sensor resistance ratio to ppm value
 * @param curve Pointer to calibration curve
 * @retval Gas concentration in ppm
 */
float MQ2Sensor::getPercentage(float* curve) {
    float rs = readSensorRaw();
    if (rs <= 0.0f) return -1.0f;
    float ratio = rs / Ro;
    return powf(10.0f, ((logf(ratio) - curve[1]) / curve[2]) + curve[0]);
}

/* ================================================================================================
 *   Utility Methods
 * ================================================================================================
 */

/**
 * @brief Check if sensor is calibrated
 * @retval true if calibrated
 */
bool MQ2Sensor::isCalibrated() const {
    return (Ro >= 0.0f);
}

/**
 * @brief Print string via UART
 * @param msg Null-terminated string
 */
void MQ2Sensor::printUART(const char* msg) {
    HAL_UART_Transmit(&huart1, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}

/* ================================================================================================
 *   Interrupt & RTOS Task
 * ================================================================================================
 */

/**
 * @brief Handle ADC conversion complete interrupt
 */
void MQ2Sensor::handleADCInterrupt() {
    adcValue = HAL_ADC_GetValue(&hadc2);
    osSemaphoreRelease(adcSemaphore);
}

/**
 * @brief MQ2 sensor FreeRTOS task
 * @param argument Not used
 */
void MQ2Sensor::taskFunction(void* argument) {
    MQ2Sensor sensor(&hadc2, &huart1);
    MQ2Status status = sensor.begin();
    if (status != MQ2Status::OK) {
        sensor.printUART("MQ2 Init Failed!\r\n");
        memcpy(&ModbusSlave::getInstance().Holding_Registers_Database_1[1], &status, 1);
    }

    float lpg, co, smoke;

    while (1) {
        sensor.readAll(false);
        lpg   = sensor.readLPG();
        co    = sensor.readCO();
        smoke = sensor.readSmoke();

        // Warning condition
        if (lpg > 0.50f && co > 0.6f && smoke > 0.50f){
            Buzzer::getInstance().mediumWarning();
        }

        // Update shared buffers and Modbus registers
        memcpy(&data_to_test[1], &lpg, sizeof(float));
        memcpy(&data_to_test[5], &co, sizeof(float));
        memcpy(&data_to_test[9], &smoke, sizeof(float));

        memcpy(&ModbusSlave::getInstance().Holding_Registers_Database[1], &lpg, sizeof(float));
        memcpy(&ModbusSlave::getInstance().Holding_Registers_Database[5], &co, sizeof(float));
        memcpy(&ModbusSlave::getInstance().Holding_Registers_Database[9], &smoke, sizeof(float));

        char buffer[128];
        snprintf(buffer, sizeof(buffer),
                 "ADC: %lu | LPG: %.3f ppm | CO: %.3f ppm | Smoke: %.3f ppm\r\n",
                 adcValue, lpg, co, smoke);
        sensor.printUART(buffer);

        osDelay(2000);
    }
}

/**
 * @brief Start MQ2 FreeRTOS task
 * @retval MQ2Status Task creation status
 */
MQ2Status MQ2Sensor::startSensorTask() {
    adcSemaphore = osSemaphoreNew(1, 0, nullptr);
    if (adcSemaphore == nullptr) {
        return MQ2Status::ERROR_SEMAPHORE_CREATE;
    }

    const osThreadAttr_t taskAttr = {
        .name = "mq2_task_cpp",
        .stack_size = 1024 * 2,
        .priority = (osPriority_t) osPriorityNormal1,
    };

    mq2_task = osThreadNew(MQ2Sensor::taskFunction, nullptr, &taskAttr);
    if (mq2_task == nullptr) {
        return MQ2Status::ERROR_TASK_CREATE;
    }

    return MQ2Status::OK;
}

/* ================================================================================================
 *   C-Accessible Wrappers
 * ================================================================================================
 */

/**
 * @brief Handle ADC2 conversion interrupt (C wrapper)
 */
extern "C" void Handle_ADC2_Conversion() {
    MQ2Sensor::handleADCInterrupt();
}

/**
 * @brief Get handle to MQ2 RTOS task
 * @retval Thread ID
 */
extern "C" osThreadId_t get_mq2_task_handle(void) {
    return MQ2Sensor::mq2_task;
}

/**
 * @brief Start MQ2 sensor via C-compatible wrapper
 * @retval MQ2Status Initialization result
 */
extern "C" MQ2Status MQ2Sensor_Start() {
    return MQ2Sensor::startSensorTask();
}

/**
 * @}
 */
