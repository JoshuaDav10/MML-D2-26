#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/obj_work.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Npc_mode_tbl[])(u8 *);

s32 Sce_flag_on();
s32 Cd_xa_control();
s32 Sce_skip_check();
s32 Sce_camera_move();
s32 Sce_cue_update();
s32 Camera_reset();
s32 Camera_return_from_last();
s32 Pl_control_take_try();
s32 Pl_control_return();
s32 Moji_task_kill();
s32 Scene61_player_run();
s32 Scene61_cue_start();
s32 Scene61_cue_run();
M2C_UNK Actor_free();
extern u8 Player_work[];

typedef struct { u8 pad0[8]; u8 state; } Object_80104FF4;

typedef struct {
    u8 active, pad1[3];
    u8 step, pad5[0x1F];
    Object_80104FF4 *door;
    Object_80104FF4 *guard;
    u8 pad2C[0xA4 - 0x2C];
    u8 *script;
} Scene_80104FF4;

/* Scene 0x61: waits until the player can be taken over, then runs the scene each frame until the cue
 * list reaches its 0xFF shot. A skip instead closes the message, stops the XA sound, removes the
 * second scene actor, writes 8 to the first one's byte 8 and sets flag 0x52A; the normal end does none
 * of these here. Both ways give the camera and the player back. */
void Scene61_main(void *arg) {
    extern s8 Camera_mode;
    Scene_80104FF4 *scene = arg;
    Object_80104FF4 *other;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(Player_work) != 0) {
            ((void (*)(void *))Scene61_cue_start)(scene);
            ((void (*)(void))Sce_camera_move)();
            scene->step++;
        }
        break;
    case 1:
        if (*scene->script == 0xFF) {
            scene->step++;
        }
        if (((s32 (*)(void))Sce_skip_check)() != 0) {
            scene->step = 10;
        }
    case 2:
        ((void (*)(void *))Scene61_cue_run)(scene);
        ((void (*)(void *))Scene61_player_run)(Player_work);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 2) {
            scene->step = 11;
        }
        break;
    case 10:
        ((void (*)(s32))Moji_task_kill)(0);
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        other = scene->guard;
        ((void (*)(void *))Actor_free)(other);
        other = scene->door;
        other->state = 8;
        ((void (*)(s32))Sce_flag_on)(0x52A);
        scene->step++;
        break;
    case 11:
        ((void (*)(void *))Pl_control_return)(Player_work);
        Camera_mode = 1;
        ((void (*)(void))Camera_return_from_last)();
        scene->active = 0;
        break;
    }
}

extern u16 Game_stage_no;
s32 func_8010D400();
s32 rand(void);
void Obj_anim_set(void *, s32, s32);
void Hit_sphere_add();

typedef struct { s16 x, y, z, pad; } Vec_80105178;
typedef struct { s32 x, y, z, pad; } Fixed_80105178;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad04[4];
    u16 color;
    u8 pad0A[2];
    Vec_80105178 shadowPos;
    s32 shadow;
} Work_80105178;
typedef struct {
    u8 flags;
    u8 layer;
    u8 pad02[6];
    u8 routine;
    u8 pad09[0xB];
    Vec_80105178 pos;
    Fixed_80105178 fixed;
    Vec_80105178 prevPos;
    Fixed_80105178 prevFixed;
    u8 pad44[0x10];
    Vec_80105178 rot;
    Vec_80105178 prevRot;
    u8 pad64[0x48];
    u8 action;
    u8 prevAction;
    u8 padAE[0xB0];
    s16 tint;
    u8 pad160[0x1E8];
    Work_80105178 work;
} Actor_80105178;

/* Entry of an actor (the code another program lists as kind 0x00, routine 0): keeps last frame's pose,
 * runs the mode routine (byte 8), steps the animation, queues the shadow, adds the body's hit sphere
 * and clears its hit word. In stage 5 it runs the townsperson code instead. Nothing in this program
 * calls it. */
void Actor00_main(void *arg) {
    extern void (*Actor00_mode_tbl[])();
    Actor_80105178 *actor = arg;
    Work_80105178 *work;

    if (*(u16 *)&Game_stage_no == 5) {
        ((void (*)())func_8010D400)(arg);
    } else {
        actor->prevAction = actor->action;
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        actor->tint = 0x4210;
        actor->work.random = rand();
        Actor00_mode_tbl[actor->routine](actor);
        work = &actor->work;
        if (actor->prevAction != actor->action) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        } else {
            ((void (*)(void *))Obj_anim_step)(actor);
        }
        if ((actor->flags & 2) && !(work->flags & 0x20)) {
            ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        }
        if ((actor->flags & 1) && (work->flags & 2)) {
            work->shadowPos = actor->pos;
            work->shadowPos.y -= 0x28;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&work->shadowPos, 0x28, 0, 0x8000, actor->layer, &work->shadow, work->color | 0x4000000, 0x800000, 0x80);
        }
        work->shadow = 0;
    }
}

