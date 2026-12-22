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

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct {

    reg_t VOLTAGE_SELECT;          // Voltage select. Per bank control (same bit definitions as PADS_BANK0)
    reg_t SCLK;                    // Pad control register of QSPI_SCLK
    reg_t SD0;                     // Pad control register of QSPI_SD0
    reg_t SD1;                     // Pad control register of QSPI_SD1
    reg_t SD2;                     // Pad control register of QSPI_SD2
    reg_t SD3;                     // Pad control register of QSPI_SD3
    reg_t SS;                      // Pad control register of QSPI_SS

} PADS_QSPI_t;

#define PADS_QSPI ((PADS_QSPI_t*)PADS_QSPI_BASE)     // PADS_QSPI register block

//==== REGISTER BIT DEFINITIONS ==================================================================================================================================

// PADS_QSPI: all registers
// same bit definitions as PADS_BANK0: VOLTAGE_SELECT → PADS_BANK0_VOLTAGE_SELECT_*, SCLK / SDx / SS → PADS_BANK0_GPIO_*

//================================================================================================================================================================

#endif /* _REG_PADS_QSPI_H_ */
