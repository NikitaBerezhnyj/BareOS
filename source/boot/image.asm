incbin "stage1.bin"
incbin "stage2.bin"
times STAGE2_PAD db 0
incbin "kernel.bin"
times KERNEL_PAD db 0
