#ifndef _GENERIC_DRIVERS_DMA_ALLOCATOR_H_
#define _GENERIC_DRIVERS_DMA_ALLOCATOR_H_

/*
 *  DMA channel allocator
 *  Martin Kopka 2026
 *
 *  Hands out free DMA channels at runtime to drivers and the application.
 *  Channels hardcoded at compile time are reserved by defining HAL_DMA_RESERVED_CHANNELS (DMA_CH_MASK() ORed together) in hw_config.h,
 *  next to the hardcoded channel definitions; they are never handed out and cannot be released.
 *  The allocator needs no initialization. Claiming and releasing is interrupt-safe (core 0 only).
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/common.h"
#include "ll/dma.h"

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// claims a free channel and returns it, DMA_CH_NONE if all channels are claimed or reserved
dma_channel_t dma_claim_channel(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// releases a claimed channel; reserved and invalid channels are ignored
// CAUTION: the channel must be idle (abort it first) and its interrupts disabled
void dma_release_channel(dma_channel_t channel);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the channel is claimed or reserved
bool dma_channel_is_claimed(dma_channel_t channel);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_DMA_ALLOCATOR_H_ */
