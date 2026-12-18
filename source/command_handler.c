#include "../include/command_handler.h"
#include "../include/screen.h"
#include "../include/string.h"
#include "../include/colors.h"
#include "../include/utils.h"

void handleCommand(string command)
{
    string argv[MAX_ARGS];
    int argc = tokenize(command, argv, MAX_ARGS);
    if (argc == 0)
    {
        return;
    }
    string cmd = argv[0];
    if (strEql(cmd, "help"))
    {
        print("\n");
        print("help     :  Display all commands\n");
        print("clear    :  Clear terminal\n");
        print("tree     :  Display all directories\n");
        print("ls       :  Display all files in directory\n");
        print("cd       :  Change directory\n");
        print("mkdir    :  Make directory\n");
        print("rmdir    :  Remove directory\n");
        print("touch    :  Create file\n");
        print("rmfile   :  Delete file\n");
        print("wrtxt    :  Write text in file\n");
        print("cat      :  Display file content\n");
        print("echo     :  Repeat text in quotes\n");
        print("calc     :  Calculate the expression\n");
        print("matrix   :  Display the matrix for testing all colors\n");
        print("color    :  Set text color\n");
        print("reboot   :  Reboot system\n");
        print("shutdown :  Shutting down system\n");
        print("\n");
    }
    else if (strEql(cmd, "clear"))
    {
        clearScreen();
    }
    else if (strEql(cmd, "tree"))
    {
        print("Display all directories\n");
    }
    else if (strEql(cmd, "ls"))
    {
        print("Display all files in directory\n");
    }
    else if (strEql(cmd, "cd"))
    {
        print("Change directory\n");
    }
    else if (strEql(cmd, "mkdir"))
    {
        print("Make directory\n");
    }
    else if (strEql(cmd, "rmdir"))
    {
        print("Remove directory\n");
    }
    else if (strEql(cmd, "touch"))
    {
        print("Create file\n");
    }
    else if (strEql(cmd, "rmfile"))
    {
        print("Delete file\n");
    }
    else if (strEql(cmd, "wrtxt"))
    {
        print("Write text in file\n");
    }
    else if (strEql(cmd, "cat"))
    {
        print("Display file content\n");
    }
    else if (strEql(cmd, "echo"))
    {
        for (int i = 1; i < argc; i++)
        {
            if (i > 1)
                print(" ");
            print(argv[i]);
        }
        print("\n");
    }
    else if (strEql(cmd, "calc"))
    {
        char expr[128];
        int len = 0;
        for (int i = 1; i < argc; i++)
            for (int j = 0; argv[i][j] && len < 127; j++)
                expr[len++] = argv[i][j];
        expr[len] = 0;
        int result;
        if (argc < 2)
        {
            print("invalid argument\n");
        }
        else if (calculate(expr, &result))
        {
            printInt(result);
            print("\n");
        }
        else
        {
            print("Error: invalid expression or division by zero\n");
        }
    }
    else if (strEql(cmd, "matrix"))
    {
        print("Run Matrix rain\n");
    }
    else if (strEql(cmd, "color"))
    {
        if (argc < 2)
        {
            print("Usage: color <color_code>\n");
        }
        else if (strEql(argv[1], "--help"))
        {
            uint8 originalTextColor = getTextColor();
            setTextColor(WHITE);
            print("Usage: color <color_code>\n");
            print("Available colors:\n");
            setTextColor(BLACK);
            print("0: Black\n");
            setTextColor(BLUE);
            print("1: Blue\n");
            setTextColor(GREEN);
            print("2: Green\n");
            setTextColor(CYAN);
            print("3: Cyan\n");
            setTextColor(RED);
            print("4: Red\n");
            setTextColor(MAGENTA);
            print("5: Magenta\n");
            setTextColor(BROWN);
            print("6: Brown\n");
            setTextColor(LIGHT_GREY);
            print("7: Light gray\n");
            setTextColor(DARK_GREY);
            print("8: Dark gray\n");
            setTextColor(LIGHT_BLUE);
            print("9: Light blue\n");
            setTextColor(LIGHT_GREEN);
            print("10: Light green\n");
            setTextColor(LIGHT_CYAN);
            print("11: Light cyan\n");
            setTextColor(LIGHT_RED);
            print("12: Light red\n");
            setTextColor(LIGHT_MAGENTA);
            print("13: Light magenta\n");
            setTextColor(LIGHT_BROWN);
            print("14: Light brown\n");
            setTextColor(WHITE);
            print("15: White\n\n");
            setTextColor(originalTextColor);
        }
        else
        {
            uint8 textColor = atoi(argv[1]);

            if (textColor <= 15)
            {
                setTextColor(textColor);
                print("Text color changed\n");
            }
            else
            {
                print("Invalid text color value\n");
            }
        }
    }
    else if (strEql(cmd, "reboot"))
    {
        print("Restarting...\n");
        reboot();
    }
    else if (strEql(cmd, "shutdown"))
    {
        print("Shutting down...\n");
        shutdown();
    }
    else
    {
        print("Unknown command: ");
        print(cmd);
        print("\n");
    }
}
