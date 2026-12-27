#include "common.h"

extern void (*D_8008A76C[])(void);

/* Entry of effect kind 0x8A (a sprite animation): runs the routine for the effect's mode (byte 8). */
void func_80048354(u8 *effect) {
    D_8008A76C[effect[0x8]]();
}
