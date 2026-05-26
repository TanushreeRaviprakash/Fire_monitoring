/**
 ******************************************************************************
 * @file    DHT22Sensor.hpp
 * @brief   Object-Oriented Driver for DHT22 Temperature and Humidity Sensor
 *
 * @note    This class provides an OOP-based implementation of the DHT22 driver
 *          using STM32 HAL and FreeRTOS. It manages initialization, task creation,
 *          synchronization with semaphores, and periodic sensor data acquisition.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

#ifndef DHT_SENSOR_HPP_
#define DHT_SENSOR_HPP_

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#include "main.h"
#include "cmsis_os.h"
#include "sensor_task.h"

/* =================================================================================================
 *   Macro Definitions
 * =================================================================================================
 */
#define DHT22_PORT              GPIOC             /**< GPIO port connected to DHT22 data line */
#define DHT22_PIN               GPIO_PIN_6        /**< GPIO pin connected to DHT22 data line */
#define DHT22_READ_INTERVAL_MS  2000U             /**< Interval between DHT22 reads in ms */

/* =================================================================================================
 *   Enumerations
 * =================================================================================================
 */

/**
 * @brief Status codes for DHT22 sensor operations
 */
typedef enum {
    DHT_OK = 0,                     /**< Operation successful */
    DHT_ERROR_SEMAPHORE_CREATE,     /**< Failed to create semaphore */
    DHT_ERROR_TASK_CREATE,          /**< Failed to create RTOS task */
    DHT_ERROR_SEMAPHORE_TIMEOUT,    /**< Semaphore timeout while waiting */
    DHT_ERROR_NO_RESPONSE,          /**< No response from DHT22 sensor */
    DHT_ERROR_CHECKSUM              /**< Data checksum mismatch */
} DHT_Status_t;

/* =================================================================================================
 *   Class Definition
 * =================================================================================================
 */

/**
 * @class DHT22Sensor
 * @brief Encapsulates DHT22 sensor operations with RTOS support
 *
 * This class provides a singleton instance to manage the DHT22 sensor.
 * It handles GPIO configuration, start signal, response check, data
 * acquisition, and synchronization using semaphores.
 */
class DHT22Sensor {
public:
    GPIO_TypeDef *gpioPort;         /**< GPIO port used by DHT22 */
    uint16_t gpioPin;               /**< GPIO pin used by DHT22 */
    osSemaphoreId_t semaphore;      /**< Semaphore for synchronization */
    osThreadId_t dht_task = nullptr;/**< RTOS task handle */
    BaseType_t dht_status;          /**< Task status return value */
    TaskHandle_t dht_task_handler;  /**< FreeRTOS task handler */

    /**
     * @brief Get singleton instance of DHT22Sensor
     * @return Reference to DHT22Sensor instance
     */
    static DHT22Sensor& getInstance();

    /**
     * @brief Constructor
     * @param port GPIO port
     * @param pin GPIO pin
     */
    DHT22Sensor(GPIO_TypeDef *port = DHT22_PORT, uint16_t pin = DHT22_PIN);

    /**
     * @brief Initialize DHT22 sensor and create RTOS task
     * @retval DHT_Status_t status code
     */
    DHT_Status_t init();

    /**
     * @brief Microsecond delay using timer
     * @param us Delay time in microseconds
     */
    void delay_us(uint16_t us);

    /**
     * @brief Send formatted string via UART
     * @param msg Message to print
     */
    void print_uart(const char *msg);

private:
    /**
     * @brief Static entry point for RTOS task
     * @param params Task parameters (pointer to DHT22Sensor instance)
     */
    static void taskEntryPoint(void *params);

    /**
     * @brief Main task loop for reading sensor data
     */
    void readTask();

    /**
     * @brief Configure GPIO as output for start signal
     */
    void setOutput();

    /**
     * @brief Configure GPIO as input for data reception
     */
    void setInput();

    /**
     * @brief Send start signal to DHT22
     */
    void startSignal();

    /**
     * @brief Check response from DHT22
     * @retval true if response is valid, false otherwise
     */
    bool checkResponse();

    /**
     * @brief Read one byte from DHT22 sensor
     * @retval 8-bit data
     */
    uint8_t readByte();
};


#endif  // DHT_SENSOR_HPP_
/**
 * @}
 */
