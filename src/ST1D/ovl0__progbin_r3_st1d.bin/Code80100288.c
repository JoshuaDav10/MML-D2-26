#include "common.h"
#include "stage_effect_init.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80114A80[])(u8 *);
extern void (*D_80114D14[])(u8 *);
extern void (*D_80114D68[])(u8 *);
extern void (*D_80114EA8[])(u8 *);
extern void (*D_80114F08[])(u8 *);
extern void (*D_80114F24[])(u8 *);
extern void (*D_801152A0[])(u8 *);
extern void (*D_8011557C[])(u8 *);
extern void (*D_80115584[])(u8 *);
extern void (*D_8011558C[])(u8 *);

extern u8 D_801140A4[];
extern u8 D_80114244[];
extern u8 D_801142A4[];
extern u8 D_801142CC[];
extern u8 D_8011430C[];
extern u8 D_80114394[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100288(void) {
    *(u8 **)0x1F800058 = D_801140A4;
    *(u8 **)0x1F80005C = D_80114244;
    *(u8 **)0x1F800060 = D_801142A4;
    *(u8 **)0x1F800064 = D_801142CC;
    *(u8 **)0x1F800068 = D_8011430C;
    *(u8 **)0x1F80006C = D_80114394;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801002F8);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100460(void) {
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_80114A28[])(void *);
/* Run the current script step. */
void func_80100470(void) {
    D_80114A28[D_800C1B62][D_800C1B61](&D_800989F8);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801004C4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100554);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801005E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100674);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010067C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100684);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010068C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100720);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100920);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E38(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100E58);

void func_80100FE0(u8 *work) {
    D_80114A80[work[0xb]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010101C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80101904);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80101DFC);
M2C_UNK Sound_call2(M2C_UNK, void *);
void *func_80036294(u8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F08(void *arg0) {
    u8 temp_a0;
    void *temp_v0;

    temp_a0 = M2C_FIELD(arg0, u8 *, 0x43A);
    if (temp_a0 == 0xFF) {
        if (M2C_FIELD(arg0, u8 *, 0xA6) & 4) {
            Sound_call2(0x1C4, arg0 + 0x14);
        }
        if (M2C_FIELD(arg0, u8 *, 0xA6) & 1) {
            M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) & 0xFD);
        }
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 6;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            func_800322A8(arg0, 6, 0);
        }
    } else if ((M2C_FIELD(arg0, s8 *, 0xE) == temp_a0) || (M2C_FIELD(arg0, s8 *, 0xD) == temp_a0)) {
        temp_v0 = func_80036294(temp_a0);
        if (M2C_FIELD(temp_v0, u8 *, 0xA6) & 4) {
            Sound_call2(0x1C4, temp_v0 + 0x14);
        }
        if (M2C_FIELD(temp_v0, u8 *, 0xA6) & 1) {
            M2C_FIELD(temp_v0, u8 *, 0xE) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xE) & 0xFD);
        }
        if (M2C_FIELD(temp_v0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            M2C_FIELD(temp_v0, u8 *, 0xE) = (u8) ((M2C_FIELD(temp_v0, u8 *, 0xE) & 0xF7) | 0x10);
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102070);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010253C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102614);
void *func_80036294(u8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801027AC(void *arg0) {
    u8 temp_a0;

    if (M2C_FIELD(arg0, u8 *, 0x43A) == 0xFF) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 7;
        M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) | 2);
        func_800322A8(arg0, 7, 0);
        M2C_FIELD(arg0, u8 *, 0xB) = 3U;
    } else {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        func_800322A8(arg0, 2, 0);
        temp_a0 = M2C_FIELD(arg0, u8 *, 0x43A);
        if ((M2C_FIELD(arg0, s8 *, 0xE) == temp_a0) || (M2C_FIELD(arg0, s8 *, 0xD) == temp_a0)) {
            M2C_FIELD(func_80036294(temp_a0), s8 *, 0xE) = 0x42;
        }
    }
    M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102864);
