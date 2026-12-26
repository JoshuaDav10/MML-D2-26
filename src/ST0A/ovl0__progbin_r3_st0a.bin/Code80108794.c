#include "common.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Split from Code80100314.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_80107C14 and no later than func_80108794. */

extern void (*D_80116410[])(u8 *);
extern void (*D_80116544[])(u8 *);
extern void (*D_80116574[])(u8 *);
extern void (*D_80116580[])(u8 *);
extern void (*D_80116594[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108794);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108958);
typedef struct { u8 pad0[4]; u8 length[8]; s32 ticks; } Trails_80108B14;

/* Draws each of six growing trails and lengthens them. */
void func_80108B14(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_80108BDC(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)trail)->length[i] < 0x40) {
            ((Trails_80108B14 *)trail)->length[i]++;
        }
    }
    *(s32 *)(trail + 0xC) += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*D_80116154[])();
extern s32 (*D_80116168[])();

void func_80108BDC(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_80116154[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_80116168[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108C88);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108D90);
extern int rand(void);
typedef struct { u16 x, y, z; } Point_80108EB8;
typedef struct {
    Point_80108EB8 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108EB8;

/* Spawns a spark beside its origin, then drifts it with random jitter. */
void func_80108EB8(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x + ((r >> 4) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Rising spark. A fresh spark starts near its origin with a random life and
 * size; a live one drifts up, grows, and frees its slot when life runs out. */
void func_80108FE0(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

void func_801090D0(void *arg0, void *arg1) {
    s32 randomValue;
    s32 bits;
    s32 step;
    u8 oldStep;

    randomValue = rand();
    oldStep = M2C_FIELD(arg1, u8 *, 4);
    step = oldStep & 0xFF;
    if (step == 0) {
        M2C_FIELD(arg1, u8 *, 4) = (u8) (oldStep + 1);
        bits = randomValue << 0x10;
        M2C_FIELD(arg1, s16 *, 6) = (u16) (0x40 - (randomValue & 3));
        M2C_FIELD(arg1, s16 *, 8) = (s16) (7 - ((bits >> 0x12) & 1));
        M2C_FIELD(arg1, u8 *, 5) = 0U;
        M2C_FIELD(arg1, s16 *, 0xA) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 0) - ((bits >> 0x14) & 3));
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2) - ((bits >> 0x16) & 3));
        M2C_FIELD(arg1, s16 *, 0xE) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 4) - ((bits >> 0x18) & 3));
        return;
    } else if (step == 1) {
        M2C_FIELD(arg1, u8 *, 5) = (u8) (M2C_FIELD(arg1, u8 *, 5) + 1);
        M2C_FIELD(arg1, s16 *, 6) = (u16) (M2C_FIELD(arg1, s16 *, 6) - 1);
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(arg1, u16 *, 0xC) - 1);
        if ((s16) M2C_FIELD(arg1, s16 *, 6) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0xC) >= 0x12D) {
                M2C_FIELD(arg1, u8 *, 4) = 2U;
                return;
            }
            M2C_FIELD(arg1, u8 *, 4) = 0U;
        } else {
            return;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801091F0);
extern u8 D_80116174[];
s32 *func_8002D464();
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_80109294(u8 *part, s32 color) {
    s32 u = D_80116174[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = func_8002D464();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

/* Builds the textured primitive for one glyph-like sprite record. */
void func_80109364(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_80116174[*(s16 *)(record + 6) >> 2];
        prim = func_8002D464();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x2E0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109448);
void func_8002F9C4(void *, s32);
void func_8002F9EC(void *, void *);
void func_80032304(void *, s32, s32);
void func_8003346C(void *);
void func_80036478(void *, s32, s32);
extern u8 **D_80098844;
extern u16 D_800C1B60;
extern u8 D_80116188[];

/* Sets up a walking enemy: model, collision block at 0x2E8, hit box size from
 * the per-kind table, then its first animation. Variant 1 moves at 0xA0. */
void func_801094F8(u8 *actor) {
    u8 *body;
    s16 reach;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    body = actor + 0x2E8;
    if (D_800C1B60 == 0xA) {
        func_8002F9EC(actor, 0);
    } else {
        func_8002F9C4(actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x03000300;
    *(s32 *)(actor + 0x15C) = 0x300;
    body[0x4A] = 8;
    *(s16 *)(body + 0x28) = 2;
    *(s16 *)(body + 0x2A) = 9;
    *(s16 *)(body + 0x44) = 0;
    *(s32 *)(body + 0x8) = 0;
    *(s32 *)(body + 0xC) = 0;
    *(s16 *)(body + 0x2C) = 4;
    body[0x50] = 0;
    body[0x53] = 0;
    body[0x54] = 0;
    body[0x4E] = 0;
    body[0x48] = 0;
    body[0x49] = 0;
    *(s16 *)(body + 0x40) = 0;
    switch (actor[3]) {
    case 0:
        break;
    case 1:
        *(s16 *)(actor + 0x44) = 0xA0;
        break;
    }
    *(s16 *)(body + 0x42) = 0;
    func_80036478(body + 0x18, 0xB, -0x60);
    reach = D_80098844[actor[2]][8] << 4;
    actor[0xAC] = 0;
    actor[0x8] = 1;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAD] = 0;
    actor[0x9] = 0;
    actor[0x74] = 0;
    *(u8 **)(actor + 0x78) = D_80116188;
    *(s16 *)(actor + 0x6E) = reach;
    *(s16 *)(actor + 0xB0) = reach;
    *(s16 *)(actor + 0xB2) = reach;
    func_80032304(actor, actor[0xAC], 0);
    func_8003346C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109664);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109958);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109978(void *arg0) {
    if (!(M2C_FIELD(arg0, u8 *, 3) & 0xF0)) {
        if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s16 *, 0x32E) = (s16) (M2C_FIELD(arg0, s8 *, 0xD) * 0x3C);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801099DC);
M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8002FEA4(void *, M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_80031BEC(void *, void *, s32, M2C_UNK);
M2C_UNK func_801099DC(void *);
extern M2C_UNK D_800B51C4;

void func_80109F0C(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    if (M2C_FIELD(arg0, s16 *, 0x32E) != 0) {
        if ((M2C_FIELD(arg0, u8 *, 0x333) & 0x18) == 0x18) {
            Sound_call2(0xDB, arg0 + 0x14);
        }
        temp_v1 = (M2C_FIELD(arg0, u16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, u16 *, 0x56) & 0xFFF, 0xC)) & 0xFFF;
        M2C_FIELD(arg0, u16 *, 0x56) = temp_v1;
        temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, (temp_v1 + M2C_FIELD(arg0, s16 *, 0x32C)) & 0xFFF, 0xC);
        M2C_FIELD(arg0, s16 *, 0x44) = 0xA0;
        M2C_FIELD(arg0, s16 *, 0x32C) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x32C) + temp_v0) & 0xFFF);
        func_8002FEA4(arg0, 0xA0, 0, 0);
        M2C_FIELD(arg0, s16 *, 0x32E) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x32E) - 1);
        if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
            func_801099DC(arg0);
        }
    } else {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0x330) = 0;
        func_80109978(arg0);
    }
}

