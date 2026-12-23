#ifndef _LL_DMA_H_
#define _LL_DMA_H_

/*
 *  RP2040 DMA LL driver
 *  Martin Kopka 2026
 *
 *  12 channels, each with read and write addresses, a transfer count and a control register; transfers are paced by a data request (DREQ).
 *  Writing a trigger alias (READ_ADDR, WRITE_ADDR or TRANS_COUNT with trigger = true) or dma_trigger_channel() starts a transfer sequence,
 *  the other writes only configure; a channel can also be started by the end of another channel's sequence (chain_to).
 *  dma_init_peripheral() resets the whole DMA block and must be called once before configuring the channels with dma_init_channel();
 *  the channel functions never touch the reset.
 *  Channels can be claimed at runtime and reserved at compile time through generic_drivers/dma_allocator.h.
 *
 *  Interrupts: IRQ_0 (DMA0_IRQn) is left to the application (dma_x_irq0() functions, DMA0_Handler defined by the application),
 *  IRQ_1 (DMA1_IRQn) is dispatched to per-channel callbacks (dma_config_irq()).
 *
 *  Takes ownership of resources:
 *  IRQ handlers: DMA1_Handler
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include "ll/resets.h"

#include <stddef.h>

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// DMA channels
typedef enum {

    DMA_CH0     = 0,
    DMA_CH1     = 1,
    DMA_CH2     = 2,
    DMA_CH3     = 3,
    DMA_CH4     = 4,
    DMA_CH5     = 5,
    DMA_CH6     = 6,
    DMA_CH7     = 7,
    DMA_CH8     = 8,
    DMA_CH9     = 9,
    DMA_CH10    = 10,
    DMA_CH11    = 11,
    DMA_CH_NONE = 0xff      // no channel (e.g. no free channel to claim)

} dma_channel_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// DMA transfer request signal selection
typedef enum {

    DMA_TREQ_PIO0_TX0   = 0,
    DMA_TREQ_PIO0_TX1   = 1,
    DMA_TREQ_PIO0_TX2   = 2,
    DMA_TREQ_PIO0_TX3   = 3,
    DMA_TREQ_PIO0_RX0   = 4,
    DMA_TREQ_PIO0_RX1   = 5,
    DMA_TREQ_PIO0_RX2   = 6,
    DMA_TREQ_PIO0_RX3   = 7,
    DMA_TREQ_PIO1_TX0   = 8,
    DMA_TREQ_PIO1_TX1   = 9,
    DMA_TREQ_PIO1_TX2   = 10,
    DMA_TREQ_PIO1_TX3   = 11,
    DMA_TREQ_PIO1_RX0   = 12,
    DMA_TREQ_PIO1_RX1   = 13,
    DMA_TREQ_PIO1_RX2   = 14,
    DMA_TREQ_PIO1_RX3   = 15,
    DMA_TREQ_SPI0_TX    = 16,
    DMA_TREQ_SPI0_RX    = 17,
    DMA_TREQ_SPI1_TX    = 18,
    DMA_TREQ_SPI1_RX    = 19,
    DMA_TREQ_UART0_TX   = 20,
    DMA_TREQ_UART0_RX   = 21,
    DMA_TREQ_UART1_TX   = 22,
    DMA_TREQ_UART1_RX   = 23,
    DMA_TREQ_PWM_WRAP0  = 24,
    DMA_TREQ_PWM_WRAP1  = 25,
    DMA_TREQ_PWM_WRAP2  = 26,
    DMA_TREQ_PWM_WRAP3  = 27,
    DMA_TREQ_PWM_WRAP4  = 28,
    DMA_TREQ_PWM_WRAP5  = 29,
    DMA_TREQ_PWM_WRAP6  = 30,
    DMA_TREQ_PWM_WRAP7  = 31,
    DMA_TREQ_I2C0_TX    = 32,
    DMA_TREQ_I2C0_RX    = 33,
    DMA_TREQ_I2C1_TX    = 34,
    DMA_TREQ_I2C1_RX    = 35,
    DMA_TREQ_ADC        = 36,
    DMA_TREQ_XIP_STREAM = 37,
    DMA_TREQ_XIP_SSITX  = 38,
    DMA_TREQ_XIP_SSIRX  = 39,
    DMA_TREQ_TIMER0     = 0x3b,
    DMA_TREQ_TIMER1     = 0x3c,
    DMA_TREQ_TIMER2     = 0x3d,
    DMA_TREQ_TIMER3     = 0x3e,
    DMA_TREQ_PERMANENT  = 0x3f

} dma_transfer_request_signal_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// DMA data size selection
typedef enum {

    DMA_SIZE_8BIT   = 0,
    DMA_SIZE_16BIT  = 1,
    DMA_SIZE_32BIT  = 2

} dma_data_size_t;

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define DMA_CHANNEL_COUNT       12                                  // number of DMA channels
#define DMA_ALL_CHANNELS_MASK   ((1u << DMA_CHANNEL_COUNT) - 1)     // all channels
#define DMA_CH_MASK(channel)    (1u << (channel))                   // bit of a channel in the channel masks (interrupts, triggers, reservations)

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// DMA channel configuration, initialize with dma_config_struct_reset() and change the required fields
typedef struct {

    dma_channel_t channel;                                      // channel to configure
    const volatile void *read_address;                          // initial read address
    volatile void *write_address;                               // initial write address
    uint32_t transfer_count;                                    // number of transfers in a sequence [transfers]
    bool sniff_enable;                                          // enable sniffing
    bool byte_swap;                                             // enable byte swapping
    bool quiet_irq;                                             // enable quiet IRQ (completion interrupt only on a null trigger)
    dma_transfer_request_signal_t transfer_request_signal;      // transfer request signal selection
    dma_channel_t chain_to;                                     // channel started at the end of the sequence, the channel itself = no chaining
    bool ring_is_at_write_address;                              // wrap write address instead of read address
    uint8_t ring_size;                                          // address wrap at 2^ring_size bytes (1 - 15), 0 = no wrap
    bool increment_write_address;                               // increment write address after each transfer
    bool increment_read_address;                                // increment read address after each transfer
    dma_data_size_t data_size;                                  // data size (8, 16, 32 bit)
    bool high_priority;                                         // high priority channel
    bool enable;                                                // enable channel
    bool trigger;                                               // start the transfer sequence at the end of dma_init_channel()

} dma_config_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// DMA IRQ_1 completion callback, receives the channel number
typedef void (*dma_irq_callback_t)(dma_channel_t channel);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// resets the DMA block (all channels stopped, registers at their defaults) and brings it out of reset; call it once before dma_init_channel()
static inline void dma_init_peripheral(void) {

    resets_reset_and_unreset_block(RESETS_DMA);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// puts the DMA block into reset (all channels)
static inline void dma_deinit_peripheral(void) {

    resets_reset_block(RESETS_DMA);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the configuration struct to defaults: 32-bit permanent requests without address increments, no chaining, not enabled, not triggered
static inline void dma_config_struct_reset(dma_channel_t channel, dma_config_t *config) {

    config->channel = channel;
    config->read_address = NULL;
    config->write_address = NULL;
    config->transfer_count = 0;
    config->sniff_enable = false;
    config->byte_swap = false;
    config->quiet_irq = false;
    config->transfer_request_signal = DMA_TREQ_PERMANENT;
    config->chain_to = channel;
    config->ring_is_at_write_address = false;
    config->ring_size = 0;
    config->increment_write_address = false;
    config->increment_read_address = false;
    config->data_size = DMA_SIZE_32BIT;
    config->high_priority = false;
    config->enable = false;
    config->trigger = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// configures a DMA channel: addresses, transfer count and control; starts the transfer if config->trigger is set
// returns false if the configuration is invalid (the channel is not touched)
// CAUTION: call dma_init_peripheral() once before configuring the channels; abort a running channel before reconfiguring it
bool dma_init_channel(const dma_config_t *config);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the read address; trigger = true starts the transfer
static inline void dma_set_read_address(dma_channel_t channel, const volatile void *address, bool trigger) {

    if (trigger) DMA->CH[channel].AL3_READ_ADDR_TRIG = (uint32_t)address;
    else         DMA->CH[channel].READ_ADDR          = (uint32_t)address;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the current read address (advances during the transfer)
static inline uint32_t dma_get_read_address(dma_channel_t channel) {return (DMA->CH[channel].READ_ADDR);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the write address; trigger = true starts the transfer
static inline void dma_set_write_address(dma_channel_t channel, volatile void *address, bool trigger) {

    if (trigger) DMA->CH[channel].AL2_WRITE_ADDR_TRIG = (uint32_t)address;
    else         DMA->CH[channel].WRITE_ADDR          = (uint32_t)address;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the current write address (advances during the transfer)
static inline uint32_t dma_get_write_address(dma_channel_t channel) {return (DMA->CH[channel].WRITE_ADDR);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets the number of transfers of the next sequence; trigger = true starts the transfer [transfers]
static inline void dma_set_transfer_count(dma_channel_t channel, uint32_t count, bool trigger) {

    if (trigger) DMA->CH[channel].AL1_TRANS_COUNT_TRIG = count;
    else         DMA->CH[channel].TRANS_COUNT          = count;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the number of transfers remaining in the current sequence [transfers]
static inline uint32_t dma_get_transfer_count(dma_channel_t channel) {return (DMA->CH[channel].TRANS_COUNT);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts the channel with its current configuration
static inline void dma_trigger_channel(dma_channel_t channel) {DMA->MULTI_CHAN_TRIGGER = DMA_CH_MASK(channel);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts several channels in the same clock cycle (DMA_CH_MASK() ORed together)
static inline void dma_trigger_channels(uint32_t channel_mask) {DMA->MULTI_CHAN_TRIGGER = channel_mask;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the channel; a paused transfer continues (does not trigger)
static inline void dma_enable_channel(dma_channel_t channel) {set_bits_atomic(DMA->CH[channel].AL1_CTRL, DMA_CTRL_EN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the channel; a running transfer pauses and stays busy
static inline void dma_disable_channel(dma_channel_t channel) {clear_bits_atomic(DMA->CH[channel].AL1_CTRL, DMA_CTRL_EN);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true while a transfer sequence is active (also while paused)
static inline bool dma_is_busy(dma_channel_t channel) {return (bit_is_set(DMA->CH[channel].AL1_CTRL, DMA_CTRL_BUSY) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// aborts the transfer of the channel and waits until it has stopped; returns false if it is still busy after the timeout
// RP2040-E13: an abort raises the completion interrupt of the channel, its interrupt enables are cleared during the abort and the flags cleared after
bool dma_abort_channel(dma_channel_t channel);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the bus errors of the channel (DMA_CTRL_READ_ERROR, DMA_CTRL_WRITE_ERROR), 0 if none
static inline uint32_t dma_get_errors(dma_channel_t channel) {return (DMA->CH[channel].AL1_CTRL & (DMA_CTRL_READ_ERROR | DMA_CTRL_WRITE_ERROR));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the bus errors of the channel
static inline void dma_clear_errors(dma_channel_t channel) {set_bits_atomic(DMA->CH[channel].AL1_CTRL, DMA_CTRL_READ_ERROR | DMA_CTRL_WRITE_ERROR);}

//---- IRQ_1 FUNCTIONS (DISPATCHED) ------------------------------------------------------------------------------------------------------------------------------

// configures the IRQ_1 completion interrupt of a channel: disables it, registers its callback and enables DMA1_IRQn; if enable is true, it
// clears the pending interrupt of the channel and enables it, otherwise call dma_enable_irq() later
// the callback is called from DMA1_Handler with the channel number; one callback can be registered for several channels
// NULL registers a default callback that disables the interrupt of the channel
// CAUTION: the callbacks run in interrupt context at the DMA1_IRQn priority shared by all channels (set it with NVIC_SetPriority())
void dma_config_irq(dma_channel_t channel, dma_irq_callback_t callback, bool enable);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the IRQ_1 completion interrupt of the channel; the callback must be registered with dma_config_irq() first
static inline void dma_enable_irq(dma_channel_t channel) {set_bits_atomic(DMA->INTE1, DMA_CH_MASK(channel));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the IRQ_1 completion interrupt of the channel
static inline void dma_disable_irq(dma_channel_t channel) {clear_bits_atomic(DMA->INTE1, DMA_CH_MASK(channel));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the pending IRQ_1 completion interrupt of the channel
static inline void dma_acknowledge_irq(dma_channel_t channel) {DMA->INTS1 = DMA_CH_MASK(channel);}

//---- IRQ_0 FUNCTIONS (APPLICATION) -----------------------------------------------------------------------------------------------------------------------------

// enables the IRQ_0 completion interrupt of the channel (DMA0_IRQn, the handler is defined by the application)
static inline void dma_enable_irq0(dma_channel_t channel) {set_bits_atomic(DMA->INTE0, DMA_CH_MASK(channel));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the IRQ_0 completion interrupt of the channel
static inline void dma_disable_irq0(dma_channel_t channel) {clear_bits_atomic(DMA->INTE0, DMA_CH_MASK(channel));}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the IRQ_0 completion interrupt of the channel is pending
static inline bool dma_irq0_is_pending(dma_channel_t channel) {return ((DMA->INTS0 & DMA_CH_MASK(channel)) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the pending IRQ_0 completion interrupt of the channel
static inline void dma_acknowledge_irq0(dma_channel_t channel) {DMA->INTS0 = DMA_CH_MASK(channel);}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_DMA_H_ */
