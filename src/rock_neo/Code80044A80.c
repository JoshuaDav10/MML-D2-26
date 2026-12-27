#include "common.h"

void Effect_free(u8 *);

/* Mode 2 of effect kind 0x81: clears the first byte and frees the effect. */
void func_80044A80(u8 *effect) {
    effect[0] = 0;
    Effect_free(effect);
}
