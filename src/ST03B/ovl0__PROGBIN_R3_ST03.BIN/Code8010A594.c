#include "common.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_actor_update.h"
#include "stage_npc_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80117060[])(u8 *);
extern void (*Actor09_r2_mode_tbl[])(u8 *);

void func_8010A594(u8 *work) {
    D_80117060[work[0x8]](work);
}

RODATA_WORDS(D_80100244, "0x00000000, 0x00000000");
void Obj_model_set(s32, s32);
void Vec_move_by_heading(void *, ActorFixed *, s32, s32, s32, s32);
void func_8010A788(UpdateActor *actor);
extern ActorFixed D_8011CA98;
extern s32 D_80117084;
extern s32 D_80117090;

// Set-up: place the actor, then choose its first step and animation from its variant byte.
void func_8010A5D0(UpdateActor *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x01D701D7;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x1D7;
    actor->x15E = 0x4210;
    actor->state.flags = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    D_8011CA98 = actor->fixed;
    M2C_FIELD(actor, ActorVector *, 0x354) = actor->pos;
    Vec_move_by_heading((u8 *)actor + 0x354, &D_8011CA98, actor->rot.y, 0x100, 0, 0);
    M2C_FIELD(actor, s16 *, 0x6E) = 0x80;
    M2C_FIELD(actor, s16 *, 0xB0) = 0x80;
    M2C_FIELD(actor, s16 *, 0xB2) = 0x80;
    M2C_FIELD(actor, s32 **, 0x78) = &D_80117084;
    actor->rot.x = 0;
    actor->rot.z = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 **, 0x10) = &D_80117090;
    switch (actor->pad3[0]) {
    case 0:
        actor->routine = 1;
        actor->step = 0;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 1:
        actor->routine = 1;
        actor->step = 2;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 2:
        actor->routine = 1;
        actor->step = 3;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0x10, 0x1D);
        break;
    case 3:
        actor->routine = 1;
        actor->step = 4;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 4:
        actor->routine = 1;
        actor->step = 5;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    }
    func_8010A788(actor);
}

extern void (*D_8011706C[])(UpdateActor *);

