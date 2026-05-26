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
#define MAX_RESET_TRIES 7
#define COPS_PARSE 4
/* =================================================================================================
 *   Private Data Types
 * =================================================================================================
 */
GSM_AppStruct_T GSM_APP_ST;
GSM_CSQ_Response_T GSM_CSQ_Parsed_Response;

/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */
UINT16 GSM_timer_3_timeout_count = 0;

/* =================================================================================================
 *   Private Variables (static)
 * =================================================================================================
 */

UINT8 GSM_Temp_Buff[100];
CHAR GSM_Buff[100];
UINT8 TEMP_GSM_ARRAY[TWO_KB];
UINT32 GSM_ota_fw_size = 0;
//UINT32 GSM_AppFlash_Address = APPLICATION_FW_START_ADDR;
//UINT32 GSM_App_fw_rec_filesize = 0;
UINT32 GSM_App_FileVersion = 0;
GSM_FTPmeta_data_T GSM_metadata_ftpserver;
UINT8 GSM_ftp_temp_buff[ONE_KB];


/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Function Prototypes (static)
 * =================================================================================================
 */
//static GSM_Comminication_Type_T GSM_NextState[MAX_GSM_STATE_QUEUE];
GSM_ResponceType_T GSM_Check_Response(const char* rsp_str);
GSM_ResponceType_T extractSignalInfo(const char* response);
void GSM_QUEUE_PRINT(void);
void GSM_Command(const char* format, ...);
void GSM_Reset();
void GSM_FTP_Parser(const CHAR* gsm_responce);
UINT8 GSM_Find_Data_index(const UINT8* gsm_ftp_data);
void GSM_Reset_FTP_global_var(void);
GSM_ResponceType_T GSM_OTA_File_Parser(const CHAR* gsm_file_parse);
UINT8 GSM_Get_signal_Mode(UINT8 g_network_mode);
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
void GSM_Load_FTPQueue(void)
{
  UINT8 g_load_cntr = 0;
  memset(GSM_NextState, 0, sizeof(GSM_NextState));
  GSM_NextState[g_load_cntr++] = GSM_AT;
  //GSM_NextState[g_load_cntr++] = GSM_SETGPRS;
  //GSM_NextState[g_load_cntr] = GSM_FTP_OTA;
}
*/

/**
  * @brief This function will be loop in main.c while loop(state machine), it changes the states
            of GSM according to the privious and Next state.
  * @param  None.
  * @retval None.
  */
