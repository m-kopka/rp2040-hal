#ifndef _REG_SYSCFG_H_
#define _REG_SYSCFG_H_

/*
 *  RP2040 SYSCFG register definitions
 *  Martin Kopka 2026
 *
 *  Miscellaneous chip settings: NMI source masks, GPIO input synchronizer bypass, debug port control and memory power-down
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t PROC0_NMI_MASK;          // Processor core 0 NMI source mask. Set a bit high to enable NMI from that IRQ
    reg_t PROC1_NMI_MASK;          // Processor core 1 NMI source mask. Set a bit high to enable NMI from that IRQ
    reg_t PROC_CONFIG;             // Configuration for processors
    reg_t PROC_IN_SYNC_BYPASS;     // GPIO0 - GPIO29: if 1, bypass the input synchronizer between the GPIO and the GPIO input register in the SIO
    reg_t PROC_IN_SYNC_BYPASS_HI;  // QSPI GPIOs: if 1, bypass the input synchronizer between the GPIO and the GPIO input register in the SIO
    reg_t DBGFORCE;                // Directly control the SWD debug port of either processor
    reg_t MEMPOWERDOWN;            // Control power downs to memories. Set high to power down memories. Use with extreme caution

} SYSCFG_t;

#define SYSCFG ((SYSCFG_t*)SYSCFG_Base)      // SYSCFG register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from SYSCFG_Base
#define SYSCFG_PROC0_NMI_MASK_Offset          0x00    // Processor core 0 NMI source mask. Set a bit high to enable NMI from that IRQ
#define SYSCFG_PROC1_NMI_MASK_Offset          0x04    // Processor core 1 NMI source mask. Set a bit high to enable NMI from that IRQ
#define SYSCFG_PROC_CONFIG_Offset             0x08    // Configuration for processors
#define SYSCFG_PROC_IN_SYNC_BYPASS_Offset     0x0c    // GPIO0 - GPIO29: if 1, bypass the input synchronizer between the GPIO and the GPIO input register in the SIO
#define SYSCFG_PROC_IN_SYNC_BYPASS_HI_Offset  0x10    // QSPI GPIOs: if 1, bypass the input synchronizer between the GPIO and the GPIO input register in the SIO
#define SYSCFG_DBGFORCE_Offset                0x14    // Directly control the SWD debug port of either processor
#define SYSCFG_MEMPOWERDOWN_Offset            0x18    // Control power downs to memories. Set high to power down memories. Use with extreme caution

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(SYSCFG_t, PROC0_NMI_MASK)         == SYSCFG_PROC0_NMI_MASK_Offset,         "SYSCFG_PROC0_NMI_MASK_Offset");
_Static_assert(offsetof(SYSCFG_t, PROC1_NMI_MASK)         == SYSCFG_PROC1_NMI_MASK_Offset,         "SYSCFG_PROC1_NMI_MASK_Offset");
_Static_assert(offsetof(SYSCFG_t, PROC_CONFIG)            == SYSCFG_PROC_CONFIG_Offset,            "SYSCFG_PROC_CONFIG_Offset");
_Static_assert(offsetof(SYSCFG_t, PROC_IN_SYNC_BYPASS)    == SYSCFG_PROC_IN_SYNC_BYPASS_Offset,    "SYSCFG_PROC_IN_SYNC_BYPASS_Offset");
_Static_assert(offsetof(SYSCFG_t, PROC_IN_SYNC_BYPASS_HI) == SYSCFG_PROC_IN_SYNC_BYPASS_HI_Offset, "SYSCFG_PROC_IN_SYNC_BYPASS_HI_Offset");
_Static_assert(offsetof(SYSCFG_t, DBGFORCE)               == SYSCFG_DBGFORCE_Offset,               "SYSCFG_DBGFORCE_Offset");
_Static_assert(offsetof(SYSCFG_t, MEMPOWERDOWN)           == SYSCFG_MEMPOWERDOWN_Offset,           "SYSCFG_MEMPOWERDOWN_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// SYSCFG: PROC0_NMI_MASK and PROC1_NMI_MASK registers
// one bit per IRQ number (bit n → IRQn n), set to route the IRQ to the NMI of that core

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SYSCFG: PROC_CONFIG register
// Configuration for processors

// Configure proc1 DAP instance ID. Recommend that this is NOT changed until you require debug access in multi-chip environment WARNING: do not set to 15 as this is reserved for RescueDP
#define SYSCFG_PROC_CONFIG_PROC1_DAP_INSTID_Pos    28
#define SYSCFG_PROC_CONFIG_PROC1_DAP_INSTID_Msk    0xf0000000

// Configure proc0 DAP instance ID. Recommend that this is NOT changed until you require debug access in multi-chip environment WARNING: do not set to 15 as this is reserved for RescueDP
#define SYSCFG_PROC_CONFIG_PROC0_DAP_INSTID_Pos    24
#define SYSCFG_PROC_CONFIG_PROC0_DAP_INSTID_Msk    0x0f000000

#define SYSCFG_PROC_CONFIG_PROC1_HALTED    _BIT( 1)    // Indication that proc1 has halted
#define SYSCFG_PROC_CONFIG_PROC0_HALTED    _BIT( 0)    // Indication that proc0 has halted

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SYSCFG: PROC_IN_SYNC_BYPASS and PROC_IN_SYNC_BYPASS_HI registers
// same bit layout as SIO GPIO_IN (SIO_GPIO_Msk) and GPIO_HI_IN (SIO_GPIO_HI_*). The input synchronizers should generally be left enabled

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SYSCFG: DBGFORCE register
// Directly control the SWD debug port of either processor

#define SYSCFG_DBGFORCE_PROC1_ATTACH    _BIT(7)    // Attach processor 1 debug port to syscfg controls, and disconnect it from external SWD pads
#define SYSCFG_DBGFORCE_PROC1_SWCLK     _BIT(6)    // Directly drive processor 1 SWCLK, if PROC1_ATTACH is set
#define SYSCFG_DBGFORCE_PROC1_SWDI      _BIT(5)    // Directly drive processor 1 SWDIO input, if PROC1_ATTACH is set
#define SYSCFG_DBGFORCE_PROC1_SWDO      _BIT(4)    // Observe the value of processor 1 SWDIO output
#define SYSCFG_DBGFORCE_PROC0_ATTACH    _BIT(3)    // Attach processor 0 debug port to syscfg controls, and disconnect it from external SWD pads
#define SYSCFG_DBGFORCE_PROC0_SWCLK     _BIT(2)    // Directly drive processor 0 SWCLK, if PROC0_ATTACH is set
#define SYSCFG_DBGFORCE_PROC0_SWDI      _BIT(1)    // Directly drive processor 0 SWDIO input, if PROC0_ATTACH is set
#define SYSCFG_DBGFORCE_PROC0_SWDO      _BIT(0)    // Observe the value of processor 0 SWDIO output

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SYSCFG: MEMPOWERDOWN register
// Control power downs to memories. Set high to power down memories. Use with extreme caution

#define SYSCFG_MEMPOWERDOWN_ROM      _BIT(7)    // power down ROM
#define SYSCFG_MEMPOWERDOWN_USB      _BIT(6)    // power down the USB DPRAM
#define SYSCFG_MEMPOWERDOWN_SRAM5    _BIT(5)    // power down SRAM5
#define SYSCFG_MEMPOWERDOWN_SRAM4    _BIT(4)    // power down SRAM4
#define SYSCFG_MEMPOWERDOWN_SRAM3    _BIT(3)    // power down SRAM3
#define SYSCFG_MEMPOWERDOWN_SRAM2    _BIT(2)    // power down SRAM2
#define SYSCFG_MEMPOWERDOWN_SRAM1    _BIT(1)    // power down SRAM1
#define SYSCFG_MEMPOWERDOWN_SRAM0    _BIT(0)    // power down SRAM0

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_SYSCFG_H_ */
