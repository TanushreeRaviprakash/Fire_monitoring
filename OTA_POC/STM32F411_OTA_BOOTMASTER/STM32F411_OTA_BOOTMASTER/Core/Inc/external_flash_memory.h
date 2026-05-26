/**
 * @file external_flash_memory.h
 * @brief Contain the Data/Function prototype for external_flash_memory.
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	25-Jul-2023	Added Created external_flash_memory file.

 */
#ifndef EXTERNAL_FLASH_MEMORY_H
#define EXTERNAL_FLASH_MEMORY_H


/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#ifndef MAIN_H_
#include "main.h"
#endif

/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */


/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
/* ----- w25q128 Flash memory details ------*/
#define TOTAL_MEMORY_SIZE_INBYTES (TOTAL_PAGES * PAGE_SIZE)  //4MB
#define PAGE_SIZE      256   //Bytes
#define TOTAL_PAGES    65536 //Bytes
#define TOTAL_SECTORS  4096  //Bytes
#define SECTORSIZE     4096  //Bytes
#define ONE_KB         1024  //Bytes
#define TWO_KB         (ONE_KB * 2)
#define THREE_KB       (ONE_KB * 3)
#define FOUR_KB        (ONE_KB * 4)
#define WRITE_PROTECTED_BITMASK 0x1C
#define MAX_WP_COUNT 5
#define MAX_FLASH_INITCOUNT 3
#define W25Q128_FLASH_MID_1 0xEF4018  //winbound flash w25q128 manufacturer Id.
#define W25Q128_FLASH_MID_2 0xEF4017  //winbound flash w25q128 manufacturer Id.
#define W25Q128_HOT_BYTE_ADDR 4090
#define TRUE  1
#define FALSE 0

/* ----- W25Q128 External Flash Memory Allocation ---------*/
#define W25Q128_FLASH_START_ADDRESS  0x000000                                  // sector 0 start address.
#define SYSTEM_SETTINGS_SECTOR  (W25Q128_FLASH_START_ADDRESS + SECTORSIZE)     // using sector 1 for settings.
#define APPLICATION_FW_START_ADDR  (SYSTEM_SETTINGS_SECTOR + SECTORSIZE)       //start address of application code storage.
#define APPLICATION_SIZE (SECTORSIZE*16) //32KB allocating for application firmware storage in external flash memory.
#define APPLICATION_FW_END_ADDR (APPLICATION_FW_START_ADDR + APPLICATION_SIZE) //End address of application code storage.

// Up to 256 bytes can be programmed at a time i.e one page,
// Pages can be erased in group of 16 (4KB sector erase), 128(32KB Block erase) , 256(64KB block erase), chip erase

/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
void EFM_Byte_Write(UINT8 write_byte, UINT32 write_addr);
void EFM_Buffer_Write(UINT8 *write_buffer, UINT32 write_addr, UINT16 write_len);
void EFM_SectorErase(UINT32 addr);
void EFM_FullChipErase(void);
void EFM_Disable_Write_Protected(void);
void EFM_initialize(void);
void APP_Serial_Debug(const char* format,...);
UINT8 *EFM_Buffer_Read(UINT32 read_addr, UINT8 *read_buf, UINT16 read_len);
UINT8 EFM_Byte_Read(UINT32 r_addr);
void EFM_Application_Erase(void);
void EFM_OTA_Testing_Fun(UINT8 *app_array_ptr, UINT32 data_size);


#endif /* EXTERNAL_FLASH_MEMORY_H */
/** @} */
