#ifndef STAGE_PROP_PAIR_801113A4_H
#define STAGE_PROP_PAIR_801113A4_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Vec16_801113A4;
typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_801113A4;
typedef struct { u8 area, room; Prop_801113A4 *props; } PropList_801113A4;
typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_801113A4;
typedef struct {
    u8 kind, x1, routine, stage;
    u8 pad4[8];
    s8 side;
    u8 group;
    u8 padE[0xA];
    s32 matrix[5];
    s32 *model;
    s32 image;
    u8 pad34[4];
    s16 x, y, z, pad3E;
    u8 pad40[4];
    s32 cell;
} Object_801113A4;
typedef struct { s32 value; s32 pad[2]; } SlotEntry_801113A4;
typedef struct { u8 value; } Count_801113A4;
typedef struct { s16 x, z; } Offset_801113A4;

#endif
