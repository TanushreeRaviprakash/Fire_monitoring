/**
 * @file ipc_device_abstraction.h
* @brief <TODO: This file contains the IPC Abstraction layer API call's>
 * @copyright Can be removed if not required
 *
 * @addtogroup <TODO: Device Abstraction>
 * @bug Mention bugs if any
 * @{
 */
#ifndef DUAL_CORE_IPC_DEVICE_ABSTRACTION_H_
#define DUAL_CORE_IPC_DEVICE_ABSTRACTION_H_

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

/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */
typedef enum
{
   IPC_OK = 0,
   IPC_FAIL,
   IPC_INVALID_PARAMS,
}IPC_ErrorType_T;

/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */


/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */

/**
 * @brief 	IPC_ErrorType_T IPC_Send_Data_Buffer_To_CM7(void * message_buff)
			This function is to send data from core 4 to core 7
 * @param  	void * message_buff
 * @retval 	IPC_OK             : The IPC operation was successful.
 * 			IPC_FAIL           : A failure occurred during the operation.
 * @warning None
 */
IPC_ErrorType_T IPC_Send_Data_Buffer_To_CM7(void * message_buff, size_t buffer_length);

/**
 * @brief 	IPC_ErrorType_T IPC_Receive_Data_Buffer_From_CM7(void *cReceivedString, size_t data_size)
			This function is to receive data from core 7
 * @param  	void *cReceivedStrin
 * @param	size_t data_siz
 * @retval 	IPC_OK             : The IPC operation was successful.
 * 			IPC_FAIL           : A failure occurred during the operation.
 * @warning None
 */
IPC_ErrorType_T IPC_Receive_Data_Buffer_From_CM7(void *cReceivedString, size_t data_size);

#endif /* DUAL_CORE_IPC_DEVICE_ABSTRACTION_H_ */
/** @} */
