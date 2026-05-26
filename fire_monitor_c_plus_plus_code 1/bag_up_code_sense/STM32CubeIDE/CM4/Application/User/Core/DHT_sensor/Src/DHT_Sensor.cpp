/**
 ******************************************************************************
 * @file    DHT_Sensor.cpp
 * @brief   Implementation file for DHT22 temperature and humidity sensor driver
 *
 * @note    This file provides the class methods for the DHT22Sensor driver.
 *          It supports RTOS integration, synchronization, sensor reading,
 *          and communication with other system modules such as Modbus,
 *          message queues, and buzzer alerts.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

#include "DHT_Sensor.hpp"
#include "Flame_Sensor.hpp"
#include <cstring>
#include <cstdio>
#include "modbus_slave.hpp"
#include "buzzer.hpp"
#include "MQ2_Sensor.hpp"

/* =================================================================================================
 *   External Handles
 * =================================================================================================
 */
extern UART_HandleTypeDef huart1;        /**< UART handle for debug prints */
extern TIM_HandleTypeDef htim5;          /**< Timer handle for microsecond delay */
extern osThreadId_t flame_task;          /**< External Flame sensor task handle */
extern osThreadId_t mq2_task;            /**< External MQ2 sensor task handle */
extern osMessageQueueId_t sensorQueue;   /**< Shared message queue for sensor data */
extern uint8_t data_to_test[32];         /**< Shared buffer for test/debug data */

/* =================================================================================================
 *   Global Objects
 * =================================================================================================
 */
DHT22Sensor dhtSensor;   /**< Global instance of DHT22Sensor */

/* =================================================================================================
 *   Public Methods
 * =================================================================================================
 */

/**
 * @brief Print a string via UART
 * @param msg Null-terminated string to send
 */
void DHT22Sensor::print_uart(const char *msg) {
    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
}

/**
 * @brief Singleton instance accessor
 * @return Reference to the unique DHT22Sensor instance
 */
DHT22Sensor& DHT22Sensor::getInstance() {
    static DHT22Sensor instance;
    return instance;
}

/**
 * @brief Constructor for DHT22Sensor
 * @param port GPIO port used by the sensor
 * @param pin GPIO pin used by the sensor
 */
DHT22Sensor::DHT22Sensor(GPIO_TypeDef *port, uint16_t pin)
    : gpioPort(port), gpioPin(pin), semaphore(nullptr), dht_task(nullptr) {}

/**
 * @brief Initialize DHT22 sensor and create its RTOS task
 * @retval DHT_Status_t Initialization status
 */
DHT_Status_t DHT22Sensor::init() {
    semaphore = osSemaphoreNew(1, 1, nullptr);
    if (semaphore == nullptr) {
        print_uart("Failed to create DHT semaphore\r\n");
        return DHT_ERROR_SEMAPHORE_CREATE;
    }

    const osThreadAttr_t attr = {
        .name = "DHT_Task",
        .stack_size = 1024 * 2,
        .priority = (osPriority_t)osPriorityNormal1,
    };

    dht_task = osThreadNew(DHT22Sensor::taskEntryPoint, this, &attr);

    if (dht_task == nullptr) {
        print_uart("Failed to create DHT thread\r\n");
        return DHT_ERROR_TASK_CREATE;
    }

    return DHT_OK;
}

/**
 * @brief Delay in microseconds using TIM5
 * @param us Number of microseconds
 */
void DHT22Sensor::delay_us(uint16_t us) {
    __HAL_TIM_SET_COUNTER(&htim5, 0);
    HAL_TIM_Base_Start(&htim5);
    while (__HAL_TIM_GET_COUNTER(&htim5) < us);
    HAL_TIM_Base_Stop(&htim5);
}

/* =================================================================================================
 *   GPIO Configuration
 * =================================================================================================
 */

/**
 * @brief Configure sensor GPIO pin as output
 */
void DHT22Sensor::setOutput() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

/**
 * @brief Configure sensor GPIO pin as input
 */
void DHT22Sensor::setInput() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

/* =================================================================================================
 *   DHT22 Communication
 * =================================================================================================
 */

/**
 * @brief Send start signal to DHT22 sensor
 */
void DHT22Sensor::startSignal() {
    setOutput();
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET);
    delay_us(1100);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);
    delay_us(30);
    setInput();
}

/**
 * @brief Check response from DHT22 sensor
 * @retval true if valid response received
 * @retval false if no response
 */
