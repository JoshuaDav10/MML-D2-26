#include "common.h"
#include "auto_draft.h"

/* Split from Code80100BB0.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor10_talker_run and no later than Shot11_path_act_point. */

extern void (*D_8010D82C[])(void);
extern void (*Effect0F_mode_tbl[])(void);
extern void (*Small_obj15_v0_act_tbl[])(void);

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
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
extern PathPoint_80109B1C D_8010D730[];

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
                    Vec_distance((void *)&D_8010D730[script->pathIndex], (void *)&D_8010D730[script->pathIndex + 2]);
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
extern u8 D_8010D740[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(u8 *work) {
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
    Shot11_block_break_try((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8010D740[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8010D740[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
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
void Shot11_blocked_update(void *shot) {
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xF7);
    }
}

#ifndef STAGE_VEC_PAIR_H
#define STAGE_VEC_PAIR_H
#include "types.h"
typedef struct { s16 x, y, z, pad; } StepVec16;
typedef struct { s32 x, y, z, pad; } StepVec32;
#endif

#include "stage_actor_update.h"

extern void (*D_8010D728[])(u8 *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 1 of shot kind 0x11: keeps the last position and angles, runs the mode,
   builds the matrix, then queues the object for the test against solid objects
   (flag bit 0) and its shadow (flag bit 1). */
void Shot11_examine_main(u8 *actor) {
    s32 scale[3];

    *(StepVec16 *)(actor + 0x2C) = *(StepVec16 *)(actor + 0x14);
    *(StepVec32 *)(actor + 0x34) = *(StepVec32 *)(actor + 0x1C);
    *(StepVec16 *)(actor + 0x5C) = *(StepVec16 *)(actor + 0x54);
    D_8010D728[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(StepVec16 *)(actor + 0xAC) = *(StepVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        Obj_solid_add((UpdateActor *)actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 D_8010D7B8[];
void Obj_model_set(s32, s32);
typedef struct { u8 b[8]; } Bytes8_8010A2A4;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(u8 *actor) {
    *(Bytes8_8010A2A4 *)(actor + 0xAC) = *(Bytes8_8010A2A4 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(void **)(actor + 0x78) = Shot11_body_box;
    *(void **)(actor + 0x10) = D_8010D7B8;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

#include "stage_npc_actor.h"

extern NpcActor *Player_examine_obj;
extern u8 Moji_flag[8];
extern u8 Player_work[];
void Talk_start(void *, s32, s32, s32);
extern s16 Player_heading;
extern u16 Game_stage_no;
extern u8 D_800C1B91;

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
                    D_800C1B91 = 1;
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
                D_800C1B91 = 1;
            }
        }
    }
}

extern u8 Player_work[];
void Talk_start(void *, s32, s32, s32);
extern s8 Talk_work;
/* Mode 3 of shot kind 0x11, variant 1: when the player examines it, shows the message numbered in
 * byte 0xC, then waits for the message to end before answering again. */
void Shot11_examine_talk(u8 *shot) {
    u8 *player = Player_work;

    switch (shot[0xA]) {
    case 0:
        shot[0xA]++;
        M2C_FIELD(shot, s32 *, 0x44) = 0;
        M2C_FIELD(shot, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == shot) {
            Talk_start(shot + 0x14, 0, 0, M2C_FIELD(shot, s8 *, 0xC));
            shot[0xA]++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            shot[0xA] = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void func_8010A570(void) {
    Shot_free();
}

M2C_UNK Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(void *shot) {
    Shot2E_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    Obj_mover_add(shot);
}

s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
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
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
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
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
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
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = Shot2E_body_box;
    shot->x6 |= 0x20;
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
        switch (D_800B56B8) {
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
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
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
    shot->x7C = 0;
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
    shot->xB = Weapon_range_get(&Player_work, 2);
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
void Shot2E_play(u8 *shot) {
    u8 time;

    if (Shot_hit_check(shot, 0) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        if (shot[3] & 0x40) {
            ((s32 (*)())Shot_free)((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    M2C_FIELD(shot, ShotFixed *, 0x34) = M2C_FIELD(shot, ShotFixed *, 0x1C);
    M2C_FIELD(shot, ShotVector *, 0x2C) = M2C_FIELD(shot, ShotVector *, 0x14);
    time = shot[0xB];
    shot[0xB] = time + 0xFF;
    if (time != 0) {
        M2C_FIELD(shot, s32 *, 0x1C) += M2C_FIELD(shot, s16 *, 0x44) << 8;
        M2C_FIELD(shot, s32 *, 0x20) += M2C_FIELD(shot, s16 *, 0x46) << 8;
        M2C_FIELD(shot, s32 *, 0x24) += M2C_FIELD(shot, s16 *, 0x48) << 8;
        M2C_FIELD(shot, u16 *, 0xAC) = M2C_FIELD(shot, u16 *, 0x14) = M2C_FIELD(shot, u16 *, 0x1E);
        M2C_FIELD(shot, u16 *, 0xAE) = M2C_FIELD(shot, u16 *, 0x16) = M2C_FIELD(shot, u16 *, 0x22);
        M2C_FIELD(shot, u16 *, 0xB0) = M2C_FIELD(shot, u16 *, 0x18) = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        if (shot[3] & 0x40) {
            ((s32 (*)())Shot_free)((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern s8 D_800B5321;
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
    if (D_800B5321 == 0) {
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
void Effect05_main(u8 *effect) {
    void (*handler)();

    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        handler = Effect05_emit_tbl[effect[3]];
    } else {
        handler = Effect05_mode_tbl[effect[8]];
    }
    handler();
}

void *Effect_alloc();
/* Effect 0x05 as an emitter: makes one particle at frame 0 and one at frame 16, then frees itself. */
void Effect05_emit(u8 *emitter) {
    u8 *particle;

    if (!(emitter[0xB] & 0xF)) {
        particle = Effect_alloc();
        particle[0] = 3;
        particle[2] = emitter[0xC];
        particle[3] = emitter[3];
        particle[0xC] = emitter[0xC];
        particle[0xD] = 1;
        particle[0xE] = emitter[0xE];
        *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C);
        *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
        *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20);
        if (*(s8 *)(particle + 0xE) == 7) {
            *(s32 *)(particle + 0x14) = 0x3D48000E;
        } else {
            *(s32 *)(particle + 0x14) = 0x3D48002E;
        }
        *(s32 *)(particle + 0x18) = 0x2E000000;
        particle[0x22] = 0xA0;
        particle[0x23] = 0x60;
        *(s16 *)(particle + 0x24) = 0x10;
        if (particle[3] == 0) {
            particle[0xB] = 0x4E;
        } else {
            particle[0xB] = 0xF0;
        }
    }
    if (emitter[0xB] >= 0x10) {
        ((void (*)(void *))Effect_free)(emitter);
    }
    emitter[0xB]++;
}

extern s32 Effect05_color_unit_tbl[];

/* A particle's mode 0, run every frame: fades its colour in over the first 16 frames. Variant 0 also fades out
 * over the last 32. Byte 0xB counts the life down, then mode 1. */
void Effect05_particle_run(void *arg0) {
    u8 *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a[3]) {
    case 0:
        c = a[0xB];
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - (Effect05_color_unit_tbl[(s8)a[0xE]] << 2);
        }
        break;
    case 1:
        if (a[0xB] < 0xE1) {
            break;
        }
add:
        *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + (Effect05_color_unit_tbl[(s8)a[0xE]] << 3);
        break;
    }
    a[0xB] = a[0xB] - 1;
    if (a[0xB] == 0) {
        a[8] = a[8] + 1;
    }
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect05_free(void) {
    Effect_free();
}

/* Entry: runs the mode routine of byte 8. */
void Effect0F_main(u8 *actor) {
    Effect0F_mode_tbl[actor[0x8]]();
}

#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Play of effect kind 0x0F: fades and grows until its counter runs out, then frees it. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        ((void (*)(void *))Effect_free)(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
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
    s16 size = effect->x24;

    if (size <= 0) {
        ((void (*)(void *))Effect_free)(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: fades and resizes by the variant each frame until its counter is 0, then frees it. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->x9 == 0) {
        ((void (*)(void *))Effect_free)(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Does nothing. */
void func_8010B500(EVE_WORK *work) {
}

/* Action 1 of small object 0x15 variant 0: X up 2 and Y down 1 a frame; next action when Y reaches
   -0x64. */
void Small_obj15_v0_act_out(SWEEP_WORK *object) {
    object->x38 += 2;
    object->x3A -= 1;
    if (object->x3A == -0x64) {
        object->x9++;
    }
}

/* Does nothing. */
void func_8010B54C(EVE_WORK *work) {
}

/* Action 3 of small object 0x15 variant 0: the way back, until Y is 0 again; then action 0. */
void Small_obj15_v0_act_back(SWEEP_WORK *object) {
    object->x38 -= 2;
    if (++object->x3A == 0) {
        object->x9 = 0;
    }
}

/* Variant 0 of a small object: runs the routine for its action (byte 9). */
void Small_obj15_v0_main(u8 *obj) {
    Small_obj15_v0_act_tbl[obj[0x9]]();
}

/* Does nothing. */
void func_8010B5BC(EVE_WORK *work) {
}

/* Action 1 of small object 0x15 variant 1: X down 2 and Y up 1 a frame; next action when Y reaches
   0x64. */
void Small_obj15_v1_act_out(SWEEP_WORK *object) {
    object->x38 -= 2;
    object->x3A += 1;
    if (object->x3A == 0x64) {
        object->x9++;
    }
}

/* Does nothing. */
void func_8010B608(EVE_WORK *work) {
}

/* Action 3 of small object 0x15 variant 1: the way back, until X is 0 again; then action 0. */
void Small_obj15_v1_act_back(SWEEP_WORK *object) {
    object->x38 += 2;
    object->x3A -= 1;
    if (object->x38 == 0) {
        object->x9 = 0;
    }
}

/* Variant 0 of a small object: runs the routine for its action (byte 9). */
void func_8010B640(u8 *obj) {
    D_8010D82C[obj[0x9]]();
}

/* Does nothing. */
void func_8010B67C(EVE_WORK *work) {
}

/* Turns small object 0x15 by 0x11 a frame (the angle at 0xC). */
void Small_obj15_v2_spin(SWEEP_WORK *object) {
    object->xC += 0x11;
}

/* Small object 0x15 variant 2: still while byte 9 is 0, turning otherwise. */
void Small_obj15_v2_main(u8 *object) {
    if (object[0x9] == 0) {
        func_8010B67C(object);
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
void Small_obj15_main(u8 *object) {
    s32 scale[4];
    s16 spare[4];
    s32 turn[8];
    s32 unused[16];

    if (object[8] == 0) {
        object[0] |= 4;
        Obj_model_set((s32)object, (s32)object + 3);
        *(s16 *)(object + 0x10) = 0;
        *(s32 *)(object + 0x40) = 0x808080;
        object[8]++;
    }
    Small_obj15_variant_tbl[object[3]](object);
    W4M(object, 0x18) = 0x1000;
    W4M(object, 0x1C) = 0;
    W4M(object, 0x20) = 0x1000;
    W4M(object, 0x24) = 0;
    W4M(object, 0x28) = 0x1000;
    W4M(object, 0x2C) = 0;
    W4M(object, 0x30) = 0;
    W4M(object, 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x1000;
    ScaleMatrix(object + 0x18, scale);
    turn[0] = 0x1000;
    turn[1] = 0;
    turn[2] = 0x1000;
    turn[3] = 0;
    turn[4] = 0x1000;
    turn[5] = 0;
    turn[6] = 0;
    turn[7] = 0;
    func_8007BE08(*(s16 *)(object + 0xC), turn);
    MulMatrix(object + 0x18, turn);
}

extern s32 (*Small_obj28_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj28_main(void *bomb) {
    Small_obj28_mode_tbl[M2C_FIELD(bomb, u8 *, 8)]();
    M2C_FIELD(bomb, s32 *, 0x48) = 0;
}

#include "stage_area_sprite.h"
extern u8 D_8010D854[];
extern AreaSpriteImage Small_obj28_image_tbl[];
extern AreaSpriteSize Small_obj28_size_tbl[];
M2C_UNK Small_obj_free();
M2C_UNK func_8007BAC8();

/* Init of small object 0x28. Variant 0 gets a model; the others a sprite whose picture is looked
 * up by stage number (freed if the stage has none) and whose size by variant. */
void Small_obj28_init(u8 *obj) {
    s32 scale[4];
    u8 i;

    obj[0] |= 2;
    if (obj[3] == 0) {
        obj[0] |= 4;
        Obj_model_set((s32)obj, (s32)(obj + 3));
        *(s32 *)(obj + 0x18) = 0x1000;
        *(s32 *)(obj + 0x20) = 0x1000;
        *(s32 *)(obj + 0x28) = 0x1000;
        *(s32 *)(obj + 0x1C) = 0;
        *(s32 *)(obj + 0x24) = 0;
        *(s32 *)(obj + 0x2C) = 0;
        *(s32 *)(obj + 0x30) = 0;
        *(s32 *)(obj + 0x34) = 0;
        scale[0] = scale[1] = scale[2] = 0x300;
        ScaleMatrix(obj + 0x18, scale);
        func_8007BAC8(0x400, obj + 0x18);
        *(s32 *)(obj + 0x40) = 0x808080;
    } else {
        for (i = 0; Small_obj28_image_tbl[i].area != *(s8 *)&Game_stage_no; i++) {
            if (Small_obj28_image_tbl[i].area < 0) {
                Small_obj_free(obj);
                return;
            }
        }
        obj[0] |= 0x28;
        obj[0x22] = Small_obj28_size_tbl[obj[3]].width;
        obj[0x23] = Small_obj28_size_tbl[obj[3]].height;
        *(s16 *)(obj + 0x24) = Small_obj28_size_tbl[obj[3]].offsetY;
        *(s16 *)(obj + 0x26) = Small_obj28_size_tbl[obj[3]].offsetX;
        *(s32 *)(obj + 0x18) = 0x808080;
        *(s16 *)(obj + 0x1C) = *(u16 *)(obj + 0x38);
        *(s16 *)(obj + 0x1E) = *(u16 *)(obj + 0x3A);
        *(s16 *)(obj + 0x20) = *(u16 *)(obj + 0x3C);
        if (obj[3] != 3) {
            *(s32 *)(obj + 0x14) = (((Small_obj28_image_tbl[i].clutY << 6) | (Small_obj28_image_tbl[i].clutX / 16)) << 16)
                | ((Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row);
        } else {
            *(s32 *)(obj + 0x14) = (Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row | 0x3EC00000;
            *(u16 *)(obj + 0x1E) -= *(u16 *)(obj + 0x24);
        }
    }
    *(u8 **)(obj + 0x10) = D_8010D854;
    *(s32 *)(obj + 0x48) = 0;
    *(s32 *)(obj + 0x4C) = 0;
    obj[8]++;
}

#include "stage_effect_pos.h"
void Small_obj28_anim_set(void *arg0);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Play of small object 0x28: examining it starts mode 2. Animates the sprite (not variant 0 or 3)
 * and adds its hit sphere every frame. */
void Small_obj28_play(u8 *obj) {
    EffectPos pos;

    if ((u8 *)Player_examine_obj == obj) {
        obj[8]++;
    }
    if (obj[3] == 0) {
        pos = *(EffectPos *)(obj + 0x38);
    } else {
        pos.x = *(u16 *)(obj + 0x1C);
        pos.y = *(u16 *)(obj + 0x1E);
        pos.z = *(u16 *)(obj + 0x20);
        pos.pad = 0;
        if (obj[3] != 3) {
            Small_obj28_anim_set(obj);
        }
    }
    Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj[1], obj + 0x48, 0x4000000, 0, 0x80);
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
void Small_obj28_anim_set(void *obj) {
    M2C_FIELD(obj, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

