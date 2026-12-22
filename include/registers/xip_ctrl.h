#ifndef _REG_XIP_CTRL_H_
#define _REG_XIP_CTRL_H_

/*
 *  RP2040 XIP_CTRL register definitions
 *  Martin Kopka 2026
 *
 *  Control of the 16 kB execute-in-place cache in front of the external flash
 *  • cache enable / flush and hit statistics
 *  • background streaming of a linear flash block into a 2-entry FIFO (read by DMA through XIP_AUX_BASE)
 *  CAUTION: flush the cache after the flash contents were changed (erase / program) before executing or reading it through XIP
*/

#include "registers/address_map.h"

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct {

    reg_t CTRL;            // Cache control
    reg_t FLUSH;           // Cache Flush control
    reg_t STAT;            // Cache Status
    reg_t CTR_HIT;         // Cache Hit counter. Write any value to clear
    reg_t CTR_ACC;         // Cache Access counter. Write any value to clear
    reg_t STREAM_ADDR;     // FIFO stream address
    reg_t STREAM_CTR;      // FIFO stream control
    reg_t STREAM_FIFO;     // FIFO stream data

} XIP_CTRL_t;

#define XIP_CTRL ((XIP_CTRL_t*)XIP_CTRL_BASE)        // XIP_CTRL register block

//==== REGISTER BIT DEFINITIONS ==================================================================================================================================

// XIP_CTRL: CTRL register
// Cache control

#define XIP_CTRL_CTRL_POWER_DOWN      _BIT(3)    // When 1, the cache memories are powered down
#define XIP_CTRL_CTRL_ERR_BADWRITE    _BIT(1)    // When 1, writes to any alias other than 0x0 (caching, allocating) will produce a bus fault
#define XIP_CTRL_CTRL_EN              _BIT(0)    // When 1, enable the cache

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// XIP_CTRL: FLUSH register
// Cache Flush control

#define XIP_CTRL_FLUSH    _BIT(0)    // Write 1 to flush the cache. Clears the tag memory, the data memory (cache-as-SRAM contents) is not affected. A read stalls until the flush is complete

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// XIP_CTRL: STAT register
// Cache Status

#define XIP_CTRL_STAT_FIFO_FULL      _BIT(2)    // When 1, indicates the XIP streaming FIFO is completely full. The streaming FIFO is 2 entries deep, so the full and empty flag allow its level to be ascertained
#define XIP_CTRL_STAT_FIFO_EMPTY     _BIT(1)    // When 1, indicates the XIP streaming FIFO is completely empty
#define XIP_CTRL_STAT_FLUSH_READY    _BIT(0)    // Reads as 0 while a cache flush is in progress, and 1 otherwise. The cache is flushed whenever the XIP block is reset, and also when requested via the FLUSH register

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// XIP_CTRL: STREAM_ADDR register
// FIFO stream address

// Address of the next word to be streamed from flash to the streaming FIFO, word aligned. Increments automatically after each flash access
#define XIP_CTRL_STREAM_ADDR_Pos    2
#define XIP_CTRL_STREAM_ADDR_Msk    0xfffffffc

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// XIP_CTRL: STREAM_CTR register
// FIFO stream control

// Number of words to stream. Write a nonzero value to start a streaming read, write 0 to abort. Decrements after each word
#define XIP_CTRL_STREAM_CTR_Pos    0
#define XIP_CTRL_STREAM_CTR_Msk    0x003fffff

//================================================================================================================================================================

#endif /* _REG_XIP_CTRL_H_ */
