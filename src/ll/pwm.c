
/*
 *  RP2040 PWM LL Driver
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/pwm.h"
#include "startup/irq_handlers.h"

#include <stddef.h>

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static void __default_irq_callback(uint8_t channel);

// wrap interrupt callbacks indexed by the channel; never NULL so the interrupt handler needs no check, kept in SRAM (.data) for fast access
static pwm_irq_callback_t irq_callbacks[PWM_CHANNEL_COUNT] = {[0 ... PWM_CHANNEL_COUNT - 1] = __default_irq_callback};

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static uint32_t __compute_divider(uint32_t frequency_hz, uint32_t top, bool phase_correct);
static bool __step_phase(uint8_t channel, uint32_t ticks, uint32_t step_bit);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// configures a PWM channel; the channel is disabled while it is configured and enabled at the end if config->enable is set
// returns false if the configuration is invalid or frequency_hz cannot be reached with the divider (the channel is not touched)
// CAUTION: call pwm_init_peripheral() once before configuring the channels
bool pwm_init_channel(const pwm_config_t *config) {

    if ((config->channel >= PWM_CHANNEL_COUNT) || (config->clock_mode > PWM_CLOCK_MODE_B_FALLING)) return (false);

    uint32_t divider = PWM_DIVIDER_MIN;
    if (config->frequency_hz != 0) divider = __compute_divider(config->frequency_hz, config->top, config->phase_correct);
    if (divider == 0) return (false);

    PWM_CH_t *ch = &PWM->CH[config->channel];

    ch->CSR = 0;    // disable while configuring
    ch->DIV = divider;
    ch->TOP = config->top;
    ch->CC  = field_value(config->compare_a, PWM_CC_A) | field_value(config->compare_b, PWM_CC_B);
    ch->CTR = config->count;

    ch->CSR = field_value(config->clock_mode, PWM_CSR_DIVMODE)
            | (config->invert_b      ? PWM_CSR_B_INV : 0)
            | (config->invert_a      ? PWM_CSR_A_INV : 0)
            | (config->phase_correct ? PWM_CSR_PH_CORRECT : 0)
            | (config->enable        ? PWM_CSR_EN : 0);

    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the divider for the PWM frequency with the current period (TOP) and phase-correct setting [Hz]
// returns false if the frequency cannot be reached with the divider (1.0 - 255.9375); the divider takes effect immediately
bool pwm_set_frequency(uint8_t channel, uint32_t frequency_hz) {

    uint32_t divider = __compute_divider(frequency_hz, PWM->CH[channel].TOP, bit_is_set(PWM->CH[channel].CSR, PWM_CSR_PH_CORRECT));
    if (divider == 0) return (false);

    PWM->CH[channel].DIV = divider;
    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the PWM frequency from clk_sys, the divider, the period (TOP) and the phase-correct setting [Hz]
uint32_t pwm_get_frequency_hz(uint8_t channel) {

    uint32_t period_counts = (PWM->CH[channel].TOP + 1) * (bit_is_set(PWM->CH[channel].CSR, PWM_CSR_PH_CORRECT) ? 2 : 1);
    uint32_t denominator = PWM->CH[channel].DIV * period_counts;    // period [clk_sys cycles * 16], up to 2^29
    if (denominator == 0) return (0);

    uint32_t f_sys_hz = CLK_SYS_frequency_hz;

    // f = clk_sys * 16 / denominator computed in two parts without overflowing 32 bits; for large denominators the remainder is negligible
    if (denominator >= (1u << 28)) return (f_sys_hz / (denominator >> 4));
    return ((f_sys_hz / denominator) * 16 + ((f_sys_hz % denominator) * 16) / denominator);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// advances the counter of a running channel by the specified number of counts (phase shift), one count per divider gap
// returns false if the channel is not running, the divider is 1.0 (the counter cannot count faster) or a step does not complete
bool pwm_advance_count_ticks(uint8_t channel, uint32_t ticks) {

    if (PWM->CH[channel].DIV <= PWM_DIVIDER_MIN) return (false);
    return (__step_phase(channel, ticks, PWM_CSR_PH_ADV));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// retards the counter of a running channel by the specified number of counts (phase shift), one count per counting pulse
// returns false if the channel is not running or a step does not complete (the counter is not counting, e.g. gated in B level mode)
bool pwm_retard_count_ticks(uint8_t channel, uint32_t ticks) {

    return (__step_phase(channel, ticks, PWM_CSR_PH_RET));
}

//---- INTERRUPT FUNCTIONS ---------------------------------------------------------------------------------------------------------------------------------------

// configures the wrap interrupt of a channel: disables it, registers its callback and enables PWM_WRAP_IRQn; if enable is true, it clears
// the pending wrap of the channel and enables its interrupt, otherwise call pwm_enable_irq() later
// the callback is called from PWM_WRAP_Handler with the channel number; one callback can be registered for several channels
// NULL registers a default callback that disables the interrupt of the channel
// CAUTION: the callbacks run in interrupt context at the PWM_WRAP_IRQn priority shared by all channels (set it with NVIC_SetPriority())
void pwm_config_irq(uint8_t channel, pwm_irq_callback_t callback, bool enable) {

    pwm_disable_irq(channel);

    irq_callbacks[channel] = (callback != NULL) ? callback : __default_irq_callback;
    __DMB();    // the callback must be stored before the interrupt can fire

    NVIC_EnableIRQ(PWM_WRAP_IRQn);

    if (enable) {

        pwm_acknowledge_irq(channel);
        pwm_enable_irq(channel);
    }
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// computes the divider (8.4 fixed point, rounded) for a PWM frequency; returns 0 if it is outside 1.0 - 255.9375
static uint32_t __compute_divider(uint32_t frequency_hz, uint32_t top, bool phase_correct) {

    uint32_t f_sys_hz = CLK_SYS_frequency_hz;
    uint32_t period_counts = (top + 1) * (phase_correct ? 2 : 1);

    if ((frequency_hz == 0) || (f_sys_hz == 0)) return (0);
    if ((f_sys_hz / frequency_hz / period_counts) > (PWM_DIVIDER_MAX >> 4)) return (0);     // too slow (also prevents the overflow below)

    // clk_sys cycles per PWM period * 16, then divided by the counts per period
    uint32_t cycles_x16 = (f_sys_hz / frequency_hz) * 16 + ((f_sys_hz % frequency_hz) * 16) / frequency_hz;
    uint32_t divider = (cycles_x16 + period_counts / 2) / period_counts;

    if ((divider < PWM_DIVIDER_MIN) || (divider > PWM_DIVIDER_MAX)) return (0);
    return (divider);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// inserts or deletes counting pulses one by one (PH_ADV or PH_RET), each step completes within one counting pulse
static bool __step_phase(uint8_t channel, uint32_t ticks, uint32_t step_bit) {

    if (!pwm_channel_is_enabled(channel)) return (false);

    for (uint32_t i = 0; i < ticks; i++) {

        set_bits_atomic(PWM->CH[channel].CSR, step_bit);

        // a counting pulse comes at least every 256 clk_sys cycles in free-running mode; 10000 polling loops take > 500 us at 133 MHz
        if (!wait_while(bit_is_set(PWM->CH[channel].CSR, step_bit), 10000)) return (false);
    }

    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// default callback of channels without a registered callback; disables the interrupt so it cannot fire forever
static void __default_irq_callback(uint8_t channel) {

    pwm_disable_irq(channel);
}

//---- IRQ HANDLERS ----------------------------------------------------------------------------------------------------------------------------------------------

// dispatches the pending wrap interrupts to the registered callbacks, lowest channel first
void SRAM_FUNC PWM_WRAP_Handler(void) {

    uint32_t status = PWM->INTS;
    PWM->INTR = status;     // clear all pending wraps before calling the callbacks, wraps during the callbacks are not lost

    while (status != 0) {

        // find the lowest pending channel by a binary search (Cortex-M0+ has no count trailing zeros instruction)
        uint32_t channel = 0;
        if ((status & 0x0f) == 0)               channel += 4;
        if (((status >> channel) & 0x03) == 0)  channel += 2;
        if (((status >> channel) & 0x01) == 0)  channel += 1;

        irq_callbacks[channel](channel);
        status &= ~(1u << channel);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
