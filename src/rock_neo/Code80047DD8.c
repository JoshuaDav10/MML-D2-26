#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x89, made when the player turns in a dash: gives eight
   lines a random heading behind the player, to the side byte 3 picks, and counts
   0 to 7 as their first lengths. */
void Pl_dash_lines_init(void *arg) {
    typedef struct {
        u16 angle[8];
        u16 length[8];
    } Ring_80047DD8;
    typedef struct {
        u8 pad0[0x56];
        u16 heading;
    } Player_80047DD8;
    extern Player_80047DD8 Player_work;
    void Sound_call();
    int rand();
    s32 Pl_dash_lines_end_try();
    u8 *effect = arg;
    Ring_80047DD8 *ring = (Ring_80047DD8 *)(effect + 0x28);
    Player_80047DD8 *player = &Player_work;

    if (!(Pl_dash_lines_end_try(effect) & 0xFF)) {
        u8 i;

        effect[6] |= 0x20;
        for (i = 0; i < 8; i++) {
            ring->length[i] = i;
            if (effect[3] != 0) {
                s32 spread = rand() & 0xFF;
                s32 base = player->heading + 0x80;
                ring->angle[i] = (base + spread) & 0xFFF;
            } else {
                s32 spread = rand() & 0xFF;
                s32 base = player->heading - 0x100;
                ring->angle[i] = (base + spread) & 0xFFF;
            }
        }
        Sound_call(0x8D, 0, 0);
        effect[8] = 1;
    }
}

/* Mode 1: each frame draws eight arced orange lines from the player's part at
   0x400 (byte 3 not zero) or 0x418; about half the segments are skipped. Each line
   grows for eight frames and starts again, with a new random heading every frame. */
void Pl_dash_lines_draw(void *arg) {
    typedef struct {
        u16 angle[8];
        s16 length[8];
    } Ring_80047EC8;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Vec_80047EC8;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
    } Pos_80047EC8;
    typedef struct {
        u8 pad0[0x56];
        u16 heading;
        u8 pad58[0x3A8];
        Pos_80047EC8 rightMuzzle;
        u8 pad406[0x12];
        Pos_80047EC8 leftMuzzle;
    } Player_80047EC8;
    typedef struct {
        u8 pad0[3];
        u8 side;
        u8 pad4[0x18];
        Pos_80047EC8 pos;
    } Effect_80047EC8;
    typedef struct {
        s32 xy0;
        u32 color0;
        s32 xy1;
        u32 color1;
        s32 z;
        s32 pad14;
        u32 mode;
    } Prim_80047EC8;
    extern Player_80047EC8 Player_work;
    void Sound_call();
    int rand();
    int rsin();
    int rcos();
    s32 Pl_dash_lines_end_try();
    Prim_80047EC8 *Line_queue_alloc();
    Effect_80047EC8 *effect = arg;
    Vec_80047EC8 point[2];
    u16 step;
    Ring_80047EC8 *ring = (Ring_80047EC8 *)((u8 *)arg + 0x28);
    u8 i;
    u8 j;
    u8 drawn;
    u16 radius;
    u16 width;
    s32 phase;

    if (!(Pl_dash_lines_end_try(effect) & 0xFF)) {
        if (effect->side != 0) {
            effect->pos.x = Player_work.rightMuzzle.x;
            effect->pos.y = Player_work.rightMuzzle.y;
            effect->pos.z = Player_work.rightMuzzle.z;
        } else {
            effect->pos.x = Player_work.leftMuzzle.x;
            effect->pos.y = Player_work.leftMuzzle.y;
            effect->pos.z = Player_work.leftMuzzle.z;
        }
        for (i = 0; i < 8; i++) {
            drawn = 0;
            radius = 5;
            phase = 0;
            step = (rand() & 7) | 0x10;
            width = (rand() & 0x3F) + 0x28;
            ring->length[i]++;
            if (ring->length[i] >= 8) {
                ring->length[i] = 0;
            }
            if (effect->side != 0) {
                s32 spread = rand() & 0xFF;
                s32 base = Player_work.heading + 0x80;
                ring->angle[i] = (base + spread) & 0xFFF;
            } else {
                s32 spread = rand() & 0xFF;
                s32 base = Player_work.heading - 0x100;
                ring->angle[i] = (base + spread) & 0xFFF;
            }
            for (j = 0; j < ring->length[i] * 2; j++) {
                point[0].x = effect->pos.x + ((rsin(ring->angle[i]) * radius) >> 12);
                point[0].z = effect->pos.z + ((rcos(ring->angle[i]) * radius) >> 12);
                {
                    s32 lift = ((rsin(phase) * width) >> 12) - 0x10;
                    point[0].y = effect->pos.y - lift;
                }
                radius += step;
                phase = (j + 1) << 6;
                point[1].x = effect->pos.x + ((rsin(ring->angle[i]) * radius) >> 12);
                point[1].z = effect->pos.z + ((rcos(ring->angle[i]) * radius) >> 12);
                {
                    s32 lift = ((rsin(phase) * width) >> 12) - 0x10;
                    point[1].y = effect->pos.y - lift;
                }
                if (rand() & 1) {
                    Prim_80047EC8 *prim = Line_queue_alloc();
                    prim->xy0 = (point[0].y << 16) + point[0].x;
                    prim->color0 = 0x52104080;
                    prim->xy1 = (point[1].y << 16) + point[1].x;
                    if (drawn != 0) {
                        prim->color1 = 0x104080;
                    } else {
                        prim->color1 = 0x10101;
                    }
                    prim->z = (point[0].z << 16) + point[1].z;
                    prim->mode = 0xE1000020;
                    drawn = 1;
                } else {
                    drawn = 0;
                }
            }
        }
        Sound_call(0x8D, 0, 0);
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Effect_free(s8 *);

/* Mode 2: plays sound 0x8F and frees the dash-line effect. */
void Pl_dash_lines_end(s8 *effect) {
    Sound_call(0x8F, 0, 0);
    *effect = 0;
    Effect_free(effect);
}

/* Returns 0 while the player dashes with only this effect's turn key held. With
   both turn keys held returns 1 and leaves the effect; otherwise sets mode 2 and
   returns 1. */
s32 Pl_dash_lines_end_try(void *arg) {
    typedef struct {
        u8 pad0[9];
        u8 state;
        u8 padA[0x112];
        u16 held;
        u8 pad11E[0xA];
        u16 rightMask;
        u16 leftMask;
    } Player_800482A8;
    extern Player_800482A8 Player_work;
    u8 *effect = arg;
    s32 both;

    if (Player_work.state == 3) {
        if (effect[3] != 0) {
            if (Player_work.held & Player_work.leftMask) {
                both = Player_work.held & Player_work.rightMask;
                goto check;
            }
        } else {
            if (Player_work.held & Player_work.rightMask) {
                both = Player_work.held & Player_work.leftMask;
            check:
                if (both != 0) {
                    return 1;
                }
                goto none;
            }
        }
    }
    effect[8] = 2;
    return 1;
none:
    return 0;
}

