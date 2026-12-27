#include "common.h"

extern void (*D_8008A708[])(void);

/* Entry of effect kind 0x88 (an explosion): runs the routine for the effect's mode (byte 8). */
void func_80047318(u8 *effect) {
    D_8008A708[effect[0x8]]();
}
