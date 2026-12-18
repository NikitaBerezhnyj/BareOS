#ifndef ATA_H
#define ATA_H

#include "types.h"

uint32 ata_init();
int ata_read(uint32 lba, uint8 *buf);
int ata_write(uint32 lba, const uint8 *buf);

#endif