// Per-frame update: save the previous pose, run the current step, then animate and draw.
void func_8010A788(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    D_8011706C[actor->step](actor);
    if (actor->state.flags & 1) {
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        actor->state.flags &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    func_80051B68(actor, 1, -1, 0);
}

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_8010A8D4 alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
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
    u8      padA8[0x350 - 0xA8];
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

s16  Angle_turn_step(s16 target, s16 current, s16 step);

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */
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
    u8      x34B;                /* 0x34B subtask refcount */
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
extern PL_WORK2 Player_work;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;
extern GAME_WORK2 Game_work;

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

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s32  func_80063BC8(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

void func_8010A8D4(void) {
    Actor_free();
}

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
void func_8010A8F4(BOSS_WORK *work) {
    if (work->phase == 0) {
        work->phase++;
        work->flags = 0;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Three-step wait: start an action, switch to action 8 when Moji flag 0x200000 is up, go back a step when the animation ends. */
void func_8010A914(void *arg) {
    u8 step = actor_8010A914[0xA];

    switch (step) {
    case 0:
        actor_8010A914[0xA] = step + 1;
        actor_8010A914[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010A914[0xAC] = 8;
            actor_8010A914[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor_8010A914 + 0xA7) < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

M2C_UNK Sce_flag_off(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A9A8(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_v0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        /* fallthrough */
    case 1:
        if (Sce_flag_test(0x609) != 0) {
            Sce_flag_off(0x609);
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x10;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        return;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
extern s16 D_8011709C[];

/* Scene actor: waits for flag 0x609 between poses, then turns to a fixed point and raises flag 0x607. */
void func_8010AA28(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0x348;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
    case 1:
        if (((s32 (*)(s32))Sce_flag_test)(0x609) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x609);
            actor[0xAC] = 0x14;
            actor[0xA]++;
            *(s16 *)(work + 4) = 0x46;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0x15;
            actor[0xA]++;
        }
        break;
    case 3:
        if (((s32 (*)(s32))Sce_flag_test)(0x609) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x609);
            actor[0xAC] = 0x11;
            *(s16 *)(actor + 0x56) = 0x800;
            actor[0xA]++;
        }
        break;
    case 4:
        if (((s32 (*)(s32))Sce_flag_test)(0x609) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x609);
            actor[0xAC] = 1;
            actor[0xA]++;
        }
        break;
    case 5:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, (void *)&D_8011709C, *(s16 *)(actor + 0x56), 0x40);
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (turn == 0) {
            ((void (*)(s32))Sce_flag_on)(0x607);
            actor[0xAC] = 0x11;
            actor[0xA]++;
        }
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Obj_move_by_heading(u8 *, s16, M2C_UNK, M2C_UNK);
M2C_UNK func_8004B414(void *);
extern ActorVector D_801170A4;

// Waits for flag 0x609, then walks the actor to a fixed spot and raises flag 0x607.
void func_8010AB8C(UpdateActor *actor) {
    u8 *work = (u8 *)actor + 0x348;
    s32 dx, dz;

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA]++;
    case 1:
        if (Sce_flag_test(0x609) != 0) {
            Sce_flag_off(0x609);
            actor->action = 2;
            ((u8 *)actor)[0xA]++;
            *(s16 *)(work + 4) = 0x5A;
        }
        break;
    case 2:
        actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &D_801170A4, actor->rot.y, 0x50)) & 0xFFF;
        Obj_move_by_heading((u8 *)actor, 0x140, 0, 0);
        func_8004B414(actor);
        dx = actor->pos.x - D_801170A4.x;
        dz = actor->pos.z - D_801170A4.z;
        if (dx * dx + dz * dz < 0x800) {
            Sce_flag_on(0x607);
            ((u8 *)actor)[0xA]++;
        }
        if (((s8 *)actor)[0xA6] == 1) {
            Sound_call(0x10B, 0, 0);
        }
        break;
    }
}

typedef struct {
    u8 pad0[0x56];
    s16 heading;
} Turner_8010ACFC;

#define TURN_8010ACFC(rate) (((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), rate))

/* Talk routine of a person who waves until spoken to, then turns to the player and speaks. */
void func_8010ACFC(void *arg) {
    u8 *actor = arg;
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor[0xAC] = 8;
            actor[0xA]++;
        }
        if (*(u8 **)(player + 0x184) != actor) {
            break;
        }
        *(s32 *)(player + 0x184) = 0;
        actor[0xA] = 2;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0xA]--;
        }
        if (*(u8 **)(player + 0x184) != actor) {
            break;
        }
        *(s32 *)(player + 0x184) = 0;
        actor[0xA] = 2;
    case 2:
        ((void (*)(s32))Sce_flag_on)(0x604);
        actor[0xB] = 0x10;
        actor[0xAC] = 0;
        actor[0xA]++;
        *(s16 *)(actor + 0x64) = (TURN_8010ACFC(0x800) < 0 ? -TURN_8010ACFC(0x800) : TURN_8010ACFC(0x800)) >> 3;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        break;
    case 3:
        ((Turner_8010ACFC *)actor)->heading = (*(u16 *)(actor + 0x56) + TURN_8010ACFC(*(s16 *)(actor + 0x64))) & 0xFFF;
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor[0xAC] = 8;
            actor[0xA]++;
        }
        break;
    case 4:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + TURN_8010ACFC(*(s16 *)(actor + 0x64))) & 0xFFF;
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0xA]--;
        }
        break;
    case 5:
        break;
    }
}
#undef TURN_8010ACFC

void func_8010AFC0(UpdateActor *);

// Per-frame update: save the previous pose, run the behaviour, then animate.
void func_8010AEEC(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_8010AFC0(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step(actor);
    } else {
        actor->step++;
    }
}

RODATA_WORDS(D_80100294, "0xFFFF1637, 0x00004E3A");
void func_8010B2CC(u8 *actor);
extern u8 Sce_area_step;
s32 Sce_cue_next();
s32 Actor_free();

typedef struct { s16 x, y, z, pad; } Vec_8010AFC0;
typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 step;
    u8 wait;
    u8 pad0B[9];
    Vec_8010AFC0 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xC];
    s16 turn;
    u8 pad66[0x40];
    s8 stepSound;
} Actor_8010AFC0;
typedef struct {
    u8 pad00[0x14];
    Vec_8010AFC0 pos;
    u8 pad1C[0x168];
    void *talkTo;
} Player_8010AFC0;

