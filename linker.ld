ENTRY(_start)
SECTIONS {
    . = 0x40080000;
    .boot   : { *(.text.boot) }

    . = ALIGN(4096);
    user_start = .;
    .user   : { *user*.o(.text* .rodata*) }
    . = ALIGN(4096);
    user_end = .;

    .text   : { *(.text*) }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    . = ALIGN(16);
    bss_start = .;
    .bss    : { *(.bss*) *(COMMON) }
    . = ALIGN(16);
    bss_end = .;
    . = ALIGN(4096);
    . += 0x4000;
    stack_top = .;
    kernel_end = .;
}
