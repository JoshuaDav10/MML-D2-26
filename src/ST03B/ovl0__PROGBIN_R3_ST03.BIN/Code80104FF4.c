#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80116E28[])(u8 *);

s32 Sce_flag_on();
s32 Cd_xa_control();
s32 Sce_skip_check();
s32 Sce_camera_move();
s32 Sce_cue_update();
s32 Camera_reset();
s32 Camera_return_from_last();
s32 func_80042238();
s32 func_80042314();
s32 func_80053AA4();
s32 func_80104EBC();
s32 func_80104F1C();
s32 func_80104FB4();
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

/* Runs a scripted scene: waits for the player, plays the script until it ends
   or is skipped, then sets the event flag and gives control back. */
void func_80104FF4(void *arg) {
    extern s8 Camera_mode;
    Scene_80104FF4 *scene = arg;
    Object_80104FF4 *object;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(Player_work) != 0) {
            ((void (*)(void *))func_80104F1C)(scene);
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
        ((void (*)(void *))func_80104FB4)(scene);
        ((void (*)(void *))func_80104EBC)(Player_work);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 2) {
            scene->step = 11;
        }
        break;
    case 10:
        ((void (*)(s32))func_80053AA4)(0);
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        object = scene->guard;
        ((void (*)(void *))Actor_free)(object);
        object = scene->door;
        object->state = 8;
        ((void (*)(s32))Sce_flag_on)(0x52A);
        scene->step++;
        break;
    case 11:
        ((void (*)(void *))func_80042314)(Player_work);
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

/* Frame update: keeps last frame's position, runs the routine, starts or advances the action, then draws the model and its shadow. */
void func_80105178(void *arg) {
    extern void (*D_80116864[])();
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
        D_80116864[actor->routine](actor);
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
s32 func_80048E6C(u8 *);

/* Sets up the enemy according to its spawn variant, with its carried object. */
void func_80105360(UpdateActor *actor) {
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
        y = func_80048E6C(((u8 *)actor));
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

s32 func_80107978();
M2C_UNK Actor_free();
s32 func_80107878();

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

/* Runs the actor's current routine and picks the next one when it is
   finished. A carried object is kept just above the actor. */
void func_80105694(void *arg) {
    extern void (*D_80116870[])();
    Actor_80105694 *actor = arg;
    Work_80105694 *work = &actor->work;

    if (work->flags & 4) {
        ((void (*)(void *))func_80107978)(actor);
    }
    D_80116870[actor->routine](actor);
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
                ((void (*)(void *))func_80107878)(actor);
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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105900(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x380), s8 *, 8) = 0;
    }
    Actor_free();
}

void Obj_move_by_heading(void *, s32, s32, s32);
u8 *Effect_alloc(void);
void func_80047148(void *, void *);
s32 func_8004B414(void *);

/* Bursts into pieces, then bounces and flickers until gone. */
void func_8010593C(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *piece;
    s16 i;
    u16 *src;
    s32 t;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x34C) = 0x40;
        *(s16 *)(actor + 0x4E) = 0x40;
        *(u16 *)(actor + 0x348) &= 0xFFFD;
        *(s16 *)(actor + 0x34E) = 0;
        actor[0xC] = 0;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4C) = 0x30;
        for (i = 0; i < 6; i++) {
            piece = Effect_alloc();
            if (piece == 0) {
                break;
            }
            piece[0] = 3;
            piece[2] = 0x83;
            src = (u16 *)(actor + i * 8 + 0x180);
            *(u16 *)(piece + 0x1C) = src[0];
            *(u16 *)(piece + 0x1E) = src[1];
            *(u16 *)(piece + 0x20) = src[2];
        }
        ((s8 *)actor)[0xFB] = -1;
        ((s8 *)actor)[0x103] = -1;
        ((s8 *)actor)[0x107] = -1;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        func_80047148(actor, actor + 0x180);
    case 1:
        t = *(u16 *)(state + 4) - 1;
        *(u16 *)(state + 4) = t;
        if ((s16)t <= 0) {
            actor[0xA] = 2;
        } else {
            *(s16 *)(actor + 0x46) = (*(u16 *)(actor + 0x4C) - t) * 2;
        }
    case 2:
        actor[0] |= 2;
        *(u16 *)(state + 6) = (*(u16 *)(state + 6) + 1) & 3;
        if (*(s16 *)(actor + 0x6E) <= 0 && *(u16 *)(state + 6) == 0) {
            actor[0] &= 0xFD;
        }
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46) << 4, 0);
        *(u16 *)(actor + 0x16) -= 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (func_8004B414(actor) & 0x1000) {
            if (++actor[0xB] == 3) {
                *(s16 *)(state + 4) = 0x16;
                actor[0xA] = 3;
            } else {
                actor[0xA] = 1;
                actor[0] |= 2;
                *(s16 *)(actor + 0x4C) >>= 1;
                *(s16 *)(actor + 0x4E) >>= 1;
                *(s16 *)(state + 4) = *(s16 *)(actor + 0x4E);
            }
        }
        *(u16 *)(actor + 0x16) += 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        break;
    case 3:
        actor[0] ^= 2;
        if (--*(s16 *)(actor + 0x34C) < 0) {
            *(u16 *)(actor + 0x348) |= 1;
        }
        break;
    }
}

