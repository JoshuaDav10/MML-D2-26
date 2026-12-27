#include "common.h"

extern s32 D_800A396C;
extern s32 D_800A3964;
extern s8 D_800A3962;
extern s8 D_800A3960;
extern s32 D_800A39B4;
extern s8 D_800A3959;

/* Drops any camera move, aiming view or lock at once: distance 0x200, pitch 0x30, height 0x96. The
   target and angle stay. The player code calls it when a hit makes the player flinch or fall. */
void func_800395E8(void) {
    D_800A396C = 0x30;
    D_800A3964 = 0x200;
    D_800A3962 = -1;
    D_800A3960 = 0;
    D_800A39B4 = 0x96;
    D_800A3959 = 0;
}
