#ifndef _RP2040_H_
#define _RP2040_H_

/*
 *  RP2040 Register definitions
 *  Martin Kopka 2022
 *
 *  Assembly-safe: a .S file can include this header (GCC defines __ASSEMBLER__ when preprocessing it) and gets the base addresses,
 *  register offsets, bit definitions and the CMSIS configuration; the types, the CMSIS core header and the utility macros are C only
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
#include <stdint.h>
#include <stdbool.h>
#endif

//---- REGISTER DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------------

#include "registers/sio.h"
#include "registers/dma.h"
#include "registers/vreg.h"
#include "registers/psm.h"
#include "registers/resets.h"
#include "registers/clocks.h"
#include "registers/xosc.h"
#include "registers/rosc.h"
#include "registers/pll.h"
#include "registers/io_bank0.h"
#include "registers/pads_bank0.h"
#include "registers/pio.h"
#include "registers/usb.h"
#include "registers/uart.h"
#include "registers/i2c.h"
#include "registers/spi.h"
#include "registers/pwm.h"
#include "registers/timer.h"
#include "registers/watchdog.h"
#include "registers/rtc.h"
#include "registers/adc.h"
#include "registers/ssi.h"
#include "registers/xip_ctrl.h"
#include "registers/syscfg.h"
#include "registers/sysinfo.h"
#include "registers/busctrl.h"
#include "registers/io_qspi.h"
#include "registers/pads_qspi.h"
#include "registers/tbman.h"

// the remaining defines are C-only
#ifndef __ASSEMBLER__

//---- CMSIS CONFIG ----------------------------------------------------------------------------------------------------------------------------------------------

#define __CM0PLUS_REV               0x0001      // core revision
#define __MPU_PRESENT               1           // Memory Protection Unit present
#define __VTOR_PRESENT              1           // Vector Table Offset Register present
#define __NVIC_PRIO_BITS            2           // 2 NVIC priority bits
#define __Vendor_SysTickConfig      0           // SysTick configuration
#define __FPU_PRESENT               0           // Floating Point Unit not present

//---- INTERRUPTS ------------------------------------------------------------------------------------------------------------------------------------------------

#include "startup/irq_handlers.h"

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

typedef enum {

    // Cortex-M0+ Processor Exceptions
    NonMaskableInt_IRQn = -14,    // Non maskable interrupt
    HardFault_IRQn      = -13,    // Hard fault (priority fixed, cannot be configured)
    SVCall_IRQn         = -5,     // System Service call via the SVC instruction
    PendSV_IRQn         = -2,     // Pendable request for system service
    SysTick_IRQn        = -1,     // System tick timer

    // RP2040 specific Interrupts (IRQn ↔ handler name: XXX_IRQn ↔ XXX_Handler)
    TIMER0_IRQn     = 0,    // timer alarm 0
    TIMER1_IRQn     = 1,    // timer alarm 1
    TIMER2_IRQn     = 2,    // timer alarm 2
    TIMER3_IRQn     = 3,    // timer alarm 3
    PWM_WRAP_IRQn   = 4,    // PWM counter wrap
    USBCTRL_IRQn    = 5,    // USB controller
    XIP_IRQn        = 6,    // XIP
    PIO0_0_IRQn     = 7,    // PIO0 interrupt 0
    PIO0_1_IRQn     = 8,    // PIO0 interrupt 1
    PIO1_0_IRQn     = 9,    // PIO1 interrupt 0
    PIO1_1_IRQn     = 10,   // PIO1 interrupt 1
    DMA0_IRQn       = 11,   // DMA interrupt 0
    DMA1_IRQn       = 12,   // DMA interrupt 1
    IO_BANK0_IRQn   = 13,   // GPIO bank 0
    IO_QSPI_IRQn    = 14,   // QSPI GPIOs
    SIO_PROC0_IRQn  = 15,   // SIO (inter-core FIFO) of core 0
    SIO_PROC1_IRQn  = 16,   // SIO (inter-core FIFO) of core 1
    CLOCKS_IRQn     = 17,   // clocks (clk_sys resus)
    SPI0_IRQn       = 18,   // SPI0
    SPI1_IRQn       = 19,   // SPI1
    UART0_IRQn      = 20,   // UART0
    UART1_IRQn      = 21,   // UART1
    ADC_FIFO_IRQn   = 22,   // ADC FIFO
    I2C0_IRQn       = 23,   // I2C0
    I2C1_IRQn       = 24,   // I2C1
    RTC_IRQn        = 25,   // RTC

    // these IRQ lines are not connected to peripherals but the CPU can be forced to enter their handler (NVIC ISPR)
    SW0_IRQn        = 26,   // software interrupt 0
    SW1_IRQn        = 27,   // software interrupt 1
    SW2_IRQn        = 28,   // software interrupt 2
    SW3_IRQn        = 29,   // software interrupt 3
    SW4_IRQn        = 30,   // software interrupt 4
    SW5_IRQn        = 31    // software interrupt 5

} IRQn_Type;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

#include "CMSIS/core_cm0plus.h"

//---- UTILITY FUNCTIONS -----------------------------------------------------------------------------------------------------------------------------------------

// set bits in a register
#define set_bits(address, mask) ((address) |= ((uint32_t)(mask)))

// clear bits in a register
#define clear_bits(address, mask) ((address) &= ~((uint32_t)(mask)))

// xor bits in a register
#define xor_bits(address, mask) ((address) ^= ((uint32_t)(mask)))

// tests if a bit is set
#define bit_is_set(address, mask) ((address) & (mask))

// tests if a bit is clear
#define bit_is_clear(address, mask) (!((address) & (mask)))

/** writes a value to the bits selected by mask (read-modify-write), the other bits are left unchanged
 * @param address register to manipulate
 * @param value new value, already shifted into position (e.g. a FIELD_Val_X constant or field_value())
 * @param mask bits to write, the value is masked so it cannot change bits outside of the mask
 *  e.g. write_masked(PWM->CH[0].CSR, PWM_CSR_DIVMODE_Val_RISE | PWM_CSR_PH_CORRECT, PWM_CSR_DIVMODE_Msk | PWM_CSR_PH_CORRECT)
 *  CAUTION: address is evaluated twice, do not pass expressions with side effects */
