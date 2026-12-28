#include "common.h"


typedef struct {
    char pad0[8];
    u8 mode;
    char pad9[0x25];
    s16 speed_y;
    char pad30[4];
    u16 pull_y;
} OBJ;

/* Mode 5 of effect kind 0x87 (pickups): sets the velocity and pull at 0x2E and 0x34 (upward Y, 5 a frame)
 * and goes to the next mode. */
void Pickup_taken_start(OBJ *effect) {
    effect->speed_y = -0x28;
    effect->pull_y = 5;
    effect->mode = effect->mode + 1;
}
