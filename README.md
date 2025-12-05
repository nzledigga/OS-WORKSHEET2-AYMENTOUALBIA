[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/KDnyZehY)

OPERATING SYSTEMS WORKSHEET 2 PART 1 :

This worksheet expands from simple programs to booting a machine from scratch. You write the initial loader and implement a framebuffer output driver.

- Achievements :
1. The basics of booting a machine from scratch

Understanding BIOS behaviour, real mode, boot sectors, and transitioning control to your own code.

2. Calling C from assembler

The bootloader initializes state, sets up stack, and jumps into your C kernel.

3. Developing a framebuffer driver

- implementations :

VGA text mode output (0xB8000)

Character printing

Newline + backspace

Cursor tracking

Screen clearing

This is the visual foundation of your TinyOS.

- Part1 File Structure :
.
├── Makefile
├── drivers
│   ├── fb.c
│   ├── fb.h
│   └── fb.o
├── iso
│   └── boot
│       ├── grub
│       │   ├── menu.lst
│       │   └── stage2_eltorito
│       ├── kernel.elf
│       └── loader.bin
├── kernel.elf
├── os.iso
└── source
    ├── kmain.c
    ├── kmain.o
    ├── link.ld
    ├── loader.asm
    ├── loader.o
    ├── math.c
    ├── math.h
    └── math.o

- Bootloader & framebuffer output :

![Makefile test](images/MFtest.png)
![Framebuffer output test](images/FBtest.png)



OPERATING SYSTEMS WORKSHEET 2 PART 2 :

This worksheet adds keyboard input, interrupts, a circular buffer, and a functional shell.
Your OS becomes interactive and capable of taking user commands.

- Achievements :
1. Framebuffer output

Full text-mode terminal output:

Characters

Strings

Backspace

Newline

Scrolling

Cursor tracking

2. Keyboard IRQ1

Your OS now handles hardware keyboard interrupts using IRQ1:

Reads scancodes

Converts to ASCII

Filters break codes

3. Circular input buffer

Interrupt handler pushes characters into buffer.
User-level code retrieves them with getc() and readline().

4. getc() and readline()

getc() blocks until a character is available

readline() reads user input until ENTER

Safely null-terminated

Prevents buffer overflow

5. Basic shell with commands

Your interactive prompt:

myos>


Supported commands:

help

clear

echo <text>

version

6. Multiboot loader

GRUB-compatible loader using Multiboot header.
Boots directly into start → kmain() in protected mode.

7. IDT and PIC remap

You implemented:

A full 256-entry IDT

Keyboard interrupt gate

PIC remapping (0x20–0x2F)

8. Proper Makefile

Build system supports:

Compiling

Linking

ISO generation

Running in QEMU

9. Boots in QEMU and prints required text

Example:

Welcome to MyOS (Worksheet 2 Part 2)
myos>

- Part2 File Structure :
.
├── Makefile
├── drivers
│   ├── fb.c
│   ├── fb.h
│   ├── fb.o
│   ├── hardware_interrupt_enabler.h
│   ├── hardware_interrupt_enabler.o
│   ├── hardware_interrupt_enabler.s
│   ├── keyboard.c
│   ├── keyboard.h
│   ├── keyboard.o
│   ├── pic.c
│   ├── pic.h
│   └── pic.o
├── help
├── iso
│   └── boot
│       ├── grub
│       │   ├── menu.lst
│       │   └── stage2_eltorito
│       ├── kernel.elf
│       └── loader.bin
├── kernel.elf
├── logQ.txt
├── os.iso
└── source
    ├── interrupt_asm.o
    ├── interrupt_asm.s
    ├── interrupt_handlers.o
    ├── interrupt_handlers.s
    ├── interrupts.c
    ├── interrupts.h
    ├── interrupts.o
    ├── io.h
    ├── io.o
    ├── io.s
    ├── kmain.c
    ├── kmain.o
    ├── link.ld
    ├── loader.o
    ├── loader.s
    ├── string.c
    ├── string.h
    ├── string.o
    └── types.h

- Booting and shell output :

![GRUB boot](images/GRUB.png)

![MyOS welcome screen](images/myos.png)

![Shell commands](images/myoscmds.png)

- Full project file structure (part1 & part2) :
.
├── README.md
├── images
│   ├── FBtest.png
│   ├── GRUB.png
│   ├── MFtest.png
│   ├── myos.png
│   └── myoscmds.png
├── part1
│   ├── Makefile
│   ├── drivers
│   │   ├── fb.c
│   │   ├── fb.h
│   │   └── fb.o
│   ├── iso
│   │   └── boot
│   │       ├── grub
│   │       │   ├── menu.lst
│   │       │   └── stage2_eltorito
│   │       ├── kernel.elf
│   │       └── loader.bin
│   ├── kernel.elf
│   ├── os.iso
│   └── source
│       ├── kmain.c
│       ├── kmain.o
│       ├── link.ld
│       ├── loader.asm
│       ├── loader.o
│       ├── math.c
│       ├── math.h
│       └── math.o
└── part2
    ├── Makefile
    ├── drivers
    │   ├── fb.c
    │   ├── fb.h
    │   ├── fb.o
    │   ├── hardware_interrupt_enabler.h
    │   ├── hardware_interrupt_enabler.o
    │   ├── hardware_interrupt_enabler.s
    │   ├── keyboard.c
    │   ├── keyboard.h
    │   ├── keyboard.o
    │   ├── pic.c
    │   ├── pic.h
    │   └── pic.o
    ├── help
    ├── iso
    │   └── boot
    │       ├── grub
    │       │   ├── menu.lst
    │       │   └── stage2_eltorito
    │       ├── kernel.elf
    │       └── loader.bin
    ├── kernel.elf
    ├── logQ.txt
    ├── os.iso
    └── source
        ├── interrupt_asm.o
        ├── interrupt_asm.s
        ├── interrupt_handlers.o
        ├── interrupt_handlers.s
        ├── interrupts.c
        ├── interrupts.h
        ├── interrupts.o
        ├── io.h
        ├── io.o
        ├── io.s
        ├── kmain.c
        ├── kmain.o
        ├── link.ld
        ├── loader.o
        ├── loader.s
        ├── string.c
        ├── string.h
        ├── string.o
        └── types.h

        