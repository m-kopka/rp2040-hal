#ifndef _HAL_PLL_H_
#define _HAL_PLL_H_

/*
 *  RP2040 PLL LL Driver
 *  Martin Kopka 2022
*/

#include "rp2040.h"
#include "hal/resets.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// computes the required PLL dividers for a given PLL input and output frequency and call pll_init() to initialize the PLL
// warning: do not use f_xosc_hz values 11 and 13 MHz (if those even exist).
// warning: supported output frequency range is 16 - 320 MHz
void pll_setup(PLL_t *pll, uint32_t f_out_hz, uint32_t f_xosc_hz);

// initializes the pll block. Gives full control over divider configuration
void pll_init(PLL_t *pll, uint16_t vco_fbdiv, uint8_t post_div1, uint8_t post_div2);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the pll block
static inline void pll_disable(PLL_t *pll) {

    set_bits(pll->PWR, PLL_PWR_PD);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _HAL_PLL_H_ */
