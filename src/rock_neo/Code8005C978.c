#include "common.h"

extern void (*Hud_bar_mode_tbl[])(void);

/* Runs one of the three owned life bar panels: the routine for its mode (byte 4). */
void Hud_bar_run(u8 *panel) {
    Hud_bar_mode_tbl[panel[0x4]]();
}
