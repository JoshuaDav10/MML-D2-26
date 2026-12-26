#ifndef STAGE_W4_HOVER_ACTOR_H
#define STAGE_W4_HOVER_ACTOR_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } HoverSVec;
typedef struct { s32 x, y, z, pad; } HoverVec;
typedef struct {
    u8 x;
    u8 z;
    u8 range;
    u8 flags;
    u8 kind;
    u8 pad5[3];
} HoverSpawn;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 sub;
    u8 padA[2];
    s8 type;
    s8 index;
    u8 padE[6];
    HoverSVec pos;
    HoverVec fpos;
    HoverSVec prevPos;
    HoverVec prevFpos;
    HoverVec vel;
    HoverSVec rot;
    HoverSVec prevRot;
    u8 pad64[0x14];
    s32 unk78;
    u8 pad7C[0x10];
    s32 matrix[8];
    HoverSVec home;
    s32 colour;
    u8 padB8[0x14];
    s32 unkCC;
    HoverSpawn *spawns;
    s32 unkD4;
    u8 unkD8;
    u8 unkD9;
    u8 padDA;
    u8 unkDB;
    s16 range;
    u8 padDE[8];
    s16 unkE6;
    s16 unkE8;
} HoverActor;

#endif
