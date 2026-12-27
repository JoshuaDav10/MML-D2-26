#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/obj_work.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_actor_update.h"
#include "stage_npc_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Actor00_r2_mode_tbl[])(u8 *);
extern void (*Actor09_r2_mode_tbl[])(u8 *);

/* Entry: runs the mode routine. */
void Actor00_r2_main(OBJ_WORK *obj) {
    Actor00_r2_mode_tbl[obj->mode](obj);
}

RODATA_WORDS(Actor00_hurt_zero_vec, "0x00000000, 0x00000000");
void Obj_model_set(s32, s32);
void Vec_move_by_heading(void *, ActorFixed *, s32, s32, s32, s32);
void Actor00_r2_play(UpdateActor *actor);
extern ActorFixed Actor00_r2_ahead_fixed;
extern s32 Actor00_r2_body_box;
extern s32 Actor00_r2_examine_box;

/* Init: loads the model and collision data, then picks the first action (0, 2, 3, 4 or 5) from the
 * variant byte 3, 0 to 4, sets mode 1 and runs one frame of it. Also keeps a point 0x100 ahead at 0x354. */
void Actor00_r2_init(UpdateActor *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x01D701D7;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x1D7;
    actor->x15E = 0x4210;
    actor->state.flags = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    Actor00_r2_ahead_fixed = actor->fixed;
    M2C_FIELD(actor, ActorVector *, 0x354) = actor->pos;
    Vec_move_by_heading((u8 *)actor + 0x354, &Actor00_r2_ahead_fixed, actor->rot.y, 0x100, 0, 0);
    M2C_FIELD(actor, s16 *, 0x6E) = 0x80;
    M2C_FIELD(actor, s16 *, 0xB0) = 0x80;
    M2C_FIELD(actor, s16 *, 0xB2) = 0x80;
    M2C_FIELD(actor, s32 **, 0x78) = &Actor00_r2_body_box;
    actor->rot.x = 0;
    actor->rot.z = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 **, 0x10) = &Actor00_r2_examine_box;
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
    Actor00_r2_play(actor);
}

extern void (*Actor00_r2_act_tbl[])(UpdateActor *);

/* Mode 1, each frame: saves the last pose, puts a random number at 0x34A, runs the action of byte 9
 * (bit 0 of the flags at 0x348 sends it back to action 0), then animates, shadows and lists the actor. */
void Actor00_r2_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    Actor00_r2_act_tbl[actor->step](actor);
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
    Obj_solid_add(actor, 1, -1, 0);
}

extern void (*Npc_circuit_action_step_tbl[])(void);
extern void (*Npc_act_talk_anim8_step_tbl[])(void);
extern void (*Npc_patrol_action_step_tbl[])(void);
extern void (*Npc_act_talk_step_tbl[])(void);
extern void (*Npc_stand_action_step_tbl[])(void);
extern void (*Npc_act_talk_side_step_tbl[])(void);
extern void (*Npc_wander_action_step_tbl[])(void);
extern void (*Npc_act_talk_save_step_tbl[])(void);
extern void (*Npc_act_talk2_step_tbl[])(void);

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r2_free alone has 144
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
 *    `andi 0xffff` when u16 (Npc_act_patrol_wait).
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
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor00_r2_free(void) {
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
/* Action that only sets animation 0, once. */
void Actor00_r2_act_wait(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor00_r2_act_speak(void *arg) {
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

/* Sets animation 0, then waits for scene flag 0x609, clears it and starts animation 0x10. It stays there. */
void Actor00_r2_act2(OBJ_WORK *actor) {
    s32 stepNo;
    u8 step;

    step = actor->step;
    stepNo = step & 0xFF;
    switch (stepNo) {                              /* irregular */
    case 0:
        actor->step = (u8) (step + 1);
        actor->anim_no = 0;
        /* fallthrough */
    case 1:
        if (Sce_flag_test(0x609) != 0) {
            Sce_flag_off(0x609);
            actor->anim_no = 0x10;
            actor->step++;
        }
        return;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
extern s16 Actor00_r2_act3_point[];

/* Scene-driven action: each time the scene raises flag 0x609 the actor takes its next pose (animation
 * 0x14 then 0x15, 0x11 facing 0x800, 1), then turns toward a fixed point and raises flag 0x607.
 * The 0x46 stored at 0x34C is not read here. */
void Actor00_r2_act3(ACTOR00_R2_WORK *arg) {
    ACTOR00_R2_WORK *actor = arg;
    ACTOR00_R2_STATE *work = &actor->state;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->step++;
    case 1:
        if (((s32 (*)(s32))Sce_flag_test)(0x609) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x609);
            actor->anim_no = 0x14;
            actor->step++;
            work->step_timer = 0x46;
        }
        break;
    case 2:
        if (actor->anim_end < 0) {
            actor->anim_no = 0x15;
            actor->step++;
        }
        break;
    case 3:
        if (((s32 (*)(s32))Sce_flag_test)(0x609) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x609);
            actor->anim_no = 0x11;
            actor->heading = 0x800;
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(s32))Sce_flag_test)(0x609) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x609);
            actor->anim_no = 1;
            actor->step++;
        }
        break;
    case 5:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, (void *)&Actor00_r2_act3_point, actor->heading, 0x40);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        if (turn == 0) {
            ((void (*)(s32))Sce_flag_on)(0x607);
            actor->anim_no = 0x11;
            actor->step++;
        }
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Obj_move_by_heading(u8 *, s16, M2C_UNK, M2C_UNK);
M2C_UNK Obj_map_collide(void *);
extern ActorVector Actor00_r2_act_run_point;

