#include "../include/keyboard.h"
#include "../include/screen.h"
#include "../include/system.h"
#include "../include/string.h"
#include "../include/history.h"

uint8 getAsciiCode(uint8 scanCode, uint8 shiftPressed)
{
    uint8 asciiCode = 0;
    if (shiftPressed)
    {
        switch (scanCode)
        {
        case 12:
            asciiCode = '_';
            break; // Minus
        case 13:
            asciiCode = '+';
            break; // Equal
        case 16:
            asciiCode = 'Q';
            break;
        case 17:
            asciiCode = 'W';
            break;
        case 18:
            asciiCode = 'E';
            break;
        case 19:
            asciiCode = 'R';
            break;
        case 20:
            asciiCode = 'T';
            break;
        case 21:
            asciiCode = 'Y';
            break;
        case 22:
            asciiCode = 'U';
            break;
        case 23:
            asciiCode = 'I';
            break;
        case 24:
            asciiCode = 'O';
            break;
        case 25:
            asciiCode = 'P';
            break;
        case 30:
            asciiCode = 'A';
            break;
        case 31:
            asciiCode = 'S';
            break;
        case 32:
            asciiCode = 'D';
            break;
        case 33:
            asciiCode = 'F';
            break;
        case 34:
            asciiCode = 'G';
            break;
        case 35:
            asciiCode = 'H';
            break;
        case 36:
            asciiCode = 'J';
            break;
        case 37:
            asciiCode = 'K';
            break;
        case 38:
            asciiCode = 'L';
            break;
        case 39:
            asciiCode = ':';
            break;
        case 40:
            asciiCode = '"';
            break;
        case 41:
            asciiCode = '~';
            break; // Back tick (`)
        case 43:
            asciiCode = '|';
            break; // \ (< for some keyboards)
        case 44:
            asciiCode = 'Z';
            break;
        case 45:
            asciiCode = 'X';
            break;
        case 46:
            asciiCode = 'C';
            break;
        case 47:
            asciiCode = 'V';
            break;
        case 48:
            asciiCode = 'B';
            break;
        case 49:
            asciiCode = 'N';
            break;
        case 50:
            asciiCode = 'M';
            break;
        case 51:
            asciiCode = '<';
            break; // Comma
        case 52:
            asciiCode = '>';
            break; // Period
        case 53:
            asciiCode = '?';
            break; // Forward slash
        case 2:
            asciiCode = '!';
            break; // 1
        case 3:
            asciiCode = '@';
            break; // 2
        case 4:
            asciiCode = '#';
            break; // 3
        case 5:
            asciiCode = '$';
            break; // 4
        case 6:
            asciiCode = '%';
            break; // 5
        case 7:
            asciiCode = '^';
            break; // 6
        case 8:
            asciiCode = '&';
            break; // 7
        case 9:
            asciiCode = '*';
            break; // 8
        case 10:
            asciiCode = '(';
            break; // 9
        case 11:
            asciiCode = ')';
            break; // 0
        default:
            break;
        }
    }
    else
    {
        switch (scanCode)
        {
        case 16:
            asciiCode = 'q';
            break;
        case 17:
            asciiCode = 'w';
            break;
        case 18:
            asciiCode = 'e';
            break;
        case 19:
            asciiCode = 'r';
            break;
        case 20:
            asciiCode = 't';
            break;
        case 21:
            asciiCode = 'y';
            break;
        case 22:
            asciiCode = 'u';
            break;
        case 23:
            asciiCode = 'i';
            break;
        case 24:
            asciiCode = 'o';
            break;
        case 25:
            asciiCode = 'p';
            break;
        case 30:
            asciiCode = 'a';
            break;
        case 31:
            asciiCode = 's';
            break;
        case 32:
            asciiCode = 'd';
            break;
        case 33:
            asciiCode = 'f';
            break;
        case 34:
            asciiCode = 'g';
            break;
        case 35:
            asciiCode = 'h';
            break;
        case 36:
            asciiCode = 'j';
            break;
        case 37:
            asciiCode = 'k';
            break;
        case 38:
            asciiCode = 'l';
            break;
        case 39:
            asciiCode = ';';
            break;
        case 40:
            asciiCode = '\'';
            break;
        case 41:
            asciiCode = '`';
            break; // Back tick (`)
        case 43:
            asciiCode = '\\';
            break; // \ (< for some keyboards)
        case 44:
            asciiCode = 'z';
            break;
        case 45:
            asciiCode = 'x';
            break;
        case 46:
            asciiCode = 'c';
            break;
        case 47:
            asciiCode = 'v';
            break;
        case 48:
            asciiCode = 'b';
            break;
        case 49:
            asciiCode = 'n';
            break;
        case 50:
            asciiCode = 'm';
            break;
        case 51:
            asciiCode = ',';
            break; // Comma
        case 52:
            asciiCode = '.';
            break; // Period
        case 53:
            asciiCode = '/';
            break; // Forward slash
        case 55:
            asciiCode = '/';
            break; // Forward slash (diff scancode)
        case 57:
            asciiCode = ' ';
            break; // Space
        case 26:
            asciiCode = '[';
            break; // Open bracket
        case 27:
            asciiCode = ']';
            break; // Close bracket
        case 12:
            asciiCode = '-';
            break; // Minus
        case 13:
            asciiCode = '=';
            break; // Equal
        case 2:
            asciiCode = '1';
            break; // 1
        case 3:
            asciiCode = '2';
            break; // 2
        case 4:
            asciiCode = '3';
            break; // 3
        case 5:
            asciiCode = '4';
            break; // 4
        case 6:
            asciiCode = '5';
            break; // 5
        case 7:
            asciiCode = '6';
            break; // 6
        case 8:
            asciiCode = '7';
            break; // 7
        case 9:
            asciiCode = '8';
            break; // 8
        case 10:
            asciiCode = '9';
            break; // 9
        case 11:
            asciiCode = '0';
            break; // 0
        default:
            break;
        }
    }
    return asciiCode;
}

