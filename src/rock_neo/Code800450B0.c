#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x84 (a sparkle): first frame and random spin. The scale comes from byte 0xC in
 * sixteenths; variant 0 sets it to 12. */
void Effect84_init(u8 *effect) {
    extern u8 Effect84_frame_u_tbl;
    extern u8 Effect84_frame_v_tbl;
    extern u8 Effect84_frame_time_tbl;
    extern u8 Effect84_size_tbl;
    extern int rand();

    *(u32 *)&((EFFECT84_WORK *)effect)->sprite_texture = 0x3D48002E;
    *(u32 *)&((EFFECT84_WORK *)effect)->sprite_color = 0x2E208080;
    ((EFFECT84_WORK *)effect)->flags |= 0x22;
    ((EFFECT84_WORK *)effect)->sprite_u = Effect84_frame_u_tbl;
    ((EFFECT84_WORK *)effect)->sprite_v = Effect84_frame_v_tbl;
    if (((EFFECT84_WORK *)effect)->variant == 0) {
        ((EFFECT84_WORK *)effect)->size_scale = 0xC;
    }
    *(u16 *)&((EFFECT84_WORK *)effect)->sprite_size = (Effect84_size_tbl * ((EFFECT84_WORK *)effect)->size_scale) >> 4;
    *(s16 *)&((EFFECT84_WORK *)effect)->spin = rand() & 0x3F;
    ((EFFECT84_WORK *)effect)->frame_timer = Effect84_frame_time_tbl;
    ((EFFECT84_WORK *)effect)->step = 0;
    ((EFFECT84_WORK *)effect)->act = 0;
    ((EFFECT84_WORK *)effect)->mode++;
}

/* Mode 1 of effect kind 0x84: steps the sparkle and frees it after six frames. */
void Effect84_play(EFFECT84_WORK *effect) {
    extern u8 Effect84_frame_u_tbl[];
    extern u8 Effect84_frame_v_tbl[];
    extern u8 Effect84_frame_time_tbl[];
    extern u8 Effect84_size_tbl[];
    void Effect_free();
    s32 unused[2];
    u8 frame;

    effect->act++;
    if (--effect->frame_timer == 0) {
        frame = ++effect->step;
        if (frame >= 6) {
            Effect_free(effect);
        } else {
            effect->frame_timer = Effect84_frame_time_tbl[frame];
            effect->sprite_u = Effect84_frame_u_tbl[frame * 2];
            effect->sprite_v = Effect84_frame_v_tbl[frame * 2];
            effect->sprite_size = (Effect84_size_tbl[effect->act] * effect->size_scale) >> 4;
        }
    }
}

