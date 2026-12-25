#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[2];
    u8 timer;
} TimedWork;

void func_80045918(TimedWork *work) {
    if (--work->timer == 0) {
        work->routine += 2;
    }
}
