#ifndef STAGE_SHELL_80111788_H
#define STAGE_SHELL_80111788_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Short_80111788;
typedef struct { s32 x, y, z, pad; } Long_80111788;
typedef struct {
    u8 pad00[0x14];
    Short_80111788 pos;
    Long_80111788 fixed;
    Short_80111788 prevPos;
    Long_80111788 prevFixed;
} Actor_80111788;

#endif
