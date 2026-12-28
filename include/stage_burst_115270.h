#ifndef STAGE_BURST_115270_H
#define STAGE_BURST_115270_H

#include "types.h"
/* Records of the two burst tables of effect kind 0x11: how a piece flies, then its sprite. */
typedef struct { s16 radius; u16 speed_y, gravity, size; s32 sprite_word; u8 sprite_u, sprite_v; u8 padE[2]; } BurstA115270;
typedef struct { s16 radius; u16 speed_y, gravity, size; s32 uv_first, uv_second, uv_rest; } BurstB115270;

#endif
