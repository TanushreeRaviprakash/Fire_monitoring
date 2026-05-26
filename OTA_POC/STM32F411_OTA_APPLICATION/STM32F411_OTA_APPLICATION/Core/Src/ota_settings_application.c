/**
 * @file OTA_settings_struct_application.c
 * @brief .
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	25-Jul-2023	. Added OTA_settings_struct_application.c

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

#define MAX_RXPACKET_BYTES 40
/* =================================================================================================
 *   Private Data Types
 * =================================================================================================
 */
UINT8 OTA_parser_state = 1;
UINT16 OTA_Spacket_rx_indx = 0;
CHAR OTA_serial_rx_buff[100];

/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */
UINT8 OTA_Global_Mem_Buff[ONE_KB + 10];
volatile UINT8 OTA_serial_packetreceive = 0;

/* =================================================================================================
 *   Private Variables (static)
 * =================================================================================================
 */
const uint8_t HCA_Default_HMAC_Key[40] = {0xcf, 0xd4, 0xa4, 0x49, 0x10, 0xc9, 0xe5, 0x67, 0x50,
0x7a, 0xbb, 0x6c, 0xed, 0xe4, 0xfe, 0x60, 0x1a, 0x7a, 0x27, 0x65, 0xc9, 0x75, 0x5a, 0xa2, 0xcf,
0x6b, 0xa4, 0x81, 0x42, 0x23, 0x81, 0x1a,0x26, 0xa8, 0xa1, 0xef, 0x49, 0x9c, 0xeb, 0xd9};
/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */
#define CRC16_POLYNOMIAL 0x1021
/* =================================================================================================
 *   Private Function Prototypes (static)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Constants (static)
 * =================================================================================================
 */
static OTA_Mem_Struct_T OTA_settings_struct;

/* =================================================================================================
 *   Extern Functions (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Public Functions
 * =================================================================================================
 */



/**
  * @brief This function will read the settings from w25q128 external flash memory and update in structure.
  * @param  None.
  * @retval None.
  */
void OTA_Read_Settings(void)
{
   static UINT16 read_crc_var = 0;
   memset(OTA_Global_Mem_Buff,0xFF,sizeof(OTA_Global_Mem_Buff));
   memset(&OTA_settings_struct,0xFF,sizeof(OTA_settings_struct));
   EFM_Buffer_Read(SYSTEM_SETTINGS_SECTOR,OTA_Global_Mem_Buff,sizeof(OTA_settings_struct));
   memcpy(&OTA_settings_struct,OTA_Global_Mem_Buff,sizeof(OTA_settings_struct));
   read_crc_var = OTA_settings_struct.crc_check;
   OTA_settings_struct.crc_check = 0;
   if(read_crc_var == OTA_Generate_CRC((const UINT8*)&OTA_settings_struct,sizeof(OTA_settings_struct)))
   {
	   // APP_Serial_Debug("\n CRC SUCESS");
   }
   else
   {
	   APP_Serial_Debug("\n CRC FAILED Writing Default Settings");
	   OTA_Write_Default_Settings();
   }
}

/**
  * @brief This function will write the updated settings structure to w25q128 external flash memory.
  * @param  None.
  * @retval None.
  */
void OTA_Write_Settings(void)
{
   UINT16 write_crc_var = 0;
   OTA_settings_struct.crc_check = 0;
   write_crc_var = OTA_Generate_CRC((const UINT8*)&OTA_settings_struct,sizeof(OTA_settings_struct));
   OTA_settings_struct.crc_check = write_crc_var;
   APP_Serial_Debug("\n Attaching CRC : %04X",OTA_settings_struct.crc_check);
   APP_Serial_Debug("\n In OTA_Write_Settings going to erase sector %d",SYSTEM_SETTINGS_SECTOR);
   EFM_SectorErase(SYSTEM_SETTINGS_SECTOR);
   HAL_Delay(500);
   APP_Serial_Debug("\n After sector erase");
   EFM_Buffer_Write((UINT8 *)&OTA_settings_struct,SYSTEM_SETTINGS_SECTOR,sizeof(OTA_settings_struct));
   HAL_Delay(500);
   APP_Serial_Debug("\n Setting Write Done.");
}

