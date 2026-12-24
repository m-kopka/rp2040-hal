
/*
 *  RP2040 I2C LL Driver
 *  Martin Kopka 2024
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/i2c.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define I2C_SCL_CNT_MIN     8       // minimum SCL high and low counts

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the I2C peripheral as a 7-bit address master (resets the block); the GPIOs are configured separately
// returns false if the baud rate cannot be generated from clk_sys (the peripheral is left in reset)
bool i2c_init_peripheral(const i2c_config_t *config) {

    I2C_t *i2c = config->instance;
    uint32_t f_sys_hz = CLK_SYS_frequency_hz;

    if ((i2c != I2C0) && (i2c != I2C1)) return (false);
    if ((config->baudrate_hz == 0) || (config->baudrate_hz > 1000000)) return (false);

    // SCL period in clk_sys cycles, 60 % low and 40 % high (the I2C specification requires a longer low than high time)
    uint32_t period = (f_sys_hz + config->baudrate_hz / 2) / config->baudrate_hz;
    uint32_t lcnt = period * 3 / 5;
    uint32_t hcnt = period - lcnt;

    if ((hcnt < I2C_SCL_CNT_MIN) || (lcnt < I2C_SCL_CNT_MIN) || (hcnt > I2C_SCL_CNT_Msk) || (lcnt > I2C_SCL_CNT_Msk)) return (false);

    // SDA hold time after the falling edge of SCL: 300 ns up to Fast-mode, 120 ns in Fast-mode Plus
    uint32_t sda_hold = (config->baudrate_hz < 1000000) ? ((f_sys_hz * 3) / 10000000 + 1) : ((f_sys_hz * 3) / 25000000 + 1);
    if (sda_hold > (lcnt - 2)) return (false);

    resets_reset_and_unreset_peripheral(i2c);

    i2c->ENABLE = 0;

    // master, 7-bit addresses, RESTART allowed, TX_EMPTY signals the end of the last transmission (not only an empty FIFO)
    // the fast mode timing registers are used for all baud rates
    i2c->CON = I2C_CON_SPEED_Val_FAST
             | I2C_CON_MASTER_MODE
             | I2C_CON_IC_SLAVE_DISABLE
             | I2C_CON_IC_RESTART_EN
             | I2C_CON_TX_EMPTY_CTRL;

    i2c->RX_TL = 0;     // RX_FULL with one byte in the RX FIFO
    i2c->TX_TL = 0;     // TX_EMPTY with an empty TX FIFO

    i2c->FS_SCL_HCNT = hcnt;                                            // SCL high period [clk_sys cycles]
    i2c->FS_SCL_LCNT = lcnt;                                            // SCL low period [clk_sys cycles]
    i2c->FS_SPKLEN = (lcnt < 16) ? 1 : (lcnt / 16);                     // spike suppression [clk_sys cycles]
    write_field(i2c->SDA_HOLD, sda_hold, I2C_SDA_HOLD_IC_SDA_TX_HOLD);  // SDA hold time [clk_sys cycles]

    i2c->DMA_CR = (config->dma_tx_enable ? I2C_DMA_CR_TDMAE : 0)
                | (config->dma_rx_enable ? I2C_DMA_CR_RDMAE : 0);

    i2c_enable(i2c);
    return (true);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
