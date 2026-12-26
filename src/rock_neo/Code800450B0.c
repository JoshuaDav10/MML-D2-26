#include "common.h"

/* Keep these routines in link order. */
/* Starts a sparkle effect with its first frame, scaled size and a random phase. */
void func_800450B0(u8 *actor) {
    extern u8 D_8008A26C;
    extern u8 D_8008A26D;
    extern u8 D_8008A278;
    extern u8 D_8008A280;
    extern int rand();

    *(s32 *)(actor + 0x14) = 0x3D48002E;
    *(s32 *)(actor + 0x18) = 0x2E208080;
    actor[0] |= 0x22;
    actor[0x22] = D_8008A26C;
    actor[0x23] = D_8008A26D;
    if (actor[3] == 0) {
        actor[0xC] = 0xC;
    }
    *(u16 *)(actor + 0x24) = (D_8008A280 * *(s8 *)(actor + 0xC)) >> 4;
    *(u16 *)(actor + 0x26) = rand() & 0x3F;
    actor[0xB] = D_8008A278;
    actor[0xA] = 0;
    actor[9] = 0;
    actor[8]++;
}

/* Steps the sparkle's animation and removes it after the last frame. */
void func_80045170(u8 *actor) {
    extern u8 D_8008A26C[];
    extern u8 D_8008A26D[];
    extern u8 D_8008A278[];
    extern u8 D_8008A280[];
    void func_80031988();
    s32 unused[2];
    u8 frame;

    actor[9]++;
    if (--actor[0xB] == 0) {
        frame = ++actor[0xA];
        if (frame >= 6) {
            func_80031988(actor);
        } else {
            actor[0xB] = D_8008A278[frame];
            actor[0x22] = D_8008A26C[frame * 2];
            actor[0x23] = D_8008A26D[frame * 2];
            *(u16 *)(actor + 0x24) = (D_8008A280[actor[9]] * *(s8 *)(actor + 0xC)) >> 4;
        }
    }
}

