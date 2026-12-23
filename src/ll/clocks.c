
/*
 *  RP2040 clocks LL Driver
 *  Martin Kopka 2022
*/

#include "ll/clocks.h"
#include "ll/pll.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

// clock generator inputs
typedef enum {

    CLOCKS_INPUT_NONE,          // unknown or reserved source
    CLOCKS_INPUT_PLL_SYS,       // PLL_SYS output
    CLOCKS_INPUT_PLL_USB,       // PLL_USB output
    CLOCKS_INPUT_ROSC,          // ring oscillator (also its phase shifted output)
    CLOCKS_INPUT_XOSC,          // crystal oscillator
    CLOCKS_INPUT_GPIN0,         // GPIO clock input 0 (frequency unknown)
    CLOCKS_INPUT_GPIN1,         // GPIO clock input 1 (frequency unknown)
    CLOCKS_INPUT_CLK_REF,       // clk_ref
    CLOCKS_INPUT_CLK_SYS,       // clk_sys
    CLOCKS_INPUT_CLK_USB,       // clk_usb
    CLOCKS_INPUT_CLK_ADC,       // clk_adc
    CLOCKS_INPUT_CLK_RTC        // clk_rtc

} clocks_input_t;

// auxiliary mux inputs of each clock generator, indexed by the AUXSRC field
static const uint8_t gpout_aux_inputs[] = {CLOCKS_INPUT_PLL_SYS, CLOCKS_INPUT_GPIN0, CLOCKS_INPUT_GPIN1, CLOCKS_INPUT_PLL_USB, CLOCKS_INPUT_ROSC, CLOCKS_INPUT_XOSC,
                                           CLOCKS_INPUT_CLK_SYS, CLOCKS_INPUT_CLK_USB, CLOCKS_INPUT_CLK_ADC, CLOCKS_INPUT_CLK_RTC, CLOCKS_INPUT_CLK_REF};
static const uint8_t ref_aux_inputs[]   = {CLOCKS_INPUT_PLL_USB, CLOCKS_INPUT_GPIN0, CLOCKS_INPUT_GPIN1};
static const uint8_t sys_aux_inputs[]   = {CLOCKS_INPUT_PLL_SYS, CLOCKS_INPUT_PLL_USB, CLOCKS_INPUT_ROSC, CLOCKS_INPUT_XOSC, CLOCKS_INPUT_GPIN0, CLOCKS_INPUT_GPIN1};
static const uint8_t peri_aux_inputs[]  = {CLOCKS_INPUT_CLK_SYS, CLOCKS_INPUT_PLL_SYS, CLOCKS_INPUT_PLL_USB, CLOCKS_INPUT_ROSC, CLOCKS_INPUT_XOSC, CLOCKS_INPUT_GPIN0, CLOCKS_INPUT_GPIN1};
static const uint8_t usb_aux_inputs[]   = {CLOCKS_INPUT_PLL_USB, CLOCKS_INPUT_PLL_SYS, CLOCKS_INPUT_ROSC, CLOCKS_INPUT_XOSC, CLOCKS_INPUT_GPIN0, CLOCKS_INPUT_GPIN1};  // also clk_adc and clk_rtc

//---- DATA ------------------------------------------------------------------------------------------------------------------------------------------------------

