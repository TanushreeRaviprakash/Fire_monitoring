/**
 * @file program_flash_driver.h
 * @brief Contain the Data/Function prototype for program_flash_driver.
 * @addtogroup NA.
 * @bug Mention bugs if any
 * @{
 * Software Version History:
 *
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	18-Jul-2023	Added Created program flash driver file.
 
 */
#ifndef PROGRAM_FLASH_DRIVER_H
#define PROGRAM_FLASH_DRIVER_H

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
#define ADDR_FLASH_SECTOR_0   0x08000000  // 0x0800 3FFF 16 Kbytes
#define ADDR_FLASH_SECTOR_1   0x08004000  // 0x0800 7FFF 16 Kbytes
#define ADDR_FLASH_SECTOR_2   0x08008000  // 0x0800 BFFF 16 Kbytes
#define ADDR_FLASH_SECTOR_3   0x0800C000  // 0x0800 FFFF 16 Kbytes
#define ADDR_FLASH_SECTOR_4   0x08010000  // 0x0801 FFFF 64 Kbytes
#define ADDR_FLASH_SECTOR_5   0x08020000  // 0x0803 FFFF 128 Kbytes
#define ADDR_FLASH_SECTOR_6   0x08040000  // 0x0805 FFFF 128 Kbytes
#define ADDR_FLASH_SECTOR_7   0x08060000  // 0x0807 FFFF 128 Kbytes
#define APPICATION_ADDRESS (UINT32) ADDR_FLASH_SECTOR_4     // Application code starts from here.

#define APPLICATION_SECTORS_NUMBER 4
#define APPLICATION_ERASE_SECTORS_COUNT 4
#define MAX_READ_FLASH_DATA 1024

/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
 void PFD_Firmware_To_Run(void);
 void PFD_Write_Flash(UINT32 program_write_address, UINT8 *proggram_data, UINT32 program_datasize);
 void PFD_Erase_Application(void);
 void PFD_Program_Application(void);
 typedef void(*pFunction)(void);
 void PFD_Firmware_Update_Check(void);

#endif /* PROGRAM_FLASH_DRIVER_H */
/** @} */
