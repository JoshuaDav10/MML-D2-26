#include "common.h"

extern s16 D_800BBD94;

/* Returns the frames left on the ward timer: while it runs, hits neither raise the life alarm nor take life. */
s16 func_8005EBC4(void) {
    return D_800BBD94;
}
