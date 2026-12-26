#ifndef STAGE_GLINT_ORBIT_H
#define STAGE_GLINT_ORBIT_H

#include "types.h"
typedef struct { u16 size; s16 radius; u16 drop; u16 pad6; } GlintOrbit;
typedef struct { u8 pad0[0x14]; s16 x; u8 pad16[2]; s16 z; } GlintCamera;

#endif
