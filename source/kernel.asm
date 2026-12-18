bits    32
section .entry progbits alloc exec nowrite align=1
    jmp start

section .text
    align 4
    dd 0x1BADB002
    dd 0x00
    dd - (0x1BADB002+0x00)
    
global start
extern main
global poweroff
global reboot
global isrTable
extern exceptionHandler
extern keyboardIrq
global irq1

start:
    cli             ; Clear interrupts
    mov esp, stack_top
    call main       ; Call the main function in C
    hlt             ; Halt the CPU

poweroff:
    cli
    mov dx, 0x604
    mov ax, 0x2000
    out dx, ax      ; QEMU ACPI power-off
    hlt

reboot:
    cli             ; Clear interrupts
    mov al, 0xFE
    out 0x64, al    ; Send the reboot command to the keyboard controller
    hlt             ; Halt the CPU just in case

isrCommon:
    pusha
    push esp
    call exceptionHandler
.halt:
    cli
    hlt
    jmp .halt

irq1:
    pusha
    call keyboardIrq
    popa
    iretd

%macro isr 1
isr%1:
%if !(%1 == 8 || (%1 >= 10 && %1 <= 14) || %1 == 17 || %1 == 21 || %1 == 29 || %1 == 30)
    push dword 0
%endif
    push dword %1
    jmp isrCommon
%endmacro

%assign i 0
%rep 32
    isr i
%assign i i+1
%endrep

section .data
isrTable:
%assign i 0
%rep 32
    dd isr %+ i
%assign i i+1
%endrep

section .bss
    align 16
    resb 16384
stack_top:
