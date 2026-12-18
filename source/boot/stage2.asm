bits 16
org 0x7E00

    mov si, msg
.next:
    lodsb
    test al, al
    jz .halt
    mov ah, 0x0E
    xor bx, bx
    int 0x10
    jmp .next
.halt:
    hlt
    jmp .halt

msg: db 'stage 2', 0
