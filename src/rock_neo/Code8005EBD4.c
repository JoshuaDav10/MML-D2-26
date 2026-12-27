#include "common.h"

extern s16 Pl_camouflage_timer[];

/* Returns the frames of camouflage left, during which the sight probes do not notice the player. */
s16 Pl_camouflage_time_get(void) {
    return Pl_camouflage_timer[0];
}
