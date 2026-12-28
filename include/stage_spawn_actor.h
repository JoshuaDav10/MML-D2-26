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
    u8 flags, id, kind, variant;
    u8 pad4[4];
    u8 mode, act, step, xB, voice, options;
    u8 padE[2];
    void *examine_box;
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed_x, speed_y, speed_z;
    u8 pad4A[10];
    s16 pitch;
    u16 heading;
    s16 roll;
    u8 pad5A[0x6E - 0x5A];
    s16 life;
    u8 pad70[8];
    s32 body_box;
    u8 pad7C[0xB0 - 0x7C];
    s16 life_max, life_before;
    u8 padB4[0x158 - 0xB4];
    u32 scale_xy;                /* scale_x and scale_y */
    /* The initial word store also clears the high half before setting it. */
    union {
        u32 word;
        struct { u16 scale_z, color; } halves;
    } scale_z_color;
    u8 pad160[0x348 - 0x160];
    SpawnState state;
} SpawnActor;

#endif
