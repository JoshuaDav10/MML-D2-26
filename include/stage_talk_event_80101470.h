#ifndef STAGE_TALK_EVENT_80101470_H
#define STAGE_TALK_EVENT_80101470_H

#include "types.h"
#include "stage_actor_update.h"
typedef struct {
    u8 opcode;
    u8 pad1[3];
    void (*run)(void *);
} SceneStep_80101470;

typedef struct {
    u8 active;
    u8 pad1[0x5 - 0x1];
    u8 step;
    u8 pad6[0xA - 0x6];
    u8 speaker, flags;
    u8 padC[0x24 - 0xC];
    UpdateActor *left, *right;
    u8 pad2C[0xA4 - 0x2C];
    SceneStep_80101470 *script;
} TalkEvent_80101470;

#endif
