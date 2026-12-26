#ifndef STAGE_BOLT_80106428_H
#define STAGE_BOLT_80106428_H

#include "types.h"
typedef struct {
    s16 x, y, z, pad;
} Aim_80106428;
typedef struct {
    Aim_80106428 aim;
    s32 hit;
} Body_80106428;
typedef struct {
    u8 pad000[0x348];
    Body_80106428 body;
} Actor_80106428;

#endif
