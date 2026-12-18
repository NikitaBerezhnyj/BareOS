bits 16
org 0x7E00

%ifndef KERNEL_SECTORS
%define KERNEL_SECTORS 1
%define KERNEL_LBA 1
%endif
KERNEL_SEG equ 0x1000
KERNEL_ADDR equ 0x10000
CHUNK equ 32

start:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov [boot_drive], dl

    mov word [remaining], KERNEL_SECTORS
    mov dword [dap_lba], KERNEL_LBA
    mov word [dap_seg], KERNEL_SEG
.read:
    mov ax, [remaining]
    test ax, ax
    jz .loaded
    cmp ax, CHUNK
    jbe .count
    mov ax, CHUNK
.count:
    mov [dap_count], ax
    sub [remaining], ax
    mov ah, 0x42
    mov dl, [boot_drive]
    mov si, dap
    int 0x13
    jc read_fail
    movzx eax, word [dap_count]
    add [dap_lba], eax
    shl ax, 5
    add [dap_seg], ax
    jmp .read
.loaded:
    in al, 0x92
    or al, 2
    out 0x92, al

    cli
    lgdt [gdt_ptr]
    mov eax, cr0
    or al, 1
    mov cr0, eax
    jmp 0x08:protected

read_fail:
    mov si, msg_read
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

bits 32
protected:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000
    jmp KERNEL_ADDR

bits 16
msg_read: db 'error: cannot read kernel', 0
boot_drive: db 0
remaining: dw 0

align 4
dap:
    db 16, 0
dap_count: dw 0
    dw 0
dap_seg: dw 0
dap_lba: dq 0

align 8
gdt:
    dq 0
    dq 0x00CF9A000000FFFF
    dq 0x00CF92000000FFFF
gdt_ptr:
    dw gdt_ptr - gdt - 1
    dd gdt
