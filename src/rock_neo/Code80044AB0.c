#include "common.h"

extern void (*D_8008A250[])(void);

/* Entry of effect kind 0x82 (a short animated sprite): runs the routine for the effect's mode (byte 8). */
void func_80044AB0(u8 *effect) {
    D_8008A250[effect[0x8]]();
}
