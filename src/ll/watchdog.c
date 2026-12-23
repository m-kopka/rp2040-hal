
/*
 *  RP2040 Watchdog LL driver
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "ll/watchdog.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define PSM_ALL_Msk                 ((PSM_PROC1 << 1) - 1)      // all blocks controlled by the power-on state machine
#define WATCHDOG_BOOTROM_MAGIC_IDX  4                           // scratch register checked by the bootrom for the watchdog boot magic number

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

static uint32_t load_value = 0;     // load value of the watchdog countdown (2 counts per us, see RP2040-E1)

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

static void __select_reset_blocks(void);

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// enables the Watchdog timer; the chip will reboot if the WDT is not updated within the timeout (1 - WATCHDOG_MAX_TIMEOUT_MS) [ms]
// returns false if the timeout is out of range (the watchdog is not touched)
// CAUTION: the watchdog tick must be running (watchdog_start_tick())
bool watchdog_enable(uint32_t timeout_ms) {

    if ((timeout_ms == 0) || (timeout_ms > WATCHDOG_MAX_TIMEOUT_MS)) return (false);

    clear_bits_atomic(WATCHDOG->CTRL, WATCHDOG_CTRL_ENABLE);
    __select_reset_blocks();
    set_bits_atomic(WATCHDOG->CTRL, WATCHDOG_CTRL_PAUSE_DBG0 | WATCHDOG_CTRL_PAUSE_DBG1 | WATCHDOG_CTRL_PAUSE_JTAG);

    // we need to load 2x the amount of ticks (see errata RP2040-E1)
    load_value = 2 * 1000 * timeout_ms;
    watchdog_update();

    set_bits_atomic(WATCHDOG->CTRL, WATCHDOG_CTRL_ENABLE);
    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// updates the Watchdog timer (reloads the timeout)
void watchdog_update(void) {

    WATCHDOG->LOAD = load_value;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// resets the chip immediately; the bootrom then boots normally from flash
void __attribute__((noreturn)) watchdog_reboot(void) {

    clear_bits_atomic(WATCHDOG->CTRL, WATCHDOG_CTRL_ENABLE);

    WATCHDOG->SCRATCH[WATCHDOG_BOOTROM_MAGIC_IDX] = 0;     // make sure the bootrom does not jump to a stale watchdog boot entry point
    __select_reset_blocks();

    set_bits_atomic(WATCHDOG->CTRL, WATCHDOG_CTRL_TRIGGER);
    while (1);
}

//---- INTERNAL FUNCTIONS ----------------------------------------------------------------------------------------------------------------------------------------

// selects the blocks reset by the watchdog: everything except the oscillators (as the pico-sdk does), their state is kept over the reset
static void __select_reset_blocks(void) {

    PSM->WDSEL = PSM_ALL_Msk & ~(PSM_ROSC | PSM_XOSC);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
