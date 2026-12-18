# BareOS

A small 32-bit x86 operating system written from scratch: its own BIOS bootloader, a C kernel and a UNIX-like shell, running in QEMU.

## Overview

BareOS is an educational project about how a computer boots and what a minimal operating system needs to be useful. It does not use GRUB or any other ready-made bootloader and has no libc.

Boot flow:

1. The BIOS loads **stage 1**, a 512-byte boot sector, which reads stage 2 from disk with `int 13h` extended reads.
2. **Stage 2** enables the A20 line, loads a flat GDT, reads the kernel to `0x10000`, switches to protected mode and jumps to it.
3. The **kernel** sets up its own GDT, IDT and PIC, enables keyboard interrupts, loads the saved files from the data disk and starts the shell.

The OS uses two disk images, both created in `build/`:

- `boot.img` — bootloader and kernel, rebuilt on every build.
- `data.img` — 1 MiB disk with your files. It is created once and never overwritten by a rebuild.

## Features

- Own two-stage BIOS bootloader (real mode to protected mode), no GRUB.
- Interrupts: GDT, IDT, remapped PIC, a CPU exception handler that prints the exception and halts, keyboard through IRQ1.
- Shell with a UNIX-like command set (`ls`, `cd`, `mkdir`, `cat`, `echo > file` and others), colored text and a built-in calculator.
- Line editing: insert at the cursor, Left/Right, Backspace and Delete anywhere in the line.
- Command history for the current session. Up and Down search by what you have already typed: type `pw`, press Up and you get the latest command starting with `pw`.
- In-memory file system with directories, absolute and relative paths, `.` and `..`.
- Files are saved to the data disk after every change and are there on the next boot.
- An automated end-to-end test that boots the OS in QEMU, types into it and checks the screen.

## Technologies Used

- **C** (clang, `i686-elf` target, freestanding) for the kernel.
- **NASM** assembly for the bootloader and the kernel entry point.
- **LLVM lld** to link the kernel into a flat binary.
- **QEMU** (`qemu-system-i386`) to run and test the OS.
- **Python 3** for the host tooling (`tools/`) and the tests (`tests/`). It runs only on your machine and is not part of the OS.

## Getting Started

The quickest way is a release: download `boot.img` and `data.img` from the [Releases](https://github.com/NikitaBerezhnyj/BareOS/releases) page into one folder and, with [QEMU](https://www.qemu.org/download/) installed, run:

```bash
qemu-system-i386 -drive file=boot.img,format=raw,if=ide,index=0 -drive file=data.img,format=raw,if=ide,index=1
```

To build from source, follow these steps:

1. Install the tools.

   Windows (PowerShell):

   ```powershell
   winget install Python.Python.3.12 NASM.NASM LLVM.LLVM SoftwareFreedomConservancy.QEMU
   ```

   Linux (Debian/Ubuntu):

   ```bash
   sudo apt install python3 nasm clang lld qemu-system-x86
   ```

   On Windows the tools also look for LLVM, NASM and QEMU in their default `Program Files` folders, so PATH changes are not required. Development and testing were done on Windows; Linux is supported by the scripts but has not been tested.

2. Clone the repository.

   ```bash
   git clone https://github.com/NikitaBerezhnyj/BareOS.git
   cd BareOS
   ```

3. Build and start the OS in QEMU.

   ```bash
   python -m tools run
   ```

Other commands:

```bash
python -m tools build   # build only, result in build/boot.img
python -m tools test    # build and run the end-to-end test
python -m tools clean   # remove build output, keep build/data.img
```

## Usage

Once the project is running, you can:

1. Work with files and directories. The prompt shows the current directory:

   ```
   / $> mkdir notes
   / $> cd notes
   /notes $> echo hello > todo.txt
   /notes $> echo "second line" >> todo.txt
   /notes $> cat todo.txt
   ```

2. Use these commands (`help` prints the same list):

   | Command | Description |
   | --- | --- |
   | `help` | List all commands |
   | `clear` | Clear the screen |
   | `ls [path]` | List a directory (directories end with `/`) |
   | `tree [path]` | Show the directory tree |
   | `cd [path]`, `pwd` | Change and print the current directory |
   | `mkdir`, `rmdir` | Create a directory, remove an empty one |
   | `touch`, `rm` | Create an empty file, remove a file |
   | `cat file` | Print a file |
   | `echo text` | Print text; `> file` overwrites a file, `>> file` appends |
   | `calc expr` | Integer calculator: `+ - * /` with precedence, for example `calc 2+3*4` |
   | `color N` | Set the text color, `color` without a number shows the list |
   | `reboot`, `poweroff` | Restart or power off the machine |

   Double quotes group words into one argument: `echo "a   b"`.

3. Edit the line and reuse commands: Left and Right move the cursor, Backspace and Delete work anywhere in the line, Up and Down walk through the history of the current session.

4. Close the window and come back later: your files are kept in `build/data.img`. Delete that file to start with an empty disk.

Limits: 128 files and directories in total, names up to 31 characters without spaces, up to 1024 bytes per file. The OS has no processes, paging, networking or dynamic memory allocation.

Running on real hardware is not a goal and is not tested. It would need a PC that boots in BIOS (legacy/CSM) mode and IDE-compatible disks, and `poweroff` works only in QEMU.

## License & Community Guidelines

- [License](LICENSE) — project license (MIT).
- [Code of Conduct](CODE_OF_CONDUCT.md) — expected behavior for contributors.
- [Contributing Guide](CONTRIBUTING.md) — how to help the project.
- [Security Policy](SECURITY.md) — reporting security issues.
