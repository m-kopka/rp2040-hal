#ifndef _REG_SSI_H_
#define _REG_SSI_H_

/*
 *  RP2040 SSI register definitions
 *  Martin Kopka 2026
 *
 *  The Synchronous Serial Interface (SSI) is the Synopsys DW_apb_ssi controller inside the XIP block.
 *  It talks to the external QSPI flash and is normally configured by boot2 for execute-in-place.
 *  CAUTION: while it is disabled or being reconfigured, code cannot run from flash. Any function touching these registers must run from SRAM (SRAM_FUNC)
 *  with interrupts disabled, and the bus must be returned to XIP mode before returning to flash code.
*/

#include "registers/address_map.h"

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct {

    reg_t CTRLR0;              // Control register 0
    reg_t CTRLR1;              // Master Control register 1
    reg_t SSIENR;              // SSI Enable
    reg_t MWCR;                // Microwire Control
    reg_t SER;                 // Slave enable
    reg_t BAUDR;               // Baud rate
    reg_t TXFTLR;              // TX FIFO threshold level
    reg_t RXFTLR;              // RX FIFO threshold level
    reg_t TXFLR;               // TX FIFO level
    reg_t RXFLR;               // RX FIFO level
    reg_t SR;                  // Status register
    reg_t IMR;                 // Interrupt mask
    reg_t ISR;                 // Interrupt status
    reg_t RISR;                // Raw interrupt status
    reg_t TXOICR;              // TX FIFO overflow interrupt clear (clear on read)
    reg_t RXOICR;              // RX FIFO overflow interrupt clear (clear on read)
    reg_t RXUICR;              // RX FIFO underflow interrupt clear (clear on read)
    reg_t MSTICR;              // Multi-master interrupt clear (clear on read)
    reg_t ICR;                 // Interrupt clear (clear on read)
    reg_t DMACR;               // DMA control
    reg_t DMATDLR;             // DMA TX data level
    reg_t DMARDLR;             // DMA RX data level
    reg_t IDR;                 // Identification register
    reg_t SSI_VERSION_ID;      // Version ID
    reg_t DR0;                 // Data Register 0 (of 36)
    uint32_t _RESERVED_0[35];
    reg_t RX_SAMPLE_DLY;       // RX sample delay
    reg_t SPI_CTRLR0;          // SPI control
    reg_t TXD_DRIVE_EDGE;      // TX drive edge

} SSI_t;

#define SSI ((SSI_t*)XIP_SSI_BASE)      // SSI register block

//==== REGISTER BIT DEFINITIONS ==================================================================================================================================

// SSI: CTRLR0 register
// Control register 0

#define SSI_CTRLR0_SSTE    _BIT(24)    // Slave select toggle enable

// SPI frame format
#define SSI_CTRLR0_SPI_FRF_LSB         21
#define SSI_CTRLR0_SPI_FRF_MASK        0x00600000
#define SSI_CTRLR0_SPI_FRF_VAL_STD     (0x0 << SSI_CTRLR0_SPI_FRF_LSB)
#define SSI_CTRLR0_SPI_FRF_VAL_DUAL    (0x1 << SSI_CTRLR0_SPI_FRF_LSB)
#define SSI_CTRLR0_SPI_FRF_VAL_QUAD    (0x2 << SSI_CTRLR0_SPI_FRF_LSB)

// Data frame size in 32b transfer mode Value of n -> n+1 clocks per frame
#define SSI_CTRLR0_DFS_32_LSB     16
#define SSI_CTRLR0_DFS_32_MASK    0x001f0000

// Control frame size Value of n -> n+1 clocks per frame
#define SSI_CTRLR0_CFS_LSB     12
#define SSI_CTRLR0_CFS_MASK    0x0000f000

#define SSI_CTRLR0_SRL       _BIT(11)    // Shift register loop (test mode)
#define SSI_CTRLR0_SLV_OE    _BIT(10)    // Slave output enable

// Transfer mode
#define SSI_CTRLR0_TMOD_LSB                8
#define SSI_CTRLR0_TMOD_MASK               0x00000300
#define SSI_CTRLR0_TMOD_VAL_TX_AND_RX      (0x0 << SSI_CTRLR0_TMOD_LSB)
#define SSI_CTRLR0_TMOD_VAL_TX_ONLY        (0x1 << SSI_CTRLR0_TMOD_LSB)
#define SSI_CTRLR0_TMOD_VAL_RX_ONLY        (0x2 << SSI_CTRLR0_TMOD_LSB)
#define SSI_CTRLR0_TMOD_VAL_EEPROM_READ    (0x3 << SSI_CTRLR0_TMOD_LSB)

