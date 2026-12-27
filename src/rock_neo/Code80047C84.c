#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 D_8008A6C8;
extern u8 D_8008A6CC;
extern u8 D_8008A6CD;
extern u8 D_8008A6CE;
extern u8 D_8008A6CF;

/* Starts the flat sprite animation of effect kind 0x88: first row of its frame table. */
void Effect88_anim_init(EFFECT88_WORK *effect) {
    effect->act = 0;
    effect->step = (u8) D_8008A6CD;
    M2C_FIELD(effect, s32 *, 0x14) = (s32) D_8008A6C8;
    M2C_FIELD(effect, u8 *, 0x22) = (u8) D_8008A6CE;
    M2C_FIELD(effect, u8 *, 0x23) = (u8) D_8008A6CF;
    M2C_FIELD(effect, s16 *, 0x24) = (s16) D_8008A6CC;
}

/* Steps the flat sprite animation of effect kind 0x88 and frees the effect at the row with no hold time. */
void Effect88_anim_run(EFFECT88_WORK *effect) {
    void Effect_free();
    u8 frame;

    if (--effect->step == 0) {
        frame = ++effect->act;
        if ((effect->step = *(u8 *)((s32)&D_8008A6CD + frame * 8)) == 0) {
            Effect_free(effect);
        } else {
            effect->sprite_texture = *(s32 *)((s32)&D_8008A6C8 + frame * 8);
            M2C_FIELD(effect, u8 *, 0x22) = *(u8 *)((s32)&D_8008A6CE + frame * 8);
            M2C_FIELD(effect, u8 *, 0x23) = *(u8 *)((s32)&D_8008A6CF + frame * 8);
            M2C_FIELD(effect, u16 *, 0x24) = *(u8 *)((s32)&D_8008A6CC + frame * 8);
        }
    }
}

