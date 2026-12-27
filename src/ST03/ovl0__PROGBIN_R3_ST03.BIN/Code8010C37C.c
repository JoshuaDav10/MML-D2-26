#include "common.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_camera_actor.h"
#include "stage_spinning_actor.h"
#include "stage_path_actor.h"
#include "auto_draft.h"

extern void (*Actor25_r1_mode_tbl[])(void);
extern void (*Actor26_r1_mode_tbl[])(void);
extern void (*Small_obj0B_mode_tbl[])(void);
extern void (*D_8011734C[])(void);
extern void (*Actor24_r1_mode_tbl[])(void);
extern void (*D_801171D8[])(void);

/* ST03 ovl0, second high-duplicate cluster (119 functions).
 * 7 functions in this range use jump tables and MUST stay INCLUDE_ASM: a C
 * file's .rodata can only be a TAIL of the rodata section, so C-ifying a switch
 * here would shift every jump table after it.
 *
 * The tail-call wrappers below are the single most duplicated shape in the game:
 * the Shot_free one appears 6x in ST03 and 60x across all level files.
 * `void f(void)` and `void f(WORK *p) { callee(p); }` are byte-indistinguishable
 * here ($a0 is already in place), so the parameter is not recoverable from the
 * bytes; the void form is used for consistency.
 *
 * Mirror lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
void Shot_free(void);
void Effect_free(void);

/* Merged from the three handlers in this cluster. NOTE: the 0x38 identifier
 * block is declared 8 bytes, not 0x10 -- only its OFFSET matters for codegen
 * (it is just passed as a pointer), and 0x10 would overlap unk46 at 0x46. */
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

extern s32  rand(void);
extern void Obj_anim_step_pose(ENEMY_WORK *);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  func_80048C60(void *);
extern s32  Sce_flag_test(s32);
extern u8   Player_pos[];

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */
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

extern void *func_80049C24(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);

void func_8010C37C(ENEMY_WORK *work, s32 enable) {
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

void Obj_move_by_heading(FlyingActor *, s16, s16, s16);
void Actor_free(void *actor);
s32 func_80048DAC(s16 *position);
s32 func_8004B414(FlyingActor *actor);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_8010C3F0(FlyingActor *actor, u32 *height) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

void func_8010C460(ENEMY_WORK *work) {
    work->unk46 += 4;
    work->speed += 0x20;
    if (work->speed > 0x400) {
        work->speed = 0x400;
    }
    Obj_anim_step_pose(work);
    Obj_model_build_rot(work);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_801170CC[])();

void func_8010C4C4(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801170CC[actor[8]](actor);
}

void Obj_anim_set();
s32 func_8010BA38();
s32 func_8010C224();
s32 func_8010C204();

typedef struct { s16 x, y, z, pad; } Vec16_8010C560;
typedef struct { s32 x, y, z, pad; } Vec32_8010C560;

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010C560 pos;
    Vec32_8010C560 fixed;
    u8 pad2C[0x1A];
    s16 speedY;
    u8 pad48[0x2C];
    u8 airborne;
} Actor_8010C560;

/* Starts a hop: picks one of four animations at random, lifts the actor a
   little, gives it an upward speed, plays a sound and moves on. */
void func_8010C560(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))func_8010BA38)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))func_8010C224)(actor, 1);
    ((void (*)(void *, s32))func_8010C204)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

void Obj_anim_step(void *);
s32 func_80048E6C(u8 *actor);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_8010C5F4(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!func_8010C3F0(actor, &height)) {
        Obj_anim_step(actor);
    }
}

void Actor24_r1_main(u8 *o) {
    Actor24_r1_mode_tbl[o[0x8]]();
}

#include "stage_st03_vec.h"

void Obj_model_set(s32, s32);
s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Obj_anim_set();
void Actor24_r1_play(AnimActor *);
extern u8 D_801170F8[];
extern FixSt03 D_8011CAB8;

// Initialises the actor, records its start position, then runs the first update.
void Actor24_r1_init(u8 *actor) {
    u8 *work;

    actor[0] |= 2;
    work = actor + 0x348;
    if (actor[3] != 0) {
        Obj_model_set((s32)actor, (s32)(actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x021A021A;
    *(s32 *)(actor + 0x15C) = 0x21A;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)work = 0;
    *(s32 *)(work + 4) = 0;
    D_8011CAB8 = *(FixSt03 *)(actor + 0x1C);
    *(VecSt03 *)(work + 0xC) = *(VecSt03 *)(actor + 0x14);
    Vec_move_by_heading(work + 0xC, &D_8011CAB8, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = D_801170F8;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor24_r1_play((AnimActor *)actor);
}

void Shadow_queue_obj(AnimActor *, s32, s32, s32);
void func_80051B68(void *, s32, s32, s32);
extern void (*Actor24_r1_act_tbl[])(AnimActor *);

// Per-frame update: save the previous pose, run the current step, then animate and draw.
void Actor24_r1_play(AnimActor *actor) {
    u8 *a = (u8 *)actor;

    a[0xAD] = a[0xAC];
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)(a + 0x15E) = 0x4210;
    *(s16 *)(a + 0x34A) = rand();
    Actor24_r1_act_tbl[actor->step](actor);
    if (*(u16 *)(a + 0x348) & 1) {
        actor->step = 0;
        *(s16 *)(a + 0xA) = 0;
        *(u16 *)(a + 0x348) &= 0xFFFE;
    }
    if (a[0xAD] != a[0xAC]) {
        Obj_anim_set(actor, a[0xAC], 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    func_80051B68(actor, 3, -1, 0);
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
 * These bodies recur across the whole game -- Actor24_r1_free alone has 144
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

s32  Camera_in_move(void);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

void Actor24_r1_free(void) {
    ((void (*)())Actor_free)();
}

void Actor24_r1_act0(BOSS_WORK *work) {
    if (work->phase == 0) {
        work->phase++;
        work->flags = 0;
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
s16 Vec_turn_step(void *, void *, s16, s16);
u8 *Obj_work_get(s32);

// Walks the actor to the position of another object, then raises flag 0x606.
void Actor24_r1_act1(u8 *actor) {
    s32 dx, dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x2C;
        *(s16 *)(actor + 0x64) = 0x20;
        *(VecSt03 *)(actor + 0x354) = *(VecSt03 *)(Obj_work_get(*(s8 *)(actor + 0xC)) + 0x14);
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + Vec_turn_step(actor + 0x14, actor + 0x354, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(s8 *)(actor + 0xA6) == 1) {
            Sound_call(0x10A, 0, 0);
        }
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(actor + 0x354);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(actor + 0x358);
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            *(s16 *)(actor + 0x64) = 0;
            actor[0xA]++;
            Sce_flag_on(0x606);
        }
        break;
    case 2:
        break;
    }
}

extern s32 Moji_flag;

#define actor_8010CAB8 ((u8 *)arg)
/* Three-step wait: start an action, switch to action 8 when Moji flag 0x200000 is up, go back a step when the animation ends. */
void Actor24_r1_act2(void *arg) {
    u8 step = actor_8010CAB8[0xA];

    switch (step) {
    case 0:
        actor_8010CAB8[0xA] = step + 1;
        actor_8010CAB8[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010CAB8[0xAC] = 8;
            actor_8010CAB8[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor_8010CAB8 + 0xA7) < 0) {
            actor_8010CAB8[0xA] = step - 1;
            actor_8010CAB8[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010CAB8

// State handler: sets up the actor, then moves and animates it each frame.
void Actor24_r4_main(u8 *actor) {
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x021A021A;
        *(s32 *)(actor + 0x15C) = 0x21A;
        *(s32 *)(actor + 0x78) = 0;
        *(s32 *)(actor + 0x10) = 0;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        *(s16 *)(actor + 0x4C) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x50) = 0;
        Obj_anim_set(actor, *(s8 *)(actor + 0xE), 0);
        actor[0xD] = 0;
        actor[8]++;
        break;
    case 1:
        if (*(s16 *)(actor + 0x44) != 0) {
            if (!(*(u16 *)0x1F800002 & 7)) {
                Sound_call2(0x10B, (s16 *)(actor + 0x14));
            }
            Obj_move_by_heading((FlyingActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        }
        if (*(s8 *)(actor + 0xD) == 0) {
            Obj_anim_step(actor);
        } else {
            Obj_anim_set(actor, *(s8 *)(actor + 0xE), 0);
            actor[0xD] = 0;
        }
        Shadow_queue_obj((AnimActor *)actor, 0x30, 0x200, 0);
        break;
    }
}

void func_8010CD68(AnimActor *);

// Per-frame update: save the previous pose, run the behaviour, then animate.
void Actor24_r5_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_8010CD68(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step(actor);
    } else {
        actor->step++;
    }
}

extern u8 Scene_part;
s32 Sce_cue_next();
s32 MojiTaskExec2(s32, s32);
s16 Angle_turn_step(s16, s16, s16);
void func_8010D020();
void func_8010D0B4(void *arg0);

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 step;
    u8 timer;
    u8 padB[0x56 - 0xB];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 targetAngle;
} Actor_8010CD68;

/* Run a talking character's scene: speak four messages in turn, turn to its target angle, walk away and leave. */
void func_8010CD68(AnimActor *arg) {
#define actor ((Actor_8010CD68 *)arg)
    s16 turn;
    s32 unused[4];

    switch (actor->routine) {
    case 0:
        ((void (*)(void *))func_8010D020)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        actor->step = 0;
        actor->timer = 0x46;
        actor->routine++;
        break;
    case 1:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x50, 0, 0);
        ((void (*)(void *))func_8010D0B4)(actor);
        if (--actor->timer == 0) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB1);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB2);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Sce_cue_next)();
            actor->routine++;
        }
        break;
    case 4:
        if (Scene_part == 2) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB4);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Sce_cue_next)();
            actor->routine++;
        }
        break;
    case 6:
        if (Scene_part == 4) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB6);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 7:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
            actor->step = 0;
            actor->timer = 0x3C;
            actor->routine++;
        }
        break;
    case 8:
        turn = ((s32 (*)(s32, s32, s32))Angle_turn_step)(0x834, actor->angle, actor->targetAngle);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->routine++;
        }
    case 9:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x50, 0, 0);
        ((void (*)(void *))func_8010D0B4)(actor);
        if (--actor->timer == 0) {
            ((void (*)(void))Sce_cue_next)();
            actor->routine = 0xA;
        }
        break;
    case 10:
        ((void (*)(void *))Actor_free)(actor);
        break;
    }
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
#undef actor
}

typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 step;
    u8 padA[0x16 - 0xA];
    s16 y;
    u8 pad18[8];
    s32 fixedY;
    u8 pad24[0x64 - 0x24];
    s16 x64;
    u8 pad66[8];
    s16 x6E;
    u8 pad70[8];
    s32 x78;
    u8 pad7C[0xB0 - 0x7C];
    s16 xB0, xB2;
    u8 padB4[0x158 - 0xB4];
    u32 x158;
    /* The initial word store also clears the high half before setting it. */
    union {
        u32 word;
        struct { u16 low, high; } halves;
    } x15C;
} StageActor;

void Obj_model_set(s32, s32);
s32 func_80048E6C(u8 *);
void Obj_anim_set(StageActor *, s32, s32);

void func_8010D020(StageActor *actor) {
    s32 y;

    actor->x64 = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)actor + 3);
    actor->x158 = 0x021A021A;
    actor->x15C.word = 0x21A;
    actor->x15C.halves.high = 0x4210;
    actor->x78 = 0;
    y = func_80048E6C((u8 *)actor);
    actor->y = y;
    actor->fixedY = (u32)y << 16;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    Obj_anim_set(actor, 0, 0);
    actor->step = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D0B4(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA4);
    if ((temp_v1 == 7) || (temp_v1 == 0x17)) {
        Sound_call2(0x10C, arg0 + 0x14);
    }
}

void Actor25_r1_main(u8 *o) {
    Actor25_r1_mode_tbl[o[0x8]]();
}

void Actor25_r1_play(u8 *);
extern u8 D_80117128[];
extern u8 D_80117134[];
extern FixSt03 D_8011CAC8;

// Initialises the actor, records its start position, picks the first step and updates once.
void Actor25_r1_init(u8 *actor) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x348) = 0;
    *(s32 *)(actor + 0x34C) = 0;
    D_8011CAC8 = *(FixSt03 *)(actor + 0x1C);
    *(VecSt03 *)(actor + 0x354) = *(VecSt03 *)(actor + 0x14);
    Vec_move_by_heading(actor + 0x354, &D_8011CAC8, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = D_80117128;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(u8 **)(actor + 0x10) = D_80117134;
    if (actor[3] == 0) {
        actor[8] = 1;
        actor[9] = 0;
    } else {
        actor[8] = 1;
        actor[9] = 5;
    }
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor25_r1_play(actor);
}

extern void (*Actor25_r1_act_tbl[])(AnimActor *);

// Per-frame update: save the previous pose, run the current step, then animate and draw.
void Actor25_r1_play(u8 *arg0) {
    AnimActor *actor = (AnimActor *)arg0;

    ((u8 *)actor)[0xAD] = ((u8 *)actor)[0xAC];
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    Actor25_r1_act_tbl[actor->step](actor);
    if (*(u16 *)((u8 *)actor + 0x348) & 1) {
        if (actor->step == 0) {
            actor->step = 0;
        }
        *(s16 *)((u8 *)actor + 0xA) = 0;
        *(u16 *)((u8 *)actor + 0x348) &= 0xFFFE;
    }
    if (((u8 *)actor)[0xAD] != ((u8 *)actor)[0xAC]) {
        Obj_anim_set(actor, ((u8 *)actor)[0xAC], 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    func_80051B68(actor, 3, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor25_r1_free alone has 144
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

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

void Actor25_r1_free(void) {
    ((void (*)())Actor_free)();
}

// Clears the animation the first time through this step.
void Actor25_r1_act0(u8 *actor) {
    if (actor[0xA] == 0) {
        actor[0xA]++;
        actor[0xAC] = 0;
    }
}


s16 Vec_turn_step(void *, void *, s16, s16);
u8 *Obj_work_get(s32);

#ifndef STAGE_ST03_VEC_H
#define STAGE_ST03_VEC_H
#include "types.h"
typedef struct { s16 x, y, z, pad; } VecSt03;
typedef struct { s32 x, y, z, pad; } FixSt03;
#endif

// Keeps turning towards the object named by the actor's parameter.
void Actor25_r1_act2(u8 *actor) {
    u8 *work = actor + 0x348;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x64) = 0x20;
    case 1:
        *(VecSt03 *)(work + 0xC) = *(VecSt03 *)(Obj_work_get(*(s8 *)(actor + 0xC)) + 0x14);
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + Vec_turn_step(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        break;
    }
}


struct PL_WORK2;
extern struct PL_WORK2 Player_work;
extern s32 Moji_flag;

// Turns to face the player, then talks and returns to idle.
void Actor25_r1_act4(u8 *actor) {
    u8 *work = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x64) = 0x20;
    case 1:
        *(VecSt03 *)(work + 0xC) = *(VecSt03 *)(player + 0x14);
        turn = Vec_turn_step(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (turn != 0) {
            break;
        }
        actor[0xAC] = 0;
        actor[0xA]++;
    case 2:
        if (Moji_flag & 0x200000) {
            actor[0xAC] = 8;
            actor[0xA]++;
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xA]--;
            actor[0xAC] = 0;
        }
        break;
    }
}

// Walks the actor to the position of another object, then raises flag 0x606.
void Actor25_r1_act1(u8 *actor) {
    s32 dx, dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x30;
        *(s16 *)(actor + 0x64) = 0x20;
        *(VecSt03 *)(actor + 0x354) = *(VecSt03 *)(Obj_work_get(*(s8 *)(actor + 0xC)) + 0x14);
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + Vec_turn_step(actor + 0x14, actor + 0x354, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(s8 *)(actor + 0xA6) == 1) {
            Sound_call(0x10d, 0, 0);
        }
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(actor + 0x354);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(actor + 0x358);
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            *(s16 *)(actor + 0x64) = 0;
            actor[0xA]++;
            Sce_flag_on(0x606);
        }
        break;
    case 2:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Three-step wait: start an action, switch to action 8 when Moji flag 0x200000 is up, go back a step when the animation ends. */
void Actor25_r1_act3(void *arg) {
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

extern CameraActor *Player_examine_obj;

// Reacts when the player examines this actor: turns towards them and talks.
void Actor25_r1_act5(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        if ((u8 *)Player_examine_obj == actor) {
            Sce_flag_on(0x604);
            Player_examine_obj = 0;
            actor[0xB] = 0x10;
            actor[0xAC] = 0;
            actor[0xA]++;
            *(s16 *)(actor + 0x64) = (((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) < 0
                ? -((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800)
                : ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800)) >> 3;
            *(s16 *)(actor + 0x44) = 0;
            *(s16 *)(actor + 0x46) = 0;
            *(s16 *)(actor + 0x48) = 0;
        }
        break;
    case 1:
        ((AnimActor *)actor)->rot.y = (*(u16 *)(actor + 0x56)
            + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        if (Moji_flag & 0x200000) {
            actor[0xAC] = 8;
            actor[0xA]++;
        }
        break;
    case 2:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0xA]--;
        }
        break;
    }
}

void Actor26_r1_main(u8 *o) {
    Actor26_r1_mode_tbl[o[0x8]]();
}

void Actor26_r1_play(AnimActor *);
extern u8 D_8011715C[];
extern FixSt03 D_8011CAD8;

// Initialises the actor, records its start position, then runs its first update in step 3.
void Actor26_r1_init(u8 *actor) {
    u8 *work;

    actor[0] |= 2;
    work = actor + 0x348;
    if (actor[3] != 0) {
        Obj_model_set((s32)actor, (s32)(actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x01D701D7;
    *(s32 *)(actor + 0x15C) = 0x1D7;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)work = 0;
    *(s32 *)(work + 4) = 0;
    D_8011CAD8 = *(FixSt03 *)(actor + 0x1C);
    *(VecSt03 *)(work + 0xC) = *(VecSt03 *)(actor + 0x14);
    Vec_move_by_heading(work + 0xC, &D_8011CAD8, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = D_8011715C;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 3;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor26_r1_play((AnimActor *)actor);
}

extern void (*Actor26_r1_act_tbl[])(AnimActor *);

// Per-frame update: save the previous pose, run the current step, then animate and draw.
void Actor26_r1_play(AnimActor *actor) {
    u8 *a = (u8 *)actor;

    a[0xAD] = a[0xAC];
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)(a + 0x15E) = 0x4210;
    *(s16 *)(a + 0x34A) = rand();
    Actor26_r1_act_tbl[actor->step](actor);
    if (*(u16 *)(a + 0x348) & 1) {
        actor->step = 0;
        *(s16 *)(a + 0xA) = 0;
        *(u16 *)(a + 0x348) &= 0xFFFE;
    }
    if (a[0xAD] != a[0xAC]) {
        Obj_anim_set(actor, a[0xAC], 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    func_80051B68(actor, 3, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor26_r1_free alone has 144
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

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

void Actor26_r1_free(void) {
    ((void (*)())Actor_free)();
}

void Actor26_r1_act0(BOSS_WORK *work) {
    if (work->phase == 0) {
        work->phase++;
        work->flags = 0;
    }
}

// Walks the actor to a fixed spot, raises flag 0x606, then talks.
void Actor26_r1_act1(u8 *actor) {
    u8 *work = actor + 0x348;
    s32 dx, dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x3C;
        *(s16 *)(actor + 0x64) = 0x20;
        *(s16 *)(actor + 0x354) = -0xBBB;
        *(s16 *)(actor + 0x356) = -1;
        *(s16 *)(actor + 0x358) = 0x53B;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + Vec_turn_step(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(s8 *)(actor + 0xA6) == 1) {
            Sound_call(0x10C, 0, 0);
        }
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(work + 0xC);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(work + 0x10);
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            *(s16 *)(actor + 0x64) = 0;
            actor[0xA]++;
            Sce_flag_on(0x606);
        }
        break;
    case 2:
        if (Moji_flag & 0x200000) {
            actor[0xA]++;
            actor[0xAC] = 8;
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xA]--;
            actor[0xAC] = 0;
        }
        break;
    }
}

RODATA_FILE(01);
typedef struct { s16 x, y, z, pad; } Vec_8010DE18;

/* Turns the actor to a waypoint, then walks it there. Raises scene flag 0x606 after each part. */
void Actor26_r1_act2(FlyingActor *arg) {
    u8 *actor = (u8 *)arg;
    u8 *work = actor + 0x348;
    s32 dx, dz;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x3C;
        *(s16 *)(actor + 0x64) = 0x20;
        actor[0xA]++;
        *(Vec_8010DE18 *)(work + 0xC) = *(Vec_8010DE18 *)(((u8 *(*)(s32))Obj_work_get)(*(s8 *)(actor + 0xC)) + 0x14);
    case 1:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (*(s8 *)(actor + 0xA6) == 1) {
            ((void (*)(s32, s32, s32))Sound_call)(0x10C, 0, 0);
        }
        if (turn == 0) {
            ((void (*)(s32))Sce_flag_on)(0x606);
            actor[0xA]++;
        }
        break;
    case 2:
        actor[0xA]++;
        *(Vec_8010DE18 *)(work + 0xC) = *(Vec_8010DE18 *)(((u8 *(*)(s32))Obj_work_get)(*(s8 *)(actor + 0xD)) + 0x14);
    case 3:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(s8 *)(actor + 0xA6) == 1) {
            ((void (*)(s32, s32, s32))Sound_call)(0x10C, 0, 0);
        }
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(work + 0xC);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(work + 0x10);
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            *(s16 *)(actor + 0x64) = 0;
            actor[0xA]++;
            ((void (*)(s32))Sce_flag_on)(0x606);
        }
        break;
    case 4:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Three-step wait: start an action, switch to action 8 when Moji flag 0x200000 is up, go back a step when the animation ends. */
void Actor26_r1_act3(void *arg) {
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

extern void (*Actor39_r1_mode_tbl[])(AnimActor *);
void Shadow_queue_obj(AnimActor *, s32, s32, s32);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor39_r1_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor39_r1_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step(actor);
    } else {
        actor->phase++;
    }
}

RODATA_FILE(02);
extern s8 Sce_area_step;
s32 Sce_flag_off();
s32 Camera_shot_end();
s32 Camera_in_move();
void func_80063BC8(void *, s32, s32, s32);
void func_8010E300(u8 *arg0);
s32 func_8010E3A8();

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[2];
    s8 item;
    u8 padD[7];
    s16 pos[4];
} Actor_8010E198;

typedef struct {
    u8 state;
    u8 pad1[0xBC];
    u8 flags;
} Player_8010E198;

/* Run an examined spot: open it, wait for its message, act on the answer, and give control back to the player. */
void Actor39_r1_mode0(void *arg) {
#define actor ((Actor_8010E198 *)arg)
    Player_8010E198 *player = (Player_8010E198 *)&Player_work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))func_8010E300)(actor);
        actor->step++;
        break;
    case 1:
        if (((s32 (*)(void *))func_8010E3A8)(actor) != 0) {
            actor->step++;
        }
        break;
    case 2:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 5, 0, actor->item);
            actor->step++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Camera_shot_end)();
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            if (*(u8 *)&Moji_flag == 0) {
                actor->step++;
                *(s8 *)&Sce_area_step = 0;
                ((void (*)(s32))Sce_flag_off)(0x1FF);
            } else {
                player->flags &= ~0x40;
                actor->step = 0;
            }
            player->state |= 2;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
