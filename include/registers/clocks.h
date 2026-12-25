#ifndef _REG_CLOCKS_H_
#define _REG_CLOCKS_H_

/*
 *  RP2040 Clock register defintions
 *  Martin Kopka 2022
 *
 *  The clocks block provides independent clocks to on-chip and external components.
 *  It takes inputs from a variety of clock sources allowing the user to trade off performance against cost, board area and power consumption.
 *  From these sources it uses multiple clock generators to provide the required clocks.
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#define CLK_COUNT 10

#ifndef __ASSEMBLER__
enum clock_instance {

    clk_gpout0,     // GPIO Muxing 0. Clock output to GPIO. Can be used to clock external devices or debug on chip clocks with a logic analyser or oscilloscope.
    clk_gpout1,     // GPIO Muxing 1. Clock output to GPIO. Can be used to clock external devices or debug on chip clocks with a logic analyser or oscilloscope.
    clk_gpout2,     // GPIO Muxing 2. Clock output to GPIO. Can be used to clock external devices or debug on chip clocks with a logic analyser or oscilloscope.
    clk_gpout3,     // GPIO Muxing 3. Clock output to GPIO. Can be used to clock external devices or debug on chip clocks with a logic analyser or oscilloscope.
    clk_ref,        // Watchdog and timers reference clock. Reference clock that is always running unless in DORMANT mode. Runs from Ring Oscillator (ROSC) at power-up but can be switched to Crystal Oscillator (XOSC) for more accuracy. (6 - 12MHz)
    clk_sys,        // Processors, bus fabric, memory, memory mapped registers. System clock that is always running unless in DORMANT mode. Runs from clk_ref at power-up but is typically switched to a PLL. (125MHz)
    clk_peri,       // Peripheral clock for UART and SPI. Peripheral clock. Typically runs from clk_sys but allows peripherals to run at a consistent speed if clk_sys is changed by software. (12 - 125MHZ)
    clk_usb,        // USB clock. USB reference clock. Must be 48MHz.
    clk_adc,        // ADC clock. ADC reference clock. Must be 48MHz.
    clk_rtc         // RTC clock. RTC reference clock. The RTC divides this clock to generate a 1 second reference. (46875Hz)
};

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    reg_t CTRL;        // Clock control, can be changed on-the-fly (except for auxsrc)
    reg_t DIV;         // Clock divisor, can be changed on-the-fly
    reg_t SELECTED;    // Indicates which SRC is currently selected by the glitchless mux (one-hot).

} CLOCKS_CLOCK_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    reg_t CTRL;
    reg_t STATUS;

} CLOCKS_RESUS_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    reg_t REF_KHZ;     // Reference clock frequency in kHz
    reg_t MIN_KHZ;     // Minimum pass frequency in kHz. This is optional. Set to 0 if you are not using the pass/fail flags
    reg_t MAX_KHZ;     // Maximum pass frequency in kHz. This is optional. Set to 0x1ffffff if you are not using the pass/fail flags
    reg_t DELAY;       // Delays the start of frequency counting to allow the mux to settle Delay is measured in multiples of the reference clock period
    reg_t INTERVAL;    // The test interval is 0.98us * 2**interval, but let’s call it 1us * 2**interval
    reg_t SRC;         // Clock sent to frequency counter, set to 0 when not required Writing to this register initiates the frequency count
    reg_t STATUS;      // Frequency counter status
    reg_t RESULT;      // Result of frequency measurement, only valid when status_done=1

} CLOCKS_FC_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

typedef struct {

    CLOCKS_CLOCK_t CLK[CLK_COUNT];     // clock generators, index with enum clock_instance (clk_peri has no DIV register)
    CLOCKS_RESUS_t RESUS;
    CLOCKS_FC_t FC0;
    reg_t WAKE_EN0;        // enable clock in wake mode
    reg_t WAKE_EN1;        // enable clock in wake mode
    reg_t SLEEP_EN0;       // enable clock in sleep mode
    reg_t SLEEP_EN1;       // enable clock in sleep mode
    reg_t ENABLED0;        // indicates the state of the clock enable
    reg_t ENABLED1;        // indicates the state of the clock enable
    reg_t INTR;            // Raw Interrupts
    reg_t INTE;            // Interrupt Enable
    reg_t INTF;            // Interrupt Force
    reg_t INTS;            // Interrupt status after masking & forcing

} CLOCKS_t;

#define CLOCKS ((CLOCKS_t*)CLOCKS_Base)       // CLOCKS register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from CLOCKS_Base
#define CLOCKS_CLK_Offset(n)     (0x00 + 0x0c * (n))    // clock generators, index with enum clock_instance (clk_peri has no DIV register)
#define CLOCKS_RESUS_Offset      0x78
#define CLOCKS_FC0_Offset        0x80
#define CLOCKS_WAKE_EN0_Offset   0xa0                   // enable clock in wake mode
#define CLOCKS_WAKE_EN1_Offset   0xa4                   // enable clock in wake mode
#define CLOCKS_SLEEP_EN0_Offset  0xa8                   // enable clock in sleep mode
#define CLOCKS_SLEEP_EN1_Offset  0xac                   // enable clock in sleep mode
#define CLOCKS_ENABLED0_Offset   0xb0                   // indicates the state of the clock enable
#define CLOCKS_ENABLED1_Offset   0xb4                   // indicates the state of the clock enable
#define CLOCKS_INTR_Offset       0xb8                   // Raw Interrupts
#define CLOCKS_INTE_Offset       0xbc                   // Interrupt Enable
#define CLOCKS_INTF_Offset       0xc0                   // Interrupt Force
#define CLOCKS_INTS_Offset       0xc4                   // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the CLOCKS_CLOCK_t sub-block, add to CLOCKS_CLK_Offset(n)
#define CLOCKS_CLK_CTRL_Offset      0x00    // Clock control, can be changed on-the-fly (except for auxsrc)
#define CLOCKS_CLK_DIV_Offset       0x04    // Clock divisor, can be changed on-the-fly
#define CLOCKS_CLK_SELECTED_Offset  0x08    // Indicates which SRC is currently selected by the glitchless mux (one-hot).

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the CLOCKS_RESUS_t sub-block, add to CLOCKS_RESUS_Offset
#define CLOCKS_RESUS_CTRL_Offset    0x00
#define CLOCKS_RESUS_STATUS_Offset  0x04

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the CLOCKS_FC_t sub-block, add to CLOCKS_FC0_Offset
#define CLOCKS_FC0_REF_KHZ_Offset   0x00    // Reference clock frequency in kHz
#define CLOCKS_FC0_MIN_KHZ_Offset   0x04    // Minimum pass frequency in kHz. This is optional. Set to 0 if you are not using the pass/fail flags
#define CLOCKS_FC0_MAX_KHZ_Offset   0x08    // Maximum pass frequency in kHz. This is optional. Set to 0x1ffffff if you are not using the pass/fail flags
#define CLOCKS_FC0_DELAY_Offset     0x0c    // Delays the start of frequency counting to allow the mux to settle Delay is measured in multiples of the reference clock period
#define CLOCKS_FC0_INTERVAL_Offset  0x10    // The test interval is 0.98us * 2**interval, but let’s call it 1us * 2**interval
#define CLOCKS_FC0_SRC_Offset       0x14    // Clock sent to frequency counter, set to 0 when not required Writing to this register initiates the frequency count
#define CLOCKS_FC0_STATUS_Offset    0x18    // Frequency counter status
#define CLOCKS_FC0_RESULT_Offset    0x1c    // Result of frequency measurement, only valid when status_done=1

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(CLOCKS_t, CLK[0])             == CLOCKS_CLK_Offset(0),             "CLOCKS_CLK_Offset");
_Static_assert(offsetof(CLOCKS_t, CLK[CLK_COUNT - 1]) == CLOCKS_CLK_Offset(CLK_COUNT - 1), "CLOCKS_CLK_Offset");
_Static_assert(offsetof(CLOCKS_t, RESUS)              == CLOCKS_RESUS_Offset,              "CLOCKS_RESUS_Offset");
_Static_assert(offsetof(CLOCKS_t, FC0)                == CLOCKS_FC0_Offset,                "CLOCKS_FC0_Offset");
_Static_assert(offsetof(CLOCKS_t, WAKE_EN0)           == CLOCKS_WAKE_EN0_Offset,           "CLOCKS_WAKE_EN0_Offset");
_Static_assert(offsetof(CLOCKS_t, WAKE_EN1)           == CLOCKS_WAKE_EN1_Offset,           "CLOCKS_WAKE_EN1_Offset");
_Static_assert(offsetof(CLOCKS_t, SLEEP_EN0)          == CLOCKS_SLEEP_EN0_Offset,          "CLOCKS_SLEEP_EN0_Offset");
_Static_assert(offsetof(CLOCKS_t, SLEEP_EN1)          == CLOCKS_SLEEP_EN1_Offset,          "CLOCKS_SLEEP_EN1_Offset");
_Static_assert(offsetof(CLOCKS_t, ENABLED0)           == CLOCKS_ENABLED0_Offset,           "CLOCKS_ENABLED0_Offset");
_Static_assert(offsetof(CLOCKS_t, ENABLED1)           == CLOCKS_ENABLED1_Offset,           "CLOCKS_ENABLED1_Offset");
_Static_assert(offsetof(CLOCKS_t, INTR)               == CLOCKS_INTR_Offset,               "CLOCKS_INTR_Offset");
_Static_assert(offsetof(CLOCKS_t, INTE)               == CLOCKS_INTE_Offset,               "CLOCKS_INTE_Offset");
_Static_assert(offsetof(CLOCKS_t, INTF)               == CLOCKS_INTF_Offset,               "CLOCKS_INTF_Offset");
_Static_assert(offsetof(CLOCKS_t, INTS)               == CLOCKS_INTS_Offset,               "CLOCKS_INTS_Offset");
_Static_assert(offsetof(CLOCKS_CLOCK_t, CTRL)         == CLOCKS_CLK_CTRL_Offset,           "CLOCKS_CLK_CTRL_Offset");
_Static_assert(offsetof(CLOCKS_CLOCK_t, DIV)          == CLOCKS_CLK_DIV_Offset,            "CLOCKS_CLK_DIV_Offset");
_Static_assert(offsetof(CLOCKS_CLOCK_t, SELECTED)     == CLOCKS_CLK_SELECTED_Offset,       "CLOCKS_CLK_SELECTED_Offset");
_Static_assert(offsetof(CLOCKS_RESUS_t, CTRL)         == CLOCKS_RESUS_CTRL_Offset,         "CLOCKS_RESUS_CTRL_Offset");
_Static_assert(offsetof(CLOCKS_RESUS_t, STATUS)       == CLOCKS_RESUS_STATUS_Offset,       "CLOCKS_RESUS_STATUS_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, REF_KHZ)         == CLOCKS_FC0_REF_KHZ_Offset,        "CLOCKS_FC0_REF_KHZ_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, MIN_KHZ)         == CLOCKS_FC0_MIN_KHZ_Offset,        "CLOCKS_FC0_MIN_KHZ_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, MAX_KHZ)         == CLOCKS_FC0_MAX_KHZ_Offset,        "CLOCKS_FC0_MAX_KHZ_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, DELAY)           == CLOCKS_FC0_DELAY_Offset,          "CLOCKS_FC0_DELAY_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, INTERVAL)        == CLOCKS_FC0_INTERVAL_Offset,       "CLOCKS_FC0_INTERVAL_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, SRC)             == CLOCKS_FC0_SRC_Offset,            "CLOCKS_FC0_SRC_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, STATUS)          == CLOCKS_FC0_STATUS_Offset,         "CLOCKS_FC0_STATUS_Offset");
_Static_assert(offsetof(CLOCKS_FC_t, RESULT)          == CLOCKS_FC0_RESULT_Offset,         "CLOCKS_FC0_RESULT_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// CLOCKS: CLK_CTRL register
// Clock control, can be changed on-the-fly (except for auxsrc)
/* CAUTION: the clock generators do not all implement the same fields:
 *  clk_gpout0-3: NUDGE, PHASE, DC50, ENABLE, KILL, AUXSRC[8:5]
 *  clk_ref:      AUXSRC[6:5], SRC[1:0]
 *  clk_sys:      AUXSRC[7:5], SRC[0]
 *  clk_peri:     ENABLE, KILL, AUXSRC[7:5]
 *  clk_usb:      NUDGE, PHASE, ENABLE, KILL, AUXSRC[7:5]
 *  clk_adc:      NUDGE, PHASE, ENABLE, KILL, AUXSRC[7:5]
 *  clk_rtc:      NUDGE, PHASE, DC50, ENABLE, KILL, AUXSRC[7:5]
 * The masks below cover the widest variant, the unused bits are reserved and read as 0 */
