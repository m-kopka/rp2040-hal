#ifndef _REG_XOSC_H_
#define _REG_XOSC_H_

/*
 *  RP2040 XOSC register definitions
 *  Martin Kopka 2022
 *
 *  The Crystal Oscillator (XOSC) uses an external crystal to produce an accurate reference clock.
 *  The RP2040 supports 1MHz to 15MHz crystals.
 *  The reference clock is distributed to the PLLs, which can be used to multiply the XOSC frequency to provide accurate high speed clocks.
 *  For example, they can generate a 48MHz clock which meets the frequency accuracy requirement of the USB interface and a 133MHz maximum speed system clock.
 *  The XOSC clock is also a clock source for the clock generators, so can be used directly if required.
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t CTRL;                // Crystal Oscillator Control
    reg_t STATUS;              // Crystal Oscillator Status
    reg_t DORMANT;             // Crystal Oscillator pause control
    reg_t STARTUP;             // Controls the startup delay
    uint32_t _reserved_0[3];
    reg_t COUNT;               // A down counter running at the XOSC frequency which counts to zero and stops.

} XOSC_t;

#define XOSC ((XOSC_t*)XOSC_Base)       // XOSC register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from XOSC_Base
#define XOSC_CTRL_Offset     0x00    // Crystal Oscillator Control
#define XOSC_STATUS_Offset   0x04    // Crystal Oscillator Status
#define XOSC_DORMANT_Offset  0x08    // Crystal Oscillator pause control
#define XOSC_STARTUP_Offset  0x0c    // Controls the startup delay
#define XOSC_COUNT_Offset    0x1c    // A down counter running at the XOSC frequency which counts to zero and stops.

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(XOSC_t, CTRL)    == XOSC_CTRL_Offset,    "XOSC_CTRL_Offset");
_Static_assert(offsetof(XOSC_t, STATUS)  == XOSC_STATUS_Offset,  "XOSC_STATUS_Offset");
_Static_assert(offsetof(XOSC_t, DORMANT) == XOSC_DORMANT_Offset, "XOSC_DORMANT_Offset");
_Static_assert(offsetof(XOSC_t, STARTUP) == XOSC_STARTUP_Offset, "XOSC_STARTUP_Offset");
_Static_assert(offsetof(XOSC_t, COUNT)   == XOSC_COUNT_Offset,   "XOSC_COUNT_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// XOSC: CTRL register
// Crystal Oscillator Control

/* On power-up this field is initialised to DISABLE and the chip runs from the ROSC.
 * If the chip has subsequently been programmed to run from the XOSC then setting this field to DISABLE may lock-up the chip. If this is a concern then run the clk_ref from the ROSC and enable the clk_sys RESUS feature.
 * The 12-bit code is intended to give some protection against accidental writes. An invalid setting will enable the oscillator.
 * 0xd1e → DISABLE 0xfab → ENABLE
*/ 
#define XOSC_CTRL_ENABLE_Pos                12
#define XOSC_CTRL_ENABLE_Msk                0x00fff000
#define XOSC_CTRL_ENABLE_Val_DISABLE        (0xd1e << XOSC_CTRL_ENABLE_Pos)
#define XOSC_CTRL_ENABLE_Val_ENABLE         (0xfab << XOSC_CTRL_ENABLE_Pos)

// Frequency range. This resets to 0xAA0 and cannot be changed.
#define XOSC_CTRL_FREQ_RANGE_Pos                0
#define XOSC_CTRL_FREQ_RANGE_Msk                0x00000fff
#define XOSC_CTRL_FREQ_RANGE_Val_1_15_MHZ       (0xaa0 << XOSC_CTRL_FREQ_RANGE_Pos)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// XOSC: STATUS register
// Crystal Oscillator Status
#define XOSC_STATUS_STABLE      _BIT(31)    // Oscillator is running and stable
#define XOSC_STATUS_BADWRITE    _BIT(24)    // An invalid value has been written to CTRL_ENABLE or CTRL_FREQ_RANGE or DORMANT
#define XOSC_STATUS_ENABLED     _BIT(12)    // Oscillator is enabled but not necessarily running and stable, resets to 0

// The current frequency range setting, always reads 0 0x0 → 1_15MHZ
#define XOSC_STATUS_FREQ_RANGE_Pos      0
#define XOSC_STATUS_FREQ_RANGE_Msk      0x00000003

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// XOSC: DORMANT register
// Crystal Oscillator pause control
#define XOSC_DORMANT_Val_DORMANT        0x636f6d61
#define XOSC_DORMANT_Val_WAKE           0x77616b65

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// XOSC: STARTUP register
// Controls the startup delay
#define XOSC_STARTUP_X4        _BIT(20)     // Multiplies the startup_delay by 4. This is of little value to the user given that the delay can be programmed directly

// in multiples of 256*xtal_period. The reset value of 0xc4 corresponds to approx 50 000 cycles.
#define XOSC_STARTUP_DELAY_Pos      0
#define XOSC_STARTUP_DELAY_Msk      0x00003fff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// XOSC: COUNT register
// A down counter running at the XOSC frequency which counts to zero and stops. To start the counter write a non-zero value. Can be used for short software pauses when setting up time sensitive hardware.
#define XOSC_COUNT_Pos      0
#define XOSC_COUNT_Msk      0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_XOSC_H_ */