#include "../include/history.h"
#include "../include/keyboard.h"
#include "../include/string.h"
#include "../include/utils.h"

#define HISTORY_MAX 32

static char entries[HISTORY_MAX][INPUT_MAX];
static int count;

static void copy(string to, string from)
{
    while ((*to++ = *from++))
        ;
}

static int startsWith(string text, string prefix)
{
    while (*prefix)
        if (*text++ != *prefix++)
            return 0;
    return 1;
}

int historyCount()
{
    return count;
}

string historyAt(int index)
{
    return entries[index];
}

void historyAdd(string line)
{
    if (isBlankOrEmpty(line) || (count > 0 && strEql(line, entries[count - 1])))
        return;
    if (count == HISTORY_MAX)
    {
        for (int i = 1; i < HISTORY_MAX; i++)
            copy(entries[i - 1], entries[i]);
        count--;
    }
    copy(entries[count++], line);
}

int historySearch(int from, int step, string prefix, string current)
{
    for (int i = from; i >= 0 && i < count; i += step)
        if (startsWith(entries[i], prefix) && !strEql(entries[i], current))
            return i;
    return -1;
}
