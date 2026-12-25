# Standard HAL rules

Martin Kopka 2026

Requirements for every HAL in the standard HAL family (`rp2040-hal`, and the STM32 HALs to be ported: STM32G4, STM32U0, STM32U5). The RP2040 HAL is the reference implementation. When a port cannot meet a rule because of the hardware, the deviation is stated in the banner of the affected file and in this document under the chip's porting notes.

"Shall" is mandatory. "Should" is the default, and a deviation needs a reason in a comment. Anything a port takes from the reference without verifying on its own hardware is labelled a technical assumption.

## 1. Directory structure

```
<chip>-hal/
    hal-rules.md                this document
    <chip>-datasheet.pdf        reference manual / datasheet used for the register definitions (optional)
    linker/                     linker scripts: one per memory size + a shared sections script
    include/
        <chip>.h                chip header: CMSIS core include, IRQ numbers, bit-field and register access macros, wait_while(), RAM function macro
        CMSIS/                  ARM CMSIS core headers (unmodified)
        registers/              one register definition header per peripheral (<peripheral>.h)
        ll/                     LL headers (<peripheral>.h)
        generic_drivers/        generic driver headers, common.h and timebase.h
        startup/                startup headers (irq_handlers.h)
    src/
        ll/                     LL sources (only the LLs that need one; small LLs are header-only)
        generic_drivers/        generic driver sources
        startup/                vector table, reset handler, boot stage 2 (RP2040)
```

- File names are lower case and the same as the peripheral name: `ll/uart.h`, `ll/dma.h`, `generic_drivers/uart_serial.h`.
- There is no `hal/` directory. All register-level code lives in `ll/`, all chip-independent drivers in `generic_drivers/`.
- Every file starts with the standard banner (`/*`, ` *  ` lines, `*/` at column 0) naming the module, the author and the year. Third-party files (CMSIS, the pico-sdk boot stage 2) say where they come from and keep their licence line.

## 2. Layers

The HAL has four layers, from the bottom:

- **Chip header and register definitions** (`<chip>.h`, `registers/`): addresses, register structs and bit fields only, no functions except the access macros.
- **LL** (`ll/`): register-level functions, one module per peripheral. Different on every chip.
- **Generic drivers** (`generic_drivers/`): blocking and buffered drivers on top of the LLs. The API and behaviour shall be identical on every chip, so that application code compiles unchanged.
- **Startup** (`startup/`): vector table, reset handler (on RP2040 including the chip-level reset, see section 5), memory init.

The application sits on top. It provides `hw_config.h` (pins, peripheral choices, driver configuration) and the umbrella header `platform.h`.

### Include rules

- HAL headers shall include only HAL headers, `stdint.h`, `stdbool.h` and `stddef.h`. A HAL header shall never include `platform.h` or `hw_config.h`, so the HAL compiles without an application.
- A HAL source file that needs application configuration includes `platform.h` through `#if __has_include("platform.h")`, and works with defaults (or compiles to nothing) when it is absent.
- The application's `platform.h` includes the chip header, the commonly used LL headers, the generic driver headers it uses, `hw_config.h`, the mcu-utils headers and `kernel.h`.

## 3. Register access

