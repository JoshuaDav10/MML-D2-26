#include "common.h"
#include "rock_neo/obj_work.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x8A: sets up a sprite animation. A non-zero variant (byte 3) uses the second
 * frame table. */
void Effect8A_init(EFFECT_WORK *arg) {
    typedef struct { u16 u; u16 v; u8 hold; u8 pad; } Frame_80048390;
    extern Frame_80048390 Effect8A_frame_tbl[];
    extern Frame_80048390 Effect8A_grow_frame_tbl[];
    EFFECT_WORK *effect = arg;

    effect->sprite_size = 0x20;
    *(s8 *)&effect->xC = -0x80;
    effect->sprite_texture = 0x3D48002C;
    effect->sprite_color = 0x2EC06060;
    effect->xD = 0;
    effect->flags |= 0x22;
    if (effect->variant != 0) {
        effect->xE = Effect8A_grow_frame_tbl[0].hold;
        effect->sprite_u = Effect8A_grow_frame_tbl[(s8)effect->xD].u;
        effect->sprite_v = Effect8A_grow_frame_tbl[(s8)effect->xD].v;
    } else {
        effect->xE = Effect8A_frame_tbl[0].hold;
        effect->sprite_u = Effect8A_frame_tbl[(s8)effect->xD].u;
        effect->sprite_v = Effect8A_frame_tbl[(s8)effect->xD].v;
    }
    effect->mode = 1;
    effect->xB = 0;
}

/* Mode 1 of effect kind 0x8A: steps the animation (a non-zero variant also grows by 8 a frame of
 * animation). A hold of 0x80 goes to mode 2, which frees the effect. */
void Effect8A_play(EFFECT_WORK *arg) {
    typedef struct { u16 u; u16 v; u8 hold; u8 pad; } Frame_80048484;
    extern Frame_80048484 Effect8A_frame_tbl[];
    extern Frame_80048484 Effect8A_grow_frame_tbl[];
    EFFECT_WORK *effect = arg;

    if (--*(s8 *)&effect->xE == 0) {
        if (effect->variant != 0) {
            effect->sprite_size += 8;
            effect->xD++;
            effect->xE = Effect8A_grow_frame_tbl[(s8)effect->xD].hold;
            effect->sprite_u = Effect8A_grow_frame_tbl[(s8)effect->xD].u;
            effect->sprite_v = Effect8A_grow_frame_tbl[(s8)effect->xD].v;
        } else {
            effect->xD++;
            effect->xE = Effect8A_frame_tbl[(s8)effect->xD].hold;
            effect->sprite_u = Effect8A_frame_tbl[(s8)effect->xD].u;
            effect->sprite_v = Effect8A_frame_tbl[(s8)effect->xD].v;
        }
    }
    if (effect->xE == 0x80) {
        effect->mode = 2;
    }
}

