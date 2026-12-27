#include "common.h"

typedef struct { u8 pad0[2]; s16 x2; } OBJ50;   /* or use the real struct once typed */

/* Returns whether a push vector has a Y part. */
s32 Map_push_y_any_check(OBJ50 *push) {
    return push->x2 != 0;
}