void GSM_App(void)
{
   static GSM_Comminication_Type_T GSM_State = GSM_OK;
   static UINT8 max_wait_count = 0;
   static CHAR* temp_token[10];
   static CHAR* token_str[15];
   static UINT16 temp_count = 0;
   static UINT8 data_index = 0;

   switch (GSM_State)
   {
       case GSM_OK:
       {
    	   APP_Serial_Debug("In GSM OK STATE \n ");
    	   GSM_State = GSM_RESET;//GSM_AT;
       }break;

       case GSM_WAIT:
       {
    	   if (GSM_timer_3_timeout_count > GSM_APP_ST.WaitTime)
    	   {
    		   //APP_Serial_Debug("GSM Wait state \n");
    		   GSM_State = GSM_APP_ST.PreviousState;
    	   }
       }break;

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
    			   APP_Serial_Debug("GSM_AT \n");
    			   GSM_Command("AT\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CPIN;
    			   GSM_APP_ST.PreviousState = GSM_AT;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for AT\n");
    				   LED_reset_ALL_States();
    				   LED_Global_Flag.FLAG_GSM_OK = true;
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CPIN:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CPIN \n");
    			   GSM_Command("AT+CPIN?\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CREG;
    			   GSM_APP_ST.PreviousState = GSM_AT_CPIN;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CPIN: READY"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK AT_CPIN\n");
    				   LED_reset_ALL_States();
    				   LED_Global_Flag.FLAG_GSM_OK = true;
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CPIN command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_SIM_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CREG:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CREG \n");
    			   GSM_Command("AT+CREG?\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CSQ;
    			   GSM_APP_ST.PreviousState = GSM_AT_CREG;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CREG: 0,1"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for AT_CREG\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CREG command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CSQ:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CSQ \n");
    			   GSM_Command("AT+CSQ\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CNMP;
    			   GSM_APP_ST.PreviousState = GSM_AT_CSQ;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    			   memset(&GSM_CSQ_Parsed_Response,0,sizeof(GSM_CSQ_Parsed_Response));
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (extractSignalInfo((char*)GSM_Rx_buff))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for AT_CSQ\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CSQ command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CNMP:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CNMP \n");
    			   GSM_Command("AT+CNMP=2\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CNSMOD;
    			   GSM_APP_ST.PreviousState = GSM_AT_CNMP;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for AT_CNMP\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CNMP command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CNSMOD:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CNSMOD \n");
    			   GSM_Command("AT+CNSMOD?\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_COPS_READ;
    			   GSM_APP_ST.PreviousState = GSM_AT_CNSMOD;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CNSMOD:"))
    			   {
    				   memset(temp_token,0,sizeof(temp_token));
    				   tokenizer(temp_token,(CHAR*)GSM_Rx_buff,",");
    				   GSM_CSQ_Parsed_Response.signalStrength = ((GSM_CSQ_Parsed_Response.signalStrength/3.1)\
    						   *10.0);
    				   GSM_CSQ_Parsed_Response.network_mode = GSM_Get_signal_Mode(atoi(temp_token[1]));
    				   APP_Serial_Debug("\n Network %dG/%d%%",GSM_CSQ_Parsed_Response.network_mode,
    						   GSM_CSQ_Parsed_Response.signalStrength);
    				   if((GSM_CSQ_Parsed_Response.network_mode >= 3) && (GSM_CSQ_Parsed_Response.signalStrength > 50))
    				   {
    					   APP_Serial_Debug("\n Network is good");
    					   GSM_State = GSM_APP_ST.NextState;
    					   GSM_APP_ST.SubState = 0;
    					   GSM_APP_ST.Cmd_Retry_Count = 0;
    					   APP_Serial_Debug("Response is OK for AT_CNSMOD\n");
    				   }
    				   else
    				   {
    					   APP_Serial_Debug("\n Bad Network");
    					   GSM_APP_ST.SubState = 0;
    					   LED_reset_ALL_States();
    					   GSM_State = GSM_WAIT;
    					   GSM_APP_ST.WaitTime = 25;
    					   GSM_Reset_Timer();
    					   LED_Global_Flag.FLAG_GSM_NETWORK = true;
    				   }
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CNSMOD command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_COPS_READ:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_COPS_READ \n");
    			   GSM_Command("AT+COPS?\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 3;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CGATT;
    			   GSM_APP_ST.PreviousState = GSM_AT_COPS_READ;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+COPS:"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for AT_COPS_READ\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    		   else
    		   {
    			   APP_Serial_Debug("\n GSM_AT_COPS_READ command MAX tries Done No Responce from GSM Modem");
    			   GSM_APP_ST.SubState = 0;
    			   GSM_State = GSM_RESET;
    			   LED_reset_ALL_States();
    			   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    		   }
    	   }break;

       case GSM_AT_CGATT:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CGATT \n");
    			   GSM_Command("AT+CGATT=1\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CGACT;
    			   GSM_APP_ST.PreviousState = GSM_AT_CGATT;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for AT_CGATT\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CGATT command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CGACT:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CGACT \n");
    			   GSM_Command("AT+CGACT?\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_SERVER_ADDR;
    			   GSM_APP_ST.PreviousState = GSM_AT_CGACT;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CGACT: 1"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK forAT_CGACT\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.NextState = GSM_AT_CGACT_2;

    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CGACT command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_AT_CGACT_2:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("GSM_AT_CGACT_2 \n");
    			   GSM_Command("AT+CGACT=1,1\r\n");
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_AT_CGACT;
    			   GSM_APP_ST.PreviousState = GSM_AT_CGACT_2;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   //GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for GSM_AT_CGACT_2\n");
    			   }
    			   else
    			   {
    				   GSM_APP_ST.SubState = 0;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_AT_CGACT_2 command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_SERVER_ADDR:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_SERVER_ADDR");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"%s",OTA_Get_Data_Char(FTPSERVER_ADDR));
    			   APP_Serial_Debug("\n GSM FTP Addr: %s",GSM_Buff);
    			   GSM_Command("AT+CFTPSERV=\"%s\"\r\n",GSM_Buff);
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_SERVER_PORT;
    			   GSM_APP_ST.PreviousState = GSM_FTP_SERVER_ADDR;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_Reset_FTP_global_var();
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for GSM_FTP_SERVER_ADDR\n");
    			   }
    			   else
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_SERVER_ADDR\n");
    				   GSM_Reset_Timer();
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.WaitTime = 6;
    				   GSM_State = GSM_WAIT;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_SERVER_ADDR command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_SERVER_PORT:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_SERVER_PORT");
    			   UINT8 gsm_port = 0;
    			   gsm_port = OTA_Get_Data_U08(OTA_FTP_PORT);
    			   APP_Serial_Debug("\n GSM FTP port: %d",gsm_port);
    			   GSM_Command("AT+CFTPPORT=%d\r\n", gsm_port);
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_SERVER_UNAME;
    			   GSM_APP_ST.PreviousState = GSM_FTP_SERVER_PORT;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for GSM_FTP_SERVER_PORT\n");
    			   }
    			   else
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_SERVER_PORT\n");
    				   GSM_Reset_Timer();
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.WaitTime = 6;
    				   GSM_State = GSM_WAIT;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n AT command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_SERVER_UNAME:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_SERVER_UNAME");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"%s",OTA_Get_Data_Char(FTPSERVER_UNAME));
    			   APP_Serial_Debug("\n GSM FTP uname: %s",GSM_Buff);
    			   GSM_Command("AT+CFTPUN=\"%s\"\r\n", GSM_Buff);
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_SERVER_PSSWD;
    			   GSM_APP_ST.PreviousState = GSM_FTP_SERVER_UNAME;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for GSM_FTP_SERVER_UNAME\n");
    			   }
    			   else
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_SERVER_UNAME\n");
    				   GSM_Reset_Timer();
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.WaitTime = 6;
    				   GSM_State = GSM_WAIT;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_SERVER_UNAME command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_SERVER_PSSWD:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_SERVER_PSSWD");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"%s",OTA_Get_Data_Char(FTPSERVER_PSSD));
    			   APP_Serial_Debug("\n GSM FTP pssd: %s",GSM_Buff);
    			   GSM_Command("AT+CFTPPW=\"%s\"\r\n", GSM_Buff);
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_GET_LIST;
    			   GSM_APP_ST.PreviousState = GSM_FTP_SERVER_PSSWD;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("OK"))
    			   {
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for GSM_FTP_SERVER_PSSWD\n");
    			   }
    			   else
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_SERVER_PSSWD\n");
    				   GSM_Reset_Timer();
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.WaitTime = 6;
    				   GSM_State = GSM_WAIT;
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_SERVER_PSSWD command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_GET_LIST:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_GET_LIST");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"%s",OTA_Get_Data_Char(FTP_FILEPATH));
    			   APP_Serial_Debug("\n GSM FTP path: %s",GSM_Buff);
    			   GSM_Command("AT+CFTPLIST=\"%s\"\r\n", GSM_Buff);
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 6;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_GETFILE;
    			   GSM_APP_ST.PreviousState = GSM_FTP_GET_LIST;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    			   max_wait_count = 0;
    			   //memset(&GSM_metadata_ftpserver,0,sizeof(GSM_metadata_ftpserver));
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CFTPLIST: DATA"))
    			   {
    				   APP_Serial_Debug("\n Received the FTP List Data");
    				   if(GSM_OTA_File_Parser((const CHAR*)GSM_Rx_buff) == GSM_PASS)
    				   {
    					   // EFM_Application_Erase(GSM_metadata_ftpserver.ftp_app_file_size);
    					   GSM_State = GSM_APP_ST.NextState;
    					   GSM_APP_ST.SubState = 0;
    					   GSM_APP_ST.Cmd_Retry_Count = 0;
    					   APP_Serial_Debug("Response is OK for GSM_FTP_GET_LIST\n");
    				   }
    				   else
    				   {
    					   APP_Serial_Debug("\n No Application File Available in Server");
    					   GSM_APP_ST.WaitTime = 100;
    					   GSM_APP_ST.SubState = 2;
    					   GSM_State = GSM_WAIT;
    					   GSM_Reset_Timer();
    					   LED_reset_ALL_States();
    					   LED_Global_Flag.FLAG_GSM_FTP_FILE = true;
    				   }

    			   }
    			   else if(max_wait_count > 14)
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_GET_LIST\n");
    				   GSM_APP_ST.SubState = 0;
    				   LED_reset_ALL_States();
    				   LED_Global_Flag.FLAG_GSM_FTP_FILE = true;
    			   }
    			   else
    			   {
    				   max_wait_count++;
    				   GSM_APP_ST.WaitTime = 2;
    				   GSM_State = GSM_WAIT;
    				   GSM_Reset_Timer();
    			   }
    		   }
    		   else if(GSM_APP_ST.SubState == 2)
    		   {
    			   GSM_APP_ST.SubState = 0;
    			   GSM_State = GSM_RESET;
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_GET_LIST command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_GETFILE:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_GETFILE");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"/%s",OTA_Get_Data_Char(FTP_FILEPATH));
    			   CHAR temp_b[100];
    			   memset(temp_b,0,sizeof(temp_b));

    			   if(GSM_metadata_ftpserver.FTP_KEY_FILE == true)
    			   {
    				   sprintf(temp_b,"%s.txt", "OTA_KEY");
    				   GSM_APP_ST.WaitTime = 10;
    			   }
    			   else if(GSM_metadata_ftpserver.FTP_APP_FILE == true)
    			   {
    				   sprintf(temp_b,"%s%06lu.bin",APP_FIRMWARE_FILE_PRIFIX, GSM_App_FileVersion);
    				   GSM_APP_ST.WaitTime = 30;
    			   }
    			   else
    			   {
    				   APP_Serial_Debug("\n No File selected");
    			   }


    			   APP_Serial_Debug("\n temp_b: %s , path is : %s",temp_b,GSM_Buff);
    			   GSM_Command("AT+CFTPGET=\"%s/%s\",0,1\r\n",GSM_Buff,temp_b);
    			   GSM_APP_ST.SubState = 1;
    			   //GSM_APP_ST.WaitTime = 30;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_GETFILE_SIZE;
    			   GSM_APP_ST.PreviousState = GSM_FTP_GETFILE;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    			   max_wait_count = 0;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CFTP: RECV EVENT"))
    			   {
    				   APP_Serial_Debug("\n File Available in server Going to get file");
    				   GSM_State = GSM_APP_ST.NextState;
    				   GSM_APP_ST.SubState = 0;
    				   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   APP_Serial_Debug("Response is OK for GSM_FTP_GETFILE\n");
    			   }
    			   else if(max_wait_count > 14)
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_GETFILE\n");
    				   GSM_APP_ST.SubState = 0;
    			   }
    			   else
    			   {
    				   max_wait_count++;
    				   GSM_APP_ST.WaitTime = 2;
    				   GSM_State = GSM_WAIT;
    				   GSM_Reset_Timer();
    			   }
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_GETFILE command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_GETFILE_SIZE:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   APP_Serial_Debug("\n GSM_FTP_GETFILE_SIZE");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"%s",OTA_Get_Data_Char(FTP_FILEPATH));
    			   GSM_Command("AT+CFTPCACHERD?\r\n", GSM_Buff);
    			   GSM_APP_ST.SubState = 1;

    			   if(GSM_metadata_ftpserver.FTP_KEY_FILE == true)
    			   {
    				   GSM_APP_ST.WaitTime = 10;
    			   }
    			   else if(GSM_metadata_ftpserver.FTP_APP_FILE == true)
    			   {
    				   GSM_APP_ST.WaitTime = 30;
    			   }
    			   else
    			   {
    				   APP_Serial_Debug("\n No File selected");
    			   }
    			   //GSM_APP_ST.WaitTime = 30;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_GETDATA;
    			   GSM_APP_ST.PreviousState = GSM_FTP_GETFILE_SIZE;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    			   max_wait_count = 0;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CFTPCACHERD:"))
    			   {
    				   APP_Serial_Debug("\n AT+ CFTPCACHERD sucess getting file size");
    				   GSM_APP_ST.SubState = 2;
    			   }
    			   else if(max_wait_count > 14)
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_GETFILE_SIZE\n");
    				   GSM_APP_ST.SubState = 0;
    			   }
    			   else
    			   {
    				   max_wait_count++;
    				   GSM_APP_ST.WaitTime = 2;
    				   GSM_State = GSM_WAIT;
    				   GSM_Reset_Timer();
    			   }
    		   }
    		   else if (GSM_APP_ST.SubState == 2)
    		   {
    			   GSM_FTP_Parser((const CHAR*)GSM_Rx_buff);
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.SubState = 0;
    			   GSM_State = GSM_APP_ST.NextState;
    			   GSM_APP_ST.Cmd_Retry_Count = 0;
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_GETFILE_SIZE command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       case GSM_FTP_GETDATA:
       {
    	   if (GSM_APP_ST.Cmd_Retry_Count < GSM_MAX_RETRIES)
    	   {
    		   if (GSM_APP_ST.SubState == 0)
    		   {
    			   //APP_Serial_Debug("\n GSM_FTP_GETDATA");
    			   memset(GSM_Buff,0,sizeof(GSM_Buff));
    			   sprintf(GSM_Buff,"%s",OTA_Get_Data_Char(FTP_FILEPATH));
    			   GSM_Command("AT+CFTPCACHERD\r\n", GSM_Buff);
    			   GSM_APP_ST.SubState = 1;
    			   GSM_APP_ST.WaitTime = 4;
    			   GSM_Reset_Timer();
    			   GSM_APP_ST.NextState = GSM_FTP_GETDATA;
    			   GSM_APP_ST.PreviousState = GSM_FTP_GETDATA;
    			   GSM_State = GSM_WAIT;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    			   max_wait_count = 0;
    		   }
    		   else if (GSM_APP_ST.SubState == 1)
    		   {
    			   if (GSM_Check_Response("+CFTPGET: DATA,"))
    			   {
    				   if(GSM_metadata_ftpserver.FTP_KEY_FILE == true)
    				   {
    					   memset(GSM_ftp_temp_buff,0,sizeof(GSM_ftp_temp_buff));
    					   memcpy(GSM_ftp_temp_buff,GSM_Rx_buff,200);
    					   //tokenizer(token_str, (CHAR *)GSM_Rx_buff, ",");
    					   tokenizer(token_str, (CHAR *)GSM_ftp_temp_buff, ",");
    					   temp_count = atoi(token_str[1]);
    					   APP_Serial_Debug("\n Temp count is :%d",temp_count);
    					   data_index = GSM_Find_Data_index((const UINT8*)GSM_Rx_buff);
    					   memset(TEMP_GSM_ARRAY, 0, sizeof(TEMP_GSM_ARRAY));
    					   memcpy(TEMP_GSM_ARRAY, &GSM_Rx_buff[data_index], temp_count);
    					   if(GSM_metadata_ftpserver.ftp_key_file_size == temp_count)
    					   {
    						   APP_Serial_Debug("\n Key file size matched");
    						   GSM_metadata_ftpserver.FTP_KEY_FILE = false;
    						   GSM_State = GSM_FTP_GETFILE;
    						   GSM_APP_ST.SubState = 0;
    						   GSM_APP_ST.Cmd_Retry_Count = 0;
    						   CHAR *key_token_1[5];
    						   CHAR *key_token_2[5];
    						   tokenizer(key_token_1, (CHAR *)TEMP_GSM_ARRAY, "<");
    						   tokenizer(key_token_2, (CHAR *)key_token_1[1], ">");
    						   memset(GSM_Temp_Buff,0,sizeof(GSM_Temp_Buff));
    						   CHAR  temp_k_buff[100];
    						   strcpy(temp_k_buff,key_token_2[0]);
    						   CHAR *token_ptr = strtok(temp_k_buff,",");
    						   //uint8_t test_var;
    						   UINT8 i_var = 0;
    						   while(token_ptr != NULL && i_var < HMAC_KEY_SIZE)
    						   {
    							   GSM_Temp_Buff[i_var] = (UINT8)strtol(token_ptr,NULL,16);
    							   token_ptr = strtok(NULL,",");
    							   i_var++;
    						   }
    						   OTA_Set_Hmac_Crypto_Key(GSM_Temp_Buff);
    					   }
    					   else
    					   {
    						   APP_Serial_Debug("\n size not matched");
    						   GSM_metadata_ftpserver.FTP_KEY_FILE = true;
    						   GSM_State = GSM_FTP_GET_LIST;
    						   GSM_APP_ST.SubState = 0;
    						   GSM_APP_ST.Cmd_Retry_Count = 0;
    					   }
    				   }
    				   else if(GSM_metadata_ftpserver.FTP_APP_FILE == true)
    				   {
    					   LED_reset_ALL_States();
    					   LED_Global_Flag.FLAG_GSM_FTP_DOWNLOAD = true;
    					   APP_Serial_Debug("\n Data Packet received");
    					   memset(GSM_ftp_temp_buff,0,sizeof(GSM_ftp_temp_buff));
    					   memcpy(GSM_ftp_temp_buff,GSM_Rx_buff,200);
    					   //tokenizer(token_str, (CHAR *)GSM_Rx_buff, ",");
    					   tokenizer(token_str, (CHAR *)GSM_ftp_temp_buff, ",");
    					   temp_count = atoi(token_str[1]);
    					   data_index = GSM_Find_Data_index((const UINT8*)GSM_Rx_buff);
    					   memset(TEMP_GSM_ARRAY, 0, sizeof(TEMP_GSM_ARRAY));
    					   //GSM_App_fw_rec_filesize = GSM_App_fw_rec_filesize + temp_count;
    					   GSM_metadata_ftpserver.ftp_data_recv_size_accumlator = GSM_metadata_ftpserver.ftp_data_recv_size_accumlator + temp_count;
    					   memcpy(TEMP_GSM_ARRAY, &GSM_Rx_buff[data_index], temp_count);
    					   APP_Serial_Debug("\n temp_count: %d ,data_index: %d ,ftp_data_received: %d , flash_address_towrite: %d",
    							   temp_count, data_index, GSM_metadata_ftpserver.ftp_data_recv_size_accumlator, GSM_metadata_ftpserver.ftp_data_flash_write_addr);
    					   EFM_Buffer_Write(TEMP_GSM_ARRAY, GSM_metadata_ftpserver.ftp_data_flash_write_addr, temp_count);
    					   //APP_Serial_Debug("\n Flash Memory writing completed , Reading for check");
    					   GSM_metadata_ftpserver.ftp_data_flash_write_addr += temp_count;
    					   if (GSM_metadata_ftpserver.ftp_data_recv_size_accumlator == GSM_metadata_ftpserver.ftp_app_file_size)
    					   {
    						   APP_Serial_Debug("\n Firmware downloaded sucessfully");
    						   //while(1);
    						   //HAL_Delay(1000);
    						   memset(TEMP_GSM_ARRAY, 0, sizeof(TEMP_GSM_ARRAY));
    						   GSM_metadata_ftpserver.ftp_data_flash_write_addr -= HMAC_TAG_SIZE;
    						   APP_Serial_Debug("\n HAMC Tag reading from flash addr: %d",GSM_metadata_ftpserver.ftp_data_flash_write_addr);
    						   //EFM_Buffer_Write(TEMP_GSM_ARRAY, GSM_AppFlash_Address, HMAC_TAG_SIZE);
    						   EFM_Buffer_Read(GSM_metadata_ftpserver.ftp_data_flash_write_addr, TEMP_GSM_ARRAY, HMAC_TAG_SIZE);
    						   APP_Serial_Debug("\n reading HMAC from Flash Memory");
    						   /*
    						   int i = 0;
    						   while(i < 32)
    						   {
    							   APP_Serial_Debug("[%02X]",TEMP_GSM_ARRAY[i]);
    							   i++;
    						   } */
    						   GSM_metadata_ftpserver.ftp_data_recv_size_accumlator -= HMAC_TAG_SIZE;
    						   APP_Serial_Debug("\n Firmware size writing in flash is: %d",GSM_metadata_ftpserver.ftp_data_recv_size_accumlator);
    						   OTA_Set_Data_U32(GSM_metadata_ftpserver.ftp_data_recv_size_accumlator, APP_FW_SIZE);
    						   if(HCA_Firmware_Authentication(TEMP_GSM_ARRAY) == HCA_AUTH_PASS)
    						   {
    							   APP_Serial_Debug("\n Firmware Authentication sucess flashing the application");
    							   HAL_Delay(5000);
    							   PFD_Program_Application();
    						   }
    						   else
    						   {
    							   APP_Serial_Debug("\n Firmware Authentication fails Restart AT sequence");
    							   GSM_APP_ST.SubState = 0;
    							   GSM_State = GSM_RESET;
    							   LED_reset_ALL_States();
    						   }
    					   }
    					   //APP_Serial_Debug("\n Going again to Read the data ");
    					   GSM_APP_ST.SubState = 0;
    					   GSM_APP_ST.Cmd_Retry_Count = 0;
    				   }
    				   else
    				   {
    					   GSM_APP_ST.SubState = 0;
    					   GSM_APP_ST.Cmd_Retry_Count = 0;
    					   GSM_State = GSM_RESET;
    				   }
    			   }
    			   else if(max_wait_count > 6)
    			   {
    				   APP_Serial_Debug("Response Error GSM_FTP_GETDATA\n");
    				   GSM_APP_ST.SubState = 0;
    			   }
    			   else
    			   {
    				   max_wait_count++;
    				   GSM_APP_ST.WaitTime = 2;
    				   GSM_State = GSM_WAIT;
    				   GSM_Reset_Timer();
    			   }
    		   }
    		   else
    		   {
    			   GSM_APP_ST.SubState = 0;
    			   GSM_APP_ST.Cmd_Retry_Count++;
    		   }
    	   }
    	   else
    	   {
    		   APP_Serial_Debug("\n GSM_FTP_GETDATA command MAX tries Done No Responce from GSM Modem");
    		   GSM_APP_ST.SubState = 0;
    		   GSM_State = GSM_RESET;
    		   LED_reset_ALL_States();
    		   LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE = true;
    	   }
       }break;

       default:
    	   GSM_State = GSM_OK;
    	   break;
       }
   }

}

