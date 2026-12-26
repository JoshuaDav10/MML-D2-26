#include "common.h"

/* Keep these routines in link order. */
/* Distance between two points. */
s32 func_80047BF8(s16 *a, s16 *b) {
    extern s32 SquareRoot0();

    return SquareRoot0((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}

