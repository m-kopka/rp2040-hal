
/*
 *  RP2040 HAL: bare metal blink example code in assembly (direct register access)
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"     // the header file for direct register access is assembly-safe

.syntax unified
.cpu cortex-m0plus
.thumb

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define LED_GPIO 25

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

.type main, %function
.global main
main:

    // take the IO_BANK0 block out of reset
    // clear RESETS_IO_BANK bit in RESETS_RESET
    ldr  r1, =RESETS_Base                   // R1 = RESETS base address
    ldr  r2, [r1, #RESETS_RESET_Offset]     // R2 = contents of RESETS_RESET register
    movs r0, #RESETS_IO_BANK0               // R0 = mask (1 << 5)
    bics r2, r2, r0                         // clear bit 5
    str  r2, [r1, #RESETS_RESET_Offset]     // save R2 back to the RESETS_RESET register

1:  // wait for the RESET_DONE flag to set
    ldr r2, [r1, #RESETS_RESET_DONE_Offset]     // R2 = contents of RESETS_RESET_DONE register
    tst r2, r0                                  // test for bit 5 set in R2
    beq 1b                                      // if result was zero (not set), try again until the bit is set

    // MUX the GPIO to the SIO interface (Single-cycle Input/Output)
    ldr  r1, =(IO_BANK0_Base + IO_BANK0_GPIO_Offset(LED_GPIO))  // R1 = address of IO_BANK0_GPIO[LED_GPIO]
    movs r0, #IO_BANK0_GPIO_CTRL_FUNCSEL_Val_SIO                // R0 = 5 (function SIO)
    str  r0, [r1, #IO_BANK0_GPIO_CTRL_Offset]                   // store 5 to the IO_BANK0_GPIO[LED_GPIO]_CTRL register

    // set the GPIO's output enable
    ldr  r1, =SIO_Base                      // R1 = SIO base address
    movs r0, #1                             // R0 = 1
    lsls r0, r0, #LED_GPIO                  // R0 = (1 << LED_GPIO)
    str  r0, [r1, #SIO_GPIO_OE_SET_Offset]  // store (1 << LED_GPIO) to the SIO_GPIO_OE_SET register

loop:
    // set bit 25 in SIO_GPIO_OUT_XOR register to flip state of GPIO25
    str r0, [r1, #SIO_GPIO_OUT_XOR_Offset]  // store (1 << LED_GPIO) to the SIO_GPIO_OUT_XOR register

    // delay 1,083,333 loops
    // 3 cycles each = 3,250,000 CPU cycles
    // 3,250,000 cycles / 6.5 MHz = 500 ms (the 6.5 MHz ROSC clock is really inaccurate tho)
    ldr r3, =1083333    // R3 = 1,083,333
1:
    subs r3, r3, #1     // R3 = R3 - 1              (1 cycle)
    bne 1b              // if R3 != 0, go back to 1 (2 cycles when taken)

    b loop      // branch to loop

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