#define KEY_BUFFER_SIZE 64

static volatile uint8 keyBuffer[KEY_BUFFER_SIZE];
static volatile uint8 keyHead = 0;
static volatile uint8 keyTail = 0;

void keyboardIrq()
{
    uint8 scanCode = inportb(0x60);
    uint8 next = (keyHead + 1) % KEY_BUFFER_SIZE;
    uint8 isRelease = scanCode & 0x80;
    uint8 isShift = (scanCode & 0x7F) == 42 || (scanCode & 0x7F) == 54;
    if (scanCode != 0xE0 && (!isRelease || isShift) && next != keyTail)
    {
        keyBuffer[keyHead] = scanCode;
        keyHead = next;
    }
    outportb(0x20, 0x20);
}

static uint8 readScanCode()
{
    __asm__ __volatile__("cli");
    while (keyHead == keyTail)
        __asm__ __volatile__("sti\n hlt\n cli");
    uint8 scanCode = keyBuffer[keyTail];
    keyTail = (keyTail + 1) % KEY_BUFFER_SIZE;
    __asm__ __volatile__("sti");
    return scanCode;
}

#define SCREEN_CELLS ((sh - 1) * sw)

static char line[INPUT_MAX];

static void draw(uint16 start, uint8 len, uint8 erase, uint8 cursor)
{
    string vidmem = (string)0xb8000;
    for (uint8 k = 0; k < len + erase; k++)
    {
        vidmem[(start + k) * sd] = k < len ? line[k] : ' ';
        vidmem[(start + k) * sd + 1] = textColor;
    }
    cursorX = (start + cursor) % sw;
    cursorY = (start + cursor) / sw;
    updateCursor();
}

static uint8 setLine(uint16 start, uint8 oldLen, string text)
{
    uint8 len = strlength(text);
    for (uint8 k = 0; k <= len; k++)
        line[k] = text[k];
    draw(start, len, oldLen > len ? oldLen - len : 0, len);
    return len;
}

string readStr()
{
    uint16 start = cursorY * sw + cursorX;
    uint8 limit = SCREEN_CELLS - 1 - start < INPUT_MAX - 1 ? SCREEN_CELLS - 1 - start : INPUT_MAX - 1;
    uint8 len = 0, pos = 0, shiftPressed = 0;
    int hist = historyCount();
    char prefix[INPUT_MAX];
    line[0] = 0;

    while (1)
    {
        uint8 scanCode = readScanCode();
        if (scanCode != 72 && scanCode != 80 && scanCode != 42 && scanCode != 54 && scanCode != 170 && scanCode != 182 && scanCode != 75 && scanCode != 77)
            hist = historyCount();
        switch (scanCode)
        {
        case 72:
        {
            if (hist == historyCount())
            {
                for (uint8 k = 0; k <= len; k++)
                    prefix[k] = line[k];
            }
            int found = historySearch(hist - 1, -1, prefix, line);
            if (found >= 0)
            {
                hist = found;
                pos = len = setLine(start, len, historyAt(found));
            }
            break;
        }
        case 80:
            if (hist < historyCount())
            {
                int found = historySearch(hist + 1, 1, prefix, line);
                hist = found >= 0 ? found : historyCount();
                pos = len = setLine(start, len, found >= 0 ? historyAt(found) : prefix);
            }
            break;
        case 42:
        case 54:
            shiftPressed = 1;
            break;
        case 170:
        case 182:
            shiftPressed = 0;
            break;
        case 28:
            draw(start, len, 0, len);
            historyAdd(line);
            return line;
        case 14:
            if (pos > 0)
            {
                for (uint8 k = pos; k <= len; k++)
                    line[k - 1] = line[k];
                pos--;
                len--;
                draw(start, len, 1, pos);
            }
            break;
        case 83:
            if (pos < len)
            {
                for (uint8 k = pos + 1; k <= len; k++)
                    line[k - 1] = line[k];
                len--;
                draw(start, len, 1, pos);
            }
            break;
        case 75:
            if (pos > 0)
                draw(start, len, 0, --pos);
            break;
        case 77:
            if (pos < len)
                draw(start, len, 0, ++pos);
            break;
        default:
        {
            uint8 asciiCode = getAsciiCode(scanCode, shiftPressed);
            if (asciiCode != 0 && len < limit)
            {
                for (uint8 k = len + 1; k > pos; k--)
                    line[k] = line[k - 1];
                line[pos++] = asciiCode;
                len++;
                draw(start, len, 0, pos);
            }
            break;
        }
        }
    }
}
