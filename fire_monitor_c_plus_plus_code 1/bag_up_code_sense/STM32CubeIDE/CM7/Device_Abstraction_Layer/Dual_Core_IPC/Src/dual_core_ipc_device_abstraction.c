/**
 * @file dual_core_ipc_device_abstraction.c
 * @brief <TODO: This file contains the ipc Abstraction layer API call's>
 * @copyright Can be removed if not required
 *
* @addtogroup <TODO: Device Abstraction>
 * @bug Mention bugs if any
 * @{
 */
/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#ifndef DUAL_CORE_IPC_DEVICE_ABSTRACTION_H_
#include "dual_core_ipc_device_abstraction.h"
#endif
//#ifndef DEBUG_UTILS_H
//#include "debug_utils.h"
//#endif
//#include "message_buffer.h"
#include "MessageBufferAMP.h"
#include "task.h"
/* =================================================================================================
 *   Private Macros
 * =================================================================================================
 */
#define XBLOCKTIME  1000
//#define taskDISABLE_INTERRUPTS()    portDISABLE_INTERRUPTS()

/* =================================================================================================
 *   Private Data Types
 * =================================================================================================
 */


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

/* =================================================================================================
 *   Private Constants (static)
 * =================================================================================================
 */

/* =================================================================================================
 *   Extern Functions (use extern in .h)
 * =================================================================================================
 */
/** @} */


/* =================================================================================================
 *   Public Functions
 * =================================================================================================
 */
/**
 * @brief 	IPC_ErrorType_T IPC_Send_Data_Buffer_To_CM4(void * message_buff)
			This function is to send data from core 7 to core 4
 * @param  	void * message_buff
 * @retval 	IPC_OK             : The IPC operation was successful.
 * 			IPC_FAIL           : A failure occurred during the operation.
 * @warning None
 */
IPC_ErrorType_T IPC_Send_Data_Buffer_To_CM4(void * message_buff, size_t buffer_length)
{
	IPC_ErrorType_T ipc_response_t = IPC_FAIL;
	//const TickType_t xDelay = pdMS_TO_TICKS(1000);
	xCoreMessageBuffer_CM7_to_CM4 = xMessageBufferCreateStatic(mbaTASK_MESSAGE_BUFFER_SIZE,
			ucStorageBuffer_CM7_to_CM4 , &xStreamBufferStruct_CM7_to_CM4);
	configASSERT( xCoreMessageBuffer_CM7_to_CM4 );
	if (message_buff != NULL)
	{
		/*
			 Sends a discrete message to the message buffer.
		*/
		taskENTER_CRITICAL();

		xMessageBufferSend(xCoreMessageBuffer_CM7_to_CM4, (void *)message_buff, buffer_length, XBLOCKTIME);
		/*
			 Delay before repeating with a different and potentially different
			 length string.
		 */
		taskEXIT_CRITICAL();
		/*
			 reset the message buffer to its default value
		*/
		ipc_response_t = IPC_OK;
	}
	return ipc_response_t;
}

/**
 * @brief 	IPC_ErrorType_T IPC_Receive_Data_Buffer_From_CM4(void *cReceivedString, size_t data_size)
			This function is to receive data from core 4
 * @param  	void *cReceivedStrin
 * @param	size_t data_siz
 * @retval 	IPC_OK             : The IPC operation was successful.
 * 			IPC_FAIL           : A failure occurred during the operation.
 * @warning None
 */
IPC_ErrorType_T IPC_Receive_Data_Buffer_From_CM4(void *cReceivedString, size_t data_size)
{
	IPC_ErrorType_T ipc_response_t = IPC_OK;
	size_t xReceivedBytes;
	const TickType_t xDelay = pdMS_TO_TICKS(1000);
	if( xCoreMessageBuffer_CM4_to_CM7 == NULL )
	{
		ipc_response_t = IPC_FAIL;
	}
	/*
	  	  Receive message from core 7
	*/
	do
	{

	   xReceivedBytes = xMessageBufferReceive(xCoreMessageBuffer_CM4_to_CM7, cReceivedString, data_size, XBLOCKTIME);

	}while ( xReceivedBytes == 0 );
	vTaskDelay(xDelay);
	return ipc_response_t;
}

/* =================================================================================================
 *   Private Functions (static)
 * =================================================================================================
*/

