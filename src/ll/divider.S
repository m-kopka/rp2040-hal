
/*
 *  RP2040 hardware divider LL Driver
 *  Martin Kopka 2022
 *
 *  AEABI 32-bit integer division routines, called by the compiler for the / and % operators
 *  Each core has its own divider in SIO; its state is not saved on exception entry nor by the kernel context switch.
 *  Interrupts are therefore masked (PRIMASK) during the calculation so that a division in an IRQ handler cannot corrupt
 *  a division in progress in a task (adds up to ~20 cycles to the IRQ latency)
 *  The routines are placed in SRAM (.sram_text) so they are safe to call from SRAM_FUNC code while XIP is disabled (flash erase/program)
 *  CAUTION: division by zero is not trapped (__aeabi_idiv0 is not called), the result is whatever the hardware returns
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"     // assembly-safe: SIO_Base and the SIO_DIV_x_Offset register offsets

.syntax unified
.cpu cortex-m0plus
.thumb

//---- MACROS ----------------------------------------------------------------------------------------------------------------------------------------------------

// waits 8 cycles for the divider result (4x taken branch, 2 cycles each)
.macro _div_wait_8_cycles
    b 1f
1:  b 1f
1:  b 1f
1:  b 1f
1:
.endm

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// unsigned division; returns the quotient and the remainder (__aeabi_uidiv uses only the quotient)
// in:       R0 = uint32_t dividend, R1 = uint32_t divisor
// out:      R0 = uint32_t quotient, R1 = uint32_t remainder
// clobbers: R2, R3
// note:     masks interrupts (PRIMASK) during the calculation
.section .sram_text.__aeabi_uidivmod, "ax", %progbits
.type __aeabi_uidiv, %function
.global __aeabi_uidiv
.type __aeabi_uidivmod, %function
.global __aeabi_uidivmod
__aeabi_uidiv:
__aeabi_uidivmod:

    mrs r2, primask                             // save interrupt mask state
    cpsid i                                     // disable interrupts
    ldr r3, =(SIO_Base)
    str r0, [r3, #SIO_DIV_UDIVIDEND_Offset]
    str r1, [r3, #SIO_DIV_UDIVISOR_Offset]      // starts the calculation

    _div_wait_8_cycles

    ldr r1, [r3, #SIO_DIV_REMAINDER_Offset]
    ldr r0, [r3, #SIO_DIV_QUOTIENT_Offset]      // read the quotient last, clears DIV_CSR.DIRTY
    msr primask, r2                             // restore interrupt mask state
    bx lr

.size __aeabi_uidiv, . - __aeabi_uidiv
.size __aeabi_uidivmod, . - __aeabi_uidivmod

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// signed division; returns the quotient and the remainder (__aeabi_idiv uses only the quotient)
// in:       R0 = int32_t dividend, R1 = int32_t divisor
// out:      R0 = int32_t quotient, R1 = int32_t remainder
// clobbers: R2, R3
// note:     masks interrupts (PRIMASK) during the calculation
.section .sram_text.__aeabi_idivmod, "ax", %progbits
.type __aeabi_idiv, %function
.global __aeabi_idiv
.type __aeabi_idivmod, %function
.global __aeabi_idivmod
__aeabi_idiv:
__aeabi_idivmod:

    mrs r2, primask                             // save interrupt mask state
    cpsid i                                     // disable interrupts
    ldr r3, =(SIO_Base)
    str r0, [r3, #SIO_DIV_SDIVIDEND_Offset]
    str r1, [r3, #SIO_DIV_SDIVISOR_Offset]      // starts the calculation

    _div_wait_8_cycles

    ldr r1, [r3, #SIO_DIV_REMAINDER_Offset]
    ldr r0, [r3, #SIO_DIV_QUOTIENT_Offset]      // read the quotient last, clears DIV_CSR.DIRTY
    msr primask, r2                             // restore interrupt mask state
    bx lr

.size __aeabi_idiv, . - __aeabi_idiv
.size __aeabi_idivmod, . - __aeabi_idivmod

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
