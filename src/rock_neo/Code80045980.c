#include "common.h"

void Effect_free(void *);

/* Mode 4 of effect kind 0x86: frees the effect. */
void Debris_free(void *effect) {
    Effect_free(effect);
}
