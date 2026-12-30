#ifndef _REG_ADDRESS_MAP_H_
#define _REG_ADDRESS_MAP_H_

/*
 *  RP2040 Address Map
 *  Martin Kopka 2022
 *
 *  This file contains base addresses for memory blocks an memory-mapped hardware registers.
 *  extracted from the datasheet section 2.2 Address Map (page 24)
*/

// assembly-safe: everything outside the __ASSEMBLER__ guards expands to plain integer expressions (no casts, no type suffixes),
// so the base addresses and the register definitions can be used in .S files (GCC defines __ASSEMBLER__ when preprocessing them)

#ifndef __ASSEMBLER__
#include <stdint.h>
#include <stddef.h>
#endif

//---- ROM -------------------------------------------------------------------------------------------------------------------------------------------------------

#define ROM_Base                    0x00000000

//---- XIP -------------------------------------------------------------------------------------------------------------------------------------------------------

#define XIP_Base                    0x10000000
#define XIP_NOALLOC_Base            ((XIP_Base) + 0x01000000)
#define XIP_NOCACHE_Base            ((XIP_Base) + 0x02000000)
#define XIP_NOCACHE_NOALLOC_Base    ((XIP_Base) + 0x03000000)
#define XIP_CTRL_Base               ((XIP_Base) + 0x04000000)
#define XIP_SRAM_Base               ((XIP_Base) + 0x05000000)
#define XIP_SRAM_End                ((XIP_Base) + 0x05004000)
#define XIP_SSI_Base                ((XIP_Base) + 0x08000000)
#define FLASH_Base                  XIP_Base

// the size of the external flash is defined by the linker script (_flash_size), a custom linker script must define it as well
// not a compile-time constant (no #if, no _Static_assert); in assembly, use the symbol directly: ldr r0, =_flash_size
#ifndef __ASSEMBLER__
extern uint32_t _flash_size;        // the value is the address of the symbol
#define FLASH_Size                  ((uint32_t)&_flash_size)        // size of the entire flash memory [B]
#define FLASH_End                   ((FLASH_Base) + FLASH_Size)     // first address after the flash memory
#endif

//---- SRAM ------------------------------------------------------------------------------------------------------------------------------------------------------

// SRAM. SRAM0-3 striped
#define SRAM_Base                   0x20000000
#define SRAM_STRIPED_Base           ((SRAM_Base) + 0x00000000)
#define SRAM_STRIPED_End            ((SRAM_Base) + 0x00040000)

// SRAM 4-5 are always non-striped
#define SRAM4_Base                  ((SRAM_Base) + 0x00040000)
#define SRAM5_Base                  ((SRAM_Base) + 0x00041000)
#define SRAM_End                    ((SRAM_Base) + 0x00042000)

// Non striped aliases of SRAM0-3
#define SRAM0_Base                  ((SRAM_Base) + 0x01000000)
#define SRAM1_Base                  ((SRAM_Base) + 0x01010000)
#define SRAM2_Base                  ((SRAM_Base) + 0x01020000)
#define SRAM3_Base                  ((SRAM_Base) + 0x01030000)

//---- APB PERIPHERALS -------------------------------------------------------------------------------------------------------------------------------------------

