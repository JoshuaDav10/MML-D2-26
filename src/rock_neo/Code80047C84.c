#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 Effect88_frame_tbl;
extern u8 Effect88_frame_size_tbl;
extern u8 Effect88_frame_hold_tbl;
extern u8 Effect88_frame_u_tbl;
extern u8 Effect88_frame_v_tbl;

/* Starts the flat sprite animation of effect kind 0x88: first row of its frame table. */
void Effect88_anim_init(EFFECT88_ANIM_WORK *effect) {
    effect->act = 0;
    effect->step = (u8) Effect88_frame_hold_tbl;
    *(u32 *)&effect->sprite_texture = (s32) Effect88_frame_tbl;
    effect->sprite_u = (u8) Effect88_frame_u_tbl;
    effect->sprite_v = (u8) Effect88_frame_v_tbl;
    effect->sprite_size = (s16) Effect88_frame_size_tbl;
}

/* Steps the flat sprite animation of effect kind 0x88 and frees the effect at the row with no hold time. */
void Effect88_anim_run(EFFECT88_ANIM_WORK *effect) {
    void Effect_free();
    u8 frame;

    if (--effect->step == 0) {
        frame = ++effect->act;
        if ((effect->step = *(u8 *)((s32)&Effect88_frame_hold_tbl + frame * 8)) == 0) {
            Effect_free(effect);
        } else {
            effect->sprite_texture = *(s32 *)((s32)&Effect88_frame_tbl + frame * 8);
            effect->sprite_u = *(u8 *)((s32)&Effect88_frame_u_tbl + frame * 8);
            effect->sprite_v = *(u8 *)((s32)&Effect88_frame_v_tbl + frame * 8);
            effect->sprite_size = *(u8 *)((s32)&Effect88_frame_size_tbl + frame * 8);
        }
    }
}

