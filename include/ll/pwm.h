#ifndef _LL_PWM_H_
#define _LL_PWM_H_

/*
 *  RP2040 PWM LL Driver
 *  Martin Kopka 2022
 *
 *  8 channels (slices in the datasheet) with 16-bit counters, two outputs (A, B) each; channel n outputs on GPIO 2n (A) and 2n + 1 (B) and GPIO 16 + 2n, 17 + 2n.
 *  period = (TOP + 1) * (phase_correct + 1) * divider [clk_sys cycles], divider 1.0 - 255.9375 (8.4 fixed point).
 *  TOP and the compare values are double-buffered and take effect at the next wrap; counter, divider and enable take effect immediately.
 *  An output is high while count < compare; 100 % duty needs compare = TOP + 1, so TOP = 0xfffe is the largest period with full duty range.
 *  The wrap of every channel also requests DMA transfers (DMA_TREQ_PWM_WRAPx), there is nothing to enable in the PWM.
 *  pwm_init_peripheral() resets the whole PWM block (all channels) and must be called once before configuring the channels with pwm_init_channel();
 *  the channel functions never touch the reset.
 *
 *  Takes ownership of resources:
 *  IRQ handlers: PWM_WRAP_Handler, dispatches the wrap interrupts to callbacks registered with pwm_config_irq()
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/clocks.h"
#include "ll/resets.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// PWM channel outputs
typedef enum {

    PWM_OUTPUT_A = 0,
    PWM_OUTPUT_B = 1

} pwm_output_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM counter clock modes
typedef enum {

    PWM_CLOCK_MODE_FREE_RUNNING = 0,    // counts at clk_sys / divider
    PWM_CLOCK_MODE_B_LEVEL      = 1,    // counts at clk_sys / divider while the B pin is high (B is an input)
    PWM_CLOCK_MODE_B_RISING     = 2,    // counts the rising edges of the B pin, divided by the divider (B is an input)
    PWM_CLOCK_MODE_B_FALLING    = 3     // counts the falling edges of the B pin, divided by the divider (B is an input)

} pwm_clock_mode_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define PWM_CHANNEL_COUNT   PWM_CH_COUNT    // number of PWM channels
#define PWM_DIVIDER_MIN     16              // divider 1.0 (8.4 fixed point)
#define PWM_DIVIDER_MAX     4095            // divider 255.9375 (8.4 fixed point)

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// PWM channel configuration, initialize with pwm_config_struct_reset() and change the required fields
typedef struct {

    uint8_t channel;                // channel (0 - 7)
    pwm_clock_mode_t clock_mode;    // counter clock source
    uint16_t top;                   // period - 1, the counter wraps after TOP [counts]
    uint32_t frequency_hz;          // PWM frequency the divider is computed for, 0 = divider 1.0 (also for counting B edges 1:1) [Hz]
    bool phase_correct;             // count up and down (centre-aligned outputs, half the frequency of the same TOP and divider)
    bool invert_a;                  // invert output A
    bool invert_b;                  // invert output B
    uint16_t compare_a;             // initial compare value of output A [counts]
    uint16_t compare_b;             // initial compare value of output B [counts]
    uint16_t count;                 // initial counter value, for phase offsets between channels [counts]
    bool enable;                    // enable the channel at the end of pwm_init_channel()

} pwm_config_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM wrap interrupt callback, receives the channel number
typedef void (*pwm_irq_callback_t)(uint8_t channel);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// returns the PWM channel connected to the GPIO
static inline uint8_t pwm_gpio_to_channel(uint8_t gpio) {return ((gpio >> 1) & 7);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the output (A or B) of the PWM channel connected to the GPIO
static inline pwm_output_t pwm_gpio_to_output(uint8_t gpio) {return ((pwm_output_t)(gpio & 1));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets the PWM block (all channels stopped, registers at their defaults) and brings it out of reset; call it once before pwm_init_channel()
static inline void pwm_init_peripheral(void) {

    resets_reset_and_unreset_block(RESETS_PWM);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// puts the PWM block into reset (all channels)
static inline void pwm_deinit_peripheral(void) {

    resets_reset_block(RESETS_PWM);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the configuration struct to defaults: free-running, TOP = 0xfffe (0 - 100 % duty), divider 1.0, outputs low, not enabled
static inline void pwm_config_struct_reset(uint8_t channel, pwm_config_t *config) {

    config->channel = channel;
    config->clock_mode = PWM_CLOCK_MODE_FREE_RUNNING;
    config->top = 0xfffe;
    config->frequency_hz = 0;
    config->phase_correct = false;
    config->invert_a = false;
    config->invert_b = false;
    config->compare_a = 0;
    config->compare_b = 0;
    config->count = 0;
    config->enable = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// configures a PWM channel; the channel is disabled while it is configured and enabled at the end if config->enable is set
// returns false if the configuration is invalid or frequency_hz cannot be reached with the divider (the channel is not touched)
// CAUTION: call pwm_init_peripheral() once before configuring the channels
bool pwm_init_channel(const pwm_config_t *config);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables (starts) the channel
static inline void pwm_enable_channel(uint8_t channel) {set_bits_atomic(PWM->CH[channel].CSR, PWM_CSR_EN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables (stops) the channel, the counter and the outputs keep their state
static inline void pwm_disable_channel(uint8_t channel) {clear_bits_atomic(PWM->CH[channel].CSR, PWM_CSR_EN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the channel is enabled
static inline bool pwm_channel_is_enabled(uint8_t channel) {return (bit_is_set(PWM->CH[channel].CSR, PWM_CSR_EN) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables several channels in the same clock cycle (bit n = channel n); set their counts first for defined phase offsets
static inline void pwm_enable_channels(uint32_t channel_mask) {set_bits_atomic(PWM->EN, channel_mask);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables several channels in the same clock cycle (bit n = channel n)
static inline void pwm_disable_channels(uint32_t channel_mask) {clear_bits_atomic(PWM->EN, channel_mask);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the enabled channels (bit n = channel n)
static inline uint32_t pwm_get_enabled_channels(void) {return (PWM->EN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the period: the counter counts from 0 to TOP and wraps; double-buffered, takes effect at the next wrap [counts]
static inline void pwm_set_period(uint8_t channel, uint16_t top) {PWM->CH[channel].TOP = top;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the period (TOP) [counts]
static inline uint16_t pwm_get_period(uint8_t channel) {return ((uint16_t)PWM->CH[channel].TOP);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the compare value of an output (high while count < compare, TOP + 1 = 100 %); double-buffered, takes effect at the next wrap [counts]
static inline void pwm_set_compare_value(uint8_t channel, pwm_output_t output, uint16_t value) {

    // the APB does not support 16-bit writes, the other output is preserved by an atomic masked write
    if (output == PWM_OUTPUT_A) write_masked_atomic(PWM->CH[channel].CC, field_value(value, PWM_CC_A), PWM_CC_A_Msk);
    else                        write_masked_atomic(PWM->CH[channel].CC, field_value(value, PWM_CC_B), PWM_CC_B_Msk);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the compare values of both outputs in one write, they take effect at the same wrap [counts]
static inline void pwm_set_compare_values(uint8_t channel, uint16_t value_a, uint16_t value_b) {

    PWM->CH[channel].CC = field_value(value_a, PWM_CC_A) | field_value(value_b, PWM_CC_B);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the compare value of an output [counts]
static inline uint16_t pwm_get_compare_value(uint8_t channel, pwm_output_t output) {

    if (output == PWM_OUTPUT_A) return (field_get(PWM->CH[channel].CC, PWM_CC_A));
    else                        return (field_get(PWM->CH[channel].CC, PWM_CC_B));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the counter; takes effect immediately [counts]
static inline void pwm_set_count(uint8_t channel, uint16_t count) {PWM->CH[channel].CTR = count;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the counter [counts]
static inline uint16_t pwm_get_count(uint8_t channel) {return ((uint16_t)PWM->CH[channel].CTR);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the divider, 8.4 fixed point (16 = 1.0, 4095 = 255.9375); takes effect immediately
static inline void pwm_set_divider(uint8_t channel, uint16_t divider) {PWM->CH[channel].DIV = divider & (PWM_DIV_INT_Msk | PWM_DIV_FRAC_Msk);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the divider, 8.4 fixed point (16 = 1.0)
static inline uint16_t pwm_get_divider(uint8_t channel) {return ((uint16_t)PWM->CH[channel].DIV);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the divider for the PWM frequency with the current period (TOP) and phase-correct setting [Hz]
// returns false if the frequency cannot be reached with the divider (1.0 - 255.9375); the divider takes effect immediately
bool pwm_set_frequency(uint8_t channel, uint32_t frequency_hz);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the PWM frequency from clk_sys, the divider, the period (TOP) and the phase-correct setting [Hz]
uint32_t pwm_get_frequency_hz(uint8_t channel);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// advances the counter of a running channel by the specified number of counts (phase shift), one count per divider gap
// returns false if the channel is not running, the divider is 1.0 (the counter cannot count faster) or a step does not complete
bool pwm_advance_count_ticks(uint8_t channel, uint32_t ticks);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// retards the counter of a running channel by the specified number of counts (phase shift), one count per counting pulse
// returns false if the channel is not running or a step does not complete (the counter is not counting, e.g. gated in B level mode)
bool pwm_retard_count_ticks(uint8_t channel, uint32_t ticks);

//---- INTERRUPT FUNCTIONS ---------------------------------------------------------------------------------------------------------------------------------------

// clears the pending wrap interrupt of the channel
static inline void pwm_acknowledge_irq(uint8_t channel) {PWM->INTR = (1u << channel);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// configures the wrap interrupt of a channel: disables it, registers its callback and enables PWM_WRAP_IRQn; if enable is true, it clears
// the pending wrap of the channel and enables its interrupt, otherwise call pwm_enable_irq() later
// the callback is called from PWM_WRAP_Handler with the channel number; one callback can be registered for several channels
// NULL registers a default callback that disables the interrupt of the channel
// CAUTION: the callbacks run in interrupt context at the PWM_WRAP_IRQn priority shared by all channels (set it with NVIC_SetPriority())
void pwm_config_irq(uint8_t channel, pwm_irq_callback_t callback, bool enable);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the wrap interrupt of the channel; the callback must be registered with pwm_config_irq() first
static inline void pwm_enable_irq(uint8_t channel) {set_bits_atomic(PWM->INTE, 1u << channel);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the wrap interrupt of the channel
static inline void pwm_disable_irq(uint8_t channel) {clear_bits_atomic(PWM->INTE, 1u << channel);}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_PWM_H_ */