void OTA_Write_Default_Settings(void)
{
   memset(&OTA_settings_struct,0xFF,sizeof(OTA_settings_struct));
   sprintf(OTA_settings_struct.ftp_server_address,"%s%c",DEFAULT_FTP_SERV_ADDR,'\0');
   sprintf(OTA_settings_struct.ftp_server_username,"%s%c",DEFAULT_FTP_UNAME,'\0');
   sprintf(OTA_settings_struct.ftp_serverpassword,"%s%c",DEFAULT_FTP_PWD,'\0');
   sprintf(OTA_settings_struct.ftp_filepath,"%s%c",DEFAULT_FTP_OTAPATH,'\0');
   OTA_settings_struct.bootloader_version = OTA_DEFAULT_SETTING;
   OTA_settings_struct.bootloader_fw_size = OTA_DEFAULT_SETTING;
   OTA_settings_struct.application_version = OTA_DEFAULT_APP_FW_VERSION;
   OTA_settings_struct.application_fw_size = OTA_DEFAULT_APP_FW_SIZE;
   OTA_settings_struct.ota_status = OTA_DEFAULT_SETTING;
   OTA_settings_struct.ftp_port= OTA_DEFAULT_FTP_PORT;
   memcpy(OTA_settings_struct.hmac_crypto_key,HCA_Default_HMAC_Key,HMAC_KEY_SIZE);
   OTA_Write_Settings();
}

/**
  * @brief This function will responce with data of one of the setting member requested.
  * @param  OTA_Sett_Members_U32_T enum of settings member.
  * @retval UINT32 data.
  */
UINT32 OTA_Get_Data_U32(OTA_Sett_Members_U32_T get_u32)
{
   OTA_Read_Settings();
   UINT32 get_var_u32 = 0;

   switch(get_u32)
   {
   	   case BOOT_VERSION:
   	   {
   		   get_var_u32 = OTA_settings_struct.bootloader_version;
   	   }break;

   	   case BOOT_FW_SIZE:
   	   {
   		   get_var_u32 = OTA_settings_struct.bootloader_fw_size;
   	   }break;

   	   case APP_VERSION:
   	   {
   		   get_var_u32 = OTA_settings_struct.application_version;
   		   if(get_var_u32 == OTA_INVALID_INT_SET)
   		   {
   			   APP_Serial_Debug("\n writing APP_VERSION Default");
   			   OTA_Set_Data_U32(OTA_DEFAULT_APP_FW_VERSION, APP_VERSION);
   			   get_var_u32 = OTA_DEFAULT_APP_FW_VERSION;
   		   }
   	   }break;

   	   case APP_FW_SIZE:
   	   {
   		   get_var_u32 = OTA_settings_struct.application_fw_size;
   		   if(get_var_u32 == OTA_INVALID_INT_SET)
   		   {
   			   APP_Serial_Debug("\n writing APP_FW_SIZE Default");
   			   OTA_Set_Data_U32(OTA_DEFAULT_APP_FW_SIZE, APP_FW_SIZE);
   			   get_var_u32 = OTA_DEFAULT_APP_FW_SIZE;
   		   }
   	   }break;

   	   default:
   	   {

   	   }
   }
   return get_var_u32;
}

/**
  * @brief This function will responce with data of one of the setting member requested.
  * @param  OTA_Sett_Members_U8_T_T enum of settings member.
  * @retval UINT8 data.
  */
UINT8 OTA_Get_Data_U08(OTA_Sett_Members_U8_T get_u8)
{
   OTA_Read_Settings();
   UINT8 get_var_u8 = 0;

   switch(get_u8)
   {
   	   case OTA_STATUS:
   	   {
   		   get_var_u8 = OTA_settings_struct.ota_status;
   		   if(get_var_u8 == OTA_INVALID_INT_SET || get_var_u8 == OTA_EMPTY_BYTE)
   		   {
   			   APP_Serial_Debug("\n writing OTA Default Status");
   			   OTA_Set_Data_U08(OTA_DEFAULT_SETTING, OTA_STATUS);
   			   get_var_u8 = OTA_DEFAULT_SETTING;
   		   }
   	   }break;
   	   case OTA_FTP_PORT:
   	   {
   		   get_var_u8 = OTA_settings_struct.ftp_port;
   		   if(get_var_u8 == OTA_INVALID_INT_SET || get_var_u8 == OTA_EMPTY_BYTE)
   		   {
   			   APP_Serial_Debug("\n writing OTA Default FTP Port");
   			   OTA_Set_Data_U08(OTA_DEFAULT_FTP_PORT, OTA_FTP_PORT);
   			   get_var_u8 = OTA_DEFAULT_FTP_PORT;
   		   }
   	   }break;
   	   default:
   	   {

   	   }
   }
   return get_var_u8;
}

