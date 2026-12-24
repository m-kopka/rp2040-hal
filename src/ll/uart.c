
/*
 *  RP2040 UART LL Driver
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/uart.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define UART_CLK_PERI_MAX_HZ    536870911UL     // 8 * clk_peri must fit 32 bits in the divisor computation [Hz]
#define UART_DIVISOR_64_MIN     (1UL << 6)      // smallest divisor in 1/64 steps (IBRD = 1, FBRD = 0)
#define UART_DIVISOR_64_MAX     (65535UL << 6)  // largest divisor in 1/64 steps (IBRD = 65535, FBRD = 0)

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the UART peripheral (resets the block), enables TX and RX; the GPIOs are configured separately
// returns false if the configuration is invalid or the baud rate cannot be generated from clk_peri (the peripheral is left in reset)
bool uart_init_peripheral(const uart_config_t *config) {

    UART_t *uart = config->instance;

    if ((uart != UART0) && (uart != UART1)) return (false);
    if ((config->data_bits < 5) || (config->data_bits > 8) || (config->parity > UART_PARITY_ODD)) return (false);
    if ((config->stop_bits < 1) || (config->stop_bits > 2)) return (false);

    resets_reset_and_unreset_peripheral(uart);

    if (uart_set_baudrate(uart, config->baudrate_hz) == 0) {

        resets_reset_peripheral(uart);
        return (false);
    }

    // the LCR_H write also latches the baud rate divisor
    uart->LCR_H = field_value(config->data_bits - 5, UART_LCR_H_WLEN)
                | ((config->parity != UART_PARITY_NONE) ? UART_LCR_H_PEN : 0)
                | ((config->parity == UART_PARITY_EVEN) ? UART_LCR_H_EPS : 0)
                | ((config->stop_bits == 2) ? UART_LCR_H_STP2 : 0)
                | (config->fifo_enable ? UART_LCR_H_FEN : 0);

    uart_set_dma(uart, config->dma_tx_enable, config->dma_rx_enable);

    uart->CR = UART_CR_TXE | UART_CR_RXE | UART_CR_UARTEN;    // enable TX, RX and start the peripheral

    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the baud rate (rounded to the nearest divisor) and returns the actual baud rate, 0 if it cannot be generated (nothing is changed) [Bd]
// CAUTION: change it only while the UART is idle, a transfer in progress is corrupted
uint32_t uart_set_baudrate(UART_t *uart, uint32_t baudrate_hz) {

    uint32_t f_peri_hz = CLK_PERI_frequency_hz;

    if ((baudrate_hz == 0) || (f_peri_hz == 0) || (f_peri_hz > UART_CLK_PERI_MAX_HZ)) return (0);

    // divisor = clk_peri / (16 * baud) = IBRD + FBRD / 64, computed in 1/128 steps and rounded to the nearest 1/64 step
    // the rounding carries into IBRD by itself (FBRD never becomes 64)
    uint32_t divisor_128 = (8 * f_peri_hz) / baudrate_hz;
    uint32_t divisor_64 = (divisor_128 + 1) >> 1;

    if ((divisor_64 < UART_DIVISOR_64_MIN) || (divisor_64 > UART_DIVISOR_64_MAX)) return (0);

    uart->IBRD = divisor_64 >> 6;
    uart->FBRD = divisor_64 & UART_FBRD_BAUD_DIVFRAC_Msk;
    uart->LCR_H = uart->LCR_H;      // IBRD and FBRD are only latched by a write to LCR_H

    return ((4 * f_peri_hz + (divisor_64 >> 1)) / divisor_64);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the baud rate set by uart_init_peripheral() or uart_set_baudrate() [Bd]
uint32_t uart_get_baudrate_hz(UART_t *uart) {

    uint32_t divisor_64 = (field_get(uart->IBRD, UART_IBRD_BAUD_DIVINT) << 6) | field_get(uart->FBRD, UART_FBRD_BAUD_DIVFRAC);

    if (divisor_64 == 0) return (0);
    return ((4 * CLK_PERI_frequency_hz + (divisor_64 >> 1)) / divisor_64);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
