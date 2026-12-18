#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "types.h"

extern void shutdown();
extern void reboot();

void handleCommand(string command);

#endif
