#ifndef _REG_VREG_H_
#define _REG_VREG_H_

/*
 *  RP2040 Core supply regulator and chip reset register definitions
 *  Martin Kopka 2024
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t VREG;         // Voltage regulator control and status
    reg_t BOD;          // Brown-out detection control
    reg_t CHIP_RESET;   // Chip reset control and status

} VREG_t;

#define VREG_AND_CHIP_RESET ((VREG_t*)VREG_AND_CHIP_RESET_Base)       // VREG_AND_CHIP_RESET register block (not named VREG, that would clash with the VREG register member)
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from VREG_AND_CHIP_RESET_Base
#define VREG_VREG_Offset        0x00    // Voltage regulator control and status
#define VREG_BOD_Offset         0x04    // Brown-out detection control
#define VREG_CHIP_RESET_Offset  0x08    // Chip reset control and status

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(VREG_t, VREG)       == VREG_VREG_Offset,       "VREG_VREG_Offset");
_Static_assert(offsetof(VREG_t, BOD)        == VREG_BOD_Offset,        "VREG_BOD_Offset");
_Static_assert(offsetof(VREG_t, CHIP_RESET) == VREG_CHIP_RESET_Offset, "VREG_CHIP_RESET_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// VREG: VREG register
// Voltage regulator control and status
#define VREG_VREG_ROK           _BIT(12)    // regulation status 0=not in regulation, 1=in regulation

/* output voltage select 
0000 to 0101 - 0.80V
0110 - 0.85V
0111 - 0.90V
1000 - 0.95V
1001 - 1.00V
1010 - 1.05V
1011 - 1.10V (default)
1100 - 1.15V
1101 - 1.20V
1110 - 1.25V
1111 - 1.30V */
#define VREG_VREG_VSEL_Pos      4
#define VREG_VREG_VSEL_Msk      0x000000f0
#define VREG_VREG_VSEL_Val_0V80 (0x0 << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_0V85 (0x6 << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_0V90 (0x7 << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_0V95 (0x8 << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V00 (0x9 << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V05 (0xa << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V10 (0xb << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V15 (0xc << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V20 (0xd << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V25 (0xe << VREG_VREG_VSEL_Pos)
#define VREG_VREG_VSEL_Val_1V30 (0xf << VREG_VREG_VSEL_Pos)

#define VREG_VREG_HIZ           _BIT(1)     // high impedance mode select 0=not in high impedance mode, 1=in high impedance mode
#define VREG_VREG_EN            _BIT(0)     // enable 0=not enabled, 1=enabled

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// VREG: BOD register
// Brown-out detection control

/* threshold select
0000 - 0.473V
0001 - 0.516V
0010 - 0.559V
0011 - 0.602V
0100 - 0.645V
0101 - 0.688V
0110 - 0.731V
0111 - 0.774V
1000 - 0.817V
1001 - 0.860V (default)
1010 - 0.903V
1011 - 0.946V
1100 - 0.989V
1101 - 1.032V
1110 - 1.075V
1111 - 1.118V*/
#define VREG_BOD_VSEL_Pos       4
#define VREG_BOD_VSEL_Msk       0x000000f0
#define VREG_BOD_VSEL_Val_0V473 (0x0 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V516 (0x1 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V559 (0x2 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V602 (0x3 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V645 (0x4 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V688 (0x5 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V731 (0x6 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V774 (0x7 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V817 (0x8 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V860 (0x9 << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V903 (0xa << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V946 (0xb << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_0V989 (0xc << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_1V032 (0xd << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_1V075 (0xe << VREG_BOD_VSEL_Pos)
#define VREG_BOD_VSEL_Val_1V118 (0xf << VREG_BOD_VSEL_Pos)

#define VREG_BOD_EN             _BIT(0)     // enable 0=not enabled, 1=enabled

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// VREG: CHIP_RESET register
// Chip reset control and status
#define VREG_CHIP_RESET_PSM_RESTART_FLAG    _BIT(24)    // This is set by psm_restart from the debugger. Its purpose is to branch bootcode to a safe mode when the debugger has issued a psm_restart in order to recover from a boot lock-up. In the safe mode the debugger can repair the boot code, clear this flag then reboot the processor.
#define VREG_CHIP_RESET_HAD_PSM_RESTART     _BIT(20)    // Last reset was from the debug port
#define VREG_CHIP_RESET_HAD_RUN             _BIT(16)    // Last reset was from the RUN pin
#define VREG_CHIP_RESET_HAD_POR             _BIT( 8)    // Last reset was from the power-on reset or brown-out detection blocks

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_VREG_H_ */