#ifndef STAGE_ST1D_BOSS_H
#define STAGE_ST1D_BOSS_H

#include "types.h"
typedef struct {
    u8 flags, x1, kind, pad3[5];
    u8 routine, pad9, padA[2], xC;
    s8 xD, xE;
    u8 padF[0x44 - 0xF];
    s16 x44; u8 pad46[0x56 - 0x46];
    u16 x56; u8 pad58[0x64 - 0x58];
    s16 x64; u8 pad66[0x6E - 0x66];
    s16 x6E; u8 pad70[3], x73, pad74[4];
    s32 x78; u8 pad7C[0xB0 - 0x7C];
    s16 xB0, xB2; u8 padB4[0x422 - 0xB4];
    s16 x422; u8 pad424[0x42A - 0x424];
    s16 x42A, x42C, x42E; u8 pad430[8];
    u8 x438, x439, x43A, x43B, x43C;
} BossActor;

#endif
