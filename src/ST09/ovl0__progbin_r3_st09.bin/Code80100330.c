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
u8 *func_80036294(s32);
void func_80036478(u8 *, s32, s32);
void func_8002F9C4(u8 *, s32);
extern u8 **D_80098844;
extern u8 D_8011DE20[];

/* Initialises the actor, its script cursor and its three message chains. */
void func_8010116C(u8 *actor) {
    u8 value;
    u8 index;
    u8 **table;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    index = actor[2];
    *(s16 *)(actor + 0x328) = 0x26;
    *(s32 *)(actor + 0x32C) = 0;
    *(s32 *)(actor + 0x330) = 0;
    table = D_80098844;
    *(s32 *)(actor + 0x33C) = 0;
    *(s32 *)(actor + 0x340) = 0;
    func_80036478(actor + 0x34C, table[index][0xF], -0x60);
    *(s16 *)(actor + 0x35C) = 0;
    *(s16 *)(actor + 0x35E) = 0;
    *(s16 *)(actor + 0x364) = 0;
    *(s16 *)(actor + 0x360) = 4;
    *(u8 **)(actor + 0x368) = func_80036294(*(s8 *)(actor + 0xD));
    *(u8 **)(actor + 0x36C) = func_80036294(*(s8 *)(*(u8 **)(actor + 0x368) + 0xD));
    *(u8 **)(actor + 0x370) = func_80036294(*(s8 *)(*(u8 **)(actor + 0x368) + 0xE));
    value = D_80098844[actor[2]][8];
    *(u8 **)(actor + 0x78) = D_8011DE20;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s16 *)(actor + 0x6E) = value << 4;
    *(s16 *)(actor + 0xB0) = value << 4;
    *(s16 *)(actor + 0xB2) = value << 4;
    func_800322A8(actor, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x4210;
}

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
#include "stage_effect_vec.h"
extern u8 Player_work[];
#define HEIGHT_GAP(x) ((x) < 0 ? -(x) : (x))
/* Charges at the player while staying on level ground. */
void func_80101C3C(u8 *actor) {
    u8 *state = actor + 0x328;
    s16 height;

    *(u8 **)(actor + 0x380) = Player_work;
    if (*(s32 *)(actor + 0x33C) & 0x2000000) {
        *(s16 *)(actor + 0x330) = 0;
    }
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x330) = D_80098844[actor[2]][0xA];
    case 1:
        if (*(s8 *)(actor + 0xA6) == 2) {
            Sound_call2(0xB6, actor + 0x14);
        }
        if (!(*(u16 *)state & 0x100)) {
            *(u16 *)state |= 1;
            break;
        }
        func_8002FEA4(actor, 0x200, 0, 0);
        *(s32 *)(state + 0x5C) = func_8004B414((UpdateActor *)actor);
        height = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        if (HEIGHT_GAP(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            actor[9] = 0xA;
            *(s16 *)(actor + 0xA) = 0;
            *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
            *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
        } else if ((*(s32 *)(state + 0x5C) & 0xF00) || (*(s32 *)(state + 0x14) & 0x2000000)) {
            *(EffectVecS *)(actor + 0x14) = *(EffectVecS *)(actor + 0x2C);
            *(EffectVecL *)(actor + 0x1C) = *(EffectVecL *)(actor + 0x34);
            actor[9] = 0xB;
            *(s16 *)(actor + 0xA) = 0;
        } else if (*(u32 *)(actor + 0x80) > 0x480000) {
            u8 *target = *(u8 **)(state + 0x58);

            if (func_80031E60(target + 0x1C, *(s16 *)(target + 0x56), 0x800, actor + 0x1C,
                              *(s16 *)(actor + 0x56), 0x400)) {
                actor[9] = 0xD;
                *(s16 *)(actor + 0xA) = 0;
                if (*(s8 *)(actor + 0xA6) == 1) {
                    *(u16 *)state |= 8;
                } else {
                    *(u16 *)state &= 0xFFF7;
                }
            }
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E84(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, s16 *, 0x330) = 0;
    }
}

s16 func_80031BEC(void *, M2C_UNK *, s16, M2C_UNK);

/* Turns toward the player, then keeps turning while a timer runs down. */
void func_80101EA8(u8 *actor) {
    u8 *st = actor + 0x328;
    s32 speed;

    *(u8 **)(actor + 0x380) = Player_work;
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x66) = ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(actor + 0x14, *(u8 **)(actor + 0x380) + 0x14, *(s16 *)(actor + 0x56), 0x800) >> 2;
        *(s16 *)(actor + 0x32C) = 4;
        *(s16 *)(actor + 0x330) = 0;
        (*(u8 **)(actor + 0x368))[0xF] |= 1;
        (*(u8 **)(actor + 0x36C))[9] = 0;
        (*(u8 **)(actor + 0x370))[9] = 0;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)st |= 1;
        }
        speed = *(s16 *)(actor + 0x66);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, (M2C_UNK *)(*(u8 **)(st + 0x58) + 0x14), *(s16 *)(actor + 0x56), speed < 0 ? -speed : speed)) & 0xFFF;
        break;
    }
}

/* Spins the actor and flags the state when the timer runs out. */
void func_80101FC8(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x32C) = 0x10;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x80) & 0xFFF;
        if ((s16)--state[2] <= 0) {
            state[0] |= 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102050);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102288);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801024C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010265C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102844);
#include "stage_work_1029f0.h"

/* Drifts the actor along the floor until time runs out or the floor drops. */
void func_801029F0(u8 *actor) {
    Work1029F0 *work = (Work1029F0 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x13;
        *(s16 *)(actor + 0x32C) = 0xD;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        if ((s16)--work->timer < 0) {
            actor[0xA] = 2;
            actor[0xAC] = 0;
            work->timer = 6;
        } else {
            func_8002FEA4(actor, -0xF0, 0, 0);
            func_8004B414((UpdateActor *)actor);
            *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
            if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0
                    ? *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20
                    : *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20) {
                actor[9] = 0xA;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            }
            break;
        }
    case 2:
        if ((s16)--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102B4C);
s32 func_80048E6C(u8 *);
void func_8002FEA4(void *, s32, s32, s32);
s32 func_8004B414(UpdateActor *);

/* Turns toward the target and walks until the height changes. */
void func_80102F30(u8 *actor) {
    u8 *state = actor + 0x328;
    s16 height;
    s32 turn;

    *(u8 **)(actor + 0x380) = Player_work;
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (*(u16 *)(actor + 0x328) & 8) {
            actor[0xAC] = 0x1B;
        } else {
            actor[0xAC] = 0x17;
        }
        *(s16 *)(state + 4) = 6;
        *(s16 *)(state + 8) = 0;
    case 1:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            actor[0xA] = 2;
            *(s16 *)(state + 4) = 4;
        } else {
            func_8002FEA4(actor, 0x180, 0, 0);
            *(s32 *)(state + 0x5C) = func_8004B414((UpdateActor *)actor);
            height = func_80048E6C(actor);
            *(s16 *)(actor + 0x16) = height;
            *(s32 *)(actor + 0x20) = height << 16;
            if ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0
                     ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                     : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
                actor[9] = 0xA;
                *(u16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            } else if (*(s32 *)(state + 0x5C) & 0xF00) {
                actor[9] = 0xB;
                *(u16 *)(actor + 0xA) = 0;
            }
            break;
        }
    case 2:
        if ((s16)--*(u16 *)(state + 4) >= 0) {
            break;
        }
        actor[0xA] = 3;
        *(s16 *)(actor + 0x66) =
            ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(actor + 0x14, (M2C_UNK *)(*(u8 **)(state + 0x58) + 0x14), *(s16 *)(actor + 0x56), 0x800) / 3;
        *(s16 *)(state + 4) = 3;
    case 3:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(actor + 0x14, (M2C_UNK *)(*(u8 **)(state + 0x58) + 0x14), *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66) < 0 ? -*(s16 *)(actor + 0x66) : *(s16 *)(actor + 0x66))) & 0xFFF;
        break;
    }
}

extern u8 D_8011DE30[];

// Count frames into the phase table and return the phase reached.
s32 func_80103170(u8 *actor) {
    u8 *sub = actor + 0x328;
    u8 *times = D_8011DE30;

    *(u16 *) (actor + 0x64) = 0;
    *(s32 *) (actor + 0x374) = 0;
    for (; *(s32 *) (sub + 0x4C) < 2; (*(s32 *) (sub + 0x4C))++) {
        *(u16 *) (actor + 0x64) += *(u8 *) (*(s32 *) (sub + 0x4C) + (s32) times);
        if ((*(u16 *) (sub + 2) & 0xF) < *(s16 *) (actor + 0x64)) {
            break;
        }
    }
    return *(s32 *) (sub + 0x4C);
}

/* Takes the pending damage, staggering or turning the actor when it adds up. */
s32 func_801031E8(u8 *actor) {
    extern u8 D_8011DE34[];
    s32 func_80031198(void *, void *);
    M2C_UNK Sound_call2(M2C_UNK, void *);
    u8 *state = actor + 0x328;

    *(s32 *)(actor + 0x374) = *(u32 *)(actor + 0x33C) & 0xFFFFFF;
    if (*(s32 *)(actor + 0x374) != 0) {
        if (*(u32 *)(actor + 0x33C) & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= *(s32 *)(actor + 0x374);
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x328) = (*(u16 *)(actor + 0x328) & 0xFFFD) | 0x820;
                *(s32 *)(actor + 0x374) = D_80098844[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x328) & 0x20) {
                *(u16 *)(actor + 0x332) += *(s32 *)(actor + 0x374);
                if ((*(u32 *)(actor + 0x33C) & 0x20000000) || *(s16 *)(actor + 0x332) >= D_80098844[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                    if (*(u16 *)(actor + 0x34A) & 1) {
                        *(s16 *)(actor + 0x64) = func_80031198(actor + 0x14, actor + 0x344);
                        if (((*(s16 *)(actor + 0x56) - *(s16 *)(actor + 0x64) + 0x400) & 0xFFF) < 0x800) {
                            actor[9] = 6;
                            *(u16 *)(actor + 0x56) = *(u16 *)(actor + 0x64);
                        } else {
                            actor[9] = 7;
                            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x64) + 0x800) & 0xFFF;
                        }
                    } else {
                        *(s16 *)(actor + 0x64) = func_80031198(D_8011DE34, actor + 0x344);
                        if (((*(s16 *)(actor + 0x64) - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                            actor[9] = 7;
                            *(u16 *)(actor + 0x56) = *(u16 *)(actor + 0x64);
                        } else {
                            actor[9] = 6;
                            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x64) + 0x800) & 0xFFF;
                        }
                    }
                    *(u16 *)(actor + 0xA) = 0;
                    *(u16 *)(state + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            } else {
                if ((*(u32 *)(actor + 0x33C) & 0x20000000) || *(s16 *)(actor + 0x332) >= D_80098844[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            }
            *(u16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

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
#include "stage_spawn_pose.h"
extern u8 D_8011C9A0[];
extern u8 D_8011DF24[];
u8 *func_80031418(void);

/* Creates the four effects and the helper model, then sets up the actor. */
void func_80107334(u8 *work) {
    u8 *part = work + 0x328;
    u8 *effect;
    u8 *entry;
    s16 i;

    if (!(work[0xF] & 0x40)) {
        for (i = 0; i < 4; i++) {
            effect = (u8 *)func_80031618();
            *(u8 **)(part + 0x50 + i * 4) = effect;
            if (effect != NULL) {
                (*(u8 **)(part + 0x50 + i * 4))[0] = 9;
                (*(u8 **)(part + 0x50 + i * 4))[2] = 0xF;
                (*(u8 **)(part + 0x50 + i * 4))[3] = 1;
                (*(u8 **)(part + 0x50 + i * 4))[0xC] = work[3] >> 4;
            } else {
                func_80031824(work);
                while (i == 0) {
                    i--;
                    func_80031988(*(u8 **)(part + 0x50 + i * 4));
                }
                return;
            }
        }
        work[0xD] = (*(u8 **)(part + 0x58))[1];
        work[0xE] = (*(u8 **)(part + 0x5C))[1];
        *(u8 **)(part + 0x4C) = func_80031418();
        if (*(u8 **)(part + 0x4C) != NULL) {
            entry = &D_8011C9A0[*(s8 *)(work + 0xC) * 20];
            (*(u8 **)(part + 0x4C))[0] = entry[0];
            (*(u8 **)(part + 0x4C))[2] = entry[2];
            (*(u8 **)(part + 0x4C))[3] = entry[3];
            (*(u8 **)(part + 0x4C))[4] = entry[4];
            (*(u8 **)(part + 0x4C))[5] = entry[5];
            *(s32 *)(*(u8 **)(part + 0x4C) + 0xC) = *(s32 *)(entry + 8);
            {
                u8 *model = *(u8 **)(part + 0x4C);

                *(SpawnSVec *)(model + 0x2C) = *(SpawnSVec *)(entry + 0xC);
                *(SpawnSVec *)(model + 0x14) = *(SpawnSVec *)(model + 0x2C);
            }
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x1C) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x34) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x14) << 16;
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x20) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x38) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x16) << 16;
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x24) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x3C) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x18) << 16;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x54) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x5C) = 0;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x56) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x5E) = entry[7] << 4;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x58) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x60) = 0;
            (*(u8 **)(part + 0x4C))[0xD] = work[1];
        } else {
            func_80031824(work);
            for (i = 0; i < 4; i++) {
                func_80031988(*(u8 **)(part + 0x50 + i * 4));
            }
            return;
        }
    }
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 2;
    func_8002F9C4(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s32 *)(part + 0x34) = 0;
    *(s32 *)(part + 0x38) = 0;
    *(s32 *)(part + 0x3C) = 0;
    *(s32 *)(part + 0x40) = 0;
    *(s32 *)(part + 0x44) = 0;
    *(s32 *)(part + 0x48) = 0;
    *(u16 *)part = 6;
    *(s32 *)(part + 4) = 0;
    *(s32 *)(part + 8) = 0;
    *(s32 *)(part + 0x14) = 0;
    *(s32 *)(part + 0x18) = 0;
    *(s32 *)(part + 0x28) = 0;
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = D_80098844[work[2]][8] << 4;
    *(u8 **)(work + 0x78) = D_8011DF24;
    *(s32 *)(work + 0x20) = (*(s16 *)(work + 0x16) = func_80048E6C(work)) << 16;
    work[8] = 1;
    if (work[0xF] & 0x40) {
        work[9] = 2;
    } else {
        work[9] = 0;
    }
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(work + 0x15E) = 0x4210;
}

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

