/**
 * @file led_application.h
 * @brief Interface to define data types typedefs.
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	10-Aug-2023	Generated file.
 */
#ifndef LED_APPLICATION_H
#define LED_APPLICATION_H

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */

/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */
typedef enum
{
   LED_IDLE = 0,
   LED_WAIT,
   LED_STATE_CHANGE,
   LED_OTA,
   LED_APP,
   LED_GSM_OK,
   LED_GSM_RESPONCE_ISSUE,
   LED_GSM_SIM_ISSUE,
   LED_GSM_NETWORK,
   LED_GSM_FTP_CONNECT,
   LED_GSM_FTP_FILE,
   LED_GSM_FTP_DOWNLOAD,
   LED_APP_FLASH,
}LED_status_Type_T;


typedef struct
{
   bool FLAG_LED_OTA;
   bool FLAG_LED_APP;
   bool FLAG_GSM_OK;
   bool FLAG_GSM_RESPONSE_ISSUE;
   bool FLAG_GSM_SIM_ISSUE;
   bool FLAG_GSM_NETWORK;
   bool FLAG_GSM_FTP_CONNECT;
   bool FLAG_GSM_FTP_FILE;
   bool FLAG_GSM_FTP_DOWNLOAD;
   bool FLAG_APP_FLASH;
}LED_status_flags;

extern  LED_status_flags LED_Global_Flag;
extern UINT16  LED_timer_10_timeout_count;

typedef struct
{
   LED_status_Type_T PreviousState;
   LED_status_Type_T NextState;
   UINT8 SubState;
   UINT32 WaitTime;
}LED_AppStruct_T;


/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
void LED_Bootloader_start(void);
void LED_App(void);
void LED_reset_All_leds(void);
void LED_reset_ALL_States(void);

#endif /* LED_APPLICATION_H */
/** @} */
