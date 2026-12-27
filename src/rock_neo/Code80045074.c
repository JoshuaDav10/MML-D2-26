#include "common.h"

extern void (*D_8008A288[])(void);

/* Entry of effect kind 0x84 (a sparkle): runs the routine for the effect's mode (byte 8). */
void func_80045074(u8 *effect) {
    D_8008A288[effect[0x8]]();
}
