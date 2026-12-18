# Persist the ramfs as one snapshot on a separate data disk

Files live in a fixed pool of nodes in memory and the whole pool is written to a second raw disk after every change. There is no on-disk file system with blocks or bitmaps. The data disk is separate from the boot disk so rebuilding the OS never erases user files.

## Considered Options

- A real on-disk file system (FAT or custom): rejected as much more code for no gain at 128 nodes of 1 KiB.
- Writing only at shutdown: rejected because closing the QEMU window would lose changes.
- Data inside the boot image: rejected because every rebuild would overwrite it.

## Consequences

Size limits (128 nodes, 31-character names, 1024 bytes per file) are part of the on-disk format; changing them means a new snapshot version.
