#ifndef STAGE_PART_H
#define STAGE_PART_H

#include "types.h"
typedef struct {
    u8 flags, id, kind, mode;
    u8 pad4[8];
    u8 bC, bD, bE, bF;
    u8 pad10[0x28];
    u16 rot[3];
} PartHead;

#endif
