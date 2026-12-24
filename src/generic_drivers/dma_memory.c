
/*
 *  DMA memory copy and fill driver
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/dma_memory.h"

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static dma_memory_transfer_t * volatile transfers[DMA_CHANNEL_COUNT];     // transfer of each claimed channel with a completion callback

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static hal_status_t __start_dma(dma_memory_transfer_t *transfer, volatile void *dst, const volatile void *src, bool increment_read,
                                uint32_t count, dma_data_size_t data_size, dma_memory_callback_t callback);
static void __complete(dma_memory_transfer_t *transfer);
static void __irq_callback(dma_channel_t channel);
static void __cpu_copy(uint8_t *dst, const uint8_t *src, uint32_t size);
static void __cpu_fill(uint8_t *dst, uint8_t value, uint32_t size);
static hal_status_t __wait(dma_memory_transfer_t *transfer, hal_status_t status);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the transfer and returns immediately; unaligned head and tail bytes are copied by the CPU, the aligned middle by a claimed DMA channel
// callback != NULL: called once when the transfer completes (from DMA1_Handler, or from this function if no DMA was needed); the channel is released
//                   automatically and dma_memory_is_busy() only reports the state
// callback == NULL: poll dma_memory_is_busy() until it returns false, which releases the channel
// returns HAL_STATUS_NO_RESOURCE if no DMA channel is free (nothing is copied), HAL_STATUS_INVALID_ARGUMENT for NULL pointers
// CAUTION: the transfer struct and the memory regions must stay valid until the transfer completes; overlapping regions are not supported
hal_status_t dma_memory_copy_start(dma_memory_transfer_t *transfer, void *dst, const void *src, uint32_t size, dma_memory_callback_t callback) {

    if ((transfer == NULL) || (dst == NULL) || (src == NULL)) return (HAL_STATUS_INVALID_ARGUMENT);

    uint8_t *d = dst;
    const uint8_t *s = src;

    // the widest transfer size both addresses can be aligned to
    uint32_t misalignment = (uint32_t)d ^ (uint32_t)s;
    uint32_t element = ((misalignment & 3) == 0) ? 4 : (((misalignment & 1) == 0) ? 2 : 1);

    // head bytes until dst is aligned, then whole elements, then the tail bytes
    uint32_t head = (element - ((uint32_t)d & (element - 1))) & (element - 1);
    if (head > size) head = size;
    uint32_t count = (size - head) / element;
    uint32_t tail = size - head - count * element;

    if ((size < DMA_MEMORY_MIN_DMA_SIZE) || (count == 0)) {

        __cpu_copy(d, s, size);
        transfer->channel = DMA_CH_NONE;
        transfer->callback = callback;
        __complete(transfer);
        return (HAL_STATUS_OK);
    }

    dma_data_size_t data_size = (element == 4) ? DMA_SIZE_32BIT : ((element == 2) ? DMA_SIZE_16BIT : DMA_SIZE_8BIT);
    hal_status_t status = __start_dma(transfer, d + head, s + head, true, count, data_size, callback);
    if (status != HAL_STATUS_OK) return (status);

    // the head and tail do not overlap the DMA region, the CPU copies them while the DMA runs
    __cpu_copy(d, s, head);
    __cpu_copy(d + size - tail, s + size - tail, tail);

    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts filling size bytes with value and returns immediately, see dma_memory_copy_start()
hal_status_t dma_memory_fill_start(dma_memory_transfer_t *transfer, void *dst, uint8_t value, uint32_t size, dma_memory_callback_t callback) {

    if ((transfer == NULL) || (dst == NULL)) return (HAL_STATUS_INVALID_ARGUMENT);

    uint8_t *d = dst;

    // head bytes until dst is word-aligned, then words, then the tail bytes
    uint32_t head = (4 - ((uint32_t)d & 3)) & 3;
    if (head > size) head = size;
    uint32_t count = (size - head) / 4;
    uint32_t tail = size - head - count * 4;

    if ((size < DMA_MEMORY_MIN_DMA_SIZE) || (count == 0)) {

        __cpu_fill(d, value, size);
        transfer->channel = DMA_CH_NONE;
        transfer->callback = callback;
        __complete(transfer);
        return (HAL_STATUS_OK);
    }

    transfer->fill_value = value * 0x01010101u;
    hal_status_t status = __start_dma(transfer, d + head, &transfer->fill_value, false, count, DMA_SIZE_32BIT, callback);
    if (status != HAL_STATUS_OK) return (status);

    __cpu_fill(d, value, head);
    __cpu_fill(d + size - tail, value, tail);

    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts copying count 16-bit elements between aligned addresses and returns immediately, see dma_memory_copy_start()
// returns HAL_STATUS_INVALID_ARGUMENT if an address is not aligned to the element size
hal_status_t dma_memory_copy_16_start(dma_memory_transfer_t *transfer, uint16_t *dst, const uint16_t *src, uint32_t count, dma_memory_callback_t callback) {

    if ((transfer == NULL) || (dst == NULL) || (src == NULL) || (((uint32_t)dst | (uint32_t)src) & 1)) return (HAL_STATUS_INVALID_ARGUMENT);
    return (__start_dma(transfer, dst, src, true, count, DMA_SIZE_16BIT, callback));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts copying count 32-bit elements between aligned addresses and returns immediately, see dma_memory_copy_start()
// returns HAL_STATUS_INVALID_ARGUMENT if an address is not aligned to the element size
hal_status_t dma_memory_copy_32_start(dma_memory_transfer_t *transfer, uint32_t *dst, const uint32_t *src, uint32_t count, dma_memory_callback_t callback) {

    if ((transfer == NULL) || (dst == NULL) || (src == NULL) || (((uint32_t)dst | (uint32_t)src) & 3)) return (HAL_STATUS_INVALID_ARGUMENT);
    return (__start_dma(transfer, dst, src, true, count, DMA_SIZE_32BIT, callback));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts filling count 16-bit elements at an aligned address and returns immediately, see dma_memory_copy_start()
// returns HAL_STATUS_INVALID_ARGUMENT if the address is not aligned to the element size
hal_status_t dma_memory_fill_16_start(dma_memory_transfer_t *transfer, uint16_t *dst, uint16_t value, uint32_t count, dma_memory_callback_t callback) {

    if ((transfer == NULL) || (dst == NULL) || ((uint32_t)dst & 1)) return (HAL_STATUS_INVALID_ARGUMENT);

    transfer->fill_value = value * 0x00010001u;
    return (__start_dma(transfer, dst, &transfer->fill_value, false, count, DMA_SIZE_16BIT, callback));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts filling count 32-bit elements at an aligned address and returns immediately, see dma_memory_copy_start()
// returns HAL_STATUS_INVALID_ARGUMENT if the address is not aligned to the element size
hal_status_t dma_memory_fill_32_start(dma_memory_transfer_t *transfer, uint32_t *dst, uint32_t value, uint32_t count, dma_memory_callback_t callback) {

    if ((transfer == NULL) || (dst == NULL) || ((uint32_t)dst & 3)) return (HAL_STATUS_INVALID_ARGUMENT);

    transfer->fill_value = value;
    return (__start_dma(transfer, dst, &transfer->fill_value, false, count, DMA_SIZE_32BIT, callback));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true while the transfer is in progress; without a callback, the call that detects the completion releases the DMA channel
// safe to call any number of times, also after the transfer completed
bool dma_memory_is_busy(dma_memory_transfer_t *transfer) {

    dma_channel_t channel = transfer->channel;

    if (channel == DMA_CH_NONE) return (false);
    if (transfer->callback != NULL) return (true);     // completed and released by the interrupt
    if (dma_is_busy(channel)) return (true);

    transfer->channel = DMA_CH_NONE;
    dma_release_channel(channel);
    return (false);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies size bytes and waits for the completion (timebase_yield() while waiting); uses the CPU if no DMA channel is free
// returns HAL_STATUS_INVALID_ARGUMENT for NULL pointers
// CAUTION: overlapping regions are not supported
hal_status_t dma_memory_copy(void *dst, const void *src, uint32_t size) {

    dma_memory_transfer_t transfer;
    hal_status_t status = dma_memory_copy_start(&transfer, dst, src, size, NULL);

    if (status == HAL_STATUS_NO_RESOURCE) {

        __cpu_copy(dst, src, size);
        return (HAL_STATUS_OK);
    }

    return (__wait(&transfer, status));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fills size bytes with value and waits for the completion, see dma_memory_copy()
hal_status_t dma_memory_fill(void *dst, uint8_t value, uint32_t size) {

    dma_memory_transfer_t transfer;
    hal_status_t status = dma_memory_fill_start(&transfer, dst, value, size, NULL);

    if (status == HAL_STATUS_NO_RESOURCE) {

        __cpu_fill(dst, value, size);
        return (HAL_STATUS_OK);
    }

    return (__wait(&transfer, status));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies count 16-bit elements between aligned addresses and waits for the completion, see dma_memory_copy()
// returns HAL_STATUS_INVALID_ARGUMENT if an address is not aligned to the element size
hal_status_t dma_memory_copy_16(uint16_t *dst, const uint16_t *src, uint32_t count) {

    dma_memory_transfer_t transfer;
    hal_status_t status = dma_memory_copy_16_start(&transfer, dst, src, count, NULL);

    if (status == HAL_STATUS_NO_RESOURCE) {

        for (uint32_t i = 0; i < count; i++) dst[i] = src[i];
        return (HAL_STATUS_OK);
    }

    return (__wait(&transfer, status));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies count 32-bit elements between aligned addresses and waits for the completion, see dma_memory_copy()
// returns HAL_STATUS_INVALID_ARGUMENT if an address is not aligned to the element size
hal_status_t dma_memory_copy_32(uint32_t *dst, const uint32_t *src, uint32_t count) {

    dma_memory_transfer_t transfer;
    hal_status_t status = dma_memory_copy_32_start(&transfer, dst, src, count, NULL);

    if (status == HAL_STATUS_NO_RESOURCE) {

        for (uint32_t i = 0; i < count; i++) dst[i] = src[i];
        return (HAL_STATUS_OK);
    }

    return (__wait(&transfer, status));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fills count 16-bit elements at an aligned address and waits for the completion, see dma_memory_copy()
// returns HAL_STATUS_INVALID_ARGUMENT if the address is not aligned to the element size
hal_status_t dma_memory_fill_16(uint16_t *dst, uint16_t value, uint32_t count) {

    dma_memory_transfer_t transfer;
    hal_status_t status = dma_memory_fill_16_start(&transfer, dst, value, count, NULL);

    if (status == HAL_STATUS_NO_RESOURCE) {

        for (uint32_t i = 0; i < count; i++) dst[i] = value;
        return (HAL_STATUS_OK);
    }

    return (__wait(&transfer, status));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fills count 32-bit elements at an aligned address and waits for the completion, see dma_memory_copy()
// returns HAL_STATUS_INVALID_ARGUMENT if the address is not aligned to the element size
hal_status_t dma_memory_fill_32(uint32_t *dst, uint32_t value, uint32_t count) {

    dma_memory_transfer_t transfer;
    hal_status_t status = dma_memory_fill_32_start(&transfer, dst, value, count, NULL);

    if (status == HAL_STATUS_NO_RESOURCE) {

        for (uint32_t i = 0; i < count; i++) dst[i] = value;
        return (HAL_STATUS_OK);
    }

    return (__wait(&transfer, status));
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// claims a channel and starts a memory-to-memory transfer of count elements; completes immediately for count = 0
static hal_status_t __start_dma(dma_memory_transfer_t *transfer, volatile void *dst, const volatile void *src, bool increment_read,
                                uint32_t count, dma_data_size_t data_size, dma_memory_callback_t callback) {

    transfer->callback = callback;
    transfer->channel = DMA_CH_NONE;

    if (count == 0) {

        __complete(transfer);
        return (HAL_STATUS_OK);
    }

    dma_channel_t channel = dma_claim_channel();
    if (channel == DMA_CH_NONE) return (HAL_STATUS_NO_RESOURCE);

    transfer->channel = channel;

    if (callback != NULL) {

        transfers[channel] = transfer;
        dma_config_irq(channel, __irq_callback, true);
    }

    dma_config_t config;
    dma_config_struct_reset(channel, &config);
    config.read_address = src;
    config.write_address = dst;
    config.transfer_count = count;
    config.increment_read_address = increment_read;
    config.increment_write_address = true;
    config.data_size = data_size;
    config.transfer_request_signal = DMA_TREQ_PERMANENT;
    config.high_priority = false;
    config.enable = true;
    config.trigger = true;
    dma_init_channel(&config);

    return (HAL_STATUS_OK);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// marks the transfer as complete and calls its callback
static void __complete(dma_memory_transfer_t *transfer) {

    transfer->channel = DMA_CH_NONE;
    if (transfer->callback != NULL) transfer->callback();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// DMA1 completion callback of transfers with a completion callback: releases the channel and completes the transfer
static void __irq_callback(dma_channel_t channel) {

    dma_memory_transfer_t *transfer = transfers[channel];
    transfers[channel] = NULL;

    dma_config_irq(channel, NULL, false);
    dma_release_channel(channel);

    if (transfer != NULL) __complete(transfer);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies bytes with the CPU
static void __cpu_copy(uint8_t *dst, const uint8_t *src, uint32_t size) {

    for (uint32_t i = 0; i < size; i++) dst[i] = src[i];
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// fills bytes with the CPU
static void __cpu_fill(uint8_t *dst, uint8_t value, uint32_t size) {

    for (uint32_t i = 0; i < size; i++) dst[i] = value;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits for a started polling transfer to complete
static hal_status_t __wait(dma_memory_transfer_t *transfer, hal_status_t status) {

    if (status != HAL_STATUS_OK) return (status);

    while (dma_memory_is_busy(transfer)) timebase_yield();
    return (HAL_STATUS_OK);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
