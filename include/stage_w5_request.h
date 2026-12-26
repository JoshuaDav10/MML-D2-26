#ifndef STAGE_W5_REQUEST_H
#define STAGE_W5_REQUEST_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } W5Pos;
typedef struct { u8 pad0[0xA]; u8 state; u8 padB[9]; W5Pos pos; } W5Source;
typedef struct { u8 kind; u8 pad1; u8 size; u8 type; u8 pad4[0x34]; W5Pos pos; } W5Request;

#endif
