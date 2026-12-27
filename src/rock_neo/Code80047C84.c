#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 D_8008A6C8;
extern u8 D_8008A6CC;
extern u8 D_8008A6CD;
extern u8 D_8008A6CE;
extern u8 D_8008A6CF;

/* Starts the flat sprite animation of effect kind 0x88: first row of its frame table. */
void Effect88_anim_init(void *effect) {
    M2C_FIELD(effect, s8 *, 9) = 0;
    M2C_FIELD(effect, u8 *, 0xA) = (u8) D_8008A6CD;
    M2C_FIELD(effect, s32 *, 0x14) = (s32) D_8008A6C8;
    M2C_FIELD(effect, u8 *, 0x22) = (u8) D_8008A6CE;
    M2C_FIELD(effect, u8 *, 0x23) = (u8) D_8008A6CF;
    M2C_FIELD(effect, s16 *, 0x24) = (s16) D_8008A6CC;
}

/* Steps the flat sprite animation of effect kind 0x88 and frees the effect at the row with no hold time. */
void Effect88_anim_run(u8 *effect) {
    void Effect_free();
    u8 frame;

    if (--effect[0xA] == 0) {
        frame = ++effect[9];
        if ((effect[0xA] = *(u8 *)((s32)&D_8008A6CD + frame * 8)) == 0) {
            Effect_free(effect);
        } else {
            *(s32 *)(effect + 0x14) = *(s32 *)((s32)&D_8008A6C8 + frame * 8);
            effect[0x22] = *(u8 *)((s32)&D_8008A6CE + frame * 8);
            effect[0x23] = *(u8 *)((s32)&D_8008A6CF + frame * 8);
            *(u16 *)(effect + 0x24) = *(u8 *)((s32)&D_8008A6CC + frame * 8);
        }
    }
}

