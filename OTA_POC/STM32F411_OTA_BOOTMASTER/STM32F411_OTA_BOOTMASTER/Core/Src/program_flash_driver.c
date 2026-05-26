/**
 * @file program_flash_driver.c
 * @brief Driver for Erasing and Writing program memory in STM32F411.
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	18-Jul-2023	Added jump to Application API.
 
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
typedef void(*pFunction)(void);

/* =================================================================================================
 *   Public Variables (use extern in .h)
 * =================================================================================================
 */
 
/* =================================================================================================
 *   Private Variables (static)
 * =================================================================================================
 */
UINT8 PFD_Flash_Buff[ONE_KB + 10];

/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Function Prototypes (static)
 * =================================================================================================
 */
bool PFM_APP_Firmware_Check(void);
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
  * @brief This function is used to erase the program memory location of application code.
  * @param None
  * @retval None
  */
void PFD_Erase_Application(void)
{

   FLASH_EraseInitTypeDef flash_erase_init_struct;
   UINT32 sectorError = 0;
   HAL_FLASH_Unlock();

   flash_erase_init_struct.TypeErase = FLASH_TYPEERASE_SECTORS;
   flash_erase_init_struct.Sector = APPLICATION_SECTORS_NUMBER;
   flash_erase_init_struct.NbSectors = APPLICATION_ERASE_SECTORS_COUNT;
   flash_erase_init_struct.VoltageRange = FLASH_VOLTAGE_RANGE_3;

   if(HAL_FLASHEx_Erase(&flash_erase_init_struct,&sectorError) != HAL_OK)
   {
	   APP_Serial_Debug("Program Flash Erase Issue Occured \n ");
	   return ;
   }
   APP_Serial_Debug("Program Flash Erase Sucess \n ");
   HAL_FLASH_Lock();

}

/**
  * @brief This function is used to pass the valid params to the function which writes data in program memory.
  * @param None
  * @retval None
  */
void PFD_Program_Application(void)
{
   APP_Serial_Debug("\n In Flash_Program_Application");

   UINT32 prog_address = (UINT32 )APPLICATION_FW_START_ADDR;
   UINT32 prog_size = OTA_Get_Data_U32(APP_FW_SIZE);
   APP_Serial_Debug("\n Application Firmware SIze is : %d",prog_size);
   HAL_Delay(5000);
   UINT32 prog_cmp_addr = prog_address + prog_size;
   UINT32 prog_read_data = MAX_READ_FLASH_DATA;
   UINT32 prog_program_address = APPICATION_ADDRESS;


   if(prog_size != 0)
   {
	   LED_Global_Flag.FLAG_APP_FLASH = true;
	   APP_Serial_Debug("\n Application Firmware size is correct going to program new applicatopn firmware.");
	   PFD_Erase_Application(); //Erasing the Program Memory of Application Firmware.
	   HAL_Delay(100);
	   HAL_FLASH_Unlock();

	   while(prog_address < (prog_cmp_addr - 1))
	   {
		   APP_Serial_Debug("\n Reading EFM Addr[%d]  Len[%d] ",prog_address,prog_read_data);
		   memset(PFD_Flash_Buff,0xff,sizeof(PFD_Flash_Buff));

		   EFM_Buffer_Read(prog_address,PFD_Flash_Buff,prog_read_data);

		   PFD_Write_Flash(prog_program_address,PFD_Flash_Buff,prog_read_data);
		   HAL_Delay(1000);

		   prog_size -= prog_read_data;
		   prog_address += prog_read_data;
		   prog_program_address += prog_read_data;

		   if(prog_size > MAX_READ_FLASH_DATA)
		   {
			   prog_read_data = MAX_READ_FLASH_DATA;
		   }
		   else
		   {
			   prog_read_data = prog_size;
		   }
	   }

	   APP_Serial_Debug("\n Application Firmware written sucessfully");
	   OTA_Set_Data_U08(OTA_UNSET, OTA_STATUS);
	   HAL_Delay(2000);
	   PFD_Firmware_To_Run();
	   HAL_FLASH_Lock();
   }
   else
   {
	   APP_Serial_Debug("\n Application Firmware size is Incorrect");
   }
}

/**
  * @brief This function is used writes data in program memory.
  * @param None address : address location of program memory from where the data needs to writes.
                data    : data to write in program memory.
                datasize: size of data to write in program memory.
  * @retval None
  */
void PFD_Write_Flash(UINT32 program_write_address, UINT8 *proggram_data, UINT32 program_datasize)
{
   APP_Serial_Debug("writing to PM Addr[%d] Len[%d]",program_write_address,program_datasize);
   for(UINT32 prog_index = 0; prog_index < program_datasize ; prog_index+=4 )
   {
	   if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, program_write_address + prog_index, *(UINT32 *)(proggram_data + prog_index)) != HAL_OK)
	   {
		   APP_Serial_Debug("Program Flash Writing Issue Occured \n ");
		   return ;
	   }
   }
}


/**
 * @brief This function is used to Jump from Bootmaster to Application Code 
 * @note NA.
 * @param name None.
 * @return None.
 * @warning None.
 */
void PFD_Firmware_To_Run(void)
{
   APP_Serial_Debug("**** Jumping From Bootloader To Application ****\n ");

   UINT32 *application_vecctor_table_ptr = (UINT32 *) APPICATION_ADDRESS ;
   /* \disabling the IRQ */
   __disable_irq();
   /* Enabling the IRQ */
   __enable_irq();

   SCB->VTOR = (UINT32 )application_vecctor_table_ptr;
   /* Here the vector table offset Register (VTOR) of the system control block is configured to point to the application
	  vector table address, By setting this register MCU knows where to find the interrupt vector table for application code */

   __set_MSP(application_vecctor_table_ptr[0]);
   /* Loading the initial stack pointer value from the application vector table */

   pFunction application_main = (pFunction)application_vecctor_table_ptr[1];

   /* It is assigned the value stored at the second position of the application vector table, this value represent the reset vector
	    address, which is the address of the 1st instruction to be executed in the application code */
   application_main();

}


/**
 * @brief This function is used to Start the OTA Sequence if OTA is SET, otherwise jump's to
          Application firmware.
 * @note NA.
 * @param name None.
 * @return None.
 * @warning None.
 */
void PFD_Firmware_Update_Check(void)
{
   if((OTA_Get_Data_U08(OTA_STATUS) == OTA_SET) || (PFM_APP_Firmware_Check() == false))
   {
	   APP_Serial_Debug("STARTING OTA FIRMWARE DOWNLOAD SEQUENCE\n ");
   }
   else
   {
	   PFD_Firmware_To_Run();
   }
}


/**
 * @brief This function is used to check the initial address data of application code and return
         true or false flag upon wheather application code is available or not.
 * @return true/false bool value.
 */
bool PFM_APP_Firmware_Check(void)
{
   UINT32 *flash_address = (UINT32*)0x8010000;
   if(*flash_address == 0xffffffff)
   {
	   return false;
   }
   return true;
}


