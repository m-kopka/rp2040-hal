#ifndef _GENERIC_DRIVERS_COMMON_H_
#define _GENERIC_DRIVERS_COMMON_H_

/*
 *  Generic driver common definitions
 *  Martin Kopka 2026
 *
 *  The generic drivers implement blocking transfers with timeouts on top of the LLs, with the same API on every supported chip.
 *  They wait through the timeout module (generic_drivers/timeout.h).
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "generic_drivers/timeout.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// generic driver status codes
typedef enum {

    HAL_STATUS_OK                   = 0,    // success
    HAL_STATUS_ERROR                = 1,    // unspecified hardware error
    HAL_STATUS_INVALID_ARGUMENT     = 2,    // invalid argument, nothing was done
    HAL_STATUS_TIMEOUT              = 3,    // the operation did not finish within the timeout
    HAL_STATUS_NACK_ADDRESS         = 4,    // I2C: no device acknowledged the address
    HAL_STATUS_NACK_DATA            = 5,    // I2C: the device did not acknowledge a data byte
    HAL_STATUS_ARBITRATION_LOST     = 6,    // I2C: another master took the bus
    HAL_STATUS_NO_RESOURCE          = 7     // no free resource (e.g. DMA channel), nothing was done

} hal_status_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define HAL_NO_GPIO     0xff    // GPIO argument value for an unused pin

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_COMMON_H_ */
