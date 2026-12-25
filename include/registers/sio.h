#ifndef _REG_SIO_H_
#define _REG_SIO_H_

/*
 *  RP2040 Single-cycle IO block register definitions
 *  Martin Kopka 2022
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
// interpolator instances
typedef struct {

    reg_t ACCUM0;              // Read/write access to accumulator 0
    reg_t ACCUM1;              // Read/write access to accumulator 1
    reg_t BASE0;               // Read/write access to BASE0 register.
    reg_t BASE1;               // Read/write access to BASE1 register.
    reg_t BASE2;               // Read/write access to BASE2 register.
    reg_t POP_LANE0;           // Read LANE0 result, and simultaneously write lane results to both accumulators (POP).
    reg_t POP_LANE1;           // Read LANE1 result, and simultaneously write lane results to both accumulators (POP).
    reg_t POP_FULL;            // Read FULL result, and simultaneously write lane results to both accumulators (POP).
    reg_t PEEK_LANE0;          // Read LANE0 result, without altering any internal state (PEEK).
    reg_t PEEK_LANE1;          // Read LANE1 result, without altering any internal state (PEEK).
    reg_t PEEK_FULL;           // Read FULL result, without altering any internal state (PEEK)
    reg_t CTRL_LANE0;          // Control register for lane 0
    reg_t CTRL_LANE1;          // Control register for lane 1
    reg_t ACCUM0_ADD;          // Values written here are atomically added to ACCUM0
    reg_t ACCUM1_ADD;          // Values written here are atomically added to ACCUM1
    reg_t BASE_1AND0;          // On write, the lower 16 bits go to BASE0, upper bits to BASE1 simultaneously.

} SIO_INTERP_t;

typedef struct {

    reg_t CPUID;               // Processor core identifier
    reg_t GPIO_IN;             // Input value for GPIO pins
    reg_t GPIO_HI_IN;          // Input value for QSPI pins

    uint32_t _RESERVED_0;

    reg_t GPIO_OUT;            // GPIO output value
    reg_t GPIO_OUT_SET;        // GPIO output value set
    reg_t GPIO_OUT_CLR;        // GPIO output value clear
    reg_t GPIO_OUT_XOR;        // GPIO output value XOR
    reg_t GPIO_OE;             // GPIO output enable
    reg_t GPIO_OE_SET;         // GPIO output enable set
    reg_t GPIO_OE_CLR;         // GPIO output enable clear
    reg_t GPIO_OE_XOR;         // GPIO output enable XOR

    reg_t GPIO_HI_OUT;         // QSPI output value
    reg_t GPIO_HI_OUT_SET;     // QSPI output value set
    reg_t GPIO_HI_OUT_CLR;     // QSPI output value clear
    reg_t GPIO_HI_OUT_XOR;     // QSPI output value XOR
    reg_t GPIO_HI_OE;          // QSPI output enable
    reg_t GPIO_HI_OE_SET;      // QSPI output enable set
    reg_t GPIO_HI_OE_CLR;      // QSPI output enable clear
    reg_t GPIO_HI_OE_XOR;      // QSPI output enable XOR

    reg_t FIFO_ST;             // Status register for inter-core FIFOs (mailboxes).
    reg_t FIFO_WR;             // Write access to this core’s TX FIFO
    reg_t FIFO_RD;             // Read access to this core’s RX FIFO

    reg_t SPINLOCK_ST;         // Spinlock state

    reg_t DIV_UDIVIDEND;       // Divider unsigned dividend
    reg_t DIV_UDIVISOR;        // Divider unsigned divisor
    reg_t DIV_SDIVIDEND;       // Divider signed dividend
    reg_t DIV_SDIVISOR;        // Divider signed divisor
    reg_t DIV_QUOTIENT;        // Divider result quotient
    reg_t DIV_REMAINDER;       // Divider result remainder
    reg_t DIV_CSR;             // Control and status register for divider.

    uint32_t _RESERVED_1;

    SIO_INTERP_t INTERP[2];    // interpolator 0 and 1

    reg_t SPINLOCK[32];        // Spinlock register

} SIO_t;

#define SIO ((SIO_t*)SIO_Base)       // SIO register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from SIO_Base
#define SIO_CPUID_Offset            0x000                   // Processor core identifier
#define SIO_GPIO_IN_Offset          0x004                   // Input value for GPIO pins
#define SIO_GPIO_HI_IN_Offset       0x008                   // Input value for QSPI pins
#define SIO_GPIO_OUT_Offset         0x010                   // GPIO output value
#define SIO_GPIO_OUT_SET_Offset     0x014                   // GPIO output value set
#define SIO_GPIO_OUT_CLR_Offset     0x018                   // GPIO output value clear
#define SIO_GPIO_OUT_XOR_Offset     0x01c                   // GPIO output value XOR
#define SIO_GPIO_OE_Offset          0x020                   // GPIO output enable
#define SIO_GPIO_OE_SET_Offset      0x024                   // GPIO output enable set
#define SIO_GPIO_OE_CLR_Offset      0x028                   // GPIO output enable clear
#define SIO_GPIO_OE_XOR_Offset      0x02c                   // GPIO output enable XOR
#define SIO_GPIO_HI_OUT_Offset      0x030                   // QSPI output value
#define SIO_GPIO_HI_OUT_SET_Offset  0x034                   // QSPI output value set
#define SIO_GPIO_HI_OUT_CLR_Offset  0x038                   // QSPI output value clear
#define SIO_GPIO_HI_OUT_XOR_Offset  0x03c                   // QSPI output value XOR
#define SIO_GPIO_HI_OE_Offset       0x040                   // QSPI output enable
#define SIO_GPIO_HI_OE_SET_Offset   0x044                   // QSPI output enable set
#define SIO_GPIO_HI_OE_CLR_Offset   0x048                   // QSPI output enable clear
#define SIO_GPIO_HI_OE_XOR_Offset   0x04c                   // QSPI output enable XOR
#define SIO_FIFO_ST_Offset          0x050                   // Status register for inter-core FIFOs (mailboxes).
#define SIO_FIFO_WR_Offset          0x054                   // Write access to this core’s TX FIFO
#define SIO_FIFO_RD_Offset          0x058                   // Read access to this core’s RX FIFO
#define SIO_SPINLOCK_ST_Offset      0x05c                   // Spinlock state
#define SIO_DIV_UDIVIDEND_Offset    0x060                   // Divider unsigned dividend
#define SIO_DIV_UDIVISOR_Offset     0x064                   // Divider unsigned divisor
#define SIO_DIV_SDIVIDEND_Offset    0x068                   // Divider signed dividend
#define SIO_DIV_SDIVISOR_Offset     0x06c                   // Divider signed divisor
#define SIO_DIV_QUOTIENT_Offset     0x070                   // Divider result quotient
#define SIO_DIV_REMAINDER_Offset    0x074                   // Divider result remainder
#define SIO_DIV_CSR_Offset          0x078                   // Control and status register for divider.
#define SIO_INTERP_Offset(n)        (0x080 + 0x40 * (n))    // interpolator 0 and 1
#define SIO_SPINLOCK_Offset(n)      (0x100 + 4 * (n))       // Spinlock register

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the SIO_INTERP_t sub-block, add to SIO_INTERP_Offset(n)
#define SIO_INTERP_ACCUM0_Offset      0x00    // Read/write access to accumulator 0
#define SIO_INTERP_ACCUM1_Offset      0x04    // Read/write access to accumulator 1
#define SIO_INTERP_BASE0_Offset       0x08    // Read/write access to BASE0 register.
#define SIO_INTERP_BASE1_Offset       0x0c    // Read/write access to BASE1 register.
#define SIO_INTERP_BASE2_Offset       0x10    // Read/write access to BASE2 register.
#define SIO_INTERP_POP_LANE0_Offset   0x14    // Read LANE0 result, and simultaneously write lane results to both accumulators (POP).
#define SIO_INTERP_POP_LANE1_Offset   0x18    // Read LANE1 result, and simultaneously write lane results to both accumulators (POP).
#define SIO_INTERP_POP_FULL_Offset    0x1c    // Read FULL result, and simultaneously write lane results to both accumulators (POP).
#define SIO_INTERP_PEEK_LANE0_Offset  0x20    // Read LANE0 result, without altering any internal state (PEEK).
#define SIO_INTERP_PEEK_LANE1_Offset  0x24    // Read LANE1 result, without altering any internal state (PEEK).
#define SIO_INTERP_PEEK_FULL_Offset   0x28    // Read FULL result, without altering any internal state (PEEK)
#define SIO_INTERP_CTRL_LANE0_Offset  0x2c    // Control register for lane 0
#define SIO_INTERP_CTRL_LANE1_Offset  0x30    // Control register for lane 1
#define SIO_INTERP_ACCUM0_ADD_Offset  0x34    // Values written here are atomically added to ACCUM0
#define SIO_INTERP_ACCUM1_ADD_Offset  0x38    // Values written here are atomically added to ACCUM1
#define SIO_INTERP_BASE_1AND0_Offset  0x3c    // On write, the lower 16 bits go to BASE0, upper bits to BASE1 simultaneously.

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(SIO_t, CPUID)             == SIO_CPUID_Offset,             "SIO_CPUID_Offset");
_Static_assert(offsetof(SIO_t, GPIO_IN)           == SIO_GPIO_IN_Offset,           "SIO_GPIO_IN_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_IN)        == SIO_GPIO_HI_IN_Offset,        "SIO_GPIO_HI_IN_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OUT)          == SIO_GPIO_OUT_Offset,          "SIO_GPIO_OUT_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OUT_SET)      == SIO_GPIO_OUT_SET_Offset,      "SIO_GPIO_OUT_SET_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OUT_CLR)      == SIO_GPIO_OUT_CLR_Offset,      "SIO_GPIO_OUT_CLR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OUT_XOR)      == SIO_GPIO_OUT_XOR_Offset,      "SIO_GPIO_OUT_XOR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OE)           == SIO_GPIO_OE_Offset,           "SIO_GPIO_OE_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OE_SET)       == SIO_GPIO_OE_SET_Offset,       "SIO_GPIO_OE_SET_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OE_CLR)       == SIO_GPIO_OE_CLR_Offset,       "SIO_GPIO_OE_CLR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_OE_XOR)       == SIO_GPIO_OE_XOR_Offset,       "SIO_GPIO_OE_XOR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OUT)       == SIO_GPIO_HI_OUT_Offset,       "SIO_GPIO_HI_OUT_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OUT_SET)   == SIO_GPIO_HI_OUT_SET_Offset,   "SIO_GPIO_HI_OUT_SET_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OUT_CLR)   == SIO_GPIO_HI_OUT_CLR_Offset,   "SIO_GPIO_HI_OUT_CLR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OUT_XOR)   == SIO_GPIO_HI_OUT_XOR_Offset,   "SIO_GPIO_HI_OUT_XOR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OE)        == SIO_GPIO_HI_OE_Offset,        "SIO_GPIO_HI_OE_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OE_SET)    == SIO_GPIO_HI_OE_SET_Offset,    "SIO_GPIO_HI_OE_SET_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OE_CLR)    == SIO_GPIO_HI_OE_CLR_Offset,    "SIO_GPIO_HI_OE_CLR_Offset");
_Static_assert(offsetof(SIO_t, GPIO_HI_OE_XOR)    == SIO_GPIO_HI_OE_XOR_Offset,    "SIO_GPIO_HI_OE_XOR_Offset");
_Static_assert(offsetof(SIO_t, FIFO_ST)           == SIO_FIFO_ST_Offset,           "SIO_FIFO_ST_Offset");
_Static_assert(offsetof(SIO_t, FIFO_WR)           == SIO_FIFO_WR_Offset,           "SIO_FIFO_WR_Offset");
_Static_assert(offsetof(SIO_t, FIFO_RD)           == SIO_FIFO_RD_Offset,           "SIO_FIFO_RD_Offset");
_Static_assert(offsetof(SIO_t, SPINLOCK_ST)       == SIO_SPINLOCK_ST_Offset,       "SIO_SPINLOCK_ST_Offset");
_Static_assert(offsetof(SIO_t, DIV_UDIVIDEND)     == SIO_DIV_UDIVIDEND_Offset,     "SIO_DIV_UDIVIDEND_Offset");
_Static_assert(offsetof(SIO_t, DIV_UDIVISOR)      == SIO_DIV_UDIVISOR_Offset,      "SIO_DIV_UDIVISOR_Offset");
_Static_assert(offsetof(SIO_t, DIV_SDIVIDEND)     == SIO_DIV_SDIVIDEND_Offset,     "SIO_DIV_SDIVIDEND_Offset");
_Static_assert(offsetof(SIO_t, DIV_SDIVISOR)      == SIO_DIV_SDIVISOR_Offset,      "SIO_DIV_SDIVISOR_Offset");
_Static_assert(offsetof(SIO_t, DIV_QUOTIENT)      == SIO_DIV_QUOTIENT_Offset,      "SIO_DIV_QUOTIENT_Offset");
_Static_assert(offsetof(SIO_t, DIV_REMAINDER)     == SIO_DIV_REMAINDER_Offset,     "SIO_DIV_REMAINDER_Offset");
_Static_assert(offsetof(SIO_t, DIV_CSR)           == SIO_DIV_CSR_Offset,           "SIO_DIV_CSR_Offset");
_Static_assert(offsetof(SIO_t, INTERP[0])         == SIO_INTERP_Offset(0),         "SIO_INTERP_Offset");
_Static_assert(offsetof(SIO_t, INTERP[1])         == SIO_INTERP_Offset(1),         "SIO_INTERP_Offset");
_Static_assert(offsetof(SIO_t, SPINLOCK[0])       == SIO_SPINLOCK_Offset(0),       "SIO_SPINLOCK_Offset");
_Static_assert(offsetof(SIO_t, SPINLOCK[31])      == SIO_SPINLOCK_Offset(31),      "SIO_SPINLOCK_Offset");
_Static_assert(offsetof(SIO_INTERP_t, ACCUM0)     == SIO_INTERP_ACCUM0_Offset,     "SIO_INTERP_ACCUM0_Offset");
_Static_assert(offsetof(SIO_INTERP_t, ACCUM1)     == SIO_INTERP_ACCUM1_Offset,     "SIO_INTERP_ACCUM1_Offset");
_Static_assert(offsetof(SIO_INTERP_t, BASE0)      == SIO_INTERP_BASE0_Offset,      "SIO_INTERP_BASE0_Offset");
_Static_assert(offsetof(SIO_INTERP_t, BASE1)      == SIO_INTERP_BASE1_Offset,      "SIO_INTERP_BASE1_Offset");
_Static_assert(offsetof(SIO_INTERP_t, BASE2)      == SIO_INTERP_BASE2_Offset,      "SIO_INTERP_BASE2_Offset");
_Static_assert(offsetof(SIO_INTERP_t, POP_LANE0)  == SIO_INTERP_POP_LANE0_Offset,  "SIO_INTERP_POP_LANE0_Offset");
_Static_assert(offsetof(SIO_INTERP_t, POP_LANE1)  == SIO_INTERP_POP_LANE1_Offset,  "SIO_INTERP_POP_LANE1_Offset");
_Static_assert(offsetof(SIO_INTERP_t, POP_FULL)   == SIO_INTERP_POP_FULL_Offset,   "SIO_INTERP_POP_FULL_Offset");
_Static_assert(offsetof(SIO_INTERP_t, PEEK_LANE0) == SIO_INTERP_PEEK_LANE0_Offset, "SIO_INTERP_PEEK_LANE0_Offset");
_Static_assert(offsetof(SIO_INTERP_t, PEEK_LANE1) == SIO_INTERP_PEEK_LANE1_Offset, "SIO_INTERP_PEEK_LANE1_Offset");
_Static_assert(offsetof(SIO_INTERP_t, PEEK_FULL)  == SIO_INTERP_PEEK_FULL_Offset,  "SIO_INTERP_PEEK_FULL_Offset");
_Static_assert(offsetof(SIO_INTERP_t, CTRL_LANE0) == SIO_INTERP_CTRL_LANE0_Offset, "SIO_INTERP_CTRL_LANE0_Offset");
_Static_assert(offsetof(SIO_INTERP_t, CTRL_LANE1) == SIO_INTERP_CTRL_LANE1_Offset, "SIO_INTERP_CTRL_LANE1_Offset");
_Static_assert(offsetof(SIO_INTERP_t, ACCUM0_ADD) == SIO_INTERP_ACCUM0_ADD_Offset, "SIO_INTERP_ACCUM0_ADD_Offset");
_Static_assert(offsetof(SIO_INTERP_t, ACCUM1_ADD) == SIO_INTERP_ACCUM1_ADD_Offset, "SIO_INTERP_ACCUM1_ADD_Offset");
_Static_assert(offsetof(SIO_INTERP_t, BASE_1AND0) == SIO_INTERP_BASE_1AND0_Offset, "SIO_INTERP_BASE_1AND0_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// SIO: GPIO_IN, GPIO_OUT, GPIO_OE registers and their SET / CLR / XOR aliases
// one bit per GPIO (bit n → GPIO n)
#define SIO_GPIO_Pos            0
#define SIO_GPIO_Msk            0x3fffffff      // GPIO0 - GPIO29

// SIO: GPIO_HI_IN, GPIO_HI_OUT, GPIO_HI_OE registers and their SET / CLR / XOR aliases
// one bit per QSPI pin
#define SIO_GPIO_HI_SCLK        _BIT(0)
#define SIO_GPIO_HI_SS          _BIT(1)
#define SIO_GPIO_HI_SD0         _BIT(2)
#define SIO_GPIO_HI_SD1         _BIT(3)
#define SIO_GPIO_HI_SD2         _BIT(4)
#define SIO_GPIO_HI_SD3         _BIT(5)
#define SIO_GPIO_HI_Pos         0
#define SIO_GPIO_HI_Msk         0x0000003f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SIO: FIFO_ST register
// Status register for inter-core FIFOs (mailboxes).
#define SIO_FIFO_ST_ROE         _BIT(3)     // Sticky flag indicating the RX FIFO was read when empty. This read was ignored by the FIFO.
#define SIO_FIFO_ST_WOF         _BIT(2)     // Sticky flag indicating the TX FIFO was written when full. This write was ignored by the FIFO.
#define SIO_FIFO_ST_RDY         _BIT(1)     // Value is 1 if this core’s TX FIFO is not full (i.e. if FIFO_WR is ready for more data)
#define SIO_FIFO_ST_VLD         _BIT(0)     // Value is 1 if this core’s RX FIFO is not empty (i.e. if FIFO_RD is valid)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SIO: DIV_CSR register
// Control and status register for divider.
#define SIO_DIV_CSR_DIRTY       _BIT(1)     // Changes to 1 when any register is written, and back to 0 when QUOTIENT is read.
#define SIO_DIV_CSR_READY       _BIT(0)     // Reads as 0 when a calculation is in progress, 1 otherwise.

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SIO: INTERPx_CTRL_LANEx register
// Lane control register
#define SIO_INTERP_CTRL_LANE_OVERF              _BIT(25)
#define SIO_INTERP_CTRL_LANE_OVERF1             _BIT(24)
#define SIO_INTERP_CTRL_LANE_OVERF0             _BIT(23)
#define SIO_INTERP_CTRL_LANE_CLAMP              _BIT(22)    // INTERP1 LANE0 only: clamp the LANE0 result between BASE0 (lower) and BASE1 (upper)
#define SIO_INTERP_CTRL_LANE_BLEND              _BIT(21)    // INTERP0 LANE0 only: blend mode

#define SIO_INTERP_CTRL_LANE_FORCE_MSB_Pos      19
#define SIO_INTERP_CTRL_LANE_FORCE_MSB_Msk      0x00180000

#define SIO_INTERP_CTRL_LANE_ADD_RAW            _BIT(18)
#define SIO_INTERP_CTRL_LANE_CROSS_RESULT       _BIT(17)
#define SIO_INTERP_CTRL_LANE_CROSS_INPUT        _BIT(16)
#define SIO_INTERP_CTRL_LANE_SIGNED             _BIT(15)

#define SIO_INTERP_CTRL_LANE_MASK_MSB_Pos       10
#define SIO_INTERP_CTRL_LANE_MASK_MSB_Msk       0x00007c00

#define SIO_INTERP_CTRL_LANE_MASK_LSB_Pos       5
#define SIO_INTERP_CTRL_LANE_MASK_LSB_Msk       0x000003e0

#define SIO_INTERP_CTRL_LANE_SHIFT_Pos          0
#define SIO_INTERP_CTRL_LANE_SHIFT_Msk          0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SIO: INTERPx_ACCUM0_ADD and INTERPx_ACCUM1_ADD registers
// Values written here are atomically added to ACCUMx. Reading yields the lane's raw shift and mask value (BASEx not added)
#define SIO_INTERP_ACCUM_ADD_Pos                0
#define SIO_INTERP_ACCUM_ADD_Msk                0x00ffffff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_SIO_H_ */