#ifndef _LL_BOOTROM_H_
#define _LL_BOOTROM_H_

/*
 *  RP2040 BOOTROM LL Driver
 *  Martin Kopka 2025
 *
 *  The bootrom functions are looked up on the first call of bootrom_get_functions() (no initialization needed), the pointers are kept in SRAM.
 *  The bootrom functions can be called while XIP is disabled (they run from ROM).
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

// bootrom contents at fixed addresses
#define BOOTROM_MAGIC_OFFSET            0x10    // 'M', 'u', 0x01
#define BOOTROM_VERSION_OFFSET          0x13    // bootrom version (1 = B0, 2 = B1, 3 = B2)
#define BOOTROM_FUNC_TABLE_OFFSET       0x14    // 16-bit pointer to the public function lookup table
#define BOOTROM_DATA_TABLE_OFFSET       0x16    // 16-bit pointer to the public data lookup table
#define BOOTROM_TABLE_LOOKUP_OFFSET     0x18    // 16-bit pointer to the table lookup function

// two-character codes of the bootrom functions
#define ROM_TABLE_CODE(c1, c2) ((c1) | ((c2) << 8))

#define ROM_FUNC_CONNECT_INTERNAL_FLASH     ROM_TABLE_CODE('I', 'F')
#define ROM_FUNC_FLASH_EXIT_XIP             ROM_TABLE_CODE('E', 'X')
#define ROM_FUNC_FLASH_RANGE_ERASE          ROM_TABLE_CODE('R', 'E')
#define ROM_FUNC_FLASH_RANGE_PROGRAM        ROM_TABLE_CODE('R', 'P')
#define ROM_FUNC_FLASH_FLUSH_CACHE          ROM_TABLE_CODE('F', 'C')
#define ROM_FUNC_FLASH_ENTER_CMD_XIP        ROM_TABLE_CODE('C', 'X')
#define ROM_FUNC_RESET_USB_BOOT             ROM_TABLE_CODE('U', 'B')

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// bootrom functions (datasheet 2.8.3.1)
typedef struct {

    void (*connect_internal_flash)(void);                                                       // restores the QSPI pads and connects the SSI to them
    void (*flash_exit_xip)(void);                                                               // sets the SSI to serial mode and issues the XIP exit sequence
    void (*flash_range_erase)(uint32_t addr, uint32_t count, uint32_t block_size, uint8_t block_cmd); // erases count bytes from addr (offset from flash start)
    void (*flash_range_program)(uint32_t addr, const uint8_t *data, uint32_t count);           // programs count bytes from addr (offset from flash start)
    void (*flash_flush_cache)(void);                                                            // flushes and enables the XIP cache, releases the CSn forcing
    void (*flash_enter_cmd_xip)(void);                                                          // slow but widely supported XIP mode (03h serial read)
    void (*reset_usb_boot)(uint32_t gpio_activity_pin_mask, uint32_t disable_interface_mask);  // resets the chip into the USB bootloader (BOOTSEL)

} bootrom_functions_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// reads a byte from the bootrom
static inline uint8_t bootrom_read_byte(uint32_t rom_address) {

    // the bootrom starts at address 0, the compiler takes the small constant addresses for invalid pointers
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Warray-bounds"
    return (*(const volatile uint8_t *)rom_address);
    #pragma GCC diagnostic pop
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a 16-bit pointer from the bootrom tables
static inline void *bootrom_read_pointer(uint32_t rom_address) {

    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Warray-bounds"
    return ((void *)(uintptr_t)*(const volatile uint16_t *)rom_address);
    #pragma GCC diagnostic pop
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the bootrom version (1 = B0, 2 = B1, 3 = B2 chip revision)
static inline uint8_t bootrom_get_version(void) {return (bootrom_read_byte(BOOTROM_VERSION_OFFSET));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the bootrom functions; looks them up on the first call
// returns NULL if the bootrom magic number does not match or a function is missing
const bootrom_functions_t *bootrom_get_functions(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets the chip into the USB bootloader (BOOTSEL mode); does not return on success
// gpio_activity_pin_mask: 0 or a single bit of the GPIO driven high on mass storage activity
// disable_interface_mask: 0 enables both USB interfaces, 1 disables the mass storage interface, 2 disables the PICOBOOT interface
// returns false if the bootrom function is not available
bool bootrom_reset_usb_boot(uint32_t gpio_activity_pin_mask, uint32_t disable_interface_mask);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_BOOTROM_H_ */
