#ifndef STAGE_SCENE_PROP_H
#define STAGE_SCENE_PROP_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    s32 unk8;
    s16 unkC;
    u8 padE;
    u8 unkF;
    u8 pad10[4];
    s16 x, y, z;
    u8 pad1A[2];
    s32 fx, fy, fz;
    u8 pad28[0x1C];
    s32 unk44;
    s32 unk48;
} SceneProp;

#endif
