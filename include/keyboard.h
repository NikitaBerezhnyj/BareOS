#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "types.h"

uint8 getAsciiCode(uint8 scanCode, uint8 shiftPressed);
string readStr();

#endif
