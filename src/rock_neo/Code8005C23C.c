#include "common.h"

extern s32 D_800989EC[];

/* Stores the two-digit number that the next message prints. */
void func_8005C23C(s32 count) {
    D_800989EC[0] = count;
}
