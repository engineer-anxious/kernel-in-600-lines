# kernel-in-600-lines

A tiny teaching kernel for 64-bit ARM. It boots on QEMU's `virt` machine with 4 cores, runs four small programs side by side, and powers off when they are done. 619 lines of C and assembly.

I asked Claude to write the smallest kernel that still shows the real ideas, so that I could read every line and learn from it. This is that code, as walked through in the reel on [@engineer.anxious](https://www.instagram.com/engineer.anxious/).

## What happens, in order

| Step | File | What it does |
|---|---|---|
| 1 | `linker.ld` | Lays out memory: boot code first, at `0x40080000`, then program code, kernel code, data, zeroed variables and the boot stack. |
| 2 | `boot.S` | The first instructions the CPU runs: set the stack pointer, zero the variables, call `kmain`. |
| 3 | `kmain.c` | Takes the kernel lock, sets everything up in order, creates programs A to D, starts the other cores, and drops into the first program. |
| 4 | `vectors.S`, `trap.c` | The vector table: where the CPU jumps on a timer interrupt, a program error or a system call. Save every register, do the work, restore, return. |
| 5 | `timer.c` | A timer interrupt 100 times a second on each core, so no program keeps a core forever. |
| 6 | `pages.c`, `vm.c` | Hands out 4096-byte pages and builds a 3-level page table for each program, so one program cannot read another's memory. |
| 7 | `tasks.c` | The task table (`DEAD`, `READY`, `RUNNING`), round-robin scheduling, one idle task per core that only waits (`wfi`), and power-off when every program has exited. |
| 8 | `cores.c` | The one kernel lock, and the firmware calls that switch on cores 1 to 3. |
|   | `uart.c` | Prints to the serial port. |
|   | `user.c`, `user_calls.S`, `user.h` | The four programs and their three system calls: print, exit, ticks. |

Each program does some busy work three times, prints after each round through a system call, and exits. When all four have exited, the kernel asks the firmware to power the machine off.

## Build and run

```
make run      # build kernel.elf and start it in QEMU
make clean    # remove the build output
```

You need `clang`, LLVM's linker `ld.lld` and `qemu-system-aarch64`. **[How to run it](RUNNING.md)** has the setup for macOS, Ubuntu and Windows, the output you should see, and a few things to try.

## What it leaves out

A lot, on purpose: no file system, no devices besides the timer and the serial port, no way for a program to ask for more memory, one big lock instead of fine-grained ones. It is for reading, not for running anything real.

## Licence

MIT, see `LICENSE`.
