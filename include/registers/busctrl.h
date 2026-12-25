#ifndef _REG_BUSCTRL_H_
#define _REG_BUSCTRL_H_

/*
 *  RP2040 BUSCTRL register definitions
 *  Martin Kopka 2026
 *
 *  Bus fabric control
 *  • priority of the bus masters (proc0, proc1, DMA read, DMA write) in the crossbar arbiters
 *  • 4 performance counters counting (contested) accesses to a selected downstream port
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t PERFCTR;                 // Bus fabric saturating performance counter (24 bit). Write any value to clear
    reg_t PERFSEL;                 // Bus fabric performance event select for PERFCTR

} BUSCTRL_PERF_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    reg_t BUS_PRIORITY;            // Set the priority of each master for bus arbitration
    reg_t BUS_PRIORITY_ACK;        // Bus priority acknowledge
    BUSCTRL_PERF_t PERF[4];        // performance counters 0 - 3

} BUSCTRL_t;

#define BUSCTRL ((BUSCTRL_t*)BUSCTRL_Base)       // BUSCTRL register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from BUSCTRL_Base
#define BUSCTRL_BUS_PRIORITY_Offset      0x00                // Set the priority of each master for bus arbitration
#define BUSCTRL_BUS_PRIORITY_ACK_Offset  0x04                // Bus priority acknowledge
#define BUSCTRL_PERF_Offset(n)           (0x08 + 8 * (n))    // performance counters 0 - 3

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the BUSCTRL_PERF_t sub-block, add to BUSCTRL_PERF_Offset(n)
#define BUSCTRL_PERF_PERFCTR_Offset  0x00    // Bus fabric saturating performance counter (24 bit). Write any value to clear
#define BUSCTRL_PERF_PERFSEL_Offset  0x04    // Bus fabric performance event select for PERFCTR

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(BUSCTRL_t, BUS_PRIORITY)     == BUSCTRL_BUS_PRIORITY_Offset,     "BUSCTRL_BUS_PRIORITY_Offset");
_Static_assert(offsetof(BUSCTRL_t, BUS_PRIORITY_ACK) == BUSCTRL_BUS_PRIORITY_ACK_Offset, "BUSCTRL_BUS_PRIORITY_ACK_Offset");
_Static_assert(offsetof(BUSCTRL_t, PERF[0])          == BUSCTRL_PERF_Offset(0),          "BUSCTRL_PERF_Offset");
_Static_assert(offsetof(BUSCTRL_t, PERF[3])          == BUSCTRL_PERF_Offset(3),          "BUSCTRL_PERF_Offset");
_Static_assert(offsetof(BUSCTRL_PERF_t, PERFCTR)     == BUSCTRL_PERF_PERFCTR_Offset,     "BUSCTRL_PERF_PERFCTR_Offset");
_Static_assert(offsetof(BUSCTRL_PERF_t, PERFSEL)     == BUSCTRL_PERF_PERFSEL_Offset,     "BUSCTRL_PERF_PERFSEL_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// BUSCTRL: BUS_PRIORITY register
// Set the priority of each master for bus arbitration (0 = low priority, 1 = high priority). Wait for BUS_PRIORITY_ACK after changing

#define BUSCTRL_BUS_PRIORITY_DMA_W    _BIT(12)    // DMA write
#define BUSCTRL_BUS_PRIORITY_DMA_R    _BIT( 8)    // DMA read
#define BUSCTRL_BUS_PRIORITY_PROC1    _BIT( 4)    // processor core 1
#define BUSCTRL_BUS_PRIORITY_PROC0    _BIT( 0)    // processor core 0

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// BUSCTRL: BUS_PRIORITY_ACK register
// Bus priority acknowledge

#define BUSCTRL_BUS_PRIORITY_ACK    _BIT(0)    // Goes to 1 once all arbiters have registered the new global priority levels

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// BUSCTRL: PERFCTRx registers
// Busfabric saturating performance counter. Write any value to clear

#define BUSCTRL_PERFCTR_Pos    0
#define BUSCTRL_PERFCTR_Msk    0x00ffffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// BUSCTRL: PERFSELx registers
// Bus fabric performance event select for PERFCTR0

// Select an event for PERFCTRx. Count either contested accesses, or all accesses, on a downstream port of the main crossbar
#define BUSCTRL_PERFSEL_Pos                       0
#define BUSCTRL_PERFSEL_Msk                       0x0000001f
#define BUSCTRL_PERFSEL_Val_APB_CONTESTED         (0x0 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_APB                   (0x1 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_FASTPERI_CONTESTED    (0x2 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_FASTPERI              (0x3 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM5_CONTESTED       (0x4 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM5                 (0x5 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM4_CONTESTED       (0x6 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM4                 (0x7 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM3_CONTESTED       (0x8 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM3                 (0x9 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM2_CONTESTED       (0xa << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM2                 (0xb << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM1_CONTESTED       (0xc << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM1                 (0xd << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM0_CONTESTED       (0xe << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_SRAM0                 (0xf << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_XIP_MAIN_CONTESTED    (0x10 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_XIP_MAIN              (0x11 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_ROM_CONTESTED         (0x12 << BUSCTRL_PERFSEL_Pos)
#define BUSCTRL_PERFSEL_Val_ROM                   (0x13 << BUSCTRL_PERFSEL_Pos)

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_BUSCTRL_H_ */
