#include "common.h"

extern void (*Debris_mode_tbl[])(void);

/* Entry of effect kind 0x86 (thrown pieces): runs the routine for the effect's mode (byte 8). */
void Debris_main(u8 *effect) {
    Debris_mode_tbl[effect[0x8]]();
}
