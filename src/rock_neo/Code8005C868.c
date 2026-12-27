#include "common.h"

extern void (*Hud_weapon_mode_tbl[])(void);

/* Runs the weapon panel of the status display: the routine for its mode (byte 4). */
void Hud_weapon_run(u8 *panel) {
    Hud_weapon_mode_tbl[panel[0x4]]();
}
