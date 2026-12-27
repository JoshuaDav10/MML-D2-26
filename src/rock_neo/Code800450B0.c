#include "common.h"
#include "rock_neo/obj_work.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x84 (a sparkle): first frame and random spin. The scale comes from byte 0xC in
 * sixteenths; variant 0 sets it to 12. */
void Effect84_init(u8 *effect) {
    extern u8 D_8008A26C;
    extern u8 D_8008A26D;
    extern u8 D_8008A278;
    extern u8 D_8008A280;
    extern int rand();

    *(s32 *)(effect + 0x14) = 0x3D48002E;
    *(s32 *)(effect + 0x18) = 0x2E208080;
    effect[0] |= 0x22;
    effect[0x22] = D_8008A26C;
    effect[0x23] = D_8008A26D;
    if (effect[3] == 0) {
        effect[0xC] = 0xC;
    }
    *(u16 *)(effect + 0x24) = (D_8008A280 * *(s8 *)(effect + 0xC)) >> 4;
    *(u16 *)(effect + 0x26) = rand() & 0x3F;
    effect[0xB] = D_8008A278;
    effect[0xA] = 0;
    effect[9] = 0;
    effect[8]++;
}

/* Mode 1 of effect kind 0x84: steps the sparkle and frees it after six frames. */
void Effect84_play(EFFECT_WORK *effect) {
    extern u8 D_8008A26C[];
    extern u8 D_8008A26D[];
    extern u8 D_8008A278[];
    extern u8 D_8008A280[];
    void Effect_free();
    s32 unused[2];
    u8 frame;

    effect->act++;
    if (--effect->xB == 0) {
        frame = ++effect->step;
        if (frame >= 6) {
            Effect_free(effect);
        } else {
            effect->xB = D_8008A278[frame];
            effect->sprite_u = D_8008A26C[frame * 2];
            effect->sprite_v = D_8008A26D[frame * 2];
            effect->sprite_size = (D_8008A280[effect->act] * (s8)effect->xC) >> 4;
        }
    }
}