#include "stage_st03_carry.h"

extern u8 **Actor_param_tbl;
void Obj_model_set(s32, s32);
void Obj_anim_set(void *, s32, s32);
void Sight_probe_init(void *, s32, s32);
UpdateActor *Shot_alloc(void);
s32 Obj_ground_height_get(u8 *);

/* Mode 0 of the actor: model, life from Actor_param_tbl, floor height and first action, picked by the
 * high four bits of the variant (byte 3): wait, run straight, three poses, hidden (two ways) or leap
 * back. If byte 0xC is still non-zero it also takes a shot (kind 6) to carry over its head. */
void Actor00_init(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);
    s32 y;
    s32 health;

    actor->flags |= 2;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        actor->rot.x = 0;
        actor->rot.z = 0;
        actor->rot.y = (((u8 *)actor)[0xC] << 9) & 0xE00;
    }
    ((u8 *)actor)[0xC] &= 0xF0;
    *(s32 *)(((u8 *)actor) + 0x64) = 0;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(((u8 *)actor) + 0x158) = 0x2000200;
    *(s32 *)(((u8 *)actor) + 0x15C) = 0x200;
    state->flags = 0xE;
    *(s32 *)(((u8 *)actor) + 0x34C) = 0;
    *(s32 *)(((u8 *)actor) + 0x350) = 0;
    *(s32 *)(((u8 *)actor) + 0x35C) = 0;
    *(s32 *)(((u8 *)actor) + 0x360) = 0;
    Sight_probe_init(((u8 *)actor) + 0x36C, 0, -0x60);
    *(s32 *)(((u8 *)actor) + 0x37C) = 0x7FFFFFFF;
    health = Actor_param_tbl[((u8 *)actor)[2]][8];
    *(s32 *)(((u8 *)actor) + 0x78) = 0;
    *(s16 *)(((u8 *)actor) + 0x6E) = health;
    *(s16 *)(((u8 *)actor) + 0xB0) = health;
    *(s16 *)(((u8 *)actor) + 0xB2) = health;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        y = Obj_ground_height_get(((u8 *)actor));
        actor->pos.y = y;
        actor->fixed.y = y << 16;
    }
    actor->routine = 1;
    switch (((u8 *)actor)[3] & 0xF0) {
    case 0:
        actor->step = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 0x10:
        actor->step = 0xE;
        Obj_anim_set(actor, 1, 0);
        break;
    case 0x20:
        actor->step = 0xD;
        Obj_anim_set(actor, 0xC, 0);
        break;
    case 0x30:
        actor->step = 0x10;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        Obj_anim_set(actor, 0xA, 0);
        break;
    case 0x40:
        actor->step = 0xF;
        ((u8 *)actor)[0xD] = 0;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        Obj_anim_set(actor, 0, 0);
        break;
    case 0x50:
        actor->step = 0xB;
        Obj_anim_set(actor, 0x25, 0);
        break;
    }
    ((u8 *)actor)[3] &= 0xF;
    *(u16 *)(((u8 *)actor) + 0xA) = 0;
    if (*(s8 *)(((u8 *)actor) + 0xC) != 0) {
        state->child = Shot_alloc();
        if (state->child != 0) {
            state->child->flags = 1;
            state->child->kind = 6;
            ((u8 *)state->child)[3] = 0x80;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            state->child->routine = 4;
            *(s32 *)((u8 *)state->child + 0x9C) = 0x20;
            *(s32 *)((u8 *)state->child + 0xA0) = 0x10;
        }
    }
    actor->x15E = 0x4210;
}

s32 Actor00_hurt_pick();
M2C_UNK Actor_free();
s32 Actor00_wander_pick();

typedef struct { s16 x, y, z, pad; } Vec16_80105694;
typedef struct { s32 x, y, z, pad; } Vec32_80105694;

typedef struct {
    u8 pad0[0x14];
    Vec16_80105694 pos;
    Vec32_80105694 fixed;
} Carried_80105694;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 wait;
    u8 padC[0x2C];
    Carried_80105694 *carried;
} Work_80105694;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    s8 holding, repeat;
    u8 padE[6];
    Vec16_80105694 pos;
    u8 pad1C[0x4A];
    s16 stun;
    u8 pad68[6];
    s16 life;
    u8 pad70[0x348 - 0x70];
    Work_80105694 work;
} Actor_80105694;

/* Mode 1: takes a pending hit, runs the action (byte 9) and, when the action raises flag 1, picks the
 * next: die frees the actor; the throw, leap attack and turn lead to chase or run away; a hit reaction
 * leads to turn, or to die with no life left; otherwise chase, run away, wait or walk. Keeps the
 * carried shot above the actor and counts down the wait timer. */
