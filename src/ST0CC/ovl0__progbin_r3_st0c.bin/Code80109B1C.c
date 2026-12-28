#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "auto_draft.h"

/* Split from Code80100BB0.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor10_talker_run and no later than Shot11_path_act_point. */

extern void (*Small_obj15_v1_move_tbl[])(void);
extern void (*Effect0F_mode_tbl[])(void);
extern void (*Small_obj15_v0_act_tbl[])(void);

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

/* Views of the actor struct used by the ST0C step/sweep handlers. Kept as
 * separate typedefs (rather than merged into WORK/ACTOR_WORK) because only the
 * OFFSETS matter and separate views cannot shift each other's fields. */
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
s16 x;
s16 y;
s16 z;
s16 unk6;
u16     x16;
s8      routine_0;
s16 x0;
s16 x4;
s16 x6;
s16 x8;
s16 xC;
s16 xE;
void Shot_free(void);
void Effect_free(void);

extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);
extern u8 Moji_flag[8];
s32 MojiTaskExec2(s32, s32);
void Sound_call2(s32, s16 *);
void Obj_move_by_heading(void *, s16, s16, s16);
s32 Vec_distance(void *, void *);
void Shot11_path_act_aim(void *);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80109B1C;
extern PathPoint_80109B1C Shot11_path_point_prev_tbl[];

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80109B1C;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint_80109B1C pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80109B1C script;
} ScriptedActor_80109B1C;

