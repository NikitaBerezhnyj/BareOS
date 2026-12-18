#include "../include/command_handler.h"
#include "../include/screen.h"
#include "../include/string.h"
#include "../include/colors.h"
#include "../include/utils.h"
#include "../include/fs.h"
#include "../include/snapshot.h"

static const char *reason(int err)
{
    switch (err)
    {
    case FS_ERR_NOT_FOUND:
        return "No such file or directory";
    case FS_ERR_EXISTS:
        return "File exists";
    case FS_ERR_NOT_DIR:
        return "Not a directory";
    case FS_ERR_IS_DIR:
        return "Is a directory";
    case FS_ERR_NOT_EMPTY:
        return "Directory not empty";
    case FS_ERR_NAME_TOO_LONG:
        return "File name too long";
    case FS_ERR_NO_SPACE:
        return "No space left on device";
    case FS_ERR_TOO_LARGE:
        return "File too large";
    case FS_ERR_BUSY:
        return "Device or resource busy";
    default:
        return "Error";
    }
}

static void fail(const char *cmd, const char *what, const char *operand, int err)
{
    print((string)cmd);
    print(": ");
    print((string)what);
    print("'");
    print((string)operand);
    print("': ");
    print((string)reason(err));
    print("\n");
}

static void save(int changed)
{
    if (changed && snapshot_save() < 0)
        print("error: cannot save to disk\n");
}

static void printEntry(int node)
{
    print((string)fs_name(node));
    print(fs_is_dir(node) ? "/\n" : "\n");
}

static void printTree(int dir, int depth)
{
    for (int i = 0, c; (c = fs_child(dir, i)) >= 0; i++)
    {
        for (int d = 0; d < depth; d++)
            print("  ");
        printEntry(c);
        if (fs_is_dir(c))
            printTree(c, depth + 1);
    }
}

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
        print("tree     :  Display the directory tree\n");
        print("ls       :  List a directory\n");
        print("cd       :  Change directory\n");
        print("pwd      :  Print current directory\n");
        print("mkdir    :  Make directory\n");
        print("rmdir    :  Remove directory\n");
        print("touch    :  Create file\n");
        print("rm       :  Delete file\n");
        print("cat      :  Display file content\n");
        print("echo     :  Print text, or write it with > and >>\n");
        print("calc     :  Calculate the expression\n");
        print("color    :  Set text color\n");
        print("reboot   :  Reboot system\n");
        print("poweroff :  Power off the system\n");
        print("\n");
    }
    else if (strEql(cmd, "clear"))
    {
        clearScreen();
    }
    else if (strEql(cmd, "tree"))
    {
        int node = fs_resolve(argc > 1 ? argv[1] : ".");
        if (node < 0)
            fail("tree", "", argv[1], node);
        else
        {
            print(argc > 1 ? argv[1] : ".");
            print(fs_is_dir(node) ? "/\n" : "\n");
            printTree(node, 1);
        }
    }
    else if (strEql(cmd, "ls"))
    {
        string path = argc > 1 ? argv[1] : ".";
        int node = fs_resolve(path);
        if (node < 0)
            fail("ls", "cannot access ", path, node);
        else if (!fs_is_dir(node))
        {
            print(path);
            print("\n");
        }
        else
            for (int i = 0, c; (c = fs_child(node, i)) >= 0; i++)
                printEntry(c);
    }
    else if (strEql(cmd, "cd"))
    {
        int err = fs_chdir(argc > 1 ? argv[1] : "/");
        if (err < 0)
            fail("cd", "", argv[1], err);
    }
    else if (strEql(cmd, "pwd"))
    {
        char path[FS_NAME_MAX * 8];
        fs_path(path, sizeof(path));
        print(path);
        print("\n");
    }
    else if (strEql(cmd, "mkdir"))
    {
        int changed = 0;
        for (int i = 1; i < argc; i++)
        {
            int err = fs_create_dir(argv[i]);
            changed |= err >= 0;
            if (err < 0)
                fail("mkdir", "cannot create directory ", argv[i], err);
        }
        if (argc < 2)
            print("mkdir: missing operand\n");
        save(changed);
    }
    else if (strEql(cmd, "rmdir"))
    {
        int changed = 0;
        for (int i = 1; i < argc; i++)
        {
            int err = fs_remove_dir(argv[i]);
            changed |= err >= 0;
            if (err < 0)
                fail("rmdir", "failed to remove ", argv[i], err);
        }
        if (argc < 2)
            print("rmdir: missing operand\n");
        save(changed);
    }
    else if (strEql(cmd, "touch"))
    {
        int changed = 0;
        for (int i = 1; i < argc; i++)
        {
            int err = fs_create_file(argv[i]);
            changed |= err >= 0;
            if (err < 0 && err != FS_ERR_EXISTS)
                fail("touch", "cannot touch ", argv[i], err);
        }
        if (argc < 2)
            print("touch: missing operand\n");
        save(changed);
    }
    else if (strEql(cmd, "rm"))
    {
        int changed = 0;
        for (int i = 1; i < argc; i++)
        {
            int err = fs_remove_file(argv[i]);
            changed |= err >= 0;
            if (err < 0)
                fail("rm", "cannot remove ", argv[i], err);
        }
        if (argc < 2)
            print("rm: missing operand\n");
        save(changed);
    }
    else if (strEql(cmd, "cat"))
    {
        for (int i = 1; i < argc; i++)
        {
            char buf[FS_FILE_MAX + 1];
            int n = fs_read(argv[i], buf, FS_FILE_MAX);
            if (n < 0)
            {
                fail("cat", "", argv[i], n);
                continue;
            }
            buf[n] = 0;
            print(buf);
            print("\n");
        }
        if (argc < 2)
            print("cat: missing operand\n");
    }
    else if (strEql(cmd, "echo"))
    {
        int end = argc;
        int append = 0;
        if (argc >= 3 && (strEql(argv[argc - 2], ">") || strEql(argv[argc - 2], ">>")))
        {
            end = argc - 2;
            append = argv[argc - 2][1] == '>';
        }
        char text[FS_FILE_MAX + 2];
        int len = 0;
        for (int i = 1; i < end; i++)
        {
            if (i > 1 && len < FS_FILE_MAX + 1)
                text[len++] = ' ';
            for (int j = 0; argv[i][j] && len < FS_FILE_MAX + 1; j++)
                text[len++] = argv[i][j];
        }
        if (end == argc)
        {
            text[len] = 0;
            print(text);
            print("\n");
        }
        else
        {
            text[len++] = '\n';
            string file = argv[argc - 1];
            int err = fs_create_file(file);
            if (err == FS_ERR_EXISTS)
                err = 0;
            if (err >= 0)
                err = fs_write(file, text, len, append);
            if (err < 0)
                fail("echo", "", file, err);
            save(err >= 0);
        }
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
    else if (strEql(cmd, "poweroff"))
    {
        print("Shutting down...\n");
        poweroff();
    }
    else
    {
        print("Unknown command: ");
        print(cmd);
        print("\n");
    }
}
