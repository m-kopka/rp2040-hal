#ifndef _LL_ROSC_H_
#define _LL_ROSC_H_

/*
 *  RP2040 ROSC LL Driver
 *  Martin Kopka 2026
 *
 *  The ring oscillator runs from power-up and drives clk_ref and clk_sys after reset.
 *  Its frequency is not calibrated: nominal 6.5 MHz, guaranteed 1.8 - 12 MHz.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define ROSC_NOMINAL_FREQUENCY_HZ   6500000     // nominal ROSC frequency with reset settings, the real frequency is 1.8 - 12 MHz [Hz]

//---- DATA ------------------------------------------------------------------------------------------------------------------------------------------------------

// CAUTION: READ ONLY
extern uint32_t ROSC_frequency_hz;      // nominal frequency of the ring oscillator, 0 when disabled [Hz]

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// enables the ring oscillator and waits for it to become stable
static inline void rosc_enable(void) {

    write_masked(ROSC->CTRL, ROSC_CTRL_ENABLE_Val_ENABLE, ROSC_CTRL_ENABLE_Msk);

    // wait for ROSC to become stable
    while (bit_is_clear(ROSC->STATUS, ROSC_STATUS_STABLE));

    ROSC_frequency_hz = ROSC_NOMINAL_FREQUENCY_HZ;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the ring oscillator and waits for it to stop
// CAUTION: clk_ref and clk_sys run from ROSC after reset; switch them and any other clock running from ROSC to another source first, otherwise the chip stops
static inline void rosc_disable(void) {

    write_masked(ROSC->CTRL, ROSC_CTRL_ENABLE_Val_DISABLE, ROSC_CTRL_ENABLE_Msk);

    // wait for ROSC to stop
    while (bit_is_set(ROSC->STATUS, ROSC_STATUS_STABLE));

    ROSC_frequency_hz = 0;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_ROSC_H_ */
