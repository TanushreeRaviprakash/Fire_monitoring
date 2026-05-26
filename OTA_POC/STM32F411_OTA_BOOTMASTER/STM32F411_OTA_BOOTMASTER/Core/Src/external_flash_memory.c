/**
 * @file external_flash_memory.c
 * @brief .
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	25-Jul-2023	. created external_flash_memory file

 */

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */

#ifndef MAIN_H_
#include "main.h"
#endif

#ifndef EXTERNAL_FLASH_MEMORY_H
#include "external_flash_memory.h"
#endif

#ifndef OTA_SETTINGS_APPLICATION_H
#include "ota_settings_application.h"
#endif

#ifndef PROGRAM_FLASH_DRIVER_H
#include "program_flash_driver.h"
#endif

/* =================================================================================================
 *   Private Macros
 * =================================================================================================
 */
#define FLASH_IO_CS_LOW()  HAL_GPIO_WritePin(GPIOE,GPIO_PIN_10,GPIO_PIN_RESET);
#define FLASH_IO_CS_HIGH() HAL_GPIO_WritePin(GPIOE,GPIO_PIN_10,GPIO_PIN_SET);

#define SPIFLASH_WRITEENABLE       0x06
#define SPIFLASH_WRITEDISABLE      0x04
#define SPIFLASH_BLOCKERASE_4K     0x20
#define SPIFLASH_BLOCKERASE_8K     0x40
#define SPIFLASH_BLOCKERASE_64K    0xD8
#define SPIFLASH_CHIPERASE         0xC7
#define SPIFLASH_STATUSREAD        0x05
#define SPIFLASH_STATUSWRITE       0x01
#define SPIFLASH_ARRAYREAD         0x0B
#define SPIFLASH_READ              0x03
#define SPIFLASH_BYTEPAGEPROGRAM   0x02
#define SPIFLASH_IDREAD            0x90
#define SPIFLASH_ID_IREAD          0x9F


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

/* =================================================================================================
 *   Public Constants (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Private Function Prototypes (static)
 * =================================================================================================
 */
void EFM_UNlock_Flash(void);
UINT8 EFM_ReadStatus(void);
UINT32 EFM_ReadID(void);
UINT8 EFM_read_id(void);
void EFM_WriteEnable(void);

/* =================================================================================================
 *   Private Constants (static)
 * =================================================================================================
 */
static UINT8 EFM_Wp_count = 0;
static UINT8 EFM_flash_init_count = 0;

/* =================================================================================================
 *   Extern Functions (use extern in .h)
 * =================================================================================================
 */

/* =================================================================================================
 *   Public Functions
 * =================================================================================================
 */


/**
  * @brief This function is used to Write Read Byte to SPI.
  * @param
  * @retval : will return the byte read from spi.
  */
static UINT8 EFM_SPIx_WriteRead(SPI_HandleTypeDef SPIPort, UINT8 Byte)
{
   UINT8 pData;
   if(HAL_SPI_TransmitReceive(&hspi5, &Byte, &pData, 1, 1000) != HAL_OK)
   {
	   APP_Serial_Debug("EFM_SPIx_WriteRead Fail");
   }
   return pData;
}

/**
  * @brief This function is used to Write Read Byte to SPI.
  * @param TxData date byte.
  * @retval : will return the byte read from spi.
  */
UINT8 EFM_WriteReadByte(UINT8 TxData)
{
   return EFM_SPIx_WriteRead(hspi5, TxData);
}

/**
  * @brief This function is used to Initialize External Flash Memory.
  * @param None
  * @retval : will return the sucess or fail status of one byte Sucess: 1 0r Fail: 0.
  */
void EFM_initialize(void)
{
   UINT32 read_32 =0;
   read_32 = EFM_ReadID();
   APP_Serial_Debug("Flash Memory ID: %X\n",read_32);
   if((read_32 == W25Q128_FLASH_MID_1) || (read_32 == W25Q128_FLASH_MID_2))
   {
	   EFM_UNlock_Flash();
	   HAL_Delay(100);
	   read_32 = EFM_ReadStatus();
	   if((read_32 & WRITE_PROTECTED_BITMASK) == WRITE_PROTECTED_BITMASK)
	   {
		   EFM_Disable_Write_Protected();
	   }
	   else
	   {
		   APP_Serial_Debug("\n write protect bit is clear");
	   }
	   APP_Serial_Debug("Flash Memory Initilize Sucess\n");
   }
   else
   {
	   //APP_Serial_Debug("\n Memory Initialize Fails");
	   if(EFM_flash_init_count > MAX_FLASH_INITCOUNT)
	   {
		   while(1)
		   {
			   APP_Serial_Debug("\n Memory Initialize Fails Tried Max count");
			   HAL_Delay(2000);
		   }
	   }
	   EFM_flash_init_count++;
	   EFM_initialize();
   }
	//return FALSE;
}


