#include "common.h"

/* True while the player's arms are busy: a weapon arm is out (bits 0xC0 of byte 0x174), or the weapon
   key was used again as the last shot ended and the next shot is due (byte 0x177: 1 left arm, 2 right). */
s32 Pl_arm_busy_check(u8 *player) {
    if ((*(s8 *)(player + 0x174) & 0xC0) || *(s8 *)(player + 0x177) != 0) {
        return 1;
    }
    return 0;
}

