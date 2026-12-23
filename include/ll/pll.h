#ifndef _LL_PLL_H_
#define _LL_PLL_H_

/*
 *  RP2040 PLL LL Driver
 *  Martin Kopka 2022
 *
 *  The PLL reference is always XOSC (REFDIV = 1): f_out = f_xosc * FBDIV / (POSTDIV1 * POSTDIV2).
 *  VCO frequency (f_xosc * FBDIV) must be in the range 750 - 1600 MHz, FBDIV 16 - 320, POSTDIV1 and POSTDIV2 1 - 7.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- DATA ------------------------------------------------------------------------------------------------------------------------------------------------------

// CAUTION: READ ONLY
extern uint32_t PLL_SYS_frequency_hz;   // output frequency of PLL_SYS, 0 when disabled [Hz]
extern uint32_t PLL_USB_frequency_hz;   // output frequency of PLL_USB, 0 when disabled [Hz]

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// computes the PLL dividers for the requested output frequency from the XOSC frequency and initializes the PLL with pll_init_peripheral()
// selects the lowest VCO frequency (lowest power) with an exact integer solution
// returns false if there is no solution (the PLL is left untouched) or if the PLL does not lock (see pll_init_peripheral())
// CAUTION: XOSC must be enabled first
bool pll_setup(PLL_t *pll, uint32_t f_out_hz);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// initializes the PLL block. Gives full control over divider configuration (f_out = f_xosc * vco_fbdiv / (post_div1 * post_div2))
// returns false and powers the PLL down again if it does not lock within the timeout (XOSC fault or invalid configuration)
// CAUTION: switch every clock running from this PLL to another source first
bool pll_init_peripheral(PLL_t *pll, uint16_t vco_fbdiv, uint8_t post_div1, uint8_t post_div2);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the PLL block
// CAUTION: switch every clock running from this PLL to another source first
static inline void pll_disable(PLL_t *pll) {

    set_bits(pll->PWR, PLL_PWR_PD | PLL_PWR_VCOPD | PLL_PWR_POSTDIVPD);

    if (pll == PLL_SYS) PLL_SYS_frequency_hz = 0;
    else                PLL_USB_frequency_hz = 0;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_PLL_H_ */
