
/*
 *  RP2040 BOOTROM LL Driver
 *  Martin Kopka 2025
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/bootrom.h"

#include <stddef.h>

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

typedef void *(*rom_table_lookup_t)(uint16_t *table, uint32_t code);  // bootrom table lookup function

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static bootrom_functions_t functions;           // bootrom function pointers
static bool functions_valid = false;            // the function pointers have been looked up

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static void *__lookup(uint32_t code);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// returns the bootrom functions; looks them up on the first call
// returns NULL if the bootrom magic number does not match or a function is missing
const bootrom_functions_t *bootrom_get_functions(void) {

    if (functions_valid) return (&functions);

    // check the magic number before using the bootrom tables
    if ((bootrom_read_byte(BOOTROM_MAGIC_OFFSET)     != 'M') ||
        (bootrom_read_byte(BOOTROM_MAGIC_OFFSET + 1) != 'u') ||
        (bootrom_read_byte(BOOTROM_MAGIC_OFFSET + 2) != 0x01)) return (NULL);

    functions.connect_internal_flash = __lookup(ROM_FUNC_CONNECT_INTERNAL_FLASH);
    functions.flash_exit_xip         = __lookup(ROM_FUNC_FLASH_EXIT_XIP);
    functions.flash_range_erase      = __lookup(ROM_FUNC_FLASH_RANGE_ERASE);
    functions.flash_range_program    = __lookup(ROM_FUNC_FLASH_RANGE_PROGRAM);
    functions.flash_flush_cache      = __lookup(ROM_FUNC_FLASH_FLUSH_CACHE);
    functions.flash_enter_cmd_xip    = __lookup(ROM_FUNC_FLASH_ENTER_CMD_XIP);
    functions.reset_usb_boot         = __lookup(ROM_FUNC_RESET_USB_BOOT);

    if ((functions.connect_internal_flash == NULL) || (functions.flash_exit_xip == NULL) || (functions.flash_range_erase == NULL) ||
        (functions.flash_range_program == NULL) || (functions.flash_flush_cache == NULL) || (functions.flash_enter_cmd_xip == NULL) ||
        (functions.reset_usb_boot == NULL)) return (NULL);

    functions_valid = true;
    return (&functions);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets the chip into the USB bootloader (BOOTSEL mode); does not return on success
// gpio_activity_pin_mask: 0 or a single bit of the GPIO driven high on mass storage activity
// disable_interface_mask: 0 enables both USB interfaces, 1 disables the mass storage interface, 2 disables the PICOBOOT interface
// returns false if the bootrom function is not available
bool bootrom_reset_usb_boot(uint32_t gpio_activity_pin_mask, uint32_t disable_interface_mask) {

    const bootrom_functions_t *rom = bootrom_get_functions();
    if (rom == NULL) return (false);

    rom->reset_usb_boot(gpio_activity_pin_mask, disable_interface_mask);
    return (false);     // not reached
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// looks up a bootrom function by its two-character code, returns NULL if it does not exist
static void *__lookup(uint32_t code) {

    rom_table_lookup_t rom_table_lookup = (rom_table_lookup_t)bootrom_read_pointer(BOOTROM_TABLE_LOOKUP_OFFSET);
    uint16_t *func_table = (uint16_t *)bootrom_read_pointer(BOOTROM_FUNC_TABLE_OFFSET);

    return (rom_table_lookup(func_table, code));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
