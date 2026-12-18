# BareOS

A small educational 32-bit x86 operating system: BIOS bootloader, C kernel, text-mode UNIX-like shell, in-memory file system persisted to a disk image. Runs in QEMU. Product details are in docs/SPEC.md, the plan in docs/TODO.md, discoveries in docs/PROGRESS.md, terms in docs/GLOSSARY.md, decisions in docs/adr/.

## Commands
- Tools (Windows): `winget install Kitware.CMake Ninja-build.Ninja NASM.NASM LLVM.LLVM SoftwareFreedomConservancy.QEMU`. Linux: `apt install cmake ninja-build nasm clang lld qemu-system-x86 qemu-utils python3`. Python 3 is needed only for the tests.
- Configure: `cmake --preset default` (once, and after adding files outside `source/*.c`)
- Build: `cmake --build --preset default`
- Run: `cmake --build build --target run`
- Test: `ctest --preset default` (builds the boot image, then `tests/smoke.py` boots QEMU headless, types into it and reads the VGA text buffer)
- Clean: `cmake --build build --target clean`

CMake finds LLVM, NASM and QEMU in their default Windows install folders, so PATH changes are not needed. The build must keep working on both Windows and Linux: no shell commands in build rules, only CMake itself, NASM, clang, lld and `qemu-img`. The default generator is Ninja (see `CMakePresets.json`); the Visual Studio generator does not work with the clang cross setup.

## Layout
- `CMakeLists.txt`, `cmake/` — build: kernel, `boot.img`, `data.img`, `run` target, ctest
- `source/` — kernel C modules and NASM files; bootloader in `source/boot/`
- `include/` — headers, declarations only
- `tests/smoke.py` — end-to-end test through QEMU
- `build/` — all build output and the QEMU data image (git-ignored)
- `docs/` — spec, plan, notes, glossary, ADRs

## Conventions
- `main` is merged only by the user, or when the user asks. Work happens on `type/description` branches cut from `dev` and merged back into `dev`.
- Everything is written in English: code, kernel output, docs, commit messages. The VGA text mode has no Cyrillic.
- Commits follow Conventional Commits: `type: short description`, subject only. No body, no footers, no `Co-authored-by`, no AI attribution.
- Least code that works. No speculative options, helpers or abstractions; no wrappers that only rename an API. No dependencies beyond the tools above.
- No comments, except a rare one-line "why" for a hardware or platform constraint. No TODO comments, no commented-out code.
- Freestanding kernel: no libc. Compile with `clang --target=i686-elf -ffreestanding -fno-pie -fno-stack-protector -nostdlib`.
- A task that changes shell behaviour updates `tests/smoke.py` in the same commit; `ctest --preset default` must pass at the end of every task.
- Never rewrite or commit anything under `build/`. Do not touch `build/data.img` by hand: it holds the user's files.
- Debugging QEMU: `-d int,cpu_reset -no-reboot`, `-debugcon file:build/debug.log` (write bytes to port `0xE9`), `-S -s` with a debugger. A QEMU monitor on stdio hangs on Windows when piped; use a localhost TCP monitor.