#define CLK_CTRL_NUDGE          _BIT(20)        // An edge on this signal shifts the phase of the output by 1 cycle of the input clock. This can be done at any time

// This delays the enable signal by up to 3 cycles of the input clock. This must be set before the clock is enabled to have any effect
#define CLK_CTRL_PHASE_Pos      16
#define CLK_CTRL_PHASE_Msk      0x00030000

#define CLK_CTRL_DC50           _BIT(12)        // Enables duty cycle correction for odd divisors
#define CLK_CTRL_ENABLE         _BIT(11)        // Starts and stops the clock generator cleanly
#define CLK_CTRL_KILL           _BIT(10)        // Asynchronously kills the clock generator

// Selects the auxiliary clock source, will glitch when switching
// CAUTION: the AUXSRC values differ for every clock generator, the values below are for clk_gpout0-3 (see enum clock_auxsrc_t in ll/clocks.h for the others)
#define CLK_CTRL_AUXSRC_Pos     5
#define CLK_CTRL_AUXSRC_Msk     0x000001e0
#define CLK_CTRL_AUXSRC_Val_CLKSRC_PLL_SYS  (0x00 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLKSRC_GPIN0    (0x01 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLKSRC_GPIN1    (0x02 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLKSRC_PLL_USB  (0x03 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_ROSC_CLKSRC_PH  (0x04 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_XOSC_CLKSRC     (0x05 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLK_SYS         (0x06 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLK_USB         (0x07 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLK_ADC         (0x08 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLK_RTC         (0x09 << CLK_CTRL_AUXSRC_Pos)
#define CLK_CTRL_AUXSRC_Val_CLK_REF         (0x0a << CLK_CTRL_AUXSRC_Pos)

