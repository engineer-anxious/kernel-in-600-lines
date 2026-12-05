#include "kernel.h"

#define UART_DATA (*(volatile unsigned char *)0x09000000)

void print_char(char c) {
    if (c == '\n') UART_DATA = '\r';
    UART_DATA = c;
}

void print(const char *text) {
    while (*text) print_char(*text++);
}

void print_num(unsigned long n) {
    char digits[20];
    int count = 0;
    do {
        digits[count++] = '0' + n % 10;
        n /= 10;
    } while (n);
    while (count) print_char(digits[--count]);
}

void print_hex(unsigned long n) {
    int shift = 60;
    while (shift > 0 && ((n >> shift) & 15) == 0) shift -= 4;
    print("0x");
    for (; shift >= 0; shift -= 4) print_char("0123456789abcdef"[(n >> shift) & 15]);
}
