/**
 * @file gsm_application.h
 * @brief Contain the Data/Function prototype for gsm_application.
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	21-Jul-2023	Added Created gsm application file.
 * Rev:1.1					mwasimarfath	25-Jul-2023	Added gsm state machine.

 */
#ifndef GSM_APPLICATION_H
#define GSM_APPLICATION_H


/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#include "main.h"
#include <string.h>

/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
#define MAX_GSM_STATE_QUEUE 20
#define GSM_MAX_RETRIES 10
#define UART_TX_SUCESS 1
#define UART_TX_RESET 0
#define GSM_SMS_PAYLOAD_LEN 300
#define GSM_SIMNUM_LEN 20
#define GSM_MAX_MSG_LEN 100
#define GSM_MIN_MSG_LEN 10
#define GSM_SMS_PIN 1234
#define GSM_SET_OTA   "OTA START"
#define GSM_UNSET_OTA "OTA STOP"
#define GSM_GET_OTA "GET OTA"
#define GSM_SET_FTP "SET FTP"
#define GSM_GET_FTP "GET FTP"
#define DEFAULT_FTP_SERV_ADDR "ftp.dlptest.com"
#define DEFAULT_FTP_UNAME     "dlpuser"
#define DEFAULT_FTP_PWD       "rNrKYTX9g7z3RgJRmxWuGHbeu"
#define DEFAULT_FTP_PORT 21
#define DEFAULT_FTP_OTAPATH   "/OTA"


/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */
extern UINT16  GSM_timer_3_timeout_count;

extern UINT16 GSM_Rx_Indx;

extern const char* AT_Cmd_Response;
extern const char* AT_CPIN_Read_Cmd_Response;
extern const char* AT_CREG_Read_Cmd_Response;


extern const char* AT_Cmd;
extern const char* AT_CPIN_Read_Cmd;
extern const char* AT_CREG_Read_Cmd;
extern const char* AT_COPS_Read_Cmd;
typedef enum
{
	GSM_FAIL = 0,
	GSM_PASS,
}GSM_ResponceType_T;

typedef enum
{
	GSM_OK = 0,
	GSM_AT,
	GSM_AT_CPIN,
	GSM_AT_CREG,
	GSM_AT_COPS_READ,
	GSM_TX_WAIT,
	GSM_WAIT,
	GSM_RESET,
	GSM_IMEI,
	GSM_SETGPRS,
	GSM_FTP_OTA,


    GSM_WAIT_TX_COMPLETE,
    GSM_SMS_START,
	GSM_SMS_LIST,
	GSM_SMS_READ,
	GSM_SMS_WRITE_1,
	GSM_SMS_WRITE_2,
	GSM_SMS_WRITE_3,
	GSM_SMS_WRITE_4,
	GSM_SMS_WRITE_5,
	GSM_SMS_DELETE,
	GSM_SMS_DELETE_CORREPT_MSGS,



}GSM_Comminication_Type_T;

typedef struct
{
	GSM_Comminication_Type_T PreviousState;
	GSM_Comminication_Type_T NextState;
	UINT8 SubState;
	UINT32 WaitTime;
	UINT8 Cmd_Retry_Count;

}GSM_AppStruct_T;


typedef struct {
    int cops_mode;
    int cops_format;
    char cops_operator_name[100]; // Assuming a maximum of 99 characters for operator name
    int act;
} COPS_Response_T;

typedef enum
{
	SMS_VALID = 1,
	SMS_INVALID,
	SMS_CORREPTED,

}GSM_Type_T;

typedef struct {
   UINT16  sms_pin;
   CHAR  sms_rcv_simnumber[GSM_SIMNUM_LEN];
   CHAR    sms_payload[GSM_SMS_PAYLOAD_LEN];
   CHAR    sms_write_data[GSM_SMS_PAYLOAD_LEN];
   GSM_Type_T   sms_type;
   UINT8   sms_number;
}GSM_SMS_Data_T;




/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
void GSM_App(void);
void GSM_Load_FTPQueue(void);
void GSM_Reset_Timer(void);


#endif /* GSM_APPLICATION_H */
/** @} */
