"""Builds the kernel, the boot image and the data image."""
import shutil
import sys

from .env import OUT, ROOT, run, tool

KERNEL = OUT / "kernel.bin"
BOOT_IMAGE = OUT / "boot.img"
DATA_IMAGE = OUT / "data.img"
DATA_SIZE = 1024 * 1024
MAX_KERNEL = 0x60000
SECTOR = 512


def sectors(size):
    return -(-size // SECTOR)


def build_kernel():
    asm_obj = OUT / "kasm.o"
    run(tool("nasm"), "-f", "elf32", ROOT / "source/kernel.asm", "-o", asm_obj)
    objs = [asm_obj]
    for c in sorted((ROOT / "source").glob("*.c")):
        obj = OUT / f"{c.stem}.o"
        run(tool("clang"), "--target=i686-elf", "-ffreestanding", "-fno-pie", "-fno-stack-protector",
            "-nostdlib", "-O0", "-c", c, "-o", obj)
        objs.append(obj)
    run(tool("ld.lld"), "-m", "elf_i386", "--oformat", "binary", "-nostdlib", "-T", ROOT / "source/link.ld",
        "-o", KERNEL, *objs)


def build_boot_image():
    kernel = KERNEL.read_bytes()
    if len(kernel) > MAX_KERNEL:
        sys.exit(f"kernel is {len(kernel)} bytes, the loader takes at most {MAX_KERNEL}")
    kernel_sectors = sectors(len(kernel))
    stage2_src = ROOT / "source/boot/stage2.asm"
    stage2 = OUT / "stage2.bin"
    run(tool("nasm"), "-f", "bin", stage2_src, "-o", stage2)
    stage2_sectors = sectors(stage2.stat().st_size)
    run(tool("nasm"), "-f", "bin", f"-dKERNEL_SECTORS={kernel_sectors}", f"-dKERNEL_LBA={1 + stage2_sectors}",
        stage2_src, "-o", stage2)
    stage1 = OUT / "stage1.bin"
    run(tool("nasm"), "-f", "bin", f"-dSTAGE2_SECTORS={stage2_sectors}", ROOT / "source/boot/stage1.asm", "-o", stage1)
    if stage1.stat().st_size != SECTOR:
        sys.exit(f"stage1.bin must be exactly {SECTOR} bytes")
    BOOT_IMAGE.write_bytes(stage1.read_bytes()
                           + stage2.read_bytes().ljust(stage2_sectors * SECTOR, b"\0")
                           + kernel.ljust(kernel_sectors * SECTOR, b"\0"))


def build():
    OUT.mkdir(exist_ok=True)
    build_kernel()
    build_boot_image()


def ensure_data_image():
    OUT.mkdir(exist_ok=True)
    if not DATA_IMAGE.exists():
        DATA_IMAGE.write_bytes(bytes(DATA_SIZE))


def clean():
    for item in OUT.glob("*"):
        if item != DATA_IMAGE:
            shutil.rmtree(item) if item.is_dir() else item.unlink()