/* Throws two fragments each time the spin reaches a quarter turn. */
void func_80107870(u8 *actor) {
    u8 *work = actor + 0x328;
    u8 *shot;
    s16 i;

    *(s16 *)(actor + 0x330) = 0;
    switch (actor[0xA]) {
    case 0:
        *(u16 *)(actor + 0x36E) = (*(u16 *)(actor + 0x36E) + 0x40) & 0xFFF;
        if ((*(s16 *)(actor + 0x56) + *(u16 *)(actor + 0x36E)) & 0x3FF) {
            break;
        }
        actor[0xA] = 1;
        *(s16 *)(actor + 0x32C) = 0xF;
    case 1:
        if (--*(s16 *)(work + 4) >= 0) {
            break;
        }
        i = 0;
        do {
            shot = (u8 *)func_80031518();
            if (shot != 0) {
                shot[0] = 1;
                shot[2] = 9;
                shot[3] = 1;
                *(ActorVector *)(shot + 0x14) = *(ActorVector *)(actor + 0x14);
                *(ActorFixed *)(shot + 0x1C) = *(ActorFixed *)(actor + 0x1C);
                if (i != 0) {
                    *(u16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + *(u16 *)(work + 0x46) + 0x800) & 0xFFF;
                } else {
                    *(u16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + *(u16 *)(work + 0x46)) & 0xFFF;
                }
                func_8002FFC4(shot + 0x14, shot + 0x1C, *(s16 *)(shot + 0x64), 0x600, -0x7C0, 0);
            }
        } while (++i < 2);
        actor[0xA] = 0;
        break;
    }
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
}

#include "stage_w4_drop_vec.h"

/* Jumps with a trail, lands, and then removes itself and its parts. */
void func_80107A14(u8 *work) {
    u8 *state = work + 0x328;
    u8 *effect;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(work + 0x46) = -0x1E;
        *(s16 *)(work + 0x4E) = 3;
        effect = (u8 *)func_80031618();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x41;
            *(DropVec *)(effect + 0x38) = *(DropVec *)(work + 0x180);
        }
        *(s8 *)(work + 0xFB) = -1;
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 0xA;
        *(u16 *)(work + 0x328) = (*(u16 *)(work + 0x328) & 0xFFFB) | 8;
    case 1:
        if (--*(s16 *)(state + 4) < 0) {
            work[0xA] = 2;
            work[0] &= 0xFD;
            work[0xF] |= 4;
            effect = (u8 *)func_80031618();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                *(DropVec *)(effect + 0x38) = *(DropVec *)(work + 0x188);
            }
            func_80047148(work, work + 0x180);
            if (!(work[0xF] & 0x42)) {
                (*(u8 **)(state + 0x4C))[8] = 4;
            }
        } else {
            func_8002FEA4(work, 0, *(s16 *)(work + 0x46) << 4, 0);
            *(s16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
            func_8004B414((UpdateActor *)work);
            break;
        }
    case 2:
        if (!(work[0xF] & 0x40)) {
            if (work[0xF] & 2) {
                func_80031824(work);
                func_80031988(*(void **)(state + 0x50));
                func_80031988(*(void **)(state + 0x54));
            }
        } else {
            func_80031824(work);
        }
        break;
    }
}

