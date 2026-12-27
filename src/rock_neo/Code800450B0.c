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

    *(s32 *)(effect + 0x14) = 0x3D48002E;
    *(s32 *)(effect + 0x18) = 0x2E208080;
    effect[0] |= 0x22;
    effect[0x22] = Effect84_frame_u_tbl;
    effect[0x23] = Effect84_frame_v_tbl;
    if (effect[3] == 0) {
        effect[0xC] = 0xC;
    }
    *(u16 *)&((EFFECT84_WORK *)effect)->sprite_size = (Effect84_size_tbl * ((EFFECT84_WORK *)effect)->size_scale) >> 4;
    *(u16 *)(effect + 0x26) = rand() & 0x3F;
    effect[0xB] = Effect84_frame_time_tbl;
    effect[0xA] = 0;
    effect[9] = 0;
    effect[8]++;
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