/**
  * @brief This function is used to Extract the Application .bin file from FTP data packet received.
  * @param None.
  * @retval GSM_ResponceType_T : Status GSM_FAIL/ GSM_PASS.
  */
GSM_ResponceType_T GSM_OTA_File_Parser(const CHAR* gsm_file_parse)
{
   UINT32 temp_index = 0;
   while (temp_index < 200)
   {
	   APP_Serial_Debug("%c", gsm_file_parse[temp_index]);
	   temp_index++;
   }

   char *smt_ptr;
   char *file_parse_token[10];
   char *file_parse_token_2[10];
   CHAR temp_array[1024];
   memset(temp_array,0,sizeof(temp_array));
   memcpy(temp_array,gsm_file_parse,sizeof(temp_array));
   smt_ptr = strstr(temp_array, "OTA_KEY");
   if(smt_ptr != NULL)
   {
	   smt_ptr = strstr(gsm_file_parse, APP_FIRMWARE_FILE_PRIFIX);
	   if(smt_ptr != NULL)
	   {
		   APP_Serial_Debug("\n Application File is Available");
		   tokenizer(file_parse_token,smt_ptr,APP_FIRMWARE_FILE_SUFFIX);
		   tokenizer(file_parse_token_2,file_parse_token[0],"_");
		   //APP_Serial_Debug("\n file_parse_token_2[0]: %s",file_parse_token_2[0]);
		   //APP_Serial_Debug("\n file_parse_token_2[1]: %s",file_parse_token_2[1]);
		   //APP_Serial_Debug("\n file_parse_token_2[2]: %s",file_parse_token_2[2]);
		   GSM_App_FileVersion = atoi(file_parse_token_2[2]);
		   GSM_metadata_ftpserver.ftp_app_file_version = GSM_App_FileVersion;
		   APP_Serial_Debug("\n Application File name is : %d",GSM_App_FileVersion);
		   GSM_metadata_ftpserver.FTP_APP_FILE = true;
		   GSM_metadata_ftpserver.FTP_KEY_FILE = true;
		   return GSM_PASS;
	   }
	   else
	   {
		   GSM_metadata_ftpserver.FTP_APP_FILE = false;
		   GSM_metadata_ftpserver.FTP_KEY_FILE = false;
		   APP_Serial_Debug("\n No Application File is Available");
		   return GSM_FAIL;
	   }
   }
   else
   {
	   GSM_metadata_ftpserver.FTP_APP_FILE = false;
	   GSM_metadata_ftpserver.FTP_KEY_FILE = false;
   }
	return GSM_FAIL;
}

