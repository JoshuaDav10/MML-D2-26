#include "common.h"

extern void (*D_8008A290[])(void);

/* Entry of effect kind 0x85 (particles): runs the routine for the effect's mode (byte 8). */
void func_80045238(u8 *effect) {
    D_8008A290[effect[0x8]]();
}