- Naming: the UPPER_SNAKE part of a definition is the name, and a mixed-case suffix states which property of it is meant: `_Base` (address), `_End` (end address of a memory region), `_Offset` (register offset), `_Pos`, `_Msk` and `_Val_`. Examples: `WATCHDOG_Base`, `SRAM_End`, `WATCHDOG_TICK_Offset`, `WATCHDOG_TICK_CYCLES_Pos`. Third-party headers (CMSIS: `SCB_BASE`, `NVIC_BASE`) keep their own names and are never edited.
- Bit fields follow one naming scheme. A multi-bit field has `FIELD_Pos` and `FIELD_Msk`. Its named values are `FIELD_Val_NAME`, always shifted into position. A single-bit field is a plain `NAME` defined as `_BIT(n)`.
- Assembly safety: the chip header and every register header shall be includable from `.S` files. GCC defines `__ASSEMBLER__` when it preprocesses them.
  - C-only content (types, register block structs, instance pointer macros, the CMSIS core header, utility macros, `static inline` functions) is inside `#ifndef __ASSEMBLER__`.
  - Every define outside the guard expands to a plain integer expression, with no casts and no type suffixes. Where C needs an unsigned constant, `_u(x)` adds the suffix in C only (`_BIT(n)` is `(_u(1) << (n))`).
  - Each register header has a REGISTER BLOCK section (the struct, first, for easy lookup) and a REGISTER OFFSETS section with one `<BLOCK>_<REG>_Offset` define per register, relative to `<BLOCK>_Base`. A register array gets a function-like macro (`WATCHDOG_SCRATCH_Offset(n)`). A repeated sub-block gets `<BLOCK>_<SUB>_Offset(n)` for its position and `<BLOCK>_<SUB>_<REG>_Offset` for the register inside it, added together in the instruction.
  - The C side checks every offset against the struct with `_Static_assert(offsetof(...) == ..._Offset, ...)` (the first and last element of an array), so a wrong offset or a reordered struct breaks the build.
  - Usage: `ldr r0, =WATCHDOG_Base` then `ldr r1, [r0, #WATCHDOG_TICK_Offset]`.
- Register writes use the chip header macros and never hand-written shifts at the call site. The data argument comes first and the field or mask last:
  - `set_bits` / `clear_bits` / `bit_is_set` / `bit_is_clear`;
  - `write_masked(reg, value, mask)`;
  - `write_field(reg, value, FIELD)`;
  - `field_value(value, FIELD)`;
  - `field_get(reg, FIELD)`.
- Atomic access:
  - Where the chip has atomic set/clear/xor aliases (RP2040 APB/AHB peripherals), the chip header provides `set_bits_atomic`, `clear_bits_atomic`, `xor_bits_atomic`, `write_masked_atomic` and `write_field_atomic`. The LLs shall use them for registers that can be shared between an interrupt and the main code.
  - Where the chip has no aliases (STM32), the LL shall use the hardware's own write-1-to-clear / set-reset registers where they exist, and otherwise mask interrupts (PRIMASK save/restore) around a read-modify-write of a shared register.
- `wait_while(condition, max_loops)` in the chip header is the bounded busy-wait for internal hardware. It evaluates to true when the condition cleared and false on timeout.

## 4. LL rules

### Naming

- LL functions are named after what they do to the registers, so they never collide with the generic drivers:
  - `x_init_peripheral()`, `x_init_channel()`, `x_write_data_register()`, `x_read_data_register()`;
  - `x_set_target_address()`, `x_tx_fifo_is_not_full()`, `x_set_compare_value()`, `x_get_baudrate_hz()`.
- The short verbs (`x_init`, `x_write`, `x_read`, `x_write_read`, `x_transfer`) are reserved for generic drivers.
- Physical units are in every name that carries one: `_hz`, `_ms`, `_us`, `_mv`, `_lsb`, `_ticks`.

### Initialization, reset and clock ownership

- `x_init_peripheral(const x_config_t *config)` owns the whole block.
  - It shall put the block into reset and release it (RESETS on RP2040; RCC clock enable plus the RCC reset pulse on STM32), then apply the configuration. This guarantees register defaults whatever ran before (bootloader, earlier init).
  - `x_deinit_peripheral()` puts the block back into reset (and on STM32 disables its clock).
- Blocks with channels (DMA, PWM, timers with several channels, DAC):
  - They get a small `x_init_peripheral()` that only resets the block. It is called once by the application before any channel is configured, and never again while channels are running.
  - `x_init_channel()` / `x_init_slice()` configure one unit and shall never touch the reset or the clock enable.
- Resets shall not be released lazily inside a channel init, and shall not be left entirely to the user.
- Init functions take a configuration struct. Every LL with a config struct shall provide `x_config_struct_reset()`, and every caller (LLs, generic drivers, examples, applications) shall call it before filling in the fields it needs. A config struct on the stack otherwise holds random values in every field the caller forgets, including fields added to the struct later.
  - The identity the configuration belongs to (instance or channel) is a parameter of the reset function, so it cannot be forgotten: `uart_config_struct_reset(UART1, &config)`, `dma_config_struct_reset(DMA_CH3, &config)`. A block with a single instance (ADC) takes only the struct.
  - The defaults are the common, safe setting (e.g. UART 8N1 with FIFOs, SPI master mode 0 with 8-bit frames, no DMA requests, not enabled).
  - Values that depend on the board or the connected device (baud rate, SCK or SCL frequency) default to 0, which the init function rejects. A forgotten required value then fails at init instead of running with an assumed one.
  - The struct comment says "initialize with `x_config_struct_reset()` and change the required fields". The reset function comment lists the defaults.
