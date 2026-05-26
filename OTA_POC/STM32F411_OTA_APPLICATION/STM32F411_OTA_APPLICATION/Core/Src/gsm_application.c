/**
 * @file gsm_application.c
 * @brief .
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	21-Jul-2023	. Added gsm_application.c file.
 * Rev:1.1					mwasimarfath	25-Jul-2023	Added gsm state machine.

 */

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#ifndef MAIN_H_
#include "main.h"
#endif

/* =================================================================================================
 *   Private Macros
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Data Types
 * =================================================================================================
 */
GSM_AppStruct_T GSM_APP_ST;
COPS_Response_T COPS_Parsed_Response;
static GSM_SMS_Data_T g_sms_struct;
CHAR payload[GSM_SMS_PAYLOAD_LEN];
CHAR sendersimnumber[16];
const char* AT_OK_RESPONCE         = "OK";
const char* AT_CPIN_READY_RESPONCE = "+CPIN: READY";
const char* AT_CREG_READ_RESPONCE  = "+CREG: 0,1";
const char* AT_CMD            = "AT\r\n";
const char* AT_CPIN_READ_CMD  = "AT+CPIN?\r\n";
const char* AT_CREG_READ_CMD  = "AT+CREG?\r\n";
const char* AT_COPS_READ_CMD  = "AT+COPS?\r\n";
const char* AT_COPS_WRITE_CMD = "AT+COPS=";

/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */
UINT16 GSM_timer_3_timeout_count = 0;

/* =================================================================================================
 *   Private Variables (static)
 * =================================================================================================
 */
CHAR GSM_Buff[ONE_KB];

/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Function Prototypes (static)
 * =================================================================================================
 */
static GSM_Comminication_Type_T GSM_NextState[MAX_GSM_STATE_QUEUE];
GSM_ResponceType_T GSM_Check_Response(const char* rsp_str);
GSM_ResponceType_T Parse_COPS_Response(const char* rsp_str);
void GSM_QUEUE_PRINT(void);
void GSM_Command(const char* format, ...);
UINT8 GSM_Get_Message_Count(const char* gsm_responce);
void GSM_SMS_Parser(const CHAR* gsm_responce, GSM_SMS_Data_T* g_struct_ptr);
void GSM_Process_Message(GSM_SMS_Data_T* g_sms_process_ptr);
void GSM_SendHex_Command(UINT8 h_cmmd);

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



/*
void GSM_Load_FTPQueue(void) {
   UINT8 g_load_cntr = 0;
   memset(GSM_NextState, 0, sizeof(GSM_NextState));
   GSM_NextState[g_load_cntr++] = GSM_AT;
}
*/


/**
  * @brief This function will be loop in main.c while loop(state machine), it changes the states
            according to the privious state.
  * @param  None.
  * @retval None.
  */
