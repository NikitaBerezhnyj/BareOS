#include "../include/shell.h"
#include "../include/interrupts.h"
#include "../include/fs.h"
#include "../include/ata.h"
#include "../include/snapshot.h"
#include "../include/screen.h"

void main()
{
    initInterrupts();
    fs_init();
    startShell();
    uint32 sectors = ata_init();
    if (sectors)
    {
        print("disk: ");
        printInt(sectors);
        print(" sectors\n");
    }
    else
        print("disk: not found\n");
    snapshot_init(sectors);
    runShell();
}