- Init functions validate every field they can (instance, enum ranges, value ranges) before they touch the hardware. They return `bool`: false if the configuration is invalid or cannot be generated (e.g. a baud rate the dividers cannot make), in which case the hardware is left in reset or untouched.
- LL init shall not configure pins. Pin muxing belongs to the generic driver or the application.
- Values that the hardware can only approximate (baud rates, frequencies, dividers) shall be rounded to the nearest achievable value, or to the nearest one not above the request where exceeding it is harmful (SPI SCK). They shall be readable back through a getter (`x_get_baudrate_hz()`).

### Time and waiting

- LLs have no time base. They shall not wait for the bus, external devices or other outside events.
- Short waits for internal state changes use `wait_while()` with a loop count. A comment shall state how long the count lasts at the fastest and the slowest possible core clock.
- Functions that can time out return `bool` (or a status), so the caller can react.

### Interrupts

- An LL does not define interrupt handlers unless it is a dispatcher. Handlers of peripherals with one user are defined by the application.
- A shared interrupt is owned by a dispatcher in the LL (RP2040: IO_BANK0 for GPIO, PWM_WRAP, DMA IRQ_1). A dispatcher shall:
  - keep a callback table in RAM, initialized to a default callback that disables the source, so an unexpected interrupt cannot fire forever;
  - run from RAM (`SRAM_FUNC` / `CCM_SRAM`);
  - clear all pending flags in one write before calling the callbacks, so completions during a callback are not lost;
  - find the pending sources quickly (lowest bit first).
- The dispatcher API is `x_config_irq(unit, events, callback, enable)` to register, plus `x_enable_irq()` / `x_disable_irq()` to re-enable or mask without re-registering.
- Where a block has two interrupt lines (RP2040 DMA IRQ_0 / IRQ_1), one is the dispatcher's and the other is left to the application.
- The HAL may set a default priority only for an interrupt it owns completely, i.e. whose handler runs only HAL code (the timebase tick). The default and the reason are stated in the header, and the application may change the priority after the init function that sets it.
- The priority of an interrupt whose handler runs application code (dispatchers with application callbacks, application handlers) is set by the application, never by the HAL. A dispatcher's callbacks all run at the priority of the dispatched interrupt, and the HAL headers say so.

### Errata

- Silicon errata that affect a function are worked around in the LL. The workaround is commented with the erratum ID (e.g. `RP2040-E13`) and what it prevents.

## 5. Robustness

- Nothing that depends on the outside world shall hang forever. This covers every wait on a crystal, PLL lock, clock switch, external device, bus or communication partner. Each has a timeout, and the function reports it.
- On a timeout the hardware shall be put back into a defined state before returning: oscillator or PLL powered down, frequency variable zeroed, bus transfer aborted, peripheral idle.
- Waits on purely internal hardware (reset done, an internal oscillator) may stay unbounded.
- A peripheral's inputs shall be connected (pin mux) before its receiver is enabled. An unconnected input reads as a fixed level and can produce false data. Example: an RP2040 UART enabled before its RX pin was connected received a false 0xf0 character.
- Data shared between a driver and its interrupt or DMA:
  - shall be `volatile`, or protected by a memory barrier (`__DMB()`) at the point where ownership is handed over;
  - a write to a buffer read by the DMA shall be complete before the index that makes it visible is updated;
  - an index read from the DMA shall be read before the data it points to.

### Reset state

An application shall always start from the state the chip has after a reset. The reset itself, or the program that ran before it, provides that state. The startup code does not restore what a reset already restores.

- **Bootloaders.** A bootloader shall restore the reset state before it jumps to the application:
  - every peripheral it used is disabled or put back into reset, and running DMA transfers are stopped;
  - every interrupt it enabled is disabled and cleared, and SysTick is stopped;
  - the clock tree is back in its reset state (RP2040: ROSC, clk_sys from clk_ref; STM32: HSI);
  - VTOR and MSP are set from the application's vector table, CONTROL is 0, and the MPU is off.
