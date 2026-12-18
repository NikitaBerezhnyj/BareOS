"""Paths and host tools shared by the build, QEMU and test code."""
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build"

WINDOWS_DIRS = [r"C:\Program Files\LLVM\bin", r"C:\Program Files\NASM", r"C:\Program Files\qemu"]


def tool(name):
    path = shutil.which(name, path=os.pathsep.join([os.environ.get("PATH", ""), *WINDOWS_DIRS]))
    if not path:
        sys.exit(f"'{name}' not found. See README for install commands.")
    return path


def run(*cmd):
    subprocess.run([str(c) for c in cmd], check=True)
