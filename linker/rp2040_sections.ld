
/*
 *  RP2040 linker script section definitions
 *  Martin Kopka 2022
*/

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/

ENTRY(Reset_Handler)    /* entry vector defined in startup/startup.c */

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/

SECTIONS {

    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

    /* executable code and read-only data residing in FLASH */
    .text : {

        __boot2_start = .;
        KEEP(*(.boot2))     /* 256 bytes of stage 2 bootrom must be placed at flash offset 0x00 to 0xFF */
        __boot2_end = .;

        KEEP(*(.vector_table))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);

    } > FLASH

    ASSERT(__boot2_end - __boot2_start > 0, "boot2 is missing")
    ASSERT(__boot2_end - __boot2_start == 256, "boot2 must be exactly 256 bytes")
    ASSERT(ADDR(.text) == ORIGIN(FLASH), "boot2 must start at the beginning of flash")

    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

    /* SRAM sections that persist after reset (are not initialized by startup code) */
    .noinit (NOLOAD) : {

        . = ALIGN(4);
        KEEP(*(.scratch*))  /* scratch section is placed at the start of SRAM to line up the section across build targets */
        *(.noinit*)         /* other uninitialized data */
        . = ALIGN(4);

    } > SRAM

    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

    /* inintialized data must be preloaded from FLASH at startup */
    .data : {

        . = ALIGN(4);
        _data_start = .;    /* start address of .data in SRAM */
        *(.data*)
        . = ALIGN(4);
        _data_end = .;                  /* end address of .data in SRAM */
        _data_load = LOADADDR(.data);   /* load address of .data in FLASH */

    } > SRAM AT> FLASH

    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

    /* zero-initialized data */
    .bss : {

        . = ALIGN(4);
        _bss_start = .;     /* start address of .bss in SRAM */
        *(.bss*)
        . = ALIGN(4);
        _bss_end = .;       /* end address of .bss in SRAM */

    } > SRAM

    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

    /* code executed from SRAM must be loaded from FLASH at startup */
    .sram_text :
    {
        . = ALIGN(4);
        _sram_text_start = .;   /* start address of .sram_text in SRAM */
        *(.sram_text*)
        . = ALIGN(4);
        _sram_text_end = .;                     /* end address of .sram_text in SRAM */
        _sram_text_load = LOADADDR(.sram_text); /* load address of .sram_text in FLASH */

    }> SRAM AT> FLASH

    _stack_top = ORIGIN(SRAM) + LENGTH(SRAM);   /* initial main stack pointer, used by the vector table */

    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
}

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/
