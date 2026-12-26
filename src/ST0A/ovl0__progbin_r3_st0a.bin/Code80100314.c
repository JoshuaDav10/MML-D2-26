#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
extern SCE_TBL D_80114EC8;
extern SCE_TBL D_80114ED0;
extern SCE_TBL D_80114ED8;
extern SCE_TBL D_80114EE0;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80114F50[])(u8 *);
extern void (*D_801154C0[])(u8 *);
extern void (*D_80115EF0[])(u8 *);
extern void (*D_80115F20[])(u8 *);
extern void (*D_80115F70[])(u8 *);
extern void (*D_8011600C[])(u8 *);
extern void (*D_80116068[])(u8 *);
extern void (*D_801160D4[])(u8 *);
extern void (*D_801160E4[])(u8 *);
extern void (*D_801160F0[])(u8 *);
extern void (*D_80116108[])(u8 *);
extern void (*D_8011611C[])(u8 *);

extern u8 D_801146A8[];
extern u8 D_801147E8[];
extern u8 D_80114818[];
extern u8 D_801148D8[];
extern u8 D_80114918[];
extern u8 D_80114950[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100314(void) {
    *(u8 **)0x1F800058 = D_801146A8;
    *(u8 **)0x1F80005C = D_801147E8;
    *(u8 **)0x1F800060 = D_80114818;
    *(u8 **)0x1F800064 = D_801148D8;
    *(u8 **)0x1F800068 = D_80114918;
    *(u8 **)0x1F80006C = D_80114950;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010037C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801004E4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100530);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100584);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010058C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006D4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006DC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006E4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006EC);

void func_801006F4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114EC8);
        evp->x4 = 0xFF;
    }
}

void func_80100740(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114ED0);
        evp->x4 = 0xFF;
    }
}

void func_8010078C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114ED8);
        evp->x4 = 0xFF;
    }
}

void func_801007D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114EE0);
        evp->x4 = 0xFF;
    }
}

void func_80100824(u8 *work) {
    D_80114F50[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100860);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100A7C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100B98);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DD0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DD8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DE0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100DE8(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s16 *, 0x14) = -0x13B8;
        M2C_FIELD(temp_v1, s16 *, 0x18) = 0x19B8;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0x500;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_v1, s16 *, 0x14) << 0x10);
        M2C_FIELD(temp_v1, s32 *, 0x24) = (s32) (M2C_FIELD(temp_v1, s16 *, 0x18) << 0x10);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E34(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s16 *, 0x14) = -0x1400;
        M2C_FIELD(temp_v1, s16 *, 0x18) = 0x1a00;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0x500;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_v1, s16 *, 0x14) << 0x10);
        M2C_FIELD(temp_v1, s32 *, 0x24) = (s32) (M2C_FIELD(temp_v1, s16 *, 0x18) << 0x10);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100E80);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100EE0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100EE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100EF0);

void func_80101178(u8 *work) {
    D_801154C0[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801011B4);
s32 func_8001D878();
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();
M2C_UNK func_8001F1DC();
M2C_UNK func_8005D7C0();
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_801155B4;
extern M2C_UNK D_801158BC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101394(void *arg0) {
    u8 temp_a0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_8001EC0C();
        if (func_8001D878() != 0) {
            func_8005D7C0();
            func_8001F1DC();
            D_800BC7F0 = &D_801155B4;
            M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801158BC;
            M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
            if (func_8001DE84() != 0) {
                temp_a0 = M2C_FIELD(arg0, u8 *, 0xA);
                if (!(temp_a0 & 0x80)) {
                    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 | 1);
                    M2C_FIELD(arg0, u8 *, 5) = 0U;
                    M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
                }
            }
        } else {
            M2C_FIELD(arg0, u8 *, 5) = 0U;
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        func_8001EC0C();
        break;
    }
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801014B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801015D4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010162C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801017F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801018B0);
extern s8 D_800B55F8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010198C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(arg0, s8 *, 6) = 0;
        D_800B55F8 = 0x30;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801019B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101A78);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101BB4);
extern s32 (*D_801158F4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101DA8(void *arg0) {
    D_801158F4[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101DF4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101F80);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102204);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102224);

