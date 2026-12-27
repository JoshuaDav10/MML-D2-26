#include "common.h"

extern void (*Effect84_mode_tbl[])(void);

/* Entry of effect kind 0x84 (a sparkle): runs the routine for the effect's mode (byte 8). */
void Effect84_main(u8 *effect) {
    Effect84_mode_tbl[effect[0x8]]();
}
