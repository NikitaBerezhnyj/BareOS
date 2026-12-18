# BareOS

A small educational 32-bit x86 operating system: BIOS bootloader, C kernel, text-mode UNIX-like shell, in-memory file system persisted to a disk image. Runs in QEMU. Product details are in docs/SPEC.md, the plan in docs/TODO.md, discoveries in docs/PROGRESS.md, terms in docs/GLOSSARY.md, decisions in docs/adr/.

## Commands
- Tools (Windows): `winget install Python.Python.3.12 NASM.NASM LLVM.LLVM SoftwareFreedomConservancy.QEMU`. Linux: `apt install python3 nasm clang lld qemu-system-x86`. Python is host tooling only.
- Build: `python -m tools build`
- Run: `python -m tools run`
- Test: `python -m tools test` (builds, then `tests/smoke.py` boots QEMU headless, types into it and reads the VGA text buffer)
- Clean: `python -m tools clean`

`tools/env.py` finds LLVM, NASM and QEMU in their default Windows install folders, so PATH changes are not needed. The host tools must keep working on both Windows and Linux: stdlib only, `pathlib` and `subprocess`, no shell syntax, no `make`.

## Layout
- `tools/` — host tooling run as `python -m tools` (build, QEMU command line); never part of the OS
- `source/` — kernel C modules and NASM files; bootloader in `source/boot/`
- `include/` — headers, declarations only
- `tests/smoke.py` — end-to-end test through QEMU, run by `python -m tools test`
- `build/` — all build output and the QEMU data image (git-ignored)
- `docs/` — spec, plan, notes, glossary, ADRs

## Conventions
- `main` is merged only by the user, or when the user asks. Work happens on `type/description` branches cut from `dev` and merged back into `dev`.
- Everything is written in English: code, kernel output, docs, commit messages. The VGA text mode has no Cyrillic.
- Commits follow Conventional Commits: `type: short description`, subject only. No body, no footers, no `Co-authored-by`, no AI attribution.
- Least code that works. No speculative options, helpers or abstractions; no wrappers that only rename an API. No dependencies beyond the tools above.
- No comments, except a rare one-line "why" for a hardware or platform constraint. No TODO comments, no commented-out code.
- Freestanding kernel: no libc. Compile with `clang --target=i686-elf -ffreestanding -fno-pie -fno-stack-protector -nostdlib`.
- A task that changes shell behaviour updates `tests/smoke.py` in the same commit; `python -m tools test` must pass at the end of every task.
- Releases: the version is in `VERSION` (`MAJOR.MINOR.PATCH`). On every push to `main` (and on a manual run of the workflow on `main`), `.github/workflows/release.yml` builds and runs the smoke test on Linux; if the tag `v<VERSION>` does not exist yet, it creates it and publishes `boot.img`, an empty `data.img` and `SHA256SUMS`. The release notes are `.github/release-notes.md` plus the commit subjects since the previous `v*` tag and a `Full Changelog` compare link; keep that file. Bump `VERSION` only when the user asks for a release.
- Never rewrite or commit anything under `build/`. Do not touch `build/data.img` by hand: it holds the user's files.
- Debugging QEMU: `-d int,cpu_reset -no-reboot`, `-debugcon file:build/debug.log` (write bytes to port `0xE9`), `-S -s` with a debugger. A QEMU monitor on stdio hangs on Windows when piped; use a localhost TCP monitor.
