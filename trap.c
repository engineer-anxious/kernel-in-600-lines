#include "kernel.h"

extern char vectors[];

void trap_start(void) {
    write_reg(vbar_el1, vectors);
}

static void stop(void) {
    print("kernel: cannot continue, stopped\n");
    for (;;) __asm__("wfi");
}

static void system_call(struct frame *frame) {
    switch (frame->x[8]) {
    case 1:
        print("[core ");
        print_num(core_id());
        print("] ");
        print((const char *)frame->x[0]);
        print_num(frame->x[1]);
        print("\n");
        break;
    case 2:
        task_exit();
        break;
    case 3:
        frame->x[0] = ticks;
        break;
    }
}

struct frame *trap_sync(struct frame *frame) {
    unsigned long class = read_reg(esr_el1) >> 26;
    current->frame = frame;
    if (class == 0x15) {
        system_call(frame);
    } else {
        print("kernel: program ");
        print_char(current->name);
        print(" broke a rule, class ");
        print_hex(class);
        print(" at address ");
        print_hex(frame->elr);
        if (class == 0x20 || class == 0x24) {
            print(", touching ");
            print_hex(read_reg(far_el1));
        }
        print("\n");
        task_exit();
    }
    return current->frame;
}

struct frame *trap_irq(struct frame *frame) {
    current->frame = frame;
    if (timer_tick()) {
        if (core_id() == 0) ticks++;
        schedule();
    }
    return current->frame;
}

struct frame *trap_other(struct frame *frame) {
    print("kernel: trap inside the kernel, class ");
    print_hex(read_reg(esr_el1) >> 26);
    print(" at address ");
    print_hex(frame->elr);
    print("\n");
    stop();
    return frame;
}
