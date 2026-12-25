#ifndef _REG_ROSC_H_
#define _REG_ROSC_H_

/*
 *  RP2040 ROSC register definitions
 *  Martin Kopka 2024
 *
 *  The Ring Oscillator (ROSC) is an on-chip oscillator built from a ring of inverters.
 *  It requires no external components and is started automatically during RP2040 power up.
 *  It provides the clock to the cores during boot.
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t CTRL;                 // Ring Oscillator control
    reg_t FREQA;                // Ring Oscillator frequency control A
    reg_t FREQB;                // Ring Oscillator frequency control B
    reg_t DORMANT;              // Ring Oscillator pause control
    reg_t DIV;                  // Controls the output divider
    reg_t PHASE;                // Controls the phase shifted output
    reg_t STATUS;               // Ring Oscillator Status
    reg_t RANDOMBIT;            // Returns a 1 bit random value
    reg_t COUNT;                // A down counter running at the ROSC frequency which counts to zero and stops.

} ROSC_t;

#define ROSC ((ROSC_t*)ROSC_Base)       // ROSC register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from ROSC_Base
#define ROSC_CTRL_Offset       0x00    // Ring Oscillator control
#define ROSC_FREQA_Offset      0x04    // Ring Oscillator frequency control A
#define ROSC_FREQB_Offset      0x08    // Ring Oscillator frequency control B
#define ROSC_DORMANT_Offset    0x0c    // Ring Oscillator pause control
#define ROSC_DIV_Offset        0x10    // Controls the output divider
#define ROSC_PHASE_Offset      0x14    // Controls the phase shifted output
#define ROSC_STATUS_Offset     0x18    // Ring Oscillator Status
#define ROSC_RANDOMBIT_Offset  0x1c    // Returns a 1 bit random value
#define ROSC_COUNT_Offset      0x20    // A down counter running at the ROSC frequency which counts to zero and stops.

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(ROSC_t, CTRL)      == ROSC_CTRL_Offset,      "ROSC_CTRL_Offset");
_Static_assert(offsetof(ROSC_t, FREQA)     == ROSC_FREQA_Offset,     "ROSC_FREQA_Offset");
_Static_assert(offsetof(ROSC_t, FREQB)     == ROSC_FREQB_Offset,     "ROSC_FREQB_Offset");
_Static_assert(offsetof(ROSC_t, DORMANT)   == ROSC_DORMANT_Offset,   "ROSC_DORMANT_Offset");
_Static_assert(offsetof(ROSC_t, DIV)       == ROSC_DIV_Offset,       "ROSC_DIV_Offset");
_Static_assert(offsetof(ROSC_t, PHASE)     == ROSC_PHASE_Offset,     "ROSC_PHASE_Offset");
_Static_assert(offsetof(ROSC_t, STATUS)    == ROSC_STATUS_Offset,    "ROSC_STATUS_Offset");
_Static_assert(offsetof(ROSC_t, RANDOMBIT) == ROSC_RANDOMBIT_Offset, "ROSC_RANDOMBIT_Offset");
_Static_assert(offsetof(ROSC_t, COUNT)     == ROSC_COUNT_Offset,     "ROSC_COUNT_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// ROSC: CTRL register
// Ring Oscillator Control

/* On power-up this field is initialised to ENABLE
 * The system clock must be switched to another source before setting this field to DISABLE otherwise the chip will lock up
 * The 12-bit code is intended to give some protection against accidental writes. An invalid setting will enable the oscillator.*/
#define ROSC_CTRL_ENABLE_Pos                12
#define ROSC_CTRL_ENABLE_Msk                0x00fff000
#define ROSC_CTRL_ENABLE_Val_DISABLE        (0xd1e << ROSC_CTRL_ENABLE_Pos)
#define ROSC_CTRL_ENABLE_Val_ENABLE         (0xfab << ROSC_CTRL_ENABLE_Pos)

/* Controls the number of delay stages in the ROSC ring
 * LOW uses stages 0 to 7, MEDIUM uses stages 2 to 7, HIGH uses stages 4 to 7
 * TOOHIGH uses stages 6 to 7 and should not be used because its frequency exceeds design specifications
 * The clock output will not glitch when changing the range up one step at a time. The clock output will glitch when changing the range down.
 * Note: the values here are gray coded which is why HIGH comes before TOOHIGH */
