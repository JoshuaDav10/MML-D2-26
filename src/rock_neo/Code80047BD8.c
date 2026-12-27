#include "common.h"

void Effect_free(void *);

/* Mode 2 of effect kind 0x88: frees the effect. */
void Effect88_free(void *effect) {
    Effect_free(effect);
}