/**
  * @brief This function is used to Reset the FTP Related Global variables.
  * @param None.
  * @retval None..
  */
void GSM_Reset_FTP_global_var(void)
{
   memset(&GSM_metadata_ftpserver,0,sizeof(GSM_metadata_ftpserver));
}

/**
  * @brief This function is used to extract the file size downloaded from FTP server.
  * @param None.
  * @retval None..
  */
void GSM_FTP_Parser(const CHAR* gsm_responce)
{
   //APP_Serial_Debug("\n In GSM_FTP_Parser");
   char* tokenizer_str[15];
   tokenizer(tokenizer_str, (CHAR *)gsm_responce, ":");
   if(GSM_metadata_ftpserver.FTP_KEY_FILE == true)
   {
	   GSM_metadata_ftpserver.ftp_key_file_size = atoi(tokenizer_str[1]);
	   APP_Serial_Debug("\n HMAC key file size is : %d", GSM_metadata_ftpserver.ftp_key_file_size);
   }
   else if(GSM_metadata_ftpserver.FTP_APP_FILE == true)
   {
	   GSM_metadata_ftpserver.ftp_app_file_size = atoi(tokenizer_str[1]);
	   APP_Serial_Debug("\n Application firmware file size is : %d", GSM_metadata_ftpserver.ftp_app_file_size);
	   GSM_metadata_ftpserver.ftp_data_flash_write_addr = APPLICATION_FW_START_ADDR;
	   EFM_Application_Erase();
   }
   else
   {
     APP_Serial_Debug("\n No file selected");
   }
}

