#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[2];
    u8 timer;
} TimedWork;

/* Mode 2 of effect kind 0x86: counts down byte 0xB, then skips ahead two modes. */
void func_80045918(TimedWork *effect) {
    if (--effect->timer == 0) {
        effect->routine += 2;
    }
}