extern u8 Player_work[];
extern s16 D_800B5276;
extern s16 D_800B5278;
s32 func_8002FFC4(void *, void *, s32, s32, s32, s32);
s32 func_80030628(void *, void *, void *, void *, s32);
void func_80030EE8(void *, void *, s32);
u8 *func_80031518(void);
void *func_80031618(void);

/* Firing step of the walking enemy. When its animation changes it launches a
 * shot from the muzzle toward a point ahead of the player, with a flash. While
 * the cooldown at body 0x53 runs, or once the firing animation has ended, it
 * checks the line of fire and either fires again or returns to the step and
 * phase saved at body 0x4C. */
void func_8010A02C(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x2E8;
    u8 *player = Player_work;
    u8 *shot;
    u8 *flash;
    u8 *aim;

    body[0x48] = 0;
    if (actor[0xAD] != actor[0xAC]) {
        if (body[0x53] == 0) {
            func_80032304(actor, actor[0xAC], 0);
            actor[0xAD] = actor[0xAC];
            shot = func_80031518();
            if (shot != NULL) {
                Sound_call2(0xDD, actor + 0x14);
                shot[0] = 3;
                shot[2] = 1;
                shot[4] = 0;
                shot[0xF] = 3;
                *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x188);
                *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x18A) - 0x41;
                *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x18C);
                *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                func_8002FFC4(shot + 0x14, shot + 0x1C, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 0xFFF, 0xC00, 0, 0);
                *(ActorVector *)(player + 0xC4) = *(ActorVector *)(shot + 0x14);
                aim = player + 0xC4;
                *(s32 *)(body + 0x30) = *(s16 *)(player + 0xC4) << 16;
                *(s32 *)(body + 0x34) = D_800B5276 << 16;
                *(s32 *)(body + 0x38) = D_800B5278 << 16;
                func_8002FFC4(aim, body + 0x30, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 0xFFF, 0x2000, 0, 0);
                D_800B5276 += 0x50;
                func_80030EE8(shot, aim, 0x30);
                flash = func_80031618();
                if (flash != NULL) {
                    flash[0] = 3;
                    flash[2] = 0xF;
                    flash[3] = 3;
                    flash[0xC] = 1;
                    *(s16 *)(flash + 0x1C) = *(s16 *)(shot + 0x14);
                    *(s16 *)(flash + 0x1E) = *(s16 *)(shot + 0x16);
                    *(s16 *)(flash + 0x20) = *(s16 *)(shot + 0x18);
                }
            }
        } else {
            body[0x53]--;
            if (!(func_80030628(actor, player, body + 0x28, body + 0x30, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 2)) {
                actor[0xAC] = 0;
                func_80032304(actor, 0, 0);
                actor[0xAD] = actor[0xAC];
                actor[0x9] = body[0x4C];
                actor[0xA] = body[0x4D];
                body[0x53] = 0x1E;
            }
        }
    } else if (*(s8 *)(actor + 0xA7) == -1) {
        if ((func_80030628(actor, player, body + 0x28, body + 0x30, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 2) && body[0x52] == 0) {
            actor[0xAC] = 1;
            actor[0xAD] = 0;
            body[0x4E] |= 4;
            body[0x52]--;
        } else {
            actor[0xAC] = 0;
            func_80032304(actor, 0, 0);
            actor[0xAD] = actor[0xAC];
            actor[0x9] = body[0x4C];
            actor[0xA] = body[0x4D];
            body[0x53] = 0x1E;
        }
    }
}

M2C_UNK func_8002FFC4(void *, void *, s32, s32, s32, s32);
s32 func_8004B414(u8 *);

void func_8010A350(u8 *arg0) {
    s16 temp_v0_2;
    s8 temp_v0;
    u8 *state = arg0 + 0x2E8;

    if (M2C_FIELD(arg0, s16 *, 0x32E) != 0) {
        temp_v0 = M2C_FIELD(arg0, s8 *, 0x330);
        if (temp_v0 == 0) {
            Sound_call2(0xDB, arg0 + 0x14);
            M2C_FIELD(arg0, s8 *, 0x330) = 0x30;
        } else {
            M2C_FIELD(arg0, s8 *, 0x330) = temp_v0 - 1;
        }
        func_8002FFC4(arg0 + 0x14, arg0 + 0x1C, M2C_FIELD(arg0, s16 *, 0x56) + 0x800, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        if (!(func_8004B414(arg0) & 0x3000)) {
            temp_v0_2 = func_80048E6C(arg0);
            M2C_FIELD(arg0, s16 *, 0x16) = temp_v0_2;
            M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0_2 << 0x10);
        }
        M2C_FIELD(state, s16 *, 0x46) = (s16) (M2C_FIELD(state, u16 *, 0x46) - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0x336) = 0;
    M2C_FIELD(arg0, s8 *, 0x33B) = 0;
}

/* Recoil step of the walking enemy. Phases 0 and 1 slide it for the frames
 * counted at body 0x4B, backward or forward, losing speed as it goes. Phase 2
 * waits for the recovery animation. Each of them ends by going back to step 1.
 * Afterward the enemy is put on the ground unless it is over a ledge. */
void func_8010A424(u8 *actor) {
    u8 *body = actor + 0x2E8;
    s32 y;

    body[0x48] = 0;
    switch (actor[0xA]) {
    case 0:
        if (body[0x4B] != 0) {
            body[0x4B]--;
            func_8002FFC4(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x56) + 0x800, *(s16 *)(actor + 0x44), 0, 0);
            *(s16 *)(actor + 0x44) -= 0xA;
        } else {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
        }
        break;
    case 1:
        if (body[0x4B] != 0) {
            body[0x4B]--;
            func_8002FFC4(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x44), 0, 0);
            *(s16 *)(actor + 0x44) -= 0xA;
        } else {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
        }
        break;
    case 2:
        if (actor[0xAD] != actor[0xAC]) {
            func_80032304(actor, actor[0xAC], 0);
            actor[0xAD] = actor[0xAC];
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
            actor[0xAC] = 0;
            func_80032304(actor, 0, 0);
            actor[0xAD] = actor[0xAC];
        }
        break;
    }
    if (!(func_8004B414(actor) & 0x3000)) {
        y = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = y;
        *(s32 *)(actor + 0x20) = y << 16;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A5B0);
s32 func_80030418(void *, void *, void *, void *);
void func_8010A02C(void *arg);
M2C_UNK func_8010A8B8(void *);
extern ActorVector D_800B5274;

