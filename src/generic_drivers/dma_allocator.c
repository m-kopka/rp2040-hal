
/*
 *  DMA channel allocator
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/dma_allocator.h"

// the application's hw_config.h (through platform.h) can reserve channels hardcoded at compile time
#if __has_include("platform.h")
#include "platform.h"
#endif

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#ifndef HAL_DMA_RESERVED_CHANNELS
#define HAL_DMA_RESERVED_CHANNELS   0       // no channels reserved by the application
#endif

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static uint32_t claimed_channels = HAL_DMA_RESERVED_CHANNELS & DMA_ALL_CHANNELS_MASK;    // claimed and reserved channels (bit n = channel n)

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// claims a free channel and returns it, DMA_CH_NONE if all channels are claimed or reserved
dma_channel_t dma_claim_channel(void) {

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t free_channels = ~claimed_channels & DMA_ALL_CHANNELS_MASK;
    dma_channel_t channel = DMA_CH_NONE;

    if (free_channels != 0) {

        // lowest free channel
        uint32_t index = 0;
        while ((free_channels & (1u << index)) == 0) index++;

        claimed_channels |= (1u << index);
        channel = (dma_channel_t)index;
    }

    __set_PRIMASK(primask);
    return (channel);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// releases a claimed channel; reserved and invalid channels are ignored
// CAUTION: the channel must be idle (abort it first) and its interrupts disabled
void dma_release_channel(dma_channel_t channel) {

    if (channel >= DMA_CHANNEL_COUNT) return;
    if (HAL_DMA_RESERVED_CHANNELS & DMA_CH_MASK(channel)) return;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    claimed_channels &= ~DMA_CH_MASK(channel);

    __set_PRIMASK(primask);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the channel is claimed or reserved
bool dma_channel_is_claimed(dma_channel_t channel) {

    if (channel >= DMA_CHANNEL_COUNT) return (false);
    return ((claimed_channels & DMA_CH_MASK(channel)) != 0);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
