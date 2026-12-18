# Progress notes

Facts for later sessions that the code does not show.

- The machine is Windows with LLVM in `C:\Program Files\LLVM\bin` and QEMU in `C:\Program Files\qemu`, neither on PATH. CMake knows these folders (`find_program` hints). The code must also work on Linux; the Linux path has not been run yet.
- Verified by hand: `qemu-system-i386 -display none -monitor stdio` with piped monitor commands does not exit on `quit` on Windows. Use a TCP monitor (`-monitor tcp:127.0.0.1:<port>,server,nowait`) and kill the process by PID in `finally`.
- VGA text can be read with the monitor command `pmemsave 0xb8000 4000 <file>`: every second byte of the 4000 is a character, 80 columns by 25 rows.
- QEMU's second IDE drive is the primary bus slave: select it with `0xF0` in the drive/head register of ports `0x1F0..0x1F7`. Use `-drive file=...,format=raw,if=ide,index=1`.
- The MBR-loaded stage 2 runs in real mode; the kernel's final home is `0x100000` (above 1 MiB), which real mode cannot write without unreal mode or a copy after the switch. The bootloader task decides between linking the kernel low or copying it, and records the choice here.
- Snapshot layout: sector 0 is the header (magic, version, size, FNV-1a checksum), the node pool starts at sector 1 and takes about 267 sectors. The shell's current directory is not saved. Killing QEMU between boots is safe: PIO writes reach the image file before the kill.
- Kernel is linked low at `0x10000` as a flat binary (`build/kernel.bin`) and stage 2 reads it there with `int 13h` before entering protected mode; no copy above 1 MiB. `source/link.ld` puts `.entry` (a `jmp start` in `kernel.asm`) first, then `.text` and `.rodata`: without the explicit `.rodata` lld places it before `.text` and the entry is lost. `cmake/boot_image.cmake` rejects a kernel over `MAX_KERNEL` (0x60000) so bss and the stage 2 stack (`0x90000`) stay clear; stage 2 gets `KERNEL_SECTORS` and `KERNEL_LBA` as nasm `-d` values.
- `build/boot.img` is the first IDE drive and `build/data.img` the second; QEMU exits silently on a triple fault with `-no-reboot`, which shows up in the smoke test as a refused monitor connection. Debug with `-d int,cpu_reset -D build/q.log`.
