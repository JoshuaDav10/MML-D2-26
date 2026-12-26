#ifndef STAGE_SCREEN_80100524_H
#define STAGE_SCREEN_80100524_H

#include "types.h"
typedef struct { u8 x, y, w, h; u32 *data; } TexRect_80100524;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
} TexSlot_80100524;
typedef struct { u8 b[0x28]; } Panel_80100524;
typedef struct { u8 b[8]; } Part_80100524;

#endif
