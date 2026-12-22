#ifndef _REG_SYSINFO_H_
#define _REG_SYSINFO_H_

/*
 *  RP2040 SYSINFO register definitions
 *  Martin Kopka 2026
*/

#include "registers/address_map.h"

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct {

    reg_t CHIP_ID;                 // JEDEC JEP-106 compliant chip identifier
    reg_t PLATFORM;                // Platform register. Allows software to know what environment it is running in
    uint32_t _RESERVED_0[14];
    reg_t GITREF_RP2040;           // Git hash of the chip source. Used to identify chip version

} SYSINFO_t;

#define SYSINFO ((SYSINFO_t*)SYSINFO_BASE)       // SYSINFO register block

//==== REGISTER BIT DEFINITIONS ==================================================================================================================================

// SYSINFO: CHIP_ID register
// JEDEC JEP-106 compliant chip identifier

// chip revision
#define SYSINFO_CHIP_ID_REVISION_Pos    28
#define SYSINFO_CHIP_ID_REVISION_Msk    0xf0000000

// part number
#define SYSINFO_CHIP_ID_PART_Pos    12
#define SYSINFO_CHIP_ID_PART_Msk    0x0ffff000

// JEP-106 manufacturer ID
#define SYSINFO_CHIP_ID_MANUFACTURER_Pos    0
#define SYSINFO_CHIP_ID_MANUFACTURER_Msk    0x00000fff

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// SYSINFO: PLATFORM register
// Platform register. Allows software to know what environment it is running in

#define SYSINFO_PLATFORM_ASIC    _BIT(1)    // running on the RP2040 silicon
#define SYSINFO_PLATFORM_FPGA    _BIT(0)    // running on an FPGA

//================================================================================================================================================================

#endif /* _REG_SYSINFO_H_ */
