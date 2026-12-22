
/*
 *  RP2040 startup code
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"
#include <stddef.h>

//---- LINKER SCRIPT SYMBOLS -------------------------------------------------------------------------------------------------------------------------------------

extern uint32_t _sram_text_load;    // start address of .sram_text segment in FLASH
extern uint32_t _sram_text_start;   // start address of .sram_text segment in SRAM
extern uint32_t _sram_text_end;     //   end address of .sram_text segment in SRAM

extern uint32_t _data_load;         // start address of .data segment in FLASH (load address)
extern uint32_t _data_start;        // start address of .data segment in SRAM
extern uint32_t _data_end;          //   end address of .data segment in SRAM

extern uint32_t _bss_start;         // start address of .bss segment in SRAM
extern uint32_t _bss_end;           //   end address of .bss segment in SRAM

//---- FUNCTIONS -------------------------------------------------------------------------------------------------------------------------------------------------

extern int main(void);

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// entry point executed by the CPU after reset
__attribute__((optimize("no-tree-loop-distribute-patterns")))   // do not optimize this into calls to memcpy() and memset(). Application may overload those to who knows what, and the startup suddenly fails
void Reset_Handler(void) {

    // copy the .data segment from FLASH to SRAM (initialized data)
    uint32_t *source      = &_data_load;
    uint32_t *destination = &_data_start;
    while (destination < &_data_end) *destination++ = *source++;

    // zero the .bss segment in SRAM (zero-initialized data)
    destination = &_bss_start;
    while (destination < &_bss_end) *destination++ = 0x00000000;

    // copy .sram_text segment from FLASH to SRAM
    source = &_sram_text_load;
    destination = &_sram_text_start;
    while (destination < &_sram_text_end) *destination++ = *source++;

    main();     // branch to main

    // main should not return
    NVIC_SystemReset();
    while (1);
}

//---- WEAK FALLBACK FUNCTIONS -----------------------------------------------------------------------------------------------------------------------------------

// GCC often recognizes code which loops over large amounts of data tries optimizing it
// by replacing the code by a call to the standard memset, memcpy, memmove, and memcmp.
// To prevent this from failing at link time, we need to define a weak implementations of these functions.
// These functions can be overriden by the application with a more efficient implementation.
// Alternatively, include mcu-utils available at https://github.com/m-kopka/mcu-utils.git

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies len bytes from src to dest (the memory areas must not overlap), returns dest
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memcpy(void *dest, const void *src, size_t len) {

    if (len == 0) return (dest);

    // index with a negative offset from the end, so the loop counter is also the end condition (adds + bmi, 4 instructions per byte)
    uint8_t       *d_end = (uint8_t*)dest + len;
    const uint8_t *s_end = (const uint8_t*)src + len;
    int32_t       offset = -(int32_t)len;

    do {

        d_end[offset] = s_end[offset];

    } while (++offset < 0);

    return (dest);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// copies len bytes from src to dest, the memory areas may overlap, returns dest
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memmove(void *dest, const void *src, size_t len) {

    if ((len == 0) || (dest == src)) return (dest);

    uint8_t       *d = dest;
    const uint8_t *s = src;

    // dest below src: copy forward (same loop as memcpy)
    if ((uintptr_t)d < (uintptr_t)s) {

        uint8_t *d_end = d + len;
        const uint8_t *s_end = s + len;
        int32_t offset = -(int32_t)len;

        do {

            d_end[offset] = s_end[offset];

        } while (++offset < 0);

    // dest above src: copy backward so the source is read before it is overwritten
    } else {

        size_t index = len;

        do {

            index--;
            d[index] = s[index];

        } while (index != 0);
    }

    return (dest);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// sets len bytes at dest to the low byte of val, returns dest
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
void *memset(void *dest, int val, size_t len) {

    if (len == 0) return (dest);

    uint8_t *d_end = (uint8_t*)dest + len;
    int32_t offset = -(int32_t)len;

    do d_end[offset] = (uint8_t)val; while (++offset < 0);
    return (dest);
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// compares len bytes of a and b, returns 0 if equal, else the difference of the first differing bytes (compared as unsigned char)
__attribute__((weak, optimize("no-tree-loop-distribute-patterns")))
int memcmp(const void *a, const void *b, size_t len) {

    if (len == 0) return (0);

    const uint8_t *a_end = (const uint8_t*)a + len;
    const uint8_t *b_end = (const uint8_t*)b + len;
    int32_t       offset = -(int32_t)len;

    do {

        int difference = a_end[offset] - b_end[offset];
        if (difference != 0) return (difference);

    } while (++offset < 0);

    return (0);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
