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

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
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

#define IO_QSPI ((IO_QSPI_t*)IO_QSPI_Base)       // IO_QSPI register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from IO_QSPI_Base
#define IO_QSPI_SCLK_Offset     0x00    // GPIO status and control of QSPI_SCLK
#define IO_QSPI_SS_Offset       0x08    // GPIO status and control of QSPI_SS
#define IO_QSPI_SD0_Offset      0x10    // GPIO status and control of QSPI_SD0
#define IO_QSPI_SD1_Offset      0x18    // GPIO status and control of QSPI_SD1
#define IO_QSPI_SD2_Offset      0x20    // GPIO status and control of QSPI_SD2
#define IO_QSPI_SD3_Offset      0x28    // GPIO status and control of QSPI_SD3
#define IO_QSPI_INTR_Offset     0x30    // Raw Interrupts
#define IO_QSPI_PROC0_Offset    0x34    // Interrupts for proc0
#define IO_QSPI_PROC1_Offset    0x40    // Interrupts for proc1
#define IO_QSPI_DORMANT_Offset  0x4c    // Interrupts for dormant_wake

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the IO_QSPI_INT_t sub-block, add to IO_QSPI_PROC0_Offset, IO_QSPI_PROC1_Offset, IO_QSPI_DORMANT_Offset
#define IO_QSPI_INT_INTE_Offset  0x00    // Interrupt Enable
#define IO_QSPI_INT_INTF_Offset  0x04    // Interrupt Force
#define IO_QSPI_INT_INTS_Offset  0x08    // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(IO_QSPI_t, SCLK)     == IO_QSPI_SCLK_Offset,     "IO_QSPI_SCLK_Offset");
_Static_assert(offsetof(IO_QSPI_t, SS)       == IO_QSPI_SS_Offset,       "IO_QSPI_SS_Offset");
_Static_assert(offsetof(IO_QSPI_t, SD0)      == IO_QSPI_SD0_Offset,      "IO_QSPI_SD0_Offset");
_Static_assert(offsetof(IO_QSPI_t, SD1)      == IO_QSPI_SD1_Offset,      "IO_QSPI_SD1_Offset");
_Static_assert(offsetof(IO_QSPI_t, SD2)      == IO_QSPI_SD2_Offset,      "IO_QSPI_SD2_Offset");
_Static_assert(offsetof(IO_QSPI_t, SD3)      == IO_QSPI_SD3_Offset,      "IO_QSPI_SD3_Offset");
_Static_assert(offsetof(IO_QSPI_t, INTR)     == IO_QSPI_INTR_Offset,     "IO_QSPI_INTR_Offset");
_Static_assert(offsetof(IO_QSPI_t, PROC0)    == IO_QSPI_PROC0_Offset,    "IO_QSPI_PROC0_Offset");
_Static_assert(offsetof(IO_QSPI_t, PROC1)    == IO_QSPI_PROC1_Offset,    "IO_QSPI_PROC1_Offset");
_Static_assert(offsetof(IO_QSPI_t, DORMANT)  == IO_QSPI_DORMANT_Offset,  "IO_QSPI_DORMANT_Offset");
_Static_assert(offsetof(IO_QSPI_INT_t, INTE) == IO_QSPI_INT_INTE_Offset, "IO_QSPI_INT_INTE_Offset");
_Static_assert(offsetof(IO_QSPI_INT_t, INTF) == IO_QSPI_INT_INTF_Offset, "IO_QSPI_INT_INTF_Offset");
_Static_assert(offsetof(IO_QSPI_INT_t, INTS) == IO_QSPI_INT_INTS_Offset, "IO_QSPI_INT_INTS_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// IO_QSPI: GPIO_QSPI_x_CTRL registers
// function select, all other fields: see IO_BANK0_GPIO_CTRL_*
#define IO_QSPI_GPIO_CTRL_FUNCSEL_Val_XIP      (0x00 << IO_BANK0_GPIO_CTRL_FUNCSEL_Pos)    // XIP (QSPI flash interface)
#define IO_QSPI_GPIO_CTRL_FUNCSEL_Val_SIO      (0x05 << IO_BANK0_GPIO_CTRL_FUNCSEL_Pos)    // SIO (software controlled GPIO, SIO GPIO_HI_* registers)
#define IO_QSPI_GPIO_CTRL_FUNCSEL_Val_NULL     (0x1f << IO_BANK0_GPIO_CTRL_FUNCSEL_Pos)    // no function

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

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

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_IO_QSPI_H_ */
