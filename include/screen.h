#ifndef SCREEN_H
#define SCREEN_H

#include "types.h"

extern int cursorX, cursorY;
extern const uint8 sw, sh, sd;
extern uint8 textColor;

void enableCursor(uint8 start, uint8 end);
void setTextColor(uint8 fg);
uint8 getTextColor();
void clearLine(uint8 from, uint8 to);
void updateCursor();
void displayCursor();
void moveCursor(int8 offset);
void clearScreen();
void scrollUp(uint8 lineNumber);
void newLineCheck();
void printch(char c);
void printInt(int num);
void print(string ch);

#endif