void func_8010A6C0(void *arg0) {
    u8 temp_a0;
    u8 temp_v1;
    void *state;
    u8 *player;

    D_800B5274 = *(ActorVector *)&D_800B51C4;
    M2C_FIELD(arg0, ActorVector *, 0xC4) = M2C_FIELD(arg0, ActorVector *, 0x188);
    state = arg0 + 0x2E8;
    player = Player_work;
    if (((u32) M2C_FIELD(arg0, u32 *, 0x80) <= 0x7FFFFFU) && (M2C_FIELD(arg0, u8 *, 6) & 0x80)) {
        if (func_80030628(arg0, player, arg0 + 0x310, arg0 + 0x318, M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(arg0, s16 *, 0x32C)) & 2) {
            if (M2C_FIELD(arg0, u8 *, 0x33B) == 0) {
                temp_a0 = M2C_FIELD(arg0, u8 *, 9);
                M2C_FIELD(arg0, u8 *, 9) = 3U;
                M2C_FIELD(arg0, u8 *, 0x334) = temp_a0;
                M2C_FIELD(arg0, u8 *, 0x335) = (u8) M2C_FIELD(arg0, u8 *, 0xA);
                M2C_FIELD(arg0, u8 *, 0x336) = (u8) (M2C_FIELD(arg0, u8 *, 0x336) | 4);
            } else {
                goto block_6;
            }
        } else if (M2C_FIELD(arg0, u8 *, 0x33B) != 0) {
block_6:
            M2C_FIELD(state, u8 *, 0x53) = (u8) (M2C_FIELD(state, u8 *, 0x53) - 1);
        }
    }
    if (M2C_FIELD(arg0, u8 *, 9) != 3) {
        M2C_FIELD(arg0, ActorVector *, 0xC4) = M2C_FIELD(arg0, ActorVector *, 0x180);
        if (func_80030418(arg0, player, state + 0x28, state + 0x30) & 2) {
            temp_v1 = M2C_FIELD(state, u8 *, 0x4E);
            if (!(temp_v1 & 0xA)) {
                M2C_FIELD(state, u8 *, 0x4E) = (u8) (temp_v1 | 2);
                M2C_FIELD(state, s8 *, 0x50) = 0x14;
                M2C_FIELD(state, s8 *, 0x4F) = 3;
                M2C_FIELD(state, s8 *, 0x51) = 0;
            }
        }
    }
    if (M2C_FIELD(arg0, u8 *, 9) == 3) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(state, s8 *, 0x52) = 3;
        M2C_FIELD(state, u8 *, 0x53) = 0U;
        M2C_FIELD(state, u8 *, 0x4E) = (u8) (M2C_FIELD(state, u8 *, 0x4E) & 0xF5);
        func_8010A02C(arg0);
    } else {
        func_8010A8B8(arg0);
    }
}

/* Burst fire of the walking enemy. While bit 1 or 3 of the body flags at 0x4E
 * is set it waits out two counters, then launches a pair of shots from the
 * muzzle, one to each side, and uses up one burst from the count at 0x4F.
 * A target closer than 0x200000 makes it aim low. */
s32 func_8010A8B8(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x2E8;
    u8 *shot;
    s8 side;

    if (*(u32 *)(actor + 0x80) <= 0x1FFFFF) {
        body[0x54] = 1;
    } else {
        body[0x54] = 0;
    }
    if (body[0x4E] & 0xA) {
        if (body[0x50] == 0) {
            body[0x4E] |= 8;
            if (body[0x51] == 0) {
                body[0x51] = 5;
                if (body[0x4F] != 0) {
                    side = 1;
                    do {
                        shot = func_80031518();
                        if (shot != NULL) {
                            Sound_call2(0xEB, actor + 0x14);
                            shot[0] = 1;
                            shot[2] = 0x2E;
                            shot[3] = 0x42;
                            *(s16 *)(shot + 0x64) = *(s16 *)(actor + 0x56);
                            *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x188);
                            *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x18C);
                            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                            if (body[0x54] == 0) {
                                s32 y = *(u16 *)(actor + 0x18A) + 0x22;

                                *(s16 *)(shot + 0x66) = 0x80;
                                *(s16 *)(shot + 0x16) = y;
                                *(s32 *)(shot + 0x20) = y << 16;
                                if (side != 0) {
                                    func_8002FFC4(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, 0x8F0);
                                } else {
                                    func_8002FFC4(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, -0x8F0 & 0xFFFFF);
                                }
                            } else {
                                s32 y = *(u16 *)(actor + 0x18A) + 0x78;

                                *(s16 *)(shot + 0x66) = 0;
                                *(s16 *)(shot + 0x16) = y;
                                *(s32 *)(shot + 0x20) = y << 16;
                                if (side != 0) {
                                    func_8002FFC4(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, 0x280);
                                } else {
                                    func_8002FFC4(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, -0x280 & 0xFFFFF);
                                }
                            }
                        }
                    } while (--side >= 0);
                    body[0x4F]--;
                } else {
                    body[0x4E] &= 0xF5;
                }
            } else {
                body[0x51]--;
            }
        } else {
            body[0x50]--;
        }
    }
}

extern void (*D_801161BC[])(u8 *);
void func_80017684(void *, void *, s32);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Per-frame update of the second walker type. Keeps last frame's position,
 * runs the current step, then handles being hit and, while its beam is on,
 * the beam's sound and its damage area. */
void func_8010AAD8(u8 *actor) {
    u8 *body = actor + 0x308;
    s16 *pos = (s16 *)(actor + 0x14);

    *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
    *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x320);
    *(u16 *)(actor + 0x15E) = 0x4210;
    D_801161BC[actor[8]](actor);
    func_80017684(actor + 0x310, (void *)0x1F800120, 8);
    func_8003346C(actor);
    if (actor[0] & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x50, 0x200, 0);
    }
    if (actor[0x36A] & 8) {
        if (*(s32 *)(actor + 0x5C) != *(s32 *)(actor + 0x320)) {
            if (*(s8 *)(actor + 0x370) == 0) {
                Sound_call2(0x147, pos);
                actor[0x370] = 0xA;
            } else {
                (*(s8 *)(actor + 0x370))--;
            }
        } else {
            actor[0x370] = 0;
        }
        *(ActorVector *)body = *(ActorVector *)(actor + 0x190);
        func_800341BC(body, 0xA0, 0, 0x8000, actor[1], (s32 *)(body + 0x28),
                      *(u16 *)(body + 0x5C) | 0x04080000, 0, 0);
    }
    *(s32 *)(body + 0x28) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010AC9C);
s32 func_800364B0(void *, void *, s32);
extern void (*D_801161C8[])(u8 *);

/* Per-frame update of the second walker type, whose private block is at 0x308.
 * Notes whether the player is in view, takes off any damage received (low 24
 * bits of the hit word), switches to step 3 when its health runs out, and
 * then runs the current step. */
void func_8010ADD8(u8 *actor) {
    u8 *body = actor + 0x308;
    s32 damage;

    if (func_800364B0(body + 0x30, actor, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) == 0) {
        body[0x62] &= ~0x10;
    } else {
        body[0x62] = (body[0x62] | 0x10) & ~4;
    }
    damage = *(s32 *)(body + 0x28) & 0xFFFFFF;
    if (damage != 0) {
        *(s16 *)(actor + 0x15E) = 0x7FFF;
        *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0x6E);
        *(s16 *)(actor + 0x6E) -= damage;
        body[0x62] |= 4;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[0x9] = 3;
            actor[0xA] = 0;
            body[0x62] &= ~8;
        } else {
            Sound_call2(0xA0, actor + 0x14);
        }
    }
    D_801161C8[actor[0x9]](actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010AEE4);
void func_8010B548(void *);

