
/*
 *  RP2040 startup code
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/resets.h"
#include <stddef.h>

//---- LINKER SCRIPT SYMBOLS -------------------------------------------------------------------------------------------------------------------------------------

extern uint32_t _sram_text_load;    // start address of .sram_text segment in FLASH
extern uint32_t _sram_text_start;   // start address of .sram_text segment in SRAM
extern uint32_t _sram_text_end;     //   end address of .sram_text segment in SRAM

extern uint32_t _data_load;         // start address of .data segment in FLASH (load address)
extern uint32_t _data_start;        // start address of .data segment in SRAM
extern uint32_t _data_end;          //   end address of .data segment in SRAM

extern uint32_t _bss_start;         // start address of .bss segment in SRAM
extern uint32_t _bss_end;           //   end address of .bss segment in SRAM

extern uint32_t _vector_table;      // start address of the vector table in FLASH

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

extern int main(void);
static void __reset_chip(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// entry point executed by the CPU after reset
__attribute__((optimize("no-tree-loop-distribute-patterns")))   // do not optimize this into calls to memcpy() and memset(). Application may overload those to who knows what, and the startup suddenly fails
void Reset_Handler(void) {

    // use this program's vector table: boot2 leaves VTOR at flash offset 0x100, where an application linked behind a bootloader
    // has only the stack pointer and the reset vector
    SCB->VTOR = (uint32_t)&_vector_table;

    __reset_chip();     // chip-level power-on state, a core reset (debugger, NVIC_SystemReset()) does not restore it

    // copy the .data segment from FLASH to SRAM (initialized data)
    uint32_t *source      = &_data_load;
    uint32_t *destination = &_data_start;
    while (destination < &_data_end) *destination++ = *source++;

    // zero the .bss segment in SRAM (zero-initialized data)
    destination = &_bss_start;
    while (destination < &_bss_end) *destination++ = 0x00000000;

    // copy .sram_text segment from FLASH to SRAM
    source      = &_sram_text_load;
    destination = &_sram_text_start;
    while (destination < &_sram_text_end) *destination++ = *source++;

    main();     // branch to main

    // main should not return
    NVIC_SystemReset();
    while (1);
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// puts the chip-level state into its power-on state, as the reset of an STM32 does: only the ROSC runs, clk_ref and clk_sys run from it,
// all other clocks are stopped, every peripheral except the QSPI flash interface is held in reset, the XOSC and the watchdog are stopped,
// the SIO GPIO outputs are cleared and the core voltage is at its default
// an RP2040 core reset (debugger, NVIC_SystemReset()) resets the processor only and leaves all of this as the previous program set it,
// e.g. a DMA channel still writing to SRAM would corrupt the new .data and .bss
// the processor state (core registers, NVIC, SysTick, MPU) is not touched: a core reset restores it, a bootloader restores it before its jump
// CAUTION: runs before .data, .bss and .sram_text are initialized: registers and inline functions only, no global variables
__attribute__((optimize("no-tree-loop-distribute-patterns")))
static void __reset_chip(void) {

    // stop the clock failure recovery, it could switch clk_sys on its own during the sequence
    CLOCKS->RESUS.CTRL = 0;

    // the ROSC must run before clk_ref can switch to it (the glitchless mux needs both clocks running)
    if (bit_is_clear(ROSC->STATUS, ROSC_STATUS_STABLE)) {

        write_masked(ROSC->CTRL, ROSC_CTRL_ENABLE_Val_ENABLE, ROSC_CTRL_ENABLE_Msk);
        while (bit_is_clear(ROSC->STATUS, ROSC_STATUS_STABLE));        // internal oscillator, a few us
    }

    // clk_ref to the ROSC first: clk_sys then switches to a clk_ref that is known to run
    // the waits are unbounded: both sources run (the old one is clocking the chip), the switch takes a few cycles
    clear_bits(CLOCKS->CLK[clk_ref].CTRL, CLK_CTRL_SRC_Msk);           // SRC = ROSC (glitchless)
    while (CLOCKS->CLK[clk_ref].SELECTED != (1u << 0));

    clear_bits(CLOCKS->CLK[clk_sys].CTRL, CLK_CTRL_SRC_Msk);           // SRC = clk_ref (glitchless)
    while (CLOCKS->CLK[clk_sys].SELECTED != (1u << 0));

    // reset values: AUXSRC can change now that the auxiliary inputs are not selected, divide by 1
    CLOCKS->CLK[clk_ref].CTRL = 0;
    CLOCKS->CLK[clk_ref].DIV  = (1u << CLK_DIV_INT_Pos);
    CLOCKS->CLK[clk_sys].CTRL = 0;
    CLOCKS->CLK[clk_sys].DIV  = (1u << CLK_DIV_INT_Pos);

    // stop the other clock generators cleanly, then write their reset values (the AUXSRC mux is not glitchless, but every consumer is reset below)
    static const uint8_t aux_clocks[] = {clk_gpout0, clk_gpout1, clk_gpout2, clk_gpout3, clk_peri, clk_usb, clk_adc, clk_rtc};

    for (uint32_t i = 0; i < sizeof(aux_clocks); i++) clear_bits(CLOCKS->CLK[aux_clocks[i]].CTRL, CLK_CTRL_ENABLE);

    for (uint32_t i = 0; i < sizeof(aux_clocks); i++) {

        CLOCKS->CLK[aux_clocks[i]].CTRL = 0;
        if (aux_clocks[i] != clk_peri) CLOCKS->CLK[aux_clocks[i]].DIV = (1u << CLK_DIV_INT_Pos);   // clk_peri has no divider
    }

    // hold every peripheral in reset (the power-on state) except the QSPI flash interface this code runs from, the PLLs are unused now
    resets_reset_block(RESETS_ALL & ~(RESETS_IO_QSPI | RESETS_PADS_QSPI));

    // stop the XOSC, nothing uses it now
    write_masked(XOSC->CTRL, XOSC_CTRL_ENABLE_Val_DISABLE, XOSC_CTRL_ENABLE_Msk);

    // stop the watchdog and its tick (timebase_start_tick() starts the tick again)
    clear_bits(WATCHDOG->CTRL, WATCHDOG_CTRL_ENABLE);
    WATCHDOG->TICK = 0;

    // SIO GPIO outputs: not in RESETS, a pin switched to the SIO function later would drive the previous program's level (the QSPI pins are not touched)
    SIO->GPIO_OE = 0;
    SIO->GPIO_OUT = 0;

    // core voltage back to the default 1.10 V (lowering it is safe now that clk_sys runs from the ROSC) and the default brown-out detection
    VREG_AND_CHIP_RESET->VREG = VREG_VREG_VSEL_Val_1V10 | VREG_VREG_EN;
    VREG_AND_CHIP_RESET->BOD  = VREG_BOD_VSEL_Val_0V860 | VREG_BOD_EN;
}

//---- WEAK FALLBACK FUNCTIONS -----------------------------------------------------------------------------------------------------------------------------------

// GCC often recognizes code which loops over large amounts of data tries optimizing it
// by replacing the code by a call to the standard memset, memcpy, memmove, and memcmp.
// To prevent this from failing at link time, we need to define a weak implementations of these functions.
// These functions can be overriden by the application with a more efficient implementation.
// Alternatively, include mcu-utils available at https://github.com/m-kopka/mcu-utils.git

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies len bytes from src to dest (the memory areas must not overlap), returns dest
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memcpy(void *dest, const void *src, size_t len) {

    if (len == 0) return (dest);

    // index with a negative offset from the end, so the loop counter is also the end condition (adds + bmi, 4 instructions per byte)
    uint8_t       *d_end = (uint8_t*)dest + len;
    const uint8_t *s_end = (const uint8_t*)src + len;
    int32_t       offset = -(int32_t)len;

    do {

        d_end[offset] = s_end[offset];

    } while (++offset < 0);

    return (dest);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies len bytes from src to dest, the memory areas may overlap, returns dest
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memmove(void *dest, const void *src, size_t len) {

    if ((len == 0) || (dest == src)) return (dest);

    uint8_t       *d = dest;
    const uint8_t *s = src;

    // dest below src: copy forward (same loop as memcpy)
    if ((uintptr_t)d < (uintptr_t)s) {

        uint8_t *d_end = d + len;
        const uint8_t *s_end = s + len;
        int32_t offset = -(int32_t)len;

        do {

            d_end[offset] = s_end[offset];

        } while (++offset < 0);

    // dest above src: copy backward so the source is read before it is overwritten
    } else {

        size_t index = len;

        do {

            index--;
            d[index] = s[index];

        } while (index != 0);
    }

    return (dest);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets len bytes at dest to the low byte of val, returns dest
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memset(void *dest, int val, size_t len) {

    if (len == 0) return (dest);

    uint8_t *d_end = (uint8_t*)dest + len;
    int32_t offset = -(int32_t)len;

    do d_end[offset] = (uint8_t)val; while (++offset < 0);
    return (dest);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// compares len bytes of a and b, returns 0 if equal, else the difference of the first differing bytes (compared as unsigned char)
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
int memcmp(const void *a, const void *b, size_t len) {

    if (len == 0) return (0);

    const uint8_t *a_end = (const uint8_t*)a + len;
    const uint8_t *b_end = (const uint8_t*)b + len;
    int32_t       offset = -(int32_t)len;

    do {

        int difference = a_end[offset] - b_end[offset];
        if (difference != 0) return (difference);

    } while (++offset < 0);

    return (0);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
