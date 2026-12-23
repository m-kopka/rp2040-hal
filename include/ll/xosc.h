#ifndef _LL_XOSC_H_
#define _LL_XOSC_H_

/*
 *  RP2040 XOSC LL Driver
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- DATA ------------------------------------------------------------------------------------------------------------------------------------------------------

// CAUTION: READ ONLY
extern uint32_t XOSC_frequency_hz;      // frequency of the crystal oscillator, 0 when disabled [Hz]

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// enables the crystal oscillator and waits for it to become stable; the crystal frequency must be in the range 1 - 15 MHz [Hz]
// returns false and disables XOSC again if it does not become stable within the timeout (crystal fault)
static inline bool xosc_enable(uint32_t f_xosc_hz) {

    XOSC->STARTUP = ((f_xosc_hz / 1000) * 2 + 255) / 256;                          // startup delay 2 ms (datasheet minimum 1 ms) in units of 256 XOSC cycles
    XOSC->CTRL = XOSC_CTRL_FREQ_RANGE_Val_1_15_MHZ | XOSC_CTRL_ENABLE_Val_ENABLE;  // set the 1 - 15 MHz frequency range and enable XOSC

    // wait for XOSC to become stable; 500000 polling loops take > 20 ms at 133 MHz and about 2 s at the slowest ROSC (1.8 MHz)
    if (!wait_while(bit_is_clear(XOSC->STATUS, XOSC_STATUS_STABLE), 500000)) {

        write_masked(XOSC->CTRL, XOSC_CTRL_ENABLE_Val_DISABLE, XOSC_CTRL_ENABLE_Msk);
        XOSC_frequency_hz = 0;
        return (false);
    }

    XOSC_frequency_hz = f_xosc_hz;
    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the crystal oscillator and waits for it to become unstable
// CAUTION: switch every clock running from XOSC to another source and disable both PLLs (XOSC is their reference) first
static inline void xosc_disable(void) {

    write_masked(XOSC->CTRL, XOSC_CTRL_ENABLE_Val_DISABLE, XOSC_CTRL_ENABLE_Msk);

    // wait for XOSC to become unstable
    while (bit_is_set(XOSC->STATUS, XOSC_STATUS_STABLE));

    XOSC_frequency_hz = 0;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_XOSC_H_ */
