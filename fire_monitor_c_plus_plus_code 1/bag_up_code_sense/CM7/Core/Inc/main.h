/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32h747i_discovery_qspi.h"
#include "stm32h747i_discovery_sdram.h"
#include "stm32h747i_discovery_bus.h"
#include "stm32h747i_discovery_errno.h"
#include "../Components/otm8009a/otm8009a.h"
#include <stdbool.h>
//#include <TouchGFXGeneratedHAL.hpp>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);
void MX_USART1_UART_Init(void);

/* USER CODE BEGIN EFP */
extern int32_t DSI_IO_Write(uint16_t ChannelNbr, uint16_t Reg, uint8_t *pData, uint16_t Size);
extern int32_t DSI_IO_Read(uint16_t ChannelNbr, uint16_t Reg, uint8_t *pData, uint16_t Size);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LCD_BL_Pin GPIO_PIN_12
#define LCD_BL_GPIO_Port GPIOJ
#define LCD_RESET_Pin GPIO_PIN_3
#define LCD_RESET_GPIO_Port GPIOG
#define MCU_ACTIVE_Pin GPIO_PIN_8
#define MCU_ACTIVE_GPIO_Port GPIOF
#define FRAME_RATE_Pin GPIO_PIN_9
#define FRAME_RATE_GPIO_Port GPIOJ
#define RENDER_TIME_Pin GPIO_PIN_8
#define RENDER_TIME_GPIO_Port GPIOJ
#define VSYNC_FREQ_Pin GPIO_PIN_3
#define VSYNC_FREQ_GPIO_Port GPIOJ

/* USER CODE BEGIN Private defines */



#ifndef HSEM_ID_1
#define HSEM_ID_1 (1) /* HW semaphore 1*/
#endif

#ifndef HSEM_ID_2
#define HSEM_ID_2 (2) /* HW semaphore 2*/
#endif

#ifndef HSEM_ID_4
#define HSEM_ID_4 (4) /* HW semaphore 4*/
#endif

#ifndef HSEM_ID_5
#define HSEM_ID_5 (5) /* HW semaphore 5*/
#endif


typedef struct
{
  uint8_t 	config_packet_opcode;
/* payload starts */
  uint8_t 	rtc_date;
  uint8_t 	rtc_month;
  uint8_t 	rtc_year;
  uint8_t 	rtc_hour;
  uint8_t 	rtc_minutes;
  uint8_t 	rtc_seconds;
  uint8_t 	fan_speed_low;
  uint8_t 	fan_speed_medium;
  uint8_t 	fan_speed_high;
  uint8_t 	humidity_set;
  uint8_t 	temperature_mode_set;
  //uint8_t 	temperature_units_set;
  uint8_t 	light_control_mode;
  uint8_t 	control_data;
  uint8_t   light_intensity_set;
  uint8_t   temperature_set;
  //uint32_t  dummy_byte;
}System_Config_Struct;


typedef struct
{
  uint8_t 	ipcc_packet_command;
  uint8_t 	ipcc_packet_opcode;
/* payload starts */
  uint8_t  	current_humidity_data;
  uint8_t 	pir_sensor_data;
  uint8_t 	rtc_year;
  uint8_t 	rtc_month;
  uint8_t 	rtc_date;
  uint8_t 	rtc_hour;
  uint8_t 	rtc_minutes;
  uint8_t 	rtc_seconds;
  uint8_t 	fan_speed_low;
  uint8_t 	fan_speed_medium;
  uint8_t 	fan_speed_high;
  uint8_t 	humidity_set;
  uint8_t 	temperature_mode_set;
  //uint8_t 	temperature_units_set;
  uint8_t 	light_control_mode;
  uint8_t 	control_data;
  uint16_t  current_light_intensity_data;
  float     current_temperature_data;
  float     temperature_set;
  uint8_t   system_status;
  /*payload ends*/
  uint16_t 	ipcc_packet_crc;
}IPCC_Packet_Struct;

#define IPCC_PACKET_SIZE  (sizeof(IPCC_Packet_Struct))

/* IPCC Packet Commands */
#define IPCC_DATA_PACKET_REQUEST_COMMAND   				0x11
#define IPCC_DATA_PACKET_RESPONSE_COMMAND  				0x12
#define IPCC_PARAMS_CONFIG_COMMAND         			    0x13

/* IPCC Packet Opcodes */
#define IPCC_TEMPERATURE_HUMIDITY_CONFIG_OPCODE   		0X51
#define IPCC_LIGHT_INTENSITY_CONFIG_OPCODE       	    0X52
#define IPCC_FAN_SPEED_CONFIG_OPCODE             		0X53
#define IPCC_CONTROL_SIGNAL_OPCODE                      0X54
#define IPCC_RTC_CLOCK_CONFIG_OPCODE                    0X55

/* IPCC Packet Error Codes */
#define IPCC_TEMPERATURE_HUMIDITY_SENSOR_RESPONSE_FAIL  0x01
#define IPCC_LIGHT_INTENSITY_SENSOR_RESPONSE_FAIL       0x02
#define IPCC_LIGHT_PIR_RESPONSE_FAIL                    0x02
#define IPCC_PACKET_CRC_FAILED                          0x04


#define TEMPERATURE_MODE_COOL             				 0x2A
#define TEMPERATURE_MODE_HEAT              				 0x2B
#define TEMPERATURE_MODE_AUTO              				 0x2C
#define TEMPERATURE_MODE_OFF               				 0x2D


#define SYSTEM_STATUS_LIGHT_OFF_MASK                     0x01

#define LIGHT_CONTROL_AUTOMATIC              1
#define LIGHT_CONTROL_MANUAL                 2
#define LIGHT_CONTROL_SHEDULE_BASE           3

typedef struct
{
	bool temperature_centigrade_or_fahrenheit;
	uint8_t climate_mode;
	bool light_status_on_or_off;
	bool ac_status_on_or_off;
	bool fan_status_on_or_off;
	uint8_t light_mode;
}gui_screen_interface;

extern int counter;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
