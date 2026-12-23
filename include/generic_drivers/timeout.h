#ifndef _GENERIC_DRIVERS_TIMEOUT_H_
#define _GENERIC_DRIVERS_TIMEOUT_H_

/*
 *  Generic driver timeouts
 *  Martin Kopka 2026
 *
 *  Millisecond timeouts for the generic drivers and the application, with the same API on every supported chip.
 *  The timeout module owns one time base: on RP2040 the microsecond timer (clocked by the watchdog tick), on STM32 LPTIM1 (clocked by the LSI).
 *  Both count in 1.024 ms units, so the timeouts last up to 2.4 % longer than requested (never shorter).
 *  timeout_start_tick() must be called once at startup, after clk_ref is final (RP2040).
 *
 *  timeout_get_ms() and timeout_yield() have weak default implementations that the application can override, e.g. with the kernel:
 *
 *  uint32_t timeout_get_ms(void) {return (kernel_get_time_ms());}
 *  void timeout_yield(void)      {if (kernel_in_task()) kernel_yield();}
 *
 *  and call timeout_stop_tick() at startup instead of timeout_start_tick() to free the time base. Override both together: with a yielding
 *  timeout_yield() one polling loop iteration takes a whole scheduler round.
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>

//---- STRUCTS ---------------------------------------------------------------------------------------------------------------------------------------------------

// timeout state, owned by the caller
typedef struct {

    uint32_t start_ms;          // time of timeout_start() or timeout_restart() [ms]
    uint32_t duration_ms;       // timeout duration [ms]

} timeout_t;

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

// starts the time base of the timeouts (RP2040: the watchdog tick from clk_ref); returns false if it cannot be started
bool timeout_start_tick(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// stops the time base of the timeouts when the application overrides timeout_get_ms() (RP2040: does nothing, the watchdog needs its tick)
void timeout_stop_tick(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns a free-running time that wraps at 2^32 [ms]; weak, can be overridden by the application
// the default implementations count in 1.024 ms units (RP2040: microseconds / 1024, STM32: LSI / 32), timeouts last up to 2.4 % longer
uint32_t timeout_get_ms(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// called in polling loops that made no progress; weak, the default implementation returns immediately (busy-wait)
// CAUTION: the drivers may also be called from interrupts, an implementation that yields must check the context first
void timeout_yield(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// starts a timeout of the specified duration (up to a minute) [ms]
static inline void timeout_start(timeout_t *timeout, uint32_t duration_ms) {

    timeout->start_ms = timeout_get_ms();
    timeout->duration_ms = duration_ms;
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// restarts a timeout with its duration from now, e.g. after each transferred byte
static inline void timeout_restart(timeout_t *timeout) {

    timeout->start_ms = timeout_get_ms();
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// returns true if the timeout has expired; never early: the elapsed time must exceed the duration (1 ms tick granularity)
static inline bool timeout_is_expired(const timeout_t *timeout) {

    return ((timeout_get_ms() - timeout->start_ms) > timeout->duration_ms);
}

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// waits while the condition is true, at most timeout_ms; calls timeout_yield() in every iteration
// evaluates to true if the condition became false, false on timeout
#define timeout_wait_while(condition, timeout_ms) ({                \
    timeout_t __timeout;                                            \
    timeout_start(&__timeout, (timeout_ms));                        \
    while ((condition) && !timeout_is_expired(&__timeout)) timeout_yield();  \
    !(condition);                                                   \
})

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _GENERIC_DRIVERS_TIMEOUT_H_ */
