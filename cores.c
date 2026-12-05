#include "kernel.h"

#define START_CORE 0xC4000003

void secondary_entry(void);

static char lock;

int core_id(void) {
    return read_reg(mpidr_el1) & 0xff;
}

void kernel_lock(void) {
    while (__atomic_test_and_set(&lock, __ATOMIC_ACQUIRE));
}

void kernel_unlock(void) {
    __atomic_clear(&lock, __ATOMIC_RELEASE);
}

void cores_start(void) {
    for (int core = 1; core < CORES; core++)
        firmware_call(START_CORE, core, (unsigned long)secondary_entry, (unsigned long)running[core]->frame);
}

void secondary_main(void) {
    kernel_lock();
    trap_start();
    vm_on();
    timer_start();

    print("kernel: core ");
    print_num(core_id());
    print(" is running\n");
    trap_return(current->frame);
}
