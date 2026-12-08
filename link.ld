ENTRY(_reset);

/* define memory regions */
MEMORY
{
    flash (rx) : ORIGIN = 0x08000000, LENGTH = 32K
    sram (rwx) : ORIGIN = 0x20000000, LENGTH = 8K 
}

/* place stack at end of sram */
_stack_end = ORIGIN(sram) + LENGTH(sram);

SECTIONS
{
    
    /* place vectors at start of flash */
    .vectors : { KEEP(*(.vectors)) } > flash
    .text : { *(.text) }             > flash
    .rodata : { *(.rodata) }         > flash

    /* .data, .bss need to be copied to RAM at runtime - export offsets for each to make this possible */
    .data :
    {
        _data_start = .;
        *(.data)
        _data_end = .;
    } > sram AT > flash

    /* _data_load is the load address (addr in flash) of .data */
    _data_load = LOADADDR(.data);

    .bss :
    {
        _bss_start = .;
        *(.bss)
        *(COMMON)
        _bss_end = .;
    } > sram

    . = ALIGN(8);

}