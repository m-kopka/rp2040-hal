#ifndef _LL_RESETS_H_
#define _LL_RESETS_H_

/*
 *  RP2040 Subsystem resets LL driver
 *  Martin Kopka 2022
 *
 *  The reset controller allows software control of the resets to all of the peripherals that are not critical to boot the processor in RP2040. This includes:
 *
 *  • USB Controller
 *  • PIO
 *  • Peripherals such as UART, I2C, SPI, PWM, Timer, ADC
 *  • PLLs
 *  • IO and Pad registers
 *
 *  Every peripheral reset by the reset controller is held in reset at power-up. It is up to software to deassert the reset of peripherals it intends to use.
 *
 *  Blocks are specified either by RESETS_x bits (several can be ORed together) or by the peripheral's register block pointer.
 *  JTAG has no register block and can only be reset by its bit (RESETS_JTAG).
 *  Pointers to blocks without a reset map to 0, for which all functions do nothing.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// resets specified hardware block (or multiple blocks)
static force_inline void resets_reset_block(uint32_t block) {

    set_bits_atomic(RESETS->RESET, block);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// brings specified hardware block (or multiple blocks) out of reset and waits until all of them are out of reset
static force_inline void resets_unreset_block(uint32_t block) {

    clear_bits_atomic(RESETS->RESET, block);

    // wait for the reset to become deasserted in all specified blocks
    while ((RESETS->RESET_DONE & block) != block);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets specified hardware block (or multiple blocks) and then brings it out of reset
static force_inline void resets_reset_and_unreset_block(uint32_t block) {

    resets_reset_block(block);
    resets_unreset_block(block);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if any of the specified hardware blocks is held in reset
static force_inline bool resets_block_is_in_reset(uint32_t block) {return ((RESETS->RESET & block) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the watchdog to reset specified hardware block (or multiple blocks)
static force_inline void resets_enable_block_watchdog_reset(uint32_t block) {

    set_bits_atomic(RESETS->WDSEL, block);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the watchdog reset of specified hardware block (or multiple blocks)
static force_inline void resets_disable_block_watchdog_reset(uint32_t block) {

    clear_bits_atomic(RESETS->WDSEL, block);
}

//---- PERIPHERAL POINTER FUNCTIONS ------------------------------------------------------------------------------------------------------------------------------

// returns the RESETS bit of a peripheral specified by its register block pointer (e.g. UART0, PLL_SYS) or 0 if the block has no reset
// resolved at compile time when called with a constant pointer; at runtime it is a range check and a table lookup
// APB peripherals are spaced 0x4000 apart and AHB peripherals 0x100000 apart, so the table index is derived from the address
// any address inside a block maps to that block; blocks without a reset (CLOCKS, RESETS, PSM, XOSC, WATCHDOG, ROSC, VREG, XIP_AUX, SIO) return 0
static force_inline uint32_t resets_peripheral_to_block(const void *peripheral) {

    static const uint32_t apb_resets[] = {

        [(SYSINFO_Base - APB_Base) >> 14]    = RESETS_SYSINFO,
        [(SYSCFG_Base - APB_Base) >> 14]     = RESETS_SYSCFG,
        [(IO_BANK0_Base - APB_Base) >> 14]   = RESETS_IO_BANK0,
        [(IO_QSPI_Base - APB_Base) >> 14]    = RESETS_IO_QSPI,
        [(PADS_BANK0_Base - APB_Base) >> 14] = RESETS_PADS_BANK0,
        [(PADS_QSPI_Base - APB_Base) >> 14]  = RESETS_PADS_QSPI,
        [(PLL_SYS_Base - APB_Base) >> 14]    = RESETS_PLL_SYS,
        [(PLL_USB_Base - APB_Base) >> 14]    = RESETS_PLL_USB,
        [(BUSCTRL_Base - APB_Base) >> 14]    = RESETS_BUSCTRL,
        [(UART0_Base - APB_Base) >> 14]      = RESETS_UART0,
        [(UART1_Base - APB_Base) >> 14]      = RESETS_UART1,
        [(SPI0_Base - APB_Base) >> 14]       = RESETS_SPI0,
        [(SPI1_Base - APB_Base) >> 14]       = RESETS_SPI1,
        [(I2C0_Base - APB_Base) >> 14]       = RESETS_I2C0,
        [(I2C1_Base - APB_Base) >> 14]       = RESETS_I2C1,
        [(ADC_Base - APB_Base) >> 14]        = RESETS_ADC,
        [(PWM_Base - APB_Base) >> 14]        = RESETS_PWM,
        [(TIMER_Base - APB_Base) >> 14]      = RESETS_TIMER,
        [(RTC_Base - APB_Base) >> 14]        = RESETS_RTC,
        [(TBMAN_Base - APB_Base) >> 14]      = RESETS_TBMAN,
    };

    static const uint32_t ahb_resets[] = {

        [(DMA_Base - AHB_Base) >> 20]     = RESETS_DMA,
        [(USBCTRL_Base - AHB_Base) >> 20] = RESETS_USBCTRL,
        [(PIO0_Base - AHB_Base) >> 20]    = RESETS_PIO0,
        [(PIO1_Base - AHB_Base) >> 20]    = RESETS_PIO1,
    };

    uintptr_t apb_offset = (uintptr_t)peripheral - APB_Base;    // wraps to a large number for addresses below APB_Base
    uintptr_t ahb_offset = (uintptr_t)peripheral - AHB_Base;    // wraps to a large number for addresses below AHB_Base

    if      (apb_offset < (countof(apb_resets) << 14)) return (apb_resets[apb_offset >> 14]);
    else if (ahb_offset < (countof(ahb_resets) << 20)) return (ahb_resets[ahb_offset >> 20]);
    else return (0);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets the specified peripheral by its register block pointer
static force_inline void resets_reset_peripheral(const void *peripheral) {

    resets_reset_block(resets_peripheral_to_block(peripheral));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// brings the specified peripheral out of reset by its register block pointer
static force_inline void resets_unreset_peripheral(const void *peripheral) {

    resets_unreset_block(resets_peripheral_to_block(peripheral));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets and brings the specified peripheral out of reset by its register block pointer
static force_inline void resets_reset_and_unreset_peripheral(const void *peripheral) {

    resets_reset_and_unreset_block(resets_peripheral_to_block(peripheral));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the specified peripheral is held in reset
static force_inline bool resets_peripheral_is_in_reset(const void *peripheral) {return (resets_block_is_in_reset(resets_peripheral_to_block(peripheral)));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the watchdog to reset the specified peripheral
static force_inline void resets_enable_peripheral_watchdog_reset(const void *peripheral) {

    resets_enable_block_watchdog_reset(resets_peripheral_to_block(peripheral));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the watchdog reset of the specified peripheral
static force_inline void resets_disable_peripheral_watchdog_reset(const void *peripheral) {

    resets_disable_block_watchdog_reset(resets_peripheral_to_block(peripheral));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_RESETS_H_ */
