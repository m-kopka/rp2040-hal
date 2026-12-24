#ifndef _LL_UART_H_
#define _LL_UART_H_

/*
 *  RP2040 UART LL Driver
 *  Martin Kopka 2026
 *
 *  ARM PrimeCell PL011, 32-entry TX and RX FIFO, clocked by clk_peri.
 *  Register level access only. A buffered serial port with DMA is implemented by generic_drivers/uart_serial.h.
 *  The baud rate divisor is IBRD + FBRD / 64 = clk_peri / (16 * baud rate), so the highest baud rate is clk_peri / 16.
 *  The interrupt handlers (UART0_Handler, UART1_Handler) are defined by the application.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/clocks.h"
#include "ll/resets.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// UART parity
typedef enum {

    UART_PARITY_NONE    = 0,    // no parity bit
    UART_PARITY_EVEN    = 1,    // even parity
    UART_PARITY_ODD     = 2     // odd parity

} uart_parity_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define UART_FIFO_SIZE      32      // number of TX and RX FIFO entries

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// UART configuration, initialize with uart_config_struct_reset() and change the required fields
typedef struct {

    UART_t *instance;               // UART0 or UART1
    uint32_t baudrate_hz;           // baud rate, up to clk_peri / 16 [Bd]
    uint8_t data_bits;              // word length (5 - 8)
    uart_parity_t parity;           // parity
    uint8_t stop_bits;              // 1 or 2
    bool fifo_enable;               // enable the 32-entry FIFOs, otherwise 1-entry holding registers
    bool dma_tx_enable;             // assert TX DMA requests (DMA_TREQ_UARTx_TX)
    bool dma_rx_enable;             // assert RX DMA requests (DMA_TREQ_UARTx_RX)

} uart_config_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// returns 0 for UART0 and 1 for UART1
static inline uint8_t uart_get_index(UART_t *uart) {return ((uart == UART1) ? 1 : 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the configuration struct to defaults: 8N1 with FIFOs, no DMA requests; the baud rate is 0 and must be set (uart_init_peripheral() rejects 0)
static inline void uart_config_struct_reset(UART_t *uart, uart_config_t *config) {

    config->instance = uart;
    config->baudrate_hz = 0;
    config->data_bits = 8;
    config->parity = UART_PARITY_NONE;
    config->stop_bits = 1;
    config->fifo_enable = true;
    config->dma_tx_enable = false;
    config->dma_rx_enable = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// initializes the UART peripheral (resets the block), enables TX and RX; the GPIOs are configured separately
// returns false if the configuration is invalid or the baud rate cannot be generated from clk_peri (the peripheral is left in reset)
bool uart_init_peripheral(const uart_config_t *config);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// puts the UART peripheral into reset
static inline void uart_deinit_peripheral(UART_t *uart) {

    resets_reset_peripheral(uart);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the baud rate (rounded to the nearest divisor) and returns the actual baud rate, 0 if it cannot be generated (nothing is changed) [Bd]
// CAUTION: change it only while the UART is idle, a transfer in progress is corrupted
uint32_t uart_set_baudrate(UART_t *uart, uint32_t baudrate_hz);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the baud rate set by uart_init_peripheral() or uart_set_baudrate() [Bd]
uint32_t uart_get_baudrate_hz(UART_t *uart);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the UART peripheral
static inline void uart_enable(UART_t *uart) {set_bits_atomic(uart->CR, UART_CR_UARTEN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the UART peripheral; the character being transmitted or received is completed first
static inline void uart_disable(UART_t *uart) {clear_bits_atomic(uart->CR, UART_CR_UARTEN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// writes a character to the TX FIFO; check uart_tx_fifo_is_not_full() first
static inline void uart_write_data_register(UART_t *uart, uint8_t data) {uart->DR = data;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a character from the RX FIFO, the error bits of the character are in bits 8 - 11 (UART_DR_OE, _BE, _PE, _FE); check uart_rx_fifo_is_not_empty() first
static inline uint16_t uart_read_data_register(UART_t *uart) {return ((uint16_t)uart->DR);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the TX FIFO can take another character
static inline bool uart_tx_fifo_is_not_full(UART_t *uart) {return (bit_is_clear(uart->FR, UART_FR_TXFF) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the TX FIFO is empty (the last character may still be shifting out, see uart_is_busy())
static inline bool uart_tx_fifo_is_empty(UART_t *uart) {return (bit_is_set(uart->FR, UART_FR_TXFE) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the RX FIFO holds a character
static inline bool uart_rx_fifo_is_not_empty(UART_t *uart) {return (bit_is_clear(uart->FR, UART_FR_RXFE) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true while a character is being transmitted (including the stop bits) or the TX FIFO is not empty
static inline bool uart_is_busy(UART_t *uart) {return (bit_is_set(uart->FR, UART_FR_BUSY) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the latched receive errors (UART_RSR_OE, UART_RSR_BE, UART_RSR_PE, UART_RSR_FE ORed together), 0 if none
// the errors are latched until cleared by uart_clear_receive_errors(); OE means the RX FIFO was full and a character was lost
static inline uint32_t uart_get_receive_errors(UART_t *uart) {return (uart->RSR & (UART_RSR_OE | UART_RSR_BE | UART_RSR_PE | UART_RSR_FE));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the latched receive errors
static inline void uart_clear_receive_errors(UART_t *uart) {uart->RSR = 0;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables or disables the TX and RX DMA requests
static inline void uart_set_dma(UART_t *uart, bool tx_enable, bool rx_enable) {

    uart->DMACR = (tx_enable ? UART_DMACR_TXDMAE : 0)
                | (rx_enable ? UART_DMACR_RXDMAE : 0);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts (true) or ends (false) a break: TX is held low after the current character until the break is ended
static inline void uart_set_break(UART_t *uart, bool enable) {

    if (enable) set_bits_atomic(uart->LCR_H, UART_LCR_H_BRK);
    else        clear_bits_atomic(uart->LCR_H, UART_LCR_H_BRK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the masked interrupt flags (UART_MIS_x)
static inline uint32_t uart_get_interrupts(UART_t *uart) {return (uart->MIS);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the specified interrupts (UART_ICR_x ORed together)
static inline void uart_clear_irq(UART_t *uart, uint32_t interrupts) {uart->ICR = interrupts;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the specified interrupts (UART_IMSC_x ORed together) and the NVIC interrupt of the peripheral
static inline void uart_enable_irq(UART_t *uart, uint32_t interrupts) {

    set_bits_atomic(uart->IMSC, interrupts);
    NVIC_EnableIRQ(UART0_IRQn + uart_get_index(uart));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the specified interrupts (UART_IMSC_x ORed together); the NVIC interrupt stays enabled
static inline void uart_disable_irq(UART_t *uart, uint32_t interrupts) {clear_bits_atomic(uart->IMSC, interrupts);}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_UART_H_ */
