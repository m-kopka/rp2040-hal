
/*
 *  RP2040 HAL: bare metal blink example code (direct register access)
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define BUILTIN_LED_GPIO 25

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

int main(void) {

    // take the IO_BANK0 block out of reset
    RESETS->RESET &= ~RESETS_IO_BANK0; 			        // clear RESETS_IO_BANK bit
	while (!(RESETS->RESET_DONE & RESETS_IO_BANK0));    // wait for RESET_DONE flag to set

    // MUX the GPIO to the SIO interface (Single-cycle Input/Output)
    IO_BANK0->GPIO[BUILTIN_LED_GPIO].CTRL = IO_BANK0_GPIO_CTRL_FUNCSEL_Val_SIO;

    // set the GPIO's output enable
    SIO->GPIO_OE_SET = (1u << BUILTIN_LED_GPIO);

    while (1) {

        SIO->GPIO_OUT_XOR = (1u << BUILTIN_LED_GPIO);   // toggle the GPIO

        for (volatile int i = 0; i < 400000; i++);      // delay
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