/**
  * @brief This function is used to read a manufacturer ID from w25q128 external flash memory.
  * @param None
  * @retval : will return the 24bit manufacturing ID.
  */
UINT32 EFM_ReadID(void)
{
   UINT32 jedec_id = 0;
   UINT32 temp_jdc = 0;
   FLASH_IO_CS_LOW();
   EFM_WriteReadByte(SPIFLASH_ID_IREAD);
   temp_jdc = EFM_WriteReadByte(0xff);
   jedec_id = temp_jdc << 16;
   temp_jdc = EFM_WriteReadByte(0xff);
   jedec_id |= temp_jdc << 8;
   temp_jdc = EFM_WriteReadByte(0xff);
   jedec_id |= temp_jdc;
   FLASH_IO_CS_HIGH();
   return jedec_id;
}

/**
  * @brief This function is used to read a single byte of data from w25q128 external flash memory.
  * @param  addr:    w25q128 external flash memory address location from where to write.
  * @retval : uint8 data byte which is read from memory will be returning to the caller function.
  */
UINT8 EFM_Byte_Read(UINT32 r_addr)
{
   UINT8 rx_buffer = 0;
   FLASH_IO_CS_LOW();
   EFM_WriteReadByte(SPIFLASH_READ);
   EFM_WriteReadByte(r_addr >> 16);
   EFM_WriteReadByte(r_addr >> 8);
   EFM_WriteReadByte(r_addr);
   rx_buffer = EFM_WriteReadByte(0);
   FLASH_IO_CS_HIGH();
   return rx_buffer;
}

/**
  * @brief This function is used to disable the Block protected bits in status register if they enabled at the time of flash initialize.
  * @param None.
  * @retval None.
  */
void EFM_Disable_Write_Protected(void)
{
   EFM_Wp_count++;
   APP_Serial_Debug("write protected bit disabling \n ");
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(SPIFLASH_WRITEENABLE);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   HAL_Delay(10);
   UINT8 temp_status = EFM_ReadStatus();
   while(!((temp_status >> 1) & 0x01))
   {
	   HAL_Delay(1000);
	   temp_status = EFM_ReadStatus();
	   APP_Serial_Debug("\n stuck in EFM_WriteEnable");
   }
   APP_Serial_Debug("\n Write enable done");
   HAL_Delay(10);
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(0x01);
   EFM_WriteReadByte(0x00);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   if(EFM_Wp_count > MAX_WP_COUNT)
   {
	   while(1)
	   {
		   APP_Serial_Debug("\n Max Times Tried to clear Write Protect in w25q128 external flash memory");
		   HAL_Delay(1000);
	   }
   }
   else if((EFM_ReadStatus() & WRITE_PROTECTED_BITMASK) == WRITE_PROTECTED_BITMASK)
   {
	   EFM_Disable_Write_Protected();
   }
   else
   {
	   APP_Serial_Debug("write protected bit unset sucess\n ");
	   EFM_Wp_count = 0;
   }
}

/**
  * @brief This function is used to read the 8bits status register value.
  * @param None.
  * @retval return the status register byte.
  */
UINT8 EFM_ReadStatus(void)
{
   UINT8 read_status = 0;
   FLASH_IO_CS_LOW();
   EFM_WriteReadByte(SPIFLASH_STATUSREAD);
   read_status = EFM_WriteReadByte(0xff);
   read_status = EFM_WriteReadByte(0xff);
   read_status = EFM_WriteReadByte(0xff);
   FLASH_IO_CS_HIGH();
   return read_status;
}

/**
  * @brief This function is used to write a single byte of data into w25q128 external flash memory.
  * @param  Byte: data byte uint8 to write
            addr:    w25q128 external flash memory address location from where to write.
  * @retval None
  */
void EFM_Byte_Write(UINT8 write_byte, UINT32 write_addr)
{
   FLASH_IO_CS_LOW();
   EFM_WriteReadByte(SPIFLASH_WRITEENABLE);
   FLASH_IO_CS_HIGH();
   //HAL_Delay(10);
   while(EFM_ReadStatus() != 0x02)
   {
	   HAL_Delay(1000);
	   APP_Serial_Debug("\n stuck in write byte enable");
   }
   FLASH_IO_CS_LOW();
   EFM_WriteReadByte(SPIFLASH_BYTEPAGEPROGRAM);
   EFM_WriteReadByte(write_addr >> 16);
   EFM_WriteReadByte(write_addr >> 8);
   EFM_WriteReadByte(write_addr);
   EFM_WriteReadByte(write_byte);
   FLASH_IO_CS_HIGH();
}

