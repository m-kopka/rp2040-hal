#ifndef _REG_WATCHDOG_H_
#define _REG_WATCHDOG_H_

/*
 *  RP2040 Watchdog register definitions
 *  Martin Kopka 2022
 *
 *  The watchdog is a countdown timer that can restart parts of the chip if it reaches zero.
 *  This can be used to restart the processor if software gets stuck in an infinite loop.
 *  The programmer must periodically write a value to the watchdog to stop it from reaching zero.
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t CTRL;        // Watchdog control
    reg_t LOAD;        // Load the watchdog timer
    reg_t REASON;      // Logs the reason for the last reset
    reg_t SCRATCH[8];  // Scratch register. Information persists through soft reset of the chip
    reg_t TICK;        // Controls the tick generator

} WATCHDOG_t;

#define WATCHDOG ((WATCHDOG_t*)WATCHDOG_Base)       // WATCHDOG register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from WATCHDOG_Base, for assembly: ldr r0, =WATCHDOG_Base / ldr r1, [r0, #WATCHDOG_TICK_Offset]
#define WATCHDOG_CTRL_Offset        0x00                // Watchdog control
#define WATCHDOG_LOAD_Offset        0x04                // Load the watchdog timer
#define WATCHDOG_REASON_Offset      0x08                // Logs the reason for the last reset
#define WATCHDOG_SCRATCH_Offset(n)  (0x0c + 4 * (n))    // Scratch register n (0 - 7). Information persists through soft reset of the chip
#define WATCHDOG_TICK_Offset        0x2c                // Controls the tick generator

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the struct
#ifndef __ASSEMBLER__
_Static_assert(offsetof(WATCHDOG_t, CTRL)       == WATCHDOG_CTRL_Offset,       "WATCHDOG_CTRL_Offset");
_Static_assert(offsetof(WATCHDOG_t, LOAD)       == WATCHDOG_LOAD_Offset,       "WATCHDOG_LOAD_Offset");
_Static_assert(offsetof(WATCHDOG_t, REASON)     == WATCHDOG_REASON_Offset,     "WATCHDOG_REASON_Offset");
_Static_assert(offsetof(WATCHDOG_t, SCRATCH[0]) == WATCHDOG_SCRATCH_Offset(0), "WATCHDOG_SCRATCH_Offset");
_Static_assert(offsetof(WATCHDOG_t, SCRATCH[7]) == WATCHDOG_SCRATCH_Offset(7), "WATCHDOG_SCRATCH_Offset");
_Static_assert(offsetof(WATCHDOG_t, TICK)       == WATCHDOG_TICK_Offset,       "WATCHDOG_TICK_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// WATCHDOG: CTRL register
// Watchdog control
#define WATCHDOG_CTRL_TRIGGER       _BIT(31)    // Trigger a watchdog reset
#define WATCHDOG_CTRL_ENABLE        _BIT(30)    // When not enabled the watchdog timer is paused
#define WATCHDOG_CTRL_PAUSE_DBG1    _BIT(26)    // Pause the watchdog timer when processor 1 is in debug mode
#define WATCHDOG_CTRL_PAUSE_DBG0    _BIT(25)    // Pause the watchdog timer when processor 0 is in debug mode
#define WATCHDOG_CTRL_PAUSE_JTAG    _BIT(24)    // Pause the watchdog timer when JTAG is accessing the bus fabric

// Indicates the number of ticks / 2 (see errata RP2040-E1) before a watchdog reset will be triggered
#define WATCHDOG_CTRL_TIME_Pos      0
#define WATCHDOG_CTRL_TIME_Msk      0x00ffffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// WATCHDOG: LOAD register
// Load the watchdog timer. The maximum setting is 0xffffff which corresponds to 0xffffff / 2 ticks before triggering a watchdog reset (see errata RP2040-E1)
#define WATCHDOG_LOAD_Pos           0
#define WATCHDOG_LOAD_Msk           0x00ffffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// WATCHDOG: REASON register
// Logs the reason for the last reset. Both bits are zero for the case of a hardware reset
#define WATCHDOG_REASON_FORCE       _BIT(1)
#define WATCHDOG_REASON_TIMER       _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// WATCHDOG: TICK register
// Controls the tick generator

// Count down timer: the remaining number clk_tick cycles before the next tick is generated
#define WATCHDOG_TICK_COUNT_Pos     11
#define WATCHDOG_TICK_COUNT_Msk     0x000ff800

#define WATCHDOG_TICK_RUNNING       _BIT(10)        // Is the tick generator running?
#define WATCHDOG_TICK_ENABLE        _BIT( 9)        // start / stop tick generation

// Total number of clk_tick cycles before the next tick
#define WATCHDOG_TICK_CYCLES_Pos    0
#define WATCHDOG_TICK_CYCLES_Msk    0x000001ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_WATCHDOG_H_ */
