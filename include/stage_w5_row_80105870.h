#ifndef STAGE_W5_ROW_80105870_H
#define STAGE_W5_ROW_80105870_H

#include "types.h"
typedef struct { u8 a, b; } Saved_80105870;
typedef struct {
    u8 flags; u8 pad1; u8 kind; u8 pad3[5]; u8 state; u8 step; s16 timer; u8 padC; s8 slot; u8 padE[2];
    s32 script; u8 pad14[2]; s16 y; u8 pad18[8]; s32 fy; u8 pad24[0x30]; s16 rx; u8 pad56[2]; s16 rz; u8 pad5a[0xA];
    s32 speed; u8 pad68[6]; s16 w6e; u8 pad70[8]; u8 *anim; u8 pad7c[0x34]; s16 wb0, wb2; u8 padb4[0xA4];
    s32 size; s32 size2; u8 pad160[0x1E8]; s16 sound; u8 pad34a[2]; s32 x34c, x350; u8 pad354[8]; s32 x35c, x360;
    u8 pad364[0x18]; s32 x37c, x380, x384; u8 pad388[4]; s16 drop;
} Actor_80105870;

#endif
