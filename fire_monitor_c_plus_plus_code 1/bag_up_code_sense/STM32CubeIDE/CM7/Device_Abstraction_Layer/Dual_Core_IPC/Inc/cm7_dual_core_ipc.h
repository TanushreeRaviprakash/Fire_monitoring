/**
 * @file cm7_dual_core_ipc.h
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




/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */

#define CRC16_POLYNOMIAL 0x1021

typedef enum
{
   IPCC_PASS = 0,
   IPCC_FAIL,
}IPCC_Status;


typedef enum
{
   IPCC_IDLE = 0,
   IPCC_PACKET_REQUEST,
   IPCC_PACKET_RECEIVE,
   IPCC_DATA_PACKET_RESPONSE,
   IPCC_WAIT,
   IPCC_DATA_REQEST_SHEDULE,
   IPCC_HOLD,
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
