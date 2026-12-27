#include "common.h"

extern s16 D_800BBD96[];

/* Returns the frames of camouflage left, during which the sight probes do not notice the player. */
s16 Pl_camouflage_time_get(void) {
    return D_800BBD96[0];
}
