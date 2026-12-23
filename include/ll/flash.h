#ifndef _LL_FLASH_H_
#define _LL_FLASH_H_

/*
 *  RP2040 FLASH LL Driver
 *  Martin Kopka 2025
 *
 *  Erases and programs the external QSPI flash with the bootrom functions, XIP is restored with a RAM copy of boot2 afterwards.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define FLASH_PAGE_SIZE     (1u << 8)       // programming unit [B]
#define FLASH_SECTOR_SIZE   (1u << 12)      // smallest erase unit [B]
#define FLASH_BLOCK_SIZE    (1u << 16)      // block erase unit [B]

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// erases a range of flash (offset from the start of flash); flash_offset must be aligned to a 4096 byte sector and count must be a multiple of 4096
// uses 64 kB block erase where aligned; returns false if the arguments are invalid or the bootrom functions are not available (nothing is erased)
// CAUTION: interrupts are disabled for the whole operation, typically 45 ms per sector and 150 ms per block, up to 2 s per block (W25Q flash values)
// CAUTION: core 1 and DMA must not access flash during the operation
bool SRAM_FUNC flash_range_erase(uint32_t flash_offset, uint32_t count);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// programs a range of flash (offset from the start of flash); flash_offset must be aligned to a 256 byte page and count must be a multiple of 256
// returns false if the arguments are invalid, the data is located in flash or the bootrom functions are not available (nothing is programmed)
// CAUTION: interrupts are disabled for the whole operation (about 1 ms per page); core 1 and DMA must not access flash during the operation
bool SRAM_FUNC flash_range_program(uint32_t flash_offset, const uint8_t *data, uint32_t count);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_FLASH_H_ */
