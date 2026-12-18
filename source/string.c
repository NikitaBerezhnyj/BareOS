#include "../include/string.h"

uint16 strlength(string ch)
{
    uint16 i = 0;
    while (ch[i])
        i++;
    return i;
}

uint8 strEql(string ch1, string ch2)
{
    uint16 i = 0;
    while (ch1[i] && ch1[i] == ch2[i])
        i++;
    return ch1[i] == ch2[i];
}

uint8 cmdEql(string cmd, string input)
{
    uint8 i = 0;
    while (input[i] != ' ' && input[i] != 0)
    {
        if (input[i] != cmd[i])
            return 0;
        i++;
    }
    if (cmd[i] == 0)
        return 1;
    else
        return 0;
}
