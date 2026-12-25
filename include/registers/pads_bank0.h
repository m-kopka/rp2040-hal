#ifndef _REG_PADS_BANK0_H_
#define _REG_PADS_BANK0_H_

/*
 *  RP2040 PADS_Bank0 register definitions
 *  Martin Kopka 2022
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#define IO_BANK0_GPIO_COUNT 30

#ifndef __ASSEMBLER__
typedef struct {

    reg_t VOLTAGE_SELECT;               // Voltage select. Per bank control
    reg_t GPIO[IO_BANK0_GPIO_COUNT];    // Pad control register
    reg_t SWCLK;                        // Pad control register (same bit definitions as GPIO)
    reg_t SWD;                          // Pad control register (same bit definitions as GPIO)

} PADS_BANK0_t;

#define PADS_BANK0 ((PADS_BANK0_t*)PADS_BANK0_Base)       // PADS_BANK0 register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from PADS_BANK0_Base
#define PADS_BANK0_VOLTAGE_SELECT_Offset  0x00                // Voltage select. Per bank control
#define PADS_BANK0_GPIO_Offset(n)         (0x04 + 4 * (n))    // Pad control register
#define PADS_BANK0_SWCLK_Offset           0x7c                // Pad control register (same bit definitions as GPIO)
#define PADS_BANK0_SWD_Offset             0x80                // Pad control register (same bit definitions as GPIO)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(PADS_BANK0_t, VOLTAGE_SELECT)                == PADS_BANK0_VOLTAGE_SELECT_Offset,                "PADS_BANK0_VOLTAGE_SELECT_Offset");
_Static_assert(offsetof(PADS_BANK0_t, GPIO[0])                       == PADS_BANK0_GPIO_Offset(0),                       "PADS_BANK0_GPIO_Offset");
_Static_assert(offsetof(PADS_BANK0_t, GPIO[IO_BANK0_GPIO_COUNT - 1]) == PADS_BANK0_GPIO_Offset(IO_BANK0_GPIO_COUNT - 1), "PADS_BANK0_GPIO_Offset");
_Static_assert(offsetof(PADS_BANK0_t, SWCLK)                         == PADS_BANK0_SWCLK_Offset,                         "PADS_BANK0_SWCLK_Offset");
_Static_assert(offsetof(PADS_BANK0_t, SWD)                           == PADS_BANK0_SWD_Offset,                           "PADS_BANK0_SWD_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// PADS_BANK0: VOLTAGE_SELECT register
// Voltage select. Per bank control
#define PADS_BANK0_VOLTAGE_SELECT_1V8   _BIT(0)     // 0 = 3v3 (DVDD >= 2V5), 1 = 1v8 (DVDD <= 1V8)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PADS_BANK0: GPIOx, SWCLK and SWD registers
// Pad control register
#define PADS_BANK0_GPIO_OD      _BIT(7)     // Output disable. Has priority over output enable from peripherals
#define PADS_BANK0_GPIO_IE      _BIT(6)     // Input enable

// Drive strength
#define PADS_BANK0_GPIO_DRIVE_Pos           4 
#define PADS_BANK0_GPIO_DRIVE_Msk           0x00000030
#define PADS_BANK0_GPIO_DRIVE_Val_2MA       (0x0 << PADS_BANK0_GPIO_DRIVE_Pos)
#define PADS_BANK0_GPIO_DRIVE_Val_4MA       (0x1 << PADS_BANK0_GPIO_DRIVE_Pos)
#define PADS_BANK0_GPIO_DRIVE_Val_8MA       (0x2 << PADS_BANK0_GPIO_DRIVE_Pos)
#define PADS_BANK0_GPIO_DRIVE_Val_12MA      (0x3 << PADS_BANK0_GPIO_DRIVE_Pos)

#define PADS_BANK0_GPIO_PUE         _BIT(3)     // Pull up enable
#define PADS_BANK0_GPIO_PDE         _BIT(2)     // Pull down enable
#define PADS_BANK0_GPIO_SCHMITT     _BIT(1)     // Enable schmitt trigger
#define PADS_BANK0_GPIO_SLEWFAST    _BIT(0)     // Slew rate control. 1 = Fast, 0 = Slow

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_PADS_BANK0_H_ */