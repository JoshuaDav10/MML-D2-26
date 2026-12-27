#include "common.h"
#include "auto_draft.h"

extern M2C_UNK Game_work;

/* Returns -1 when the player has less money than the price, else 0. The price is passed negated, as it is to
 * Game_money_add. */
s32 Game_money_short_check(s32 cost) {
    return -((u32) M2C_FIELD(&Game_work, u32 *, 0x1C) < (u32) -cost);
}

