/*
 *  Generic driver common definitions and default hooks
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/common.h"
#include "ll/timer.h"

//---- HOOKS -----------------------------------------------------------------------------------------------------------------------------------------------------

// returns a free-running time for the driver timeouts, wraps every ~71 minutes [us]
// the default implementation reads the RP2040 timer, which counts only after watchdog_start_tick()
__attribute__((weak)) uint32_t hal_get_time_us(void) {

    return (timer_get_us_32());
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// called by the drivers in polling loops that made no progress; the default implementation returns immediately
// CAUTION: the drivers may also be called from interrupts, an implementation that yields must check the context first
__attribute__((weak)) void hal_wait(void) {

}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
