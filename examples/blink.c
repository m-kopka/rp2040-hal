
/*
 *  RP2040 HAL: clock/PLL setup and blink example code
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "generic_drivers/timebase.h"
#include "ll/xosc.h"
#include "ll/clocks.h"
#include "ll/pll.h"
#include "ll/gpio.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define F_XOSC_HZ   12000000    // crystal oscillator frequency [Hz]
#define F_CORE_HZ   100000000   // core clock frequency [Hz]

#define BUILTIN_LED_GPIO 25

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

int main(void) {

    // enable the crystal oscillator, initialize the PLL and set the system clock source to PLL without glitching the system clock
    xosc_enable(F_XOSC_HZ);                                             // start the crystal oscillator
    pll_setup(PLL_SYS, F_CORE_HZ);                                      // start the PLL
    clocks_set_aux_source(clk_sys, CLOCK_AUXSRC_SYS_CLKSRC_PLL_SYS);    // connect CLK_SYS auxiliary clock to PLL output (while the CPU is still running from CLK_REF)
    clocks_set_source(clk_sys, CLOCK_SRC_SYS_CLKSRC_CLK_SYS_AUX);       // glitchlessly switch system clock from CLK_REF to CLK_SYS_AUX (driven by PLL)

    // timebase needs a clock source running at a whole number of MHz for its microsecond tick (ROSC is 6.5 MHz nominal)
    clocks_set_source(clk_ref, CLOCK_SRC_REF_XOSC_CLKSRC);  // set the XOSC as a reference clock
    timebase_start_tick();                                  // start the timebase (used by delay_ms())

    gpio_init_peripheral();                             // take the IO_BANK0 block out of reset
    gpio_set_dir(BUILTIN_LED_GPIO, GPIO_DIR_OUTPUT);

    while (1) {

        gpio_toggle(BUILTIN_LED_GPIO);
        delay_ms(500);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
