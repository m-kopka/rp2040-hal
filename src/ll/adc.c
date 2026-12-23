
/*
 *  RP2040 ADC LL Driver
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/adc.h"
#include "ll/resets.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define ADC_CYCLES_PER_CONVERSION   96      // clk_adc cycles per conversion
#define ADC_DIV_INT_MAX             0xffff  // maximum integer part of the sample rate divider

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the ADC according to the configuration struct; clk_adc must be running (48 MHz nominal)
// continuous mode is only configured, start it with adc_start(); the interrupt is configured separately (adc_enable_irq())
// returns false if clk_adc is stopped, the configuration is invalid or the ADC does not become ready (the ADC is left disabled)
bool adc_init_peripheral(const adc_config_t *config) {

    uint32_t f_adc_hz = CLK_ADC_frequency_hz;
    if (f_adc_hz == 0) return (false);

    if ((config->channel > ADC_CHANNEL_TEMP) || (config->round_robin_mask > 0x1f)) return (false);
    if ((config->fifo_irq_threshold == 0) || (config->fifo_irq_threshold > ADC_FIFO_SIZE)) return (false);

    // sample rate divider (16.8 fixed point): a conversion starts every (1 + DIV) clk_adc cycles
    uint32_t div = 0;

    if ((config->mode == ADC_MODE_CONTINUOUS) && (config->sample_rate_hz != 0)) {

        uint32_t rate_hz = config->sample_rate_hz;
        if (rate_hz > (f_adc_hz / ADC_CYCLES_PER_CONVERSION)) return (false);       // faster than a conversion

        uint32_t div_int = (f_adc_hz / rate_hz) - 1;
        uint32_t div_frac = ((f_adc_hz % rate_hz) << 8) / rate_hz;
        if (div_int > ADC_DIV_INT_MAX) return (false);                              // too slow for the divider

        div = field_value(div_int, ADC_DIV_INT) | field_value(div_frac, ADC_DIV_FRAC);
    }

    resets_reset_and_unreset_block(RESETS_ADC);

    // power on the ADC (and the temperature sensor) and wait for the ADC to become ready
    ADC->CS = ADC_CS_EN | (config->temp_sensor_enable ? ADC_CS_TS_EN : 0);

    // 10000 polling loops take > 500 us at 133 MHz, the power-up takes a few clk_adc cycles
    if (!wait_while(bit_is_clear(ADC->CS, ADC_CS_READY), 10000)) {

        adc_disable();
        return (false);
    }

    ADC->DIV = div;

    ADC->FCS = field_value(config->fifo_irq_threshold, ADC_FCS_THRESH)
             | (config->fifo_dma_enable ? ADC_FCS_DREQ_EN : 0)
             | (config->fifo_error_bit  ? ADC_FCS_ERR : 0)
             | (config->fifo_8bit       ? ADC_FCS_SHIFT : 0)
             | (config->fifo_enable     ? ADC_FCS_EN : 0);

    // select the input channel and the round robin channels; continuous conversions start with adc_start()
    ADC->CS = ADC_CS_EN | (config->temp_sensor_enable ? ADC_CS_TS_EN : 0)
            | field_value(config->channel, ADC_CS_AINSEL)
            | field_value(config->round_robin_mask, ADC_CS_RROBIN);

    return (true);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
