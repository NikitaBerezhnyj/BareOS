"""QEMU command line shared by `run` and the tests."""
from . import build
from .env import run, tool


def command(*extra, data=None):
    cmd = [tool("qemu-system-i386"), "-drive", f"file={build.BOOT_IMAGE},format=raw,if=ide,index=0", *extra]
    if data is not False:
        cmd += ["-drive", f"file={data or build.DATA_IMAGE},format=raw,if=ide,index=1"]
    return cmd


def run_qemu():
    build.build()
    build.ensure_data_image()
    run(*command())
