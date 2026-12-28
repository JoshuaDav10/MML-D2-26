#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_camera_actor.h"
#include "stage_spinning_actor.h"
#include "stage_path_actor.h"
#include "auto_draft.h"

extern void (*Actor25_r1_mode_tbl[])(void);
extern void (*Actor26_r1_mode_tbl[])(void);
extern void (*Small_obj0B_mode_tbl[])(void);
extern void (*Shot11_variant_tbl[])(void);
extern void (*Actor24_r1_mode_tbl[])(void);
extern void (*Effect00_v1_mode_tbl[])(void);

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
extern s32  Map_cell_get(void *);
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

extern void *Obj_map_hit_check(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);

/* Counts frames with wall contact (the count is never reset by a free frame). Past 60 it sets the target
 * angle to about 0x7D0 from the heading, nearly a half turn, and goes to mode 8. */
void Actor10_blocked_turn_try(ENEMY_WORK *actor, s32 blocked) {
    if (blocked) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            actor->routine = 8;
        }
    }
}

void Obj_move_by_heading(FlyingActor *, s16, s16, s16);
void Actor_free(void *actor);
s32 Map_outside_check(s16 *position);
s32 Obj_map_collide(FlyingActor *actor);

/* One frame of motion: moves by the forward and vertical speeds. Outside the map grid the actor is freed
 * and 1 is returned; else the map test runs, its contact bits go to the argument and 0 is returned. */
u8 Actor10_flyer_move(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (Map_outside_check(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *contact = Obj_map_collide(actor);
    return 0;
}

/* No caller or table entry was found. Adds 4 to the vertical speed (down) and tips the actor forward by
 * 0x20 up to a quarter turn, then steps the pose and rebuilds the model. It does not move it. */
void Actor10_flyer_sink_unused(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Actor10_r1_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Actor10_r1_main(OBJ_WORK *actor) {
    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Actor10_r1_mode_tbl[actor->mode](actor);
}

void Obj_anim_set();
s32 Actor10_setup();
s32 Actor10_parts12_show_set();
s32 Actor10_part3_show_set();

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

/* Take-off for good: runs the setup, starts animation 3 at a random step (0 to 3), changes which model
 * parts show, lifts the actor 0x50, gives it an upward speed, plays sound 0x109 and goes to the next mode. */
void Actor10_r1_init(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))Actor10_setup)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))Actor10_parts12_show_set)(actor, 1);
    ((void (*)(void *, s32))Actor10_part3_show_set)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

void Obj_anim_step(void *);
s32 Obj_ground_height_get(u8 *actor);

/* Climbs away: the upward speed grows by 0x10 each frame, and the actor is freed once it is more than
 * 2000 above the floor. The comparison is unsigned, so a y of 0 or more may also pass it. */
