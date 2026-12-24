#ifndef _LL_I2C_H_
#define _LL_I2C_H_

/*
 *  RP2040 I2C LL Driver
 *  Martin Kopka 2024
 *
 *  Synopsys DW_apb_i2c, 16-entry TX and RX FIFO, clocked by clk_sys. Master mode with 7-bit addresses only.
 *  Register level access only: nothing waits for the bus. Transfers with timeouts are implemented by generic_drivers/i2c.h.
 *  The interrupt handlers (I2C0_Handler, I2C1_Handler) are defined by the application.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/clocks.h"
#include "ll/resets.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define I2C_FIFO_SIZE   16      // number of TX and RX FIFO entries

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// I2C configuration, initialize with i2c_config_struct_reset() and change the required fields
typedef struct {

    I2C_t *instance;            // I2C0 or I2C1
    uint32_t baudrate_hz;       // SCL frequency, up to 1 MHz (Fast-mode Plus) [Hz]
    bool dma_tx_enable;         // assert TX DMA requests (DMA_TREQ_I2Cx_TX)
    bool dma_rx_enable;         // assert RX DMA requests (DMA_TREQ_I2Cx_RX)

} i2c_config_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// returns 0 for I2C0 and 1 for I2C1
static inline uint8_t i2c_get_index(I2C_t *i2c) {return ((i2c == I2C1) ? 1 : 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the configuration struct to defaults: no DMA requests; the baud rate is 0 and must be set (i2c_init_peripheral() rejects 0)
static inline void i2c_config_struct_reset(I2C_t *i2c, i2c_config_t *config) {

    config->instance = i2c;
    config->baudrate_hz = 0;
    config->dma_tx_enable = false;
    config->dma_rx_enable = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// initializes the I2C peripheral as a 7-bit address master (resets the block); the GPIOs are configured separately
// returns false if the baud rate cannot be generated from clk_sys (the peripheral is left in reset)
bool i2c_init_peripheral(const i2c_config_t *config);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// puts the I2C peripheral into reset
static inline void i2c_deinit_peripheral(I2C_t *i2c) {

    resets_reset_peripheral(i2c);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the I2C peripheral
static inline void i2c_enable(I2C_t *i2c) {

    i2c->ENABLE = I2C_ENABLE_ENABLE;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the I2C peripheral and waits until it is disabled; returns false if it is still enabled after the timeout (bus activity)
static inline bool i2c_disable(I2C_t *i2c) {

    i2c->ENABLE = 0;

    // 10000 polling loops take > 500 us at 133 MHz, an idle controller disables immediately
    return (wait_while(bit_is_set(i2c->ENABLE_STATUS, I2C_ENABLE_STATUS_IC_EN), 10000));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the 7-bit target address; the peripheral is disabled while the address changes
// returns false if the peripheral could not be disabled (the address is not changed, the peripheral stays enabled)
static inline bool i2c_set_target_address(I2C_t *i2c, uint8_t address) {

    if (!i2c_disable(i2c)) {

        i2c_enable(i2c);
        return (false);
    }

    i2c->TAR = field_value(address, I2C_TAR_IC_TAR);
    i2c_enable(i2c);

    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the target address
static inline uint8_t i2c_get_target_address(I2C_t *i2c) {return (field_get(i2c->TAR, I2C_TAR_IC_TAR));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes a command to the data register: a data byte to transmit, or I2C_DATA_CMD_CMD to read a byte;
// OR I2C_DATA_CMD_STOP to issue a STOP after the byte and I2C_DATA_CMD_RESTART to issue a RESTART before it
static inline void i2c_write_data_register(I2C_t *i2c, uint32_t data_cmd) {i2c->DATA_CMD = data_cmd;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a received byte from the data register
static inline uint8_t i2c_read_data_register(I2C_t *i2c) {return ((uint8_t)i2c->DATA_CMD);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the number of entries in the TX FIFO
static inline uint8_t i2c_get_tx_fifo_level(I2C_t *i2c) {return (field_get(i2c->TXFLR, I2C_FLR));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the number of entries in the RX FIFO
static inline uint8_t i2c_get_rx_fifo_level(I2C_t *i2c) {return (field_get(i2c->RXFLR, I2C_FLR));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the TX FIFO can take another command
static inline bool i2c_tx_fifo_is_not_full(I2C_t *i2c) {return (bit_is_set(i2c->STATUS, I2C_STATUS_TFNF) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the controller is active (a transfer is in progress)
static inline bool i2c_is_active(I2C_t *i2c) {return (bit_is_set(i2c->STATUS, I2C_STATUS_ACTIVITY) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the raw interrupt flags (I2C_INTR_x), independent of the interrupt mask
static inline uint32_t i2c_get_raw_interrupts(I2C_t *i2c) {return (i2c->RAW_INTR_STAT);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the STOP detected flag
static inline void i2c_clear_stop_detected(I2C_t *i2c) {(void)i2c->CLR_STOP_DET;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the reason of the last transfer abort (I2C_TX_ABRT_SOURCE_x), valid while I2C_INTR_TX_ABRT is set
static inline uint32_t i2c_get_abort_source(I2C_t *i2c) {return (i2c->TX_ABRT_SOURCE);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the transfer abort and its source; the TX FIFO is flushed and held empty until the abort is cleared
static inline void i2c_clear_abort(I2C_t *i2c) {(void)i2c->CLR_TX_ABRT;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// aborts the transfer in progress: the controller issues a STOP and flushes the TX FIFO, then signals I2C_INTR_TX_ABRT
static inline void i2c_abort_transfer(I2C_t *i2c) {

    i2c->ENABLE = I2C_ENABLE_ABORT | I2C_ENABLE_ENABLE;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the specified interrupts (I2C_INTR_x ORed together) and the NVIC interrupt of the peripheral
static inline void i2c_enable_irq(I2C_t *i2c, uint32_t interrupts) {

    set_bits_atomic(i2c->INTR_MASK, interrupts);
    NVIC_EnableIRQ(I2C0_IRQn + i2c_get_index(i2c));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the specified interrupts (I2C_INTR_x ORed together); the NVIC interrupt stays enabled
static inline void i2c_disable_irq(I2C_t *i2c, uint32_t interrupts) {

    clear_bits_atomic(i2c->INTR_MASK, interrupts);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_I2C_H_ */