- **STM32 startup.** A system reset already resets the whole chip, so the startup code does not touch the clocks or the peripherals.
- **RP2040 startup.** A core reset (debugger, `NVIC_SystemReset()`) resets only the processor and leaves the chip-level state as the previous program set it. A DMA channel still writing to SRAM would corrupt the new `.data` and `.bss`. The reset handler therefore puts the chip-level state into its power-on state before it initializes the RAM, mimicking the STM32 reset:
  - the ROSC is started if it is not running (its frequency settings are left alone, because they may be clocking the chip);
  - clk_ref is switched to the ROSC first, then clk_sys to clk_ref, so clk_sys always switches to a running clock; both dividers are set to 1;
  - all other clock generators are stopped, and every block in RESETS is held in reset except IO_QSPI and PADS_QSPI (the code runs from the flash);
  - the XOSC is stopped, and the watchdog and its tick are stopped;
  - the SIO GPIO outputs and output enables are cleared, and the core voltage and brown-out detection are back at their defaults.
  - The sequence uses only registers and inline functions, because `.data`, `.bss` and the RAM functions are not initialized yet.
  - The processor state (core registers, NVIC, SysTick, MPU) is not touched: a core reset restores it, and a bootloader restores it before its jump.
- **Block ownership.** Every block a module uses shall be brought out of reset by the module that owns it: the LL `x_init_peripheral()` functions, and `timebase_start_tick()` for the timer. The timebase only releases the reset, so that calling it again does not restart the time. No code may rely on a block being out of reset because an earlier program left it so.

## 6. Resource ownership

- Every driver that takes a resource lists it in its banner under "Takes ownership of resources": peripherals, DMA channels, interrupt handlers, timers.
- DMA channels:
  - Drivers shall claim them at runtime from the DMA allocator (`dma_claim_channel()` / `dma_release_channel()`) and never hardcode them.
  - Channels the application hardcodes are reserved with `HAL_DMA_RESERVED_CHANNELS` in `hw_config.h`, so the allocator never hands them out.
  - A driver that fails to initialize shall release everything it claimed.
- A generic driver shall never reset or reinitialize a shared block (the whole DMA controller, the GPIO bank). Shared blocks are initialized once by the application at startup. Each driver's banner states which ones it requires (e.g. "call `dma_init_peripheral()` and `timebase_start_tick()` once before `uart_serial_init()`").
- A generic driver shall not take an interrupt vector that the application may want. It registers a callback with the LL dispatcher instead (e.g. the UART serial TX completion is a DMA IRQ_1 callback, so the direct DMA handler stays free).
- Drivers that define globally visible symbols, which an application may also implement (`putc`, `puts`, `getc`, a UART on a fixed instance), are compiled only when enabled in `hw_config.h` with `HAL_USE_GENERIC_DRIVER_<NAME>` set to `true`. The guard is in the `.c` file. The header is always safe to include.

## 7. Timebase (`generic_drivers/timebase.h`)

The timebase provides the time, software timers and blocking delays for the generic drivers and the application. Its API is identical on every chip.

- **Two independent times.** They are never converted into each other.
  - Microseconds (`timebase_time_us_t`, `uint32_t`): read from the hardware and wrap cleanly at 2^32 (71.6 minutes). The timers, the driver timeouts and the delays run on this time, so they also work while interrupts are masked.
  - Milliseconds (`timebase_time_ms_t`, `uint32_t`): counted by a 1 ms interrupt and wrap at 2^32 (49.7 days). This is a convenience time for the application. It pauses while interrupts are masked and shall catch up afterwards: the tick interrupt counts every millisecond that has passed, and the next tick time advances by exactly 1 ms per counted tick, so the count never drifts.