void func_8002FEA4(void *, s32, s32, s32);
s32 func_8004B414(void *);

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void func_80102290(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        func_8002FEA4(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 0x109;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102460);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102658);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801029CC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102B50);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102DA8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102E8C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102F58(UpdateActor *arg0, void *arg1) {
    u8 temp_v1;

    temp_v1 = arg0->routine;
    switch (temp_v1) {                              /* irregular */
    case 0:
        arg0->flags |= 2;
        func_8002F9C4((s32) arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
        arg0->x15E = 0x4210;
        arg0->action = 9;
        M2C_FIELD(arg0, s32 *, 0x78) = 0;
        arg0->prevAction = 0xFF;
        arg0->routine += 1;
        break;
    case 1:
        if (M2C_FIELD(arg1, u8 *, 9) == 5) {
            func_8002FEA4(arg0, 0x80, 0, 0);
        }
        break;
    }
    func_8002C8CC(arg0, 0x28, 0x200, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103028);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103098);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103168);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103384);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801034B4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103530(void *arg0, void *arg1, s16 *arg2) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 0:
        *arg2 = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x13;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        /* fallthrough */
    case 1:
        if (*arg2 < 3) {
            M2C_FIELD(arg0, u16 *, 0x56) = (u16) (M2C_FIELD(arg0, u16 *, 0x56) + 0xC0);
            func_8002FEA4(arg0, -0x30, 0, 0);
            *arg2 = (u16) *arg2 + 1;
            return;
        }
        M2C_FIELD(arg1, u8 *, 7) = 2U;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    case 2:
        if (M2C_FIELD(arg1, u8 *, 7) == 3) {
            M2C_FIELD(arg0, u8 *, 9) = 0U;
            M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
            return;
        }
        func_8002FEA4(arg0, -0x37, 0, 0);
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103630);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010387C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801038EC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103A3C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103C58);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103E24);
extern s32 (*D_80115970[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FE4(void *arg0) {
    D_80115970[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x33c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104030);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104154);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801043B8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801043D8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801043F8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104740);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010490C);

void func_80104A18(u8 *work) {
    D_80115EF0[work[0x8]](work);
}