// Selects the clock source glitchlessly, can be changed on-the-fly. Only clk_ref and clk_sys have a glitchless mux
#define CLK_CTRL_SRC_Pos        0
#define CLK_CTRL_SRC_Msk        0x00000003
#define CLK_CTRL_SRC_Val_ROSC_CLKSRC_PH     (0x0 << CLK_CTRL_SRC_Pos)    // clk_ref
#define CLK_CTRL_SRC_Val_CLKSRC_CLK_REF_AUX (0x1 << CLK_CTRL_SRC_Pos)    // clk_ref
#define CLK_CTRL_SRC_Val_XOSC_CLKSRC        (0x2 << CLK_CTRL_SRC_Pos)    // clk_ref
#define CLK_CTRL_SRC_Val_CLK_REF            (0x0 << CLK_CTRL_SRC_Pos)    // clk_sys
#define CLK_CTRL_SRC_Val_CLKSRC_CLK_SYS_AUX (0x1 << CLK_CTRL_SRC_Pos)    // clk_sys

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: CLK_DIV register
// Clock divisor, can be changed on-the-fly

// Integer component of the divisor, 0 → divide by 2^16
// CAUTION: clk_ref, clk_usb and clk_adc only implement INT[9:8] and no FRAC (divide by 1 - 4), clk_peri has no divider
#define CLK_DIV_INT_Pos       8
#define CLK_DIV_INT_Msk       0xffffff00

