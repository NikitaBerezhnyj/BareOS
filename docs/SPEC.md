# BareOS

## Goal

A simple but working 32-bit x86 operating system for learning, written from scratch. "Finished" for this round: the OS boots from a disk image with its own bootloader in QEMU, shows a UNIX-like shell, keeps a small file tree in memory, and saves it to a second disk after every change so files survive restarts.

## Features

- **Bootloader**: BIOS two-stage. Stage 1 is a 512-byte MBR that reads stage 2 with `int 13h` extended reads. Stage 2 enables A20, builds a GDT, switches to protected mode, loads the flat kernel binary and jumps to it. The kernel size is not hard-coded; the build fails clearly if the kernel does not fit the loader's limit.
- **Kernel**: GDT, IDT, remapped PIC, CPU exception handler (prints the exception name and register state in red, then halts), keyboard through IRQ1 into a ring buffer. No timer.
- **Shell**: prompt shows the current directory. Commands: `help`, `clear`, `ls [path]`, `cd [path]`, `pwd`, `mkdir`, `rmdir`, `touch`, `rm`, `cat`, `echo` (quotes optional, `>` and `>>` redirection), `tree [path]`, `calc`, `color`, `reboot`, `poweroff`. Errors use UNIX style (`mkdir: cannot create directory 'a': File exists`). Arguments are split on spaces; double quotes group words.
- **Line editing and history**: typed characters are inserted at the cursor; Left, Right, Backspace and Delete work anywhere in the line. Up and Down walk the command history of the current session (32 entries, blank lines and repeats of the last entry are not stored). The text typed before the first Up is a prefix: Up shows the previous command starting with it, a further Up or Down continues with the same prefix and skips entries equal to the line shown, Down past the newest match restores the typed text, and with no match the line stays unchanged. Editing the line ends the walk.
- **calc**: integers, `+ - * /`, multiplication and division bind tighter, a leading minus is allowed, no parentheses, division by zero prints an error.
- **File system (ramfs)**: tree of directories and files in a static pool of 128 nodes. Names up to 31 characters, file content up to 1024 bytes, no spaces in names. Paths absolute or relative with `.` and `..`. A full pool or an oversized file is a shell error, never a crash. First boot seeds `/home/hello.txt`.
- **Persistence**: the whole ramfs is stored as one snapshot in `build/data.img`, attached to QEMU as the second IDE drive (primary bus, slave). The snapshot is written after every successful change (`mkdir`, `rmdir`, `touch`, `rm`, `echo >`, `echo >>`). It has a magic, a version and a checksum. On boot a valid snapshot is loaded; a blank or corrupt disk gives the seeded tree, which is written back. With no data disk the OS runs memory-only and says so at boot. A failed write prints `error: cannot save to disk` and the shell keeps working.
- **Build and run**: `python -m tools build|run|test|clean`, identical on Windows and Linux. The build creates `build/boot.img` (bootloader + kernel) and `build/data.img` (1 MiB, created once, never overwritten, kept by `clean`). `run` starts QEMU with both.
- **Releases**: `VERSION` holds the version. Every push to `main` makes GitHub Actions build the images on Linux and run the smoke test; if the tag `v<VERSION>` does not exist yet, it is created together with a GitHub release holding `boot.img`, a blank `data.img` and `SHA256SUMS`, so a failed run is retried by the next push. The workflow can also be started by hand: on `main` it behaves the same, on any other branch it is a dry run that only uploads the files as a workflow artifact.
- **Smoke test**: `python -m tools test` runs `tests/smoke.py`, which boots QEMU headless, types commands through the QEMU monitor (`sendkey`) and checks the VGA text buffer (`pmemsave 0xb8000`). Covers boot, each command group, persistence across two boots and power-off.

## Out of scope

- Processes, scheduler, userspace, system calls, paging and virtual memory, dynamic memory allocation, networking, graphics modes, USB, 64-bit mode, timers.
- Real hardware: not a goal, no tests, no drivers for it, but nothing is made to deliberately fail there. Known limits: needs BIOS/CSM boot, ATA PIO only (no AHCI/NVMe), `poweroff` uses the QEMU-only port `0x604`.
- Shell features beyond the list: pipes, variables, `cp`, `mv`, saving history between sessions, tab completion.
- Disk file system with blocks and bitmaps.
- The old `matrix`, `wrtxt`, `rmfile` and `shutdown` commands (removed, no aliases).

## Technical decisions

- Languages and tools: C (clang, `i686-elf` target, lld) and NASM. Python 3 for the build script and tests. QEMU 8+ for running. See docs/adr/ for the bootloader and persistence decisions.
- Host tooling is a small Python package, `tools/` (build, QEMU command line) plus `tests/`. The tests need sockets and text parsing, so Python is required on the host anyway; one language for build and test avoids a second tool. A CMake build was tried and replaced by this. Python is never part of the OS.
- The kernel keeps its own GDT and does not depend on what the loader set up.

## Current state

All features above are implemented and covered by the smoke test. Tested on Windows only; the Linux path has not been run. Not built: saving the shell's current directory (it is `/` after every boot), recovery from a write interrupted between snapshot payload and header (the OS boots the default tree).
