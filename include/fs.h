#ifndef FS_H
#define FS_H

#include "types.h"

#define FS_MAX_NODES 128
#define FS_NAME_MAX 31
#define FS_FILE_MAX 1024

#define FS_ERR_NOT_FOUND -1
#define FS_ERR_EXISTS -2
#define FS_ERR_NOT_DIR -3
#define FS_ERR_IS_DIR -4
#define FS_ERR_NOT_EMPTY -5
#define FS_ERR_NAME_TOO_LONG -6
#define FS_ERR_NO_SPACE -7
#define FS_ERR_TOO_LARGE -8
#define FS_ERR_BUSY -9

void fs_init(void);
uint8 *fs_pool(uint32 *size);
int fs_resolve(const char *path);
int fs_create_file(const char *path);
int fs_create_dir(const char *path);
int fs_remove_file(const char *path);
int fs_remove_dir(const char *path);
int fs_read(const char *path, char *buf, int cap);
int fs_write(const char *path, const char *data, int len, int append);
int fs_child(int dir, int index);
const char *fs_name(int node);
int fs_is_dir(int node);
int fs_cwd(void);
int fs_path(char *buf, int cap);
int fs_chdir(const char *path);

#endif
