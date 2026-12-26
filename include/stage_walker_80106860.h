#ifndef STAGE_WALKER_80106860_H
#define STAGE_WALKER_80106860_H

#include "types.h"
typedef struct {
    u8 pad0[0x24]; s16 targetX, targetY, targetZ; u8 pad2A[0x51];
    u8 flags; u8 pad7C[3]; u8 point; u8 speed; u8 count;
} Walk_80106860;

#endif
