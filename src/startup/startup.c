
/*  RP2040 startup code
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include "rp2040.h"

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
__attribute__((optimize("no-tree-loop-distribute-patterns")))   // do not optimize this into calls to memcpy() and memset()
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

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