/* Waits for scene flag 0x609, then moves to a fixed point (animation 2, speed 0x140, against the map)
 * and raises flag 0x607 when it is close. Sound 0x10B where the animation marks a step. */
void Actor00_r2_act_run(UpdateActor *actor) {
    ACTOR00_R2_STATE *work = &actor->state;
    s32 dx, dz;

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA]++;
    case 1:
        if (Sce_flag_test(0x609) != 0) {
            Sce_flag_off(0x609);
            actor->action = 2;
            ((u8 *)actor)[0xA]++;
            work->step_timer = 0x5A;
        }
        break;
    case 2:
        actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &Actor00_r2_act_run_point, actor->rot.y, 0x50)) & 0xFFF;
        Obj_move_by_heading((u8 *)actor, 0x140, 0, 0);
        Obj_map_collide(actor);
        dx = actor->pos.x - Actor00_r2_act_run_point.x;
        dz = actor->pos.z - Actor00_r2_act_run_point.z;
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

/* Action of a person who can be examined. Before that it plays animation 8 on text flag 0x200000. When
 * examined it raises scene flag 0x604, turns toward the player at 1/8 of the first gap per frame and goes
 * on playing animation 8 on the same text flag. It does not go back to the unexamined state by itself. */
void Actor00_r2_act_talk(void *arg) {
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

void Actor00_r6_talk(UpdateActor *);

/* Entry: saves the last pose, runs the talk routine, then shadows the actor and steps the animation
 * (not on the first frame, which only sets byte 9). */
void Actor00_r6_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor00_r6_talk(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step(actor);
    } else {
        actor->step++;
    }
}

RODATA_WORDS(Actor00_r6_walk_goal, "0xFFFF1637, 0x00004E3A");
void Actor00_r6_init(OBJ_WORK *actor);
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

/* Talk and walk off, by byte 8: when examined it sets Sce_area_step to 4, turns to the player and shows
 * messages 13 to 17, moving the scene cue between some of them; then turns to a fixed goal and walks.
 * The actor is freed whenever story or scene flag 0x1A is set. */
