#include "common.h"

/* Keep these routines in link order. */
/* Adds amount to the player's money (kept in tens, at most 999999), or spends it when amount is not positive. What
 * is spent is also totalled in one of two counters picked by which; only ST06 passes 1. A non-zero keep does
 * nothing at all. */
void func_80043294(s32 amount, s32 keep, s32 which) {
    typedef struct { u8 pad[0x1C]; u32 money; s32 spent20; s32 spent24; } Game_80043294;
    extern Game_80043294 Game_work;

    if (keep == 0) {
        if (amount > 0) {
            Game_work.money += amount;
            if (Game_work.money > 999999) {
                Game_work.money = 999999;
            }
        } else {
            Game_work.money += amount;
            if (Game_work.money > 999999) {
                Game_work.money = 0;
            }
            if (which != 0) {
                Game_work.spent24 -= amount;
            } else {
                Game_work.spent20 -= amount;
            }
        }
    }
}

/* Adds amount (negative is damage) to a player's life, capped at the maximum. Damage to player 0 is also
 * totalled in Game_work. */
void func_80043340(s32 amount, s32 player) {
    typedef struct { u8 pad0[0x6E]; s16 life; u8 pad70[0x40]; s16 maxLife; u8 padB2[0x5F4 - 0xB2]; } Player_80043340;
    typedef struct { u8 pad[0x4C]; s32 damage; } Game_80043340;
    extern Player_80043340 Player_work[];
    extern Game_80043340 Game_work;
    Player_80043340 *pl = &Player_work[player];

    pl->life += amount;
    if (pl->life > pl->maxLife) {
        pl->life = pl->maxLife;
    }
    if (amount < 0 && player == 0) {
        Game_work.damage -= amount;
    }
}

