#ifndef _REG_RTC_H_
#define _REG_RTC_H_

/*
 *  RP2040 RTC register definitions
 *  Martin Kopka 2026
 *
 *  The Real-time Clock (RTC) provides time in human-readable format and can be set to generate interrupts at specific times.
 *  It is clocked by clk_rtc (typically 46875 Hz derived from XOSC) and divides it down to a 1 second reference with CLKDIV_M1.
 *  • the date and time are loaded through SETUP_0 / SETUP_1 and CTRL_LOAD
 *  • the current time is read from RTC_0 and RTC_1 (read RTC_0 first, it latches RTC_1)
 *  • an interrupt can be raised on a match of any combination of the date/time fields (IRQ_SETUP_0 / IRQ_SETUP_1)
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t CLKDIV_M1;       // Divider minus 1 for the 1 second counter. Safe to change the value when RTC is not enabled.
    reg_t SETUP_0;         // RTC setup register 0 (date to be loaded)
    reg_t SETUP_1;         // RTC setup register 1 (time to be loaded)
    reg_t CTRL;            // RTC Control and status
    reg_t IRQ_SETUP_0;     // Interrupt setup register 0 (date match)
    reg_t IRQ_SETUP_1;     // Interrupt setup register 1 (time match)
    reg_t RTC_1;           // RTC register 1 (current date)
    reg_t RTC_0;           // RTC register 0 (current time). Read this before RTC_1!
    reg_t INTR;            // Raw Interrupts
    reg_t INTE;            // Interrupt Enable
    reg_t INTF;            // Interrupt Force
    reg_t INTS;            // Interrupt status after masking & forcing

} RTC_t;

#define RTC ((RTC_t*)RTC_Base)      // RTC register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from RTC_Base
#define RTC_CLKDIV_M1_Offset    0x00    // Divider minus 1 for the 1 second counter. Safe to change the value when RTC is not enabled.
#define RTC_SETUP_0_Offset      0x04    // RTC setup register 0 (date to be loaded)
#define RTC_SETUP_1_Offset      0x08    // RTC setup register 1 (time to be loaded)
#define RTC_CTRL_Offset         0x0c    // RTC Control and status
#define RTC_IRQ_SETUP_0_Offset  0x10    // Interrupt setup register 0 (date match)
#define RTC_IRQ_SETUP_1_Offset  0x14    // Interrupt setup register 1 (time match)
#define RTC_RTC_1_Offset        0x18    // RTC register 1 (current date)
#define RTC_RTC_0_Offset        0x1c    // RTC register 0 (current time). Read this before RTC_1!
#define RTC_INTR_Offset         0x20    // Raw Interrupts
#define RTC_INTE_Offset         0x24    // Interrupt Enable
#define RTC_INTF_Offset         0x28    // Interrupt Force
#define RTC_INTS_Offset         0x2c    // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(RTC_t, CLKDIV_M1)   == RTC_CLKDIV_M1_Offset,   "RTC_CLKDIV_M1_Offset");
_Static_assert(offsetof(RTC_t, SETUP_0)     == RTC_SETUP_0_Offset,     "RTC_SETUP_0_Offset");
_Static_assert(offsetof(RTC_t, SETUP_1)     == RTC_SETUP_1_Offset,     "RTC_SETUP_1_Offset");
_Static_assert(offsetof(RTC_t, CTRL)        == RTC_CTRL_Offset,        "RTC_CTRL_Offset");
_Static_assert(offsetof(RTC_t, IRQ_SETUP_0) == RTC_IRQ_SETUP_0_Offset, "RTC_IRQ_SETUP_0_Offset");
_Static_assert(offsetof(RTC_t, IRQ_SETUP_1) == RTC_IRQ_SETUP_1_Offset, "RTC_IRQ_SETUP_1_Offset");
_Static_assert(offsetof(RTC_t, RTC_1)       == RTC_RTC_1_Offset,       "RTC_RTC_1_Offset");
_Static_assert(offsetof(RTC_t, RTC_0)       == RTC_RTC_0_Offset,       "RTC_RTC_0_Offset");
_Static_assert(offsetof(RTC_t, INTR)        == RTC_INTR_Offset,        "RTC_INTR_Offset");
_Static_assert(offsetof(RTC_t, INTE)        == RTC_INTE_Offset,        "RTC_INTE_Offset");
_Static_assert(offsetof(RTC_t, INTF)        == RTC_INTF_Offset,        "RTC_INTF_Offset");
_Static_assert(offsetof(RTC_t, INTS)        == RTC_INTS_Offset,        "RTC_INTS_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// RTC: CLKDIV_M1 register
// Divider minus 1 for the 1 second counter. Safe to change the value when RTC is not enabled

#define RTC_CLKDIV_M1_VAL_Pos     0
#define RTC_CLKDIV_M1_VAL_Msk     0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: SETUP_0 register
// RTC setup register 0

// Year
#define RTC_SETUP_0_YEAR_Pos     12
#define RTC_SETUP_0_YEAR_Msk     0x00fff000

// Month (1..12)
#define RTC_SETUP_0_MONTH_Pos     8
#define RTC_SETUP_0_MONTH_Msk     0x00000f00

// Day of the month (1..31)
#define RTC_SETUP_0_DAY_Pos     0
#define RTC_SETUP_0_DAY_Msk     0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: SETUP_1 register
// RTC setup register 1

// Day of the week: 1-Monday...0-Sunday ISO 8601 mod 7
#define RTC_SETUP_1_DOTW_Pos     24
#define RTC_SETUP_1_DOTW_Msk     0x07000000

// Hours
#define RTC_SETUP_1_HOUR_Pos     16
#define RTC_SETUP_1_HOUR_Msk     0x001f0000

// Minutes
#define RTC_SETUP_1_MIN_Pos     8
#define RTC_SETUP_1_MIN_Msk     0x00003f00

// Seconds
#define RTC_SETUP_1_SEC_Pos     0
#define RTC_SETUP_1_SEC_Msk     0x0000003f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: CTRL register
// RTC Control and status

#define RTC_CTRL_FORCE_NOTLEAPYEAR    _BIT(8)    // If set, leapyear is forced off. Useful for years divisible by 100 but not by 400
#define RTC_CTRL_LOAD                 _BIT(4)    // Load RTC
#define RTC_CTRL_RTC_ACTIVE           _BIT(1)    // RTC enabled (running)
#define RTC_CTRL_RTC_ENABLE           _BIT(0)    // Enable RTC

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: IRQ_SETUP_0 register
// Interrupt setup register 0

#define RTC_IRQ_SETUP_0_MATCH_ACTIVE    _BIT(29)    // Match logic is active. Not described in the datasheet (technical assumption: follows MATCH_ENA once synchronised to clk_rtc)
#define RTC_IRQ_SETUP_0_MATCH_ENA       _BIT(28)    // Global match enable. Don't change any other value while this one is enabled
#define RTC_IRQ_SETUP_0_YEAR_ENA        _BIT(26)    // Enable year matching
#define RTC_IRQ_SETUP_0_MONTH_ENA       _BIT(25)    // Enable month matching
#define RTC_IRQ_SETUP_0_DAY_ENA         _BIT(24)    // Enable day matching

// Year
#define RTC_IRQ_SETUP_0_YEAR_Pos     12
#define RTC_IRQ_SETUP_0_YEAR_Msk     0x00fff000

// Month (1..12)
#define RTC_IRQ_SETUP_0_MONTH_Pos     8
#define RTC_IRQ_SETUP_0_MONTH_Msk     0x00000f00

// Day of the month (1..31)
#define RTC_IRQ_SETUP_0_DAY_Pos     0
#define RTC_IRQ_SETUP_0_DAY_Msk     0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: IRQ_SETUP_1 register
// Interrupt setup register 1

#define RTC_IRQ_SETUP_1_DOTW_ENA    _BIT(31)    // Enable day of the week matching
#define RTC_IRQ_SETUP_1_HOUR_ENA    _BIT(30)    // Enable hour matching
#define RTC_IRQ_SETUP_1_MIN_ENA     _BIT(29)    // Enable minute matching
#define RTC_IRQ_SETUP_1_SEC_ENA     _BIT(28)    // Enable second matching

// Day of the week
#define RTC_IRQ_SETUP_1_DOTW_Pos     24
#define RTC_IRQ_SETUP_1_DOTW_Msk     0x07000000

// Hours
#define RTC_IRQ_SETUP_1_HOUR_Pos     16
#define RTC_IRQ_SETUP_1_HOUR_Msk     0x001f0000

// Minutes
#define RTC_IRQ_SETUP_1_MIN_Pos     8
#define RTC_IRQ_SETUP_1_MIN_Msk     0x00003f00

// Seconds
#define RTC_IRQ_SETUP_1_SEC_Pos     0
#define RTC_IRQ_SETUP_1_SEC_Msk     0x0000003f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: RTC_1 register
// RTC register 1 (current date). Latched when RTC_0 is read

// Year
#define RTC_RTC_1_YEAR_Pos     12
#define RTC_RTC_1_YEAR_Msk     0x00fff000

// Month (1..12)
#define RTC_RTC_1_MONTH_Pos     8
#define RTC_RTC_1_MONTH_Msk     0x00000f00

// Day of the month (1..31)
#define RTC_RTC_1_DAY_Pos     0
#define RTC_RTC_1_DAY_Msk     0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: RTC_0 register
// RTC register 0 (current time). Read this before RTC_1!

// Day of the week
#define RTC_RTC_0_DOTW_Pos     24
#define RTC_RTC_0_DOTW_Msk     0x07000000

// Hours
#define RTC_RTC_0_HOUR_Pos     16
#define RTC_RTC_0_HOUR_Msk     0x001f0000

// Minutes
#define RTC_RTC_0_MIN_Pos     8
#define RTC_RTC_0_MIN_Msk     0x00003f00

// Seconds
#define RTC_RTC_0_SEC_Pos     0
#define RTC_RTC_0_SEC_Msk     0x0000003f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// RTC: INTR, INTE, INTF and INTS registers
#define RTC_INT_RTC         _BIT(0)     // RTC match interrupt

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_RTC_H_ */
