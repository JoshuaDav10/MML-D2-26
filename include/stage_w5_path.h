#ifndef STAGE_W5_PATH_H
#define STAGE_W5_PATH_H

#include "types.h"
typedef struct { u16 id; u16 pad2; s16 x; s16 z; } W5Node;
typedef struct {
    u16 flags;
    u16 pad2;
    s16 timer;
    u8 pad6[0x2E];
    u8 *model;
    W5Node *node;
    W5Node *prevNode;
    s16 targetX;
    s16 targetY;
    s16 targetZ;
    u8 pad46[3];
    u8 nodeId;
    s8 dir;
    u8 prevDir;
    u8 pad4C[4];
    u16 blocked;
    s16 cooldown;
} W5Path;

#endif
