/**
 * @file cm7_dual_core_ipc.c
 * @brief <TODO: >
 * @copyright Can be removed if not required
 *
* @addtogroup <TODO: >
 * @bug Mention bugs if any
 * @{
 */
/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */

#ifndef CM7_DUAL_CORE_IPC_H_
#include "cm7_dual_core_ipc.h"
#endif

/* =================================================================================================
 *   Private Macros
 * =================================================================================================
 */
#define CM7_IPC_PACKET_RECEIVE_FLAG     (1 << 0)
#define CM7_IPC_CONFIG_PACKET_ACK_FLAG  (1 << 1)
#define DEBUG_BUFFET_LENGTH           200
#define IPCC_RECEIVE_PACKET_TIMEOUT 10000

#ifndef HSEM_ID_1
#define HSEM_ID_1 (1U) /* HW semaphore 1*/
#endif

#define RECEIVE_PACKET_BUFFER_LENGTH 40

#define APPLICATION_UART_HANDLE huart1


/* =================================================================================================
 *   Private Data Types
 * =================================================================================================
 */
const osThreadAttr_t ipcc_data_packet_state_machine_task_attributes_cm7 = {
  .name = "IPCC Packet State Machine CM7",
  .stack_size = 1024,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t ipcc_data_packet_state_machine_task_id_cm7;
osEventFlagsId_t cm7_ipc_packet_receive_event_Flag_Id;

IPCC_States CDCI_ipcc_state = IPCC_IDLE;
IPCC_Packet_Struct cm7_ipc_packet_structure;
IPCC_Packet_Struct CDCI_gui_widget_update_data;

uint16_t Screen_Saver_timeout_counter = 0;


int counter  = 0;
char receive_packet_buffer[RECEIVE_PACKET_BUFFER_LENGTH];
uint8_t time_date_buffer[RECEIVE_PACKET_BUFFER_LENGTH];
float lpg, co, smoke;
float temperature,humidity;
/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Variables (static)
 * =================================================================================================
 */

/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */
/* =================================================================================================
 *   Private Function Prototypes (static)
 * =================================================================================================
 */

//UINT16 CDCI_Generate_CRC(const UINT8 *crc_data, UINT16 crc_length);
static void CDCI_Ipcc_Packet_State_Machine_Task_CM7( void *pvParameters );
void DEBUG_LOG(const char* format,...);
/* =================================================================================================
 *   Private Constants (static)
 * =================================================================================================
 */

/* =================================================================================================
 *   Extern Functions (use extern in .h)
 * =================================================================================================
 */


/* =================================================================================================
 *   Public Functions
 * =================================================================================================
 */
/**
 * @brief void IPC_InitFunction(void) Task initialization function
 * @param void
 * @return None
 * @warning None
 */


/* =================================================================================================
 *   Private Functions (static)
 * =================================================================================================
*/

System_Config_Struct  CDCI_User_System_config_Data = {0};
/**
 * @brief void IPC_InitFunction(void) Task initialization function
 * @param void
 * @return None
 * @warning None
 */
void CDCI_Initialize_IPC(void)
{
	ipcc_data_packet_state_machine_task_id_cm7 =
		   osThreadNew(CDCI_Ipcc_Packet_State_Machine_Task_CM7,
				   NULL, &ipcc_data_packet_state_machine_task_attributes_cm7);
   if (ipcc_data_packet_state_machine_task_id_cm7 == NULL)
   {
	   /* Task Creation Failed */
   }

   cm7_ipc_packet_receive_event_Flag_Id = osEventFlagsNew(NULL);

   if(cm7_ipc_packet_receive_event_Flag_Id == NULL)
   {
	   /* Event Flag Creation Failed */
   }
}


/**
  * @brief this is a call back function for HSEM.
  * @param  SemMask: HSEM Number.
  * @retval None.
  */
void HAL_HSEM_FreeCallback(uint32_t SemMask)
{

	if(SemMask  == __HAL_HSEM_SEMID_TO_MASK(HSEM_ID_2))
	{
		HAL_HSEM_ActivateNotification(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_2));
		osEventFlagsSet(cm7_ipc_packet_receive_event_Flag_Id, CM7_IPC_PACKET_RECEIVE_FLAG);
	}
}


/**
  * @brief this Task Contains The state machine for IPCC Packet Handling.
  * @param  None.
  * @retval None.
  */