void GSM_App(void)
{
   static GSM_Comminication_Type_T GSM_State = GSM_OK;
   static UINT8 sms_count = 0;

   switch (GSM_State)
   {

   	   case GSM_OK:
   	   {
   		   APP_Serial_Debug("In GSM OK STATE \n");
   		   GSM_State = GSM_RESET;
   	   }
   	   break;

   	   case GSM_WAIT:
   	   {
   		   if (GSM_timer_3_timeout_count > GSM_APP_ST.WaitTime)
   		   {
   			   APP_Serial_Debug("GSM Wait state \n");
   			   GSM_State = GSM_APP_ST.PreviousState;
   		   }
   	   }
   	   break;

   	   case GSM_RESET:
   	   {
   		   if (GSM_APP_ST.SubState == 0)
   		   {
   			   HAL_GPIO_WritePin(GSM_GPIO_Port, GSM_RESET_Pin, GPIO_PIN_SET);
   			   GSM_APP_ST.WaitTime = 1;
   			   GSM_State = GSM_WAIT;
   			   GSM_APP_ST.NextState = GSM_AT;
   			   GSM_APP_ST.PreviousState = GSM_RESET;
   			   GSM_Reset_Timer();
   			   GSM_APP_ST.SubState = 1;
           }
   		   else if (GSM_APP_ST.SubState == 1)
   		   {
   			   HAL_GPIO_WritePin(GSM_GPIO_Port, GSM_RESET_Pin, GPIO_PIN_RESET);
   			   GSM_APP_ST.WaitTime = 15;
   			   GSM_State = GSM_WAIT;
   			   GSM_Reset_Timer();
   			   GSM_APP_ST.SubState = 2;
   		   }
   		   else if (GSM_APP_ST.SubState == 2)
   		   {
   			   GSM_State = GSM_APP_ST.NextState;
   			   GSM_APP_ST.SubState = 0;
   			   GSM_APP_ST.Cmd_Retry_Count = 0;
           }
           else
           {

           }
   	   }
   	   break;

   	   case GSM_AT:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_AT");
   				   GSM_Command(AT_CMD);
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_AT_CPIN;
   				   GSM_APP_ST.PreviousState = GSM_AT;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response(AT_OK_RESPONCE))
   				   {
   					   GSM_State = GSM_APP_ST.NextState;
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   APP_Serial_Debug("Response is OK for AT");
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_AT");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_AT command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_AT_CPIN:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_AT_CPIN");
   				   GSM_Command(AT_CPIN_READ_CMD);
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_START;
   				   GSM_APP_ST.PreviousState = GSM_AT_CPIN;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response(AT_CPIN_READY_RESPONCE))
   				   {
   					   APP_Serial_Debug("\n Going to start SMS sequence");
   					   GSM_State = GSM_APP_ST.NextState;
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_AT_CPIN");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_AT_CPIN command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_WAIT_TX_COMPLETE:
   	   {

   		   if ((GET_Uart_Tx_State(&huart1) == UART_TX_SUCESS) || (GSM_timer_3_timeout_count > GSM_APP_ST.WaitTime))
   		   {
   			   GSM_State = GSM_APP_ST.PreviousState;
   		   }
   	   }break;

   	   case GSM_SMS_START:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   memset(&g_sms_struct, 0, sizeof(g_sms_struct));
   				   APP_Serial_Debug("\n GSM_SMS_START");
   				   GSM_Command("AT+CMGF=1\r\n");
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_LIST;
   				   GSM_APP_ST.PreviousState = GSM_SMS_START;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   GSM_State = GSM_APP_ST.NextState;
   					   GSM_APP_ST.SubState = 0;
   					   APP_Serial_Debug("\n GSM_SMS_START RESPONCE OK");
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_START");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_START command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_LIST:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_LIST");
   				   GSM_Command("AT+CMGL=\"ALL\"\r\n");
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 20;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_READ;
   				   GSM_APP_ST.PreviousState = GSM_SMS_LIST;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("+CMGL:"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_LIST RESPONCE OK");
   					   GSM_State = GSM_APP_ST.NextState;
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   g_sms_struct.sms_number = GSM_Get_Message_Count((CHAR*)GSM_Rx_buff);
   					   APP_Serial_Debug("\n GSM_SMS_LIST SMS Count is :%d", sms_count);
   				   }
   				   else if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n NO MORE MESSAGES TO READ");
   					   GSM_State = GSM_AT;
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   if(OTA_Get_Data_U08(OTA_STATUS) == OTA_SET)
   					   {
   						   APP_Serial_Debug("\n System is Going To Restart For OTA Process");
   						   HAL_Delay(2000);
   						   NVIC_SystemReset();
   					   }
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_LIST");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_LIST command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_READ:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_READ");
   				   GSM_Command("AT+CMGR=%d\r\n", g_sms_struct.sms_number);
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_DELETE;
   				   GSM_APP_ST.PreviousState = GSM_SMS_READ;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_READ RESPONCE OK");
   					   GSM_SMS_Parser((const CHAR*)GSM_Rx_buff, &g_sms_struct);
   					   if (g_sms_struct.sms_type == SMS_VALID)
   					   {
   						   APP_Serial_Debug("\n Message is valid");
   						   GSM_Process_Message(&g_sms_struct);
   						   GSM_APP_ST.SubState = 0;
   						   GSM_State = GSM_SMS_WRITE_1;
   						   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   }
   					   else if (g_sms_struct.sms_type == SMS_CORREPTED)
   					   {
   						   APP_Serial_Debug("\n Message is correpted");
   						   GSM_APP_ST.SubState = 0;
   						   GSM_State = GSM_SMS_DELETE_CORREPT_MSGS;
   						   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   }
   					   else
   					   {
   						   APP_Serial_Debug("\n Message is Invalid going to delete");
   						   GSM_State = GSM_APP_ST.NextState;
   						   GSM_APP_ST.SubState = 0;
   						   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   }
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_READ command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_WRITE_1:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_WRITE_1");
   				   GSM_Command("AT+CSMP=17,167,0,0\r\n");
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_WRITE_2;
   				   GSM_APP_ST.PreviousState = GSM_SMS_WRITE_1;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_WRITE_1 RESPONCE OK");
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   GSM_State = GSM_APP_ST.NextState;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_WRITE_1");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_WRITE_1 command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_WRITE_2:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_WRITE_2");
   				   GSM_Command("AT+CSCA=\"+917010075009\"\r\n");
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_WRITE_3;
   				   GSM_APP_ST.PreviousState = GSM_SMS_WRITE_2;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_WRITE_2 RESPONCE OK");
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   GSM_State = GSM_APP_ST.NextState;
   					   //GSM_Reset_Timer();
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_WRITE_2");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_WRITE_2 command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_WRITE_3:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_WRITE_3");
   				   GSM_Command("AT+CSCS=\"GSM\"\r\n");
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_WRITE_4;
   				   GSM_APP_ST.PreviousState = GSM_SMS_WRITE_3;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_WRITE_3 RESPONCE OK");
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   GSM_State = GSM_APP_ST.NextState;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_WRITE_3");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_WRITE_3 command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_WRITE_4:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_WRITE_4");
   				   GSM_Command("AT+CMGS=\"%s\"\r\n", g_sms_struct.sms_rcv_simnumber);
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 10;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_WRITE_5;
   				   GSM_APP_ST.PreviousState = GSM_SMS_WRITE_4;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   APP_Serial_Debug("\n Attaching data in SMS :%s", g_sms_struct.sms_write_data);
   				   GSM_Command("%s\r\n", g_sms_struct.sms_write_data);
   				   GSM_State = GSM_WAIT;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_APP_ST.SubState = 2;
   			   }
   			   else if (GSM_APP_ST.SubState == 2)
   			   {
   				   GSM_State = GSM_APP_ST.NextState;
   				   GSM_APP_ST.SubState = 0;
   				   GSM_APP_ST.Cmd_Retry_Count = 0;
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_WRITE_4 command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_WRITE_5:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_WRITE_5 Terminating Command");
   				   GSM_SendHex_Command(0x1A);
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 10;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_DELETE;
   				   GSM_APP_ST.PreviousState = GSM_SMS_WRITE_5;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("+CMGS"))
   				   {
   					   APP_Serial_Debug("\n Message Sucessfully sent");
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   GSM_State = GSM_APP_ST.NextState;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_WRITE_5");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_WRITE_5 command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_DELETE:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_DELETE");
   				   GSM_Command("AT+CMGD=%d,0\r\n", g_sms_struct.sms_number);
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_START;
   				   GSM_APP_ST.PreviousState = GSM_SMS_DELETE;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_DELETE RESPONCE OK");
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   GSM_State = GSM_APP_ST.NextState;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_DELETE");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_DELETE command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   case GSM_SMS_DELETE_CORREPT_MSGS:
   	   {
   		   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
   		   {
   			   if (GSM_APP_ST.SubState == 0)
   			   {
   				   APP_Serial_Debug("\n GSM_SMS_DELETE_CORREPT_MSGS");
   				   GSM_Command("AT+CMGD=,4\r\n");
   				   GSM_APP_ST.SubState = 1;
   				   GSM_APP_ST.WaitTime = 6;
   				   GSM_Reset_Timer();
   				   GSM_APP_ST.NextState = GSM_SMS_START;
   				   GSM_APP_ST.PreviousState = GSM_SMS_DELETE_CORREPT_MSGS;
   				   GSM_State = GSM_WAIT;
   				   GSM_APP_ST.Cmd_Retry_Count++;
   			   }
   			   else if (GSM_APP_ST.SubState == 1)
   			   {
   				   if (GSM_Check_Response("OK"))
   				   {
   					   APP_Serial_Debug("\n GSM_SMS_DELETE_CORREPT_MSGS RESPONCE OK");
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.Cmd_Retry_Count = 0;
   					   GSM_State = GSM_APP_ST.NextState;
   				   }
   				   else
   				   {
   					   APP_Serial_Debug("Response Error GSM_SMS_DELETE_CORREPT_MSGS");
   					   GSM_Reset_Timer();
   					   GSM_APP_ST.SubState = 0;
   					   GSM_APP_ST.WaitTime = 6;
   					   GSM_State = GSM_WAIT;
   				   }
   			   }
   		   }
   		   else
   		   {
   			   APP_Serial_Debug("\n GSM_SMS_DELETE_CORREPT_MSGS command MAX tries Done No Responce from GSM Modem");
   			   GSM_APP_ST.SubState = 0;
   			   GSM_State = GSM_RESET;
   		   }
   	   }break;

   	   default:
   		   GSM_State = GSM_OK;
   		   break;
   }
}