bool DHT22Sensor::checkResponse() {
    delay_us(50);
    if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_RESET) {
        delay_us(70);
        if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_SET) {
            while (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_SET);
            return true;
        }
    }
    return false;
}

/**
 * @brief Read one byte from the DHT22 sensor
 * @retval 8-bit data from sensor
 */
uint8_t DHT22Sensor::readByte() {
    uint8_t value = 0;
    for (int i = 0; i < 8; i++) {
        while (!HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6));
        delay_us(40);
        if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6)) {
            value |= (1 << (7 - i));
        }
        while (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6));
    }
    return value;
}

/* =================================================================================================
 *   FreeRTOS Task
 * =================================================================================================
 */

/**
 * @brief Static entry point for DHT22 RTOS task
 * @param params Pointer to DHT22Sensor instance
 */
void DHT22Sensor::taskEntryPoint(void *params) {
    static_cast<DHT22Sensor*>(params)->readTask();
}

/**
 * @brief Main RTOS task for reading DHT22 sensor values
 *
 * The task periodically suspends other sensor tasks, communicates with
 * the DHT22, validates checksum, stores temperature/humidity into shared
 * structures, and resumes other tasks. It also triggers the buzzer on
 * threshold exceedance.
 */
void DHT22Sensor::readTask() {
    SensorData_t data;

    while (1) {
        DHT_Status_t status = DHT_OK;

//        if (osSemaphoreAcquire(semaphore, osWaitForever) != osOK) {
//            print_uart("DHT semaphore timeout\r\n");
//            osDelay(2000);
//            continue;
//        }

        osThreadSuspend(FlameSensor::getInstance().flameTaskHandle);
        osThreadSuspend(MQ2Sensor::mq2_task);
//        osThreadSuspend(mq2_task);

        startSignal();


        if (!checkResponse()) {
            status = DHT_ERROR_NO_RESPONSE;
            print_uart("DHT22 no response\r\n");
        } else {
            uint8_t rh1 = readByte();
            uint8_t rh2 = readByte();
            uint8_t t1 = readByte();
            uint8_t t2 = readByte();
            uint8_t checksum = readByte();

            if ((uint8_t)(rh1 + rh2 + t1 + t2) != checksum) {
                status = DHT_ERROR_CHECKSUM;
                print_uart("DHT22 checksum mismatch\r\n");
            } else {
                uint16_t RH = (rh1 << 8) | rh2;
                uint16_t TEMP = (t1 << 8) | t2;

                data.temp_val = TEMP / 10;
                data.humi_val = RH / 10;
                data.flags = temp_valid | humi_valid;



               // osMessageQueuePut(sensorQueue, &data, 0, 0);
                memcpy(&data_to_test[13], &data.temp_val, 1);
                memcpy(&data_to_test[14], &data.humi_val, 1);

                if(data_to_test[13] > 26 && data_to_test[14] > 75)
    			{
                	Buzzer::getInstance().lowWarning();
    				osDelay(300);
    			}
    			else if(data_to_test[13] <= 26)
    			{
    				Buzzer::getInstance().stop();
    				osDelay(50);
    			}
    			else{

    			}

                // Push to queue & Modbus DB
                //osMessageQueuePut(sensorQueue, &data, 0, 0);
                //memcpy(&data_to_test[13], &data.temp_val, 1);
                //memcpy(&data_to_test[14], &data.humi_val, 1);
                memcpy(&ModbusSlave::getInstance().Holding_Registers_Database[13], &data.temp_val, 1);
                memcpy(&ModbusSlave::getInstance().Holding_Registers_Database[14], &data.humi_val, 1);
                memcpy(&ModbusSlave::getInstance().Holding_Registers_Database_1[2], &status, 1);
            }



        }

        // Resume suspended tasks
        osThreadResume(FlameSensor::getInstance().flameTaskHandle);
        osThreadResume(MQ2Sensor::mq2_task);
//        osThreadResume(mq2_task);
//        osSemaphoreRelease(semaphore);

        osDelay(2000);
    }
}

/* =================================================================================================
 *   C-Accessible Wrappers
 * =================================================================================================
 */

/**
 * @brief Get handle to DHT22 RTOS task
 * @return RTOS thread ID
 */
extern "C" osThreadId_t get_dht_task_handle(void) {
    return dhtSensor.dht_task;
}

/**
 * @brief Initialize DHT22 sensor via C-compatible wrapper
 * @retval DHT_Status_t Initialization result
 */
extern "C" DHT_Status_t DHT22_Init_Wrapper(void) {
    return dhtSensor.init();
}

/**
 * @}
 */
