#include "common.h"
#include "rock_neo/obj_work.h"

/* Keep these routines in link order. */
/* Effect 0x85, mode 5, where variant 1 starts: next picture of a short run of three (texture u, v from the table by
   mode), with sound 0x121 at its position. */
void Effect85_frame1(EFFECT_WORK *effect) {
    typedef struct { u16 u, v; } Frame_8004559C;
    extern Frame_8004559C Effect85_frame_uv_tbl[];
    void Sound_call2();

    effect->sprite_u = Effect85_frame_uv_tbl[effect->mode - 5].u;
    effect->sprite_v = Effect85_frame_uv_tbl[effect->mode - 5].v;
    effect->mode++;
    Sound_call2(0x121, &effect->x);
}

/* Effect 0x85, mode 6: second of the three pictures of variant 1. */
void Effect85_frame2(EFFECT_WORK *effect) {
    typedef struct { u16 u, v; } Frame_80045608;
    extern Frame_80045608 Effect85_frame_uv_tbl[];

    effect->sprite_u = Effect85_frame_uv_tbl[effect->mode - 5].u;
    effect->sprite_v = Effect85_frame_uv_tbl[effect->mode - 5].v;
    effect->mode++;
}

/* Effect 0x85, mode 7: third picture of variant 1, then mode 4, which frees the effect. */
void Effect85_frame3(EFFECT_WORK *effect) {
    typedef struct { u16 u, v; } Frame_80045650;
    extern Frame_80045650 Effect85_frame_uv_tbl[];

    effect->sprite_u = Effect85_frame_uv_tbl[effect->mode - 5].u;
    effect->sprite_v = Effect85_frame_uv_tbl[effect->mode - 5].v;
    effect->mode = 4;
}

