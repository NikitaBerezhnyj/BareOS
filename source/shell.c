#include "../include/shell.h"
#include "../include/colors.h"
#include "../include/screen.h"
#include "../include/string.h"
#include "../include/command_handler.h"
#include "../include/keyboard.h"
#include "../include/fs.h"

void startShell()
{
    string welcome_str = "Welcome to BareOS";
    clearScreen();
    setTextColor(GREEN);
    for (int i = 0; i < 80; i++)
    {
        print("-");
    }
    for (int i = 1; i < (80 - strlength(welcome_str) + 2) / 2; i++)
    {
        print("-");
    }
    print(welcome_str);
    for (int i = 1; i < (80 - strlength(welcome_str) + 3) / 2; i++)
    {
        print("-");
    }
    for (int i = 0; i < 80; i++)
    {
        print("-");
    }

    print("\n");
    setTextColor(WHITE);
}

void runShell()
{
    while (1)
    {
        char cwd[FS_NAME_MAX * 8];
        fs_path(cwd, sizeof(cwd));
        print(cwd);
        print(" $> ");
        string ch = readStr();
        print("\n");
        handleCommand(ch);
    }
}
