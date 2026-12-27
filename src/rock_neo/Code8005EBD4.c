#include "common.h"

extern s16 D_800BBD96[];

/* Returns the frames left on the timer during which the sight probes do not notice the player. */
s16 func_8005EBD4(void) {
    return D_800BBD96[0];
}