/**
  * @brief This function is used to process the message data and take action according to the command.
  * @param g_sms_process_ptr: pointer to the message data structure.
  * @retval None
  */
void GSM_Process_Message(GSM_SMS_Data_T* g_sms_process_ptr)
{
   CHAR* sms_token[10];
   CHAR sms_array[100];

   if (strstr(g_sms_process_ptr->sms_payload, GSM_SET_OTA) != NULL)
   {
	   APP_Serial_Debug("\n SET OTA Command Sucess");
	   OTA_Set_Data_U08(OTA_SET, OTA_STATUS);
	   strcpy(g_sms_process_ptr->sms_write_data, "OTA FIRMWARE UPDATE STARTED");
	   APP_Serial_Debug("\n write data is : %s", g_sms_process_ptr->sms_write_data);
   }
   else if (strstr(g_sms_process_ptr->sms_payload, GSM_UNSET_OTA) != NULL)
   {
	   APP_Serial_Debug("\n UNSET OTA Command Sucess");
	   OTA_Set_Data_U08(OTA_UNSET, OTA_STATUS);
	   strcpy(g_sms_process_ptr->sms_write_data, "DISABLED OTA STATUS");
	   APP_Serial_Debug("\n write data is : %s", g_sms_process_ptr->sms_write_data);
   }
   else if (strstr(g_sms_process_ptr->sms_payload, GSM_GET_OTA) != NULL)
   {
	   APP_Serial_Debug("\n GET OTA Command Sucess");
	   strcpy(g_sms_process_ptr->sms_write_data, "GET OTA SUCESS");
   }
   else if (strstr(g_sms_process_ptr->sms_payload, GSM_SET_FTP) != NULL)
   {
	   APP_Serial_Debug("\n SET FTP Command Sucess");
	   tokenizer(sms_token, g_sms_process_ptr->sms_payload, " ");

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s", sms_token[3]);
	   OTA_Set_Data_char(sms_array, FTPSERVER_ADDR);

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s", sms_token[4]);
	   OTA_Set_Data_char(sms_array, FTPSERVER_UNAME);

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s", sms_token[5]);
	   OTA_Set_Data_char(sms_array, FTPSERVER_PSSD);

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s", sms_token[6]);
	   OTA_Set_Data_char(sms_array, FTP_FILEPATH);

	   strcpy(g_sms_process_ptr->sms_write_data, "FTP SET SUCESS");
   }
   else if (strstr(g_sms_process_ptr->sms_payload, GSM_GET_FTP) != NULL)
   {
	   APP_Serial_Debug("\n GET FTP Command Sucess");
	   memset(g_sms_process_ptr->sms_write_data, 0, sizeof(g_sms_process_ptr->sms_write_data));
	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s\n", OTA_Get_Data_Char(FTPSERVER_ADDR));
	   strcat(g_sms_process_ptr->sms_write_data, sms_array);

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s\n", OTA_Get_Data_Char(FTPSERVER_UNAME));
	   strcat(g_sms_process_ptr->sms_write_data, sms_array);

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s\n", OTA_Get_Data_Char(FTPSERVER_PSSD));
	   strcat(g_sms_process_ptr->sms_write_data, sms_array);

	   memset(sms_array, 0, sizeof(sms_array));
	   sprintf(sms_array, "%s\n", OTA_Get_Data_Char(FTP_FILEPATH));
	   strcat(g_sms_process_ptr->sms_write_data, sms_array);
   }
   else
   {
	   APP_Serial_Debug("\n Not A Valid Command");
	   strcpy(g_sms_process_ptr->sms_write_data, "NOT A VALID COMMAND");
   }
}

