#include "../include/utils.h"
#include "../include/screen.h"

int atoi(const char *str)
{
    int res = 0;
    for (int i = 0; str[i] != '\0'; ++i)
        res = res * 10 + str[i] - '0';
    return res;
}

uint8 isDigit(char c)
{
    return c >= '0' && c <= '9';
}

void strNcpy(char *dest, const char *src, int n)
{
    for (int i = 0; i < n && src[i] != '\0'; i++)
    {
        dest[i] = src[i];
    }
    dest[n] = '\0';
}

int isSpace(char c)
{
    return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r');
}

int isBlankOrEmpty(const char *str)
{
    while (*str)
    {
        if (!isSpace((unsigned char)*str))
        {
            return 0;
        }
        str++;
    }
    return 1;
}

int calculate(const char *expr, int *result)
{
    int i = 0;
    while (isSpace(expr[i]))
        i++;
    char sumOp = '+';
    if (expr[i] == '-')
    {
        sumOp = '-';
        i++;
    }

    int sum = 0;
    int term = 0;
    int num = 0;
    int hasNum = 0;
    char termOp = '+';

    for (;; i++)
    {
        char c = expr[i];
        if (isSpace(c))
            continue;
        if (isDigit(c))
        {
            num = num * 10 + (c - '0');
            hasNum = 1;
            continue;
        }
        if (!hasNum || (c != '+' && c != '-' && c != '*' && c != '/' && c != '\0'))
            return 0;
        if (termOp == '+')
            term = num;
        else if (termOp == '*')
            term *= num;
        else if (num == 0)
            return 0;
        else
            term /= num;
        num = 0;
        hasNum = 0;
        if (c == '*' || c == '/')
        {
            termOp = c;
            continue;
        }
        sum += sumOp == '+' ? term : -term;
        sumOp = c;
        termOp = '+';
        if (c == '\0')
            break;
    }

    *result = sum;
    return 1;
}
