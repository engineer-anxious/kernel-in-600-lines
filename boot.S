.section .text.boot
.global _start
_start:
    ldr x0, =stack_top
    mov sp, x0

    ldr x0, =bss_start
    ldr x1, =bss_end
zero_bss:
    cmp x0, x1
    b.hs zero_done
    str xzr, [x0], #8
    b zero_bss
zero_done:

    bl kmain
hang:
    wfi
    b hang

.global firmware_call
firmware_call:
    hvc #0
    ret

.global secondary_entry
secondary_entry:
    mov sp, x0
    bl secondary_main