extern s32 (*D_80114AA8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801029F4(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x430) >= 0x5A) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 4;
        func_800322A8(arg0, 4, 0);
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
        return;
    }
    D_80114AA8[M2C_FIELD(arg0, u8 *, 9)](arg0);
    M2C_FIELD(arg0, s16 *, 0x430) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x430) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102A84);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102B08(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        func_800322A8(arg0, 2, 0);
        M2C_FIELD(arg0, s8 *, 0xB) = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102B54);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102D5C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102E10);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102EC0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102F24);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010329C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801033E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801036B0);
M2C_UNK func_80031824();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103870(void *arg0) {
    func_80031824();
    func_80031988(M2C_FIELD(arg0, void **, 0x36C));
    func_80031988(M2C_FIELD(arg0, void **, 0x370));
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801038B0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80103920);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80103D6C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FB4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, s16 *, 0x330) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80103FD8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801040F8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104180);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801043B8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801045F0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010478C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104974);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104B20);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104C7C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105060);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801052A0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105318);
s32 rand(void);
extern s32 (*D_80114C08[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void func_80105580(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    D_80114C08[actor->routine](actor);
    st = (u8 *)actor + 0x328;
    if (actor->prevAction != actor->action) {
        func_800322A8(actor, actor->action, 0);
    } else {
        func_80032488(actor);
    }
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 4)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        func_800341BC(st + 0xC, 0x50, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 **D_80098844;
extern u8 D_80114C40[];

/* Set up the actor: clear its motion, load its health, pick a first state. */
void func_80105724(u8 *work) {
    u8 *st = work + 0x328;
    s32 health;
    s32 y;

    work[0] |= 2;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    func_8002F9C4(work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    if (work[3] & 0x20) {
        M2C_FIELD(work, s16 *, 0x328) = 0;
    } else {
        M2C_FIELD(work, s16 *, 0x328) = 0xE;
    }
    M2C_FIELD(st, s32 *, 4) = 0;
    if (work[0xC] & 0x10) {
        M2C_FIELD(st, s16 *, 6) = 1;
    }
    M2C_FIELD(st, s32 *, 8) = 0;
    M2C_FIELD(st, s32 *, 0x14) = 0;
    M2C_FIELD(st, s32 *, 0x18) = 0;
    func_80036478(st + 0x24, ((u8 (*)[16])D_80098844[work[2]])[M2C_FIELD(st, s16 *, 6)][0xF], -0x60);
    M2C_FIELD(st, s16 *, 0x34) = 0;
    M2C_FIELD(st, s16 *, 0x36) = 0;
    M2C_FIELD(st, s16 *, 0x38) = 4;
    M2C_FIELD(st, u16 *, 0x3A) = M2C_FIELD(work, u16 *, 0x1A);
    M2C_FIELD(st, s32 *, 0x40) = 0;
    M2C_FIELD(st, s16 *, 0x44) = 0;
    M2C_FIELD(st, s32 *, 0x48) = 0;
    health = ((u8 (*)[16])D_80098844[work[2]])[M2C_FIELD(st, s16 *, 6)][8] * 16;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = health * ((work[0xF] & 0x7F) + 1);
    M2C_FIELD(work, u8 **, 0x78) = D_80114C40;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    if (work[3] & 0x40) {
        work[8] = 1;
        work[9] = 8;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        M2C_FIELD(work, u16 *, 0x16) += 0x20;
        M2C_FIELD(work, s32 *, 0x20) = M2C_FIELD(work, u16 *, 0x16) << 16;
        func_800322A8(work, 0xC, 0);
    } else {
        y = func_80048E6C(work);
        M2C_FIELD(work, s16 *, 0x16) = y;
        M2C_FIELD(work, s32 *, 0x20) = y << 16;
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        func_800322A8(work, 0, 0);
    }
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105914);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105B78);
/* Waits out a delay or a story flag, then moves to the next routine. */
void func_80105B98(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);
    s32 ready;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (actor[3] & 0x80) {
            actor[0xA] = 2;
        }
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32C) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
        actor[3] &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x328) |= 0x20;
        if (actor[3] & 0x20) {
            ready = Sce_flag_test(*(u16 *)(actor + 0x362));
        } else {
            if (*(u32 *)(actor + 0x80) <= 0x31FFFF) {
                goto advance;
            }
            ready = *(s32 *)(actor + 0x33C) & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105CC8);
#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Walk forward; return to the start when the floor height changes too much. */
void func_80105DF4(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x330) = 0;
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB0, actor + 0x14);
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        func_8002FEA4(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->hit & 0xF00) {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105FB0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801062D4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106560);
/* Leap: rise for ten ticks, drift, and flag the landing. */
void func_80106868(u8 *work) {
    u8 *st = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 6;
        M2C_FIELD(work, s16 *, 0x32C) = 0xA;
        M2C_FIELD(work, s16 *, 0x330) = 0;
        /* fallthrough */
    case 1:
        if (--M2C_FIELD(st, s16 *, 4) < 0) {
            work[0xA] = 2;
        } else {
            M2C_FIELD(work, s16 *, 0x46) = 0xA - M2C_FIELD(st, s16 *, 4);
        }
        /* fallthrough */
    case 2:
        func_8002FEA4(work, 0, M2C_FIELD(work, s16 *, 0x46) << 7, 0);
        if ((func_8004B414(work) & 0x1000) && M2C_FIELD(st, s16 *, 4) < 0) {
            M2C_FIELD(st, u16 *, 0) |= 1;
        }
        break;
    }
}

