#ifndef STRING_H
#define STRING_H

#include "types.h"

#define MAX_ARGS 8

uint16 strlength(string ch);
uint8 strEql(string ch1, string ch2);
int tokenize(string line, string argv[], int max);

#endif
