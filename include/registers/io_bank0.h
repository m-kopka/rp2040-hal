#ifndef _REG_IO_BANK0_H_
#define _REG_IO_BANK0_H_

/*
 *  RP2040 IO_Bank0 register definitions
 *  Martin Kopka 2022
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#define IO_BANK0_GPIO_COUNT 30

#ifndef __ASSEMBLER__
typedef struct {

    reg_t STATUS;      // GPIO status
    reg_t CTRL;        // GPIO control including function select and overrides.

} IO_BANK0_GPIO_t;

typedef struct {

    reg_t INTE[4];     // Interrupt Enable
    reg_t INTF[4];     // Interrupt Force
    reg_t INTS[4];     // Interrupt status after masking & forcing

} IO_BANK0_INT_t;

typedef struct {

    IO_BANK0_GPIO_t GPIO[IO_BANK0_GPIO_COUNT];      // GPIO status and control
    reg_t INTR[4];                             // Raw Interrupts
    IO_BANK0_INT_t PROC0;                           // Interrupts for proc0
    IO_BANK0_INT_t PROC1;                           // Interrupts for proc1
    IO_BANK0_INT_t DORMANT;                         // Interrupts for dormant_wake

} IO_BANK0_t;

#define IO_BANK0 ((IO_BANK0_t*)IO_BANK0_Base)       // IO_BANK0 register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from IO_BANK0_Base
#define IO_BANK0_GPIO_Offset(n)  (0x000 + 8 * (n))    // GPIO status and control
#define IO_BANK0_INTR_Offset(n)  (0x0f0 + 4 * (n))    // Raw Interrupts
#define IO_BANK0_PROC0_Offset    0x100                // Interrupts for proc0
#define IO_BANK0_PROC1_Offset    0x130                // Interrupts for proc1
#define IO_BANK0_DORMANT_Offset  0x160                // Interrupts for dormant_wake

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the IO_BANK0_GPIO_t sub-block, add to IO_BANK0_GPIO_Offset(n)
#define IO_BANK0_GPIO_STATUS_Offset  0x00    // GPIO status
#define IO_BANK0_GPIO_CTRL_Offset    0x04    // GPIO control including function select and overrides.

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the IO_BANK0_INT_t sub-block, add to IO_BANK0_PROC0_Offset, IO_BANK0_PROC1_Offset, IO_BANK0_DORMANT_Offset
#define IO_BANK0_INT_INTE_Offset(n)  (0x00 + 4 * (n))    // Interrupt Enable
#define IO_BANK0_INT_INTF_Offset(n)  (0x10 + 4 * (n))    // Interrupt Force
#define IO_BANK0_INT_INTS_Offset(n)  (0x20 + 4 * (n))    // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(IO_BANK0_t, GPIO[0])                       == IO_BANK0_GPIO_Offset(0),                       "IO_BANK0_GPIO_Offset");
_Static_assert(offsetof(IO_BANK0_t, GPIO[IO_BANK0_GPIO_COUNT - 1]) == IO_BANK0_GPIO_Offset(IO_BANK0_GPIO_COUNT - 1), "IO_BANK0_GPIO_Offset");
_Static_assert(offsetof(IO_BANK0_t, INTR[0])                       == IO_BANK0_INTR_Offset(0),                       "IO_BANK0_INTR_Offset");
_Static_assert(offsetof(IO_BANK0_t, INTR[3])                       == IO_BANK0_INTR_Offset(3),                       "IO_BANK0_INTR_Offset");
_Static_assert(offsetof(IO_BANK0_t, PROC0)                         == IO_BANK0_PROC0_Offset,                         "IO_BANK0_PROC0_Offset");
_Static_assert(offsetof(IO_BANK0_t, PROC1)                         == IO_BANK0_PROC1_Offset,                         "IO_BANK0_PROC1_Offset");
_Static_assert(offsetof(IO_BANK0_t, DORMANT)                       == IO_BANK0_DORMANT_Offset,                       "IO_BANK0_DORMANT_Offset");
_Static_assert(offsetof(IO_BANK0_GPIO_t, STATUS)                   == IO_BANK0_GPIO_STATUS_Offset,                   "IO_BANK0_GPIO_STATUS_Offset");
_Static_assert(offsetof(IO_BANK0_GPIO_t, CTRL)                     == IO_BANK0_GPIO_CTRL_Offset,                     "IO_BANK0_GPIO_CTRL_Offset");
_Static_assert(offsetof(IO_BANK0_INT_t, INTE[0])                   == IO_BANK0_INT_INTE_Offset(0),                   "IO_BANK0_INT_INTE_Offset");
_Static_assert(offsetof(IO_BANK0_INT_t, INTE[3])                   == IO_BANK0_INT_INTE_Offset(3),                   "IO_BANK0_INT_INTE_Offset");
_Static_assert(offsetof(IO_BANK0_INT_t, INTF[0])                   == IO_BANK0_INT_INTF_Offset(0),                   "IO_BANK0_INT_INTF_Offset");
_Static_assert(offsetof(IO_BANK0_INT_t, INTF[3])                   == IO_BANK0_INT_INTF_Offset(3),                   "IO_BANK0_INT_INTF_Offset");
_Static_assert(offsetof(IO_BANK0_INT_t, INTS[0])                   == IO_BANK0_INT_INTS_Offset(0),                   "IO_BANK0_INT_INTS_Offset");
_Static_assert(offsetof(IO_BANK0_INT_t, INTS[3])                   == IO_BANK0_INT_INTS_Offset(3),                   "IO_BANK0_INT_INTS_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// IO_BANK0: GPIO_STATUS register
// GPIO status
#define IO_BANK0_GPIO_STATUS_IRQTOPROC       _BIT(26)        // interrupt to processors, after override is applied
#define IO_BANK0_GPIO_STATUS_IRQFROMPAD      _BIT(24)        // interrupt from pad before override is applied
#define IO_BANK0_GPIO_STATUS_INTOPERI        _BIT(19)        // input signal to peripheral, after override is applied
#define IO_BANK0_GPIO_STATUS_INFROMPAD       _BIT(17)        // input signal from pad, before override is applied
#define IO_BANK0_GPIO_STATUS_OETOPAD         _BIT(13)        // output enable to pad after register override is applied
#define IO_BANK0_GPIO_STATUS_OEFROMPERI      _BIT(12)        // output enable from selected peripheral, before register override is applied
#define IO_BANK0_GPIO_STATUS_OUTTOPAD        _BIT( 9)        // output signal to pad after register override is applied
#define IO_BANK0_GPIO_STATUS_OUTFROMPERI     _BIT( 8)        // output signal from selected peripheral, before register override is applied

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// IO_BANK0: GPIO_CTRL register
// GPIO control including function select and overrides.
// interrupt override
#define IO_BANK0_GPIO_CTRL_IRQOVER_Pos          28
#define IO_BANK0_GPIO_CTRL_IRQOVER_Msk          0x30000000
#define IO_BANK0_GPIO_CTRL_IRQOVER_Val_NORMAL   (0x0 << IO_BANK0_GPIO_CTRL_IRQOVER_Pos)     // don't invert the interrupt
#define IO_BANK0_GPIO_CTRL_IRQOVER_Val_INVERT   (0x1 << IO_BANK0_GPIO_CTRL_IRQOVER_Pos)     // invert the interrupt
#define IO_BANK0_GPIO_CTRL_IRQOVER_Val_LOW      (0x2 << IO_BANK0_GPIO_CTRL_IRQOVER_Pos)     // drive interrupt low
#define IO_BANK0_GPIO_CTRL_IRQOVER_Val_HIGH     (0x3 << IO_BANK0_GPIO_CTRL_IRQOVER_Pos)     // drive interrupt high

// peripheral input override
#define IO_BANK0_GPIO_CTRL_INOVER_Pos           16
#define IO_BANK0_GPIO_CTRL_INOVER_Msk           0x00030000
#define IO_BANK0_GPIO_CTRL_INOVER_Val_NORMAL    (0x0 << IO_BANK0_GPIO_CTRL_INOVER_Pos)      // don't invert the peri input
#define IO_BANK0_GPIO_CTRL_INOVER_Val_INVERT    (0x1 << IO_BANK0_GPIO_CTRL_INOVER_Pos)      // invert the peri input
#define IO_BANK0_GPIO_CTRL_INOVER_Val_LOW       (0x2 << IO_BANK0_GPIO_CTRL_INOVER_Pos)      // drive peri input low
#define IO_BANK0_GPIO_CTRL_INOVER_Val_HIGH      (0x3 << IO_BANK0_GPIO_CTRL_INOVER_Pos)      // drive peri input high

// output enable override
#define IO_BANK0_GPIO_CTRL_OEOVER_Pos           12
#define IO_BANK0_GPIO_CTRL_OEOVER_Msk           0x00003000
#define IO_BANK0_GPIO_CTRL_OEOVER_Val_NORMAL    (0x0 << IO_BANK0_GPIO_CTRL_OEOVER_Pos)      // drive output enable from peripheral signal selected by funcsel
#define IO_BANK0_GPIO_CTRL_OEOVER_Val_INVERT    (0x1 << IO_BANK0_GPIO_CTRL_OEOVER_Pos)      // drive output enable from inverse of peripheral signal selected by funcsel
#define IO_BANK0_GPIO_CTRL_OEOVER_Val_DISABLE   (0x2 << IO_BANK0_GPIO_CTRL_OEOVER_Pos)      // disable output
#define IO_BANK0_GPIO_CTRL_OEOVER_Val_ENABLE    (0x3 << IO_BANK0_GPIO_CTRL_OEOVER_Pos)      // enable output

// output override
#define IO_BANK0_GPIO_CTRL_OUTOVER_Pos          8
#define IO_BANK0_GPIO_CTRL_OUTOVER_Msk          0x00000300
#define IO_BANK0_GPIO_CTRL_OUTOVER_Val_NORMAL   (0x0 << IO_BANK0_GPIO_CTRL_OUTOVER_Pos)     // drive output from peripheral signal selected by funcsel
#define IO_BANK0_GPIO_CTRL_OUTOVER_Val_INVERT   (0x1 << IO_BANK0_GPIO_CTRL_OUTOVER_Pos)     // drive output from inverse of peripheral signal selected by funcsel
#define IO_BANK0_GPIO_CTRL_OUTOVER_Val_LOW      (0x2 << IO_BANK0_GPIO_CTRL_OUTOVER_Pos)     // drive output low
#define IO_BANK0_GPIO_CTRL_OUTOVER_Val_HIGH     (0x3 << IO_BANK0_GPIO_CTRL_OUTOVER_Pos)     // drive output high

// function select (see the GPIO function table in the datasheet, 0x1f = NULL)

#define IO_BANK0_GPIO_CTRL_FUNCSEL_Pos      0
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Msk      0x0000001f
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_XIP  0x00
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_SPI  0x01
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_UART 0x02
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_I2C  0x03
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_PWM  0x04
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_SIO  0x05
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_PIO0 0x06
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_PIO1 0x07
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_GPCK 0x08
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_USB  0x09
#define IO_BANK0_GPIO_CTRL_FUNCSEL_Val_NULL 0x1f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// IO_BANK0: INTR0-3, PROCx_INTE0-3, PROCx_INTF0-3, PROCx_INTS0-3, DORMANT_WAKE_INTE0-3, DORMANT_WAKE_INTF0-3 and DORMANT_WAKE_INTS0-3 registers
// 4 bits per GPIO, 8 GPIOs per register. The EDGE bits latch and are cleared by writing 1 to INTRx, the LEVEL bits follow the pin
// IO_BANK0_n_GPIOx_* → register index n = x / 8
#define IO_BANK0_0_GPIO7_EDGE_HIGH       _BIT(31)
#define IO_BANK0_0_GPIO7_EDGE_LOW        _BIT(30)
#define IO_BANK0_0_GPIO7_LEVEL_HIGH      _BIT(29)
#define IO_BANK0_0_GPIO7_LEVEL_LOW       _BIT(28)

#define IO_BANK0_0_GPIO6_EDGE_HIGH       _BIT(27)
#define IO_BANK0_0_GPIO6_EDGE_LOW        _BIT(26)
#define IO_BANK0_0_GPIO6_LEVEL_HIGH      _BIT(25)
#define IO_BANK0_0_GPIO6_LEVEL_LOW       _BIT(24)

#define IO_BANK0_0_GPIO5_EDGE_HIGH       _BIT(23)
#define IO_BANK0_0_GPIO5_EDGE_LOW        _BIT(22)
#define IO_BANK0_0_GPIO5_LEVEL_HIGH      _BIT(21)
#define IO_BANK0_0_GPIO5_LEVEL_LOW       _BIT(20)

#define IO_BANK0_0_GPIO4_EDGE_HIGH       _BIT(19)
#define IO_BANK0_0_GPIO4_EDGE_LOW        _BIT(18)
#define IO_BANK0_0_GPIO4_LEVEL_HIGH      _BIT(17)
#define IO_BANK0_0_GPIO4_LEVEL_LOW       _BIT(16)

#define IO_BANK0_0_GPIO3_EDGE_HIGH       _BIT(15)
#define IO_BANK0_0_GPIO3_EDGE_LOW        _BIT(14)
#define IO_BANK0_0_GPIO3_LEVEL_HIGH      _BIT(13)
#define IO_BANK0_0_GPIO3_LEVEL_LOW       _BIT(12)

#define IO_BANK0_0_GPIO2_EDGE_HIGH       _BIT(11)
#define IO_BANK0_0_GPIO2_EDGE_LOW        _BIT(10)
#define IO_BANK0_0_GPIO2_LEVEL_HIGH      _BIT( 9)
#define IO_BANK0_0_GPIO2_LEVEL_LOW       _BIT( 8)

#define IO_BANK0_0_GPIO1_EDGE_HIGH       _BIT( 7)
#define IO_BANK0_0_GPIO1_EDGE_LOW        _BIT( 6)
#define IO_BANK0_0_GPIO1_LEVEL_HIGH      _BIT( 5)
#define IO_BANK0_0_GPIO1_LEVEL_LOW       _BIT( 4)

#define IO_BANK0_0_GPIO0_EDGE_HIGH       _BIT( 3)
#define IO_BANK0_0_GPIO0_EDGE_LOW        _BIT( 2)
#define IO_BANK0_0_GPIO0_LEVEL_HIGH      _BIT( 1)
#define IO_BANK0_0_GPIO0_LEVEL_LOW       _BIT( 0)

#define IO_BANK0_1_GPIO15_EDGE_HIGH      _BIT(31)
#define IO_BANK0_1_GPIO15_EDGE_LOW       _BIT(30)
#define IO_BANK0_1_GPIO15_LEVEL_HIGH     _BIT(29)
#define IO_BANK0_1_GPIO15_LEVEL_LOW      _BIT(28)

#define IO_BANK0_1_GPIO14_EDGE_HIGH      _BIT(27)
#define IO_BANK0_1_GPIO14_EDGE_LOW       _BIT(26)
#define IO_BANK0_1_GPIO14_LEVEL_HIGH     _BIT(25)
#define IO_BANK0_1_GPIO14_LEVEL_LOW      _BIT(24)

#define IO_BANK0_1_GPIO13_EDGE_HIGH      _BIT(23)
#define IO_BANK0_1_GPIO13_EDGE_LOW       _BIT(22)
#define IO_BANK0_1_GPIO13_LEVEL_HIGH     _BIT(21)
#define IO_BANK0_1_GPIO13_LEVEL_LOW      _BIT(20)

#define IO_BANK0_1_GPIO12_EDGE_HIGH      _BIT(19)
#define IO_BANK0_1_GPIO12_EDGE_LOW       _BIT(18)
#define IO_BANK0_1_GPIO12_LEVEL_HIGH     _BIT(17)
#define IO_BANK0_1_GPIO12_LEVEL_LOW      _BIT(16)

#define IO_BANK0_1_GPIO11_EDGE_HIGH      _BIT(15)
#define IO_BANK0_1_GPIO11_EDGE_LOW       _BIT(14)
#define IO_BANK0_1_GPIO11_LEVEL_HIGH     _BIT(13)
#define IO_BANK0_1_GPIO11_LEVEL_LOW      _BIT(12)

#define IO_BANK0_1_GPIO10_EDGE_HIGH      _BIT(11)
#define IO_BANK0_1_GPIO10_EDGE_LOW       _BIT(10)
#define IO_BANK0_1_GPIO10_LEVEL_HIGH     _BIT( 9)
#define IO_BANK0_1_GPIO10_LEVEL_LOW      _BIT( 8)

#define IO_BANK0_1_GPIO9_EDGE_HIGH       _BIT( 7)
#define IO_BANK0_1_GPIO9_EDGE_LOW        _BIT( 6)
#define IO_BANK0_1_GPIO9_LEVEL_HIGH      _BIT( 5)
#define IO_BANK0_1_GPIO9_LEVEL_LOW       _BIT( 4)

#define IO_BANK0_1_GPIO8_EDGE_HIGH       _BIT( 3)
#define IO_BANK0_1_GPIO8_EDGE_LOW        _BIT( 2)
#define IO_BANK0_1_GPIO8_LEVEL_HIGH      _BIT( 1)
#define IO_BANK0_1_GPIO8_LEVEL_LOW       _BIT( 0)

#define IO_BANK0_2_GPIO23_EDGE_HIGH      _BIT(31)
#define IO_BANK0_2_GPIO23_EDGE_LOW       _BIT(30)
#define IO_BANK0_2_GPIO23_LEVEL_HIGH     _BIT(29)
#define IO_BANK0_2_GPIO23_LEVEL_LOW      _BIT(28)

#define IO_BANK0_2_GPIO22_EDGE_HIGH      _BIT(27)
#define IO_BANK0_2_GPIO22_EDGE_LOW       _BIT(26)
#define IO_BANK0_2_GPIO22_LEVEL_HIGH     _BIT(25)
#define IO_BANK0_2_GPIO22_LEVEL_LOW      _BIT(24)

#define IO_BANK0_2_GPIO21_EDGE_HIGH      _BIT(23)
#define IO_BANK0_2_GPIO21_EDGE_LOW       _BIT(22)
#define IO_BANK0_2_GPIO21_LEVEL_HIGH     _BIT(21)
#define IO_BANK0_2_GPIO21_LEVEL_LOW      _BIT(20)

#define IO_BANK0_2_GPIO20_EDGE_HIGH      _BIT(19)
#define IO_BANK0_2_GPIO20_EDGE_LOW       _BIT(18)
#define IO_BANK0_2_GPIO20_LEVEL_HIGH     _BIT(17)
#define IO_BANK0_2_GPIO20_LEVEL_LOW      _BIT(16)

#define IO_BANK0_2_GPIO19_EDGE_HIGH      _BIT(15)
#define IO_BANK0_2_GPIO19_EDGE_LOW       _BIT(14)
#define IO_BANK0_2_GPIO19_LEVEL_HIGH     _BIT(13)
#define IO_BANK0_2_GPIO19_LEVEL_LOW      _BIT(12)

#define IO_BANK0_2_GPIO18_EDGE_HIGH      _BIT(11)
#define IO_BANK0_2_GPIO18_EDGE_LOW       _BIT(10)
#define IO_BANK0_2_GPIO18_LEVEL_HIGH     _BIT( 9)
#define IO_BANK0_2_GPIO18_LEVEL_LOW      _BIT( 8)

#define IO_BANK0_2_GPIO17_EDGE_HIGH      _BIT( 7)
#define IO_BANK0_2_GPIO17_EDGE_LOW       _BIT( 6)
#define IO_BANK0_2_GPIO17_LEVEL_HIGH     _BIT( 5)
#define IO_BANK0_2_GPIO17_LEVEL_LOW      _BIT( 4)

#define IO_BANK0_2_GPIO16_EDGE_HIGH      _BIT( 3)
#define IO_BANK0_2_GPIO16_EDGE_LOW       _BIT( 2)
#define IO_BANK0_2_GPIO16_LEVEL_HIGH     _BIT( 1)
#define IO_BANK0_2_GPIO16_LEVEL_LOW      _BIT( 0)

#define IO_BANK0_3_GPIO29_EDGE_HIGH      _BIT(23)
#define IO_BANK0_3_GPIO29_EDGE_LOW       _BIT(22)
#define IO_BANK0_3_GPIO29_LEVEL_HIGH     _BIT(21)
#define IO_BANK0_3_GPIO29_LEVEL_LOW      _BIT(20)

#define IO_BANK0_3_GPIO28_EDGE_HIGH      _BIT(19)
#define IO_BANK0_3_GPIO28_EDGE_LOW       _BIT(18)
#define IO_BANK0_3_GPIO28_LEVEL_HIGH     _BIT(17)
#define IO_BANK0_3_GPIO28_LEVEL_LOW      _BIT(16)

#define IO_BANK0_3_GPIO27_EDGE_HIGH      _BIT(15)
#define IO_BANK0_3_GPIO27_EDGE_LOW       _BIT(14)
#define IO_BANK0_3_GPIO27_LEVEL_HIGH     _BIT(13)
#define IO_BANK0_3_GPIO27_LEVEL_LOW      _BIT(12)

#define IO_BANK0_3_GPIO26_EDGE_HIGH      _BIT(11)
#define IO_BANK0_3_GPIO26_EDGE_LOW       _BIT(10)
#define IO_BANK0_3_GPIO26_LEVEL_HIGH     _BIT( 9)
#define IO_BANK0_3_GPIO26_LEVEL_LOW      _BIT( 8)

#define IO_BANK0_3_GPIO25_EDGE_HIGH      _BIT( 7)
#define IO_BANK0_3_GPIO25_EDGE_LOW       _BIT( 6)
#define IO_BANK0_3_GPIO25_LEVEL_HIGH     _BIT( 5)
#define IO_BANK0_3_GPIO25_LEVEL_LOW      _BIT( 4)

#define IO_BANK0_3_GPIO24_EDGE_HIGH      _BIT( 3)
#define IO_BANK0_3_GPIO24_EDGE_LOW       _BIT( 2)
#define IO_BANK0_3_GPIO24_LEVEL_HIGH     _BIT( 1)
#define IO_BANK0_3_GPIO24_LEVEL_LOW      _BIT( 0)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_IO_BANK0_H_ */