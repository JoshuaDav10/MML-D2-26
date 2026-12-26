#include "common.h"

/* Keep these routines in link order. */
/* Starts an effect animation with its first frame and a random phase. */
void func_80044AEC(u8 *actor) {
    extern u8 D_8008A234;
    extern u8 D_8008A235;
    extern u8 D_8008A240;
    extern u8 D_8008A248;
    void Sound_call2();
    extern int rand();

    *(s32 *)(actor + 0x14) = 0x3D48002E;
    *(s32 *)(actor + 0x18) = 0x2E808080;
    actor[0] |= 0x22;
    actor[0x22] = D_8008A234;
    actor[0x23] = D_8008A235;
    *(u16 *)(actor + 0x24) = D_8008A248;
    *(u16 *)(actor + 0x26) = rand() & 0x3F;
    actor[0xB] = D_8008A240;
    actor[0xA] = 0;
    actor[9] = 0;
    actor[8]++;
    if (*(s8 *)(actor + 0xC) != 0) {
        Sound_call2(0x9B, actor + 0x1C);
    }
}

/* Steps the effect's animation and removes it after the last frame. */
void func_80044BA0(u8 *actor) {
    extern u8 D_8008A234[];
    extern u8 D_8008A235[];
    extern u8 D_8008A240[];
    extern u8 D_8008A248[];
    void func_80031988();
    s32 unused[2];
    u8 frame;

    actor[9]++;
    if (--actor[0xB] == 0) {
        frame = ++actor[0xA];
        if (frame >= 6) {
            func_80031988(actor);
        } else {
            actor[0xB] = D_8008A240[frame];
            actor[0x22] = D_8008A234[frame * 2];
            actor[0x23] = D_8008A235[frame * 2];
            *(u16 *)(actor + 0x24) = D_8008A248[actor[9]];
        }
    }
}