#undef actor
}

extern M2C_UNK D_8011716C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E300(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_8011716C;
    Obj_anim_set((StageActor *) arg0, 3, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

struct PL_WORK2;
extern struct PL_WORK2 Player_work;
s16 Vec_turn_step(void *, void *, s16, s16);
extern CameraActor *Player_examine_obj;
extern s32 Camera_pitch;
extern CameraTarget D_8011CAE8;
s32 Vec_heading(void *, void *);
void Camera_shot_start(CameraTarget *, s32, s32, s32);

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010E3A8(CameraActor *actor) {
    CameraPlayer *player = (CameraPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = CAMERA_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8011CAE8.x = actor->head.x;
        D_8011CAE8.y = actor->head.y - 0x20;
        D_8011CAE8.z = actor->head.z;
        Camera_shot_start(&D_8011CAE8, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor4E_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor4E_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        Obj_anim_step(actor);
    } else {
        actor->xB++;
    }
}

// Spawns the actor above the floor with a random drift and timer.
void Actor4E_init(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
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
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void func_8010E820(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_8010E820(actor);
}

/* Track the target point: wait until out of range, then turn until reached. */
void Actor4E_mode3(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *target = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((PathPoint *)pos, (PathPoint *)target) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, target, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_8010E8FC((BOSS_WORK *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_8010E820((SpinningActor *)work);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor4E_free alone has 144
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

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

void Actor4E_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* Moves the actor forward and keeps it between 0x64 and 0x190 above the
   ground, with a little random jitter. */
void func_8010E820(SpinningActor *arg) {
    extern u16 D_80117188[];
#define actor ((Actor_8010E820 *)arg)
    s16 ground;
    u16 jitter;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))func_80048DAC)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))func_80048E6C)(actor);
    jitter = D_80117188[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + jitter;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + jitter;
            actor->rise = 0x10;
        } else {
            actor->y += jitter;
        }
    }
}
#undef actor

void func_8010E8FC(BOSS_WORK *work) {
    work->wobble = (rand() & 0x7F) | 1;
    work->pitch = (rand() & 0xF) + 8;
    work->targetPitch = (rand() & 0xF) - 8;
}

extern s32 (*Actor62_mode_tbl[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void Actor62_main(AnimActor *actor) {
    u8 *st;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    M2C_FIELD(actor, u8 *, 0xAD) = M2C_FIELD(actor, u8 *, 0xAC);
    Actor62_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (M2C_FIELD(actor, u8 *, 0xB) != 0) {
        Obj_anim_step((void *)actor);
    } else {
        M2C_FIELD(actor, u8 *, 0xB)++;
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x30, 0x200, 0);
    }
    if (actor->routine != 7) {
        func_80051B68((void *)actor, 2, -1, 0);
    }
    if (actor->routine == 1) {
        M2C_FIELD(st, AnimVector *, 0x14) = actor->pos;
        M2C_FIELD(st, u16 *, 0x16) -= 0x1E;
    }
    M2C_FIELD(st, s32 *, 0xC) = 0;
}

extern u8 D_801171B8[];
extern u8 D_801171C4[];
extern u16 D_801171D0[];
typedef struct { u8 b[8]; } Bytes8_8010EAB4;

/* Initialises the actor and picks its starting routine from its kind. */
void Actor62_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x15C) = D_801171D0[*(s8 *)(actor + 0xE)];
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(void **)(actor + 0x78) = D_801171C4;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(Bytes8_8010EAB4 *)(actor + 0x36C) = *(Bytes8_8010EAB4 *)(actor + 0x14);
    *(void **)(actor + 0x10) = D_801171B8;
    *(s32 *)(actor + 0x350) = 0x7FFFFFFF;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    actor[8] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x348) = 0;
    *(s32 *)(actor + 0x354) = 0;
    *(s32 *)(actor + 0x358) = 0;
    switch (actor[3]) {
    case 0:
    default:
        Obj_anim_set((StageActor *)actor, 1, 0);
        actor[8] = 1;
        break;
    case 1:
        Obj_anim_set((StageActor *)actor, 3, 0);
        actor[8] = 3;
        break;
    case 2:
        Obj_anim_set((StageActor *)actor, 2, 0);
        actor[8] = 7;
        actor[0] &= 0xFD;
        break;
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor62_free alone has 144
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

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

void Actor62_free(void) {
    ((void (*)())Actor_free)();
}

RODATA_FILE(03);
u32 Obj_distance(struct PL_WORK2 *, StageActor *);
s32 Vec_distance(PathPoint *from, PathPoint *to);
void func_8010F6B8(u8 *work, s32 flags);
s32 func_8010F734(CameraActor *actor);
void func_8010F7EC(u8 *actor, s32 flags);
void func_8010F878(BOSS_WORK *work, s32 enable);
s32 func_8010F8E8(StageActor *arg0);
void Sce_karma_add(s32);
s16 Angle_turn_step(s16, s16, s16);

typedef struct {
    u16 flags;
    s16 heading;
    s16 timer;
    s16 pad6;
    u32 distance;
    s32 hit;
    u8 pad10[0x24 - 0x10];
    s16 target[4];
} Walk_8010EC54;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[3];
    u8 reach;
    u8 padE[6];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    s16 turn;
    u8 pad68[0xA7 - 0x68];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Walk_8010EC54 walk;
} Actor_8010EC54;

/* The walking-about routine of an enemy that patrols.
   A hit with bit 0x20000000 or a sighting ends it (routines 6 and 4).
   Stage 0 and 1: walk, faster when the player is nearer than 300, turning by
   `turn` each frame; when the home point is farther than `reach`, go to stage
   10. Every so often stop for a while (stages 2 and 3).
   Stage 10, 11, 15: turn to the home point, walk towards it for a time.
   Stage 20: turn to the heading kept in `walk`, then walk again.
   The countdown at the end of stages 3 and 15 is written out twice, as the
   original has it: the compiler folds the two copies into the later one,
   which is why the code of stage 3 sits after that of stage 15. One copy
   shared through a fall from 15 into 3 gives a different order of two
   instructions in stage 15, and a third copy in stage 2 moves `walk` to
   another register. */