#define write_masked(address, value, mask) ((address) = ((address) & ~((uint32_t)(mask))) | (((uint32_t)(value)) & ((uint32_t)(mask))))

// shifts a value into the position of a bitfield and masks it to the field width (bits that do not fit are cut off)
// e.g. field_value(div, CLK_DIV_INT) == ((div << CLK_DIV_INT_Pos) & CLK_DIV_INT_Msk)
#define field_value(value, field) ((((uint32_t)(value)) << field##_Pos) & field##_Msk)

// extracts a bitfield from a register value
// e.g. field_get(ADC->CS, ADC_CS_AINSEL) == ((ADC->CS & ADC_CS_AINSEL_Msk) >> ADC_CS_AINSEL_Pos)
#define field_get(address, field) ((((uint32_t)(address)) & field##_Msk) >> field##_Pos)

// writes a value to a bitfield of a register (read-modify-write)
// e.g. write_field(CLOCKS->CLK[clk_sys].DIV, 2, CLK_DIV_INT)
#define write_field(address, value, field) write_masked(address, field_value(value, field), field##_Msk)

// waits while the condition is true, but at most for the specified number of polling loop iterations
// evaluates to true if the condition became false, false on timeout; the condition is evaluated in every iteration
// e.g. if (!wait_while(bit_is_clear(XOSC->STATUS, XOSC_STATUS_STABLE), 500000)) return (false);
#define wait_while(condition, max_loops) ({uint32_t __loops = (max_loops); while ((condition) && (__loops != 0)) __loops--; !(condition);})

//- - RP2040 ONLY - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

/* atomic variants using the register block aliases at REG_ALIAS_XOR_Offset, REG_ALIAS_SET_Offset and REG_ALIAS_CLR_Offset of every peripheral (registers/address_map.h)
 * the bus performs the operation in a single write, an interrupt or the other core cannot tear it (no software read-modify-write)
 * CAUTION: not available for SIO (it has its own _SET / _CLR / _XOR registers) and for Cortex-M0+ internal registers (NVIC, SysTick, SCB)
 * CAUTION: on UART, SPI, I2C and SSI the alias is implemented by a read-modify-write at the peripheral (+2 cycles) - never use them on FIFO
 *          data registers or read-to-clear registers of these peripherals
 * CAUTION: write_masked_atomic() only protects the bits outside of the mask, two writers changing the same field still race */

// set bits in a register atomically
#define set_bits_atomic(address, mask) (*(reg_t*)((uintptr_t)&(address) + REG_ALIAS_SET_Offset) = ((uint32_t)(mask)))

// clear bits in a register atomically
#define clear_bits_atomic(address, mask) (*(reg_t*)((uintptr_t)&(address) + REG_ALIAS_CLR_Offset) = ((uint32_t)(mask)))

// xor bits in a register atomically
#define xor_bits_atomic(address, mask) (*(reg_t*)((uintptr_t)&(address) + REG_ALIAS_XOR_Offset) = ((uint32_t)(mask)))

// writes a value to the bits selected by mask, the other bits are updated atomically (single read, then XOR alias write)
#define write_masked_atomic(address, value, mask) xor_bits_atomic(address, ((address) ^ ((uint32_t)(value))) & ((uint32_t)(mask)))

// writes a value to a bitfield of a register, the other bits are updated atomically
#define write_field_atomic(address, value, field) write_masked_atomic(address, field_value(value, field), field##_Msk)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// evaluates to a number of elements of a given array
#define countof(array) (sizeof(array) / sizeof((array)[0]))

// converts a macro to a string literal with its value, e.g. STRINGIFY(FW_VERSION) is "1" for #define FW_VERSION 1
#define STRINGIFY(macro)    __STRINGIFY(macro)
#define __STRINGIFY(value)  #value      // the second level is needed to expand the macro first

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#define force_inline inline __attribute__((always_inline))          // forces the compiler to inline a function
#define SRAM_FUNC __attribute__((section(".sram_text"), noinline))  // places a function to SRAM

#endif /* __ASSEMBLER__ */

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _RP2040_H_ */
