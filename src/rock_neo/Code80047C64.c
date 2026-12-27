#include "common.h"

void Effect88_anim_run(void *);

/* Mode 3 of effect kind 0x88: runs the flat sprite animation. */
void Effect88_mode3(void *effect) {
    Effect88_anim_run(effect);
}
