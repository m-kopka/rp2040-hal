#ifndef _LL_TIMER_H_
#define _LL_TIMER_H_

/*
 *  RP2040 Timer LL driver
 *  Martin Kopka 2024
 *
 *  64-bit microsecond timer with 4 alarms, counts the 1 us tick of the watchdog (watchdog_start_tick() must be called first).
 *  After reset, the timer is paused while a processor is in debug mode (DBGPAUSE), timeouts behave differently with a debugger attached.
 *  The alarm interrupt handlers (TIMER0_Handler - TIMER3_Handler) are defined by the application.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

//---- ENUMERATIONS ----------------------------------------------------------------------------------------------------------------------------------------------

// timer alarms, each with its own interrupt (TIMERx_IRQn)
typedef enum {

    TIMER_ALARM0 = 0,
    TIMER_ALARM1 = 1,
    TIMER_ALARM2 = 2,
    TIMER_ALARM3 = 3

} timer_alarm_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// returns the time since the tick was started [us]; safe to call from tasks, interrupts and both cores
static inline uint64_t timer_get_us(void) {

    uint32_t high, low;

    // read the raw registers (no latching); retry if the low word wrapped between the reads
    do {

        high = TIMER->TIMERAWH;
        low  = TIMER->TIMERAWL;

    } while (high != TIMER->TIMERAWH);

    return (((uint64_t)high << 32) | low);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns the low 32 bits of the time since the tick was started, wraps every ~71 minutes; use (now - start) for intervals [us]
static inline uint32_t timer_get_us_32(void) {return (TIMER->TIMERAWL);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits for the specified time [us]
// CAUTION: blocking; the watchdog tick must be running, otherwise the function never returns
static inline void timer_delay_us(uint32_t delay_us) {

    uint32_t start_us = TIMER->TIMERAWL;
    while ((TIMER->TIMERAWL - start_us) < delay_us);
}

//---- ALARM FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------

// arms the alarm to fire at the specified time (low 32 bits of the timer) [us]
// returns true if the alarm is armed or has already fired; returns false if the time had already passed (the alarm is disarmed and does not fire)
// the alarm only fires when the timer equals the target, a target in the past would otherwise fire after the 32-bit wrap (~71 minutes)
static inline bool timer_alarm_arm(timer_alarm_t alarm, uint32_t target_us) {

    uint32_t primask = __get_PRIMASK();
    __disable_irq();    // the check below must not be interrupted by the alarm's own handler

    TIMER->ALARM[alarm] = target_us;    // arms the alarm
    bool armed = true;

    if ((bit_is_set(TIMER->ARMED, 1u << alarm)) && ((int32_t)(TIMER->TIMERAWL - target_us) >= 0)) {

        TIMER->ARMED = (1u << alarm);   // disarm (write 1 to clear)

        // the alarm may have fired between the two reads above; its raw interrupt is latched in that case
        armed = bit_is_set(TIMER->INTR, 1u << alarm);
    }

    __set_PRIMASK(primask);
    return (armed);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disarms the alarm, it will not fire
static inline void timer_alarm_disarm(timer_alarm_t alarm) {TIMER->ARMED = (1u << alarm);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the alarm is armed and has not fired yet
static inline bool timer_alarm_is_armed(timer_alarm_t alarm) {return (bit_is_set(TIMER->ARMED, 1u << alarm) != 0);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// clears the pending interrupt of the alarm; call it in the alarm's interrupt handler
static inline void timer_alarm_acknowledge_irq(timer_alarm_t alarm) {TIMER->INTR = (1u << alarm);}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// enables the interrupt of the alarm (TIMERx_IRQn)
static inline void timer_alarm_enable_irq(timer_alarm_t alarm) {

    set_bits_atomic(TIMER->INTE, 1u << alarm);
    NVIC_EnableIRQ(TIMER0_IRQn + alarm);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// disables the interrupt of the alarm (TIMERx_IRQn)
static inline void timer_alarm_disable_irq(timer_alarm_t alarm) {

    NVIC_DisableIRQ(TIMER0_IRQn + alarm);
    clear_bits_atomic(TIMER->INTE, 1u << alarm);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _LL_TIMER_H_ */
