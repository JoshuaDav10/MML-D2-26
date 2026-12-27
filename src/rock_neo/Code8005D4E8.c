#include "common.h"

extern s8 D_800BBD84;
extern s8 D_800BBDAB;

/* Sets byte 0xC of the life gauge panel to 0: the extra animated sprite is off. */
void func_8005D4E8(void) { D_800BBD84 = 0; }