// Fractional component of the divisor
#define CLK_DIV_FRAC_Pos       0
#define CLK_DIV_FRAC_Msk       0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: RESUS_CTRL register
#define CLK_SYS_RESUS_CTRL_CLEAR    _BIT(16)        // For clearing the resus after the fault that triggered it has been corrected
#define CLK_SYS_RESUS_CTRL_FRCE     _BIT(12)        // Force a resus, for test purposes only
#define CLK_SYS_RESUS_CTRL_ENABLE   _BIT( 8)        // Enable resus

// This is expressed as a number of clk_ref cycles and must be >= 2x clk_ref_freq/min_clk_tst_freq
#define CLK_SYS_RESUS_CTRL_TIMEOUT_Pos      0
#define CLK_SYS_RESUS_CTRL_TIMEOUT_Msk      0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: RESUS_STATUS register
#define CLK_SYS_RESUS_STATUS_RESUSSED   _BIT(0)     // Clock has been resuscitated, correct the error then send ctrl_clear = 1

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// CLOCKS: FC0_REF_KHZ register
// Reference clock frequency in kHz
#define FC0_REF_KHZ_Pos         0
#define FC0_REF_KHZ_Msk         0x000fffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: FC0_MIN_KHZ and FC0_MAX_KHZ registers
// Minimum / maximum pass frequency in kHz. This is optional. Set MIN to 0 and MAX to 0x1ffffff if you are not using the pass/fail flags
#define FC0_MIN_MAX_KHZ_Pos     0
#define FC0_MIN_MAX_KHZ_Msk     0x01ffffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: FC0_DELAY register
// Delays the start of frequency counting to allow the mux to settle. Delay is measured in multiples of the reference clock period
#define FC0_DELAY_Pos           0
#define FC0_DELAY_Msk           0x00000007

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: FC0_INTERVAL register
// The test interval is 0.98us * 2**interval, but let's call it 1us * 2**interval. The default gives a test interval of 250us
#define FC0_INTERVAL_Pos        0
#define FC0_INTERVAL_Msk        0x0000000f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: FC0_SRC register
// Clock sent to frequency counter, set to 0 when not required Writing to this register initiates the frequency count
#define FC0_SRC_Pos                             0
#define FC0_SRC_Msk                             0x000000ff
#define FC0_SRC_Val_NULL                        (0x00)
#define FC0_SRC_Val_PLL_SYS_CLKSRC_PRIMARY      (0x01)
#define FC0_SRC_Val_PLL_USB_CLKSRC_PRIMARY      (0x02)
#define FC0_SRC_Val_ROSC_CLKSRC                 (0x03)
#define FC0_SRC_Val_ROSC_CLKSRC_PH              (0x04)
#define FC0_SRC_Val_XOSC_CLKSRC                 (0x05)
#define FC0_SRC_Val_CLKSRC_GPIN0                (0x06)
#define FC0_SRC_Val_CLKSRC_GPIN1                (0x07)
#define FC0_SRC_Val_CLK_REF                     (0x08)
#define FC0_SRC_Val_CLK_SYS                     (0x09)
#define FC0_SRC_Val_CLK_PERI                    (0x0a)
#define FC0_SRC_Val_CLK_USB                     (0x0b)
#define FC0_SRC_Val_CLK_ADC                     (0x0c)
#define FC0_SRC_Val_CLK_RTC                     (0x0d)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: FC0_STATUS register
// Frequency counter status
#define FC0_STATUS_DIED         _BIT(28)        // Test clock stopped during test
#define FC0_STATUS_FAST         _BIT(24)        // Test clock faster than expected, only valid when status_done=1
#define FC0_STATUS_SLOW         _BIT(20)        // Test clock slower than expected, only valid when status_done=1
#define FC0_STATUS_FAIL         _BIT(16)        // Test failed
#define FC0_STATUS_WAITING      _BIT(12)        // Waiting for test clock to start
#define FC0_STATUS_RUNNING      _BIT( 8)        // Test running
#define FC0_STATUS_DONE         _BIT( 4)        // Test complete
#define FC0_STATUS_PASS         _BIT( 0)        // Test passed

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: FC0_RESULT register
// Result of frequency measurement, only valid when status_done=1
#define FC0_RESULT_KHZ_Pos      5
#define FC0_RESULT_KHZ_Msk      0x3fffffe0

