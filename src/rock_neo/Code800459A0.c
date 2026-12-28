#include "common.h"


typedef struct {
    u8 _0[0x8];
    u8 mode;
    u8 _9[0x2E - 0x9];
    s16 speed_y;
    u8 _30[0x34 - 0x30];
    s16 pull_y;
} OBJ;

/* Mode 5 of effect kind 0x86: sets the velocity and pull at 0x2E and 0x34 (upward Y, 5 a frame) and goes
 * to the next mode. */
void Debris_vanish_start(OBJ *effect) {
    effect->speed_y = -0x28;
    effect->pull_y = 5;
    effect->mode = effect->mode + 1;
}
