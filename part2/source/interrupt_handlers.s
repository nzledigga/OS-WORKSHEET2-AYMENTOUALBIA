global load_idt

; load_idt - Loads the interrupt descriptor table (IDT).
; stack: [esp + 4] the address of the IDT struct
;        [esp    ] the return address
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret
