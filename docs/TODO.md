# TODO

## test: QEMU smoke test

- [x] test: add headless QEMU smoke test
  - Do: make `build.py` build the QEMU command line in one function used by both `run` and the test, so later boot changes need no test changes. Add `tests/smoke.py` (stdlib only): build, start QEMU with `-display none -no-reboot` and a monitor on a localhost TCP port (not stdio), poll the VGA text buffer (`pmemsave 0xb8000 4000`) until the `$>` prompt shows or a timeout passes, type commands with `sendkey` (map letters, digits, space, shift, `"`, `+`, `*`, minus, enter), assert on screen text. Always kill QEMU by PID in `finally`; exit non-zero on any failure; keep temp files in `build/`.
  - Do: cover the current behaviour: banner `Welcome to BareOS`, `echo "hi"` prints `hi`, `calc 2+3` prints `5`, `clear` empties the screen.
  - Done when: `python tests/smoke.py` passes on this machine in well under a minute and fails if the kernel is broken.
  - Check: `python tests/smoke.py`

## refactor: kernel modules

- [x] refactor: split header-only code into .c and .h modules
  - Do: headers in `include/` keep only declarations and types; definitions move to `source/<module>.c` (screen, keyboard, string, utils, shell, command_handler, system). `build.py` compiles every `source/*.c` plus `kernel.asm`. Delete the dead stubs `file_manager.h` and `save_manager.h` and the `Check save...` boot messages that use them. No behaviour change.
  - Done when: the smoke test still passes and no header defines a non-inline function.
  - Check: `python tests/smoke.py`

## fix: string, calc and shutdown bugs

- [x] fix: correct string length and comparison helpers
  - Do: add smoke assertions first. `strlength` must handle the empty string, `strEql` must not store lengths in `uint8`. `color` with no argument must print its usage or an error instead of reading past the string.
  - Done when: `color` alone and `color 2` behave sensibly and the smoke test covers both.
  - Check: `python tests/smoke.py`
- [x] fix: calc precedence and integer printing
  - Do: `*` and `/` bind tighter than `+` and `-`, a leading minus is allowed, no parentheses, division by zero prints an error. `printInt` must handle the minimum int.
  - Done when: `calc 2+3*4` prints `14`, `calc -5+2` prints `-3`, `calc 7/0` prints an error; all in the smoke test.
  - Check: `python tests/smoke.py`
- [x] fix: make shutdown power off the machine
  - Do: write `0x2000` to port `0x604` (QEMU ACPI power-off), keep `cli; hlt` as fallback. The smoke test sends `shutdown` and asserts QEMU exits by itself.
  - Done when: `shutdown` closes QEMU.
  - Check: `python tests/smoke.py`

## feat: interrupts and keyboard

- [x] feat: set up GDT, IDT, PIC and a CPU exception handler
  - Do: own flat GDT loaded by the kernel, IDT with the 32 exception vectors, PIC remapped to `0x20` and `0x28` with every IRQ masked for now, `sti`. The exception handler prints the exception name and registers in red and halts. Verify once by hand with a temporary divide by zero, do not commit it.
  - Done when: the kernel still boots and the shell works with interrupts enabled.
  - Check: `python tests/smoke.py`
- [x] feat: read the keyboard through IRQ1
  - Do: IRQ1 handler reads port `0x60` into a ring buffer (drop input when full, ignore key releases and the `0xE0` prefix, keep shift and backspace working). `readStr` waits with `hlt` until a key is available. Remove the polling loop.
  - Done when: typing in the shell works exactly as before and the CPU is idle while waiting.
  - Check: `python tests/smoke.py`

## feat: in-memory file system

- [x] feat: add the ramfs core
  - Do: `include/fs.h` and `source/fs.c`. Static pool of 128 nodes, names up to 31 characters without spaces, file content up to 1024 bytes. Operations: resolve a path (absolute or relative, `.`, `..`), create file, create directory, remove file, remove directory (must be empty), read, write with truncate or append, list children, current directory. Return error codes (not found, exists, not a directory, is a directory, not empty, name too long, no space, file too large). At boot create `/home/helol.txt` with the text of `bareos/home/hello.txt`. No allocator, no libc.
  - Done when: it builds with no warnings; nothing uses it yet.
  - Check: `python build.py build`

## feat: UNIX-style shell

- [x] feat: tokenize command lines
  - Do: split the line into at most 8 arguments on spaces, double quotes group words. Move `echo`, `calc` and `color` onto argv. `echo hello world` prints `hello world` (quotes optional) and `echo "a   b"` keeps the spaces.
  - Done when: the existing commands work with the new parser and the smoke test covers quoting.
  - Check: `python tests/smoke.py`
