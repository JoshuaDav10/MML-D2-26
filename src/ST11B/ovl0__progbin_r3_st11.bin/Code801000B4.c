#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_hazard.h"
#include "auto_draft.h"

/* ST11 ovl0 (== ST11B, sha1-verified over the whole code chunk).
 * Whole text is one C segment. Initial matches were already solved in ST10B and
 * are byte-identical here; each re-verified against ST11's OWN asm before
 * landing. Typedefs are ST10B's proven set, not re-derived -- cc1 silently
 * accepts an unknown struct member, so a re-derived layout can delete a body.
 */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
typedef struct ENTITY_FUNCS {
    void (*init)(void *);
    void (*act)(void *);
} ENTITY_FUNCS;
typedef struct ENTITY_WORK {
    u8             pad0[0x8];
    u8             routine;      /* 0x008; 0xFF = dead */
    u8             pad9[0xA4 - 0x9];
    ENTITY_FUNCS  *funcs;        /* 0x0A4 */
} ENTITY_WORK;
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
typedef struct ACTOR_WORK {
    u8      pad0[0x9];
    u8      x9;                  /* 0x009 routine */
    u8      padA[0xC - 0xA];
    u8      xC;                  /* 0x00C */
    u8      xD;                  /* 0x00D next-routine; bit 7 = force */
    u8      padE[0x14 - 0xE];
    u16     x14;                 /* 0x014 world X */
    u16     x16;                 /* 0x016 */
    u16     x18;                 /* 0x018 world Z */
    u8      pad1A[0x56 - 0x1A];
    u16     x56;                 /* 0x056 facing angle (12-bit) */
    u8      pad58[0xAC - 0x58];
    u8      xAC;                 /* 0x0AC requested action id */
    u8      padAD[0x348 - 0xAD];
    u16     x348;                /* 0x348 flag bits */
    u8      x34A;                /* 0x34A action id to run on arrival */
    u8      x34B;                /* 0x34B subtask counter / handler index */
    s16     x34C;                /* 0x34C target angle */
    s16     x34E;                /* 0x34E turn rate */
} ACTOR_WORK;
typedef struct PL_WORK2 {
    u8      x0;                  /* 0x000 status flag bits */
    u8      pad1[0x9 - 0x1];
    u8      x9;                  /* 0x009 routine */
    u8      xA;                  /* 0x00A sub-routine */
    u8      padB[0x14 - 0xB];
    u16     x14;                 /* 0x014 world X */
    u16     x16;
    u16     x18;                 /* 0x018 world Z */
} PL_WORK2;
typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;
typedef struct OFS {
    s16 x0;
    s16 x2;                      /* X offset */
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;                      /* Z offset */
    s16 xC;
    s16 xE;
} OFS;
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
typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;
typedef struct SWEEP_WORK {
    u8  pad0[0x9];
    u8  x9;                      /* 0x009 routine */
    u8  padA[0xC - 0xA];
    s16 xC;                      /* 0x00C */
    u8  padE[0x22 - 0xE];
    u8  x22;                     /* 0x022 */
    u8  pad23[0x38 - 0x23];
    s16 x38;                     /* 0x038 */
    s16 x3A;                     /* 0x03A */
} SWEEP_WORK;
typedef struct LATCH_WORK {
    u8  pad0[0xD];
    s8  xD;                      /* 0x00D pending-next-routine */
    u8  padE[0x168 - 0xE];
    u8  x168;
    u8  x169;
    u8  pad16A[0x448 - 0x16A];
    u8  x448;                    /* 0x448 requested action */
} LATCH_WORK;
typedef struct FLAG_WORK {
    u8  pad0[0xFF];
    s8  xFF;
    u8  pad100[0x103 - 0x100];
    s8  x103;
    u8  pad104[0x107 - 0x104];
    s8  x107;
} FLAG_WORK;

void func_80103AB0(s32 idx);
void func_80101B70(u8 *o);
void Sce_flag_on(s32 id);
u8  *func_80031418(void);
void func_8001EB98(u8 *p);
extern u8 D_801151DC[];

