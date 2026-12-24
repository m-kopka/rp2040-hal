/*
 *  RP2040 DMA LL driver
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/dma.h"
#include "startup/irq_handlers.h"

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static void __default_irq_callback(dma_channel_t channel);

// IRQ_1 callbacks indexed by the channel; never NULL so the interrupt handler needs no check, kept in SRAM (.data) for fast access
static dma_irq_callback_t irq_callbacks[DMA_CHANNEL_COUNT] = {[0 ... DMA_CHANNEL_COUNT - 1] = __default_irq_callback};

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// configures a DMA channel: addresses, transfer count and control; starts the transfer if config->trigger is set
// returns false if the configuration is invalid (the channel is not touched)
// CAUTION: call dma_init_peripheral() once before configuring the channels; abort a running channel before reconfiguring it
bool dma_init_channel(const dma_config_t *config) {

    if ((config->channel >= DMA_CHANNEL_COUNT) || (config->chain_to >= DMA_CHANNEL_COUNT) || (config->ring_size > 15)) return (false);
    if (config->data_size > DMA_SIZE_32BIT) return (false);

    DMA_channel_t *ch = &DMA->CH[config->channel];

    uint32_t ctrl = (config->sniff_enable             ? DMA_CTRL_SNIFF_EN : 0)
                  | (config->byte_swap                ? DMA_CTRL_BSWAP : 0)
                  | (config->quiet_irq                ? DMA_CTRL_IRQ_QUIET : 0)
                  | field_value(config->transfer_request_signal, DMA_CTRL_TREQ_SEL)
                  | field_value(config->chain_to, DMA_CTRL_CHAIN_TO)
                  | (config->ring_is_at_write_address ? DMA_CTRL_RING_SEL : 0)
                  | field_value(config->ring_size, DMA_CTRL_RING_SIZE)
                  | (config->increment_write_address  ? DMA_CTRL_INCR_WRITE : 0)
                  | (config->increment_read_address   ? DMA_CTRL_INCR_READ : 0)
                  | field_value(config->data_size, DMA_CTRL_DATA_SIZE)
                  | (config->high_priority            ? DMA_CTRL_HIGH_PRIORITY : 0)
                  | (config->enable                   ? DMA_CTRL_EN : 0);

    // the non-trigger aliases only configure, the control register is written last through the trigger alias if requested
    ch->READ_ADDR   = (uint32_t)config->read_address;
    ch->WRITE_ADDR  = (uint32_t)config->write_address;
    ch->TRANS_COUNT = config->transfer_count;

    if (config->trigger) ch->CTRL_TRIG = ctrl;
    else                 ch->AL1_CTRL  = ctrl;

    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// aborts the transfer of the channel and waits until it has stopped; returns false if it is still busy after the timeout
// RP2040-E13: an abort raises the completion interrupt of the channel, its interrupt enables are cleared during the abort and the flags cleared after
bool dma_abort_channel(dma_channel_t channel) {

    uint32_t mask = DMA_CH_MASK(channel);

    // RP2040-E13: disable the completion interrupts of the channel during the abort
    uint32_t inte0 = DMA->INTE0 & mask;
    uint32_t inte1 = DMA->INTE1 & mask;
    clear_bits_atomic(DMA->INTE0, mask);
    clear_bits_atomic(DMA->INTE1, mask);

    DMA->CHAN_ABORT = mask;

    // the abort bit can clear before the last bus transfer completes, wait for BUSY as well
    // 10000 polling loops take > 500 us at 133 MHz, an abort takes a few bus cycles
    bool stopped = wait_while((DMA->CHAN_ABORT & mask) || dma_is_busy(channel), 10000);

    // clear the spurious completion interrupts raised by the abort and restore the interrupt enables
    DMA->INTS0 = mask;
    DMA->INTS1 = mask;
    set_bits_atomic(DMA->INTE0, inte0);
    set_bits_atomic(DMA->INTE1, inte1);

    return (stopped);
}

//---- IRQ_1 FUNCTIONS (DISPATCHED) ------------------------------------------------------------------------------------------------------------------------------

// configures the IRQ_1 completion interrupt of a channel: disables it, registers its callback and enables DMA1_IRQn; if enable is true, it
// clears the pending interrupt of the channel and enables it, otherwise call dma_enable_irq() later
// the callback is called from DMA1_Handler with the channel number; one callback can be registered for several channels
// NULL registers a default callback that disables the interrupt of the channel
// CAUTION: the callbacks run in interrupt context at the DMA1_IRQn priority shared by all channels (set it with NVIC_SetPriority())
void dma_config_irq(dma_channel_t channel, dma_irq_callback_t callback, bool enable) {

    dma_disable_irq(channel);

    irq_callbacks[channel] = (callback != NULL) ? callback : __default_irq_callback;
    __DMB();    // the callback must be stored before the interrupt can fire

    NVIC_SetPriority(DMA1_IRQn, 2);
    NVIC_EnableIRQ(DMA1_IRQn);

    if (enable) {

        dma_acknowledge_irq(channel);
        dma_enable_irq(channel);
    }
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// default callback of channels without a registered callback; disables the interrupt so it cannot fire forever
static void __default_irq_callback(dma_channel_t channel) {

    dma_disable_irq(channel);
}

//---- IRQ HANDLERS ----------------------------------------------------------------------------------------------------------------------------------------------

// dispatches the pending IRQ_1 completion interrupts to the registered callbacks, lowest channel first
void SRAM_FUNC DMA1_Handler(void) {

    uint32_t status = DMA->INTS1;
    DMA->INTS1 = status;    // clear all pending interrupts before calling the callbacks, completions during the callbacks are not lost

    while (status != 0) {

        // find the lowest pending channel by a binary search (Cortex-M0+ has no count trailing zeros instruction)
        uint32_t channel = 0;
        if ((status & 0xff) == 0)               channel += 8;
        if (((status >> channel) & 0x0f) == 0)  channel += 4;
        if (((status >> channel) & 0x03) == 0)  channel += 2;
        if (((status >> channel) & 0x01) == 0)  channel += 1;

        irq_callbacks[channel]((dma_channel_t)channel);
        status &= ~(1u << channel);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
