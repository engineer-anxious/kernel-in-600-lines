struct frame {
    unsigned long x[31];
    unsigned long elr;
    unsigned long spsr;
    unsigned long sp_el0;
};

#define CORES 4

enum { DEAD, READY, RUNNING };

struct task {
    struct frame *frame;
    unsigned long *map;
    int state;
    char name;
};

#define read_reg(name) ({ unsigned long value; __asm__ volatile("mrs %0, " #name : "=r"(value)); value; })
#define write_reg(name, value) __asm__ volatile("msr " #name ", %0" : : "r"((unsigned long)(value)))

void print_char(char c);
void print(const char *text);
void print_num(unsigned long n);
void print_hex(unsigned long n);

void trap_start(void);
void trap_return(struct frame *frame);

extern unsigned long ticks;
void timer_start(void);
int timer_tick(void);

extern unsigned long free_count;
void pages_start(void);
void *page_alloc(void);
void page_free(void *address);

extern struct task *running[CORES];
#define current running[core_id()]
struct task *task_new(void (*start)(void), char name);
void task_exit(void);
void schedule(void);
void tasks_start(void);

int core_id(void);
void kernel_lock(void);
void kernel_unlock(void);
void cores_start(void);

unsigned long firmware_call(unsigned long function, unsigned long a, unsigned long b, unsigned long c);

#define USER_STACK 0x80000000
extern unsigned long *kernel_map;
void vm_start(void);
void vm_on(void);
unsigned long *vm_new_map(void *stack_page);
void vm_use(unsigned long *map);

void program_a(void);
void program_b(void);
void program_c(void);
void program_d(void);