// fractional part of the result (technical assumption: [1/32 kHz], 5 bit fraction below KHZ)
#define FC0_RESULT_FRAC_Pos     0
#define FC0_RESULT_FRAC_Msk     0x0000001f

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

// CLOCKS: WAKE_EN0, SLEEP_EN0 and ENABLED0 registers
// enable clock in wake mode / enable clock in sleep mode / indicates the state of the clock enable
#define EN0_CLK_SYS_SRAM3               _BIT(31)
#define EN0_CLK_SYS_SRAM2               _BIT(30)
#define EN0_CLK_SYS_SRAM1               _BIT(29)
#define EN0_CLK_SYS_SRAM0               _BIT(28)
#define EN0_CLK_SYS_SPI1                _BIT(27)
#define EN0_CLK_PERI_SPI1               _BIT(26)
#define EN0_CLK_SYS_SPI0                _BIT(25)
#define EN0_CLK_PERI_SPI0               _BIT(24)
#define EN0_CLK_SYS_SIO                 _BIT(23)
#define EN0_CLK_SYS_RTC                 _BIT(22)
#define EN0_CLK_RTC_RTC                 _BIT(21)
#define EN0_CLK_SYS_ROSC                _BIT(20)
#define EN0_CLK_SYS_ROM                 _BIT(19)
#define EN0_CLK_SYS_RESETS              _BIT(18)
#define EN0_CLK_SYS_PWM                 _BIT(17)
#define EN0_CLK_SYS_PSM                 _BIT(16)
#define EN0_CLK_SYS_PLL_USB             _BIT(15)
#define EN0_CLK_SYS_PLL_SYS             _BIT(14)
#define EN0_CLK_SYS_PIO1                _BIT(13)
#define EN0_CLK_SYS_PIO0                _BIT(12)
#define EN0_CLK_SYS_PADS                _BIT(11)
#define EN0_CLK_SYS_VREG_AND_CHIP_RESET _BIT(10)
#define EN0_CLK_SYS_JTAG                _BIT( 9)
#define EN0_CLK_SYS_IO                  _BIT( 8)
#define EN0_CLK_SYS_I2C1                _BIT( 7)
#define EN0_CLK_SYS_I2C0                _BIT( 6)
#define EN0_CLK_SYS_DMA                 _BIT( 5)
#define EN0_CLK_SYS_BUSFABRIC           _BIT( 4)
#define EN0_CLK_SYS_BUSCTRL             _BIT( 3)
#define EN0_CLK_SYS_ADC                 _BIT( 2)
#define EN0_CLK_ADC_ADC                 _BIT( 1)
#define EN0_CLK_SYS_CLOCKS              _BIT( 0)

