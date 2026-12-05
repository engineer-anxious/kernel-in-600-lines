#include "kernel.h"

#define MAX_TASKS 8
#define PAGE_SIZE 4096
#define POWER_OFF 0x84000008

static struct task tasks[MAX_TASKS];
static struct task idle_tasks[CORES];
static int task_count;
static int alive;
static int turn;
struct task *running[CORES];

static void prepare(struct task *task, void (*start)(void), unsigned long mode) {
    char *kernel_stack = page_alloc();
    task->frame = (struct frame *)(kernel_stack + PAGE_SIZE - sizeof(struct frame));
    task->frame->elr = (unsigned long)start;
    task->frame->spsr = mode;
}

struct task *task_new(void (*start)(void), char name) {
    struct task *task = &tasks[task_count++];
    char *user_stack = page_alloc();

    prepare(task, start, 0);
    task->frame->sp_el0 = USER_STACK + PAGE_SIZE;
    task->map = vm_new_map(user_stack);

    print("kernel: program ");
    print_char(name);
    print(" sees its stack at ");
    print_hex(USER_STACK);
    print(", the real page is ");
    print_hex((unsigned long)user_stack);
    print("\n");
    task->name = name;
    task->state = READY;
    alive++;
    return task;
}

static void idle(void) {
    for (;;) __asm__("wfi");
}

void tasks_start(void) {
    for (int core = 0; core < CORES; core++) {
        struct task *task = &idle_tasks[core];
        prepare(task, idle, 5);
        task->map = kernel_map;
        task->state = RUNNING;
        running[core] = task;
    }
}

void schedule(void) {
    struct task *next = &idle_tasks[core_id()];
    if (current->state == RUNNING) current->state = READY;

    for (int i = 0; i < task_count; i++) {
        turn = (turn + 1) % task_count;
        if (tasks[turn].state == READY) {
            next = &tasks[turn];
            break;
        }
    }
    next->state = RUNNING;
    current = next;
    vm_use(current->map);
}

void task_exit(void) {
    print("kernel: program ");
    print_char(current->name);
    print(" ended at tick ");
    print_num(ticks);
    print("\n");
    current->state = DEAD;
    alive--;

    if (alive == 0) {
        print("kernel: all programs ended, power off\n");
        firmware_call(POWER_OFF, 0, 0, 0);
    }
    schedule();
}
