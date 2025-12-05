ENTRY(start)

SECTIONS
{
    /* Kernel begins at 1MB */
    . = 0x00100000;

    /* Multiboot header FIRST */
    .multiboot :
    {
        *(.multiboot)
    }

    /* Then code */
    .text ALIGN(4K) :
    {
        *(.text*)
        *(.rodata*)
    }

    /* Data */
    .data ALIGN(4K) :
    {
        *(.data*)
    }

    /* BSS */
    .bss ALIGN(4K) :
    {
        *(.bss*)
        *(COMMON)
    }
}
