#include "common.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_talk_update.h"
#include "auto_draft.h"

/* Split from Code801002EC.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_801059CC and no later than func_80108C68. */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} PosXYZ;
typedef struct WORK {
    u8      pad0[0xA];
    u8      xA;                  /* 0x00A routine/step byte */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E swing amplitude (units of 8) */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     x46;                 /* 0x046 */
    s16     x48;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
    s16     x350;                /* 0x350 countdown timer / turn rate */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     x35C;                /* 0x35C direction flag */
    s16     x35E;                /* 0x35E swing counter */
    s16     x360;                /* 0x360 */
    s16     x362;                /* 0x362 second direction flag */
    s16     x364;                /* 0x364 */
    s16     x366;                /* 0x366 swing limit / target step */
} WORK;
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;
typedef struct BOSS_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 top-level state */
    u8      step;                /* 0x009 sub-state */
    u8      phase;               /* 0x00A intro/spawn phase counter */
    u8      padB[0x14 - 0xB];
    s16     pos[4];              /* 0x014 position (passed by address) */
    u8      pad1C[0x46 - 0x1C];
    s16     pitch;               /* 0x046 */
    u8      pad48[0x56 - 0x48];
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetPitch;         /* 0x066 */
    u8      pad68[0xAC - 0x68];
    u8      flags;               /* 0x0AC */
    u8      padAD[0x348 - 0xAD];
    u16     timer;               /* 0x348 frame counter (u16: andi+sltiu) */
    s16     targetAngle;         /* 0x34A */
    s16     wobble;              /* 0x34C odd 1..0x7F */
} BOSS_WORK;
typedef struct EFFECT_REQ {
    u8      x0;                  /* 0x000 effect kind */
    u8      pad1;
    u8      x2;                  /* 0x002 sub-kind / flags */
    u8      x3;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x1C;                 /* 0x01C X */
    s16     x1E;                 /* 0x01E Y (-1 = use default) */
    s16     x20;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;
s32  Sce_flag_test(s32 id);
extern void (*D_8011489C[])(u8 *);
extern void (*D_801148E8[])(u8 *);
extern void (*D_80114920[])(u8 *);
extern void (*D_8011494C[])(u8 *);
extern void (*D_80114964[])(u8 *);
extern void (*D_80114A80[])(u8 *);
extern s32  rand(void);
extern s32  func_80048C60(void *);
extern u8   D_800B51C4[];

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80108C68);

void func_80108FC4(UpdateActor *arg0) {
    u32 distance;
    s32 step;

    distance = func_80030254(&Player_work, arg0);
    step = arg0->step;
    M2C_FIELD(arg0, u32 *, 0x350) = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            func_800322A8(arg0, 4, 0);
            arg0->padA[1] = 0;
            arg0->step += 1;
            return;
        }
        return;
    case 1:
        if (arg0->seqCode < 0) {
            func_800322A8(arg0, 0, 0);
            arg0->routine = 1;
            arg0->step = 0;
            arg0->padA[1] = 0;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109074);

void func_8010924C(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010925C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109488);

/* Pick the actor's turn rate: random when no flags are set, else by flag. */
void func_801096CC(u8 *work, s32 flags) {
    s32 rate = M2C_FIELD(work, u16 *, 0x66);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        if (flags & 0x500) {
            rate = 0x10;
        }
        if (flags & 0xA00) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(work, s16 *, 0x66) = rate;
}

extern s32 D_800B5334;
extern s32 D_800A396C;
extern u8 D_800B526D;
s32 func_80031198(void *, void *);
void func_80039FAC(void *, s32, s32, s32);
typedef struct { s32 x, y, z; } LookTarget_80109748;
extern LookTarget_80109748 D_80114AA4;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_80109748;