void Actor62_play(Actor_8010EC54 *actor) {
    Walk_8010EC54 *walk = &actor->walk;
    s32 floor;
    s8 reach;
    s16 turn;

    if (actor->walk.hit & 0x20000000) {
        Sce_karma_add(2);
        actor->routine = 6;
        actor->stage = 0;
        return;
    }
    if (func_8010F734((CameraActor *)actor) != 0) {
        actor->routine = 4;
        actor->stage = 0;
        return;
    }
    actor->walk.distance = Obj_distance(&Player_work, (StageActor *)actor);
    switch (actor->stage) {
    case 0:
        walk->timer = rand() & 0xFF;
        actor->stage++;
    case 1:
        if ((u8)func_8010F8E8((StageActor *)actor) == 0) {
            break;
        }
        if (walk->distance < 0x12C) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                Obj_anim_set((StageActor *)actor, 2, 0);
            }
        } else {
            actor->speed = 0x40;
            if (actor->action != 1) {
                Obj_anim_set((StageActor *)actor, 1, 0);
            }
        }
        Obj_move_by_heading((FlyingActor *)actor, actor->speed, 0, 0);
        floor = func_8004B414((FlyingActor *)actor);
        func_8010F7EC((u8 *)actor, floor);
        reach = actor->reach;
        if (reach != 0 && reach < Vec_distance((PathPoint *)actor->pos, (PathPoint *)walk->target) >> 7) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                Obj_anim_set((StageActor *)actor, 2, 0);
            }
            walk->timer = (s8)actor->reach << 2;
            actor->stage = 0xA;
            break;
        }
        func_8010F6B8((u8 *)actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        func_8010F878((BOSS_WORK *)actor, floor);
        if (actor->rise != 0) {
            break;
        }
        if (walk->timer == 0) {
            actor->stage++;
            walk->timer = (rand() & 0x1F) + 1;
        } else {
            walk->timer--;
        }
        break;
    case 2:
        if (actor->animEnd < 0) {
            Obj_anim_set((StageActor *)actor, 0, 0);
            actor->speed = 0;
            actor->rise = 0;
            actor->stage++;
        }
    case 3:
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 10:
        turn = Vec_turn_step(actor->pos, walk->target, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage++;
        }
        break;
    case 11:
        if ((u8)func_8010F8E8((StageActor *)actor) == 0) {
            break;
        }
    case 15:
        Obj_move_by_heading((FlyingActor *)actor, actor->speed, 0, 0);
        func_8010F7EC((u8 *)actor, func_8004B414((FlyingActor *)actor));
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 20:
        turn = Angle_turn_step(walk->heading, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage = 1;
        }
        break;
    }
}

/* Phase-based update: waits for the player's score, then advances the step or resets the actor. */
u32 Obj_distance(struct PL_WORK2 *, StageActor *);

void Actor62_mode3(StageActor *arg0) {
    u32 result;
    s32 step;

    result = Obj_distance(&Player_work, arg0);
    step = arg0->step;
    *(u32 *)((u8 *)arg0 + 0x350) = result;
    switch (step) {
    case 0:
        if (result < 0x12C) {
            Obj_anim_set(arg0, 4, 0);
            arg0->padA[1] = 0;
            arg0->step = arg0->step + 1;
        }
        break;
    case 1:
        if ((s8)arg0->pad7C[0x2B] < 0) {
            Obj_anim_set(arg0, 0, 0);
            arg0->pad1[7] = 1;
            arg0->step = 0;
            arg0->padA[1] = 0;
        }
        break;
    }
}

s32 Camera_in_move();
s32 MojiTaskExec2(s32, s32);
extern s8 Game_stage_no;
s32 Camera_shot_end();

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA;
    u8 count;
    s8 message;
    u8 padD[0x56 - 0xD];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
} Actor_8010F060;

typedef struct {
    u8 flags;
    u8 pad1[0xBC];
    u8 hold;
} Player_8010F060;

/* Runs a talking character's conversation: stop the walk, open the message,
   wait for it to close, then give control back to the player. Step 20 is the
   ending used when the message asked for the special exit; it sets scenario
   flag 0x238 and removes the character. */
void Actor62_mode4(Actor_8010F060 *actor) {
    s16 turn = 0;
    Player_8010F060 *player = (Player_8010F060 *)&Player_work;

    switch (actor->step) {
    case 0:
        if (actor->action != 3) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->count = 0;
            actor->step++;
        }
    case 1:
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, actor->message);
            actor->step++;
        }
        break;
    case 2:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            break;
        }
        if (*(s8 *)&Game_stage_no == 0x12 && actor->message == 0 && !(*(s32 *)&Moji_flag & 0xFF)) {
            actor->step = 0x14;
        } else {
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            player->flags |= 2;
            if (actor->action != 3) {
                actor->state = 1;
                actor->step = 0;
            }
        }
        break;
    case 20:
        actor->flags &= ~2;
        actor->step++;
        break;
    case 3:
    case 21:
        ((void (*)(void))Camera_shot_end)();
        actor->step++;
        break;
    case 22:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            ((void (*)(s32))Sce_flag_on)(0x238);
            player->flags |= 2;
            ((void (*)(void *))Actor_free)(actor);
        }
        break;
    }
}

void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

extern u16 Player_heading;
void func_8004AC8C();

typedef struct { s16 x, y, z, pad; } Vec16_8010F248;
typedef struct { s32 x, y, z, pad; } Vec32_8010F248;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    s16 drag, x1E, x20;
    u8 pad22[2];
    Vec16_8010F248 start;
} Work_8010F248;

typedef struct {
    u8 pad0[8];
    u8 state, routine, padA, xB;
    u8 padC[8];
    Vec16_8010F248 pos;
    Vec32_8010F248 fixed;
    Vec16_8010F248 prevPos;
    Vec32_8010F248 prevFixed;
    s16 speed, rise, x48;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F248 work;
} Actor_8010F248;

#define SET_ACTION_8010F248(a, n, f) ((void (*)(void *, s32, s32))Obj_anim_set)(a, n, f)

/* Thrown clear of the player: routine 0 sets the speeds, the drag and the
   player's heading, routine 1 slides it along that heading, slowing by the
   drag each frame, until its animation ends. It is put back where it was
   last frame if it has moved more than 0x1000 from its start, or while
   bit 25 of its flags is set. */
void Actor62_mode6(Actor_8010F248 *actor) {
    Work_8010F248 *work = &actor->work;
    s32 hit;
    s16 speed, drag;

    switch (actor->routine) {
    case 0:
        actor->rise = 0x200;
        actor->speed = 0x200;
        actor->work.drag = 0x18;
        actor->work.x20 = 0;
        actor->work.x1E = 0;
        actor->angle = *(s16 *)&Player_heading;
        SET_ACTION_8010F248(actor, 4, 0);
        actor->xB = 0;
        actor->routine++;
    case 1:
        if (work->flags & 0x2000000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            if (actor->action != 0) {
                SET_ACTION_8010F248(actor, 0, 0);
                actor->xB = 0;
            }
            break;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))func_8004AC8C)(&actor->speed, hit);
        }
        speed = actor->speed;
        drag = work->drag;
        if (__builtin_abs(speed) <= __builtin_abs(drag)) {
            work->drag = 0;
            actor->speed = 0;
        } else if (speed < 0) {
            actor->speed = speed + drag;
        } else {
            actor->speed = speed - drag;
        }
        if (((s32 (*)(void *, void *))Vec_distance)(&actor->pos, &work->start) > 0x1000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        ((void (*)(void *, s32))func_8010F7EC)(actor, hit);
        if (actor->animEnd < 0) {
            SET_ACTION_8010F248(actor, 0, 0);
            actor->x48 = 0;
            actor->rise = 0;
            actor->speed = 0;
            actor->state = 1;
            actor->routine = 0;
            actor->xB = 0;
        }
        break;
    }
}
#undef SET_ACTION_8010F248

typedef struct { s16 x, y, z, pad; } Vec16_8010F474;
typedef struct { s32 x, y, z, pad; } Vec32_8010F474;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[2];
    s32 xC;
    u8 pad10[4];
    Vec16_8010F474 pos;
    Vec32_8010F474 fixed;
    u8 pad2C[0x448 - 0x2C];
    u8 x448;
} Player_8010F474;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x24 - 6];
    Vec16_8010F474 start;
} State_8010F474;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[0xA];
    Vec16_8010F474 pos;
    Vec32_8010F474 fixed;
    Vec16_8010F474 prevPos;
    Vec32_8010F474 prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x348 - 0x58];
    State_8010F474 work;
} Actor_8010F474;

extern s16 Screen_fade_state;
extern s8 Talk_work;
s32 func_80042238(void *);
void func_80042314(void *);
void func_80063BC8(void *, s32, s32, s32);

/* The carried-off scene: something picks the player up and flies away.
   Routine 0 waits until the player can be taken and freezes them, 1 sets the
   player's animation, 2 waits for the message to close and then places this
   actor on the player, 3 counts 180 frames, and 3 and 4 fly it forward until
   the screen has faded, then release the player and set scene flag 0x239. */
