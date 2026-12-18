#ifndef UTILS_H
#define UTILS_H

#include "types.h"

int atoi(const char *str);
uint8 isDigit(char c);
void strNcpy(char *dest, const char *src, int n);
int isSpace(char c);
int isBlankOrEmpty(const char *str);
int calculate(const char *expr, int *result);

#endif
