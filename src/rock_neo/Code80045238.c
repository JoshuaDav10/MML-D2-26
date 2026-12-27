#include "common.h"

extern void (*Effect85_mode_tbl[])(void);

/* Entry of effect kind 0x85 (particles): runs the routine for the effect's mode (byte 8). */
void Effect85_main(u8 *effect) {
    Effect85_mode_tbl[effect[0x8]]();
}
