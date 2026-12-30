
/*
 *  RP2040 linker script memory config definition for generic projects
 *  Martin Kopka 2026
 *
 *  for use with 2MB external FLASH chips such as W25Q16
*/

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/

MEMORY {

    FLASH(rx) : ORIGIN = 0x10000000, LENGTH = 2048k
    SRAM(rwx) : ORIGIN = 0x20000000, LENGTH = 264k
}

_flash_size = LENGTH(FLASH);    /* size of the entire flash memory [B], used by FLASH_Size and FLASH_End in address_map.h */

INCLUDE rp2040_sections.ld

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/
