#ifndef _REG_SPI_H_
#define _REG_SPI_H_

/*
 *  RP2040 SPI register definitions
 *  Martin Kopka 2023
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#ifndef __ASSEMBLER__
typedef struct {

    reg_t SSPCR0;          // Control register 0
    reg_t SSPCR1;          // Control register 1
    reg_t SSPDR;           // Data register
    reg_t SSPSR;           // Status register
    reg_t SSPCPSR;         // Clock prescale register
    reg_t SSPIMSC;         // Interrupt mask set or clear register
    reg_t SSPRIS;          // Raw interrupt status register
    reg_t SSPMIS;          // Masked interrupt status register
    reg_t SSPICR;          // Interrupt clear register
    reg_t SSPDMACR;        // DMA control register
     uint32_t _RESERVED_0[1006];
    reg_t SSPPERIPHID[4];  // Peripheral identification registers 0-3 (read-only)
    reg_t SSPPCELLID[4];   // PrimeCell identification registers 0-3 (read-only)

} SPI_t;

#define SPI0 ((SPI_t*)SPI0_Base)       // SPI0 register block
#define SPI1 ((SPI_t*)SPI1_Base)       // SPI1 register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from SPI0_Base or SPI1_Base
#define SPI_SSPCR0_Offset          0x000                // Control register 0
#define SPI_SSPCR1_Offset          0x004                // Control register 1
#define SPI_SSPDR_Offset           0x008                // Data register
#define SPI_SSPSR_Offset           0x00c                // Status register
#define SPI_SSPCPSR_Offset         0x010                // Clock prescale register
#define SPI_SSPIMSC_Offset         0x014                // Interrupt mask set or clear register
#define SPI_SSPRIS_Offset          0x018                // Raw interrupt status register
#define SPI_SSPMIS_Offset          0x01c                // Masked interrupt status register
#define SPI_SSPICR_Offset          0x020                // Interrupt clear register
#define SPI_SSPDMACR_Offset        0x024                // DMA control register
#define SPI_SSPPERIPHID_Offset(n)  (0xfe0 + 4 * (n))    // Peripheral identification registers 0-3 (read-only)
#define SPI_SSPPCELLID_Offset(n)   (0xff0 + 4 * (n))    // PrimeCell identification registers 0-3 (read-only)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(SPI_t, SSPCR0)         == SPI_SSPCR0_Offset,         "SPI_SSPCR0_Offset");
_Static_assert(offsetof(SPI_t, SSPCR1)         == SPI_SSPCR1_Offset,         "SPI_SSPCR1_Offset");
_Static_assert(offsetof(SPI_t, SSPDR)          == SPI_SSPDR_Offset,          "SPI_SSPDR_Offset");
_Static_assert(offsetof(SPI_t, SSPSR)          == SPI_SSPSR_Offset,          "SPI_SSPSR_Offset");
_Static_assert(offsetof(SPI_t, SSPCPSR)        == SPI_SSPCPSR_Offset,        "SPI_SSPCPSR_Offset");
_Static_assert(offsetof(SPI_t, SSPIMSC)        == SPI_SSPIMSC_Offset,        "SPI_SSPIMSC_Offset");
_Static_assert(offsetof(SPI_t, SSPRIS)         == SPI_SSPRIS_Offset,         "SPI_SSPRIS_Offset");
_Static_assert(offsetof(SPI_t, SSPMIS)         == SPI_SSPMIS_Offset,         "SPI_SSPMIS_Offset");
_Static_assert(offsetof(SPI_t, SSPICR)         == SPI_SSPICR_Offset,         "SPI_SSPICR_Offset");
_Static_assert(offsetof(SPI_t, SSPDMACR)       == SPI_SSPDMACR_Offset,       "SPI_SSPDMACR_Offset");
_Static_assert(offsetof(SPI_t, SSPPERIPHID[0]) == SPI_SSPPERIPHID_Offset(0), "SPI_SSPPERIPHID_Offset");
_Static_assert(offsetof(SPI_t, SSPPERIPHID[3]) == SPI_SSPPERIPHID_Offset(3), "SPI_SSPPERIPHID_Offset");
_Static_assert(offsetof(SPI_t, SSPPCELLID[0])  == SPI_SSPPCELLID_Offset(0),  "SPI_SSPPCELLID_Offset");
_Static_assert(offsetof(SPI_t, SSPPCELLID[3])  == SPI_SSPPCELLID_Offset(3),  "SPI_SSPPCELLID_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// SPI: SSPCR0 register
// Control register 0

// Serial clock rate. F_sck = F_sspclk / (CPSDVSR * (1 + SCR))
#define SPI_SSPCR0_SCR_Pos      8
#define SPI_SSPCR0_SCR_Msk      0x0000ff00

#define SPI_SSPCR0_SPH          _BIT(7)     // SSPCLKOUT phase, applicable to Motorola SPI frame format only
#define SPI_SSPCR0_SPO          _BIT(6)     // SSPCLKOUT polarity, applicable to Motorola SPI frame format only

// Frame format
#define SPI_SSPCR0_FRF_Pos      4
#define SPI_SSPCR0_FRF_Msk      0x00000030
#define SPI_SSPCR0_FRF_Val_MOTOROLA             (0x0 << SPI_SSPCR0_FRF_Pos)
#define SPI_SSPCR0_FRF_Val_TI                   (0x1 << SPI_SSPCR0_FRF_Pos)
#define SPI_SSPCR0_FRF_Val_NATIONAL_MICROWIRE   (0x2 << SPI_SSPCR0_FRF_Pos)

// Data Size Select: 0011 → 4-bit data ... 1111 → 16-bit data (value = number of bits - 1, values 0000 - 0010 reserved)
#define SPI_SSPCR0_DSS_Pos      0
#define SPI_SSPCR0_DSS_Msk      0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPCR1 register
// Control register 1

#define SPI_SSPCR1_SOD      _BIT(3)     // Slave-mode output disable (only relevant in slave mode)
#define SPI_SSPCR1_MS       _BIT(2)     // Master or slave mode select: 0 = master, 1 = slave. Can be modified only when the SSP is disabled
#define SPI_SSPCR1_SSE      _BIT(1)     // Synchronous serial port enable
#define SPI_SSPCR1_LBM      _BIT(0)     // Loop back mode

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPDR register
// Data register. Values less than 16 bits must be right-justified when written, received data is right-justified on read
#define SPI_SSPDR_DATA_Pos      0
#define SPI_SSPDR_DATA_Msk      0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPSR register
// Status register

#define SPI_SSPSR_BSY       _BIT(4)     // PrimeCell SSP busy flag
#define SPI_SSPSR_RFF       _BIT(3)     // Receive FIFO full
#define SPI_SSPSR_RNE       _BIT(2)     // Receive FIFO not empty
#define SPI_SSPSR_TNF       _BIT(1)     // Transmit FIFO not full
#define SPI_SSPSR_TFE       _BIT(0)     // Transmit FIFO empty

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPCPSR register
// Clock prescale register. Must be an even number from 2 to 254, the LSB always reads 0
#define SPI_SSPCPSR_CPSDVSR_Pos     0
#define SPI_SSPCPSR_CPSDVSR_Msk     0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPIMSC register
// Interrupt mask set or clear register

#define SPI_SSPIMSC_TXIM    _BIT(3)
#define SPI_SSPIMSC_RXIM    _BIT(2)
#define SPI_SSPIMSC_RTIM    _BIT(1)
#define SPI_SSPIMSC_RORIM   _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPRIS register
// Raw interrupt status register

#define SPI_SSPRIS_TXRIS    _BIT(3)
#define SPI_SSPRIS_RXRIS    _BIT(2)
#define SPI_SSPRIS_RTRIS    _BIT(1)
#define SPI_SSPRIS_RORRIS   _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPMIS register
// Masked interrupt status register

#define SPI_SSPMIS_TXMIS    _BIT(3)
#define SPI_SSPMIS_RXMIS    _BIT(2)
#define SPI_SSPMIS_RTMIS    _BIT(1)
#define SPI_SSPMIS_RORMIS   _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPICR register
// Interrupt clear register

#define SPI_SSPICR_RTIC     _BIT(1)
#define SPI_SSPICR_RORIC    _BIT(0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// SPI: SSPDMACR register
// DMA control register
#define SPI_SSPDMACR_TXDMAE     _BIT(1)     // Transmit DMA Enable
#define SPI_SSPDMACR_RXDMAE     _BIT(0)     // Receive DMA Enable

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_SPI_H_ */