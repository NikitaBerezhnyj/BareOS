# Own two-stage BIOS bootloader instead of a ready-made one

The project exists to learn how a machine boots, so the bootloader is written from scratch: a 512-byte MBR plus a stage 2 that switches to protected mode and loads a flat kernel binary. A ready-made bootloader would boot the kernel with far less code, but it is not used.

## Considered Options

- Use a ready-made bootloader: rejected because it hides the whole boot process and its image tooling does not exist on Windows.
- UEFI: rejected because QEMU and old PCs boot BIOS by default and the real-mode path is the one worth learning here.
