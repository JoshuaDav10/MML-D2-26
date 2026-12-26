#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Sets up a flash effect according to its kind. */
void func_80044C94(u8 *actor) {
    extern u8 D_80097DE4;
    extern u8 D_80097DE8;
    extern u8 D_80097DEC;

    *(s32 *)(actor + 0x14) = 0x3D48002E;
    *(s32 *)(actor + 0x18) = 0x2E404040;
    actor[0x22] = 0x20;
    actor[0x23] = 0;
    actor[0] |= 2;
    actor[6] |= 0x20;
    switch (actor[3]) {
    case 0:
    default:
        *(u16 *)(actor + 0x24) = 0xD;
        actor[0xB] = D_80097DE4;
        actor[3] = 0;
        break;
    case 1:
        *(u16 *)(actor + 0x24) = 0x20;
        actor[0xB] = D_80097DE8;
        actor[3] = 1;
        break;
    case 2:
        *(u16 *)(actor + 0x24) = 0x40;
        actor[0xB] = D_80097DEC;
        actor[3] = 2;
        break;
    case 3:
        *(u16 *)(actor + 0x24) = 0x80;
        actor[0xB] = D_80097DE4;
        actor[3] = 0;
        break;
    }
    actor[0xA] = 0;
    actor[8]++;
}

typedef struct { u8 pad0[3]; u8 kind; u8 pad4[4]; u8 step; u8 pad9[2]; u8 timer; u8 padC[0xC]; s32 color; u8 pad1C[2]; u16 h1E; u8 pad20[2]; u8 b22; u8 pad23; u16 h24; } Actor_80044D5C;

/* Animates the flash effect and moves it to the fading stage. */
void func_80044D5C(Actor_80044D5C *actor) {
    extern u8 D_80097DE5[][4];

    switch (actor->kind) {
    case 0:
        actor->h1E--;
        actor->h24++;
        actor->color += 0xFFFBFBFC;
        break;
    case 1:
        actor->h24--;
        actor->color += 0xFFFBFBFC;
        break;
    case 2:
    default:
        actor->h1E -= 5;
        actor->h24 += 6;
        actor->color += 0x40404;
        break;
    }
    if (--actor->timer == 0) {
        actor->timer = D_80097DE5[actor->kind][0];
        actor->step++;
        actor->b22 = 0x40;
    }
}

typedef struct { u8 pad0[3]; u8 kind; u8 pad4[4]; u8 step; u8 pad9[2]; u8 timer; u8 padC[0xC]; s32 color; u8 pad1C[2]; u16 h1E; u8 pad20[2]; u8 b22; u8 pad23; u16 h24; } Actor_80044E50;

/* Animates the flash effect while it shrinks and moves it to the next stage. */
void func_80044E50(Actor_80044E50 *actor) {
    extern u8 D_80097DE6[][4];

    switch (actor->kind) {
    case 0:
        actor->h1E--;
        actor->h24++;
        actor->color += 0xFFFBFBFC;
        break;
    case 1:
        actor->h24--;
        actor->color += 0xFFFBFBFC;
        break;
    case 2:
    default:
        actor->h1E -= 5;
        actor->h24 -= 2;
        actor->color += 0xFFFBFBFC;
        break;
    }
    if (--actor->timer == 0) {
        actor->timer = D_80097DE6[actor->kind][0];
        actor->step++;
        actor->b22 = 0x60;
    }
}

typedef struct { u8 pad0[3]; u8 kind; u8 pad4[4]; u8 step; u8 pad9[2]; u8 timer; u8 padC[0xC]; s32 color; u8 pad1C[2]; u16 h1E; u8 pad20[2]; u8 b22; u8 pad23; u16 h24; } Actor_80044F44;

/* Animates the second flash effect and moves it to the fading stage. */
void func_80044F44(Actor_80044F44 *actor) {
    extern u8 D_80097DE7[][4];

    switch (actor->kind) {
    case 0:
        actor->h1E -= 2;
        actor->h24++;
        actor->color += 0xFFFBFBFC;
        break;
    case 1:
        actor->h24--;
        actor->color += 0xFFFBFBFC;
        break;
    case 2:
    default:
        actor->h1E -= 5;
        actor->h24 -= 2;
        actor->color += 0xFFFBFBFC;
        break;
    }
    if (--actor->timer == 0) {
        actor->timer = D_80097DE7[actor->kind][0];
        actor->step++;
        actor->b22 = 0x80;
    }
}

M2C_UNK func_80031988();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80045038(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, s8 *, 0) = 0;
        func_80031988();
    }
}