void Actor00_play(void *arg) {
    extern void (*Actor00_act_tbl[])();
    Actor_80105694 *actor = arg;
    Work_80105694 *work = &actor->work;

    if (work->flags & 4) {
        ((void (*)(void *))Actor00_hurt_pick)(actor);
    }
    Actor00_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 8:
            ((void (*)(void *))Actor_free)(actor);
            break;
        case 5:
        case 6:
        case 7:
            if (actor->kind < 2 && actor->holding == 0) {
                actor->routine = 3;
            } else {
                actor->routine = 2;
            }
            break;
        case 9:
        case 10:
        case 11:
            if (actor->life > 0) {
                actor->stun = 0x80;
                actor->routine = 5;
            } else {
                work->flags &= ~4;
                actor->routine = 8;
            }
            break;
        case 13:
        case 14:
            if (actor->repeat != 0) {
                actor->repeat--;
                break;
            }
        default:
            if (work->flags & 0x10) {
                if (actor->kind < 2 && actor->holding == 0) {
                    actor->routine = 3;
                } else {
                    actor->routine = 2;
                }
            } else if (actor->kind & 1) {
                actor->routine = 0;
            } else {
                actor->routine = 1;
                ((void (*)(void *))Actor00_wander_pick)(actor);
            }
            break;
        }
        actor->stage = 0;
        work->flags &= ~1;
    }
    if (actor->holding != 0) {
        work->carried->pos.x = actor->pos.x;
        work->carried->pos.y = actor->pos.y - 0x64;
        work->carried->pos.z = actor->pos.z;
        work->carried->fixed.x = work->carried->pos.x << 16;
        work->carried->fixed.y = work->carried->pos.y << 16;
        work->carried->fixed.z = work->carried->pos.z << 16;
    }
    if (work->wait != 0) {
        work->wait--;
    }
}

M2C_UNK Actor_free();

/* Mode 2: lets go of a carried shot (its mode set to 0) and frees the actor. */
void Actor00_free(ACTOR00_WORK *actor) {
    if (actor->carrying != 0) {
        M2C_FIELD((void *)actor->state.carried_shot, s8 *, 8) = 0;
    }
    Actor_free();
}

void Obj_move_by_heading(void *, s32, s32, s32);
u8 *Effect_alloc(void);
void Obj_drops_spawn(void *, void *);
s32 Obj_map_collide(void *);

/* Action: die. Leaves six puffs at its body points and throws out its pickups, then goes up and down on
 * the spot in three falling bounces, flickering if its life is gone, blinks for some 22 more frames and
 * raises flag 1. */
void Actor00_act_die(ACTOR00_WORK *actor) {
    ACTOR00_STATE *state = &actor->state;
    EFFECT_WORK *piece;
    s16 i;
    u16 *point;
    s32 left;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->state.step_timer = 0x40;
        actor->accel_y = 0x40;
        actor->state.work_flags &= 0xFFFD;
        actor->state.blink_count = 0;
        actor->carrying = 0;
        actor->anim_no = 0;
        actor->accel_x = 0x30;
        for (i = 0; i < 6; i++) {
            piece = Effect_alloc();
            if (piece == 0) {
                break;
            }
            piece->flags = 3;
            piece->kind = 0x83;
            point = (u16 *)((u8 *)actor + i * 8 + 0x180);
            M2C_FIELD(piece, u16 *, 0x1C) = point[0];
            M2C_FIELD(piece, u16 *, 0x1E) = point[1];
            M2C_FIELD(piece, u16 *, 0x20) = point[2];
        }
        ((s8 *)actor)[0xFB] = -1;
        ((s8 *)actor)[0x103] = -1;
        ((s8 *)actor)[0x107] = -1;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        Obj_drops_spawn(actor, (u8 *)actor + 0x180);
    case 1:
        left = (u16)state->step_timer - 1;
        state->step_timer = left;
        if ((s16)left <= 0) {
            actor->step = 2;
        } else {
            actor->speed_y = ((u16)actor->accel_x - left) * 2;
        }
    case 2:
        actor->flags |= 2;
        state->blink_count = ((u16)state->blink_count + 1) & 3;
        if (actor->life <= 0 && (u16)state->blink_count == 0) {
            actor->flags &= 0xFD;
        }
        Obj_move_by_heading(actor, 0, actor->speed_y << 4, 0);
        actor->y -= 0x34;
        actor->y_fixed = actor->y << 16;
        if (Obj_map_collide(actor) & 0x1000) {
            if (++actor->xB == 3) {
                state->step_timer = 0x16;
                actor->step = 3;
            } else {
                actor->step = 1;
                actor->flags |= 2;
                actor->accel_x >>= 1;
                actor->accel_y >>= 1;
                state->step_timer = actor->accel_y;
            }
        }
        actor->y += 0x34;
        actor->y_fixed = actor->y << 16;
        break;
    case 3:
        actor->flags ^= 2;
        if (--actor->state.step_timer < 0) {
            actor->state.work_flags |= 1;
        }
        break;
    }
}

