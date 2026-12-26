#ifndef _LL_CLOCKS_H_
#define _LL_CLOCKS_H_

/*
 *  RP2040 clocks LL Driver
 *  Martin Kopka 2022
 *
 *  The frequency of every clock is kept in the CLK_x_frequency_hz variables, recomputed from the hardware state by every clocks_ function.
 *  Oscillators and PLLs only update their own frequency variable: set them up before switching a clock to them.
 *  GPIN frequencies are unknown to the HAL, clocks running from GPIN0 / GPIN1 read 0.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/xosc.h"
#include "ll/rosc.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// auxiliary clock source MUX options, will glitch when switching
typedef enum {

    CLOCK_AUXSRC_GPOUT_CLKSRC_PLL_SYS   = 0x00,
    CLOCK_AUXSRC_GPOUT_CLKSRC_GPIN0     = 0x01,
    CLOCK_AUXSRC_GPOUT_CLKSRC_GPIN1     = 0x02,
    CLOCK_AUXSRC_GPOUT_CLKSRC_PLL_USB   = 0x03,
    CLOCK_AUXSRC_GPOUT_ROSC_CLKSRC      = 0x04,
    CLOCK_AUXSRC_GPOUT_XOSC_CLKSRC      = 0x05,
    CLOCK_AUXSRC_GPOUT_CLK_SYS          = 0x06,
    CLOCK_AUXSRC_GPOUT_CLK_USB          = 0x07,
    CLOCK_AUXSRC_GPOUT_CLK_ADC          = 0x08,
    CLOCK_AUXSRC_GPOUT_CLK_RTC          = 0x09,
    CLOCK_AUXSRC_GPOUT_CLK_REF          = 0x0a,

    CLOCK_AUXSRC_REF_CLKSRC_PLL_USB     = 0x00,
    CLOCK_AUXSRC_REF_CLKSRC_GPIN0       = 0x01,
    CLOCK_AUXSRC_REF_CLKSRC_GPIN1       = 0x02,

    CLOCK_AUXSRC_SYS_CLKSRC_PLL_SYS     = 0x00,
    CLOCK_AUXSRC_SYS_CLKSRC_PLL_USB     = 0x01,
    CLOCK_AUXSRC_SYS_ROSC_CLKSRC        = 0x02,
    CLOCK_AUXSRC_SYS_XOSC_CLKSRC        = 0x03,
    CLOCK_AUXSRC_SYS_CLKSRC_GPIN0       = 0x04,
    CLOCK_AUXSRC_SYS_CLKSRC_GPIN1       = 0x05,

    CLOCK_AUXSRC_PERI_CLK_SYS           = 0x00,
    CLOCK_AUXSRC_PERI_CLKSRC_PLL_SYS    = 0x01,
    CLOCK_AUXSRC_PERI_CLKSRC_PLL_USB    = 0x02,
    CLOCK_AUXSRC_PERI_ROSC_CLKSRC       = 0x03,
    CLOCK_AUXSRC_PERI_XOSC_CLKSRC       = 0x04,
    CLOCK_AUXSRC_PERI_CLKSRC_GPIN0      = 0x05,
    CLOCK_AUXSRC_PERI_CLKSRC_GPIN1      = 0x06,

    CLOCK_AUXSRC_USB_CLKSRC_PLL_USB     = 0x00,
    CLOCK_AUXSRC_USB_CLKSRC_PLL_SYS     = 0x01,
    CLOCK_AUXSRC_USB_ROSC_CLKSRC        = 0x02,
    CLOCK_AUXSRC_USB_XOSC_CLKSRC        = 0x03,
    CLOCK_AUXSRC_USB_CLKSRC_GPIN0       = 0x04,
    CLOCK_AUXSRC_USB_CLKSRC_GPIN1       = 0x05,

    CLOCK_AUXSRC_ADC_CLKSRC_PLL_USB     = 0x00,
    CLOCK_AUXSRC_ADC_CLKSRC_PLL_SYS     = 0x01,
    CLOCK_AUXSRC_ADC_ROSC_CLKSRC        = 0x02,
    CLOCK_AUXSRC_ADC_XOSC_CLKSRC        = 0x03,
    CLOCK_AUXSRC_ADC_CLKSRC_GPIN0       = 0x04,
    CLOCK_AUXSRC_ADC_CLKSRC_GPIN1       = 0x05,

    CLOCK_AUXSRC_RTC_CLKSRC_PLL_USB     = 0x00,
    CLOCK_AUXSRC_RTC_CLKSRC_PLL_SYS     = 0x01,
    CLOCK_AUXSRC_RTC_ROSC_CLKSRC        = 0x02,
    CLOCK_AUXSRC_RTC_XOSC_CLKSRC        = 0x03,
    CLOCK_AUXSRC_RTC_CLKSRC_GPIN0       = 0x04,
    CLOCK_AUXSRC_RTC_CLKSRC_GPIN1       = 0x05

} clock_auxsrc_t;

// glitchless clock source MUX options, can be changed on-the-fly
typedef enum {

    CLOCK_SRC_REF_ROSC_CLKSRC           = 0x00,
    CLOCK_SRC_REF_CLKSRC_CLK_REF_AUX    = 0x01,
    CLOCK_SRC_REF_XOSC_CLKSRC           = 0x02,

    CLOCK_SRC_SYS_CLK_REF               = 0x00,
    CLOCK_SRC_SYS_CLKSRC_CLK_SYS_AUX    = 0x01

} clock_src_t;

//---- DATA ------------------------------------------------------------------------------------------------------------------------------------------------------

// CAUTION: READ ONLY
extern uint32_t CLK_REF_frequency_hz;           // watchdog and timer reference clock frequency [Hz]
extern uint32_t CLK_SYS_frequency_hz;           // processor, bus and peripheral register clock frequency [Hz]
extern uint32_t CLK_PERI_frequency_hz;          // UART and SPI clock frequency [Hz]
extern uint32_t CLK_USB_frequency_hz;           // USB clock frequency [Hz]
extern uint32_t CLK_ADC_frequency_hz;           // ADC clock frequency [Hz]
extern uint32_t CLK_RTC_frequency_hz;           // RTC clock frequency [Hz]
extern uint32_t CLK_GPOUT_frequency_hz[4];      // GPIO clock output frequencies [Hz]

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// recomputes the clock frequency variables from the current clock configuration (called by every clocks_ function)
void clocks_update_frequencies(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables a clock (clk_ref and clk_sys have no enable and are always running)
static inline void clocks_enable(enum clock_instance clk) {

    set_bits_atomic(CLOCKS->CLK[clk].CTRL, CLK_CTRL_ENABLE);
    clocks_update_frequencies();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables a clock (clk_ref and clk_sys have no enable and are always running)
static inline void clocks_disable(enum clock_instance clk) {

    clear_bits_atomic(CLOCKS->CLK[clk].CTRL, CLK_CTRL_ENABLE);
    clocks_update_frequencies();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// selects the glitchless mux source of a clock (clk_ref and clk_sys only) and waits until it is selected
// returns false if the new source is not selected within the timeout (the source is not running)
// CAUTION: switch only to sources that are running (xosc_enable() and pll_init_peripheral() returned true); the glitchless mux needs edges of the new clock to
// complete the switch and switching clk_sys to a stopped source stops the CPU, which no timeout can catch
static inline bool clocks_set_source(enum clock_instance clk, clock_src_t src) {

    write_field(CLOCKS->CLK[clk].CTRL, src, CLK_CTRL_SRC);

    // 500000 polling loops take > 20 ms at 133 MHz and about 2 s at the slowest ROSC (1.8 MHz)
    bool selected = wait_while(CLOCKS->CLK[clk].SELECTED != (1u << src), 500000);

    clocks_update_frequencies();
    return (selected);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// selects the auxiliary mux source of a clock
// CAUTION: make sure the glitchless mux is switched to other source than AUX or that the clock is disabled.
// Switching a running clock will generate glitches, that could corrupt the state of the peripheral's logic
static inline void clocks_set_aux_source(enum clock_instance clk, clock_auxsrc_t auxsrc) {

    write_field(CLOCKS->CLK[clk].CTRL, auxsrc, CLK_CTRL_AUXSRC);

    clocks_update_frequencies();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the clock divider (24.8 fixed point, int_div 0 divides by 2^16); can be changed on-the-fly
// CAUTION: clk_ref, clk_usb and clk_adc only implement int_div 1 - 3 and no fraction, clk_peri has no divider
// CAUTION: when switching to a faster source, increase the divider before switching the source
static inline void clocks_set_divider(enum clock_instance clk, uint32_t int_div, uint8_t frac_div) {

    CLOCKS->CLK[clk].DIV = field_value(int_div, CLK_DIV_INT) | field_value(frac_div, CLK_DIV_FRAC);

    clocks_update_frequencies();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_CLOCKS_H_ */
