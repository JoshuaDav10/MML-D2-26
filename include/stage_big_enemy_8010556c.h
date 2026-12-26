#ifndef STAGE_BIG_ENEMY_8010556C_H
#define STAGE_BIG_ENEMY_8010556C_H

#include "types.h"
typedef struct {
    u8 pad0[0x6E];
    s16 health;
    u8 pad70[0x40];
    s16 healthShown;
    s16 healthMax;
    u8 padB4[0xD2];
    struct { s16 color; s16 pad[3]; } shade[8];
    u8 padC6[0x192];
    s16 armor;
    s16 armorMax;
} BigEnemy_8010556C;

#endif
