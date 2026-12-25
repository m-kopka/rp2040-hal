#ifndef _REG_TBMAN_H_
#define _REG_TBMAN_H_

/*
 *  RP2040 TBMAN (testbench manager) register definitions
 *  Martin Kopka 2026
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t PLATFORM;                // Indicates the type of platform in use

} TBMAN_t;

#define TBMAN ((TBMAN_t*)TBMAN_Base)     // TBMAN register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from TBMAN_Base
#define TBMAN_PLATFORM_Offset  0x00    // Indicates the type of platform in use

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(TBMAN_t, PLATFORM) == TBMAN_PLATFORM_Offset, "TBMAN_PLATFORM_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// TBMAN: PLATFORM register
// Indicates the type of platform in use

#define TBMAN_PLATFORM_FPGA    _BIT(1)    // Indicates the platform is an FPGA
#define TBMAN_PLATFORM_ASIC    _BIT(0)    // Indicates the platform is an ASIC

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_TBMAN_H_ */
