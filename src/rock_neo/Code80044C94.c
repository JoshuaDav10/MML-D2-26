#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/effect_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* First frame of a puff (effect kind 0x83): sets up its sprite. Byte 3 (0 to 3) picks size and timing;
   3 is a larger size with the timing of 0. */
void Puff_init(u8 *actor) {
    extern u8 Puff_time_tbl;
    extern u8 Puff_time_kind_1;
    extern u8 Puff_time_kind_2;

    ((EFFECT_WORK *)actor)->sprite_texture = 0x3D48002E;
    ((EFFECT_WORK *)actor)->sprite_color = 0x2E404040;
    ((EFFECT_WORK *)actor)->sprite_u = 0x20;
    ((EFFECT_WORK *)actor)->sprite_v = 0;
    ((EFFECT_WORK *)actor)->flags |= 2;
    ((EFFECT_WORK *)actor)->enable |= 0x20;
    switch (((EFFECT_WORK *)actor)->variant) {
    case 0:
    default:
        *(u16 *)&((EFFECT_WORK *)actor)->sprite_size = 0xD;
        ((EFFECT_WORK *)actor)->xB = Puff_time_tbl;
        ((EFFECT_WORK *)actor)->variant = 0;
        break;
    case 1:
        *(u16 *)&((EFFECT_WORK *)actor)->sprite_size = 0x20;
        ((EFFECT_WORK *)actor)->xB = Puff_time_kind_1;
        ((EFFECT_WORK *)actor)->variant = 1;
        break;
    case 2:
        *(u16 *)&((EFFECT_WORK *)actor)->sprite_size = 0x40;
        ((EFFECT_WORK *)actor)->xB = Puff_time_kind_2;
        ((EFFECT_WORK *)actor)->variant = 2;
        break;
    case 3:
        *(u16 *)&((EFFECT_WORK *)actor)->sprite_size = 0x80;
        ((EFFECT_WORK *)actor)->xB = Puff_time_tbl;
        ((EFFECT_WORK *)actor)->variant = 0;
        break;
    }
    ((EFFECT_WORK *)actor)->step = 0;
    ((EFFECT_WORK *)actor)->mode++;
}

typedef struct { u8 pad0[3]; u8 kind; u8 pad4[4]; u8 step; u8 pad9[2]; u8 timer; u8 padC[0xC]; s32 color; u8 pad1C[2]; u16 h1E; u8 pad20[2]; u8 b22; u8 pad23; u16 h24; } Actor_80044D5C;

/* Puff, first picture: changes size and colour by variant and rises (variant 1 does not); when the timer
   ends, moves the sprite's texture column to 0x40 and starts the next mode. */
void Puff_frame1(Actor_80044D5C *actor) {
    extern u8 Puff_time_1_tbl[][4];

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
        actor->timer = Puff_time_1_tbl[actor->kind][0];
        actor->step++;
        actor->b22 = 0x40;
    }
}

typedef struct { u8 pad0[3]; u8 kind; u8 pad4[4]; u8 step; u8 pad9[2]; u8 timer; u8 padC[0xC]; s32 color; u8 pad1C[2]; u16 h1E; u8 pad20[2]; u8 b22; u8 pad23; u16 h24; } Actor_80044E50;

/* Puff, second picture: as the first, then the texture column 0x60. */
void Puff_frame2(Actor_80044E50 *actor) {
    extern u8 Puff_time_2_tbl[][4];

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
        actor->timer = Puff_time_2_tbl[actor->kind][0];
        actor->step++;
        actor->b22 = 0x60;
    }
}

typedef struct { u8 pad0[3]; u8 kind; u8 pad4[4]; u8 step; u8 pad9[2]; u8 timer; u8 padC[0xC]; s32 color; u8 pad1C[2]; u16 h1E; u8 pad20[2]; u8 b22; u8 pad23; u16 h24; } Actor_80044F44;

/* Puff, third picture: as the others, then the texture column 0x80. */
void Puff_frame3(Actor_80044F44 *actor) {
    extern u8 Puff_time_3_tbl[][4];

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
        actor->timer = Puff_time_3_tbl[actor->kind][0];
        actor->step++;
        actor->b22 = 0x80;
    }
}

void Effect_free();

/* Puff, last picture: counts the timer down, then frees the effect. */
void Puff_end(EFFECT83_WORK *puff) {
    u8 timer;

    timer = puff->frame_timer - 1;
    puff->frame_timer = timer;
    if (!(timer & 0xFF)) {
        puff->flags = 0;
        Effect_free();
    }
}