/**
  * @brief This function will responce with data of one of the setting member requested.
  * @param  OTA_Sett_Members_char_T enum of settings member.
  * @retval CHAR* data.
  */
CHAR *OTA_Get_Data_Char(OTA_Sett_Members_char_T get_char)
{
   OTA_Read_Settings();
   static char get_char_mem[SETTINGS_STRING_MAX_SIZE];
   memset(get_char_mem,'\0',sizeof(get_char_mem));

   switch(get_char)
   {
   	   case FTPSERVER_ADDR:
   	   {
   		   if(memcmp(OTA_settings_struct.ftp_server_address,get_char_mem,SETTINGS_STRING_MAX_SIZE) == 0)
   		   {
   			   APP_Serial_Debug("\n Writing ALL FTP Credentials Default");
   			   OTA_Set_Data_char(DEFAULT_FTP_SERV_ADDR, FTPSERVER_ADDR);
   			   OTA_Set_Data_char(DEFAULT_FTP_UNAME, FTPSERVER_UNAME);
   			   OTA_Set_Data_char(DEFAULT_FTP_PWD, FTPSERVER_PSSD);
   			   OTA_Set_Data_char(DEFAULT_FTP_OTAPATH, FTP_FILEPATH);
   			   strcpy(get_char_mem,DEFAULT_FTP_SERV_ADDR);
   		   }
   		   else
   		   {
   			   memcpy(get_char_mem,OTA_settings_struct.ftp_server_address,SETTINGS_STRING_MAX_SIZE);
   		   }
   	   }break;

   	   case FTPSERVER_UNAME:
   	   {
   		   if(memcmp(OTA_settings_struct.ftp_server_username,get_char_mem,SETTINGS_STRING_MAX_SIZE) == 0)
   		   {
   			   APP_Serial_Debug("\n Writing ALL FTP Credentials Default");
   			   OTA_Set_Data_char(DEFAULT_FTP_SERV_ADDR, FTPSERVER_ADDR);
   			   OTA_Set_Data_char(DEFAULT_FTP_UNAME, FTPSERVER_UNAME);
   			   OTA_Set_Data_char(DEFAULT_FTP_PWD, FTPSERVER_PSSD);
   			   OTA_Set_Data_char(DEFAULT_FTP_OTAPATH, FTP_FILEPATH);
   			   strcpy(get_char_mem,DEFAULT_FTP_SERV_ADDR);
   		   }
   		   else
   		   {
   			   memcpy(get_char_mem,OTA_settings_struct.ftp_server_username,SETTINGS_STRING_MAX_SIZE);
   		   }
   	   }break;

   	   case FTPSERVER_PSSD:
   	   {
   		   if(memcmp(OTA_settings_struct.ftp_serverpassword,get_char_mem,SETTINGS_STRING_MAX_SIZE) == 0)
   		   {
   			   APP_Serial_Debug("\n Writing ALL FTP Credentials Default");
   			   OTA_Set_Data_char(DEFAULT_FTP_SERV_ADDR, FTPSERVER_ADDR);
   			   OTA_Set_Data_char(DEFAULT_FTP_UNAME, FTPSERVER_UNAME);
   			   OTA_Set_Data_char(DEFAULT_FTP_PWD, FTPSERVER_PSSD);
   			   OTA_Set_Data_char(DEFAULT_FTP_OTAPATH, FTP_FILEPATH);
   			   strcpy(get_char_mem,DEFAULT_FTP_SERV_ADDR);
   		   }
   		   else
   		   {
   			   memcpy(get_char_mem,OTA_settings_struct.ftp_serverpassword,SETTINGS_STRING_MAX_SIZE);
   		   }
   	   }break;
   	   case FTP_FILEPATH:
   	   {
   		   if(memcmp(OTA_settings_struct.ftp_filepath,get_char_mem,SETTINGS_STRING_MAX_SIZE) == 0)
   		   {
   			   APP_Serial_Debug("\n Writing ALL FTP Credentials Default");
   			   OTA_Set_Data_char(DEFAULT_FTP_SERV_ADDR, FTPSERVER_ADDR);
   			   OTA_Set_Data_char(DEFAULT_FTP_UNAME, FTPSERVER_UNAME);
   			   OTA_Set_Data_char(DEFAULT_FTP_PWD, FTPSERVER_PSSD);
   			   OTA_Set_Data_char(DEFAULT_FTP_OTAPATH, FTP_FILEPATH);
   			   strcpy(get_char_mem,DEFAULT_FTP_SERV_ADDR);
   		   }
   		   else
   		   {
   			   memcpy(get_char_mem,OTA_settings_struct.ftp_filepath,SETTINGS_STRING_MAX_SIZE);
   		   }
   	   }break;
   	   default:
   	   {

   	   }
   }
   return get_char_mem;
}

