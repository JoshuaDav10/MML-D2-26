#ifndef STAGE_CLOUD_8010E514_H
#define STAGE_CLOUD_8010E514_H

#include "types.h"
typedef struct { u16 x, y, z; s16 size; } Offset_8010E514;
typedef struct { s16 x, y, z, w; } Point_8010E514;
typedef struct { s32 value; s32 pad; } Trail_8010E514;
typedef struct { u8 pad0[0x20]; Point_8010E514 points[0x16]; Trail_8010E514 trails[12]; } Cloud_8010E514;

#endif
