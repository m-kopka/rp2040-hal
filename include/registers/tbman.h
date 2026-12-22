#ifndef _REG_TBMAN_H_
#define _REG_TBMAN_H_

/*
 *  RP2040 TBMAN (testbench manager) register definitions
 *  Martin Kopka 2026
*/

#include "registers/address_map.h"

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct {

    reg_t PLATFORM;                // Indicates the type of platform in use

} TBMAN_t;

#define TBMAN ((TBMAN_t*)TBMAN_BASE)     // TBMAN register block

//==== REGISTER BIT DEFINITIONS ==================================================================================================================================

// TBMAN: PLATFORM register
// Indicates the type of platform in use

#define TBMAN_PLATFORM_FPGA    _BIT(1)    // Indicates the platform is an FPGA
#define TBMAN_PLATFORM_ASIC    _BIT(0)    // Indicates the platform is an ASIC

//================================================================================================================================================================

#endif /* _REG_TBMAN_H_ */
