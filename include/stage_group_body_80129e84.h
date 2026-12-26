#ifndef STAGE_GROUP_BODY_80129E84_H
#define STAGE_GROUP_BODY_80129E84_H

#include "types.h"
typedef struct { u8 pad0[0xF]; u8 flags; u8 pad10[0xC]; s16 timer; } GroupBody80129E84;
typedef struct { u8 pad0[0xCC]; GroupBody80129E84 body; u8 padEA[0x22]; } GroupView80129E84;

#endif
