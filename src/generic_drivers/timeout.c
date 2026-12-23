
/*
 *  Generic driver timeouts
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/timeout.h"
#include "ll/watchdog.h"
#include "ll/timer.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the time base of the timeouts (RP2040: the watchdog tick from clk_ref); returns false if it cannot be started
bool timeout_start_tick(void) {

    return (watchdog_start_tick());
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// stops the time base of the timeouts when the application overrides timeout_get_ms() (RP2040: does nothing, the watchdog needs its tick)
void timeout_stop_tick(void) {

}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns a free-running time that wraps at 2^32 [ms]; weak, can be overridden by the application
// the default implementations count in 1.024 ms units (RP2040: microseconds / 1024, STM32: LSI / 32), timeouts last up to 2.4 % longer
// the 64-bit timer is shifted so the result wraps at 2^32 (the low 32 bits of the microseconds / 1000 would wrap at 4294967 and break the
// elapsed time computation across the wrap); a shift instead of a division by 1000 avoids the slow 64-bit division
__attribute__((weak)) uint32_t timeout_get_ms(void) {

    return ((uint32_t)(timer_get_us() >> 10));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// called in polling loops that made no progress; weak, the default implementation returns immediately (busy-wait)
// CAUTION: the drivers may also be called from interrupts, an implementation that yields must check the context first
__attribute__((weak)) void timeout_yield(void) {

}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
