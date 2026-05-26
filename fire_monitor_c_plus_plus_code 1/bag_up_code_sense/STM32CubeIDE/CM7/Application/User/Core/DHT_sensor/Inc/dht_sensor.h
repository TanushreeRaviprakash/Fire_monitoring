/*
* dht_sensor.h
*
*  Created on: Jul 10, 2025
*      Author: jsn
*/

#ifndef APPLICATION_USER_CORE_DHT_SENSOR_DHT_SENSOR_H_
#define APPLICATION_USER_CORE_DHT_SENSOR_DHT_SENSOR_H_

#ifndef MAIN_H
#include "main.h"
#endif
#ifndef DATATYPES_H
#include "datatype.h"
#endif

#define DHT22_PORT GPIOC
#define DHT22_PIN GPIO_PIN_6
extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart1;

void Dht_Sensor_Task();
void Read_DHT_Value(void *pvParameters);
uint8_t DHT22_Read_Byte(void);
uint8_t DHT22_Check_Response(void);
void DHT22_Start(void);
void Set_Pin_Input(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void Set_Pin_Output(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void delay_us(uint32_t us);
void DWT_Delay_us(uint32_t us);
void DWT_Delay_Init(void);
void DHT_Sensor_Init();
#endif /* APPLICATION_USER_CORE_DHT_SENSOR_DHT_SENSOR_H_ */
