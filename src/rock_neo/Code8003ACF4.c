#include "common.h"

extern s32 D_8015C008[];

/* Stores a model address straight into a map block. Nothing found calls it. */
void func_8003ACF4(s32 block, s32 model) {
    D_8015C008[block * 3] = model;
}