/* Talk event: turns to the player, shows messages 13 to 17 in turn, then turns to its goal and walks off until flag 0x1A is set. */
void func_8010AFC0(UpdateActor *arg) {
    extern Vec_8010AFC0 D_80100294;
    Actor_8010AFC0 *actor = arg;
    Player_8010AFC0 *player = (Player_8010AFC0 *)&Player_work;
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 turn;

    switch (actor->routine) {
    case 0:
        ((void (*)(void *))func_8010B2CC)(actor);
        actor->routine++;
        break;
    case 1:
        if (player->talkTo == actor) {
            player->talkTo = 0;
            *(u8 *)&Sce_area_step = 4;
            actor->wait = 5;
            actor->routine++;
        }
        break;
    case 2:
        if (actor->wait == 0) {
            turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &player->pos, actor->angle, actor->turn);
            actor->angle = (actor->angle + turn) & 0xFFF;
            if (turn == 0) {
                actor->routine++;
            }
        } else {
            actor->wait--;
        }
        break;
    case 3:
        MojiTaskExec2(0, 0xD);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)())Sce_cue_next)();
            actor->routine++;
        }
        break;
    case 5:
        MojiTaskExec2(0, 0xE);
        actor->routine++;
        break;
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            actor->routine++;
        }
        break;
    case 7:
        MojiTaskExec2(0, 0xF);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 8:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            actor->routine++;
        }
        break;
    case 9:
        MojiTaskExec2(0, 0x10);
        actor->routine++;
        break;
    case 10:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)())Sce_cue_next)();
            actor->routine++;
        }
        break;
    case 11:
        MojiTaskExec2(0, 0x11);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 12:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)())Sce_cue_next)();
            actor->routine++;
        }
        break;
    case 13: {
        Vec_8010AFC0 goal = D_80100294;

        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &goal, actor->angle, actor->turn);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    }
    case 14:
        if (!((s32 (*)(s32))Sce_flag_test)(0x1A)) {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x50, 0, 0);
            if (actor->stepSound) {
                ((void (*)(s32, void *))Sound_call2)(0x111, &actor->pos);
            }
        }
        break;
    }
    if (((s32 (*)(s32))Sce_flag_test)(0x1A)) {
        ((void (*)(void *))Actor_free)(actor);
    }
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
}

void Obj_model_set(s32, s32);
extern u8 D_801170AC[];

// Initialises the actor's model and height, then resets its step and phase.
void func_8010B2CC(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(u8 **)(actor + 0x10) = D_801170AC;
    Obj_anim_set(actor, 0, 0);
    actor[9] = 0;
    actor[0xA] = 0;
}

void func_8010B444(UpdateActor *);

// Per-frame update: save the previous pose, run the behaviour, then animate.
void func_8010B370(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_8010B444(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step(actor);
    } else {
        actor->step++;
    }
}

RODATA_FILE(01);
extern u8 Scene_part;
extern u8 *Scene_actors;
extern u8 Scene_work;
void func_8010B63C(u8 *actor);

/* Conversation script of the actor: turns to the player and opens each message as the scene counter advances. */
void func_8010B444(UpdateActor *arg) {
    u8 *actor = (u8 *)arg;
    u8 *player = (u8 *)&Player_work;
    s32 unused[4];

    switch (actor[8]) {
    case 0:
        ((void (*)(void *))func_8010B63C)(actor);
        actor[8]++;
        *(u16 *)(actor + 0x56) += ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, Scene_actors + 0x14, *(s16 *)(actor + 0x56), 0x800);
        break;
    case 1:
        if (Scene_part == 3) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB5);
            actor[9] = 0;
            actor[8]++;
        }
        break;
    case 3:
        if (Scene_part == 5) {
            *(u16 *)(actor + 0x56) += ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800);
            actor[8]++;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
        ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB7);
        actor[9] = 0;
        actor[8]++;
        break;
    case 6:
        if (Scene_part == 7) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB9);
            actor[9] = 0;
            actor[8]++;
        }
        break;
    case 2:
    case 5:
    case 7:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((s32 (*)(void))Sce_cue_next)();
            actor[8]++;
        }
        break;
    case 8:
        if (*(u8 *)&Scene_work == 0) {
            actor[8] = actor[9] = actor[0xA] = actor[0xB] = 0;
            actor[0xC] = 0x5C;
            actor[0xD] = actor[0xE] = actor[0xF] = 0;
            actor[4] = 0;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
}

// Initialises the actor's model and height, then resets its step.
void func_8010B63C(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[9] = 0;
}

