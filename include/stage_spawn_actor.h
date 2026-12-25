#ifndef STAGE_SPAWN_ACTOR_H
#define STAGE_SPAWN_ACTOR_H

#include "stage_actor_update.h"

typedef struct {
    s16 mode;
    u8 pad2[6];
    s16 timer;
    u16 homeAngle;
    ActorVector home;
    u8 pad14[0x20 - 0x14];
    s16 range;
} SpawnState;

typedef struct {
    u8 flags, x1, kind, param;
    u8 pad4[4];
    u8 routine, step, xA, xB, xC, options;
    u8 padE[2];
    void *table;
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 x44, x46, x48;
    u8 pad4A[10];
    s16 speed;
    u16 angle;
    s16 x58;
    u8 pad5A[0x6E - 0x5A];
    s16 x6E;
    u8 pad70[8];
    s32 x78;
    u8 pad7C[0xB0 - 0x7C];
    s16 xB0, xB2;
    u8 padB4[0x158 - 0xB4];
    u32 x158;
    /* The initial word store also clears the high half before setting it. */
    union {
        u32 word;
        struct { u16 low, high; } halves;
    } x15C;
    u8 pad160[0x348 - 0x160];
    SpawnState state;
} SpawnActor;

#endif
