#ifndef SNAPSHOT_H
#define SNAPSHOT_H

#include "types.h"

void snapshot_init(uint32 sectors);
int snapshot_save(void);

#endif
