
OBJECTS = \
    source/loader.o \
    source/kmain.o  \
    source/string.o \
    source/interrupts.o \
    source/interrupt_asm.o \
    source/interrupt_handlers.o \
    source/io.o \
    drivers/fb.o \
    drivers/keyboard.o \
    drivers/pic.o \
    drivers/hardware_interrupt_enabler.o

CC = gcc
CFLAGS = -Isource -Idrivers -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c

LDFLAGS = -T ./source/link.ld -melf_i386

AS = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

run:
	qemu-system-i386 -boot d -cdrom os.iso -m 32


run-curses: os.iso
	qemu-system-i386 -display curses -boot d -cdrom os.iso -m 32




%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf *.o source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf
