#include "common.h"

/* Keep these routines in link order. */
/* 3D distance between two s16 points; a second copy of Vec_distance. */
s32 Vec_distance3(s16 *a, s16 *b) {
    extern s32 SquareRoot0();

    return SquareRoot0((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}

