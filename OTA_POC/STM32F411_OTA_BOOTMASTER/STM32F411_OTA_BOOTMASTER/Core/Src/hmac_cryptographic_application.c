/**
 * @file hmac_cryptographic_application.c
 * @brief .
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	23-Aug-2023	. created hmac_cryptographic_application file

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


/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Variables (static)
 * =================================================================================================
 */
UINT8 HCA_Comupted_hmac[HMAC_TAG_SIZE];
UINT8 HCA_hmac_buff[ONE_KB+10];
//UINT8 i_k = 0;
UINT32 HCA_hac_index = 0;
//UINT32 fault_check = CMOX_MAC_AUTH_FAIL;
cmox_mac_retval_t HCA_retval;
size_t HCA_computed_hmac_size;
cmox_mac_handle_t *HCA_mac_ctx;
cmox_hmac_handle_t HCA_Ctx;

/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */
const uint8_t HCA_Default_HMAC_Key[40] = {0xcf, 0xd4, 0xa4, 0x49, 0x10, 0xc9, 0xe5, 0x67, 0x50,
0x7a, 0xbb, 0x6c, 0xed, 0xe4, 0xfe, 0x60, 0x1a, 0x7a, 0x27, 0x65, 0xc9, 0x75, 0x5a, 0xa2, 0xcf,
0x6b, 0xa4, 0x81, 0x42, 0x23, 0x81, 0x1a,0x26, 0xa8, 0xa1, 0xef, 0x49, 0x9c, 0xeb, 0xd9};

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



/**
  * @brief .
  * @param None.
  * @retval None .
  */
void HCA_init(void)
{
/* Initialize cryptographic library */
   if (cmox_initialize(NULL) != CMOX_INIT_SUCCESS)
   {
	   APP_Serial_Debug("\n cmox_initialize error");
	   //Error_Handler();
   }
   APP_Serial_Debug("\n cmox_initialize done");
}


/**
  * @brief 	this function will regenerate the HMAC of download firmware file regenerate .
  * @param None.
  * @retval None .
  */
