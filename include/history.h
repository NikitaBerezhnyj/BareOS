#ifndef HISTORY_H
#define HISTORY_H

#include "types.h"

int historyCount();
string historyAt(int index);
void historyAdd(string line);
int historySearch(int from, int step, string prefix, string current);

#endif
