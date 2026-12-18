bits 16
org 0x7C00

%ifndef STAGE2_SECTORS
%define STAGE2_SECTORS 1
%endif
STAGE2_ADDR equ 0x7E00

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti
    mov [boot_drive], dl

    mov si, msg_boot
    call print

    mov ah, 0x41
    mov bx, 0x55AA
    mov dl, [boot_drive]
    int 0x13
    jc no_ext
    cmp bx, 0xAA55
    jne no_ext

    mov ah, 0x42
    mov dl, [boot_drive]
    mov si, dap
    int 0x13
    jc read_fail

    mov dl, [boot_drive]
    jmp 0x0000:STAGE2_ADDR

no_ext:
    mov si, msg_noext
    jmp fail
read_fail:
    mov si, msg_read
fail:
    call print
.halt:
    hlt
    jmp .halt

print:
    lodsb
    test al, al
    jz .done
    mov ah, 0x0E
    xor bx, bx
    int 0x10
    jmp print
.done:
    ret

msg_boot:  db 'BareOS stage 1', 13, 10, 0
msg_noext: db 'error: no int 13h extensions', 0
msg_read:  db 'error: cannot read stage 2', 0

boot_drive: db 0

align 4
dap:
    db 16, 0
    dw STAGE2_SECTORS
    dw STAGE2_ADDR, 0
    dq 1

times 510 - ($ - $$) db 0
dw 0xAA55
