#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_80104258[])(u8 *);
extern void (*D_801042A8[])(u8 *);
extern void (*D_80104344[])(u8 *);
extern void (*D_801043A0[])(u8 *);
extern void (*D_8010440C[])(u8 *);
extern void (*D_8010441C[])(u8 *);
extern void (*D_80104428[])(u8 *);
extern void (*D_80104440[])(u8 *);
extern void (*D_80104454[])(u8 *);
extern void (*Actor4A_r2_act_tbl[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];
extern u8 Player_weapon_right_no;

/* Points the scene system's scratchpad slots at this stage's tables. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
    Player_weapon_right_no = 0;
}

#include "stage_st0f_tables.h"

extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern u8 Player_weapon_mode[];
extern RectSt0F Map_area_grids[];
extern s32 D_801038C0[];
extern s32 D_80103940[];
extern LayoutSt0F D_80103948[];
extern EntrySt0F D_80103998[];
extern s32 D_80103A18[];
void Obj_list_create(s32, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);
void func_801001D0(void);

// Loads the current area's texture window and layout, then starts the screen.
void Stage_area_enter(void) {
    s8 *area = &Game_area_no;
    s32 i = *area;
    s32 handle;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    width = Map_area_grids[i].w;
    scratch->width = width;
    height = Map_area_grids[i].h;
    scratch->height = height;
    u = Map_area_grids[i].u;
    scratch->u0 = u;
    v = Map_area_grids[i].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[i].data;
    Player_weapon_mode[0] = 0;
    handle = D_801038C0[i];
    scratch->address = address;
    scratch->image = image;
    scratch->data = D_80103940[i];
    Obj_list_create(handle, Area_change_pos_from_list);
    Area_look_load(&D_80103998[D_80103A18[*area]], &D_80103948[*area]);
    func_8005DC10(0);
    func_801001D0();
}

extern s32 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801001D0(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80103C84[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_80103C84[Game_story_phase][Game_area_no](&Sce_area_work);
}

extern u8 D_80103C3C[][8];
void Sce_actor_spawn_table(void *);
void Sce_actor_remove(s32);
s32 func_80100360(void);

/* Opens the script for the current level. */
void func_80100234(u8 *actor) {
    s32 level = func_80100360();

    if (actor[4] == 0) {
        Sce_actor_spawn_table(D_80103C3C[level &= 0xFF]);
        if (Game_story_phase < 8) {
            Sce_actor_remove(0);
        }
        actor[4]++;
    }
}

extern u8 D_80103C5C[][8];
s32 Sce_flag_test(M2C_UNK);
u8 *Small_obj_alloc(void);

/* Opens the script and spawns an object for each set flag. */
void func_801002B0(u8 *actor) {
    s32 level = func_80100360();
    s32 i;
    u8 *object;

    if (actor[4] == 0) {
        Sce_actor_spawn_table(D_80103C5C[level &= 0xFF]);
        for (i = 0; i < 8; i++) {
            if (Sce_flag_test(i + 0x38) != 0) {
                object = Small_obj_alloc();
                if (object != 0) {
                    object[0] |= 1;
                    object[2] = 0x22;
                    object[0xC] = i;
                }
            }
        }
        actor[4] = 0xFF;
    }
}

extern u8 D_80103C8C[];

/* Sums the weights of the set flags and returns a level from 0 to 3. */
s32 func_80100360(void) {
    s32 i;
    s32 result;
    s32 total = 0;

    for (i = 0x38; i < 0x40; i++) {
        if (Sce_flag_test(i) != 0) {
            total += D_80103C8C[i];
        }
    }
    if (total >= 0x2E) {
        result = 3;
    } else if (total >= 0x19) {
        result = 2;
    } else {
        result = total >= 0xA;
    }
    return result;
}

void Npc_main(u8 *work) {
    Npc_mode_tbl[work[0x8]](work);
}

extern u8 D_8010421C[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void Npc_init(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        Obj_model_set((s32)actor, (s32)&actor->param);
    } else {
        Obj_model_set((s32)actor, 0);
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
    actor->table = D_8010421C;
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
    Obj_anim_set(actor, 0, 0);
    Npc_play((UpdateActor *)actor);
}

extern ActorParams D_80103CCC[];
s32 func_80102D50(struct ACTOR_WORK *, s16, s32);
void func_80102BA8(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_80103CCC[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80102D50((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80102BA8(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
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
 * These bodies recur across the whole game -- Npc_free alone has 144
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

void Actor_free(void);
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

void Npc_free(void) {
    Actor_free();
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act0(u8 *work) {
    D_80104258[work[0xa]](work);
}

extern u8 D_80104268[][16];

s32 func_80102CB0(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801007FC(StageNpc *npc) {
    u8 *waits = D_80104268[npc->param0 & 3];

    npc->action = func_80102CB0(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80102C10(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_8010086C(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80102C10(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008E0(void *arg0) {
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

void func_80100948(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act1(u8 *work) {
    D_801042A8[work[0xa]](work);
}

s32 func_80102D00(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_801009A0(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80102D00(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_801042D4[], D_80104314[], D_80104334[];
s32 func_80102CC0(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_801009F8(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80104314;
    u8 *choices = D_801042D4 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80102CC0(actor->kind);
        actor->speed = func_80102D00(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80102CB0(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80102CC0(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80104334;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_80100B5C(NpcActor *actor) {
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--actor->state.patrol.lane == 0) {
        if (actor->state.patrol.returning != 0) {
            actor->targetAngle = (actor->padE[1] & 0xF) << 8;
        } else {
            actor->targetAngle = ((u8) actor->padE[1] >> 4) << 8;
        }
        actor->phase = 5;
    } else if (--actor->state.patrol.timer == 0) {
        actor->phase = 1;
    } else if (func_80102D50((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80102CB0(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

void func_80100C40(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80100C68(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = 1;
        w->x35C = 1 - w->x35C;
        w->x35E = w->x366 - w->x35E;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

s16 Angle_turn_step(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80100CE4(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80102CB0(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80100D60(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80102C10(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100DC4(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CB0(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CC0(temp_a0_2);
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

void func_80100EAC(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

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
void func_80100F68(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80102D50(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CC0(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_8010100C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80102CC0(npc->kind);
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act2(u8 *work) {
    D_80104344[work[0xa]](work);
}

void func_8010108C(WORK *w) {
    w->x35C = 0;
    w->x35E = 0;
    w->x362 = 0;
    w->x46 = 0;
    w->x48 = 0;
    w->x366 = w->xE * 8;
    w->x360 = w->x366;
    w->xA++;
}

extern u8 D_80104360[], D_80104370[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80104370 holds sixteen delays for each. */
void func_801010C0(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80104370;

    switch (D_80104360[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80102D00(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80102D00(actor, 1);
            actor->action = func_80102CC0(actor->kind);
        }
        delays = D_80104370;
        break;
    case 1:
        actor->action = func_80102CB0(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80102CC0(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_8010122C(NpcActor *actor) {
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
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_80102D50((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80102CB0(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_80101400(u8 *work) {
    u8 *st = work + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(work, s16 *, 0x64), M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s8 *, 0xF));
    if ((M2C_FIELD(work, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(work, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(st, s16 *, 0x14) = 1 - M2C_FIELD(st, u16 *, 0x14);
        M2C_FIELD(st, s16 *, 0x18) = M2C_FIELD(st, u16 *, 0x1E);
        M2C_FIELD(st, s16 *, 0x16) = 1 - M2C_FIELD(st, u16 *, 0x16);
        work[0xA] = 1;
    } else if (--M2C_FIELD(st, s16 *, 8) != 0) {
        if ((u8)func_80102D50((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_80102CB0(work[2]);
            M2C_FIELD(st, s16 *, 8) = 0x3C;
            work[0xA] = 6;
            return;
        }
    } else {
        work[0xA] = 1;
    }
    M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
}

void func_80101530(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80101558(WORK *w) {
    s16 turn = Angle_turn_step(w->x364, w->angle, w->x350);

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
void func_80101600(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80102D50(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CC0(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act3(u8 *work) {
    D_801043A0[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801016C8(StageNpc *npc) {
    npc->speedX = func_80102D00(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_801043BC[], D_801043CC[], D_801043DC[], D_801043EC[], D_801043FC[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80101724(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_801043CC;
        runChances = D_801043EC;
        delays = D_801043FC;
    } else {
        choices = D_801043BC;
        runChances = D_801043DC;
        delays = D_801043FC;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80102D00(actor, 2);
        } else {
            actor->action = func_80102CC0(actor->kind);
            actor->speed = func_80102D00(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80102CB0(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80102D00(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80102CC0(actor->kind);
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
void func_8010194C(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80102D50((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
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

void func_80101AEC(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101B14(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80102D50(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80102CB0(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading((NpcActor *) arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80101BBC(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = w->x366;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Prepares a half turn, after which step 1 follows. */
void func_80101C20(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80102CC0(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void Npc_act4(u8 *work) {
    D_8010440C[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80101CAC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80102CB0(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80101D98(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80102C10(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80102CB0(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E6C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CB0(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CB0(M2C_FIELD(arg0, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the saved action is at a step that counts as busy: steps
   4, 5 and 8 of action 1, or steps 4 and 5 of action 3. */
u8 func_80101F10(NpcActor *arg) {
    Actor_801096AC *actor = (void *)arg;

    switch (actor->savedAction) {
    case 1:
        switch (actor->phase) {
        case 4:
        case 5:
        case 8:
            return 1;
        }
        break;
    case 3:
        switch (actor->phase) {
        case 4:
        case 5:
            return 1;
        }
        break;
    }
    return 0;
}

u8 func_80101F10(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80101F94(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80101F10(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act5(u8 *work) {
    D_8010441C[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80102094(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80102CB0(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80102180(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80102C10(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80102CB0(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80102254(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80101F10(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act6(u8 *work) {
    D_80104428[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80102354(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80102D50((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80102CB0(actor->kind);
        state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 Talk_work[];

/* Once Talk_work clears, picks the closing action and advances the talk. */
void func_801024A8(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (Talk_work[0] == 0) {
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
void func_801024F8(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80102CB0(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void Npc_act7(u8 *work) {
    D_80104440[work[0x34b]](work);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80102598(NpcActor *actor) {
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
    Camera_shot_start(&target, 0x100, Vec_heading(&pos, &player->pos), Camera_pitch + 0x6C);
    actor->action = func_80102CB0(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

void func_801026F8(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;

    if (Camera_in_move() == 0) {
        func_80063BC8(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &pl->x14, work->x56, work->x34E)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102780(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80102CB0(M2C_FIELD(arg0, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

/* In main mode 3, restarts the message task and steps the counter back. */
void func_80102838(void *arg) {
    u8 *work = arg;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        work[0x34B]--;
    }
}

void func_80102890(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;
    s16 turn = Angle_turn_step(work->x34C, work->x56, work->x34E);

    if ((turn == 0) || (work->xD & 0x80)) {
        if (Camera_in_move() == 0) {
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

void Npc_act8(u8 *work) {
    D_80104454[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_801029A0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

void func_80102A88(ACTOR_WORK *work) {
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &Player_work.x14, work->x56, work->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        work->xAC = 9;
        work->x348 &= ~4;
        work->x34B++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102B08(void *arg0) {
    s16 temp_s1;

    temp_s1 = Angle_turn_step(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80102CB0(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern s32 Player_examine_obj;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_80102BA8(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *talk = (u8 *)Player_examine_obj;
    u8 *st = work + 0x348;

    if (talk == work) {
        if (talk[2] == 0x34) {
            talk[9] = 6;
        } else if (talk[2] == 0x11) {
            talk[9] = 7;
        } else if (talk[2] == 0x49) {
            talk[9] = 8;
        } else {
            talk[9] = 4;
        }
        st[3] = 0;
        M2C_FIELD(st, u16 *, 0) = (M2C_FIELD(st, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Picks the talking motion number for a character kind. */
s32 func_80102C10(u8 kind) {
    switch (kind) {
    case 0x0:
    case 0x50:
        return 0;
    case 0x11:
        return 1;
    case 0x39:
        return 0;
    case 0x2A:
        return 9;
    case 0x53:
        return (rand() & 1) | 8;
    default:
        return 8;
    }
}

s32 func_80102CB0(u8 a) {
    return a == 0x11;
}

/* Return 0 for kinds 0x39, 0x4C and 0x4D, and 1 for every other kind. */
s32 func_80102CC0(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_801041AC[];
/* Pick a height or size value for this actor kind. */
s32 func_80102D00(void *arg, s32 mode) {
    NpcActor *actor = arg;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return D_801041AC[actor->kind];
}

s32 func_80102D50(ACTOR_WORK *work, s16 arg1, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, work->x56, arg1 << 4, 0, 0);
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

/* Returns the index of the first set flag, or 0xFF. */
u8 func_80102DF8(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (Sce_flag_test(i + 0x54B) != 0) {
            return i;
        }
    }
    return 0xFF;
}

extern u8 D_80104460[];

/* Initialises the actor's motion state and starts animation 0. */
void Actor4A_r2_init(UpdateActor *actor) {
    u8 *bytes = (u8 *)actor;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(bytes + 0x64) = 0;
    *(s16 *)(bytes + 0x5C) = 0;
    actor->rot.x = 0;
    *(s32 *)(bytes + 0x58) = 0;
    *(s32 *)(bytes + 0x60) = 0;
    *(s32 *)(bytes + 0x44) = 0;
    *(s32 *)(bytes + 0x48) = 0;
    *(s32 *)(bytes + 0x64) = 0;
    *(s32 *)(bytes + 0x70) = 0;
    *(s32 *)(bytes + 0x74) = 0;
    *(s32 *)(bytes + 0x158) = 0x02000200;
    *(s32 *)(bytes + 0x15C) = 0x42100200;
    actor->prevRot = actor->rot;
    actor->prevPos = actor->pos;
    actor->fixed.x = actor->prevFixed.x = actor->pos.x << 16;
    actor->fixed.z = actor->prevFixed.z = actor->pos.z << 16;
    actor->fixed.y = actor->prevFixed.y = actor->pos.y << 16;
    Obj_anim_set(actor, 0, 0);
    *(s32 *)(bytes + 0x78) = 0;
    *(u8 **)(bytes + 0x10) = D_80104460;
    actor->routine++;
}

s32 Sce_flag_test(M2C_UNK);
extern u8 Player_status_flag;
extern s32 Player_examine_obj;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor4A_r2_act0(UpdateActor *arg0) {
    u8 var_v0;

    if (Player_examine_obj == arg0) {
        Player_status_flag |= 0x40;
        if (Sce_flag_test(0x40) == 0) {
            var_v0 = arg0->step + 1;
        } else {
            var_v0 = 2;
        }
        arg0->step = var_v0;
    }
    func_80051B68(arg0, 1, -1, 0);
}

void Sce_flag_on(s32);

/* Runs the four-step talk sequence, animating unless it just restarted. */
void Actor4A_r2_act1(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 done = 0;
    ActorFixed target;

    switch (actor[0xA]) {
    case 0:
        target.x = *(s16 *)(actor + 0x14);
        target.y = *(s16 *)(actor + 0x16) - 0x92;
        target.z = *(s16 *)(actor + 0x18);
        Camera_shot_start(&target, 0xD4, 0, 0);
        player[0] &= 0xFD;
        actor[0xA]++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            func_80063BC8(actor + 0x14, 1, 0, 1);
            Obj_anim_set(actor, 8, 0);
            done = 1;
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            player[0] |= 2;
            actor[0xA]++;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_status_flag &= 0xBF;
            Obj_anim_set(actor, 0, 0);
            Sce_flag_on(0x40);
            done = 1;
            actor[0xA] = 0;
            actor[9]--;
        }
        break;
    }
    if (!done) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Runs the pick-a-prize scene: opens the talk, waits for the choice, plays it out and sets the story flags. */
#define actor ((u8 *)arg0)
void Actor4A_r2_act2(UpdateActor *arg0) {
    void Sce_flag_off();
    void Sce_karma_add();

    u8 *player = (u8 *)&Player_work;
    s32 view[4];
    s32 choice;
    u8 finished = 0;

    switch (actor[0xA]) {
    case 0:
        view[0] = *(s16 *)(actor + 0x14);
        view[1] = *(s16 *)(actor + 0x16) - 0x92;
        view[2] = *(s16 *)(actor + 0x18);
        Camera_shot_start((ActorFixed *)view, 0xD4, 0, 0);
        player[0] &= 0xFD;
        actor[0xA]++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            if (func_80102DF8() == 0xFF) {
                actor[0xC] = 1;
                actor[0xA] = 3;
            } else {
                Obj_anim_set(actor, 0xB, 0);
                actor[0xC] = 0x1E;
                actor[0xA]++;
            }
        }
        break;
    case 2:
        if (--*(s8 *)(actor + 0xC) == 0) {
            actor[0xC] = 0xF;
            Obj_anim_set(actor, 0xC, 0);
            actor[0xA]++;
        }
        break;
    case 3:
        if (--*(s8 *)(actor + 0xC) == 0) {
            Obj_anim_set(actor, 8, 0);
            choice = func_80102DF8();
            if (choice == 0xFF) {
                func_80063BC8(actor + 0x14, 1, 0, 2);
            } else {
                func_80063BC8(actor + 0x14, 1, 0, choice + 3);
            }
            actor[0xA]++;
        }
        break;
    case 4:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            choice = func_80102DF8();
            if (choice != 0xFF && Moji_flag[0] == 0) {
                Sce_flag_on(choice + 0x38);
                Sce_flag_off(choice + 0x54B);
                Sce_karma_add(0x19);
            }
            player[0] |= 2;
            actor[0xA]++;
        }
        break;
    case 5:
        if (Camera_in_move() == 0) {
            player[0xBD] &= 0xBF;
            Obj_anim_set(actor, 0, 0);
            finished = 1;
            Sce_flag_on(0x40);
            actor[9] = 0;
            actor[0xA] = 0;
        }
        break;
    }
    if (!finished) {
        Obj_anim_step(arg0);
    }
}
#undef actor

void Actor4A_r2_play(u8 *work) {
    Actor4A_r2_act_tbl[work[0x9]](work);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor4A_r2_free alone has 144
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

void Actor4A_r2_free(void) {
    Actor_free();
}

extern s32 (*Actor4A_r2_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor4A_r2_main(UpdateActor *arg0) {
    Actor4A_r2_mode_tbl[arg0->routine]();
    if (arg0->flags & 2) {
        Shadow_queue_obj(arg0, 0x3C, 0x200, 0);
    }
}

#include "stage_st1c_prop.h"

extern PropSpawn D_80104484[];
extern u8 D_801044C4[];
extern u8 D_801044CC[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, void *);

/* Places a prop from its table entry and rebuilds its matrix. */
void Small_obj22_main(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed scale;
    ActorVector angle;

    switch (actor[8]) {
    case 0:
        actor[0] |= 6;
        actor[3] = D_801044C4[*(s8 *)(actor + 0xC)];
        Obj_model_set((s32)actor, (s32)(actor + 3));
        if (*(s8 *)(actor + 0xC) == 5) {
            *(s32 *)(actor + 0x40) = 0x02808080;
        } else {
            *(s32 *)(actor + 0x40) = 0x00808080;
        }
        *(s16 *)(actor + 0x38) = D_80104484[*(s8 *)(actor + 0xC)].x;
        *(s16 *)(actor + 0x3A) = D_80104484[*(s8 *)(actor + 0xC)].y;
        *(s16 *)(actor + 0x3C) = D_80104484[*(s8 *)(actor + 0xC)].z;
        *(u8 **)(actor + 0x10) = D_801044CC;
        actor[8]++;
        /* fallthrough */
    case 1:
        angle.x = 0;
        angle.y = D_80104484[*(s8 *)(actor + 0xC)].angle;
        angle.z = 0;
        RotMatrixYXZ(&angle, actor + 0x18);
        scale.x = 0x200;
        scale.y = 0x200;
        scale.z = 0x200;
        ScaleMatrix(actor + 0x18, &scale);
        if (*(u8 **)(player + 0x184) == actor) {
            func_80063BC8(actor + 0x38, 0, 0, *(s8 *)(actor + 0xC) + 0x3C);
        }
        break;
    }
}