// CLOCKS: WAKE_EN1, SLEEP_EN1 and ENABLED1 registers
#define EN1_CLK_SYS_XOSC                _BIT(14)
#define EN1_CLK_SYS_XIP                 _BIT(13)
#define EN1_CLK_SYS_WATCHDOG            _BIT(12)
#define EN1_CLK_USB_USBCTRL             _BIT(11)
#define EN1_CLK_SYS_USBCTRL             _BIT(10)
#define EN1_CLK_SYS_UART1               _BIT( 9)
#define EN1_CLK_PERI_UART1              _BIT( 8)
#define EN1_CLK_SYS_UART0               _BIT( 7)
#define EN1_CLK_PERI_UART0              _BIT( 6)
#define EN1_CLK_SYS_TIMER               _BIT( 5)
#define EN1_CLK_SYS_TBMAN               _BIT( 4)
#define EN1_CLK_SYS_SYSINFO             _BIT( 3)
#define EN1_CLK_SYS_SYSCFG              _BIT( 2)
#define EN1_CLK_SYS_SRAM5               _BIT( 1)
#define EN1_CLK_SYS_SRAM4               _BIT( 0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// CLOCKS: INTR, INTE, INTF and INTS registers
#define INT_CLK_SYS_RESUS       _BIT(0)     // clk_sys resus interrupt

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_CLOCKS_H_ */