- [x] feat: add ls, cd, pwd, mkdir, rmdir, touch, rm, cat and tree
  - Do: wire the commands to the ramfs. `ls` and `tree` take an optional path; directories are shown with a trailing `/`. Errors use `cmd: operand: reason` like UNIX. The prompt shows the current directory, for example `/home $> `. Remove the placeholder commands that these replace.
  - Done when: the smoke test creates a directory, enters it, creates a file, lists, removes everything and checks error messages for missing and existing names.
  - Check: `python tests/smoke.py`
- [x] feat: add echo redirection and finish the UNIX command set
  - Do: `echo text > file` truncates and `echo text >> file` appends, creating the file if needed; too large content and a full pool are shell errors. Rename `shutdown` to `poweroff`. Remove `rmfile`, `wrtxt` and `matrix`. Update `help` to list exactly the commands in docs/SPEC.md. Update the smoke test.
  - Done when: `echo hi > f`, `cat f`, `echo yo >> f`, `cat f` show the right text and `help` matches the spec.
  - Check: `python tests/smoke.py`

## feat: disk persistence

- [x] feat: add an ATA PIO disk driver and the data image
  - Do: `source/ata.c`: read and write sectors by LBA28 on the primary bus slave drive (select `0xF0`), polling, detect a missing drive and return an error. At boot print one line, `disk: <N> sectors` or `disk: not found`. `build.py` creates `build/data.img` (1 MiB of zeros) only if it is missing, attaches it with `-drive file=...,format=raw,if=ide,index=1`, and `clean` leaves it in place. The smoke test uses its own fresh image under `build/` so the user's data is never touched; add a parameter to the QEMU command builder for that.
  - Done when: the smoke test sees `disk: 2048 sectors` and a run without a data disk prints `disk: not found` and still boots.
  - Check: `python tests/smoke.py`
- [x] feat: save the ramfs as a snapshot after every change
  - Do: `source/snapshot.c`. Layout: sector 0 holds magic, version, payload size and a checksum of the payload; the payload (the whole node pool) follows. Write the payload first, then the header. On boot load a valid snapshot; on a blank or invalid disk keep the seeded tree and write it. Call the save after every successful `mkdir`, `rmdir`, `touch`, `rm`, `echo >` and `echo >>`. A failed write prints `error: cannot save to disk`; with no disk the OS is memory-only and says so at boot. The smoke test boots twice on the same data image: first run creates a directory and a file, second run reads them back.
  - Done when: files survive QEMU being killed between two boots and a corrupt image boots with the default tree.
  - Check: `python tests/smoke.py`

## feat: own bootloader

- [x] feat: add a stage 1 boot sector that loads stage 2
  - Do: `source/boot/stage1.asm`, assembled with `nasm -f bin`, exactly 512 bytes ending in `0x55AA`. Set segments and stack, keep the BIOS boot drive from `DL`, check `int 13h` extensions (`AH=41h`), read stage 2 with `AH=42h`, print messages with `int 10h`, print an error and halt on read failure. `build.py` builds `build/boot.img` from stage 1 and a stage 2 placeholder that prints `stage 2` and halts. `python build.py run` still uses `-kernel` for now. Verify by hand with `qemu-system-i386 -drive file=build/boot.img,format=raw` and a VGA dump.
  - Done when: `build/boot.img` shows the stage 2 message in QEMU.
  - Check: `python build.py build`
- [x] feat: stage 2 enters protected mode and starts the kernel
  - Do: `source/boot/stage2.asm`. Enable A20 (port `0x92` is enough), load a GDT, load the flat kernel binary from the disk with BIOS reads, switch to protected mode and jump to the kernel. Link the kernel as a flat binary (`ld.lld --oformat binary`); decide whether to link it low or copy it above 1 MiB, and write the choice in docs/PROGRESS.md. The kernel sector count must not be hard-coded: `build.py` pads the kernel to whole sectors and passes the count to stage 2, and the build fails clearly if the kernel is too big for the loader. The kernel entry runs with interrupts off and sets its own stack and GDT. `build.py run` and the smoke test now boot `build/boot.img` as the first IDE drive; the data image stays the second.
  - Done when: the whole smoke test passes when booting from `build/boot.img`.
  - Check: `python tests/smoke.py`
- [x] chore: remove GRUB and Multiboot leftovers
  - Do: delete the Multiboot header and `-kernel` path, the `iso` command, `bareos/` (including `grub/grub.cfg`, `hello.txt`, `setting.bin`) and every mention of GRUB, xorriso and ISO. Update README: tools, `build.py` commands, boot flow, shell commands, limits, data image, and the real-hardware note from docs/SPEC.md.
  - Done when: nothing in the repository refers to GRUB or Multiboot and the smoke test passes.
  - Check: `python tests/smoke.py`
