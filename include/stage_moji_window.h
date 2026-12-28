#ifndef STAGE_MOJI_WINDOW_H
#define STAGE_MOJI_WINDOW_H

#include "types.h"
typedef struct {
    u32 flags;
    u8 pad4[0xA - 4];
    s16 y;
    u8 padC[0x6C - 0xC];
    u8* read_ptr;
    u8 pad70[0x7D - 0x70];
    u8 state;
    u8 cols;
    u8 rows;
    u32 saved;
    u8 pad84;
    u8 speed;
    u8 pad86[2];
    u16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 pad98[0xB4 - 0x98];
    u16 marginX;
    u16 marginY;
} MojiWindow;

#endif
