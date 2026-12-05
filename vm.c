#include "kernel.h"

#define PAGE_SIZE 4096
#define RAM_START 0x40000000
#define RAM_END 0x48000000

#define VALID (1UL << 0)
#define TABLE (1UL << 1)
#define USER (1UL << 6)
#define READ_ONLY (1UL << 7)
#define ACCESSED (1UL << 10)
#define NO_KERNEL_RUN (1UL << 53)
#define NO_USER_RUN (1UL << 54)

#define KERNEL_PAGE (NO_USER_RUN)
#define DEVICE_PAGE (NO_USER_RUN | NO_KERNEL_RUN)
#define USER_CODE (USER | READ_ONLY | NO_KERNEL_RUN)
#define USER_DATA (USER | NO_USER_RUN | NO_KERNEL_RUN)

extern char user_start[], user_end[];

unsigned long *kernel_map;

void vm_map(unsigned long *map, unsigned long address, unsigned long page, unsigned long flags) {
    for (int shift = 30; shift > 12; shift -= 9) {
        unsigned long *entry = &map[(address >> shift) & 511];
        if (!(*entry & VALID)) *entry = (unsigned long)page_alloc() | TABLE | VALID;
        map = (unsigned long *)(*entry & 0x0000fffffffff000);
    }
    map[(address >> 12) & 511] = page | flags | ACCESSED | TABLE | VALID;
}

void vm_start(void) {
    unsigned long a;
    kernel_map = page_alloc();

    for (a = RAM_START; a < RAM_END; a += PAGE_SIZE) vm_map(kernel_map, a, a, KERNEL_PAGE);
    for (a = (unsigned long)user_start; a < (unsigned long)user_end; a += PAGE_SIZE) vm_map(kernel_map, a, a, USER_CODE);
    for (a = 0x08000000; a < 0x08020000; a += PAGE_SIZE) vm_map(kernel_map, a, a, DEVICE_PAGE);
    vm_map(kernel_map, 0x09000000, 0x09000000, DEVICE_PAGE);
}

static void forget_old_translations(void) {
    __asm__("tlbi vmalle1");
    __asm__("isb");
}

void vm_on(void) {
    write_reg(mair_el1, 0xff);
    write_reg(tcr_el1, 25 | (1UL << 23));
    write_reg(ttbr0_el1, kernel_map);
    forget_old_translations();
    write_reg(sctlr_el1, read_reg(sctlr_el1) | 1);
    __asm__("isb");
}

unsigned long *vm_new_map(void *stack_page) {
    unsigned long *map = page_alloc();
    map[0] = kernel_map[0];
    map[1] = kernel_map[1];
    vm_map(map, USER_STACK, (unsigned long)stack_page, USER_DATA);
    return map;
}

void vm_use(unsigned long *map) {
    write_reg(ttbr0_el1, map);
    forget_old_translations();
}