#define SSI_CTRLR0_SCPOL    _BIT( 7)    // Serial clock polarity
#define SSI_CTRLR0_SCPH     _BIT( 6)    // Serial clock phase

// Frame format (0 = Motorola SPI, the only format usable with the QSPI flash)
#define SSI_CTRLR0_FRF_LSB     4
#define SSI_CTRLR0_FRF_MASK    0x00000030

// Data frame size
#define SSI_CTRLR0_DFS_LSB     0
#define SSI_CTRLR0_DFS_MASK    0x0000000f

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: CTRLR1 register
// Master Control register 1

// Number of data frames
#define SSI_CTRLR1_NDF_LSB     0
#define SSI_CTRLR1_NDF_MASK    0x0000ffff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: SSIENR register
// SSI Enable

#define SSI_SSIENR_SSI_EN    _BIT(0)    // SSI enable

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: MWCR register
// Microwire Control

#define SSI_MWCR_MHS      _BIT(2)    // Microwire handshaking
#define SSI_MWCR_MDD      _BIT(1)    // Microwire control
#define SSI_MWCR_MWMOD    _BIT(0)    // Microwire transfer mode

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: SER register
// Slave enable

#define SSI_SER_SLAVE0    _BIT(0)    // Slave 0 select (only one chip select is connected)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: BAUDR register
// Baud rate. F_sck = clk_sys / SCKDV, SCKDV holds an even value 2 - 65534, 0 disables SCK

// SSI clock divider
#define SSI_BAUDR_SCKDV_LSB     0
#define SSI_BAUDR_SCKDV_MASK    0x0000ffff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: TXFTLR register
// TX FIFO threshold level

// Transmit FIFO threshold
#define SSI_TXFTLR_TFT_LSB     0
#define SSI_TXFTLR_TFT_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: RXFTLR register
// RX FIFO threshold level

// Receive FIFO threshold
#define SSI_RXFTLR_RFT_LSB     0
#define SSI_RXFTLR_RFT_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: TXFLR register
// TX FIFO level

// Transmit FIFO level
#define SSI_TXFLR_TFTFL_LSB     0
#define SSI_TXFLR_TFTFL_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: RXFLR register
// RX FIFO level

// Receive FIFO level
#define SSI_RXFLR_RXTFL_LSB     0
#define SSI_RXFLR_RXTFL_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: SR register
// Status register

#define SSI_SR_DCOL    _BIT(6)    // Data collision error
#define SSI_SR_TXE     _BIT(5)    // Transmission error
#define SSI_SR_RFF     _BIT(4)    // Receive FIFO full
#define SSI_SR_RFNE    _BIT(3)    // Receive FIFO not empty
#define SSI_SR_TFE     _BIT(2)    // Transmit FIFO empty
#define SSI_SR_TFNF    _BIT(1)    // Transmit FIFO not full
#define SSI_SR_BUSY    _BIT(0)    // SSI busy flag

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: IMR register
// Interrupt mask

#define SSI_IMR_MSTIM    _BIT(5)    // Multi-master contention interrupt mask
#define SSI_IMR_RXFIM    _BIT(4)    // Receive FIFO full interrupt mask
#define SSI_IMR_RXOIM    _BIT(3)    // Receive FIFO overflow interrupt mask
#define SSI_IMR_RXUIM    _BIT(2)    // Receive FIFO underflow interrupt mask
#define SSI_IMR_TXOIM    _BIT(1)    // Transmit FIFO overflow interrupt mask
#define SSI_IMR_TXEIM    _BIT(0)    // Transmit FIFO empty interrupt mask

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: ISR register
// Interrupt status

#define SSI_ISR_MSTIS    _BIT(5)    // Multi-master contention interrupt status
#define SSI_ISR_RXFIS    _BIT(4)    // Receive FIFO full interrupt status
#define SSI_ISR_RXOIS    _BIT(3)    // Receive FIFO overflow interrupt status
#define SSI_ISR_RXUIS    _BIT(2)    // Receive FIFO underflow interrupt status
#define SSI_ISR_TXOIS    _BIT(1)    // Transmit FIFO overflow interrupt status
#define SSI_ISR_TXEIS    _BIT(0)    // Transmit FIFO empty interrupt status

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: RISR register
// Raw interrupt status

