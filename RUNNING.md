# How to run it

The kernel does not run on your computer directly. It runs inside QEMU, a program that pretends to be a small 64-bit ARM machine. You build one file, `kernel.elf`, and QEMU boots it.

Tested on macOS 26 (Apple Silicon) with Apple clang 21, LLD 23.1 and QEMU 11.1. A full run takes about 2 seconds.

## 1. Install the tools

You need four commands: `make`, `clang`, `ld.lld` (LLVM's linker) and `qemu-system-aarch64`.

### macOS

```sh
xcode-select --install     # make and clang, if you do not have them yet
brew install lld qemu      # ld.lld and qemu-system-aarch64 (Homebrew: https://brew.sh)
```

This is a large download: `lld` brings LLVM with it, and QEMU alone is about 730 MB.

### Ubuntu, Debian, or Windows with WSL

Not tested by me; these are the distribution's package names. On Ubuntu, `qemu-system-arm` is the package that contains `qemu-system-aarch64`.

```sh
sudo apt update
sudo apt install make clang lld qemu-system-arm
```

On Windows, install WSL first (`wsl --install` in PowerShell, then restart) and run the two lines above inside Ubuntu.

### Check

All three should print a version:

```sh
clang --version
ld.lld --version
qemu-system-aarch64 --version
```

## 2. Get the code

```sh
git clone https://github.com/engineer-anxious/kernel-in-600-lines.git
cd kernel-in-600-lines
```

## 3. Build and run

```sh
make run
```

`make` compiles every `.c` and `.S` file, links them with `linker.ld` into `kernel.elf`, and starts QEMU with 4 cores. You should see this (the order of the lines between cores and the tick numbers change from run to run):

```
kernel: booted
kernel: program A sees its stack at 0x80000000, the real page is 0x400cd000
kernel: program B sees its stack at 0x80000000, the real page is 0x400d2000
kernel: program C sees its stack at 0x80000000, the real page is 0x400d7000
kernel: program D sees its stack at 0x80000000, the real page is 0x400dc000
kernel: starting 4 programs
kernel: core 2 is running
kernel: core 3 is running
kernel: core 1 is running
[core 0] C: finished round 1
[core 3] D: finished round 1
[core 1] B: finished round 1
[core 2] A: finished round 1
[core 0] C: finished round 2
[core 1] B: finished round 2
[core 3] D: finished round 2
[core 2] A: finished round 2
[core 0] C: finished round 3
kernel: program C ended at tick 150
[core 1] B: finished round 3
kernel: program B ended at tick 152
[core 3] D: finished round 3
kernel: program D ended at tick 152
[core 2] A: finished round 3
kernel: program A ended at tick 154
kernel: all programs ended, power off
```

It stops by itself: the kernel asks the firmware to power off and QEMU exits. If you change the code and it hangs, press `Ctrl+C`.

`make clean` removes the build output.

## 4. Reading the output

| Line | What it shows |
|---|---|
| `program A sees its stack at 0x80000000, the real page is 0x400cd000` | Every program sees its stack at the same address, and each one gets a different real page behind it. That is the page table at work (`vm.c`). |
| `core 2 is running` | The firmware switched on cores 1 to 3 when the kernel asked (`cores.c`). |
| `[core 0] C: finished round 1` | Program C asked the kernel to print, through a system call (`user_calls.S`, `trap.c`). The kernel adds which core the program was on. |
| `program C ended at tick 150` | The timer ticks 100 times a second (`timer.c`), so C ran for about 1.5 seconds. |
| `all programs ended, power off` | The task table has no program left alive, so the kernel powers the machine off (`tasks.c`). |

## 5. Things to try

**Fewer cores.** The four programs then have to share, and you can watch them take turns:

```sh
make run CORES=1
make run CORES=2
```

With one core every line says `[core 0]`, and the programs end at around tick 500 instead of 150: four programs on one core, each getting a slice at a time. With two cores a program moves from one core to the other between rounds.

**A fifth program.** Add `program_e` in `user.c` (copy the `program_d` line), declare it in `kernel.h`, and add one `task_new(program_e, 'E');` line in `kmain.c`. Five programs then share four cores. The `starting 4 programs` line is fixed text, so it still says 4.

**A faster or slower timer.** Change `TICKS_PER_SECOND` in `timer.c` (10 and 1000 both work). The programs take the same time; only the tick numbers change, because a tick is now longer or shorter.

## If something fails

- `ld.lld: command not found` or `qemu-system-aarch64: command not found`: the tool is not installed, or its folder is not on your `PATH`. Run the check in step 1.
