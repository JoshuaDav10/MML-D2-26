#include "common.h"

void Effect_free(void *);

/* Mode 2 of effect kind 0x8A: frees the effect. */
void Effect8A_free(void *effect) {
    Effect_free(effect);
}
