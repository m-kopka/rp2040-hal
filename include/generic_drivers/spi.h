#ifndef _GENERIC_DRIVERS_SPI_H_
#define _GENERIC_DRIVERS_SPI_H_

/*
 *  SPI generic driver
 *  Martin Kopka 2026
 *
 *  Blocking 8-bit SPI master transfers with timeouts and a GPIO chip select, waits through timebase_yield() (see generic_drivers/timebase.h).
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/common.h"
#include "ll/spi.h"
#include "ll/gpio.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the SPI peripheral as an 8-bit Motorola format master and configures its GPIOs (SPI function); pass HAL_NO_GPIO for an unused pin
// the hardware chip select is not used, select the device with spi_cs_init(), spi_select() and spi_deselect()
// returns HAL_STATUS_INVALID_ARGUMENT if the baud rate cannot be generated
hal_status_t spi_init(SPI_t *spi, uint32_t baudrate_hz, spi_mode_t mode, uint8_t sck_gpio, uint8_t mosi_gpio, uint8_t miso_gpio);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits and receives length bytes; tx_data = NULL transmits 0xff, rx_data = NULL discards the received bytes
// returns HAL_STATUS_TIMEOUT if the transfer did not finish within timeout_ms
hal_status_t spi_transfer(SPI_t *spi, const uint8_t *tx_data, uint8_t *rx_data, uint32_t length, uint32_t timeout_ms);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits length bytes, the received bytes are discarded
static inline hal_status_t spi_write(SPI_t *spi, const uint8_t *data, uint32_t length, uint32_t timeout_ms) {

    return (spi_transfer(spi, data, NULL, length, timeout_ms));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// receives length bytes, transmits 0xff
static inline hal_status_t spi_read(SPI_t *spi, uint8_t *data, uint32_t length, uint32_t timeout_ms) {

    return (spi_transfer(spi, NULL, data, length, timeout_ms));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// configures a GPIO as an inactive (high) chip select output
static inline void spi_cs_init(uint8_t cs_gpio) {

    gpio_write(cs_gpio, HIGH);
    gpio_set_dir(cs_gpio, GPIO_DIR_OUTPUT);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// selects the device (chip select low)
static inline void spi_select(uint8_t cs_gpio) {gpio_write(cs_gpio, LOW);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// deselects the device (chip select high); the transfer functions return after the last frame, no waiting is needed
static inline void spi_deselect(uint8_t cs_gpio) {gpio_write(cs_gpio, HIGH);}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_SPI_H_ */
