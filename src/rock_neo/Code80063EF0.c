#include "common.h"

extern s32 D_800C3528[12];

/* Empties all four screen effect slots (12 bytes each). */
void func_80063EF0(void) {
    s32 *slot = D_800C3528;
    s32 i = 0;

    do {
        i++;
        slot[0] = 0;
        slot[1] = 0;
        slot[2] = 0;
        slot += 3;
    } while (i < 4);
}
