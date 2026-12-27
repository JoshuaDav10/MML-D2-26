#include "common.h"

void Effect_free(void *);

/* Mode 2 of effect kind 0x8A: frees the effect. */
void func_800485C4(void *effect) {
    Effect_free(effect);
}
