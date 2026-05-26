/*
* dht_sensor.c
*
*  Created on: Jul 10, 2025
*      Author: jsn
*/

#include "dht_sensor.h"
#include "stdio.h"
osThreadId_t dht_task;

const osThreadAttr_t dht_task_attributes = {
  .name = "DHT_task",
  .stack_size = 1024,
  .priority = (osPriority_t) osPriorityNormal1,
};

osMutexId_t dht_mutex;
const osMutexAttr_t dht_mutex_attributes = {
  .name = "dhtMutex"
};


void DHT_Sensor_Init()
{
    dht_mutex = osMutexNew(&dht_mutex_attributes);
    if (dht_mutex == NULL) {
        print_uart("Failed to create DHT mutex\r\n");
    }

    dht_task = osThreadNew(Read_DHT_Value, NULL, &dht_task_attributes);
}

void DWT_Init(void)
{
    // Enable TRC
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    // Reset the cycle counter
    DWT->CYCCNT = 0;

    // Enable the cycle counter
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}
//
//void delay_us(uint32_t us)
//{
//    uint32_t cycles = (HAL_RCC_GetHCLKFreq() / 1000000L) * us;
//    uint32_t start = DWT->CYCCNT;
//    while ((DWT->CYCCNT - start) < cycles);
//}


void delay_us(uint32_t us)
{
    uint32_t cycles_per_us = SystemCoreClock / 1000000;
    uint32_t start = DWT->CYCCNT;
    uint32_t delay_cycles = us * cycles_per_us;

    while ((DWT->CYCCNT - start) < delay_cycles);
}


//void delay_us(uint16_t us) {
//  __HAL_TIM_SET_COUNTER(&htim2, 0);
//  HAL_TIM_Base_Start(&htim2);
//  while (__HAL_TIM_GET_COUNTER(&htim2) < us);
//  HAL_TIM_Base_Stop(&htim2);
//}

//void delay_us(uint32_t us)
//{
//    // 1 us = 64 clock cycles at 64 MHz
//    // Each iteration of the loop below takes approximately 4 clock cycles
//    // So we need to loop us * (64 / 4) = us * 16 times
//    for (uint32_t i = 0; i < (us * 16); i++) {
//        __asm__("nop");  // No Operation - takes 1 clock cycle
//    }
//}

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
	delay_us(1100); // >1ms
	HAL_GPIO_WritePin(DHT22_PORT, DHT22_PIN, GPIO_PIN_SET);
	delay_us(30);
	Set_Pin_Input(DHT22_PORT, DHT22_PIN);
}

uint8_t DHT22_Check_Response(void) {
  uint8_t response = 0;
  delay_us(50);
  if ((HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN)) == 0) {
    delay_us(70);
    if (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN)) response = 1;
    while (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN));
  }
  return response;
}

uint8_t DHT22_Read_Byte(void) {
  uint8_t value = 0;
  for (int i = 0; i < 8; i++) {
    while (!HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN));  // Wait for high
    delay_us(40);
    if (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN)) {
      value |= (1 << (7 - i));
    }
    while (HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN));  // Wait for low
  }
  return value;
}

void print_uart(char *msg) {
  HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
}

void Read_DHT_Value(void *pvParameters){
	char dht_data_buffer[100];

	uint8_t Rh_byte1, Rh_byte2, Temp_byte1, Temp_byte2, checksum;
	uint16_t RH, TEMP;
	while(1){

	    if (osMutexAcquire(dht_mutex, osWaitForever) == osOK) {

			DHT22_Start();
			if (DHT22_Check_Response()) {
				Rh_byte1 = DHT22_Read_Byte();
				Rh_byte2 = DHT22_Read_Byte();
				Temp_byte1 = DHT22_Read_Byte();
				Temp_byte2 = DHT22_Read_Byte();
				checksum = DHT22_Read_Byte();

				uint8_t sum = Rh_byte1 + Rh_byte2 + Temp_byte1 + Temp_byte2;

				if (sum == checksum) {
					RH = (Rh_byte1 << 8) | Rh_byte2;
					TEMP = (Temp_byte1 << 8) | Temp_byte2;

					float temperature = TEMP / 10.0;
					float humidity = RH / 10.0;

					snprintf(dht_data_buffer, sizeof(dht_data_buffer), "Temp: %.1f C, Humidity: %.1f%%\r\n", temperature, humidity);
				} else {
					snprintf(dht_data_buffer, sizeof(dht_data_buffer), "Checksum error.\r\n");
				}
			} else {
				snprintf(dht_data_buffer, sizeof(dht_data_buffer), "Sensor not responding.\r\n");
			}

			print_uart(dht_data_buffer);
	        osMutexRelease(dht_mutex);  // 🔓 Unlock after done
	    }

	    osDelay(2000);

//	if (DHT22_Check_Response())
//	{
//		Rh_byte1 = DHT22_Read_Byte();
//		Rh_byte2 = DHT22_Read_Byte();
//		Temp_byte1 = DHT22_Read_Byte();
//		Temp_byte2 = DHT22_Read_Byte();
//		checksum = DHT22_Read_Byte();
//
//		uint8_t sum = Rh_byte1 + Rh_byte2 + Temp_byte1 + Temp_byte2;
//
//		if (sum == checksum) {
//			 RH = (Rh_byte1 << 8) | Rh_byte2;
//			 TEMP = (Temp_byte1 << 8) | Temp_byte2;
//
//			 uint8_t temperature = TEMP / 10;
//			 uint8_t humidity = RH / 10;
//
//			 snprintf(dht_data_buffer, sizeof(dht_data_buffer), "Temp: %d C, Humidity: %d %\r\n", temperature, humidity); // @suppress("Float formatting support")
//			}
//		else{
//			 snprintf(dht_data_buffer, sizeof(dht_data_buffer), "Checksum error.\r\n");
//			}
//		}
//	else {
//		snprintf(dht_data_buffer, sizeof(dht_data_buffer), "Sensor not responding.\r\n");
//	}
//
//	print_uart(dht_data_buffer);
//	osDelay(2000);
	}
}

void Dht_Sensor_Task(){
	dht_task = osThreadNew(Read_DHT_Value, NULL, &dht_task_attributes);

}
