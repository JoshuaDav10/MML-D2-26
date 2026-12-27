#include "common.h"

extern void (*Puff_mode_tbl[])(void);

/* Entry of effect kind 0x83 (the puff): runs the routine for the effect's mode (byte 8). */
void Puff_main(u8 *effect) {
    Puff_mode_tbl[effect[0x8]]();
}
