#include "common.h"

extern u8 Hud_shield_state[];
extern u8 Hud_shield_timer;

/* Drops the life shield when it is fully up: the life gauge changes to red over 28 frames (state 2, then 1).
 * While the shield is down, hits take life. */
void Pl_shield_drop(void)
{
    if (Hud_shield_state[0] == 0) {
        Hud_shield_state[0] = 2;
        Hud_shield_timer = 0x1C;
    }
}