/**
  * @brief This function will accept one of the settings member data and update in w25q128 external flash memory.
  * @param  Data_Set_char : data to store in memory.
            OTA_Sett_Members_char_T: enum value of char string setting member.
  * @retval None.
  */
void OTA_Set_Data_char(char *data_set_char, OTA_Sett_Members_char_T set_char)
{
   switch(set_char)
   {
   	   case FTPSERVER_ADDR:
   	   {
   		   sprintf(OTA_settings_struct.ftp_server_address,"%s%c",data_set_char,'\0');
   		   APP_Serial_Debug("\n writing FTPSERVER_ADDR : %s",OTA_settings_struct.ftp_server_address);
   	   }break;
   	   case FTPSERVER_UNAME:
   	   {
   		   sprintf(OTA_settings_struct.ftp_server_username,"%s%c",data_set_char,'\0');
   		   APP_Serial_Debug("\n writing FTPSERVER_UNAME : %s",OTA_settings_struct.ftp_server_username);

   	   }break;
   	   case FTPSERVER_PSSD:
   	   {
   		   sprintf(OTA_settings_struct.ftp_serverpassword,"%s%c",data_set_char,'\0');
   		   APP_Serial_Debug("\n writing FTPSERVER_PSSD : %s",OTA_settings_struct.ftp_serverpassword);

   	   }break;
   	   case FTP_FILEPATH:
   	   {
   		   sprintf(OTA_settings_struct.ftp_filepath,"%s%c",data_set_char,'\0');
   		   APP_Serial_Debug("\n writing FTP_FILEPATH : %s",OTA_settings_struct.ftp_filepath);

   	   }break;
   	   default:
   	   {

   	   }
   }
   OTA_Write_Settings();
}


/**
  * @brief This function will accept one of the settings member data and update in w25q128 external flash memory.
  * @param  Data_Set_32 : data to store in memory.
            OTA_Sett_Members_U32_T: enum value of UINT32 setting member.
  * @retval None.
  */
void OTA_Set_Data_U32(UINT32 data_set_32, OTA_Sett_Members_U32_T set_u32)
{
   switch(set_u32)
   {
   	   case BOOT_VERSION:
   	   {
   		   OTA_settings_struct.bootloader_version = data_set_32;
   		   APP_Serial_Debug("Writing boot version: %d",OTA_settings_struct.bootloader_version);
   	   }break;
   	   case BOOT_FW_SIZE:
   	   {
   		   OTA_settings_struct.bootloader_fw_size = data_set_32;
   		   APP_Serial_Debug("Writing bootloader firmware size: %d",OTA_settings_struct.bootloader_fw_size);
   	   }break;
   	   case APP_VERSION:
   	   {
   		   OTA_settings_struct.application_version = data_set_32;
   		   APP_Serial_Debug("Writing App version: %d",OTA_settings_struct.application_version);
   	   }break;
   	   case APP_FW_SIZE:
   	   {
   		   OTA_settings_struct.application_fw_size = data_set_32;
   		   APP_Serial_Debug("Writing Application firmware size: %d",OTA_settings_struct.application_fw_size);
   	   }break;
   	   default:
   	   {

   	   }
   }
   OTA_Write_Settings();
}

/**
  * @brief This function will accept one of the settings member data and update in w25q128 external flash memory.
  * @param  Data_Set_8 : data to store in memory.
            OTA_Sett_Members_U8_T_T: enum value of UINT8 setting member.
  * @retval None.
  */
void OTA_Set_Data_U08(UINT8 data_set_u8, OTA_Sett_Members_U8_T set_u8)
{
   switch(set_u8)
   {
   	   case OTA_STATUS:
   	   {
   		   OTA_settings_struct.ota_status = data_set_u8;
   		   APP_Serial_Debug("Writing OTA status: %d",OTA_settings_struct.ota_status);
   	   }break;
   	   case OTA_FTP_PORT:
   	   {
   		   OTA_settings_struct.ftp_port= data_set_u8;
   		   APP_Serial_Debug("Writing FTP port: %d",OTA_settings_struct.ftp_port);
   	   }break;
   	   default:
   	   {

   	   }
   }
   OTA_Write_Settings();
}


