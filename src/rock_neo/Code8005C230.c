#include "common.h"

extern s32 D_800989E0;

/* Stores the time (in frames) that the next message prints. */
void func_8005C230(s32 frames) {
    D_800989E0 = frames;
}
