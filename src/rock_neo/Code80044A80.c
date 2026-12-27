#include "common.h"

void Effect_free(u8 *);

/* Mode 2 of effect kind 0x81: clears the first byte and frees the effect. */
void Effect81_free(u8 *effect) {
    effect[0] = 0;
    Effect_free(effect);
}
