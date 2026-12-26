#ifndef _LL_GPIO_H_
#define _LL_GPIO_H_

/*
 *  RP2040 GPIO LL driver
 *  Martin Kopka 2022
 *
 *  Takes ownership of resources:
 *  IRQ handlers: IO_BANK0_Handler (core 0 interrupts only), dispatches the GPIO events to callbacks registered with gpio_config_irq()
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/resets.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// GPIO functions
typedef enum {

    GPIO_FUNC_XIP  = 0x00,
    GPIO_FUNC_SPI  = 0x01,
    GPIO_FUNC_UART = 0x02,
    GPIO_FUNC_I2C  = 0x03,
    GPIO_FUNC_PWM  = 0x04,
    GPIO_FUNC_SIO  = 0x05,
    GPIO_FUNC_PIO0 = 0x06,
    GPIO_FUNC_PIO1 = 0x07,
    GPIO_FUNC_GPCK = 0x08,
    GPIO_FUNC_USB  = 0x09,
    GPIO_FUNC_NULL = 0x1f

} gpio_func_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// GPIO data directions
typedef enum {

    GPIO_DIR_INPUT  = 0,
    GPIO_DIR_OUTPUT = 1

} gpio_dir_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// GPIO pull up/down resistor options
typedef enum {

    GPIO_NO_PULL  = 0,                      // no pull resistor
    GPIO_PULLDOWN = PADS_BANK0_GPIO_PDE,    // pull-down enabled
    GPIO_PULLUP   = PADS_BANK0_GPIO_PUE     // pull-up enabled

} gpio_pull_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// GPIO interrupt events, can be ORed together
typedef enum {

    GPIO_IRQ_LEVEL_LOW  = 0x1,  // Level Low: the GPIO pin is a logical 0
    GPIO_IRQ_LEVEL_HIGH = 0x2,  // Level High: the GPIO pin is a logical 1
    GPIO_IRQ_EDGE_LOW   = 0x4,  // Edge Low: the GPIO has transitioned from a logical 1 to a logical 0
    GPIO_IRQ_EDGE_HIGH  = 0x8,  // Edge High: the GPIO has transitioned from a logical 0 to a logical 1
    GPIO_IRQ_ALL_EVENTS = 0xf

} gpio_irq_event_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define GPIO_COUNT  IO_BANK0_GPIO_COUNT     // number of user GPIOs (GPIO0 - GPIO29)

// GPIO output levels
#define LOW     0
#define HIGH    1

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// GPIO interrupt callback, receives the GPIO number and its pending events (gpio_irq_event_t ORed together)
typedef void (*gpio_irq_callback_t)(uint8_t gpio, uint32_t events);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// initializes the GPIOs
static inline void gpio_init_peripheral(void) {

    resets_reset_and_unreset_block(RESETS_IO_BANK0 | RESETS_PADS_BANK0);

    SIO->GPIO_OE_CLR  = 0xffffffff;
    SIO->GPIO_OUT_CLR = 0xffffffff;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets GPIO function
static inline void gpio_set_function(uint8_t gpio, gpio_func_t function) {

    write_field(IO_BANK0->GPIO[gpio].CTRL, function, IO_BANK0_GPIO_CTRL_FUNCSEL);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets GPIO function to SIO and configures the specified data direction
static inline void gpio_set_dir(uint8_t gpio, gpio_dir_t dir) {

    gpio_set_function(gpio, GPIO_FUNC_SIO);

    if (dir == GPIO_DIR_OUTPUT) SIO->GPIO_OE_SET = (1u << gpio);
    else                        SIO->GPIO_OE_CLR = (1u << gpio);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets GPIO pullup/pulldown resistor
static inline void gpio_set_pull(uint8_t gpio, gpio_pull_t pull) {

    write_masked_atomic(PADS_BANK0->GPIO[gpio], pull, (PADS_BANK0_GPIO_PUE | PADS_BANK0_GPIO_PDE));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets GPIO output to HIGH or LOW
static inline void gpio_write(uint8_t gpio, bool state) {

    if (state) SIO->GPIO_OUT_SET = (1u << gpio);
    else       SIO->GPIO_OUT_CLR = (1u << gpio);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// toggles GPIO output
static inline void gpio_toggle(uint8_t gpio) {

    SIO->GPIO_OUT_XOR = (1u << gpio);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// reads GPIO input
static inline bool gpio_read(uint8_t gpio) {

    return ((SIO->GPIO_IN >> gpio) & 1);
}

//---- INTERRUPT FUNCTIONS ---------------------------------------------------------------------------------------------------------------------------------------

// clears the pending edge events of the GPIO (level events follow the pin and cannot be cleared)
static inline void gpio_acknowledge_irq(uint8_t gpio) {

    IO_BANK0->INTR[gpio >> 3] = GPIO_IRQ_ALL_EVENTS << ((gpio & 7) << 2);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// configures the GPIO interrupt: disables all its events, registers its callback and enables IO_BANK0_IRQn; if enable is true, it clears the pending
// events of the GPIO and enables its interrupt for the specified events (gpio_irq_event_t ORed together), otherwise call gpio_enable_irq() later
// the callback is called from IO_BANK0_Handler with the GPIO number and the pending events; one callback can be registered for several GPIOs
// the edge events are cleared before the callback is called; a level event fires again until the callback removes its cause or disables it
// configuring another callback for the same GPIO replaces the previous one; NULL registers a default callback that disables the GPIO interrupt
// CAUTION: the callbacks run in interrupt context at the IO_BANK0_IRQn priority shared by all GPIOs (set it with NVIC_SetPriority())
void gpio_config_irq(uint8_t gpio, uint32_t events, gpio_irq_callback_t callback, bool enable);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the GPIO interrupt for the specified events (gpio_irq_event_t ORed together); the callback must be registered with gpio_config_irq() first
// events latched while the interrupt was disabled fire immediately, clear them with gpio_acknowledge_irq() first if they are not wanted
static inline void gpio_enable_irq(uint8_t gpio, uint32_t events) {

    set_bits_atomic(IO_BANK0->PROC0.INTE[gpio >> 3], (events & GPIO_IRQ_ALL_EVENTS) << ((gpio & 7) << 2));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the GPIO interrupt for the specified events (gpio_irq_event_t ORed together)
static inline void gpio_disable_irq(uint8_t gpio, uint32_t events) {

    clear_bits_atomic(IO_BANK0->PROC0.INTE[gpio >> 3], (events & GPIO_IRQ_ALL_EVENTS) << ((gpio & 7) << 2));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_GPIO_H_ */
