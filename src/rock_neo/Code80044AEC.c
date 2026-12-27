#include "common.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x82: starts an animation at its first frame with a random spin. A non-zero byte
 * 0xC plays sound 0x9B. */
void func_80044AEC(u8 *effect) {
    extern u8 D_8008A234;
    extern u8 D_8008A235;
    extern u8 D_8008A240;
    extern u8 D_8008A248;
    void Sound_call2();
    extern int rand();

    *(s32 *)(effect + 0x14) = 0x3D48002E;
    *(s32 *)(effect + 0x18) = 0x2E808080;
    effect[0] |= 0x22;
    effect[0x22] = D_8008A234;
    effect[0x23] = D_8008A235;
    *(u16 *)(effect + 0x24) = D_8008A248;
    *(u16 *)(effect + 0x26) = rand() & 0x3F;
    effect[0xB] = D_8008A240;
    effect[0xA] = 0;
    effect[9] = 0;
    effect[8]++;
    if (*(s8 *)(effect + 0xC) != 0) {
        Sound_call2(0x9B, effect + 0x1C);
    }
}

/* Mode 1 of effect kind 0x82: steps the animation and frees the effect after six frames. */
void func_80044BA0(u8 *effect) {
    extern u8 D_8008A234[];
    extern u8 D_8008A235[];
    extern u8 D_8008A240[];
    extern u8 D_8008A248[];
    void Effect_free();
    s32 unused[2];
    u8 frame;

    effect[9]++;
    if (--effect[0xB] == 0) {
        frame = ++effect[0xA];
        if (frame >= 6) {
            Effect_free(effect);
        } else {
            effect[0xB] = D_8008A240[frame];
            effect[0x22] = D_8008A234[frame * 2];
            effect[0x23] = D_8008A235[frame * 2];
            *(u16 *)(effect + 0x24) = D_8008A248[effect[9]];
        }
    }
}