/**
  * @brief This function is used to read the data from w25q128 external flash memory.
  * @param  buf: data buffer of UINT8
                addr:    w25q128 external flash memory address location from where to read.
                len : length of data to read.
  * @retval None
  */
UINT8 *EFM_Buffer_Read(UINT32 read_addr, UINT8 *read_buf, UINT16 read_len)
{
   UINT32 read_index = 0;
   FLASH_IO_CS_LOW();
   EFM_WriteReadByte(SPIFLASH_ARRAYREAD);
   EFM_WriteReadByte(read_addr >> 16);
   EFM_WriteReadByte(read_addr >> 8);
   EFM_WriteReadByte(read_addr);
   EFM_WriteReadByte(0);
   for(read_index = 0; read_index < read_len; ++read_index)
   {
	   read_buf[read_index] = EFM_WriteReadByte(0);
   }
   FLASH_IO_CS_HIGH();
   return read_buf;
}

/**
  * @brief This function is used to write the data in w25q128 external flash memory.
  * @param  buf: data buffer of uint8
                addr:    w25q128 external flash memory address location from where to write.
                len : length of data to write.
  * @retval None
  */
void EFM_Buffer_Write(UINT8 *write_buffer, UINT32 write_addr, UINT16 write_len)
{
   UINT8 temp_var = 0;
   UINT16 temp_len;
   UINT16 max_bytes = 256 - (write_addr % 256);  //writing the first bytes of data to complete the incomplete page first
   UINT16 off_set = 0;
   //APP_Serial_Debug("\n In EFM_Buffer_Write fun  ADDR: %d len: %d", addr,len);
   while(write_len > 0)
   {
	   temp_len = (write_len <= max_bytes) ? write_len : max_bytes;
	   FLASH_IO_CS_LOW();
	   HAL_Delay(10);
	   EFM_WriteReadByte(SPIFLASH_WRITEENABLE); //before writing the data we need to set write enable
	   FLASH_IO_CS_HIGH();
	   HAL_Delay(10);
	   while(EFM_ReadStatus() != 0x02)  //check the write enable bit in status register
	   {
		   HAL_Delay(1000);
		   APP_Serial_Debug("\n stuck in write buffer");
	   }
	   //APP_Serial_Debug("\n writing from Addr: %d Length: %d maxbytes: %d",addr,n,maxBytes);
	   FLASH_IO_CS_LOW();
	   EFM_WriteReadByte(SPIFLASH_BYTEPAGEPROGRAM);
	   EFM_WriteReadByte(write_addr >> 16);
	   EFM_WriteReadByte(write_addr >> 8);
	   EFM_WriteReadByte(write_addr);
	   for(UINT16 data_index = 0; data_index < temp_len; data_index++)
	   {
		   temp_var = ((uint8_t *)write_buffer)[off_set + data_index];
		   EFM_WriteReadByte(temp_var);
	   }
	   FLASH_IO_CS_HIGH();
	   while(EFM_ReadStatus() != 0x00)  //check the busy bit in status register for sucessfully write operation
	   {
		   //APP_Serial_Debug("\n stuck in write buffer busy bit check");
		   HAL_Delay(50);
	   }
	   write_addr += temp_len;
	   off_set += temp_len;
	   write_len -= temp_len;
	   max_bytes = 256;  //now the write is set to one page
   }
}


/**
  * @brief This function is used to write the Write Enable Instruction to w25q128 flash.
  * @param  None
  * @retval None
  */
void EFM_WriteEnable(void)
{
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(SPIFLASH_WRITEENABLE);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   HAL_Delay(10);
   UINT8 temp_enab = EFM_ReadStatus();
   while(!((temp_enab >> 1) & 0x01))
   {
	   HAL_Delay(1000);
	   temp_enab = EFM_ReadStatus();
	   APP_Serial_Debug("\n stuck in EFM_WriteEnable");
   }
}


/**
  * @brief This function is used to Erase the sector in external w25q128 flash memory..
  * @param  addr: start address location of sector, size of each sector is 4KB, ex: 0 is the address location of 1st sector
                    than 0+4096 = 4096, i.e 4096 will be the next sector address location.
  * @retval None
  */
void EFM_SectorErase(UINT32 erase_addr)
{
   APP_Serial_Debug("\n Erasing sector Addr: %Xh",erase_addr);
   EFM_WriteEnable();
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(SPIFLASH_BLOCKERASE_4K);
   EFM_WriteReadByte(erase_addr >> 16);
   EFM_WriteReadByte(erase_addr >> 8);
   EFM_WriteReadByte(erase_addr);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   UINT8 enable_status = EFM_ReadStatus();
   while(enable_status != 0x00)
   {
		HAL_Delay(1000);
		enable_status = EFM_ReadStatus();
   }
}

