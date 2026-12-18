#include "../include/shell.h"
#include "../include/interrupts.h"
#include "../include/fs.h"

void main()
{
    initInterrupts();
    fs_init();
    startShell();
    runShell();
}