void Actor62_mode7(Actor_8010F474 *actor) {
    State_8010F474 *work = &actor->work;
    Player_8010F474 *player = (Player_8010F474 *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (func_80042238(player) != 0) {
            player->state = 3;
            player->routine = 0;
            player->xC = 0;
            actor->routine++;
        }
        break;
    case 1:
        player->x448 = 0x30;
        actor->routine++;
    case 2:
        if (Screen_fade_state == 0) {
            func_80063BC8(&actor->pos, 2, 0, 5);
            actor->speed = 0x200;
            actor->angle = 0xA8C;
            actor->flags |= 2;
            work->timer = 0xB4;
            actor->pos = player->pos;
            actor->prevPos = actor->pos;
            work->start = actor->prevPos;
            actor->fixed = player->fixed;
            actor->prevFixed = actor->fixed;
            actor->pos.y -= 0x32;
            actor->routine++;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            actor->routine++;
        }
    case 4:
        Obj_move_by_heading((FlyingActor *)actor, actor->speed, 0, 0);
        func_8010F7EC((u8 *)actor, func_8004B414((FlyingActor *)actor));
        if (Talk_work == 0) {
            func_80042314(player);
            player->flags |= 2;
            Sce_flag_on(0x239);
            actor->state = 1;
            actor->routine = 0;
        }
        break;
    }
}

