#include "common.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011DD64[])(u8 *);
extern void (*D_8011E060[])(u8 *);
extern void (*D_8011E09C[])(u8 *);
extern void (*D_8011E0D8[])(u8 *);
extern void (*D_8011E134[])(u8 *);
extern void (*D_8011E2BC[])(u8 *);
extern void (*D_8011E314[])(u8 *);
extern void (*D_8011E398[])(u8 *);
extern void (*D_8011E3AC[])(u8 *);
extern void (*D_8011E3BC[])(u8 *);
extern void (*D_8011E41C[])(u8 *);
extern void (*D_8011E424[])(u8 *);

extern u8 D_8011CCBC[];
extern u8 D_8011CDCC[];
extern u8 D_8011CDD8[];
extern u8 D_8011CE28[];
extern u8 D_8011CE68[];
extern u8 D_8011CEF0[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100330(void) {
    *(u8 **)0x1F800058 = D_8011CCBC;
    *(u8 **)0x1F80005C = D_8011CDCC;
    *(u8 **)0x1F800060 = D_8011CDD8;
    *(u8 **)0x1F800064 = D_8011CE28;
    *(u8 **)0x1F800068 = D_8011CE68;
    *(u8 **)0x1F80006C = D_8011CEF0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100398);
M2C_UNK Sce_flag_on(M2C_UNK);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801005F4(void) {
    Sce_flag_on(0x16);
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_8011DD20[])(void *);
/* Run the current script step. */
void func_8010061C(void) {
    D_8011DD20[D_800C1B62][D_800C1B61](&D_800989F8);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100670);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010071C(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

void func_8010074C(u8 *work) {
    D_8011DD64[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100788);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AF8(void) {
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100B20);
extern u32 D_8011DD60;
extern u8 *D_8011EA60[];
s32 func_8002FE74(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80100BF0(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8011DD60 != 0; i++) {
        if (D_8011DD60 & (0x80000000 >> i)) {
            obj = D_8011EA60[i];
            kind = func_8002FE74(obj[1]);
            switch (kind) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            D_8011DD60 &= ~(0x80000000 >> i);
        }
    }
}

/* Fires a pending actor event once and clears its slot bit. */
M2C_UNK func_80100D14(slot)
    s8 slot;
{
    u8 *actor;
    s32 kind;

    if (D_8011DD60 & (0x80000000U >> slot)) {
        actor = D_8011EA60[slot];
        kind = func_8002FE74(actor[1]);
        if (kind == 0x20 || kind == 0x60) {
            actor[8] = 2;
            (*(void (****)(u8 *))0x1F800058)[actor[2]][actor[4]](actor);
        }
        D_8011DD60 &= ~(0x80000000U >> slot);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100DF4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010116C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801012B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101580);
M2C_UNK func_80031824();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101740(void *arg0) {
    func_80031824();
    func_80031988(M2C_FIELD(arg0, void **, 0x36C));
    func_80031988(M2C_FIELD(arg0, void **, 0x370));
}

/* Holds still for thirty frames, then raises the done flag. */
void func_80101780(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32c) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801017F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101C3C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E84(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, s16 *, 0x330) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101EA8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101FC8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102050);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102288);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801024C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010265C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102844);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801029F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102B4C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102F30);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103170);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801031E8);
s32 rand(void);
extern s32 (*D_8011DE3C[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void func_80103450(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    D_8011DE3C[actor->routine](actor);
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
extern u8 D_8011DE74[];

/* Set up the actor: clear its motion, load its health, pick a first state. */
void func_801035F4(u8 *work) {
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
    M2C_FIELD(work, u8 **, 0x78) = D_8011DE74;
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801037E4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103A48);
/* Waits out a delay or a story flag, then moves to the next routine. */
void func_80103A68(u8 *actor) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103B98);
#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Walk forward; return to the start when the floor height changes too much. */
void func_80103CC4(u8 *actor) {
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

RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103E80);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801041A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104430);
/* Leap: rise for ten ticks, drift, and flag the landing. */
void func_80104738(u8 *work) {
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
extern u8 D_8011DE80[];
extern u8 D_8011DE81[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80104838;

/* Bounces the thrown actor a few times, then tracks the player. */
void func_80104838(u8 *actor) {
    BounceState_80104838 *state = (BounceState_80104838 *)(actor + 0x328);
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = D_8011DE80[0];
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
        *(s16 *)(actor + 0x46) = (D_8011DE81[actor[0xB]] - state->timer) << 3;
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
                    state->timer = D_8011DE80[actor[0xB]];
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104A70);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104D3C);
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s16 func_80031BEC(void *, M2C_UNK *, s16, M2C_UNK);
/* Chase the player for a while, staying on level ground. */
void func_80104FE0(u8 *actor) {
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

extern u8 D_8011DEA4[];

/* Choose the next move from a weighted table: straight, left, right or stop. */
s32 func_80105190(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(work, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011DEA4[i];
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
void func_8010525C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105394);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105658);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105870);
RODATA_FILE(02);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801059D4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105D20);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105D40);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105F58);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106238);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801063A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106424);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106550);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801067E4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106904);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106AFC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106B78);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106C44);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106D1C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106FCC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107334);
M2C_UNK func_80107C28();
extern s32 (*D_8011DF18[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801076FC(UpdateActor *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u16 *, 0x328) & 2) {
        func_80107C28();
    }
    D_8011DF18[arg0->step](arg0);
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x332);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x332) = (s16) (temp_v0 - 1);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x328) & 8)) {
        func_80051B68(arg0, 3, -1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010779C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107828(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x330) = 0;
    M2C_FIELD(arg0, u16 *, 0x36E) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36E) + 0x40) & 0xFFF);
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107870);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107A14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107C28);
extern s32 (*D_8011DF34[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107CDC(void *arg0) {
    D_8011DF34[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107D28);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107E54);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108098);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801080B8);
