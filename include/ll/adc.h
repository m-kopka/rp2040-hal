#ifndef _LL_ADC_H_
#define _LL_ADC_H_

/*
 *  RP2040 ADC LL Driver
 *  Martin Kopka 2022
 *
 *  12-bit SAR ADC, 96 clk_adc cycles per conversion (500 ksps at 48 MHz), 4 inputs on GPIO26 - GPIO29 and an internal temperature sensor.
 *  Conversions are started by software (single mode) or run continuously at a set rate, on one channel or cycling through several (round robin).
 *  Results can be written to an 8-entry FIFO, read by software, by the FIFO interrupt or by DMA (DMA_TREQ_ADC).
 *
 *  RP2040-E11: the DNL peaks at the codes 512, 1536, 2560 and 3584, the ENOB is 8.7 bits (not fixed on any revision)
 *  RP2040-E6: the digital inputs of GPIO26 - GPIO29 are enabled after reset on B0 / B1, adc_gpio_init() disables them
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/clocks.h"
#include "ll/gpio.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// ADC input channels
typedef enum {

    ADC_CHANNEL_0       = 0,    // GPIO26
    ADC_CHANNEL_1       = 1,    // GPIO27
    ADC_CHANNEL_2       = 2,    // GPIO28
    ADC_CHANNEL_3       = 3,    // GPIO29
    ADC_CHANNEL_TEMP    = 4     // internal temperature sensor

} adc_channel_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// ADC conversion modes
typedef enum {

    ADC_MODE_SINGLE     = 0,    // one conversion per software request (adc_read())
    ADC_MODE_CONTINUOUS = 1     // conversions at sample_rate_hz between adc_start() and adc_stop()

} adc_mode_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define ADC_RESOLUTION_BITS     12          // ADC resolution
#define ADC_FIRST_GPIO          26          // GPIO of ADC_CHANNEL_0, the channels 0 - 3 are on consecutive GPIOs
#define ADC_FIFO_SIZE           8           // number of FIFO entries
#define ADC_RESULT_ERROR        0xffff      // returned by adc_read() on a conversion error or timeout (results are 12-bit)
#define ADC_FIFO_ERROR          _BIT(15)    // set in a FIFO sample on a conversion error (if fifo_error_bit is enabled)

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// ADC configuration, initialize with adc_config_struct_reset() and change the required fields
typedef struct {

    adc_mode_t mode;                // single (software requested) or continuous conversions
    adc_channel_t channel;          // input channel; the first channel in round robin
    uint8_t round_robin_mask;       // channels to cycle through after each conversion (bit n = channel n), 0 = convert only channel
    uint32_t sample_rate_hz;        // continuous mode: conversion rate (733 Hz - 500 kHz at 48 MHz clk_adc), 0 = back-to-back [Hz]
    bool fifo_enable;               // write each result to the FIFO
    bool fifo_dma_enable;           // assert DMA requests (DMA_TREQ_ADC) while the FIFO holds data
    bool fifo_8bit;                 // right-shift the FIFO results to 8 bits (for DMA to byte buffers)
    bool fifo_error_bit;            // set ADC_FIFO_ERROR in the FIFO samples with a conversion error
    uint8_t fifo_irq_threshold;     // FIFO level (1 - 8) that asserts the FIFO interrupt
    bool temp_sensor_enable;        // power on the temperature sensor (needed for ADC_CHANNEL_TEMP)

} adc_config_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// sets the configuration struct to defaults: single mode on ADC_CHANNEL_0, no round robin, FIFO disabled, temperature sensor off
static inline void adc_config_struct_reset(adc_config_t *config) {

    config->mode = ADC_MODE_SINGLE;
    config->channel = ADC_CHANNEL_0;
    config->round_robin_mask = 0;
    config->sample_rate_hz = 0;
    config->fifo_enable = false;
    config->fifo_dma_enable = false;
    config->fifo_8bit = false;
    config->fifo_error_bit = false;
    config->fifo_irq_threshold = 1;
    config->temp_sensor_enable = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// configures the GPIO of an ADC input channel (0 - 3) for analog use: no function, no pulls, digital input disabled (RP2040-E6)
static inline void adc_gpio_init(adc_channel_t channel) {

    if (channel > ADC_CHANNEL_3) return;

    uint8_t gpio = ADC_FIRST_GPIO + channel;

    gpio_set_function(gpio, GPIO_FUNC_NULL);
    gpio_set_pull(gpio, GPIO_NO_PULL);
    clear_bits_atomic(PADS_BANK0->GPIO[gpio], PADS_BANK0_GPIO_IE);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// initializes the ADC according to the configuration struct; clk_adc must be running (48 MHz nominal)
// continuous mode is only configured, start it with adc_start(); the interrupt is configured separately (adc_enable_irq())
// returns false if clk_adc is stopped, the configuration is invalid or the ADC does not become ready (the ADC is left disabled)
bool adc_init_peripheral(const adc_config_t *config);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// powers down the ADC and the temperature sensor
static inline void adc_disable(void) {

    clear_bits_atomic(ADC->CS, ADC_CS_START_MANY | ADC_CS_TS_EN | ADC_CS_EN);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// single mode: converts the channel, waits for the result (2 us at 48 MHz) and returns it [LSB]
// returns ADC_RESULT_ERROR on a conversion error or if the conversion does not finish (clk_adc stopped)
static inline uint16_t adc_read(adc_channel_t channel) {

    write_field_atomic(ADC->CS, channel, ADC_CS_AINSEL);
    set_bits_atomic(ADC->CS, ADC_CS_START_ONCE);

    // 10000 polling loops take > 500 us at 133 MHz, the conversion takes 2 us at 48 MHz clk_adc
    if (!wait_while(bit_is_clear(ADC->CS, ADC_CS_READY), 10000)) return (ADC_RESULT_ERROR);
    if (bit_is_set(ADC->CS, ADC_CS_ERR)) return (ADC_RESULT_ERROR);

    return (ADC->RESULT);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// continuous mode: starts the conversions
static inline void adc_start(void) {

    set_bits_atomic(ADC->CS, ADC_CS_START_MANY);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// continuous mode: stops the conversions and waits for the conversion in progress to finish
// the FIFO keeps the remaining samples, drain it with adc_fifo_drain() before restarting if they are not wanted
static inline void adc_stop(void) {

    clear_bits_atomic(ADC->CS, ADC_CS_START_MANY);

    // 10000 polling loops take > 500 us at 133 MHz, a conversion takes 2 us at 48 MHz clk_adc
    wait_while(bit_is_clear(ADC->CS, ADC_CS_READY), 10000);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if a conversion encountered an error since the last adc_clear_error()
static inline bool adc_get_error(void) {return (bit_is_set(ADC->CS, ADC_CS_ERRSTICKY) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the sticky conversion error flag
static inline void adc_clear_error(void) {set_bits_atomic(ADC->CS, ADC_CS_ERRSTICKY);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// converts a temperature sensor result to temperature [m°C]; vref_mv is the ADC reference voltage [mV]
// T = 27 - (V - 0.706) / 0.001721 (datasheet typical values); 1 mV of Vref error moves the result by ~0.6 °C
static inline int32_t adc_temp_sensor_lsb_to_mc(uint16_t result_lsb, uint32_t vref_mv) {

    int32_t sensor_uv = (int32_t)((result_lsb * vref_mv * 125) >> 9);     // result * vref / 4096 [uV], 1000 / 4096 = 125 / 512
    int32_t delta_uv = sensor_uv - 706000;

    // delta * 1000 / 1721 split into two parts to stay within 32 bits
    return (27000 - (delta_uv / 1721) * 1000 - ((delta_uv % 1721) * 1000) / 1721);
}

//---- FIFO FUNCTIONS --------------------------------------------------------------------------------------------------------------------------------------------

// returns the number of samples in the FIFO
static inline uint8_t adc_fifo_get_level(void) {return (field_get(ADC->FCS, ADC_FCS_LEVEL));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the FIFO is empty
static inline bool adc_fifo_is_empty(void) {return (bit_is_set(ADC->FCS, ADC_FCS_EMPTY) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads a sample from the FIFO (including ADC_FIFO_ERROR if fifo_error_bit is enabled) [LSB]
static inline uint16_t adc_fifo_read(void) {return (ADC->FIFO);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// discards all samples in the FIFO
static inline void adc_fifo_drain(void) {

    for (int i = 0; (i < ADC_FIFO_SIZE) && !adc_fifo_is_empty(); i++) (void)ADC->FIFO;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if a sample was lost because the FIFO was full, or the FIFO was read while empty, since the last adc_fifo_clear_errors()
static inline bool adc_fifo_get_errors(void) {return (bit_is_set(ADC->FCS, ADC_FCS_OVER | ADC_FCS_UNDER) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the FIFO overflow and underflow flags
static inline void adc_fifo_clear_errors(void) {set_bits_atomic(ADC->FCS, ADC_FCS_OVER | ADC_FCS_UNDER);}

//---- INTERRUPT FUNCTIONS ---------------------------------------------------------------------------------------------------------------------------------------

// enables the FIFO interrupt (ADC_FIFO_IRQn), asserted while the FIFO level is at or above fifo_irq_threshold; the handler must read the FIFO
static inline void adc_enable_irq(void) {

    set_bits_atomic(ADC->INTE, ADC_INT_FIFO);
    NVIC_EnableIRQ(ADC_FIFO_IRQn);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the FIFO interrupt (ADC_FIFO_IRQn)
static inline void adc_disable_irq(void) {

    NVIC_DisableIRQ(ADC_FIFO_IRQn);
    clear_bits_atomic(ADC->INTE, ADC_INT_FIFO);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_ADC_H_ */
