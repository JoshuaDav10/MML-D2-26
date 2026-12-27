#include "common.h"


typedef struct {
    char pad0[8];
    u8 x8;
    char pad9[0x25];
    s16 x2E;
    char pad30[4];
    u16 x34;
} OBJ;

/* Mode 5 of effect kind 0x87 (pickups): sets the velocity and pull at 0x2E and 0x34 (upward Y, 5 a frame)
 * and goes to the next mode. */
void Pickup_taken_start(OBJ *effect) {
    effect->x2E = -0x28;
    effect->x34 = 5;
    effect->x8 = effect->x8 + 1;
}
