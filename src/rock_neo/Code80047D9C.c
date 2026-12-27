#include "common.h"

extern void (*Pl_dash_lines_mode_tbl[])(void);

/* Entry of effect kind 0x89 (lines thrown off when the player turns in a dash): runs the routine for the effect's
 * mode (byte 8). */
void Pl_dash_lines_main(u8 *effect) {
    Pl_dash_lines_mode_tbl[effect[0x8]]();
}