// Places the actor at its fixed starting spot and starts its first animation.
void Actor09_r2_init(UpdateActor *actor) {
    u8 *a = (u8 *)actor;

    a[3] = 1;
    *(s32 *)(a + 0x158) = 0x02000200;
    *(s32 *)(a + 0x15C) = 0x200;
    *(s32 *)(a + 0x64) = 0;
    *(s32 *)(a + 0x54) = 0;
    *(s32 *)(a + 0x58) = 0;
    *(s32 *)(a + 0x44) = 0;
    *(s32 *)(a + 0x48) = 0;
    *(s32 *)(a + 0x64) = 0;
    *(s32 *)(a + 0x70) = 0;
    *(s32 *)(a + 0x74) = 0;
    actor->rot.y = 0x800;
    actor->flags |= 2;
    actor->prevRot = actor->rot;
    actor->pos.x = -0x9C0;
    actor->pos.y = -1;
    actor->pos.z = -0x5277;
    actor->x15E = 0x4210;
    actor->fixed.x = actor->prevFixed.x = actor->pos.x << 16;
    actor->fixed.z = actor->prevFixed.z = actor->pos.z << 16;
    actor->fixed.y = actor->prevFixed.y = actor->pos.y << 16;
    Obj_model_set((s32)actor, (s32)(a + 3));
    Obj_anim_set(actor, 0, 0);
    actor->routine++;
}

M2C_UNK Sce_event_start(M2C_UNK);
extern s16 Player_pos_z;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor09_r2_play(UpdateActor *arg0) {
    if (Player_pos_z < -0x5153) {
        Sce_event_start(0x1F);
        arg0->routine += 1;
    }
    Obj_anim_step(arg0);
    Shadow_queue_obj(arg0, 0x30, 0x200, 0);
    func_80051B68(arg0, 1, -1, 0);
}

M2C_UNK Obj_move_by_heading(u8 *, s16, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor09_r2_mode2(u8 *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, s16 *, 0x44) != 0) {
        if (!(*(u16 *)0x1F800002 & 7)) {
            Sound_call2(0x10D, arg0 + 0x14);
        }
        Obj_move_by_heading(arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        temp_v0 = func_80048E6C(arg0);
        M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    } else {
        func_80051B68((UpdateActor *) arg0, 1, -1, 0);
    }
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        Obj_anim_step((UpdateActor *) arg0);
    } else {
        Obj_anim_set(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xE), 0);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
    }
    Shadow_queue_obj((UpdateActor *) arg0, 0x30, 0x200, 0);
}

void Actor09_r2_main(u8 *work) {
    Actor09_r2_mode_tbl[work[0x8]](work);
}

extern void (*D_801170C4[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801170C4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 D_801170D4[];
void Obj_model_set(s32, s32);
/* Set up the actor: flags, drawing values and starting height. */
void func_8010BA38(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_801170D4;
    height = func_80048E6C(&actor->flags);
    actor->pos.y = height;
    actor->fixed.y = height << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void func_8010BA38(UpdateActor *);
void func_8010C224(UpdateActor *, s32);
void func_8010C204(UpdateActor *, s32);
u8 func_8010C3F0(UpdateActor *, u32 *);
void func_8010C0B4(UpdateActor *, u32);
void func_8010C13C(UpdateActor *);
void func_8010C37C(UpdateActor *, u32);

RODATA_FILE(02);
void func_8010BB0C(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010BA38, func_8010C224, func_8010C204,
                         func_8010C3F0, func_8010C0B4, func_8010C13C,
                         func_8010C37C);
}

s32 func_8010C24C(UpdateActor *);

void func_8010BF4C(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010BA38, func_8010C24C, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_8010C0B4(UpdateActor *actor, u32 mask) {
    u8 *work = (u8 *)actor;
    s32 flags = mask;
    u8 *st = work + 0x348;
    s32 rate = M2C_FIELD(work, u16 *, 0x362);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        flags >>= 0xC;
        if (flags & 1) {
            rate = 0x10;
        }
        if (flags & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(st, s16 *, 0x18) = 0;
    M2C_FIELD(st, s16 *, 0x1A) = rate;
    M2C_FIELD(st, s16 *, 0x1C) = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Chooses the routine from the distance to the player. */
void func_8010C13C(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            func_8010C224(actor, 0);
            func_8010C204(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        func_8010C224(actor, 0);
        func_8010C204(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_8010C204(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_8010C224(UpdateActor *actor, s32 flag) {
    if (flag & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_8011CAA8;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010C24C(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8011CAA8.x = actor->head.x;
        D_8011CAA8.y = actor->head.y - 0x20;
        D_8011CAA8.z = actor->head.z;
        Camera_shot_start(&D_8011CAA8, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