void func_8010AF04(void *arg0) {
    s8 temp_v0;
    u8 temp_a0;
    u8 temp_v1;
    void *state;
    u8 *player;

    state = arg0 + 0x308;
    player = Player_work;
    temp_v0 = M2C_FIELD(arg0, s8 *, 0x36C);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x36C) = (s8) (temp_v0 - 1);
    }
    temp_a0 = M2C_FIELD(arg0, u8 *, 0x36A);
    if (!(temp_a0 & 0x10)) {
        temp_v1 = M2C_FIELD(arg0, u8 *, 0x36B);
        if (temp_v1 == 0) {
            M2C_FIELD(arg0, u8 *, 0x36A) = (u8) (temp_a0 & 0xEF);
        } else {
            M2C_FIELD(arg0, u8 *, 0x36B) = (u8) (temp_v1 - 1);
            M2C_FIELD(arg0, u8 *, 0x36A) = (u8) (M2C_FIELD(arg0, u8 *, 0x36A) | 0x10);
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0x36B) = 0xB4U;
        if ((u32) (M2C_FIELD(arg0, s32 *, 0x80) + 0xFFFF7FFF) <= 0xA17FFEU) {
            D_800B5274 = *(ActorVector *)&D_800B51C4;
            M2C_FIELD(arg0, ActorVector *, 0xC4) = M2C_FIELD(arg0, ActorVector *, 0x190);
            if ((func_80030628(arg0, player, arg0 + 0x34C, arg0 + 0x354, M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(arg0, s16 *, 0x322)) & 2) && (M2C_FIELD(arg0, s8 *, 0x36C) == 0)) {
                M2C_FIELD(arg0, s8 *, 9) = 1;
                M2C_FIELD(arg0, s8 *, 0x36E) = 0;
                M2C_FIELD(arg0, s8 *, 0x36D) = 3;
            }
        }
    }
    if (M2C_FIELD(state, u8 *, 0x62) & 0x14) {
        M2C_FIELD(state, s16 *, 0x1A) = (s16) (((u16) M2C_FIELD(state, s16 *, 0x1A) + func_80031BEC(arg0 + 0x14, player + 0x14, (M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(state, s16 *, 0x1A)) & 0xFFF, 0x10)) & 0xFFF);
        func_8010B548(arg0);
    }
}

extern s16 D_800B51C6;
extern s16 D_800B51C8;
s32 SquareRoot0(s32);
void func_80030968(void *, void *, s32, s32, s32);
s32 rcos(s32);
s32 rsin(s32);

/* Firing step of the second walker type. Turns its gun a little toward the
 * player, launches a homing shot from the muzzle with a flash, and picks the
 * shot's target: the player if the line of fire is clear, otherwise a point
 * straight behind itself at the player's distance. Then it uses up one shot
 * and moves to step 2. */
void func_8010B0A8(u8 *actor) {
    u8 *body = actor + 0x308;
    u8 *player = Player_work;
    u8 *shot;
    u8 *flash;
    s32 c;

    if (*(s8 *)(body + 0x65) != 0) {
        *(s16 *)(body + 0x1A) = (*(u16 *)(body + 0x1A) + func_80031BEC(actor + 0x14, player + 0x14, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) & 0xFFF, 0x10)) & 0xFFF;
        shot = func_80031518();
        if (shot != NULL) {
            Sound_call2(0x148, actor + 0x14);
            shot[0] = 3;
            shot[2] = 1;
            shot[4] = 0;
            shot[0xF] = 3;
            *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x198);
            *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x19A);
            *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x19C);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
            *(ActorVector *)(Player_work + 0xC4) = *(ActorVector *)(player + 0x14);
            *(ActorVector *)(actor + 0xC4) = *(ActorVector *)(actor + 0x190);
            if (func_80030628(actor, player, body + 0x44, body + 0x4C, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) & 2) {
                D_800B5274.x = *(s16 *)(player + 0x14);
                D_800B5276 = D_800B51C6 - 0x50;
                D_800B5278 = D_800B51C8;
            } else {
                *(u32 *)(actor + 0x80) = SquareRoot0(*(u32 *)(actor + 0x80));
                c = rcos(*(s16 *)(actor + 0x56) + 0x800 + *(s16 *)(body + 0x1A));
                D_800B5274.x = *(s16 *)(actor + 0x14) + ((rsin(*(s16 *)(actor + 0x56) + 0x800 + *(s16 *)(body + 0x1A)) * *(u32 *)(actor + 0x80)) >> 12);
                D_800B5276 = D_800B51C6 - 0x50;
                D_800B5278 = *(s16 *)(actor + 0x18) + ((c * *(u32 *)(actor + 0x80)) >> 12);
            }
            func_80030968(shot, player, *(s16 *)(body + 0x5E), 0, 0xAC);
            func_8010B548(actor);
            flash = func_80031618();
            if (flash != NULL) {
                flash[0] = 3;
                flash[2] = 0x83;
                flash[3] = 0;
                *(s16 *)(flash + 0x1C) = *(s16 *)(actor + 0x198);
                *(s16 *)(flash + 0x1E) = *(s16 *)(actor + 0x19A);
                *(s16 *)(flash + 0x20) = *(s16 *)(actor + 0x19C);
            }
        }
        body[0x66] = 0x46;
        body[0x65]--;
        actor[0x9] = 2;
    }
}

void func_8010B374(void *arg0) {
    u8 temp_v0;
    void *state;
    u8 *player;

    state = arg0 + 0x308;
    player = Player_work;
    if ((M2C_FIELD(arg0, u8 *, 0x36A) & 0x14) && ((u8) M2C_FIELD(arg0, u8 *, 0x36E) < 0x3CU)) {
        M2C_FIELD(arg0, s16 *, 0x322) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x322) + func_80031BEC(arg0 + 0x14, player + 0x14, (M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(arg0, s16 *, 0x322)) & 0xFFF, 0x10)) & 0xFFF);
        func_8010B548(arg0);
    }
    temp_v0 = M2C_FIELD(state, u8 *, 0x66);
    if (temp_v0 == 0) {
        if (M2C_FIELD(state, s8 *, 0x65) != 0) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
            return;
        }
        M2C_FIELD(state, s8 *, 0x65) = 3;
        M2C_FIELD(state, s8 *, 0x64) = 0x3C;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        return;
    }
    M2C_FIELD(state, u8 *, 0x66) = (u8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B444);
s32 func_80030D30(void *, void *, s32, s32, s32);
void func_8010B710(void *, s32, s32);
void func_8010B768(void *, s32, s32);
void func_8010B7C0(void *, s32, s32);
void func_8010B804(void *, s32, s32);

/* Turns the second walker's head toward the player. On a frame where the
 * head angle was not yet refreshed it takes a new aim angle; otherwise it
 * works from the stored one. Either way, when the old and new angles lie in
 * opposite halves of the circle it picks the routine for crossing the
 * front or the back. */
