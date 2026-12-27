#include "common.h"

extern s16 D_800BBD94;
extern s16 D_800BBD96;

/* Sets the life gauge panel's countdown at 0x1C. While it runs the player takes no life damage
   and is drawn pulsing; the sub screen gives 900 frames for one item. */
void func_8005EBA4(s16 frames) { D_800BBD94 = frames; }
