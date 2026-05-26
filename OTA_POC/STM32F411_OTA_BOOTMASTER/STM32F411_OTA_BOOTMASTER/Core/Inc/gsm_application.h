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
#ifndef MAIN_H_
#include "main.h"
#endif

#ifndef STRING_H_
#include "string.h"
#endif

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

typedef struct
{
   bool FTP_KEY_FILE;
   bool FTP_APP_FILE;
   UINT32 ftp_app_file_size;
   UINT32 ftp_key_file_size;
   UINT32 ftp_app_file_version;
   UINT32 ftp_data_recv_size_accumlator;
   UINT32 ftp_data_flash_write_addr;
}GSM_FTPmeta_data_T;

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
   GSM_AT_CSQ,
   GSM_AT_CNMP,
   GSM_AT_CNSMOD,
   GSM_AT_CGATT,
   GSM_AT_CGACT,
   GSM_AT_CGACT_2,
   GSM_TX_WAIT,
   GSM_WAIT,
   GSM_IMEI,
   GSM_SETGPRS,
   GSM_FTP_OTA,
   GSM_RESET,
   GSM_FTP_SERVER_ADDR,
   GSM_FTP_SERVER_PORT,
   GSM_FTP_SERVER_UNAME,
   GSM_FTP_SERVER_PSSWD,
   GSM_FTP_GET_LIST,
   GSM_FTP_GETFILE,
   GSM_FTP_GETFILE_SIZE,
   GSM_FTP_GETDATA,
   GSM_TEST,
}GSM_Comminication_Type_T;

typedef struct
{
   GSM_Comminication_Type_T PreviousState;
   GSM_Comminication_Type_T NextState;
   UINT8 SubState;
   UINT32 WaitTime;
   UINT8 Cmd_Retry_Count;
}GSM_AppStruct_T;

typedef struct
{
   int signalStrength;
   int signalQuality;
   UINT8 network_mode;
} GSM_CSQ_Response_T;

/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
#define MAX_GSM_STATE_QUEUE 20
#define GSM_MAX_RETRIES 5
#define DEFAULT_FTP_SERV_ADDR "ftp.dlptest.com"
#define DEFAULT_FTP_UNAME     "dlpuser"
#define DEFAULT_FTP_PWD       "rNrKYTX9g7z3RgJRmxWuGHbeu"
#define DEFAULT_FTP_PORT 21
#define DEFAULT_FTP_OTAPATH   "/OTA"
#define TEST_PATH "/OTA"
#define APP_FIRMWARE_FILE_PRIFIX  "OTA_APP_"
#define APP_FIRMWARE_FILE_SUFFIX  ".bin"

/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
void GSM_App(void);
void GSM_Load_FTPQueue(void);
void GSM_Reset_Timer(void);
void GSM_Reset(void);


#endif /* GSM_APPLICATION_H */
/** @} */