void Actor10_r1_play(FlyingActor *actor) {
    u32 height = (s16)Obj_ground_height_get((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!Actor10_flyer_move(actor, &height)) {
        Obj_anim_step(actor);
    }
}

/* Entry: runs the mode routine of byte 8. */
void Actor24_r1_main(OBJ_WORK *actor) {
    Actor24_r1_mode_tbl[actor->mode]();
}

#include "stage_st03_vec.h"

void Obj_model_set(s32, s32);
s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Obj_anim_set();
void Actor24_r1_play(AnimActor *);
extern u8 Actor24_r1_body_box[];
extern FixSt03 Actor24_r1_ahead_fixed;

/* Init: loads the model (by the variant byte if it is not 0), keeps a point 0x100 ahead at 0x354, sets
 * mode 1 and action 0 and runs one frame. */
void Actor24_r1_init(ACTOR24_R1_WORK *actor) {
    ACTOR24_R1_FROM_348 *work;

    actor->flags |= 2;
    work = &actor->act_flags;
    if (actor->variant != 0) {
        Obj_model_set((s32)actor, (s32)(&actor->variant));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x021A021A;
    *(s32 *)&actor->scale_z = 0x21A;
    actor->color = 0x4210;
    work->act_flags = 0;
    M2C_FIELD(work, s32 *, 4) = 0;
    Actor24_r1_ahead_fixed = *(FixSt03 *)&actor->x_fixed;
    *(VecSt03 *)&work->walk_target_x = *(VecSt03 *)&actor->x;
    Vec_move_by_heading(&work->walk_target_x, &Actor24_r1_ahead_fixed, actor->heading, 0x100, 0, 0);
    actor->life = 0x80;
    actor->life_max = 0x80;
    actor->life_before = 0x80;
    actor->body_box = Actor24_r1_body_box;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Actor24_r1_play((AnimActor *)actor);
}

void Shadow_queue_obj(AnimActor *, s32, s32, s32);
void Obj_solid_add(void *, s32, s32, s32);
extern void (*Actor24_r1_act_tbl[])(AnimActor *);

/* Mode 1, each frame: saves the last pose, runs the action of byte 9 (bit 0 of the flags at 0x348 sends it
 * back to action 0), starts the animation in 0xAC if it changed else steps it, shadows and lists. */
void Actor24_r1_play(AnimActor *actor) {
    ACTOR24_R1_WORK *bytes = (u8 *)actor;

    bytes->prev_anim_no = bytes->anim_no;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    bytes->color = 0x4210;
    bytes->random = rand();
    Actor24_r1_act_tbl[actor->step](actor);
    if (bytes->act_flags & 1) {
        actor->step = 0;
        *(s16 *)&bytes->step = 0;
        bytes->act_flags &= 0xFFFE;
    }
    if (bytes->prev_anim_no != bytes->anim_no) {
        Obj_anim_set(actor, bytes->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Obj_solid_add(actor, 3, -1, 0);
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
    u8      step;                  /* 0x00A */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E placement number that sizes the path, in units of 8 */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     speed_y;                 /* 0x046 */
    s16     speed_z;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x350 - 0xA8];
    s16     turn_rate;                /* 0x350 timer of NPC_WORK; the circuit turns by it */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     back;                /* 0x35C on the way back */
    s16     left;                /* 0x35E frames of the line left */
    s16     side_left;                /* 0x360 */
    s16     reversed;                /* 0x362 */
    s16     turn_target;                /* 0x364 */
    s16     length;                /* 0x366 frames of one side after a turn */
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

/* A 16.16 vector read as halves, as Vec_offset_by_heading writes it. */
typedef struct {
    s16 x_frac, x, y_frac, y, z_frac, z, w_frac, w;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

s32  Camera_in_move(void);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Trap mode 2: frees the actor. */
void Actor24_r1_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor24_r1_act_wait(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

void Sound_call(s32, s32, s32);
s16 Vec_turn_step(void *, void *, s16, s16);
u8 *Obj_work_get(s32);

/* Walks to where the object whose id is in byte 0xC stood at the start, with sound 0x10A on steps, then
 * stops and raises scene flag 0x606. */
void Actor24_r1_act_walk(ACTOR24_R1_WORK *actor) {
    s32 dx, dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 1;
        actor->speed_x = 0x2C;
        actor->turn_speed = 0x20;
        *(VecSt03 *)&actor->walk_target_x = *(VecSt03 *)(Obj_work_get(actor->target_id) + 0x14);
    case 1:
        actor->heading = ((u16)actor->heading
            + Vec_turn_step(&actor->x, &actor->walk_target_x, actor->heading, actor->turn_speed)) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, actor->speed_x, 0, 0);
        if (actor->anim_mark == 1) {
            Sound_call(0x10A, 0, 0);
        }
        dx = actor->x - actor->walk_target_x;
        dz = actor->z - actor->walk_target_z;
        if (dx * dx + dz * dz < 0x800) {
            actor->anim_no = 0;
            actor->speed_x = 0;
            actor->turn_speed = 0;
            actor->step++;
            Sce_flag_on(0x606);
        }
        break;
    case 2:
        break;
    }
}

extern s32 Moji_flag;

#define actor_8010CAB8 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor24_r1_act_speak(ACTOR24_R1_WORK *arg) {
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
        if (((ACTOR24_R1_WORK *)actor_8010CAB8)->anim_end < 0) {
            actor_8010CAB8[0xA] = step - 1;
            actor_8010CAB8[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010CAB8

/* Entry, by byte 8: loads the model, then each frame does what a scene sets: walks at the forward speed in
 * 0x44 (sound 0x10B every 8 frames) and takes the animation in byte 0xE when byte 0xD is set. */
void Actor24_r4_main(OBJ_WORK *actor) {
    switch (actor->mode) {
    case 0:
        actor->flags |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x021A021A;
        *(s32 *)&actor->scale_z = 0x21A;
        actor->body_box = 0;
        actor->examine_box = 0;
        actor->color = 0x4210;
        actor->speed_x = 0;
        actor->speed_y = 0;
        actor->speed_z = 0;
        actor->accel_x = 0;
        actor->accel_y = 0;
        actor->accel_z = 0;
        Obj_anim_set(actor, (s8)actor->xE, 0);
        actor->xD = 0;
        actor->mode++;
        break;
    case 1:
        if (actor->speed_x != 0) {
            if (!(*(u16 *)0x1F800002 & 7)) {
                Sound_call2(0x10B, (s16 *)(&actor->x));
            }
            Obj_move_by_heading((FlyingActor *)actor, actor->speed_x, 0, 0);
        }
        if ((s8)actor->xD == 0) {
            Obj_anim_step(actor);
        } else {
            Obj_anim_set(actor, (s8)actor->xE, 0);
            actor->xD = 0;
        }
        Shadow_queue_obj((AnimActor *)actor, 0x30, 0x200, 0);
        break;
    }
}

void Actor24_r5_talk(AnimActor *);

/* Entry: saves the last pose, runs the scene talk routine, then shadows the actor and steps the animation
 * (not on the first frame, which only sets byte 9). */
void Actor24_r5_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor24_r5_talk(actor);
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
void Actor24_r5_init();
void Actor24_r5_step_sound(ACTOR24_R5_WORK *arg0);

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

/* Scene talk, by byte 8: walks 0x46 frames, shows messages 0xB1, 0xB2, then 0xB4 at shot part 2 and 0xB6
 * at part 4; turns to angle 0x834 (the s16 at 0x64 is the turn rate) while walking 0x3C frames more, moves
 * the cue on and frees itself. */
void Actor24_r5_talk(AnimActor *arg) {
#define actor ((Actor_8010CD68 *)arg)
    s16 turn;
    s32 unused[4];

    switch (actor->routine) {
    case 0:
        ((void (*)(void *))Actor24_r5_init)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        actor->step = 0;
        actor->timer = 0x46;
        actor->routine++;
        break;
    case 1:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x50, 0, 0);
        ((void (*)(void *))Actor24_r5_step_sound)(actor);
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
        ((void (*)(void *))Actor24_r5_step_sound)(actor);
        if (--actor->timer == 0) {
            ((void (*)(void))Sce_cue_next)();
            actor->routine = 0xA;
        }
        break;
    case 10:
        ((void (*)(void *))Actor_free)(actor);
        break;
    }
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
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
s32 Obj_ground_height_get(u8 *);
void Obj_anim_set(StageActor *, s32, s32);

/* Init: turn rate 0x40, model by the variant byte, scale 0x21A, on the floor, no body box, animation 0. */
void Actor24_r5_init(StageActor *actor) {
    s32 floorY;

    actor->x64 = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)actor + 3);
    actor->x158 = 0x021A021A;
    actor->x15C.word = 0x21A;
    actor->x15C.halves.high = 0x4210;
    actor->x78 = 0;
    floorY = Obj_ground_height_get((u8 *)actor);
    actor->y = floorY;
    actor->fixedY = (u32)floorY << 16;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    Obj_anim_set(actor, 0, 0);
    actor->step = 0;
}

/* Plays sound 0x10C at the actor when the byte at 0xA4 of its animation is 7 or 0x17 (a footfall). */
void Actor24_r5_step_sound(ACTOR24_R5_WORK *actor) {
    u8 frame;

    frame = actor->anim_frame;
    if ((frame == 7) || (frame == 0x17)) {
        Sound_call2(0x10C, &actor->x);
    }
}

/* Entry: runs the mode routine of byte 8. */
void Actor25_r1_main(OBJ_WORK *actor) {
    Actor25_r1_mode_tbl[actor->mode]();
}

void Actor25_r1_play(u8 *);
extern u8 Actor25_r1_body_box[];
extern u8 Actor25_r1_examine_box[];
extern FixSt03 Actor25_r1_ahead_fixed;

/* Init: loads model and collision data, keeps a point 0x100 ahead at 0x354, sets mode 1 with action 0
 * for variant byte 0 and action 5 otherwise, and runs one frame. */
void Actor25_r1_init(ACTOR25_R1_WORK *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->state.state_flags = 0;
    actor->state.unk_34C = 0;
    Actor25_r1_ahead_fixed = *(FixSt03 *)&actor->x_fixed;
    *(VecSt03 *)&actor->state.target_x = *(VecSt03 *)&actor->x;
    Vec_move_by_heading(&actor->state.target_x, &Actor25_r1_ahead_fixed, actor->heading, 0x100, 0, 0);
    actor->life = 0x80;
    actor->life_max = 0x80;
    actor->life_before = 0x80;
    actor->body_box = Actor25_r1_body_box;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->examine_box = Actor25_r1_examine_box;
    if (actor->variant == 0) {
        actor->mode = 1;
        actor->act = 0;
    } else {
        actor->mode = 1;
        actor->act = 5;
    }
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Actor25_r1_play(actor);
}

extern void (*Actor25_r1_act_tbl[])(AnimActor *);

/* Mode 1, each frame: saves the last pose, puts a random number at 0x34A, runs the action of byte 9, then
 * animates, shadows and lists. Bit 0 of the flags at 0x348 only restarts the step (byte 0xA). */
void Actor25_r1_play(u8 *obj) {
    AnimActor *actor = (AnimActor *)obj;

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
    Obj_solid_add(actor, 3, -1, 0);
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
 *    `andi 0xffff` when u16 (Npc_act_patrol_wait).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Trap mode 2: frees the actor. */
void Actor25_r1_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor25_r1_act_wait(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->step++;
        actor->anim_no = 0;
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

/* Keeps turning toward the object whose id is in byte 0xC, 0x20 a frame. */
void Actor25_r1_act_face(ACTOR25_R1_WORK *actor) {
    ACTOR25_R1_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0;
        actor->turn_rate = 0x20;
    case 1:
        *(VecSt03 *)&work->target_x = *(VecSt03 *)(Obj_work_get(actor->target_id) + 0x14);
        actor->heading = ((u16)actor->heading
            + Vec_turn_step(&actor->x, &work->target_x, actor->heading, actor->turn_rate)) & 0xFFF;
        break;
    }
}


struct PL_WORK2;
extern struct PL_WORK2 Player_work;
extern s32 Moji_flag;

/* Turns to the player, then plays animation 8 each time the text system raises flag 0x200000. */
void Actor25_r1_act_face_player(ACTOR25_R1_WORK *actor) {
    ACTOR25_R1_STATE *work = &actor->state;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0;
        actor->turn_rate = 0x20;
    case 1:
        *(VecSt03 *)&work->target_x = *(VecSt03 *)&player->x;
        turn = Vec_turn_step(&actor->x, &work->target_x, actor->heading, actor->turn_rate);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        if (turn != 0) {
            break;
        }
        actor->anim_no = 0;
        actor->step++;
    case 2:
        if (Moji_flag & 0x200000) {
            actor->anim_no = 8;
            actor->step++;
        }
        break;
    case 3:
        if (actor->anim_end < 0) {
            actor->step--;
            actor->anim_no = 0;
        }
        break;
    }
}

/* Walks to where the object whose id is in byte 0xC stood at the start, with sound 0x10D on steps, then
 * stops and raises scene flag 0x606. */
void Actor25_r1_act_walk(ACTOR25_R1_WORK *actor) {
    s32 dx, dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 1;
        actor->speed_x = 0x30;
        actor->turn_rate = 0x20;
        *(VecSt03 *)&actor->state.target_x = *(VecSt03 *)(Obj_work_get(actor->target_id) + 0x14);
    case 1:
        actor->heading = ((u16)actor->heading
            + Vec_turn_step(&actor->x, &actor->state.target_x, actor->heading, actor->turn_rate)) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, actor->speed_x, 0, 0);
        if (actor->anim_mark == 1) {
            Sound_call(0x10d, 0, 0);
        }
        dx = actor->x - actor->state.target_x;
        dz = actor->z - actor->state.target_z;
        if (dx * dx + dz * dz < 0x800) {
            actor->anim_no = 0;
            actor->speed_x = 0;
            actor->turn_rate = 0;
            actor->step++;
            Sce_flag_on(0x606);
        }
        break;
    case 2:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor25_r1_act_speak(ACTOR25_R1_WORK *arg) {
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
        if (((ACTOR25_R1_WORK *)actor_8010A914)->anim_end < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

extern CameraActor *Player_examine_obj;

/* Waits to be examined, then raises scene flag 0x604 and keeps turning toward the player at 1/8 of the
 * first gap, playing animation 8 on text flag 0x200000. It does not go back to waiting by itself. */
void Actor25_r1_act_talk(ACTOR25_R1_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (actor->step) {
    case 0:
        if ((u8 *)Player_examine_obj == actor) {
            Sce_flag_on(0x604);
            Player_examine_obj = 0;
            actor->xB = 0x10;
            actor->anim_no = 0;
            actor->step++;
            /* 0x56 is heading. Read by offset: a struct member here changes the code. */
            actor->turn_rate = (((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, &player->x, M2C_FIELD(actor, s16 *, 0x56), 0x800) < 0
                ? -((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, &player->x, actor->heading, 0x800)
                : ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, &player->x, actor->heading, 0x800)) >> 3;
            actor->speed_x = 0;
            actor->speed_y = 0;
            actor->speed_z = 0;
        }
        break;
    case 1:
        ((AnimActor *)actor)->rot.y = ((u16)actor->heading
            + Vec_turn_step(&actor->x, &player->x, actor->heading, actor->turn_rate)) & 0xFFF;
        if (Moji_flag & 0x200000) {
            actor->anim_no = 8;
            actor->step++;
        }
        break;
    case 2:
        actor->heading = ((u16)actor->heading
            + Vec_turn_step(&actor->x, &player->x, actor->heading, actor->turn_rate)) & 0xFFF;
        if (actor->anim_end < 0) {
            actor->anim_no = 0;
            actor->step--;
        }
        break;
    }
}

/* Entry: runs the mode routine of byte 8. */
void Actor26_r1_main(OBJ_WORK *actor) {
    Actor26_r1_mode_tbl[actor->mode]();
}

void Actor26_r1_play(AnimActor *);
extern u8 Actor26_r1_body_box[];
extern FixSt03 Actor26_r1_ahead_fixed;

/* Init: loads the model (by the variant byte if it is not 0), keeps a point 0x100 ahead at 0x354, sets
 * mode 1 and action 3 and runs one frame. */
void Actor26_r1_init(ACTOR26_R1_WORK *actor) {
    ACTOR26_R1_STATE *work;

    actor->flags |= 2;
    work = &actor->state.work_flags;
    if (actor->variant != 0) {
        Obj_model_set((s32)actor, (s32)(&actor->variant));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x01D701D7;
    *(s32 *)&actor->scale_z = 0x1D7;
    actor->color = 0x4210;
    work->work_flags = 0;
    work->unk_34C = 0;
    Actor26_r1_ahead_fixed = *(FixSt03 *)&actor->x_fixed;
    *(VecSt03 *)&work->target_x = *(VecSt03 *)&actor->x;
    Vec_move_by_heading(&work->target_x, &Actor26_r1_ahead_fixed, actor->heading, 0x100, 0, 0);
    actor->life = 0x80;
    actor->life_max = 0x80;
    actor->life_before = 0x80;
    actor->body_box = Actor26_r1_body_box;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 3;
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Actor26_r1_play((AnimActor *)actor);
}

extern void (*Actor26_r1_act_tbl[])(AnimActor *);

/* Mode 1, each frame: saves the last pose, runs the action of byte 9 (bit 0 of the flags at 0x348 sends it
 * back to action 0), starts the animation in 0xAC if it changed else steps it, shadows and lists. */
void Actor26_r1_play(AnimActor *actor) {
    ACTOR26_R1_WORK *bytes = (u8 *)actor;

    bytes->prev_anim = bytes->anim_no;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    bytes->color = 0x4210;
    bytes->state.random = rand();
    Actor26_r1_act_tbl[actor->step](actor);
    if (bytes->state.work_flags & 1) {
        actor->step = 0;
        *(s16 *)&bytes->step = 0;
        bytes->state.work_flags &= 0xFFFE;
    }
    if (bytes->prev_anim != bytes->anim_no) {
        Obj_anim_set(actor, bytes->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Obj_solid_add(actor, 3, -1, 0);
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
 *    `andi 0xffff` when u16 (Npc_act_patrol_wait).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Trap mode 2: frees the actor. */
void Actor26_r1_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor26_r1_act_wait(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

/* Walks to a fixed point (sound 0x10C on steps), raises scene flag 0x606, then stays there playing
 * animation 8 each time the text system raises flag 0x200000. */
void Actor26_r1_act_walk(ACTOR26_R1_WORK *actor) {
    ACTOR26_R1_STATE *work = &actor->state;
    s32 dx, dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 1;
        actor->speed_x = 0x3C;
        actor->turn_speed = 0x20;
        actor->state.target_x = -0xBBB;
        actor->state.target_y = -1;
        actor->state.target_z = 0x53B;
    case 1:
        actor->heading = ((u16)actor->heading
            + Vec_turn_step(&actor->x, &work->target_x, actor->heading, actor->turn_speed)) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, actor->speed_x, 0, 0);
        if (actor->anim_mark == 1) {
            Sound_call(0x10C, 0, 0);
        }
        dx = actor->x - work->target_x;
        dz = actor->z - work->target_z;
        if (dx * dx + dz * dz < 0x800) {
            actor->anim_no = 0;
            actor->speed_x = 0;
            actor->turn_speed = 0;
            actor->step++;
            Sce_flag_on(0x606);
        }
        break;
    case 2:
        if (Moji_flag & 0x200000) {
            actor->step++;
            actor->anim_no = 8;
        }
        break;
    case 3:
        if (actor->anim_end < 0) {
            actor->step--;
            actor->anim_no = 0;
        }
        break;
    }
}

RODATA_FILE(01);
typedef struct { s16 x, y, z, pad; } Vec_8010DE18;

/* Turns toward the object whose id is in byte 0xC and raises scene flag 0x606, then walks to where the
 * object of byte 0xD stood and raises the flag again. */
void Actor26_r1_act_turn_walk(ACTOR26_R1_WORK *obj) {
    ACTOR26_R1_WORK *actor = (u8 *)obj;
    ACTOR26_R1_STATE *work = &actor->state;
    s32 dx, dz;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->anim_no = 1;
        actor->speed_x = 0x3C;
        actor->turn_speed = 0x20;
        actor->step++;
        *(Vec_8010DE18 *)&work->target_x = *(Vec_8010DE18 *)(((u8 *(*)(s32))Obj_work_get)(actor->face_id) + 0x14);
    case 1:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, &work->target_x, actor->heading, actor->turn_speed);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        if (actor->anim_mark == 1) {
            ((void (*)(s32, s32, s32))Sound_call)(0x10C, 0, 0);
        }
        if (turn == 0) {
            ((void (*)(s32))Sce_flag_on)(0x606);
            actor->step++;
        }
        break;
    case 2:
        actor->step++;
        *(Vec_8010DE18 *)&work->target_x = *(Vec_8010DE18 *)(((u8 *(*)(s32))Obj_work_get)(actor->walk_id) + 0x14);
    case 3:
        actor->heading = ((u16)actor->heading
            + ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(&actor->x, &work->target_x, actor->heading, actor->turn_speed)) & 0xFFF;
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed_x, 0, 0);
        if (actor->anim_mark == 1) {
            ((void (*)(s32, s32, s32))Sound_call)(0x10C, 0, 0);
        }
        dx = actor->x - work->target_x;
        dz = actor->z - work->target_z;
        if (dx * dx + dz * dz < 0x800) {
            actor->anim_no = 0;
            actor->speed_x = 0;
            actor->turn_speed = 0;
            actor->step++;
            ((void (*)(s32))Sce_flag_on)(0x606);
        }
        break;
    case 4:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor26_r1_act_speak(ACTOR26_R1_WORK *arg) {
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
        if (((ACTOR26_R1_WORK *)actor_8010A914)->anim_end < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

extern void (*Actor39_r1_mode_tbl[])(AnimActor *);
void Shadow_queue_obj(AnimActor *, s32, s32, s32);

/* Saves the previous pose, runs the routine of byte 8, then draws the shadow and steps the animation.
 * The first call only counts itself and does not animate. */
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
void Talk_start(void *, s32, s32, s32);
void Actor39_r1_init(ACTOR39_R1_WORK *arg0);
s32 Actor39_r1_talk_try();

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

/* By the step in byte 9: waits to be examined, then after the camera move queues a conversation with the
 * message in byte 0xC. Choice 0 clears story flag 0x1FF and resets Sce_area_step; any other choice
 * releases the player and waits to be examined again. */
void Actor39_r1_mode0(void *obj) {
#define actor ((Actor_8010E198 *)obj)
    Player_8010E198 *player = (Player_8010E198 *)&Player_work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))Actor39_r1_init)(actor);
        actor->step++;
        break;
    case 1:
        if (((s32 (*)(void *))Actor39_r1_talk_try)(actor) != 0) {
            actor->step++;
        }
        break;
    case 2:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 5, 0, actor->item);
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
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
#undef actor
}

extern s32 Actor39_r1_examine_box;

/* Setup: model, scale 0x200, on the floor, no body box, no life, animation 3, step 0. */
void Actor39_r1_init(ACTOR39_R1_WORK *actor) {
    s16 floorY;

    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_speed = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = (s32) (floorY << 0x10);
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = &Actor39_r1_examine_box;
    Obj_anim_set((StageActor *) actor, 3, 0);
    actor->step = 0;
}

struct PL_WORK2;
extern struct PL_WORK2 Player_work;
s16 Vec_turn_step(void *, void *, s16, s16);
extern CameraActor *Player_examine_obj;
extern s32 Camera_pitch;
extern CameraTarget Actor39_r1_talk_look_pos;
s32 Vec_heading(void *, void *);
void Camera_shot_start(CameraTarget *, s32, s32, s32);

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor39_r1_talk_try(CameraActor *actor) {
    CameraPlayer *player = (CameraPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = CAMERA_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Actor39_r1_talk_look_pos.x = actor->head.x;
        Actor39_r1_talk_look_pos.y = actor->head.y - 0x20;
        Actor39_r1_talk_look_pos.z = actor->head.z;
        Camera_shot_start(&Actor39_r1_talk_look_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the routine of byte 8, then draws the shadow and steps the animation.
 * The first call only counts itself and does not animate. */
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

/* Init: 100 above the floor, keeps that start point at 0x364, forward speed 0x10, random turn rate
 * (-8 to 7) and a random time (1 to 127 frames) to wander. */
void Actor4E_init(ACTOR4E_WORK *actor) {
    s32 startY;

    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    actor->turn_limit = 0x80;
    actor->flags |= 2;
    actor->turn_rate = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x01800180;
    *(s32 *)&actor->scale_z = 0x180;
    actor->color = 0x4210;
    actor->body_box = 0;
    startY = Obj_ground_height_get(actor) - 0x64;
    actor->y = startY;
    actor->y_fixed = startY << 16;
    *(VecSt03 *)&actor->state.home_x = *(VecSt03 *)&actor->x;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->speed_x = 0x10;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->action_timer = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->first_frame_done = 0;
}

void Actor4E_hover_move(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    Actor4E_hover_move(actor);
}

/* Return: if byte 0xD is 0, or the start point is nearer than byte 0xD (units of 128), wander again at
 * once; else turn toward the start point while moving until it is under 256 away, then wander again. */
void Actor4E_return(ACTOR4E_WORK *actor) {
    u8 *pos = &actor->x;
    u8 *home = &actor->state.home_x;

    actor->home_dist = Vec_distance((PathPoint *)pos, (PathPoint *)home) >> 7;
    switch (actor->act) {
    case 0:
        if (actor->home_dist < actor->roam_range || actor->roam_range == 0) {
            goto arrive;
        }
        actor->act++;
        break;
    case 1:
        actor->heading = ((u16)actor->heading + Vec_turn_step(pos, home, actor->heading, actor->turn_limit)) & 0xFFF;
        if (actor->home_dist < 2) {
arrive:
            Actor4E_wander_set((BOSS_WORK *)actor);
            actor->mode = 1;
            actor->act = 0;
        }
        break;
    }
    Actor4E_hover_move((SpinningActor *)actor);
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
 *    `andi 0xffff` when u16 (Npc_act_patrol_wait).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Trap mode 2: frees the actor. */
void Actor4E_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void Actor4E_hover_move(SpinningActor *obj) {
    extern u16 Actor4E_bob_tbl[];
#define actor ((Actor_8010E820 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))Map_outside_check)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    bob = Actor4E_bob_tbl[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + bob;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + bob;
            actor->rise = 0x10;
        } else {
            actor->y += bob;
        }
    }
}
#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

extern s32 (*Actor62_mode_tbl[])();

/* Actor 0x62 each frame: keeps the last position and angles, runs the routine of its mode, steps
 * the animation (not on the frame byte 0xB is still 0), queues the shadow, and except in mode 7
 * queues it as a solid object. In play it keeps at +0x35C a point 30 above itself (reader not
 * found). Ends by clearing the hit word at +0x354. */
void Actor62_main(ACTOR62_WORK *actor) {
    ACTOR62_FROM_348 *st;

    *(AnimVector *)&actor->prev_x = *(AnimVector *)&actor->x;
    *(AnimFixed *)&actor->prev_x_fixed = *(AnimFixed *)&actor->x_fixed;
    *(AnimVector *)&actor->prev_pitch = *(AnimVector *)&actor->pitch;
    actor->anim_prev = actor->anim_no;
    Actor62_mode_tbl[actor->mode](actor);
    st = (u8 *)actor + 0x348;
    if (actor->anim_wait != 0) {
        Obj_anim_step((void *)actor);
    } else {
        actor->anim_wait++;
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x30, 0x200, 0);
    }
    if (actor->mode != 7) {
        Obj_solid_add((void *)actor, 2, -1, 0);
    }
    if (actor->mode == 1) {
        *(AnimVector *)&st->above_point[0] = *(AnimVector *)&actor->x;
        st->above_point[1] -= 0x1E;
    }
    st->hit_word = 0;
}

extern u8 Actor62_examine_box[];
extern u8 Actor62_body_box[];
extern u16 Actor62_scale_tbl[];
typedef struct { u8 b[8]; } Bytes8_8010EAB4;

/* Sets up actor 0x62: model, scale from byte 0xE, floor height, and the start point at +0x36C. The
 * variant picks the start: 0 plays (mode 1), 1 waits for the player to come near (mode 3), 2 stays
 * hidden until it runs off from the player (mode 7). */
void Actor62_init(ACTOR62_WORK *actor) {
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    actor->turn_rate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->scale_x = actor->scale_y = actor->scale_z = Actor62_scale_tbl[actor->scale_no];
    actor->color = 0x4210;
    actor->body_box = Actor62_body_box;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    *(Bytes8_8010EAB4 *)&actor->home_pos[0] = *(Bytes8_8010EAB4 *)&actor->x;
    actor->examine_box = Actor62_examine_box;
    actor->player_range = 0x7FFFFFFF;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->speed_x = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->airborne = 0;
    actor->scale_no = 0;
    actor->xF = 0;
    actor->mode = 0;
    actor->act = 0;
    actor->step = 0;
    actor->anim_wait = 0;
    actor->unk_348 = 0;
    actor->hit_word = 0;
    actor->unk_358 = 0;
    switch (actor->variant) {
    case 0:
    default:
        Obj_anim_set((StageActor *)actor, 1, 0);
        actor->mode = 1;
        break;
    case 1:
        Obj_anim_set((StageActor *)actor, 3, 0);
        actor->mode = 3;
        break;
    case 2:
        Obj_anim_set((StageActor *)actor, 2, 0);
        actor->mode = 7;
        actor->flags &= 0xFD;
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
 *    `andi 0xffff` when u16 (Npc_act_patrol_wait).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Trap mode 2: frees the actor. */
void Actor62_free(void) {
    ((void (*)())Actor_free)();
}

RODATA_FILE(03);
u32 Obj_distance(struct PL_WORK2 *, StageActor *);
s32 Vec_distance(PathPoint *from, PathPoint *to);
void Actor62_turn_rate_set(ACTOR62_WORK *work, s32 flags);
s32 Actor62_talk_try(CameraActor *actor);
void Actor62_fall_move(OBJ_WORK *actor, s32 flags);
void Actor62_wall_turn_try(BOSS_WORK *work, s32 enable);
s32 Actor62_player_block_try(ACTOR62_WORK *arg0);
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

/* Mode 1, walking about. A hit with bit 0x20000000 lowers the deeds meter and goes to mode 6;
 * being examined goes to mode 4 (talk). Steps 0 and 1: walk, faster when the player is nearer than
 * 300; beyond the range of byte 0xD from the start point go to step 10; now and then pause (steps
 * 2 and 3). Steps 10, 11 and 15: turn to the start point and go towards it for a time. Step 20:
 * turn to the heading kept in walk. The countdown of steps 3 and 15 is written twice on purpose:
 * for the match, stage-3 code sits after stage 15 and sharing it changes register use. */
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
    if (Actor62_talk_try((CameraActor *)actor) != 0) {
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
        if ((u8)Actor62_player_block_try((StageActor *)actor) == 0) {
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
        floor = Obj_map_collide((FlyingActor *)actor);
        Actor62_fall_move((u8 *)actor, floor);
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
        Actor62_turn_rate_set((u8 *)actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        Actor62_wall_turn_try((BOSS_WORK *)actor, floor);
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
        if ((u8)Actor62_player_block_try((StageActor *)actor) == 0) {
            break;
        }
    case 15:
        Obj_move_by_heading((FlyingActor *)actor, actor->speed, 0, 0);
        Actor62_fall_move((u8 *)actor, Obj_map_collide((FlyingActor *)actor));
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

/* Mode 3: waits until the player is nearer than 300, plays animation 4 once and then goes to play
 * (mode 1). */
void Actor62_wait_near(StageActor *actor) {
    u32 distance;
    s32 step;

    distance = Obj_distance(&Player_work, actor);
    step = actor->step;
    *(u32 *)((u8 *)actor + 0x350) = distance;
    switch (step) {
    case 0:
        if (distance < 0x12C) {
            Obj_anim_set(actor, 4, 0);
            actor->padA[1] = 0;
            actor->step = actor->step + 1;
        }
        break;
    case 1:
        if ((s8)actor->pad7C[0x2B] < 0) {
            Obj_anim_set(actor, 0, 0);
            actor->pad1[7] = 1;
            actor->step = 0;
            actor->padA[1] = 0;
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

/* Mode 4, talk: shows the message numbered by byte 0xC, waits for it to close, then ends the
 * camera shot and gives the player control back before going to play. In stage 0x12, message 0,
 * when the low byte of Moji_flag is then 0, it takes steps 20 to 22 instead: the actor is hidden,
 * story flag 0x238 is set and the actor is freed. */
void Actor62_talk(Actor_8010F060 *actor) {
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

/* Mode 5: goes straight back to play (mode 1, action 0). What sets mode 5 is unknown. */
void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

extern u16 Player_heading;
void Vec_map_reflect();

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

/* Mode 6, hurt: slides along the player's heading at speed 0x200, slowing by 0x18 each frame and
 * bouncing off walls, until the animation ends; then back to play. It is put back where it was
 * last frame when more than 0x1000 from its start point, and does not move at all while bit 25 of
 * the hit word is set. */
void Actor62_hurt(Actor_8010F248 *actor) {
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
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))Vec_map_reflect)(&actor->speed, hit);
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
        ((void (*)(void *, s32))Actor62_fall_move)(actor, hit);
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
s32 Pl_control_take_try(void *);
void Pl_control_return(void *);
void Talk_start(void *, s32, s32, s32);

/* Mode 7, the variant that starts hidden: once the player can be taken into mode 3 (scripted) and
 * no screen fade runs, it shows message 5, appears 50 above the player and runs off at heading
 * 0xA8C, falling to the floor. When the message has ended it releases the player, sets story flag
 * 0x239 and goes to play; it is not freed. */
void Actor62_run_off(Actor_8010F474 *actor) {
    State_8010F474 *work = &actor->work;
    Player_8010F474 *player = (Player_8010F474 *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (Pl_control_take_try(player) != 0) {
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
            Talk_start(&actor->pos, 2, 0, 5);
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
        Actor62_fall_move((u8 *)actor, Obj_map_collide((FlyingActor *)actor));
        if (Talk_work == 0) {
            Pl_control_return(player);
            player->flags |= 2;
            Sce_flag_on(0x239);
            actor->state = 1;
            actor->routine = 0;
        }
        break;
    }
}

/* Updates the turn added to the heading each walking frame: random when the map test hit nothing,
 * +0x10 for hit bits 0x500, reversed for 0xA00, else unchanged. */
void Actor62_turn_rate_set(ACTOR62_WORK *actor, s32 flags) {
    s32 rate = (u16)actor->walk_turn;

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
    actor->walk_turn = rate;
}

extern CameraTarget Actor62_talk_look_pos;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_8010F734;

/* When this actor is the one the player is examining: hides the player, takes away control, points
 * a camera shot at the actor's point at +0x180 and returns 1. Returns 0 otherwise. */
s32 Actor62_talk_try(CameraActor *actor) {
    CameraActor *target = Player_examine_obj;
    PlayerHead_8010F734 *player = (PlayerHead_8010F734 *)&Player_work;

    if (target == actor) {
        ((struct { CameraActor *p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_8010F734 *)&Player_work)->state |= 0x40;
        Actor62_talk_look_pos.x = target->head.x;
        Actor62_talk_look_pos.y = target->head.y - 0x20;
        Actor62_talk_look_pos.z = target->head.z;
        Camera_shot_start(&Actor62_talk_look_pos, 0x100, Vec_heading((u8 *)player + 0x14, &target->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Lets the actor fall: adds 4 to the fall speed and moves it down, stopping at the floor. Map hit
 * bit 0x1000 puts it on the floor at once. */
void Actor62_fall_move(OBJ_WORK *actor, s32 hit) {
    s32 floor = Obj_ground_height_get(actor);
    s32 speed, y;

    if (!(hit & 0x1000)) {
        speed = (u16)actor->speed_y + 4;
        y = (u16)actor->y + speed;
        actor->y = y;
        actor->speed_y = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    actor->y = floor;
    actor->speed_y = 0;
done:
    actor->y_fixed = actor->y << 16;
}

/* While the walk keeps hitting the map, counts those frames; past 60 it sets the target heading to
 * about the opposite one and sends the actor to step 20 to turn there. The count is not cleared by
 * frames without a hit. */
void Actor62_wall_turn_try(BOSS_WORK *actor, s32 hit) {
    if (hit) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            actor->step = 0x14;
        }
    }
}

/* Hop update: copies the pose, samples the path, then advances the step timer or finishes the hop. */
s32 Obj_aim_bearing_flags(StageActor *, void *, s16 *, void *);
extern u8 Player_aim_point[];

/* Holds the actor back when the player is within 100 and not behind it: puts it back at last
 * frame's position and stands; after more than 60 frames so, it walks again and turns about (step 20). Returns 0
 * while held, else 1. */
s32 Actor62_player_block_try(ACTOR62_WORK *actor) {
    u8 local[16];
    s16 shifts[3];
    u8 waited;

    if (actor->player_range < 0x64) {
        *(ActorVec16 *)&actor->aim_point[0] = *(ActorVec16 *)&actor->head_x;
        *(ActorVec16 *)Player_aim_point = *(ActorVec16 *)Player_pos;
        shifts[0] = 2;
        shifts[1] = 9;
        shifts[2] = 4;
        if (!(Obj_aim_bearing_flags(actor, &Player_work, shifts, local) & 0x10)) {
            *(ActorVec16 *)&actor->x = *(ActorVec16 *)&actor->prev_x;
            *(ActorVec32 *)&actor->x_fixed = *(ActorVec32 *)&actor->prev_x_fixed;
            if (actor->anim_no != 0) {
                Obj_anim_set(actor, 0, 0);
                actor->anim_wait = 0;
            } else {
                waited = actor->anim_wait + 1;
                actor->anim_wait = waited;
                if (waited >= 0x3D) {
                    Obj_anim_set(actor, 1, 0);
                    actor->act = 0x14;
                    actor->goal_heading = ((u16)actor->heading + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void Effect00_piece_play(EFFECT00_WORK *actor) {
    u8 *parent = actor->emitter;
    s8 step;
    s32 level;

    if (--actor->brightness == 0 || parent[8] == 2) {
        actor->brightness = 0;
        actor->mode++;
    }
    step = actor->size_growth;
    level = actor->brightness;
    actor->sprite_color = level + (level << 8) + (level << 16) + 0x2E000000;
    actor->sprite_size += step;
    actor->y += actor->rise_speed;
}

/* Mode 0 of an emitter's piece: makes it visible, moves to mode 1 and runs mode 1 once. */
void Effect00_piece_init(void *record) {
    EFFECT_WORK *piece = record;

    piece->flags |= 2;
    piece->mode++;
    ((void (*)(void *))Effect00_piece_play)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect00_free(void) {
    Effect_free();
}

/* Entry: runs the mode routine of byte 8. */
void Effect00_v1_mode_run(EFFECT_WORK *actor) {
    Effect00_v1_mode_tbl[actor->mode]();
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void Effect00_emitter_run(EFFECT00_WORK *work) {
    s32 unused[1];
    s32 i;
    EFFECT00_WORK *part;

    if (++work->spawn_count == 8) {
        part = Effect_alloc();
        if (part != NULL) {
            part->flags = 1;
            part->variant = 1;
            part->enable = work->enable;
            part->xC = 0;
            part->brightness = (rand() & 7) * 2 + 0x40;
            part->x = (u16)work->x + (rand() & 0xF);
            part->y = (u16)work->y;
            part->z = (u16)work->z + (rand() & 0xF);
            part->sprite_texture = 0x3D48004E;
            part->sprite_u = ((rand() & 3) << 5) + 0x20;
            part->sprite_v = 0;
            part->sprite_size = (s8)((u8 *)work)[0xE];
            part->size_growth = (u8)work->size_growth;
            part->rise_speed = work->rise_speed;
            part->emitter = work;
            for (i = 0; i < work->pending_runs; i++) {
                Effect00_v1_mode_run(part);
            }
            work->pending_runs = 0;
            work->spawn_count = rand() & 3;
        }
    }
}

void Effect00_emitter_run(EFFECT00_WORK *work);

/* Effect 0x00: variant 1 runs the routine of its mode. Any other variant is an emitter that makes
 * those every few frames, and is freed when its mode is set to 2. */
void Effect00_main(EFFECT_WORK *work) {
    if (work->variant == 1) {
        Effect00_v1_mode_run(work);
    } else if (work->mode != 2) {
        Effect00_emitter_run(work);
    } else {
        ((void (*)(void *))Effect_free)(work);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
    s32 pad[1];
    s32 i;
    EFFECT00_WORK *work = Effect_alloc();

    if (work != NULL) {
        work->flags = 1;
        work->kind = 0;
        work->variant = 0;
        work->xC = 0;
        work->piece_size = type;
        work->size_growth = variant;
        work->x = position[0];
        work->y = position[1];
        work->z = position[2];
        work->pending_runs = frames;
        if (flag != 0) {
            work->enable |= 0x20;
        } else {
            work->enable &= 0xDF;
        }
        work->rise_speed = param;
        for (i = 0; i < frames; i++) {
            Effect00_emitter_run(work);
        }
    }
    return work;
}

void ScaleMatrix(void *, s32 *);
void RotMatrix(void *, void *);
extern void (*Shot0C_mode_tbl[])(AnimActor *);

/* Entry of shot kind 0x0C: keeps last frame's pose, runs the mode routine, builds the model matrix at
 * scale 0x200, queues the shadow and the test against solid objects. */
void Shot0C_main(AnimActor *actor) {
    s32 scale[4];
    SHOT0C_WORK *bytes = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    bytes->model_color = 0x808080;
    bytes->state.random = rand();
    Shot0C_mode_tbl[actor->routine](actor);
    RotMatrix(&bytes->pitch, (u8 *)bytes + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((u8 *)bytes + 0x8C, scale);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 0);
    }
    Obj_solid_add(actor, 1, -1, 0x01000008);
}

void Shot0C_play(SHOT0C_WORK *);

/* Mode 0: loads the model, starts the action by variant (0: bob; 1 and 2: stay still) and runs one
 * frame of play. */
void Shot0C_init(SHOT0C_WORK *actor) {
    s32 scale[4];
    u8 model_arg;

    model_arg = 0;
    actor->flags |= 6;
    *(AnimVector *)&actor->draw_x = *(AnimVector *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    Obj_model_set((s32)actor, (s32)&model_arg);
    actor->life = 0x400;
    actor->state.work_flags = 0;
    actor->body_box = 0;
    switch (actor->variant) {
    case 0:
        actor->mode = 1;
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        break;
    case 1:
        actor->mode = 1;
        actor->act = 1;
        *(s16 *)&actor->step = 0;
        break;
    case 2:
        actor->mode = 1;
        actor->act = 1;
        *(s16 *)&actor->step = 0;
        break;
    }
    actor->model_color = 0x808080;
    *(s32 *)&actor->state.work_flags = 0;
    RotMatrix(&actor->pitch, (u8 *)actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((u8 *)actor + 0x8C, scale);
    Shot0C_play(actor);
}

void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern void (*Shot0C_act_tbl[])(u8 *);

/* Mode 1: runs the action (byte 9), then adds a hit sphere of radius 0x30 if bit 2 of the word at
 * 0xBC is set, and clears that word. What sets the bit is unknown. */
void Shot0C_play(SHOT0C_WORK *actor) {
    u8 *hit_words = &actor->state.work_flags;

    Shot0C_act_tbl[actor->act](actor);
    *(AnimVector *)&actor->draw_x = *(AnimVector *)&actor->x;
    if (actor->state.work_flags & 2) {
        Hit_sphere_add(&actor->x, 0x30, 0, 0x8000, actor->id, hit_words, 0x0500000A, 0, 0x80);
    }
    *(s32 *)&actor->state.work_flags = 0;
}

/* Mode 2: gives the shot's slot back. */
void Shot0C_free(void) {
    Shot_free();
}

void Vec_fixed_to_short(void *, void *);
extern u8 Shot0C_bob_accel_tbl[];

/* Action: rises, slowing to a stop, then bobs up and down, changing the vertical acceleration every
 * 32 frames from a table of four. */
void Shot0C_act_bob(SHOT0C_WORK *actor) {
    SHOT0C_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->state.timer = 0x40;
        actor->speed_y = -0x40;
        actor->accel_y = 1;
        actor->state.bob_step = 0;
    case 1:
        if (actor->speed_y != 0) {
            actor->speed_y += actor->accel_y;
            actor->y_fixed += actor->speed_y << 12;
            Vec_fixed_to_short(&actor->x_fixed, &actor->x);
            break;
        }
        actor->step++;
        work->timer = 0;
    case 2:
        if (--work->timer < 0) {
            work->bob_step = ((u16)work->bob_step + 1) & 3;
            actor->accel_y = (s8)Shot0C_bob_accel_tbl[work->bob_step];
            work->timer = 0x1F;
        }
        actor->speed_y += actor->accel_y;
        actor->y_fixed += actor->speed_y << 12;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        break;
    }
}

/* Does nothing. */
void Shot0C_act1(void) {
}

#include "stage_st03_waypoint.h"

extern WaypointSt03 Shot0C_goal_tbl[];

/* Action: turns toward and moves to a goal point picked by byte 0xC (speed picked by byte 0xD) and
 * stops moving once within that goal's radius. */
void Shot0C_act_fly_to(SHOT0C_WORK *actor) {
    s32 dx, dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->speed_x = Shot0C_goal_tbl[actor->speed_no].speed;
        actor->state.goal_x = Shot0C_goal_tbl[actor->goal_no].x;
        actor->state.goal_y = Shot0C_goal_tbl[actor->goal_no].y;
        actor->state.goal_z = Shot0C_goal_tbl[actor->goal_no].z;
    case 1:
        actor->heading = ((u16)actor->heading
            + ((s16 (*)(void *, void *, s16, s32))Vec_turn_step)(&actor->x, &actor->state.goal_x, actor->heading, Shot0C_goal_tbl[actor->goal_no].turnRate)) & 0xFFF;
        Obj_move_by_heading((FlyingActor *)actor, actor->speed_x, 0, 0);
        dx = actor->x - actor->state.goal_x;
        dz = actor->z - actor->state.goal_z;
        if (dx * dx + dz * dz < Shot0C_goal_tbl[actor->goal_no].radius) {
            actor->step++;
        }
        break;
    case 2:
        break;
    }
}

/* Action: plays sound 0x156 and rises faster and faster for 131 frames, then stays. */
void Shot0C_act_rise(SHOT0C_WORK *actor) {
    switch (actor->step) {
    case 0:
        actor->step++;
        actor->state.timer = 0x82;
        actor->speed_y = -0x10;
        actor->accel_y = -4;
        Sound_call(0x156, 0, 0);
    case 1:
        actor->speed_y += actor->accel_y;
        actor->y_fixed += actor->speed_y << 12;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        if (--actor->state.timer < 0) {
            actor->step++;
        }
        break;
    case 2:
        break;
    }
}

#include "stage_st03_pose.h"
extern void (*Shot0E_mode_tbl[])(u8 *);
void RotMatrixYXZ(void *, void *);

/* Entry of the shot: keeps last frame's pose, runs the mode routine, rebuilds the model matrix
 * at scale 0x200 and queues the test against solid objects. */
void Shot0E_main(SHOT0E_WORK *actor) {
    s32 scale[4];

    *(St03Vec *)&actor->prev_x = *(St03Vec *)&actor->x;
    *(St03Fix *)&actor->prev_x_fixed = *(St03Fix *)&actor->x_fixed;
    *(St03Vec *)&actor->prev_pitch = *(St03Vec *)&actor->pitch;
    actor->random_value = rand();
    Shot0E_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->pitch, &actor->model_matrix[0]);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(&actor->model_matrix[0], scale);
    Obj_solid_add(actor, 1, -1, 0x1000008);
}

extern u8 Shot0E_init_body_box[];

/* Mode 0: faces the eighth turn given by byte 0xC, loads the model, sets its body box and starts
 * action 0 of play. */
void Shot0E_init(SHOT0E_WORK *actor) {
    s32 scale[4];

    *(St03Vec *)&actor->last_pos[0] = *(St03Vec *)&actor->x;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 4;
    actor->heading = (actor->xC << 9) & 0xE00;
    Obj_model_set((s32)actor, 0);
    actor->action_flags = 0;
    *(s32 *)&actor->wait_timer = 0;
    RotMatrixYXZ(&actor->pitch, &actor->model_matrix[0]);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(&actor->model_matrix[0], scale);
    actor->life = 0x400;
    actor->body_box = Shot0E_init_body_box;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 0;
    *(u16 *)&actor->step = 0;
    actor->model_color = 0x808080;
}

extern void (*Shot0E_act_tbl[])(u8 *);

/* Mode 1: shows the object once flag 4 (Sce_flag_test) is set, runs the action (byte 9) and goes
 * back to action 0 when the action raises bit 1 of the word at 0xBC. */
void Shot0E_play(SHOT0E_WORK *actor) {
    if (Sce_flag_test(4)) {
        actor->flags |= 2;
    }
    Shot0E_act_tbl[actor->act](actor);
    *(St03Vec *)&actor->last_pos[0] = *(St03Vec *)&actor->x;
    if (actor->action_flags & 1) {
        actor->act = 0;
        *(u16 *)&actor->step = 0;
        actor->action_flags &= 0xFFFE;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot0E_free(void) {
    Shot_free();
}

/* Action: stays still for 30 frames, then raises the done bit, so it starts over until something
 * else changes the action. */
void Shot0E_act_wait(SHOT0E_WORK *actor) {
    u16 *flags = (u16 *)(&actor->action_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->wait_timer = 0x1E;
        actor->speed_x = 0;
        actor->speed_y = 0;
        actor->speed_z = 0;
    case 1:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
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

/* Action: drives along a list of rectangles (one of two lists, by bit 0x40 of byte 0xF), steering to
 * each in turn, faster when far and slower when near, and ends at the last one. Every fourth frame it
 * leaves four puffs at offsets picked at random from four sets. */
void Shot0E_act_follow_path(void *arg) {
    extern Area_801107FC Shot0E_route_tbl[];
    extern Area_801107FC Shot0E_route_alt_tbl[];
    extern Vec16_801107FC Shot0E_puff_pos_offset_tbl[][4];
    extern Vec32_801107FC Shot0E_puff_fixed;
    extern Vec16_801107FC Shot0E_steer_target;
    extern Vec16_801107FC Shot0E_puff_pos;
    extern u8 Shot0E_last_index;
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
            Shot0E_last_index = 4;
        } else {
            actor->speedX = 0x240;
            Shot0E_last_index = 5;
        }
        actor->step = 0x16;
        actor->speedZ = 0;
        work->index = 1;
    case 1:
        if (actor->options & 0x40) {
            area = &Shot0E_route_alt_tbl[work->index];
        } else {
            area = &Shot0E_route_tbl[work->index];
        }
        Shot0E_steer_target.x = area->x;
        Shot0E_steer_target.y = 0;
        Shot0E_steer_target.z = area->z;
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Shot0E_steer_target, actor->angle, 0x20);
        actor->speedZ = turn * 4;
        actor->bank = (u16)(turn * 8) >> 4;
        actor->angle = (actor->angle + turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, 0, actor->speedZ);
        dx = actor->pos.x - (area->x - (area->width >> 1));
        dz = actor->pos.z - (area->z - (area->depth >> 1));
        if (dx < area->width && dz < area->depth) {
            if (work->index == Shot0E_last_index) {
                work->flags |= 1;
                actor->speedX = 0;
                actor->speedY = 0;
                actor->speedZ = 0;
                actor->tilt = 0;
                actor->bank = 0;
            }
            work->index++;
        }
        Shot0E_steer_target.x -= actor->pos.x;
        Shot0E_steer_target.z -= actor->pos.z;
        if (Shot0E_steer_target.x * Shot0E_steer_target.x + Shot0E_steer_target.z * Shot0E_steer_target.z > 0x4000) {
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
            Shot0E_puff_pos = actor->pos;
            Shot0E_puff_fixed = actor->fixed;
            n = i * 8 + (work->kind & 3) * 32;
            ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&Shot0E_puff_pos, &Shot0E_puff_fixed, actor->angle, (*(Vec16_801107FC *)(n + (u8 *)Shot0E_puff_pos_offset_tbl)).x, (*(Vec16_801107FC *)(n + (u8 *)Shot0E_puff_pos_offset_tbl)).y, (*(Vec16_801107FC *)(n + (u8 *)Shot0E_puff_pos_offset_tbl)).z);
            puff->x = Shot0E_puff_pos.x;
            puff->y = Shot0E_puff_pos.y;
            puff->z = Shot0E_puff_pos.z;
        }
    }
}

/* Shot kind 0x11: variant (byte 3) picks between the one that drives a path (0) and the one that
   stands still (1): placed so, or changed to it once the path is done. */
void Shot11_main(SHOT_WORK *shot) {
    Shot11_variant_tbl[shot->variant]();
}

extern void (*Shot11_path_mode_tbl[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void Obj_solid_add(void *, s32, s32, s32);

/* Variant 0 of shot kind 0x11, the path driver: saves the last position, runs the mode (byte 8),
   rebuilds the matrix at 1/8 size, queues itself in the solid-object list and queues a shadow. */
void Shot11_path_main(SHOT11_WORK *actor) {
    s32 scale[3];

    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Shot11_path_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->pitch, &actor->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->matrix[0], scale);
    *(ActorVec16 *)&actor->model_pos[0] = *(ActorVec16 *)&actor->x;
    if (actor->flags & 1) {
        Obj_solid_add(actor, 1, -1, 0x01000008);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((AnimActor *)actor, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 Shot11_examine_box[];
void Shot11_path_play(SHOT11_WORK *actor);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    ((SHOT11_WORK *)p)->life = 0x400;
    ((SHOT11_WORK *)p)->body_box = Shot11_body_box;
    ((SHOT11_WORK *)p)->examine_box = Shot11_examine_box;
    ((SHOT11_WORK *)p)->mode = 1;
    ((SHOT11_WORK *)p)->act = 0;
    ((SHOT11_WORK *)p)->model_color = 0x808080;
    ((SHOT11_WORK *)p)->state.blocked_bits = 0xF;
    ((SHOT11_WORK *)p)->state.xEF[0] = 0;
    ((SHOT11_WORK *)p)->state.low_life_warned = 0;
    ((SHOT11_WORK *)p)->state.hint_shown = 0;
    ((SHOT11_WORK *)p)->state.hint_no = 0;
    Shot11_path_play(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void Shot11_path_init(SHOT11_WORK *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)&actor->model_pos[0] = *(Bytes8_80110D70 *)&actor->x;
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->accel_x = 2;
    Obj_model_set((s32)actor, 0);
    actor->state.path_point = 1;
    actor->state.speed_top = 0x140;
    RotMatrixYXZ(&actor->pitch, &actor->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->matrix[0], scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 Player_life;
extern u16 Player_life_max;
extern void (*Shot11_path_act_tbl[])();
extern u8 Shot11_hint_tbl[];
s32 MojiTaskExec2(s32, s32);
s32 Pl_control_take_try(void *);

/* Play routine of the path driver (held still while byte 0xC is set): updates the blocked bits and
   runs the action. Shows a message once when the player's life is under half and up to three in turn
   when the player's hurt side goes negative. Examining it shows message 0x13 and goes to mode 3. */
void Shot11_path_play(SHOT11_WORK *actor) {
    SHOT11_STATE *work = &actor->state;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if ((s8)actor->xC != 0) {
        return;
    }
    Shot11_blocked_update(actor);
    Shot11_path_act_tbl[actor->act](actor);
    if (actor->state.low_life_warned == 0 && Player_life < (s16)Player_life_max / 2 && !(Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        actor->state.low_life_warned = 1;
    }
    if (work->hint_shown != 0 && player->flags71 >= 0) {
        work->hint_shown = 0;
    }
    if (player->flags71 < 0 && work->hint_shown == 0 && !(Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, Shot11_hint_tbl[work->hint_no]);
        hint = work->hint_no;
        work->hint_shown = 1;
        if (hint != 2) {
            work->hint_no = hint + 1;
        }
    }
    if (player->held == actor) {
        player->held = 0;
        if (!(Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            Pl_control_take_try(player);
            MojiTaskExec2(0, 0x13);
            actor->mode = 3;
            actor->act = 0;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_path_free(void) {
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

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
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
        ((void (*)(void *))Pl_control_return)(&Player_work);
    }
}
#undef actor

extern PathPoint Shot11_path_tbl[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Path action: turns at once to face the next path point, stores the length of that stretch and
   starts driving (action 1). */
void Shot11_path_act_aim(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &Shot11_path_tbl[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&Shot11_path_tbl[actor->pathIndex - 1], &Shot11_path_tbl[actor->pathIndex]);
}

/* Path action: speeds up to the top speed and drives. When the distance to the point starts to grow
   it takes the next point: action 2 to turn to it, or at point 13 action 3 to stop there. */
void Shot11_path_act_drive(SHOT11_WORK *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = actor->speed_x;
    if (speed != actor->state.speed_top) {
        actor->speed_x = speed + (u16)actor->accel_x;
    }
    Obj_move_by_heading(actor, actor->speed_x, 0, 0);
    Shot11_block_break_try((BOSS_WORK *) actor);
    actor->state.prev_point_distance = actor->state.point_distance;
    dist = Vec_distance((PathPoint *) (&actor->x), &Shot11_path_tbl[actor->state.path_point]);
    actor->state.point_distance = dist;
    if (actor->state.prev_point_distance < dist) {
        if (++actor->state.path_point == 0xD) {
            actor->act = 3;
            actor->accel_x = 0x200;
            Sound_call2(0x180, (&actor->x));
        } else {
            actor->act = 2;
            angle = Vec_heading((&actor->x), &Shot11_path_tbl[actor->state.path_point]) & 0xFFF;
            actor->state.goal_heading = angle;
            diff = __builtin_abs(actor->heading - angle) & 0xFFF;
            actor->state.heading_gap = diff;
            if (diff >= 0x800) {
                actor->state.heading_gap = 0x1000 - diff;
            }
            actor->state.half_heading_gap = actor->state.heading_gap / 2;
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
    Shot11_path_act_point(actor)

/* Path action: turns toward the new heading 0x14 a frame, the short way round, while driving on;
   on arrival it runs action 3. It compares the whole turn with half of it and neither changes here,
   so it slows down through any turn above 0 (possibly a fault of the original).
   The arrival is written out in all four arms and the frame has 40 unused bytes: both for the match. */
void Shot11_path_act_turn(Actor_80109974 *actor) {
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
    Shot11_block_break_try(actor);
    patrol->heading = Vec_heading(actor->pos, &Shot11_path_tbl[patrol->point]) & 0xFFF;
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
        Shot11_path_act_aim((void *)actor); \
        actor->stage = 0

/* Path action at a path point: points 5 7 and 10 wait while that place is blocked, 2 shows messages
   around a wait, 12 talks, backs up and then charges at top speed 0x400, and after point 13 it brakes to a
   stop, becomes variant 1 and sets the game-exit stage and area. Others just drive on.
   The three waits are written out three times for the match. */
void Shot11_path_act_point(ScriptedActor_80111524 *actor) {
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
                Shot11_path_act_aim((void *)actor);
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
                    Vec_distance(&Shot11_path_tbl[script->pathIndex - 1], &Shot11_path_tbl[script->pathIndex + 1]);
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
        Shot11_path_act_aim((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 Shot11_path_point_tbl[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(SHOT11_WORK *work) {
    SHOT11_STATE *st = &work->state;
    u8 *pos;

    if (work->speed_x != 0x140) {
        work->speed_x += (u16)work->accel_x;
    }
    if (work->heading != 0x800) {
        work->heading -= 0xA;
        if (work->heading < 0x800) {
            work->heading = 0x800;
        }
    }
    pos = &work->x;
    Vec_move_by_heading(pos, &work->x_fixed, work->heading + 0x800, work->speed_x, 0, 0);
    Shot11_block_break_try((void *)work);
    st->point_distance = Vec_distance((void *)pos, (void *)Shot11_path_point_tbl[st->path_point]);
    if (st->point_distance < 0x25D) {
        st->prev_point_distance = st->point_distance = Vec_distance((void *)pos, (void *)Shot11_path_point_tbl[st->path_point - 1]);
        work->act = 3;
        st->wait_timer = 0x3C;
        st->speed_top = 0x400;
        work->speed_x = 0;
    }
}

/* Breaks a map block the object runs into (power 0x8000) and then sets story flags 0x30 and 0x31C
   with a sound. */
void Shot11_block_break_try(BOSS_WORK *work) {
    void *hit = Obj_map_hit_check();

    if (hit != 0) {
        Map_hit_life_get(work);
        Map_break_hit(hit, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* The work area starts with four object pointers; clears blocked bit i (byte 0xEE) once object i is
   no longer of kind 0x33. */
void Shot11_blocked_update(SHOT11_WORK *shot) {
    if (((OBJ_WORK *)shot->state.blocker_0)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFE);
    }
    if (((OBJ_WORK *)shot->state.blocker_1)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFD);
    }
    if (((OBJ_WORK *)shot->state.blocker_2)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFB);
    }
    if (((OBJ_WORK *)shot->state.blocker_3)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xF7);
    }
}

extern void (*Shot11_examine_mode_tbl[])();

/* Variant 1 of shot kind 0x11, standing still: saves the last position, runs the mode (byte 8),
   rebuilds the matrix at 1/8 size, queues itself in the solid-object list and queues a shadow. */
void Shot11_examine_main(SHOT11_WORK *actor) {
    s32 scale[3];

    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Shot11_examine_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->pitch, &actor->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->matrix[0], scale);
    *(ActorVec16 *)&actor->model_pos[0] = *(ActorVec16 *)&actor->x;
    if (actor->flags & 1) {
        Obj_solid_add(actor, 1, -1, 0x20000008);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((AnimActor *)actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(SHOT11_WORK *actor) {
    *(Bytes8_80111CAC *)&actor->model_pos[0] = *(Bytes8_80111CAC *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set((s32)actor, 0);
    actor->body_box = Shot11_body_box;
    actor->examine_box = Shot11_examine_box;
    if (actor->examinable != 0) {
        actor->mode = 3;
    } else {
        actor->mode = 1;
    }
    actor->step = 0;
    actor->model_color = 0x808080;
}

extern u16 Player_heading;
extern s8 Game_stage_no;
extern s8 Game_support_menu_request;
extern s32 Moji_flag;
void Talk_start(void *, s32, s32, s32);

/* Mode 1 of the standing variant. Examined while the player's heading is within 0x180 of its own: asks
   for the support menu (1 in byte 0x81 of the game work). In stage 0x1B it first shows message 0xD2,
   a choice, and asks for the menu only if the first answer is taken. */
void Shot11_examine_play(SHOT_WORK *actor) {
    s32 flag;
    s32 diff;

    if (Game_stage_no == 0x1B) {
        if (actor->step == 0) {
            if ((void *)Player_examine_obj == actor) {
                Player_examine_obj = NULL;
                diff = ((Player_heading & 0xFFF) - (*(u16 *)&actor->heading & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(Moji_flag & 0x08000000)) {
                    Talk_start(&Player_work, 0, 0, 0xD2);
                    actor->step = 1;
                }
            }
        } else {
            flag = Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    Game_support_menu_request = 1;
                    actor->step = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor->step = 0;
                }
            }
        }
    } else {
        if ((void *)Player_examine_obj == actor) {
            Player_examine_obj = NULL;
            diff = ((Player_heading & 0xFFF) - (*(u16 *)&actor->heading & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                Game_support_menu_request = 1;
            }
        }
    }
}

extern s8 Talk_work;
/* Mode 3 of the standing variant: when examined, shows the message numbered by byte 0xC, and can be
   examined again once the message has closed. */
void Shot11_examine_talk(SHOT11_WORK *actor) {
    PLAYER_WORK *player = (u8 *) &Player_work;

    switch (actor->step) {
    case 0:
        actor->step++;
        *(s32 *)&actor->speed_x = 0;
        *(s32 *)&actor->speed_z = 0;
    case 1:
        if (player->examine_obj == actor) {
            Talk_start(&actor->x, 0, 0, (s8)actor->xC);
            actor->step++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            actor->step = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_examine_free(void) {
    Shot_free();
}

extern void (*Shot15_mode_tbl[])(AnimActor *);

/* Shot kind 0x15 (texture SH1500): saves the last pose, puts a random number at 0xBE, runs the mode,
   rebuilds the matrix at 1/8 size and queues itself in the solid-object list. */
void Shot15_main(AnimActor *actor) {
    s32 scale[4];
    SHOT15_WORK *a = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    a->random_value = rand();
    Shot15_mode_tbl[actor->routine](actor);
    RotMatrixYXZ(&a->pitch, &a->draw_matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&a->draw_matrix[0], scale);
    if (actor->flags & 1) {
        ((void (*)(void *, s32, s32))Obj_solid_add)(actor, 1, -1);
    }
}

void Shot15_play(SHOT15_WORK *);
extern u8 Shot15_body_box[];
extern u8 Shot15_examine_box[];

/* Takes a model and hit box, zeroes motion, sets life 0x400 and goes to mode 1 action 0. */
void Shot15_init(SHOT15_WORK *actor) {
    s32 scale[4];

    *(AnimVector *)&actor->draw_x = *(AnimVector *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set((s32)actor, 0);
    actor->own_flags = 0;
    *(s32 *)&actor->action_timer = 0;
    RotMatrixYXZ(&actor->pitch, &actor->draw_matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->draw_matrix[0], scale);
    actor->life = 0x400;
    actor->body_box = Shot15_body_box;
    actor->examine_box = Shot15_examine_box;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    actor->draw_color = 0x808080;
    Shot15_play(actor);
}

extern void (*Shot15_act_tbl[])(u8 *);

/* Runs the action and copies the position for drawing; bit 0 of 0xBC, set by an action that is
   done, sends it back to action 0. */
void Shot15_play(SHOT15_WORK *actor) {
    Shot15_act_tbl[actor->act](actor);
    *(St03Vec *)&actor->draw_x = *(St03Vec *)&actor->x;
    if (actor->own_flags & 1) {
        actor->act = 0;
        *(u16 *)&actor->step = 0;
        actor->own_flags &= 0xFFFE;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot15_free(void) {
    Shot_free();
}

/* Waits to be examined, shows the message numbered by byte 0xC, and can be examined again once
   the message has closed. */
void Shot15_act_talk(SHOT15_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action_timer = 0;
        *(s32 *)&actor->speed_x = 0;
        *(s32 *)&actor->speed_z = 0;
    case 1:
        if (player->examine_obj == actor) {
            Talk_start(&actor->x, 0, 0, (s8)actor->xC);
            actor->step++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            actor->step--;
        }
        break;
    }
}

s32 Sight_probe_check(s32, s32);

/* True when the sight probe (at 0xCC) reports the player as seen along this object's heading. */
s32 Shot1A_sight_check(s32 shot) {
    return Sight_probe_check(shot + 0xCC, shot) != 0;
}

s32 Sight_probe_check(s32, s32);

/* True when the sight probe (at 0xCC) no longer reports the player as seen. */
s32 Shot1A_lost_check(s32 shot) {
    return Sight_probe_check(shot + 0xCC, shot) == 0;
}

void Sight_probe_init(void *, s32, s32);
extern u8 Shot1A_flyer_body_box[];
/* Init of shot kind 0x1A, a flyer: model and hit box, random heading, sight probe, draw size 0x200,
   and records the floor height and its own height over it (at least 0x82 up).
   When it has to be lifted it stores +0x82 where up is negative: possibly a fault of the original. */
void Shot1A_init(SHOT1A_WORK *actor) {
    u8 *work = &actor->state.sight_probe[0];
    s32 floor;

    actor->flags |= 6;
    Obj_model_set((s32) actor, 0);
    actor->body_box = Shot1A_flyer_body_box;
    actor->airborne = 1;
    actor->knocked_back = 0;
    actor->speed_x = 0;
    actor->heading = rand() & 0xFFF;
    actor->model_color = 0x808080;
    actor->state.size = 0x02000000;
    Sight_probe_init(work, 1, -0x60);
    actor->state.hit_state = 0;
    actor->state.hit_word = 0;
    actor->state.bob_phase = rand() & 0xFFF;
    floor = Obj_ground_height_get(actor);
    actor->state.floor_y = floor;
    if ((s16) floor - 0x82 < actor->y) {
        actor->y = floor - 0x82;
        actor->state.floor_offset = 0x82;
    } else {
        actor->state.floor_offset = actor->y - floor;
    }
    ((SHOT1A_STATE *)work)->unk_E2 = -0x82;
    actor->mode++;
}

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);

/* Waiting: bobs on a sine wave and turns on the spot while it slows to a stop, following the floor
   height in steps of 10. Goes to action 1 when it sees the player. */
void Shot1A_act_wait(SHOT1A_WORK *work) {
    SHOT1A_STATE *fly = &work->state;
    s16 floor;
    s16 diff;

    if (Shot1A_sight_check((s32)work) != 0) {
        work->act = 1;
        work->speed_y = 0;
        work->fly_heading = (u16)work->heading;
    }
    work->state.bob_phase += 0x22;
    work->y_fixed = ((work->state.floor_y + work->state.floor_offset) << 16) + rsin(work->state.bob_phase) * 0x190;
    work->heading = ((u16)work->heading + 0x14) & 0xFFF;
    work->speed_x -= 5;
    if (work->speed_x < 0) {
        work->speed_x = 0;
    }
    Vec_move_by_heading(&work->x, &work->x_fixed, work->fly_heading, work->speed_x, 0, 0);
    if (Obj_map_collide((void *)work) == 0) {
        floor = Obj_ground_height_get(work);
        diff = floor - (u16)work->state.floor_y;
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                fly->floor_y += 10;
            } else {
                fly->floor_y -= 10;
            }
        } else {
            fly->floor_y = floor;
        }
        work->y_fixed = ((fly->floor_y + fly->floor_offset) << 16) + rsin(fly->bob_phase) * 0x190;
        Vec_fixed_to_short(&work->x_fixed, &work->x);
    }
}

void Angle_wall_reflect();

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

/* Chasing: bobs, climbs or sinks toward the player's height, turns toward the player by 0x20 a
   frame and speeds up to 160. It follows the floor in steps of 10 and turns away from walls; back to
   action 0 when it loses sight. `here` is never read, and the step variable and the order of the
   limit test are there for the match. */
void Shot1A_act_chase(Actor_801125F8 *actor) {
    Vec16_801125F8 here;
    s32 unused[4];
    Work_801125F8 *work = &actor->work;
    Player_801125F8 *player = (Player_801125F8 *)&Player_work;
    Vec16_801125F8 *pos;
    s32 hit;
    s32 step;
    s16 ground, d;

    if (((s32 (*)(void *))Shot1A_lost_check)(actor) != 0) {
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
    hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    if (hit == 0) {
        ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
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
        ((void (*)(void *, s32))Angle_wall_reflect)(&actor->heading, hit);
    }
}
#undef ABS_801125F8

/* Dying: spins and flies off if byte 0xC is 1, while its size grows from 0x200; after six frames it
   makes a blast, throws out its pickups and goes to mode 2. */
void Shot1A_act_die(SHOT1A_WORK *actor) {
    EFFECT80_WORK *blast;

    if (actor->knocked_back == 1) {
        actor->heading += 0x190;
        actor->pitch += 0x190;
        Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->fly_heading, 0x200, 0, 0);
    }
    if ((actor->state.size += 0x330000) > 0x2FFFFFF) {
        blast = (u8 *)Effect_alloc();
        if (blast != 0) {
            blast->flags = 5;
            blast->kind = 0x80;
            blast->variant = 0x42;
            *(VecSt03 *)&blast->pos_x = *(VecSt03 *)&actor->x;
        }
        actor->mode = 2;
        Obj_drops_spawn(actor, &actor->x);
    }
    Obj_map_collide((void *)actor);
}

s16 Vec_heading_coords(s32, s32, s16, s16);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 (*Shot1A_act_tbl[])();

/* Mode 1: reads the hits received and goes to action 2 (with a knock-back heading for hit bit
   0x20000000), runs the action, then adds its hit sphere and clears the received word. */
void Shot1A_play(SHOT1A_WORK *shot) {
    s32 hits;
    s32 hits2;
    SHOT1A_STATE *work;

    hits = shot->state.hit_word;
    work = &shot->state.sight_probe[0];
    if (hits != 0) {
        if (hits & 0x20000000) {
            shot->knocked_back = 1;
            shot->act = 2U;
            shot->fly_heading = Vec_heading_coords(0, 0, shot->state.hit_from_x, shot->state.hit_from_z);
        }
        if (shot->state.hit_word & 0x02000000) {
            shot->act = 2U;
        }
        hits2 = shot->state.hit_word;
        if ((hits2 & 0x08000000) && (hits2 & 0xFFFFFF)) {
            shot->act = 2U;
        }
    }
    Shot1A_act_tbl[shot->act](shot);
    Hit_sphere_add(&shot->x, 0x20, 0, 0x8000, (s32) shot->id, &work->hit_word, 0x04080000, 0x800000, 0);
    work->hit_word = 0;
}

/* Mode 2: gives the shot's slot back. */
void Shot1A_free(void) {
    Shot_free();
}

void MulMatrix();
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

/* Entry of shot kind 0x1A: saves the last pose, runs the mode, rebuilds the matrix (scaled by the
   size at 0xE6, then turned) and queues a shadow under it. */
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

/* Entry: runs the mode routine of byte 8. */
void Small_obj0B_main(SMALL_OBJ_WORK *actor) {
    Small_obj0B_mode_tbl[actor->mode]();
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(SMALL_OBJ0B_WORK *actor) {
    s32 *face;

    actor->flags |= 6;
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    RotMatrixY(actor->quarter_turns << 0xA, actor->rotation);
    actor->color = 0x808080;
    actor->mode++;
    face = Model_face_get((s32)actor->model_data, 0x10000);
    PRIM = face;
    switch (actor->variant) {
    case 0:
        *face = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *face = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *face = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *face = 0x87D087E7;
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

/* Full height: when the player is on the same map cell value as this object and story flag 0x7B1 is
   set, starts the 24 frames of shrinking (mode 2). */
void Small_obj0B_play(SMALL_OBJ0B_WORK *obj) {
    s32 cell;

    cell = Map_cell_get(&obj->x);
    if ((cell == Map_cell_get(Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        obj->shrink_timer = 0x18;
        obj->mode++;
    }
}

extern u8 Small_obj0B_face_v_step_tbl[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(SMALL_OBJ0B_WORK *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj->shrink_timer != 0) {
        obj->shrink_timer--;
        obj->rotation[0] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[2] = 0x1000;
        obj->rotation[3] = 0;
        obj->rotation[4] = 0x1000;
        *(s16 *)&obj->rotation[2] = (obj->shrink_timer << 0xC) / 24;
        RotMatrixY(obj->quarter_turns << 0xA, obj->rotation);
        for (i = 0; i < 4; i++) {
            face = obj->first_face + i * 0xC;
            face[1] += Small_obj0B_face_v_step_tbl[i][0];
            face[3] += Small_obj0B_face_v_step_tbl[i][1];
            face[5] += Small_obj0B_face_v_step_tbl[i][2];
            face[7] += Small_obj0B_face_v_step_tbl[i][3];
        }
    } else {
        obj->mode++;
    }
}

/* Shrunk away: once the player is on the same map cell value and story flag 0x7B1 is clear, goes
   to mode 4 to grow back. */
void Small_obj0B_hidden(ENEMY_WORK *obj) {
    if (Map_cell_get(obj->name) == Map_cell_get(Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            obj->routine++;
            obj->step = 0;
        }
    }
}
