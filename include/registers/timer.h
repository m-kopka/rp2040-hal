#ifndef _REG_TIMER_H_
#define _REG_TIMER_H_

/*
 *  RP2040 Timer register definitions
 *  Martin Kopka 2022
 *
 *  The system timer peripheral on RP2040 provides a global microsecond timebase for the system, and generates interrupts based on this timebase.
 *  It supports the following features:
 *  • A single 64-bit counter, incrementing once per microsecond
 *  • This counter can be read from a pair of latching registers, for race-free reads over a 32-bit bus.
 *  • Four alarms: match on the lower 32 bits of counter, IRQ on match.
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t TIMEHW;      // Write to bits 63:32 of time. always write TIMELW before TIMEHW
    reg_t TIMELW;      // Write to bits 31:0 of time. writes do not get copied to time until timehw is written
    reg_t TIMEHR;      // Read from bits 63:32 of time always read TIMELR before TIMEHR
    reg_t TIMELR;      // Read from bits 31:0 of time
    reg_t ALARM[4];    // Arm alarm 0, and configure the time it will fire. Once armed, the alarm fires when TIMER_ALARM0 == TIMELR
    reg_t ARMED;       // Indicates the armed/disarmed status of each alarm
    reg_t TIMERAWH;    // Raw read from bits 63:32 of time (no side effects)
    reg_t TIMERAWL;    // Raw read from bits 31:0 of time (no side effects)
    reg_t DBGPAUSE;    // Set bits high to enable pause when the corresponding debug ports are active
    reg_t PAUSE;       // Set high to pause the timer
    reg_t INTR;        // Raw Interrupts
    reg_t INTE;        // Interrupt Enable
    reg_t INTF;        // Interrupt Force
    reg_t INTS;        // Interrupt status after masking & forcing

} TIMER_t;

#define TIMER ((TIMER_t*)TIMER_Base)        // TIMER register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from TIMER_Base
#define TIMER_TIMEHW_Offset    0x00                // Write to bits 63:32 of time. always write TIMELW before TIMEHW
#define TIMER_TIMELW_Offset    0x04                // Write to bits 31:0 of time. writes do not get copied to time until timehw is written
#define TIMER_TIMEHR_Offset    0x08                // Read from bits 63:32 of time always read TIMELR before TIMEHR
#define TIMER_TIMELR_Offset    0x0c                // Read from bits 31:0 of time
#define TIMER_ALARM_Offset(n)  (0x10 + 4 * (n))    // Arm alarm 0, and configure the time it will fire. Once armed, the alarm fires when TIMER_ALARM0 == TIMELR
#define TIMER_ARMED_Offset     0x20                // Indicates the armed/disarmed status of each alarm
#define TIMER_TIMERAWH_Offset  0x24                // Raw read from bits 63:32 of time (no side effects)
#define TIMER_TIMERAWL_Offset  0x28                // Raw read from bits 31:0 of time (no side effects)
#define TIMER_DBGPAUSE_Offset  0x2c                // Set bits high to enable pause when the corresponding debug ports are active
#define TIMER_PAUSE_Offset     0x30                // Set high to pause the timer
#define TIMER_INTR_Offset      0x34                // Raw Interrupts
#define TIMER_INTE_Offset      0x38                // Interrupt Enable
#define TIMER_INTF_Offset      0x3c                // Interrupt Force
#define TIMER_INTS_Offset      0x40                // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(TIMER_t, TIMEHW)   == TIMER_TIMEHW_Offset,   "TIMER_TIMEHW_Offset");
_Static_assert(offsetof(TIMER_t, TIMELW)   == TIMER_TIMELW_Offset,   "TIMER_TIMELW_Offset");
_Static_assert(offsetof(TIMER_t, TIMEHR)   == TIMER_TIMEHR_Offset,   "TIMER_TIMEHR_Offset");
_Static_assert(offsetof(TIMER_t, TIMELR)   == TIMER_TIMELR_Offset,   "TIMER_TIMELR_Offset");
_Static_assert(offsetof(TIMER_t, ALARM[0]) == TIMER_ALARM_Offset(0), "TIMER_ALARM_Offset");
_Static_assert(offsetof(TIMER_t, ALARM[3]) == TIMER_ALARM_Offset(3), "TIMER_ALARM_Offset");
_Static_assert(offsetof(TIMER_t, ARMED)    == TIMER_ARMED_Offset,    "TIMER_ARMED_Offset");
_Static_assert(offsetof(TIMER_t, TIMERAWH) == TIMER_TIMERAWH_Offset, "TIMER_TIMERAWH_Offset");
_Static_assert(offsetof(TIMER_t, TIMERAWL) == TIMER_TIMERAWL_Offset, "TIMER_TIMERAWL_Offset");
_Static_assert(offsetof(TIMER_t, DBGPAUSE) == TIMER_DBGPAUSE_Offset, "TIMER_DBGPAUSE_Offset");
_Static_assert(offsetof(TIMER_t, PAUSE)    == TIMER_PAUSE_Offset,    "TIMER_PAUSE_Offset");
_Static_assert(offsetof(TIMER_t, INTR)     == TIMER_INTR_Offset,     "TIMER_INTR_Offset");
_Static_assert(offsetof(TIMER_t, INTE)     == TIMER_INTE_Offset,     "TIMER_INTE_Offset");
_Static_assert(offsetof(TIMER_t, INTF)     == TIMER_INTF_Offset,     "TIMER_INTF_Offset");
_Static_assert(offsetof(TIMER_t, INTS)     == TIMER_INTS_Offset,     "TIMER_INTS_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// TIMER: ARMED register
// Indicates the armed/disarmed status of each alarm. A write to the corresponding ALARMx register arms the alarm. Alarms automatically disarm upon firing, but writing ones here will disarm immediately without waiting to fire.
#define TIMER_ARMED_ALARM3      _BIT(3)
#define TIMER_ARMED_ALARM2      _BIT(2)
#define TIMER_ARMED_ALARM1      _BIT(1)
#define TIMER_ARMED_ALARM0      _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// TIMER: DBGPAUSE register
// Set bits high to enable pause when the corresponding debug ports are active
#define TIMER_DBGPAUSE_DBG1     _BIT(2)     // Pause when processor 1 is in debug mode
#define TIMER_DBGPAUSE_DBG0     _BIT(1)     // Pause when processor 0 is in debug mode

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// TIMER: PAUSE register
#define TIMER_PAUSE_PAUSE       _BIT(0)     // Set high to pause the timer

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// TIMER: INTR, INTE, INTF and INTS registers
#define TIMER_INT_ALARM3        _BIT(3)
#define TIMER_INT_ALARM2        _BIT(2)
#define TIMER_INT_ALARM1        _BIT(1)
#define TIMER_INT_ALARM0        _BIT(0)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_TIMER_H_ */