#include "stage_st03_part_actor.h"

/* Waits two seconds, then raises the done flag. */
void func_80105BF8(St03PartActor *actor) {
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

/* Walks along a turning path until the timer runs out. */
void func_80105C64(St03Walker *actor) {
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

/* Walks straight ahead until the timer runs out. */
void func_80105DC4(St03Walker *actor) {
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

/* Prowls while turning toward the player and starts an attack when lined up. */
void func_80105F14(St03Walker *actor) {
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

/* Runs toward the player, attacking when lined up and in range. */
void func_8010616C(St03Walker *actor) {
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
        hit = func_8004B414(actor);
        y = func_80048E6C((u8 *)actor);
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

/* Keeps turning until the part timer runs out, then raises the done flag. */
void func_80106398(St03PartActor *actor) {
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

/* Turns toward or away from a fixed point until aligned. */
void func_8010641C(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x348);
    s16 delta;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (actor[3] < 2 && *(s8 *)(actor + 0xC) == 0) {
            delta = Vec_turn_step(&Player_pos, actor + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        } else {
            delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        }
        if (delta == 0) {
            *state |= 1;
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
        }
        break;
    }
}

/* Winds up, launches the child part, then raises the done flag. */
void func_80106508(St03PartActor *actor) {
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

/* A leap: crouches, jumps, lands and slides to a stop. A slide that would
   drop the actor over an edge is undone. */
void func_801065F8(void *arg) {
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
        touched = ((s32 (*)(void *))func_8004B414)(actor);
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
        ((s32 (*)(void *))func_8004B414)(actor);
        actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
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

/* Two timed poses before raising the done flags. */
void func_80106880(St03Leaper *actor) {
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

/* Leaps forward in an arc, lands and recovers, blinking while airborne. */
void func_80106950(St03Leaper *actor) {
    St03LeapState *state = &actor->state;
    s32 hit;
    s32 t;
    s32 r;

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
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->phase = 2;
        actor->action = 0x22;
    case 2:
        t = (u16)state->timer - 1;
        r = 4 - t;
        state->timer = t;
        actor->rise = r * 8;
        Obj_move_by_heading(actor, actor->forward << 4, (s16)(r * 8) << 4, 0);
        hit = func_8004B414(actor);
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
/* Leap of an actor that may carry another one: crouch and let go of what it
   carries (0, 1), fly in an arc until it lands (2), then land and get up
   (3, 4). It blinks while its grace timer has run out. */
void func_80106BBC(void *arg) {
    Leap_80106BBC *leap = &actor->leap;
    s32 hit;
    s32 t;
    s32 r;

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
                ((s32 (*)(void *))func_8004B414)(actor);
            }
            break;
        }
        leap->timer = 0xB;
        actor->phase = 2;
        actor->action = 0x26;
    case 2:
        t = (u16)leap->timer - 1;
        r = 8 - t;
        leap->timer = t;
        actor->rise = r * 8;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward << 4, (s16)(r * 8) << 4, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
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

/* Jump: crouch, rise, fall until the ground is hit, then land. A carried
   object is thrown behind on a heavy landing. Sets flag 1 when done. */
void func_80106E54(void *arg) {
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
        hit = ((s32 (*)(void *))func_8004B414)(actor);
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

/* Steps through three timed poses, finishing early when interrupted. */
void func_801070B4(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0x348);
    s16 *timer;

    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x34C) = 0xE;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
        actor[0xAC] = 0xC;
    case 1:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = (flags[1] & 0x1F) + 8;
        actor[0xA] = 2;
        actor[0xAC] = 0xD;
    case 2:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = 7;
        actor[0xA] = 3;
        actor[0xAC] = 0xE;
    case 3:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
    if (flags[0] & 0x10) {
        actor[0xD] = 0;
        flags[0] |= 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071E0(u8 *arg0) {
    *arg0 &= 0xFD;
}

// Sinks for eight frames, waits, then rises for eight frames and stops being drawn as solid.
void func_801071F4(UpdateActor *actor) {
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

/* Spawns a carried object, turns toward the target with it, then throws it. */
void func_801072F4(UpdateActor *actor) {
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
extern UpdateActor *D_80138094;
extern UpdateActor *D_801380A0[];
extern void Obj_throw_at(void *, void *, s32, s32);

/* Carries the helper actor over to a part, then tears that part off. */
void func_8010758C(UpdateActor *actor) {
    UpdateActor *helper = D_80138094;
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
        helper->step = 5;
        *(u16 *)((u8 *)helper + 0xA) = 0;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &D_801380A0[((s8 *)actor)[0xE]]->pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            helper->pos.x = actor->pos.x;
            helper->pos.y = actor->pos.y - 0x50;
            helper->pos.z = actor->pos.z;
            helper->fixed.x = helper->pos.x << 16;
            helper->fixed.y = helper->pos.y << 16;
            helper->fixed.z = helper->pos.z << 16;
            helper->rot.y = actor->rot.y;
            break;
        }
        ((u8 *)actor)[0xA] = 2;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        helper->step = 2;
        *(u16 *)((u8 *)helper + 0xA) = 0;
        {
            St03PartPose *part = (St03PartPose *)D_801380A0[((s8 *)actor)[0xE]];
            part->saved = part->pose;
        }
        ((St03PartPose *)D_801380A0[((s8 *)actor)[0xE]])->saved.y -= 0x140;
        Obj_throw_at(helper, D_801380A0[((s8 *)actor)[0xE]], 0x18, 0);
        *(u8 *)((u8 *)D_801380A0[((s8 *)D_801380A0[((s8 *)actor)[0xE]])[0xD]] + 0xF) &= 0xBF;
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

/* Picks the actor's next turn by chance, from one of two tables of weights that add up to 16. */
s32 func_80107878(void *arg) {
    extern u8 D_801168BC[];
    extern u8 D_801168C4[];
    u8 *actor = arg;
    s16 *work = (s16 *)(actor + 0x348);
    u8 *chance = D_801168C4;
    s16 sum;
    s16 i;
    s32 roll;

    if (actor[3] & 1) {
        chance = D_801168BC;
    }
    sum = 0;
    roll = *(u16 *)(actor + 0x34A) & 0xF;
    for (i = 0; i < 6; i++, chance++) {
        sum += *chance;
        if (roll < sum) {
            break;
        }
    }
    switch (i) {
    case 0:
        *(s16 *)(actor + 0x66) = 0;
        break;
    case 1:
        *(s16 *)(actor + 0x66) = 6;
        break;
    case 2:
        *(s16 *)(actor + 0x66) = -6;
        break;
    case 3:
        actor[9] = 4;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0x66) = 0x10;
        work[2] = 0x40;
        break;
    case 4:
        actor[9] = 4;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0x66) = -0x10;
        work[2] = 0x40;
        break;
    default:
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        break;
    }
    return 1;
}

extern ActorVector D_80100244;
s32 Vec_heading(void *, void *);

/* Accumulates hit damage and picks the knockdown or stagger reaction. */
s32 func_80107978(u8 *actor) {
    ActorVector spot = D_80100244;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;

    damage = hit & 0xFFFFFF;
    if (damage && (hit & 0x38000000)) {
        if (*(s16 *)(actor + 0x6E) <= 0) {
            *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFB) | 8;
            damage = Actor_param_tbl[actor[2]][9];
        }
        if (*(u16 *)(actor + 0x348) & 8) {
            *(u16 *)(actor + 0x352) += damage;
            if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]
                || *(s16 *)(actor + 0x16) != func_80048E6C(actor)) {
            if (*(u16 *)(state + 0x22) & 1) {
                angle = Vec_heading(actor + 0x14, state + 0x1C);
                if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            } else {
                angle = Vec_heading(&spot, state + 0x1C);
                if (((angle - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            }
            *(u16 *)(state + 0xA) = 0;
            } else {
                actor[9] = 9;
            }
            *(u16 *)(actor + 0xA) = 0;
        }
        *(u16 *)(actor + 0x15E) = 0x7FFF;
    }
    return 1;
}

void func_80107B84(u8 *work) {
    D_80116E28[work[0x8]](work);
}

extern u8 D_80116E1C[];
void Obj_model_set(s32, s32);
void func_80107D80(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80107BC0(SpawnActor *actor) {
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
    actor->table = D_80116E1C;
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
    func_80107D80((UpdateActor *)actor);
}

extern ActorParams D_801168CC[];
s32 func_8010A4EC(struct ACTOR_WORK *, s16, s32);
void func_8010A344(UpdateActor *);
extern void (*D_80116E34[])(UpdateActor *);

void func_80107D80(UpdateActor *actor) {
    ActorParams *params = &D_801168CC[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010A4EC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010A344(actor);
    }
    D_80116E34[actor->step](actor);

    finishActorUpdate(actor, state, params);
}