uint32_t ROSC_frequency_hz          = ROSC_NOMINAL_FREQUENCY_HZ;    // ROSC runs after reset
uint32_t XOSC_frequency_hz          = 0;
uint32_t PLL_SYS_frequency_hz       = 0;
uint32_t PLL_USB_frequency_hz       = 0;
uint32_t CLK_REF_frequency_hz       = ROSC_NOMINAL_FREQUENCY_HZ;    // clk_ref runs from ROSC after reset
uint32_t CLK_SYS_frequency_hz       = ROSC_NOMINAL_FREQUENCY_HZ;    // clk_sys runs from clk_ref after reset
uint32_t CLK_PERI_frequency_hz      = 0;
uint32_t CLK_USB_frequency_hz       = 0;
uint32_t CLK_ADC_frequency_hz       = 0;
uint32_t CLK_RTC_frequency_hz       = 0;
uint32_t CLK_GPOUT_frequency_hz[4]  = {0};

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static uint32_t __get_input_hz(clocks_input_t input);
static uint32_t __get_aux_hz(enum clock_instance clk, const uint8_t *aux_inputs, uint32_t count);
static uint32_t __divide(enum clock_instance clk, uint32_t f_in_hz);
static bool __is_enabled(enum clock_instance clk);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// recomputes the clock frequency variables from the current clock configuration (called by every clocks_ function)
void clocks_update_frequencies(void) {

    // clk_ref: glitchless mux selects ROSC, AUX or XOSC
    uint32_t ref_src = field_get(CLOCKS->CLK[clk_ref].CTRL, CLK_CTRL_SRC);
    uint32_t f_ref_hz;

    if      (ref_src == CLOCK_SRC_REF_ROSC_CLKSRC)        f_ref_hz = ROSC_frequency_hz;
    else if (ref_src == CLOCK_SRC_REF_CLKSRC_CLK_REF_AUX) f_ref_hz = __get_aux_hz(clk_ref, ref_aux_inputs, countof(ref_aux_inputs));
    else if (ref_src == CLOCK_SRC_REF_XOSC_CLKSRC)        f_ref_hz = XOSC_frequency_hz;
    else                                                  f_ref_hz = 0;

    CLK_REF_frequency_hz = __divide(clk_ref, f_ref_hz);

    // clk_sys: glitchless mux selects clk_ref or AUX
    if (field_get(CLOCKS->CLK[clk_sys].CTRL, CLK_CTRL_SRC) == CLOCK_SRC_SYS_CLK_REF) CLK_SYS_frequency_hz = __divide(clk_sys, CLK_REF_frequency_hz);
    else CLK_SYS_frequency_hz = __divide(clk_sys, __get_aux_hz(clk_sys, sys_aux_inputs, countof(sys_aux_inputs)));

    // clk_peri has no divider
    CLK_PERI_frequency_hz = __is_enabled(clk_peri) ? __get_aux_hz(clk_peri, peri_aux_inputs, countof(peri_aux_inputs)) : 0;

    CLK_USB_frequency_hz = __is_enabled(clk_usb) ? __divide(clk_usb, __get_aux_hz(clk_usb, usb_aux_inputs, countof(usb_aux_inputs))) : 0;
    CLK_ADC_frequency_hz = __is_enabled(clk_adc) ? __divide(clk_adc, __get_aux_hz(clk_adc, usb_aux_inputs, countof(usb_aux_inputs))) : 0;
    CLK_RTC_frequency_hz = __is_enabled(clk_rtc) ? __divide(clk_rtc, __get_aux_hz(clk_rtc, usb_aux_inputs, countof(usb_aux_inputs))) : 0;

    // clk_gpout0-3 last, they can output any of the clocks above
    for (int i = 0; i < 4; i++) {

        enum clock_instance clk = clk_gpout0 + i;
        CLK_GPOUT_frequency_hz[i] = __is_enabled(clk) ? __divide(clk, __get_aux_hz(clk, gpout_aux_inputs, countof(gpout_aux_inputs))) : 0;
    }
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// returns the frequency of a clock generator input [Hz]
static uint32_t __get_input_hz(clocks_input_t input) {

    switch (input) {

        case CLOCKS_INPUT_PLL_SYS: return (PLL_SYS_frequency_hz);
        case CLOCKS_INPUT_PLL_USB: return (PLL_USB_frequency_hz);
        case CLOCKS_INPUT_ROSC:    return (ROSC_frequency_hz);
        case CLOCKS_INPUT_XOSC:    return (XOSC_frequency_hz);
        case CLOCKS_INPUT_CLK_REF: return (CLK_REF_frequency_hz);
        case CLOCKS_INPUT_CLK_SYS: return (CLK_SYS_frequency_hz);
        case CLOCKS_INPUT_CLK_USB: return (CLK_USB_frequency_hz);
        case CLOCKS_INPUT_CLK_ADC: return (CLK_ADC_frequency_hz);
        case CLOCKS_INPUT_CLK_RTC: return (CLK_RTC_frequency_hz);
        default:                   return (0);     // GPIN0, GPIN1 and reserved values
    }
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the frequency of the auxiliary mux output of a clock generator [Hz]
static uint32_t __get_aux_hz(enum clock_instance clk, const uint8_t *aux_inputs, uint32_t count) {

    uint32_t auxsrc = field_get(CLOCKS->CLK[clk].CTRL, CLK_CTRL_AUXSRC);

    if (auxsrc < count) return (__get_input_hz(aux_inputs[auxsrc]));
    else return (0);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// divides an input frequency by the clock generator's divider (24.8 fixed point) [Hz]
static uint32_t __divide(enum clock_instance clk, uint32_t f_in_hz) {

    uint32_t div = CLOCKS->CLK[clk].DIV;

    if (field_get(div, CLK_DIV_INT) == 0) div += field_value(1u << 16, CLK_DIV_INT);    // INT = 0 divides by 2^16

    // for INT >= 2^16 the fraction is negligible; otherwise (f / div) * 256 is computed in two parts without overflowing 32 bits
    if (div >> 24) return (f_in_hz / (div >> CLK_DIV_INT_Pos));
    return (((f_in_hz / div) << 8) + (((f_in_hz % div) << 8) / div));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the clock generator is enabled (clk_ref and clk_sys are always running)
static bool __is_enabled(enum clock_instance clk) {

    return (bit_is_set(CLOCKS->CLK[clk].CTRL, CLK_CTRL_ENABLE) != 0);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
