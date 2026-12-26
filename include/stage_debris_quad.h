#ifndef STAGE_DEBRIS_QUAD_H
#define STAGE_DEBRIS_QUAD_H

#include "types.h"
typedef struct { s16 pos[4]; s16 vel[4]; u8 tile; u8 shade; u8 pad12[2]; } DebrisQuad;
typedef struct { DebrisQuad *quads; s32 count; } DebrisList;
typedef struct { u8 u, v, w, h; } DebrisTile;

#endif
