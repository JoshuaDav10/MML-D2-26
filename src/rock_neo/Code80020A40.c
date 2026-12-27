#include "common.h"

extern s32 D_80097C3C;

/* Clears D_80097C3C; the crash screen calls it before its frame loop. What reads the word is unknown. */
void func_80020A40(void) {
    D_80097C3C = 0;
}
