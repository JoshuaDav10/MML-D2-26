#include "common.h"

extern void (*D_8008A208[])(void);

/* Entry of effect kind 0x80 (the blast): runs the routine for the effect's mode (byte 8). */
void func_80043F34(u8 *effect) {
    D_8008A208[effect[0x8]]();
}
