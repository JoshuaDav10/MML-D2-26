#include "common.h"

extern void (*Effect8A_mode_tbl[])(void);

/* Entry of effect kind 0x8A (a sprite animation): runs the routine for the effect's mode (byte 8). */
void Effect8A_main(u8 *effect) {
    Effect8A_mode_tbl[effect[0x8]]();
}
