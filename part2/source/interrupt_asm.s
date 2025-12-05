; Generic Interrupt Handlers

extern interrupt_handler

%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0        ; push 0 as error code
    push dword %1       ; push the interrupt number
    jmp common_interrupt_handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword %1       ; push the interrupt number (error code on stack already)
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:
    ; save registers
    push eax
    push ebx
    push ecx
    push edx
    push ebp
    push esi
    push edi

    ; call C handler
    call interrupt_handler

    ; restore registers
    pop edi
    pop esi
    pop ebp
    pop edx
    pop ecx
    pop ebx
    pop eax

    ; restore stack (error code + interrupt number)
    add esp, 8

    iret

; Keyboard interrupt 
no_error_code_interrupt_handler 33

; Page fault 
error_code_interrupt_handler 14
