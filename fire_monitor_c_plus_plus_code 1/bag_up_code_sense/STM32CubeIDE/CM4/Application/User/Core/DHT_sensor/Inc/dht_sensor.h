///**
// ******************************************************************************
// * @file    dht_sensor.h
// * @brief   Header file for DHT22 temperature and humidity sensor driver
// *
// * @note    This file defines the function prototypes and constants used for
// *          interfacing the DHT22 sensor using STM32 HAL. The actual implementation
// *          resides in dht_sensor.c.
// *
// * @addtogroup Sensor_Drivers
// * @{
// ******************************************************************************
// */
//
//#ifndef APPLICATION_USER_CORE_DHT_SENSOR_DHT_SENSOR_H_
//#define APPLICATION_USER_CORE_DHT_SENSOR_DHT_SENSOR_H_
//
//
///* =================================================================================================
// *   Include Files
// * =================================================================================================
// */
//#ifndef MAIN_H
//#include "main.h"
//#endif
//#ifndef DATATYPES_H
//#include "datatype.h"
//#endif
//
//
///* =================================================================================================
// *   Macro Definitions
// * =================================================================================================
// */
//#define DHT22_PORT GPIOC
//#define DHT22_PIN GPIO_PIN_6
//#define DHT22_READ_INTERVAL_MS  2000U
//
//
///* =================================================================================================
// *   External Variables
// * =================================================================================================
// */
//extern UART_HandleTypeDef huart1;
//extern osMessageQueueId_t sensorQueue;
//extern char data_to_test[40];
//extern uint8_t Holding_Registers_Database[50];
//extern TIM_HandleTypeDef htim5;
//
//typedef enum {
//    DHT_OK = 0,
//    DHT_ERROR_NO_RESPONSE,
//    DHT_ERROR_CHECKSUM,
//    DHT_ERROR_SEMAPHORE_TIMEOUT,
//    DHT_ERROR_SEMAPHORE_CREATE,
//    DHT_ERROR_TASK_CREATE
//} DHT_Status_t;
//
//
///* =================================================================================================
// *   Public Function Prototypes
// * =================================================================================================
// */
//DHT_Status_t Dht_Sensor_Task();
//void Read_DHT_Value(void *pvParameters);
//uint8_t DHT22_Read_Byte(void);
//uint8_t DHT22_Check_Response(void);
//void DHT22_Start(void);
//void Set_Pin_Input(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
//void Set_Pin_Output(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
//void delay_us(uint16_t us);
//void DWT_Delay_us(uint32_t us);
//void DWT_Delay_Init(void);
//void print_uart(char *msg);
//#endif /* APPLICATION_USER_CORE_DHT_SENSOR_DHT_SENSOR_H_ */
