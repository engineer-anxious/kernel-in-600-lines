#include "kernel.h"

#define PAGE_SIZE 4096
#define RAM_END 0x48000000

extern char kernel_end[];

struct page {
    struct page *next;
};

static struct page *free_pages;
unsigned long free_count;

void page_free(void *address) {
    struct page *page = address;
    page->next = free_pages;
    free_pages = page;
    free_count++;
}

void *page_alloc(void) {
    struct page *page = free_pages;
    if (!page) {
        print("kernel: out of memory\n");
        for (;;) __asm__("wfi");
    }
    free_pages = page->next;
    free_count--;

    unsigned long *word = (unsigned long *)page;
    for (int i = 0; i < PAGE_SIZE / 8; i++) word[i] = 0;
    return page;
}

void pages_start(void) {
    unsigned long first = (unsigned long)kernel_end;
    for (unsigned long address = RAM_END - PAGE_SIZE; address >= first; address -= PAGE_SIZE)
        page_free((void *)address);
}
