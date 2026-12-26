#ifndef STAGE_POS_1045F8_H
#define STAGE_POS_1045F8_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Vec16_1045F8;
typedef struct { s32 x, y, z, pad; } Vec32_1045F8;
typedef struct {
    u8 pad0[8];
    s32 x, y;
    s16 size, maxSize;
} Slot_1045F8;
typedef struct {
    u8 pad0[6];
    s16 color;
} Part_1045F8;
typedef struct {
    u16 flags, pad2;
    s32 unk4, unk8;
    s16 unkC;
    u8 unkE, unkF;
    Slot_1045F8 slots[2];
    u8 unk38[0x28];
    void *motion;
    s32 unk64;
    Slot_1045F8 moreSlots[2];
    u8 pad90[8];
    s32 unk98, unk9C;
    s16 unkA0, unkA2;
    s32 unkA4, padA8, unkAC, padB0, unkB4;
    u8 padB8[0x14];
    s32 unkCC;
    u8 *shadow;
    s32 padD4;
    s16 unkD8, unkDA, unkDC, padDE;
    u8 *table;
    s32 unkE4, unkE8;
} Work_1045F8;
typedef struct {
    u8 flags, unk1, moveSet, kind, unk4, pad5, unk6, pad7;
    u8 state, routine;
    u8 stage, step;
    s8 message;
    u8 unkD, unkE, padF;
    s32 unk10;
    Vec16_1045F8 pos;
    Vec32_1045F8 fixed;
    u8 pad2C[0x18];
    s32 unk44, unk48;
    u8 pad4C[8];
    Vec16_1045F8 angle;
    u8 pad5C[8];
    s32 unk64;
    u8 pad68[6];
    s16 life;
    u8 pad70[8];
    u8 *unk78;
    u8 pad7C[0xA4 - 0x7C];
    u8 frame;
    u8 padA5[7];
    u8 action;
    u8 padAD[3];
    s16 unkB0, unkB2;
    u8 padB4[0x158 - 0xB4];
    s32 unk158;
    s32 unk15C;
    u8 pad160[0x20];
    Part_1045F8 parts[9];
    u8 pad1C8[0x380 - 0x1C8];
    Work_1045F8 work;
} Actor_1045F8;

#endif
