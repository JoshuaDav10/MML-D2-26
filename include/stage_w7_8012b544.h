#ifndef STAGE_W7_8012B544_H
#define STAGE_W7_8012B544_H

#include "types.h"
typedef struct { s16 x; s16 z; u8 kind; u8 still; } Spot8012B544;
typedef struct { s16 x; s16 z; } Point8012B544;
typedef struct { Spot8012B544 *spots; u8 pad4[0x34 - 4]; } SpotSet8012B544;
typedef struct { Point8012B544 *points; u8 pad4[0x34 - 4]; } PointSet8012B544;

#endif
