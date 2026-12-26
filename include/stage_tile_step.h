#ifndef STAGE_TILE_STEP_H
#define STAGE_TILE_STEP_H

#include "types.h"
typedef struct {
    u8 x;
    u8 z;
    u8 flags;
    u8 pad3[5];
} TilePathStep;
typedef struct {
    TilePathStep *table;
    u8 pad4[8];
    u8 dir;
    u8 nextDir;
    u8 step;
    u8 padF[3];
    u16 offset;
    u8 pad14[2];
    s16 x;
    s16 z;
} TileStepPart;

#endif