extern u8 D_80115EE4[];
void func_8002F9C4(s32, s32);
void func_80104C14(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80104A54(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        func_8002F9C4((s32)actor, (s32)&actor->param);
    } else {
        func_8002F9C4((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = D_80115EE4;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    func_800322A8(actor, 0, 0);
    func_80104C14((UpdateActor *)actor);
}

extern ActorParams D_80115994[];
s32 func_80107380(struct ACTOR_WORK *, s16, s32);
void func_801071D8(UpdateActor *);
extern void (*D_80115EFC[])(UpdateActor *);

void func_80104C14(UpdateActor *actor) {
    ActorParams *params = &D_80115994[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107380((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_801071D8(actor);
    }
    D_80115EFC[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104DD0);

void func_80104DF0(u8 *work) {
    D_80115F20[work[0xa]](work);
}

extern u8 D_80115F30[][16];

s32 func_801072E0(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80104E2C(StageNpc *npc) {
    u8 *waits = D_80115F30[npc->param0 & 3];

    npc->action = func_801072E0(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80107240(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80104E9C(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80107240(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104F10(void *arg0) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x350);
    if (((temp_v0 == 0) || (temp_v0_2 = temp_v0 - 1, M2C_FIELD(arg0, s16 *, 0x350) = temp_v0_2, ((temp_v0_2 << 0x10) == 0))) && (M2C_FIELD(arg0, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(arg0, u8 *, 2) == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xA) = 0U;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104F78);

void func_80104F94(u8 *work) {
    D_80115F70[work[0xa]](work);
}

s32 func_80107330(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80104FD0(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80107330(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80115F9C[], D_80115FDC[], D_80115FFC[];
s32 func_801072F0(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80105028(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80115FDC;
    u8 *choices = D_80115F9C + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_801072F0(actor->kind);
        actor->speed = func_80107330(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_801072E0(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_801072F0(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80115FFC;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010518C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105270);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105298);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80105314(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_801072E0(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80105390(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80107240(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801053F4(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_801072E0(temp_a0);
        }
    }
    temp_v0 = M2C_FIELD(temp_s1, u16 *, 8) - 1;
    M2C_FIELD(temp_s1, u16 *, 8) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0_2 == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_801072F0(temp_a0_2);
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(temp_s1, s16 *, 0x14) != 0) {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) M2C_FIELD(temp_s1, u16 *, 0xA);
        } else {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) ((M2C_FIELD(temp_s1, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(temp_s1, u16 *, 0x16) = (u16) M2C_FIELD(temp_s1, u16 *, 0x1E);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801054DC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105598(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80107380(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_801072F0(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_8010563C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_801072F0(npc->kind);
    }
}

void func_80105680(u8 *work) {
    D_8011600C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801056BC);

extern u8 D_80116028[], D_80116038[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80116038 holds sixteen delays for each. */
void func_801056F0(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80116038;

    switch (D_80116028[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80107330(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80107330(actor, 1);
            actor->action = func_801072F0(actor->kind);
        }
        delays = D_80116038;
        break;
    case 1:
        actor->action = func_801072E0(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_801072F0(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_8010585C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_80107380((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_801072E0(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105A30);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105B60);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105B88);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105C30(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80107380(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_801072F0(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80105CBC(u8 *work) {
    D_80116068[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_80105CF8(StageNpc *npc) {
    npc->speedX = func_80107330(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_80116084[], D_80116094[], D_801160A4[], D_801160B4[], D_801160C4[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80105D54(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_80116094;
        runChances = D_801160B4;
        delays = D_801160C4;
    } else {
        choices = D_80116084;
        runChances = D_801160A4;
        delays = D_801160C4;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80107330(actor, 2);
        } else {
            actor->action = func_801072F0(actor->kind);
            actor->speed = func_80107330(actor, 1);
        }
        break;
    case 1:
        actor->action = func_801072E0(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80107330(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_801072F0(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Walks a wandering actor forward and turns it round at the edge of its area.
 * It stops when the player is in the way. */
void func_80105F7C(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80107380((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010611C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106144(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80107380(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_801072E0(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801061EC);

/* Prepares a half turn, after which step 1 follows. */
void func_80106250(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_801072F0(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_801062A0(u8 *work) {
    D_801160D4[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_801062DC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_801072E0(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801063C8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010649C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106540);

u8 func_80106540(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_801065C4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106540(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80106688(u8 *work) {
    D_801160E4[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_801066C4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_801072E0(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801067B0);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80106884(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106540(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80106948(u8 *work) {
    D_801160F0[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80106984(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80107380((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_801072E0(actor->kind);
        state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 D_800987B0[];

/* Once D_800987B0 clears, picks the closing action and advances the talk. */
void func_80106AD8(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (D_800987B0[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* When the animation ends, leaves the talk and enters the next routine. */
void func_80106B28(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_801072E0(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80106B8C(u8 *work) {
    D_80116108[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80106BC8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    func_80039FAC(&target, 0x100, func_80031198(&pos, &player->pos), D_800A396C + 0x6C);
    actor->action = func_801072E0(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106D28);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106DB0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_801072E0(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106E68);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106EC0);

void func_80106F94(u8 *work) {
    D_8011611C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106FD0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801070B8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107138(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_801072E0(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801071D8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107240);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801072E0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801072F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107330);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107380);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107428);

extern void (*D_80116128[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80107634(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80116128[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107700);
void func_80107700(UpdateActor *);
void func_80107EEC(UpdateActor *, s32);
void func_80107ECC(UpdateActor *, s32);
u8 func_801080B8(FlyingActor *actor, u32 *height);
void func_80107D7C(UpdateActor *, u32);
void func_80107E04(UpdateActor *);
void func_80108044(UpdateActor *, u32);

void func_801077D4(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80107700, func_80107EEC, func_80107ECC,
                         func_801080B8, func_80107D7C, func_80107E04,
                         func_80108044);
}

s32 func_80107F14(UpdateActor *);

void func_80107C14(UpdateActor *actor) {
    updateTalkingActor(actor, func_80107700, func_80107F14, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107D7C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107E04);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107ECC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107EEC);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8011B608;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80107F14(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8011B608.x = actor->head.x;
        D_8011B608.y = actor->head.y - 0x20;
        D_8011B608.z = actor->head.z;
        func_80039FAC(&D_8011B608, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108044);

void func_80031824(void *actor);
s32 func_80048DAC(s16 *position);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_801080B8(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        func_80031824(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108128);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010818C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108228);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_801082BC(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        func_80031824(actor);
    }
    actor->speedY -= 0x10;
    if (!func_801080B8(actor, &height)) {
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108334);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108478);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108624(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108630);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010866C);