/* Byte-indexed handlers receive the same work pointer as the dispatcher. */
extern void (*D_8010A3E8[])(ACTOR_WORK *);
extern void (*D_8010E138[])(u8 *);

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);
void func_80031824(void);
s16  func_80031D5C(s16 target, s16 current, s16 step);
extern PL_WORK2 Player_work;
extern void (*D_8010A1BC[])(u8 *);
extern void (*D_8010A1EC[])(void);
extern void (*D_8010A23C[])(void);
extern void (*D_8010A2D8[])(void);
extern void (*D_8010A334[])(void);
extern void (*D_8010A3A0[])(void);
extern void (*D_8010A3B0[])(void);
extern void (*D_8010A3BC[])(ACTOR_WORK *);
extern void (*D_8010A3D4[])(ACTOR_WORK *);
extern GAME_WORK2 Game_work;
extern s8 D_800987B0[];
s32  func_8003A13C(void);
s32  func_80063BC8(void *, s32, s32, s32);
s16  func_80031BEC(void *, void *, s16, s16);
s16  func_80031D5C(s16, s16, s16);
void func_80030058(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);
extern void (*D_80117104[])(void);
extern void (*D_80117140[])(void);
extern void (*D_80117460[])(void);
extern void (*D_8011734C[])(void);
extern void (*D_801170E0[])(void);
extern void (*D_801171D8[])(void);
void func_800318D8(void);
void func_80031988(void);
extern s32  rand(void);
extern void func_80032538(ENEMY_WORK *);
extern void func_800334C4(ENEMY_WORK *);
extern s32  Sce_flag_test(s32);
extern void *func_80049C24(void);
extern void  func_80037BB4(BOSS_WORK *);
extern void  func_80037738(void *, s32);
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);
extern void (*D_8010D414[])(void);
extern void (*D_8010D444[])(void);
extern void (*D_8010D494[])(void);
extern void (*D_8010D530[])(void);
extern void (*D_8010D58C[])(void);
void func_8001DDE4(s32);
extern void (*D_8010D608[])(void);
extern void (*D_8010D640[])(void);
extern void (*D_8010D62C[])(void);
extern void (*D_8010D82C[])(void);
extern void (*D_8010D614[])(void);
extern void (*D_8010D808[])(void);
extern void (*D_8010D81C[])(void);
extern void (*D_8010D5F8[])(void);
extern void (*D_8010D6FC[])(void);
void func_8001DF10(SCE_TBL *st);
extern SCE_TBL D_8010CB40;
extern SCE_TBL D_8010CB48;
extern SCE_TBL D_80109B8C;
extern SCE_TBL D_80109B94;
extern SCE_TBL D_80109B9C;
extern SCE_TBL D_80109BA4;
extern SCE_TBL D_80109BAC;
void func_8003786C(s32 id);
extern u8 D_800C1B60;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

extern u8 D_8010945C[];
extern u8 D_80109568[];
extern u8 D_80109584[];
extern u8 D_80109644[];
extern u8 D_80109684[];
extern u8 D_801096C4[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801000B4(void) {
    *(u8 **)0x1F800058 = D_8010945C;
    *(u8 **)0x1F80005C = D_80109568;
    *(u8 **)0x1F800060 = D_80109584;
    *(u8 **)0x1F800064 = D_80109644;
    *(u8 **)0x1F800068 = D_80109684;
    *(u8 **)0x1F80006C = D_801096C4;
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010011C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80100284);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801002D0);

void func_80100370(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80109B8C);
        evp->x4++;
    }
}

M2C_UNK func_8001E20C(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801003C4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_8001DF10(&D_80109B94);
        func_8001E20C(0);
        func_8001E20C(1);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

void func_80100428(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80109B94);
        evp->x4++;
    }
}

void func_8010047C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80109B9C);
        evp->x4++;
    }
}

void func_801004D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80109BA4);
        evp->x4++;
    }
}

void func_80100524(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80109BAC);
        evp->x4++;
    }
}

extern u8 D_800989FC;
extern u8 D_8010E1B8;
extern u8 D_8010E1CC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80100578(void) {
    if (D_800989FC == 0) {
        if ((Sce_flag_test(0x21B) != 0) && (Sce_flag_test(0x22B) == 0)) {
            func_8001EB98(&D_8010E1B8);
        }
        if (Sce_flag_test(0x23C) == 0) {
            func_8001EB98(&D_8010E1CC);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

extern s32 (*D_80109C1C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801005F4(void *arg0) {
    D_80109C1C[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80100640);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801007CC);

void func_80100A50(void) {
    func_80031824();
}
INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80100A70);

void func_8002FEA4(void *, s32, s32, s32);
s32 func_8004B414(void *);

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void func_80100ADC(HopActor *actor) {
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

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80100CAC);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80100EA4);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80101218);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010139C);

