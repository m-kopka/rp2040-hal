#ifndef _GENERIC_DRIVERS_COMMON_H_
#define _GENERIC_DRIVERS_COMMON_H_

/*
 *  Generic driver common definitions and default hooks
 *  Martin Kopka 2026
 *
 *  The generic drivers implement blocking transfers with timeouts on top of the LLs, with the same API on every supported chip.
 *  They wait through two hooks with weak default implementations that the application can override:
 *
 *  hal_get_time_us(): free-running microsecond time for the timeouts; the default reads the RP2040 timer (watchdog_start_tick() required)
 *  hal_wait():        called in every polling loop that made no progress; the default returns immediately (busy-wait)
 *                     in kernel applications map it to the kernel: void hal_wait(void) {if (kernel_in_task()) kernel_yield();}
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// generic driver status codes
typedef enum {

    HAL_STATUS_OK                   = 0,    // success
    HAL_STATUS_ERROR                = 1,    // unspecified hardware error
    HAL_STATUS_INVALID_ARGUMENT     = 2,    // invalid argument, nothing was done
    HAL_STATUS_TIMEOUT              = 3,    // the operation did not finish within the timeout
    HAL_STATUS_NACK_ADDRESS         = 4,    // I2C: no device acknowledged the address
    HAL_STATUS_NACK_DATA            = 5,    // I2C: the device did not acknowledge a data byte
    HAL_STATUS_ARBITRATION_LOST     = 6     // I2C: another master took the bus

} hal_status_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define HAL_NO_GPIO     0xff    // GPIO argument value for an unused pin

//---- HOOKS -----------------------------------------------------------------------------------------------------------------------------------------------------

// returns a free-running time for the driver timeouts, wraps every ~71 minutes [us]
// the default implementation reads the RP2040 timer, which counts only after watchdog_start_tick()
uint32_t hal_get_time_us(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// called by the drivers in polling loops that made no progress; the default implementation returns immediately
// CAUTION: the drivers may also be called from interrupts, an implementation that yields must check the context first
void hal_wait(void);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_COMMON_H_ */