#include "stage_st03_part_actor.h"

/* Action: wait. Stands for 120 frames. */
void Actor00_act_wait(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0x78;
        actor->phase = 1;
        actor->action = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_walker.h"

/* Action: walk. For 90 frames goes forward, turning by the turn rate each frame; follows the floor,
 * turns back at a wall and jumps at a drop. */
void Actor00_act_walk(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.timer = 0x5A;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
            Obj_move_by_heading(actor, 0x30, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

/* Action: a short run straight ahead (15 frames at speed 0x80, the speed of the chase); turns back at a
 * wall and jumps at a drop. */
void Actor00_act_run(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 0xA;
        actor->state.timer = 0xF;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            Obj_move_by_heading(actor, 0x80, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

extern u8 Player_work[];
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Vec_turn_step(void *, void *, s32, s32);

/* Action: chase. Walks while turning toward the player; in range and lined up it throws what it
 * carries, or else leap attacks. When its back is toward the player (within a quarter turn either way)
 * it goes to the turn action first. Ends when flag 0x10 is off; what sets that flag is unknown. */
void Actor00_act_chase(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)Player_work;
    s16 delta;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 8;
        actor->turn = 0x10;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
            actor->action = 9;
        } else {
            actor->state.range = 0x8000;
            actor->action = 2;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
        } else if (Vec_facing_away_check_fixed(&player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400)) {
            actor->turn = 0x80;
            actor->step = 5;
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
        } else {
            delta = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
            if ((delta >= 0 ? delta < 0x10 : -delta < 0x10) && actor->x80 < state->range) {
                if (actor->xC != 0) {
                    actor->step = 6;
                } else {
                    actor->step = 7;
                }
                *(u16 *)&actor->phase = 0;
                actor->action = actor->prevAction;
            } else {
                actor->rot.y = (actor->rot.y + delta) & 0xFFF;
                Obj_move_by_heading(actor, actor->forward << 4, 0, 0);
                st03WalkGround(actor);
            }
        }
        break;
    }
}

/* Action: run away from the player. If the player is in range and dead ahead it attacks (throw or
 * leap attack). Turns back at a wall, jumps at a drop, and now and then (random word) does the forward
 * leap. Ends when flag 0x10 is off. */
void Actor00_act_run_away(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;
    s32 hit;
    s32 y;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 0xC;
        actor->turn = 0x18;
        actor->action = 9;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
        } else {
            actor->state.range = 0x8000;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
            break;
        }
        delta = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
        if ((s16)__builtin_abs(delta) < 0x10 && actor->x80 < state->range) {
            if (actor->xC != 0) {
                actor->step = 6;
            } else {
                actor->step = 7;
            }
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
            break;
        }
        actor->rot.y = (actor->rot.y + Vec_turn_step(&player->pos, &actor->pos, actor->rot.y, (s16)actor->turn)) & 0xFFF;
        Obj_move_by_heading(actor, actor->forward << 4, 0, 0);
        hit = Obj_map_collide(actor);
        y = Obj_ground_height_get((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = y << 16;
        if (actor->pos.y - actor->prevPos.y > 0x10) {
            actor->step = 0xC;
            *(u16 *)&actor->phase = 0;
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        } else if (hit & 0xF00) {
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
        } else if (!(state->pad2 & 0x1FF)) {
            actor->step = 0xA;
            *(u16 *)&actor->phase = 0;
        }
        break;
    }
}

/* Action: turns in place by the turn rate until the timer, set by whoever picked this action, runs
 * out. */
void Actor00_act_turn_timed(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->angle = (actor->angle + actor->turn) & 0xFFF;
        }
        break;
    }
}

extern M2C_UNK Player_pos;

/* Action: turns until it faces the player; a variant below 2 that carries nothing turns its back on
 * the player instead. */
void Actor00_act_turn(ACTOR00_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.work_flags);
    s16 delta;

    switch (actor->step) {
    case 0:
        actor->anim_no = 1;
        actor->step = 1;
        actor->state.attack_value = 0;
    case 1:
        if (actor->variant < 2 && actor->carrying == 0) {
            delta = Vec_turn_step(&Player_pos, &actor->x, actor->heading, M2C_FIELD(actor, s16 *, 0x66));
        } else {
            delta = Vec_turn_step(&actor->x, &Player_pos, actor->heading, M2C_FIELD(actor, s16 *, 0x66));
        }
        if (delta == 0) {
            *flags |= 1;
        } else {
            actor->heading = ((u16)actor->heading + delta) & 0xFFF;
        }
        break;
    }
}

/* Action: throw. After 15 frames lets go of the carried shot (mode 0, facing as the actor, 0x20 and
 * 0x10 in its words at 0x9C and 0xA0), then ends 8 frames later. */
