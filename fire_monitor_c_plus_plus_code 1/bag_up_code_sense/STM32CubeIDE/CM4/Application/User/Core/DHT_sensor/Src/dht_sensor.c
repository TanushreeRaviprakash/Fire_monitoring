/**
 * @file dht_sensor.c
 * @brief DHT22 Temperature and Humidity Sensor Driver using GPIO and TIM for STM32
 * @details This module reads temperature and humidity values from the DHT22 sensor using a GPIO pin.
 *          The microsecond-level timing is handled using TIM5. Data is read, validated using checksum,
 *          and passed to other tasks via a message queue.
 *
  * @addtogroup Sensor_Drivers
 * @{

 */

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */

#include "dht_sensor.h"
#include "task_handler.h"
#include "sensor_task.h"
#include "stdio.h"
#include "string.h"

osThreadId_t dht_task;
osSemaphoreId_t dht11Semaphore;

const osThreadAttr_t dht_task_attributes = {
  .name = "DHT_task",
  .stack_size = 1024 * 2,
  .priority = (osPriority_t)osPriorityNormal1,
};

/**
 * @brief Sends a string over UART1 for debugging/logging.
 * @param msg Pointer to the null-terminated string to transmit.
 */
void print_uart(char *msg) {
  HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
}

/**
 * @file dht_sensor.c
 * @brief DHT22 Sensor Driver with FreeRTOS Semaphore Protection and Error Handling
 */
// Init function to be called in main
DHT_Status_t Dht_Sensor_Task(void) {
    dht11Semaphore = osSemaphoreNew(1, 1, NULL);
    if (dht11Semaphore == NULL) {
        printf("Failed to create DHT11 semaphore\r\n");
        return DHT_ERROR_SEMAPHORE_CREATE;
    }

    dht_task = osThreadNew(Read_DHT_Value, NULL, &dht_task_attributes);
    if (dht_task == NULL) {
        printf("Failed to create DHT11 thread\r\n");
        return DHT_ERROR_TASK_CREATE;
    }

    return DHT_OK;
}

void delay_us(uint16_t us) {
    __HAL_TIM_SET_COUNTER(&htim5, 0);
    HAL_TIM_Base_Start(&htim5);
    while (__HAL_TIM_GET_COUNTER(&htim5) < us);
    HAL_TIM_Base_Stop(&htim5);
}

void Set_Pin_Output(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);
}

void Set_Pin_Input(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);
}

void DHT22_Start(void) {
    Set_Pin_Output(DHT22_PORT, DHT22_PIN);
    HAL_GPIO_WritePin(DHT22_PORT, DHT22_PIN, GPIO_PIN_RESET);
    delay_us(1100);  // >1ms
    HAL_GPIO_WritePin(DHT22_PORT, DHT22_PIN, GPIO_PIN_SET);
    delay_us(30);
    Set_Pin_Input(DHT22_PORT, DHT22_PIN);
}

uint8_t DHT22_Check_Response(void) {
    uint8_t response = 0;
    delay_us(50);
    if (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN) == GPIO_PIN_RESET) {
        delay_us(70);
        if (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN) == GPIO_PIN_SET) {
            response = 1;
        }
        while (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN) == GPIO_PIN_SET);
    }
    return response;
}

uint8_t DHT22_Read_Byte(void) {
    uint8_t value = 0;
    for (int i = 0; i < 8; i++) {
        while (!HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN));
        delay_us(40);
        if (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN)) {
            value |= (1 << (7 - i));
        }
        while (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN));
    }
    return value;
}

void Read_DHT_Value(void *pvParameters) {
    uint8_t Rh_byte1, Rh_byte2, Temp_byte1, Temp_byte2, checksum;
    uint16_t RH, TEMP;
    SensorData_t data;
    DHT_Status_t status;

    while (1) {
        status = DHT_OK;

        if (osSemaphoreAcquire(dht11Semaphore, osWaitForever) != osOK) {
            status = DHT_ERROR_SEMAPHORE_TIMEOUT;
            printf("DHT11 semaphore timeout\r\n");
            osDelay(2000);
            continue;
        }

        osThreadSuspend(flame_task);
        osThreadSuspend(mq2_task);

        DHT22_Start();

        if (!DHT22_Check_Response()) {
            status = DHT_ERROR_NO_RESPONSE;
            printf("DHT22 no response\r\n");
        } else {
            Rh_byte1 = DHT22_Read_Byte();
            Rh_byte2 = DHT22_Read_Byte();
            Temp_byte1 = DHT22_Read_Byte();
            Temp_byte2 = DHT22_Read_Byte();
            checksum = DHT22_Read_Byte();

            uint8_t sum = Rh_byte1 + Rh_byte2 + Temp_byte1 + Temp_byte2;

            if (sum != checksum) {
                status = DHT_ERROR_CHECKSUM;
                printf("DHT22 checksum mismatch\r\n");
            } else {
                RH = (Rh_byte1 << 8) | Rh_byte2;
                TEMP = (Temp_byte1 << 8) | Temp_byte2;

                uint16_t temperature = TEMP / 10;
                uint16_t humidity = RH / 10;

                data.temp_val = temperature;
                data.humi_val = humidity;
                data.flags = temp_valid | humi_valid;

                osMessageQueuePut(sensorQueue, &data, 0, 0);

                memcpy(&data_to_test[13], &temperature, 1);
                memcpy(&data_to_test[14], &humidity, 1);
                memcpy(&Holding_Registers_Database[13], &temperature, 1);
                memcpy(&Holding_Registers_Database[14], &humidity, 1);
            }
        }

        osThreadResume(flame_task);
        osThreadResume(mq2_task);
        osSemaphoreRelease(dht11Semaphore);

        if (status != DHT_OK) {
            // Optional: set Modbus fault register or retry counter
        }

        osDelay(2000);
    }
}