extern M2C_UNK D_800B51C4;
extern u8 D_80114C4C[];
extern u8 D_80114C4D[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80104838;

/* Bounces the thrown actor a few times, then tracks the player. */
void func_80106968(u8 *actor) {
    BounceState_80104838 *state = (BounceState_80104838 *)(actor + 0x328);
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = D_80114C4C[0];
        *(s16 *)(actor + 0x330) = 0;
        state->flags &= 0xFFF7;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor[0xA] = 2;
        }
    case 2:
        state->timer--;
        *(s16 *)(actor + 0x46) = (D_80114C4D[actor[0xB]] - state->timer) << 3;
        func_8002FEA4(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = func_8004B414((UpdateActor *)actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                *(s16 *)(actor + 0x44) = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, actor + 0x14);
                actor[0xB] += 2;
                if (actor[0xB] < 0xA) {
                    actor[0xA] = 1;
                    *(s16 *)(actor + 0x44) = -0x10;
                    actor[0xAC]++;
                    state->timer = D_80114C4C[actor[0xB]];
                    state->flags |= 8;
                } else if (*(s16 *)(actor + 0x6E) <= 0) {
                    state->flags |= 1;
                } else {
                    actor[0xA] = 3;
                    actor[0xAC] = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--*(u16 *)(actor + 0x32C) < 0) {
            *(u16 *)(actor + 0x328) |= 9;
        } else {
            turn = func_80031BEC(actor + 0x14, &D_800B51C4, *(s16 *)(actor + 0x56), 0x80);
            *(s16 *)(actor + 0x36C) = turn;
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106BA0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106E6C);
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s16 func_80031BEC(void *, M2C_UNK *, s16, M2C_UNK);
/* Chase the player for a while, staying on level ground. */
void func_80107110(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *) (actor + 0x32C) = 0x2D;
        *(s16 *) (actor + 0x330) = ((u8 *) (*(s16 *) (actor + 0x32E) * 0x10 + D_80098844[actor[2]]))[0xA];
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB5, actor + 0x14);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = ((s32 (*)(void *, void *, s32, s32)) func_80031BEC)(actor + 0x14, &D_800B51C4, *(s16 *) (actor + 0x56), 0x20);
        state->turn = turn;
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + turn) & 0xFFF;
        func_8002FEA4(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        }
        break;
    }
}

extern u8 D_80114C70[];

