# BareOS

<p align='center'>
  <img src='./icon.png' alt='BareOS icon' style="width:50%">
</p>

## About

This project is a simple operating system kernel designed to run on x86 architecture. The kernel is written in a combination of Assembly and C programming languages, providing a hands-on learning experience in low-level system programming and bootloader design.

The primary goal of this project is to serve as an educational resource for understanding the inner workings of an operating system kernel. It offers a solid foundation for exploring topics such as memory management, interrupt handling, and hardware interaction at a low level.

## Requirements

Works on Windows and Linux. Needed: Python 3, NASM, Clang with LLD, QEMU. GRUB is only needed for the optional `iso` target (Linux).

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
python build.py build   # build/bareos.elf
python build.py run     # build and start in QEMU (default)
python build.py iso     # bootable ISO via grub-mkrescue (Linux, optional)
python build.py clean
```

On Windows the script also looks for LLVM and QEMU in their default `Program Files` folders, so PATH changes are not required.
