#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "fb.h"
#include "keyboard.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33

#define INPUT_BUFFER_SIZE 256

static volatile u8int input_buffer[INPUT_BUFFER_SIZE];
static volatile u32int input_head = 0;
static volatile u32int input_tail = 0;

static struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
static struct IDT idt;

static void interrupts_init_descriptor(s32int index, u32int address) {
    idt_descriptors[index].offset_low  = (u16int)(address & 0xFFFF);
    idt_descriptors[index].offset_high = (u16int)((address >> 16) & 0xFFFF);
    idt_descriptors[index].segment_selector = 0x08; 
    idt_descriptors[index].reserved = 0x00;


    idt_descriptors[index].type_and_attr =
        (0x01 << 7) |         
        (0x00 << 6) | (0x00 << 5) | 
        0x0E;                  
}

void interrupts_install_idt(void) {
    /* Set handlers */
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int)interrupt_handler_33);
    interrupts_init_descriptor(14, (u32int)interrupt_handler_14);

    idt.address = (u32int)&idt_descriptors;
    idt.size = (u16int)(sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1);

    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    outb(0x21, 0xFF);
    outb(0xA1, 0xFF);

    outb(0x21, 0xFD);
}

/* Circular buffer push */
static void buffer_push(u8int ch) {
    u32int next_head = (input_head + 1) % INPUT_BUFFER_SIZE;
    if (next_head == input_tail) {
        return;
    }
    input_buffer[input_head] = ch;
    input_head = next_head;
}

/* Interrupt handler called from assembly */
void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       __attribute__((unused)) struct stack_state stack) {
    u8int scancode;
    u8int ascii;

    switch (interrupt) {
        case INTERRUPTS_KEYBOARD:
            while (inb(0x64) & 1) {
                scancode = keyboard_read_scan_code();
                if (scancode & 0x80) {
                    continue;
                }

                if (scancode <= KEYBOARD_MAX_ASCII) {
                    ascii = keyboard_scan_code_to_ascii(scancode);
                    if (ascii != 0) {
                        if (ascii == '\b') {
                            fb_backspace();
                        } else if (ascii == '\n') {
                            fb_newline();
                        } else {
                            fb_write_char((char)ascii);
                        }

                        buffer_push(ascii);
                    }
                }
            }
            pic_acknowledge(interrupt);
            break;

        default:
            pic_acknowledge(interrupt);
            break;
    }
}

/* Input API */

int getc(void) {
    while (input_head == input_tail) {
    }

    u8int ch = input_buffer[input_tail];
    input_tail = (input_tail + 1) % INPUT_BUFFER_SIZE;
    return (int)ch;
}

void readline(char *buffer, u32int len) {
    if (len == 0) {
        return;
    }

    u32int i = 0;
    for (;;) {
        int c = getc();

        if (c == '\r') {
            c = '\n';
        }

        if (c == '\n') {
            if (i < len) {
                buffer[i] = '\0';
            } else {
                buffer[len - 1] = '\0';
            }
            return;
        } else if (c == '\b') {
            if (i > 0) {
                i--;
            }
        } else {
            if (i < len - 1) {
                buffer[i++] = (char)c;
            }
        }
    }
}
