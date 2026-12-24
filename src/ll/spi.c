
/*
 *  RP2040 SPI LL Driver
 *  Martin Kopka 2024
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/spi.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define SPI_PRESCALE_MIN    2       // minimum clock prescale divisor (even values only)
#define SPI_PRESCALE_MAX    254     // maximum clock prescale divisor
#define SPI_POSTDIV_MAX     256     // maximum serial clock rate divider (SCR + 1)

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the SPI peripheral (resets the block); the GPIOs are configured separately
// selects the highest SCK frequency that does not exceed baudrate_hz (clk_peri / 2 at most)
// returns false if the configuration is invalid or the baud rate is too low for the dividers (the peripheral is left in reset)
bool spi_init_peripheral(const spi_config_t *config) {

    SPI_t *spi = config->instance;
    uint32_t f_peri_hz = CLK_PERI_frequency_hz;

    if ((spi != SPI0) && (spi != SPI1)) return (false);
    if (config->role > SPI_ROLE_SLAVE) return (false);
    if ((config->data_bits < 4) || (config->data_bits > 16) || (config->mode > SPI_MODE_3) || (config->frame_format > SPI_FRAME_FORMAT_MICROWIRE)) return (false);
    if ((config->baudrate_hz == 0) || (f_peri_hz == 0)) return (false);

    // SCK = clk_peri / (prescale * postdiv) must not exceed the baud rate: prescale * postdiv >= ceil(clk_peri / baudrate)
    // the highest SCK is the smallest product that fulfils it; try every prescale (even, 2 - 254) with its smallest postdiv (1 - 256)
    uint32_t min_divider = (f_peri_hz + config->baudrate_hz - 1) / config->baudrate_hz;
    uint32_t prescale = 0;
    uint32_t postdiv = 0;

    for (uint32_t prescale_try = SPI_PRESCALE_MIN; prescale_try <= SPI_PRESCALE_MAX; prescale_try += 2) {

        uint32_t postdiv_try = (min_divider + prescale_try - 1) / prescale_try;
        if (postdiv_try == 0) postdiv_try = 1;
        if (postdiv_try > SPI_POSTDIV_MAX) continue;

        if ((prescale == 0) || ((prescale_try * postdiv_try) < (prescale * postdiv))) {

            prescale = prescale_try;
            postdiv = postdiv_try;
        }
    }

    if (prescale == 0) return (false);     // baud rate too low for the dividers

    resets_reset_and_unreset_peripheral(spi);

    spi->SSPCPSR = prescale;
    spi->SSPCR0 = field_value(postdiv - 1, SPI_SSPCR0_SCR)
                | ((config->mode & 1) ? SPI_SSPCR0_SPH : 0)
                | ((config->mode & 2) ? SPI_SSPCR0_SPO : 0)
                | field_value(config->frame_format, SPI_SSPCR0_FRF)
                | field_value(config->data_bits - 1, SPI_SSPCR0_DSS);

    spi->SSPDMACR = (config->dma_tx_enable ? SPI_SSPDMACR_TXDMAE : 0)
                  | (config->dma_rx_enable ? SPI_SSPDMACR_RXDMAE : 0);

    // the role can only be changed while the peripheral is disabled
    spi->SSPCR1 = (config->role == SPI_ROLE_SLAVE) ? SPI_SSPCR1_MS : 0;
    spi_enable(spi);

    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the SCK frequency set by spi_init_peripheral() [Hz]
uint32_t spi_get_baudrate_hz(SPI_t *spi) {

    uint32_t prescale = field_get(spi->SSPCPSR, SPI_SSPCPSR_CPSDVSR);
    uint32_t postdiv = field_get(spi->SSPCR0, SPI_SSPCR0_SCR) + 1;

    if (prescale == 0) return (0);
    return (CLK_PERI_frequency_hz / (prescale * postdiv));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