void Actor00_act_throw(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xF;
        actor->action = 0x30;
        actor->phase = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->child->routine = 0;
            state->child->angle = actor->angle;
            state->child->x9C = 0x20;
            state->child->xA0 = 0x10;
            actor->xC = 0;
            state->timer = 8;
            actor->phase = 2;
    case 2:
            if (--state->timer < 0) {
                state->flags |= 1;
            }
        }
        break;
    }
}

typedef struct { s16 x, y, z, w; } Vec16_801065F8;
typedef struct { s32 x, y, z, w; } Vec32_801065F8;
typedef struct { u8 pad0[0xA]; u8 count; } Move_801065F8;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0xA];
    s32 hit;
} Work_801065F8;
typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_801065F8 pos;
    Vec32_801065F8 pos32;
    Vec16_801065F8 oldPos;
    Vec32_801065F8 oldPos32;
    s16 speedX, speedY;
    u8 pad48[0x64];
    u8 anim;
    u8 padAD[0x348 - 0xAD];
    Work_801065F8 work;
} Actor_801065F8;

/* Action: leap attack. Crouches, jumps forward with the body's attack value set from Actor_param_tbl,
 * lands and slides to a stop. A slide that would drop the actor over an edge is undone. */
void Actor00_act_attack_jump(void *arg) {
    Actor_801065F8 *actor = arg;
    Work_801065F8 *work = &actor->work;
    s32 touched;

    if (work->hit & 0x2000000) {
        work->count = 0;
    }
    switch (actor->stage) {
    case 0:
        work->timer = 0xF;
        actor->anim = 0x15;
        actor->stage = 1;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        actor->anim = 0x18;
        actor->speedX = 0xF;
        work->timer = 0xF;
        work->count = (*(Move_801065F8 ***)&Actor_param_tbl)[actor->moveSet]->count;
    case 2:
        work->timer--;
        if (work->hit & 0x2000000) {
            actor->speedX = 0;
        }
        actor->speedY = (8 - work->timer) << 2;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, actor->speedY * 0x10, 0);
        touched = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (touched) {
            if (touched & 0xF00) {
                actor->speedX = 0;
            }
            if (touched & 0x1000) {
                work->timer = 0xF;
                work->count = 0;
                actor->anim = 0x17;
                actor->stage = 3;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 0x12;
            actor->anim = 0x23;
        } else if (actor->speedX != 0) {
            actor->speedX--;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->pos32.y = actor->pos.y << 16;
        if (actor->pos.y - actor->oldPos.y > 0x10) {
            actor->pos = actor->oldPos;
            actor->pos32 = actor->oldPos32;
        }
        break;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_leaper.h"

/* Action: hurt (a hit too small to knock it away). Two short animations, then raises flags 1 and 8.
 * The first step never advances to the second, so both count the timer down in the same frame. */
void Actor00_act_hurt(St03Leaper *actor) {
    St03LeapState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xA;
        actor->phase = 1;
        actor->action = 0x20;
        actor->state.x8 = 0;
        actor->x110 = 7;
        actor->state.flags &= 0xFFF7;
    case 1:
        if (--state->timer < 0) {
            state->timer = 0xA;
            actor->action = 8;
            actor->x110 = 6;
        }
    case 2:
        if (--state->timer < 0) {
            state->flags |= 9;
        }
        break;
    }
}

/* Action: leap forward in an arc and get up. Used as a knock-away from a hit and as a leap while
 * running away. Lets go of a carried shot first and flickers when its life is gone. */
void Actor00_act_hop_forward(St03Leaper *actor) {
    St03LeapState *state = &actor->state;
    s32 hit;
    s32 left;
    s32 frame;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 4;
        actor->phase = 1;
        actor->action = 0x21;
        actor->forward = 0xD;
        actor->rise = -0x18;
        actor->state.flags &= 0xFFF7;
        actor->rot.y &= 0xFFF;
        actor->state.x8 = 0;
        actor->x110 = 7;
        if (actor->xC != 0) {
            actor->state.child->routine = 0;
            actor->state.child->angle = actor->rot.y;
            actor->state.child->x9C = 0x20;
            actor->state.child->xA0 = 0x10;
            actor->xC = 0;
        }
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->timer = 7;
        actor->phase = 2;
        actor->action = 0x22;
    case 2:
        left = (u16)state->timer - 1;
        frame = 4 - left;
        state->timer = left;
        actor->rise = frame * 8;
        Obj_move_by_heading(actor, actor->forward << 4, (s16)(frame * 8) << 4, 0);
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && state->timer <= 0) {
                state->timer = 0x12;
                actor->phase = 3;
                actor->action = 0x23;
            }
        }
        break;
    case 3:
        if (--actor->state.timer < 0) {
            actor->state.flags |= 1;
            actor->x110 = 6;
            actor->state.flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    state->blink = (state->blink + 1) & 3;
    if (actor->x6E <= 0 && state->blink == 0) {
        actor->flags &= 0xFD;
    }
}

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 reach;
    s32 height;
} Child_80106BBC;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u16 blink;
    u16 count;
    u8 padA[0x38 - 0xA];
    Child_80106BBC *child;
} Leap_80106BBC;

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 phase;
    u8 padB;
    s8 carrying;
    u8 padD[0x44 - 0xD];
    s16 forward;
    s16 rise;
    u8 pad48[0x56 - 0x48];
    u16 angle;
    u8 pad58[0x6E - 0x58];
    s16 grace;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 mode;
    u8 pad111[0x348 - 0x111];
    Leap_80106BBC leap;
} Actor_80106BBC;

