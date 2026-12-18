# BareOS

<p align='center'>
  <img src='./icon.png' alt='BareOS icon' style="width:50%">
</p>

## About

This project is a simple operating system kernel designed to run on x86 architecture. The kernel is written in a combination of Assembly and C programming languages, providing a hands-on learning experience in low-level system programming and bootloader design.

The primary goal of this project is to serve as an educational resource for understanding the inner workings of an operating system kernel. It offers a solid foundation for exploring topics such as memory management, interrupt handling, and hardware interaction at a low level.

## Requirements

Works on Windows and Linux. Needed: Python 3, NASM, Clang with LLD, QEMU.

Windows (PowerShell):

```powershell
winget install NASM.NASM LLVM.LLVM SoftwareFreedomConservancy.QEMU
```

Linux (Debian/Ubuntu):

```bash
sudo apt install nasm clang lld qemu-system-x86 python3
```

## Usage

```bash
git clone https://github.com/NikitaBerezhnyj/BareOS.git
python build.py build   # build/boot.img (bootloader + kernel)
python build.py run     # build and start in QEMU (default)
python build.py clean   # remove build output, keep build/data.img
python tests/smoke.py   # end-to-end test through QEMU
```

On Windows the script also looks for LLVM and QEMU in their default `Program Files` folders, so PATH changes are not required.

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