HCA_Responce_T HCA_Firmware_Authentication(UINT8* received_hmac)
{
   HCA_init();
   HAL_Delay(50);
   HCA_Responce_T fw_auth_status = HCA_AUTH_FAIL;
   UINT32 fa_address = (UINT32)APPLICATION_FW_START_ADDR;
   APP_Serial_Debug("\n File size is: %d", OTA_Get_Data_U32(APP_FW_SIZE));
   UINT32 fa_size = OTA_Get_Data_U32(APP_FW_SIZE);  //34000;//35840;//32768;//28672;//16384;//8192; //;
   APP_Serial_Debug("\n Application Firmware SIze is : %d", fa_size);
   UINT32 fa_cmp_addr = fa_address + fa_size;
   UINT32 fa_read_data = MAX_READ_FLASH_DATA;
   UINT32 fa_program_address = APPICATION_ADDRESS;


   /* Construct a MAC context that is configured to perform HMAC SHA256 authentication operations */
   HCA_mac_ctx = cmox_hmac_construct(&HCA_Ctx, CMOX_HMAC_SHA256);
   if (HCA_mac_ctx != NULL)
   {
	   APP_Serial_Debug("\n cmox_hmac_constructed sucess");
	   HCA_retval = cmox_mac_init(HCA_mac_ctx);
	   if (HCA_retval == CMOX_MAC_SUCCESS)
	   {
		   APP_Serial_Debug("\n cmox_mac_init sucess");
		   HCA_retval = cmox_mac_setTagLen(HCA_mac_ctx, HMAC_TAG_SIZE);
		   if (HCA_retval == CMOX_MAC_SUCCESS)
		   {
			   APP_Serial_Debug("\n cmox_mac_setTagLen sucess");
			   HCA_retval = cmox_mac_setKey(HCA_mac_ctx, OTA_Get_Hmac_Crypto_Key()/*HCA_Default_HMAC_Key*/, HMAC_KEY_SIZE);
			   if (HCA_retval == CMOX_MAC_SUCCESS)
			   {
				   APP_Serial_Debug("\n cmox_mac_setKey sucess");
				   fw_auth_status = HCA_INIT_PASS;
			   }
			   else
			   {
				   APP_Serial_Debug("\n cmox_mac_setKey fail");
				   return HCA_INIT_FAIL;
			   }
		   }
		   else
		   {
			   APP_Serial_Debug("\n cmox_mac_setTagLen fail");
			   return HCA_INIT_FAIL;
		   }
	   }
	   else
	   {
		   APP_Serial_Debug("\n cmox_mac_init fail");
		   return HCA_INIT_FAIL;
	   }
   }
   else
   {
	   APP_Serial_Debug("\n cmox_hmac_construct fail");
	   return HCA_INIT_FAIL;
   }


   if(fw_auth_status == HCA_INIT_PASS)
   {
	   while (fa_address < (fa_cmp_addr - 1))
	   {
		   APP_Serial_Debug("\n Reading EFM Addr[%d]  Len[%d] ", fa_address, fa_read_data);
		   memset(HCA_hmac_buff, 0xff, sizeof(HCA_hmac_buff));
		   EFM_Buffer_Read(fa_address, HCA_hmac_buff, fa_read_data);
		   HAL_Delay(50);
		   HCA_retval = cmox_mac_append(HCA_mac_ctx, HCA_hmac_buff, fa_read_data);
		   if (HCA_retval != CMOX_MAC_SUCCESS)
		   {
			   APP_Serial_Debug("\n cmox_mac_append error 1");
			   fw_auth_status = HCA_AUTH_APPEND_FAIL;
			   break;
		   }
		   fa_size -= fa_read_data;
		   fa_address += fa_read_data;
		   fa_program_address += fa_read_data;
		   if (fa_size > MAX_READ_FLASH_DATA)
		   {
			   fa_read_data = MAX_READ_FLASH_DATA;
		   }
		   else
		   {
			   fa_read_data = fa_size;
		   }
	   }
	   APP_Serial_Debug("\n cmox_mac_append  sucess");
	   fw_auth_status = HCA_AUTH_APPEND_PASS;
   }
   else
   {
	   return HCA_INIT_FAIL;
   }


   if(fw_auth_status == HCA_AUTH_APPEND_PASS )
   {
	   HCA_retval = cmox_mac_generateTag(HCA_mac_ctx, HCA_Comupted_hmac, &HCA_computed_hmac_size);
	   if (HCA_retval == CMOX_MAC_SUCCESS)
	   {
		   APP_Serial_Debug("\n HMAC Generation  sucess");
		   if (HCA_computed_hmac_size == HMAC_TAG_SIZE)
		   {
			   APP_Serial_Debug("\n HMAC Tag size is Matched");
			   if (memcmp(received_hmac, HCA_Comupted_hmac, HCA_computed_hmac_size) == 0)
			   {
				   APP_Serial_Debug("\n HMAC SUCESS");
				   HCA_retval = cmox_mac_cleanup(HCA_mac_ctx);
				   if (HCA_retval == CMOX_MAC_SUCCESS)
				   {
					   APP_Serial_Debug("\n cmox_mac_cleanup  sucess.");
				   }
				   else
				   {
					   APP_Serial_Debug("\n cmox_mac_cleanup  fail.");
				   }
				   return HCA_AUTH_PASS;
			   }
			   else
			   {
				   APP_Serial_Debug("\n HMAC FAIL");
				   return HCA_AUTH_FAIL;
			   }
		   }
		   else
		   {
			   APP_Serial_Debug("\n HMAC Tag size is Not Matched");
			   return HCA_AUTH_PASS;
		   }
	   }
	   else
	   {
		   APP_Serial_Debug("\n HMAC Generation  fail");
		   return HCA_AUTH_PASS;
	   }
   }
   else
   {
	   return HCA_AUTH_FAIL;
   }
   return HCA_AUTH_FAIL;
}


