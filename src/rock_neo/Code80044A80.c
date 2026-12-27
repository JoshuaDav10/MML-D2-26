#include "common.h"
#include "rock_neo/obj_work.h"

void Effect_free(u8 *);

/* Mode 2 of effect kind 0x81: clears the first byte and frees the effect. */
void Effect81_free(EFFECT_WORK *effect) {
    effect->flags = 0;
    Effect_free(effect);
}
