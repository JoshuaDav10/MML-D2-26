#ifndef STAGE_SHIELD_8010896C_H
#define STAGE_SHIELD_8010896C_H

#include "types.h"
#include "stage_actor_update.h"
typedef struct { u8 data[0x38]; } Kind_8010896C;
typedef struct { s16 value; u8 pad2[0x36]; } Size_8010896C;
typedef struct {
    s16 pos[4];
    u8 pad8[4];
    void *move;
    void *anim;
    u8 flags;
    u8 count;
} Work_8010896C;
typedef struct { u8 pad0[0x14]; ActorVector pos; } Target_8010896C;

#endif
