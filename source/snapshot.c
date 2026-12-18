#include "../include/snapshot.h"
#include "../include/ata.h"
#include "../include/fs.h"
#include "../include/screen.h"

#define MAGIC 0x42524F53
#define VERSION 1

typedef struct
{
    uint32 magic;
    uint32 version;
    uint32 size;
    uint32 checksum;
} Header;

static int has_disk;

static uint32 checksum(const uint8 *p, uint32 n)
{
    uint32 h = 2166136261u;
    for (uint32 i = 0; i < n; i++)
        h = (h ^ p[i]) * 16777619u;
    return h;
}

static int load(uint8 *pool, uint32 size)
{
    uint8 sector[512];
    Header *h = (Header *)sector;
    if (ata_read(0, sector) < 0 || h->magic != MAGIC || h->version != VERSION || h->size != size)
        return -1;
    uint32 sum = h->checksum;
    for (uint32 i = 0; i * 512 < size; i++)
    {
        if (ata_read(1 + i, sector) < 0)
            return -1;
        for (uint32 j = 0; j < 512 && i * 512 + j < size; j++)
            pool[i * 512 + j] = sector[j];
    }
    return checksum(pool, size) == sum ? 0 : -1;
}

int snapshot_save(void)
{
    if (!has_disk)
        return 0;
    uint32 size;
    uint8 *pool = fs_pool(&size);
    uint8 sector[512];
    for (uint32 i = 0; i * 512 < size; i++)
    {
        for (uint32 j = 0; j < 512; j++)
            sector[j] = i * 512 + j < size ? pool[i * 512 + j] : 0;
        if (ata_write(1 + i, sector) < 0)
            return -1;
    }
    for (uint32 j = 0; j < 512; j++)
        sector[j] = 0;
    Header *h = (Header *)sector;
    h->magic = MAGIC;
    h->version = VERSION;
    h->size = size;
    h->checksum = checksum(pool, size);
    return ata_write(0, sector);
}

void snapshot_init(uint32 sectors)
{
    if (!sectors)
    {
        print("disk: memory-only, nothing is saved\n");
        return;
    }
    has_disk = 1;
    uint32 size;
    if (load(fs_pool(&size), size) == 0)
    {
        print("disk: snapshot loaded\n");
        return;
    }
    fs_init();
    print("disk: no valid snapshot, default tree\n");
    if (snapshot_save() < 0)
        print("error: cannot save to disk\n");
}
