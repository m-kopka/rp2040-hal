#ifndef _GENERIC_DRIVERS_TIMEBASE_H_
#define _GENERIC_DRIVERS_TIMEBASE_H_

/*
 *  Timebase: time, software timers and blocking delays
 *  Martin Kopka 2026
 *
 *  The same API on every supported chip, for the generic driver timeouts and the application.
 *  Two independent free-running times, never converted into each other:
 *  - microseconds (timebase_time_us_t), read from the hardware, wrap at 2^32 (71.6 minutes); the timers and the delays run on this time,
 *    so they also work while interrupts are masked
 *  - milliseconds (timebase_time_ms_t), counted by a 1 ms interrupt, wrap at 2^32 (49.7 days); a convenience time for the application,
 *    it pauses while interrupts are masked and catches up afterwards
 *
 *  Takes ownership of resources:
 *  RP2040: the watchdog tick (1 us from clk_ref), the 64-bit timer, alarm 3 and TIMER3_Handler
 *  STM32:  LPTIM1 clocked by HSI16 / 16 (1 MHz, independent of the clock tree) and LPTIM1_Handler
 *
 *  timebase_start_tick() must be called once at startup (RP2040: after clk_ref is final, and again if clk_ref changes).
 *  timebase_start_tick() sets the 1 ms tick interrupt (RP2040: TIMER3_IRQn) to the lowest priority, it catches up when delayed; the application
 *  may raise it afterwards (calling timebase_start_tick() again sets it back to the lowest).
 *
 *  timebase_yield() is called by everything that waits through the timebase (driver timeouts, full buffers, timebase_wait_while()).
 *  It has a weak empty default implementation (busy-wait) that a kernel application overrides:
 *
 *  void timebase_yield(void) {if (kernel_in_task()) kernel_yield();}
 *
 *  delay_us() and delay_ms() never call timebase_yield(), they always block.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>
#include "ll/timer.h"

//---- CONSTANTS -------------------------------------------------------------------------------------------------------------------------------------------------

#define TIMEBASE_MAX_DURATION_US    4294966000UL    // longest timer duration and delay, longer ones are clamped (71.6 minutes) [us]
#define TIMEBASE_MAX_DURATION_MS    4294966UL       // longest timer duration and delay in milliseconds, longer ones are clamped [ms]

//---- TYPES -----------------------------------------------------------------------------------------------------------------------------------------------------

typedef uint32_t timebase_time_us_t;    // free-running microsecond time, wraps at 2^32; use (now - start) for intervals [us]
typedef uint32_t timebase_time_ms_t;    // free-running millisecond time, wraps at 2^32; use (now - start) for intervals [ms]

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// software timer, owned by the caller
// the timer must be checked (timebase_timer_is_expired()) within 71.6 minutes of its start, a later first check misses the expiry
typedef struct {

    timebase_time_us_t start_us;        // time of the start [us]
    timebase_time_us_t duration_us;     // duration [us]
    bool running;                       // started and not stopped
    bool expired;                       // the expiry has been seen; stays set until the timer is restarted

} timebase_timer_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the timebase and its 1 ms tick; returns false if it cannot be started (RP2040: clk_ref is not a whole number of MHz)
bool timebase_start_tick(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the free-running microsecond time; works with interrupts masked [us]
static inline timebase_time_us_t timebase_get_time_us(void) {return (timer_get_us_32());}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the free-running millisecond time counted by the 1 ms tick; pauses while interrupts are masked and catches up afterwards [ms]
static inline timebase_time_ms_t timebase_get_time_ms(void) {

    extern volatile timebase_time_ms_t timebase_time_ms;
    return (timebase_time_ms);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// called by everything that waits through the timebase; weak, the default implementation returns immediately (busy-wait)
// CAUTION: the drivers may also be called from interrupts, an implementation that yields must check the context first
void timebase_yield(void);

//---- TIMER FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------

// starts the timer with the specified duration, longer durations are clamped to TIMEBASE_MAX_DURATION_US [us]
static inline void timebase_timer_start(timebase_timer_t *timer, timebase_time_us_t duration_us) {

    timer->start_us = timebase_get_time_us();
    timer->duration_us = (duration_us > TIMEBASE_MAX_DURATION_US) ? TIMEBASE_MAX_DURATION_US : duration_us;
    timer->running = true;
    timer->expired = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts the timer with the specified duration, longer durations are clamped to TIMEBASE_MAX_DURATION_MS [ms]
static inline void timebase_timer_start_ms(timebase_timer_t *timer, uint32_t duration_ms) {

    timebase_timer_start(timer, (duration_ms > TIMEBASE_MAX_DURATION_MS) ? TIMEBASE_MAX_DURATION_US : (duration_ms * 1000));
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// restarts the timer with its last duration from now
static inline void timebase_timer_restart(timebase_timer_t *timer) {

    timer->start_us = timebase_get_time_us();
    timer->running = true;
    timer->expired = false;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// stops the timer; a stopped timer is never expired
static inline void timebase_timer_stop(timebase_timer_t *timer) {timer->running = false;}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true from the start of the timer until it is stopped (also after it has expired)
static inline bool timebase_timer_is_running(const timebase_timer_t *timer) {return (timer->running);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the time since the start of the timer [us]
static inline timebase_time_us_t timebase_timer_get_time_us(const timebase_timer_t *timer) {return (timebase_get_time_us() - timer->start_us);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the time since the start of the timer [ms]
static inline uint32_t timebase_timer_get_time_ms(const timebase_timer_t *timer) {return (timebase_timer_get_time_us(timer) / 1000);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the running timer has expired, never early: the elapsed time must exceed the duration; false for a stopped timer
// the expiry is latched, the timer stays expired until it is restarted or stopped
static inline bool timebase_timer_is_expired(timebase_timer_t *timer) {

    if (!timer->running) return (false);
    if (timer->expired) return (true);

    if ((timebase_get_time_us() - timer->start_us) > timer->duration_us) timer->expired = true;
    return (timer->expired);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits while the condition is true, at most timeout_ms; calls timebase_yield() in every iteration
// evaluates to true if the condition became false, false on timeout
#define timebase_wait_while(condition, timeout_ms) ({                       \
    timebase_timer_t __timer;                                               \
    timebase_timer_start_ms(&__timer, (timeout_ms));                        \
    while ((condition) && !timebase_timer_is_expired(&__timer)) timebase_yield();  \
    !(condition);                                                           \
})

//---- DELAY FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------

// waits at least the specified time (up to TIMEBASE_MAX_DURATION_US), never yields; returns immediately if the timebase is not started [us]
// works with interrupts masked; the resolution is 1 us plus the call overhead
void delay_us(uint32_t delay_us);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits at least the specified time (up to TIMEBASE_MAX_DURATION_MS), never yields; returns immediately if the timebase is not started [ms]
// works with interrupts masked
void delay_ms(uint32_t delay_ms);

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_TIMEBASE_H_ */
