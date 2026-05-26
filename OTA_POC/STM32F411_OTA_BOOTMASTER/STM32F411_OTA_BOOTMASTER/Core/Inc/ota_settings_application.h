/**
 * @file ota_settings_application.h
 * @brief Contain the Data/Function prototype for ota_settings_application.
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	25-Jul-2023	Added Created ota_settings_application.

 */
#ifndef OTA_SETTINGS_APPLICATION_H
#define OTA_SETTINGS_APPLICATION_H


/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#ifndef MAIN_H_
#include "main.h"
#endif

#ifndef HMAC_CRYPTOGRAPHIC_APPLICATION_H
#include "hmac_cryptographic_application.h"
#endif

extern volatile UINT8 OTA_serial_packetreceive;
/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
//#define ONE_KB         1024  //Bytes
#define SET_FTP "SETFTP"
#define GET_FTP "GETFTP"
#define SET_OTA "SETOTA"
#define GET_OTA "GETOTA"
#define _SET_   "SET"
#define _UNSET_ "UNSET"
#define OTA_SET   1
#define OTA_UNSET 0
#define SETTINGS_STRING_MAX_SIZE 50

#define OTA_INVALID_INT_SET -1
#define OTA_EMPTY_BYTE 0xFF
#define OTA_DEFAULT_SETTING 0
#define OTA_DEFAULT_APP_FW_VERSION 0
#define OTA_DEFAULT_APP_FW_SIZE 0
#define OTA_DEFAULT_FTP_PORT  21

/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */
/*application_version format : ddmmyymnhr  ex: 1207231133
Application File format in server  :  APP_application_version.bin  ex: APP_1207231133.bin.*/
typedef struct{
   UINT32 bootloader_version;
   UINT32 bootloader_fw_size;
   UINT32 application_version;
   UINT32 application_fw_size;
   UINT8  ota_status;
   UINT8  ftp_port;
   CHAR   ftp_server_address[SETTINGS_STRING_MAX_SIZE];
   CHAR   ftp_server_username[SETTINGS_STRING_MAX_SIZE];
   CHAR   ftp_serverpassword[SETTINGS_STRING_MAX_SIZE];
   CHAR   ftp_filepath[SETTINGS_STRING_MAX_SIZE];
   UINT8  hmac_crypto_key[HMAC_KEY_SIZE + 1];
   UINT16 crc_check;
   UINT32 end_byte;
}OTA_Mem_Struct_T;

typedef enum
{
   OTA_STATUS = 0,
   OTA_FTP_PORT,
}OTA_Sett_Members_U8_T;

typedef enum
{
   BOOT_VERSION = 0,
   BOOT_FW_SIZE,
   APP_VERSION,
   APP_FW_SIZE,
}OTA_Sett_Members_U32_T;

typedef enum
{
   FTPSERVER_ADDR = 0,
   FTPSERVER_UNAME,
   FTPSERVER_PSSD,
   FTP_FILEPATH,
}OTA_Sett_Members_char_T;

typedef enum
{
   SETFTP = 0,
   GETFTP,
   SETOTA,
   GETOTA,
   DEFAULT,
}OTA_serial_Packet_Type_T;

typedef enum{
   SET_VALID = 1,
   SET_INVALID,
}OTA_Cfg_Check_T;

/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
/* Read and Write Settings Structure from or to w25q128 External Flash Memory */
void OTA_Read_Settings(void);
void OTA_Write_Settings(void);

/* Get Settings */
UINT32 OTA_Get_Data_U32(OTA_Sett_Members_U32_T get_u32);
UINT8 OTA_Get_Data_U08(OTA_Sett_Members_U8_T get_u8);
CHAR *OTA_Get_Data_Char(OTA_Sett_Members_char_T get_char);

/* Set Settings */
void OTA_Set_Data_U32(UINT32 data_set_32, OTA_Sett_Members_U32_T set_u32);
void OTA_Set_Data_U08(UINT8 data_set_u8, OTA_Sett_Members_U8_T set_u8);
void OTA_Set_Data_char(char *data_set_char, OTA_Sett_Members_char_T set_char);
void OTA_Serial_Command_Parser(UINT8 byte_received);

UINT8 tokenizer(CHAR *dest_var[], CHAR source_string[], CHAR delim_string[]);
void OTA_Check_Settings_Packet(void);
void OTA_Serial_Command_Parser(UINT8 byte_Received);
OTA_serial_Packet_Type_T OTA_Check_PacketType(CHAR *check_str);

/* Set Get HMAC crypto key from external flash memory */
UINT8* OTA_Get_Hmac_Crypto_Key(void);
void OTA_Set_Hmac_Crypto_Key(UINT8* set_crypto_key_ptr);
UINT16 OTA_Generate_CRC(const UINT8 *crc_data, UINT16 crc_length);
void OTA_Write_Default_Settings(void);


/* ------------- Testing Function To Write the Settings in External Flash memory------*/
/** SERIAL COMMAND FORMAT : send the below mentioned serial commands to set and check the settings params.
   $ SETFTP username password path #        //To set the ftp related credentials in External Flash Memory.
   $ SETOTA SET/UNSET #                     //To set or unset the OTA Status Byte.
   $ GETFTP #                               //To display ftp credentials in serial terminal.
	 $ GETOTA #                               //To display OTA STATUS in serial terminal.
	*/




#endif /* OTA_SETTINGS_APPLICATION_H */
/** @} */
