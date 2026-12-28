#ifndef STAGE_THROWN_OBJECT_H
#define STAGE_THROWN_OBJECT_H

#include "stage_actor_update.h"

typedef struct {
    u16 u, v;
} TextureOffset;

/* Partial layout of an object launched along its facing angle. */
typedef struct {
    u8 flags, x1, x2, kind;
    u8 pad4[0x8 - 0x4];
    u8 routine, x9, step, xB, flight_time, rest_time, xE;
    s8 frame;
    u8 pad10[0x14 - 0x10];
    ActorVector pos;
    ActorFixed fixed;
    ActorVector prevPos;
    ActorFixed prevFixed;
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ, pad52;
    u8 pad54[0x64 - 0x54];
    s16 angle;
    u8 pad66[0x74 - 0x66];
    u8 airborne;
    u8 pad75[0x78 - 0x75];
    s32 body_box;
    s16 solid_touch;
    u8 pad7E[0x88 - 0x7E];
    u32 texture, color;
    s16 drawX, drawY, drawZ;
    u8 u, v;
    u16 radius, x9A;
    s32 launchSpeed, launchLift;
} ThrownObject;

#endif