void func_8010B548(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x308;
    u8 *player = (u8 *)&Player_work;
    s16 from;
    s16 to;

    if (*(s32 *)(actor + 0x348) == *(s32 *)(actor + 0x80)) {
        if (*(s16 *)(actor + 0x368) != *(s16 *)(actor + 0x328)) {
            to = *(s16 *)(actor + 0x328) & 0xFFF;
            from = *(s16 *)(actor + 0x368) & 0xFFF;
            if (from >= 0 && from < 0x800) {
                if (to >= 0x800 && to < 0xFFF) {
                    func_8010B710(actor, from, to);
                } else {
                    func_8010B768(actor, from, to);
                }
            }
            if (from >= 0x800 && from < 0xFFF) {
                if (to >= 0 && to < 0x800) {
                    func_8010B710(actor, from, to);
                } else {
                    func_8010B768(actor, from, to);
                }
            }
        }
    } else {
        from = *(s16 *)(actor + 0x328) & 0xFFF;
        *(ActorVector *)(player + 0xC4) = *(ActorVector *)&D_800B51C4;
        to = *(s16 *)(actor + 0x328) = *(s16 *)(actor + 0x368) = func_80030D30(actor + 0x198, player + 0xC4, *(s16 *)(actor + 0x366), 0, 0xAC) & 0xFFF;
        if (from >= 0 && from < 0x800) {
            if (to >= 0x800 && to < 0xFFF) {
                func_8010B7C0(actor, from, to);
            } else {
                func_8010B804(actor, from, to);
            }
        }
        if (from >= 0x800 && from < 0xFFF) {
            if (to >= 0 && to < 0x800) {
                func_8010B7C0(actor, from, to);
            } else {
                func_8010B804(actor, from, to);
            }
        }
    }
    *(s32 *)(body + 0x40) = *(s32 *)(actor + 0x80);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B710);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B768);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B7C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B804);

