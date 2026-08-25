# Makefile for GOOD OS

CC = gcc
LD = ld
NASM = nasm
CFLAGS = -m32 -ffreestanding -fno-pie -nostdlib -nostartfiles -I./include -Wall -Wextra -c
LDFLAGS = -m elf_i386 -T link.ld --gc-sections
NASM_FLAGS = -f elf32

KERNEL_SRC = kernel/kernel.c kernel/console.c
KERNEL_ASM = boot/boot.asm
KERNEL_OBJ = $(KERNEL_SRC:.c=.o) $(KERNEL_ASM:.asm=.o)

all: kernel.bin good-os.iso

kernel.bin: $(KERNEL_OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<

%.o: %.asm
	$(NASM) $(NASM_FLAGS) -o $@ $<

good-os.iso: kernel.bin
	mkdir -p iso/boot
	cp kernel.bin iso/boot/
	grub-mkrescue -o good-os.iso iso

clean:
	rm -f $(KERNEL_OBJ) kernel.bin good-os.iso
	rm -rf iso/boot/kernel.bin

run: good-os.iso
	qemu-system-i386 -cdrom good-os.iso -boot d

.PHONY: all clean run
