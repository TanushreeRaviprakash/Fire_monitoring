/**
 * @file cm4_dual_core_ipc.c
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

#include "cm4_dual_core_ipc.h"

/* =================================================================================================
 *   Private Macros
 * =================================================================================================
 */
#define CM4_IPC_PACKET_RECEIVE_FLAG  (1 << 0)
#define DEBUG_BUFFET_LENGTH           200

#define RECEIVE_PACKET_BUFFER_LENGTH 40
#define APPLICATION_UART_HANDLE huart1
/* =================================================================================================
 *   Private Data Types
 * =================================================================================================
 */

extern UART_HandleTypeDef huart1;

IPCC_States CDCI_ipcc_state = IPCC_IDLE;
IPCC_Packet_Struct CDCI_ipcc_packet;

uint8_t temp =25;
uint8_t hum  = 60;

char data_to_test[40];
extern uint8_t updated_time_date[40];

const osThreadAttr_t ipcc_data_packet_state_machine_task_attributes_cm4 = {
  .name = "IPCC Packet State Machine CM4",
  .stack_size = 1024,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t ipcc_data_packet_state_machine_task_id_cm4;
static void CDCI_Ipcc_Packet_State_Machine_Task_CM4( void *pvParameters );
void DEBUG_LOG(const char* format,...);
osEventFlagsId_t cm4_ipc_packet_receive_event_Flag_Id;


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

/* =================================================================================================
 *   Private Functions (static)
 * =================================================================================================
*/

/**
 * @brief void IPC_InitFunction(void) Task initialization function
 * @param void
 * @return None
 * @warning None
 */
void CDCI_Initialize_IPC(void)
{

   ipcc_data_packet_state_machine_task_id_cm4 =
		   osThreadNew(CDCI_Ipcc_Packet_State_Machine_Task_CM4, NULL,
				   &ipcc_data_packet_state_machine_task_attributes_cm4);
   if (ipcc_data_packet_state_machine_task_id_cm4 == NULL)
   {

   }

   cm4_ipc_packet_receive_event_Flag_Id = osEventFlagsNew(NULL);

   if(cm4_ipc_packet_receive_event_Flag_Id == NULL)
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

	if(SemMask == __HAL_HSEM_SEMID_TO_MASK(HSEM_ID_1))
	{
		HAL_HSEM_ActivateNotification(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_1));
		osEventFlagsSet(cm4_ipc_packet_receive_event_Flag_Id, CM4_IPC_PACKET_RECEIVE_FLAG);
	}

}


/**
  * @brief this Task Contains The state machine for IPCC Packet Handling.
  * @param  None.
  * @retval None.
  */
static void CDCI_Ipcc_Packet_State_Machine_Task_CM4( void *pvParameters )
{
	char receive_packet_buffer_cm4[RECEIVE_PACKET_BUFFER_LENGTH];


	while(1){
		/* Waiting for CM7 notifying before receiving the Data Packet */
		if ((CM4_IPC_PACKET_RECEIVE_FLAG &
				osEventFlagsWait(cm4_ipc_packet_receive_event_Flag_Id,
				CM4_IPC_PACKET_RECEIVE_FLAG, osFlagsWaitAny, osWaitForever)) ==
						CM4_IPC_PACKET_RECEIVE_FLAG)
		{
			osEventFlagsClear(cm4_ipc_packet_receive_event_Flag_Id,
					CM4_IPC_PACKET_RECEIVE_FLAG);

			memset(updated_time_date, 0x00, sizeof(updated_time_date));

			/* Receving the Packet From CM7 and restructuring to actual packet structure */
			IPC_Receive_Data_Buffer_From_CM7(updated_time_date,
					sizeof(updated_time_date));
			//UART_DEBUG_LOG("CM4 received data: %s\r\n", receive_packet_buffer_cm4);
			DEBUG_LOG("receive to cm4: %02d:%02d\n", updated_time_date[0], updated_time_date[1]);
			DEBUG_LOG("Received Date in cm4: %02d/%02d/%02d\n", updated_time_date[3], updated_time_date[2], updated_time_date[4]);
		}
//		 memcpy(&data_to_test[0], &temp, 1);
//		 memcpy(&data_to_test[1], &hum, 1);

		 if (IPC_Send_Data_Buffer_To_CM7(&data_to_test, sizeof(data_to_test)) == IPC_OK) {

			/* Notifying the CM4 core with Hardware Semaphore */
			HAL_HSEM_FastTake(HSEM_ID_2);
			HAL_HSEM_Release(HSEM_ID_2,0);
		 }
	}
}


/**
  * @brief this function is used to calculate/generate the 16bits CRC.
  * @param None.
  * @retval UINT16 16bits CRC.
  */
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
