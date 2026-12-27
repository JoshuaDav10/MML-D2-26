#include "common.h"

extern void (*Effect81_mode_tbl[])(void);

/* Entry of effect kind 0x81 (a model that grows and darkens): runs the routine for the effect's mode (byte 8). */
void Effect81_main(u8 *effect) {
    Effect81_mode_tbl[effect[0x8]]();
}
