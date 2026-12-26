#ifndef STAGE_SCREEN_SETUP_H
#define STAGE_SCREEN_SETUP_H

#include "types.h"
typedef struct {
    u8 x, y, w, h;
    void *data;
} StageTexRect;
typedef struct { u8 pad0[0x28]; } StageScreenEntry;
typedef struct {
    u8 x, y, right, bottom;
    u16 w, h;
    void *data;
    u32 buffer;
    void *table;
} StageTexSlot;
#define STAGE_TEX_SLOT ((StageTexSlot *)0x1F800040)
typedef struct { u8 pad0[8]; } StageScreenPart;

#endif