#define APB_Base                    0x40000000
#define SYSINFO_Base                ((APB_Base) + 0x00000000)       // The sysinfo block contains system information
#define SYSCFG_Base                 ((APB_Base) + 0x00004000)       // The system config block controls miscellaneous chip settings
#define CLOCKS_Base                 ((APB_Base) + 0x00008000)       // The clocks block provides independent clocks to on-chip and external components
#define RESETS_Base                 ((APB_Base) + 0x0000c000)       // The reset controller allows software control of the resets to all of the peripherals that are not critical to boot the processor in RP2040
#define PSM_Base                    ((APB_Base) + 0x00010000)       // The power-on state machine removes the reset from various hardware blocks in a specific order
#define IO_BANK0_Base               ((APB_Base) + 0x00014000)       // The User GPIO bank
#define IO_QSPI_Base                ((APB_Base) + 0x00018000)       // The QSPI bank
#define PADS_BANK0_Base             ((APB_Base) + 0x0001c000)       // Each GPIO is connected to the off-chip world via a "pad". Pads are the electrical interface between the chip’s internal logic and external circuitry. They translate signal voltage levels, support higher currents and offer some protection against electrostatic discharge (ESD) events
#define PADS_QSPI_Base              ((APB_Base) + 0x00020000)       // Each GPIO is connected to the off-chip world via a "pad". Pads are the electrical interface between the chip’s internal logic and external circuitry. They translate signal voltage levels, support higher currents and offer some protection against electrostatic discharge (ESD) events
#define XOSC_Base                   ((APB_Base) + 0x00024000)       // The Crystal Oscillator (XOSC) uses an external crystal to produce an accurate reference clock
#define PLL_SYS_Base                ((APB_Base) + 0x00028000)       // PLL used to generate a system clock
#define PLL_USB_Base                ((APB_Base) + 0x0002c000)       // PLL used to generate a 48MHz USB reference clock
#define BUSCTRL_Base                ((APB_Base) + 0x00030000)       // The RP2040 bus fabric routes addresses and data across the chip
#define UART0_Base                  ((APB_Base) + 0x00034000)       // UART Peripheral, instance 0
#define UART1_Base                  ((APB_Base) + 0x00038000)       // UART Peripheral, instance 1
#define SPI0_Base                   ((APB_Base) + 0x0003c000)       // SPI Peripheral, instance 0
#define SPI1_Base                   ((APB_Base) + 0x00040000)       // SPI Peripheral, instance 1
#define I2C0_Base                   ((APB_Base) + 0x00044000)       // I2C Peripheral, instance 0
#define I2C1_Base                   ((APB_Base) + 0x00048000)       // I2C Peripheral, instance 1
#define ADC_Base                    ((APB_Base) + 0x0004c000)       // ADC Peripheral
#define PWM_Base                    ((APB_Base) + 0x00050000)       // PWM Peripheral
#define TIMER_Base                  ((APB_Base) + 0x00054000)       // Timer Peripheral
#define WATCHDOG_Base               ((APB_Base) + 0x00058000)       // Watchdog Peripheral
#define RTC_Base                    ((APB_Base) + 0x0005c000)       // RTC Peripheral
#define ROSC_Base                   ((APB_Base) + 0x00060000)       // Internal Ring Oscillator registers
#define VREG_AND_CHIP_RESET_Base    ((APB_Base) + 0x00064000)
#define TBMAN_Base                  ((APB_Base) + 0x0006c000)

//---- AHB-LITE PERIPHERALS --------------------------------------------------------------------------------------------------------------------------------------

// AHB-Lite Peripherals
#define AHB_Base                    0x50000000
#define DMA_Base                    ((AHB_Base) + 0x00000000)

// USB has a DPRAM at its base followed by registers:
#define USBCTRL_Base                ((AHB_Base) + 0x00100000)
#define USBCTRL_DPRAM_Base          ((USBCTRL_Base) + 0x00000000)
#define USBCTRL_REGS_Base           ((USBCTRL_Base) + 0x00010000)

// Remaining AHB-Lite Peripherals
#define PIO0_Base                   ((AHB_Base) + 0x00200000)
#define PIO1_Base                   ((AHB_Base) + 0x00300000)
#define XIP_AUX_Base                ((AHB_Base) + 0x00400000)

//---- IOPORT REGISTERS ------------------------------------------------------------------------------------------------------------------------------------------

// IOPORT Peripherals
#define IOPORT_Base                 0xd0000000
#define SIO_Base                    ((IOPORT_Base) + 0x00000000)

//---- CORTEX-M0+ INTERNAL REGISTERS -----------------------------------------------------------------------------------------------------------------------------

#define CORTEX_M0PLUS_Base          0xe0000000

//---- ATOMIC REGISTER ACCESS ALIASES ----------------------------------------------------------------------------------------------------------------------------

// every APB and AHB-Lite register block is mirrored at these offsets from its base, a write performs the operation on the register in one bus write
// CAUTION: not available for SIO (it has its own _SET / _CLR / _XOR registers) and for Cortex-M0+ internal registers (NVIC, SysTick, SCB)
// CAUTION: on UART, SPI, I2C and SSI the alias is implemented by a read-modify-write at the peripheral (+2 cycles) - never use it on FIFO
//          data registers or read-to-clear registers of these peripherals
// assembly: ldr r1, =(RESETS_Base + REG_ALIAS_CLR_Offset) / str r0, [r1, #RESETS_RESET_Offset] clears the bits of r0 in RESETS_RESET
#define REG_ALIAS_RW_Offset         0x0000      // normal read / write access
#define REG_ALIAS_XOR_Offset        0x1000      // atomic XOR on write (the written 1 bits are toggled)
#define REG_ALIAS_SET_Offset        0x2000      // atomic bitmask set on write (the written 1 bits are set)
#define REG_ALIAS_CLR_Offset        0x3000      // atomic bitmask clear on write (the written 1 bits are cleared)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// _u(x) appends the unsigned suffix in C (so _BIT(31) is a valid constant, 1 << 31 overflows a signed int) and nothing in assembly
#ifdef __ASSEMBLER__
#define _u(x) x
#else
#define _u(x) x ## u
#endif

#define _BIT(bit) (_u(1) << (bit))      // single-bit field

#ifndef __ASSEMBLER__
typedef volatile uint32_t reg_t;        // register definition data type
#endif

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_ADDRESS_MAP_H_ */
