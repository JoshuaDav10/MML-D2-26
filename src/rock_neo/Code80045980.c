#include "common.h"

void Effect_free(void *);

/* Mode 4 of effect kind 0x86: frees the effect. */
void func_80045980(void *effect) {
    Effect_free(effect);
}
