#include "common.h"

void Effect_free(void *);

/* Mode 2 of effect kind 0x88: frees the effect. */
void func_80047BD8(void *effect) {
    Effect_free(effect);
}