/**
  * @brief this function is used to set the HMAC crpto key into external flash memory.
  * @param set_crypto_key_ptr: pointer to the UINT8 array which contains key.
  * @retval None.
  */
void OTA_Set_Hmac_Crypto_Key(UINT8* set_crypto_key_ptr)
{
   APP_Serial_Debug("\n writing key to external flash memory");
   memcpy(OTA_settings_struct.hmac_crypto_key,set_crypto_key_ptr,HMAC_KEY_SIZE);
   OTA_Write_Settings();
}


/**
  * @brief this function is used to get the HMAC crypto key from the external flash memory.
  * @param None.
  * @retval UINT8 pointer to the buffer 3 the HMAC crypto key.
  */
UINT8* OTA_Get_Hmac_Crypto_Key(void)
{
   OTA_Read_Settings();
   static UINT8 hmac_crypto_key_buff[HMAC_KEY_SIZE + 1];
   memset(hmac_crypto_key_buff,0XFF,sizeof(hmac_crypto_key_buff));
   if(memcmp(OTA_settings_struct.hmac_crypto_key,hmac_crypto_key_buff,HMAC_KEY_SIZE) == 0)
   {
	   APP_Serial_Debug("\n No HMAC Key available in Flash Memory writing default key");
	   OTA_Set_Hmac_Crypto_Key((UINT8*)HCA_Default_HMAC_Key);
   }
   else
   {
	   APP_Serial_Debug("\n  HMAC Key is available in Flash Memory");
	   memcpy(hmac_crypto_key_buff,OTA_settings_struct.hmac_crypto_key,HMAC_KEY_SIZE);
   }
   return hmac_crypto_key_buff;
}



/**
  * @brief this function is used to calculate/generate the 16bits CRC.
  * @param None.
  * @retval UINT16 16bits CRC.
  */
UINT16 OTA_Generate_CRC(const UINT8 *crc_data, UINT16 crc_length)
{
   UINT16 crc_var = 0xFFFF;
   UINT16 crc_index_i = 0;
   UINT16 crc_index_j = 0;

   for(crc_index_i = 0; crc_index_i < crc_length; crc_index_i++)
   {
	   crc_var ^= crc_data[crc_index_i] << 8;
	   for(crc_index_j = 0; crc_index_j < 8; crc_index_j++)
	   {
		   if(crc_var & 0x8000)
		   {
			   crc_var = (crc_var << 1) ^ CRC16_POLYNOMIAL;
		   }
		   else
		   {
			   crc_var <<= 1;
		   }
	   }
   }
   return crc_var;
}


/**
  * @brief This function is used to check wheather the any packet received from serial terminal.
  * @param  None.
  * @retval None.
  */
