#include "kernel.h"

#define GIC_ON          (*(volatile unsigned int *)0x08000000)
#define GIC_ENABLE      (*(volatile unsigned int *)0x08000100)
#define CORE_ON         (*(volatile unsigned int *)0x08010000)
#define CORE_THRESHOLD  (*(volatile unsigned int *)0x08010004)
#define CORE_TAKE       (*(volatile unsigned int *)0x0801000c)
#define CORE_DONE       (*(volatile unsigned int *)0x08010010)

#define TIMER_LINE 30
#define TICKS_PER_SECOND 100

unsigned long ticks;

static void timer_next(void) {
    write_reg(cntp_tval_el0, read_reg(cntfrq_el0) / TICKS_PER_SECOND);
}

void timer_start(void) {
    GIC_ON = 1;
    GIC_ENABLE = 1u << TIMER_LINE;
    CORE_THRESHOLD = 0xff;
    CORE_ON = 1;
    timer_next();
    write_reg(cntp_ctl_el0, 1);
}

int timer_tick(void) {
    unsigned int line = CORE_TAKE;
    if ((line & 0x3ff) != TIMER_LINE) return 0;
    timer_next();
    CORE_DONE = line;
    return 1;
}
