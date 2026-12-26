#include "common.h"

/* Keep these routines in link order. */
/* Sets up a sprite effect and loads its first animation frame for the firing side. */
void func_80048390(void *arg) {
    typedef struct { u16 u; u16 v; u8 hold; u8 pad; } Frame_80048390;
    extern Frame_80048390 D_8008A730[];
    extern Frame_80048390 D_8008A748[];
    u8 *actor = arg;

    *(u16 *)(actor + 0x24) = 0x20;
    *(s8 *)(actor + 0xC) = -0x80;
    *(s32 *)(actor + 0x14) = 0x3D48002C;
    *(s32 *)(actor + 0x18) = 0x2EC06060;
    actor[0xD] = 0;
    actor[0] |= 0x22;
    if (actor[3] != 0) {
        actor[0xE] = D_8008A748[0].hold;
        actor[0x22] = D_8008A748[*(s8 *)(actor + 0xD)].u;
        actor[0x23] = D_8008A748[*(s8 *)(actor + 0xD)].v;
    } else {
        actor[0xE] = D_8008A730[0].hold;
        actor[0x22] = D_8008A730[*(s8 *)(actor + 0xD)].u;
        actor[0x23] = D_8008A730[*(s8 *)(actor + 0xD)].v;
    }
    actor[8] = 1;
    actor[0xB] = 0;
}

/* Steps the sprite effect's animation and ends it at the end marker. */
void func_80048484(void *arg) {
    typedef struct { u16 u; u16 v; u8 hold; u8 pad; } Frame_80048484;
    extern Frame_80048484 D_8008A730[];
    extern Frame_80048484 D_8008A748[];
    u8 *actor = arg;

    if (--*(s8 *)(actor + 0xE) == 0) {
        if (actor[3] != 0) {
            *(u16 *)(actor + 0x24) += 8;
            actor[0xD]++;
            actor[0xE] = D_8008A748[*(s8 *)(actor + 0xD)].hold;
            actor[0x22] = D_8008A748[*(s8 *)(actor + 0xD)].u;
            actor[0x23] = D_8008A748[*(s8 *)(actor + 0xD)].v;
        } else {
            actor[0xD]++;
            actor[0xE] = D_8008A730[*(s8 *)(actor + 0xD)].hold;
            actor[0x22] = D_8008A730[*(s8 *)(actor + 0xD)].u;
            actor[0x23] = D_8008A730[*(s8 *)(actor + 0xD)].v;
        }
    }
    if (actor[0xE] == 0x80) {
        actor[8] = 2;
    }
}