#define SSI_RISR_MSTIR    _BIT(5)    // Multi-master contention raw interrupt status
#define SSI_RISR_RXFIR    _BIT(4)    // Receive FIFO full raw interrupt status
#define SSI_RISR_RXOIR    _BIT(3)    // Receive FIFO overflow raw interrupt status
#define SSI_RISR_RXUIR    _BIT(2)    // Receive FIFO underflow raw interrupt status
#define SSI_RISR_TXOIR    _BIT(1)    // Transmit FIFO overflow raw interrupt status
#define SSI_RISR_TXEIR    _BIT(0)    // Transmit FIFO empty raw interrupt status

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: DMACR register
// DMA control

#define SSI_DMACR_TDMAE    _BIT(1)    // Transmit DMA enable
#define SSI_DMACR_RDMAE    _BIT(0)    // Receive DMA enable

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: DMATDLR register
// DMA TX data level

// Transmit data watermark level
#define SSI_DMATDLR_DMATDL_LSB     0
#define SSI_DMATDLR_DMATDL_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: DMARDLR register
// DMA RX data level

// Receive data watermark level (DMARDLR+1)
#define SSI_DMARDLR_DMARDL_LSB     0
#define SSI_DMARDLR_DMARDL_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: RX_SAMPLE_DLY register
// RX sample delay

// RXD sample delay (in SCLK cycles)
#define SSI_RX_SAMPLE_DLY_RSD_LSB     0
#define SSI_RX_SAMPLE_DLY_RSD_MASK    0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: SPI_CTRLR0 register
// SPI control

// SPI Command to send in XIP mode (INST_L = 8-bit) or to append to Address (INST_L = 0-bit)
#define SSI_SPI_CTRLR0_XIP_CMD_LSB     24
#define SSI_SPI_CTRLR0_XIP_CMD_MASK    0xff000000

#define SSI_SPI_CTRLR0_SPI_RXDS_EN    _BIT(18)    // Read data strobe enable
#define SSI_SPI_CTRLR0_INST_DDR_EN    _BIT(17)    // Instruction DDR transfer enable
#define SSI_SPI_CTRLR0_SPI_DDR_EN     _BIT(16)    // SPI DDR transfer enable

// Wait cycles between control frame transmit and data reception (in SCLK cycles)
#define SSI_SPI_CTRLR0_WAIT_CYCLES_LSB     11
#define SSI_SPI_CTRLR0_WAIT_CYCLES_MASK    0x0000f800

// Instruction length (0/4/8/16b)
#define SSI_SPI_CTRLR0_INST_L_LSB         8
#define SSI_SPI_CTRLR0_INST_L_MASK        0x00000300
#define SSI_SPI_CTRLR0_INST_L_VAL_NONE    (0x0 << SSI_SPI_CTRLR0_INST_L_LSB)
#define SSI_SPI_CTRLR0_INST_L_VAL_4B      (0x1 << SSI_SPI_CTRLR0_INST_L_LSB)
#define SSI_SPI_CTRLR0_INST_L_VAL_8B      (0x2 << SSI_SPI_CTRLR0_INST_L_LSB)
#define SSI_SPI_CTRLR0_INST_L_VAL_16B     (0x3 << SSI_SPI_CTRLR0_INST_L_LSB)

// Address length (0b-60b in 4b increments)
#define SSI_SPI_CTRLR0_ADDR_L_LSB     2
#define SSI_SPI_CTRLR0_ADDR_L_MASK    0x0000003c

// Address and instruction transfer format
#define SSI_SPI_CTRLR0_TRANS_TYPE_LSB         0
#define SSI_SPI_CTRLR0_TRANS_TYPE_MASK        0x00000003
#define SSI_SPI_CTRLR0_TRANS_TYPE_VAL_1C1A    (0x0 << SSI_SPI_CTRLR0_TRANS_TYPE_LSB)
#define SSI_SPI_CTRLR0_TRANS_TYPE_VAL_1C2A    (0x1 << SSI_SPI_CTRLR0_TRANS_TYPE_LSB)
#define SSI_SPI_CTRLR0_TRANS_TYPE_VAL_2C2A    (0x2 << SSI_SPI_CTRLR0_TRANS_TYPE_LSB)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SSI: TXD_DRIVE_EDGE register
// TX drive edge

// TXD drive edge
#define SSI_TXD_DRIVE_EDGE_TDE_LSB     0
#define SSI_TXD_DRIVE_EDGE_TDE_MASK    0x000000ff

//================================================================================================================================================================

#endif /* _REG_SSI_H_ */