#define actor ((Actor_80106BBC *)arg)
/* Action: knocked or leaping backward. Crouches and lets go of a carried shot (sent the other way),
 * flies in an arc until it lands, then gets up. It flickers when its life is gone. */
void Actor00_act_jump_back(void *arg) {
    Leap_80106BBC *leap = &actor->leap;
    s32 hit;
    s32 left;
    s32 frame;

    switch (actor->phase) {
    case 0:
        leap->timer = 4;
        leap->blink = 0;
        leap->count = 0;
        leap->flags &= 0xFFF7;
        actor->phase = 1;
        actor->action = 0x25;
        actor->forward = -0xB;
        actor->rise = -0x18;
        actor->mode = 7;
        actor->angle &= 0xFFF;
        if (actor->carrying != 0) {
            leap->child->routine = 0;
            leap->child->angle = (actor->angle + 0x800) & 0xFFF;
            leap->child->reach = 0x20;
            leap->child->height = 0x10;
            actor->carrying = 0;
        }
    case 1:
        if (--leap->timer >= 0) {
            if (leap->timer < 2) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward, actor->rise, 0);
                ((s32 (*)(void *))Obj_map_collide)(actor);
            }
            break;
        }
        leap->timer = 0xB;
        actor->phase = 2;
        actor->action = 0x26;
    case 2:
        left = (u16)leap->timer - 1;
        frame = 8 - left;
        leap->timer = left;
        actor->rise = frame * 8;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward << 4, (s16)(frame * 8) << 4, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && leap->timer <= 0) {
                leap->timer = 0x26;
                actor->phase = 3;
                actor->action = 0x27;
            }
        }
        break;
    case 3:
        if (--leap->timer >= 0) {
            break;
        }
        leap->timer = 0x11;
        actor->phase = 4;
        actor->action = 0x28;
    case 4:
        if (--leap->timer < 0) {
            leap->flags |= 1;
            actor->mode = 6;
            leap->flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    leap->blink = (leap->blink + 1) & 3;
    if (actor->grace <= 0 && leap->blink == 0) {
        actor->flags &= 0xFD;
    }
}
#undef actor

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 speedX;
    s32 speedZ;
} Cargo_80106E54;

typedef struct {
    u16 flags;
    u16 kind;
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x38 - 0xA];
    Cargo_80106E54 *cargo;
} Work_80106E54;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB;
    s8 carrying;
    u8 padD[0x44 - 0xD];
    s16 speedX;
    s16 speedY;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 voice;
    u8 pad111[0x348 - 0x111];
    Work_80106E54 work;
} Actor_80106E54;

/* Action: jump forward, as at a drop. One time in 16 (random word) the landing is a long one that
 * also lets go of the carried shot behind it. */
