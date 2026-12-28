#ifndef STAGE_MOJI_FADE_H
#define STAGE_MOJI_FADE_H

#include "types.h"
typedef struct {
    u32 flags;
    u8 pad4[0x3D - 4];
    s8 layer;
    u8 pad3E[0x6C - 0x3E];
    u8* read_ptr;
    u8 pad70[0x7D - 0x70];
    u8 state;
    u8 pad7E[2];
    u32 saved;
    u8 pad84[4];
    u16 x0, y0, x1, y1, x2, y2, x3, y3;
    void* panel[2];
    void* shade[4];
    u8 r, g, b;
} MojiFade;

#endif
