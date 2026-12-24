#ifndef _GENERIC_DRIVERS_DMA_MEMORY_H_
#define _GENERIC_DRIVERS_DMA_MEMORY_H_

/*
 *  DMA memory copy and fill driver
 *  Martin Kopka 2026
 *
 *  Memory-to-memory copy and fill using a DMA channel claimed from generic_drivers/dma_allocator.h for each transfer.
 *  The automatic variants use the widest transfer size the addresses allow: a copy runs in 32-bit transfers only if dst and src have the same
 *  alignment (dst % 4 == src % 4), in 16-bit transfers if they have the same parity, otherwise in 8-bit transfers (up to 4x slower).
 *  Transfers shorter than DMA_MEMORY_MIN_DMA_SIZE are done by the CPU, the DMA setup would take longer.
 *  The DMA channels run at low bus priority so they do not delay peripheral DMA transfers.
 *  The asynchronous variants free the CPU during the transfer; the blocking variants only gain over a CPU copy if timebase_yield() yields to other tasks.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/common.h"
#include "generic_drivers/dma_allocator.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define DMA_MEMORY_MIN_DMA_SIZE     32      // transfers shorter than this are done by the CPU (technical assumption, measure on the target) [B]

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// DMA memory transfer completion callback (interrupt context)
typedef void (*dma_memory_callback_t)(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// DMA memory transfer state, owned by the caller and valid until the transfer completes
typedef struct {

    volatile dma_channel_t channel;     // claimed channel, DMA_CH_NONE when no DMA transfer is in progress
    dma_memory_callback_t callback;     // completion callback, NULL for polling
    uint32_t fill_value;                // source value of fill transfers, read by the DMA during the transfer

} dma_memory_transfer_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the transfer and returns immediately; unaligned head and tail bytes are copied by the CPU, the aligned middle by a claimed DMA channel
// callback != NULL: called once when the transfer completes (from DMA1_Handler, or from this function if no DMA was needed); the channel is released
//                   automatically and dma_memory_is_busy() only reports the state
// callback == NULL: poll dma_memory_is_busy() until it returns false, which releases the channel
// returns HAL_STATUS_NO_RESOURCE if no DMA channel is free (nothing is copied), HAL_STATUS_INVALID_ARGUMENT for NULL pointers
// CAUTION: the transfer struct and the memory regions must stay valid until the transfer completes; overlapping regions are not supported
hal_status_t dma_memory_copy_start(dma_memory_transfer_t *transfer, void *dst, const void *src, uint32_t size, dma_memory_callback_t callback);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts filling size bytes with value and returns immediately, see dma_memory_copy_start()
hal_status_t dma_memory_fill_start(dma_memory_transfer_t *transfer, void *dst, uint8_t value, uint32_t size, dma_memory_callback_t callback);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts copying count 16-bit or 32-bit elements between aligned addresses and returns immediately, see dma_memory_copy_start()
// returns HAL_STATUS_INVALID_ARGUMENT if an address is not aligned to the element size
hal_status_t dma_memory_copy_16_start(dma_memory_transfer_t *transfer, uint16_t *dst, const uint16_t *src, uint32_t count, dma_memory_callback_t callback);
hal_status_t dma_memory_copy_32_start(dma_memory_transfer_t *transfer, uint32_t *dst, const uint32_t *src, uint32_t count, dma_memory_callback_t callback);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts filling count 16-bit or 32-bit elements at an aligned address and returns immediately, see dma_memory_copy_start()
// returns HAL_STATUS_INVALID_ARGUMENT if the address is not aligned to the element size
hal_status_t dma_memory_fill_16_start(dma_memory_transfer_t *transfer, uint16_t *dst, uint16_t value, uint32_t count, dma_memory_callback_t callback);
hal_status_t dma_memory_fill_32_start(dma_memory_transfer_t *transfer, uint32_t *dst, uint32_t value, uint32_t count, dma_memory_callback_t callback);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true while the transfer is in progress; without a callback, the call that detects the completion releases the DMA channel
// safe to call any number of times, also after the transfer completed
bool dma_memory_is_busy(dma_memory_transfer_t *transfer);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies size bytes and waits for the completion (timebase_yield() while waiting); uses the CPU if no DMA channel is free
// returns HAL_STATUS_INVALID_ARGUMENT for NULL pointers
// CAUTION: overlapping regions are not supported
hal_status_t dma_memory_copy(void *dst, const void *src, uint32_t size);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fills size bytes with value and waits for the completion, see dma_memory_copy()
hal_status_t dma_memory_fill(void *dst, uint8_t value, uint32_t size);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies count 16-bit or 32-bit elements between aligned addresses and waits for the completion, see dma_memory_copy()
// returns HAL_STATUS_INVALID_ARGUMENT if an address is not aligned to the element size
hal_status_t dma_memory_copy_16(uint16_t *dst, const uint16_t *src, uint32_t count);
hal_status_t dma_memory_copy_32(uint32_t *dst, const uint32_t *src, uint32_t count);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fills count 16-bit or 32-bit elements at an aligned address and waits for the completion, see dma_memory_copy()
// returns HAL_STATUS_INVALID_ARGUMENT if the address is not aligned to the element size
hal_status_t dma_memory_fill_16(uint16_t *dst, uint16_t value, uint32_t count);
hal_status_t dma_memory_fill_32(uint32_t *dst, uint32_t value, uint32_t count);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_DMA_MEMORY_H_ */
