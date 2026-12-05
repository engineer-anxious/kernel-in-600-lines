#include "kernel.h"

void kmain(void) {
    kernel_lock();
    print("kernel: booted\n");
    trap_start();
    timer_start();
    pages_start();
    vm_start();
    vm_on();

    task_new(program_a, 'A');
    task_new(program_b, 'B');
    task_new(program_c, 'C');
    task_new(program_d, 'D');

    tasks_start();
    cores_start();
    print("kernel: starting 4 programs\n");
    trap_return(current->frame);
}
