# BareOS

A small educational x86 operating system and the tools that build and test it.

## Language

**Kernel**:
The C and assembly program that runs in protected mode after boot and hosts the **Shell** and the **Ramfs**.
_Avoid_: OS core, system

**Stage 1**:
The 512-byte boot sector in the **Boot image** that the BIOS loads and that loads **Stage 2**.
_Avoid_: MBR loader, first stage bootloader

**Stage 2**:
The real-mode program that prepares protected mode, loads the **Kernel** and jumps to it.
_Avoid_: second stage, loader

**Boot image**:
The raw disk image holding **Stage 1**, **Stage 2** and the **Kernel**; QEMU's first drive.
_Avoid_: OS image, ISO

**Data image**:
The raw disk image holding the **Snapshot**; QEMU's second drive. It outlives rebuilds of the **Boot image**.
_Avoid_: save file, save disk

**Shell**:
The text prompt inside the **Kernel** that reads a command line and runs one command.
_Avoid_: terminal, console

**Ramfs**:
The in-memory tree of **Nodes** the **Shell** commands work on.
_Avoid_: file manager, filesystem

**Node**:
A file or a directory in the **Ramfs**; the pool holds a fixed number of them.
_Avoid_: entry, inode

**Snapshot**:
A complete serialized copy of the **Ramfs**, stored in the **Data image** and rewritten after every change.
_Avoid_: save, backup

**Smoke test**:
The script that boots the **Boot image** in headless QEMU, types shell commands and reads the screen.
_Avoid_: e2e, integration test
