# BareOS

## About

This project is a simple operating system kernel designed to run on x86 architecture. The kernel is written in a combination of Assembly and C programming languages, providing a hands-on learning experience in low-level system programming and bootloader design.

The primary goal of this project is to serve as an educational resource for understanding the inner workings of an operating system kernel. It offers a solid foundation for exploring topics such as memory management, interrupt handling, and hardware interaction at a low level.

## Requirements

Works on Windows and Linux. Needed: Python 3, NASM, Clang with LLD, QEMU. Python runs only on the host (build and test scripts); the OS itself is C and assembly.

Windows (PowerShell):

```powershell
winget install Python.Python.3.12 NASM.NASM LLVM.LLVM SoftwareFreedomConservancy.QEMU
```

Linux (Debian/Ubuntu):

```bash
sudo apt install python3 nasm clang lld qemu-system-x86
```

## Usage

```bash
git clone https://github.com/NikitaBerezhnyj/BareOS.git
python -m tools build   # build/boot.img (bootloader + kernel)
python -m tools run     # build and start in QEMU (default)
python -m tools test    # end-to-end test through QEMU
python -m tools clean   # remove build output, keep build/data.img
```

On Windows the tools also look for LLVM, NASM and QEMU in their default `Program Files` folders, so PATH changes are not required.

## Host tooling

Everything that runs on the development machine lives in `tools/` and `tests/`; nothing of it ends up in the OS.

- `tools/env.py` — repository paths and tool lookup
- `tools/build.py` — kernel, boot image and data image
- `tools/qemu.py` — the QEMU command line used by `run` and the tests
- `tests/smoke.py` — boots the OS headless, types into it through the QEMU monitor and reads the VGA text buffer

## Boot flow

1. The BIOS loads stage 1, a 512-byte boot sector, which reads stage 2 with `int 13h` extended reads.
2. Stage 2 enables A20, loads a flat GDT, reads the kernel to `0x10000`, switches to protected mode and jumps to it.
3. The kernel sets up its own GDT, IDT, PIC and keyboard, then starts the shell.

## Shell

`help`, `clear`, `ls [path]`, `cd [path]`, `pwd`, `mkdir`, `rmdir`, `touch`, `rm`, `cat`, `echo` (with `>` and `>>`), `tree [path]`, `calc`, `color`, `reboot`, `poweroff`. Arguments are split on spaces; double quotes group words.

## Limits

The file system lives in memory: 128 nodes, names up to 31 characters, file content up to 1024 bytes. There are no processes, paging, dynamic allocation or networking.

## Data image

`build/data.img` (1 MiB) is the second IDE drive. After every change the whole file tree is saved to it, and it is loaded on the next boot. It is created once and kept by `clean`.

## Real hardware

Not a goal and not tested. Known limits: it needs BIOS/CSM boot, uses ATA PIO only (no AHCI/NVMe), and `poweroff` uses the QEMU-only port `0x604`.
