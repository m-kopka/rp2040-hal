#ifndef _GENERIC_DRIVERS_I2C_H_
#define _GENERIC_DRIVERS_I2C_H_

/*
 *  I2C generic driver
 *  Martin Kopka 2026
 *
 *  Blocking I2C master transfers with 7-bit addresses and timeouts, waits through timebase_yield() (see generic_drivers/timebase.h).
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/common.h"
#include "ll/i2c.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the I2C peripheral as a master and configures its GPIOs (I2C function, internal pull-ups as a backup to the external ones)
// returns HAL_STATUS_INVALID_ARGUMENT if the baud rate cannot be generated
hal_status_t i2c_init(I2C_t *i2c, uint32_t baudrate_hz, uint8_t sda_gpio, uint8_t scl_gpio);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes data to the device; stop = false keeps the bus for a repeated START (e.g. a register address followed by i2c_read())
// returns HAL_STATUS_NACK_ADDRESS, HAL_STATUS_NACK_DATA or HAL_STATUS_ARBITRATION_LOST on a bus error, HAL_STATUS_TIMEOUT if the transfer
// did not finish within timeout_ms (the transfer is aborted)
hal_status_t i2c_write(I2C_t *i2c, uint8_t address, const uint8_t *data, uint32_t length, bool stop, uint32_t timeout_ms);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads data from the device; stop = false keeps the bus for a repeated START
// returns HAL_STATUS_NACK_ADDRESS or HAL_STATUS_ARBITRATION_LOST on a bus error, HAL_STATUS_TIMEOUT if the transfer did not finish within
// timeout_ms (the transfer is aborted)
hal_status_t i2c_read(I2C_t *i2c, uint8_t address, uint8_t *data, uint32_t length, bool stop, uint32_t timeout_ms);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes tx_length bytes, then reads rx_length bytes after a repeated START (typical register read); timeout_ms applies to each part
hal_status_t i2c_write_read(I2C_t *i2c, uint8_t address, const uint8_t *tx_data, uint32_t tx_length, uint8_t *rx_data, uint32_t rx_length, uint32_t timeout_ms);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_I2C_H_ */
