#include "common.h"

extern s16 D_800BBD96[];

/* Starts the timer (frames) during which the sight probes do not notice the player. */
void func_8005EBB4(s16 frames) {
    D_800BBD96[0] = frames;
}