/**
  * @brief This function is used to Erase the full chip external w25q128 flash memory..
  * @param None
  * @retval None
  */
void EFM_FullChipErase(void)
{

   EFM_WriteEnable();

   FLASH_IO_CS_LOW();
   HAL_Delay(50);
   EFM_WriteReadByte(SPIFLASH_CHIPERASE);
   HAL_Delay(50);
   FLASH_IO_CS_HIGH();

   while(EFM_ReadStatus() != 0x00)
   {
	   HAL_Delay(200);
	   APP_Serial_Debug("x");
   }

}


/**
  * @brief This function is used to Erase the Application Firmware Memory From External Flash.
  * @param None
  * @retval None
  */
void EFM_Application_Erase(void)
{
   APP_Serial_Debug("Application Firmware File From External Flash Erasing Started.");
   UINT32 app_startaddr = APPLICATION_FW_START_ADDR;
   while(app_startaddr < APPLICATION_FW_END_ADDR)
   {
	   EFM_SectorErase(app_startaddr);
	   app_startaddr += SECTORSIZE;
	   HAL_Delay(1000);
   }
   APP_Serial_Debug("Application Firmware File From External Flash Erase Done.");
}

/**
  * @brief This function is used as printf to send the data serial to serial terminal with UART2.
  * @param None
  * @retval None
  */
void APP_Serial_Debug(const char* format,...)
{
   UINT8 debug_buff[100];
   va_list list_args;
   va_start(list_args,format);
   vsprintf((CHAR *)debug_buff,format,list_args);
   HAL_UART_Transmit_IT(&huart2,(UINT8 *)debug_buff,strlen((CINT8 *)debug_buff));
   HAL_Delay(50);
   va_end(list_args);
}


/**
  * @brief This function is used write the application bin file in external flash for Testing.
  * @param None
  * @retval None
  */
void EFM_OTA_Testing_Fun(UINT8 *app_array_ptr, UINT32 data_size)
{
   UINT8 temp_buff[ONE_KB + 10];
   UINT32 a_index = 0;
   UINT32 data_fetech_size = ONE_KB;
   APP_Serial_Debug("size of Data is :%d",data_size);
   UINT32 flash_addr = APPLICATION_FW_START_ADDR;
   OTA_Set_Data_U32(data_size,APP_FW_SIZE);
   EFM_Application_Erase();
   while(a_index < data_size)
   {
	   if((data_size - a_index) < ONE_KB)
	   {
		   data_fetech_size =  data_size - a_index;
	   }
	   else
	   {
		   data_fetech_size = ONE_KB;
	   }
	   APP_Serial_Debug("\nFetching Data from RAM ADDR[%d] Len[%d]",a_index,data_fetech_size);
	   memset(temp_buff,0,sizeof(temp_buff));
	   memcpy(temp_buff,&app_array_ptr[a_index],data_fetech_size);
	   APP_Serial_Debug(" writing Data to EFM ADDR[%d] Len[%d]",flash_addr,data_fetech_size);
	   EFM_Buffer_Write(temp_buff,flash_addr,data_fetech_size);
	   HAL_Delay(1000);
	   a_index += data_fetech_size;
	   flash_addr += data_fetech_size;
   }
   APP_Serial_Debug("\n Data write SUCESS");
   PFD_Program_Application();
}


/**
  * @brief This function is to Unlock the sector of external flash memory.
  * @param None
  * @retval None
  */
void EFM_UNlock_Flash(void)
{
   UINT8 temp_status = EFM_ReadStatus();
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(SPIFLASH_WRITEENABLE);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   HAL_Delay(10);
   temp_status = EFM_ReadStatus();
   while (!((temp_status >> 1) & 0x01))
   {
	   HAL_Delay(1000);
	   temp_status = EFM_ReadStatus();
	   APP_Serial_Debug("\n stuck in EFM_WriteEnable");
   }
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(0x98);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   HAL_Delay(100);
   while (!((temp_status >> 1) & 0x01))
   {
	   HAL_Delay(1000);
	   temp_status = EFM_ReadStatus();
	   APP_Serial_Debug("\n stuck in EFM_WriteEnable");
   }
   FLASH_IO_CS_LOW();
   HAL_Delay(10);
   EFM_WriteReadByte(0x04);
   HAL_Delay(10);
   FLASH_IO_CS_HIGH();
   HAL_Delay(10);
}


