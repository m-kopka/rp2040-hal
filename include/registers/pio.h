#ifndef _REG_PIO_H_
#define _REG_PIO_H_

/*
 *  RP2040 PIO register definitions
 *  Martin Kopka 2026
 *
 *  RP2040 contains 2 identical PIO blocks. Each PIO block has dedicated connections to the bus fabric, GPIO and interrupt controller.
 *  • 4 state machines per block, each with a 4-word TX FIFO and a 4-word RX FIFO (joinable into one 8-word FIFO)
 *  • 32 instruction slots of shared program memory per block (write-only from the system side)
 *  • 8 state machine IRQ flags per block, flags 0-3 can be routed to the system interrupt lines PIOx_IRQ_0 and PIOx_IRQ_1
 *  • fractional clock divider per state machine (16.8 fixed point)
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#define PIO_SM_COUNT            4       // number of state machines per PIO block
#define PIO_INSTR_MEM_SIZE      32      // number of instruction slots per PIO block
#define PIO_FIFO_DEPTH          4       // depth of each TX and RX FIFO [words], 8 when joined

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

#ifndef __ASSEMBLER__
// state machine registers
typedef struct {

    reg_t CLKDIV;              // Clock divisor register for state machine n. Frequency = clock freq / (CLKDIV_INT + CLKDIV_FRAC / 256)
    reg_t EXECCTRL;            // Execution/behavioural settings for state machine n
    reg_t SHIFTCTRL;           // Control behaviour of the input/output shift registers for state machine n
    reg_t ADDR;                // Current instruction address of state machine n
    reg_t INSTR;               // Read to see the instruction currently addressed by the program counter. Write to execute an instruction immediately (including jumps) and then resume execution.
    reg_t PINCTRL;             // State machine pin control

} PIO_SM_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

// interrupt registers of one system IRQ line (PIOx_IRQ_0 or PIOx_IRQ_1)
typedef struct {

    reg_t INTE;                // Interrupt Enable
    reg_t INTF;                // Interrupt Force
    reg_t INTS;                // Interrupt status after masking & forcing

} PIO_INT_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    reg_t CTRL;                                // PIO control register
    reg_t FSTAT;                               // FIFO status register
    reg_t FDEBUG;                              // FIFO debug register
    reg_t FLEVEL;                              // FIFO levels
    reg_t TXF[PIO_SM_COUNT];                   // Direct write access to the TX FIFO for this state machine. Each write pushes one word to the FIFO.
    reg_t RXF[PIO_SM_COUNT];                   // Direct read access to the RX FIFO for this state machine. Each read pops one word from the FIFO.
    reg_t IRQ;                                 // State machine IRQ flags register. Write 1 to clear.
    reg_t IRQ_FORCE;                           // Writing a 1 to each of these bits will forcibly assert the corresponding IRQ flag
    reg_t INPUT_SYNC_BYPASS;                   // Bypass the 2-flipflop input synchronizer of each GPIO (bit n = GPIO n). 0 → sync enabled (default)
    reg_t DBG_PADOUT;                          // Read to sample the pad output values PIO is currently driving to the GPIOs
    reg_t DBG_PADOE;                           // Read to sample the pad output enables (direction) PIO is currently driving to the GPIOs
    reg_t DBG_CFGINFO;                         // The PIO hardware has some free parameters that may vary between chip products
    reg_t INSTR_MEM[PIO_INSTR_MEM_SIZE];       // Write-only access to instruction memory
    PIO_SM_t SM[PIO_SM_COUNT];                 // State machine registers
    reg_t INTR;                                // Raw Interrupts
    PIO_INT_t INT[2];                          // Interrupt control for PIOx_IRQ_0 and PIOx_IRQ_1

} PIO_t;

#define PIO0 ((PIO_t*)PIO0_Base)        // PIO0 register block
#define PIO1 ((PIO_t*)PIO1_Base)        // PIO1 register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from PIO0_Base or PIO1_Base
#define PIO_CTRL_Offset               0x000                   // PIO control register
#define PIO_FSTAT_Offset              0x004                   // FIFO status register
#define PIO_FDEBUG_Offset             0x008                   // FIFO debug register
#define PIO_FLEVEL_Offset             0x00c                   // FIFO levels
#define PIO_TXF_Offset(n)             (0x010 + 4 * (n))       // Direct write access to the TX FIFO for this state machine. Each write pushes one word to the FIFO.
#define PIO_RXF_Offset(n)             (0x020 + 4 * (n))       // Direct read access to the RX FIFO for this state machine. Each read pops one word from the FIFO.
#define PIO_IRQ_Offset                0x030                   // State machine IRQ flags register. Write 1 to clear.
#define PIO_IRQ_FORCE_Offset          0x034                   // Writing a 1 to each of these bits will forcibly assert the corresponding IRQ flag
#define PIO_INPUT_SYNC_BYPASS_Offset  0x038                   // Bypass the 2-flipflop input synchronizer of each GPIO (bit n = GPIO n). 0 → sync enabled (default)
#define PIO_DBG_PADOUT_Offset         0x03c                   // Read to sample the pad output values PIO is currently driving to the GPIOs
#define PIO_DBG_PADOE_Offset          0x040                   // Read to sample the pad output enables (direction) PIO is currently driving to the GPIOs
#define PIO_DBG_CFGINFO_Offset        0x044                   // The PIO hardware has some free parameters that may vary between chip products
#define PIO_INSTR_MEM_Offset(n)       (0x048 + 4 * (n))       // Write-only access to instruction memory
#define PIO_SM_Offset(n)              (0x0c8 + 0x18 * (n))    // State machine registers
#define PIO_INTR_Offset               0x128                   // Raw Interrupts
#define PIO_INT_Offset(n)             (0x12c + 0x0c * (n))    // Interrupt control for PIOx_IRQ_0 and PIOx_IRQ_1

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the PIO_SM_t sub-block, add to PIO_SM_Offset(n)
#define PIO_SM_CLKDIV_Offset     0x00    // Clock divisor register for state machine n. Frequency = clock freq / (CLKDIV_INT + CLKDIV_FRAC / 256)
#define PIO_SM_EXECCTRL_Offset   0x04    // Execution/behavioural settings for state machine n
#define PIO_SM_SHIFTCTRL_Offset  0x08    // Control behaviour of the input/output shift registers for state machine n
#define PIO_SM_ADDR_Offset       0x0c    // Current instruction address of state machine n
#define PIO_SM_INSTR_Offset      0x10    // Read to see the instruction currently addressed by the program counter. Write to execute an instruction immediately (including jumps) and then resume execution.
#define PIO_SM_PINCTRL_Offset    0x14    // State machine pin control

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the PIO_INT_t sub-block, add to PIO_INT_Offset(n)
#define PIO_INT_INTE_Offset  0x00    // Interrupt Enable
#define PIO_INT_INTF_Offset  0x04    // Interrupt Force
#define PIO_INT_INTS_Offset  0x08    // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(PIO_t, CTRL)                              == PIO_CTRL_Offset,                              "PIO_CTRL_Offset");
_Static_assert(offsetof(PIO_t, FSTAT)                             == PIO_FSTAT_Offset,                             "PIO_FSTAT_Offset");
_Static_assert(offsetof(PIO_t, FDEBUG)                            == PIO_FDEBUG_Offset,                            "PIO_FDEBUG_Offset");
_Static_assert(offsetof(PIO_t, FLEVEL)                            == PIO_FLEVEL_Offset,                            "PIO_FLEVEL_Offset");
_Static_assert(offsetof(PIO_t, TXF[0])                            == PIO_TXF_Offset(0),                            "PIO_TXF_Offset");
_Static_assert(offsetof(PIO_t, TXF[PIO_SM_COUNT - 1])             == PIO_TXF_Offset(PIO_SM_COUNT - 1),             "PIO_TXF_Offset");
_Static_assert(offsetof(PIO_t, RXF[0])                            == PIO_RXF_Offset(0),                            "PIO_RXF_Offset");
_Static_assert(offsetof(PIO_t, RXF[PIO_SM_COUNT - 1])             == PIO_RXF_Offset(PIO_SM_COUNT - 1),             "PIO_RXF_Offset");
_Static_assert(offsetof(PIO_t, IRQ)                               == PIO_IRQ_Offset,                               "PIO_IRQ_Offset");
_Static_assert(offsetof(PIO_t, IRQ_FORCE)                         == PIO_IRQ_FORCE_Offset,                         "PIO_IRQ_FORCE_Offset");
_Static_assert(offsetof(PIO_t, INPUT_SYNC_BYPASS)                 == PIO_INPUT_SYNC_BYPASS_Offset,                 "PIO_INPUT_SYNC_BYPASS_Offset");
_Static_assert(offsetof(PIO_t, DBG_PADOUT)                        == PIO_DBG_PADOUT_Offset,                        "PIO_DBG_PADOUT_Offset");
_Static_assert(offsetof(PIO_t, DBG_PADOE)                         == PIO_DBG_PADOE_Offset,                         "PIO_DBG_PADOE_Offset");
_Static_assert(offsetof(PIO_t, DBG_CFGINFO)                       == PIO_DBG_CFGINFO_Offset,                       "PIO_DBG_CFGINFO_Offset");
_Static_assert(offsetof(PIO_t, INSTR_MEM[0])                      == PIO_INSTR_MEM_Offset(0),                      "PIO_INSTR_MEM_Offset");
_Static_assert(offsetof(PIO_t, INSTR_MEM[PIO_INSTR_MEM_SIZE - 1]) == PIO_INSTR_MEM_Offset(PIO_INSTR_MEM_SIZE - 1), "PIO_INSTR_MEM_Offset");
_Static_assert(offsetof(PIO_t, SM[0])                             == PIO_SM_Offset(0),                             "PIO_SM_Offset");
_Static_assert(offsetof(PIO_t, SM[PIO_SM_COUNT - 1])              == PIO_SM_Offset(PIO_SM_COUNT - 1),              "PIO_SM_Offset");
_Static_assert(offsetof(PIO_t, INTR)                              == PIO_INTR_Offset,                              "PIO_INTR_Offset");
_Static_assert(offsetof(PIO_t, INT[0])                            == PIO_INT_Offset(0),                            "PIO_INT_Offset");
_Static_assert(offsetof(PIO_t, INT[1])                            == PIO_INT_Offset(1),                            "PIO_INT_Offset");
_Static_assert(offsetof(PIO_SM_t, CLKDIV)                         == PIO_SM_CLKDIV_Offset,                         "PIO_SM_CLKDIV_Offset");
_Static_assert(offsetof(PIO_SM_t, EXECCTRL)                       == PIO_SM_EXECCTRL_Offset,                       "PIO_SM_EXECCTRL_Offset");
_Static_assert(offsetof(PIO_SM_t, SHIFTCTRL)                      == PIO_SM_SHIFTCTRL_Offset,                      "PIO_SM_SHIFTCTRL_Offset");
_Static_assert(offsetof(PIO_SM_t, ADDR)                           == PIO_SM_ADDR_Offset,                           "PIO_SM_ADDR_Offset");
_Static_assert(offsetof(PIO_SM_t, INSTR)                          == PIO_SM_INSTR_Offset,                          "PIO_SM_INSTR_Offset");
_Static_assert(offsetof(PIO_SM_t, PINCTRL)                        == PIO_SM_PINCTRL_Offset,                        "PIO_SM_PINCTRL_Offset");
_Static_assert(offsetof(PIO_INT_t, INTE)                          == PIO_INT_INTE_Offset,                          "PIO_INT_INTE_Offset");
_Static_assert(offsetof(PIO_INT_t, INTF)                          == PIO_INT_INTF_Offset,                          "PIO_INT_INTF_Offset");
_Static_assert(offsetof(PIO_INT_t, INTS)                          == PIO_INT_INTS_Offset,                          "PIO_INT_INTS_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// PIO: CTRL register
// PIO control register
// the fields are 4 bits wide, bit n of each field controls state machine n

// Restart a state machine's clock divider from an initial phase of 0. Writing 1 to several bits at once synchronises their dividers. Self-clearing
#define PIO_CTRL_CLKDIV_RESTART_Pos     8
#define PIO_CTRL_CLKDIV_RESTART_Msk     0x00000f00

// Write 1 to instantly clear internal SM state (shift counters, ISR, OSR, delay counter, stalled instruction). Does not affect the PC, FIFOs or X/Y. Self-clearing
#define PIO_CTRL_SM_RESTART_Pos     4
#define PIO_CTRL_SM_RESTART_Msk     0x000000f0

// Enable/disable each of the four state machines by writing 1/0 to each of these four bits
#define PIO_CTRL_SM_ENABLE_Pos     0
#define PIO_CTRL_SM_ENABLE_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: FSTAT register
// FIFO status register
// the fields are 4 bits wide, bit n of each field belongs to state machine n

// State machine TX FIFO is empty
#define PIO_FSTAT_TXEMPTY_Pos     24
#define PIO_FSTAT_TXEMPTY_Msk     0x0f000000

// State machine TX FIFO is full
#define PIO_FSTAT_TXFULL_Pos     16
#define PIO_FSTAT_TXFULL_Msk     0x000f0000

// State machine RX FIFO is empty
#define PIO_FSTAT_RXEMPTY_Pos     8
#define PIO_FSTAT_RXEMPTY_Msk     0x00000f00

// State machine RX FIFO is full
#define PIO_FSTAT_RXFULL_Pos     0
#define PIO_FSTAT_RXFULL_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: FDEBUG register
// FIFO debug register
// the fields are 4 bits wide, bit n of each field belongs to state machine n

// State machine has stalled on empty TX FIFO during a blocking PULL, or an OUT with autopull enabled. Write 1 to clear
#define PIO_FDEBUG_TXSTALL_Pos     24
#define PIO_FDEBUG_TXSTALL_Msk     0x0f000000

// TX FIFO overflow (i.e. write-on-full by the system) has occurred. Write 1 to clear. The data is dropped
#define PIO_FDEBUG_TXOVER_Pos     16
#define PIO_FDEBUG_TXOVER_Msk     0x000f0000

// RX FIFO underflow (i.e. read-on-empty by the system) has occurred. Write 1 to clear. The returned data is undefined
#define PIO_FDEBUG_RXUNDER_Pos     8
#define PIO_FDEBUG_RXUNDER_Msk     0x00000f00

// State machine has stalled on full RX FIFO during a blocking PUSH, or an IN with autopush enabled. Also set by a nonblocking PUSH to a full FIFO (data dropped). Write 1 to clear
#define PIO_FDEBUG_RXSTALL_Pos     0
#define PIO_FDEBUG_RXSTALL_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: FLEVEL register
// FIFO levels

// number of words in the RX FIFO of state machine 3
#define PIO_FLEVEL_RX3_Pos     28
#define PIO_FLEVEL_RX3_Msk     0xf0000000

// number of words in the TX FIFO of state machine 3
#define PIO_FLEVEL_TX3_Pos     24
#define PIO_FLEVEL_TX3_Msk     0x0f000000

// number of words in the RX FIFO of state machine 2
#define PIO_FLEVEL_RX2_Pos     20
#define PIO_FLEVEL_RX2_Msk     0x00f00000

// number of words in the TX FIFO of state machine 2
#define PIO_FLEVEL_TX2_Pos     16
#define PIO_FLEVEL_TX2_Msk     0x000f0000

// number of words in the RX FIFO of state machine 1
#define PIO_FLEVEL_RX1_Pos     12
#define PIO_FLEVEL_RX1_Msk     0x0000f000

// number of words in the TX FIFO of state machine 1
#define PIO_FLEVEL_TX1_Pos     8
#define PIO_FLEVEL_TX1_Msk     0x00000f00

// number of words in the RX FIFO of state machine 0
#define PIO_FLEVEL_RX0_Pos     4
#define PIO_FLEVEL_RX0_Msk     0x000000f0

// number of words in the TX FIFO of state machine 0
#define PIO_FLEVEL_TX0_Pos     0
#define PIO_FLEVEL_TX0_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: IRQ and IRQ_FORCE registers
// State machine IRQ flags 0-7. IRQ: write 1 to clear, IRQ_FORCE: write 1 to set. Flags 0-3 are routed to the system interrupt lines

#define PIO_IRQ_Pos     0
#define PIO_IRQ_Msk     0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: DBG_CFGINFO register
// The PIO hardware has some free parameters that may vary between chip products. These should be provided in the chip datasheet, but are also exposed here

// The size of the instruction memory, measured in units of one instruction
#define PIO_DBG_CFGINFO_IMEM_SIZE_Pos     16
#define PIO_DBG_CFGINFO_IMEM_SIZE_Msk     0x003f0000

// The number of state machines this PIO instance is equipped with
#define PIO_DBG_CFGINFO_SM_COUNT_Pos     8
#define PIO_DBG_CFGINFO_SM_COUNT_Msk     0x00000f00

// The depth of the state machine TX/RX FIFOs, measured in words. Joining fifos via SHIFTCTRL_FJOIN gives one FIFO with double this depth
#define PIO_DBG_CFGINFO_FIFO_DEPTH_Pos     0
#define PIO_DBG_CFGINFO_FIFO_DEPTH_Msk     0x0000003f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: INSTR_MEM registers
// Write-only access to instruction memory

#define PIO_INSTR_MEM_Pos     0
#define PIO_INSTR_MEM_Msk     0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: SMx_CLKDIV register
// Clock divisor register for state machine n. Frequency = clock freq / (CLKDIV_INT + CLKDIV_FRAC / 256)

// Effective frequency is sysclk/(int + frac/256). Value of 0 is interpreted as 65536. If INT is 0, FRAC must also be 0
#define PIO_SM_CLKDIV_INT_Pos     16
#define PIO_SM_CLKDIV_INT_Msk     0xffff0000

// Fractional part of clock divisor
#define PIO_SM_CLKDIV_FRAC_Pos     8
#define PIO_SM_CLKDIV_FRAC_Msk     0x0000ff00

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: SMx_EXECCTRL register
// Execution/behavioural settings for state machine n

#define PIO_SM_EXECCTRL_EXEC_STALLED    _BIT(31)    // If 1, an instruction written to SMx_INSTR is stalled, and latched by the state machine. Will clear to 0 once this instruction completes
#define PIO_SM_EXECCTRL_SIDE_EN         _BIT(30)    // If 1, the MSB of the Delay/Side-set instruction field is used as side-set enable, rather than a side-set data bit
#define PIO_SM_EXECCTRL_SIDE_PINDIR     _BIT(29)    // If 1, side-set data is asserted to pin directions, instead of pin values

// The GPIO number to use as condition for JMP PIN. Unaffected by input mapping
#define PIO_SM_EXECCTRL_JMP_PIN_Pos     24
#define PIO_SM_EXECCTRL_JMP_PIN_Msk     0x1f000000

// Which data bit to use for inline OUT enable
#define PIO_SM_EXECCTRL_OUT_EN_SEL_Pos     19
#define PIO_SM_EXECCTRL_OUT_EN_SEL_Msk     0x00f80000

#define PIO_SM_EXECCTRL_INLINE_OUT_EN    _BIT(18)    // If 1, use a bit of OUT data as an auxiliary write enable When used in conjunction with OUT_STICKY, writes with an enable of 0 will deassert the latest pin write
#define PIO_SM_EXECCTRL_OUT_STICKY       _BIT(17)    // Continuously assert the most recent OUT/SET to the pins

// After reaching this address, execution is wrapped to wrap_bottom. If the instruction is a jump, and the jump condition is true, the jump takes priority
#define PIO_SM_EXECCTRL_WRAP_TOP_Pos     12
#define PIO_SM_EXECCTRL_WRAP_TOP_Msk     0x0001f000

// After reaching wrap_top, execution is wrapped to this address
#define PIO_SM_EXECCTRL_WRAP_BOTTOM_Pos     7
#define PIO_SM_EXECCTRL_WRAP_BOTTOM_Msk     0x00000f80

#define PIO_SM_EXECCTRL_STATUS_SEL    _BIT( 4)    // Comparison used for the MOV x, STATUS instruction. 0: all-ones if TX FIFO level < STATUS_N, 1: all-ones if RX FIFO level < STATUS_N

// Comparison level for the MOV x, STATUS instruction
#define PIO_SM_EXECCTRL_STATUS_N_Pos     0
#define PIO_SM_EXECCTRL_STATUS_N_Msk     0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: SMx_SHIFTCTRL register
// Control behaviour of the input/output shift registers for state machine n

#define PIO_SM_SHIFTCTRL_FJOIN_RX    _BIT(31)    // When 1, RX FIFO steals the TX FIFO's storage, and becomes twice as deep
#define PIO_SM_SHIFTCTRL_FJOIN_TX    _BIT(30)    // When 1, TX FIFO steals the RX FIFO's storage, and becomes twice as deep

// Number of bits shifted out of OSR before autopull, or conditional pull (PULL IFEMPTY), will take place. Write 0 for value of 32
#define PIO_SM_SHIFTCTRL_PULL_THRESH_Pos     25
#define PIO_SM_SHIFTCTRL_PULL_THRESH_Msk     0x3e000000

// Number of bits shifted into ISR before autopush, or conditional push (PUSH IFFULL), will take place. Write 0 for value of 32
#define PIO_SM_SHIFTCTRL_PUSH_THRESH_Pos     20
#define PIO_SM_SHIFTCTRL_PUSH_THRESH_Msk     0x01f00000

#define PIO_SM_SHIFTCTRL_OUT_SHIFTDIR    _BIT(19)    // 1 = shift out of output shift register to right. 0 = to left
#define PIO_SM_SHIFTCTRL_IN_SHIFTDIR     _BIT(18)    // 1 = shift input shift register to right (data enters from left). 0 = to left
#define PIO_SM_SHIFTCTRL_AUTOPULL        _BIT(17)    // Pull automatically when the output shift register is emptied, i.e. on or following an OUT instruction which causes the output shift counter to reach or exceed
#define PIO_SM_SHIFTCTRL_AUTOPUSH        _BIT(16)    // Push automatically when the input shift register is filled, i.e. on an IN instruction which causes the input shift counter to reach or exceed PUSH_THRESH

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: SMx_ADDR register
// Current instruction address of state machine n

#define PIO_SM_ADDR_Pos     0
#define PIO_SM_ADDR_Msk     0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: SMx_INSTR register
// Read the instruction currently addressed by the program counter, write to execute an instruction immediately

#define PIO_SM_INSTR_Pos     0
#define PIO_SM_INSTR_Msk     0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: SMx_PINCTRL register
// State machine pin control

// The number of MSBs of the Delay/Side-set instruction field which are used for side-set. Inclusive of the enable bit, if present. Minimum of 0 (all delay bits, no side-set) and maximum of 5 (all side-set, no delay)
#define PIO_SM_PINCTRL_SIDESET_COUNT_Pos     29
#define PIO_SM_PINCTRL_SIDESET_COUNT_Msk     0xe0000000

// The number of pins asserted by a SET. In the range 0 to 5 inclusive
#define PIO_SM_PINCTRL_SET_COUNT_Pos     26
#define PIO_SM_PINCTRL_SET_COUNT_Msk     0x1c000000

// The number of pins asserted by an OUT PINS, OUT PINDIRS or MOV PINS instruction. In the range 0 to 32 inclusive
#define PIO_SM_PINCTRL_OUT_COUNT_Pos     20
#define PIO_SM_PINCTRL_OUT_COUNT_Msk     0x03f00000

// The pin which is mapped to the least-significant bit of a state machine's IN data bus. Higher-numbered pins are mapped to consecutively more-significant data bits, with a modulo of 32 applied to pin number
#define PIO_SM_PINCTRL_IN_BASE_Pos     15
#define PIO_SM_PINCTRL_IN_BASE_Msk     0x000f8000

// The lowest-numbered pin that will be affected by a side-set operation. The MSBs of an instruction's side-set/delay field (up to 5, determined by SIDESET_COUNT) are used for side-set data, with the remaining LSBs used for delay. The least-significant bit of the side-set portion is the bit written to this pin, with more-significant bits written to higher-numbered pins
#define PIO_SM_PINCTRL_SIDESET_BASE_Pos     10
#define PIO_SM_PINCTRL_SIDESET_BASE_Msk     0x00007c00

// The lowest-numbered pin that will be affected by a SET PINS or SET PINDIRS instruction. The data written to this pin is the least-significant bit of the SET data
#define PIO_SM_PINCTRL_SET_BASE_Pos     5
#define PIO_SM_PINCTRL_SET_BASE_Msk     0x000003e0

// The lowest-numbered pin that will be affected by an OUT PINS, OUT PINDIRS or MOV PINS instruction. The data written to this pin will always be the least-significant bit of the OUT or MOV data
#define PIO_SM_PINCTRL_OUT_BASE_Pos     0
#define PIO_SM_PINCTRL_OUT_BASE_Msk     0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PIO: INTR, IRQx_INTE, IRQx_INTF and IRQx_INTS registers

#define PIO_INT_SM3             _BIT(11)    // state machine IRQ flag 3 is set
#define PIO_INT_SM2             _BIT(10)    // state machine IRQ flag 2 is set
#define PIO_INT_SM1             _BIT( 9)    // state machine IRQ flag 1 is set
#define PIO_INT_SM0             _BIT( 8)    // state machine IRQ flag 0 is set
#define PIO_INT_SM3_TXNFULL     _BIT( 7)    // TX FIFO of state machine 3 is not full
#define PIO_INT_SM2_TXNFULL     _BIT( 6)    // TX FIFO of state machine 2 is not full
#define PIO_INT_SM1_TXNFULL     _BIT( 5)    // TX FIFO of state machine 1 is not full
#define PIO_INT_SM0_TXNFULL     _BIT( 4)    // TX FIFO of state machine 0 is not full
#define PIO_INT_SM3_RXNEMPTY    _BIT( 3)    // RX FIFO of state machine 3 is not empty
#define PIO_INT_SM2_RXNEMPTY    _BIT( 2)    // RX FIFO of state machine 2 is not empty
#define PIO_INT_SM1_RXNEMPTY    _BIT( 1)    // RX FIFO of state machine 1 is not empty
#define PIO_INT_SM0_RXNEMPTY    _BIT( 0)    // RX FIFO of state machine 0 is not empty

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_PIO_H_ */