/* If this actor is waiting for the camera, aims the camera at its head. */
s32 func_80109748(u8 *actor) {
    u8 *target = (u8 *)D_800B5334;
    PlayerHead_80109748 *player = (PlayerHead_80109748 *)&Player_work;

    if (target == actor) {
        ((struct { s32 p; } *)&D_800B5334)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_80109748 *)&Player_work)->state |= 0x40;
        D_80114AA4.x = *(s16 *)(target + 0x180);
        D_80114AA4.y = *(s16 *)(target + 0x182) - 0x20;
        D_80114AA4.z = *(s16 *)(target + 0x184);
        func_80039FAC((void *)&D_80114AA4, 0x100, func_80031198((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

// Applies gravity and snaps the actor to the floor once it lands.
void func_80109800(u8 *actor, s32 flags) {
    s32 floor = func_80048E6C(actor);
    s32 speed, y;

    if (!(flags & 0x1000)) {
        speed = *(u16 *)(actor + 0x46) + 4;
        y = *(u16 *)(actor + 0x16) + speed;
        *(s16 *)(actor + 0x16) = y;
        *(s16 *)(actor + 0x46) = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    *(s16 *)(actor + 0x16) = floor;
    *(s16 *)(actor + 0x46) = 0;
done:
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

void func_8010988C(BOSS_WORK *work, s32 enable) {
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            work->step = 0x14;
        }
    }
}

#include "stage_npc_actor.h"

extern struct PL_WORK2 Player_work;
void func_800322A8(void *, s32, s32);
s32 func_80030418(void *, void *, s16 *, u8 *);
extern ActorVector D_800B5274;

/* Steps toward the player while the chase timer is under 100. Returns 1 when
 * the timer is up or the step was blocked, 0 otherwise. A step that leaves it
 * standing 61 frames in a row turns it around and moves it to step 0x14. */
s32 func_801098FC(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 idle;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        D_800B5274 = *(ActorVector *)&D_800B51C4;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(func_80030418(actor, &Player_work, probe, hit) & 0x10)) {
            /* Not blocked: go back to the position saved at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                func_800322A8(actor, 0, 0);
                actor->xB = 0;
            } else {
                idle = actor->xB + 1;
                actor->xB = idle;
                if (idle >= 61) {
                    func_800322A8(actor, 1, 0);
                    actor->step = 0x14;
                    *(s16 *)((u8 *)actor + 0x34A) = ((u16)actor->rot.y + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

void func_80109A6C(u8 *work) {
    D_8011489C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109AA8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109E50);

void func_8010A2C8(EVE_WORK *evp) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A2D0(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A2F4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

void func_8010A324(EVE_WORK *evp) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A32C(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

M2C_UNK func_8010A518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A380(void) {
    func_8010A518();
}

M2C_UNK func_8010A518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A3A0(void) {
    func_8010A518();
}

void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_80114767[];
extern u8 D_80114769[];
/* Test this part's hit box using its table entry. */
void func_8010A3C0(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) func_800341BC)(
        actor + 0x14, D_80114767[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_80114769[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A468);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A518);

extern u8 D_80114894[][2];
s32 *func_8002D464();

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_8010A584(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_80114894[i][0];
        v = D_80114894[i][1];
        prim = func_8002D464();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(work + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(work + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_801148C0[])();

void func_8010A664(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801148C0[actor[8]](actor);
}

extern u8 D_801148A8[], D_801148B4[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010A700(Hazard *hazard) {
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
            hazard->u = D_801148A8[0];
            hazard->v = D_801148A8[1];
        } else {
            hazard->u = D_801148B4[0];
            hazard->v = D_801148B4[1];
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
extern u8 D_801148A9[], D_801148B5[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void func_8010A8C4(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_801148A8[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801148A9[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_801148B4[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801148B5[frame * 2];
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

EFFECT_REQ *func_80031618(void);
void func_800318D8(void *work);
void func_8010AB98(WORK *work, EFFECT_REQ *spawned);
void func_8010ABD8(WORK *work, EFFECT_REQ *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8010AB2C(u8 *work) {
    EFFECT_REQ *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010AB98((WORK *)work, spawned);
        } else {
            func_8010ABD8((WORK *)work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

void func_8010AB98(WORK *work, EFFECT_REQ *req) {
    req->x0 = 7;
    req->x2 = 0x80;
    req->x3 = 0x42;
    req->pos = work->pos;
}

void func_8010ABD8(WORK *work, EFFECT_REQ *req) {
    req->x0 = 3;
    req->x2 = 0x83;
    req->x3 = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    req->x1C = work->pos.x;
    req->x1E = -1;
    req->x20 = work->pos.z;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AC08);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010ACA4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AD74);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AE98);

M2C_UNK func_80051BAC(void *);
extern s32 (*D_801148E0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AF4C(void *arg0) {
    D_801148E0[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AF9C);

s32 func_80037694(void *, s32);
s32 func_8010B51C(void *);
s32 func_8010B660(void *, s32);

/* Move the shot until it hits something or its lifetime runs out. */
void func_8010B3A4(u8 *work) {
    u8 life;

    if (func_80037694(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        func_8010B660(work, 1);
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
    func_8010B51C(work);
}

extern s8 D_800B5321;
s32 func_800375D4(void *, s32);
void func_8003430C(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_8010B51C(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = func_800375D4(&Player_work, 2);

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

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B660);

void func_8010B760(u8 *work) {
    D_801148E8[work[0x8]](work);
}

void RotMatrixY(s32, void *);
s32 *func_8002D22C(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void func_8010B79C(u8 *actor) {
    s32 *prim;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    prim = func_8002D22C(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = prim;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *prim = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *prim = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *prim = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *prim = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BA54(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(D_800B51C4)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_80114904[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void func_8010BAC0(u8 *work) {
    s32 unused[4];
    s32 i;
    u8 *prim;

    if (work[0xB] != 0) {
        work[0xB]--;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x20) = (work[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        for (i = 0; i < 4; i++) {
            prim = M2C_FIELD(work, u8 **, 0x44) + i * 0xC;
            prim[1] += D_80114904[i][0];
            prim[3] += D_80114904[i][1];
            prim[5] += D_80114904[i][2];
            prim[7] += D_80114904[i][3];
        }
    } else {
        work[8]++;
    }
}

void func_8010BBE8(ENEMY_WORK *work) {
    if (func_80048C60(work->name) == func_80048C60(D_800B51C4)) {
        if (!Sce_flag_test(0x7B1)) {
            work->routine++;
            work->step = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80114904[][4];

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void func_8010BC54(SinkEffect *fx) {
    s32 pad[4];
    s32 i;

    if (fx->count < 0x18) {
        fx->count++;
        fx->matrix[0] = 0x1000;
        fx->matrix[1] = 0;
        fx->matrix[2] = 0x1000;
        fx->matrix[3] = 0;
        fx->matrix[4] = 0x1000;
        *(s16 *)&fx->matrix[2] = (fx->count << 12) / 24;
        RotMatrixY(fx->dir << 10, fx->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *p = &fx->prims[i];

            p->u0 -= D_80114904[i][0];
            p->v0 -= D_80114904[i][1];
            p->u1 -= D_80114904[i][2];
            p->v1 -= D_80114904[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

void func_8010BD78(EVE_WORK *evp) {
}

void func_8010BD80(EVE_WORK *evp) {
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 80) to the effect helper. */
extern s32 (*D_80114914[])();

void func_8010BD88(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_80114914[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x50;
    func_800341BC(&tmp, 0x64, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u16 D_800C1B60;
extern u8 D_80114930[];
/* Set up the object and apply the saved state of its story flags. */
void func_8010BE48(u8 *actor) {
    s32 unused[4];
    s8 index;

    actor[0] |= 6;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    *(s32 *) (actor + 0x18) = 0x1000;
    *(s32 *) (actor + 0x1C) = 0;
    *(s32 *) (actor + 0x20) = 0x1000;
    *(s32 *) (actor + 0x24) = 0;
    *(s32 *) (actor + 0x28) = 0x1000;
    *(s32 *) (actor + 0x2C) = 0;
    *(s32 *) (actor + 0x30) = 0;
    *(s32 *) (actor + 0x34) = 0;
    RotMatrixY((actor[3] & 3) << 0xA, actor + 0x18);
    *(s32 *) (actor + 0x40) = 0x808080;
    *(u8 **) (actor + 0x10) = D_80114930;
    *(s32 *) (actor + 0x48) = 0;
    *(s32 *) (actor + 0x4C) = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xC] = 0;
    actor[0xF] = 0x28;
    actor[8]++;
    if (D_800C1B60 == 0x105) {
        index = *(s8 *) (actor + 0xD);
        if (Sce_flag_test(index * 4 + 0x681) != 0) {
            func_80031A4C(actor);
        } else if (Sce_flag_test(index * 4 + 0x682) != 0) {
            actor[0xC] |= 2;
            actor[3] += 4;
            func_8002F9C4((s32) actor, (s32) (actor + 3));
        } else if (Sce_flag_test(index * 4 + 0x683) != 0) {
            actor[0xC] |= 1;
        }
    }
}

s32 func_8010CABC(void *);

/* Advance the state when the player is near, or when hit. */
void func_8010BFA4(u8 *work) {
    if (func_8010CA70(work, &Player_work) & 0xFF) {
        if (func_8010CABC(work) != 0) {
            work[8]++;
        }
        if (M2C_FIELD(work, s32 *, 0x48) & 0x20000000) {
            work[8]++;
            work[9] = 3;
            work[0xA] = 0;
        }
    }
    if (M2C_FIELD(work, s32 *, 0x48) < 0) {
        work[0xC] |= 8;
        work[9] = 3;
        work[0xA] = 0x1E;
        work[8]++;
    }
}

void func_8010C05C(u8 *work) {
    D_80114920[work[0x9]](work);
}

extern s8 D_800B51B9;
extern s8 D_800B51BA;
extern s32 D_8008CACC[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Shows a message and releases the player when it closes or the player is hit. */
void func_8010C098(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 step = actor[0xA];

    switch (step) {
    case 0:
        D_800B51B9 = 0x10;
        D_800B51BA = 0;
        actor[0xA]++;
        break;
    case 1:
        MojiTaskExec(0, D_8008CACC[actor[0xB]], -1);
        actor[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            actor[0xA] = step + 1;
        }
        break;
    case 3:
        if (func_8003A13C() == 0) {
            D_800B5334 = 0;
            D_800B51B9 = 0;
            D_800B51BA = 0;
            actor[8] = 1;
            actor[9] = 0;
            actor[0xA] = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        actor[8] = 1;
        actor[9] = 0;
        actor[0xA] = 0;
    }
}

RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010C1E8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010C4F0);

s32 func_80031EF0(void *, s32, M2C_UNK, void *, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010CA70(void *arg0, void *arg1) {
    return func_80031EF0(arg0 + 0x38, ((M2C_FIELD(arg0, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, arg1 + 0x14, (s32) M2C_FIELD(arg1, s16 *, 0x56), 0x1FF) & 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CABC);

void func_8001E390(s32);
/* Keep the pair of story flags in step. */
void func_8010CB24(void) {
    if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_off(0x220);
        Sce_flag_off(0x221);
        func_8001E390(0x2E0);
    } else if (Sce_flag_test(0x220) == 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_on(0x220);
    } else if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) == 0) {
        Sce_flag_off(0x220);
        Sce_flag_on(0x221);
    } else {
        Sce_flag_on(0x220);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CBD0);

void func_8010CC10(u8 *work) {
    D_8011494C[work[0x8]](work);
}

extern u8 D_80114970[];
/* Set up the model matrix, colour and data table. */
void func_8010CC4C(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    if (actor[3] == 0) {
        s32 param = M2C_FIELD(actor, s16 *, 0x3E);

        M2C_FIELD(actor, s16 *, 0x3E) = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 6, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_80114970;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_80114958[])();

/* Run the handler for this kind, then draw it a little above its position. */
void func_8010CCFC(u8 *work) {
    ActorVector pos;

    D_80114958[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        func_800341BC(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

void func_80031A4C(void *);

/* Spawns an effect just above the actor, then removes the actor. */
void func_8010CDCC(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        func_80031A4C(actor);
    }
}

void func_8010CE48(u8 *work) {
    D_80114964[work[0x9]](work);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8010D2AC(void *arg0);
s32 func_8010D608(void *);
extern s32 D_800B5334;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE84(void *arg0) {
    s32 temp_v1;

    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_8010D608(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010D2AC(arg0);
        Sound_call2(0x13D, arg0 + 0x38);
        return;
    }
    if (temp_v1 < 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, step;
    u8 padA[2];
    s32 xC;
    u8 pad10[0x448 - 0x10];
    u8 x448;
} EventPlayer_801092F8;

/* Chest event: opens, hands out the contents, then releases the player. */
void func_8010CF28(u8 *event) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (event[0xA]) {
    case 0:
        if (func_80042238(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            event[0xA]++;
        }
        break;
    case 1:
        if ((u8)func_8010D608(event)) {
            if (*(s8 *)(event + 0xD) == 0) {
                func_80063BC8(event + 0x38, 2, 0, *(s8 *)(event + 0xE));
            } else if (*(s8 *)(event + 0xD) != 1) {
                if (*(s8 *)(event + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(event + 0xD) & 0x7F) << 8) | event[0xE]) * 10;
                    func_8005C150(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else if (*(s8 *)(event + 0xE) != -1) {
                    func_8005C150(0, 0, (u8)*(s8 *)(event + 0xE), 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else {
                    func_8005C150(0, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(0, 2, 0, 0);
        }
        event[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            D_800B5334 = 0;
            player[0] |= 2;
            event[9] = 0;
            event[0xA] = 0;
        }
        break;
    }
}

extern s16 D_8011497C[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_8010D108(FallingPart *part) {

    switch (part->xA) {
    case 0:
        if (M2C_FIELD(part, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)part + 0x38);
        }
        M2C_FIELD(part, u8 *, 0xF) = (part->count + 0x10) & 0x3F;
        part->xA++;
        /* fall through */
    case 1:
        part->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(part, s8 *, 0xF) != part->count) {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)D_8011497C)[part->count & 7] >> 2, part->matrix);
            RotMatrixY(part->count << 6, part->matrix);
            part->count = (part->count + 1) & 0x3F;
        } else if (part->xA == 2) {
            part->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(part, s8 *, 0xD) == 1 && M2C_FIELD(part, s8 *, 0xE) != -1) {
            func_80063BC8((u8 *)part + 0x38, 2, 0, M2C_FIELD(part, s8 *, 0xE));
        }
        part->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            part->step = 0;
            part->xA = 0;
            M2C_FIELD(part, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *func_80031734(void);

/* Splits off a copy above the actor and re-initialises the actor's own model. */
void func_8010D2AC(void *arg0) {
    u8 *actor = arg0;
    u8 *copy = func_80031734();

    if (copy != NULL) {
        copy[0] = actor[0];
        copy[3] = 2;
        copy[2] = actor[2];
        M2C_FIELD(copy, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(copy, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x50;
        copy[9] = 0;
        copy[0xB] = 0;
        M2C_FIELD(copy, u8 **, 0x44) = actor;
        func_8002F9C4((s32)copy, (s32)(copy + 3));
        actor[3] = 1;
        func_8002F9C4((s32)actor, (s32)(actor + 3));
        M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x24) = 0;
        M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x2C) = 0;
        M2C_FIELD(actor, s32 *, 0x30) = 0;
        M2C_FIELD(actor, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)actor)[0xF] << 6, actor + 0x18);
        actor[9] = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D384);

extern s16 D_8011497C[];
void func_8002F9C4(s32, s32);
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010D690(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010D410(FallingPart *part) {
    FallingPart *owner = part->owner;
    s16 landingY;

    switch (part->step) {
    case 0:
        part->fallSpeed = 0x200000;
        part->step = 1;
        part->height.fixed = part->y << 16;
        /* fallthrough */
    case 1:
        if ((owner->xC & 0xFFFF00) == 0x100100) {
            func_8010D690(owner);
        }
        part->step++;
        /* fallthrough */
    case 2:
        landingY = owner->y - 0x50;
        part->height.fixed -= part->fallSpeed;
        part->fallSpeed -= 0x40000;
        part->y = part->height.part.high;
        if (landingY < part->y) {
            owner->x3 = 0;
            owner->routine = 1;
            owner->step = 0;
            owner->height.fixed = 0;
            owner->fallSpeed = 0;
            func_8002F9C4(owner, &owner->x3);
            owner->matrix[0] = 0x1000;
            owner->matrix[1] = 0;
            owner->matrix[2] = 0x1000;
            owner->matrix[3] = 0;
            owner->matrix[4] = 0x1000;
            owner->matrix[5] = 0;
            owner->matrix[6] = 0;
            owner->matrix[7] = 0;
            func_8007BAC8(0, owner->matrix);
            RotMatrixY(owner->count << 6, owner->matrix);
            func_8007BE08(0, owner->matrix);
            func_80031A4C(part);
        } else {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08(D_8011497C[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_8010D608(void *arg0) {
    u32 kind = M2C_FIELD(arg0, u32 *, 0xC) & 0xFFFF00;
    s32 flag = M2C_FIELD(arg0, s32 *, 0x44);

    if (kind == 0x100100) {
        goto none;
    }
    if (flag != 0) {
        if (Sce_flag_test(flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)arg0)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)arg0)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

u8 *func_80031418(void);

/* Drops three pieces around the broken object. */
void func_8010D690(FallingPart *arg0) {
    u8 *source = (u8 *)arg0;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = func_80031418();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(source, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*D_8011498C[])();

void func_8010D758(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_8011498C[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    func_800341BC(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_8011499C[];
/* Set up the model matrix, colour and data table. */
void func_8010D818(u8 *actor) {
    s32 unused[4];
    u8 flags = actor[0];
    s32 param = M2C_FIELD(actor, s16 *, 0x3E);

    M2C_FIELD(actor, s16 *, 0x3E) = 0;
    actor[0] = flags | 6;
    M2C_FIELD(actor, s32 *, 0x44) = param;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 10, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_8011499C;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D8BC(void *arg0) {
    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) < 0) {
        M2C_FIELD(arg0, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
s32 func_80063BC8(void *, s32, s32, s32);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010DB64(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_8010D8FC(TreasureEvent *event) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (event->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            event->step++;
        }
        break;
    case 1:
        if ((u8)func_8010DB64(event)) {
            if (event->contents == 0) {
                func_80063BC8(&event->pos, 2, 0, event->amount);
            } else if (event->contents != 1) {
                if (event->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((event->contents & 0x7F) << 8) | (u8)event->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else if (event->amount != -1) {
                    func_8005C150(1, 0, (u8)event->amount, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        event->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            event->routine = 1;
            event->step = 0;
        }
        break;
    }
}

/* Spawns an effect just above the actor, then removes the actor. */
void func_8010DAE8(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        func_80031A4C(actor);
    }
}

/* Tells whether the treasure event is available: its flag is set and it has not been taken. */
s32 func_8010DB64(TreasureEvent *event) {

    if (M2C_FIELD(event, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(event, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)event)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)event)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

extern s32 (*D_801149A8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DBD0(void *arg0) {
    D_801149A8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DC1C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DECC);

RODATA_FILE(02);
INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DFB8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E248(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

extern void (*D_80114A70[])();
extern void (*D_80114A60[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_8010E264(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80114A60[work[3]];
    } else {
        handler = D_80114A70[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_8010E2D0(u8 *actor) {
    u8 *puff;

    if (actor[9] < 7) {
        if (!(actor[9] & 3)) {
            puff = func_80031618();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = actor[2];
                puff[3] = actor[3];
                puff[0xC] = actor[0xC];
                puff[0xD] = 1;
                puff[0xE] = 8;
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(actor, u16 *, 0x20);
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(actor, u16 *, 0x1C);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(actor, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        actor[9] += rand() & 1;
    } else {
        func_80031988(actor);
    }
}

/* Drift a smoke puff upward while it fades, then free it. */
void func_8010E3C8(u8 *work) {
    if ((s8)work[0xE] > 0) {
        if ((s8)work[0xE] % 3 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        M2C_FIELD(work, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(work, u16 *, 0x20) += rand() & 1;
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x24) += 1;
        }
        M2C_FIELD(work, s32 *, 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        func_80031988(work);
    }
}

/* Emits a jittered spark every sixteenth frame, then frees the emitter. */
void func_8010E504(u8 *emitter) {
    u8 *spark;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            spark = func_80031618();
            if (spark != NULL) {
                spark[0] = 3;
                spark[2] = emitter[2];
                spark[3] = emitter[3];
                spark[0xC] = emitter[0xC];
                spark[0xD] = 1;
                spark[0xE] = 0x10;
                *(s16 *)(spark + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(spark + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(spark + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(spark + 0x14) = 0x3D48004E;
                *(s32 *)(spark + 0x18) = 0x2E404040;
                spark[0x22] = 0x20;
                spark[0x23] = 0;
                *(s16 *)(spark + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        func_80031988(emitter);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E628);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E768);

/* Drift and fade the puff until its timer runs out. */
void func_8010E890(u8 *actor) {
    s32 r;
    u16 y;

    if (M2C_FIELD(actor, s8 *, 0xE) > 0) {
        M2C_FIELD(actor, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(actor, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(actor, u16 *, 0x1E) - 0xA;
        M2C_FIELD(actor, u16 *, 0x1E) = y - r;
        actor[0xE]--;
        M2C_FIELD(actor, u16 *, 0x24) += 2;
        M2C_FIELD(actor, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        func_80031988(actor);
    }
}

/* Shed a smoke puff every fourth tick for a while, then free the emitter. */
void func_8010E940(u8 *work) {
    u8 *puff;

    if (work[9] < 7) {
        if (!(work[9] & 3)) {
            puff = (u8 *)func_80031618();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = work[2];
                puff[3] = work[3];
                puff[0xC] = work[0xC];
                puff[0xD] = 1;
                puff[0xE] = work[0xE] - (rand() & 0xF);
                puff[0xF] = work[0xF];
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        work[9] += rand() & 1;
    } else {
        func_80031988(work);
    }
}

#include "stage_fading_spark.h"

/* Drifts and fades the spark until its life runs out. */
void func_8010EA6C(FadingSpark *spark) {
    if (spark->life > 0) {
        spark->x -= rand() & 3;
        spark->z -= rand() & 3;
        spark->y -= spark->speed + (rand() & 3);
        spark->life--;
        spark->size += 2;
        spark->color += 0xFFFEFEFF;
    } else {
        func_80031988(spark);
    }
}

void func_8010EB28(u8 *work) {
    D_80114A80[work[0x8]](work);
}

RODATA_FILE(03);
#include "stage_effect_init.h"
void func_8010EB64(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_8010EDF4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_8010EE58(ColorFade *fade) {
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
void func_8010EF3C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8010EF90(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

