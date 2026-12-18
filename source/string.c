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

int tokenize(string line, string argv[], int max)
{
    int argc = 0;
    while (argc < max)
    {
        while (*line == ' ')
            line++;
        if (!*line)
            break;
        int quoted = *line == '"';
        if (quoted)
            line++;
        argv[argc++] = line;
        while (*line && (quoted ? *line != '"' : *line != ' '))
            line++;
        if (*line)
            *line++ = 0;
    }
    return argc;
}
