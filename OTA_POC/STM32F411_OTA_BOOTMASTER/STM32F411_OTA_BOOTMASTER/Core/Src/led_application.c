/**
 * @file led_application.c
 * @brief .
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	10-Aug-2023	. created led_application file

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
LED_AppStruct_T LED_APP_ST;
LED_status_flags LED_Global_Flag;

/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */
UINT16 LED_timer_10_timeout_count;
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

/* =================================================================================================
 *   Public Functions
 * =================================================================================================
 */
LED_status_Type_T LED_Check_State(void);


/**
  * @brief This function executes the states of the LED Application.
  * @param None.
  * @retval None .
  */
void LED_App(void)
{
   volatile static LED_status_Type_T led_state = LED_IDLE;

   switch (led_state)
   {

   	   case LED_IDLE:
   	   {
   		   LED_APP_ST.WaitTime = 50;
   		   led_state = LED_WAIT;
   	   }
   	   break;

   	   case LED_WAIT:
   	   {
   		   if (LED_timer_10_timeout_count > LED_APP_ST.WaitTime)
   		   {
   			   led_state = LED_STATE_CHANGE;  //LED_APP_ST.PreviousState;
   		   }
   	   }
   	   break;

   	   case LED_STATE_CHANGE:
   	   {
   		   led_state = LED_Check_State();
   		   if (led_state != LED_APP_ST.PreviousState)
   		   {
   			   //APP_Serial_Debug("\n Led Status Changed : %d",led_state);
   			   LED_APP_ST.SubState = 0;
   			   LED_reset_All_leds();
   		   }
   	   }
   	   break;

   	   case LED_GSM_OK:
   	   {
   		   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_SET);
   		   HAL_GPIO_TogglePin(LED_PORT, LD3_Pin);
   		   led_state = LED_WAIT;
   		   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 10;
   		   LED_APP_ST.PreviousState = LED_GSM_OK;
   	   }
   	   break;

   	   case LED_GSM_NETWORK:
   	   {
   		   HAL_GPIO_TogglePin(LED_PORT, LD4_Pin);
   		   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_SET);
   		   led_state = LED_WAIT;
   		   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 0;
   		   LED_APP_ST.PreviousState = LED_GSM_NETWORK;
   	   }
   	   break;

   	   case LED_GSM_RESPONCE_ISSUE:
   	   {
   		   HAL_GPIO_TogglePin(LED_PORT, LD4_Pin);
   		   HAL_GPIO_TogglePin(LED_PORT, LD3_Pin);
   		   led_state = LED_WAIT;
   		   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 5;
   		   LED_APP_ST.PreviousState = LED_GSM_RESPONCE_ISSUE;
   	   }
   	   break;

   	   case LED_GSM_SIM_ISSUE:
   	   {
   		   led_state = LED_WAIT;
   	   	   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 5;
   		   LED_APP_ST.PreviousState = LED_GSM_SIM_ISSUE;
   		   if (LED_APP_ST.SubState == 0)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_SET);
   			   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_RESET);
   			   LED_APP_ST.SubState = 1;
   		   }
   		   else if (LED_APP_ST.SubState == 1)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_RESET);
   			   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_SET);
   			   LED_APP_ST.SubState = 0;
   		   }
   	   }
   	   break;

   	   case LED_GSM_FTP_FILE:
   	   {

   		   led_state = LED_WAIT;
   		   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 0;
   		   LED_APP_ST.PreviousState = LED_GSM_FTP_FILE;
   		   if (LED_APP_ST.SubState == 0)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_SET);
   			   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_SET);
   			   HAL_GPIO_WritePin(LED_PORT, LD5_Pin, GPIO_PIN_SET);
   			   HAL_GPIO_WritePin(LED_PORT, LD6_Pin, GPIO_PIN_SET);
   			   LED_APP_ST.SubState = 1;
   		   }
   		   else if (LED_APP_ST.SubState == 1)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_RESET);
   			   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_RESET);
   			   HAL_GPIO_WritePin(LED_PORT, LD5_Pin, GPIO_PIN_RESET);
   			   HAL_GPIO_WritePin(LED_PORT, LD6_Pin, GPIO_PIN_RESET);
   			   LED_APP_ST.SubState = 0;
   		   }
   	   }
   	   break;

   	   case LED_GSM_FTP_DOWNLOAD:
   	   {
   		   led_state = LED_WAIT;
   		   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 0;
   		   LED_APP_ST.PreviousState = LED_GSM_FTP_DOWNLOAD;
   		   if (LED_APP_ST.SubState == 0)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_SET);
   			   LED_APP_ST.SubState = 1;
   		   }
   		   else if (LED_APP_ST.SubState == 1)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_RESET);
   			   LED_APP_ST.SubState = 2;
   		   }
   		   else if (LED_APP_ST.SubState == 2)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_SET);
   			   LED_APP_ST.SubState = 3;
   		   }
   		   else if (LED_APP_ST.SubState == 3)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_RESET);
   			   LED_APP_ST.SubState = 4;
   		   }
   		   else if (LED_APP_ST.SubState == 4)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD6_Pin, GPIO_PIN_SET);
   			   LED_APP_ST.SubState = 5;
   		   }
   		   else if (LED_APP_ST.SubState == 5)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD6_Pin, GPIO_PIN_RESET);
   			   LED_APP_ST.SubState = 6;
   		   }
   		   else if (LED_APP_ST.SubState == 6)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD5_Pin, GPIO_PIN_SET);
   			   LED_APP_ST.SubState = 7;
   		   }
   		   else if (LED_APP_ST.SubState == 7)
   		   {
   			   HAL_GPIO_WritePin(LED_PORT, LD5_Pin, GPIO_PIN_RESET);
   			   LED_APP_ST.SubState = 0;
   		   }
   	   }
   	   break;

   	   case LED_APP_FLASH:
   	   {
   		   HAL_GPIO_TogglePin(LED_PORT, LD6_Pin);
   		   led_state = LED_WAIT;
   		   LED_timer_10_timeout_count = 0;
   		   LED_APP_ST.WaitTime = 0;
   		   LED_APP_ST.PreviousState = LED_APP_FLASH;
   	   }
   	   break;

   	   default:
   	   {
   		   LED_APP_ST.PreviousState = led_state;
   		   led_state = LED_IDLE;
   	   }
   	   break;
   }
	}


