#include "common.h"

extern s16 Pl_camouflage_timer[];

/* Sets the frames of camouflage, during which the sight probes do not notice the player. The sub screen gives 1800
 * for item 0x42. */
void Pl_camouflage_time_set(s16 frames) {
    Pl_camouflage_timer[0] = frames;
}
