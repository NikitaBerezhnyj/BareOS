#!/usr/bin/env python3
"""Cross-platform build: python build.py [build|run|iso|clean]"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "build"
KERNEL = OUT / "bareos.elf"
ISO = OUT / "bareos.iso"

EXTRA_DIRS = {
    "clang": [r"C:\Program Files\LLVM\bin"],
    "ld.lld": [r"C:\Program Files\LLVM\bin"],
    "nasm": [],
    "qemu-system-i386": [r"C:\Program Files\qemu"],
}


def tool(name):
    path = shutil.which(name, path=os.pathsep.join([os.environ.get("PATH", "")] + EXTRA_DIRS[name]))
    if not path:
        sys.exit(f"'{name}' not found. See README for install commands.")
    return path


def run(*cmd):
    subprocess.run([str(c) for c in cmd], check=True)


def build():
    OUT.mkdir(exist_ok=True)
    asm_obj = OUT / "kasm.o"
    run(tool("nasm"), "-f", "elf32", ROOT / "source/kernel.asm", "-o", asm_obj)
    objs = [asm_obj]
    for c in sorted((ROOT / "source").glob("*.c")):
        obj = OUT / f"{c.stem}.o"
        run(tool("clang"), "--target=i686-elf", "-ffreestanding", "-fno-pie", "-fno-stack-protector",
            "-nostdlib", "-O0", "-c", c, "-o", obj)
        objs.append(obj)
    run(tool("ld.lld"), "-m", "elf_i386", "-nostdlib", "-T", ROOT / "source/link.ld", "-o", KERNEL, *objs)


def qemu_cmd(*extra):
    return [tool("qemu-system-i386"), "-kernel", KERNEL, *extra]


def run_qemu():
    build()
    run(*qemu_cmd())


def iso():
    build()
    grub = shutil.which("grub-mkrescue") or sys.exit("grub-mkrescue not found (Linux only, optional).")
    stage = OUT / "iso"
    shutil.rmtree(stage, ignore_errors=True)
    shutil.copytree(ROOT / "bareos", stage, ignore=shutil.ignore_patterns("kernel.bin"))
    shutil.copy(KERNEL, stage / "boot" / "kernel.bin")
    run(grub, "-o", ISO, stage)


def clean():
    shutil.rmtree(OUT, ignore_errors=True)


COMMANDS = {"build": build, "run": run_qemu, "iso": iso, "clean": clean}

if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else "run"
    COMMANDS.get(cmd) or sys.exit(f"usage: build.py [{'|'.join(COMMANDS)}]")
    COMMANDS[cmd]()
