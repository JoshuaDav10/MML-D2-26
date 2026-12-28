#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x82: starts an animation at its first frame with a random spin. A non-zero byte
 * 0xC plays sound 0x9B. */
void Effect82_init(u8 *effect) {
    extern u8 Effect82_frame_u_tbl;
    extern u8 Effect82_frame_v_tbl;
    extern u8 Effect82_frame_time_tbl;
    extern u8 Effect82_size_tbl;
    void Sound_call2();
    extern int rand();

    *(u32 *)&((EFFECT82_WORK *)effect)->sprite_texture = 0x3D48002E;
    *(u32 *)&((EFFECT82_WORK *)effect)->sprite_color = 0x2E808080;
    ((EFFECT82_WORK *)effect)->flags |= 0x22;
    ((EFFECT82_WORK *)effect)->sprite_u = Effect82_frame_u_tbl;
    ((EFFECT82_WORK *)effect)->sprite_v = Effect82_frame_v_tbl;
    *(u16 *)&((EFFECT82_WORK *)effect)->sprite_size = Effect82_size_tbl;
    *(s16 *)&((EFFECT82_WORK *)effect)->spin = rand() & 0x3F;
    ((EFFECT82_WORK *)effect)->frame_timer = Effect82_frame_time_tbl;
    ((EFFECT82_WORK *)effect)->step = 0;
    ((EFFECT82_WORK *)effect)->act = 0;
    ((EFFECT82_WORK *)effect)->mode++;
    if (((EFFECT82_WORK *)effect)->sound_on != 0) {
        Sound_call2(0x9B, &((EFFECT82_WORK *)effect)->x);
    }
}

/* Mode 1 of effect kind 0x82: steps the animation and frees the effect after six frames. */
void Effect82_play(EFFECT82_WORK *effect) {
    extern u8 Effect82_frame_u_tbl[];
    extern u8 Effect82_frame_v_tbl[];
    extern u8 Effect82_frame_time_tbl[];
    extern u8 Effect82_size_tbl[];
    void Effect_free();
    s32 unused[2];
    u8 frame;

    effect->act++;
    if (--effect->frame_timer == 0) {
        frame = ++effect->step;
        if (frame >= 6) {
            Effect_free(effect);
        } else {
            effect->frame_timer = Effect82_frame_time_tbl[frame];
            effect->sprite_u = Effect82_frame_u_tbl[frame * 2];
            effect->sprite_v = Effect82_frame_v_tbl[frame * 2];
            effect->sprite_size = Effect82_size_tbl[effect->act];
        }
    }
}

