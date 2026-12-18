#include "../include/ata.h"
#include "../include/system.h"

#define DATA 0x1F0
#define COUNT 0x1F2
#define LBA_LOW 0x1F3
#define LBA_MID 0x1F4
#define LBA_HIGH 0x1F5
#define DRIVE 0x1F6
#define STATUS 0x1F7
#define COMMAND 0x1F7

#define ERR 0x01
#define DRQ 0x08
#define DF 0x20
#define BSY 0x80

static int wait_ready(uint8 want_drq)
{
    for (int i = 0; i < 1000000; i++)
    {
        uint8 s = inportb(STATUS);
        if (s == 0xFF)
            return -1;
        if (s & (ERR | DF))
            return -1;
        if (!(s & BSY) && (!want_drq || (s & DRQ)))
            return 0;
    }
    return -1;
}

static void select_sector(uint32 lba)
{
    outportb(DRIVE, 0xF0 | ((lba >> 24) & 0x0F));
    for (int i = 0; i < 4; i++)
        inportb(STATUS);
    outportb(COUNT, 1);
    outportb(LBA_LOW, lba & 0xFF);
    outportb(LBA_MID, (lba >> 8) & 0xFF);
    outportb(LBA_HIGH, (lba >> 16) & 0xFF);
}

uint32 ata_init()
{
    outportb(DRIVE, 0xF0);
    for (int i = 0; i < 4; i++)
        inportb(STATUS);
    if (inportb(STATUS) == 0 || inportb(STATUS) == 0xFF)
        return 0;
    outportb(COUNT, 0);
    outportb(LBA_LOW, 0);
    outportb(LBA_MID, 0);
    outportb(LBA_HIGH, 0);
    outportb(COMMAND, 0xEC);
    if (inportb(STATUS) == 0)
        return 0;
    if (wait_ready(1) < 0 || inportb(LBA_MID) || inportb(LBA_HIGH))
        return 0;
    uint16 id[256];
    for (int i = 0; i < 256; i++)
        id[i] = inportw(DATA);
    return ((uint32)id[61] << 16) | id[60];
}

int ata_read(uint32 lba, uint8 *buf)
{
    select_sector(lba);
    outportb(COMMAND, 0x20);
    if (wait_ready(1) < 0)
        return -1;
    uint16 *w = (uint16 *)buf;
    for (int i = 0; i < 256; i++)
        w[i] = inportw(DATA);
    return 0;
}

int ata_write(uint32 lba, const uint8 *buf)
{
    select_sector(lba);
    outportb(COMMAND, 0x30);
    if (wait_ready(1) < 0)
        return -1;
    const uint16 *w = (const uint16 *)buf;
    for (int i = 0; i < 256; i++)
        outportw(DATA, w[i]);
    outportb(COMMAND, 0xE7);
    return wait_ready(0);
}