#define TALKING_80109B1C (*(s32 *)&Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80109B1C(bit) \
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
void Shot11_path_act_point(ScriptedActor_80109B1C *actor) {
    PathScript_80109B1C *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80109B1C) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80109B1C) {
                actor->stage++;
                Cd_xa_seek(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80109B1C) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                Shot11_path_act_aim((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80109B1C(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80109B1C(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80109B1C(8);
            Cd_xa_seek(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80109B1C) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    Vec_distance((void *)&Shot11_path_point_prev_tbl[script->pathIndex], (void *)&Shot11_path_point_prev_tbl[script->pathIndex + 2]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80109B1C) {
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

#ifndef STAGE_VEC_PAIR_H
#define STAGE_VEC_PAIR_H
#include "types.h"
typedef struct { s16 x, y, z, pad; } StepVec16;
typedef struct { s32 x, y, z, pad; } StepVec32;
#endif

#include "stage_actor_update.h"

extern void (*Shot11_examine_mode_tbl[])(u8 *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 1 of shot kind 0x11: keeps the last position and angles, runs the mode,
   builds the matrix, then queues the object for the test against solid objects
   (flag bit 0) and its shadow (flag bit 1). */
void Shot11_examine_main(SHOT11_WORK *actor) {
    s32 scale[3];

    *(StepVec16 *)&actor->prev_x = *(StepVec16 *)&actor->x;
    *(StepVec32 *)&actor->prev_x_fixed = *(StepVec32 *)&actor->x_fixed;
    *(StepVec16 *)&actor->prev_pitch = *(StepVec16 *)&actor->pitch;
    Shot11_examine_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->pitch, &actor->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->matrix[0], scale);
    *(StepVec16 *)&actor->model_pos[0] = *(StepVec16 *)&actor->x;
    if (actor->flags & 1) {
        Obj_solid_add((UpdateActor *)actor, 1, -1, 0x20000008);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 Shot11_examine_box[];
void Obj_model_set(s32, s32);
typedef struct { u8 b[8]; } Bytes8_8010A2A4;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(SHOT11_WORK *actor) {
    *(Bytes8_8010A2A4 *)&actor->model_pos[0] = *(Bytes8_8010A2A4 *)&actor->x;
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

#include "stage_npc_actor.h"

extern NpcActor *Player_examine_obj;
extern u8 Moji_flag[8];
extern u8 Player_work[];
void Talk_start(void *, s32, s32, s32);
extern s16 Player_heading;
extern u16 Game_stage_no;
extern u8 Game_support_menu_request;

/* Mode 1 of shot kind 0x11, variant 1: when the player examines it from behind (the two headings
 * within 0x180), sets Game_work byte 0x81. In stage 0x1B it first shows message 0xD2 and sets the
 * byte only if the low byte of Moji_flag is 0 afterwards. */
void Shot11_examine_play(NpcActor *shot) {
    s32 flag;
    s32 angle;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (shot->phase == 0) {
            if (Player_examine_obj == shot) {
                Player_examine_obj = NULL;
                angle = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (angle < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    Talk_start(Player_work, 0, 0, 0xD2);
                    shot->phase = 1;
                }
            }
        } else {
            flag = *(u32 *)&Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    Game_support_menu_request = 1;
                    shot->phase = 0;
                } else if ((flag & 0xFF) == 1) {
                    shot->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == shot) {
            Player_examine_obj = NULL;
            angle = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (angle < 0x300) {
                Game_support_menu_request = 1;
            }
        }
    }
}

extern u8 Player_work[];
void Talk_start(void *, s32, s32, s32);
extern s8 Talk_work;
/* Mode 3 of shot kind 0x11, variant 1: when the player examines it, shows the message numbered in
 * byte 0xC, then waits for the message to end before answering again. */
void Shot11_examine_talk(SHOT11_WORK *shot) {
    PLAYER_WORK *player = Player_work;

    switch (shot->step) {
    case 0:
        shot->step++;
        *(s32 *)&shot->speed_x = 0;
        *(s32 *)&shot->speed_z = 0;
    case 1:
        if (player->examine_obj == shot) {
            Talk_start(&shot->x, 0, 0, (s8)shot->xC);
            shot->step++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            shot->step = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_examine_free(void) {
    Shot_free();
}

void Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(SHOT_WORK *shot) {
    Shot2E_mode_tbl[shot->mode]();
    Obj_mover_add(shot);
}

s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 Player_weapon2_repeat_level, Player_weapon2_special_level;
extern u8 Shot2E_body_box[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_80126990;
typedef struct { s32 x, y, z, pad; } Vec32_80126990;
typedef struct { u16 lo; s16 hi; } Halves_80126990;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 enable;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 range_timer;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_80126990 pos;
    Vec32_80126990 fixed;
    Vec16_80126990 prevPos;
    Vec32_80126990 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *body_box;
    s16 solid_hit;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 hit_word, hit_state;
} Shot_80126990;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_80126990(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Mode 0. With bit 0x40 of the variant clear the shot is the player's (aiming pitch; faster from
 * weapon 2's repeat level 3; spread by its special level), else it keeps its own pitch, has a set
 * spread and starts 1.75 frames ahead. Sets the box and the life from the distance level, then the
 * first effect and attack and sound 0x120.
 * The `case 2` beside `default` and the order of the first five statements and of the three stores
 * into `dir` are there for the match. */
void Shot2E_init(Shot_80126990 *shot) {
    Vec16_80126990 rot;
    Vec32_80126990 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->hit_word = 0;
    shot->hit_state = 0;
    shot->body_box = Shot2E_body_box;
    shot->enable |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        Homing_slot_free(shot->aim);
        rot.x = Camera_aim_pitch();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_80126990(7, 4);
    } else {
        switch (Player_weapon2_special_level) {
        case 0:
            SPREAD_80126990(3, 2);
            break;
        case 1:
            SPREAD_80126990(7, 4);
            break;
        case 2:
        default:
            SPREAD_80126990(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, (s32 *)&dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && Player_weapon2_repeat_level >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->solid_hit = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_80126990 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_80126990 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_80126990 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    Obj_model_set((s32)shot, 0);
    shot->kind = 0x2E;
    shot->range_timer = Weapon_range_get(&Player_work, 2);
    shot->routine++;
    Shot2E_effect_spawn(shot, 0);
    Shot2E_hit_add(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

typedef struct { s32 x, y, z, pad; } ShotFixed;
typedef struct { s16 x, y, z, pad; } ShotVector;
s32 Shot_hit_check(void *, s32);
s32 Shot2E_hit_add(void *);
void Shot2E_effect_spawn(void *arg, s32 variant);

/* Play of shot kind 0x2E: on a hit, removes itself and makes the hit effect. Else moves by its
 * velocity, adds its attack capsule, and vanishes when its time runs out. Variant bit 0x40 says
 * it came from the shot pool, not the player shots. */
void Shot2E_play(SHOT2E_WORK *shot) {
    u8 time;

    if (Shot_hit_check(shot, 0) || shot->solid_hit != 0) {
        if (shot->variant & 0x40) {
            ((s32 (*)())Shot_free)((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    *(ShotFixed *)&shot->prev_x_fixed = *(ShotFixed *)&shot->x_fixed;
    *(ShotVector *)&shot->prev_x = *(ShotVector *)&shot->x;
    time = shot->range_timer;
    shot->range_timer = time + 0xFF;
    if (time != 0) {
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        shot->draw_x = shot->x = ((u16 *)&shot->x_fixed)[1];
        shot->draw_y = shot->y = ((u16 *)&shot->y_fixed)[1];
        shot->draw_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    } else {
        if (shot->variant & 0x40) {
            ((s32 (*)())Shot_free)((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern s8 Player_weapon_left_no;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Adds the shot's attack for this frame: a capsule of radius 0x20 from the place to the point as far
 * ahead as the last place is behind, with weapon 2's attack
 * (0x1000 while player byte 0x171 is 0). Variant bit 0x40 uses its own value and
 * mask. */
s32 Shot2E_hit_add(void *arg) {
    Vec_80126F10 ahead;
    s32 attack = Weapon_attack_get(&Player_work, 2);

    ahead.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    ahead.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    ahead.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (Player_weapon_left_no == 0) {
        attack = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        attack = 0x8000005;
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    }
}

void *Effect_alloc();
typedef struct {
    u8 state, pad1, kind, variant;
    u8 pad4[0x10];
    s16 x, y, z, pad1A;
    s16 startX, startY, startZ, pad22;
    u8 pad24[0xC];
    s16 childX, childY, childZ, pad36;
    u8 pad38[8];
    s32 angle;
    s16 speedX, speedY, speedZ, pad4A;
    u8 pad4C[0x18];
    s16 heading;
} Actor_8010ACA4;

/* Makes effect 0x85 at the shot with its speed and a side angle (heading plus or minus a quarter turn,
 * or none) chosen by the variant. `variant` passed in is 0 at firing and 1 at a hit. */
void Shot2E_effect_spawn(void *arg, s32 variant) {
#define actor ((Actor_8010ACA4 *)arg)
    Actor_8010ACA4 *child = ((void *(*)(void))Effect_alloc)();

    if (child != NULL) {
        child->state = 1;
        child->kind = 0x85;
        child->startX = actor->x;
        child->startY = actor->y;
        child->startZ = actor->z;
        child->childX = actor->speedX;
        child->childY = actor->speedY;
        child->childZ = actor->speedZ;
        if (actor->variant == 0x40) {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x41) {
            child->angle = (actor->heading - 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x42) {
            child->angle = 0xFFFF;
            child->variant = variant + 0x10;
        } else {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant;
        }
    }
}
#undef actor

extern void (*Effect05_mode_tbl[])();
extern void (*Effect05_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect05_main(EFFECT05_WORK *effect) {
    void (*handler)();

    if (effect->is_particle == 0) {
        handler = Effect05_emit_tbl[effect->variant];
    } else {
        handler = Effect05_mode_tbl[effect->mode];
    }
    handler();
}

void *Effect_alloc();
/* Effect 0x05 as an emitter: makes one particle at frame 0 and one at frame 16, then frees itself. */
void Effect05_emit(EFFECT05_WORK *emitter) {
    EFFECT05_WORK *particle;

    if (!(emitter->frame_count & 0xF)) {
        particle = Effect_alloc();
        particle->flags = 3;
        particle->kind = emitter->particle_kind;
        particle->variant = emitter->variant;
        particle->particle_kind = emitter->particle_kind;
        particle->is_particle = 1;
        particle->color_type = (u8)emitter->color_type;
        particle->x = (u16)emitter->x;
        particle->y = (u16)emitter->y;
        particle->z = (u16)emitter->z;
        if ((s8)particle->color_type == 7) {
            particle->sprite_texture = 0x3D48000E;
        } else {
            particle->sprite_texture = 0x3D48002E;
        }
        particle->sprite_color = 0x2E000000;
        particle->sprite_u = 0xA0;
        particle->sprite_v = 0x60;
        particle->sprite_size = 0x10;
        if (particle->variant == 0) {
            particle->frame_count = 0x4E;
        } else {
            particle->frame_count = 0xF0;
        }
    }
    if (emitter->frame_count >= 0x10) {
        ((void (*)(void *))Effect_free)(emitter);
    }
    emitter->frame_count++;
}

extern s32 Effect05_color_unit_tbl[];

/* A particle's mode 0, run every frame: fades its colour in over the first 16 frames. Variant 0 also fades out
 * over the last 32. Byte 0xB counts the life down, then mode 1. */
void Effect05_particle_run(EFFECT05_WORK *arg0) {
    EFFECT05_WORK *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a->variant) {
    case 0:
        c = a->frame_count;
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            a->sprite_color = a->sprite_color - (Effect05_color_unit_tbl[(s8)((u8 *)a)[0xE]] << 2);
        }
        break;
    case 1:
        if (a->frame_count < 0xE1) {
            break;
        }
add:
        a->sprite_color = a->sprite_color + (Effect05_color_unit_tbl[(s8)((u8 *)a)[0xE]] << 3);
        break;
    }
    a->frame_count--;
    if (a->frame_count == 0) {
        a->mode++;
    }
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect05_free(void) {
    Effect_free();
}

/* Entry: runs the mode routine of byte 8. */
void Effect0F_main(EFFECT_WORK *actor) {
    Effect0F_mode_tbl[actor->mode]();
}

#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Play of effect kind 0x0F: fades and grows until its counter runs out, then frees it. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->phase.bytes.life_timer == 0) {
        ((void (*)(void *))Effect_free)(effect);
    } else {
        effect->sprite_color += 0xFFDFDFE0;
        effect->size += 8;
    }
}

#include "stage_color_fade.h"

/* Mode 2: picks red, green or yellow by byte 0xC, then brightens while the size grows by 6 up to 0x20 or more;
 * then sets the size to 0 and stays. */
void Effect0F_grow_brighten(ColorFade *fade) {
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

/* Mode 3: shrinks and fades, and frees the effect once its size is 0 or less. */
void Effect0F_shrink(StageEffect *effect) {
    s16 size = effect->size;

    if (size <= 0) {
        ((void (*)(void *))Effect_free)(effect);
    } else {
        effect->size = size - 8;
        effect->sprite_color -= effect->color_step;
    }
}

/* Mode 4: fades and resizes by the variant each frame until its counter is 0, then frees it. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->act == 0) {
        ((void (*)(void *))Effect_free)(effect);
    } else {
        effect->sprite_color += 0xFFF5F5F6;
        effect->size += effect->xC;
        effect->act--;
    }
}

/* Does nothing. */
void Small_obj15_v0_act0(EVE_WORK *work) {
}

/* Action 1 of small object 0x15 variant 0: X up 2 and Y down 1 a frame; next action when Y reaches
   -0x64. */
void Small_obj15_v0_act_out(SMALL_OBJ_WORK *object) {
    object->x += 2;
    object->y -= 1;
    if (object->y == -0x64) {
        object->act++;
    }
}

/* Does nothing. */
void Small_obj15_v0_act2(EVE_WORK *work) {
}

/* Action 3 of small object 0x15 variant 0: the way back, until Y is 0 again; then action 0. */
void Small_obj15_v0_act_back(SMALL_OBJ_WORK *object) {
    object->x -= 2;
    if (++object->y == 0) {
        object->act = 0;
    }
}

/* Variant 0 of a small object: runs the routine for its action (byte 9). */
void Small_obj15_v0_main(SMALL_OBJ_WORK *obj) {
    Small_obj15_v0_act_tbl[obj->act]();
}

/* Does nothing. */
void Small_obj15_v1_act0_none(EVE_WORK *work) {
}

/* Action 1 of small object 0x15 variant 1: X down 2 and Y up 1 a frame; next action when Y reaches
   0x64. */
void Small_obj15_v1_act_out(SMALL_OBJ_WORK *object) {
    object->x -= 2;
    object->y += 1;
    if (object->y == 0x64) {
        object->act++;
    }
}

/* Does nothing. */
void Small_obj15_v1_act2_none(EVE_WORK *work) {
}

/* Action 3 of small object 0x15 variant 1: the way back, until X is 0 again; then action 0. */
void Small_obj15_v1_act_back(SMALL_OBJ_WORK *object) {
    object->x += 2;
    object->y -= 1;
    if (object->x == 0) {
        object->act = 0;
    }
}

/* Variant 0 of a small object: runs the routine for its action (byte 9). */
void Small_obj15_v1_run(SMALL_OBJ_WORK *obj) {
    Small_obj15_v1_move_tbl[obj->act]();
}

/* Does nothing. */
void Small_obj15_v2_act0_none(EVE_WORK *work) {
}

/* Turns small object 0x15 by 0x11 a frame (the angle at 0xC). */
void Small_obj15_v2_spin(SMALL_OBJ_WORK *object) {
    (*(u16 *)&object->xC) += 0x11;
}

/* Small object 0x15 variant 2: still while byte 9 is 0, turning otherwise. */
void Small_obj15_v2_main(SMALL_OBJ_WORK *object) {
    if (object->act == 0) {
        Small_obj15_v2_act0_none(object);
    } else {
        Small_obj15_v2_spin(object);
    }
}

void MulMatrix(void *, void *);
void func_8007BE08(s32, void *);
extern void (*Small_obj15_variant_tbl[])(u8 *);

#define W4M(p, n) (*(s32 *)((u8 *)(p) + (n)))
/* Frame of small object kind 0x15: sets the model up once, runs the variant's routine and rebuilds
   the matrix from the angle at 0xC. */
void Small_obj15_main(SMALL_OBJ_WORK *object) {
    s32 scale[4];
    s16 spare[4];
    s32 turn[8];
    s32 unused[16];

    if (object->mode == 0) {
        object->flags |= 4;
        Obj_model_set((s32)object, (s32)&object->variant);
        *(s16 *)&object->examine_box = 0;
        object->color = 0x808080;
        object->mode++;
    }
    Small_obj15_variant_tbl[object->variant](object);
    W4M(object, 0x18) = 0x1000;
    W4M(object, 0x1C) = 0;
    W4M(object, 0x20) = 0x1000;
    W4M(object, 0x24) = 0;
    W4M(object, 0x28) = 0x1000;
    W4M(object, 0x2C) = 0;
    W4M(object, 0x30) = 0;
    W4M(object, 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x1000;
    ScaleMatrix(object->rotation, scale);
    turn[0] = 0x1000;
    turn[1] = 0;
    turn[2] = 0x1000;
    turn[3] = 0;
    turn[4] = 0x1000;
    turn[5] = 0;
    turn[6] = 0;
    turn[7] = 0;
    func_8007BE08(*(s16 *)&object->xC, turn);
    MulMatrix(object->rotation, turn);
}

extern s32 (*Small_obj28_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj28_main(SMALL_OBJ28_WORK *bomb) {
    Small_obj28_mode_tbl[bomb->mode]();
    bomb->hit_word = 0;
}

#include "stage_area_sprite.h"
extern u8 Small_obj28_examine_box[];
extern AreaSpriteImage Small_obj28_image_tbl[];
extern AreaSpriteSize Small_obj28_size_tbl[];
void Small_obj_free();
void func_8007BAC8();

/* Init of small object 0x28. Variant 0 gets a model; the others a sprite whose picture is looked
 * up by stage number (freed if the stage has none) and whose size by variant. */
void Small_obj28_init(SMALL_OBJ28_WORK *obj) {
    s32 scale[4];
    u8 i;

    obj->flags |= 2;
    if (obj->variant == 0) {
        obj->flags |= 4;
        Obj_model_set((s32)obj, (s32)(&obj->variant));
        obj->rotation[0] = 0x1000;
        obj->rotation[2] = 0x1000;
        obj->rotation[4] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[3] = 0;
        obj->matrix_x = 0;
        obj->matrix_y = 0;
        obj->matrix_z = 0;
        scale[0] = scale[1] = scale[2] = 0x300;
        ScaleMatrix(obj->rotation, scale);
        func_8007BAC8(0x400, obj->rotation);
        obj->color = 0x808080;
    } else {
        for (i = 0; Small_obj28_image_tbl[i].area != *(s8 *)&Game_stage_no; i++) {
            if (Small_obj28_image_tbl[i].area < 0) {
                Small_obj_free(obj);
                return;
            }
        }
        obj->flags |= 0x28;
        ((SMALL_OBJ28_SPRITE_WORK *)obj)->sprite_u = Small_obj28_size_tbl[obj->variant].width;
        ((SMALL_OBJ28_SPRITE_WORK *)obj)->sprite_v = Small_obj28_size_tbl[obj->variant].height;
        *(s16 *)&obj->rotation[3] = Small_obj28_size_tbl[obj->variant].offsetY;
        ((s16 *)&obj->rotation[3])[1] = Small_obj28_size_tbl[obj->variant].offsetX;
        obj->rotation[0] = 0x808080;
        *(s16 *)&obj->rotation[1] = (u16)obj->x;
        ((s16 *)&obj->rotation[1])[1] = (u16)obj->y;
        *(s16 *)&obj->rotation[2] = (u16)obj->z;
        if (obj->variant != 3) {
            obj->sprite_texture = (((Small_obj28_image_tbl[i].clutY << 6) | (Small_obj28_image_tbl[i].clutX / 16)) << 16)
                | ((Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row);
        } else {
            obj->sprite_texture = (Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row | 0x3EC00000;
            ((u16 *)&obj->rotation[1])[1] -= *(u16 *)&obj->rotation[3];
        }
    }
    obj->examine_box = Small_obj28_examine_box;
    obj->hit_word = 0;
    ((SMALL_OBJ28_SPRITE_WORK *)obj)->unk_4C = 0;
    obj->mode++;
}

#include "stage_effect_pos.h"
void Small_obj28_anim_set(SMALL_OBJ28_SPRITE_WORK *arg0);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Play of small object 0x28: examining it starts mode 2. Animates the sprite (not variant 0 or 3)
 * and adds its hit sphere every frame. */
void Small_obj28_play(SMALL_OBJ28_WORK *obj) {
    EffectPos pos;

    if ((u8 *)Player_examine_obj == obj) {
        obj->mode++;
    }
    if (obj->variant == 0) {
        pos = *(EffectPos *)&obj->x;
    } else {
        pos.x = *(u16 *)&obj->rotation[1];
        pos.y = ((u16 *)&obj->rotation[1])[1];
        pos.z = *(u16 *)&obj->rotation[2];
        pos.pad = 0;
        if (obj->variant != 3) {
            Small_obj28_anim_set(obj);
        }
    }
    Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj->id, &obj->hit_word, 0x4000000, 0, 0x80);
}

RODATA_FILE(01);
void RotMatrixY();
void Sce_flag_on();
s32 Pl_control_take_try();
void Pl_control_return();
void Text_found_start();

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[5];
    u8 step, count;
    u8 padB[0xD];
    s32 matrix[8];
    s16 x, y, z;
} Actor_8010BBD4;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA[2];
    s32 mode;
    u8 pad10[4];
    s16 x, y, z;
    u8 pad1A[0xA7 - 0x1A];
    s8 frame;
    u8 padA8[0x184 - 0xA8];
    s32 held;
    u8 pad188[0x448 - 0x188];
    u8 action;
} Player_8010BBD4;

/* Picking up a story item: takes hold of the player, plays the raise and the message (variant 0
 * shows its model turning above the player), then sets the item's story flag, lets the player go
 * and frees the object. */
void Small_obj28_item_get(void *arg) {
    s32 scale[4];
    Actor_8010BBD4 *actor = arg;
    Player_8010BBD4 *player = (Player_8010BBD4 *)&Player_work;
    extern s32 Small_obj28_message_tbl[];
    extern s32 Small_obj28_flag_tbl[];

    switch (actor->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->state = 3;
            player->step = 0;
            player->mode = 0;
            actor->step++;
        }
        break;
    case 1:
        player->action = 0x34;
        actor->count = 0;
        actor->step++;
        break;
    case 2:
        if (actor->count > 0x10) {
            actor->count = 0;
            actor->flags &= ~2;
            actor->step++;
        } else {
            actor->count++;
        }
        break;
    case 3:
        if (player->frame < 0) {
            ((void (*)(s32, s32, s32, s32))Text_found_start)(2, 0, Small_obj28_message_tbl[actor->kind], 0);
            if (actor->kind == 0) {
                actor->flags |= 2;
                actor->x = player->x;
                actor->y = player->y - 0xC8;
                actor->z = player->z;
            }
            actor->step++;
        }
        break;
    case 4:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            if (actor->kind == 0) {
                actor->matrix[0] = 0x1000;
                actor->matrix[1] = 0;
                actor->matrix[2] = 0x1000;
                actor->matrix[3] = 0;
                actor->matrix[4] = 0x1000;
                actor->matrix[5] = 0;
                actor->matrix[6] = 0;
                actor->matrix[7] = 0;
                scale[0] = scale[1] = scale[2] = 0x400;
                ((void (*)(void *, s32 *))ScaleMatrix)(actor->matrix, scale);
                ((void (*)(s32, void *))func_8007BE08)(0, actor->matrix);
                ((void (*)(s32, void *))RotMatrixY)(actor->count << 4, actor->matrix);
                ((void (*)(s32, void *))func_8007BAC8)(0, actor->matrix);
            }
            actor->count += 10;
        } else {
            if (actor->kind == 0) {
                player->action = 0x35;
                actor->step++;
            } else {
                actor->step = 10;
            }
            actor->flags &= ~2;
        }
        break;
    case 5:
        if (player->frame < 0) {
            actor->step = 10;
        }
        break;
    case 10:
        ((void (*)(s32))Sce_flag_on)(Small_obj28_flag_tbl[actor->kind]);
        ((void (*)(void *))Pl_control_return)(player);
        player->held = 0;
        player->flags |= 2;
        ((void (*)(void *))Small_obj_free)(actor);
        break;
    }
}

/* PARKED: the C form needs a symbol reference (lui %hi + lhu %lo folded) to
 * reproduce the target's 7 words, but ST0C ovl0's linker inputs do not define
 * System_timer (0x1F800002) -- the original baked the address in as a literal,
 * so splat never added it to undefined_syms_auto. A raw-address deref builds the
 * address in a register instead and costs a word (8 vs 7). Needs a symbol added
 * to this chunk's linker inputs; not worth destabilising the build for one fn. */

/* Sets byte 0x22 of the sprite from the frame counter, stepping through four values 0x20 apart. */
void Small_obj28_anim_set(SMALL_OBJ28_SPRITE_WORK *obj) {
    obj->sprite_u = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

