#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 D_8008A6C8;
extern u8 D_8008A6CC;
extern u8 D_8008A6CD;
extern u8 D_8008A6CE;
extern u8 D_8008A6CF;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80047C84(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) D_8008A6CD;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) D_8008A6C8;
    M2C_FIELD(arg0, u8 *, 0x22) = (u8) D_8008A6CE;
    M2C_FIELD(arg0, u8 *, 0x23) = (u8) D_8008A6CF;
    M2C_FIELD(arg0, s16 *, 0x24) = (s16) D_8008A6CC;
}

/* Steps the effect to its next animation frame, removing it after the last. */
void func_80047CD8(u8 *actor) {
    void func_80031988();
    u8 frame;

    if (--actor[0xA] == 0) {
        frame = ++actor[9];
        if ((actor[0xA] = *(u8 *)((s32)&D_8008A6CD + frame * 8)) == 0) {
            func_80031988(actor);
        } else {
            *(s32 *)(actor + 0x14) = *(s32 *)((s32)&D_8008A6C8 + frame * 8);
            actor[0x22] = *(u8 *)((s32)&D_8008A6CE + frame * 8);
            actor[0x23] = *(u8 *)((s32)&D_8008A6CF + frame * 8);
            *(u16 *)(actor + 0x24) = *(u8 *)((s32)&D_8008A6CC + frame * 8);
        }
    }
}

