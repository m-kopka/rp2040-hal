#include "hal/pll.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// computes the required PLL dividers for a given PLL input and output frequency and call pll_init() to initialize the PLL
// warning: do not use f_xosc_hz values 11 and 13 MHz (if those even exist).
// warning: supported output frequency range is 16 - 320 MHz
void pll_setup(PLL_t *pll, uint32_t f_out_hz, uint32_t f_xosc_hz) {

    uint32_t f_xosc_mhz = f_xosc_hz / 1000000;

    uint8_t post_div1;
    uint8_t post_div2 = 0;

    do {

        post_div2++;
        if ((f_xosc_mhz & 1) && !(post_div2 & 1)) post_div2++;  // if f_xosc_mhz is odd, post_div2 cannot be even (POSTDIV1 must be an integer)

        // compute POSTDIV1 such that the total divider (POSTDIV1 * POSTDIV2) = XOSC frequency / 1000000
        // the VCO feedback divider value then becomes 1 per MHz of PLL output
        post_div1 = f_xosc_mhz / post_div2;

    } while (post_div1 > 7);

    uint16_t vco_fbdiv = f_out_hz / 1000000;

    pll_init(pll, vco_fbdiv, post_div1, post_div2);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// initializes the pll block. Gives full control over divider configuration
void pll_init(PLL_t *pll, uint16_t vco_fbdiv, uint8_t post_div1, uint8_t post_div2) {

    // reset the PLL block
    resets_reset_and_unreset_peripheral(pll);

	pll->CS = 1;                    // no PLL bypass, REFDIV = 1
    pll->FBDIV_INT = vco_fbdiv;     // set VCO feedback divider

	// enable power for PLL and VCO
    clear_bits(pll->PWR, PLL_PWR_PD | PLL_PWR_VCOPD);

    // wait for the PLL to lock
	while (bit_is_clear(pll->CS, PLL_CS_LOCK));

    // set PLL post dividers
	write_masked(pll->PRIM, post_div1, PLL_PRIM_POSTDIV1_MASK, PLL_PRIM_POSTDIV1_LSB);
	write_masked(pll->PRIM, post_div2, PLL_PRIM_POSTDIV2_MASK, PLL_PRIM_POSTDIV2_LSB);

	// enable power for post dividers
    clear_bits(pll->PWR, PLL_PWR_POSTDIVPD);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
