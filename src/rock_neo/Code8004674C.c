#include "common.h"

void Effect_free(void *);

/* Mode 4 of effect kind 0x87: frees the effect. */
void Pickup_free(void *effect) {
    Effect_free(effect);
}
