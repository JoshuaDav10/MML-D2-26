#ifndef STAGE_NPC_H
#define STAGE_NPC_H

#include "types.h"

/* Talk state kept at 0x348 in actors that can speak to the player. */
typedef struct {
    u16 flags;
    u8 arrivalAction;
    u8 step;
    s16 targetAngle;
    s16 turnRate;
} NpcTalk;

/* Partial layout of an actor that walks a route or stands and talks. */
typedef struct {
    u8 pad0[0x2];
    u8 kind;
    u8 pad3[0x9 - 0x3];
    u8 routine;
    u8 step;
    u8 padB[0xD - 0xB];
    u8 nextRoutine;
    u8 param0, param1;
    u8 pad10[0x44 - 0x10];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x56 - 0x4A];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 targetAngle;
    u8 pad66[0xA7 - 0x66];
    s8 animState;
    u8 padA8[0xAC - 0xA8];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    NpcTalk talk;
    s16 timer;
    u8 pad352[0x35C - 0x352];
    union {                /* 0x35C, as in NPC_WORK of obj_work.h */
        struct {           /* patrol */
            s16 back;      /* on the way back */
            s16 left;      /* frames of the line left */
            s16 x360, x362, x364;
            s16 length;    /* frames of one side */
        } path;
        struct {           /* wander */
            s16 reach_x, reach_z; /* size of the area round the home point */
            s16 x360, x362, x364;
            s16 next_step; /* step after a turn */
        } wander;
    } u;
} StageNpc;

#endif