#define ROSC_CTRL_FREQ_RANGE_Pos            0
#define ROSC_CTRL_FREQ_RANGE_Msk            0x00000fff
#define ROSC_CTRL_FREQ_RANGE_Val_LOW        (0xfa4 << ROSC_CTRL_FREQ_RANGE_Pos)
#define ROSC_CTRL_FREQ_RANGE_Val_MEDIUM     (0xfa5 << ROSC_CTRL_FREQ_RANGE_Pos)
#define ROSC_CTRL_FREQ_RANGE_Val_HIGH       (0xfa7 << ROSC_CTRL_FREQ_RANGE_Pos)
#define ROSC_CTRL_FREQ_RANGE_Val_TOOHIGH    (0xfa6 << ROSC_CTRL_FREQ_RANGE_Pos)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: FREQA and FREQB registers
/* The FREQA & FREQB registers control the frequency by controlling the drive strength of each stage
 * The drive strength has 4 levels determined by the number of bits set. Increasing the number of bits set increases the drive strength and increases the oscillation frequency
 * 0 bits set is the default drive strength, 1 bit set doubles the drive strength, 2 bits set triples drive strength, 3 bits set quadruples drive strength
 * FREQA: DS0 - DS3, FREQB: DS4 - DS7 */

// Set to 0x9696 to apply the settings. Any other value in this field will set all drive strengths to 0
#define ROSC_FREQ_PASSWD_Pos                16
#define ROSC_FREQ_PASSWD_Msk                0xffff0000
#define ROSC_FREQ_PASSWD_Val_PASS           (0x9696 << ROSC_FREQ_PASSWD_Pos)

// Stage 3 (FREQA) or stage 7 (FREQB) drive strength
#define ROSC_FREQ_DS3_DS7_Pos               12
#define ROSC_FREQ_DS3_DS7_Msk               0x00007000

// Stage 2 (FREQA) or stage 6 (FREQB) drive strength
#define ROSC_FREQ_DS2_DS6_Pos               8
#define ROSC_FREQ_DS2_DS6_Msk               0x00000700

// Stage 1 (FREQA) or stage 5 (FREQB) drive strength
#define ROSC_FREQ_DS1_DS5_Pos               4
#define ROSC_FREQ_DS1_DS5_Msk               0x00000070

// Stage 0 (FREQA) or stage 4 (FREQB) drive strength
#define ROSC_FREQ_DS0_DS4_Pos               0
#define ROSC_FREQ_DS0_DS4_Msk               0x00000007

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: DORMANT register
// Ring Oscillator pause control. On power-up this field is initialised to WAKE, an invalid write will also select WAKE
// CAUTION: setup the irq before selecting dormant mode
#define ROSC_DORMANT_Val_DORMANT            0x636f6d61
#define ROSC_DORMANT_Val_WAKE               0x77616b65

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: DIV register
// Controls the output divider. Set to 0xaa0 + div where div = 0 divides by 32, div = 1-31 divides by div, any other value sets div=31. This register resets to div=16.
#define ROSC_DIV_Pos                        0
#define ROSC_DIV_Msk                        0x00000fff
#define ROSC_DIV_Val_PASS                   (0xaa0 << ROSC_DIV_Pos)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: PHASE register
// Controls the phase shifted output

// set to 0xaa, any other value enables the output with shift=0
#define ROSC_PHASE_PASSWD_Pos               4
#define ROSC_PHASE_PASSWD_Msk               0x00000ff0
#define ROSC_PHASE_PASSWD_Val_PASS          (0xaa << ROSC_PHASE_PASSWD_Pos)

#define ROSC_PHASE_ENABLE       _BIT(3)     // enable the phase-shifted output, this can be changed on-the-fly
#define ROSC_PHASE_FLIP         _BIT(2)     // invert the phase-shifted output, this is ignored when div=1

// phase shift the phase-shifted output by SHIFT input clocks, this can be changed on-the-fly, must be set to 0 before setting div=1
#define ROSC_PHASE_SHIFT_Pos                0
#define ROSC_PHASE_SHIFT_Msk                0x00000003

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: STATUS register
// Ring Oscillator Status
#define ROSC_STATUS_STABLE          _BIT(31)    // Oscillator is running and stable
#define ROSC_STATUS_BADWRITE        _BIT(24)    // An invalid value has been written to CTRL_ENABLE or CTRL_FREQ_RANGE or FREQA or FREQB or DIV or PHASE or DORMANT. Write 1 to clear.
#define ROSC_STATUS_DIV_RUNNING     _BIT(16)    // post-divider is running, this resets to 0 but transitions to 1 during chip startup
#define ROSC_STATUS_ENABLED         _BIT(12)    // Oscillator is enabled but not necessarily running and stable, this resets to 0 but transitions to 1 during chip startup

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: RANDOMBIT register
// This just reads the state of the oscillator output so randomness is compromised if the ring oscillator is stopped or run at a harmonic of the bus frequency
#define ROSC_RANDOMBIT              _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ROSC: COUNT register
// A down counter running at the ROSC frequency which counts to zero and stops. To start the counter write a non-zero value. Can be used for short software pauses when setting up time sensitive hardware.
#define ROSC_COUNT_Pos                      0
#define ROSC_COUNT_Msk                      0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_ROSC_H_ */