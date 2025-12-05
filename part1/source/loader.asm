; ---------- Multiboot header ----------
global loader                 ; entry symbol for ELF
extern kmain                  ; C entry point

MAGIC_NUMBER  equ 0x1BADB002  ; multiboot magic
FLAGS         equ 0x0         ; multiboot flags
CHECKSUM      equ -MAGIC_NUMBER

SECTION .text

align 4
dd MAGIC_NUMBER               ; write the magic number
dd FLAGS                      ; the flags
dd CHECKSUM                   ; and the checksum

; ---------- start ----------

loader:
    ; set up stack (defined in .bss below)
    mov esp, kernel_stack + KERNEL_STACK_SIZE

    ; call C kernel
    call kmain

.hang:
    jmp .hang                  ; loop forever


; ---------- Stack in BSS section ----------

SECTION .bss

KERNEL_STACK_SIZE equ 4096     ; size of stack in bytes

align 4                        ; align at 4 bytes
kernel_stack:
    resb KERNEL_STACK_SIZE     ; reserve stack for the kernel
