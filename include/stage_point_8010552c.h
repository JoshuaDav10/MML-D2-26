#ifndef STAGE_POINT_8010552C_H
#define STAGE_POINT_8010552C_H

#include "types.h"
typedef struct { u16 x, y, z, pad; } Point_8010552C;
typedef struct { u8 pad0[0x180]; Point_8010552C point[1]; } Part_8010552C;

#endif