/* Pick the actor's turn rate: random when no flags are set, else by flag. */
void func_8010F6B8(u8 *work, s32 flags) {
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

extern CameraTarget D_8011CAF8;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_8010F734;

/* If this actor is waiting for the camera, aims the camera at its head. */
s32 func_8010F734(CameraActor *actor) {
    CameraActor *target = Player_examine_obj;
    PlayerHead_8010F734 *player = (PlayerHead_8010F734 *)&Player_work;

    if (target == actor) {
        ((struct { CameraActor *p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_8010F734 *)&Player_work)->state |= 0x40;
        D_8011CAF8.x = target->head.x;
        D_8011CAF8.y = target->head.y - 0x20;
        D_8011CAF8.z = target->head.z;
        Camera_shot_start(&D_8011CAF8, 0x100, Vec_heading((u8 *)player + 0x14, &target->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

// Applies gravity and snaps the actor to the floor once it lands.
void func_8010F7EC(u8 *actor, s32 flags) {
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

void func_8010F878(BOSS_WORK *work, s32 enable) {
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

/* Hop update: copies the pose, samples the path, then advances the step timer or finishes the hop. */
s32 Obj_aim_bearing_flags(StageActor *, void *, s16 *, void *);
extern u8 Player_aim_point[];

s32 func_8010F8E8(StageActor *arg0) {
    u8 sp10[16];
    s16 sp20[3];
    u8 count;

    if (*(u32 *)((u8 *)arg0 + 0x350) < 0x64) {
        *(ActorVec16 *)((u8 *)arg0 + 0xC4) = *(ActorVec16 *)((u8 *)arg0 + 0x180);
        *(ActorVec16 *)Player_aim_point = *(ActorVec16 *)Player_pos;
        sp20[0] = 2;
        sp20[1] = 9;
        sp20[2] = 4;
        if (!(Obj_aim_bearing_flags(arg0, &Player_work, sp20, sp10) & 0x10)) {
            *(ActorVec16 *)((u8 *)arg0 + 0x14) = *(ActorVec16 *)((u8 *)arg0 + 0x2C);
            *(ActorVec32 *)((u8 *)arg0 + 0x1C) = *(ActorVec32 *)((u8 *)arg0 + 0x34);
            if (*((u8 *)arg0 + 0xAC) != 0) {
                Obj_anim_set(arg0, 0, 0);
                *((u8 *)arg0 + 0xB) = 0;
            } else {
                count = *((u8 *)arg0 + 0xB) + 1;
                *((u8 *)arg0 + 0xB) = count;
                if (count >= 0x3D) {
                    Obj_anim_set(arg0, 1, 0);
                    *((u8 *)arg0 + 0x9) = 0x14;
                    *(s16 *)((u8 *)arg0 + 0x34A) = (*(u16 *)((u8 *)arg0 + 0x56) + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

/* Fades the flash down and moves it. */
void func_8010FA58(u8 *actor) {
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

/* Marks the actor as shown, advances to the next step and runs that step's first update. */
void func_8010FAE4(void *arg) {
    u8 *actor = arg;

    actor[0] |= 2;
    actor[8]++;
    ((void (*)(void *))func_8010FA58)(actor);
}

void func_8010FB18(void) {
    Effect_free();
}

void func_8010FB38(u8 *o) {
    D_801171D8[o[0x8]]();
}

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_8010FB74(u8 *work) {
    s32 unused[1];
    s32 i;
    u8 *part;

    if (++work[0xB] == 8) {
        part = Effect_alloc();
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
                func_8010FB38(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void func_8010FB74(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void Effect00_main(u8 *work) {
    if (work[0x3] == 1) {
        func_8010FB38(work);
    } else if (work[0x8] != 2) {
        func_8010FB74(work);
    } else {
        ((void (*)(void *))Effect_free)(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
u8 *func_8010FD1C(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
    s32 pad[1];
    s32 i;
    u8 *work = Effect_alloc();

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
            func_8010FB74(work);
        }
    }
    return work;
}

void ScaleMatrix(void *, s32 *);
M2C_UNK RotMatrix(void *, void *);
extern void (*Shot0C_mode_tbl[])(AnimActor *);

// Per-frame update: save the pose, run the routine, build the matrix and draw.
void Shot0C_main(AnimActor *actor) {
    s32 scale[4];
    u8 *a = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s32 *)(a + 0xB4) = 0x808080;
    *(s16 *)(a + 0xBE) = rand();
    Shot0C_mode_tbl[actor->routine](actor);
    RotMatrix(a + 0x54, a + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(a + 0x8C, scale);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 0);
    }
    func_80051B68(actor, 1, -1, 0x01000008);
}

void Shot0C_play(u8 *);

// Initialises the actor according to its variant and builds its matrix.
void Shot0C_init(u8 *actor) {
    s32 scale[4];
    u8 arg;

    arg = 0;
    actor[0] |= 6;
    *(AnimVector *)(actor + 0xAC) = *(AnimVector *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    Obj_model_set((s32)actor, (s32)&arg);
    *(s16 *)(actor + 0x6E) = 0x400;
    *(s16 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0x78) = 0;
    switch (actor[3]) {
    case 0:
        actor[8] = 1;
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        break;
    case 1:
        actor[8] = 1;
        actor[9] = 1;
        *(s16 *)(actor + 0xA) = 0;
        break;
    case 2:
        actor[8] = 1;
        actor[9] = 1;
        *(s16 *)(actor + 0xA) = 0;
        break;
    }
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(s32 *)(actor + 0xBC) = 0;
    RotMatrix(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    Shot0C_play(actor);
}

M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *, s32, s32, s32);
extern void (*Shot0C_act_tbl[])(u8 *);

// Runs the current step and handles a pending hit flag.
void Shot0C_play(u8 *actor) {
    u8 *work = actor + 0xBC;

    Shot0C_act_tbl[actor[9]](actor);
    *(AnimVector *)(actor + 0xAC) = *(AnimVector *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 2) {
        Hit_sphere_add(actor + 0x14, 0x30, 0, 0x8000, actor[1], work, 0x0500000A, 0, 0x80);
    }
    *(s32 *)(actor + 0xBC) = 0;
}

void Shot0C_free(void) {
    Shot_free();
}

void Vec_fixed_to_short(void *, void *);
extern u8 D_80117200[];

// Bobs the actor up and down, reversing its vertical speed periodically.
void Shot0C_act0(u8 *actor) {
    u8 *work = actor + 0xBC;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        *(s16 *)(actor + 0xC0) = 0x40;
        *(s16 *)(actor + 0x46) = -0x40;
        *(s16 *)(actor + 0x4E) = 1;
        *(s16 *)(actor + 0xC2) = 0;
    case 1:
        if (*(s16 *)(actor + 0x46) != 0) {
            *(s16 *)(actor + 0x46) += *(s16 *)(actor + 0x4E);
            *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
            Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
            break;
        }
        actor[0xA]++;
        *(s16 *)(work + 4) = 0;
    case 2:
        if (--*(s16 *)(work + 4) < 0) {
            *(s16 *)(work + 6) = (*(u16 *)(work + 6) + 1) & 3;
            *(s16 *)(actor + 0x4E) = (s8)D_80117200[*(s16 *)(work + 6)];
            *(s16 *)(work + 4) = 0x1F;
        }
        *(s16 *)(actor + 0x46) += *(s16 *)(actor + 0x4E);
        *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        break;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void Shot0C_act1(void) {
}

#include "stage_st03_waypoint.h"

extern WaypointSt03 D_80117204[];

// Steers toward the waypoint picked by the actor's parameter until within its radius.
void Shot0C_act2(u8 *actor) {
    s32 dx, dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        *(s16 *)(actor + 0x44) = D_80117204[*(s8 *)(actor + 0xD)].speed;
        *(s16 *)(actor + 0xCA) = D_80117204[*(s8 *)(actor + 0xC)].x;
        *(s16 *)(actor + 0xCC) = D_80117204[*(s8 *)(actor + 0xC)].y;
        *(s16 *)(actor + 0xCE) = D_80117204[*(s8 *)(actor + 0xC)].z;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56)
            + ((s16 (*)(void *, void *, s16, s32))Vec_turn_step)(actor + 0x14, actor + 0xCA, *(s16 *)(actor + 0x56), D_80117204[*(s8 *)(actor + 0xC)].turnRate)) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(actor + 0xCA);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(actor + 0xCE);
        if (dx * dx + dz * dz < D_80117204[*(s8 *)(actor + 0xC)].radius) {
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

// Launches the actor upward with a sound, then lets it fly for a fixed time.
void Shot0C_act3(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        *(s16 *)(actor + 0xC0) = 0x82;
        *(s16 *)(actor + 0x46) = -0x10;
        *(s16 *)(actor + 0x4E) = -4;
        Sound_call(0x156, 0, 0);
    case 1:
        *(s16 *)(actor + 0x46) += *(s16 *)(actor + 0x4E);
        *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        if (--*(s16 *)(actor + 0xC0) < 0) {
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

#include "stage_st03_pose.h"
extern void (*Shot0E_mode_tbl[])(u8 *);
void RotMatrixYXZ(void *, void *);

/* Saves the pose, runs the current routine and rebuilds the scaled matrix. */
void Shot0E_main(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0x2C) = *(St03Vec *)(actor + 0x14);
    *(St03Fix *)(actor + 0x34) = *(St03Fix *)(actor + 0x1C);
    *(St03Vec *)(actor + 0x5C) = *(St03Vec *)(actor + 0x54);
    *(s16 *)(actor + 0xBE) = rand();
    Shot0E_mode_tbl[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68(actor, 1, -1, 0x1000008);
}

extern u8 D_80117268[];

/* Initialises the small hazard object. */
void Shot0E_init(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 4;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_80117268;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern void (*Shot0E_act_tbl[])(u8 *);

/* Runs the current step and records the position, restarting when flagged. */
void Shot0E_play(u8 *actor) {
    if (Sce_flag_test(4)) {
        actor[0] |= 2;
    }
    Shot0E_act_tbl[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

void Shot0E_free(void) {
    Shot_free();
}

/* Holds still for thirty frames, then raises the done flag. */
void Shot0E_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0xBC);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0xC0) = 0x1E;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

void *Effect_alloc();

typedef struct { s16 x, y, z, pad; } Vec16_801107FC;
typedef struct { s32 x, y, z, pad; } Vec32_801107FC;
typedef struct { s16 x, z, width, depth; } Area_801107FC;

typedef struct {
    u16 flags;
    u16 kind;
    s16 timer;
    u8 pad6[2];
    s16 index;
} Work_801107FC;

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 stage;
    u8 padB[4];
    u8 options;
    u8 pad10[4];
    Vec16_801107FC pos;
    Vec32_801107FC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 step;
    u8 pad4E[6];
    s16 tilt;
    s16 angle;
    s16 bank;
    u8 pad5A[0xBC - 0x5A];
    Work_801107FC work;
} Actor_801107FC;

typedef struct {
    u8 active;
    u8 pad1;
    u8 kind;
    u8 mode;
    u8 pad4[0x18];
    s16 x, y, z;
} Puff_801107FC;

/* Flies along a list of areas (one of two lists, by option 0x40), turning
   toward each in turn, slowing near it and stopping at the last one. Every
   fourth frame it leaves four puffs of smoke behind. */
void Shot0E_act1(void *arg) {
    extern Area_801107FC D_80117274[];
    extern Area_801107FC D_801172A4[];
    extern Vec16_801107FC D_801172CC[][4];
    extern Vec32_801107FC D_8011CB08;
    extern Vec16_801107FC D_8011CB18;
    extern Vec16_801107FC D_8011CB20;
    extern u8 D_8011CB28;
    Actor_801107FC *actor = arg;
    Work_801107FC *work = &actor->work;
    Area_801107FC *area;
    Puff_801107FC *puff;
    s32 turn;
    u32 dx;
    u32 dz;
    s16 i;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        work->timer = 0x1E;
        actor->flags |= 2;
        if (actor->options & 0x40) {
            actor->speedX = 0;
            D_8011CB28 = 4;
        } else {
            actor->speedX = 0x240;
            D_8011CB28 = 5;
        }
        actor->step = 0x16;
        actor->speedZ = 0;
        work->index = 1;
    case 1:
        if (actor->options & 0x40) {
            area = &D_801172A4[work->index];
        } else {
            area = &D_80117274[work->index];
        }
        D_8011CB18.x = area->x;
        D_8011CB18.y = 0;
        D_8011CB18.z = area->z;
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &D_8011CB18, actor->angle, 0x20);
        actor->speedZ = turn * 4;
        actor->bank = (u16)(turn * 8) >> 4;
        actor->angle = (actor->angle + turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, 0, actor->speedZ);
        dx = actor->pos.x - (area->x - (area->width >> 1));
        dz = actor->pos.z - (area->z - (area->depth >> 1));
        if (dx < area->width && dz < area->depth) {
            if (work->index == D_8011CB28) {
                work->flags |= 1;
                actor->speedX = 0;
                actor->speedY = 0;
                actor->speedZ = 0;
                actor->tilt = 0;
                actor->bank = 0;
            }
            work->index++;
        }
        D_8011CB18.x -= actor->pos.x;
        D_8011CB18.z -= actor->pos.z;
        if (D_8011CB18.x * D_8011CB18.x + D_8011CB18.z * D_8011CB18.z > 0x4000) {
            if (actor->speedX < 0x320) {
                actor->speedX += actor->step;
            }
        } else if (actor->speedX > 0x160) {
            actor->speedX -= actor->step;
        }
        break;
    }
    if ((*(u16 *)0x1F800002 & 3) == 0) {
        for (i = 0; i < 4; i++) {
            puff = ((void *(*)(void))Effect_alloc)();
            if (puff == NULL) {
                break;
            }
            puff->active = 1;
            puff->kind = 0x83;
            puff->mode = 1;
            D_8011CB20 = actor->pos;
            D_8011CB08 = actor->fixed;
            n = i * 8 + (work->kind & 3) * 32;
            ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&D_8011CB20, &D_8011CB08, actor->angle, (*(Vec16_801107FC *)(n + (u8 *)D_801172CC)).x, (*(Vec16_801107FC *)(n + (u8 *)D_801172CC)).y, (*(Vec16_801107FC *)(n + (u8 *)D_801172CC)).z);
            puff->x = D_8011CB20.x;
            puff->y = D_8011CB20.y;
            puff->z = D_8011CB20.z;
        }
    }
}

void Shot11_main(u8 *o) {
    D_8011734C[o[0x3]]();
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_80117354[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void func_80051B68(void *, s32, s32, s32);

void func_80110C28(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80117354[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x01000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj((AnimActor *)actor, 0x104, 0x200, 1);
    }
}

extern u8 D_801173FC[];
extern u8 D_80117408[];
void func_80110E88(u8 *actor);

typedef struct { u8 b[8]; } Bytes8_80110D70;

static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_801173FC;
    *(void **)(p + 0x10) = D_80117408;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_80110E88(p);
}

/* Resets the actor's motion, builds its scaled matrix and starts the fade. */
void func_80110D70(u8 *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)(actor + 0xAC) = *(Bytes8_80110D70 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x4C) = 2;
    Obj_model_set((s32)actor, 0);
    actor[0xEC] = 1;
    *(s16 *)(actor + 0xEA) = 0x140;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 D_800B521E;
extern u16 D_800B5260;
extern void (*D_80117364[])();
extern u8 D_801173F8[];
s32 MojiTaskExec2(s32, s32);
s32 func_80042238(void *);

/* Runs the current routine of the actor, then its messages: a warning when the
   player's life is under half, a hint each time the player's flag byte goes
   negative, and the parting message when the player lets go of the actor. */
void func_80110E88(u8 *actor) {
    u8 *work = actor + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(actor + 0xC) != 0) {
        return;
    }
    func_80111ABC(actor);
    D_80117364[actor[9]](actor);
    if (actor[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        actor[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, D_801173F8[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == actor) {
        player->held = 0;
        if (!(Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            func_80042238(player);
            MojiTaskExec2(0, 0x13);
            actor[8] = 3;
            actor[9] = 0;
        }
    }
}

void func_80111050(void) {
    Shot_free();
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_pos_from_list;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern s8 Area_change_fade_in;
extern u8 Area_change_fade_out;
extern u8 Game_exit_stage_no, Game_exit_area_no;
s32 Screen_fade_start();

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_80111070;

/* While no message is on screen: starts the fade, sets up the camera move,
   and closes the scene when the move has finished. */
void func_80111070(void *arg) {
#define actor ((Actor_80111070 *)arg)

    if (*(s32 *)&Moji_flag & 0x08000000) {
        return;
    }
    if (actor->step == 0) {
        ((void (*)(s32))Screen_fade_start)(0xA);
        actor->step++;
    } else if (actor->step == 1) {
        *(s8 *)&Area_change_state = 1;
        *(s8 *)&Area_change_stage_no = 3;
        *(s8 *)&Area_change_area_no = 1;
        *(s8 *)&Area_change_pos_from_list = 0;
        *(s16 *)&Area_change_pos = -0xCA0;
        *(s16 *)&Area_change_pos_y = -1;
        *(s16 *)&Area_change_pos_z = 0x600;
        *(s16 *)&Area_change_heading = 0xC00;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(s8 *)&Area_change_fade_in = 2;
        *(s8 *)&Game_exit_stage_no = 3;
        *(s8 *)&Game_exit_area_no = 1;
        actor->step++;
    } else if (*(s8 *)&Area_change_state == 2 && *(s16 *)&Screen_fade_state == 0) {
        *(s8 *)&Area_change_state += 1;
        ((void (*)(void *))func_80042314)(&Player_work);
    }
}
#undef actor

extern PathPoint D_80117388[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_801111A4(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &D_80117388[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&D_80117388[actor->pathIndex - 1], &D_80117388[actor->pathIndex]);
}

/* Fly along the path; at each point choose the next heading. */
void func_8011121C(FlyingActor *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = actor->speedX;
    if (speed != M2C_FIELD(actor, s16 *, 0xEA)) {
        actor->speedX = speed + M2C_FIELD(actor, u16 *, 0x4C);
    }
    Obj_move_by_heading(actor, actor->speedX, 0, 0);
    func_80111A50((BOSS_WORK *) actor);
    M2C_FIELD(actor, s32 *, 0xE0) = M2C_FIELD(actor, s32 *, 0xDC);
    dist = Vec_distance((PathPoint *) &actor->x, &D_80117388[M2C_FIELD(actor, u8 *, 0xEC)]);
    M2C_FIELD(actor, s32 *, 0xDC) = dist;
    if (M2C_FIELD(actor, s32 *, 0xE0) < dist) {
        if (++M2C_FIELD(actor, u8 *, 0xEC) == 0xD) {
            actor->pad0[9] = 3;
            M2C_FIELD(actor, u16 *, 0x4C) = 0x200;
            Sound_call2(0x180, &actor->x);
        } else {
            actor->pad0[9] = 2;
            angle = Vec_heading(&actor->x, &D_80117388[M2C_FIELD(actor, u8 *, 0xEC)]) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE4) = angle;
            diff = __builtin_abs(M2C_FIELD(actor, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE6) = diff;
            if (diff >= 0x800) {
                M2C_FIELD(actor, s16 *, 0xE6) = 0x1000 - diff;
            }
            M2C_FIELD(actor, s16 *, 0xE8) = M2C_FIELD(actor, s16 *, 0xE6) / 2;
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    s16 heading;
    s16 limit, reach;
    u8 pad1E[2];
    u8 point;
} Patrol_80109974;

typedef struct {
    u8 pad0[9];
    u8 stage;
    u8 padA[0xA];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 angle;
    u8 pad58[0xCC - 0x58];
    Patrol_80109974 patrol;
} Actor_80109974;

#define ABS_80109974(x) __builtin_abs(x)
#define ARRIVE_80109974() \
    actor->angle = actor->patrol.heading; \
    actor->stage = 3; \
    func_80111524(actor)

/* Turns the actor towards the heading of its patrol, 20 units a frame and
   the short way round, and calls func_80111524 when it gets there. Then it
   speeds up or slows down and moves, and takes the heading to the next
   patrol point.
   The arrival is written out in each of the four arms, as the original has
   it. The frame has 40 spare bytes with no local to account for them: this
   compiler sets them aside by itself here. */
void func_8011137C(Actor_80109974 *actor) {
    Patrol_80109974 *patrol = &actor->patrol;

    if (ABS_80109974(actor->angle - actor->patrol.heading) >= 0x800) {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        }
    } else {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        }
    }
    if (patrol->limit > patrol->reach) {
        actor->speed -= actor->accel;
    } else {
        actor->speed += actor->accel;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    func_80111A50(actor);
    patrol->heading = Vec_heading(actor->pos, &D_80117388[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

RODATA_FILE(04);
extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80111524;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80111524 script;
} ScriptedActor_80111524;

#define TALKING_80111524 (Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80111524(bit) \
    if (!(script->blocked & (bit))) { \
        actor->stage++; \
    } else { \
        if (script->warned == 0) { \
            Sound_call2(0x17D, (void *)&actor->pos); \
            script->warned = 1; \
        } \
        actor->speed = 0; \
    } \
    if (actor->stage != 0) { \
        actor->step = 0; \
        if (actor->speed == 0) { \
            Sound_call2(0x17C, (void *)&actor->pos); \
        } \
        script->warned = 0; \
        func_801111A4((void *)actor); \
        actor->stage = 0

/* Drives an actor along its scripted path: `pathIndex` is the point it is
   heading for and `stage` counts the steps taken at that point. At some points
   it talks first, at some it waits while the way is blocked, and at the last
   one it slows to a stop and hands over to the next routine.
   The three waits are the same statements written out three times, as the
   original has them: the compiler folds the first two together by itself, and
   it can not fold the third, which has one more call at the end. */
void func_80111524(ScriptedActor_80111524 *actor) {
    PathScript_80111524 *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80111524) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80111524) {
                actor->stage++;
                Cd_xa_seek(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80111524) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                func_801111A4((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80111524(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80111524(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80111524(8);
            Cd_xa_seek(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80111524) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    Vec_distance(&D_80117388[script->pathIndex - 1], &D_80117388[script->pathIndex + 1]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80111524) {
                actor->step = 4;
                Sound_call2(0x17B, (void *)&actor->pos);
                actor->stage++;
            }
        } else if (script->wait != 0) {
            script->wait--;
        } else {
            actor->step = 1;
            actor->slowdown = 0xF;
            Sound_call2(0x17E, (void *)&actor->pos);
            actor->stage = 0;
        }
        break;
    case 13:
        if (actor->speed > 0) {
            Obj_move_by_heading((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            Game_exit_stage_no = 0xC;
            Game_exit_area_no = 0;
        }
        break;
    default:
        actor->step = 0;
        func_801111A4((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 D_80117390[][8];

/* Speed up along the path and move on when the next point is close. */
void func_80111930(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    Vec_move_by_heading(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    func_80111A50((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_80117390[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_80117390[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

void func_80111A50(BOSS_WORK *work) {
    void *obj = func_80049C24();

    if (obj != 0) {
        Map_hit_life_get(work);
        Map_break_hit(obj, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111ABC(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_80117378[])();

void func_80111B64(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80117378[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj((AnimActor *)actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Stops the actor where it is and picks its next routine. */
void func_80111CAC(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(void **)(actor + 0x78) = D_801173FC;
    *(void **)(actor + 0x10) = D_80117408;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

/* Mode 0x1B update: handles the actor that owns the camera link and the Moji flag state. */
extern u16 Player_heading;
extern s8 Game_stage_no;
extern s8 D_800C1B91;
extern s32 Moji_flag;
void func_80063BC8(void *, s32, s32, s32);

void func_80111D64(u8 *actor) {
    s32 flag;
    s32 diff;

    if (Game_stage_no == 0x1B) {
        if (actor[0xA] == 0) {
            if ((void *)Player_examine_obj == actor) {
                Player_examine_obj = NULL;
                diff = ((Player_heading & 0xFFF) - (*(u16 *)(actor + 0x56) & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(Moji_flag & 0x08000000)) {
                    func_80063BC8(&Player_work, 0, 0, 0xD2);
                    actor[0xA] = 1;
                }
            }
        } else {
            flag = Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    actor[0xA] = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor[0xA] = 0;
                }
            }
        }
    } else {
        if ((void *)Player_examine_obj == actor) {
            Player_examine_obj = NULL;
            diff = ((Player_heading & 0xFFF) - (*(u16 *)(actor + 0x56) & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

extern s8 Talk_work;
/* Wait for the player to touch this actor, then show its message. */
void func_80111EBC(u8 *actor) {
    u8 *player = (u8 *) &Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

void func_80111F78(void) {
    Shot_free();
}

extern void (*Shot15_mode_tbl[])(AnimActor *);

// Per-frame update: save the pose, run the routine, build the matrix and draw.
void Shot15_main(AnimActor *actor) {
    s32 scale[4];
    u8 *a = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)(a + 0xBE) = rand();
    Shot15_mode_tbl[actor->routine](actor);
    RotMatrixYXZ(a + 0x54, a + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(a + 0x8C, scale);
    if (actor->flags & 1) {
        ((void (*)(void *, s32, s32))func_80051B68)(actor, 1, -1);
    }
}

void Shot15_play(u8 *);
extern u8 D_80117424[];
extern u8 D_80117430[];

// Initialises the actor's matrix and state, then runs its first update.
void Shot15_init(u8 *actor) {
    s32 scale[4];

    *(AnimVector *)(actor + 0xAC) = *(AnimVector *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_80117424;
    *(u8 **)(actor + 0x10) = D_80117430;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
    Shot15_play(actor);
}

extern void (*Shot15_act_tbl[])(u8 *);

/* Runs the current step and records the position, restarting when flagged. */
void Shot15_play(u8 *actor) {
    Shot15_act_tbl[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

void Shot15_free(void) {
    Shot_free();
}

// Shows this object's message when the player examines it, then waits for it to close.
void Shot15_act0(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        *(s16 *)(actor + 0xC0) = 0;
        *(s32 *)(actor + 0x44) = 0;
        *(s32 *)(actor + 0x48) = 0;
    case 1:
        if (*(u8 **)(player + 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, *(s8 *)(actor + 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            actor[0xA]--;
        }
        break;
    }
}

s32 Sight_probe_check(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80112300(s32 arg0) {
    return Sight_probe_check(arg0 + 0xCC, arg0) != 0;
}

s32 Sight_probe_check(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80112324(s32 arg0) {
    return Sight_probe_check(arg0 + 0xCC, arg0) == 0;
}

void Sight_probe_init(void *, s32, s32);
extern u8 D_8011743C[];
/* Set up the hovering actor and measure its height above the floor. */
void Shot1A_init(u8 *actor) {
    u8 *part = actor + 0xCC;
    s32 ground;

    actor[0] |= 6;
    Obj_model_set((s32) actor, 0);
    *(u8 **) (actor + 0x78) = D_8011743C;
    actor[0x74] = 1;
    actor[0xC] = 0;
    *(s16 *) (actor + 0x44) = 0;
    *(s16 *) (actor + 0x56) = rand() & 0xFFF;
    *(s32 *) (actor + 0xB4) = 0x808080;
    *(s32 *) (actor + 0xE4) = 0x02000000;
    Sight_probe_init(part, 1, -0x60);
    *(s32 *) (actor + 0xEC) = 0;
    *(s32 *) (actor + 0xE8) = 0;
    *(s16 *) (actor + 0xDC) = rand() & 0xFFF;
    ground = func_80048E6C(actor);
    *(s16 *) (actor + 0xDE) = ground;
    if ((s16) ground - 0x82 < *(s16 *) (actor + 0x16)) {
        *(s16 *) (actor + 0x16) = ground - 0x82;
        *(s16 *) (actor + 0xE0) = 0x82;
    } else {
        *(s16 *) (actor + 0xE0) = *(s16 *) (actor + 0x16) - ground;
    }
    *(s16 *) (part + 0x16) = -0x82;
    actor[8]++;
}

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);

/* Slow to a stop while bobbing and turning, keeping level with the ground. */
void Shot1A_act0(u8 *work) {
    u8 *st = work + 0xCC;
    s16 floor;
    s16 diff;

    if (func_80112300((s32)work) != 0) {
        work[9] = 1;
        M2C_FIELD(work, s16 *, 0x46) = 0;
        M2C_FIELD(work, u16 *, 0x66) = M2C_FIELD(work, u16 *, 0x56);
    }
    M2C_FIELD(work, s16 *, 0xDC) += 0x22;
    M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(work, s16 *, 0xDE) + M2C_FIELD(work, s16 *, 0xE0)) << 16) + rsin(M2C_FIELD(work, s16 *, 0xDC)) * 0x190;
    M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + 0x14) & 0xFFF;
    M2C_FIELD(work, s16 *, 0x44) -= 5;
    if (M2C_FIELD(work, s16 *, 0x44) < 0) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    Vec_move_by_heading(work + 0x14, work + 0x1C, M2C_FIELD(work, s16 *, 0x66), M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (func_8004B414((void *)work) == 0) {
        floor = func_80048E6C(work);
        diff = floor - M2C_FIELD(work, u16 *, 0xDE);
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                M2C_FIELD(st, u16 *, 0x12) += 10;
            } else {
                M2C_FIELD(st, u16 *, 0x12) -= 10;
            }
        } else {
            M2C_FIELD(st, u16 *, 0x12) = floor;
        }
        M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(st, s16 *, 0x12) + M2C_FIELD(st, s16 *, 0x14)) << 16) + rsin(M2C_FIELD(st, s16 *, 0x10)) * 0x190;
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
    }
}

void func_8004AE88();

typedef struct { s16 x, y, z, pad; } Vec16_801125F8;
typedef struct { s32 x, y, z, pad; } Vec32_801125F8;

typedef struct {
    u8 pad0[0x14];
    Vec16_801125F8 pos;
    Vec32_801125F8 fixed;
} Player_801125F8;

typedef struct {
    u8 pad0[0x10];
    s16 phase, base, rise, top;
} Work_801125F8;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_801125F8 pos;
    Vec32_801125F8 fixed;
    u8 pad2C[0x18];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0xE];
    s16 heading;
    u8 pad68[0xCC - 0x68];
    Work_801125F8 work;
} Actor_801125F8;

#define ABS_801125F8(x) ((x) < 0 ? -(x) : (x))

/* A flyer that follows the player. It bobs on a sine wave, climbs or sinks
   toward the player's height, turns toward the player a little each frame
   and speeds up to 160. Its height above the ground follows the ground in
   steps of at most 10, and it turns away from walls.
   `here` is filled in and never read, as in the original. The step is held
   in a variable and the limit test reads `rise > top`, in that order: both
   set which register each value lands in. */
void Shot1A_act1(Actor_801125F8 *actor) {
    Vec16_801125F8 here;
    s32 unused[4];
    Work_801125F8 *work = &actor->work;
    Player_801125F8 *player = (Player_801125F8 *)&Player_work;
    Vec16_801125F8 *pos;
    s32 hit;
    s32 step;
    s16 ground, d;

    if (((s32 (*)(void *))func_80112324)(actor) != 0) {
        actor->routine = 0;
    }
    actor->work.phase += 0x22;
    actor->fixed.y = (actor->work.base + actor->work.rise) << 16;
    if (((Player_801125F8 *)&Player_work)->fixed.y - actor->fixed.y < 0) {
        step = -5;
    } else {
        step = 5;
    }
    actor->climb += step;
    if (ABS_801125F8(actor->climb) > 0xA0) {
        if (actor->climb > 0) {
            actor->climb = 0xA0;
        } else {
            actor->climb = -0xA0;
        }
    }
    work->rise += actor->climb >> 4;
    if (work->rise > work->top) {
        work->rise = work->top;
        actor->climb = 0;
    }
    actor->fixed.y = (work->base + work->rise) << 16;
    pos = &actor->pos;
    actor->fixed.y += ((s32 (*)(s32))rsin)(work->phase) * 400;
    actor->angle = (actor->angle + 0x14) & 0xFFF;
    here.x = actor->fixed.x >> 16;
    here.y = actor->fixed.y >> 16;
    here.z = actor->fixed.z >> 16;
    actor->heading = (actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, &player->pos, actor->heading, 0x20)) & 0xFFF;
    actor->speed += 5;
    if (actor->speed > 0xA0) {
        actor->speed = 0xA0;
    }
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(pos, &actor->fixed, actor->heading, actor->speed, 0, 0);
    hit = ((s32 (*)(void *))func_8004B414)(actor);
    if (hit == 0) {
        ground = ((s32 (*)(void *))func_80048E6C)(actor);
        if (ground != work->base) {
            d = ground - work->base;
            if (ABS_801125F8(d) > 0xA) {
                if (d >= 0) {
                    work->base += 0xA;
                } else {
                    work->base -= 0xA;
                }
            } else {
                work->base = ground;
            }
            actor->fixed.y = (work->base + work->rise) << 16;
            actor->fixed.y += ((s32 (*)(s32))rsin)(work->phase) * 400;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
        }
    } else {
        ((void (*)(void *, s32))func_8004AE88)(&actor->heading, hit);
    }
}
#undef ABS_801125F8

// Sinks a falling object and spawns a splash once it drops past the floor.
void Shot1A_act2(u8 *actor) {
    u8 *splash;

    if (*(s8 *)(actor + 0xC) == 1) {
        *(s16 *)(actor + 0x56) += 0x190;
        *(s16 *)(actor + 0x54) += 0x190;
        Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x66), 0x200, 0, 0);
    }
    if ((*(s32 *)(actor + 0xE4) += 0x330000) > 0x2FFFFFF) {
        splash = (u8 *)Effect_alloc();
        if (splash != 0) {
            splash[0] = 5;
            splash[2] = 0x80;
            splash[3] = 0x42;
            *(VecSt03 *)(splash + 0x38) = *(VecSt03 *)(actor + 0x14);
        }
        actor[8] = 2;
        func_80047148(actor, actor + 0x14);
    }
    func_8004B414((void *)actor);
}

s16 Vec_heading_coords(M2C_UNK, M2C_UNK, s16, s16);
M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *, s32, s32, s32);
extern s32 (*Shot1A_act_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot1A_play(void *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;
    void *temp_s1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0xE8);
    temp_s1 = arg0 + 0xCC;
    if (temp_v1 != 0) {
        if (temp_v1 & 0x20000000) {
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            M2C_FIELD(arg0, u8 *, 9) = 2U;
            M2C_FIELD(arg0, s16 *, 0x66) = Vec_heading_coords(0, 0, M2C_FIELD(arg0, s16 *, 0xF0), M2C_FIELD(arg0, s16 *, 0xF4));
        }
        if (M2C_FIELD(arg0, s32 *, 0xE8) & 0x02000000) {
            M2C_FIELD(arg0, u8 *, 9) = 2U;
        }
        temp_v1_2 = M2C_FIELD(arg0, s32 *, 0xE8);
        if ((temp_v1_2 & 0x08000000) && (temp_v1_2 & 0xFFFFFF)) {
            M2C_FIELD(arg0, u8 *, 9) = 2U;
        }
    }
    Shot1A_act_tbl[M2C_FIELD(arg0, u8 *, 9)](arg0);
    Hit_sphere_add(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), temp_s1 + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
}

void Shot1A_free(void) {
    Shot_free();
}

M2C_UNK MulMatrix();
s32 Shadow_queue_pos();

typedef struct { s16 x, y, z, w; } Vec16_80112B18;
typedef struct { s32 x, y, z, w; } Vec32_80112B18;
typedef struct { s32 m00, m02, m11, m20, m22, t[3]; } Matrix_80112B18;
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 mode;
    u8 pad9[0xB];
    Vec16_80112B18 pos;
    Vec32_80112B18 pos32;
    Vec16_80112B18 oldPos;
    Vec32_80112B18 oldPos32;
    u8 pad44[0x10];
    Vec16_80112B18 rot;
    Vec16_80112B18 oldRot;
    u8 pad64[0x28];
    Matrix_80112B18 matrix;
    Vec16_80112B18 drawPos;
    u8 padB4[0x32];
    s16 size;
    u8 padE8[0x10];
    s32 scale[3];
} Actor_80112B18;

/* Remembers the old position and angles, runs the handler for the actor's
   mode, then rebuilds its matrix (scaled, then turned) and draws its shadow. */
void Shot1A_main(void *arg) {
    extern void (*Shot1A_mode_tbl[])();
    Actor_80112B18 *actor = arg;
    Matrix_80112B18 turn;

    actor->oldPos = actor->pos;
    actor->oldPos32 = actor->pos32;
    actor->oldRot = actor->rot;
    Shot1A_mode_tbl[actor->mode](actor);
    actor->drawPos = actor->pos;
    actor->matrix.m00 = 0x1000;
    actor->matrix.m02 = 0;
    actor->matrix.m11 = 0x1000;
    actor->matrix.m20 = 0;
    actor->matrix.m22 = 0x1000;
    actor->matrix.t[0] = 0;
    actor->matrix.t[1] = 0;
    actor->matrix.t[2] = 0;
    actor->scale[0] = actor->scale[1] = actor->scale[2] = actor->size;
    ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, actor->scale);
    turn.m00 = 0x1000;
    turn.m02 = 0;
    turn.m11 = 0x1000;
    turn.m20 = 0;
    turn.m22 = 0x1000;
    turn.t[0] = 0;
    turn.t[1] = 0;
    turn.t[2] = 0;
    ((void (*)(void *, void *))RotMatrix)(&actor->rot, &turn);
    ((void (*)(void *, void *))MulMatrix)(&actor->matrix, &turn);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_pos)(&actor->drawPos, 0x30, 0x200, actor->rot.y);
    }
}

void Small_obj0B_main(u8 *o) {
    Small_obj0B_mode_tbl[o[0x8]]();
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void Small_obj0B_init(u8 *actor) {
    s32 *prim;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    prim = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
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
void Small_obj0B_play(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_8011747C[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void Small_obj0B_mode2(u8 *work) {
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
            prim[1] += D_8011747C[i][0];
            prim[3] += D_8011747C[i][1];
            prim[5] += D_8011747C[i][2];
            prim[7] += D_8011747C[i][3];
        }
    } else {
        work[8]++;
    }
}

void Small_obj0B_mode3(ENEMY_WORK *work) {
    if (func_80048C60(work->name) == func_80048C60(Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            work->routine++;
            work->step = 0;
        }
    }
}
