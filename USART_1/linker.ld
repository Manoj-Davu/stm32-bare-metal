ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 256K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    /* Interrupt vector table and program code in Flash */
    .text :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))

        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        *(.glue_7)
        *(.glue_7t)

        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* Initialized variables: load from Flash, execute from RAM */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;

        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);

    /* Zero-initialized variables in RAM */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;

        *(.bss*)
        *(COMMON)

        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Reserve a stack region at the top of RAM */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        . = . + 0x400;
        _estack = .;
    } > RAM

    /* Discard metadata not needed in the firmware image */
    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
    }
}
