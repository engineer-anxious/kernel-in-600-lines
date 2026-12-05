CC = clang --target=aarch64-none-elf -ffreestanding -mgeneral-regs-only -Wall -O1
OBJS = boot.o vectors.o uart.o trap.o timer.o pages.o tasks.o vm.o cores.o user.o user_calls.o kmain.o
CORES = 4
QEMU = qemu-system-aarch64 -machine virt -cpu cortex-a72 -smp $(CORES) -display none -serial stdio

kernel.elf: $(OBJS) linker.ld
	ld.lld -T linker.ld $(OBJS) -o kernel.elf

%.o: %.c kernel.h user.h
	$(CC) -c $< -o $@

%.o: %.S
	$(CC) -c $< -o $@

run: kernel.elf
	$(QEMU) -kernel kernel.elf

clean:
	rm -f *.o kernel.elf
