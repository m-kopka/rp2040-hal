
/*
 *  RP2040 GPIO LL driver
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/gpio.h"
#include "startup/irq_handlers.h"

#include <stddef.h>

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static void __default_irq_callback(uint8_t gpio, uint32_t events);

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

// interrupt callbacks indexed by the GPIO number; never NULL so the interrupt handler needs no check, kept in SRAM (.data) for fast access
static gpio_irq_callback_t irq_callbacks[GPIO_COUNT] = {[0 ... GPIO_COUNT - 1] = __default_irq_callback};

//---- INTERRUPT FUNCTIONS ---------------------------------------------------------------------------------------------------------------------------------------

// configures the GPIO interrupt: disables all its events, registers its callback and enables IO_BANK0_IRQn; if enable is true, it clears the pending
// events of the GPIO and enables its interrupt for the specified events (gpio_irq_event_t ORed together), otherwise call gpio_enable_irq() later
// the callback is called from IO_BANK0_Handler with the GPIO number and the pending events; one callback can be registered for several GPIOs
// the edge events are cleared before the callback is called; a level event fires again until the callback removes its cause or disables it
// configuring another callback for the same GPIO replaces the previous one; NULL registers a default callback that disables the GPIO interrupt
// CAUTION: the callbacks run in interrupt context at the IO_BANK0_IRQn priority shared by all GPIOs (set it with NVIC_SetPriority())
void gpio_config_irq(uint8_t gpio, uint32_t events, gpio_irq_callback_t callback, bool enable) {

    gpio_disable_irq(gpio, GPIO_IRQ_ALL_EVENTS);

    irq_callbacks[gpio] = (callback != NULL) ? callback : __default_irq_callback;
    __DMB();    // the callback must be stored before the interrupt can fire

    NVIC_EnableIRQ(IO_BANK0_IRQn);

    if (enable) {

        gpio_acknowledge_irq(gpio);
        gpio_enable_irq(gpio, events);
    }
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// default callback of GPIOs without a registered callback; disables the interrupt so a level event cannot fire forever
static void __default_irq_callback(uint8_t gpio, uint32_t events) {

    gpio_disable_irq(gpio, events);
}

//---- IRQ HANDLERS ----------------------------------------------------------------------------------------------------------------------------------------------

// dispatches the pending GPIO events of core 0 to the registered callbacks, lowest GPIO number first
void SRAM_FUNC IO_BANK0_Handler(void) {

    // 4 status registers, 8 GPIOs per register, 4 event bits per GPIO
    for (uint32_t reg = 0; reg < 4; reg++) {

        uint32_t status = IO_BANK0->PROC0.INTS[reg];
        if (status == 0) continue;

        // clear the pending edge events of the whole register before calling the callbacks, edges arriving during the callbacks are not lost
        // (writing the level bits has no effect)
        IO_BANK0->INTR[reg] = status;

        do {

            // find the lowest pending GPIO by a binary search over the 4-bit groups (Cortex-M0+ has no count trailing zeros instruction)
            uint32_t shift = 0;
            if ((status & 0x0000ffff) == 0)        shift += 16;
            if (((status >> shift) & 0x00ff) == 0) shift += 8;
            if (((status >> shift) & 0x000f) == 0) shift += 4;

            uint32_t gpio = (reg << 3) + (shift >> 2);
            irq_callbacks[gpio](gpio, (status >> shift) & GPIO_IRQ_ALL_EVENTS);

            status &= ~(GPIO_IRQ_ALL_EVENTS << shift);

        } while (status != 0);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
