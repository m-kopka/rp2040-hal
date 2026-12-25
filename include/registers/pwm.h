#ifndef _REG_PWM_H_
#define _REG_PWM_H_

/*
 *  RP2040 PWM register definitions
 *  Martin Kopka 2022
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#define PWM_CH_COUNT    8       // number of PWM channels (slices in the datasheet)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

#ifndef __ASSEMBLER__
typedef struct {

    reg_t CSR;     // Control and status register
    reg_t DIV;     // INT and FRAC form a fixed-point fractional number. Counting rate is system clock frequency divided by this number.
    reg_t CTR;     // Direct access to the PWM counter
    reg_t CC;      // Counter compare values
    reg_t TOP;     // Counter wrap value

} PWM_CH_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    PWM_CH_t CH[PWM_CH_COUNT];
    reg_t EN;                          // This register aliases the CSR_EN bits for all channels. Writing to this register allows multiple channels to be enabled or disabled simultaneously, so they can run in perfect sync.
    reg_t INTR;                        // Raw Interrupts
    reg_t INTE;                        // Interrupt Enable
    reg_t INTF;                        // Interrupt Force
    reg_t INTS;                        // Interrupt status after masking & forcing

} PWM_t;

#define PWM ((PWM_t*)PWM_Base)       // PWM register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from PWM_Base
#define PWM_CH_Offset(n)  (0x00 + 0x14 * (n))
#define PWM_EN_Offset     0xa0                   // This register aliases the CSR_EN bits for all channels. Writing to this register allows multiple channels to be enabled or disabled simultaneously, so they can run in perfect sync.
#define PWM_INTR_Offset   0xa4                   // Raw Interrupts
#define PWM_INTE_Offset   0xa8                   // Interrupt Enable
#define PWM_INTF_Offset   0xac                   // Interrupt Force
#define PWM_INTS_Offset   0xb0                   // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the PWM_CH_t sub-block, add to PWM_CH_Offset(n)
#define PWM_CH_CSR_Offset  0x00    // Control and status register
#define PWM_CH_DIV_Offset  0x04    // INT and FRAC form a fixed-point fractional number. Counting rate is system clock frequency divided by this number.
#define PWM_CH_CTR_Offset  0x08    // Direct access to the PWM counter
#define PWM_CH_CC_Offset   0x0c    // Counter compare values
#define PWM_CH_TOP_Offset  0x10    // Counter wrap value

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(PWM_t, CH[0])                == PWM_CH_Offset(0),                "PWM_CH_Offset");
_Static_assert(offsetof(PWM_t, CH[PWM_CH_COUNT - 1]) == PWM_CH_Offset(PWM_CH_COUNT - 1), "PWM_CH_Offset");
_Static_assert(offsetof(PWM_t, EN)                   == PWM_EN_Offset,                   "PWM_EN_Offset");
_Static_assert(offsetof(PWM_t, INTR)                 == PWM_INTR_Offset,                 "PWM_INTR_Offset");
_Static_assert(offsetof(PWM_t, INTE)                 == PWM_INTE_Offset,                 "PWM_INTE_Offset");
_Static_assert(offsetof(PWM_t, INTF)                 == PWM_INTF_Offset,                 "PWM_INTF_Offset");
_Static_assert(offsetof(PWM_t, INTS)                 == PWM_INTS_Offset,                 "PWM_INTS_Offset");
_Static_assert(offsetof(PWM_CH_t, CSR)               == PWM_CH_CSR_Offset,               "PWM_CH_CSR_Offset");
_Static_assert(offsetof(PWM_CH_t, DIV)               == PWM_CH_DIV_Offset,               "PWM_CH_DIV_Offset");
_Static_assert(offsetof(PWM_CH_t, CTR)               == PWM_CH_CTR_Offset,               "PWM_CH_CTR_Offset");
_Static_assert(offsetof(PWM_CH_t, CC)                == PWM_CH_CC_Offset,                "PWM_CH_CC_Offset");
_Static_assert(offsetof(PWM_CH_t, TOP)               == PWM_CH_TOP_Offset,               "PWM_CH_TOP_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// PWM: CSR register
// Control and status register
#define PWM_CSR_PH_ADV          _BIT(7)     // Advance the phase of the counter by 1 count, while it is running
#define PWM_CSR_PH_RET          _BIT(6)     // Retard the phase of the counter by 1 count, while it is running

// clock divider mode
#define PWM_CSR_DIVMODE_Pos         4
#define PWM_CSR_DIVMODE_Msk         0x00000030
#define PWM_CSR_DIVMODE_Val_DIV     (0x0 << PWM_CSR_DIVMODE_Pos)    // Free-running counting at rate dictated by fractional divider
#define PWM_CSR_DIVMODE_Val_LEVEL   (0x1 << PWM_CSR_DIVMODE_Pos)    // Fractional divider operation is gated by the PWM B pin
#define PWM_CSR_DIVMODE_Val_RISE    (0x2 << PWM_CSR_DIVMODE_Pos)    // Counter advances with each rising edge of the PWM B pin
#define PWM_CSR_DIVMODE_Val_FALL    (0x3 << PWM_CSR_DIVMODE_Pos)    // Counter advances with each falling edge of the PWM B pin

#define PWM_CSR_B_INV           _BIT(3)     // Invert output B
#define PWM_CSR_A_INV           _BIT(2)     // Invert output A
#define PWM_CSR_PH_CORRECT      _BIT(1)     // 1: Enable phase-correct modulation. 0: Trailing-edge
#define PWM_CSR_EN              _BIT(0)     // Enable the PWM channel

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM: DIV register
// INT and FRAC form a fixed-point fractional number. Counting rate is system clock frequency divided by this number.
#define PWM_DIV_INT_Pos     4
#define PWM_DIV_INT_Msk     0x00000ff0

#define PWM_DIV_FRAC_Pos    0
#define PWM_DIV_FRAC_Msk    0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM: CTR register
// Direct access to the PWM counter
#define PWM_CTR_Pos         0
#define PWM_CTR_Msk         0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM: CC register
// Counter compare values
#define PWM_CC_B_Pos        16
#define PWM_CC_B_Msk        0xffff0000

#define PWM_CC_A_Pos        0
#define PWM_CC_A_Msk        0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM: TOP register
// Counter wrap value
#define PWM_TOP_Pos         0
#define PWM_TOP_Msk         0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// PWM: EN, INTR, INTE, INTF and INTS registers
// EN aliases the CSR_EN bits for all channels, the interrupt registers have one wrap interrupt bit per channel
#define PWM_CH7     _BIT(7)
#define PWM_CH6     _BIT(6)
#define PWM_CH5     _BIT(5)
#define PWM_CH4     _BIT(4)
#define PWM_CH3     _BIT(3)
#define PWM_CH2     _BIT(2)
#define PWM_CH1     _BIT(1)
#define PWM_CH0     _BIT(0)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_PWM_H_ */