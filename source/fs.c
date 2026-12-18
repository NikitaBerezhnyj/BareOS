#include "../include/fs.h"

typedef struct
{
    uint8 used;
    uint8 is_dir;
    int parent;
    int size;
    char name[FS_NAME_MAX + 1];
    char data[FS_FILE_MAX];
} Node;

static Node nodes[FS_MAX_NODES];
static int cwd;

static const char hello_text[] =
    "you@bareos\n"
    "----------\n"
    "OS:        BareOS i686, btw\n"
    "Boot:      BIOS, stage 1 (512 B) -> stage 2 -> kernel at 0x10000\n"
    "Kernel:    flat binary, protected mode, no paging\n"
    "Shell:     bareos (try help)\n"
    "Display:   VGA text 80x25, 16 colors\n"
    "Input:     PS/2 keyboard, IRQ1\n"
    "FS:        ramfs, 128 nodes, 31-char names, 1024 B per file\n"
    "Disk:      ATA PIO, 1 MiB, written after every change\n"
    "Packages:  0\n"
    "Uptime:    unknown, there is no timer";

static int str_len(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}

static int same(const char *a, const char *b, int len)
{
    for (int i = 0; i < len; i++)
        if (a[i] != b[i])
            return 0;
    return b[len] == 0;
}

static int find_child(int dir, const char *name, int len)
{
    for (int i = 1; i < FS_MAX_NODES; i++)
        if (nodes[i].used && nodes[i].parent == dir && same(name, nodes[i].name, len))
            return i;
    return FS_ERR_NOT_FOUND;
}

static int walk(int start, const char *path, int len)
{
    int node = start;
    int i = 0;
    if (len > 0 && path[0] == '/')
        node = 0;
    while (i < len)
    {
        while (i < len && path[i] == '/')
            i++;
        int begin = i;
        while (i < len && path[i] != '/')
            i++;
        int n = i - begin;
        if (n == 0)
            break;
        if (!nodes[node].is_dir)
            return FS_ERR_NOT_DIR;
        if (n == 1 && path[begin] == '.')
            continue;
        if (n == 2 && path[begin] == '.' && path[begin + 1] == '.')
            node = nodes[node].parent;
        else if ((node = find_child(node, path + begin, n)) < 0)
            return FS_ERR_NOT_FOUND;
    }
    return node;
}

int fs_resolve(const char *path)
{
    return walk(cwd, path, str_len(path));
}

static int split(const char *path, int *parent, const char **name, int *name_len)
{
    int end = str_len(path);
    while (end > 0 && path[end - 1] == '/')
        end--;
    int start = end;
    while (start > 0 && path[start - 1] != '/')
        start--;
    if (start == end)
        return FS_ERR_NOT_FOUND;
    *parent = walk(cwd, path, start);
    if (*parent < 0)
        return *parent;
    if (!nodes[*parent].is_dir)
        return FS_ERR_NOT_DIR;
    *name = path + start;
    *name_len = end - start;
    return 0;
}

static int create(const char *path, int is_dir)
{
    int parent, len;
    const char *name;
    int err = split(path, &parent, &name, &len);
    if (err < 0)
        return err;
    if ((len == 1 && name[0] == '.') || (len == 2 && name[0] == '.' && name[1] == '.'))
        return FS_ERR_EXISTS;
    if (len > FS_NAME_MAX)
        return FS_ERR_NAME_TOO_LONG;
    if (find_child(parent, name, len) >= 0)
        return FS_ERR_EXISTS;
    for (int i = 1; i < FS_MAX_NODES; i++)
    {
        if (nodes[i].used)
            continue;
        nodes[i].used = 1;
        nodes[i].is_dir = is_dir;
        nodes[i].parent = parent;
        nodes[i].size = 0;
        for (int j = 0; j < len; j++)
            nodes[i].name[j] = name[j];
        nodes[i].name[len] = 0;
        return i;
    }
    return FS_ERR_NO_SPACE;
}

int fs_create_file(const char *path)
{
    return create(path, 0);
}

int fs_create_dir(const char *path)
{
    return create(path, 1);
}

static int remove_node(const char *path, int want_dir)
{
    int node = fs_resolve(path);
    if (node < 0)
        return node;
    if (nodes[node].is_dir != want_dir)
        return want_dir ? FS_ERR_NOT_DIR : FS_ERR_IS_DIR;
    if (want_dir)
    {
        if (fs_child(node, 0) >= 0)
            return FS_ERR_NOT_EMPTY;
        if (node == 0 || node == cwd)
            return FS_ERR_BUSY;
    }
    nodes[node].used = 0;
    return 0;
}

int fs_remove_file(const char *path)
{
    return remove_node(path, 0);
}

int fs_remove_dir(const char *path)
{
    return remove_node(path, 1);
}

static int file_node(const char *path)
{
    int node = fs_resolve(path);
    if (node >= 0 && nodes[node].is_dir)
        return FS_ERR_IS_DIR;
    return node;
}

int fs_read(const char *path, char *buf, int cap)
{
    int node = file_node(path);
    if (node < 0)
        return node;
    int n = nodes[node].size < cap ? nodes[node].size : cap;
    for (int i = 0; i < n; i++)
        buf[i] = nodes[node].data[i];
    return n;
}

int fs_write(const char *path, const char *data, int len, int append)
{
    int node = file_node(path);
    if (node < 0)
        return node;
    int base = append ? nodes[node].size : 0;
    if (len > FS_FILE_MAX - base)
        return FS_ERR_TOO_LARGE;
    for (int i = 0; i < len; i++)
        nodes[node].data[base + i] = data[i];
    nodes[node].size = base + len;
    return 0;
}

int fs_child(int dir, int index)
{
    for (int i = 1; i < FS_MAX_NODES; i++)
        if (nodes[i].used && nodes[i].parent == dir && index-- == 0)
            return i;
    return FS_ERR_NOT_FOUND;
}

const char *fs_name(int node)
{
    return nodes[node].name;
}

int fs_is_dir(int node)
{
    return nodes[node].is_dir;
}

int fs_cwd(void)
{
    return cwd;
}

int fs_path(char *buf, int cap)
{
    int chain[FS_MAX_NODES];
    int depth = 0;
    for (int n = cwd; n != 0; n = nodes[n].parent)
        chain[depth++] = n;
    int len = 0;
    if (depth == 0 && cap > 1)
        buf[len++] = '/';
    while (depth-- > 0)
    {
        buf[len++] = '/';
        for (const char *c = nodes[chain[depth]].name; *c && len < cap - 1; c++)
            buf[len++] = *c;
    }
    buf[len] = 0;
    return len;
}

int fs_chdir(const char *path)
{
    int node = fs_resolve(path);
    if (node < 0)
        return node;
    if (!nodes[node].is_dir)
        return FS_ERR_NOT_DIR;
    cwd = node;
    return 0;
}

uint8 *fs_pool(uint32 *size)
{
    *size = sizeof(nodes);
    return (uint8 *)nodes;
}

void fs_init(void)
{
    for (int i = 0; i < FS_MAX_NODES; i++)
        nodes[i].used = 0;
    nodes[0].used = 1;
    nodes[0].is_dir = 1;
    nodes[0].parent = 0;
    nodes[0].name[0] = 0;
    cwd = 0;
    fs_create_dir("/home");
    fs_create_file("/home/hello.txt");
    fs_write("/home/hello.txt", hello_text, sizeof(hello_text) - 1, 0);
}