/* Choose the next move from a weighted table: straight, left, right or stop. */
s32 func_801072C0(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(work, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_80114C70[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    M2C_FIELD(work, s16 *, 0xA) = 0;
    switch (i) {
    case 0:
        M2C_FIELD(work, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x66) = 0x10;
        break;
    case 2:
        M2C_FIELD(work, s16 *, 0x66) = -0x10;
        break;
    default:
        work[9] = 0;
        break;
    }
    return 1;
}

M2C_UNK func_8002FFC4(void *, void *, s16, M2C_UNK, s32, s32);
s8 *func_80031518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010738C(void *arg0) {
    s8 *temp_v0;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_s1;

    temp_v0 = func_80031518();
    temp_s1 = arg0 + 0x328;
    M2C_FIELD(arg0, s8 **, 0x374) = temp_v0;
    if (temp_v0 != NULL) {
        *temp_v0 = 1;
        if (M2C_FIELD(arg0, s16 *, 0x32E) == 0) {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 6;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 0;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFC40000);
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x9C) = 0x20;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0xA0) = 0x10;
            Sound_call2(0xB2, arg0 + 0x14);
        } else {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 9;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 3;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFB00000);
        }
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x24);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), u16 *, 0x64) = (u16) M2C_FIELD(arg0, u16 *, 0x56);
        temp_a1 = M2C_FIELD(temp_s1, void **, 0x4C);
        func_80030150(temp_a1 + 0x1C, temp_a1 + 0x14);
        temp_a1_2 = M2C_FIELD(temp_s1, void **, 0x4C);
        func_8002FFC4(temp_a1_2 + 0x14, temp_a1_2 + 0x1C, (s16) M2C_FIELD(temp_a1_2, u16 *, 0x64), 0x6E0, 0, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801074C4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107788);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107AF0);
M2C_UNK func_801083E4();
extern s32 (*D_80114C88[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107EB8(UpdateActor *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u16 *, 0x328) & 2) {
        func_801083E4();
    }
    D_80114C88[arg0->step](arg0);
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x332);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x332) = (s16) (temp_v0 - 1);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x328) & 8)) {
        func_80051B68(arg0, 3, -1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107F58);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107FE4(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x330) = 0;
    M2C_FIELD(arg0, u16 *, 0x36E) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36E) + 0x40) & 0xFFF);
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010802C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801081D0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801083E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80108498);
extern u8 D_80114CA4[];
void func_8003354C(void *);
void func_80108808(void *);

