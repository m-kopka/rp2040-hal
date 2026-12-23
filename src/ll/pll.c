
/*
 *  RP2040 PLL LL Driver
 *  Martin Kopka 2022
*/

#include "ll/pll.h"
#include "ll/xosc.h"
#include "ll/resets.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define PLL_REF_MIN_HZ          5000000     // minimum reference frequency [Hz]
#define PLL_VCO_MIN_HZ          750000000   // minimum VCO frequency [Hz]
#define PLL_VCO_MAX_HZ          1600000000  // maximum VCO frequency [Hz]
#define PLL_FBDIV_MIN           16          // minimum VCO feedback divider
#define PLL_FBDIV_MAX           320         // maximum VCO feedback divider
#define PLL_POSTDIV_MAX         7           // maximum post divider

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// computes the PLL dividers for the requested output frequency from the XOSC frequency and initializes the PLL with pll_init_peripheral()
// selects the lowest VCO frequency (lowest power) with an exact integer solution
// returns false if there is no solution (the PLL is left untouched) or if the PLL does not lock (see pll_init_peripheral())
// CAUTION: XOSC must be enabled first
bool pll_setup(PLL_t *pll, uint32_t f_out_hz) {

    uint32_t f_ref_hz = XOSC_frequency_hz;
    if ((f_ref_hz < PLL_REF_MIN_HZ) || (f_out_hz == 0)) return (false);

    uint32_t best_vco_hz = 0;
    uint8_t best_post_div1 = 0;
    uint8_t best_post_div2 = 0;

    // try every post divider combination (POSTDIV1 >= POSTDIV2 as recommended by the datasheet) and keep the lowest valid VCO frequency
    for (uint8_t post_div1 = 1; post_div1 <= PLL_POSTDIV_MAX; post_div1++) {

        for (uint8_t post_div2 = 1; post_div2 <= post_div1; post_div2++) {

            uint32_t post_div = post_div1 * post_div2;
            if (f_out_hz > (PLL_VCO_MAX_HZ / post_div)) continue;       // VCO too fast (also prevents the overflow below)

            uint32_t vco_hz = f_out_hz * post_div;
            if (vco_hz < PLL_VCO_MIN_HZ) continue;                      // VCO too slow
            if ((vco_hz % f_ref_hz) != 0) continue;                     // FBDIV must be an integer

            uint32_t fbdiv = vco_hz / f_ref_hz;
            if ((fbdiv < PLL_FBDIV_MIN) || (fbdiv > PLL_FBDIV_MAX)) continue;

            if ((best_vco_hz == 0) || (vco_hz < best_vco_hz)) {

                best_vco_hz = vco_hz;
                best_post_div1 = post_div1;
                best_post_div2 = post_div2;
            }
        }
    }

    if (best_vco_hz == 0) return (false);

    return (pll_init_peripheral(pll, best_vco_hz / f_ref_hz, best_post_div1, best_post_div2));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// initializes the PLL block. Gives full control over divider configuration (f_out = f_xosc * vco_fbdiv / (post_div1 * post_div2))
// returns false and powers the PLL down again if it does not lock within the timeout (XOSC fault or invalid configuration)
// CAUTION: switch every clock running from this PLL to another source first
bool pll_init_peripheral(PLL_t *pll, uint16_t vco_fbdiv, uint8_t post_div1, uint8_t post_div2) {

    // reset the PLL block
    resets_reset_and_unreset_peripheral(pll);

    pll->CS = field_value(1, PLL_CS_REFDIV);    // no PLL bypass, REFDIV = 1
    pll->FBDIV_INT = vco_fbdiv;                 // set VCO feedback divider

    // enable power for PLL and VCO
    clear_bits(pll->PWR, PLL_PWR_PD | PLL_PWR_VCOPD);

    // wait for the PLL to lock; 500000 polling loops take > 20 ms at 133 MHz and about 2 s at the slowest ROSC (1.8 MHz)
    if (!wait_while(bit_is_clear(pll->CS, PLL_CS_LOCK), 500000)) {

        set_bits(pll->PWR, PLL_PWR_PD | PLL_PWR_VCOPD | PLL_PWR_POSTDIVPD);

        if (pll == PLL_SYS) PLL_SYS_frequency_hz = 0;
        else                PLL_USB_frequency_hz = 0;

        return (false);
    }

    // set PLL post dividers
    pll->PRIM = field_value(post_div1, PLL_PRIM_POSTDIV1) | field_value(post_div2, PLL_PRIM_POSTDIV2);

    // enable power for post dividers
    clear_bits(pll->PWR, PLL_PWR_POSTDIVPD);

    uint32_t f_out_hz = (XOSC_frequency_hz * vco_fbdiv) / (post_div1 * post_div2);

    if (pll == PLL_SYS) PLL_SYS_frequency_hz = f_out_hz;
    else                PLL_USB_frequency_hz = f_out_hz;

    return (true);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
