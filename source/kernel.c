#include "../include/shell.h"
#include "../include/interrupts.h"

void main()
{
    initInterrupts();
    startShell();
    runShell();
}