extern void (*D_801161D8[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_8010B848(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801161D8[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488(actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void func_800322A8();

// Spawns the actor above the floor with a random drift and timer.
void func_8010B938(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    func_800322A8(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void func_8010BB90(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_8010BA38(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_8010BB90(actor);
}

/* Track the target point: wait until out of range, then turn until reached. */
void func_8010BA90(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *target = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = func_800302E4((void *)pos, (void *)target) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(pos, target, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_8010BC6C((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_8010BB90((void *)work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BB70);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BB90);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BC6C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BCC0);
extern s32 (*D_80116208[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE60(void *arg0) {
    s32 var_v1;
    void *var_v0;

    D_80116208[M2C_FIELD(arg0, u8 *, 8)]();
    var_v1 = 5;
    var_v0 = arg0 + 0x490;
    M2C_FIELD(arg0, s32 *, 0x454) = 0;
    M2C_FIELD(arg0, s32 *, 0x490) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A0) = 0;
    do {
        M2C_FIELD(var_v0, s32 *, 0x90) = 0;
        var_v1 -= 1;
        var_v0 -= 0x10;
    } while (var_v1 >= 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BECC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010C0A0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CB1C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CBB4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CBBC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CE0C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CFE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010D2F4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010D6C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010DAA8);
M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Swing_Camera2(M2C_UNK, M2C_UNK, M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DC08(void *arg0) {
    s32 temp_v1;
    u8 temp_a0;
    void *temp_s0;

    temp_a0 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_v1 = temp_a0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0xC;
        return;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 + 1);
            M2C_FIELD(arg0, s8 *, 0xAC) = 8;
            return;
        }
        return;
    case 2:
        if (M2C_FIELD(arg0, s8 *, 0xA6) != 0) {
            temp_s0 = arg0 + 0x14;
            Sound_call2(0x151, temp_s0);
            Swing_Camera2(0x10, 0x400, 0x2000, temp_s0);
        }
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0xB;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, u16 *, 0x440) = (u16) (M2C_FIELD(arg0, u16 *, 0x440) | 1);
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010DD20);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E164);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E254);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E584(void *arg0) {
    M2C_FIELD(arg0, s8 *, 172) = 10;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E590);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E8A0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E95C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E9C8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EB40);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EBE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010ED90);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EE60);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EF3C);
M2C_UNK func_8010CB1C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F0D4(void) {
    func_8010CB1C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010F0F4);
RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010F1F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010F774);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010FA0C);

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010FA88(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010FBD0);
/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_801163EC[])();

void func_8010FCB8(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801163EC[actor[8]](actor);
}

extern u8 D_801163D4[], D_801163E0[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010FD54(Hazard *hazard) {
    hazard->flags |= 0x22;
    hazard->spin = 0;
    if (!(hazard->options & 1)) {
        hazard->u = 0x40;
        hazard->v = 0x80;
        if (!(hazard->options & 0x10)) {
            hazard->color = 0x2C808080;
        } else {
            hazard->color = 0x2C6060C0;
        }
        hazard->texture = 0x3D08000E;
    } else {
        if (!(hazard->options & 8)) {
            hazard->u = D_801163D4[0];
            hazard->v = D_801163D4[1];
        } else {
            hazard->u = D_801163E0[0];
            hazard->v = D_801163E0[1];
        }
        hazard->color = 0x2C808080;
        hazard->texture = 0x3D48000E;
    }
    hazard->drawX = hazard->pos.x;
    hazard->drawY = hazard->pos.y;
    hazard->drawZ = hazard->pos.z;
    if (!(hazard->options & 2)) {
        hazard->radius = 0x20;
        if (!(hazard->options & 0x10)) {
            hazard->power = 4;
        } else {
            hazard->power = 0x20;
        }
    } else {
        hazard->radius = 0x10;
        hazard->power = 8;
    }
    if (hazard->options & 0x20) {
        hazard->lifetime = 75;
    } else {
        hazard->lifetime = 240;
    }
    hazard->x10 = 0;
    hazard->x78 = 0;
    hazard->hit = 0;
    func_800341BC(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (func_80049C24(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

void func_8002CA10(void *, s32, s32, s32);
void func_80037738(s32, s32);
extern u8 D_801163D5[], D_801163E1[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void func_8010FF18(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_801163D4[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801163D5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_801163E0[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801163E1[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        func_8002CA10(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        func_80030150(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        func_800318D8(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        func_800341BC(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = func_80049C24(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            func_80037738(hit, 0x28);
        }
    }
}

void *func_80031618(void);
void func_800318D8(void *work);
void func_801101EC(u8 *work, u8 *spawned);
void func_8011022C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_80110180(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_801101EC(work, spawned);
        } else {
            func_8011022C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801101EC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011022C);

void func_8011025C(u8 *work) {
    D_80116410[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110298);
ActorVector func_8011092C(u8 *actor);
void func_80110AC4(u8 *actor);

/* Leaper, step 0 of its jump. Counts the frame and keeps the last position.
 * On the first pass it picks where to land and plays the launch sound; after
 * that it flies. */
void func_8011038C(u8 *actor) {
    *(s32 *)(actor + 0xCC) += 1;
    *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18);
    if (actor[0xB] == 0) {
        actor[0xC] = 1;
        actor[0x8]++;
        *(ActorVector *)(actor + 0xA4) = func_8011092C(actor);
        Sound_call2(0xF1, actor + 0x14);
    } else {
        func_80110AC4(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110438);
void func_80110D60(u8 *actor);

/* One frame of the leap flash. For the first four frames its colour fades
 * from bright green; after that it goes dark and stops being drawn. Ends
 * itself once every spark has finished, otherwise draws the sparks. */
void func_80110878(u8 *actor) {
    u8 red;
    u8 green;
    u8 blue;

    if (*(u32 *)(actor + 0xCC) < 4) {
        red = 0x40 - *(u32 *)(actor + 0xCC) * 0x10;
        green = 0xE0 - *(u32 *)(actor + 0xCC) * 0x38;
        blue = red;
        *(s32 *)(actor + 0x8C) = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        *(s32 *)(actor + 0x8C) = 0x2E000000;
        actor[0] &= ~2;
    }
    (*(s32 *)(actor + 0xCC))++;
    if (actor[0xB] == 0) {
        func_800318D8(actor);
    } else {
        func_80110D60(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011092C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110A0C);
typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark D_80116420[24];

/* Leaper in flight: draws its ring of 24 sparks. Each spark lives for 16
 * frames from its own start frame, closing in on the body while it turns
 * and brightens. When a spark ends, one pending step is used up. */
void func_80110AC4(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = *(s32 *)(actor + 0xCC);
        if (D_80116420[i].start < frame && frame < D_80116420[i].start + 0x10) {
            prim = func_8002D464();
            frame = *(s32 *)(actor + 0xCC) - D_80116420[i].start;
            angle = (D_80116420[i].angle + frame * 0x18) & 0xFFF;
            rise = D_80116420[i].height - frame * (D_80116420[i].height / 16);
            radius = D_80116420[i].radius - frame * (D_80116420[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x40;
            prim[8] = 0;
        }
        if (frame == D_80116420[i].start + 0x10) {
            actor[0xB]--;
            *(u16 *)(actor + 0x98) += 8;
        }
    }
}

/* Draws the 24 leap sparks. Each one waits for its start frame, growing
 * slowly; for the 16 frames after that it grows at half the rate and fades.
 * A spark that reaches its last frame is counted off. */
void func_80110D60(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if (*(u32 *)(actor + 0xCC) < D_80116420[i].start + 0x10) {
            prim = func_8002D464();
            if (*(u32 *)(actor + 0xCC) < D_80116420[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = D_80116420[i].angle;
                rise = (D_80116420[i].height / 16) * *(u32 *)(actor + 0xCC);
                radius = (D_80116420[i].radius / 16) * *(u32 *)(actor + 0xCC);
            } else {
                elapsed = *(u32 *)(actor + 0xCC) - D_80116420[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = D_80116420[i].angle;
                rise = D_80116420[i].start * (D_80116420[i].height / 16);
                radius = D_80116420[i].start * (D_80116420[i].radius / 16);
                rise += elapsed * (D_80116420[i].height / 32);
                radius += elapsed * (D_80116420[i].radius / 32);
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x30;
            prim[8] = 0;
        }
        if (*(u32 *)(actor + 0xCC) == D_80116420[i].start + 0x10) {
            actor[0xB]--;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011105C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111118);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801112C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801113CC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801114D0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111680);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111788);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111864(void *arg0) {
    func_800341BC(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0xC4, 0x04000005, 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801118B4);
extern void (*D_80116530[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void func_8011191C(UpdateActor *actor) {
    u16 pos[4];

    D_80116530[actor->routine](actor);
    if (!(actor->pad3[0] & 1)) {
        actor->padE[1]++;
    }
    if ((s8) actor->padE[1] == 6) {
        actor->padE[1] = 0;
    }
    pos[0] = M2C_FIELD(actor, u16 *, 0x90);
    pos[1] = M2C_FIELD(actor, u16 *, 0x92);
    pos[2] = M2C_FIELD(actor, u16 *, 0x94);
    if (!(actor->pad3[0] & 1)) {
        if (actor->padA[0] != 0) {
            func_800341BC(pos, 0x20, 0, 0x4000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        } else {
            func_800341BC(pos, 0x20, 0, 0x8000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        }
        func_80051BAC(actor);
    }
    func_8002C8CC(actor, 0x3C, 0x200, 0);
}

extern TextureOffset D_80116500[], D_80116518[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_8011239C(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80111A44(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
    object->speedX = (u32)(-rsin(object->angle) * object->launchSpeed) >> 4;
    object->speedY = -object->launchLift << 8;
    object->speedZ = (u32)(-rcos(object->angle) * object->launchSpeed) >> 4;
    object->accelX = 0;
    object->accelY = 0x200;
    object->accelZ = 0;
    object->launchSpeed = 0;
    object->texture = 0x3D48000E;
    object->color = 0x2C808080;
    func_80030150(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    func_80030150(&object->prevFixed, &object->prevPos);
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = D_80116518[object->frame].u;
        object->v = D_80116518[object->frame].v;
    } else {
        object->u = D_80116500[object->frame].u;
        object->v = D_80116500[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_8011239C(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 D_800B5206;
s32 func_80112638(ThrownObject *);
void func_8011272C(ThrownObject *object, void *request);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void func_80111C3C(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &D_800B5206;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (!(obj->launchSpeed & 0x1C000000)) {
            goto alive;
        }
        goto burst;
    } else if (obj->launchSpeed & 0x1A000000) {
        goto burst;
    }
alive:
    obj->launchSpeed = 0;
    if (!(obj->kind & 1)) {
        if (obj->x7C == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = func_80031618();
        if (effect != NULL) {
            func_8011272C(obj, effect);
        }
        obj->flags = 0;
        func_800318D8((s32)obj);
        return;
    }
    obj->x7C = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = D_80116518[obj->frame].u;
        obj->v = D_80116518[obj->frame].v;
    } else {
        obj->u = D_80116500[obj->frame].u;
        obj->v = D_80116500[obj->frame].v;
    }
    func_80112638(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    if (func_8011239C(obj)) {
        obj->routine = 3;
        obj->xD = 0;
    }
    if (obj->xC >= 0x96) {
        obj->routine = 3;
        obj->xD = 0;
    } else {
        obj->xC++;
    }
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    obj->pad75[1] = 0;
}

/* Turns the object into a sprite at its position, spawns the follow-up and removes it. */
void func_80111EB0(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_80116518[obj->frame].u;
        obj->v = D_80116518[obj->frame].v;
    } else {
        obj->u = D_80116500[obj->frame].u;
        obj->v = D_80116500[obj->frame].v;
    }
    obj->radius = 0x20;
    work = func_80031618();
    if (work != NULL) {
        func_8011272C(obj, work);
    }
    obj->flags = 0;
    func_800318D8((s32)obj);
}

/* Bursts a thrown object: hands its sprite to a free effect and removes it.
   Written out at each place it happens, as the original was: the compiler
   merges the copies, and the way it merges them is what gives the original
   layout. One shared `goto` target merges the other way round and does not match. */
#define BURST_THROWN_OBJECT(obj, effect) \
    effect = func_80031618(); \
    if (effect != NULL) { \
        func_8011272C(obj, effect); \
    } \
    obj->flags = 0; \
    func_800318D8((s32)obj)

/* A thrown object lying on the ground. A hit sends it flying away from the
   player again; a destroying hit, or the end of its time, bursts it. Near the
   end of its time it flashes, faster in the last half. */
void func_80111FBC(ThrownObject *obj) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 *facing;
    void *effect;
    s8 timer;
    s16 every;

    if (obj->launchSpeed & 0x20000000) {
        facing = &D_800B5206;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (obj->launchSpeed & 0x1C000000) {
            obj->launchSpeed = 0;
            BURST_THROWN_OBJECT(obj, effect);
            return;
        }
    } else if (obj->launchSpeed & 0x1A000000) {
        obj->launchSpeed = 0;
        BURST_THROWN_OBJECT(obj, effect);
        return;
    }
    obj->launchSpeed = 0;
    if (*(s32 *)&obj->speedX != 0 || obj->speedZ != 0) {
        if (obj->kind & 0x80) {
            obj->u = D_80116518[obj->frame].u;
            obj->v = D_80116518[obj->frame].v;
        } else {
            obj->u = D_80116500[obj->frame].u;
            obj->v = D_80116500[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    func_80112638(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    func_8011239C(obj);
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    timer = obj->xD;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->xD++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

#include "stage_effect_vec.h"
/* Start the effect sprite: colour, position history and texture frame. */
void func_80112250(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    func_80030150(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = D_80116518[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80116518[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_80116500[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80116500[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void func_80031930(void *);
void func_8004AC8C(void *, s32);
void func_80112784(ThrownObject *, void *);

/* Handles what a thrown object touched this frame. On the floor it bounces at
   five eighths of its speed, or stops when it is slow. It makes its sound and
   a puff of dust with its own sprite. Returns 1 once it has come to rest. */
s16 func_8011239C(ThrownObject *object) {
    s16 landed = 0;
    s32 touched = func_8004B414((void *)object);
    LandingEffect *effect;

    if (touched != 0) {
        if (touched & 0x1000) {
            if (ABS_BY_SIGN(object->speedY) <= 0xA00) {
                landed = 1;
                object->speedX = 0;
                object->speedY = 0;
                object->speedZ = 0;
                object->accelX = 0;
                object->accelY = 0;
                object->accelZ = 0;
            } else {
                object->speedY = ABS_BY_SIGN(object->speedY * 0xA0) >> 8;
                object->speedX >>= 1;
                object->speedZ >>= 1;
            }
            if (*(s8 *)&D_800C1B60 == 0xB && object->pos.y == -1) {
                func_80031930(object);
                Sound_call2(0x102, &object->pos);
                effect = (LandingEffect *)func_80031618();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                func_80112784(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = (LandingEffect *)func_80031618();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (*(s8 *)&D_800C1B60 != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = (LandingEffect *)func_80031618();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&object->texture;
            }
        }
        func_8004AC8C(&object->speedX, touched);
    }
    return landed;
}

#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Accelerates, clamps the speed and moves the object. */
s32 func_80112638(ThrownObject *object) {
    W4A(0x44) += W4A(0x4C);
    W4A(0x46) += W4A(0x4E);
    W4A(0x48) += W4A(0x50);
    if (W4S(0x44) < -0x6000) {
        W4S(0x44) = -0x6000;
    } else if (W4S(0x44) > 0x6000) {
        W4S(0x44) = 0x6000;
    }
    if (W4S(0x46) < -0x6000) {
        W4S(0x46) = -0x6000;
    } else if (W4S(0x46) > 0x6000) {
        W4S(0x46) = 0x6000;
    }
    if (W4S(0x48) < -0x6000) {
        W4S(0x48) = -0x6000;
    } else if (W4S(0x48) > 0x6000) {
        W4S(0x48) = 0x6000;
    }
    W4L(0x1C) += W4S(0x44) << 8;
    W4L(0x20) += W4S(0x46) << 8;
    W4L(0x24) += W4S(0x48) << 8;
    W4A(0x14) = W4A(0x14);
    W4A(0x16) = W4A(0x16);
    W4A(0x18) = W4A(0x18);
}

#include "stage_w5_request.h"

/* Fills an effect request at the object's position. */
void func_8011272C(ThrownObject *object, void *request) {
#define work ((W5Source *)object)
#define req ((W5Request *)request)
    req->kind = 5;
    req->size = 0x80;
    if (work->state == 0) {
        req->type = 0x42;
    } else {
        req->type = 2;
    }
    req->pos = work->pos;
#undef work
#undef req
}

#include "stage_drop_pos.h"

/* Fills an effect request at the object's position. */
void func_80112784(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

void func_801127C0(u8 *work) {
    D_80116544[work[0x8]](work);
}

extern u8 Player_work[];
s32 func_80030254(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80113A3C;
typedef struct { s32 w[4]; } Words4_80113A3C;

/* Sets up a shot's sprite, then aims its velocity according to its kind. */
void func_801127FC(u8 *obj) {
    u8 *player = Player_work;

    *(s32 *)(obj + 0x88) = 0x3D08000E;
    *(s32 *)(obj + 0x8C) = 0x2C808080;
    *(s32 *)(obj + 0x10) = 0;
    *(s32 *)(obj + 0x78) = 0;
    obj[0] |= 0x22;
    *(s16 *)(obj + 0x90) = *(s16 *)(obj + 0x14) = *(s32 *)(obj + 0x1C) >> 16;
    *(s16 *)(obj + 0x92) = *(s16 *)(obj + 0x16) = *(s32 *)(obj + 0x20) >> 16;
    *(s16 *)(obj + 0x94) = *(s16 *)(obj + 0x18) = *(s32 *)(obj + 0x24) >> 16;
    *(Words4_80113A3C *)(obj + 0x34) = *(Words4_80113A3C *)(obj + 0x1C);
    *(Bytes8_80113A3C *)(obj + 0x2C) = *(Bytes8_80113A3C *)(obj + 0x14);
    obj[0x96] = 0xE0;
    obj[0x97] = 0x20;
    *(s16 *)(obj + 0x98) = 0x20;
    obj[0xD] = 0x14;
    *(s16 *)(obj + 0x9A) = 0;
    switch (obj[3]) {
    case 3:
        *(s16 *)(obj + 0x98) = 0x30;
        *(s32 *)(obj + 0x8C) = 0x2C8080FF;
        obj[0xD] = 0x28;
    case 0:
        obj[8] = 1;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xB] = 0x78;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = (u32)(-rsin(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(obj + 0x16)) / ((func_80030254(obj, player) + 0x24) / 36);
        *(s16 *)(obj + 0x48) = (u32)(-rcos(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        break;
    case 1:
        obj[8] = 2;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = 0x200;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    case 2:
        obj[8] = 3;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x44) = *(s8 *)(obj + 0xC) << 4;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    }
    if (func_80049C24(obj)) {
        func_800318D8(obj);
    }
    *(s32 *)(obj + 0x9C) = 0;
    Sound_call2(0x1AF, obj + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80112AC8);

extern u8 D_80116558[];
void func_8002FEA4(void *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80112D24(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        func_800318D8(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80116558[shot->frame];
        shot->v = D_80116558[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        func_8002FEA4(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = func_80031618();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        func_800341BC(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80116558[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80112F3C(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        func_800318D8(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80116558[shot->frame];
        shot->v = D_80116558[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        func_8002FEA4(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = func_80031618();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        func_800341BC(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113154);
M2C_UNK func_80051BAC(void *);
extern s32 (*D_8011656C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113174(void *arg0) {
    D_8011656C[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

s32 func_80113744(void *arg);
s32 func_80113888(void *, s32);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
extern u8 D_80116560[];
void func_800354E0(s32);
s32 func_80037634(void *, s32);
s32 func_80039B80(void);

typedef struct { s16 x, y, z, pad; } Vec16_80126990;
typedef struct { s32 x, y, z, pad; } Vec32_80126990;
typedef struct { u16 lo; s16 hi; } Halves_80126990;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_80126990 pos;
    Vec32_80126990 fixed;
    Vec16_80126990 prevPos;
    Vec32_80126990 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
} Shot_80126990;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_80126990(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Starts a shot. It aims along the shooter's heading, or at the player when
   bit 0x40 of `opts` is clear; the aim is then spread at random, more widely
   on a harder setting (D_800B56B8). The speed comes from turning a unit vector
   by that aim, and is higher from the third level of D_800B56B7 on. Last, the
   position words are filled in and the shot is handed to the engine.
   The switch has a `case 2` beside `default`: with only two case values the
   compiler tests them one after the other, and the original has the three-way
   tree (the middle value first).
   The order of the first five statements and of the three stores into `dir`
   is the original's: both show in the order of the instructions. */
void func_801131C4(Shot_80126990 *shot) {
    Vec16_80126990 rot;
    Vec32_80126990 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = D_80116560;
    shot->x6 |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        func_800354E0(shot->aim);
        rot.x = func_80039B80();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_80126990(7, 4);
    } else {
        switch (D_800B56B8) {
        case 0:
            SPREAD_80126990(3, 2);
            break;
        case 1:
            SPREAD_80126990(7, 4);
            break;
        case 2:
        default:
            SPREAD_80126990(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, (s32 *)&dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->x7C = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_80126990 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_80126990 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_80126990 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    func_8002F9C4((s32)shot, 0);
    shot->kind = 0x2E;
    shot->xB = func_80037634(&Player_work, 2);
    shot->routine++;
    func_80113888(shot, 0);
    func_80113744(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

s32 func_80037694(void *, s32);
s32 func_80113744(void *);
s32 func_80113888(void *, s32);

/* Move the shot until it hits something or its lifetime runs out. */
void func_801135CC(u8 *work) {
    u8 life;

    if (func_80037694(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        func_80113888(work, 1);
        return;
    }
    M2C_FIELD(work, ActorFixed *, 0x34) = M2C_FIELD(work, ActorFixed *, 0x1C);
    M2C_FIELD(work, ActorVector *, 0x2C) = M2C_FIELD(work, ActorVector *, 0x14);
    life = work[0xB];
    work[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(work, s32 *, 0x1C) += M2C_FIELD(work, s16 *, 0x44) << 8;
        M2C_FIELD(work, s32 *, 0x20) += M2C_FIELD(work, s16 *, 0x46) << 8;
        M2C_FIELD(work, s32 *, 0x24) += M2C_FIELD(work, s16 *, 0x48) << 8;
        M2C_FIELD(work, u16 *, 0xAC) = M2C_FIELD(work, u16 *, 0x14) = M2C_FIELD(work, u16 *, 0x1E);
        M2C_FIELD(work, u16 *, 0xAE) = M2C_FIELD(work, u16 *, 0x16) = M2C_FIELD(work, u16 *, 0x22);
        M2C_FIELD(work, u16 *, 0xB0) = M2C_FIELD(work, u16 *, 0x18) = M2C_FIELD(work, u16 *, 0x26);
    } else {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        return;
    }
    func_80113744(work);
}

extern s8 D_800B5321;
s32 func_800375D4(void *, s32);
void func_8003430C(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_80113744(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = func_800375D4(Player_work, 2);

    mirrored.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    mirrored.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    mirrored.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        mode = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        mode = 0x8000005;
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    } else {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113888);
/* Fades the flash down and moves it. */
void func_80113988(u8 *actor) {
    u8 *parent = *(u8 **)(actor + 0x2C);
    s8 step;
    s32 level;

    if (--*(s8 *)(actor + 0xD) == 0 || parent[8] == 2) {
        actor[0xD] = 0;
        actor[8]++;
    }
    step = *(s8 *)(actor + 0xF);
    level = *(s8 *)(actor + 0xD);
    *(s32 *)(actor + 0x18) = level + (level << 8) + (level << 16) + 0x2E000000;
    *(u16 *)(actor + 0x24) += step;
    *(u16 *)(actor + 0x1E) += *(s32 *)(actor + 0x28);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113A14);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113A48);

void func_80113A68(u8 *work) {
    D_80116574[work[0x8]](work);
}

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_80113AA4(u8 *work) {
    s32 unused[1];
    s32 i;
    u8 *part;

    if (++work[0xB] == 8) {
        part = func_80031618();
        if (part != NULL) {
            part[0] = 1;
            part[3] = 1;
            part[6] = work[6];
            part[0xC] = 0;
            part[0xD] = (rand() & 7) * 2 + 0x40;
            M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) + (rand() & 0xF);
            M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
            M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) + (rand() & 0xF);
            M2C_FIELD(part, s32 *, 0x14) = 0x3D48004E;
            part[0x22] = ((rand() & 3) << 5) + 0x20;
            part[0x23] = 0;
            M2C_FIELD(part, s16 *, 0x24) = (s8)work[0xE];
            part[0xF] = work[0xF];
            M2C_FIELD(part, s32 *, 0x28) = M2C_FIELD(work, s32 *, 0x28);
            M2C_FIELD(part, u8 **, 0x2C) = work;
            for (i = 0; i < M2C_FIELD(work, u16 *, 0x26); i++) {
                func_80113A68(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void func_80031988(void *work);
void func_80113AA4(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_80113BEC(u8 *work) {
    if (work[0x3] == 1) {
        func_80113A68(work);
    } else if (work[0x8] != 2) {
        func_80113AA4(work);
    } else {
        func_80031988(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
u8 *func_80113C4C(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
    s32 pad[1];
    s32 i;
    u8 *work = func_80031618();

    if (work != NULL) {
        work[0] = 1;
        work[2] = 0;
        work[3] = 0;
        work[0xC] = 0;
        work[0xE] = type;
        work[0xF] = variant;
        *(u16 *)(work + 0x1C) = position[0];
        *(u16 *)(work + 0x1E) = position[1];
        *(u16 *)(work + 0x20) = position[2];
        *(s16 *)(work + 0x26) = frames;
        if (flag != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < frames; i++) {
            func_80113AA4(work);
        }
    }
    return work;
}

void func_80113D54(u8 *work) {
    D_80116580[work[0x8]](work);
}

RODATA_FILE(02);
#include "stage_effect_init.h"
void func_80113D90(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80114020(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_80114084(ColorFade *fade) {
    switch (fade->state) {
    case 0:
        fade->state = 1;
        switch (fade->kind) {
        case 0:
            fade->color = 0x2E000080;
            fade->step = 8;
            break;
        case 1:
            fade->color = 0x2E008000;
            fade->step = 0x800;
            break;
        case 2:
            fade->color = 0x2E008080;
            fade->step = 0x808;
            break;
        }
    case 1:
        if (fade->level >= 0x20) {
            fade->state = 2;
            fade->level = 0;
        } else {
            fade->level += 6;
            fade->color += fade->step;
        }
        break;
    case 2:
        break;
    }
}

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_80114168(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_801141BC(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_8011422C(u8 *work) {
    D_80116594[work[0x3]](work);
}

RODATA_FILE(03);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80114268);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801143F8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80114580);
