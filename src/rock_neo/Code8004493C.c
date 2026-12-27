#include "common.h"

void Effect_free(u8 *);

/* Mode 2 of effect kind 0x80: frees the effect. */
void func_8004493C(u8 *effect) {
    Effect_free(effect);
}
