#include "common.h"

extern s16 D_80098910;
extern s32 D_80098914;

/* Closes the memory card menu: clears its done flag, arg, mode and step. */
void func_800665E8(void) {
    D_80098910 = 0;
    D_80098914 = 0;
}
