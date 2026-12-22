#ifndef _REG_IO_QSPI_H_
#define _REG_IO_QSPI_H_

/*
 *  RP2040 IO_QSPI register definitions
 *  Martin Kopka 2026
 *
 *  GPIO control of the 6 QSPI pins (SCLK, SS, SD0 - SD3). The STATUS and CTRL registers have the same bit layout as IO_BANK0,
 *  use the IO_BANK0_GPIO_STATUS_* and IO_BANK0_GPIO_CTRL_* definitions, only the FUNCSEL values differ (IO_QSPI_GPIO_CTRL_FUNCSEL_Val_*)
 *  CAUTION: the pins are used by XIP to execute from flash. Reconfiguring them while code runs from flash crashes the chip
*/

#include "registers/address_map.h"
#include "registers/io_bank0.h"

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct {

    reg_t INTE;            // Interrupt Enable
    reg_t INTF;            // Interrupt Force
    reg_t INTS;            // Interrupt status after masking & forcing

} IO_QSPI_INT_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    IO_BANK0_GPIO_t SCLK;          // GPIO status and control of QSPI_SCLK
    IO_BANK0_GPIO_t SS;            // GPIO status and control of QSPI_SS
    IO_BANK0_GPIO_t SD0;           // GPIO status and control of QSPI_SD0
    IO_BANK0_GPIO_t SD1;           // GPIO status and control of QSPI_SD1
    IO_BANK0_GPIO_t SD2;           // GPIO status and control of QSPI_SD2
    IO_BANK0_GPIO_t SD3;           // GPIO status and control of QSPI_SD3
    reg_t INTR;                    // Raw Interrupts
    IO_QSPI_INT_t PROC0;           // Interrupts for proc0
    IO_QSPI_INT_t PROC1;           // Interrupts for proc1
    IO_QSPI_INT_t DORMANT;         // Interrupts for dormant_wake

} IO_QSPI_t;

#define IO_QSPI ((IO_QSPI_t*)IO_QSPI_BASE)       // IO_QSPI register block

//==== REGISTER BIT DEFINITIONS ==================================================================================================================================

// IO_QSPI: GPIO_QSPI_x_CTRL registers
// function select, all other fields: see IO_BANK0_GPIO_CTRL_*
#define IO_QSPI_GPIO_CTRL_FUNCSEL_Val_XIP      (0x00 << IO_BANK0_GPIO_CTRL_FUNCSEL_Pos)    // XIP (QSPI flash interface)
#define IO_QSPI_GPIO_CTRL_FUNCSEL_Val_SIO      (0x05 << IO_BANK0_GPIO_CTRL_FUNCSEL_Pos)    // SIO (software controlled GPIO, SIO GPIO_HI_* registers)
#define IO_QSPI_GPIO_CTRL_FUNCSEL_Val_NULL     (0x1f << IO_BANK0_GPIO_CTRL_FUNCSEL_Pos)    // no function

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// IO_QSPI: INTR, PROCx_INTE, PROCx_INTF, PROCx_INTS, DORMANT_WAKE_INTE, DORMANT_WAKE_INTF and DORMANT_WAKE_INTS registers
// 4 bits per pin. The EDGE bits latch and are cleared by writing 1 to INTR, the LEVEL bits follow the pin

#define IO_QSPI_SD3_EDGE_HIGH      _BIT(23)
#define IO_QSPI_SD3_EDGE_LOW       _BIT(22)
#define IO_QSPI_SD3_LEVEL_HIGH     _BIT(21)
#define IO_QSPI_SD3_LEVEL_LOW      _BIT(20)
#define IO_QSPI_SD2_EDGE_HIGH      _BIT(19)
#define IO_QSPI_SD2_EDGE_LOW       _BIT(18)
#define IO_QSPI_SD2_LEVEL_HIGH     _BIT(17)
#define IO_QSPI_SD2_LEVEL_LOW      _BIT(16)
#define IO_QSPI_SD1_EDGE_HIGH      _BIT(15)
#define IO_QSPI_SD1_EDGE_LOW       _BIT(14)
#define IO_QSPI_SD1_LEVEL_HIGH     _BIT(13)
#define IO_QSPI_SD1_LEVEL_LOW      _BIT(12)
#define IO_QSPI_SD0_EDGE_HIGH      _BIT(11)
#define IO_QSPI_SD0_EDGE_LOW       _BIT(10)
#define IO_QSPI_SD0_LEVEL_HIGH     _BIT( 9)
#define IO_QSPI_SD0_LEVEL_LOW      _BIT( 8)
#define IO_QSPI_SS_EDGE_HIGH       _BIT( 7)
#define IO_QSPI_SS_EDGE_LOW        _BIT( 6)
#define IO_QSPI_SS_LEVEL_HIGH      _BIT( 5)
#define IO_QSPI_SS_LEVEL_LOW       _BIT( 4)
#define IO_QSPI_SCLK_EDGE_HIGH     _BIT( 3)
#define IO_QSPI_SCLK_EDGE_LOW      _BIT( 2)
#define IO_QSPI_SCLK_LEVEL_HIGH    _BIT( 1)
#define IO_QSPI_SCLK_LEVEL_LOW     _BIT( 0)

//================================================================================================================================================================

#endif /* _REG_IO_QSPI_H_ */