/* Takes the pending hit, plays its sound and reports it handled. */
M2C_UNK func_80107C28(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x33C);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0) {
        if (hit & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            if ((s16)(*(u16 *)(actor + 0x6E) -= damage) <= 0) {
                actor[9] = 1;
                *(u16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x328) &= 0xFFFD;
                Sound_call2(0xA2, actor + 0x14);
            } else {
                Sound_call2(0xA0, actor + 0x14);
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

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

extern u8 D_8011DFAC[];

/* Sets up the actor; it starts differently depending on its kind and event flag. */
void func_801088B0(u8 *work) {
    s32 height;
    s32 hp;
    u8 **table;

    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 2;
    func_8002F9C4(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(u16 *)(work + 0x348) = 0xE;
    *(s32 *)(work + 0x34C) = 0;
    *(s32 *)(work + 0x350) = 0;
    table = (u8 **)(work[2] * 4 + (s32)D_80098844);
    *(s32 *)(work + 0x35C) = 0;
    *(s32 *)(work + 0x360) = 0;
    func_80036478(work + 0x36C, (*table)[0xF], -0x60);
    *(u16 *)(work + 0x37C) = *(u16 *)(work + 0x1A);
    *(s16 *)(work + 0x37E) = 4;
    *(s16 *)(work + 0x1A) = 0;
    hp = D_80098844[work[2]][8];
    *(u8 **)(work + 0x78) = D_8011DFAC;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = hp;
    switch (work[3]) {
    case 0:
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        func_800322A8(work, 0, 0);
        break;
    case 1:
        if (!Sce_flag_test(*(u16 *)(work + 0x37C))) {
            work[8] = 1;
            work[9] = 4;
            work[0xA] = 0xFF;
            work[0xB] = 0;
            work[0] &= 0xFD;
            func_800322A8(work, 0, 0);
            *(u16 *)(work + 0x348) = (*(u16 *)(work + 0x348) | 0x40) & 0xFFF9;
            break;
        }
    default:
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        work[8] = 1;
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        func_800322A8(work, 0, 0);
        *(s16 *)(work + 0x66) = 0;
        break;
    }
    *(s16 *)(work + 0x15E) = 0x4210;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108A8C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108C70);
#include "stage_w3_timer.h"

/* Runs a short timed state and raises the done flag. */
void func_80108C90(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        timer->time = 0x3C;
        timer->step = 0;
        timer->flags &= 0xFFDF;
    case 1:
        if (--timer->time < 0) {
            timer->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_step_back.h"
#define W4S ((StepBackActor *)work)
/* Walks the actor forward, turning back at walls and ledges. */
void func_80108D0C(u8 *work) {
    u8 *state = work + 0x348;
    s32 hit;
    s32 drop;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(work + 0x44) = 0x30;
        *(s16 *)(work + 0x4C) = 4;
        *(s16 *)(work + 0x34C) = 0x32;
        *(s16 *)(work + 0x34E) = 0x19;
        *(s16 *)(work + 0x350) = 0;
        *(u16 *)(work + 0x348) &= 0xFFDF;
    case 1:
        if (--*(s16 *)(state + 6) < 0) {
            *(s16 *)(state + 6) = 0x19;
            *(s16 *)(work + 0x44) = 0x30;
        }
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        func_8002FEA4(work, *(s16 *)(work + 0x44), 0, 0);
        *(s16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        hit = func_8004B414(work);
        W4S->pos.y = func_80048E6C(work);
        W4S->fpos.y = W4S->pos.y << 16;
        if (hit & 0xF00) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        drop = W4S->pos.y - W4S->prevPos.y;
        if (drop > 0x20) {
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
            work[9] = 4;
            *(s16 *)(work + 0xA) = 0;
            return;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && W4S->prevPos.y - W4S->pos.y > 0x20)) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        if (--*(s16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

#include "stage_w5_vec.h"

/* Walks toward the player, turning back at walls and ledges. */
void func_80108F90(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *player = Player_work;
    s32 hit;
    s32 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        *(u16 *)(actor + 0x44) = 0x100;
        *(u16 *)(actor + 0x4C) = 0x10;
        *(s16 *)(actor + 0x34C) = 0xC;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)(actor + 0x44) = 0x100;
            *(s16 *)(st + 4) = 0xC;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x30)) & 0xFFF;
        func_8002FEA4(actor, actor[0xA6], 0, 0);
        *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        if (hit & 0xF00) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
        }
        if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20) {
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
            actor[9] = 4;
            *(u16 *)(actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        if ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0 && *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20) || (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0 && *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20)) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
        }
        if (*(u32 *)(actor + 0x80) <= 0x1E847) {
            if (func_80031DCC(actor + 0x1C, *(s16 *)(actor + 0x56), 0x40, player + 0x1C, *(s16 *)(player + 0x56), 0x400) != 0) {
                actor[9] = 5;
                *(u16 *)(actor + 0xA) = 0;
                actor[0xAC] = actor[0xAD];
                break;
            }
        }
        if (!(*(u16 *)st & 0x10)) {
            *(u16 *)st = (*(u16 *)st | 1) & 0xFFDF;
        }
        break;
    }
}

RODATA_WORDS(D_8010014C, "0x00000000, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109260);

#include "stage_hop_debris.h"

/* Debris that waits for its flag, then hops and settles. */
void func_801095E8(u8 *actor) {
    HopDebris *debris = (HopDebris *)(actor + 0x348);
    s32 hit;

    switch (actor[0xA]) {
    case 0xFF:
        if (Sce_flag_test(*(u16 *)(actor + 0x37C)) == 0) {
            break;
        }
        actor[0] |= 2;
        *(u16 *)(actor + 0x348) |= 6;
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        if (debris->flags & 0x40) {
            *(s16 *)(actor + 0x44) = (debris->random & 3) << 7;
            *(s16 *)(actor + 0x46) = (-(debris->random & 0x30) + 1) << 4;
            *(s16 *)(actor + 0x4E) = (((debris->random >> 3) & 6) + 1) << 4;
            debris->flags &= 0xFFBF;
        } else {
            *(s16 *)(actor + 0x44) = 0x200;
            *(s16 *)(actor + 0x46) = -0x100;
            *(s16 *)(actor + 0x4E) = 0x40;
            *(u16 *)(actor + 0x56) &= 0xFFF;
        }
        debris->timer = 0x10;
        debris->bounces = 0;
        debris->unk08 = 0;
        debris->flags &= 0xFFD7;
    case 2:
        if ((s16)--debris->timer < 0) {
            actor[0xA] = 1;
            *(s16 *)(actor + 0x44) = 0x88;
            *(s16 *)(actor + 0x46) = -0xF0;
            *(s16 *)(actor + 0x4E) = 0x30;
        }
    case 1:
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        hit = func_8004B414(actor);
        if (hit & 0xF00) {
            *(s16 *)(actor + 0x44) = 0;
        }
        if (hit & 0x1000) {
            if ((s16)++debris->bounces == 1) {
                actor[0xA] = 2;
                actor[0xAC] = 5;
                *(s16 *)(actor + 0x44) = 0xF0;
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x4E) = 0;
                debris->timer = 2;
            } else {
                debris->flags |= 9;
            }
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010981C);
extern u8 D_8011DFB8[];

/* Picks the actor's next move from a random roll. */
s32 func_80109BB8(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = *(u16 *)(work + 0x34A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011DFB8[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 1;
    switch (i) {
    case 0:
        work[9] = 3;
        break;
    case 1:
        *(s16 *)(work + 0x66) = 0;
    case 2:
        *(s16 *)(work + 0x66) = 0x10;
        break;
    case 3:
        *(s16 *)(work + 0x66) = -0x10;
        break;
    }
    return 1;
}

#include "stage_effect_pos.h"
extern EffectPos D_80100180;
M2C_UNK Sound_call2(M2C_UNK, void *);
s32 func_80031198(void *, void *);

/* Applies a pending hit: takes damage, builds up stagger and turns the actor to react. */
s32 func_80109C94(u8 *actor) {
    EffectPos spot = D_80100180;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;
    s16 turn;

    damage = hit & 0xFFFFFF;
    if (damage) {
        if (hit & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFD) | 0x88;
                damage = D_80098844[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x348) & 8) {
                *(u16 *)(actor + 0x352) += damage;
                if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= D_80098844[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                    if (*(u16 *)(state + 0x22) & 1) {
                        angle = func_80031198(actor + 0x14, state + 0x1C);
                        turn = angle;
                        if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                            /* The nested loops only weigh this use, which puts turn in a0. */
                            do { do { *(s16 *)(actor + 0x56) = turn; } while (0); } while (0);
                        } else {
                            *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        *(u16 *)(actor + 0x56) = func_80031198(&spot, state + 0x1C);
                    }
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    *(u16 *)(state + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            } else {
                if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= D_80098844[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            }
            *(u16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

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
Bytes8_80106974 *func_8010AB1C(Bytes8_80106974 *, s32, s32, s32, s32);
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
s32 func_8010A9D0(void *arg0);
s32 func_8010AA1C(u8 *actor);
s32 func_80042238(u8 *);
void func_80042314(u8 *);
void func_8005C150(s32, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80106B10;

/* A character who gives the player something when spoken to. Each value of
   actor[8] is one step: get ready, wait until the player talks to it, freeze
   the player, play the hand-over, give the thing, talk again, let go.
   What is given comes from three bytes of the actor: 0xD says what kind (none,
   a plain thing, or with bit 0x80 an amount of money whose low byte is 0xE),
   0xE which one, and 0xC the scenario flag that is set afterwards.
   `kind` and `item` are one-byte variables that are also tested as whole
   numbers; the compiler keeps a second copy of each (the `move` after the
   `lb`) and sets aside eight bytes of stack for each. A draft that needs a
   spare array to reach the frame size is missing a variable like these. */
void func_8010A13C(u8 *actor) {
    TalkState_80106B10 *state = (TalkState_80106B10 *)(actor + 0x308);
    u8 *player = Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor[8]) {
    case 0:
        func_80109FA0(actor);
        actor[8]++;
    case 1:
        if (func_8010A9D0(actor) & 0xFF) {
            func_800322A8(actor, 0, 0);
        } else {
            func_800322A8(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor[8]++;
    case 2:
        if (*(u8 **)(player + 0x184) == actor) {
            if (func_8010AA1C(actor) & 0xFF) {
                actor[8]++;
            } else {
                *(u8 **)(player + 0x184) = NULL;
            }
        }
        break;
    case 3:
        if (func_80042238(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0x448] = 0x30;
            *(s32 *)(player + 0xC) = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor[0] |= 1;
            actor[6] |= 1;
            actor[8]++;
        }
        break;
    case 4:
        actor[8]++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            func_800322A8(actor, 1, 0);
            Sound_call2(0x103, actor + 0x14);
        } else {
            actor[8]++;
        }
        actor[8]++;
        break;
    case 7:
        if (func_8010A9D0(actor) & 0xFF) {
            kind = actor[0xD];
            if (kind == 0) {
                func_80063BC8(actor + 0x14, 2, 0, (s8)actor[0xE]);
            } else if (kind == 1) {
                func_80063BC8(actor + 0x14, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | actor[0xE]) * 10;
                func_8005C150(2, 1, amount / 10, 0);
                Sce_flag_on((s8)actor[0xC] + 0x400);
            } else {
                item = actor[0xE];
                if (item == -1) {
                    func_8005C150(2, 2, 0, 0);
                } else {
                    if ((s8)actor[0xC] == 0x40 || (s8)actor[0xC] == 0x42) {
                        func_80063BC8(actor + 0x14, 2, 0, 0xC);
                    } else {
                        func_8005C150(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)actor[0xC] + 0x400);
                    player[0x448] = 0x35;
                }
            }
        } else {
            func_8005C150(2, 2, 0, 0);
        }
        actor[8]++;
        break;
    case 8:
        if (!(Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                func_800322A8(actor, 2, 0);
                Sound_call2(0x104, actor + 0x14);
            } else {
                actor[8]++;
            }
            actor[8]++;
        }
        break;
    case 6:
    case 9:
        if ((s8)actor[0xA7] < 0) {
            actor[8]++;
        }
        func_80032488((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        func_80042314(player);
        *(u8 **)(player + 0x184) = NULL;
        player[0] |= 2;
        state->flags &= 0xFFFD;
        actor[8] = 1;
        break;
    }
    func_80051B68((void *)actor, 1, 0, 0);
    func_800341BC(actor + 0x14, 0x28, 0, 0x8000, actor[1], &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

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

void func_80047148(void *, void *);

/* Leaves an effect at the actor's anchor and removes the actor. */
void func_8010A938(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x310);
        func_80047148(actor, actor + 0x14);
        func_80031824(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A9B0);
/* True while the flag is clear and the slot is used. */
s32 func_8010A9D0(void *arg0) {
    if (Sce_flag_test(*(s8 *)((u8 *)arg0 + 0xC) + 0x400) == 0) {
        if (*(s8 *)((u8 *)arg0 + 0xE) != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

extern u8 D_800B5274[];
extern s32 func_80030418(u8 *, u8 *, s16 *, u8 *);

/* Records the positions and reports whether the probe around the player is clear. */
s32 func_8010AA1C(u8 *actor) {
    u8 out[16];
    s16 size[4];

    *(EffectVecS *)(actor + 0xC4) = *(EffectVecS *)(actor + 0x180);
    *(EffectVecS *)D_800B5274 = *(EffectVecS *)&D_800B51C4;
    size[0] = 2;
    size[1] = 9;
    size[2] = 4;
    if (func_80030418(actor, Player_work, size, out) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes the damage of a hit and starts the death step when empty. */
M2C_UNK func_8010AAB4(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x320);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
        *(u16 *)(actor + 0x6E) -= damage;
        *(s16 *)(actor + 0x30A) = 0xA;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[8] = 4;
            actor[9] = 0;
        }
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat801074F0;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

// Rotate a local offset by a heading, mirroring it when the side is negative.
Bytes8_80106974 *func_8010AB1C(Bytes8_80106974 *out, s32 angle, s32 side, s32 height, s32 depth) {
    EffectVecS in;
    EffectVecS rotated;
    Mat801074F0 matrix;
    s16 x = side;
    s16 z = depth;
    s16 y = height;

    if (x < 0) {
        x = -x;
        z = -z;
        angle += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(angle, &matrix);
    ((s16 *) &in)[0] = z;
    ((s16 *) &in)[1] = y;
    ((s16 *) &in)[2] = -x;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_80106974 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Drops a pickup where the actor stood and sends the actor home. */
s32 func_8010ABFC(u8 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s8 *item;

    item = func_80031518();
    if (item != NULL) {
        item[0] = 3;
        item[2] = 6;
        item[3] = 0;
        func_8002FEA4(work, 0x6E, 0, 0);
        *(u16 *)(work + 0x16) -= 0x3C;
        *(HomeShortVec *)(item + 0x14) = *(HomeShortVec *)(work + 0x14);
        *(s32 *)(item + 0x1C) = *(s16 *)(item + 0x14) << 16;
        *(s32 *)(item + 0x20) = *(s16 *)(item + 0x16) << 16;
        *(s32 *)(item + 0x24) = *(s16 *)(item + 0x18) << 16;
        *(u16 *)(item + 0x64) = *(u16 *)(work + 0x56);
        *(s32 *)(item + 0x9C) = 0x20;
        *(s32 *)(item + 0xA0) = 0x10;
        *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
        *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
        Sound_call2(0xB2, work + 0x14);
    }
    return item != NULL;
}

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

extern s16 D_800B5206;
s32 func_80031DCC(void *, s32, s32, void *, s32, s32);
s32 func_80031F84(void *, void *, s32, s32);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
void func_8010D4FC(UpdateActor *arg0);
void ApplyMatrix(void *, void *, void *);
extern void (*D_8011E00C[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010B084;
typedef struct { s32 x, y, z, pad; } Vec32_8010B084;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_8010B084;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_8010B084;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_8010B084;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_8010B084 pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_8010B084;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_8010B084 pos;
    Vec32_8010B084 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_8010B084 turn;
    u8 pad67[0x6E - 0x67];
    s16 hp;
    u8 pad70[3];
    s8 x73;
    u8 pad74[0x80 - 0x74];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    u8 xA6;
    u8 padA7[0xAC - 0xA7];
    u8 action;
    u8 padAD[0xB2 - 0xAD];
    s16 prevHp;
    u8 padB4[0xC4 - 0xB4];
    Body_8010B084 body;
    u8 padCC[0x15E - 0xCC];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B084 x180;
    u8 pad188[8];
    Vec16_8010B084 part1;
    u8 pad198[8];
    Vec16_8010B084 part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_8010B084 hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_8010B084 touch;
} Actor_8010B084;

/* The whole frame of a large enemy.
   First what happened to it: a hit takes health, and then it dies, is knocked
   back (a heavy hit, or many light ones in a short time), flinches, or turns on
   the player. Without a hit, and while the player touches it, it picks what to
   do next from how far away and where the player is. Then the routine for the
   chosen step runs, and last the hit boxes for the next frame are handed to
   the engine: the body, and two more that follow two of its moving parts.
   Where a field is reached through `actor` and where through one of the four
   pointers into it is as the original has it; each choice shows in the base
   register of the instruction. */
void func_8010B084(void *arg) {
    Actor_8010B084 *actor = arg;
    Touch_8010B084 *touch = &actor->touch;
    Body_8010B084 *body = &actor->body;
    Hurt_8010B084 *hurt = &actor->hurt;
    Turn_8010B084 *turn = &actor->turn;
    u8 *player = Player_work;
    s32 damage;
    s32 angle;
    Vec16_8010B084 in;
    Vec32_8010B084 out;

    actor->body.flags &= 0xF7;
    if (func_8003648C(actor->touch.x20, (void *)actor) != 0) {
        actor->body.flags |= 8;
    }
    if (actor->hurt.cooldown != 0) {
        actor->hurt.cooldown--;
    }
    if (actor->hurt.taken != 0) {
        actor->hurt.taken--;
    }
    damage = actor->touch.hit & 0xFFFFFF;
    if (damage != 0) {
        if (actor->step == 1) {
            actor->hurt.hits++;
        }
        actor->prevHp = actor->hp;
        actor->hp -= damage;
        actor->hurt.taken += damage;
        if (actor->hp <= 0) {
            actor->step = 7;
            actor->body.flags &= 0xFD;
        } else {
            actor->x15E = 0x7FFF;
            if ((!(actor->body.flags & 0x10) && actor->hurt.taken >= D_80098844[actor->kind][9]) ||
                (actor->touch.hit & 0x20000000)) {
                if (actor->step != 5) {
                    Sound_call2(0xA2, &actor->pos);
                    body->flags = (body->flags | 0x10) & 0xDF;
                    hurt->taken = 0;
                    hurt->hits = 0;
                    hurt->cooldown = 0x1E;
                    actor->step = 6;
                    angle = func_80031F84(&actor->pos, touch->x10, actor->angle, 0);
                    actor->speed = 0xC0;
                    actor->rise = -0xC0;
                    body->flags &= 0xFD;
                    actor->angle = (angle + 0x800) & 0xFFF;
                    if (!(angle & 0xFFFF0000)) {
                        actor->stage = 0;
                        actor->action = 8;
                        func_800322A8(actor, 8, 0);
                    } else {
                        actor->stage = 1;
                        actor->action = 0xA;
                        func_800322A8(actor, 0xA, 0);
                    }
                }
            } else {
                Sound_call2(0xA0, &actor->pos);
                if (actor->hurt.cooldown != 0) {
                    if (actor->hurt.hits == 2 && actor->step != 5) {
                        actor->step = 5;
                        actor->stage = 0;
                        actor->action = 6;
                        func_800322A8(actor, 6, 0);
                        actor->body.flags |= 0x40;
                    }
                } else {
                    actor->hurt.cooldown = 0x1E;
                    actor->hurt.hits = 0;
                    if (func_80031DCC(&actor->fixed, actor->angle, 0x400, player + 0x1C, D_800B5206, 0x400) == 0 &&
                        actor->step != 8) {
                        actor->step = 6;
                        actor->stage = 4;
                        func_80031BEC(&actor->pos, (void *)(player + 0x14), actor->angle, actor->touch.x3A);
                        actor->action = 0xD;
                        func_800322A8(actor, 0xD, 0);
                    }
                }
            }
        }
    } else if (actor->step != 2 && actor->step != 3 && actor->step != 4 && actor->step != 5 &&
               !(actor->body.flags & 0x10) && actor->step != 8) {
        if (actor->touch.x3E != 0) {
            actor->touch.x3E--;
        }
        if (actor->body.flags & 8) {
            if (actor->step != 1) {
                if (func_80031DCC(&actor->fixed, actor->angle, 0x400, player + 0x1C, D_800B5206, 0x400) != 0) {
                    if (actor->distance > 0x80000) {
                        actor->step = 1;
                        actor->stage = 0;
                    } else if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        touch->x3A = 0x80;
                    } else {
                        actor->step = 0;
                        actor->stage = 6;
                        if (!(body->flags & 0x80)) {
                            body->x7 = 0;
                            body->flags |= 0x80;
                        }
                        touch->x3A = 0x10;
                        if (actor->variant != 2 && !(body->flags & 1)) {
                            actor->step = 4;
                            actor->action = 5;
                            body->flags = (body->flags | 3) & 0x7F;
                            func_800322A8(actor, actor->action, 0);
                        }
                    }
                } else {
                    actor->step = 0;
                    actor->stage = 6;
                    if (!(actor->body.flags & 0x80)) {
                        actor->body.x7 = 0;
                        actor->body.flags |= 0x80;
                    }
                    actor->touch.x3A = 0x10;
                    if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        body->flags &= 0x7F;
                        touch->x3A = 0x80;
                    }
                }
            }
            if (actor->step == 0 && actor->stage == 6 && actor->action != 1) {
                actor->action = 1;
                func_800322A8(actor, 1, 0);
            }
        } else if (actor->step == 0) {
            if (actor->stage == 6) {
                actor->speed = 0x50;
                actor->stage = 0;
                actor->xF = 0;
                actor->touch.x3D = 0x78;
                actor->touch.x3C = 0;
                actor->body.flags &= 0x7E;
            }
        }
    }
    D_8011E00C[actor->step](actor);
    if (actor->xA6 & 4) {
        Sound_call2(0x159, &actor->pos);
    } else if (actor->xA6 & 8) {
        Sound_call2(0x15A, &actor->pos);
    }
    if (actor->step != 5 && actor->step != 6 && actor->step != 7) {
        func_8010D4FC((void *)actor);
    }
    if (actor->variant == 2) {
        if ((actor->x15E & 0x8000) && turn->x2 == 0) {
            actor->flags &= 0xFD;
        }
        if (!(actor->flags & 2)) {
            touch->pos = actor->x180;
            func_800341BC(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0x80);
        } else {
            touch->pos = actor->x180;
            func_800341BC(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
        }
    } else {
        touch->pos = actor->x180;
        func_800341BC(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
    }
    if (body->flags & 2) {
        in.x = 0;
        in.y = 0x4D0;
        in.z = -0x20;
        ApplyMatrix(actor->m228, &in, &out);
        touch->pos.x = actor->part1.x + out.x;
        touch->pos.y = actor->part1.y + out.y;
        touch->pos.z = actor->part1.z + out.z;
        func_800341BC(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
        ApplyMatrix(actor->m268, &in, &out);
        touch->pos.x = actor->part2.x + out.x;
        touch->pos.y = actor->part2.y + out.y;
        touch->pos.z = actor->part2.z + out.z;
        func_800341BC(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
    }
    if (actor->variant != 2 && (actor->flags & 2)) {
        func_8002C8CC((void *)actor, 0xA0, 0x200, 0);
    }
}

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

extern u8 D_8011E0A8[];

/* Initializes the actor: render scale and color, health and sound data from its type table.
 * The fields are read as array elements because plain casts change the order of the loads. */
void func_8010D5C0(u8 *actor) {
    s32 health;
    s32 sound;
    u8 *entry;

    ((s16 *)actor)[0x158 / 2] = 0x200;
    ((s16 *)actor)[0x15A / 2] = 0x200;
    ((s16 *)actor)[0x15C / 2] = 0x200;
    ((s16 *)actor)[0x15E / 2] = 0x4210;
    ((s16 *)actor)[0x54 / 2] = 0;
    ((s16 *)actor)[0x58 / 2] = 0;
    ((s16 *)actor)[0x48 / 2] = 0;
    ((s16 *)actor)[0x46 / 2] = 0;
    ((s16 *)actor)[0x44 / 2] = 0;
    ((s16 *)actor)[0x50 / 2] = 0;
    ((s16 *)actor)[0x4E / 2] = 0;
    ((s16 *)actor)[0x4C / 2] = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    func_80036478(actor + 0x348, 4, -0x60);
    ((u8 * *)actor)[0x78 / 4] = D_8011E0A8;
    ((s16 *)actor)[0x6E / 2] = ((s16 *)actor)[0xB0 / 2] = D_80098844[actor[2]][8] * 16;
    actor[0x74] = 0;
    ((s16 *)actor)[0xB2 / 2] = 0;
    ((s32 *)actor)[0x358 / 4] = 0;
    ((s32 *)actor)[0x35C / 4] = 0;
    ((s32 *)actor)[0x368 / 4] = 0;
    ((s32 *)actor)[0x36C / 4] = 0;
    entry = D_80098844[actor[2]];
    sound = entry[0xB];
    ((s16 *)actor)[0x37C / 2] = 0x100;
    ((s16 *)actor)[0x37E / 2] = 0x40;
    ((s32 *)actor)[0x378 / 4] = sound | 0x1000000;
    func_800322A8(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

extern void (*D_8011E0B4[])(UpdateActor *);
void func_8010DAFC(UpdateActor *actor);
/* Updates an actor: saves its pose, runs its step routine and refreshes its animation. */
M2C_UNK func_8010D6EC(void *arg0) {
#define actor ((UpdateActor *)arg0)
    UpdateState *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    actor->pad75[0] = actor->x74;
    func_8010D838(actor);
    if (actor->routine != 2) {
        state = &actor->state;
        *(s32 *)((u8 *)actor + 0x358) = func_8003648C(state, actor);
        D_8011E0B4[actor->step](actor);
        if (actor->action != actor->prevAction) {
            func_800322A8(actor, actor->action, 0);
        } else {
            func_80032488(actor);
        }
        func_8010DB84(actor);
        if (state != NULL) {
            func_8010DAFC(actor);
        } else {
            func_8010DAFC(actor);
        }
        if (actor->flags & 2) {
            func_8002C8CC(actor, 0x78, 0x200, 0);
        }
    }
#undef actor
}

typedef struct { u8 pad0[0xB2]; s16 timer; u8 padB4[0x386 - 0xB4]; s16 total; } Hit10D838;
extern void func_8010DA68(u8 *);

/* Applies the damage received this frame and picks the reaction. */
void func_8010D838(u8 *actor) {
    TrailEffect *effect;
    s32 damage;
    s32 guarded;
    u8 limit;

    if (*(s16 *)(actor + 0xB2) != 0) {
        *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB2) - 1;
    }
    damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;
    if (damage != 0) {
        guarded = actor[9] == 6;
        if (actor[9] == 8) {
            guarded = 1;
        }
        if (!guarded) {
            limit = D_80098844[actor[2]][9];
            if (actor[9] == 7) {
                *(s16 *)(actor + 0x6E) -= damage;
                Sound_call2(0xA0, actor + 0x14);
                *(s16 *)(actor + 0x15E) = 0x7FFF;
                if (*(s16 *)(actor + 0x6E) <= 0) {
                    effect = func_80031618();
                    if (effect != NULL) {
                        effect->flags = 5;
                        effect->type = 0x80;
                        effect->kind = 0;
                        *(EffectVecS *)((u8 *)effect + 0x38) = *(EffectVecS *)(actor + 0x14);
                    }
                    func_80047148(actor, actor + 0x14);
                    actor[8] = 2;
                    actor[9] = 0;
                    actor[0xA] = 0;
                } else {
                    *(s16 *)(actor + 0x386) += damage;
                    if ((*(s32 *)(actor + 0x368) & 0x20000000) || *(s16 *)(actor + 0x386) >= limit * 16) {
                        actor[0xAC] = 5;
                        func_8010DA68(actor);
                        actor[9] = 8;
                        actor[0xA] = 0;
                    }
                }
            } else {
                *(s16 *)(actor + 0xB2) += damage;
                if ((*(s32 *)(actor + 0x368) & 0x20000000) || *(s16 *)(actor + 0xB2) >= limit * 16) {
                    actor[0xAC] = 3;
                    ((Hit10D838 *)actor)->timer = 0;
                    ((Hit10D838 *)actor)->total = 0;
                    *(s32 *)(actor + 0x378) = D_80098844[actor[2]][0xB] | 0x1000000;
                    func_8010DA68(actor);
                    actor[9] = 6;
                    actor[0xA] = 0;
                } else {
                    Sound_call2(0xA3, actor + 0x14);
                }
            }
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
}

M2C_UNK func_8010E360(u8 *);

/* Plays a sound, turns toward the target and starts a jump. */
void func_8010DA68(u8 *actor) {
    s32 angle;

    Sound_call2(0x197, actor + 0x14);
    angle = func_80031F84(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
    if (angle & 0xFFFF0000) {
        *(s16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
    } else {
        *(s16 *)(actor + 0x56) = angle;
    }
    *(s16 *)(actor + 0x44) = 0x80;
    *(s16 *)(actor + 0x46) = -0x280;
    *(s16 *)(actor + 0x4E) = 0x40;
    func_8010E360(actor);
}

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

/* Turns the facing angle one step toward the target angle. */
void func_8010DD90(u8 *actor) {
    s16 angle = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x384);
    s16 current;

    if (angle == target) {
        func_8010E3D0(actor);
    } else {
        current = angle;
        if (target < angle) {
            *(s16 *)(actor + 0x56) = current - 0x10;
        } else {
            *(s16 *)(actor + 0x56) = current + 0x10;
        }
        *(s16 *)(actor + 0x56) &= 0xFFF;
        func_8010DC7C(actor);
    }
}

/* Turns toward the player and switches to the attack state when in view. */
void func_8010DDF4(u8 *actor) {
    u8 *player = Player_work;
    if (*(s32 *)(actor + 0x35C) & 5) {
        func_8010E3FC(actor);
    } else {
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, (M2C_UNK *)(player + 0x14), *(s16 *)(actor + 0x56), 0x40)) & 0xFFF;
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        if (func_80031DCC(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, D_800B5206, 0x800) != 0
            && *(u32 *)(actor + 0x80) <= 0xF4240) {
            *(s16 *)(actor + 0x380) = 0x10;
            actor[0xAC] = 2;
            actor[9] = 4;
            actor[0xA] = 0;
        }
    }
}

void func_8010DED8(u8 *work) {
    D_8011E0D8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DF14);
void Swing_Camera2(s32 mode, s32 a, s32 b, void *pos);

/* Flies until it hits something or its timer runs out, then moves on to the next step. */
void func_8010DFF4(u8 *actor) {
    u8 *part = actor + 0x348;
    s32 done = 0;
    s32 noisy;

    if (*(s32 *)(actor + 0x35C) & 1) {
        done = 1;
        if (actor[6] & 0x80) {
            Swing_Camera2(0x1E, 0x3E8, 0x1388, actor + 0x14);
        }
    }
    noisy = actor[0xA4] == 0;
    if (actor[0xA4] == 4) {
        noisy = 1;
    }
    if (noisy) {
        Sound_call2(0x196, actor + 0x14);
    }
    if (*(s32 *)(part + 0x14) & 4) {
        done = 1;
    }
    if (--*(u16 *)(part + 0x38) == 0) {
        done = 1;
    }
    if (done) {
        actor[0xAC] = 0;
        *(s32 *)(part + 0x30) = D_80098844[actor[2]][0xB] | 0x1000000;
        *(u16 *)(part + 0x38) = 0x30;
        actor[0xA]++;
    } else {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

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

/* Turns toward the player while a timer runs, then changes state. */
void func_8010E168(u8 *actor) {
    u8 *player = Player_work;

    if (*(s32 *)(actor + 0x35C) & 5) {
        *(s16 *)(actor + 0x44) = 0;
    }
    if (--*(u16 *)(actor + 0x382) == 0) {
        func_8010E3D0(actor);
    } else {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
            func_80031BEC(actor + 0x14, (M2C_UNK *)(player + 0x14), *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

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

#include "stage_w4_launch.h"
#define W4A ((LaunchActor *)work)
/* Once the busy flag clears, sets the launch velocity and advances. */
void func_8010E248(u8 *work) {
    func_8010E33C(work);
    if (W4A->busy == 0) {
        if (W4A->sub == 6) {
            W4A->velX = 0x40;
            W4A->velY = -0xE0;
        } else {
            W4A->velX = 0x40;
            W4A->velY = -0xA0;
        }
        do {
            W4A->accel = 0x20;
        } while (0);
        W4A->step++;
    }
    func_8010E360(work);
}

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
#include "stage_w5_hit.h"

extern u8 D_8011E0E4[];

/* Sets up the actor's model, animation and hit state. */
void func_8010E7BC(u8 *actor) {
    s16 height;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0;
    *(s16 *)(actor + 0x66) = 0;
    actor[0x74] = 0;
    actor[0x75] = 0;
    func_8002F9C4(actor, 0);
    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    func_80036478(actor + 0x388, 3, -0xC8);
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = D_80098844[actor[2]][8] << 4;
    *(u8 **)(actor + 0x78) = D_8011E0E4;
    height = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x15E) = 0x4210;
    func_800322A8(actor, 5, 0);
    ((W5Hit *)(actor + 0x348))->timer = 0xB4;
    ((W5Hit *)(actor + 0x348))->x34E = 0;
    ((W5Hit *)(actor + 0x348))->flags |= 1;
    ((W5Hit *)(actor + 0x348))->x358 = D_80098844[actor[2]][0xB];
    ((W5Hit *)(actor + 0x348))->x35C = D_80098844[actor[2]][0xC];
    ((W5Hit *)(actor + 0x348))->x35A = 0;
    ((W5Hit *)(actor + 0x348))->x35E = 0;
    *(s32 *)(actor + 0x368) = 0;
    *(s32 *)(actor + 0x36C) = 0;
    *(s32 *)(actor + 0x378) = 0;
    *(s32 *)(actor + 0x37C) = 0;
    ((W5Hit *)(actor + 0x348))->x350 = 0;
    *(W5Vec16 *)(actor + 0x398) = *(W5Vec16 *)(actor + 0x14);
}

s32 func_800302E4(void *, void *);

/* Chases the target, turning toward it until the animation ends. */
void func_8010E94C(u8 *actor) {
    u8 *body = actor + 0x348;
    s8 result;

    if (actor[3] != 0 && func_800302E4(actor + 0x14, actor + 0x398) >= 0xB) {
        actor[8] = 6;
        actor[9] = 0;
    } else {
        result = func_8010F8E8(actor);
        if (result != 0) {
            if (result < 0) {
                actor[8] = 5;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
                actor[0xAC] = 0;
            }
        } else if (*(u16 *)body & 0x20) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, &D_800B51C4, *(s16 *)(actor + 0x56), 0x34)) & 0xFFF;
            if (*(s8 *)(actor + 0xA7) < 0) {
                actor[0xAC] = 0;
                actor[8]++;
            }
        }
    }
}

extern void (*D_8011E110[])(u8 *);

/* Runs the actor's current step and counts down its two timers. */
void func_8010EA34(u8 *actor) {
    if ((s8)func_8010F8E8(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    D_8011E110[actor[9]](actor);
    if (*(s16 *)(actor + 0x34C)) {
        *(s16 *)(actor + 0x34C) -= 1;
    }
    if (*(s16 *)(actor + 0x350)) {
        *(s16 *)(actor + 0x350) -= 1;
    }
}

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

/* Turns toward the target and advances the step once nearly facing it. */
void func_8010EB94(u8 *actor) {
    s16 turn;

    turn = func_80031BEC(actor + 0x14, &D_800B51C4, *(s16 *)(actor + 0x56), 0x34);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (turn >= 0 ? turn < 0x34 : -turn < 0x34) {
        actor[0xAC] = 3;
        actor[9]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EC64);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED68(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ED90);
extern void (*D_8011E128[])(u8 *);
/* Leaves this behaviour when a check says so, else runs the current step. */
void func_8010EDD4(u8 *actor) {
    s8 state = func_8010FA68(actor);

    if (state != 0) {
        if (state < 0) {
            actor[8] = 4;
            actor[9] = 0;
            actor[0xAC] = 9;
            *(u16 *)(actor + 0x34C) = 0;
            *(u16 *)(actor + 0x348) &= 0xFFFD;
            return;
        }
    } else if ((s8)func_8010F8E8(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    D_8011E128[actor[9]](actor);
}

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

/* Slides the actor backwards with a slowing speed, then picks the next routine. */
void func_8010EF20(u8 *actor) {
    s16 speed;
    s16 frames;

    if ((s8)func_8010F8E8(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
    } else {
        frames = ++*(u16 *)(actor + 0x34C);
        speed = frames < 0x1B ? 3 : 0;
        if (frames < 0x15) {
            speed = 6;
        }
        if (frames < 0xF) {
            speed = 9;
        }
        if (frames < 9) {
            speed = 7;
        }
        if (frames < 4) {
            speed = 0;
        }
        *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        if (*(s8 *)(actor + 0xA7) < 0) {
            if (actor[3] != 0) {
                actor[8] = 6;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
            }
        }
    }
}

void func_8010F020(u8 *work) {
    D_8011E134[work[0x9]](work);
}

/* Picks the animation from the body flag and advances the step. */
void func_8010F05C(u8 *actor) {
    u16 *body = (u16 *)(actor + 0x348);

    if (body[0] & 8) {
        actor[0xAC] = 0xD;
    } else {
        actor[0xAC] = 0xA;
    }
    actor[0x74] = 1;
    body[2] = 0;
    body[3] = 0;
    actor[9]++;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F0A4);
extern s32 rsin(s32);
extern s32 rcos(s32);
typedef struct { s16 x[4]; } Pos8010F1B8;

// Drift along the heading; on the end flag, burst or switch to the next step.
void func_8010F1B8(u8 *actor)
{
    u8 *sub;
    u8 *effect;

    sub = actor + 0x348;
    *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(s16 *)(actor + 0x6E) == 0) {
            effect = (u8 *)func_80031618();
            if (effect) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x41;
                *(Pos8010F1B8 *)(effect + 0x38) = *(Pos8010F1B8 *)(actor + 0x14);
            }
            actor[8] = 7;
            actor[9] = 0;
        } else {
            if (*(u16 *)sub & 8) {
                actor[0xAC] = 0xF;
            } else {
                actor[0xAC] = 0xC;
            }
            *(s16 *)(sub + 4) = 0;
            actor[9]++;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F2D4);
/* Plays the step sounds or checks for a new state, then runs the current step. */
void func_8010F3A0(u8 *actor) {
    extern void (*D_8011E144[])(u8 *);
    s8 func_8010F8E8(u8 *actor);
    s8 result;

    if (actor[3] != 0) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
        if (*(s32 *)(actor + 0x378) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
    } else {
        result = func_8010FA68(actor);
        if (result != 0) {
            if (result < 0) {
                actor[8] = 4;
                actor[9] = 0;
                actor[0xAC] = 9;
                *(s16 *)(actor + 0x34C) = 0;
                *(u16 *)(actor + 0x348) &= 0xFFFD;
                return;
            }
        } else if (func_8010F8E8(actor) < 0) {
            actor[8] = 5;
            actor[9] = 0;
            return;
        }
    }
    D_8011E144[actor[9]](actor);
}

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

/* Applies pending damage; returns -1 when the part breaks, 1 when it only takes the hit. */
s32 func_8010F8E8(u8 *actor) {
    s8 result = 0;
    s32 limit = D_80098844[actor[2]][9];
    u8 *part = actor + 0x348;
    s32 damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            *(u16 *)(actor + 0x35A) += damage;
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) < 0) {
                *(u16 *)(actor + 0x6E) = 0;
            }
            *(s32 *)(actor + 0x354) = func_80031F84(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
            *(u16 *)(actor + 0x15E) = 0x7FFF;
            if (*(u16 *)(actor + 0x35A) > limit || *(s16 *)(actor + 0x6E) == 0) {
                result = -1;
                *(u16 *)(actor + 0x35A) = 0;
                Sound_call2(0xA2, actor + 0x14);
                if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
                    *(u16 *)(actor + 0x348) |= 0x10;
                } else {
                    *(u16 *)(actor + 0x348) |= 8;
                }
            } else {
                result = 1;
                Sound_call2(0xA0, actor + 0x14);
            }
            if (*(s32 *)(part + 0xC) & 0xFFFF0000) {
                *(s32 *)(part + 0xC) += 0x800;
            }
            *(s32 *)(part + 0xC) = *(u16 *)(part + 0xC);
        }
    }
    return result;
}

s32 rcos(s32);
s32 rsin(s32);

/* Takes a hit: adds up damage and pushes the actor back until it breaks. */
s8 func_8010FA68(u8 *actor) {
    u8 limit = D_80098844[actor[2]][0xA];
    s8 result = 0;
    s32 damage = *(s32 *)(actor + 0x378) & 0xFFFFFF;

    if (damage != 0 && (*(s32 *)(actor + 0x378) & 0x38000000)) {
        *(u16 *)(actor + 0x35E) += damage;
        *(s32 *)(actor + 0x354) = func_80031F84(actor + 0x14, actor + 0x380, *(s16 *)(actor + 0x56), 0);
        if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
            *(s32 *)(actor + 0x354) += 0x800;
        }
        *(s32 *)(actor + 0x354) = *(u16 *)(actor + 0x354);
        if (*(s16 *)(actor + 0x35E) > limit || (*(s32 *)(actor + 0x378) & 0x20000000)) {
            result = -1;
            *(s16 *)(actor + 0x35E) = 0;
        } else {
            result = 1;
            *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
            *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
        }
        Sound_call2(0xA3, actor + 0x14);
    }
    return result;
}

extern void (*D_8011E154[])(UpdateActor *);
void func_8003346C(UpdateActor *actor);
void func_80033A28(UpdateActor *actor);
/* Updates an actor with an effect: pose, routine, animation and a glow sprite. */
void func_8010FBB8(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x4E2) = rand();
    D_8011E154[actor->routine](actor);
    st = (u8 *)actor + 0x4E0;
    if (*(u16 *)st & 0x10) {
        if (actor->prevAction != actor->action) {
            func_800322A8(actor, actor->action, 0);
        } else {
            func_80032488(actor);
        }
    } else {
        func_80033A28(actor);
        func_8003346C(actor);
    }
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x100, 0x200, 0);
    }
    if ((actor->flags & 1) && (*(u16 *)st & 8)) {
        *(ActorVector *)(st + 0xC) = *(ActorVector *)((u8 *)actor + 0x180);
        func_800341BC(st + 0xC, 0xD0, 0, 0x8000, actor->x1, st + 0x14, *(u16 *)(st + 8) | 0x04880008, 0x800000, 0);
    }
    *(s32 *)(st + 0x14) = 0;
}

#include "stage_work_1078b8.h"
extern u8 **D_8009884C;
extern u8 D_8011E1A4[];
extern void func_8005D620(u8 *, s32, s32, s32, s32);

/* Sets up the actor and the two effects attached to it. */
void func_8010FD88(u8 *actor) {
    Work1078B8 *work;
    s8 *effect;
    u8 hp;

    effect = func_80031518();
    work = (Work1078B8 *)(actor + 0x4E0);
    *(s8 **)(actor + 0x514) = effect;
    if (effect != NULL) {
        effect[0] = 0x25;
        (*(s8 **)(actor + 0x514))[2] = 0xA;
        (*(s8 **)(actor + 0x514))[3] = 0;
        (*(s8 **)(actor + 0x514))[0xC] = actor[1];
        (*(s8 **)(actor + 0x514))[0xD] = 2;
        (*(s8 **)(actor + 0x514))[0xE] = 0x40;
        (*(s8 **)(actor + 0x514))[0xF] = 1;
    } else {
        func_8003187C(actor);
    }
    effect = func_80031518();
    work->second = effect;
    if (effect != NULL) {
        effect[0] = 0x25;
        work->second[2] = 0xA;
        work->second[3] = 1;
        work->second[0xC] = actor[1];
        work->second[0xD] = 4;
        if (actor[3] != 0) {
            work->second[0xE] = 1;
        } else {
            work->second[0xE] = 0;
        }
    } else {
        func_8003187C(actor);
        func_800318D8((s32)work->first);
    }
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    work->timer = 0x1E;
    work->x4 = 0;
    work->x8 = 0;
    work->x14 = 0;
    work->x18 = 0;
    func_80036478(work->buf, D_8009884C[actor[2]][actor[3] * 16 + 0xF], -0x60);
    hp = D_8009884C[actor[2]][actor[3] * 16 + 8];
    *(u8 **)(actor + 0x78) = D_8011E1A4;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = hp << 5;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    if (actor[3] != 0) {
        *(s8 *)(actor + 0x107) = -1;
        actor[8] = 1;
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        func_800322A8(actor, 0, 0);
        func_8005D620(actor, 0, 0, 0x51, 0x203050);
    } else {
        actor[8] = 4;
        actor[9] = 0xE;
        *(s16 *)(actor + 0xA) = 0;
        func_800322A8(actor, 1, 0);
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110018);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801101D4);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103D0(void *arg0) {
    func_8003187C();
    func_800318D8(M2C_FIELD(arg0, void **, 0x514));
    func_800318D8(M2C_FIELD(arg0, void **, 0x518));
}

#include "stage_bits_state.h"

/* Starts the state, then raises its done bit. */
void func_80110410(u8 *actor) {
    BitsState *state = (BitsState *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        if ((state->flags & 0x20) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

extern s32 func_80031DCC(void *, s32, s32, void *, s32, s32);
extern M2C_UNK Sound_call2(M2C_UNK, void *);
#define ABS80107FAC(x) ((x) < 0 ? -(x) : (x))

// Stand off from the player, then turn toward them and walk.
void func_8011047C(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u8 *player = Player_work;
    s32 hit;
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x4E4) = 0x50;
        *(s16 *) (actor + 0x4E8) = 0;
    case 1:
        if (*(u32 *) (actor + 0x80) <= 0xC7FFF) {
            actor[0xAC] = actor[0xAD];
            if (func_80031DCC(actor + 0x1C, *(s16 *) (actor + 0x56), 0x80, player + 0x1C, *(s16 *) (player + 0x56), 0x800)) {
                actor[9] = 6;
            } else {
                actor[9] = 3;
                actor[0xD] = 6;
            }
            *(s16 *) (actor + 0xA) = 0;
            break;
        }
        if ((s16) --*(u16 *) (sub + 4) < 0) {
            if (func_80031DCC(actor + 0x1C, *(s16 *) (actor + 0x56), 0x80, player + 0x1C, *(s16 *) (player + 0x56), 0x800)) {
                actor[9] = 2;
            } else {
                actor[9] = 3;
                actor[0xD] = 2;
            }
            *(s16 *) (actor + 0xA) = 0;
            *(s16 *) (sub + 6) = 0x3C;
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + func_80031BEC(actor + 0x14, player + 0x14, *(s16 *) (actor + 0x56), 0x20)) & 0xFFF;
        func_8002FEA4(actor, 0x100, 0, 0);
        hit = func_8004B414(actor);
        if ((actor[0xA4] & 3) == 0) {
            Sound_call2(0xC8, actor + 0x14);
        }
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS80107FAC(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            actor[9] = 3;
            actor[0xD] = 1;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        } else if (hit & 0xF00) {
            actor[9] = 3;
            actor[0xD] = 1;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
        }
        break;
    }
}

/* Chooses the next attack from where the player stands, or returns home. */
void func_801106F0(u8 *work) {
    extern u16 D_800B51C8;
    extern u8 Player_work[];
    extern s16 D_8011E1B4, D_8011E1B6, D_8011E1B8, D_8011E1BA;
    extern s16 D_8011E1C0, D_8011E1C2, D_8011E1C4, D_8011E1C6;
    extern s16 D_8011E22C, D_8011E22E, D_8011E230, D_8011E232;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s32 func_80031DCC(void *, s32, s32, void *, s32, s32);
    u8 *sub = work + 0x4E0;
    u8 *player = Player_work;
    s32 dx;
    s32 dz;
    s32 height;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(sub + 8) = 0;
    case 1:
        dx = *(s16 *)(player + 0x14) - D_8011E1B4;
        dz = *(s16 *)(player + 0x18) - D_8011E1B6;
        if ((u32)dx < (u32)D_8011E1B8 && (u32)dz < (u32)D_8011E1BA) {
            work[9] = 0xA;
            work[0xD] = 9;
            *(s16 *)(work + 0xA) = 0;
            break;
        }
        dx = *(s16 *)&D_800B51C4 - D_8011E22C;
        dz = *(s16 *)&D_800B51C8 - D_8011E22E;
        if ((u32)D_8011E230 < (u32)dx || (u32)D_8011E232 < (u32)dz) {
            work[9] = 0;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            break;
        }
        if (*(u32 *)(work + 0x80) <= 0xC7FFF) {
            work[0xAC] = work[0xAD];
            if (func_80031DCC(work + 0x1C, *(s16 *)(work + 0x56), 0x80, player + 0x1C, *(s16 *)(player + 0x56), 0x800) == 0) {
                work[9] = 3;
                work[0xD] = 0xD;
                *(s16 *)(work + 0xA) = 0;
            } else {
                work[9] = 0xD;
                *(s16 *)(work + 0xA) = 0;
            }
            break;
        }
        if (*(s16 *)(sub + 0x3C) == 0 && *(u32 *)(work + 0x80) > 0x200000) {
            if (func_80031DCC(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, *(s16 *)(player + 0x56), 0x800) == 0) {
                work[9] = 3;
                work[0xD] = 0xC;
                *(s16 *)(work + 0xA) = 0;
            } else {
                work[9] = 0xC;
                *(s16 *)(work + 0xA) = 0;
            }
            break;
        }
        func_8002FEA4(work, 0x100, 0, 0);
        func_8004B414(work);
        if (!(work[0xA4] & 3)) {
            Sound_call2(0xC8, work + 0x14);
        }
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        dx = *(s16 *)(work + 0x14) - D_8011E1C0;
        dz = *(s16 *)(work + 0x18) - D_8011E1C2;
        if ((u32)D_8011E1C4 < (u32)dx || (u32)D_8011E1C6 < (u32)dz) {
            *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
            *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
            work[9] = 0xB;
            *(s16 *)(work + 0xA) = 0;
        }
        break;
    }
}

#include "stage_burst_vec.h"
extern s16 D_8011E24C[];
void Swing_Camera2(s32, s32, s32, void *);
s32 func_80031E60(void *, s32, s32, void *, s32, s32);

/* Homes in on the player and, on impact, scatters three pieces. */
void func_801109A4(u8 *work) {
    u8 *part = work + 0x4E0;
    u8 *player = Player_work;
    u8 *piece;
    s32 flags;
    s32 diff;
    s32 i;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 2;
        *(s16 *)(work + 0x4E8) = 0;
        *(u16 *)(work + 0x4E4) = *(u16 *)(work + 0x4E6);
    case 1:
        if (--*(s16 *)(part + 4) < 0 || (*(s32 *)(part + 0x14) & 0x2000000) || *(u32 *)(work + 0x80) <= 0x47FFF) {
            *(u16 *)part |= 1;
            break;
        }
        func_8002FEA4(work, 0x200, 0, 0);
        flags = func_8004B414(work);
        *(s16 *)(work + 0x16) = diff = func_80048E6C(work);
        *(s32 *)(work + 0x20) = diff << 16;
        diff = *(s16 *)(work + 0x16) - *(s16 *)(work + 0x2E);
        if (diff >= 0 ? diff > 0x20 : *(s16 *)(work + 0x2E) - *(s16 *)(work + 0x16) > 0x20) {
            work[9] = 3;
            work[0xD] = 2;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(BurstSVec *)(work + 0x14) = *(BurstSVec *)(work + 0x2C);
            *(BurstVec *)(work + 0x1C) = *(BurstVec *)(work + 0x34);
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (flags & 0xF00) {
            work[9] = 3;
            work[0xD] = 2;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (func_80031E60(player + 0x1C, *(s16 *)(player + 0x56), 0x800, work + 0x1C, *(s16 *)(work + 0x56), 0x400)) {
            work[9] = 3;
            work[0xD] = 1;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (*(s8 *)(work + 0xA6) == 1) {
            for (i = 0; i < 3; i++) {
                piece = func_80031618();
                if (piece != NULL) {
                    piece[0] = 5;
                    piece[2] = 0x80;
                    piece[3] = 0x42;
                    func_8002FEA4(work, D_8011E24C[i], 0, 0);
                    *(BurstSVec *)(piece + 0x38) = *(BurstSVec *)(work + 0x14);
                    *(s16 *)(piece + 0x3A) = func_80048E6C(work);
                    *(BurstSVec *)(work + 0x14) = *(BurstSVec *)(work + 0x2C);
                    *(BurstVec *)(work + 0x1C) = *(BurstVec *)(work + 0x34);
                }
            }
            Swing_Camera2(0x1E, 0x7D0, 0x1388, work + 0x14);
            Sound_call2(0xC2, work + 0x14);
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110CA0);

/* Turns toward the player for a while, then sets the done flag. */
void func_801110E8(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x4E0);
    u8 *player = Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        {
            s16 turn = ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) / 12;

            timer->time = 0xC;
            timer->step = 0;
            *(s16 *)(actor + 0x66) = __builtin_abs(turn);
        }
    case 1:
        if (--timer->time <= 0) {
            timer->flags |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
            ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66))) & 0xFFF;
        if (actor[0xA4] & 1) {
            Sound_call2(0xC8, actor + 0x14);
        }
        break;
    }
}

#include "stage_w4_turn_rect.h"
extern TurnRect D_8011E1CC;
extern TurnRect D_8011E1F0;

/* Turns toward one of two areas, then walks its arc until the timer ends. */
void func_80111218(u8 *work) {
    u8 *state = work + 0x4E0;
    u8 *player = Player_work;
    TurnPos target;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 3;
        if (*(s16 *)(work + 0x56) > 0x800) {
            if (func_80031DCC(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, D_800B5206, 0x800) == 0) {
                target.y = 0;
                target.x = D_8011E1F0.x + (D_8011E1F0.w >> 1);
                target.z = D_8011E1F0.z + (D_8011E1F0.d >> 1);
            } else {
                target.y = 0;
                target.x = D_8011E1CC.x + (D_8011E1CC.w >> 1);
                target.z = D_8011E1CC.z + (D_8011E1CC.d >> 1);
            }
        } else {
            if (func_80031DCC(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, D_800B5206, 0x800) != 0) {
                target.y = 0;
                target.x = D_8011E1F0.x + (D_8011E1F0.w >> 1);
                target.z = D_8011E1F0.z + (D_8011E1F0.d >> 1);
            } else {
                target.y = 0;
                target.x = D_8011E1CC.x + (D_8011E1CC.w >> 1);
                target.z = D_8011E1CC.z + (D_8011E1CC.d >> 1);
            }
        }
        *(s16 *)(work + 0x66) = ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(work + 0x14, &target, *(s16 *)(work + 0x56), 0x800) / 12;
        *(s16 *)(state + 4) = 0xC;
        *(s16 *)(state + 8) = 0;
    case 1:
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        if (work[0xA4] & 1) {
            Sound_call2(0xC8, work + 0x14);
        }
        if (--*(s16 *)(state + 4) <= 0) {
            if (*(s16 *)(work + 0x56) > 0x800) {
                *(s16 *)(work + 0x56) = 0xC00;
            } else {
                *(s16 *)(work + 0x56) = 0x400;
            }
            *(u16 *)state |= 1;
        }
        break;
    }
}

/* Spins in place while the timer runs, then flags that it has finished. */
void func_80111450(u8 *actor) {
    u8 *st = actor + 0x4E0;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x80) & 0xFFF;
        if (actor[0xA4] & 1) {
            Sound_call2(0xC8, actor + 0x14);
        }
        if (--*(s16 *)(st + 4) <= 0) {
            *(u16 *)st |= 1;
        }
        break;
    }
}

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
#include "stage_trigger_box.h"

extern TriggerBox D_8011E238;
extern TriggerBox D_8011E244;

/* Waits for the player to enter one of the two doorway boxes. */
void func_801127A4(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u8 *player = Player_work;
    u32 dx;
    u32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        dx = *(s16 *)(player + 0x14) - D_8011E238.x;
        dz = *(s16 *)(player + 0x18) - D_8011E238.z;
        if (dx < D_8011E238.width && dz < D_8011E238.depth) {
            actor[9] = 9;
            actor[0xA] = 1;
            actor[0xAC] = 2;
            *(s16 *)(sub + 4) = 0x20;
            *(u16 *)sub &= 0xFFFB;
            *(s16 *)(actor + 0x56) = 0;
            *(s16 *)(sub + 0x3E) = 3;
            *(u8 **)(sub + 0x40) = (u8 *)&D_8011E238 - 0x70;
        } else {
            dx = *(s16 *)(player + 0x14) - D_8011E244.x;
            dz = *(s16 *)(player + 0x18) - D_8011E244.z;
            if (dx < D_8011E244.width && dz < D_8011E244.depth) {
                actor[9] = 9;
                actor[0xA] = 1;
                actor[0xAC] = 2;
                *(s16 *)(actor + 0x18) += 0x200;
                *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
                *(s16 *)(sub + 4) = 0x20;
                *(u16 *)sub &= 0xFFFB;
                *(s16 *)(actor + 0x56) = 0x800;
                *(s16 *)(sub + 0x3E) = 1;
                *(u8 **)(sub + 0x40) = (u8 *)&D_8011E244 - 0x4C;
            }
        }
        break;
    }
}

s32 func_80042208();

/* Takes the pending damage and plays the matching hit sound. */
s32 func_80112918(u8 *work) {
    u8 *extra = work + 0x4E0;
    s32 damage = *(s32 *)(work + 0x4F4) & 0xFFFFFF;
    s32 limit;

    if (damage != 0) {
        if (*(s32 *)(work + 0x4F4) & 0x18000000) {
            *(u16 *)(work + 0xB2) = *(u16 *)(work + 0x6E);
            *(u16 *)(work + 0x6E) -= damage;
            if (*(s16 *)(work + 0x6E) <= 0) {
                ;
                if (*(s8 *)&D_800C1B60 != 0) {
                    *(u16 *)(work + 0x6E) = 0;
                    *(u16 *)(work + 0x4E0) = (*(u16 *)(work + 0x4E0) & 0xFFFD) | 4;
                    damage = D_8009884C[work[2]][work[3] * 16 + 9];
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                } else if (func_80042208()) {
                    *(u16 *)(work + 0x6E) = 0;
                    *(u16 *)(work + 0x4E0) &= 0xFFFD;
                } else {
                    *(u16 *)(work + 0x6E) = 1;
                }
            }
            if (*(u16 *)extra & 4) {
                *(s16 *)(extra + 0xA) = *(s16 *)(extra + 0xA) + (damage < 10 ? 10 : damage);
                limit = D_8009884C[work[2]][work[3] * 16 + 9] * 4;
                if (damage >= limit || *(s16 *)(extra + 0xA) >= limit) {
                    Sound_call2(0xA2, work + 0x14);
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                    *(s16 *)(extra + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, work + 0x14);
                }
            } else {
                limit = D_8009884C[work[2]][work[3] * 16 + 9] * 4;
                if (damage >= limit || *(s16 *)(extra + 0xA) >= limit) {
                    Sound_call2(0xA2, work + 0x14);
                } else {
                    Sound_call2(0xA0, work + 0x14);
                }
            }
            *(s16 *)(work + 0x15E) = 0x7FFF;
            (*(u8 **)(extra + 0x34))[0xE] |= 0x20;
            (*(u8 **)(extra + 0x38))[0xE] |= 0x20;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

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
void func_8011396C(ThrownObject *object, void *request);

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

/* Bursts a thrown object: hands its sprite to a free effect and removes it.
   Written out at each place it happens, as the original was: the compiler
   merges the copies, and the way it merges them is what gives the original
   layout. One shared `goto` target merges the other way round and does not match. */
#define BURST_THROWN_OBJECT(obj, effect) \
    effect = func_80031618(); \
    if (effect != NULL) { \
        func_8011396C(obj, effect); \
    } \
    obj->flags = 0; \
    func_800318D8((s32)obj)

/* A thrown object lying on the ground. A hit sends it flying away from the
   player again; a destroying hit, or the end of its time, bursts it. Near the
   end of its time it flashes, faster in the last half. */
void func_801131FC(ThrownObject *obj) {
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
            obj->u = D_8011E290[obj->frame].u;
            obj->v = D_8011E290[obj->frame].v;
        } else {
            obj->u = D_8011E278[obj->frame].u;
            obj->v = D_8011E278[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    func_80113878(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    func_801135DC(obj);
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

#include "stage_landing_effect.h"

void func_80031930(void *);
void func_8004AC8C(void *, s32);
void func_801139C4(ThrownObject *, void *);

/* Handles what a thrown object touched this frame. On the floor it bounces at
   five eighths of its speed, or stops when it is slow. It makes its sound and
   a puff of dust with its own sprite. Returns 1 once it has come to rest. */
s16 func_801135DC(ThrownObject *object) {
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
                func_801139C4(object, effect);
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
s32 func_80113878(ThrownObject *object) {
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
void func_8011396C(ThrownObject *object, void *request) {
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
void func_801139C4(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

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

extern u8 D_8011E2F8[];
extern u8 *func_80036294(s32);
extern void func_80036470(u8 *);
extern void func_801144E8(u8 *);

/* Sets up the actor and runs its first update. */
void func_80114400(u8 *actor) {
    *(u8 **)(actor + 0xF0) = func_80036294(*(s8 *)(actor + 0xC));
    if (!(actor[0xE] & 1)) {
        actor[0] |= 2;
    }
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s32 *)(actor + 0x88) = *(s32 *)(*(u8 **)(actor + 0xF0) + 0x88);
    *(s16 *)(actor + 0xB2) = *(s8 *)(actor + 0xD);
    *(s16 *)(actor + 0xBC) = 0x10;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xD0) = 0;
    func_80036470(actor + 0xE0);
    *(s32 *)(actor + 0xF4) = 0x1000;
    *(s32 *)(actor + 0xF8) = 0x1000;
    *(s32 *)(actor + 0xFC) = 0x1000;
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_8011E2F8;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
    func_801144E8(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801144E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801149F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A10);
#include "stage_grab_vec.h"

extern GrabVec8011085C D_8011E9A0;
extern GrabBlock8011085C D_8011E9A8;

/* Pulls the player toward the actor, then releases an effect. */
void func_80114A18(u8 *actor) {
    u8 *state = actor + 0xBC;
    GrabPlayer8011085C *player = (GrabPlayer8011085C *)Player_work;
    u8 *actorPos;
    u8 *effect;
    s16 heading;
    s32 timer;
    GrabVec8011085C *playerPos;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        D_8011E9A0 = player->pos;
        D_8011E9A8 = *(GrabBlock8011085C *)D_800B51CC;
        do {
            playerPos = &player->pos;
            actorPos = actor + 0x14;
            heading = D_800B5206;
            *(s16 *)(actor + 0x54) = 0;
            *(s16 *)(actor + 0x58) = 0xC00;
            D_800B5206 = func_80031198(playerPos, actorPos);
        } while (0);
        if (actor[0xE] & 0x40) {
            func_8002FEA4(player, 0, 0, 0x800);
        } else {
            func_8002FEA4(player, 0, 0, -0x800);
        }
        *(s16 *)(actor + 0x56) = func_80031198(actorPos, playerPos);
        *(s16 *)(actor + 0x44) = (player->pos.x - *(s16 *)(actor + 0x14)) / 32;
        *(s16 *)(actor + 0x48) = (player->pos.z - *(s16 *)(actor + 0x18)) / 32;
        player->pos = D_8011E9A0;
        player->block = D_8011E9A8;
        player->heading = heading;
        *(s16 *)(state + 4) = 0x15;
        state[8] = 0;
        *(u16 *)state = (*(u16 *)state & 0xFFEF) | 0x40;
    case 1:
        timer = *(u16 *)(state + 4) - 1;
        *(s16 *)(state + 4) = timer;
        *(s16 *)(actor + 0x46) = (0x10 - timer) * 2;
        *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
        *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
        *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        if (!(func_8004B414((UpdateActor *)actor) & 0x3F00) && !(*(s32 *)(state + 0x14) & 0x2000000)) {
            break;
        }
        actor[0xA] = 2;
    case 2:
        effect = (u8 *)func_80031618();
        if (effect != 0) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0;
            func_8002FEA4(actor, 0x1000, 0, 0);
            *(GrabVec8011085C *)(effect + 0x38) = *(GrabVec8011085C *)(actor + 0x14);
        }
        actor[0] &= 0xFD;
        actor[0xE] |= 1;
        *(u16 *)state = (*(u16 *)state | 1) & 0xFFA1;
        break;
    }
}

typedef struct { s16 x[4]; } Pos80110BA0;

// Rise while a timer runs, then burst and hide.
void func_80114D5C(u8 *actor) {
    u8 *sub = actor + 0xBC;
    u8 *effect;
    u8 *other;

    switch (actor[0xA]) {
    case 0:
        other = *(u8 **) (actor + 0xF0);
        actor[0xA] = 1;
        *(s16 *) (actor + 0x48) = 0;
        *(s16 *) (actor + 0x54) = 0;
        *(u16 *) (actor + 0x56) = *(u16 *) (other + 0x56);
        *(s16 *) (actor + 0x58) = 0xC00;
        *(s16 *) (actor + 0xC0) = 0x20;
        actor[0xC4] = 0;
        *(u16 *) (actor + 0xBC) = (*(u16 *) (actor + 0xBC) & 0xFFEF) | 0x40;
    case 1:
        if ((s16) --*(u16 *) (sub + 4) >= 0) {
            *(s16 *) (actor + 0x46) = (0x20 - *(u16 *) (sub + 4)) << 1;
            *(u16 *) (actor + 0x16) += *(u16 *) (actor + 0x46);
            *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x16) << 0x10;
            if (!(func_8004B414(actor) & 0x3F00) && !(*(s32 *) (sub + 0x14) & 0x2000000)) {
                break;
            }
        }
        actor[0xA] = 2;
    case 2:
        effect = func_80031618();
        if (effect) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0;
            *(Pos80110BA0 *) (effect + 0x38) = *(Pos80110BA0 *) (actor + 0x14);
        }
        actor[0] &= 0xFD;
        actor[0xE] |= 1;
        *(u16 *) sub = (*(u16 *) sub | 1) & 0xFFA1;
        break;
    }
}

/* Swells the part up and lets it shrink back, then applies the scale. */
void func_80114EE0(u8 *work) {
    void ScaleMatrix(void *, void *);
    u8 *sub = work + 0xBC;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(sub + 4) = 0xA;
        sub[8] = 0;
        *(s32 *)(sub + 0x38) = 0x1000;
        *(s32 *)(sub + 0x3C) = 0x1000;
        *(s32 *)(sub + 0x40) = 0x1000;
    case 1:
        if (--*(s16 *)(sub + 4) >= 0) {
            *(s32 *)(sub + 0x3C) += 0x199;
            break;
        }
        work[0xA] = 2;
        *(s16 *)(sub + 4) = 0x1E;
        *(s32 *)(sub + 0x3C) = 0x2000;
    case 2:
        if (--*(s16 *)(sub + 4) >= 0) {
            break;
        }
        work[0xA] = 3;
        *(s16 *)(sub + 4) = 0xF;
    case 3:
        if (--*(s16 *)(sub + 4) < 0) {
            *(s32 *)(sub + 0x3C) = 0x1000;
            *(u16 *)sub |= 1;
        } else {
            *(s32 *)(sub + 0x3C) -= 0x111;
        }
        break;
    }
    ScaleMatrix(work + 0x8C, sub + 0x38);
}

RODATA_FILE(05);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115014);
/* Takes a hit: subtracts the damage and plays the matching sound. */
s32 func_801157F0(u8 *work) {
    s32 damage = *(s32 *)(work + 0xD0) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(work + 0xD0) & 0x38000000) {
            if ((s16)(*(u16 *)(work + 0x6E) -= damage) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                Sound_call2(0xA2, work + 0x14);
            } else {
                Sound_call2(0xA0, work + 0x14);
            }
            *(s32 *)(work + 0xB4) = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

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

M2C_UNK func_8011600C(u8 *);
extern u8 D_8011E320[];

/* Resets the actor's motion and starts its first state. */
void func_80115DB4(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 6;
    func_8002F9C4(actor, 0);
    func_80036478(actor + 0xD8, 9, -0x60);
    *(u8 **)(actor + 0x78) = D_8011E320;
    actor[0x74] = 0;
    actor[0xCC] = 0;
    *(s32 *)(actor + 0xE8) = 0;
    *(s32 *)(actor + 0xEC) = 0;
    *(s32 *)(actor + 0xF8) = 0;
    *(s32 *)(actor + 0xFC) = 0;
    *(s16 *)(actor + 0x108) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    func_8011600C(actor);
}

extern void (*D_8011E32C[])(u8 *);
extern u16 D_8011E348[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
M2C_UNK func_80116104();
M2C_UNK func_801161E0();
M2C_UNK func_801162EC();

/* Runs the actor's step, bobs it and draws it. */
void func_80115E60(u8 *actor) {
    s32 scale[3];

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[0x75] = actor[0x74];
    func_80116104(actor);
    *(s32 *)(actor + 0xE8) = func_8003648C(actor + 0xD8, (UpdateActor *)actor);
    D_8011E32C[actor[9]](actor);
    if (actor[8] != 2) {
        *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
        *(u16 *)(actor + 0xAE) += D_8011E348[actor[0xCC]++];
        actor[0xCC] &= 0x1F;
        RotMatrixYXZ(actor + 0x54, actor + 0x8C);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix(actor + 0x8C, scale);
        func_801161E0(actor);
        if (actor[9] != 6) {
            func_801162EC(actor);
        }
        if (actor[0] & 2) {
            func_8002C8CC((UpdateActor *)actor, 0x28, 0x200, 0);
        }
    }
}

extern u16 D_8011E388[];

/* Picks a random move and wait time, then runs the next state. */
M2C_UNK func_8011600C(u8 *actor) {
    if ((rand() & 0xF) < 0xE) {
        actor[0xCD] = rand() & 1;
        *(s16 *)(actor + 0x44) = 0x64;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(u16 *)(actor + 0xCE) = D_8011E388[rand() & 7];
        actor[9] = 0;
    } else {
        *(u16 *)(actor + 0xD0) = D_8011E388[rand() & 7];
        actor[9] = 2;
    }
    actor[0xA] = 0;
    func_80115E60(actor);
}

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

/* Turns the actor toward its target and starts the leap state when it is blocked. */
M2C_UNK func_80116104(work)
    u8 *work;
{
    u8 *part = work + 0xCC;
    s32 angle;

    if (work[9] != 6 && (*(s32 *)(work + 0xF8) & 0x38000000)) {
        *(s16 *)(work + 0x108) = 0;
        angle = func_80031F84(work + 0x14, work + 0x100, *(s16 *)(work + 0x56), 0);
        if (angle & 0xFFFF0000) {
            *(s16 *)(work + 0x56) = (angle + 0x800) & 0xFFF;
        } else {
            *(s16 *)(work + 0x56) = angle;
        }
        *(s16 *)(work + 0x44) = 0x80;
        *(s16 *)(work + 0x46) = -0x300;
        *(s16 *)(work + 0x4E) = 0x80;
        *(s16 *)(part + 8) = 8;
        work[0x74] = 1;
        func_8002FEA4(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        work[9] = 6;
        work[0xA] = 0;
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
    }
}

/* Settles the actor on the ground, rolling back the position if it moved off level. */
M2C_UNK func_801161E0(UpdateActor *actor) {
    u8 *st = (u8 *)actor + 0xCC;
    u16 saved = M2C_FIELD(actor, u16 *, 0x54);
    s32 y;

    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s32 *, 0xEC) = 0;
    if (func_8004B414(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0xEC) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = func_80048E6C((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0xEC) |= 4;
            }
        } else {
            actor->pos.y = y;
            M2C_FIELD(actor, s32 *, 0x38) = y << 16;
        }
        M2C_FIELD(st, s32 *, 0x20) |= 2;
    }
    M2C_FIELD(actor, u16 *, 0x54) = saved;
}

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

/* Wanders: turns now and then while a timer runs. */
void func_801163F0(u8 *work) {
    if (func_801164BC(work) == 0) {
        if (--*(u16 *)(work + 0xCE) == 0) {
            func_8011600C(work);
            return;
        }
        if ((rand() & 0xF) >= 10) {
            if (*(s8 *)(work + 0xCD) != 0) {
                *(u16 *)(work + 0x56) += 0x40;
            } else {
                *(u16 *)(work + 0x56) -= 0x40;
            }
            *(u16 *)(work + 0x56) &= 0xFFF;
        }
        func_8002FEA4(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        func_801160BC(work);
    }
}

extern void func_8011650C(u8 *);
extern void func_8011656C(u8 *);

/* Runs the handler for the pending request and reports which one ran. */
s32 func_801164BC(u8 *actor) {
    if (*(s32 *)(actor + 0xEC) & 1) {
        func_8011650C(actor);
        return 1;
    }
    if (*(s32 *)(actor + 0xEC) & 4) {
        func_8011656C(actor);
        return -1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011650C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011656C);
/* Levels the pitch and turns toward the target heading, then moves on. */
void func_8011661C(u8 *actor) {
    s16 *target = (s16 *)(actor + 0xCC);

    if (*(s16 *)(actor + 0x56) == *(s16 *)(actor + 0xD6)) {
        func_8011600C(actor);
    } else {
        if (*(s16 *)(actor + 0x54) != 0) {
            if (*(s16 *)(actor + 0x54) < 0x800) {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
            *(u16 *)(actor + 0x54) &= 0xFFF;
        }
        if (target[5] < *(s16 *)(actor + 0x56)) {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) - 0x40;
        } else {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) + 0x40;
        }
        *(u16 *)(actor + 0x56) &= 0xFFF;
    }
}

// Ease the heading back to zero and run the countdown.
void func_801166C4(u8 *actor)
{
    u8 *sub = actor + 0xCC;

    if (*(s16 *)(actor + 0x54) != 0) {
        if (*(s16 *)(actor + 0x54) < 0x800) {
            *(s16 *)(actor + 0x54) -= 0x20;
        } else {
            *(s16 *)(actor + 0x54) += 0x20;
        }
        *(u16 *)(actor + 0x54) &= 0xFFF;
    }
    if (*(u16 *)(sub + 4) == 0) {
        func_8011600C(actor);
    } else {
        (*(u16 *)(sub + 4))--;
        if (actor[9] == 2) {
            func_801160BC(actor);
        }
    }
}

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

/* Climbs or sinks, then turns to attack when the player comes into view. */
void func_80116800(u8 *work) {
    u8 *player = Player_work;
    s32 func_801164BC(u8 *work);
    void func_8011656C(u8 *work);

    if (func_801164BC(work) != 0) {
        return;
    }
    *(s16 *)(work + 0x54) += *(u16 *)(work + 0x10A);
    if (*(s16 *)(work + 0x54) == 0x40) {
        *(s16 *)(work + 0x10A) = 0x20;
    }
    if (*(s16 *)(work + 0x54) == 0x180) {
        *(s16 *)(work + 0x10A) = -0x20;
    }
    if (*(u16 *)(work + 0xD2) != 0) {
        (*(u16 *)(work + 0xD2))--;
        func_8002FEA4(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        if (func_80031DCC(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, D_800B5206, 0x800) != 0) {
            if (*(u32 *)(work + 0x80) <= 0x9C40) {
                func_8011656C(work);
            }
            return;
        }
        if (*(u32 *)(work + 0x80) <= 0x3D08F) {
            return;
        }
    }
    *(s16 *)(work + 0xD0) = 0x1E;
    work[9] = 3;
    work[0xA] = 0;
}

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

/* Walks along until it must turn back or stop. */
void func_80116968(u8 *work) {
    if (*(s32 *)(work + 0xEC) & 1) {
        *(s16 *)(work + 0x44) = 0;
    }
    if (*(s8 *)(work + 0x74) == 0) {
        *(s16 *)(work + 0xD0) = 0x1E;
        *(s16 *)(work + 0x108) = 0;
        work[9] = 3;
        work[0xA] = 0;
    } else if (*(s32 *)(work + 0xF8) & 0x2000000) {
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
        work[0xA]++;
        *(s16 *)(work + 0x108) = 0;
    } else {
        func_8002FEA4(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
    }
}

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

#include "stage_w3_pos8.h"

/* Spins a falling object until it expires, then spawns a burst. */
void func_80116AB8(u8 *actor) {
    u16 timer;
    s32 done;
    u8 *effect;

    timer = *(u16 *)(actor + 0xD4) - 1;
    done = timer == 0;
    *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) + 0x200) & 0xFFF;
    *(u16 *)(actor + 0xD4) = timer;
    if (*(s32 *)(actor + 0xEC) & 1) {
        done = 1;
    }
    if (*(s8 *)(actor + 0x74) == 0) {
        done = 1;
    }
    if (done) {
        effect = (u8 *)func_80031618();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0;
            *(W3Pos8 *)(effect + 0x38) = *(W3Pos8 *)(actor + 0x14);
        }
        func_80047148(actor, actor + 0x14);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
    } else {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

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

#include "stage_event_tables.h"

/* Fetches the shared resource and caches its two tables, or closes the event. */
void func_801170EC(EventTableWork *work) {
    extern s32 D_8011E9C8;
    extern s32 D_8011E9CC;
    s32 func_8003AC24(s32);
    void Close_EVE_WORK(void *work);
    EventResource *res;

    res = (EventResource *)func_8003AC24(0x50000);
    if (res == NULL) {
        Close_EVE_WORK(work);
        return;
    }
    res = (EventResource *)((u32)res & 0xFFFFFF);
    work->step++;
    D_8011E9C8 = (s32)res->first;
    D_8011E9CC = (s32)res->second;
    work->firstData = res->first->data;
    work->secondData = res->second->data;
}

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

extern s32 D_800987CC, D_800987E8, D_800989CC, D_80098B20;
extern u16 D_800B51C8;
extern s32 D_8011E9D0, D_8011E9D4, D_8011E9D8, D_8011E9DC;

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_801179AC;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_801179AC *events;
} MapArea_801179AC;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_801179AC;

typedef void (*AreaHandler_801179AC)(u8 *);

#define WATCHED_801179AC ((WatchedObject_801179AC *)&D_8011E9E0)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_801179AC(now, before) \
    found = ((u8 *(*)(u8))func_80036294)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_801179AC(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_801179AC() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the areas of the map.
   Entering a new area: every watched object that is still there is restarted
   through its handler, and for every one that has gone the area's event flag
   is set. Staying in the current area: only the flags are set. At the end the
   four sets of "still there" bits are remembered for the next look. */
void func_801179AC(u8 *actor) {
    u8 *work = actor + 0x14;
    MapArea_801179AC *area;
    WatchedObject_801179AC *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 z;
    u8 *obj;

    for (area = *(MapArea_801179AC **)(actor + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)*(u16 *)&D_800B51C4 >> 9) - area->left;
            z = ((s16)*(u16 *)&D_800B51C8 >> 9) - area->top;
            if ((u32)n < area->width && (u32)z < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                        switch (func_8002FE74(watch->object)) {
                        case 0x20:
                            LOOK_UP_801179AC(D_800987E8, D_8011E9D4);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_801179AC(D_80098B20, D_8011E9D0);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_801179AC(D_800987CC, D_8011E9D8);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_801179AC(D_800989CC, D_8011E9DC);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_801179AC **)(work + 4) = area;
                actor[8] = 2;
            }
        } else {
            for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                switch (func_8002FE74(watch->object)) {
                case 0x20:
                    GONE_801179AC(D_800987E8, D_8011E9D4);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x40:
                    GONE_801179AC(D_80098B20, D_8011E9D0);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x60:
                    GONE_801179AC(D_800987CC, D_8011E9D8);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0xE0:
                    GONE_801179AC(D_800989CC, D_8011E9DC);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                }
            }
        }
    }
    D_8011E9D4 = D_800987E8;
    D_8011E9D0 = D_80098B20;
    D_8011E9D8 = D_800987CC;
    D_8011E9DC = D_800989CC;
}

u8 *func_80031418();
u8 *func_80031498();
u8 *func_80031734();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 id;
    u8 kind;
    u8 x2, x3, x4, x5, x6;
    u8 turn;
    s32 x8;
    ActorVector pos;
    s32 flag; /* the thing is not created once this scenario flag is set */
} AreaSpawn_80111CD0;

typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaSpawn_80111CD0 *spawns;
} MapArea_80111CD0;

typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111CD0;

#define BYTES_80111CD0 ((u8 *)obj)

/* Puts the new object where its record says, standing still and facing its turn. */
#define PLACE_80111CD0() \
    obj->fixed.x = obj->prevFixed.x = spawn->pos.x << 16; \
    obj->fixed.y = obj->prevFixed.y = spawn->pos.y << 16; \
    obj->fixed.z = obj->prevFixed.z = spawn->pos.z << 16; \
    obj->pos = obj->prevPos = spawn->pos; \
    obj->rot.x = obj->prevRot.x = 0; \
    obj->rot.y = obj->prevRot.y = spawn->turn << 4; \
    obj->rot.z = obj->prevRot.z = 0

/* Adds the new object to the watched list, with the number of its record. */
#define LIST_80111CD0() \
    watch->object = BYTES_80111CD0[1]; \
    watch->event = i; \
    watch++

/* Creates everything that belongs to the area the player has just entered,
   and lists what was created so that func_80111810 can watch it. */
void func_80117E6C(u8 *actor) {
    u8 *work = actor + 0x14;
    s32 i = 0;
    MapArea_80111CD0 *area = *(MapArea_80111CD0 **)(actor + 0x18);
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&D_8011E9E0;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->id != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)func_80031418();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)func_80031498();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)func_80031518();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)func_80031734();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    *(ActorVector *)(BYTES_80111CD0 + 0x38) = spawn->pos;
                    *(s16 *)(BYTES_80111CD0 + 0x1C) = spawn->pos.x;
                    *(s16 *)(BYTES_80111CD0 + 0x1E) = spawn->pos.y;
                    *(s16 *)(BYTES_80111CD0 + 0x20) = spawn->pos.z;
                    LIST_80111CD0();
                }
                break;
            }
        }
    }
    watch->event = -1;
    watch->object = 0xFF;
    work[8] = area->id;
    work[9] = area->start;
    actor[8] = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118308);
#include "stage_event_slot.h"
extern EventSlot D_8015C008[];
s32 func_8003AC24(s32);

/* Sets up a piece of scenery with its matrix and event handle. */
void func_8011864C(u8 *obj) {
    M2C_UNK RotMatrixY();

    obj[0] |= 6;
    func_8002F9C4(obj, (s32)(obj + 3));
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    ((void (*)(s32, void *))RotMatrixY)(*(s8 *)(obj + 0xC) << 10, obj + 0x18);
    *(s32 *)(obj + 0x44) = func_80048C60((u16 *)(obj + 0x38));
    obj[8]++;
    *(s32 *)(obj + 0x2C) = D_8015C008[*(s32 *)(obj + 0x44)].value;
    *(s32 *)(obj + 0x30) = func_8003AC24(*(s32 *)(*(s32 *)(obj + 0x2C) & 0xFFFFFF) & ~0x1000);
}

#include "stage_glow_pos.h"
extern s32 D_800988FC;
extern void *D_800BE6D8[];
extern u8 D_8011E4B0[];

/* Opens the way once the flags allow it, and draws the glow sprite. */
void func_80118704(u8 *actor) {
    GlowPos pos[7];
    s32 *prim;
    s32 word;

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(actor + 0x44) == func_80048C60(&D_800B51C4) &&
        Sce_flag_test(*(s8 *)(actor + 0xD) + 0x7E0) == 0) {
        actor[8] = 2;
        actor[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, actor + 0x38);
    }
    if (*(s8 *)(actor + 0xD) == 4 && actor[3] != 0 && Sce_flag_test(0x7E1) != 0) {
        prim = *(s32 **)0x1F800070;
        D_800BE6D8[D_800988FC] = prim;
        *(s32 **)0x1F800070 = prim + 10;
        D_800988FC += 1;
        word = D_8011E4B0[actor[9]];
        actor[9] = (actor[9] + 1) & 0xF;
        word |= 0x2E000000;
        prim[1] = word;
        pos[0].x = 0x4F80;
        pos[0].y = -0x216;
        word = ((s32 *)pos)[0];
        pos[0].z = 0x2BF0;
        prim[2] = word;
        word = ((s32 *)pos)[1];
        prim[3] = 0x3EC0E0E0;
        prim[5] = 0x25E0FF;
        prim[7] = 0xFFE0;
        prim[9] = 0xFFFF;
        prim[6] = 0x20;
        prim[8] = 0;
        prim[4] = word;
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Spins the object and retires it when its timer ends. */
void func_80118878(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        D_8015C008[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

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

M2C_UNK func_80118C3C();

/* Sets up the effect's matrix, colour and size, then draws it. */
void func_80118B7C(u8 *actor) {
    u8 *st = actor + 0x2C;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    func_8002F9C4(actor, 0);
    *(u32 *)(actor + 0x40) = 0x808080;
    *(s16 *)(actor + 0x2C) = 0xE;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    if (actor[3] & 0xF0) {
        *(s16 *)(actor + 0x44) = 0x22;
    } else {
        *(s16 *)(actor + 0x44) = 0xA0;
    }
    *(u16 *)(actor + 0x46) = *(u16 *)(actor + 0x3E);
    *(s32 *)(st + 4) = 0;
    *(s32 *)(st + 8) = 0;
    func_80118C3C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118C3C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118D98(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118DB8);
#include "stage_pop_item.h"

void func_80047228(void *, void *, s32);
void func_80052528(void *);
extern PopScale D_8011E4FC;

/* Container that flashes, swells and breaks open. */
void func_80118DC0(u8 *actor) {
    u8 *sub = actor + 0x2C;
    u8 *effect;
    s32 type;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xC] = 1;
        *(s32 *)(actor + 0x40) = 0x808080;
        *(u16 *)(actor + 0x2C) &= 0xFFF7;
        func_80052528(actor);
        effect = func_80031618();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x42;
            *(PopVec *)(effect + 0x38) = *(PopVec *)(actor + 0x38);
            *(u16 *)(effect + 0x3A) -= 0x80;
        }
    case 1:
        if (--*(s8 *)(actor + 0xC) != 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xC] = 1;
        *(s32 *)(actor + 0x40) = 0x2E808080;
    case 2:
        if (++*(s8 *)(actor + 0xC) == 5) {
            func_80031A4C(actor);
            type = actor[3] & 0xF;
            if (type == 1) {
                func_80047228(actor, actor + 0x38, 2);
                Sce_flag_on(*(s16 *)(actor + 0x46));
            } else {
                if (type == 2) {
                    Sce_flag_on(*(s16 *)(actor + 0x46));
                }
                func_80047228(actor, actor + 0x38, *(u16 *)(sub + 2) & 1);
            }
        } else {
            *(s32 *)(actor + 0x40) += 0xFFDFDFE0;
            D_8011E4FC.x += *(s8 *)(actor + 0xC) * 0x14;
            D_8011E4FC.y = D_8011E4FC.z = D_8011E4FC.x;
            ScaleMatrix(actor + 0x18, &D_8011E4FC);
        }
        break;
    }
}

/* Takes pending damage and plays the matching hit sound. */
s32 func_80118FC0(u8 *work) {
    s32 damage = *(s32 *)(work + 0x30) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(work + 0x30) & 0x1C000000) {
            *(u16 *)(work + 0x44) -= damage;
            if (*(s16 *)(work + 0x44) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                *(u16 *)(work + 0x2C) &= 0xFFFD;
                Sound_call2(0xA2, work + 0x38);
            } else {
                Sound_call2(0xA0, work + 0x38);
            }
            *(s32 *)(work + 0x40) = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, work + 0x38);
        }
    }
    return 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119074);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119374);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119390);

/* Spins the object and retires it when its timer ends. */
void func_80119404(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        D_8015C008[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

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

/* Spins the object and retires it when its timer ends. */
void func_80119DE0(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        D_8015C008[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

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