void Actor00_act_jump(void *arg) {
    Actor_80106E54 *actor = arg;
    Work_80106E54 *work = &actor->work;
    s32 hit;

    switch (actor->step) {
    case 0:
        work->timer = 5;
        work->count = 0;
        actor->step = 1;
        actor->action = 0x10;
        actor->speedX = 8;
        actor->speedY = -0xE;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        work->timer = 0xE;
        actor->step = 2;
        actor->action = 0x11;
    case 2:
        if (--work->timer < 0) {
            actor->step = 3;
            actor->speedX = 0;
        } else {
            actor->speedY = (7 - work->timer) << 1;
        }
    case 3:
        if (actor->step == 3) {
            work->timer--;
            actor->speedY = (7 - work->timer) << 1;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, actor->speedY * 0x10, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speedX = 0;
            }
            if (hit & 0x1000) {
                if ((work->kind & 0xF) == 0) {
                    work->timer = 0xE;
                    actor->step = 4;
                    actor->action += 3;
                    if (actor->carrying != 0) {
                        work->cargo->state = 0;
                        work->cargo->angle = (actor->angle + 0x800) & 0xFFF;
                        work->cargo->speedX = 0x20;
                        work->cargo->speedZ = 0x10;
                        actor->carrying = 0;
                    }
                    actor->voice = 7;
                } else {
                    work->timer = 7;
                    actor->step = 5;
                    actor->action += 2;
                }
            }
        }
        break;
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->voice = 6;
        work->timer = 0x26;
        actor->step = 5;
        actor->action = 0x28;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

/* Action: three timed animations (the middle one of random length). Flag 0x10 ends it at once and
 * clears the repeat count at byte 0xD. */
void Actor00_act_idle(ACTOR00_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.work_flags);
    s16 *timer;

    switch (actor->step) {
    case 0:
        actor->state.step_timer = 0xE;
        actor->step = 1;
        actor->state.attack_value = 0;
        actor->anim_no = 0xC;
    case 1:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = (flags[1] & 0x1F) + 8;
        actor->step = 2;
        actor->anim_no = 0xD;
    case 2:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = 7;
        actor->step = 3;
        actor->anim_no = 0xE;
    case 3:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
    if (flags[0] & 0x10) {
        actor->repeat_count = 0;
        flags[0] |= 1;
    }
}

/* Action: stops being drawn (clears flag bit 2 of byte 0) and does nothing else. */
void Actor00_act_hide(u8 *actor) {
    *actor &= 0xFD;
}

/* Action in two halves, with steps 0 and 3 waiting for someone else to set the step: first rises for
 * eight frames, then later drops for eight frames and stops being drawn. */
void Actor00_act_rise_drop(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    switch (actor->padA[0]) {
    case 1:
        actor->padA[0] = 2;
        actor->action = 0x11;
        actor->flags |= 2;
        M2C_FIELD(state, s16 *, 4) = 8;
        M2C_FIELD(state, s16 *, 8) = 0;
        M2C_FIELD(actor, s8 *, 0x10B) = -1;
        M2C_FIELD(actor, s8 *, 0x10F) = -1;
        /* fall through */
    case 2:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 3;
            actor->action = 10;
        } else {
            actor->pos.y -= 4;
        }
        break;
    case 4:
        actor->padA[0] = 5;
        actor->action = 0x11;
        M2C_FIELD(state, s16 *, 4) = 8;
        /* fall through */
    case 5:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 6;
            actor->flags &= ~2;
        } else {
            actor->pos.y += 8;
        }
        break;
    case 0:
    case 3:
        break;
    }
}

/* Action: takes a new shot (kind 6), rises for 15 frames while turning to the player with the shot
 * overhead, lets it go, drops back and hides. With no free shot slot it goes to the hide action. */
void Actor00_act_pop_throw(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xD] = 0;
        state->child = Shot_alloc();
        if (state->child == 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            break;
        }
        state->child->flags = 1;
        state->child->routine = 4;
        state->child->kind = 6;
        ((u8 *)state->child)[3] = 0x80;
        actor->action = 0x30;
        state->timer = 0xF;
        ((u8 *)actor)[0xA] = 1;
        state->x8 = 0;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        actor->flags |= 2;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            break;
        }
        state->child->routine = 0;
        state->child->turnRate = actor->rot.y;
        *(s32 *)((u8 *)state->child + 0x9C) = 0x18;
        *(s32 *)((u8 *)state->child + 0xA0) = 8;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        ((u8 *)actor)[0xA] = 2;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

#include "stage_st03_part_pose.h"
extern UpdateActor *Actor00_thrown_shot_ptr;
extern UpdateActor *Actor00_throw_target_tbl[];
extern void Obj_throw_at(void *, void *, s32, s32);

/* Action: like the pop-up throw, but what it lifts is a shot that already exists (a pointer held by the
 * program). It turns to the object numbered by byte 0xE, throws the shot at a point 0x140 above that
 * object's first body point and clears bit 0x40 of byte 0xF of a further object, then drops and
 * hides. */
void Actor00_act_pop_throw_at(UpdateActor *actor) {
    UpdateActor *thrown = Actor00_thrown_shot_ptr;
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA] = 1;
        actor->action = 0x30;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        state->timer = 0xF;
        ((u8 *)actor)[0xD] = 0;
        state->x8 = 0;
        actor->flags |= 2;
        thrown->step = 5;
        *(u16 *)((u8 *)thrown + 0xA) = 0;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &Actor00_throw_target_tbl[((s8 *)actor)[0xE]]->pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            thrown->pos.x = actor->pos.x;
            thrown->pos.y = actor->pos.y - 0x50;
            thrown->pos.z = actor->pos.z;
            thrown->fixed.x = thrown->pos.x << 16;
            thrown->fixed.y = thrown->pos.y << 16;
            thrown->fixed.z = thrown->pos.z << 16;
            thrown->rot.y = actor->rot.y;
            break;
        }
        ((u8 *)actor)[0xA] = 2;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        thrown->step = 2;
        *(u16 *)((u8 *)thrown + 0xA) = 0;
        {
            St03PartPose *part = (St03PartPose *)Actor00_throw_target_tbl[((s8 *)actor)[0xE]];
            part->saved = part->pose;
        }
        ((St03PartPose *)Actor00_throw_target_tbl[((s8 *)actor)[0xE]])->saved.y -= 0x140;
        Obj_throw_at(thrown, Actor00_throw_target_tbl[((s8 *)actor)[0xE]], 0x18, 0);
        *(u8 *)((u8 *)Actor00_throw_target_tbl[((s8 *)Actor00_throw_target_tbl[((s8 *)actor)[0xE]])[0xD]] + 0xF) &= 0xBF;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

