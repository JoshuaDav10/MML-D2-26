#include "common.h"

extern void (*Hud_life_mode_tbl[])(void);

/* Runs the life panel of the status display: the routine for its mode (byte 4). */
void Hud_life_run(u8 *panel) {
    Hud_life_mode_tbl[panel[0x4]]();
}
