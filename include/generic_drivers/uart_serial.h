#ifndef _GENERIC_DRIVERS_UART_SERIAL_H_
#define _GENERIC_DRIVERS_UART_SERIAL_H_

/*
 *  UART serial port generic driver
 *  Martin Kopka 2026
 *
 *  Buffered serial port (shell, printf, host protocol) on one UART, 8N1, with circular TX and RX buffers serviced by DMA.
 *  Compiled only with HAL_USE_GENERIC_DRIVER_UART_SERIAL defined as true in hw_config.h, which also defines:
 *  UART_SERIAL (UART0 / UART1), UART_SERIAL_BAUD [Bd], UART_SERIAL_TX_GPIO, UART_SERIAL_RX_GPIO,
 *  UART_SERIAL_TX_FIFO_SIZE and UART_SERIAL_RX_FIFO_SIZE (2 - 32768 bytes).
 *  Implements the printf output hooks putc() and puts(), and getc().
 *
 *  Takes ownership of resources:
 *  Peripherals:  UART_SERIAL
 *  DMA channels: 3 channels claimed from the DMA allocator (TX, RX, RX reload)
 *  IRQ handlers: none, the TX completion is an IRQ_1 callback (dma_config_irq()); it runs at the DMA1_IRQn priority set by the application
 *
 *  Call dma_init_peripheral() and timebase_start_tick() once before uart_serial_init().
 *  The RX DMA runs continuously into the circular RX buffer: when more than UART_SERIAL_RX_FIFO_SIZE - 1 bytes are left unread, the oldest
 *  data is overwritten without notice (the UART errors only report characters lost in the hardware).
 *  A full TX buffer makes the write functions wait through timebase_yield(); the UART always drains it, so they have no timeout.
 *  CAUTION: the write functions are not reentrant, do not write from an interrupt while a task is writing (the fatal handler is the exception,
 *  the task it interrupted never continues).
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/common.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// receive errors, bit positions match the STM32 USART_ISR flags
typedef enum {

    UART_SERIAL_ERROR_PARITY    = (1 << 0),     // parity error
    UART_SERIAL_ERROR_FRAMING   = (1 << 1),     // framing error: missing stop bit or a break (RX held low for longer than a character)
    UART_SERIAL_ERROR_NOISE     = (1 << 2),     // noise detected on a bit (STM32 only, never set on the RP2040)
    UART_SERIAL_ERROR_OVERRUN   = (1 << 3),     // a character was lost because the hardware RX FIFO was full
    UART_SERIAL_ERROR_ALL       = 0x0f          // all errors

} uart_serial_error_t;

//---- INITIALIZATION FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------

// initializes the UART, claims its DMA channels and configures its GPIOs; calling it again re-initializes the driver
// returns HAL_STATUS_NO_RESOURCE if fewer than 3 DMA channels are free, HAL_STATUS_INVALID_ARGUMENT if the baud rate cannot be generated
// (nothing stays claimed or enabled on an error)
hal_status_t uart_serial_init(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// stops the transfers, puts the UART into reset and releases the DMA channels; unsent and unread data is discarded
void uart_serial_deinit(void);

//---- TX FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// transmits one byte (waits while the TX buffer is full)
void uart_serial_write_byte(char c);

// transmits one byte, alias of uart_serial_write_byte() (printf output hook)
void putc(char c);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits a null-terminated string without the terminator, no new-line is appended (waits while the TX buffer is full)
void uart_serial_write_string(const char *str);

// transmits a null-terminated string, alias of uart_serial_write_string() (printf output hook)
void puts(const char *str);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits a buffer of data (waits while the TX buffer is full)
void uart_serial_write(const char *data, uint32_t length);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the number of bytes that can be written without waiting [B]
uint32_t uart_serial_get_tx_space(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if there is unsent data in the TX buffer or the UART is still transmitting
// when waiting with interrupts masked (e.g. in the fatal handler or a high-priority ISR), the TX DMA cannot be reloaded by its interrupt;
// call this function continuously while it returns true, it reloads the DMA until the full TX buffer is sent
bool uart_serial_is_transmitting(void);

//---- RX FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// returns the number of bytes available in the RX buffer [B]
uint32_t uart_serial_get_rx_count(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// discards the data in the RX buffer
void uart_serial_flush_rx(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads one byte from the RX buffer; returns 0 if there is no new data (check uart_serial_get_rx_count() first for binary data)
char uart_serial_read_byte(void);

// reads one byte from the RX buffer, alias of uart_serial_read_byte()
char getc(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the next byte in the RX buffer without removing it; returns 0 if there is no new data (check uart_serial_get_rx_count() first)
char uart_serial_peek_rx(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads up to buffer_size bytes from the RX buffer and returns the number of bytes read (does not wait) [B]
uint32_t uart_serial_read(char *buffer, uint32_t buffer_size);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits until length bytes are received and reads them into the buffer (waits through timebase_yield())
// returns HAL_STATUS_TIMEOUT if they were not received within timeout_ms (nothing is read, the received bytes stay in the RX buffer),
// HAL_STATUS_INVALID_ARGUMENT if length does not fit the RX buffer (UART_SERIAL_RX_FIFO_SIZE - 1 bytes at most)
hal_status_t uart_serial_read_timeout(char *buffer, uint32_t length, uint32_t timeout_ms);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a frame from the RX buffer until one of the end_chars is received or the buffer is full and returns the number of bytes read [B]
// the end character is replaced with a null terminator and stored in the last byte of the buffer ('\0' if the buffer filled up first)
// if the frame is not complete, nothing is removed from the RX buffer and 0 is returned, call the function again later
uint32_t uart_serial_read_frame(char *buffer, uint32_t buffer_size, const char *end_chars);

//---- ERROR FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------

// returns the receive errors since the last uart_serial_clear_errors() (uart_serial_error_t ORed together), 0 if none
uint32_t uart_serial_get_errors(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the receive errors
void uart_serial_clear_errors(void);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_UART_SERIAL_H_ */
