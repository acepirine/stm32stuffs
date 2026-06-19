MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    SRAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 96K
}

SECTIONS
{
    .isr_vector : {
        KEEP(*(.isr_vector))
    } > FLASH

    .text : {
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
    } > FLASH

    .data : {
        _sdata = .;
        *(.data)
        *(.data.*)
        _edata = .;
    } > SRAM AT > FLASH

    .bss : {
        _sbss = .;          /* start of BSS */
        *(.bss)
        *(.bss.*)
        *(COMMON)
        _ebss = .;          /* end of BSS */
    } > SRAM

    .stack : {
        *(.stack)
    } > SRAM
}