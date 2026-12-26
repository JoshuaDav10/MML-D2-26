#ifndef STAGE_GUARD_STATE_H
#define STAGE_GUARD_STATE_H

#include "types.h"
typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 pad02;
    /* 0x04 */ u16 timer;
    /* 0x06 */ u8 pad06[0x30];
    /* 0x36 */ s16 reload;
    /* 0x38 */ u8 pad38[0xC];
    /* 0x44 */ s16 turn;
    /* 0x46 */ u16 pad46;
    /* 0x48 */ s32 hit;
} GuardState;

#endif
