#ifndef _REG_PADS_QSPI_H_
#define _REG_PADS_QSPI_H_

/*
 *  RP2040 PADS_QSPI register definitions
 *  Martin Kopka 2026
 *
 *  Pad control of the 6 QSPI pins. The pad registers have the same bit layout as PADS_BANK0, use the PADS_BANK0_GPIO_* definitions
 *  CAUTION: the pad register order (SCLK, SD0 - SD3, SS) differs from the IO_QSPI and SIO order (SCLK, SS, SD0 - SD3)
*/

#include "registers/address_map.h"
#include "registers/pads_bank0.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t VOLTAGE_SELECT;          // Voltage select. Per bank control (same bit definitions as PADS_BANK0)
    reg_t SCLK;                    // Pad control register of QSPI_SCLK
    reg_t SD0;                     // Pad control register of QSPI_SD0
    reg_t SD1;                     // Pad control register of QSPI_SD1
    reg_t SD2;                     // Pad control register of QSPI_SD2
    reg_t SD3;                     // Pad control register of QSPI_SD3
    reg_t SS;                      // Pad control register of QSPI_SS

} PADS_QSPI_t;

#define PADS_QSPI ((PADS_QSPI_t*)PADS_QSPI_Base)     // PADS_QSPI register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from PADS_QSPI_Base
#define PADS_QSPI_VOLTAGE_SELECT_Offset  0x00    // Voltage select. Per bank control (same bit definitions as PADS_BANK0)
#define PADS_QSPI_SCLK_Offset            0x04    // Pad control register of QSPI_SCLK
#define PADS_QSPI_SD0_Offset             0x08    // Pad control register of QSPI_SD0
#define PADS_QSPI_SD1_Offset             0x0c    // Pad control register of QSPI_SD1
#define PADS_QSPI_SD2_Offset             0x10    // Pad control register of QSPI_SD2
#define PADS_QSPI_SD3_Offset             0x14    // Pad control register of QSPI_SD3
#define PADS_QSPI_SS_Offset              0x18    // Pad control register of QSPI_SS

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(PADS_QSPI_t, VOLTAGE_SELECT) == PADS_QSPI_VOLTAGE_SELECT_Offset, "PADS_QSPI_VOLTAGE_SELECT_Offset");
_Static_assert(offsetof(PADS_QSPI_t, SCLK)           == PADS_QSPI_SCLK_Offset,           "PADS_QSPI_SCLK_Offset");
_Static_assert(offsetof(PADS_QSPI_t, SD0)            == PADS_QSPI_SD0_Offset,            "PADS_QSPI_SD0_Offset");
_Static_assert(offsetof(PADS_QSPI_t, SD1)            == PADS_QSPI_SD1_Offset,            "PADS_QSPI_SD1_Offset");
_Static_assert(offsetof(PADS_QSPI_t, SD2)            == PADS_QSPI_SD2_Offset,            "PADS_QSPI_SD2_Offset");
_Static_assert(offsetof(PADS_QSPI_t, SD3)            == PADS_QSPI_SD3_Offset,            "PADS_QSPI_SD3_Offset");
_Static_assert(offsetof(PADS_QSPI_t, SS)             == PADS_QSPI_SS_Offset,             "PADS_QSPI_SS_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// PADS_QSPI: all registers
// same bit definitions as PADS_BANK0: VOLTAGE_SELECT → PADS_BANK0_VOLTAGE_SELECT_*, SCLK / SDx / SS → PADS_BANK0_GPIO_*

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_PADS_QSPI_H_ */
