#include "user.h"

static void work(void) {
    for (volatile unsigned long i = 0; i < 200000000; i++);
}

static void run(const char *text) {
    for (unsigned long round = 1; round <= 3; round++) {
        work();
        call_print(text, round);
    }
    call_exit();
}

void program_a(void) { run("A: finished round "); }
void program_b(void) { run("B: finished round "); }
void program_c(void) { run("C: finished round "); }
void program_d(void) { run("D: finished round "); }