/**
  * @brief This function check the status of All flags and return the next state to be executed.
  * @param None.
  * @retval LED_status_Type_T: State of state machine .
  */
LED_status_Type_T LED_Check_State(void)
{
   if (LED_Global_Flag.FLAG_LED_OTA == true)
   {
	   return LED_OTA;
   }
   else if (LED_Global_Flag.FLAG_LED_APP == true)
   {
	   return LED_APP;
   }
   else if (LED_Global_Flag.FLAG_GSM_OK == true)
   {
	   return LED_GSM_OK;
   }
   else if (LED_Global_Flag.FLAG_GSM_RESPONSE_ISSUE == true)
   {
	   return LED_GSM_RESPONCE_ISSUE;
   }
   else if (LED_Global_Flag.FLAG_GSM_SIM_ISSUE == true)
   {
	   return LED_GSM_SIM_ISSUE;
   }
   else if (LED_Global_Flag.FLAG_GSM_NETWORK == true)
   {
	   return LED_GSM_NETWORK;
   }
   else if (LED_Global_Flag.FLAG_GSM_FTP_CONNECT == true)
   {
	   return LED_GSM_FTP_CONNECT;
   }
   else if (LED_Global_Flag.FLAG_GSM_FTP_FILE == true)
   {
	   return LED_GSM_FTP_FILE;
   }
   else if (LED_Global_Flag.FLAG_GSM_FTP_DOWNLOAD == true)
   {
	   return LED_GSM_FTP_DOWNLOAD;
   }
   else if (LED_Global_Flag.FLAG_APP_FLASH == true)
   {
	   return LED_APP_FLASH;
   }

   return LED_IDLE;
}

/**
  * @brief This function sets the Led's for bootloader indication.
*@param None.
  * @retval None .
  */
void LED_Bootloader_start(void)
{
   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_SET);
   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_SET);
}

/**
  * @brief This function Resets All the Led's.
  * @param None.
  * @retval None .
  */
void LED_reset_All_leds(void)
{
   HAL_GPIO_WritePin(LED_PORT, LD3_Pin, GPIO_PIN_RESET);
   HAL_GPIO_WritePin(LED_PORT, LD4_Pin, GPIO_PIN_RESET);
   HAL_GPIO_WritePin(LED_PORT, LD5_Pin, GPIO_PIN_RESET);
   HAL_GPIO_WritePin(LED_PORT, LD6_Pin, GPIO_PIN_RESET);
}



void LED_reset_ALL_States(void)
{
   memset(&LED_Global_Flag,false,sizeof(LED_Global_Flag));
}



