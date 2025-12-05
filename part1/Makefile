# ===== Compiler / Assembler / Linker =====

AS      = nasm
ASFLAGS = -f elf

CC      = gcc
CFLAGS  = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
          -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c

LD      = ld
LDFLAGS = -T source/link.ld -melf_i386

GENISO  = genisoimage
QEMU    = qemu-system-i386

# ===== Paths and file names =====

SRC     = source
ISO     = iso
GRUBDIR = $(ISO)/boot/grub

KERNEL  = kernel.elf
ISOIMG  = os.iso

# ===== Object files =====
OBJECTS = $(SRC)/loader.o $(SRC)/kmain.o $(SRC)/math.o drivers/fb.o


# ===== Default target =====
all: $(ISOIMG)
	@echo "Task 3 build complete."

# ===== Build object files =====

$(SRC)/loader.o: $(SRC)/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/kmain.o: $(SRC)/kmain.c
	$(CC) $(CFLAGS) $< -o $@

drivers/fb.o: drivers/fb.c drivers/fb.h
	$(CC) $(CFLAGS) drivers/fb.c -o drivers/fb.o

$(SRC)/math.o: $(SRC)/math.c
	$(CC) $(CFLAGS) $< -o $@


kill:
	pkill qemu-system-i386



# ===== Link kernel =====

$(KERNEL): $(OBJECTS) $(SRC)/link.ld
	$(LD) $(LDFLAGS) $(OBJECTS) -o $(KERNEL)

# ===== Build ISO =====

$(ISOIMG): $(KERNEL) $(GRUBDIR)/stage2_eltorito $(GRUBDIR)/menu.lst
	cp $(KERNEL) $(ISO)/boot/kernel.elf
	$(GENISO) -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o $(ISOIMG) \
		$(ISO)

# ===== Run in QEMU  =====

run: $(ISOIMG)
	$(QEMU) \
	    -display curses \
	    -boot d -cdrom $(ISOIMG) \
	    -m 32 \
	    -serial mon:stdio \
	    -monitor telnet:127.0.0.1:45456,server,nowait





# ===== Clean =====

clean:
	rm -f $(SRC)/*.o drivers/*.o $(KERNEL) $(ISOIMG) logQ.txt
