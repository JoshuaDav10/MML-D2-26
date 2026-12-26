#ifndef STAGE_W6_GUN_H
#define STAGE_W6_GUN_H

#include "types.h"
typedef struct { u8 pad0; u8 step; u8 wait; u8 delay; s16 angle; s16 sweep; } W6Gun105DF4;
typedef struct { s16 x, y, z, w; } W6Muzzle105DF4;

#endif