/*
void GSM_QUEUE_PRINT(void)
{
   UINT8 l_inc_ctr = 0;
   for (l_inc_ctr = 0; l_inc_ctr < MAX_GSM_STATE_QUEUE; l_inc_ctr++)
   {
	   APP_Serial_Debug("(%2d) (MainQue %3d)", l_inc_ctr, GSM_NextState[l_inc_ctr]);
   }
}
*/

/**
  * @brief This function Reset the Timer- 3 Counter variable.
  * @param None.
  * @retval None..
  */
void GSM_Reset_Timer(void)
{
   GSM_timer_3_timeout_count = 0;
}

/**
  * @brief This function is used to check the specific responce by the GSM Modem.
  * @param None.
  * @retval GSM_ResponceType_T: return GSM_FAIL/GSM_PASS status.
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
  * @brief This function is used to parse the signal strength and quality raw values.
  * @param None.
  * @retval GSM_ResponceType_T: return GSM_FAIL/GSM_PASS status.
  */
GSM_ResponceType_T extractSignalInfo(const char* response)
{
   char* signalInfoPtr = strstr(response, "+CSQ: ");
   memset(&GSM_CSQ_Parsed_Response,0,sizeof(GSM_CSQ_Parsed_Response));
   if (signalInfoPtr != NULL)
   {
	   if (sscanf(signalInfoPtr, "+CSQ: %d,%d", &GSM_CSQ_Parsed_Response.signalStrength,
			   &GSM_CSQ_Parsed_Response.signalQuality)
        == 2)
	   {
		   return GSM_PASS;  // Success
	   }
	   else
	   {
		   return GSM_FAIL;  // Signal info not found or couldn't be extracted.
	   }
   }
   else
   {
	   return GSM_FAIL;  // Signal info response not found.
   }
}

