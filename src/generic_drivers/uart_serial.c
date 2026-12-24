
/*
 *  UART serial port generic driver
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/uart_serial.h"

// the application's hw_config.h (through platform.h) enables and configures the driver
#if __has_include("platform.h")
#include "platform.h"
#endif

#if (HAL_USE_GENERIC_DRIVER_UART_SERIAL == true)

#include "generic_drivers/dma_allocator.h"
#include "ll/uart.h"
#include "ll/dma.h"
#include "ll/gpio.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#if !defined(UART_SERIAL) || !defined(UART_SERIAL_BAUD) || !defined(UART_SERIAL_TX_GPIO) || !defined(UART_SERIAL_RX_GPIO)
#error "uart_serial: define UART_SERIAL, UART_SERIAL_BAUD, UART_SERIAL_TX_GPIO and UART_SERIAL_RX_GPIO in hw_config.h"
#endif

#if !defined(UART_SERIAL_TX_FIFO_SIZE) || !defined(UART_SERIAL_RX_FIFO_SIZE)
#error "uart_serial: define UART_SERIAL_TX_FIFO_SIZE and UART_SERIAL_RX_FIFO_SIZE in hw_config.h"
#endif

#if (UART_SERIAL_TX_FIFO_SIZE < 2) || (UART_SERIAL_TX_FIFO_SIZE > 32768) || (UART_SERIAL_RX_FIFO_SIZE < 2) || (UART_SERIAL_RX_FIFO_SIZE > 32768)
#error "uart_serial: the buffer sizes must be 2 - 32768 bytes"
#endif

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static char              tx_data[UART_SERIAL_TX_FIFO_SIZE] = {0};   // TX circular buffer space
static volatile uint16_t tx_head = 0;                               // head of the TX buffer (index written to by the write functions)
static volatile uint16_t tx_tail = 0;                               // tail of the TX buffer (index read by the TX DMA)
static volatile uint16_t tx_next_tail = 0;                          // next tx_tail value after the TX DMA finishes its block
static volatile bool     tx_dma_started = false;                    // a TX DMA block is in progress, its completion has not been accounted yet

static char              rx_data[UART_SERIAL_RX_FIFO_SIZE] = {0};   // RX circular buffer space
static uint16_t          rx_tail = 0;                               // tail of the RX buffer (index read by the read functions)

// RX_RELOAD_DMA copies the start address of rx_data to RX_DMA when RX_DMA reaches the end of the buffer
// it is a constant, but keep it in RAM in case the reload is triggered while the flash is being programmed
static char * volatile   rx_dma_reload_address = rx_data;

static dma_channel_t     tx_dma_channel = DMA_CH_NONE;              // sends the TX buffer blocks to the UART
static dma_channel_t     rx_dma_channel = DMA_CH_NONE;              // writes the received bytes to the RX buffer
static dma_channel_t     rx_reload_dma_channel = DMA_CH_NONE;       // restarts RX_DMA at the start of the RX buffer (circular buffer wrap)

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static void __push(const char *data, uint32_t length);
static void __update_tx_dma(void);
static void __tx_dma_callback(dma_channel_t channel);
static uint32_t __get_rx_head(void);
static void __release_dma_channels(void);

//---- INITIALIZATION FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------

// initializes the UART, claims its DMA channels and configures its GPIOs; calling it again re-initializes the driver
// returns HAL_STATUS_NO_RESOURCE if fewer than 3 DMA channels are free, HAL_STATUS_INVALID_ARGUMENT if the baud rate cannot be generated
// (nothing stays claimed or enabled on an error)
hal_status_t uart_serial_init(void) {

    uart_serial_deinit();

    tx_dma_channel = dma_claim_channel();
    rx_dma_channel = dma_claim_channel();
    rx_reload_dma_channel = dma_claim_channel();

    if ((tx_dma_channel == DMA_CH_NONE) || (rx_dma_channel == DMA_CH_NONE) || (rx_reload_dma_channel == DMA_CH_NONE)) {

        __release_dma_channels();
        return (HAL_STATUS_NO_RESOURCE);
    }

    // connect the GPIOs before the UART is enabled: an unconnected peripheral input reads low, the enabled receiver would take it for a start bit
    // and receive a false character (0xf0 at 115200 Bd) once the idle-high line is connected; the TX output idles high while the UART is in reset
    gpio_set_function(UART_SERIAL_TX_GPIO, GPIO_FUNC_UART);
    gpio_set_function(UART_SERIAL_RX_GPIO, GPIO_FUNC_UART);

    // UART setup, 8N1 with FIFOs and DMA requests (the DMA requests wait until the channels are configured)
    uart_config_t uart_config;
    uart_config.instance = UART_SERIAL;
    uart_config.baudrate_hz = UART_SERIAL_BAUD;
    uart_config.data_bits = 8;
    uart_config.parity = UART_PARITY_NONE;
    uart_config.stop_bits = 1;
    uart_config.fifo_enable = true;
    uart_config.dma_tx_enable = true;
    uart_config.dma_rx_enable = true;

    if (!uart_init_peripheral(&uart_config)) {

        __release_dma_channels();
        return (HAL_STATUS_INVALID_ARGUMENT);
    }

    tx_head = 0;
    tx_tail = 0;
    tx_next_tail = 0;
    tx_dma_started = false;
    rx_tail = 0;

    bool is_uart1 = (uart_get_index(UART_SERIAL) == 1);

    // TX_DMA setup, started by __update_tx_dma() for every block of new data
    dma_config_t tx_dma_config;
    dma_config_struct_reset(tx_dma_channel, &tx_dma_config);
    tx_dma_config.increment_read_address = true;
    tx_dma_config.data_size = DMA_SIZE_8BIT;
    tx_dma_config.transfer_request_signal = is_uart1 ? DMA_TREQ_UART1_TX : DMA_TREQ_UART0_TX;
    tx_dma_config.write_address = &UART_SERIAL->DR;
    tx_dma_config.enable = true;
    dma_init_channel(&tx_dma_config);
    dma_config_irq(tx_dma_channel, __tx_dma_callback, true);

    // RX_DMA setup, fills the RX buffer and triggers RX_RELOAD_DMA at its end
    dma_config_t rx_dma_config;
    dma_config_struct_reset(rx_dma_channel, &rx_dma_config);
    rx_dma_config.increment_write_address = true;
    rx_dma_config.data_size = DMA_SIZE_8BIT;
    rx_dma_config.transfer_request_signal = is_uart1 ? DMA_TREQ_UART1_RX : DMA_TREQ_UART0_RX;
    rx_dma_config.chain_to = rx_reload_dma_channel;
    rx_dma_config.read_address = &UART_SERIAL->DR;
    rx_dma_config.write_address = rx_data;
    rx_dma_config.transfer_count = UART_SERIAL_RX_FIFO_SIZE;
    rx_dma_config.enable = true;
    dma_init_channel(&rx_dma_config);

    // RX_RELOAD_DMA writes the start address of the RX buffer to the RX_DMA write address and triggers RX_DMA (automatic circular buffer wrap)
    // it is triggered once here to start RX_DMA
    dma_config_t rx_reload_dma_config;
    dma_config_struct_reset(rx_reload_dma_channel, &rx_reload_dma_config);
    rx_reload_dma_config.data_size = DMA_SIZE_32BIT;
    rx_reload_dma_config.transfer_request_signal = DMA_TREQ_PERMANENT;
    rx_reload_dma_config.read_address = &rx_dma_reload_address;
    rx_reload_dma_config.write_address = &DMA->CH[rx_dma_channel].AL2_WRITE_ADDR_TRIG;
    rx_reload_dma_config.transfer_count = 1;
    rx_reload_dma_config.enable = true;
    rx_reload_dma_config.trigger = true;
    dma_init_channel(&rx_reload_dma_config);

    uart_serial_flush_rx();
    uart_serial_clear_errors();

    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// stops the transfers, puts the UART into reset and releases the DMA channels; unsent and unread data is discarded
void uart_serial_deinit(void) {

    if (tx_dma_channel == DMA_CH_NONE) return;     // not initialized

    // the UART reset removes the DMA requests, so RX_DMA cannot finish and chain to RX_RELOAD_DMA during the aborts
    uart_deinit_peripheral(UART_SERIAL);

    dma_config_irq(tx_dma_channel, NULL, false);
    dma_abort_channel(tx_dma_channel);
    dma_abort_channel(rx_dma_channel);
    dma_abort_channel(rx_reload_dma_channel);

    __release_dma_channels();
    tx_dma_started = false;
}

//---- TX FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// transmits one byte (waits while the TX buffer is full)
void uart_serial_write_byte(char c) {

    __push(&c, 1);
}

// transmits one byte, alias of uart_serial_write_byte() (printf output hook)
void putc(char c) __attribute__((alias("uart_serial_write_byte")));

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits a null-terminated string without the terminator, no new-line is appended (waits while the TX buffer is full)
void uart_serial_write_string(const char *str) {

    uint32_t length = 0;
    while (str[length] != '\0') length++;

    __push(str, length);
}

// transmits a null-terminated string, alias of uart_serial_write_string() (printf output hook)
void puts(const char *str) __attribute__((alias("uart_serial_write_string")));

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// transmits a buffer of data (waits while the TX buffer is full)
void uart_serial_write(const char *data, uint32_t length) {

    __push(data, length);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the number of bytes that can be written without waiting [B]
uint32_t uart_serial_get_tx_space(void) {

    uint32_t head = tx_head;
    uint32_t tail = tx_tail;

    // one slot stays empty to tell a full buffer from an empty one
    return ((tail > head) ? (tail - head - 1) : (UART_SERIAL_TX_FIFO_SIZE - head + tail - 1));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if there is unsent data in the TX buffer or the UART is still transmitting
// when waiting with interrupts masked (e.g. in the fatal handler or a high-priority ISR), the TX DMA cannot be reloaded by its interrupt;
// call this function continuously while it returns true, it reloads the DMA until the full TX buffer is sent
bool uart_serial_is_transmitting(void) {

    if (tx_dma_channel == DMA_CH_NONE) return (false);     // not initialized

    __update_tx_dma();
    return (tx_dma_started || uart_is_busy(UART_SERIAL));
}

//---- RX FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// returns the number of bytes available in the RX buffer [B]
uint32_t uart_serial_get_rx_count(void) {

    if (rx_dma_channel == DMA_CH_NONE) return (0);     // not initialized

    uint32_t rx_head = __get_rx_head();
    return ((rx_head >= rx_tail) ? (rx_head - rx_tail) : (UART_SERIAL_RX_FIFO_SIZE + rx_head - rx_tail));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// discards the data in the RX buffer
void uart_serial_flush_rx(void) {

    if (rx_dma_channel == DMA_CH_NONE) return;     // not initialized

    rx_tail = __get_rx_head();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads one byte from the RX buffer; returns 0 if there is no new data (check uart_serial_get_rx_count() first for binary data)
char uart_serial_read_byte(void) {

    if (uart_serial_get_rx_count() == 0) return (0);       // RX buffer empty

    char c = rx_data[rx_tail++];                                // pop one byte from the RX buffer
    if (rx_tail == UART_SERIAL_RX_FIFO_SIZE) rx_tail = 0;       // wrap the tail

    return (c);
}

// reads one byte from the RX buffer, alias of uart_serial_read_byte()
char getc(void) __attribute__((alias("uart_serial_read_byte")));

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the next byte in the RX buffer without removing it; returns 0 if there is no new data (check uart_serial_get_rx_count() first)
char uart_serial_peek_rx(void) {

    if (uart_serial_get_rx_count() == 0) return (0);       // RX buffer empty

    return (rx_data[rx_tail]);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads up to buffer_size bytes from the RX buffer and returns the number of bytes read (does not wait) [B]
uint32_t uart_serial_read(char *buffer, uint32_t buffer_size) {

    uint32_t rx_size = uart_serial_get_rx_count();
    if (rx_size > buffer_size) rx_size = buffer_size;

    for (uint32_t i = 0; i < rx_size; i++) {

        buffer[i] = rx_data[rx_tail++];                         // pop one byte from the RX buffer
        if (rx_tail == UART_SERIAL_RX_FIFO_SIZE) rx_tail = 0;   // wrap the tail
    }

    return (rx_size);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits until length bytes are received and reads them into the buffer (waits through timebase_yield())
// returns HAL_STATUS_TIMEOUT if they were not received within timeout_ms (nothing is read, the received bytes stay in the RX buffer),
// HAL_STATUS_INVALID_ARGUMENT if length does not fit the RX buffer (UART_SERIAL_RX_FIFO_SIZE - 1 bytes at most)
hal_status_t uart_serial_read_timeout(char *buffer, uint32_t length, uint32_t timeout_ms) {

    if (length > (UART_SERIAL_RX_FIFO_SIZE - 1)) return (HAL_STATUS_INVALID_ARGUMENT);
    if (rx_dma_channel == DMA_CH_NONE) return (HAL_STATUS_ERROR);      // not initialized

    if (!timebase_wait_while(uart_serial_get_rx_count() < length, timeout_ms)) return (HAL_STATUS_TIMEOUT);

    uart_serial_read(buffer, length);
    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a frame from the RX buffer until one of the end_chars is received or the buffer is full and returns the number of bytes read [B]
// the end character is replaced with a null terminator and stored in the last byte of the buffer ('\0' if the buffer filled up first)
// if the frame is not complete, nothing is removed from the RX buffer and 0 is returned, call the function again later
uint32_t uart_serial_read_frame(char *buffer, uint32_t buffer_size, const char *end_chars) {

    if (buffer_size < 2) return (0);                        // no space for the null terminator and the end character
    if (rx_dma_channel == DMA_CH_NONE) return (0);         // not initialized

    uint32_t bytes_read = 0;
    uint32_t rx_head = __get_rx_head();
    uint32_t new_rx_tail = rx_tail;     // local copy of the RX tail, the RX buffer stays untouched if the frame is not complete

    while (bytes_read < (buffer_size - 2)) {   // leave space for the null terminator and the detected end character

        // the entire RX buffer has been read, but the frame is not complete yet
        if (rx_head == new_rx_tail) return (0);

        char c = rx_data[new_rx_tail++];                                    // pop one byte from the RX buffer
        if (new_rx_tail == UART_SERIAL_RX_FIFO_SIZE) new_rx_tail = 0;       // wrap the tail

        // end of frame received if one of the end characters matches
        for (uint32_t i = 0; end_chars[i] != '\0'; i++) {

            if (c == end_chars[i]) {

                buffer[bytes_read] = '\0';      // append a null terminator
                buffer[buffer_size - 1] = c;    // store which end character was found
                rx_tail = new_rx_tail;          // remove the frame from the RX buffer

                return (bytes_read);
            }
        }

        buffer[bytes_read++] = c;
    }

    buffer[bytes_read] = '\0';          // append a null terminator
    buffer[buffer_size - 1] = '\0';     // no end character was found
    rx_tail = new_rx_tail;              // the buffer is full, remove the data from the RX buffer

    return (bytes_read);
}

//---- ERROR FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------

// returns the receive errors since the last uart_serial_clear_errors() (uart_serial_error_t ORed together), 0 if none
uint32_t uart_serial_get_errors(void) {

    if (tx_dma_channel == DMA_CH_NONE) return (0);     // not initialized, the UART is in reset

    uint32_t receive_errors = uart_get_receive_errors(UART_SERIAL);
    uint32_t errors = 0;

    // a break is reported as a framing error, as on the STM32
    if (receive_errors & UART_RSR_PE)                   errors |= UART_SERIAL_ERROR_PARITY;
    if (receive_errors & (UART_RSR_FE | UART_RSR_BE))   errors |= UART_SERIAL_ERROR_FRAMING;
    if (receive_errors & UART_RSR_OE)                   errors |= UART_SERIAL_ERROR_OVERRUN;

    return (errors);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the receive errors
void uart_serial_clear_errors(void) {

    if (tx_dma_channel == DMA_CH_NONE) return;     // not initialized, the UART is in reset

    uart_clear_receive_errors(UART_SERIAL);
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// copies data to the TX buffer in contiguous blocks and starts the TX DMA, waits through timebase_yield() while the buffer is full
static void __push(const char *data, uint32_t length) {

    if (tx_dma_channel == DMA_CH_NONE) return;     // not initialized, the data is dropped

    while (length > 0) {

        // contiguous free space from the head to the tail or to the buffer end, one slot stays empty to tell a full buffer from an empty one
        uint32_t head = tx_head;
        uint32_t tail = tx_tail;
        uint32_t space = (tail > head) ? (tail - head - 1) : (UART_SERIAL_TX_FIFO_SIZE - head - ((tail == 0) ? 1 : 0));

        if (space == 0) {

            __update_tx_dma();      // poll the DMA in case its interrupt cannot be serviced (masked interrupts, higher priority ISR)
            timebase_yield();
            continue;
        }

        uint32_t block = (length < space) ? length : space;
        for (uint32_t i = 0; i < block; i++) tx_data[head + i] = data[i];

        data += block;
        length -= block;

        head += block;
        if (head == UART_SERIAL_TX_FIFO_SIZE) head = 0;     // wrap the head

        __DMB();                // the data must be in the buffer before the TX DMA can see the new head
        tx_head = head;

        __update_tx_dma();      // start sending the block if the DMA is idle, otherwise its completion interrupt continues
    }
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// accounts a finished TX DMA block and starts the DMA for the next block of new data in the TX buffer
static void __update_tx_dma(void) {

    // mask the interrupts so the TX DMA callback cannot change the tail while this sets up the transfer
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // account a finished block exactly once
    if (tx_dma_started && !dma_is_busy(tx_dma_channel)) {

        tx_tail = tx_next_tail;
        tx_dma_started = false;
    }

    // start the next block only when no block is active
    if (!tx_dma_started && (tx_head != tx_tail)) {

        uint32_t size;

        // if the data does not wrap around the buffer end, the DMA sends all of it, else the part until the buffer end and the rest later
        if (tx_head > tx_tail) {

            size = tx_head - tx_tail;
            tx_next_tail = tx_head;

        } else {

            size = UART_SERIAL_TX_FIFO_SIZE - tx_tail;
            tx_next_tail = 0;
        }

        dma_set_read_address(tx_dma_channel, &tx_data[tx_tail], false);
        dma_set_transfer_count(tx_dma_channel, size, true);

        tx_dma_started = true;
    }

    __set_PRIMASK(primask);     // restore the original interrupt enable state
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// TX_DMA completion (IRQ_1 callback): sends the data written to the TX buffer while the block was being sent
static void __tx_dma_callback(dma_channel_t channel) {

    (void)channel;
    __update_tx_dma();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the RX buffer head (index written to by RX_DMA)
static uint32_t __get_rx_head(void) {

    // the DMA transfer count starts at the buffer size and decrements
    uint32_t rx_head = UART_SERIAL_RX_FIFO_SIZE - dma_get_transfer_count(rx_dma_channel);

    // between the end of the RX_DMA sequence and its restart by RX_RELOAD_DMA the count is 0, the next byte goes to the buffer start
    if (rx_head >= UART_SERIAL_RX_FIFO_SIZE) rx_head = 0;

    __DMB();    // read the received data only after the head
    return (rx_head);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// releases the claimed DMA channels
static void __release_dma_channels(void) {

    if (tx_dma_channel != DMA_CH_NONE) dma_release_channel(tx_dma_channel);
    if (rx_dma_channel != DMA_CH_NONE) dma_release_channel(rx_dma_channel);
    if (rx_reload_dma_channel != DMA_CH_NONE) dma_release_channel(rx_reload_dma_channel);

    tx_dma_channel = DMA_CH_NONE;
    rx_dma_channel = DMA_CH_NONE;
    rx_reload_dma_channel = DMA_CH_NONE;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* HAL_USE_GENERIC_DRIVER_UART_SERIAL */
