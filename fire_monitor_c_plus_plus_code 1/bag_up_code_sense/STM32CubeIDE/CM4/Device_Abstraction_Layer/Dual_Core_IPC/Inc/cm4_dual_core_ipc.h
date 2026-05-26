/**
 * @file cm4_dual_core_ipc.h
* @brief <TODO: >
 * @copyright Can be removed if not required
 *
 * @addtogroup <TODO: Device Abstraction>
 * @bug Mention bugs if any
 * @{
 */
#ifndef CM7_DUAL_CORE_IPC_H_
#define CM7_DUAL_CORE_IPC_H_

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#ifndef MAIN_H
#include "main.h"
#endif
#ifndef DATATYPES_H
#include "datatype.h"
#endif
#ifndef IPC_DEVICE_ABSTRACTION_H
#include "dual_core_ipc_device_abstraction.h"
#endif
/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */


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


typedef struct
{
  uint8_t 	config_packet_opcode;
/* payload starts */
  uint8_t 	rtc_hour;
  uint8_t 	rtc_minutes;
  uint8_t 	rtc_seconds;
  uint8_t 	fan_speed_low;
  uint8_t 	fan_speed_medium;
  uint8_t 	fan_speed_high;
  uint8_t 	humidity_set;
  uint8_t 	temperature_mode_set;
  uint8_t 	temperature_units_set;
  uint8_t 	light_control_mode;
  uint8_t 	control_data;
  uint8_t   light_intensity_set;
  uint8_t   temperature_set;
  //uint32_t  dummy_byte;
}System_Config_Struct;

/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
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

#define SYSTEM_STATUS_LIGHT_OFF_MASK                     0x01

#define CRC16_POLYNOMIAL 0x1021

typedef enum
{
   IPCC_IDLE = 0,
   IPCC_PACKET_RECEIVE,
   IPCC_DATA_PACKET_RESPONSE,
   IPCC_CONFIGURATION_PACKET_PROCESS,
   IPCC_DEFAULT,
}IPCC_States;

typedef struct
{
	IPCC_States PreviousState;
	IPCC_States NextState;
    UINT8 SubState;
    UINT32 WaitTime;
}IPCC_State_Machine_Struct;


/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
/**
 * @brief void IPC_InitFunction(void) Task initialization function
 * @param void
 * @return None
 * @warning None
 */
void CDCI_Initialize_IPC(void);


#endif /* DUAL_CORE_IPC_TEST_APPLICATION_H_ */
/** @} */