/**
  * @brief This function is used to parse the data from raw buffer verify message with pin and store it in message data structure.
  * @param gsm_responce: pointer to the raw gsm buffer
           g_struct_ptr: pointer to the message data structure
  * @retval None
  */
void GSM_SMS_Parser(const CHAR* gsm_responce, GSM_SMS_Data_T* g_struct_ptr)
{
   CHAR* g_str_ptr_1[15];
   CHAR* g_str_ptr_2[5];
   CHAR* g_str_ptr_3[5];
   CHAR* g_str_ptr_4[5];
   CHAR* g_str_ptr_5[5];
   CHAR g_array[GSM_SMS_PAYLOAD_LEN];
   tokenizer(g_str_ptr_1, (CHAR *)gsm_responce, "\"");
   tokenizer(g_str_ptr_2, g_str_ptr_1[6], ",");
   tokenizer(g_str_ptr_3, g_str_ptr_1[7], "\r");
   tokenizer(g_str_ptr_4, g_str_ptr_3[0], "\n");
   if (strlen(g_str_ptr_4[0]) > GSM_MAX_MSG_LEN)
   {
	   APP_Serial_Debug("\n Message length is more");
	   g_struct_ptr->sms_type = SMS_INVALID;
	   return;
   }
   else if (strlen(g_str_ptr_4[0]) < GSM_MIN_MSG_LEN)
   {
	   APP_Serial_Debug("\n Message correpted Deleting Entire message memory space");
	   g_struct_ptr->sms_type = SMS_CORREPTED;
	   return;
   }
   strcpy(g_array, g_str_ptr_4[0]);
   strcpy(g_struct_ptr->sms_rcv_simnumber, g_str_ptr_1[3]);
   strcpy(g_struct_ptr->sms_payload, g_array);
   tokenizer(g_str_ptr_5, g_array, " ");
   g_struct_ptr->sms_pin = atoi(g_str_ptr_5[0]);
   APP_Serial_Debug("\n g_struct_ptr->sms_rcv_simnumber : %s", g_struct_ptr->sms_rcv_simnumber);
   APP_Serial_Debug("\n g_struct_ptr->sms_payload : %s", g_struct_ptr->sms_payload);
   APP_Serial_Debug("\n g_struct_ptr->sms_pin : %d", g_struct_ptr->sms_pin);
   if (g_struct_ptr->sms_pin == GSM_SMS_PIN)
   {
	   g_struct_ptr->sms_type = SMS_VALID;
   }
   else
   {
	   g_struct_ptr->sms_type = SMS_INVALID;
   }
}

