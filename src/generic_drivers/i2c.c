
/*
 *  I2C generic driver
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/i2c.h"
#include "ll/gpio.h"

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static bool restart_on_next[2] = {false, false};    // the previous transfer of I2C0 / I2C1 ended without STOP, start the next one with a RESTART

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static hal_status_t __wait_for(I2C_t *i2c, uint32_t start_us, uint32_t timeout_us, bool for_rx_data);
static hal_status_t __finish_transfer(I2C_t *i2c, hal_status_t status, bool stop, uint32_t start_us, uint32_t timeout_us);
static hal_status_t __abort_reason_to_status(uint32_t abort_source);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the I2C peripheral as a master and configures its GPIOs (I2C function, internal pull-ups as a backup to the external ones)
// returns HAL_STATUS_INVALID_ARGUMENT if the baud rate cannot be generated
hal_status_t i2c_init(I2C_t *i2c, uint32_t baudrate_hz, uint8_t sda_gpio, uint8_t scl_gpio) {

    i2c_config_t config;
    config.instance = i2c;
    config.baudrate_hz = baudrate_hz;
    config.dma_tx_enable = false;
    config.dma_rx_enable = false;

    if (!i2c_init_peripheral(&config)) return (HAL_STATUS_INVALID_ARGUMENT);

    restart_on_next[i2c_get_index(i2c)] = false;

    gpio_set_function(sda_gpio, GPIO_FUNC_I2C);
    gpio_set_function(scl_gpio, GPIO_FUNC_I2C);
    gpio_set_pull(sda_gpio, GPIO_PULLUP);
    gpio_set_pull(scl_gpio, GPIO_PULLUP);

    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes data to the device; stop = false keeps the bus for a repeated START (e.g. a register address followed by i2c_read())
// returns HAL_STATUS_NACK_ADDRESS, HAL_STATUS_NACK_DATA or HAL_STATUS_ARBITRATION_LOST on a bus error, HAL_STATUS_TIMEOUT if the transfer
// did not finish within timeout_us (the transfer is aborted)
hal_status_t i2c_write(I2C_t *i2c, uint8_t address, const uint8_t *data, uint32_t length, bool stop, uint32_t timeout_us) {

    if ((data == NULL) || (length == 0) || (address > 0x7f)) return (HAL_STATUS_INVALID_ARGUMENT);

    // changing the target address disables the controller, keep it when the address is unchanged (repeated START)
    if ((i2c_get_target_address(i2c) != address) && !i2c_set_target_address(i2c, address)) return (HAL_STATUS_ERROR);

    uint32_t start_us = hal_get_time_us();
    hal_status_t status = HAL_STATUS_OK;
    bool *restart = &restart_on_next[i2c_get_index(i2c)];

    for (uint32_t i = 0; i < length; i++) {

        uint32_t data_cmd = data[i];
        if ((i == 0) && *restart) data_cmd |= I2C_DATA_CMD_RESTART;
        if ((i == (length - 1)) && stop) data_cmd |= I2C_DATA_CMD_STOP;

        i2c_write_data_register(i2c, data_cmd);

        // wait until the byte has been transmitted (TX_EMPTY with TX_EMPTY_CTRL) or the transfer aborted
        status = __wait_for(i2c, start_us, timeout_us, false);
        if (status != HAL_STATUS_OK) break;
    }

    status = __finish_transfer(i2c, status, stop, start_us, timeout_us);
    *restart = ((status == HAL_STATUS_OK) && !stop);

    return (status);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads data from the device; stop = false keeps the bus for a repeated START
// returns HAL_STATUS_NACK_ADDRESS or HAL_STATUS_ARBITRATION_LOST on a bus error, HAL_STATUS_TIMEOUT if the transfer did not finish within
// timeout_us (the transfer is aborted)
hal_status_t i2c_read(I2C_t *i2c, uint8_t address, uint8_t *data, uint32_t length, bool stop, uint32_t timeout_us) {

    if ((data == NULL) || (length == 0) || (address > 0x7f)) return (HAL_STATUS_INVALID_ARGUMENT);

    // changing the target address disables the controller, keep it when the address is unchanged (repeated START)
    if ((i2c_get_target_address(i2c) != address) && !i2c_set_target_address(i2c, address)) return (HAL_STATUS_ERROR);

    uint32_t start_us = hal_get_time_us();
    hal_status_t status = HAL_STATUS_OK;
    bool *restart = &restart_on_next[i2c_get_index(i2c)];

    for (uint32_t i = 0; i < length; i++) {

        uint32_t data_cmd = I2C_DATA_CMD_CMD;
        if ((i == 0) && *restart) data_cmd |= I2C_DATA_CMD_RESTART;
        if ((i == (length - 1)) && stop) data_cmd |= I2C_DATA_CMD_STOP;

        i2c_write_data_register(i2c, data_cmd);

        // wait until the byte has been received or the transfer aborted
        status = __wait_for(i2c, start_us, timeout_us, true);
        if (status != HAL_STATUS_OK) break;

        data[i] = i2c_read_data_register(i2c);
    }

    status = __finish_transfer(i2c, status, stop, start_us, timeout_us);
    *restart = ((status == HAL_STATUS_OK) && !stop);

    return (status);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes tx_length bytes, then reads rx_length bytes after a repeated START (typical register read); timeout_us applies to each part
hal_status_t i2c_write_read(I2C_t *i2c, uint8_t address, const uint8_t *tx_data, uint32_t tx_length, uint8_t *rx_data, uint32_t rx_length, uint32_t timeout_us) {

    hal_status_t status = i2c_write(i2c, address, tx_data, tx_length, false, timeout_us);
    if (status != HAL_STATUS_OK) return (status);

    return (i2c_read(i2c, address, rx_data, rx_length, true, timeout_us));
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// waits until the last byte has been transmitted (for_rx_data = false) or a byte has been received (for_rx_data = true)
// returns the abort reason if the transfer aborted, HAL_STATUS_TIMEOUT if the timeout expired
static hal_status_t __wait_for(I2C_t *i2c, uint32_t start_us, uint32_t timeout_us, bool for_rx_data) {

    while (1) {

        if (i2c_get_raw_interrupts(i2c) & I2C_INTR_TX_ABRT) return (__abort_reason_to_status(i2c_get_abort_source(i2c)));

        if (for_rx_data) {if (i2c_get_rx_fifo_level(i2c) > 0) return (HAL_STATUS_OK);}
        else             {if (i2c_get_raw_interrupts(i2c) & I2C_INTR_TX_EMPTY) return (HAL_STATUS_OK);}

        if ((hal_get_time_us() - start_us) >= timeout_us) return (HAL_STATUS_TIMEOUT);
        hal_wait();
    }
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ends a transfer: aborts it on timeout, waits for the STOP if one was issued (requested or after an abort), clears the abort
static hal_status_t __finish_transfer(I2C_t *i2c, hal_status_t status, bool stop, uint32_t start_us, uint32_t timeout_us) {

    if (status == HAL_STATUS_TIMEOUT) {

        // the controller issues a STOP and signals the abort; a device holding SCL low can prevent both
        i2c_abort_transfer(i2c);
        wait_while(!(i2c_get_raw_interrupts(i2c) & I2C_INTR_TX_ABRT), 100000);  // > 5 ms at 133 MHz
    }

    // an abort always ends with a STOP
    if (stop || (status != HAL_STATUS_OK)) {

        while (!(i2c_get_raw_interrupts(i2c) & I2C_INTR_STOP_DET)) {

            if ((hal_get_time_us() - start_us) >= timeout_us) {

                if (status == HAL_STATUS_OK) status = HAL_STATUS_TIMEOUT;
                break;
            }

            hal_wait();
        }

        i2c_clear_stop_detected(i2c);
    }

    if (status != HAL_STATUS_OK) i2c_clear_abort(i2c);
    return (status);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// converts the abort source register to a status code
static hal_status_t __abort_reason_to_status(uint32_t abort_source) {

    if      (abort_source & I2C_TX_ABRT_SOURCE_ABRT_7B_ADDR_NOACK) return (HAL_STATUS_NACK_ADDRESS);
    else if (abort_source & I2C_TX_ABRT_SOURCE_ABRT_TXDATA_NOACK)  return (HAL_STATUS_NACK_DATA);
    else if (abort_source & I2C_TX_ABRT_SOURCE_ARB_LOST)           return (HAL_STATUS_ARBITRATION_LOST);
    else if (abort_source & I2C_TX_ABRT_SOURCE_ABRT_USER_ABRT)     return (HAL_STATUS_TIMEOUT);
    else return (HAL_STATUS_ERROR);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
