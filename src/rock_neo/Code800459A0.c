#include "common.h"


typedef struct {
    u8 _0[0x8];
    u8 x8;
    u8 _9[0x2E - 0x9];
    s16 x2E;
    u8 _30[0x34 - 0x30];
    s16 x34;
} OBJ;

/* Mode 5 of effect kind 0x86: sets the velocity and pull at 0x2E and 0x34 (upward Y, 5 a frame) and goes
 * to the next mode. */
void Debris_vanish_start(OBJ *effect) {
    effect->x2E = -0x28;
    effect->x34 = 5;
    effect->x8 = effect->x8 + 1;
}