void Actor00_r6_talk(UpdateActor *arg) {
    extern Vec_8010AFC0 Actor00_r6_walk_goal;
    Actor_8010AFC0 *actor = arg;
    Player_8010AFC0 *player = (Player_8010AFC0 *)&Player_work;
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 turn;

    switch (actor->routine) {
    case 0:
        ((void (*)(void *))Actor00_r6_init)(actor);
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
        Vec_8010AFC0 goal = Actor00_r6_walk_goal;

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
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
}

void Obj_model_set(s32, s32);
extern u8 Actor00_r6_examine_box[];

/* Init: model by the variant byte, scale 0x200, on the floor, no body box, life words 0, animation 0. */
void Actor00_r6_init(OBJ_WORK *actor) {
    s32 floorY;

    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = floorY << 16;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = Actor00_r6_examine_box;
    Obj_anim_set(actor, 0, 0);
    actor->act = 0;
    actor->step = 0;
}

void Actor00_r7_talk(OBJ_WORK *);

/* Entry: saves the last pose, runs the talk routine, then shadows the actor and steps the animation
 * (not on the first frame, which only sets byte 9). */
void Actor00_r7_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor00_r7_talk(actor);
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
void Actor00_r7_init(OBJ_WORK *actor);

/* Scene talk, by byte 8: faces the actor of scene slot 0, then shows messages 0xB5, 0xB7 and 0xB9 at
 * shot parts 3, 5 and 7, turning to the player at part 5. When the scene ends it clears mode, action and
 * step, sets routine (byte 4) to 0 and the script byte to 0x5C: from then on another routine runs it. */
void Actor00_r7_talk(OBJ_WORK *arg) {
    OBJ_WORK *actor = (u8 *)arg;
    u8 *player = (u8 *)&Player_work;
    s32 unused[4];

    switch (actor->mode) {
    case 0:
        ((void (*)(void *))Actor00_r7_init)(actor);
        actor->mode++;
        actor->heading += ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, Scene_actors + 0x14, actor->heading, 0x800);
        break;
    case 1:
        if (Scene_part == 3) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB5);
            actor->act = 0;
            actor->mode++;
        }
        break;
    case 3:
        if (Scene_part == 5) {
            actor->heading += ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, player + 0x14, actor->heading, 0x800);
            actor->mode++;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
        ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB7);
        actor->act = 0;
        actor->mode++;
        break;
    case 6:
        if (Scene_part == 7) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB9);
            actor->act = 0;
            actor->mode++;
        }
        break;
    case 2:
    case 5:
    case 7:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((s32 (*)(void))Sce_cue_next)();
            actor->mode++;
        }
        break;
    case 8:
        if (*(u8 *)&Scene_work == 0) {
            actor->mode = actor->act = actor->step = actor->xB = 0;
            actor->xC = 0x5C;
            actor->xD = actor->xE = actor->xF = 0;
            actor->x4 = 0;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
}

/* Init: model by the variant byte, scale 0x200, on the floor, no body box, life words 0, animation 0. */
void Actor00_r7_init(OBJ_WORK *actor) {
    s32 floorY;

    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = floorY << 16;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    Obj_anim_set(actor, 0, 0);
    actor->act = 0;
}

/* Init: forces model variant 1 and puts the actor at a fixed spot facing 0x800. */
void Actor09_r2_init(UpdateActor *actor) {
    OBJ_WORK *bytes = (u8 *)actor;

    bytes->variant = 1;
    *(s32 *)&bytes->scale_x = 0x02000200;
    *(s32 *)&bytes->scale_z = 0x200;
    M2C_FIELD(bytes, s32 *, 0x64) = 0;
    *(s32 *)&bytes->pitch = 0;
    *(s32 *)&bytes->roll = 0;
    *(s32 *)&bytes->speed_x = 0;
    *(s32 *)&bytes->speed_z = 0;
    M2C_FIELD(bytes, s32 *, 0x64) = 0;
    M2C_FIELD(bytes, s32 *, 0x70) = 0;
    *(s32 *)&bytes->airborne = 0;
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
    Obj_model_set((s32)actor, (s32)(&bytes->variant));
    Obj_anim_set(actor, 0, 0);
    actor->routine++;
}

M2C_UNK Sce_event_start(M2C_UNK);
extern s16 Player_pos_z;

/* Mode 1: waits until the player's z is below -0x5153, then starts scene 0x1F and goes to mode 2. */
void Actor09_r2_play(UpdateActor *actor) {
    if (Player_pos_z < -0x5153) {
        Sce_event_start(0x1F);
        actor->routine += 1;
    }
    Obj_anim_step(actor);
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
    Obj_solid_add(actor, 1, -1, 0);
}

