## Try it without building

You need only [QEMU](https://www.qemu.org/download/). Download `boot.img` and `data.img` into one folder and run:

```
qemu-system-i386 -drive file=boot.img,format=raw,if=ide,index=0 -drive file=data.img,format=raw,if=ide,index=1
```

- `boot.img` is the bootloader and the kernel.
- `data.img` is an empty 1 MiB disk. The OS saves your files to it, so keep it between runs.
- `SHA256SUMS` has the checksums of both files.