void func_801015F4(u8 *actor) {
    D_8010A1BC[actor[8]](actor);
}

extern u8 D_8010A1B0[];
void func_8002F9C4(s32, s32);
void func_801017F0(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80101630(SpawnActor *actor) {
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
    actor->table = D_8010A1B0;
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
    func_801017F0((UpdateActor *)actor);
}

extern ActorParams D_80109C60[];
s32 func_80103F5C(ACTOR_WORK *work, s16 arg1, s32 range);
void func_80103DB4(UpdateActor *);
extern void (*D_8010A1C8[])(UpdateActor *);

void func_801017F0(UpdateActor *actor) {
    ActorParams *params = &D_80109C60[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80103F5C((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80103DB4(actor);
    }
    D_8010A1C8[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

void func_801019AC(void) {
    func_80031824();
}
void func_801019CC(u8 *o) {
    D_8010A1EC[o[0xA]]();
}

extern u8 D_8010A1FC[][16];

s32 func_80103EBC(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80101A08(StageNpc *npc) {
    u8 *waits = D_8010A1FC[npc->param0 & 3];

    npc->action = func_80103EBC(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80103E1C(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80101A78(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80103E1C(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101AEC(void *arg0) {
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

void func_80101B54(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}
void func_80101B70(u8 *o) {
    D_8010A23C[o[0xA]]();
}

s32 func_80103F0C(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80101BAC(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80103F0C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010A268[], D_8010A2A8[], D_8010A2C8[];
s32 func_80103ECC(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80101C04(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010A2A8;
    u8 *choices = D_8010A268 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80103ECC(actor->kind);
        actor->speed = func_80103F0C(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80103EBC(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80103ECC(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010A2C8;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80101D68);

void func_80101E4C(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80101E74(WORK *w) {
    s16 turn = func_80031D5C(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = 1;
        w->x35C = 1 - w->x35C;
        w->x35E = w->x366 - w->x35E;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80101EF0(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80103EBC(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80101F6C(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80103E1C(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101FD0(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80103EBC(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80103ECC(temp_a0_2);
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

void func_801020B8(WORK *w) {
    s16 turn = func_80031D5C(w->targetAngle, w->angle, 0x40);

    w->angle = (w->angle + turn) & 0xFFF;
    if (turn == 0) {
        w->xA = 1;
        if (w->x35C != 0) {
            w->pos = w->homePos;
            w->posFxX = w->pos.x << 16;
            w->posFxY = w->pos.y << 16;
            w->posFxZ = w->pos.z << 16;
            w->angle = w->homeAngle;
        }
        w->x35C = 1 - w->x35C;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102174(ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80103F5C(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            arg0->xAC = func_80103ECC(arg0->pad0[2]);
            arg0->padA[0] = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((arg0->x56 + 0x800) & 0xFFF);
            return;
        }
        arg0->padA[0] = 1;
    }
}

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80102218(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80103ECC(npc->kind);
    }
}

void func_8010225C(u8 *o) {
    D_8010A2D8[o[0xA]]();
}

void func_80102298(WORK *w) {
    w->x35C = 0;
    w->x35E = 0;
    w->x362 = 0;
    w->x46 = 0;
    w->x48 = 0;
    w->x366 = w->xE * 8;
    w->x360 = w->x366;
    w->xA++;
}

extern u8 D_8010A2F4[], D_8010A304[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010A304 holds sixteen delays for each. */
void func_801022CC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010A304;

    switch (D_8010A2F4[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80103F0C(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80103F0C(actor, 1);
            actor->action = func_80103ECC(actor->kind);
        }
        delays = D_8010A304;
        break;
    case 1:
        actor->action = func_80103EBC(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80103ECC(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80102438(NpcActor *actor) {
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
    } else if ((u8)func_80103F5C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80103EBC(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010260C);

void func_8010273C(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80102764(WORK *w) {
    s16 turn = func_80031D5C(w->x364, w->angle, w->x350);

    if (turn == 0) {
        if (w->x35E != 0) {
            w->x35C = 1 - w->x35C;
        }
        w->xA = 1;
        w->x362 = 1 - w->x362;
        w->x360 = w->x366 - w->x360 + 1;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010280C(ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80103F5C(arg0, 0x40, 0x64) & 0xFF) {
            arg0->xAC = func_80103ECC(arg0->pad0[2]);
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            arg0->padA[0] = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((arg0->x56 + 0x800) & 0xFFF);
            return;
        }
        arg0->padA[0] = 1;
    }
}

void func_80102898(u8 *o) {
    D_8010A334[o[0xA]]();
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801028D4(StageNpc *npc) {
    npc->speedX = func_80103F0C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010A350[], D_8010A360[], D_8010A370[], D_8010A380[], D_8010A390[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80102930(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010A360;
        runChances = D_8010A380;
        delays = D_8010A390;
    } else {
        choices = D_8010A350;
        runChances = D_8010A370;
        delays = D_8010A390;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80103F0C(actor, 2);
        } else {
            actor->action = func_80103ECC(actor->kind);
            actor->speed = func_80103F0C(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80103EBC(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80103F0C(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80103ECC(actor->kind);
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
void func_80102B58(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80103F5C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

void func_80102CF8(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D20(ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80103F5C(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = arg0->padA[0];
        arg0->padA[0] = 6;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) arg0->xAC;
        arg0->xAC = func_80103EBC(arg0->pad0[2]);
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        arg0->padA[0] = 1;
    }
    func_8002FEA4((NpcActor *) arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    arg0->x56 = (arg0->x56 + 0x80) & 0xFFF;
}

void func_80102DC8(WORK *w) {
    s16 turn = func_80031D5C(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = w->x366;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Prepares a half turn, after which step 1 follows. */
void func_80102E2C(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80103ECC(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_80102E7C(u8 *o) {
    D_8010A3A0[o[0x34B]]();
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80102EB8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80103EBC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80102FA4);

extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103078(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80103EBC(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80103EBC(M2C_FIELD(arg0, u8 *, 2));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010311C);

u8 func_8010311C(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_801031A0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010311C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80103264(u8 *o) {
    D_8010A3B0[o[0x34B]]();
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_801032A0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80103EBC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010338C);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80103460(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010311C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80103524(ACTOR_WORK *work) {
    D_8010A3BC[work->x34B](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80103560(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80103F5C((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80103EBC(actor->kind);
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

/* Once D_800987B0 clears, picks the closing action and advances the talk. */
void func_801036B4(StageNpc *npc) {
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
void func_80103704(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80103EBC(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80103768(ACTOR_WORK *work) {
    D_8010A3D4[work->x34B](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_801037A4(NpcActor *actor) {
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
    actor->action = func_80103EBC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

void func_80103904(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;

    if (func_8003A13C() == 0) {
        func_80063BC8(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + func_80031BEC(&work->x14, &pl->x14, work->x56, work->x34E)) & 0xFFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010398C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80103EBC(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work.routine_0 == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

void func_80103A44(ACTOR_WORK *work) {
    if (Game_work.routine_0 == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        work->x34B--;
    }
}

void func_80103A9C(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;
    s16 turn = func_80031D5C(work->x34C, work->x56, work->x34E);

    if ((turn == 0) || (work->xD & 0x80)) {
        if (func_8003A13C() == 0) {
            pl->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            work->xAC = work->x34A;
            work->x348 |= 2;
            work->x9 = work->xD & 7;
        }
    }
    work->x56 = (work->x56 + turn) & 0xFFF;
}

void func_80103B70(ACTOR_WORK *work) {
    D_8010A3E8[work->x34B](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80103BAC);

void func_80103C94(ACTOR_WORK *work) {
    work->x56 = (work->x56 + func_80031BEC(&work->x14, &Player_work.x14, work->x56, work->x34E)) & 0xFFF;
    if (D_800987B0[0] == 0) {
        work->xAC = 9;
        work->x348 &= ~4;
        work->x34B++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103D14(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80103EBC(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80103DB4);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80103E1C);

s32 func_80103EBC(u8 a) {
    return a == 0x11;
}
INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80103ECC);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80103F0C);

s32 func_80103F5C(ACTOR_WORK *work, s16 arg1, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    func_80030058(&ofs, work->x56, arg1 << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (work->x14 + ox - Player_work.x14);
    dz = range + (work->x18 + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

extern void (*D_8010A3F4[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80104004(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010A3F4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801040D0);

void func_801040D0(UpdateActor *);
void func_801048BC(UpdateActor *, s32);
void func_8010489C(UpdateActor *, s32);
u8 func_80104A88(FlyingActor *actor, u32 *height);
void func_8010474C(UpdateActor *, u32);
void func_801047D4(UpdateActor *);
void func_80104A14(ENEMY_WORK *work, s32 enable);

void func_801041A4(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_801040D0, func_801048BC, func_8010489C,
                         func_80104A88, func_8010474C, func_801047D4,
                         func_80104A14);
}

s32 func_801048E4(UpdateActor *);

void func_801045E4(UpdateActor *actor) {
    updateTalkingActor(actor, func_801040D0, func_801048E4, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010474C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801047D4);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_8010489C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801048BC);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8010E274;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_801048E4(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8010E274.x = actor->head.x;
        D_8010E274.y = actor->head.y - 0x20;
        D_8010E274.z = actor->head.z;
        func_80039FAC(&D_8010E274, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

void func_80104A14(ENEMY_WORK *work, s32 enable) {
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            work->routine = 8;
        }
    }
}

s32 func_80048DAC(s16 *position);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_80104A88(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        ((void (*)(void *))func_80031824)(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

void func_80104AF8(ENEMY_WORK *work) {
    work->unk46 += 4;
    work->speed += 0x20;
    if (work->speed > 0x400) {
        work->speed = 0x400;
    }
    func_80032538(work);
    func_800334C4(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80104B5C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80104BF8);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_80104C8C(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        ((void (*)(void *))func_80031824)(actor);
    }
    actor->speedY -= 0x10;
    if (!func_80104A88(actor, &height)) {
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80104D04);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80104DB4);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80104F20);

void func_80105214(void) {
    func_80031824();
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105234(void *arg0) {
    if (!(M2C_FIELD(arg0, u8 *, 3) & 0xF0)) {
        if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s16 *, 0x32E) = (s16) (M2C_FIELD(arg0, s8 *, 0xD) * 0x3C);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80105298);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801057C8);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801058E8);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80105C0C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80105CE0);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80105E6C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80105F7C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106174);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106394);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106558);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106694);

void func_801067A0(void) {
    func_80031824();
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801067C0);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106964);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106C30);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106D00);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106E04);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80106FCC);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80107024);

void func_8010707C(WORK *work, s16 want, s16 cur) {
    s32 diff;

    diff = want - cur;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff >= 0x21) {
        work->x328 = (cur < want) ? want + 0x20 : want - 0x20;
    }
}

void func_801070C0(WORK *work, s16 want, s16 cur) {
    s32 diff;

    diff = want - cur;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff >= 0x21) {
        work->x328 = (cur < want) ? want - 0x20 : want + 0x20;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80107104);

extern u8 D_8010A460[], D_8010A46C[];
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_801071A0(Hazard *hazard) {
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
            hazard->u = D_8010A460[0];
            hazard->v = D_8010A460[1];
        } else {
            hazard->u = D_8010A46C[0];
            hazard->v = D_8010A46C[1];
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
    /* This file declares the function without arguments. */
    if (((s32 (*)(void *))func_80049C24)(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80107364);

EFFECT_REQ *func_80031618(void);
void func_80107638(WORK *work, EFFECT_REQ *spawned);
void func_80107678(WORK *work, EFFECT_REQ *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_801075CC(u8 *work) {
    EFFECT_REQ *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_80107638((WORK *)work, spawned);
        } else {
            func_80107678((WORK *)work, spawned);
        }
    }
    work[0] = 0;
    ((void (*)(void *))func_800318D8)(work);
}

void func_80107638(WORK *work, EFFECT_REQ *req) {
    req->x0 = 7;
    req->x2 = 0x80;
    req->x3 = 0x42;
    req->pos = work->pos;
}

void func_80107678(WORK *work, EFFECT_REQ *req) {
    req->x0 = 3;
    req->x2 = 0x83;
    req->x3 = 0;
    req->x1C = work->pos.x;
    req->x1E = -1;
    req->x20 = work->pos.z;
}

M2C_UNK func_80051BAC(void *);
extern s32 (*D_8010A490[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801076A8(void *arg0) {
    D_8010A490[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_801076F8);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80107B00);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80107C78);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code801000B4", func_80107DBC);

void func_80107EBC(u8 *work) {
    D_8010E138[work[0x8]](work);
}
