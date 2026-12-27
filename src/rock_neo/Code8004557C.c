#include "common.h"

void Effect_free(u8 *);

/* Mode 4 of effect kind 0x85: frees the effect. */
void Effect85_free(u8 *effect) {
    Effect_free(effect);
}
