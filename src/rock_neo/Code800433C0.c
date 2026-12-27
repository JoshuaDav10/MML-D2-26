#include "common.h"

extern void (*Weapon0_shot_mode_tbl[])(void);

/* Entry of player shot kind 0x80 (weapon 0): runs the routine for the shot's mode (byte 8). */
void Weapon0_shot_run(u8 *shot) {
    Weapon0_shot_mode_tbl[shot[0x8]]();
}
