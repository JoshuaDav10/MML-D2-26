#include "common.h"

extern s16 D_800BBD94;

/* Returns the frames of invulnerability left: while they run, hits neither drop the life shield nor take life. */
s16 func_8005EBC4(void) {
    return D_800BBD94;
}
