#ifndef STAGE_LANDING_EFFECT_H
#define STAGE_LANDING_EFFECT_H

#include "types.h"

typedef struct {
    u32 w[13];
} SpriteWords;

/* The puff of dust an object leaves where it lands. */
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0x10];
    SpriteWords sprite;
} LandingEffect;

/* An absolute value written with ?: on purpose. The compiler then carries the
   comparison or shift that follows into each arm, as the original code has it.
   __builtin_abs gives one branch over a negate instead. */
#define ABS_BY_SIGN(x) ((x) < 0 ? -(x) : (x))

#endif
