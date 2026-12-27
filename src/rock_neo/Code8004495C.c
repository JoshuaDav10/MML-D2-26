#include "common.h"

extern void (*D_8008A220[])(void);

/* Entry of effect kind 0x81 (a model that shrinks and fades): runs the routine for the effect's mode (byte 8). */
void func_8004495C(u8 *effect) {
    D_8008A220[effect[0x8]]();
}
