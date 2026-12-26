#ifndef STAGE_COLOR_FADE_H
#define STAGE_COLOR_FADE_H

#include "types.h"
typedef struct {
    u8 pad0[9];
    u8 state;
    u8 padA[2];
    s8 kind;
    u8 padD[0x18 - 0xD];
    s32 color;
    u8 pad1C[0x24 - 0x1C];
    s16 level;
    u16 step;
} ColorFade;

#endif