M2C_UNK Obj_move_by_heading(u8 *, s16, M2C_UNK, M2C_UNK);

/* Mode 2: moved by the scene: walks at the forward speed in 0x44 (sound 0x10D every 8 frames), and takes
 * the animation in byte 0xE when byte 0xD is set. Who writes those is not in this function. */
void Actor09_r2_scripted(OBJ_WORK *actor) {
    s16 floorY;

    if (actor->speed_x != 0) {
        if (!(*(u16 *)0x1F800002 & 7)) {
            Sound_call2(0x10D, &actor->x);
        }
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
        floorY = Obj_ground_height_get(actor);
        actor->y = floorY;
        actor->y_fixed = (s32) (floorY << 0x10);
    } else {
        Obj_solid_add((UpdateActor *) actor, 1, -1, 0);
    }
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *) actor);
    } else {
        Obj_anim_set(actor, (s32) (s8)actor->xE, 0);
        actor->xD = 0;
    }
    Shadow_queue_obj((UpdateActor *) actor, 0x30, 0x200, 0);
}

/* Entry: runs the mode routine. */
void Actor09_r2_main(OBJ_WORK *obj) {
    Actor09_r2_mode_tbl[obj->mode](obj);
}

extern void (*Actor10_variant_tbl[])(UpdateActor *);

/* Actor kind 0x10, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor10_variant_tbl[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 Actor10_body_box[];
void Obj_model_set(s32, s32);
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void Actor10_setup(UpdateActor *actor) {
    s16 floorY;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = Actor10_body_box;
    floorY = Obj_ground_height_get(&actor->flags);
    actor->pos.y = floorY;
    actor->fixed.y = floorY << 0x10;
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

void Actor10_setup(UpdateActor *);
void Actor10_parts12_show_set(ACTOR10_WORK *, s32);
void Actor10_part3_show_set(ACTOR10_WORK *, s32);
u8 Actor10_flyer_move(UpdateActor *, u32 *);
void Actor10_flyer_spin_pick(ACTOR10_WORK *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void Actor10_blocked_turn_try(UpdateActor *, u32);

RODATA_FILE(02);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         Actor10_blocked_turn_try);
}

s32 Actor10_talk_try(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void Actor10_talker_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor10_setup, Actor10_talk_try, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void Actor10_flyer_spin_pick(ACTOR10_WORK *actor, u32 contactBits) {
    ACTOR10_WORK *bytes = (u8 *)actor;
    s32 contact = contactBits;
    ACTOR10_STATE *state = &bytes->state;
    s32 rate = (u16)bytes->state.spin_y;

    if (contact == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        contact >>= 0xC;
        if (contact & 1) {
            rate = 0x10;
        }
        if (contact & 2) {
            rate = -(s16)rate;
        }
    }
    state->spin_x = 0;
    state->spin_y = rate;
    state->spin_z = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Picks the mode by the distance to the player: under 400 mode 4; under 600 mode 3 (animation 2, parts 1
 * and 2 hidden); farther, back to mode 1 if in neither 1 nor 2. */
void Actor10_flyer_player_watch(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            Actor10_parts12_show_set(actor, 0);
            Actor10_part3_show_set(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        Actor10_parts12_show_set(actor, 0);
        Actor10_part3_show_set(actor, 1);
    }
}

/* Shows (flag nonzero) or hides model part 3: writes its shown byte at 0x107. */
void Actor10_part3_show_set(ACTOR10_WORK *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        actor->part3_hidden = 0;
        return;
    }
    hidden = -1;
    actor->part3_hidden = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void Actor10_parts12_show_set(ACTOR10_WORK *actor, s32 shown) {
    if (shown & 0xFF) {
        actor->part1_hidden = 0;
        actor->part2_hidden = 0;
    } else {
        actor->part1_hidden = -1;
        actor->part2_hidden = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Actor10_talk_look_pos;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor10_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Actor10_talk_look_pos.x = actor->head.x;
        Actor10_talk_look_pos.y = actor->head.y - 0x20;
        Actor10_talk_look_pos.z = actor->head.z;
        Camera_shot_start(&Actor10_talk_look_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

