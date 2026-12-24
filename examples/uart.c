
/*
 *  RP2040 HAL: UART example code
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/xosc.h"
#include "ll/clocks.h"
#include "ll/pll.h"
#include "ll/gpio.h"
#include "ll/uart.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define F_XOSC_HZ   12000000    // crystal oscillator frequency [Hz]

#define UART_INSTANCE   UART1
#define UART_BAUD       115200
#define UART_TX_GPIO    4
#define UART_RX_GPIO    5

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

int main(void) {

    // enable the crystal oscillator, and set the system clock source to XOSC without glitching the system clock
    xosc_enable(F_XOSC_HZ);                                             // start the crystal oscillator
    clocks_set_aux_source(clk_sys, CLOCK_AUXSRC_SYS_XOSC_CLKSRC);       // connect CLK_SYS auxiliary clock to XOSC (while the CPU is still running from CLK_REF)
    clocks_set_source(clk_sys, CLOCK_SRC_SYS_CLKSRC_CLK_SYS_AUX);       // glitchlessly switch system clock from CLK_REF to CLK_SYS_AUX (driven by XOSC)

    // configure the peripheral clock (runs UART)
    clocks_set_aux_source(clk_peri, CLOCK_AUXSRC_PERI_CLK_SYS);
    clocks_set_enable(clk_peri, true);

    gpio_init_peripheral();     // take the IO_BANK0 block out of reset

    uart_deinit_peripheral(UART_INSTANCE);
    gpio_set_function(UART_TX_GPIO, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_GPIO, GPIO_FUNC_UART);

    // UART setup, 8N1 with FIFOs
    uart_config_t uart_config;
    uart_config_struct_reset(UART_INSTANCE, &uart_config);
    uart_config.baudrate_hz = UART_BAUD;
    uart_init_peripheral(&uart_config);

    const char message[] = "Hello, World!\n";
    const char *c_ptr = message;
    while (*c_ptr != '\0') uart_write_data_register(UART_INSTANCE, *c_ptr++);

    while (1) {

        if (uart_rx_fifo_is_not_empty(UART_INSTANCE)) {

            char c = (char)uart_read_data_register(UART_INSTANCE);
            uart_write_data_register(UART_INSTANCE, c);
        }
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
