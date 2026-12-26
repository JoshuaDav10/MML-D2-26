#ifndef STAGE_SPINNER_8010F618_H
#define STAGE_SPINNER_8010F618_H

#include "types.h"
typedef struct {
    u8 pad00[8];
    s16 spin;
    s16 timer;
} Spin_8010F618;
typedef struct {
    u8 flags;
    u8 pad001[9];
    u8 step;
    u8 pad00B[2];
    s8 state;
    u8 pad00E[6];
    s16 height;
    u8 pad016[0x44 - 0x16];
    s16 speed;
    u8 pad046[0x56 - 0x46];
    u16 angle;
    u8 pad058[0xAC - 0x58];
    u8 action;
    u8 pad0AD[0x328 - 0xAD];
    Spin_8010F618 body;
    u8 pad334[0x365 - 0x334];
    u8 turning;
} Actor_8010F618;

#endif
