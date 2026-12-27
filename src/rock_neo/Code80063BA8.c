#include "common.h"

extern s32 Talk_work;
extern s32 D_800987B4;
extern s32 D_800987B8;

/* Forgets the message being shown: clears Talk_work and the two words after it. */
void Talk_reset(void) {
    Talk_work = 0;
    D_800987B4 = 0;
    D_800987B8 = 0;
}
