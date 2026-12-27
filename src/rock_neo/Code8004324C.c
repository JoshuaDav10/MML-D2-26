#include "common.h"
#include "rock_neo/player_work.h"

/* True while the player's arms are busy: a weapon arm is out (bits 0xC0 of byte 0x174), or the weapon
   key was used again as the last shot ended and the next shot is due (byte 0x177: 1 left arm, 2 right). */
s32 Pl_arm_busy_check(PLAYER_WORK *player) {
    if (((s8)player->arm_flags & 0xC0) || (s8)player->fire_pending != 0) {
        return 1;
    }
    return 0;
}

