#ifndef SYSTEM_H
#define SYSTEM_H

#include "types.h"

uint8 inportb(uint16 _port);
void outportb(uint16 _port, uint8 _data);
uint16 inportw(uint16 _port);
void outportw(uint16 _port, uint16 _data);

#endif
