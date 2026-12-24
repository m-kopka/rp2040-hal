
/*
 *  SPI generic driver
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/spi.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the SPI peripheral as an 8-bit Motorola format master and configures its GPIOs (SPI function); pass HAL_NO_GPIO for an unused pin
// the hardware chip select is not used, select the device with spi_cs_init(), spi_select() and spi_deselect()
// returns HAL_STATUS_INVALID_ARGUMENT if the baud rate cannot be generated
hal_status_t spi_init(SPI_t *spi, uint32_t baudrate_hz, spi_mode_t mode, uint8_t sck_gpio, uint8_t mosi_gpio, uint8_t miso_gpio) {

    spi_config_t config;
    config.instance = spi;
    config.role = SPI_ROLE_MASTER;
    config.baudrate_hz = baudrate_hz;
    config.data_bits = 8;
    config.mode = mode;
    config.frame_format = SPI_FRAME_FORMAT_MOTOROLA;
    config.dma_tx_enable = false;
    config.dma_rx_enable = false;

    if (!spi_init_peripheral(&config)) return (HAL_STATUS_INVALID_ARGUMENT);

    if (sck_gpio  != HAL_NO_GPIO) gpio_set_function(sck_gpio, GPIO_FUNC_SPI);
    if (mosi_gpio != HAL_NO_GPIO) gpio_set_function(mosi_gpio, GPIO_FUNC_SPI);
    if (miso_gpio != HAL_NO_GPIO) gpio_set_function(miso_gpio, GPIO_FUNC_SPI);

    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits and receives length bytes; tx_data = NULL transmits 0xff, rx_data = NULL discards the received bytes
// returns HAL_STATUS_TIMEOUT if the transfer did not finish within timeout_ms
hal_status_t spi_transfer(SPI_t *spi, const uint8_t *tx_data, uint8_t *rx_data, uint32_t length, uint32_t timeout_ms) {

    if (length == 0) return (HAL_STATUS_OK);

    // discard stale frames from previous transmit-only transfers
    spi_drain_rx_fifo(spi);
    spi_clear_rx_overrun(spi);

    uint32_t tx_remaining = length;
    uint32_t rx_remaining = length;
    timebase_timer_t timeout;
    timebase_timer_start_ms(&timeout, timeout_ms);

    while (rx_remaining > 0) {

        bool progress = false;

        // keep the TX FIFO filled, but never more frames in flight than the RX FIFO can hold
        if ((tx_remaining > 0) && spi_tx_fifo_is_not_full(spi) && ((rx_remaining - tx_remaining) < SPI_FIFO_SIZE)) {

            spi_write_data_register(spi, (tx_data != NULL) ? tx_data[length - tx_remaining] : 0xff);
            tx_remaining--;
            progress = true;
        }

        if (spi_rx_fifo_is_not_empty(spi)) {

            uint8_t data = spi_read_data_register(spi);
            if (rx_data != NULL) rx_data[length - rx_remaining] = data;
            rx_remaining--;
            progress = true;
        }

        // the time is checked only when the FIFOs are busy so it does not slow down the transfer
        if (!progress) {

            if (timebase_timer_is_expired(&timeout)) return (HAL_STATUS_TIMEOUT);
            timebase_yield();
        }
    }

    return (HAL_STATUS_OK);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
