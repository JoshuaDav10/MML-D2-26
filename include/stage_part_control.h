#ifndef STAGE_PART_CONTROL_H
#define STAGE_PART_CONTROL_H

#include "types.h"
/* Sits at actor + 0x440. */
typedef struct {
    u16 flags;
    u8 pad02[0x98 - 2];
    s16 pending;
    s8 anim;
    s8 animFrame;
    s16 effectLevel;
} StagePartControl;

#endif
