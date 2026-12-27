#include "common.h"

extern void (*D_8008A258[])(void);

/* Entry of effect kind 0x83 (the puff): runs the routine for the effect's mode (byte 8). */
void func_80044C58(u8 *effect) {
    D_8008A258[effect[0x8]]();
}
