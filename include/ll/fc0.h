#ifndef _LL_FC0_H_
#define _LL_FC0_H_

/*
 *  RP2040 Frequency counter LL driver
 *  Martin Kopka 2022
 *
 *  Measures any clock against clk_ref, intended for diagnostics.
 *  The accuracy depends on clk_ref; with clk_ref running from ROSC the reference frequency is only nominal.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/clocks.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// frequency counter sources
typedef enum {

    FC0_SRC_NULL        = 0x00,     // no clock, stops the counter
    FC0_SRC_PLL_SYS     = 0x01,     // PLL_SYS output
    FC0_SRC_PLL_USB     = 0x02,     // PLL_USB output
    FC0_SRC_ROSC        = 0x03,     // ring oscillator
    FC0_SRC_ROSC_PH     = 0x04,     // ring oscillator, phase shifted output
    FC0_SRC_XOSC        = 0x05,     // crystal oscillator
    FC0_SRC_GPIN0       = 0x06,     // GPIO clock input 0
    FC0_SRC_GPIN1       = 0x07,     // GPIO clock input 1
    FC0_SRC_CLK_REF     = 0x08,
    FC0_SRC_CLK_SYS     = 0x09,
    FC0_SRC_CLK_PERI    = 0x0a,
    FC0_SRC_CLK_USB     = 0x0b,
    FC0_SRC_CLK_ADC     = 0x0c,
    FC0_SRC_CLK_RTC     = 0x0d

} fc0_src_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// measures a clock frequency with the frequency counter [Hz]; returns 0 if the clock is stopped or the measurement times out
// resolution is 1 kHz, the measurement takes ~250 us (blocking)
static inline uint32_t fc0_get_hz(fc0_src_t source) {

    // wait for a previous measurement to finish; 500000 polling loops take > 20 ms at 133 MHz
    if (!wait_while(bit_is_set(CLOCKS->FC0.STATUS, FC0_STATUS_RUNNING), 500000)) return (0);

    CLOCKS->FC0.REF_KHZ = CLK_REF_frequency_hz / 1000;      // reference frequency for the counter [kHz]
    CLOCKS->FC0.SRC = source;                               // starts the measurement

    // wait for the measurement to finish, abort if the measured clock stops
    if (!wait_while(bit_is_clear(CLOCKS->FC0.STATUS, FC0_STATUS_DONE | FC0_STATUS_DIED), 500000)) return (0);
    if (bit_is_set(CLOCKS->FC0.STATUS, FC0_STATUS_DIED)) return (0);

    return (field_get(CLOCKS->FC0.RESULT, FC0_RESULT_KHZ) * 1000);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_FC0_H_ */
