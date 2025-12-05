SECTION .text

global outb
global inb

; void outb(u16int port, u8int value);
; port  -> [esp + 4]
; value -> [esp + 8]
outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

; u8int inb(u16int port);
; port -> [esp + 4]
inb:
    mov dx, [esp + 4]
    in  al, dx
    movzx eax, al
    ret
