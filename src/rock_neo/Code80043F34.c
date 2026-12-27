#include "common.h"

extern void (*Blast_mode_tbl[])(void);

/* Entry of effect kind 0x80 (the blast): runs the routine for the effect's mode (byte 8). */
void Blast_main(u8 *effect) {
    Blast_mode_tbl[effect[0x8]]();
}