/**
  * @brief This function is used as printf to send the data serial to serial terminal with UART1.
  * @param None
  * @retval None
  */
void GSM_Command(const char* cmd_format, ...)
{
   UINT8 cmd_buff[100];
   va_list cmd_args;
   va_start(cmd_args, cmd_format);
   Reset_GSM_Rx();
   vsprintf((CHAR*)cmd_buff, cmd_format, cmd_args);
   HAL_UART_Transmit_IT(&huart1, (UINT8*)cmd_buff, strlen((CINT8*)cmd_buff));
   HAL_Delay(50);
   va_end(cmd_args);
}

/**
  * @brief This function is used Reset the GSM modem.
  * @param None
  * @retval None
  */
void GSM_Reset(void)
{
   HAL_GPIO_WritePin(GSM_GPIO_Port, GSM_RESET_Pin, GPIO_PIN_SET);
   HAL_Delay(5000);
   HAL_GPIO_WritePin(GSM_GPIO_Port, GSM_RESET_Pin, GPIO_PIN_RESET);
   HAL_Delay(5000);
}

/**
  * @brief This function Finds and Return the index location in packet from where actual payload
           or actual data starts.
  * @param None.
  * @retval UINT8: index to the payload in data packet.
  */
UINT8 GSM_Find_Data_index(const UINT8* gsm_ftp_data)
{

   UINT8 g_index_1 = 31;
   UINT8 g_result = 0;
   do {

	   if ((gsm_ftp_data[g_index_1] == 0X0D) && (gsm_ftp_data[g_index_1 + 1] == 0X0A))
	   {
		   g_result = g_index_1 + 2;
	   }
	   else
	   {
		   g_index_1++;
	   }

   } while ((g_result == 0) || (g_index_1 > 38));

   return g_result;
}

/**
  * @brief This function is use to calculate the network mode i.e 2G/3G/4G.
  * @param g_network_mode: raw value from gsm modem.
  * @retval UINT8: network mode value.
  */
UINT8 GSM_Get_signal_Mode(UINT8 g_network_mode)
{

   if(g_network_mode <= 2 )
   {
	   return 2;
   }
   else if((g_network_mode > 2) && (g_network_mode <= 7))
   {
	   return 3;
   }
   else if(g_network_mode > 7)
   {
	   return 4;
   }
   return 0;
}