- **The timebase owns its hardware.** The application uses other timers.
  - RP2040: the watchdog tick (1 us from clk_ref), the 64-bit timer, alarm 3 and `TIMER3_Handler`. The µs time is one read of `TIMERAWL`, which needs no interrupt and has no latch side effects. The ms tick is alarm 3, re-armed 1 ms ahead with catch-up.
  - STM32: LPTIM1 clocked by HSI16 / 16 (1 MHz), so it is independent of the clock tree. The HSI16 shall be kept on (HSIKERON where available). The counter runs free with ARR = 0xFFFF, and the overflow interrupt (every 65.536 ms) counts wraps, so `µs = (wraps << 16) | CNT`. CNT is read until two consecutive reads match. `timebase_get_time_us()` shall service a pending overflow flag itself, with interrupts masked, before it reads, so the µs time stays correct in a polling loop with interrupts masked, and for up to 65 ms of masked time without polling. The ms tick uses the compare interrupt (CMP advanced by 1000 per tick, with catch-up). Clock source availability: G4 (RM0440) and U0 (RM0503) allow LSI, LSE, HSI16, PCLK and LPTIM_IN; U5 allows MSIK, LSI, HSI16 and LSE (RCC_CCIPR3).
  - `timebase_start_tick()` sets the tick interrupt to the lowest priority: the tick catches up when delayed, and it shall not delay any other interrupt. The application may raise it afterwards. Calling `timebase_start_tick()` again sets it back to the lowest priority.
- **API**
  - `bool timebase_start_tick(void)`: called once at startup (RP2040: after clk_ref is final, and again if clk_ref changes). There is no stop function: the HAL always owns the timebase.
  - `timebase_get_time_us()` and `timebase_get_time_ms()`: inline reads.
  - weak `void timebase_yield(void)`: empty by default (busy-wait). It is called by everything that waits through the timebase: driver timeouts, full buffers and `timebase_wait_while()`. The application may call it while it waits for a timer.
  - `timebase_timer_t`, owned by the caller:
    - `timebase_timer_start(&t, us)` and `timebase_timer_start_ms(&t, ms)`. Durations are clamped to 4294966000 us (`TIMEBASE_MAX_DURATION_US`), so a large ms value cannot overflow into a short timeout.
    - `timebase_timer_restart()`, `timebase_timer_stop()` and `timebase_timer_is_running()`.
    - `timebase_timer_get_time_us()` and `timebase_timer_get_time_ms()`: the elapsed time.
    - `timebase_timer_is_expired()`: true only when the elapsed time exceeds the duration (never early). The expiry is latched, so the timer stays expired until it is restarted. A stopped timer is never expired. The first check must come within 71.6 minutes of the start.
  - `timebase_wait_while(condition, timeout_ms)`: evaluates to true if the condition cleared, false on timeout.
  - `delay_us(us)` and `delay_ms(ms)`:
    - Both are strongly defined, always block and never call `timebase_yield()`, so the caller always knows what they get.
    - They wait at least the requested time: the loop runs while the elapsed time is not more than the delay.
    - `delay_ms()` multiplies by 1000 and calls `delay_us()`, with the same clamp as the timers.
    - Both work with interrupts masked, and return immediately if the timebase has not been started.
- **Kernel applications** start the timebase like any other application and override `timebase_yield()` with `if (kernel_in_task()) kernel_yield();`. The HAL shall not depend on the kernel.
- **In the drivers**
  - Drivers never compute `now - start` themselves; they use `timebase_timer_t`.
  - A polling loop checks `timebase_timer_is_expired()` and calls `timebase_yield()` on every pass. One timer covers a whole transfer.

## 8. Generic drivers: common behaviour

- The API (names, arguments, return values, behaviour) is identical on every chip. A chip-specific instance type (`I2C_t *`, `SPI_t *`) is the only allowed difference.
- Functions return `hal_status_t` from `generic_drivers/common.h`:
  - `HAL_STATUS_OK`, `_ERROR`, `_INVALID_ARGUMENT`, `_TIMEOUT`;
  - `_NACK_ADDRESS`, `_NACK_DATA`, `_ARBITRATION_LOST`;
  - `_NO_RESOURCE`.
  - New codes are added there, never per driver.
