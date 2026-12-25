#ifndef _REG_I2C_H_
#define _REG_I2C_H_

/*
 *  RP2040 I2C register definitions
 *  Martin Kopka 2023
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t CON;                  // I2C Control Register
    reg_t TAR;                  // I2C Target Address Register
    reg_t SAR;                  // I2C Slave Address Register
    uint32_t _RESERVED_0;
    reg_t DATA_CMD;             // I2C Rx/Tx Data Buffer and Command Register
    reg_t SS_SCL_HCNT;          // Standard Speed I2C Clock SCL High Count Register
    reg_t SS_SCL_LCNT;          // Standard Speed I2C Clock SCL Low Count Register
    reg_t FS_SCL_HCNT;          // Fast Mode or Fast Mode Plus I2C Clock SCL High Count Register
    reg_t FS_SCL_LCNT;          // Fast Mode or Fast Mode Plus I2C Clock SCL Low Count Register
    uint32_t _RESERVED_1[2];
    reg_t INTR_STAT;            // I2C Interrupt Status Register
    reg_t INTR_MASK;            // I2C Interrupt Mask Register
    reg_t RAW_INTR_STAT;        // I2C Raw Interrupt Status Register
    reg_t RX_TL;                // I2C Receive FIFO Threshold Register
    reg_t TX_TL;                // I2C Transmit FIFO Threshold Register
    reg_t CLR_INTR;             // Clear Combined and Individual Interrupt Register
    reg_t CLR_RX_UNDER;         // Clear RX_UNDER Interrupt Register
    reg_t CLR_RX_OVER;          // Clear RX_OVER Interrupt Register
    reg_t CLR_TX_OVER;          // Clear TX_OVER Interrupt Register
    reg_t CLR_RD_REQ;           // Clear RD_REQ Interrupt Register
    reg_t CLR_TX_ABRT;          // Clear TX_ABRT Interrupt Register
    reg_t CLR_RX_DONE;          // Clear RX_DONE Interrupt Register
    reg_t CLR_ACTIVITY;         // Clear ACTIVITY Interrupt Register
    reg_t CLR_STOP_DET;         // Clear STOP_DET Interrupt Register
    reg_t CLR_START_DET;        // Clear START_DET Interrupt Register
    reg_t CLR_GEN_CALL;         // Clear GEN_CALL Interrupt Register
    reg_t ENABLE;               // I2C ENABLE Register
    reg_t STATUS;               // I2C STATUS Register
    reg_t TXFLR;                // I2C Transmit FIFO Level Register
    reg_t RXFLR;                // I2C Receive FIFO Level Register
    reg_t SDA_HOLD;             // I2C SDA Hold Time Length Register
    reg_t TX_ABRT_SOURCE;       // I2C Transmit Abort Source Register
    reg_t SLV_DATA_NACK_ONLY;   // Generate Slave Data NACK Register
    reg_t DMA_CR;               // DMA Control Register
    reg_t DMA_TDLR;             // DMA Transmit Data Level Register
    reg_t DMA_RDLR;             // DMA Transmit Data Level Register
    reg_t SDA_SETUP;            // I2C SDA Setup Register
    reg_t ACK_GENERAL_CALL;     // I2C ACK General Call Register
    reg_t ENABLE_STATUS;        // I2C Enable Status Register
    reg_t FS_SPKLEN;            // I2C SS, FS or FM+ spike suppression limit
    uint32_t _RESERVED_2;
    reg_t CLR_RESTART_DET;      // Clear RESTART_DET Interrupt Register
    uint32_t _RESERVED_3[18];
    reg_t COMP_PARAM_1;         // Component Parameter Register 1
    reg_t COMP_VERSION;         // I2C Component Version Register
    reg_t COMP_TYPE;            // I2C Component Type Register

} I2C_t;

#define I2C0 ((I2C_t*)I2C0_Base)       // I2C0 register block
#define I2C1 ((I2C_t*)I2C1_Base)       // I2C1 register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from I2C0_Base or I2C1_Base
#define I2C_CON_Offset                 0x00    // I2C Control Register
#define I2C_TAR_Offset                 0x04    // I2C Target Address Register
#define I2C_SAR_Offset                 0x08    // I2C Slave Address Register
#define I2C_DATA_CMD_Offset            0x10    // I2C Rx/Tx Data Buffer and Command Register
#define I2C_SS_SCL_HCNT_Offset         0x14    // Standard Speed I2C Clock SCL High Count Register
#define I2C_SS_SCL_LCNT_Offset         0x18    // Standard Speed I2C Clock SCL Low Count Register
#define I2C_FS_SCL_HCNT_Offset         0x1c    // Fast Mode or Fast Mode Plus I2C Clock SCL High Count Register
#define I2C_FS_SCL_LCNT_Offset         0x20    // Fast Mode or Fast Mode Plus I2C Clock SCL Low Count Register
#define I2C_INTR_STAT_Offset           0x2c    // I2C Interrupt Status Register
#define I2C_INTR_MASK_Offset           0x30    // I2C Interrupt Mask Register
#define I2C_RAW_INTR_STAT_Offset       0x34    // I2C Raw Interrupt Status Register
#define I2C_RX_TL_Offset               0x38    // I2C Receive FIFO Threshold Register
#define I2C_TX_TL_Offset               0x3c    // I2C Transmit FIFO Threshold Register
#define I2C_CLR_INTR_Offset            0x40    // Clear Combined and Individual Interrupt Register
#define I2C_CLR_RX_UNDER_Offset        0x44    // Clear RX_UNDER Interrupt Register
#define I2C_CLR_RX_OVER_Offset         0x48    // Clear RX_OVER Interrupt Register
#define I2C_CLR_TX_OVER_Offset         0x4c    // Clear TX_OVER Interrupt Register
#define I2C_CLR_RD_REQ_Offset          0x50    // Clear RD_REQ Interrupt Register
#define I2C_CLR_TX_ABRT_Offset         0x54    // Clear TX_ABRT Interrupt Register
#define I2C_CLR_RX_DONE_Offset         0x58    // Clear RX_DONE Interrupt Register
#define I2C_CLR_ACTIVITY_Offset        0x5c    // Clear ACTIVITY Interrupt Register
#define I2C_CLR_STOP_DET_Offset        0x60    // Clear STOP_DET Interrupt Register
#define I2C_CLR_START_DET_Offset       0x64    // Clear START_DET Interrupt Register
#define I2C_CLR_GEN_CALL_Offset        0x68    // Clear GEN_CALL Interrupt Register
#define I2C_ENABLE_Offset              0x6c    // I2C ENABLE Register
#define I2C_STATUS_Offset              0x70    // I2C STATUS Register
#define I2C_TXFLR_Offset               0x74    // I2C Transmit FIFO Level Register
#define I2C_RXFLR_Offset               0x78    // I2C Receive FIFO Level Register
#define I2C_SDA_HOLD_Offset            0x7c    // I2C SDA Hold Time Length Register
#define I2C_TX_ABRT_SOURCE_Offset      0x80    // I2C Transmit Abort Source Register
#define I2C_SLV_DATA_NACK_ONLY_Offset  0x84    // Generate Slave Data NACK Register
#define I2C_DMA_CR_Offset              0x88    // DMA Control Register
#define I2C_DMA_TDLR_Offset            0x8c    // DMA Transmit Data Level Register
#define I2C_DMA_RDLR_Offset            0x90    // DMA Transmit Data Level Register
#define I2C_SDA_SETUP_Offset           0x94    // I2C SDA Setup Register
#define I2C_ACK_GENERAL_CALL_Offset    0x98    // I2C ACK General Call Register
#define I2C_ENABLE_STATUS_Offset       0x9c    // I2C Enable Status Register
#define I2C_FS_SPKLEN_Offset           0xa0    // I2C SS, FS or FM+ spike suppression limit
#define I2C_CLR_RESTART_DET_Offset     0xa8    // Clear RESTART_DET Interrupt Register
#define I2C_COMP_PARAM_1_Offset        0xf4    // Component Parameter Register 1
#define I2C_COMP_VERSION_Offset        0xf8    // I2C Component Version Register
#define I2C_COMP_TYPE_Offset           0xfc    // I2C Component Type Register

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(I2C_t, CON)                == I2C_CON_Offset,                "I2C_CON_Offset");
_Static_assert(offsetof(I2C_t, TAR)                == I2C_TAR_Offset,                "I2C_TAR_Offset");
_Static_assert(offsetof(I2C_t, SAR)                == I2C_SAR_Offset,                "I2C_SAR_Offset");
_Static_assert(offsetof(I2C_t, DATA_CMD)           == I2C_DATA_CMD_Offset,           "I2C_DATA_CMD_Offset");
_Static_assert(offsetof(I2C_t, SS_SCL_HCNT)        == I2C_SS_SCL_HCNT_Offset,        "I2C_SS_SCL_HCNT_Offset");
_Static_assert(offsetof(I2C_t, SS_SCL_LCNT)        == I2C_SS_SCL_LCNT_Offset,        "I2C_SS_SCL_LCNT_Offset");
_Static_assert(offsetof(I2C_t, FS_SCL_HCNT)        == I2C_FS_SCL_HCNT_Offset,        "I2C_FS_SCL_HCNT_Offset");
_Static_assert(offsetof(I2C_t, FS_SCL_LCNT)        == I2C_FS_SCL_LCNT_Offset,        "I2C_FS_SCL_LCNT_Offset");
_Static_assert(offsetof(I2C_t, INTR_STAT)          == I2C_INTR_STAT_Offset,          "I2C_INTR_STAT_Offset");
_Static_assert(offsetof(I2C_t, INTR_MASK)          == I2C_INTR_MASK_Offset,          "I2C_INTR_MASK_Offset");
_Static_assert(offsetof(I2C_t, RAW_INTR_STAT)      == I2C_RAW_INTR_STAT_Offset,      "I2C_RAW_INTR_STAT_Offset");
_Static_assert(offsetof(I2C_t, RX_TL)              == I2C_RX_TL_Offset,              "I2C_RX_TL_Offset");
_Static_assert(offsetof(I2C_t, TX_TL)              == I2C_TX_TL_Offset,              "I2C_TX_TL_Offset");
_Static_assert(offsetof(I2C_t, CLR_INTR)           == I2C_CLR_INTR_Offset,           "I2C_CLR_INTR_Offset");
_Static_assert(offsetof(I2C_t, CLR_RX_UNDER)       == I2C_CLR_RX_UNDER_Offset,       "I2C_CLR_RX_UNDER_Offset");
_Static_assert(offsetof(I2C_t, CLR_RX_OVER)        == I2C_CLR_RX_OVER_Offset,        "I2C_CLR_RX_OVER_Offset");
_Static_assert(offsetof(I2C_t, CLR_TX_OVER)        == I2C_CLR_TX_OVER_Offset,        "I2C_CLR_TX_OVER_Offset");
_Static_assert(offsetof(I2C_t, CLR_RD_REQ)         == I2C_CLR_RD_REQ_Offset,         "I2C_CLR_RD_REQ_Offset");
_Static_assert(offsetof(I2C_t, CLR_TX_ABRT)        == I2C_CLR_TX_ABRT_Offset,        "I2C_CLR_TX_ABRT_Offset");
_Static_assert(offsetof(I2C_t, CLR_RX_DONE)        == I2C_CLR_RX_DONE_Offset,        "I2C_CLR_RX_DONE_Offset");
_Static_assert(offsetof(I2C_t, CLR_ACTIVITY)       == I2C_CLR_ACTIVITY_Offset,       "I2C_CLR_ACTIVITY_Offset");
_Static_assert(offsetof(I2C_t, CLR_STOP_DET)       == I2C_CLR_STOP_DET_Offset,       "I2C_CLR_STOP_DET_Offset");
_Static_assert(offsetof(I2C_t, CLR_START_DET)      == I2C_CLR_START_DET_Offset,      "I2C_CLR_START_DET_Offset");
_Static_assert(offsetof(I2C_t, CLR_GEN_CALL)       == I2C_CLR_GEN_CALL_Offset,       "I2C_CLR_GEN_CALL_Offset");
_Static_assert(offsetof(I2C_t, ENABLE)             == I2C_ENABLE_Offset,             "I2C_ENABLE_Offset");
_Static_assert(offsetof(I2C_t, STATUS)             == I2C_STATUS_Offset,             "I2C_STATUS_Offset");
_Static_assert(offsetof(I2C_t, TXFLR)              == I2C_TXFLR_Offset,              "I2C_TXFLR_Offset");
_Static_assert(offsetof(I2C_t, RXFLR)              == I2C_RXFLR_Offset,              "I2C_RXFLR_Offset");
_Static_assert(offsetof(I2C_t, SDA_HOLD)           == I2C_SDA_HOLD_Offset,           "I2C_SDA_HOLD_Offset");
_Static_assert(offsetof(I2C_t, TX_ABRT_SOURCE)     == I2C_TX_ABRT_SOURCE_Offset,     "I2C_TX_ABRT_SOURCE_Offset");
_Static_assert(offsetof(I2C_t, SLV_DATA_NACK_ONLY) == I2C_SLV_DATA_NACK_ONLY_Offset, "I2C_SLV_DATA_NACK_ONLY_Offset");
_Static_assert(offsetof(I2C_t, DMA_CR)             == I2C_DMA_CR_Offset,             "I2C_DMA_CR_Offset");
_Static_assert(offsetof(I2C_t, DMA_TDLR)           == I2C_DMA_TDLR_Offset,           "I2C_DMA_TDLR_Offset");
_Static_assert(offsetof(I2C_t, DMA_RDLR)           == I2C_DMA_RDLR_Offset,           "I2C_DMA_RDLR_Offset");
_Static_assert(offsetof(I2C_t, SDA_SETUP)          == I2C_SDA_SETUP_Offset,          "I2C_SDA_SETUP_Offset");
_Static_assert(offsetof(I2C_t, ACK_GENERAL_CALL)   == I2C_ACK_GENERAL_CALL_Offset,   "I2C_ACK_GENERAL_CALL_Offset");
_Static_assert(offsetof(I2C_t, ENABLE_STATUS)      == I2C_ENABLE_STATUS_Offset,      "I2C_ENABLE_STATUS_Offset");
_Static_assert(offsetof(I2C_t, FS_SPKLEN)          == I2C_FS_SPKLEN_Offset,          "I2C_FS_SPKLEN_Offset");
_Static_assert(offsetof(I2C_t, CLR_RESTART_DET)    == I2C_CLR_RESTART_DET_Offset,    "I2C_CLR_RESTART_DET_Offset");
_Static_assert(offsetof(I2C_t, COMP_PARAM_1)       == I2C_COMP_PARAM_1_Offset,       "I2C_COMP_PARAM_1_Offset");
_Static_assert(offsetof(I2C_t, COMP_VERSION)       == I2C_COMP_VERSION_Offset,       "I2C_COMP_VERSION_Offset");
_Static_assert(offsetof(I2C_t, COMP_TYPE)          == I2C_COMP_TYPE_Offset,          "I2C_COMP_TYPE_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// I2C: CON register
// I2C Control Register

#define I2C_CON_STOP_DET_IF_MASTER_ACTIVE   _BIT(10)
#define I2C_CON_RX_FIFO_FULL_HLD_CTRL       _BIT(9)
#define I2C_CON_TX_EMPTY_CTRL               _BIT(8)
#define I2C_CON_STOP_DET_IFADDRESSED        _BIT(7)
#define I2C_CON_IC_SLAVE_DISABLE            _BIT(6)
#define I2C_CON_IC_RESTART_EN               _BIT(5)
#define I2C_CON_IC_10BITADDR_MASTER         _BIT(4)
#define I2C_CON_IC_10BITADDR_SLAVE          _BIT(3)

#define I2C_CON_SPEED_Pos           1
#define I2C_CON_SPEED_Msk           0x00000006
#define I2C_CON_SPEED_Val_STANDARD  (0x1 << I2C_CON_SPEED_Pos)
#define I2C_CON_SPEED_Val_FAST      (0x2 << I2C_CON_SPEED_Pos)
#define I2C_CON_SPEED_Val_HIGH      (0x3 << I2C_CON_SPEED_Pos)

#define I2C_CON_MASTER_MODE     _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: TAR register
// I2C Target Address Register

#define I2C_TAR_SPECIAL         _BIT(11)
#define I2C_TAR_GC_OR_START     _BIT(10)

#define I2C_TAR_IC_TAR_Pos      0
#define I2C_TAR_IC_TAR_Msk      0x000003ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: DATA_CMD register
// I2C Rx/Tx Data Buffer and Command Register

#define I2C_DATA_CMD_FIRST_DATA_BYTE    _BIT(11)
#define I2C_DATA_CMD_RESTART            _BIT(10)
#define I2C_DATA_CMD_STOP               _BIT(9)
#define I2C_DATA_CMD_CMD                _BIT(8)

#define I2C_DATA_CMD_DAT_Pos    0
#define I2C_DATA_CMD_DAT_Msk    0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: INTR_STAT, INTR_MASK and RAW_INTR_STAT registers
// CAUTION: INTR_MASK bit = 1 → interrupt enabled (unmasked), bit = 0 → interrupt masked. Reset value 0x8ff

#define I2C_INTR_RESTART_DET        _BIT(12)
#define I2C_INTR_GEN_CALL           _BIT(11)
#define I2C_INTR_START_DET          _BIT(10)
#define I2C_INTR_STOP_DET           _BIT(9)
#define I2C_INTR_ACTIVITY           _BIT(8)
#define I2C_INTR_RX_DONE            _BIT(7)
#define I2C_INTR_TX_ABRT            _BIT(6)
#define I2C_INTR_RD_REQ             _BIT(5)
#define I2C_INTR_TX_EMPTY           _BIT(4)
#define I2C_INTR_TX_OVER            _BIT(3)
#define I2C_INTR_RX_FULL            _BIT(2)
#define I2C_INTR_RX_OVER            _BIT(1)
#define I2C_INTR_RX_UNDER           _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: ENABLE register
// I2C Enable Register

#define I2C_ENABLE_TX_CMD_BLOCK     _BIT(2)
#define I2C_ENABLE_ABORT            _BIT(1)
#define I2C_ENABLE_ENABLE           _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: STATUS register
// I2C Status Register

#define I2C_STATUS_SLV_ACTIVITY     _BIT(6)
#define I2C_STATUS_MST_ACTIVITY     _BIT(5)
#define I2C_STATUS_RFF              _BIT(4)
#define I2C_STATUS_RFNE             _BIT(3)
#define I2C_STATUS_TFE              _BIT(2)
#define I2C_STATUS_TFNF             _BIT(1)
#define I2C_STATUS_ACTIVITY         _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: SAR register
// I2C Slave Address Register. Can be written only when the I2C interface is disabled (ENABLE_ENABLE = 0)
#define I2C_SAR_IC_SAR_Pos          0
#define I2C_SAR_IC_SAR_Msk          0x000003ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: SS_SCL_HCNT, SS_SCL_LCNT, FS_SCL_HCNT and FS_SCL_LCNT registers
// SCL clock high / low period count for standard speed and fast mode (plus) [ic_clk cycles]
// can be written only when the I2C interface is disabled. HCNT must be > IC_FS_SPKLEN + 5, LCNT must be > IC_FS_SPKLEN + 7
#define I2C_SCL_CNT_Pos             0
#define I2C_SCL_CNT_Msk             0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: RX_TL and TX_TL registers
// Receive / transmit FIFO threshold level. RX_FULL is raised when RX FIFO level > RX_TL, TX_EMPTY is raised when TX FIFO level <= TX_TL
#define I2C_TL_Pos                  0
#define I2C_TL_Msk                  0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: TXFLR and RXFLR registers
// Transmit / receive FIFO level. Contains the number of valid data entries in the FIFO (FIFO depth 16)
#define I2C_FLR_Pos                 0
#define I2C_FLR_Msk                 0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: CLR_INTR, CLR_RX_UNDER, CLR_RX_OVER, CLR_TX_OVER, CLR_RD_REQ, CLR_TX_ABRT, CLR_RX_DONE, CLR_ACTIVITY, CLR_STOP_DET, CLR_START_DET, CLR_GEN_CALL and CLR_RESTART_DET
// Read the register to clear the corresponding interrupt (CLR_INTR clears all of them). Bit 0 returns the state before clearing

// I2C: SDA_HOLD register
// I2C SDA Hold Time Length Register The bits [15:0] of this register are used to control the hold time of SDA during transmit in both slave and master mode (after SCL goes

// Sets the required SDA hold time in units of ic_clk period, when DW_apb_i2c acts as a receiver
#define I2C_SDA_HOLD_IC_SDA_RX_HOLD_Pos     16
#define I2C_SDA_HOLD_IC_SDA_RX_HOLD_Msk     0x00ff0000

// Sets the required SDA hold time in units of ic_clk period, when DW_apb_i2c acts as a transmitter
#define I2C_SDA_HOLD_IC_SDA_TX_HOLD_Pos     0
#define I2C_SDA_HOLD_IC_SDA_TX_HOLD_Msk     0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: TX_ABRT_SOURCE register
// I2C Transmit Abort Source Register. Indicates the source of the TX_ABRT bit. Except for bit 9 it is cleared whenever CLR_TX_ABRT or CLR_INTR is read

// Number of TX FIFO data commands which are flushed due to TX_ABRT interrupt. It is cleared whenever I2C is disabled
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_Pos     23
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_Msk     0xff800000

#define I2C_TX_ABRT_SOURCE_ABRT_USER_ABRT          _BIT(16)    // Master has detected the transfer abort (ENABLE_ABORT)
#define I2C_TX_ABRT_SOURCE_ABRT_SLVRD_INTX         _BIT(15)    // Slave: processor responded to a slave read request by writing a read command (CMD = 1) to DATA_CMD
#define I2C_TX_ABRT_SOURCE_ABRT_SLV_ARBLOST        _BIT(14)    // Slave lost the bus while transmitting data to a remote master (ARB_LOST is set at the same time)
#define I2C_TX_ABRT_SOURCE_ABRT_SLVFLUSH_TXFIFO    _BIT(13)    // Slave received a read command while old data was in the TX FIFO, the FIFO is flushed
#define I2C_TX_ABRT_SOURCE_ARB_LOST                _BIT(12)    // Master has lost arbitration, or the slave transmitter has lost arbitration if ABRT_SLV_ARBLOST is also set
#define I2C_TX_ABRT_SOURCE_ABRT_MASTER_DIS         _BIT(11)    // User tried to initiate a master operation with the master mode disabled
#define I2C_TX_ABRT_SOURCE_ABRT_10B_RD_NORSTRT     _BIT(10)    // Restart is disabled (CON_IC_RESTART_EN = 0) and the master sends a read command in 10-bit addressing mode
#define I2C_TX_ABRT_SOURCE_ABRT_SBYTE_NORSTRT      _BIT( 9)    // Restart is disabled and the user tries to send a START byte. To clear, fix the source first (see datasheet)
#define I2C_TX_ABRT_SOURCE_ABRT_HS_NORSTRT         _BIT( 8)    // Restart is disabled and the user tries to use the master to transfer data in High Speed mode
#define I2C_TX_ABRT_SOURCE_ABRT_SBYTE_ACKDET       _BIT( 7)    // Master has sent a START byte and the START byte was acknowledged (wrong behavior)
#define I2C_TX_ABRT_SOURCE_ABRT_HS_ACKDET          _BIT( 6)    // Master is in High Speed mode and the High Speed master code was acknowledged (wrong behavior)
#define I2C_TX_ABRT_SOURCE_ABRT_GCALL_READ         _BIT( 5)    // Master sent a General Call but the byte following it was programmed to be a read
#define I2C_TX_ABRT_SOURCE_ABRT_GCALL_NOACK        _BIT( 4)    // Master sent a General Call and no slave on the bus acknowledged it
#define I2C_TX_ABRT_SOURCE_ABRT_TXDATA_NOACK       _BIT( 3)    // Master received an ACK for the address, but a data byte following it was not acknowledged
#define I2C_TX_ABRT_SOURCE_ABRT_10ADDR2_NOACK      _BIT( 2)    // Master is in 10-bit address mode and the second address byte was not acknowledged by any slave
#define I2C_TX_ABRT_SOURCE_ABRT_10ADDR1_NOACK      _BIT( 1)    // Master is in 10-bit address mode and the first address byte was not acknowledged by any slave
#define I2C_TX_ABRT_SOURCE_ABRT_7B_ADDR_NOACK      _BIT( 0)    // Master is in 7-bit addressing mode and the address sent was not acknowledged by any slave

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: SLV_DATA_NACK_ONLY register
// Generate Slave Data NACK Register The register is used to generate a NACK for the data part of a transfer when DW_apb_i2c is acting as a slave-receiver

#define I2C_SLV_DATA_NACK_ONLY_NACK    _BIT(0)    // Generate NACK for the data part of a transfer when acting as a slave-receiver

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: DMA_CR register
// DMA Control Register The register is used to enable the DMA Controller interface operation

#define I2C_DMA_CR_TDMAE    _BIT(1)    // Transmit DMA Enable
#define I2C_DMA_CR_RDMAE    _BIT(0)    // Receive DMA Enable

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: DMA_TDLR register
// DMA Transmit Data Level Register

// Transmit Data Level. dma_tx_req is generated when the number of entries in the TX FIFO <= DMATDL
#define I2C_DMA_TDLR_DMATDL_Pos     0
#define I2C_DMA_TDLR_DMATDL_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: DMA_RDLR register
// I2C Receive Data Level Register

// Receive Data Level. dma_rx_req is generated when the number of entries in the RX FIFO >= DMARDL + 1
#define I2C_DMA_RDLR_DMARDL_Pos     0
#define I2C_DMA_RDLR_DMARDL_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: SDA_SETUP register
// I2C SDA Setup Register This register controls the amount of time delay (in terms of number of ic_clk clock periods) introduced in the rising edge of SCL - relative to

// SDA setup time in ic_clk periods (used when servicing a read request as slave-transmitter), minimum value 2
#define I2C_SDA_SETUP_SDA_SETUP_Pos     0
#define I2C_SDA_SETUP_SDA_SETUP_Msk     0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: ACK_GENERAL_CALL register
// I2C ACK General Call Register The register controls whether DW_apb_i2c responds with a ACK or NACK when it receives an I2C General Call address

#define I2C_ACK_GENERAL_CALL_ACK_GEN_CALL    _BIT(0)    // ACK General Call. 1: respond with ACK to a General Call, 0: respond with NACK

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: ENABLE_STATUS register
// I2C Enable Status Register The register is used to report the DW_apb_i2c hardware status when the IC_ENABLE[0] register is set from 1 to 0; that is, when DW_apb_i2c is

#define I2C_ENABLE_STATUS_SLV_RX_DATA_LOST           _BIT(2)    // Slave-receiver operation has been aborted with at least one data byte received due to clearing ENABLE_ENABLE
#define I2C_ENABLE_STATUS_SLV_DISABLED_WHILE_BUSY    _BIT(1)    // Potential or active slave operation has been aborted due to clearing ENABLE_ENABLE
#define I2C_ENABLE_STATUS_IC_EN                      _BIT(0)    // ic_en status. 1: enabled, 0: disabled (it is safe to write the configuration registers)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// I2C: FS_SPKLEN register
// I2C SS, FS or FM+ spike suppression limit This register is used to store the duration, measured in ic_clk cycles, of the longest spike that is filtered out by the spike

// Duration of the longest spike that is filtered out by the spike suppression logic [ic_clk cycles], must be >= 1
#define I2C_FS_SPKLEN_IC_FS_SPKLEN_Pos     0
#define I2C_FS_SPKLEN_IC_FS_SPKLEN_Msk     0x000000ff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_I2C_H_ */
