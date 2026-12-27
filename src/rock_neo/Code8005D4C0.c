#include "common.h"

extern s8 D_800BBD84;

/* Sets byte 0xC of the life gauge panel to 1: its extra animated sprite shows for one draw.
   Called by stage code every frame it wants it; what the sprite shows is unknown. */
void func_8005D4C0(void) { D_800BBD84 = 1; }