- On `HAL_STATUS_INVALID_ARGUMENT` and `HAL_STATUS_NO_RESOURCE` nothing has been done and nothing stays claimed or enabled.
- On `HAL_STATUS_TIMEOUT` the transfer has been aborted and the peripheral is ready for the next one.
- Timeouts are passed in milliseconds (`timeout_ms`) and only where an outside party can stall the operation. Operations the hardware always completes (UART transmission without flow control, memory-to-memory DMA) have no timeout.
- All waiting goes through `timebase_yield()`, so a kernel application keeps running other tasks.
- The generic driver configures its pins (function select, pulls).
- An init function can be called again to re-initialize. A `deinit` function stops the transfers, puts the peripheral into reset and releases its resources.

## 9. Generic drivers: specific requirements

### UART serial (`generic_drivers/uart_serial.h`)

The buffered serial port for the shell, `printf` and the host protocol. It has one instance, selected in `hw_config.h`, so no handle is passed around and fault handlers can use it. Specialized UART uses (RS485, other protocols) get their own drivers.

Configuration (`hw_config.h`):

- Required: `HAL_USE_GENERIC_DRIVER_UART_SERIAL` (`true`), `UART_SERIAL`, `UART_SERIAL_BAUD`, `UART_SERIAL_TX_GPIO`, `UART_SERIAL_RX_GPIO`, `UART_SERIAL_TX_FIFO_SIZE` and `UART_SERIAL_RX_FIFO_SIZE` (2 - 32768 bytes).
- A missing or invalid value shall stop the build with `#error`.
- The frame format is 8N1.

Transmission:

- Once initialized, the driver shall not drop any byte written to it.
- The write functions copy the data into a circular TX buffer and return. When the buffer is full, they wait for space through `timebase_yield()` instead of discarding data or returning early.
- Transmission has no timeout: without flow control the UART always drains the buffer.
- The TX buffer is sent by DMA in contiguous blocks (at most two per wrap). The next block is started from the DMA completion interrupt, registered as a dispatcher callback.
- Transmission shall also be possible while interrupts cannot be served (masked interrupts, a higher-priority ISR, the fatal fault handler):
  - while waiting for buffer space, the write functions shall themselves account a finished DMA block and start the next one;
  - `uart_serial_is_transmitting()` shall do the same on every call. Calling it in a loop until it returns false sends the whole buffer without interrupts.
  - It returns true while data is in the buffer or the UART is still shifting out the last character.
- Accounting a finished block and starting the next one is protected against the completion interrupt (interrupts masked for the few instructions it takes). It accounts each block exactly once.
- The write functions are not reentrant. Writing from an interrupt while a task is writing is not allowed, except from the fatal handler, because the interrupted task never continues.
- Before `uart_serial_init()` the write functions return without effect.
- `uart_serial_get_tx_space()` returns how many bytes can be written without waiting.

Reception:

- The RX DMA writes continuously into a circular RX buffer with no CPU involvement per byte (RP2040: a second DMA channel restarts the RX channel at the buffer start; STM32: DMA circular mode).
- The RX head is computed from the DMA transfer counter. A counter state equal to the buffer end (between the end of a pass and the restart) shall be read as index 0.
- When more than `UART_SERIAL_RX_FIFO_SIZE - 1` bytes stay unread, the oldest data is overwritten. This cannot be detected and is documented. The UART overrun error only reports bytes lost in the hardware FIFO.
- `uart_serial_read_byte()` / `getc()` / `uart_serial_peek_rx()` return 0 when the buffer is empty. Binary users check `uart_serial_get_rx_count()` first.
- `uart_serial_read()` reads what is available without waiting.
- `uart_serial_read_timeout()` waits until the requested number of bytes is available.
  - On a timeout it reads nothing, and the received bytes stay in the buffer.
  - A length that cannot fit the buffer returns `HAL_STATUS_INVALID_ARGUMENT`.
- `uart_serial_read_frame()` reads up to one of the end characters.
  - It stores the terminating character in the last byte of the caller's buffer.
  - An incomplete frame is left in the RX buffer and 0 is returned.
- `uart_serial_flush_rx()` discards the received data.

Errors:

- `uart_serial_get_errors()` returns the receive errors since the last `uart_serial_clear_errors()`, using the STM32 USART_ISR bit layout:
  - `UART_SERIAL_ERROR_PARITY` = bit 0;
  - `_FRAMING` = bit 1;
  - `_NOISE` = bit 2 (STM32 only);
  - `_OVERRUN` = bit 3.
- A break is reported as a framing error on every chip.