static void CDCI_Ipcc_Packet_State_Machine_Task_CM7( void *pvParameters )
{

   char data_to_test[] = "Data sent from CM7 TO CM4";
   while(1){

	   if(IPC_Send_Data_Buffer_To_CM4(&time_date_buffer, sizeof(time_date_buffer))
	   					   == IPC_OK)
	    {
		   memset(time_date_buffer, 0x00, sizeof(time_date_buffer));
		   counter++;
		   if (counter >= 100){
		 		  counter = 0;
		   }
		   //DEBUG_LOG(" data sent in cm 777\r\n");
		   /* Notifying the CM4 core with Hardware Semaphore */
		   HAL_HSEM_FastTake(HSEM_ID_1);
		   HAL_HSEM_Release(HSEM_ID_1,0);

	   	}
		/* Waiting for CM4 notifying before receiving the Data Packet */
		if ((CM7_IPC_PACKET_RECEIVE_FLAG &
				osEventFlagsWait(cm7_ipc_packet_receive_event_Flag_Id,
						CM7_IPC_PACKET_RECEIVE_FLAG, osFlagsWaitAny,
						IPCC_RECEIVE_PACKET_TIMEOUT)) == CM7_IPC_PACKET_RECEIVE_FLAG)
		{

			/* Resetting the Event Flag */
			osEventFlagsClear(cm7_ipc_packet_receive_event_Flag_Id,
					CM7_IPC_PACKET_RECEIVE_FLAG);

			memset(receive_packet_buffer, 0x00, sizeof(receive_packet_buffer));

			/* Receving the Packet From CM4 and restructuring to actual packet structure */
			IPC_Receive_Data_Buffer_From_CM4(receive_packet_buffer,
					sizeof(receive_packet_buffer));


		    memcpy(&lpg,   &receive_packet_buffer[1], sizeof(float));
		    memcpy(&co,   &receive_packet_buffer[5], sizeof(float));
		    memcpy(&smoke,   &receive_packet_buffer[9], sizeof(float));

			DEBUG_LOG("Data received in CM7: %u\r\n", receive_packet_buffer[0]);
			DEBUG_LOG("CM7 Display:LPG: %.3f ppm | CO: %.3f ppm | Smoke: %.3f ppm\r\n",lpg,co,smoke);
			DEBUG_LOG("CM7Temp: %d C, Humidity: %d %%\r\n", receive_packet_buffer[13],receive_packet_buffer[14]);
			uint8_t hours   = receive_packet_buffer[15];
			uint8_t minutes = receive_packet_buffer[16];
			uint8_t seconds = receive_packet_buffer[17];

			uint8_t weekday = receive_packet_buffer[18];
			uint8_t month   = receive_packet_buffer[19];
			uint8_t date    = receive_packet_buffer[20];
            uint8_t year    = receive_packet_buffer[21];
//            receive_packet_buffer[22]=0x00;




			const char* weekDays[8] = {
			    "", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
			};

			DEBUG_LOG("CM7 Time: %02d:%02d:%02d Date: %02d/%02d/20%02d , Day: %s\r\n",
			           hours, minutes, seconds,
			           date, month, year,
			           weekDays[weekday]);

		}
   }
}

///**
//  * @brief this function is used to calculate/generate the 16bits CRC.
//  * @param None.
//  * @retval UINT16 16bits CRC.
//  */
//UINT16 CDCI_Generate_CRC(const UINT8 *crc_data, UINT16 crc_length)
//{
//   UINT16 crc_var = 0xFFFF;
//   UINT16 crc_index_i = 0;
//   UINT16 crc_index_j = 0;
//
//   for(crc_index_i = 0; crc_index_i < crc_length; crc_index_i++)
//   {
//	   crc_var ^= crc_data[crc_index_i] << 8;
//	   for(crc_index_j = 0; crc_index_j < 8; crc_index_j++)
//	   {
//		   if(crc_var & 0x8000)
//		   {
//			   crc_var = (crc_var << 1) ^ CRC16_POLYNOMIAL;
//		   }
//		   else
//		   {
//			   crc_var <<= 1;
//		   }
//	   }
//   }
//   return crc_var;
//}


/**
  * @brief This function For Logging the Data(Testing Function).
  * @param None
  * @retval None
  */
void DEBUG_LOG(const char* format,...)
{
   static UINT8 debug_buff[DEBUG_BUFFET_LENGTH];
   va_list list_args;
   va_start(list_args,format);
   memset(debug_buff,0,sizeof(debug_buff));
   vsprintf((char *)debug_buff,format,list_args);

   /* waiting for Hardware semaphore to take before using common UART peripheral between
    * CM4 and CM7 */
   while(HAL_HSEM_FastTake(HSEM_ID_5) != HAL_OK);
   HAL_UART_Transmit(&APPLICATION_UART_HANDLE,(UINT8 *)debug_buff,
		                         strlen((char *)debug_buff),1000);
   HAL_HSEM_Release(HSEM_ID_5,0);
   /* releasing the Hardware semaphore once UART send Completes */

   va_end(list_args);
}

