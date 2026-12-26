#ifndef STAGE_GUNNER_80112B58_H
#define STAGE_GUNNER_80112B58_H

#include "types.h"
#include "stage_actor_update.h"
typedef struct {
    u16 flags;
    s16 x2;
    s16 timer;
    s16 rest;
    s16 x8;
    u8 padA[0x24 - 0xA];
    u8 x24[0x34 - 0x24];
    UpdateActor *base;
    s16 delay;
    s16 gun;
    s16 *pitch;
    s16 leftPitch, rightPitch;
    UpdateActor *hatch;
    u8 pad48[0x50 - 0x48];
    UpdateActor *shot;
    u8 *player;
} GunnerWork_80112B58;

typedef struct {
    u8 flags, x1, kind, level;
    u8 pad4[0xA - 0x4];
    u8 phase, hatchPhase;
    s8 hatchTimer;
    u8 padD;
    u8 xE, options;
    u8 pad10[0x14 - 0x10];
    ActorVector pos;
    ActorFixed fixed;
    u8 pad2C[0x54 - 0x2C];
    ActorVector rot;
    u8 pad5C[0x80 - 0x5C];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action;
    u8 padAD[0x180 - 0xAD];
    ActorVector joints[6];
} GunnerActor_80112B58;

#endif