/**
  * @brief .
  * @param None
  * @retval None
  */
void GSM_QUEUE_PRINT(void)
{
   UINT8 l_inc_ctr = 0;
   for (l_inc_ctr = 0; l_inc_ctr < MAX_GSM_STATE_QUEUE; l_inc_ctr++)
   {
	   APP_Serial_Debug("(%2d) (MainQue %3d)", l_inc_ctr, GSM_NextState[l_inc_ctr]);
   }
}

/**
  * @brief this function reset the timer variable to 0.
  * @param None
  * @retval None
  */
void GSM_Reset_Timer(void)
{
   GSM_timer_3_timeout_count = 0;
}

/**
  * @brief This function is used to check the responce from the GSM.
  * @param rsp_str: gsm data received buffer address.
  * @retval GSM_ResponceType_T: Status of check responce .
  */
GSM_ResponceType_T GSM_Check_Response(const char* rsp_str)
{
   CHAR* g_status;
   g_status = strstr((char*)GSM_Rx_buff, rsp_str);  //add the buffer of uart rx buffer of gsm modem
   if (g_status)
   {
	   return GSM_PASS;
   }
   return GSM_FAIL;
}

/**
  * @brief This function is used to count the number of messages present in SIM Module.
  * @param None
  * @retval None
  */
UINT8 GSM_Get_Message_Count(const char* gsm_responce)
{
   APP_Serial_Debug("\n In GSM_Get_Message_Count ");
   UINT8 message_count = 0;
   const CHAR* m_token = "+CMGL:";
   const char* cmglptr = strstr(gsm_responce, m_token);
   while (cmglptr != NULL)
   {
	   message_count++;
	   cmglptr = strstr(cmglptr + 1, m_token);
   }
   message_count -= 1;
   return message_count;
}

/**
  * @brief This function is used as printf to send the data serial to serial terminal with UART1.
  * @param None
  * @retval None
  */
void GSM_Command(const char* format, ...)
{
   UINT8 dbuff[100];
   va_list args;
   va_start(args, format);
   vsprintf((CHAR*)dbuff, format, args);
   Reset_GSM_Rx();
   Reset_UART_Tx(&huart1);
   HAL_UART_Transmit_IT(&huart1, (UINT8*)dbuff, strlen((CINT8*)dbuff));
   HAL_Delay(50);
   va_end(args);
}

/**
  * @brief This function is used send the termination charecter to GSM modem.
  * @param UINT8 1byte value.
  * @retval None
  */
void GSM_SendHex_Command(UINT8 h_cmmd)
{
   Reset_GSM_Rx();
   Reset_UART_Tx(&huart1);
   HAL_UART_Transmit_IT(&huart1, &h_cmmd, 1);
   HAL_Delay(50);
}
