
/*
 *  Timebase: time, software timers and blocking delays
 *  Martin Kopka 2026
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "generic_drivers/timebase.h"
#include "ll/watchdog.h"
#include "ll/resets.h"

//---- INTERNAL CONSTANTS ----------------------------------------------------------------------------------------------------------------------------------------

#define TIMEBASE_ALARM      TIMER_ALARM3    // timer alarm generating the 1 ms tick (TIMER3_Handler)
#define TIMEBASE_TICK_US    1000            // tick period [us]

//---- INTERNAL DATA ---------------------------------------------------------------------------------------------------------------------------------------------

volatile timebase_time_ms_t timebase_time_ms = 0;       // millisecond time, incremented by the 1 ms tick (read by timebase_get_time_ms())
static uint32_t             next_tick_us = 0;           // time of the next 1 ms tick (low 32 bits of the timer) [us]
static volatile bool        tick_started = false;       // the timebase runs (the delays return immediately otherwise)

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the timebase and its 1 ms tick; returns false if it cannot be started (RP2040: clk_ref is not a whole number of MHz)
bool timebase_start_tick(void) {

    // the startup code holds the timer in reset; release it only, a reset would restart the time when this is called again
    resets_unreset_block(RESETS_TIMER);

    if (!watchdog_start_tick()) return (false);         // the 1 us tick of the timer

    timer_alarm_disable_irq(TIMEBASE_ALARM);
    timer_alarm_disarm(TIMEBASE_ALARM);
    timer_alarm_acknowledge_irq(TIMEBASE_ALARM);

    // the first tick 1 ms from now, it cannot be in the past
    next_tick_us = timebase_get_time_us() + TIMEBASE_TICK_US;
    timer_alarm_arm(TIMEBASE_ALARM, next_tick_us);

    NVIC_SetPriority(TIMER0_IRQn + TIMEBASE_ALARM, (1 << __NVIC_PRIO_BITS) - 1);   // lowest priority, the tick catches up when delayed
    timer_alarm_enable_irq(TIMEBASE_ALARM);

    tick_started = true;
    return (true);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// called by everything that waits through the timebase; weak, the default implementation returns immediately (busy-wait)
// CAUTION: the drivers may also be called from interrupts, an implementation that yields must check the context first
__attribute__((weak)) void timebase_yield(void) {

}

//---- DELAY FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------

// waits at least the specified time (up to TIMEBASE_MAX_DURATION_US), never yields; returns immediately if the timebase is not started [us]
// works with interrupts masked; the resolution is 1 us plus the call overhead
void delay_us(uint32_t delay_us) {

    if (!tick_started) return;      // the time would never advance
    if (delay_us > TIMEBASE_MAX_DURATION_US) delay_us = TIMEBASE_MAX_DURATION_US;

    timebase_time_us_t start_us = timebase_get_time_us();

    // wait while the elapsed time is not more than the delay: the start may be read just before the next microsecond,
    // so an elapsed time equal to the delay can still be up to 1 us short
    while ((timebase_get_time_us() - start_us) <= delay_us);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits at least the specified time (up to TIMEBASE_MAX_DURATION_MS), never yields; returns immediately if the timebase is not started [ms]
// works with interrupts masked
void delay_ms(uint32_t delay_ms) {

    delay_us((delay_ms > TIMEBASE_MAX_DURATION_MS) ? TIMEBASE_MAX_DURATION_US : (delay_ms * 1000));
}

//---- IRQ HANDLERS ----------------------------------------------------------------------------------------------------------------------------------------------

// 1 ms tick: counts every millisecond that has passed since the last tick, which catches up the ticks missed while interrupts were masked
void SRAM_FUNC TIMER3_Handler(void) {

    timer_alarm_acknowledge_irq(TIMEBASE_ALARM);

    timebase_time_us_t now_us = timebase_get_time_us();

    // the next tick time advances by exactly 1 ms per counted tick, so the count never drifts
    while ((int32_t)(now_us - next_tick_us) >= 0) {

        timebase_time_ms++;
        next_tick_us += TIMEBASE_TICK_US;
    }

    // arm the next tick; if it passed in the meantime, the alarm is not armed: count it here and arm the following one
    while (!timer_alarm_arm(TIMEBASE_ALARM, next_tick_us)) {

        timebase_time_ms++;
        next_tick_us += TIMEBASE_TICK_US;
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
