# Own two-stage BIOS bootloader instead of GRUB

The project exists to learn how a machine boots, so the bootloader is written from scratch: a 512-byte MBR plus a stage 2 that switches to protected mode and loads a flat kernel binary. GRUB and Multiboot are dropped at the end, even though they would boot the kernel with far less code.

## Considered Options

- Keep GRUB and Multiboot: rejected because it hides the whole boot process and needs `grub-mkrescue`, which does not exist on Windows.
- UEFI: rejected because QEMU and old PCs boot BIOS by default and the real-mode path is the one worth learning here.