void OTA_Check_Settings_Packet(void)
{
   if(OTA_serial_packetreceive)
   {
	   memset(OTA_Global_Mem_Buff,0xff,sizeof(OTA_Global_Mem_Buff));
	   memcpy(OTA_Global_Mem_Buff,OTA_serial_rx_buff,sizeof(OTA_serial_rx_buff));
	   OTA_serial_Packet_Type_T packet_type;
	   CHAR *packet_data[10];
	   OTA_serial_packetreceive = 0;
	   APP_Serial_Debug("\n packet received is %s \n",OTA_Global_Mem_Buff);
	   tokenizer(packet_data,(char *)OTA_Global_Mem_Buff," ");
	   packet_type = OTA_Check_PacketType(packet_data[0]);

	   switch(packet_type)
	   {
	   	   case SETFTP:
	   	   {
	   		   APP_Serial_Debug("\n Processing SETFTP Operation");
	   		   OTA_Set_Data_char(packet_data[1],FTPSERVER_UNAME);
	   		   OTA_Set_Data_char(packet_data[2],FTPSERVER_PSSD);
	   		   OTA_Set_Data_char(packet_data[3],FTP_FILEPATH);
	   	   }break;
	   	   case GETFTP:
	   	   {
	   		   APP_Serial_Debug("\n Processing GETFTP Operation");
	   		   memset(OTA_Global_Mem_Buff,0xff,sizeof(OTA_Global_Mem_Buff));
	   		   APP_Serial_Debug("\n %s",OTA_Get_Data_Char(FTPSERVER_UNAME));
	   		   APP_Serial_Debug("\n %s",OTA_Get_Data_Char(FTPSERVER_PSSD));
	   		   APP_Serial_Debug("\n %s",OTA_Get_Data_Char(FTP_FILEPATH));
	   	   }break;
	   	   case SETOTA:
	   	   {
	   		   APP_Serial_Debug("\n Processing SETOTA Operation");
	   		   if(!strcmp(packet_data[1],_SET_))
	   		   {
	   			   OTA_Set_Data_U08(OTA_SET,OTA_STATUS);
	   		   }
	   		   else if(!strcmp(packet_data[1],_UNSET_))
	   		   {
	   			   OTA_Set_Data_U08(OTA_UNSET, OTA_STATUS);
	   		   }
	   		   else
	   		   {
	   			   APP_Serial_Debug("\n SET OTACommand is wrong");
	   		   }
	   	   }break;
	   	   case GETOTA:
	   	   {
	   		   memset(OTA_Global_Mem_Buff,0xff,sizeof(OTA_Global_Mem_Buff));
	   		   sprintf((char *)OTA_Global_Mem_Buff,"OTA STATUS is %s",(OTA_Get_Data_U08(OTA_STATUS) == OTA_SET ? "SET" : "UNSET"));
	   		   APP_Serial_Debug("\n %s",OTA_Global_Mem_Buff);
	   	   }break;

	   	   default:
	   	   {
	   		   APP_Serial_Debug("\n Command is Wrong");
	   	   }
	   }
		}
   else
   {
	   return ;
   }
}


/**
  * @brief This function check the serial command and returns the enum value associated to that command.
  * @param  check_str: string of command.
  * @retval OTA_serial_Packet_Type_T: enum to the command.
  */
OTA_serial_Packet_Type_T OTA_Check_PacketType(char *check_str)
{
   OTA_serial_Packet_Type_T temp_type;

   if(!strcmp(check_str,SET_FTP))
   {
	   temp_type = SETFTP;
   }
   else if(!strcmp(check_str,GET_FTP))
   {
	   temp_type = GETFTP;
   }
   else if(!strcmp(check_str,SET_OTA))
   {
	   temp_type = SETOTA;
   }
   else if(!strcmp(check_str,GET_OTA))
   {
	   temp_type = GETOTA;
   }
   else
   {
	   temp_type = DEFAULT;
   }
   return temp_type;
}

/**
  * @brief This function stores the actual packet received from serial terminal.
  * @param  byte_Received: byte_Received byte received from UART Rx interrupt.
  * @retval None.
  */
void OTA_Serial_Command_Parser(UINT8 byte_received)
{
   switch(OTA_parser_state)
   {
   	   case 1:
   	   {
   		   if(byte_received == '$')
   		   {
   			   OTA_Spacket_rx_indx = 0;
   			   memset(OTA_serial_rx_buff,0,sizeof(OTA_serial_rx_buff));
   			   OTA_parser_state = 2;
   		   }
   	   }break;
   	   case 2:
   	   {
   		   if(OTA_Spacket_rx_indx > MAX_RXPACKET_BYTES)
   		   {
   			   OTA_parser_state = 1; //crossed the max packet bytes restting the parser state machine
   		   }
   		   if(byte_received == '#')
   		   {
   			   OTA_parser_state = 1; //Packet received sucessful resetting the parser state machine
   			   OTA_serial_packetreceive = 1;
   		   }
   		   else
   		   {
   			   OTA_serial_rx_buff[OTA_Spacket_rx_indx] = byte_received;
   			   OTA_Spacket_rx_indx++;
   		   }
   	   }break;
   }
}


/**
  * @brief This function splits the string st with delimiter char ch and fill yje char point array dest with tokens.
  * @param  : dest[] destination array.
              st[]: string to split.
              delim[]: deleminater.
  * @retval UINT8 tokens count.
  */
UINT8 tokenizer(CHAR *dest_var[], CHAR source_string[], CHAR delim_string[])
{
   CHAR *token_ptr;
   UINT8 token_index = 0;
   memset(dest_var,0,sizeof(*dest_var));
   token_ptr = strtok(source_string, delim_string);
   while(token_ptr != NULL)
   {
	   dest_var[token_index++] = token_ptr;
	   token_ptr = strtok(NULL, delim_string);
   }
   dest_var[token_index] = NULL;
   return token_index;
}