/* Picks by weighted chance how to idle: walk straight or in a slow curve either way (turn rate), turn
 * in place either way, or wait. One weight table for odd variants and one for even, each adding up to
 * 16. Always returns 1. */
s32 Actor00_wander_pick(ACTOR00_WORK *arg) {
    extern u8 Actor00_wander_weight_odd_tbl[];
    extern u8 Actor00_wander_weight_even_tbl[];
    ACTOR00_WORK *actor = arg;
    s16 *work = (s16 *)(&actor->state.work_flags);
    u8 *weight = Actor00_wander_weight_even_tbl;
    s16 sum;
    s16 i;
    s32 roll;

    if (actor->variant & 1) {
        weight = Actor00_wander_weight_odd_tbl;
    }
    sum = 0;
    roll = actor->state.random & 0xF;
    for (i = 0; i < 6; i++, weight++) {
        sum += *weight;
        if (roll < sum) {
            break;
        }
    }
    switch (i) {
    case 0:
        M2C_FIELD(actor, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(actor, s16 *, 0x66) = 6;
        break;
    case 2:
        M2C_FIELD(actor, s16 *, 0x66) = -6;
        break;
    case 3:
        actor->act = 4;
        *(s16 *)&actor->step = 0;
        M2C_FIELD(actor, s16 *, 0x66) = 0x10;
        work[2] = 0x40;
        break;
    case 4:
        actor->act = 4;
        *(s16 *)&actor->step = 0;
        M2C_FIELD(actor, s16 *, 0x66) = -0x10;
        work[2] = 0x40;
        break;
    default:
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        break;
    }
    return 1;
}

extern ActorVector Actor00_hurt_zero_vec;
s32 Vec_heading(void *, void *);

/* Picks the reaction to this frame's hit: hurt, or once the damage adds up (or on a flagged heavy
 * hit, off the floor, or with no life) a leap forward or back away from where the hit came. Flashes
 * the actor. Always returns 1. */
s32 Actor00_hurt_pick(ACTOR00_WORK *actor) {
    ActorVector zero = Actor00_hurt_zero_vec;
    ACTOR00_STATE *state = &actor->state;
    u32 hit = actor->state.hit_word;
    s32 damage;
    s16 angle;

    damage = hit & 0xFFFFFF;
    if (damage && (hit & 0x38000000)) {
        if (actor->life <= 0) {
            actor->state.work_flags = (actor->state.work_flags & 0xFFFB) | 8;
            damage = Actor_param_tbl[actor->kind][9];
        }
        if (actor->state.work_flags & 8) {
            actor->state.damage_sum += damage;
            if ((actor->state.hit_word & 0x20000000) || actor->state.damage_sum >= Actor_param_tbl[actor->kind][9]
                || actor->y != Obj_ground_height_get(actor)) {
            if (state->hit_from_is_point & 1) {
                angle = Vec_heading(&actor->x, &state->hit_from[0]);
                if (((actor->heading - angle + 0x400) & 0xFFF) < 0x800) {
                    actor->act = 0xB;
                    actor->heading = angle;
                } else {
                    actor->act = 0xA;
                    actor->heading = (angle + 0x800) & 0xFFF;
                }
            } else {
                angle = Vec_heading(&zero, &state->hit_from[0]);
                if (((angle - actor->heading + 0x400) & 0xFFF) < 0x800) {
                    actor->act = 0xA;
                    actor->heading = angle;
                } else {
                    actor->act = 0xB;
                    actor->heading = (angle + 0x800) & 0xFFF;
                }
            }
            state->damage_sum = 0;
            } else {
                actor->act = 9;
            }
            *(u16 *)&actor->step = 0;
        }
        actor->color = 0x7FFF;
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Npc_main(NPC_WORK *obj) {
    Npc_mode_tbl[obj->mode](obj);
}

extern u8 Npc_examine_box[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a townsperson: model, scale by kind, home point and facing, and how near
 * the player must be for it to run (more when options bit 4 is set). The low three
 * bits of the options pick its first action. Runs one frame at once. */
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
    actor->table = Npc_examine_box;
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

extern ActorParams Npc_shadow_tbl[];
s32 Npc_player_ahead_check(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(Npc_player_ahead_check((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
}