M2C_UNK func_80063BC8(void *, M2C_UNK, M2C_UNK, s32);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108384(void *arg0) {
    s32 temp_a0;
    u8 temp_a0_2;
    u8 temp_a1;

    temp_a1 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_a0 = temp_a1 & 0xFF;
    switch (temp_a0) {                              /* irregular */
    case 0:
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 0xA4);
        if ((temp_a0_2 == 0xF) || (temp_a0_2 == 0x23)) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a1 + 1);
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
            func_80063BC8(arg0 + 0x14, 2, 0, M2C_FIELD(arg0, s8 *, 0xC) + 6);
            return;
        }
        return;
    case 1:
        if (Moji_flag >= 0) {
            M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 1);
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108430);
extern s32 (*D_8011DF88[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void func_8010870C(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x34a) = rand();
    D_8011DF88[actor->routine](actor);
    st = (u8 *)actor + 0x348;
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
        func_800341BC(st + 0xC, 0x30, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801088B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108A8C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108C70);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108C90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108D0C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108F90);
RODATA_WORDS(D_8010014C, "0x00000000, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109260);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801095E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010981C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109BB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109C94);

extern void (*D_8011DFBC[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80109ED4(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8011DFBC[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

void func_8002F9C4(u8 *, s32);
void func_80036478(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
void func_8010AB1C(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 D_8011DFD8[];
extern u8 D_8011DFE4[];

/* Initialises the actor, its trail point offset and its health-like value. */
void func_80109FA0(u8 *actor) {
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
    *(void **)(actor + 0x78) = D_8011DFE4;
    *(void **)(actor + 0x10) = D_8011DFD8;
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
    func_8010AB1C(&out, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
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

RODATA_FILE(03);
RODATA_WORDS(D_80100180, "0x00000000, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A13C);
/* Actor update: records the previous action, runs the state routine, then sends the sprite and clears a timer. */
s32 func_8003648C(void *, UpdateActor *);
extern s32 (*D_8011DFC4[])();

void func_8010A574(UpdateActor *arg0) {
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
    D_8011DFC4[arg0->routine](arg0);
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A68C);
M2C_UNK func_8010AAB4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A7EC(void *arg0) {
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
    func_8010AAB4();
}

// Three rounds of: wait for the check to pass, then count four frames down. Then back to routine 1.
void func_8010A85C(u8 *work) {
    u16 *state = (u16 *)(work + 0x308);

    switch (work[9]) {
    case 0:
        if (*state & 1) {
            work[9]++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (func_8010ABFC(work) & 0xFF) {
            work[0xA] = 4;
            work[9]++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work[0xA]--;
        if (work[0xA] == 0) {
            work[9]++;
        }
        break;
    case 7:
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0x1E;
        break;
    }
    func_8010AAB4(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A938);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A9B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A9D0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AA1C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AAB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AB1C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ABFC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AD14);
extern u8 D_8011DFF0[];
void func_8003354C(void *);
void func_8010B084(void *);

/* Initialises the enemy from its kind table and picks its opening routine. */
void func_8010AEEC(u8 *actor) {
    u8 *state;

    func_8003354C(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_8011DFF0;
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
    func_8010B084(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010B084);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010B998);
/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 D_800C1B60;

void func_8010B9B8(UpdateActor *arg0) {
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

extern void (*D_8011E030[])(u8 *);
/* Run the current state, then fade the colour of variant 2. */
void func_8010BA74(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_8011E030[actor[0xA]](actor);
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

s32 func_8010BE3C(void *);

/* Walk; turn around when blocked, or stop at the end of a walk cycle. */
void func_8010BB60(u8 *work) {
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
        func_8010BE3C(work);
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
void func_8010BCC8(void *arg0) {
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
void func_8010BD50(void *arg0) {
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
void func_8010BDB4(u8 *actor) {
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
void func_8010BE0C(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BE3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BED8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BFE4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C0F4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

/* Turn toward the player until the wait ends, then start walking. */
void func_8010C144(u8 *work) {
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
void func_8010BED8(void *);
void func_8010C37C(u8 *);
void func_8010C4A4(void *);
extern u8 D_800B51CC[];
extern s16 D_800B5206;
/* Watch for the player and pick the attack while the timer runs. */
void func_8010C20C(u8 *actor) {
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
            func_8010C37C(actor);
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
            func_8010C4A4(actor);
        } else {
            func_8010BED8(actor);
        }
    }
}

/* Turns back on hitting a wall, otherwise keeps moving. */
void func_8010C37C(u8 *actor) {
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
        func_8010BE3C(actor);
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
void func_8010C470(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C4A4);

void func_8010C5F8(u8 *work) {
    D_8011E060[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C634);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C6DC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C6F8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C720(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

/* On animation end, choose the next state for this variant. */
void func_8010C758(u8 *actor) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C7F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C8BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C9A8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CAB4);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC98(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CCE0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD7C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CDEC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D0C0);
extern s32 (*D_8011E088[])();

/* Run the state handler, then fade the actor's tint out step by step. */
void func_8010D148(u8 *work) {
    s8 delay;

    D_8011E088[work[0xA]]();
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
void func_8010D248(u8 *actor) {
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
void func_8010D2FC(void *arg0) {
    func_8010BCC8(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D33C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D3A4);
/* Turn toward the stored heading, then switch state when it is reached. */
void func_8010D45C(u8 *actor) {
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
void func_8010D4FC(UpdateActor *arg0) {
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

void func_8010D584(u8 *work) {
    D_8011E09C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D5C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D6EC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D838);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DA68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DAFC);
/* Check the ground and walls, stepping back if the floor height changed. */
void func_8010DB84(UpdateActor *actor) {
    u8 *st = (u8 *)actor + 0x348;
    s32 y;

    M2C_FIELD(actor, s32 *, 0x35C) = 0;
    if (func_8004B414(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x35C) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = func_80048E6C((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x35C) |= 4;
            }
        } else {
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
        M2C_FIELD(st, s32 *, 0x14) |= 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DC7C);
M2C_UNK func_8010DC7C();
M2C_UNK func_8010E3D0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DCB4(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37C) - 1;
    M2C_FIELD(arg0, u16 *, 0x37C) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E3D0();
        return;
    }
    func_8010DC7C();
}

M2C_UNK func_8010DC7C(void *);
M2C_UNK func_8010E3B8(void *);
M2C_UNK func_8010E3FC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DD00(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x35C) & 5) {
        func_8010E3FC();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37E) - 1;
    M2C_FIELD(arg0, u16 *, 0x37E) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E3B8(arg0);
        return;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), (s32) M2C_FIELD(arg0, s16 *, 0x46), (s32) M2C_FIELD(arg0, s16 *, 0x48));
    func_8010DC7C(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DD90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DDF4);

void func_8010DED8(u8 *work) {
    D_8011E0D8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DF14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DFF4);
M2C_UNK func_8010E430();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E12C(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x380) - 1;
    M2C_FIELD(arg0, u16 *, 0x380) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E430();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E168);

void func_8010E248(u8 *work);
void func_8010E2C8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010E208(u8 *work) {
    if (work[0xA] == 0) {
        func_8010E248(work);
    } else {
        func_8010E2C8(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E248);
M2C_UNK func_8010E33C();
M2C_UNK func_8010E360(u8 *);
M2C_UNK func_8010E3FC(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E2C8(u8 *work) {
    func_8010E33C();
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        if (M2C_FIELD(work, u8 *, 9) == 6) {
            M2C_FIELD(work, s8 *, 0xAC) = 4;
            M2C_FIELD(work, u8 *, 9) = 7U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            return;
        }
        func_8010E3FC(work);
        return;
    }
    func_8010E360(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E33C(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x35C) & 1;
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
    }
    return temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E360);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E3FC(u8 *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xAC) != 1) {
        M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x384) = temp_v0;
    return (s32) temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E430);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E460);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E480);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E7BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E94C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EA34);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EAC8);
s16 func_80031BEC(void *, M2C_UNK *, s16, M2C_UNK);
extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB04(void *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), 0x400);
        if (temp_v0 >= 0) {
            if (temp_v0 < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-temp_v0 >= 0x69) {
block_5:
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x10;
        }
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EB94);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EC64);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED68(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ED90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EDD4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EE7C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEB0(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = M2C_FIELD(arg0, u16 *, 0x34C) - 1;
        M2C_FIELD(arg0, u16 *, 0x34C) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0;
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEF4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 1;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EF20);

void func_8010F020(u8 *work) {
    D_8011E134[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F05C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F0A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F1B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F2D4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F3A0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F4A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F51C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F780);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F888(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F8B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F8E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FA68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FBB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FD88);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110018);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801101D4);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103D0(void *arg0) {
    func_8003187C();
    func_800318D8(M2C_FIELD(arg0, void **, 0x514));
    func_800318D8(M2C_FIELD(arg0, void **, 0x518));
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110410);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011047C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801106F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801109A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110CA0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801110E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111218);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111450);
/* Walker settling onto the ground. Step 0 sets a 28-frame wait. Step 1 counts
 * it down, moves forward, snaps to the floor height, and goes back to its
 * last good position if the floor is more than 32 units above or below it. */
void func_80111508(u8 *actor) {
    u16 *wait = (u16 *)(actor + 0x4E0);
    s32 floor;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *)(actor + 0x44) = 0;
        wait[2] = 0x1C;
        wait[4] = 0;
        wait[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--wait[2] <= 0) {
            wait[0] |= 5;
        }
        func_8002FEA4(actor, *(s16 *)(actor + 0x44) << 3, 0, 0);
        func_8004B414(actor);
        floor = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = floor;
        *(s32 *)(actor + 0x20) = floor << 16;
        if (((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0)
                 ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                 : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
        }
        break;
    }
}

RODATA_FILE(04);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111650);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111B08);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111DC0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801120A8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011243C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801127A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80112918);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*D_8011E2A8[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void func_80112B5C(UpdateActor *actor) {
    u16 pos[4];

    D_8011E2A8[actor->routine](actor);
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

extern TextureOffset D_8011E278[], D_8011E290[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_801135DC(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80112C84(ThrownObject *object) {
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
        object->u = D_8011E290[object->frame].u;
        object->v = D_8011E290[object->frame].v;
    } else {
        object->u = D_8011E278[object->frame].u;
        object->v = D_8011E278[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801135DC(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

s32 func_80113878(ThrownObject *);
s32 func_8011396C(ThrownObject *, void *);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void func_80112E7C(ThrownObject *obj) {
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
            func_8011396C(obj, effect);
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
        obj->u = D_8011E290[obj->frame].u;
        obj->v = D_8011E290[obj->frame].v;
    } else {
        obj->u = D_8011E278[obj->frame].u;
        obj->v = D_8011E278[obj->frame].v;
    }
    func_80113878(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    if (func_801135DC(obj)) {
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
void func_801130F0(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_8011E290[obj->frame].u;
        obj->v = D_8011E290[obj->frame].v;
    } else {
        obj->u = D_8011E278[obj->frame].u;
        obj->v = D_8011E278[obj->frame].v;
    }
    obj->radius = 0x20;
    work = func_80031618();
    if (work != NULL) {
        func_8011396C(obj, work);
    }
    obj->flags = 0;
    func_800318D8((s32)obj);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801131FC);
/* Start the effect sprite: colour, position history and texture frame. */
void func_80113490(u8 *actor) {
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
        M2C_FIELD(actor, u8 *, 0x96) = D_8011E290[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011E290[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_8011E278[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011E278[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801135DC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80113878);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011396C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801139C4);

void func_80113A00(u8 *work) {
    D_8011E2BC[work[0x8]](work);
}

extern u8 Player_work[];
s32 func_80030254(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80113A3C;
typedef struct { s32 w[4]; } Words4_80113A3C;

/* Sets up a shot's sprite, then aims its velocity according to its kind. */
void func_80113A3C(u8 *obj) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80113D08);

extern u8 D_8011E2D0[];
void func_800318D8(void *);
void func_8002FEA4(void *, s32, s32, s32);
TrailEffect *func_80031618(void);
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80113F64(Projectile *shot) {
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
        shot->u = D_8011E2D0[shot->frame];
        shot->v = D_8011E2D0[shot->frame + 1];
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

extern u8 D_8011E2D0[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_8011417C(Projectile *shot) {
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
        shot->u = D_8011E2D0[shot->frame];
        shot->v = D_8011E2D0[shot->frame + 1];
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114394);
extern s32 (*D_8011E2D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801143B4(void *arg0) {
    D_8011E2D8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114400);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801144E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801149F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A10);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A18);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114D5C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114EE0);
RODATA_FILE(05);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115014);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801157F0);
extern s32 (*D_8011E304[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115898(void *arg0) {
    D_8011E304[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xbc) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801158E4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115A0C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115BD0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115BF0);

void func_80115D78(u8 *work) {
    D_8011E314[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115DB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115E60);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011600C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801160BC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xE8) != 0) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0x40;
        M2C_FIELD(arg0, s16 *, 0x44) = 0xC8;
        M2C_FIELD(arg0, s16 *, 0x10A) = 0x20;
        M2C_FIELD(arg0, s16 *, 0xD2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x46) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 4;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116104);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801161E0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801162EC);

void func_801163B4(u8 *work);
void func_801163F0(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80116374(u8 *work) {
    if (work[0xA] == 0) {
        func_801163B4(work);
    } else {
        func_801163F0(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801163B4(u8 *work) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(work, s16 *, 0x54);
    if (temp_v1 == 0xC0) {
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(work, s16 *, 0x54) = (s16) (temp_v1 + 0x20);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801163F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801164BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011650C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011656C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011661C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801166C4);

void func_8011678C(u8 *work);
void func_80116800(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8011674C(u8 *work) {
    if (work[0xA] == 0) {
        func_8011678C(work);
    } else {
        func_80116800(work);
    }
}

extern s32 D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011678C(u8 *work) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80);
    if ((temp_v0 << 0x10) != 0) {
        M2C_FIELD(work, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(work, s16 *, 0x56) + temp_v0) & 0xFFF);
        return;
    }
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116800);

void func_80116968(u8 *work);
void func_80116A30(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80116928(u8 *work) {
    if (work[0xA] == 0) {
        func_80116968(work);
    } else {
        func_80116A30(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116968);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116A30(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0xEC) & 1) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        M2C_FIELD(work, s16 *, 0xD0) = 0x1E;
        M2C_FIELD(work, s8 *, 9) = 3;
        M2C_FIELD(work, s8 *, 0xA) = 0;
        return;
    }
    func_8002FEA4(work, (s32) M2C_FIELD(work, s16 *, 0x44), (s32) M2C_FIELD(work, s16 *, 0x46), (s32) M2C_FIELD(work, s16 *, 0x48));
    M2C_FIELD(work, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(work, s16 *, 0x46) + M2C_FIELD(work, u16 *, 0x4E));
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116AB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116BB8);

void func_80116BD8(u8 *work) {
    D_8011E398[work[0x8]](work);
}

RODATA_FILE(06);
#include "stage_effect_init.h"
void func_80116C14(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80116EA4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_80116F08(ColorFade *fade) {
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
void func_80116FEC(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_80117040(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_801170B0(u8 *work) {
    D_8011E3AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801170EC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117180);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801171FC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117204);

void func_8011720C(u8 *work) {
    D_8011E3BC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117248);
s32 func_80048C60(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117300(void *arg0) {
    if (func_80048C60(&D_800B51C4) == M2C_FIELD(arg0, u16 *, 0xC)) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117354);

void func_80117488(u8 *work) {
    D_8011E41C[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801174C4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

#include "stage_texture_scroll.h"
extern ScrollEntry D_8011E3E0[];
extern u8 *D_80098934;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* Scroll a wrapping texture, at full and half size, by moving video memory. */
void func_801174E0(u8 *work) {
    ScrollRect rect;
    s32 kind = work[3];
    s32 scroll = work[0xA];
    ScrollMovePrim *prim;

    if (Sce_flag_test(D_8011E3E0[kind].flag) == 0) {
        return;
    }
    if (M2C_FIELD(work, s8 *, 0xC) != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_8011E3E0[kind].bigX;
        rect.y = D_8011E3E0[kind].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, D_8011E3E0[kind].bigX, D_8011E3E0[kind].bigY - 0x40);
        SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_8011E3E0[kind].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_8011E3E0[kind].bigX, D_8011E3E0[kind].bigY - scroll);
            SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        }
    }
    scroll >>= 1;
    if (M2C_FIELD(work, s8 *, 0xC) != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_8011E3E0[kind].smallX;
        rect.y = D_8011E3E0[kind].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, D_8011E3E0[kind].smallX, D_8011E3E0[kind].smallY - 0x20);
        SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_8011E3E0[kind].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_8011E3E0[kind].smallX, D_8011E3E0[kind].smallY - scroll);
            SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        }
    }
    if (work[0xB] != 0) {
        work[0xA] = (work[0xA] + D_8011E3E0[kind].speed) & 0x3F;
    } else {
        work[0xA] = (work[0xA] - D_8011E3E0[kind].speed) & 0x3F;
    }
}

void func_80117878(u8 *work) {
    D_8011E424[work[0x8]](work);
}

RODATA_FILE(07);
extern s32 *D_8011E430[];
extern s8 D_8011E9E0;
extern u8 D_8011E9E1;
s32 Sce_flag_off(s32);

/* This file declares the area number as a 16-bit value. Here it is read as a signed byte
   through its address, which is how the original holds that address in a register. */
typedef struct {
    s8 number;
} AreaByte78B4;

// Set-up: take this area's table entry, then clear the scenario flag that belongs to the stage.
void func_801178B4(u8 *work) {
    work[0] = 1;
    M2C_FIELD(work, s8 *, 0x1D) = -1;
    M2C_FIELD(work, s8 *, 0x1C) = -1;
    M2C_FIELD(work, s32 *, 0x14) = D_8011E430[((AreaByte78B4 *)&D_800C1B60)->number][D_800C1B61];
    M2C_FIELD(work, s32 *, 0x18) = 0;
    D_8011E9E0 = -1;
    D_8011E9E1 = 0xFF;
    switch (((AreaByte78B4 *)&D_800C1B60)->number) {
    case 0:
        Sce_flag_off(0x630);
        break;
    case 9:
        Sce_flag_off(0x610);
        break;
    case 14:
        Sce_flag_off(0x610);
        break;
    case 19:
        Sce_flag_off(0x620);
        break;
    case 20:
        Sce_flag_off(0x609);
        break;
    case 26:
        Sce_flag_off(0x605);
        break;
    case 29:
        Sce_flag_off(0x604);
        break;
    }
    work[8] = 1;
    func_801179AC(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801179AC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117E6C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118308);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011864C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118704);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118878);
/* Start opening once the event flag is set or the carried object changes. */
void func_8011893C(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&D_800B51C4)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118A68);
#include "stage_event_slot.h"
extern EventSlot D_8015C008[];

/* Writes this event's value into its slot of the table, then marks the event finished. */
void func_80118B04(u8 *work) {
    D_8015C008[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

extern s32 (*D_8011E4D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118B30(void *arg0) {
    D_8011E4D8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118B7C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118C3C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118D98(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118DB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118DC0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118FC0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119074);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119374);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119390);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119404);
/* Start opening once the event flag is set or the carried object changes. */
void func_801194C8(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&D_800B51C4)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801195F4);

/* Writes this event's value into its slot of the table, then marks the event finished. */
void func_80119694(u8 *work) {
    D_8015C008[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801196C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119A5C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119D50);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119D6C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119DE0);
/* Start opening once the event flag is set or the carried object changes. */
void func_80119EA4(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&D_800B51C4)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119FD0);

/* Writes this event's value into its slot of the table, then marks the event finished. */
void func_8011A070(u8 *work) {
    D_8015C008[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011A09C);
void *func_800317AC(s32);
/* Spawn a follow-up effect in a free slot, then close this one. */
void func_8011A440(void *work) {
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