/* Initialises the enemy from its kind table and picks its opening routine. */
void func_80108670(u8 *actor) {
    u8 *state;

    func_8003354C(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_80114CA4;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = D_80098844[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = D_80098844[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    func_80036478(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = D_80098844[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    func_800322A8(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    func_80108808(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80108808);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010911C);
/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 D_800C1B60;

void func_8010913C(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || D_800C1B60 == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        func_800322A8(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        func_80032488(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_80114CE4[])(u8 *);
/* Run the current state, then fade the colour of variant 2. */
void func_801091F8(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_80114CE4[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 func_801095C0(void *);

/* Walk; turn around when blocked, or stop at the end of a walk cycle. */
void func_801092E4(u8 *work) {
    s32 unused[1];

    if (M2C_FIELD(work, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(work, s16 *, 0x380) = (M2C_FIELD(work, u16 *, 0x56) + 0x800) & 0xFFF;
        work[0xA] = 5;
        if (M2C_FIELD(work, s16 *, 0x56) > M2C_FIELD(work, s16 *, 0x380)) {
            work[0xAC] = 0xE;
        } else {
            work[0xAC] = 0xD;
        }
        func_800322A8(work, work[0xAC], 0);
        func_801095C0(work);
        return;
    }
    func_8002FEA4((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(work, s8 *, 0x385) == 0) {
        if (M2C_FIELD(work, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(work, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(work, s8 *, 0xF) == 0) {
                    work[0x384]++;
                }
                if (work[0x384] != 1) {
                    work[0x385] = 0x78;
                    work[0xF] = 0;
                    return;
                }
            }
            work[0xA] = 3;
            M2C_FIELD(work, s8 *, 0xD) = -0x80;
            work[0xE] = 0;
            work[0xF] = 3;
            M2C_FIELD(work, ActorVector *, 0x378) = M2C_FIELD(work, ActorVector *, 0x14);
            M2C_FIELD(work, u16 *, 0x380) = M2C_FIELD(work, u16 *, 0x56);
            work[0x385] = 0xA;
            work[0x384] = 0;
        }
    } else {
        M2C_FIELD(work, s8 *, 0x385)--;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010944C(void *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_v1 != ((M2C_FIELD(arg0, s16 *, 0x380) - 0x400) & 0xFFF)) {
            var_v0 = temp_v1 - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x56);
    if (temp_v1_2 == ((M2C_FIELD(arg0, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        M2C_FIELD(arg0, s8 *, 0x385) = 5;
    } else {
        var_v0 = temp_v1_2 + 0x40;
block_6:
        M2C_FIELD(arg0, s16 *, 0x56) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x56) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801094D4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x385) - 1;
    M2C_FIELD(arg0, u8 *, 0x385) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, u8 *, 0x385) = 0x78U;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFE);
        func_800322A8(arg0, 1, 0);
    }
}

/* Picks the turning motion from a status bit. */
void func_80109538(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    func_800322A8(actor, actor[0xAC], 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109590(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801095C0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010965C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109768);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109878(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

/* Turn toward the player until the wait ends, then start walking. */
void func_801098C8(u8 *work) {
    s8 state;

    M2C_FIELD(work, s8 *, 0x387) = 1;
    if (M2C_FIELD(work, s8 *, 0x385) != 0) {
        M2C_FIELD(work, s8 *, 0x385)--;
        M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        state = 2;
        work[0xAC] = state;
        func_800322A8(work, 2, 0);
        if (work[3] == 2) {
            work[0x387] = 7;
            work[0x64] = 0;
            work[0x65] = 0;
            work[0x66] = 0;
        }
        M2C_FIELD(work, s16 *, 0x44) = 0x1E0;
        work[0xA] = state;
        M2C_FIELD(work, s16 *, 0x382) = 0x10;
    }
}

s32 func_80031DCC(void *, s32, s32, void *, s32, s32);
void func_8010965C(void *);
void func_80109B00(u8 *);
void func_80109C28(void *);
extern u8 D_800B51CC[];
extern s16 D_800B5206;
/* Watch for the player and pick the attack while the timer runs. */
void func_80109990(u8 *actor) {
    if ((func_80031DCC(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, D_800B51CC, D_800B5206, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            func_800322A8(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            func_80109B00(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            func_800322A8(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = D_80098844[actor[2]][0xC];
            func_80109C28(actor);
        } else {
            func_8010965C(actor);
        }
    }
}

/* Turns back on hitting a wall, otherwise keeps moving. */
void func_80109B00(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        func_800322A8(actor, actor[0xAC], 0);
        func_801095C0(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109BF4(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109C28);

void func_80109D7C(u8 *work) {
    D_80114D14[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109DB8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109E60(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109E7C(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109EA4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

/* On animation end, choose the next state for this variant. */
void func_80109EDC(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        func_800322A8(actor, 1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109F78);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A040);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A12C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A238);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A41C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A464);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A500(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        M2C_FIELD(arg0, s8 *, 0x385) = 0x78;
        M2C_FIELD(arg0, s8 *, 0x384) = 0;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFC);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A570);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A844);
extern s32 (*D_80114D3C[])();

/* Run the state handler, then fade the actor's tint out step by step. */
void func_8010A8CC(u8 *work) {
    s8 delay;

    D_80114D3C[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Starts the hit reaction on the side chosen by a status bit and tints the actor. */
void func_8010A9CC(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        func_800322A8(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        func_800322A8(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AA80(void *arg0) {
    func_8010944C(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AAC0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    func_800322A8(arg0, 2, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 3;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(arg0, s16 *, 0x382) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x387) = 0xF;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010AB28);
/* Turn toward the stored heading, then switch state when it is reached. */
void func_8010ABE0(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        func_800322A8(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AC80(UpdateActor *arg0) {
    s32 temp_v0;

    func_80032488(arg0);
    M2C_FIELD(arg0, s32 *, 0xC4) = func_8004B414(arg0);
    temp_v0 = func_80048E6C(&arg0->flags);
    if ((temp_v0 - arg0->prevPos.y) >= 0x10) {
        arg0->step = 5;
        arg0->padA[0] = 0;
        arg0->action = 6;
        func_800322A8(arg0, 6, 0);
        return;
    }
    arg0->pos.y = (s16) temp_v0;
    arg0->fixed.y = temp_v0 << 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010AD08);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010ADCC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010AF10);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B5B4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B5D4);

void func_8010B6BC(u8 *work) {
    D_80114D68[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B6F8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B75C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B77C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B8D0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B988);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010BAEC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010BE74);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010BE94);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C024);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C070);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C55C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C5EC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C684);
extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C718(void *arg0) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, u16 *, 0x56) & 0xFFF, 0x20);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + temp_v0) & 0xFFF);
    if (M2C_FIELD(arg0, u8 *, 0x3B4) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) | 0x20);
        return;
    }
    if ((temp_v0 << 0x10) == 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C7B0(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 0xA7) == -1) || (M2C_FIELD(arg0, u8 *, 0xA) == 1)) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) & 0xFB);
        if (M2C_FIELD(arg0, u8 *, 0xAD) != 1) {
            M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
            M2C_FIELD(arg0, u8 *, 0xAD) = 1U;
            func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
        }
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) | 0x20);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C84C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C9AC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010CD64);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010CDE4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010CF78);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D084);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D0A4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D27C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D424);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010DD38);
/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */

void func_8010DD58(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x120000 || D_800C1B60 == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        func_800322A8(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        func_80032488(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_80114E78[])(u8 *);
/* Run the current state, then fade the colour of variant 2. */
void func_8010DE14(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_80114E78[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 func_8010E1DC(void *);

/* Walk; turn around when blocked, or stop at the end of a walk cycle. */
void func_8010DF00(u8 *work) {
    s32 unused[1];

    if (M2C_FIELD(work, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(work, s16 *, 0x380) = (M2C_FIELD(work, u16 *, 0x56) + 0x800) & 0xFFF;
        work[0xA] = 5;
        if (M2C_FIELD(work, s16 *, 0x56) > M2C_FIELD(work, s16 *, 0x380)) {
            work[0xAC] = 0xE;
        } else {
            work[0xAC] = 0xD;
        }
        func_800322A8(work, work[0xAC], 0);
        func_8010E1DC(work);
        return;
    }
    func_8002FEA4((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(work, s8 *, 0x385) == 0) {
        if (M2C_FIELD(work, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(work, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(work, s8 *, 0xF) == 0) {
                    work[0x384]++;
                }
                if (work[0x384] != 1) {
                    work[0x385] = 0x78;
                    work[0xF] = 0;
                    return;
                }
            }
            work[0xA] = 3;
            M2C_FIELD(work, s8 *, 0xD) = -0x80;
            work[0xE] = 0;
            work[0xF] = 3;
            M2C_FIELD(work, ActorVector *, 0x378) = M2C_FIELD(work, ActorVector *, 0x14);
            M2C_FIELD(work, u16 *, 0x380) = M2C_FIELD(work, u16 *, 0x56);
            work[0x385] = 0xA;
            work[0x384] = 0;
        }
    } else {
        M2C_FIELD(work, s8 *, 0x385)--;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E068(void *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_v1 != ((M2C_FIELD(arg0, s16 *, 0x380) - 0x400) & 0xFFF)) {
            var_v0 = temp_v1 - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x56);
    if (temp_v1_2 == ((M2C_FIELD(arg0, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        M2C_FIELD(arg0, s8 *, 0x385) = 5;
    } else {
        var_v0 = temp_v1_2 + 0x40;
block_6:
        M2C_FIELD(arg0, s16 *, 0x56) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x56) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E0F0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x385) - 1;
    M2C_FIELD(arg0, u8 *, 0x385) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x80;
        M2C_FIELD(arg0, u8 *, 0x385) = 0x78U;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFE);
        func_800322A8(arg0, 1, 0);
    }
}

/* Picks the turning motion from a status bit. */
void func_8010E154(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    func_800322A8(actor, actor[0xAC], 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E1AC(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E1DC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E278);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E384);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E494(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

/* Turn toward the player until the wait ends, then start walking. */
void func_8010E4E4(u8 *work) {
    s8 state;

    M2C_FIELD(work, s8 *, 0x387) = 1;
    if (M2C_FIELD(work, s8 *, 0x385) != 0) {
        M2C_FIELD(work, s8 *, 0x385)--;
        M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        state = 2;
        work[0xAC] = state;
        func_800322A8(work, 2, 0);
        if (work[3] == 2) {
            work[0x387] = 7;
            work[0x64] = 0;
            work[0x65] = 0;
            work[0x66] = 0;
        }
        M2C_FIELD(work, s16 *, 0x44) = 0x2d0;
        work[0xA] = state;
        M2C_FIELD(work, s16 *, 0x382) = 0x10;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E5AC);
/* Turns back on hitting a wall, otherwise keeps moving. */
void func_8010E710(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x80;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        func_800322A8(actor, actor[0xAC], 0);
        func_8010E1DC(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x80;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E804(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x80;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E838);

void func_8010E98C(u8 *work) {
    D_80114EA8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E9C8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EA70(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EA8C(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EAB4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

/* On animation end, choose the next state for this variant. */
void func_8010EAEC(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        func_800322A8(actor, 1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EB88);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EC50);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010ED3C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EE48);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F02C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x300;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F074);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F110(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, s16 *, 0x44) = 0x80;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        M2C_FIELD(arg0, s8 *, 0x385) = 0x78;
        M2C_FIELD(arg0, s8 *, 0x384) = 0;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFC);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F180);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F454);
extern s32 (*D_80114ED0[])();

/* Run the state handler, then fade the actor's tint out step by step. */
void func_8010F4DC(u8 *work) {
    s8 delay;

    D_80114ED0[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Starts the hit reaction on the side chosen by a status bit and tints the actor. */
void func_8010F5DC(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        func_800322A8(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        func_800322A8(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F690(void *arg0) {
    func_8010E068(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F6D0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    func_800322A8(arg0, 2, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 3;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x2d0;
    M2C_FIELD(arg0, s16 *, 0x382) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x387) = 0xF;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F738);
/* Turn toward the stored heading, then switch state when it is reached. */
void func_8010F7F0(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x80;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        func_800322A8(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F890(UpdateActor *arg0) {
    s32 temp_v0;

    func_80032488(arg0);
    M2C_FIELD(arg0, s32 *, 0xC4) = func_8004B414(arg0);
    temp_v0 = func_80048E6C(&arg0->flags);
    if ((temp_v0 - arg0->prevPos.y) >= 0x10) {
        arg0->step = 5;
        arg0->padA[0] = 0;
        arg0->action = 6;
        func_800322A8(arg0, 6, 0);
        return;
    }
    arg0->pos.y = (s16) temp_v0;
    arg0->fixed.y = temp_v0 << 0x10;
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80114EFC[])();

void func_8010F918(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80114EFC[actor[8]](actor);
}

extern u8 D_80114EE4[], D_80114EF0[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010F9B4(Hazard *hazard) {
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
            hazard->u = D_80114EE4[0];
            hazard->v = D_80114EE4[1];
        } else {
            hazard->u = D_80114EF0[0];
            hazard->v = D_80114EF0[1];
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
extern u8 D_80114EE5[], D_80114EF1[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void func_8010FB78(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_80114EE4[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80114EE5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_80114EF0[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80114EF1[frame * 2];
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
void func_8010FE4C(u8 *work, u8 *spawned);
void func_8010FE8C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8010FDE0(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010FE4C(work, spawned);
        } else {
            func_8010FE8C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010FE4C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010FE8C);

void func_8010FEBC(u8 *work) {
    D_80114F08[work[0x8]](work);
}

extern u8 Player_work[];
s32 func_80030254(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80113A3C;
typedef struct { s32 w[4]; } Words4_80113A3C;

/* Sets up a shot's sprite, then aims its velocity according to its kind. */
void func_8010FEF8(u8 *obj) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801101C4);

extern u8 D_80114F1C[];
void func_8002FEA4(void *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80110420(Projectile *shot) {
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
        shot->u = D_80114F1C[shot->frame];
        shot->v = D_80114F1C[shot->frame + 1];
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

extern u8 D_80114F1C[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80110638(Projectile *shot) {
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
        shot->u = D_80114F1C[shot->frame];
        shot->v = D_80114F1C[shot->frame + 1];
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

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80110850);

void func_80110870(u8 *work) {
    D_80114F24[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801108AC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801109A4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80110E64);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111300);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801113A4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8011174C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111830);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801118E0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111AF0);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111BA8(void *arg0) {
    if (Sce_flag_test(0x5F) != 0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111BEC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111C1C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111D4C(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111D6C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111D78);

void func_80112258(u8 *work) {
    D_801152A0[work[0x8]](work);
}

void func_80112294(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80112524(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_80112588(ColorFade *fade) {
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
void func_8011266C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_801126C0(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_80112730(u8 *work) {
    D_8011557C[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_8011546C[];

/* Starts the palette animation chosen by the actor kind. */
void func_8011276C(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011546C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80112A64(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80112A64(PaletteAnim *anim);
void func_80112870(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80112A64 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80112808(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80112A64(work)) {
        Close_EVE_WORK(work);
    }
    func_80112870((PaletteAnim *)work);
}

extern PaletteTarget D_801154D8[];

void func_80112870(PaletteAnim *anim) {
    s32 first = D_801154D8[anim->kind].first;
    u16 blend = D_801154D8[anim->kind].blend;
    s32 count = D_801154D8[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80112A64(PaletteAnim *anim) {
    PaletteStep *step = anim->step;
    s8 next;

    anim->from = anim->to;
    next = step->next;
    if (next < 0) {
        if (next == -1) {
            if (anim->duration == anim->timer) {
                return -1;
            }
        } else {
            anim->step = &anim->steps[next & 0x7F];
        }
    } else {
        anim->step++;
    }
    step = anim->step;
    anim->duration = step->duration;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    return 0;
}

void func_80112B18(u8 *work) {
    D_80115584[work[0x8]](work);
}

void func_80112B54(u8 *work) {
    D_8011558C[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112B90);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112BB0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112D3C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112ED0);
void *func_800317AC(s32);
/* Spawn a follow-up effect in a free slot, then close this one. */
void func_80112F64(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = func_800317AC(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

extern void (*D_801155C4[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80112FD0(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801155C4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

void func_8002F9C4(u8 *, s32);
void func_80036478(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
void func_80113C18(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 D_801155E0[];
extern u8 D_801155EC[];

/* Initialises the actor, its trail point offset and its health-like value. */
void func_8011309C(u8 *actor) {
    Bytes8_80106974 out;
    s32 value;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(void **)(actor + 0x78) = D_801155EC;
    *(void **)(actor + 0x10) = D_801155E0;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    func_80036478(actor + 0x328, 0, -0x60);
    func_80113C18(&out, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = out;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    value = D_80098844[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = value;
    *(s16 *)(actor + 0xB0) = value;
    *(s16 *)(actor + 0xB2) = value;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113238);
/* Actor update: records the previous action, runs the state routine, then sends the sprite and clears a timer. */
s32 func_8003648C(void *, UpdateActor *);
extern s32 (*D_801155CC[])();

void func_80113670(UpdateActor *arg0) {
    u8 *s1;
    u16 flags;

    arg0->prevAction = arg0->action;
    s1 = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (func_8003648C((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)s1 | 1;
        } else {
            flags = *(u16 *)s1 & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    D_801155CC[arg0->routine](arg0);
    if (arg0->routine == 0) {
        func_80051B68(arg0, 1, -1, 0x01000000);
    } else {
        func_800341BC(s1 + 8, *(s16 *)(s1 + 0x16), 0, 0x8000, arg0->x1, s1 + 0x18, *(s32 *)(s1 + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        func_80032488(arg0);
    }
    *(s32 *)(s1 + 0x18) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113788);
M2C_UNK func_80113BB0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801138E8(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, u8 *, 9);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (temp_v0 + 1);
        /* fallthrough */
    case 1:
        temp_v0_2 = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = temp_v0_2;
        if (!(temp_v0_2 & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    func_80113BB0();
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113958);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113A34);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113AAC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113ACC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113B18);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113BB0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113C18);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113CF8);
