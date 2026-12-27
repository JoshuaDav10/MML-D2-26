#include "common.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x8A: sets up a sprite animation. A non-zero variant (byte 3) uses the second
 * frame table. */
void Effect8A_init(void *arg) {
    typedef struct { u16 u; u16 v; u8 hold; u8 pad; } Frame_80048390;
    extern Frame_80048390 D_8008A730[];
    extern Frame_80048390 D_8008A748[];
    u8 *effect = arg;

    *(u16 *)(effect + 0x24) = 0x20;
    *(s8 *)(effect + 0xC) = -0x80;
    *(s32 *)(effect + 0x14) = 0x3D48002C;
    *(s32 *)(effect + 0x18) = 0x2EC06060;
    effect[0xD] = 0;
    effect[0] |= 0x22;
    if (effect[3] != 0) {
        effect[0xE] = D_8008A748[0].hold;
        effect[0x22] = D_8008A748[*(s8 *)(effect + 0xD)].u;
        effect[0x23] = D_8008A748[*(s8 *)(effect + 0xD)].v;
    } else {
        effect[0xE] = D_8008A730[0].hold;
        effect[0x22] = D_8008A730[*(s8 *)(effect + 0xD)].u;
        effect[0x23] = D_8008A730[*(s8 *)(effect + 0xD)].v;
    }
    effect[8] = 1;
    effect[0xB] = 0;
}

/* Mode 1 of effect kind 0x8A: steps the animation (a non-zero variant also grows by 8 a frame of
 * animation). A hold of 0x80 goes to mode 2, which frees the effect. */
void Effect8A_play(void *arg) {
    typedef struct { u16 u; u16 v; u8 hold; u8 pad; } Frame_80048484;
    extern Frame_80048484 D_8008A730[];
    extern Frame_80048484 D_8008A748[];
    u8 *effect = arg;

    if (--*(s8 *)(effect + 0xE) == 0) {
        if (effect[3] != 0) {
            *(u16 *)(effect + 0x24) += 8;
            effect[0xD]++;
            effect[0xE] = D_8008A748[*(s8 *)(effect + 0xD)].hold;
            effect[0x22] = D_8008A748[*(s8 *)(effect + 0xD)].u;
            effect[0x23] = D_8008A748[*(s8 *)(effect + 0xD)].v;
        } else {
            effect[0xD]++;
            effect[0xE] = D_8008A730[*(s8 *)(effect + 0xD)].hold;
            effect[0x22] = D_8008A730[*(s8 *)(effect + 0xD)].u;
            effect[0x23] = D_8008A730[*(s8 *)(effect + 0xD)].v;
        }
    }
    if (effect[0xE] == 0x80) {
        effect[8] = 2;
    }
}