Output hooks:

- `putc()`, `puts()` and `getc()` are link-time aliases of `uart_serial_write_byte()`, `uart_serial_write_string()` and `uart_serial_read_byte()`.
- `puts()` does not append a new line.

Initialization:

- `uart_serial_init()` connects the pins before the UART receiver is enabled (see section 5), claims its DMA channels and flushes the RX buffer.
- It returns `HAL_STATUS_NO_RESOURCE` when not enough DMA channels are free, and `HAL_STATUS_INVALID_ARGUMENT` when the baud rate cannot be generated.

### I2C (`generic_drivers/i2c.h`)

- Blocking master transfers with 7-bit addresses: `i2c_init()`, `i2c_write()`, `i2c_read()`, `i2c_write_read()`.
- `stop = false` keeps the bus for a repeated START.
- Bus errors map to `HAL_STATUS_NACK_ADDRESS`, `_NACK_DATA` and `_ARBITRATION_LOST`.
- On a timeout the transfer is aborted.
- `i2c_init()` enables the internal pull-ups as a backup to the external ones.

### SPI (`generic_drivers/spi.h`)

- Blocking 8-bit master transfers: `spi_init()`, `spi_transfer()` (full duplex), `spi_write()` and `spi_read()`.
- The chip select is a GPIO controlled by the caller (`spi_cs_init()`, `spi_select()`, `spi_deselect()`), never the hardware chip select.
- The SCK frequency is the highest one not above the requested baud rate.

### DMA allocator (`generic_drivers/dma_allocator.h`)

- `dma_claim_channel()` returns a free channel, or `DMA_CH_NONE` when none is free.
- `dma_release_channel()` frees a channel and ignores reserved ones. `dma_channel_is_claimed()` reports whether a channel is taken.
- No initialization is needed. Claiming and releasing are interrupt-safe (on RP2040 from core 0 only).
- Reserved channels (`HAL_DMA_RESERVED_CHANNELS`) are never handed out.

### DMA memory (`generic_drivers/dma_memory.h`)

- Memory copy and fill using a channel claimed per transfer.
- Asynchronous variants (`_start`) take a caller-owned `dma_memory_transfer_t` handle and an optional completion callback, with `dma_memory_is_busy()` to poll.
- Blocking variants wait through `timebase_yield()`.
- Transfers shorter than `DMA_MEMORY_MIN_DMA_SIZE`, or started when no channel is free (blocking variants), are done by the CPU, so the operation never fails for lack of a channel.
- The widest transfer size the alignment allows is used. The channels run at low bus priority.

## 10. Verification

- Every change shall build clean with `-Wall -Werror` (and should with `-Wextra`) under the project Makefile.
- Arithmetic that can be checked on the host (dividers, PLL search, baud rates, conversions, ring buffer and dispatcher logic) should be tested on the host against a reference or brute force. The test is described in the change.
- What has not been run on hardware (register sequences, timing, interrupt priority interaction) is stated as such, and estimated values are labelled technical assumptions.

## 11. STM32 porting notes

- **Timebase:** LPTIM1 from HSI16 / 16 with the overflow extension and the compare ms tick, as described in section 7. It is supported on STM32G4, STM32U0 and STM32U5. The timebase instance may become configurable later (G4 has only LPTIM1).
- **Reset and clock enable:** `x_init_peripheral()` enables the RCC clock and pulses the RCC reset of the block. `x_deinit_peripheral()` holds the reset and disables the clock.
- **DMA:** the allocator hands out DMA channels. The request routing (DMAMUX on STM32G4 / U0, request selection in GPDMA on STM32U5) is part of the LL channel configuration. A shared DMA interrupt dispatcher is needed only where several channels share one vector.
- **UART serial:**
  - The RX channel runs in circular mode, so the driver claims 2 channels instead of the RP2040's 3.
  - The RX head comes from CNDTR (or the GPDMA equivalent).
  - The error bits are the USART_ISR bits 0 - 3.
  - On STM32 the TX DMA completion interrupt has its own vector per channel. The driver shall still not take that vector directly. It registers through the HAL's DMA IRQ dispatch, so the application keeps control of the vectors.
- **Atomic access:** the STM32 peripherals have no atomic aliases, see section 3.
