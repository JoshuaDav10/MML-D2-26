#include "common.h"

extern void (*D_8008A724[])(void);

/* Entry of effect kind 0x89 (lines thrown off when the player turns in a dash): runs the routine for the effect's
 * mode (byte 8). */
void func_80047D9C(u8 *effect) {
    D_8008A724[effect[0x8]]();
}
