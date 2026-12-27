#include "common.h"

extern s16 D_800BBD96[];

/* Sets the frames of camouflage, during which the sight probes do not notice the player. The sub screen gives 1800
 * for item 0x42. */
void func_8005EBB4(s16 frames) {
    D_800BBD96[0] = frames;
}
