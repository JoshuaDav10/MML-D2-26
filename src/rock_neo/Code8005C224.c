#include "common.h"

extern s32 D_80098AF4;

/* Stores the money amount that the next message prints, adds or takes. */
void func_8005C224(s32 amount) {
    D_80098AF4 = amount;
}
