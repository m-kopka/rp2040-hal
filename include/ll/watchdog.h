#ifndef _LL_WATCHDOG_H_
#define _LL_WATCHDOG_H_

/*
 *  RP2040 Watchdog LL driver
 *  Martin Kopka 2022
 *
 *  The watchdog also generates the 1 us tick for the timer (see ll/timer.h).
 *  The watchdog counter is paused while a processor is in debug mode or JTAG accesses the bus.
 *  Scratch registers 4 - 7 are used by the bootrom (watchdog boot) and are not accessible through this driver.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/clocks.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// reason of the last reset
typedef enum {

    WATCHDOG_RESET_REASON_NONE      = 0,                        // the last reset was not caused by the watchdog (power-on, brown-out, RUN pin)
    WATCHDOG_RESET_REASON_TIMEOUT   = WATCHDOG_REASON_TIMER,    // the watchdog timed out
    WATCHDOG_RESET_REASON_FORCED    = WATCHDOG_REASON_FORCE     // the reset was forced by watchdog_reboot()

} watchdog_reset_reason_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define WATCHDOG_MAX_TIMEOUT_MS     8388    // maximum timeout, 24-bit counter decremented twice per tick (RP2040-E1) [ms]
#define WATCHDOG_SCRATCH_COUNT      4       // number of scratch registers available to the application

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the 1 us tick of the watchdog and the timer from clk_ref; clk_ref must be configured first and be a whole number of MHz (1 - 511 MHz)
// returns false and leaves the tick unchanged if clk_ref does not give an exact 1 us tick
// CAUTION: restart the tick after clk_ref changes
static inline bool watchdog_start_tick(void) {

    uint32_t cycles = CLK_REF_frequency_hz / 1000000;
    if ((cycles == 0) || (cycles > 511) || ((cycles * 1000000) != CLK_REF_frequency_hz)) return (false);

    WATCHDOG->TICK = field_value(cycles, WATCHDOG_TICK_CYCLES) | WATCHDOG_TICK_ENABLE;
    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the Watchdog timer; the chip will reboot if the WDT is not updated within the timeout (1 - WATCHDOG_MAX_TIMEOUT_MS) [ms]
// returns false if the timeout is out of range (the watchdog is not touched)
// CAUTION: the watchdog tick must be running (watchdog_start_tick())
bool watchdog_enable(uint32_t timeout_ms);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the Watchdog timer
static inline void watchdog_disable(void) {

    clear_bits_atomic(WATCHDOG->CTRL, WATCHDOG_CTRL_ENABLE);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// updates the Watchdog timer (reloads the timeout)
void watchdog_update(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets the chip immediately; the bootrom then boots normally from flash
void __attribute__((noreturn)) watchdog_reboot(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the reason of the last reset
static inline watchdog_reset_reason_t watchdog_get_reset_reason(void) {

    return ((watchdog_reset_reason_t)(WATCHDOG->REASON & (WATCHDOG_REASON_TIMER | WATCHDOG_REASON_FORCE)));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes a value to the Watchdog scratch register; index 0 - 3; the value persists through soft reset of the chip
static inline void watchdog_write_scratch(uint8_t index, uint32_t value) {

    if (index < WATCHDOG_SCRATCH_COUNT) WATCHDOG->SCRATCH[index] = value;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a value from the Watchdog scratch register; index 0 - 3; returns 0 for an invalid index
static inline uint32_t watchdog_read_scratch(uint8_t index) {

    if (index < WATCHDOG_SCRATCH_COUNT) return (WATCHDOG->SCRATCH[index]);
    else return (0);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_WATCHDOG_H_ */
