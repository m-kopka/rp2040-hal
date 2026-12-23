
/*
 *  RP2040 FLASH LL Driver
 *  Martin Kopka 2025
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/flash.h"
#include "ll/bootrom.h"

#include <stddef.h>

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define FLASH_BLOCK_ERASE_CMD   0xd8    // 64 kB block erase command
#define BOOT2_SIZE_WORDS        64      // boot2 size including its CRC (256 B)

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static uint32_t boot2_ram_copy[BOOT2_SIZE_WORDS];   // RAM copy of boot2 to restore the fast XIP mode after a flash operation
static bool boot2_ram_copy_valid = false;           // boot2 has been copied

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static void __copy_boot2_to_ram(void);
static void SRAM_FUNC __enable_xip_via_boot2(void);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// erases a range of flash (offset from the start of flash); flash_offset must be aligned to a 4096 byte sector and count must be a multiple of 4096
// uses 64 kB block erase where aligned; returns false if the arguments are invalid or the bootrom functions are not available (nothing is erased)
// CAUTION: interrupts are disabled for the whole operation, typically 45 ms per sector and 150 ms per block, up to 2 s per block (W25Q flash values)
// CAUTION: core 1 and DMA must not access flash during the operation
bool SRAM_FUNC flash_range_erase(uint32_t flash_offset, uint32_t count) {

    if (((flash_offset % FLASH_SECTOR_SIZE) != 0) || ((count % FLASH_SECTOR_SIZE) != 0) || (count == 0)) return (false);

    // everything that reads flash happens before XIP is disabled
    const bootrom_functions_t *rom = bootrom_get_functions();
    if (rom == NULL) return (false);

    __copy_boot2_to_ram();

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // no flash accesses after this point; prevent compiler memory access reordering
    asm volatile ("" : : : "memory");

    rom->connect_internal_flash();
    rom->flash_exit_xip();
    rom->flash_range_erase(flash_offset, count, FLASH_BLOCK_SIZE, FLASH_BLOCK_ERASE_CMD);
    rom->flash_flush_cache();
    __enable_xip_via_boot2();

    __set_PRIMASK(primask);
    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// programs a range of flash (offset from the start of flash); flash_offset must be aligned to a 256 byte page and count must be a multiple of 256
// returns false if the arguments are invalid, the data is located in flash or the bootrom functions are not available (nothing is programmed)
// CAUTION: interrupts are disabled for the whole operation (about 1 ms per page); core 1 and DMA must not access flash during the operation
bool SRAM_FUNC flash_range_program(uint32_t flash_offset, const uint8_t *data, uint32_t count) {

    if (((flash_offset % FLASH_PAGE_SIZE) != 0) || ((count % FLASH_PAGE_SIZE) != 0) || (count == 0)) return (false);
    if (((uintptr_t)data >> 28) == (XIP_BASE >> 28)) return (false);   // the data cannot be read from flash while XIP is disabled

    // everything that reads flash happens before XIP is disabled
    const bootrom_functions_t *rom = bootrom_get_functions();
    if (rom == NULL) return (false);

    __copy_boot2_to_ram();

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // no flash accesses after this point; prevent compiler memory access reordering
    asm volatile ("" : : : "memory");

    rom->connect_internal_flash();
    rom->flash_exit_xip();
    rom->flash_range_program(flash_offset, data, count);
    rom->flash_flush_cache();
    __enable_xip_via_boot2();

    __set_PRIMASK(primask);
    return (true);
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// copies boot2 from the start of flash to RAM (once)
static void __copy_boot2_to_ram(void) {

    if (boot2_ram_copy_valid) return;

    const volatile uint32_t *copy_from = (uint32_t *)XIP_BASE;
    for (int i = 0; i < BOOT2_SIZE_WORDS; i++) boot2_ram_copy[i] = copy_from[i];

    asm volatile ("" : : : "memory");
    boot2_ram_copy_valid = true;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// restores the fast XIP mode by calling the RAM copy of boot2 (it returns when called with a non-zero LR)
static void SRAM_FUNC __enable_xip_via_boot2(void) {

    ((void (*)(void))((uintptr_t)boot2_ram_copy + 1))();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
