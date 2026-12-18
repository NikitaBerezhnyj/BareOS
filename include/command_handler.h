#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "types.h"

extern void poweroff();
extern void reboot();

void handleCommand(string command);

#endif
