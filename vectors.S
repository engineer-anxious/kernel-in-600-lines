.macro SAVE
    sub sp, sp, #272
    stp x0, x1, [sp, #0]
    stp x2, x3, [sp, #16]
    stp x4, x5, [sp, #32]
    stp x6, x7, [sp, #48]
    stp x8, x9, [sp, #64]
    stp x10, x11, [sp, #80]
    stp x12, x13, [sp, #96]
    stp x14, x15, [sp, #112]
    stp x16, x17, [sp, #128]
    stp x18, x19, [sp, #144]
    stp x20, x21, [sp, #160]
    stp x22, x23, [sp, #176]
    stp x24, x25, [sp, #192]
    stp x26, x27, [sp, #208]
    stp x28, x29, [sp, #224]
    str x30, [sp, #240]
    mrs x0, elr_el1
    mrs x1, spsr_el1
    mrs x2, sp_el0
    stp x0, x1, [sp, #248]
    str x2, [sp, #264]
.endm

.macro RESTORE
    ldp x0, x1, [sp, #248]
    ldr x2, [sp, #264]
    msr elr_el1, x0
    msr spsr_el1, x1
    msr sp_el0, x2
    ldp x0, x1, [sp, #0]
    ldp x2, x3, [sp, #16]
    ldp x4, x5, [sp, #32]
    ldp x6, x7, [sp, #48]
    ldp x8, x9, [sp, #64]
    ldp x10, x11, [sp, #80]
    ldp x12, x13, [sp, #96]
    ldp x14, x15, [sp, #112]
    ldp x16, x17, [sp, #128]
    ldp x18, x19, [sp, #144]
    ldp x20, x21, [sp, #160]
    ldp x22, x23, [sp, #176]
    ldp x24, x25, [sp, #192]
    ldp x26, x27, [sp, #208]
    ldp x28, x29, [sp, #224]
    ldr x30, [sp, #240]
    add sp, sp, #272
.endm

.macro SLOT target
    .balign 0x80
    b \target
.endm

.balign 0x800
.global vectors
vectors:
    SLOT other_entry
    SLOT other_entry
    SLOT other_entry
    SLOT other_entry

    SLOT other_entry
    SLOT irq_entry
    SLOT other_entry
    SLOT other_entry

    SLOT sync_entry
    SLOT irq_entry
    SLOT other_entry
    SLOT other_entry

    SLOT other_entry
    SLOT other_entry
    SLOT other_entry
    SLOT other_entry

sync_entry:
    SAVE
    bl kernel_lock
    mov x0, sp
    bl trap_sync
    b trap_return

irq_entry:
    SAVE
    bl kernel_lock
    mov x0, sp
    bl trap_irq
    b trap_return

other_entry:
    SAVE
    mov x0, sp
    bl trap_other
    b trap_return

.global trap_return
trap_return:
    mov sp, x0
    bl kernel_unlock
    RESTORE
    eret
