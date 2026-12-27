#include "common.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Split from Code80100314.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_80107C14 and no later than func_80108794. */

extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*D_80116574[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*D_80116594[])(u8 *);

void func_80108BDC();

typedef struct {
    u8 pad0[4];
    u8 frame, step;
    s16 timer;
    u8 pad8[8];
} Spark_80108794;

typedef struct {
    u8 delay;
    u8 pad1[3];
    u8 heat[6];
    u8 padA[10];
    Spark_80108794 sparks[6][8];
} Jets_80108794;

typedef struct {
    u8 pad0[0xC];
    u8 left, right;
} Switches_80108794;

/* Runs six jets, three on each side. A jet whose switch bit is on grows hotter
   up to 0x40 and draws one spark for every eight steps of heat; when it is
   switched off its heat falls to 7 and its sparks are cleared. */
void func_80108794(void *arg, void *arg1) {
    Switches_80108794 *switches = arg;
    Jets_80108794 *jets = arg1;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;
    Spark_80108794 *spark;

    for (i = 0; i < 6; i++) {
        jets->delay = i < 3 ? 1 : 2;
        switch (i) {
        case 0:
            on = switches->left & 1;
            break;
        case 1:
            on = (switches->left >> 1) & 1;
            break;
        case 2:
            on = (switches->left >> 2) & 1;
            break;
        case 3:
            on = switches->right & 1;
            break;
        case 4:
            on = (switches->right >> 1) & 1;
            break;
        case 5:
            on = (switches->right >> 2) & 1;
            break;
        }
        if (on) {
            count = jets->heat[i] >> 3;
            for (j = 0; j < count; j++) {
                ((void (*)(void *, s32, s32))func_80108BDC)(jets, i, j);
            }
            if (jets->heat[i] < 0x40) {
                jets->heat[i]++;
            }
        } else if (jets->heat[i] >= 8) {
            jets->heat[i] = 7;
            for (j = 0; j < 8; j++) {
                spark = &jets->sparks[i][j];
                spark->frame = 0;
                spark->step = 0;
                spark->timer = 0;
            }
        }
    }
}

typedef struct { u8 pad0[4]; u8 a, b; s16 c; u8 pad8[8]; } Slot_80108958;
typedef struct {
    u8 pad0[3];
    u8 count;
    u8 level[0x10];
} Work_80108958;
typedef struct { u8 pad0[0xC]; u8 buttons; } Input_80108958;
#define WORK_80108958 ((Work_80108958 *)arg1)

/* For each row whose bit is set in the input, updates its active slots and
   raises its level; a row whose bit is clear drops back and is wiped. */
void func_80108958(void *arg, u8 *arg1) {
    u8 on = 0;
    u8 i;
    u8 j;
    u8 n;
    Slot_80108958 *slot;

    for (i = 0; i < WORK_80108958->count; i++) {
        switch (i) {
        case 0: on = ((Input_80108958 *)arg)->buttons & 1; break;
        case 1: on = (((Input_80108958 *)arg)->buttons >> 1) & 1; break;
        case 2: on = (((Input_80108958 *)arg)->buttons >> 2) & 1; break;
        case 3: on = (((Input_80108958 *)arg)->buttons >> 3) & 1; break;
        case 4: on = (((Input_80108958 *)arg)->buttons >> 4) & 1; break;
        case 5: on = (((Input_80108958 *)arg)->buttons >> 5) & 1; break;
        }
        if (on) {
            n = WORK_80108958->level[i] >> 3;
            for (j = 0; j < n; j++) {
                ((void (*)(void *, s32, s32))func_80108BDC)(arg1, i, j);
            }
            if (WORK_80108958->level[i] < 0x40) {
                WORK_80108958->level[i]++;
            }
        } else if (WORK_80108958->level[i] >= 8) {
            WORK_80108958->level[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80108958 *)(arg1 + ((i << 7) + 0x14) + (j << 4));
                slot->a = 0;
                slot->b = 0;
                slot->c = 0;
            }
        }
    }
}
#undef WORK_80108958

typedef struct { u8 pad0[4]; u8 length[8]; s32 ticks; } Trails_80108B14;

/* Draws each of six growing trails and lengthens them. */
void func_80108B14(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_80108BDC(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)trail)->length[i] < 0x40) {
            ((Trails_80108B14 *)trail)->length[i]++;
        }
    }
    *(s32 *)(trail + 0xC) += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*D_80116154[])();
extern s32 (*D_80116168[])();

void func_80108BDC(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_80116154[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_80116168[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

extern int rand(void);

typedef struct { u16 x, y, z; } Point_80108C88;
typedef struct {
    Point_80108C88 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108C88;

/* Starts a spark at a random offset from its origin, then lets it rise and
   drift away until its life runs out. */
void func_80108C88(s32 unused, Spark_80108C88 *spark) {
    s16 r = ((s32 (*)(void))rand)();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        spark->z += 0x10;
        spark->z += (r >> 2) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

typedef struct {
    s16 x, y, z;
} Origin_80108D90;

typedef struct {
    Origin_80108D90 *origin;
    u8 state;
    u8 frame;
    s16 life;
    s16 size;
    s16 x, y, z;
} Spark_80108D90;

/* Start a drifting spark at its source, or move it until it expires. */
void func_80108D90(s32 unused, void *arg) {
#define spark ((Spark_80108D90 *)arg)
    s16 r = ((s32 (*)(void))rand)();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 1) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 2) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 4) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x -= 0xC;
        spark->x -= r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}
#undef spark

extern int rand(void);
typedef struct { u16 x, y, z; } Point_80108EB8;
typedef struct {
    Point_80108EB8 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108EB8;

/* Spawns a spark beside its origin, then drifts it with random jitter. */
void func_80108EB8(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x + ((r >> 4) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Rising spark. A fresh spark starts near its origin with a random life and
 * size; a live one drifts up, grows, and frees its slot when life runs out. */
void func_80108FE0(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

void func_801090D0(void *arg0, void *arg1) {
    s32 randomValue;
    s32 bits;
    s32 step;
    u8 oldStep;

    randomValue = rand();
    oldStep = M2C_FIELD(arg1, u8 *, 4);
    step = oldStep & 0xFF;
    if (step == 0) {
        M2C_FIELD(arg1, u8 *, 4) = (u8) (oldStep + 1);
        bits = randomValue << 0x10;
        M2C_FIELD(arg1, s16 *, 6) = (u16) (0x40 - (randomValue & 3));
        M2C_FIELD(arg1, s16 *, 8) = (s16) (7 - ((bits >> 0x12) & 1));
        M2C_FIELD(arg1, u8 *, 5) = 0U;
        M2C_FIELD(arg1, s16 *, 0xA) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 0) - ((bits >> 0x14) & 3));
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2) - ((bits >> 0x16) & 3));
        M2C_FIELD(arg1, s16 *, 0xE) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 4) - ((bits >> 0x18) & 3));
        return;
    } else if (step == 1) {
        M2C_FIELD(arg1, u8 *, 5) = (u8) (M2C_FIELD(arg1, u8 *, 5) + 1);
        M2C_FIELD(arg1, s16 *, 6) = (u16) (M2C_FIELD(arg1, s16 *, 6) - 1);
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(arg1, u16 *, 0xC) - 1);
        if ((s16) M2C_FIELD(arg1, s16 *, 6) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0xC) >= 0x12D) {
                M2C_FIELD(arg1, u8 *, 4) = 2U;
                return;
            }
            M2C_FIELD(arg1, u8 *, 4) = 0U;
        } else {
            return;
        }
    }
}

s32 *Sprite_queue_alloc();

/* Queues a primitive record built from the actor's settings. */
void func_801091F0(u8 *actor, s32 colour) {
    s32 *record = Sprite_queue_alloc();

    record[1] = colour - actor[5] * 0x10101;
    record[2] = *(u16 *)(actor + 0xA) | (*(s16 *)(actor + 0xC) << 16);
    record[4] = *(s16 *)(actor + 0xE);
    record[7] = 0x1F40;
    record[3] = 0x3D480040;
    record[5] = 0x4E005F;
    record[9] = 0x1F5F;
    record[6] = *(u16 *)(actor + 8);
    record[8] = 8;
}

extern u8 D_80116174[];
s32 *Sprite_queue_alloc();
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_80109294(u8 *part, s32 color) {
    s32 u = D_80116174[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = Sprite_queue_alloc();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

/* Builds the textured primitive for one glyph-like sprite record. */
void func_80109364(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_80116174[*(s16 *)(record + 6) >> 2];
        prim = Sprite_queue_alloc();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x2E0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80104D04;
typedef struct { s32 x, y, z, pad; } Fixed_80104D04;
typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 pad09[0xB];
    Vec_80104D04 pos;
    Fixed_80104D04 fixed;
    Vec_80104D04 prevPos;
    Fixed_80104D04 prevFixed;
    u8 pad44[0x10];
    Vec_80104D04 rot;
    Vec_80104D04 prevRot;
    u8 pad64[0xFA];
    s16 color;
    u8 pad160[0x190];
    s32 found;
} Actor_80104D04;

/* Keeps last frame's position and turn, sets the colour, runs the actor's routine and clears its result word. */
void Actor33_main(void *arg) {
    extern void (*Actor33_mode_tbl[])();
    Actor_80104D04 *actor = arg;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    Actor33_mode_tbl[actor->routine](actor);
    actor->found = 0;
}

void Obj_model_set(void *, s32);
void Obj_model_set_extra(void *, void *);
void Obj_anim_set_pose(void *, s32, s32);
void Obj_model_build_yaw(void *);
void Sight_probe_init(void *, s32, s32);
extern u8 **Actor_param_tbl;
extern u16 Game_stage_no;
extern u8 D_80116188[];

/* Sets up a walking enemy: model, collision block at 0x2E8, hit box size from
 * the per-kind table, then its first animation. Variant 1 moves at 0xA0. */
void Actor33_init(u8 *actor) {
    u8 *body;
    s16 reach;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    body = actor + 0x2E8;
    if (Game_stage_no == 0xA) {
        Obj_model_set_extra(actor, 0);
    } else {
        Obj_model_set(actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x03000300;
    *(s32 *)(actor + 0x15C) = 0x300;
    body[0x4A] = 8;
    *(s16 *)(body + 0x28) = 2;
    *(s16 *)(body + 0x2A) = 9;
    *(s16 *)(body + 0x44) = 0;
    *(s32 *)(body + 0x8) = 0;
    *(s32 *)(body + 0xC) = 0;
    *(s16 *)(body + 0x2C) = 4;
    body[0x50] = 0;
    body[0x53] = 0;
    body[0x54] = 0;
    body[0x4E] = 0;
    body[0x48] = 0;
    body[0x49] = 0;
    *(s16 *)(body + 0x40) = 0;
    switch (actor[3]) {
    case 0:
        break;
    case 1:
        *(s16 *)(actor + 0x44) = 0xA0;
        break;
    }
    *(s16 *)(body + 0x42) = 0;
    Sight_probe_init(body + 0x18, 0xB, -0x60);
    reach = Actor_param_tbl[actor[2]][8] << 4;
    actor[0xAC] = 0;
    actor[0x8] = 1;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAD] = 0;
    actor[0x9] = 0;
    actor[0x74] = 0;
    *(u8 **)(actor + 0x78) = D_80116188;
    *(s16 *)(actor + 0x6E) = reach;
    *(s16 *)(actor + 0xB0) = reach;
    *(s16 *)(actor + 0xB2) = reach;
    Obj_anim_set_pose(actor, actor[0xAC], 0);
    Obj_model_build_yaw(actor);
}

extern u8 Player_work[];
extern u8 Scene_work[];
M2C_UNK Sound_call2(M2C_UNK, void *);
s32 Sight_probe_check();
s32 Hit_side_calc();
void Obj_anim_step_pose();
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_80109664;

typedef struct {
    u8 pad0[0x76];
    s8 holding;
    u8 pad77[0x49];
    void *held;
} Player_80109664;

typedef struct {
    Vec16_80109664 mark;
    s32 hit;
    u8 padC[4];
    Vec16_80109664 from;
    u8 sight[0x28];
    u16 total, markLook;
    s16 reach;
    u8 pad46[4];
    u8 flags, recoil, routineBefore;
} Work_80109664;

typedef struct {
    u8 status, slot, moveSet;
    u8 pad3[6];
    u8 routine, stage;
    u8 padB[9];
    Vec16_80109664 pos;
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 action;
    u8 padAD[5];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x20];
    Vec16_80109664 centre;
    u8 pad188[0x2E8 - 0x188];
    Work_80109664 work;
} Actor_80109664;

/* An enemy's update. It notes whether it can see the player (flag 0x10),
   takes damage, and when enough damage has built up it is knocked over:
   the side the hit came from picks how it falls. Then it runs its current
   routine (unless the scene is paused), draws, and keeps its lock-on mark
   over its head while flag 8 is set. */
void Actor33_play(Actor_80109664 *actor) {
    extern void (*Actor33_act_tbl[])();
    Work_80109664 *work = &actor->work;
    Player_80109664 *player = (Player_80109664 *)&Player_work;
    s32 damage;
    s32 held;
    u32 side;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) == 0) {
        work->flags &= ~0x10;
    } else {
        work->flags |= 0x10;
    }
    if (work->total != 0) {
        work->total--;
    }
    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        actor->lifeBefore = actor->life;
        actor->life -= damage;
        if (actor->life <= 0) {
            work->flags &= ~8;
            actor->routine = 6;
        } else {
            if (player->holding == 0) {
                held = 0;
            } else {
                held = player->held == actor;
            }
            if (!held) {
                work->total += damage;
                if (!(work->flags & 4) && work->total >= (*(u8 ***)&Actor_param_tbl)[actor->moveSet][9]) {
                    work->flags |= 4;
                    work->total = 0;
                    work->routineBefore = actor->routine;
                    actor->routine = 5;
                    side = ((u32 (*)(void *, void *, s32, s32))Hit_side_calc)(&actor->pos, &work->from, actor->angle, 1) >> 16;
                    switch (side) {
                    case 0:
                    case 1:
                        actor->stage = side;
                        work->recoil = 8;
                        actor->speed = 0x8C;
                        break;
                    case 2:
                        actor->stage = 2;
                        actor->action = 3;
                        break;
                    case 3:
                        actor->stage = 2;
                        actor->action = 2;
                        break;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                } else {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                }
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
        }
    }
    if (*(u8 *)&Scene_work == 0) {
        Actor33_act_tbl[actor->routine](actor);
    }
    ((void (*)(void *))Obj_anim_step_pose)(actor);
    *(s16 *)0x1F800132 = work->reach;
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (work->flags & 8) {
        ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0x1000008);
    }
    if (actor->status & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0xA0, 0x200, 0);
    }
    if (work->flags & 8) {
        work->mark.x = actor->centre.x;
        work->mark.y = actor->centre.y - 0x8C;
        work->mark.z = actor->centre.z;
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
            &work->mark, 0x118, 0, 0x8000, actor->slot, &work->hit, work->markLook | 0x4080000, 0x800000, 0);
    }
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
 * These bodies recur across the whole game -- Actor33_free alone has 144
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
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor33_free(void) {
    Actor_free();
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor33_act0(void *arg0) {
    if (!(M2C_FIELD(arg0, u8 *, 3) & 0xF0)) {
        if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s16 *, 0x32E) = (s16) (M2C_FIELD(arg0, s8 *, 0xD) * 0x3C);
    }
}

extern M2C_UNK Player_pos;
void Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);
s32 Vec_turn_step(void *, void *, s32, M2C_UNK);
s32 func_8004B414(u8 *);
void func_8010A6C0();

typedef struct { s16 x, y, z, pad; } Vec16_801099DC;
typedef struct { s32 x, y, z, pad; } Vec32_801099DC;

typedef struct {
    u8 pad0[0x44];
    s16 head, stun;
    s8 treadSound, headSound;
    u8 flags;
    u8 pad4B[3];
    u8 state;
} Work_801099DC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    u8 padA[4];
    u8 lean;
    u8 padF[5];
    Vec16_801099DC pos;
    Vec32_801099DC fixed;
    u8 pad2C[0x18];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x2E8 - 0x58];
    Work_801099DC work;
} Actor_801099DC;

#define AIM_801099DC(angle, step) \
    ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, (angle) & 0xFFF, step)
#define SOUND_801099DC(n) ((void (*)(s32, void *))Sound_call2)(n, &actor->pos)
/* Plays a sound when the count is at zero and reloads it, else counts down. */
#define TICK_801099DC(count, sound, reload) \
    if (count == 0) { \
        SOUND_801099DC(sound); \
        count = reload; \
    } else { \
        count--; \
    }
/* The head turns fast toward the player when it lags the body's turn and
   slowly when it already turns the same way. */
#define HEAD_801099DC(same) \
    if (same) { \
        aim = AIM_801099DC(actor->angle + work->head, 6); \
    } else { \
        aim = AIM_801099DC(actor->angle + work->head, 0x18); \
    }

/* Turns a tank-like enemy and its head toward the player while it can see
   the player. Kind 0 turns on the spot, kind 1 also drives forward and
   stops for a while when it meets a wall, kind 2 turns at a fixed lean
   while driving. The tread and the head each have a sound with its own
   repeat count. */
M2C_UNK Actor33_act1(void *arg) {
    Actor_801099DC *actor = arg;
    Work_801099DC *work = &actor->work;
    s32 mode;
    s32 turn, hit;
    s16 body, aim;

    mode = actor->kind & 0xF;
    if (mode == 0) {
        if (!(work->flags & 0x10)) {
            return;
        }
        turn = AIM_801099DC(actor->angle, 6);
        body = turn;
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if ((s16)turn != 0) {
            TICK_801099DC(work->treadSound, 0xDB, 0x18)
        } else {
            work->treadSound = 0;
        }
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        HEAD_801099DC(aim * body > 0)
        work->head = (work->head + aim) & 0xFFF;
        ((void (*)(void *))func_8010A6C0)(actor);
    } else if (mode == 1) {
        if (!(work->flags & 0x10)) {
            return;
        }
        if (!(work->state & 8)) {
            body = AIM_801099DC(actor->angle, 0xC);
            actor->angle = (actor->angle + body) & 0xFFF;
        } else {
            body = 0;
        }
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        if (body != 0) {
            TICK_801099DC(work->treadSound, 0xDB, 0x18)
        } else {
            work->treadSound = 0;
        }
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        if (body != 0) {
            HEAD_801099DC(body * aim > 0)
        }
        work->head = (work->head + aim) & 0xFFF;
        actor->speed = 0xA0;
        TICK_801099DC(work->treadSound, 0xDB, 0x10)
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (!(hit & 0x3000)) {
            actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
            actor->fixed.y = actor->pos.y << 16;
        }
        if (hit & 0xF00) {
            actor->routine = 4;
            work->stun = 0x3C;
            return;
        }
        ((void (*)(void *))func_8010A6C0)(actor);
    } else if (mode == 2) {
        actor->angle = (actor->angle + (s8)actor->lean) & 0xFFF;
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        HEAD_801099DC(aim * (s8)actor->lean > 0)
        work->head = (work->head + aim) & 0xFFF;
        actor->speed = 0xA0;
        TICK_801099DC(work->treadSound, 0xDB, 0x18)
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *))func_8010A6C0)(actor);
    }
}
#undef AIM_801099DC
#undef SOUND_801099DC
#undef TICK_801099DC
#undef HEAD_801099DC

M2C_UNK Sound_call2(M2C_UNK, void *);
void Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);
s32 Vec_turn_step(void *, void *, s32, M2C_UNK);
M2C_UNK Actor33_act1(void *);
extern M2C_UNK Player_pos;

void Actor33_act2(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    if (M2C_FIELD(arg0, s16 *, 0x32E) != 0) {
        if ((M2C_FIELD(arg0, u8 *, 0x333) & 0x18) == 0x18) {
            Sound_call2(0xDB, arg0 + 0x14);
        }
        temp_v1 = (M2C_FIELD(arg0, u16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, u16 *, 0x56) & 0xFFF, 0xC)) & 0xFFF;
        M2C_FIELD(arg0, u16 *, 0x56) = temp_v1;
        temp_v0 = Vec_turn_step(arg0 + 0x14, &Player_pos, (temp_v1 + M2C_FIELD(arg0, s16 *, 0x32C)) & 0xFFF, 0xC);
        M2C_FIELD(arg0, s16 *, 0x44) = 0xA0;
        M2C_FIELD(arg0, s16 *, 0x32C) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x32C) + temp_v0) & 0xFFF);
        Obj_move_by_heading(arg0, 0xA0, 0, 0);
        M2C_FIELD(arg0, s16 *, 0x32E) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x32E) - 1);
        if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
            Actor33_act1(arg0);
        }
    } else {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0x330) = 0;
        Actor33_act0(arg0);
    }
}

extern u8 Player_work[];
extern s16 Player_aim_point_y;
extern s16 D_800B5278;
s32 Vec_move_by_heading(void *, void *, s32, s32, s32, s32);
s32 Obj_bearing_flags_heading(void *, void *, void *, void *, s32);
void Obj_aim_velocity(void *, void *, s32);
u8 *Shot_alloc(void);
void *Effect_alloc(void);

/* Firing step of the walking enemy. When its animation changes it launches a
 * shot from the muzzle toward a point ahead of the player, with a flash. While
 * the cooldown at body 0x53 runs, or once the firing animation has ended, it
 * checks the line of fire and either fires again or returns to the step and
 * phase saved at body 0x4C. */
void Actor33_act3(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x2E8;
    u8 *player = Player_work;
    u8 *shot;
    u8 *flash;
    u8 *aim;

    body[0x48] = 0;
    if (actor[0xAD] != actor[0xAC]) {
        if (body[0x53] == 0) {
            Obj_anim_set_pose(actor, actor[0xAC], 0);
            actor[0xAD] = actor[0xAC];
            shot = Shot_alloc();
            if (shot != NULL) {
                Sound_call2(0xDD, actor + 0x14);
                shot[0] = 3;
                shot[2] = 1;
                shot[4] = 0;
                shot[0xF] = 3;
                *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x188);
                *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x18A) - 0x41;
                *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x18C);
                *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                Vec_move_by_heading(shot + 0x14, shot + 0x1C, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 0xFFF, 0xC00, 0, 0);
                *(ActorVector *)(player + 0xC4) = *(ActorVector *)(shot + 0x14);
                aim = player + 0xC4;
                *(s32 *)(body + 0x30) = *(s16 *)(player + 0xC4) << 16;
                *(s32 *)(body + 0x34) = Player_aim_point_y << 16;
                *(s32 *)(body + 0x38) = D_800B5278 << 16;
                Vec_move_by_heading(aim, body + 0x30, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 0xFFF, 0x2000, 0, 0);
                Player_aim_point_y += 0x50;
                Obj_aim_velocity(shot, aim, 0x30);
                flash = Effect_alloc();
                if (flash != NULL) {
                    flash[0] = 3;
                    flash[2] = 0xF;
                    flash[3] = 3;
                    flash[0xC] = 1;
                    *(s16 *)(flash + 0x1C) = *(s16 *)(shot + 0x14);
                    *(s16 *)(flash + 0x1E) = *(s16 *)(shot + 0x16);
                    *(s16 *)(flash + 0x20) = *(s16 *)(shot + 0x18);
                }
            }
        } else {
            body[0x53]--;
            if (!(Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 2)) {
                actor[0xAC] = 0;
                Obj_anim_set_pose(actor, 0, 0);
                actor[0xAD] = actor[0xAC];
                actor[0x9] = body[0x4C];
                actor[0xA] = body[0x4D];
                body[0x53] = 0x1E;
            }
        }
    } else if (*(s8 *)(actor + 0xA7) == -1) {
        if ((Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 2) && body[0x52] == 0) {
            actor[0xAC] = 1;
            actor[0xAD] = 0;
            body[0x4E] |= 4;
            body[0x52]--;
        } else {
            actor[0xAC] = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor[0xAD] = actor[0xAC];
            actor[0x9] = body[0x4C];
            actor[0xA] = body[0x4D];
            body[0x53] = 0x1E;
        }
    }
}

M2C_UNK Vec_move_by_heading(void *, void *, s32, s32, s32, s32);
s32 func_8004B414(u8 *);

void Actor33_act4(u8 *arg0) {
    s16 temp_v0_2;
    s8 temp_v0;
    u8 *state = arg0 + 0x2E8;

    if (M2C_FIELD(arg0, s16 *, 0x32E) != 0) {
        temp_v0 = M2C_FIELD(arg0, s8 *, 0x330);
        if (temp_v0 == 0) {
            Sound_call2(0xDB, arg0 + 0x14);
            M2C_FIELD(arg0, s8 *, 0x330) = 0x30;
        } else {
            M2C_FIELD(arg0, s8 *, 0x330) = temp_v0 - 1;
        }
        Vec_move_by_heading(arg0 + 0x14, arg0 + 0x1C, M2C_FIELD(arg0, s16 *, 0x56) + 0x800, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        if (!(func_8004B414(arg0) & 0x3000)) {
            temp_v0_2 = func_80048E6C(arg0);
            M2C_FIELD(arg0, s16 *, 0x16) = temp_v0_2;
            M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0_2 << 0x10);
        }
        M2C_FIELD(state, s16 *, 0x46) = (s16) (M2C_FIELD(state, u16 *, 0x46) - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0x336) = 0;
    M2C_FIELD(arg0, s8 *, 0x33B) = 0;
}

/* Recoil step of the walking enemy. Phases 0 and 1 slide it for the frames
 * counted at body 0x4B, backward or forward, losing speed as it goes. Phase 2
 * waits for the recovery animation. Each of them ends by going back to step 1.
 * Afterward the enemy is put on the ground unless it is over a ledge. */
void Actor33_act5(u8 *actor) {
    u8 *body = actor + 0x2E8;
    s32 y;

    body[0x48] = 0;
    switch (actor[0xA]) {
    case 0:
        if (body[0x4B] != 0) {
            body[0x4B]--;
            Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x56) + 0x800, *(s16 *)(actor + 0x44), 0, 0);
            *(s16 *)(actor + 0x44) -= 0xA;
        } else {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
        }
        break;
    case 1:
        if (body[0x4B] != 0) {
            body[0x4B]--;
            Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x44), 0, 0);
            *(s16 *)(actor + 0x44) -= 0xA;
        } else {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
        }
        break;
    case 2:
        if (actor[0xAD] != actor[0xAC]) {
            Obj_anim_set_pose(actor, actor[0xAC], 0);
            actor[0xAD] = actor[0xAC];
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
            actor[0xAC] = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor[0xAD] = actor[0xAC];
        }
        break;
    }
    if (!(func_8004B414(actor) & 0x3000)) {
        y = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = y;
        *(s32 *)(actor + 0x20) = y << 16;
    }
}

#include "stage_w5_pos_8010a5b0.h"
void func_80047148(u8 *, u8 *, u8 *);
void func_80052528(u8 *);

/* Leaves a burst behind and restarts the actor from its home position. */
void Actor33_act6(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Pos_8010A5B0 *)(effect + 0x38) = *(Pos_8010A5B0 *)(actor + 0x188);
        func_80047148(actor, actor + 0x180, effect);
    }
    func_80052528(actor);
    actor[0] = 1;
    actor[2] = 0;
    actor[3] = 1;
    actor[4] = 1;
    *(s32 *)(actor + 8) = 0;
    *(s32 *)(actor + 0xC) = 0;
    *(Pos_8010A5B0 *)(actor + 0x14) = *(Pos_8010A5B0 *)(actor + 0x190);
    ((Actor_8010A5B0 *)actor)->fx = *(s16 *)(actor + 0x188) << 16;
    ((Actor_8010A5B0 *)actor)->fy = *(s16 *)(actor + 0x18A) << 16;
    ((Actor_8010A5B0 *)actor)->fz = *(s16 *)(actor + 0x18C) << 16;
    Obj_move_by_heading(actor, (M2C_UNK)-0x300, (M2C_UNK)-0x400, (M2C_UNK)0);
    *(Pos_8010A5B0 *)(actor + 0x54) = *(Pos_8010A5B0 *)(actor + 0x54);
}

s32 Obj_aim_bearing_flags(void *, void *, void *, void *);
void Actor33_act3(void *arg);
M2C_UNK func_8010A8B8(void *);
extern ActorVector Player_aim_point;

void func_8010A6C0(void *arg0) {
    u8 temp_a0;
    u8 temp_v1;
    void *state;
    u8 *player;

    Player_aim_point = *(ActorVector *)&Player_pos;
    M2C_FIELD(arg0, ActorVector *, 0xC4) = M2C_FIELD(arg0, ActorVector *, 0x188);
    state = arg0 + 0x2E8;
    player = Player_work;
    if (((u32) M2C_FIELD(arg0, u32 *, 0x80) <= 0x7FFFFFU) && (M2C_FIELD(arg0, u8 *, 6) & 0x80)) {
        if (Obj_bearing_flags_heading(arg0, player, arg0 + 0x310, arg0 + 0x318, M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(arg0, s16 *, 0x32C)) & 2) {
            if (M2C_FIELD(arg0, u8 *, 0x33B) == 0) {
                temp_a0 = M2C_FIELD(arg0, u8 *, 9);
                M2C_FIELD(arg0, u8 *, 9) = 3U;
                M2C_FIELD(arg0, u8 *, 0x334) = temp_a0;
                M2C_FIELD(arg0, u8 *, 0x335) = (u8) M2C_FIELD(arg0, u8 *, 0xA);
                M2C_FIELD(arg0, u8 *, 0x336) = (u8) (M2C_FIELD(arg0, u8 *, 0x336) | 4);
            } else {
                goto block_6;
            }
        } else if (M2C_FIELD(arg0, u8 *, 0x33B) != 0) {
block_6:
            M2C_FIELD(state, u8 *, 0x53) = (u8) (M2C_FIELD(state, u8 *, 0x53) - 1);
        }
    }
    if (M2C_FIELD(arg0, u8 *, 9) != 3) {
        M2C_FIELD(arg0, ActorVector *, 0xC4) = M2C_FIELD(arg0, ActorVector *, 0x180);
        if (Obj_aim_bearing_flags(arg0, player, state + 0x28, state + 0x30) & 2) {
            temp_v1 = M2C_FIELD(state, u8 *, 0x4E);
            if (!(temp_v1 & 0xA)) {
                M2C_FIELD(state, u8 *, 0x4E) = (u8) (temp_v1 | 2);
                M2C_FIELD(state, s8 *, 0x50) = 0x14;
                M2C_FIELD(state, s8 *, 0x4F) = 3;
                M2C_FIELD(state, s8 *, 0x51) = 0;
            }
        }
    }
    if (M2C_FIELD(arg0, u8 *, 9) == 3) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(state, s8 *, 0x52) = 3;
        M2C_FIELD(state, u8 *, 0x53) = 0U;
        M2C_FIELD(state, u8 *, 0x4E) = (u8) (M2C_FIELD(state, u8 *, 0x4E) & 0xF5);
        Actor33_act3(arg0);
    } else {
        func_8010A8B8(arg0);
    }
}

/* Burst fire of the walking enemy. While bit 1 or 3 of the body flags at 0x4E
 * is set it waits out two counters, then launches a pair of shots from the
 * muzzle, one to each side, and uses up one burst from the count at 0x4F.
 * A target closer than 0x200000 makes it aim low. */
s32 func_8010A8B8(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x2E8;
    u8 *shot;
    s8 side;

    if (*(u32 *)(actor + 0x80) <= 0x1FFFFF) {
        body[0x54] = 1;
    } else {
        body[0x54] = 0;
    }
    if (body[0x4E] & 0xA) {
        if (body[0x50] == 0) {
            body[0x4E] |= 8;
            if (body[0x51] == 0) {
                body[0x51] = 5;
                if (body[0x4F] != 0) {
                    side = 1;
                    do {
                        shot = Shot_alloc();
                        if (shot != NULL) {
                            Sound_call2(0xEB, actor + 0x14);
                            shot[0] = 1;
                            shot[2] = 0x2E;
                            shot[3] = 0x42;
                            *(s16 *)(shot + 0x64) = *(s16 *)(actor + 0x56);
                            *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x188);
                            *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x18C);
                            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                            if (body[0x54] == 0) {
                                s32 y = *(u16 *)(actor + 0x18A) + 0x22;

                                *(s16 *)(shot + 0x66) = 0x80;
                                *(s16 *)(shot + 0x16) = y;
                                *(s32 *)(shot + 0x20) = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, 0x8F0);
                                } else {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, -0x8F0 & 0xFFFFF);
                                }
                            } else {
                                s32 y = *(u16 *)(actor + 0x18A) + 0x78;

                                *(s16 *)(shot + 0x66) = 0;
                                *(s16 *)(shot + 0x16) = y;
                                *(s32 *)(shot + 0x20) = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, 0x280);
                                } else {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, -0x280 & 0xFFFFF);
                                }
                            }
                        }
                    } while (--side >= 0);
                    body[0x4F]--;
                } else {
                    body[0x4E] &= 0xF5;
                }
            } else {
                body[0x51]--;
            }
        } else {
            body[0x50]--;
        }
    }
}

extern void (*D_801161BC[])(u8 *);
void Mem_copy_words(void *, void *, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Per-frame update of the second walker type. Keeps last frame's position,
 * runs the current step, then handles being hit and, while its beam is on,
 * the beam's sound and its damage area. */
void func_8010AAD8(u8 *actor) {
    u8 *body = actor + 0x308;
    s16 *pos = (s16 *)(actor + 0x14);

    *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
    *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x320);
    *(u16 *)(actor + 0x15E) = 0x4210;
    D_801161BC[actor[8]](actor);
    Mem_copy_words(actor + 0x310, (void *)0x1F800120, 8);
    Obj_model_build_yaw(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x50, 0x200, 0);
    }
    if (actor[0x36A] & 8) {
        if (*(s32 *)(actor + 0x5C) != *(s32 *)(actor + 0x320)) {
            if (*(s8 *)(actor + 0x370) == 0) {
                Sound_call2(0x147, pos);
                actor[0x370] = 0xA;
            } else {
                (*(s8 *)(actor + 0x370))--;
            }
        } else {
            actor[0x370] = 0;
        }
        *(ActorVector *)body = *(ActorVector *)(actor + 0x190);
        Hit_sphere_add(body, 0xA0, 0, 0x8000, actor[1], (s32 *)(body + 0x28),
                      *(u16 *)(body + 0x5C) | 0x04080000, 0, 0);
    }
    *(s32 *)(body + 0x28) = 0;
}

/* Sets up the enemy's sizes, shadow and health. */
void func_8010AC9C(u8 *actor) {
    u8 value;
    s32 link;
    u16 size;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x328) = 0;
    size = *(u16 *)(actor + 0x328);
    link = *(s32 *)(actor + 0x80);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    actor[0x36A] = 8;
    *(s16 *)(actor + 0x366) = 0x28;
    *(s16 *)(actor + 0x34C) = 2;
    *(s16 *)(actor + 0x34E) = 9;
    *(s16 *)(actor + 0x350) = 4;
    *(s32 *)(actor + 0x310) = 0;
    *(s32 *)(actor + 0x314) = 0;
    *(s32 *)(actor + 0x318) = 0;
    *(s32 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x320) = 0;
    *(s32 *)(actor + 0x324) = 0;
    *(s32 *)(actor + 0x32C) = 0;
    *(s32 *)(actor + 0x330) = 0;
    *(s32 *)(actor + 0x334) = 0;
    actor[0x36C] = 0;
    actor[0x36B] = 0;
    actor[0x370] = 0;
    *(s16 *)(actor + 0x368) = size;
    ((s32 *)actor)[0x348 / 4] = link;
    *(s16 *)(actor + 0x364) = Actor_param_tbl[actor[2]][0xA];
    Sight_probe_init(actor + 0x338, 0xC, -0x60);
    value = Actor_param_tbl[actor[2]][8];
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    *(s16 *)(actor + 0x6E) = value << 4;
    *(s16 *)(actor + 0xB0) = value << 4;
    *(s16 *)(actor + 0xB2) = value << 4;
}

s32 Sight_probe_check_heading(void *, void *, s32);
extern void (*D_801161C8[])(u8 *);

/* Per-frame update of the second walker type, whose private block is at 0x308.
 * Notes whether the player is in view, takes off any damage received (low 24
 * bits of the hit word), switches to step 3 when its health runs out, and
 * then runs the current step. */
void func_8010ADD8(u8 *actor) {
    u8 *body = actor + 0x308;
    s32 damage;

    if (Sight_probe_check_heading(body + 0x30, actor, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) == 0) {
        body[0x62] &= ~0x10;
    } else {
        body[0x62] = (body[0x62] | 0x10) & ~4;
    }
    damage = *(s32 *)(body + 0x28) & 0xFFFFFF;
    if (damage != 0) {
        *(s16 *)(actor + 0x15E) = 0x7FFF;
        *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0x6E);
        *(s16 *)(actor + 0x6E) -= damage;
        body[0x62] |= 4;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[0x9] = 3;
            actor[0xA] = 0;
            body[0x62] &= ~8;
        } else {
            Sound_call2(0xA0, actor + 0x14);
        }
    }
    D_801161C8[actor[0x9]](actor);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_8010AEE4 alone has 144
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

/* Mode 2: gives the actor's slot back. */
void func_8010AEE4(void) {
    Actor_free();
}

void func_8010B548(void *);

void func_8010AF04(void *arg0) {
    s8 temp_v0;
    u8 temp_a0;
    u8 temp_v1;
    void *state;
    u8 *player;

    state = arg0 + 0x308;
    player = Player_work;
    temp_v0 = M2C_FIELD(arg0, s8 *, 0x36C);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x36C) = (s8) (temp_v0 - 1);
    }
    temp_a0 = M2C_FIELD(arg0, u8 *, 0x36A);
    if (!(temp_a0 & 0x10)) {
        temp_v1 = M2C_FIELD(arg0, u8 *, 0x36B);
        if (temp_v1 == 0) {
            M2C_FIELD(arg0, u8 *, 0x36A) = (u8) (temp_a0 & 0xEF);
        } else {
            M2C_FIELD(arg0, u8 *, 0x36B) = (u8) (temp_v1 - 1);
            M2C_FIELD(arg0, u8 *, 0x36A) = (u8) (M2C_FIELD(arg0, u8 *, 0x36A) | 0x10);
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0x36B) = 0xB4U;
        if ((u32) (M2C_FIELD(arg0, s32 *, 0x80) + 0xFFFF7FFF) <= 0xA17FFEU) {
            Player_aim_point = *(ActorVector *)&Player_pos;
            M2C_FIELD(arg0, ActorVector *, 0xC4) = M2C_FIELD(arg0, ActorVector *, 0x190);
            if ((Obj_bearing_flags_heading(arg0, player, arg0 + 0x34C, arg0 + 0x354, M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(arg0, s16 *, 0x322)) & 2) && (M2C_FIELD(arg0, s8 *, 0x36C) == 0)) {
                M2C_FIELD(arg0, s8 *, 9) = 1;
                M2C_FIELD(arg0, s8 *, 0x36E) = 0;
                M2C_FIELD(arg0, s8 *, 0x36D) = 3;
            }
        }
    }
    if (M2C_FIELD(state, u8 *, 0x62) & 0x14) {
        M2C_FIELD(state, s16 *, 0x1A) = (s16) (((u16) M2C_FIELD(state, s16 *, 0x1A) + Vec_turn_step(arg0 + 0x14, player + 0x14, (M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(state, s16 *, 0x1A)) & 0xFFF, 0x10)) & 0xFFF);
        func_8010B548(arg0);
    }
}

extern s16 Player_pos_y;
extern s16 Player_pos_z;
s32 SquareRoot0(s32);
void Obj_throw_at_gravity(void *, void *, s32, s32, s32);
s32 rcos(s32);
s32 rsin(s32);

/* Firing step of the second walker type. Turns its gun a little toward the
 * player, launches a homing shot from the muzzle with a flash, and picks the
 * shot's target: the player if the line of fire is clear, otherwise a point
 * straight behind itself at the player's distance. Then it uses up one shot
 * and moves to step 2. */
void func_8010B0A8(u8 *actor) {
    u8 *body = actor + 0x308;
    u8 *player = Player_work;
    u8 *shot;
    u8 *flash;
    s32 c;

    if (*(s8 *)(body + 0x65) != 0) {
        *(s16 *)(body + 0x1A) = (*(u16 *)(body + 0x1A) + Vec_turn_step(actor + 0x14, player + 0x14, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) & 0xFFF, 0x10)) & 0xFFF;
        shot = Shot_alloc();
        if (shot != NULL) {
            Sound_call2(0x148, actor + 0x14);
            shot[0] = 3;
            shot[2] = 1;
            shot[4] = 0;
            shot[0xF] = 3;
            *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x198);
            *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x19A);
            *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x19C);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
            *(ActorVector *)(Player_work + 0xC4) = *(ActorVector *)(player + 0x14);
            *(ActorVector *)(actor + 0xC4) = *(ActorVector *)(actor + 0x190);
            if (Obj_bearing_flags_heading(actor, player, body + 0x44, body + 0x4C, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) & 2) {
                Player_aim_point.x = *(s16 *)(player + 0x14);
                Player_aim_point_y = Player_pos_y - 0x50;
                D_800B5278 = Player_pos_z;
            } else {
                *(u32 *)(actor + 0x80) = SquareRoot0(*(u32 *)(actor + 0x80));
                c = rcos(*(s16 *)(actor + 0x56) + 0x800 + *(s16 *)(body + 0x1A));
                Player_aim_point.x = *(s16 *)(actor + 0x14) + ((rsin(*(s16 *)(actor + 0x56) + 0x800 + *(s16 *)(body + 0x1A)) * *(u32 *)(actor + 0x80)) >> 12);
                Player_aim_point_y = Player_pos_y - 0x50;
                D_800B5278 = *(s16 *)(actor + 0x18) + ((c * *(u32 *)(actor + 0x80)) >> 12);
            }
            Obj_throw_at_gravity(shot, player, *(s16 *)(body + 0x5E), 0, 0xAC);
            func_8010B548(actor);
            flash = Effect_alloc();
            if (flash != NULL) {
                flash[0] = 3;
                flash[2] = 0x83;
                flash[3] = 0;
                *(s16 *)(flash + 0x1C) = *(s16 *)(actor + 0x198);
                *(s16 *)(flash + 0x1E) = *(s16 *)(actor + 0x19A);
                *(s16 *)(flash + 0x20) = *(s16 *)(actor + 0x19C);
            }
        }
        body[0x66] = 0x46;
        body[0x65]--;
        actor[0x9] = 2;
    }
}

void func_8010B374(void *arg0) {
    u8 temp_v0;
    void *state;
    u8 *player;

    state = arg0 + 0x308;
    player = Player_work;
    if ((M2C_FIELD(arg0, u8 *, 0x36A) & 0x14) && ((u8) M2C_FIELD(arg0, u8 *, 0x36E) < 0x3CU)) {
        M2C_FIELD(arg0, s16 *, 0x322) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x322) + Vec_turn_step(arg0 + 0x14, player + 0x14, (M2C_FIELD(arg0, s16 *, 0x56) + M2C_FIELD(arg0, s16 *, 0x322)) & 0xFFF, 0x10)) & 0xFFF);
        func_8010B548(arg0);
    }
    temp_v0 = M2C_FIELD(state, u8 *, 0x66);
    if (temp_v0 == 0) {
        if (M2C_FIELD(state, s8 *, 0x65) != 0) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
            return;
        }
        M2C_FIELD(state, s8 *, 0x65) = 3;
        M2C_FIELD(state, s8 *, 0x64) = 0x3C;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        return;
    }
    M2C_FIELD(state, u8 *, 0x66) = (u8) (temp_v0 - 1);
}

/* Destroys the second walker type. Leaves a blast at its body point. The
 * first variant then becomes a piece of wreckage thrown from that point;
 * the others go to routine 2.
 * The test of actor after the throw does nothing. It only keeps actor in use past the call, as
 * the original must have, so that the lines before it read through the saved register. */
void func_8010B444(u8 *actor) {
    u8 *blast = Effect_alloc();

    if (blast != NULL) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0x40;
        *(ActorVector *)(blast + 0x38) = *(ActorVector *)(actor + 0x190);
        func_80047148(actor, actor + 0x180, blast);
    }
    if (actor[3] == 0) {
        actor[0] = 1;
        actor[2] = 0;
        actor[3] = 1;
        actor[4] = 1;
        *(s32 *)(actor + 0x8) = 0;
        *(s32 *)(actor + 0xC) = 0;
        *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x190);
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x190) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x192) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x194) << 16;
        Obj_move_by_heading(actor, -0x300, -0x400, 0);
        if (actor != NULL) {
            blast = NULL;
        }
    } else {
        actor[8] = 2;
    }
}

s32 Vec_throw_pitch(void *, void *, s32, s32, s32);
void func_8010B710(void *arg, s16 wanted, s16 current);
void func_8010B768(void *, s32, s32);
void func_8010B7C0(void *, s32, s32);
void func_8010B804(void *, s32, s32);

/* Turns the second walker's head toward the player. On a frame where the
 * head angle was not yet refreshed it takes a new aim angle; otherwise it
 * works from the stored one. Either way, when the old and new angles lie in
 * opposite halves of the circle it picks the routine for crossing the
 * front or the back. */
void func_8010B548(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x308;
    u8 *player = (u8 *)&Player_work;
    s16 from;
    s16 to;

    if (*(s32 *)(actor + 0x348) == *(s32 *)(actor + 0x80)) {
        if (*(s16 *)(actor + 0x368) != *(s16 *)(actor + 0x328)) {
            to = *(s16 *)(actor + 0x328) & 0xFFF;
            from = *(s16 *)(actor + 0x368) & 0xFFF;
            if (from >= 0 && from < 0x800) {
                if (to >= 0x800 && to < 0xFFF) {
                    func_8010B710(actor, from, to);
                } else {
                    func_8010B768(actor, from, to);
                }
            }
            if (from >= 0x800 && from < 0xFFF) {
                if (to >= 0 && to < 0x800) {
                    func_8010B710(actor, from, to);
                } else {
                    func_8010B768(actor, from, to);
                }
            }
        }
    } else {
        from = *(s16 *)(actor + 0x328) & 0xFFF;
        *(ActorVector *)(player + 0xC4) = *(ActorVector *)&Player_pos;
        to = *(s16 *)(actor + 0x328) = *(s16 *)(actor + 0x368) = Vec_throw_pitch(actor + 0x198, player + 0xC4, *(s16 *)(actor + 0x366), 0, 0xAC) & 0xFFF;
        if (from >= 0 && from < 0x800) {
            if (to >= 0x800 && to < 0xFFF) {
                func_8010B7C0(actor, from, to);
            } else {
                func_8010B804(actor, from, to);
            }
        }
        if (from >= 0x800 && from < 0xFFF) {
            if (to >= 0 && to < 0x800) {
                func_8010B7C0(actor, from, to);
            } else {
                func_8010B804(actor, from, to);
            }
        }
    }
    *(s32 *)(body + 0x40) = *(s32 *)(actor + 0x80);
}

/* While the two are more than 0x20 apart, steps the actor's angle 0x20 AWAY from the wanted one
   (the twin below steps toward it). Otherwise sets it to the wanted one. */
void func_8010B710(void *arg, s16 wanted, s16 current) {
    typedef struct { u8 pad0[0x328]; s16 angle; } Actor_8010B710;
    Actor_8010B710 *actor = arg;

    if (__builtin_abs(wanted - current) > 0x20) {
        if (current < wanted) {
            actor->angle = current - 0x20;
        } else {
            actor->angle = current + 0x20;
        }
    } else {
        actor->angle = wanted;
    }
}

/* Moves the actor's angle toward the wanted one, by at most 0x20 each call. */
void func_8010B768(arg, wanted, current)
    void *arg;
    s16 wanted;
    s16 current;
{
    typedef struct { u8 pad0[0x328]; s16 angle; } Actor_8010B768;
    Actor_8010B768 *actor = arg;

    if (__builtin_abs(wanted - current) > 0x20) {
        if (current < wanted) {
            actor->angle = current + 0x20;
        } else {
            actor->angle = current - 0x20;
        }
    } else {
        actor->angle = wanted;
    }
}

/* Keeps the target near the wanted value when they are far apart. */
void func_8010B7C0(void *arg, s32 a1, s32 a2) {
    s16 want = a1;
    s16 cur = a2;
    s32 diff;

    diff = want - cur;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff >= 0x21) {
        *(s16 *)((u8 *)arg + 0x328) = (cur < want) ? want + 0x20 : want - 0x20;
    }
}

/* Keeps the target near the wanted value when they are far apart. */
void func_8010B804(void *arg, s32 a1, s32 a2) {
    s16 want = a1;
    s16 cur = a2;
    s32 diff;

    diff = want - cur;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff >= 0x21) {
        *(s16 *)((u8 *)arg + 0x328) = (cur < want) ? want - 0x20 : want + 0x20;
    }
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

#include "stage_st03_vec.h"

void Obj_anim_set();

/* Init: 100 above the floor, keeps that start point at 0x364, forward speed 0x10, random turn rate
 * (-8 to 7) and a random time (1 to 127 frames) to wander. */
void Actor4E_init(u8 *actor) {
    s32 startY;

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
    startY = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = startY;
    *(s32 *)(actor + 0x20) = startY << 16;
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

void func_8010BB90(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_8010BB90(actor);
}

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_mode3(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *home = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, home, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_8010BC6C((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_8010BB90((void *)work);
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

/* Mode 2: gives the actor's slot back. */
void Actor4E_free(void) {
    Actor_free();
}

s32 func_80048DAC();
s32 Actor_free();

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010BB90;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void func_8010BB90(SpinningActor *obj) {
    extern u16 D_801161E8[];
#define actor ((Actor_8010BB90 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))func_80048DAC)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))func_80048E6C)(actor);
    bob = D_801161E8[*(u16 *)0x1F800002 & 7];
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
#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void func_8010BC6C(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

/* Steps the sliding door through its opening states. */
void Big_actor01_main(UpdateActor *actor)
{
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    switch (actor->routine) {
    case 0:
        actor->flags |= 0x42;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02800280;
        *(s32 *)((u8 *)actor + 0x15C) = 0x280;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        *(s16 *)((u8 *)actor + 0x500) = 0;
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        break;
    case 2:
        break;
    case 3:
        if (*(s16 *)((u8 *)actor + 0x500) < 0x40) {
            actor->pos.x -= 4;
            actor->fixed.x = actor->pos.x << 16;
            actor->rot.y += 0x20;
        }
        *(u16 *)((u8 *)actor + 0x500) += 1;
        break;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 (*Big_actor01_r1_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor01_r1_main(void *arg0) {
    s32 var_v1;
    void *var_v0;

    Big_actor01_r1_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    var_v1 = 5;
    var_v0 = arg0 + 0x490;
    M2C_FIELD(arg0, s32 *, 0x454) = 0;
    M2C_FIELD(arg0, s32 *, 0x490) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A0) = 0;
    do {
        M2C_FIELD(var_v0, s32 *, 0x90) = 0;
        var_v1 -= 1;
        var_v0 -= 0x10;
    } while (var_v1 >= 0);
}

/* Sets up the large enemy and its work area. */
extern u8 **Big_actor_param_tbl;
void Big_actor01_r1_play(u8 *actor);

void Big_actor01_r1_init(u8 *actor) {
    u8 *work = actor + 0x440;
    s32 i;
    s32 color;

    actor[0] |= 0x42;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x2800280;
    color = 0x4210;
    *(s32 *)(actor + 0x15C) = 0x280;
    *(s16 *)(actor + 0x15E) = 0;
    for (i = 0xE; i >= 0; i--) {
        *(s16 *)(actor + i * 8 + 0x186) = color;
    }
    *(s32 *)(actor + 0x64) = 0;
    *(s16 *)(actor + 0x64) = 0xC;
    *(s16 *)(actor + 0x66) = 0x400;
    *(s16 *)(actor + 0x56) = 0xC00;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s16 *)(work + 0) = 0x180C;
    *(s16 *)(work + 0xF2) = 0;
    *(s32 *)(work + 4) = 0;
    *(s32 *)(work + 8) = 0;
    *(s32 *)(work + 0x14) = 0;
    *(s32 *)(work + 0x18) = 0;
    *(s32 *)(work + 0x50) = 0;
    *(s32 *)(work + 0x54) = 0;
    *(s32 *)(work + 0x60) = 0;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x80) = 0;
    *(s32 *)(work + 0x84) = 0;
    *(s16 *)(work + 0x40) = 0;
    *(s16 *)(work + 0xF6) = 0;
    for (i = 1; i >= 0; i--) {
        *(s32 *)(work + i * 4 + 0xE8) = 0;
    }
    for (i = 0; i < 6; i++) {
        *(s32 *)(work + i * 0x10 + 0x90) = 0;
        *(s32 *)(work + i * 0x10 + 0x94) = 0;
    }
    Sight_probe_init(work + 0x24, 0, -0x320);
    *(s16 *)(work + 0x42) = 0xC00;
    *(s16 *)(work + 0x44) = (*(u16 *)(actor + 0x56) + 0xC00) & 0xFFF;
    *(s16 *)(work + 0x46) = *(s16 *)(work + 0xF4) = Big_actor_param_tbl[actor[2]][0xE] << 5;
    *(s16 *)(work + 0xF0) = 0;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Big_actor_param_tbl[actor[2]][8] << 5;
    *(s32 *)(actor + 0x78) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(work + 0xF8) = *(u16 *)(actor + 0x6E);
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Big_actor01_r1_play(actor);
}

#include "stage_walker_8010c0a0.h"

/* Updates the walker: damage, state, animation, hit areas and the voice notices for lost life and armor. */
void Big_actor01_r1_play(u8 *arg) {
    extern void (*Big_actor01_r1_act_tbl[])();
    extern Vec_8010C0A0 D_80116260[];
    extern void func_8005D4C0(void);
    extern s32 func_8010EF3C();
    extern s32 func_8010EBE8();
    extern s32 func_8010E8A0();
    extern void func_8010ED90();
    extern s32 Moji_flag[];
    extern M2C_UNK MojiTaskExec2();
    Actor_8010C0A0 *actor = (Actor_8010C0A0 *)arg;
    Work_8010C0A0 *work = (Work_8010C0A0 *)(arg + 0x440);
    u8 *player = Player_work;
    s32 i;
    s32 color;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    color = 0x4210;
    for (i = 14; i >= 0; i--) {
        actor->joints[i].pad = color;
    }
    work->random = rand();
    func_8005D4C0();
    if (work->flags & 0x400) {
        u8 damage = Big_actor_param_tbl[actor->kind][0xB];
        if (actor->life - damage > 0) {
            actor->life -= damage;
            work->flags &= ~0x400;
        } else {
            work->hit |= 0x10000000;
            work->hit |= damage;
        }
    }
    if (work->flags & 0x4000) {
        u8 damage = Big_actor_param_tbl[actor->kind][0xF];
        if (actor->life - damage > 0) {
            actor->life -= damage;
            work->flags &= ~0x4000;
        } else {
            work->hit |= 0x10000000;
            work->hit |= damage;
        }
    }
    if (work->flags & 0x1000) {
        func_8010EF3C(actor);
    }
    if (work->flags & 4) {
        func_8010EBE8(actor);
    }
    Big_actor01_r1_act_tbl[actor->state](actor);
    actor->fixed.y = (actor->pos.y = (*(u16 *)0x1F800002 & 1) ? -1 : -2) << 16;
    if (work->flags & 1) {
        switch (actor->state) {
        case 0:
        case 6:
            actor->state = actor->nextState;
            break;
        case 3:
            if (actor->options & 4) {
                actor->options &= 0xFB;
                actor->state = 5;
                work->flags |= 0x100;
                break;
            }
        case 4:
        case 5:
        case 10:
            if (work->flags & 0x100) {
                work->flags &= ~0x100;
                if (*(s8 *)(player + 0x76) != 0 && *(Actor_8010C0A0 **)(player + 0xC0) == actor) {
                    actor->state = 7;
                    break;
                }
            }
        default:
            func_8010E8A0(actor);
            actor->state = 6;
            break;
        }
        actor->step = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->delay != 0) {
        work->delay--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set_pose(actor, actor->action, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *)0x1F800182 = work->turn;
    Obj_model_build_yaw(actor);
    if (work->leftPart != 0) {
        func_8010ED90(actor, 3);
    }
    if (work->rightPart != 0) {
        func_8010ED90(actor, 8);
    }
    if (work->notices & 1) {
        if (work->soundTimer == 0) {
            Sound_call2(0xF3, &actor->pos);
        }
        work->soundTimer++;
        if (work->soundTimer > 0x1E) {
            work->soundTimer = 1;
            Sound_call2(0xF4, &actor->pos);
        }
    } else {
        work->soundTimer = 0;
    }
    work->notices &= ~1;
    actor->moveX = (actor->pos.x - actor->prevPos.x) << 4;
    actor->moveY = (actor->pos.y - actor->prevPos.y) << 4;
    actor->moveZ = (actor->pos.z - actor->prevPos.z) << 4;
    if (work->flags & 0x200) {
        return;
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x200, 0x200, 1);
        func_80051B68((UpdateActor *)actor, 1, 0, Big_actor_param_tbl[actor->kind][0xC] | 0x1000000);
    }
    if (work->flags & 0x200) {
        return;
    }
    if (actor->flags & 1) {
        if (work->flags & 2) {
            work->pos = actor->pos;
            work->fixed.x = work->pos.x << 16;
            work->fixed.y = work->pos.y << 16;
            work->fixed.z = work->pos.z << 16;
            Vec_move_by_heading(&work->pos, &work->fixed, actor->rot.y, 0xD00, -0x3200, 0);
            Hit_sphere_add(&work->pos, 0x20, 0, 0x8000, actor->group, &work->hit, 0x4080000, 0, 0x80);
        }
        if (work->flags & 0x800) {
            for (i = 0; i < 6; i++) {
                work->pos = actor->pos;
                work->fixed.x = work->pos.x << 16;
                work->fixed.y = work->pos.y << 16;
                work->fixed.z = work->pos.z << 16;
                Vec_move_by_heading(&work->pos, &work->fixed, (actor->rot.y + work->turn) & 0xFFF, D_80116260[i].x * 16,
                              D_80116260[i].y * 16, D_80116260[i].z * 16);
                Hit_sphere_add(&work->pos, 0x40, 0, 0x8000, actor->group, (s32 *)((i << 4) + (s32)work + 0x90),
                              Big_actor_param_tbl[actor->kind][0xD] | 0x4080000, 0, 0x80);
                if (!(work->flags & 0x1000) && i < 2) {
                    if (work->flags & 0x8000) {
                        Effect_8010C0A0 *effect;

                        work->flags &= 0x7FFF;
                        effect = Effect_alloc();
                        if (effect != 0) {
                            effect->type = 5;
                            effect->x2 = 0x80;
                            effect->x3 = 0x42;
                            effect->xC = 1;
                            effect->xD = 0;
                            effect->pos = work->pos;
                        }
                    }
                    work->flames[i]->x = work->pos.x;
                    work->flames[i]->y = work->pos.y;
                    work->flames[i]->z = work->pos.z;
                }
            }
        }
        if (work->flags & 0x20) {
            work->rightPos = actor->joints[8];
            Hit_sphere_add(&work->rightPos, 0x100, 0, 0x8000, actor->group, work->rightHit,
                          Big_actor_param_tbl[actor->kind][0xA] | 0x4000000, 0, 0x80);
        }
        if (work->flags & 0x40) {
            work->leftPos = actor->joints[3];
            Hit_sphere_add(&work->leftPos, 0x100, 0, 0x8000, actor->group, work->leftHit,
                          Big_actor_param_tbl[actor->kind][0xA] | 0x4000000, 0, 0x80);
        }
    }
    if (work->flags & 0x200) {
        return;
    }
    if (Moji_flag[0] < 0) {
        return;
    }
    if (!(work->notices & 0x40) && work->health < actor->maxLife / 4) {
        work->notices |= 0x70;
        MojiTaskExec2(4, 6);
    }
    if (!(work->notices & 0x20) && work->health < actor->maxLife / 2) {
        work->notices |= 0x30;
        MojiTaskExec2(4, 5);
    }
    if (!(work->notices & 0x10) && actor->maxLife != work->health) {
        work->notices |= 0x10;
        MojiTaskExec2(4, 4);
    }
    if (!(work->notices & 8) && work->armor < work->maxArmor / 4) {
        work->notices |= 0xE;
        MojiTaskExec2(4, 3);
    }
    if (!(work->notices & 4) && work->armor < work->maxArmor / 2) {
        work->notices |= 6;
        MojiTaskExec2(4, 2);
    }
    if (!(work->notices & 2) && work->maxArmor != work->armor) {
        work->notices |= 2;
        MojiTaskExec2(4, 1);
    }
}

#include "stage_parts_8010cb1c.h"
void Shot_free(void *work);
void Big_actor_free(void *work);

/* Stops the two parts, removes the attached effects and frees the actor. */
M2C_UNK Big_actor01_r1_free(actor)
    u8 *actor;
{
    Parts_8010CB1C *body = (Parts_8010CB1C *)(actor + 0x440);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (body->parts[i] != NULL) {
            body->parts[i][0xA] = 2;
        }
    }
    if (body->glow != NULL) {
        Shot_free(body->glow);
    }
    if (body->trail != NULL) {
        Shot_free(body->trail);
    }
    Big_actor_free(actor);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void Big_actor01_r1_mode3(void) {
}

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 pad02[2];
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad06[0x3A];
    /* 0x40 */ s16 busy;
    /* 0x42 */ s16 turn;
    /* 0x44 */ s16 heading;
} Work_8010CBBC;

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ s16 pos[4];
    /* 0x1C */ u8 pad1C[0x5A];
    /* 0x76 */ s8 holding;
    /* 0x77 */ u8 pad77[0x49];
    /* 0xC0 */ u8 *held;
} Player_8010CBBC;

#define ABS_8010CBBC(x) ((x) < 0 ? -(x) : (x))

/* Waits up to a second, then picks the next attack from where the player stands and how far away they are. */
void Big_actor01_r1_act0(u8 *actor) {
    s32 func_8010E95C(u8 *actor);
    Work_8010CBBC *work = (Work_8010CBBC *)(actor + 0x440);
    Player_8010CBBC *player = (Player_8010CBBC *)Player_work;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
        work->timer = 0x3C;
    case 1:
        if (player->holding != 0 && player->held == actor) {
            if (--work->timer < 0) {
                actor[0xD] = func_8010E95C(actor);
                work->heading = (*(s16 *)(actor + 0x56) + work->turn) & 0xFFF;
                work->flags |= 1;
            }
        } else if (--work->timer < 0) {
            actor[0xD] = func_8010E95C(actor);
            work->heading = (*(s16 *)(actor + 0x56) + work->turn) & 0xFFF;
            work->flags |= 1;
        } else if (work->busy == 0) {
            if (ABS_8010CBBC(Player_pos_y - *(s16 *)(actor + 0x16)) < 0x200) {
                turn = Vec_turn_step(actor + 0x14, player->pos, *(s16 *)(actor + 0x56), 0x80);
                if (ABS_8010CBBC(turn) < 0x80 && *(u32 *)(actor + 0x80) <= 0x1FFFFF) {
                    actor[0xD] = 2;
                    work->heading = (*(s16 *)(actor + 0x56) + work->turn) & 0xFFF;
                    work->flags |= 1;
                } else if (ABS_8010CBBC(turn) < 0x80 && *(u32 *)(actor + 0x80) <= 0x11FFFFF) {
                    actor[0xD] = 0xB;
                    work->heading = (*(s16 *)(actor + 0x56) + work->turn) & 0xFFF;
                    work->flags |= 1;
                }
            } else {
                turn = Vec_turn_step(actor + 0x14, player->pos, *(s16 *)(actor + 0x56), 0x600);
                if (ABS_8010CBBC(turn) < 0x600) {
                    actor[0xD] = 1;
                    work->heading = (*(s16 *)(actor + 0x56) + work->turn) & 0xFFF;
                    work->flags |= 1;
                }
            }
        }
        break;
    }
}
#undef ABS_8010CBBC

/* Turns to the player, grabs a thrown object, holds it while it is active, then releases it and ends the action. */
void Big_actor01_r1_act1(u8 *actor) {
    u8 *work = actor + 0x440;
    u8 *player = Player_work;
    u8 *held;
    s32 func_8010EE60(u8 *actor, s32 index);

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 2;
        actor[0xA]++;
        break;
    case 1: {
        s32 turn;

        turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x10);
        *(s16 *)(actor + 0x56) = (*(s16 *)(actor + 0x56) + turn) & 0xFFF;
        *(s16 *)(work + 0x42) = (*(s16 *)(work + 0x42) - turn) & 0xFFF;
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 3;
            actor[0xA]++;
            func_8010EE60(actor, 3);
        }
        break;
    }
    case 2: {
        s32 turn;

        turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x10);
        *(s16 *)(actor + 0x56) = (*(s16 *)(actor + 0x56) + turn) & 0xFFF;
        *(s16 *)(work + 0x42) = (*(s16 *)(work + 0x42) - turn) & 0xFFF;
        held = *(u8 **)(work + 0x80);
        if (held == NULL) {
            actor[0xAC] = 4;
            actor[0xA] += 2;
        } else if (*(s8 *)(held + 0xC) != 0) {
            actor[0xAC] = 4;
            actor[0xA]++;
            *(s16 *)(work + 4) = 0xE;
        }
        break;
    }
    case 3:
        if (--*(s16 *)(work + 4) == 0) {
            actor[0xA]++;
            (*(s8 **)(work + 0x80))[0xC] -= 0x80;
            *(u8 **)(work + 0x80) = NULL;
        }
        break;
    case 4:
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(s16 *)(work + 0x40) = 0x78;
            *(u16 *)work |= 1;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010CFE8;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8010CFE8;

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[9];
    Vec_8010CFE8 pos;
    Fixed_8010CFE8 fixed;
    u8 pad2C[0x2A];
    u16 angle;
    u8 pad58[0xC];
    u16 homeAngle;
    u16 faceAngle;
    u8 pad68[0x3F];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
} Actor_8010CFE8;

typedef struct {
    u16 flags;
    s16 pad02;
    s16 timer;
    u8 pad06[0x3A];
    s16 delay;
    u16 turn;
    u8 pad44[0x24];
    Vec_8010CFE8 pos;
    Fixed_8010CFE8 fixed;
    u8 pad80[0x72];
    u16 bits;
} Work_8010CFE8;

/* Moves the actor out from its spot toward its heading and plays a swing: turn right, sweep left, turn back. */
void Big_actor01_r1_act2(void *arg) {
    extern Vec_8010CFE8 D_80116248;
    extern Fixed_8010CFE8 D_80116250;
    s32 Vec_heading();
    Actor_8010CFE8 *actor = arg;
    Work_8010CFE8 *work = (Work_8010CFE8 *)((u8 *)actor + 0x440);
    s32 angle;

    work->pos = D_80116248;
    work->fixed = D_80116250;
    angle = actor->homeAngle + Vec_heading(&D_80116248, &actor->pos);
    Vec_move_by_heading(&work->pos, &work->fixed, angle & 0xFFF, 0x5000, 0, 0);
    actor->pos = work->pos;
    actor->fixed = work->fixed;
    angle += actor->faceAngle;
    angle -= actor->angle;
    angle &= 0xFFF;
    work->turn = angle;
    work->bits |= 1;
    switch (actor->step) {
    case 0:
        actor->action = 5;
        actor->step++;
        work->timer = 7;
        work->flags |= 0x20;
        work->flags &= 0xFFBF;
        Sound_call2(0xFC, &actor->pos);
        break;
    case 1:
        if (--work->timer == 0) {
            actor->step++;
            work->timer = 0xE;
        }
        break;
    case 2:
        if (--work->timer == 0) {
            actor->step++;
            work->timer = 0x10;
            work->flags |= 0x40;
            work->flags &= 0xFFDF;
            Sound_call2(0xFC, &actor->pos);
        }
        actor->angle = (actor->angle + 0x1E) & 0xFFF;
        work->turn = (work->turn - 0x1E) & 0xFFF;
        break;
    case 3:
        if (--work->timer == 0) {
            actor->angle -= 2;
            work->turn += 2;
            actor->step++;
            work->timer = 0xA;
        }
        actor->angle = (actor->angle - 0x35) & 0xFFF;
        work->turn = (work->turn + 0x35) & 0xFFF;
        break;
    case 4:
        if (--work->timer == 0) {
            actor->step++;
        }
        actor->angle = (actor->angle + 0x2B) & 0xFFF;
        work->turn = (work->turn - 0x2B) & 0xFFF;
        break;
    case 5:
        if (actor->animEnd < 0) {
            work->delay = 0x5A;
            work->flags &= 0xFF9F;
            work->flags |= 1;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_8010D2F4;
typedef struct { s32 x, y, z, pad; } Fixed_8010D2F4;
typedef struct {
    u8 kind, variant, type, state, handler;
    u8 pad5[5];
    u8 step;
    u8 padB;
    u8 owner;
    u8 padD[2];
    u8 bits;
    u8 pad10[4];
    Vec_8010D2F4 pos;
    Fixed_8010D2F4 fixed;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
} Actor_8010D2F4;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[0x3C];
    s16 lean;
    u8 pad44[0x24];
    u8 pad68[6];
    s16 turn;
} Work_8010D2F4;
typedef struct {
    u8 pad0[0x14];
    Vec_8010D2F4 pos;
    u8 pad1C[0x5A];
    s8 held;
    u8 pad77[0x49];
    void *holder;
} Player_8010D2F4;
/* Swallows the player: turns to them, opens the mouth, fires one shot forward, waits, then closes and ends the action. */
void Big_actor01_r1_act3(void *arg) {
#define actor ((Actor_8010D2F4 *)arg)
#define ABS_8010D2F4(x) ((x) < 0 ? -(x) : (x))
    void func_8010E9C8();
    u8 *Actor_alloc();
    Work_8010D2F4 *work = (Work_8010D2F4 *)((u8 *)actor + 0x440);
    Player_8010D2F4 *player = (Player_8010D2F4 *)Player_work;
    Actor_8010D2F4 *shot;
    s32 turn;

    switch (actor->step) {
    case 0:
        actor->action = 0;
        actor->step++;
        work->timer = 0xF;
        work->turn = (u32)ABS_8010D2F4(Vec_turn_step(&player->pos, &actor->pos, actor->angle, 0x200)) >> 4;
        work->flags |= 0x2000;
        break;
    case 1:
        if (--work->timer < 0) {
            actor->step++;
            work->timer = 0xB;
            work->flags |= 2;
        }
        if (player->held == 0 || player->holder != actor) {
            turn = Vec_turn_step(&player->pos, &actor->pos, actor->angle, work->turn);
            actor->angle = (actor->angle + turn) & 0xFFF;
            work->lean = (work->lean - turn) & 0xFFF;
        } else {
            actor->step++;
            work->timer = 0xB;
            work->flags |= 2;
            Sound_call2(0xF7, &actor->pos);
        }
        break;
    case 2:
        if (--work->timer < 0) {
            actor->step++;
            work->timer = 0xA;
        }
        func_8010E9C8(actor, 0);
        break;
    case 3:
        if (--work->timer < 0) {
            shot = (Actor_8010D2F4 *)Actor_alloc();
            if (shot != NULL) {
                shot->kind = 1;
                shot->type = 0;
                shot->handler = 6;
                shot->state = 0;
                shot->owner = actor->variant;
                shot->bits = 1;
                shot->pos = actor->pos;
                shot->fixed = actor->fixed;
                Vec_move_by_heading(&shot->pos, &shot->fixed, actor->angle, 0xD00, -0x2E20, 0);
                shot->angle = (actor->angle + 0x800) & 0xFFF;
            }
            actor->step++;
            if (player->held == 0) {
                work->timer = 0x69;
            } else {
                work->timer = 0x2D;
            }
        }
        break;
    case 4:
        if ((actor->bits & 2) && --work->timer < 0) {
            actor->step++;
            work->timer = 0xB;
            Sound_call2(0xF8, &actor->pos);
        }
        break;
    case 5:
        if (--work->timer < 0) {
            actor->step++;
            actor->bits &= ~2;
            work->timer = 0xF;
            work->flags &= ~2;
        }
        func_8010E9C8(actor, 1);
        break;
    case 6:
        if (--work->timer < 0) {
            work->flags |= 1;
            work->flags &= ~0x2000;
        }
        break;
    }
#undef ABS_8010D2F4
#undef actor
}

typedef struct { s16 x, y, z, pad; } Vec_8010D6C0;
typedef struct { s32 x, y, z, pad; } Fixed_8010D6C0;
typedef struct {
    u8 kind, variant, type, state, handler;
    u8 pad5[5];
    u8 step;
    u8 padB;
    u8 owner;
    u8 padD[2];
    u8 bits;
    u8 pad10[4];
    Vec_8010D6C0 pos;
    Fixed_8010D6C0 fixed;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
} Actor_8010D6C0;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[0x3C];
    s16 lean;
    u8 pad44[0x24];
    union {
        struct { u8 pad68[6]; s16 turn; } aim;
        Vec_8010D6C0 spot;
    } u;
    Fixed_8010D6C0 spotFixed;
} Work_8010D6C0;
typedef struct {
    u8 pad0[0x14];
    Vec_8010D6C0 pos;
    u8 pad1C[0x5A];
    s8 held;
    u8 pad77[0x49];
    void *holder;
} Player_8010D6C0;
/* Swallows the player: turns to them, opens the mouth, fires four shots at random angles, waits, then closes and ends the action. */
void Big_actor01_r1_act4(void *arg) {
#define actor ((Actor_8010D6C0 *)arg)
#define ABS_8010D6C0(x) ((x) < 0 ? -(x) : (x))
    void func_8010E9C8();
    Work_8010D6C0 *work = (Work_8010D6C0 *)((u8 *)actor + 0x440);
    Player_8010D6C0 *player = (Player_8010D6C0 *)Player_work;
    Actor_8010D6C0 *shot;
    s32 i;
    s32 spread;
    s32 turn;

    switch (actor->step) {
    case 0:
        actor->action = 0;
        actor->step++;
        work->timer = 0xF;
        work->u.aim.turn = (u32)ABS_8010D6C0(Vec_turn_step(&player->pos, &actor->pos, actor->angle, 0x200)) >> 4;
        work->flags |= 0x2000;
        break;
    case 1:
        if (--work->timer < 0) {
            actor->step++;
            work->timer = 0xB;
            work->flags |= 2;
        }
        if (player->held == 0 || player->holder != actor) {
            turn = Vec_turn_step(&player->pos, &actor->pos, actor->angle, work->u.aim.turn);
            actor->angle = (actor->angle + turn) & 0xFFF;
            work->lean = (work->lean - turn) & 0xFFF;
        } else {
            actor->step++;
            work->timer = 0xB;
            work->flags |= 2;
            Sound_call2(0xF7, &actor->pos);
        }
        break;
    case 2:
        if (--work->timer < 0) {
            actor->step++;
            work->timer = 0xA;
        }
        func_8010E9C8(actor, 0);
        break;
    case 3:
        if (--work->timer < 0) {
            for (i = 0; i < 4; i++) {
                shot = (Actor_8010D6C0 *)Shot_alloc();
                if (shot != NULL) {
                    work->u.spot = actor->pos;
                    work->spotFixed.x = actor->pos.x << 16;
                    work->spotFixed.y = actor->pos.y << 16;
                    work->spotFixed.z = actor->pos.z << 16;
                    Vec_move_by_heading(&work->u.spot, &work->spotFixed, actor->angle, 0xD00, -0x3200, 0);
                    shot->kind = 1;
                    shot->type = 3;
                    shot->pos = work->u.spot;
                    spread = (rand() & 0x3FF) + 0x800;
                    shot->angle = actor->angle + spread - 0x200;
                }
            }
            actor->step++;
            if (player->held == 0) {
                work->timer = 0x69;
            } else {
                work->timer = 0x2D;
            }
        }
        break;
    case 4:
        if (--work->timer < 0) {
            actor->step++;
            work->timer = 0xB;
            Sound_call2(0xF8, &actor->pos);
        }
        break;
    case 5:
        if (--work->timer < 0) {
            actor->step++;
            work->timer = 0xF;
            work->flags &= ~2;
        }
        func_8010E9C8(actor, 1);
        break;
    case 6:
        if (--work->timer < 0) {
            work->flags |= 1;
            work->flags &= ~0x2000;
        }
        break;
    }
#undef ABS_8010D6C0
#undef actor
}

/* Attack sequence: rise, slam with a shake, then recover. */
void Big_actor01_r1_act5(u8 *actor) {
    s32 i;
    s32 color;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0xC;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xA]++;
            actor[0xAC] = 8;
            Sound_call2(0xA1, actor + 0x14);
            Sound_call2(0xA2, actor + 0x14);
            *(u16 *)(actor + 0x440) |= 0x400;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0x151, actor + 0x14);
            Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
        }
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0xB;
            actor[0xA]++;
        }
        color = 0x7FFF;
        for (i = 0xE; i >= 0; i--) {
            *(s16 *)(actor + i * 8 + 0x186) = color;
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(s16 *)(actor + 0x480) = 0x78;
            *(u16 *)(actor + 0x440) |= 1;
        }
        break;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Swing_Camera2(M2C_UNK, M2C_UNK, M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor01_r1_act10(void *arg0) {
    s32 temp_v1;
    u8 temp_a0;
    void *temp_s0;

    temp_a0 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_v1 = temp_a0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0xC;
        return;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 + 1);
            M2C_FIELD(arg0, s8 *, 0xAC) = 8;
            return;
        }
        return;
    case 2:
        if (M2C_FIELD(arg0, s8 *, 0xA6) != 0) {
            temp_s0 = arg0 + 0x14;
            Sound_call2(0x151, temp_s0);
            Swing_Camera2(0x10, 0x400, 0x2000, temp_s0);
        }
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0xB;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, u16 *, 0x440) = (u16) (M2C_FIELD(arg0, u16 *, 0x440) | 1);
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Pos_8010DD20;
typedef struct { s32 x, y, z, pad; } Fixed_8010DD20;

typedef struct {
    u16 flags;
    s16 unk2;
    s16 timer;
    u8 pad06[0x40 - 6];
    s16 busy;
    u16 turn;
    s16 target;
    u8 pad46[0x68 - 0x46];
    Pos_8010DD20 pos;
    Fixed_8010DD20 fixed;
    u8 pad80[0xF2 - 0x80];
    u16 moveFlags;
} Work_8010DD20;

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[2];
    s8 next;
    u8 pad0E[6];
    Pos_8010DD20 pos;
    Fixed_8010DD20 fixed;
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 orbit;
    s16 lean;
    u8 pad68[0x80 - 0x68];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    s8 stepSound;
    u8 padA7[5];
    u8 anim;
    u8 padAD[0x440 - 0xAD];
    Work_8010DD20 work;
} Actor_8010DD20;

typedef struct {
    u8 pad00[0x14];
    Pos_8010DD20 pos;
    u8 pad1C[0x76 - 0x1C];
    s8 holding;
    u8 pad77[0xC0 - 0x77];
    Actor_8010DD20 *held;
} Player_8010DD20;

#define ABS_8010DD20(x) ((x) < 0 ? -(x) : (x))

/* Circles the middle of the room while facing the player, then chooses the next attack from the distance and the direction, or when the time is up. */
void Big_actor01_r1_act6(void *arg) {
    extern Pos_8010DD20 D_80116248;
    extern Fixed_8010DD20 D_80116250;
    extern s32 Vec_heading();
    s32 func_8010E95C();
    Actor_8010DD20 *actor = arg;
    Work_8010DD20 *work = &actor->work;
    Player_8010DD20 *player = (Player_8010DD20 *)Player_work;
    s32 turn;
    s16 angle;
    s16 aim;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim = 1;
        if (work->flags & 0x80) {
            actor->orbit = -actor->orbit;
            actor->lean = -actor->lean;
        }
        work->timer = 0x78;
    case 1:
        work->pos = actor->pos;
        work->fixed = actor->fixed;
        Vec_move_by_heading(&work->pos, &work->fixed, (actor->angle + work->turn) & 0xFFF, 0x800, 0, 0);
        turn = Vec_turn_step(&actor->pos, &work->pos, actor->angle, 0x20);
        actor->angle = (actor->angle + turn) & 0xFFF;
        work->turn = (work->turn - turn) & 0xFFF;
        work->pos = D_80116248;
        work->fixed = D_80116250;
        angle = actor->orbit + Vec_heading(&D_80116248, &actor->pos);
        Vec_move_by_heading(&work->pos, &work->fixed, angle & 0xFFF, 0x5000, 0, 0);
        work->moveFlags |= 1;
        angle = (angle + actor->lean - actor->angle) & 0xFFF;
        work->turn = angle;
        actor->pos = work->pos;
        actor->fixed = work->fixed;
        if (player->holding != 0 && player->held == actor) {
            if (--work->timer < 0) {
                actor->next = func_8010E95C(actor);
                work->target = (actor->angle + work->turn) & 0xFFF;
                work->flags |= 1;
            }
        } else if (--work->timer < 0) {
            actor->next = func_8010E95C(actor);
            work->target = (actor->angle + work->turn) & 0xFFF;
            work->flags |= 1;
        } else if (work->busy == 0) {
            if (ABS_8010DD20(Player_pos_y - actor->pos.y) < 0x200) {
                aim = Vec_turn_step(&actor->pos, &player->pos, actor->angle, 0x80);
                if (ABS_8010DD20(aim) < 0x80 && actor->distance <= 0x1FFFFF) {
                    actor->next = 2;
                    work->target = (actor->angle + work->turn) & 0xFFF;
                    work->flags |= 1;
                } else if (ABS_8010DD20(aim) < 0x80 && actor->distance <= 0x11FFFFF) {
                    actor->next = 0xB;
                    work->target = (actor->angle + work->turn) & 0xFFF;
                    work->flags |= 1;
                }
            } else {
                aim = Vec_turn_step(&actor->pos, &player->pos, actor->angle, 0x600);
                if (ABS_8010DD20(aim) < 0x600) {
                    actor->next = 1;
                    work->target = (actor->angle + work->turn) & 0xFFF;
                    work->flags |= 1;
                }
            }
        }
        break;
    }
    if (actor->stepSound != 0) {
        Sound_call2(0xF6, &actor->pos);
    }
}
#undef ABS_8010DD20

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern s16 Player_heading;

/* Picks the side step by whether the player is in view, then waits for it to end. */
void Big_actor01_r1_act7(u8 *actor) {
    u8 step = actor[0xA];
    u8 *player = Player_work;

    switch (step) {
    case 0:
        actor[0xA] = step + 1;
        if (Vec_facing_check_fixed(actor + 0x1C, (*(s16 *)(actor + 0x56) + 0x400) & 0xFFF, 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            actor[0xAC] = 6;
            *(u16 *)(actor + 0x440) = (*(u16 *)(actor + 0x440) | 0x40) & 0xFFDF;
        } else {
            actor[0xAC] = 7;
            *(u16 *)(actor + 0x440) = (*(u16 *)(actor + 0x440) | 0x20) & 0xFFBF;
        }
        Sound_call2(0xFC, actor + 0x14);
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(u16 *)(actor + 0x440) = (*(u16 *)(actor + 0x440) | 1) & 0xFE9F;
        }
        break;
    }
}

#include "stage_aim_10e254.h"
extern Shot10E254 D_80116290[];
extern s32 Moji_flag[];
M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK func_8005D6E8(u8 *);

/* Run the turret's volley: aim, fire several shots, then recover. */
void Big_actor01_r1_act8(u8 *actor) {
    u8 *work = actor + 0x440;
    u8 *effect;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0xC;
        *(s16 *)(actor + 0x444) = 5;
        *(s16 *)(actor + 0x446) = 0;
        actor[0xB] = 0;
        MojiTaskExec2(0, 8);
        *(u16 *)(actor + 0x532) |= 0x7E;
        break;
    case 1:
        if (--*(s16 *)(actor + 0x444) < 0) {
            *(Pos10E254 *)(actor + 0x4A8) = *(Pos10E254 *)(actor + 0x14);
            *(Long10E254 *)(actor + 0x4B0) = *(Long10E254 *)(actor + 0x1C);
            Vec_move_by_heading(actor + 0x4A8, actor + 0x4B0, *(s16 *)(actor + 0x56), 0xD00,
                          -(*(s16 *)(actor + 0x446) << 9), 0);
            Vec_move_by_heading(actor + 0x4A8, actor + 0x4B0, *(s16 *)(actor + 0x446) << 9,
                          D_80116290[actor[0xB]].speed, D_80116290[actor[0xB]].lift, 0);
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x41;
                effect[0xC] = 1;
                effect[0xD] = 0;
                *(Pos10E254 *)(effect + 0x38) = *(Pos10E254 *)(actor + 0x4A8);
            }
            if (++*(s16 *)(actor + 0x446) >= 8) {
                if (++actor[0xB] >= 4) {
                    actor[0xAC] = 8;
                    actor[0xA]++;
                    *(u16 *)(actor + 0x440) &= 0xF7FD;
                }
                *(s16 *)(actor + 0x446) = 0;
            }
            *(s16 *)(work + 4) = 2;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0x151, actor + 0x14);
            Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
        }
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 9;
            actor[0xA]++;
        }
        break;
    case 3:
        if (!(Moji_flag[0] & 0x08000000)) {
            actor[9] = 9;
            Sce_flag_on(0x604);
            func_80052528(actor);
            *(s16 *)(actor + 0x440) = 0x200;
            func_8005D6E8(actor);
        } else if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 8;
            actor[0xA]--;
        }
        break;
    }
    if (*(s16 *)(work + 0xF6) >= 8) {
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    } else {
        *(s16 *)(actor + 0x15E) = 0x4210;
    }
    *(u16 *)(work + 0xF6) = (*(u16 *)(work + 0xF6) + 1) & 0xF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor01_r1_act9(void *arg0) {
    M2C_FIELD(arg0, s8 *, 172) = 10;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[9];
    s16 pos[4];
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x4F];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
} Actor_8010E590;

typedef struct {
    u16 flags;
    u8 pad02[0x3E];
    s16 delay;
    u16 turn;
    u8 pad44[0x3C];
    s8 *left;
    s8 *right;
} Work_8010E590;

/* Turns to the player, makes the two arm objects, waits until each one is ready and then lets them go. */
void Big_actor01_r1_act11(void *arg) {
    s32 func_8010EE60(u8 *actor, s32 index);
    Actor_8010E590 *actor = arg;
    Work_8010E590 *work = (Work_8010E590 *)((u8 *)actor + 0x440);
    u8 *player = Player_work;

    switch (actor->step) {
    case 0:
        actor->action = 0xD;
        actor->step++;
        break;
    case 1: {
        s32 turn = Vec_turn_step(actor->pos, player + 0x14, actor->angle, 0x10);

        actor->angle = (actor->angle + turn) & 0xFFF;
        work->turn = (work->turn - turn) & 0xFFF;
        if (actor->animEnd < 0) {
            actor->step++;
            func_8010EE60((u8 *)actor, 3);
            func_8010EE60((u8 *)actor, 8);
            if (work->left != NULL) {
                if (work->right != NULL) {
                    actor->step++;
                } else {
                    actor->step += 2;
                }
            } else if (work->right != NULL) {
                actor->step += 3;
            } else {
                actor->action = 0xF;
                actor->step += 5;
            }
        }
        break;
    }
    case 2: {
        s32 turn = Vec_turn_step(actor->pos, player + 0x14, actor->angle, 0x10);

        actor->angle = (actor->angle + turn) & 0xFFF;
        work->turn = (work->turn - turn) & 0xFFF;
        if (work->left[0xC] != 0 && work->right[0xC] != 0) {
            actor->action = 0xE;
            actor->step += 3;
        }
        break;
    }
    case 3: {
        s32 turn = Vec_turn_step(actor->pos, player + 0x14, actor->angle, 0x10);

        actor->angle = (actor->angle + turn) & 0xFFF;
        work->turn = (work->turn - turn) & 0xFFF;
        if (work->left[0xC] != 0) {
            actor->action = 0xE;
            actor->step += 2;
        }
        break;
    }
    case 4: {
        s32 turn = Vec_turn_step(actor->pos, player + 0x14, actor->angle, 0x10);

        actor->angle = (actor->angle + turn) & 0xFFF;
        work->turn = (work->turn - turn) & 0xFFF;
        if (work->right[0xC] != 0) {
            actor->action = 0xE;
            actor->step++;
        }
        break;
    }
    case 5:
        if (actor->animEnd < 0) {
            actor->action = 0xF;
            actor->step++;
            if (work->left != NULL) {
                work->left[0xC] -= 0x80;
                work->left = NULL;
            }
            if (work->right != NULL) {
                work->right[0xC] -= 0x80;
                work->right = NULL;
            }
        }
        break;
    case 6:
        if (actor->animEnd < 0) {
            work->delay = 0x78;
            work->flags |= 1;
        }
        break;
    }
}

extern s8 D_800B5226;
extern u8 *D_800B5270;

/* Turns the actor away when it cannot reach the player. */
s32 func_8010E8A0(u8 *work) {
    u16 *flags = (u16 *)(work + 0x440);
    u8 *player = Player_work;

    if ((D_800B5226 != 0 && D_800B5270 == work) ||
        Vec_facing_check_fixed(work + 0x1C, *(u16 *)(work + 0x484), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
        *flags &= 0xFF7F;
    } else {
        *(u16 *)(work + 0x440) |= 0x80;
        *(u16 *)(work + 0x482) = (*(u16 *)(work + 0x482) + 0x800) & 0xFFF;
    }
    return 1;
}

s32 func_8010E95C(u8 *actor) {
    u8 *state = actor + 0x440;

    if (D_800B5226 != 0 && D_800B5270 == actor) {
        if ((*(u16 *)(D_800B5270 + 0x442) & 0xF) < 6) {
            return 4;
        }
        return 3;
    }
    if ((*(u16 *)(state + 2) & 0xF) < 9) {
        return 4;
    }
    return 3;
}

u8 *Model_face_get(s32, s32);
u8 *Model_vertex_get(s32, s32);
// Fetches the three parts of each of three limbs and shifts them out or in.
void func_8010E9C8(u8 *actor, s32 side) {
    u8 *work = actor + 0x440;
    s16 i;
    u8 *part;

    for (i = 0; i < 3; i++) {
        *(u8 **)(work + 0x34) = Model_face_get(*(s32 *)(actor + 0x88), (i << 24) | 0x10E01);
        *(u8 **)(work + 0x38) = Model_vertex_get(*(s32 *)(actor + 0x88), (i << 24) | 0x10E04);
        *(u8 **)(work + 0x3C) = Model_vertex_get(*(s32 *)(actor + 0x88), (i << 24) | 0x10E05);
        if (side == 0) {
            part = *(u8 **)(work + 0x38);
            *(u16 *)(part + 2) -= 0x58;
            part = *(u8 **)(work + 0x3C);
            *(u16 *)(part + 2) -= 0x58;
            part = *(u8 **)(work + 0x34);
            part[5] += 4;
            part = *(u8 **)(work + 0x34);
            part[7] += 4;
        } else {
            part = *(u8 **)(work + 0x38);
            *(u16 *)(part + 2) += 0x58;
            part = *(u8 **)(work + 0x3C);
            *(u16 *)(part + 2) += 0x58;
            part = *(u8 **)(work + 0x34);
            part[5] -= 4;
            part = *(u8 **)(work + 0x34);
            part[7] -= 4;
        }
    }
}

u8 *Big_actor_alloc();
void Vec_fixed_to_short(void *, void *);
void func_8005D620();

/* Spawns the falling light; returns 1 when no slot is free. */
s32 func_8010EB40(void) {
    u8 *light = Big_actor_alloc();

    if (light != 0) {
        light[0] = 1;
        light[2] = 1;
        light[3] = 0;
        light[4] = 1;
        light[0xC] = 1;
        light[0xD] = 0;
        light[0xE] = 0;
        light[0xF] = 1;
        *(s32 *)(light + 0x1C) = 0xEB000000;
        *(s32 *)(light + 0x20) = 0xFFFF0000;
        *(s32 *)(light + 0x24) = 0x1A000000;
        Vec_fixed_to_short(light + 0x1C, light + 0x14);
        *(u16 *)(light + 0xB0) = 0;
        *(u16 *)(light + 0x6E) = 0;
        func_8005D620(light, 0, 0, 0x50, 0x208080);
        return 0;
    }
    return 1;
}

#include "stage_w5_hurt_8010ebe8.h"
s32 Pl_invincible_on();

/* Applies the damage recorded at 0x454 and reacts to it. */
s32 func_8010EBE8(u8 *actor) {
    Part_8010EBE8 *part = (Part_8010EBE8 *)(actor + 0x440);
    s32 hit = *(s32 *)(actor + 0x454);
    s32 damage = hit & 0xFFFFFF;
    s32 i;
    s32 full;

    if (damage != 0 && !(hit & 0x20000000)) {
        if (hit & 0x18000000) {
            *(u16 *)(actor + 0x440) = (*(u16 *)(actor + 0x440) | 0x100) & 0xBBFF;
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                if (Pl_invincible_on() != 0) {
                    ((Part_8010EBE8 *)(actor + 0x440))->flags &= 0xFFF3;
                    ((s16 *)actor)[0x37] = 0;
                    damage = Big_actor_param_tbl[actor[2]][9];
                    actor[9] = 8;
                    *(s16 *)(actor + 0xA) = 0;
                } else {
                    *(u16 *)(actor + 0x6E) = 1;
                }
            }
            if (part->flags & 8) {
                part->count += damage;
                if ((part->state & 0x20000000) || (s16)part->count >= Big_actor_param_tbl[actor[2]][9]) {
                    Sound_call2((M2C_UNK)0xA2, actor + 0x14);
                    part->count = 0;
                }
            } else {
                Sound_call2((M2C_UNK)0xA0, actor + 0x14);
            }
            full = 0x7FFF;
            for (i = 0xE; i >= 0; i--) {
                *(s16 *)(actor + i * 8 + 0x186) = full;
            }
            part->health = *(u16 *)(actor + 0x6E);
        } else {
            Sound_call2((M2C_UNK)0xA3, actor + 0x14);
        }
    }
    return 1;
}

void ApplyMatrix(void *, void *, void *);

/* Hangs a piece below one of the actor's joints. */
void func_8010ED90(u8 *actor, s32 joint) {
    u8 *part = *(u8 **)((s32)actor + ((joint >> 3) << 2) + 0x4C0);

    *(s16 *)(part + 0x14) = 0;
    *(s16 *)(part + 0x16) = 0x7D0;
    *(s16 *)(part + 0x18) = 0;
    ApplyMatrix(actor + 0x240 + joint * 32, part + 0x14, part + 0x1C);
    actor += joint * 8;
    *(s16 *)(part + 0x14) = *(u16 *)(actor + 0x180) + *(s32 *)(part + 0x1C);
    *(s16 *)(part + 0x16) = *(u16 *)(actor + 0x182) + *(s32 *)(part + 0x20);
    *(s16 *)(part + 0x18) = *(u16 *)(actor + 0x184) + *(s32 *)(part + 0x24);
    *(s32 *)(part + 0x1C) = *(s16 *)(part + 0x14) << 16;
    *(s32 *)(part + 0x20) = *(s16 *)(part + 0x16) << 16;
    *(s32 *)(part + 0x24) = *(s16 *)(part + 0x18) << 16;
}

#include "stage_w7_8010ee60.h"

/* Spawns a child actor at one of the actor's stored points. */
s32 func_8010EE60(u8 *actor, s32 index)
{
    UpdateActor *child;
    Work8010EE60 *work = (Work8010EE60 *)(actor + 0x440);

    child = (UpdateActor *)Shot_alloc();
    if (child) {
        work->child[index >> 3] = child;
        child->flags = 1;
        child->kind = 2;
        child->pad3[1] = 0;
        child->pad3[0] = 0;
        child->options = 0;
        child->pos = *(ActorVector *)(actor + index * 8 + 0x180);
        child->fixed.x = child->pos.x << 16;
        child->fixed.y = child->pos.y << 16;
        child->fixed.z = child->pos.z << 16;
        return 1;
    }
    work->child[index >> 3] = 0;
    return 0;
}

/* Applies the hits on every part and starts the collapse when out of life. */
#include "stage_drop_8010ef3c.h"
extern Drop8010EF3C D_801161F8[];
u8 *func_80113C4C(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);
s32 MojiTaskExec2(s32, s32);

s32 func_8010EF3C(u8 *actor) {
    u8 *work = actor + 0x440;
    s32 flags = 0;
    s32 damage = 0;
    s32 i;
    Drop8010EF3C *drop;

    for (i = 0; i < 6; i++) {
        damage += ((Slot8010EF3C *)(work + 0x90))[i].hit & 0xFFFFFF;
        flags |= ((Slot8010EF3C *)(work + 0x90))[i].hit & 0x38000000;
    }
    if (damage != 0) {
        if (flags & 0x38000000) {
            *(s16 *)(work + 0x46) -= damage;
            if (*(s16 *)(work + 0x46) <= 0) {
                if (*(u16 *)work & 0x2000) {
                    *(s16 *)(work + 0x46) = 1;
                } else {
                    *(s16 *)(work + 0x46) = 0;
                    *(u16 *)work = (*(u16 *)work | 0x8000) & 0xEFFF;
                    *(s16 *)(actor + 0x64) >>= 1;
                    for (i = 0; i < 2; i++) {
                        drop = &D_801161F8[i];
                        *(u8 **)(work + i * 4 + 0xE8) = ((u8 *(*)(u16 *, u8, u8, s16, s32, s32))func_80113C4C)((u16 *)(actor + 0x1D8), drop->type,
                                                                      drop->variant, drop->frames,
                                                                      drop->param, 0);
                    }
                    actor[9] = 0xA;
                    *(s16 *)(actor + 0xA) = 0;
                    MojiTaskExec2(4, 7);
                    *(u16 *)(work + 0xF2) |= 0xE;
                    *(u16 *)work |= 0x4000;
                }
            }
            Sound_call2(0xA2, actor + 0x14);
            *(s16 *)(actor + 0x1DE) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

M2C_UNK Big_actor01_r1_free();

/* Action 0: has no code of its own and runs the routine of action 1. */
void func_8010F0D4(void) {
    Big_actor01_r1_free();
}

extern void (*D_801162B0[])(UpdateActor *, void *, void *);
void func_8010FA88();

/* Runs the state handler and keeps the face and animation in step. */
void Big_actor0B_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    D_801162B0[actor->pad3[0]](actor, Scene_work, (u8 *)actor + 0x480);
    func_8010FA88(actor, (u8 *)actor + 0x480);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

RODATA_FILE(01);
/* Plays one person's part in the scene, routine by routine: walks, changes face and action at set times of the scene clock. */
void func_8010F1F0(void *arg, void *arg1, void *face) {
#define actor ((UpdateActor *)arg)
#define CLOCK_PAGE (((u8 *)arg1)[9])
#define CLOCK_TIMER (*(s32 *)((u8 *)arg1 + 0x10))
#define FACE(index) ((void (*)(void *, void *, s32))func_8010FA0C)(actor, face, index)
#define WALK(speed) ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0)
    void func_8010FA0C(u8 *actor_, s8 *slot, s32 index);

    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)arg + 0x158) = 0x1400140;
        *(s32 *)((u8 *)arg + 0x15C) = 0x140;
        actor->x15E = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)arg + 0x78) = 0;
        actor->prevAction = 0xFF;
        FACE(0);
        actor->step = 0;
        ((u8 *)arg)[0xA] = 0;
        ((u8 *)arg)[0xB] = 0;
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (CLOCK_PAGE == 2) {
            switch (CLOCK_TIMER) {
            case 10:
                FACE(1);
                break;
            case 40:
                FACE(2);
                break;
            case 45:
                actor->routine++;
                break;
            }
        }
        break;
    case 2:
        if (actor->seqCode != -1 && actor->seq0 >= 0x25) {
            WALK(0x48);
        }
        if (CLOCK_PAGE == 3 && CLOCK_TIMER == 1) {
            FACE(4);
            actor->routine++;
        }
        break;
    case 3:
        actor->action = 2;
        actor->routine++;
        break;
    case 4:
        WALK(0x40);
        if (actor->seqCode == -1) {
            actor->routine++;
        }
        break;
    case 5:
        actor->action = 7;
        actor->routine++;
        break;
    case 6:
        if (CLOCK_PAGE == 4) {
            switch (CLOCK_TIMER) {
            case 60:
                FACE(3);
                break;
            case 130:
                FACE(4);
                break;
            case 140:
                actor->routine++;
                break;
            }
        }
        break;
    case 7:
        actor->action = 3;
        FACE(5);
        actor->routine++;
        break;
    case 8:
        if (CLOCK_PAGE == 4 && CLOCK_TIMER == 150) {
            FACE(6);
        } else if (CLOCK_PAGE == 5 && CLOCK_TIMER == 1) {
            FACE(8);
            actor->routine++;
        }
        break;
    case 9:
        actor->action = 4;
        actor->prevAction = 0xFF;
        if (CLOCK_PAGE == 5 && CLOCK_TIMER == 110) {
            actor->routine++;
        }
        break;
    case 10:
        if (CLOCK_TIMER == 120) {
            FACE(7);
        }
        WALK(0xA0);
        if (actor->seqCode == -1) {
            FACE(8);
            actor->routine++;
        }
        break;
    case 11:
        actor->action = 8;
        actor->routine++;
        break;
    case 12:
        if (CLOCK_PAGE == 6 && CLOCK_TIMER == 1) {
            actor->action = 5;
            FACE(10);
            actor->routine++;
        }
        break;
    case 13:
        actor->prevAction = 0xFF;
        switch (CLOCK_TIMER) {
        case 10:
        case 110:
        case 200:
        case 260:
            FACE(9);
            break;
        case 100:
        case 170:
        case 240:
        case 310:
            FACE(10);
            break;
        case 350:
            FACE(9);
            actor->routine++;
            break;
        }
        break;
    case 14:
        if (CLOCK_PAGE == 6 && CLOCK_TIMER == 360) {
            FACE(10);
        } else if (CLOCK_PAGE == 7 && CLOCK_TIMER == 10) {
            actor->routine++;
        }
        break;
    case 15:
        actor->action = 6;
        actor->routine++;
        break;
    case 16:
        if (actor->seq0 >= 0x12) {
            actor->rot.y += 0x14;
            WALK(-0xA0);
        }
        break;
    }
#undef actor
#undef CLOCK_PAGE
#undef CLOCK_TIMER
#undef FACE
#undef WALK
}

/* Drives a scene character by the event's cues: changes its face, walks it off and frees its prop. */
void func_8010F774(u8 *actor, u8 *event, u8 *slot) {
    void func_8010FA0C();
    void func_8010FBD0();

    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 0x10;
        actor[0xAD] = 0xFF;
        func_8010FA0C(actor, slot, 1);
        func_8010FBD0(actor, slot);
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xB] = 0;
        actor[8]++;
        break;
    case 1:
        if (event[9] == 0) {
            switch (*(s32 *)(event + 0x10)) {
            case 0x2D:
            case 0x5F:
                func_8010FA0C(actor, slot, 0);
                break;
            case 0x41:
            case 0xEB:
                func_8010FA0C(actor, slot, 1);
                break;
            }
        } else if (event[9] == 1 && event[7] == 1) {
            func_8010FA0C(actor, slot, 0);
            *(s16 *)slot = 0;
            actor[8]++;
        }
        break;
    case 2:
        actor[0xAC] = 0x11;
        actor[8]++;
    case 3:
        if (event[7] == 2) {
            actor[8]++;
        }
        break;
    case 4:
        *(s16 *)slot = 0;
        actor[0xAC] = 0x12;
        actor[8]++;
        break;
    case 5:
        if (*(s16 *)slot >= 0x1F) {
            event[7] = 3;
        }
        (*(s16 *)slot)++;
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[8]++;
        }
        if (actor[0xA4] >= 0x10) {
            Obj_move_by_heading(actor, -0x37, 0, 0);
        }
        break;
    case 6:
        actor[0xAC] = 0x13;
        func_8010FA0C(actor, slot, 2);
        actor[8]++;
        break;
    case 7:
        Actor_free(*(void **)(slot + 0x14));
        actor[8]++;
        break;
    case 8:
        break;
    }
    if (actor[8] < 6) {
        Shadow_queue_obj((UpdateActor *)actor, 0x40, 0x200, 0);
    }
}

extern s32 D_80116334[];
extern s32 D_80116360[];
extern s32 D_8011638C[];
extern s32 D_80116398[];

/* Resets a slot and picks its pair of data pointers by kind. */
void func_8010FA0C(u8 *actor, s8 *slot, s32 index) {
    slot[0xE] = 0;
    slot[0xC] = 0;
    slot[0x11] = 0;
    slot[0xF] = 0;
    slot[0x10] = -1;
    slot[0xD] = -1;
    if (actor[3] == 0) {
        *(s32 *)(slot + 4) = D_80116334[index];
        *(s32 *)(slot + 8) = D_80116360[index];
    } else {
        *(s32 *)(slot + 4) = D_8011638C[index];
        *(s32 *)(slot + 8) = D_80116398[index];
    }
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010FA88(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

#include "stage_w11_spokes.h"
u8 *func_80108478(u8 *, s32, Vec16_8010FBD0 *);
extern Vec16_8010FBD0 D_801163A4[];

/* Creates the effect and places its six points around the actor. */
void func_8010FBD0(u8 *actor, Spokes_8010FBD0 *data) {
    u8 *effect;
    s8 i = 0;

    effect = func_80108478(actor, 3, data->pos);
    data->effect = effect;
    effect[0xC] = 0x3F;
    for (; i < 6; i++) {
        data->pos[i] = *(Vec16_8010FBD0 *)(actor + 0x14);
        data->pos[i].x += D_801163A4[i].x;
        data->pos[i].y += D_801163A4[i].y;
        data->pos[i].z += D_801163A4[i].z;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Shot01_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Shot01_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Shot01_mode_tbl[actor[8]](actor);
}

extern u8 D_801163D4[], D_801163E0[];
s32 func_80049C24(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Picks sprite, radius, attack and lifetime from the option bits in byte 0xF, adds the first hit sphere,
   and goes straight to removal if the start is already in the map. */
void Shot01_init(Hazard *hazard) {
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
            hazard->u = D_801163D4[0];
            hazard->v = D_801163D4[1];
        } else {
            hazard->u = D_801163E0[0];
            hazard->v = D_801163E0[1];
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
    Hit_sphere_add(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (func_80049C24(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

void Shadow_queue_pos(void *, s32, s32, s32);
void Map_break_hit(s32, s32);
extern u8 D_801163D5[], D_801163E1[];
/* Moves the thrown shot by its speed and acceleration, turning it or cycling six frames. Frees it when its time ends
   or it reaches height 0; a hit or the map sends it to removal, and unless byte 0xF has 0x4 the block is damaged.
   After the free it still goes on to the hit tests. */
void Shot01_play(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_801163D4[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801163D5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_801163E0[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801163E1[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        Shadow_queue_pos(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        Shot_free(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        Hit_sphere_add(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = func_80049C24(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            Map_break_hit(hit, 0x28);
        }
    }
}

void *Effect_alloc(void);
void Shot_free(void *work);
void func_801101EC(u8 *work, u8 *spawned);
void func_8011022C(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(u8 *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work[0xF] & 1) {
            func_801101EC(work, effect);
        } else {
            func_8011022C(work, effect);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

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
void func_801101EC(u8 * arg0_, u8 * arg1_) {
    WORK * work = (WORK *)arg0_;
    EFFECT_REQ * req = (EFFECT_REQ *)arg1_;
    req->x0 = 7;
    req->x2 = 0x80;
    req->x3 = 0x42;
    req->pos = work->pos;
}

void func_8011022C(u8 * arg0_, u8 * arg1_) {
    WORK * work = (WORK *)arg0_;
    EFFECT_REQ * req = (EFFECT_REQ *)arg1_;
    req->x0 = 3;
    req->x2 = 0x83;
    req->x3 = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    req->x1C = work->pos.x;
    req->x1E = -1;
    req->x20 = work->pos.z;
}

/* Entry: runs the mode routine. */
void Shot02_main(u8 *obj) {
    Shot02_mode_tbl[obj[0x8]](obj);
}

#include "stage_pos_110298.h"

/* Set up the falling object and play its sound. */
void Shot02_init(u8 *actor) {
    actor[8] = 1;
    actor[0xB] = 0x18;
    actor[0x96] = 0x60;
    actor[0x97] = 0x20;
    *(s16 *)(actor + 0x98) = 8;
    actor[0] |= 2;
    *(s32 *)(actor + 0x88) = 0x3D48002E;
    *(s32 *)(actor + 0x8C) = 0x2E40E040;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xC] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    *(s32 *)(actor + 0xCC) = 0;
    *(s16 *)(actor + 0x90) = *(s16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
    *(s16 *)(actor + 0x92) = *(s16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
    *(s16 *)(actor + 0x94) = *(s16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
    *(Long110298 *)(actor + 0x34) = *(Long110298 *)(actor + 0x1C);
    *(Pos110298 *)(actor + 0x2C) = *(Pos110298 *)(actor + 0x14);
    *(s32 *)(actor + 0x9C) = 0;
    Sound_call2(0xF0, actor + 0x14);
}

ActorVector func_8011092C(u8 *actor);
void func_80110AC4(u8 *actor);

/* Leaper, step 0 of its jump. Counts the frame and keeps the last position.
 * On the first pass it picks where to land and plays the launch sound; after
 * that it flies. */
void Shot02_play(u8 *actor) {
    *(s32 *)(actor + 0xCC) += 1;
    *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18);
    if (actor[0xB] == 0) {
        actor[0xC] = 1;
        actor[0x8]++;
        *(ActorVector *)(actor + 0xA4) = func_8011092C(actor);
        Sound_call2(0xF1, actor + 0x14);
    } else {
        func_80110AC4(actor);
    }
}

s32 Vec_turn_toward();
void func_80110A0C();

typedef struct { s16 x, y, z, pad; } Vec16_80110438;
typedef struct { s32 x, y, z, pad; } Vec32_80110438;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 step;
    u8 pad9[2];
    u8 timer;
    s8 delay, kind;
    u8 padE[6];
    Vec16_80110438 pos;
    Vec32_80110438 fixed;
    Vec16_80110438 prevPos;
    Vec32_80110438 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x46];
    s16 hitX, hitY, hitZ;
    u8 pad96[6];
    s32 hitFlags;
    u8 padA0[4];
    Vec16_80110438 heading;
    u8 padAC[0x20];
    s32 unkCC;
    u8 padD0[4];
    Vec16_80110438 trail[6];
} Actor_80110438;

/* Moves a homing shot. It bursts when it hits something. Until its delay has
   run out it stays put with its whole trail on one point. After that it turns
   toward its target a little each frame, moves on and shifts the trail. */
void Shot02_mode2(void *arg) {
    extern s32 D_80116404[], D_801163F8[];
    Actor_80110438 *actor = arg;
    Vec32_80110438 *fixed;
    Vec16_80110438 *pos;
    Vec16_80110438 heading;
    Vec16_80110438 target;
    s32 hit;

    hit = ((s32 (*)(void *))func_80049C24)(actor);
    if (hit != 0) {
        ((void (*)(s32, s32))Map_break_hit)(hit, D_80116404[actor->kind]);
        actor->timer = 0x18;
        actor->unkCC = 0;
        actor->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &actor->pos);
        return;
    }
    if (actor->hitFlags & 0x2000000) {
        actor->timer = 0x18;
        actor->unkCC = 0;
        actor->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &actor->pos);
        return;
    }
    actor->prevFixed = actor->fixed;
    actor->prevPos = actor->pos;
    fixed = &actor->fixed;
    pos = &actor->pos;
    if (actor->delay >= 0) {
        actor->hitX = actor->pos.x;
        actor->hitY = actor->pos.y;
        actor->hitZ = actor->pos.z;
        actor->trail[0] = actor->pos;
        actor->trail[1] = actor->trail[0];
        actor->trail[2] = actor->trail[1];
        actor->trail[3] = actor->trail[2];
        actor->trail[4] = actor->trail[3];
        actor->trail[5] = actor->trail[4];
        return;
    }
    if (--actor->timer == 0) {
        ((void (*)(void *))Shot_free)(actor);
    } else {
        target = ((Vec16_80110438 (*)(void *))func_8011092C)(actor);
        heading = ((Vec16_80110438 (*)(void *, void *, s32, s32))Vec_turn_toward)(&target, &actor->heading, 0x32, 0xFFFB10B);
        actor->heading = heading;
        actor->speedX = (heading.x * 25) >> 2;
        actor->speedY = (heading.y * 25) >> 2;
        actor->speedZ = (heading.z * 25) >> 2;
        actor->fixed.x += actor->speedX << 8;
        actor->fixed.y += actor->speedY << 8;
        actor->fixed.z += actor->speedZ << 8;
        ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, pos);
        ((void (*)(void *))func_80110A0C)(actor);
        actor->trail[5] = actor->trail[4];
        actor->trail[4] = actor->trail[3];
        actor->trail[3] = actor->trail[2];
        actor->trail[2] = actor->trail[1];
        actor->trail[1] = actor->trail[0];
        actor->trail[0] = actor->pos;
        actor->hitX = actor->pos.x;
        actor->hitY = actor->pos.y;
        actor->hitZ = actor->pos.z;
    }
    if (actor->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&actor->pos, 0xC0, 0, 0xA000, actor->layer, &actor->hitFlags,
            D_801163F8[actor->kind] | 0x49000000, 0, 0x80);
    }
    actor->hitFlags = 0;
}

void func_80110D60(u8 *actor);

/* One frame of the leap flash. For the first four frames its colour fades
 * from bright green; after that it goes dark and stops being drawn. Ends
 * itself once every spark has finished, otherwise draws the sparks. */
void Shot02_mode3(u8 *actor) {
    u8 red;
    u8 green;
    u8 blue;

    if (*(u32 *)(actor + 0xCC) < 4) {
        red = 0x40 - *(u32 *)(actor + 0xCC) * 0x10;
        green = 0xE0 - *(u32 *)(actor + 0xCC) * 0x38;
        blue = red;
        *(s32 *)(actor + 0x8C) = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        *(s32 *)(actor + 0x8C) = 0x2E000000;
        actor[0] &= ~2;
    }
    (*(s32 *)(actor + 0xCC))++;
    if (actor[0xB] == 0) {
        Shot_free(actor);
    } else {
        func_80110D60(actor);
    }
}

void VectorNormalS(void *, void *);

/* Returns the unit vector from the actor towards the camera point. */
ActorVector func_8011092C(u8 *actor) {
    ActorVector out;
    s32 d[4];

    d[0] = *(s16 *)&Player_pos - *(s16 *)(actor + 0x14);
    d[1] = Player_pos_y - *(s16 *)(actor + 0x16);
    d[2] = Player_pos_z - *(s16 *)(actor + 0x18);
    if (d[0] < -0x687E || d[0] > 0x687E || d[1] < -0x687E || d[1] > 0x687E || d[2] < -0x687E || d[2] > 0x687E) {
        d[0] >>= 2;
        d[1] >>= 2;
        d[2] >>= 2;
    }
    VectorNormalS(d, &out);
    return out;
}

void func_80110A0C(u8 *actor) {
    u8 i;

    for (i = 0; i < 6; i++) {
        s32 *prim = Sprite_queue_alloc();

        prim[1] = 0x2E80C080;
        prim[2] = *(s32 *)(actor + 0xD4 + i * 8);
        prim[4] = *(s32 *)(actor + 0xD8 + i * 8);
        prim[3] = 0x3D482080;
        prim[5] = 0x2E209F;
        prim[7] = 0x3F80;
        prim[9] = 0x3F9F;
        prim[6] = 0xC0 - i * 24;
        prim[8] = 0;
    }
}

typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark D_80116420[24];

/* Leaper in flight: draws its ring of 24 sparks. Each spark lives for 16
 * frames from its own start frame, closing in on the body while it turns
 * and brightens. When a spark ends, one pending step is used up. */
void func_80110AC4(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = *(s32 *)(actor + 0xCC);
        if (D_80116420[i].start < frame && frame < D_80116420[i].start + 0x10) {
            prim = Sprite_queue_alloc();
            frame = *(s32 *)(actor + 0xCC) - D_80116420[i].start;
            angle = (D_80116420[i].angle + frame * 0x18) & 0xFFF;
            rise = D_80116420[i].height - frame * (D_80116420[i].height / 16);
            radius = D_80116420[i].radius - frame * (D_80116420[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x40;
            prim[8] = 0;
        }
        if (frame == D_80116420[i].start + 0x10) {
            actor[0xB]--;
            *(u16 *)(actor + 0x98) += 8;
        }
    }
}

/* Draws the 24 leap sparks. Each one waits for its start frame, growing
 * slowly; for the 16 frames after that it grows at half the rate and fades.
 * A spark that reaches its last frame is counted off. */
void func_80110D60(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if (*(u32 *)(actor + 0xCC) < D_80116420[i].start + 0x10) {
            prim = Sprite_queue_alloc();
            if (*(u32 *)(actor + 0xCC) < D_80116420[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = D_80116420[i].angle;
                rise = (D_80116420[i].height / 16) * *(u32 *)(actor + 0xCC);
                radius = (D_80116420[i].radius / 16) * *(u32 *)(actor + 0xCC);
            } else {
                elapsed = *(u32 *)(actor + 0xCC) - D_80116420[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = D_80116420[i].angle;
                rise = D_80116420[i].start * (D_80116420[i].height / 16);
                radius = D_80116420[i].start * (D_80116420[i].radius / 16);
                rise += elapsed * (D_80116420[i].height / 32);
                radius += elapsed * (D_80116420[i].radius / 32);
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x30;
            prim[8] = 0;
        }
        if (*(u32 *)(actor + 0xCC) == D_80116420[i].start + 0x10) {
            actor[0xB]--;
        }
    }
}

extern void (*Shot03_mode_tbl[])(u8 *);
void func_80111788(u8 *);
void func_80111864(void *arg0);
// Runs the state handler, picks the current model and draws a glow above the object.
void Shot03_main(u8 *actor) {
    ActorVector pos;

    if (actor[8] != 0) {
        func_80111788(actor);
    }
    Shot03_mode_tbl[actor[8]](actor);
    func_80111864(actor);
    *(s32 *)(actor + 0x88) = ((s32 *)(actor + 0xCC))[actor[0xA]];
    pos = *(ActorVector *)(actor + 0x14);
    pos.y += 0x320;
    Shadow_queue_pos(&pos, 0x20, 0x200, 0);
}

#include "stage_vec_111118.h"
extern u8 D_801164E0[];
void RotMatrixYXZ();
void ScaleMatrix();

/* Sets up a thrown piece: matrices, velocity and random spin. */
void Shot03_init(u8 *actor) {
    u8 *part = actor + 0x88;
    s32 scale[4];
    u8 i;

    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC8) = 0;
    *(u8 **)(actor + 0x78) = D_801164E0;
    actor[0] |= 6;
    for (i = 0; i < 4; i++) {
        actor[3] = i;
        Obj_model_set(actor, (s32)&i);
        *(s32 *)(actor + 0xCC + i * 4) = *(s32 *)part;
    }
    *(u16 *)(actor + 0x1A) = 0;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    *(SVec111118 *)(part + 0x24) = *(SVec111118 *)(actor + 0x14);
    *(u32 *)(part + 0x2C) = 0x808080;
    RotMatrixYXZ(actor + 0x54, part + 4);
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(u16 *)(actor + 0x44) = (u32)(-rsin(*(s16 *)(actor + 0x56)) * 5) >> 2;
    *(u16 *)(actor + 0x46) = 0;
    *(u16 *)(actor + 0x48) = (u32)(-rcos(*(s16 *)(actor + 0x56)) * 5) >> 2;
    *(u16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = -0x180;
    *(u16 *)(actor + 0x50) = 0;
    actor[0xA] = 0;
    actor[8]++;
    actor[0xB] = (rand() & 7) + 0x14;
    actor[0xC] = (rand() & 0x1F) + 0xA;
    *(u16 *)(actor + 0x7C) = 0;
    func_80111864(actor);
    Sound_call2(0xF9, actor + 0x14);
}

#include "stage_w5_mover_801112c0.h"

/* Moves the piece under its acceleration until its time runs out. */
void Shot03_play(u8 *work) {
#define actor ((Mover_801112C0 *)work)

    actor->fx += actor->vx << 8;
    actor->fy += actor->vy << 8;
    actor->fz += actor->vz << 8;
    actor->ox = actor->x = ((u16 *)actor)[0x1E / 2];
    actor->oy = actor->y = ((u16 *)actor)[0x22 / 2];
    actor->oz = actor->z = ((u16 *)actor)[0x26 / 2];
    actor->vx += actor->ax;
    actor->vy += actor->ay;
    actor->vz += actor->az;
    if (--actor->life == 0) {
        actor->state++;
        actor->life = (rand() & 0xF) + 0x28;
    }
    actor->frame++;
    if (actor->frame >= 3) {
        actor->frame = 0;
    }
#undef actor
}

extern u8 D_800B5558[];

/* Turns toward the target, picking a new delay when the old one runs out. */
void Shot03_mode2(u8 *actor) {
    s16 *pos = (s16 *)(actor + 0x14);

    *(u16 *)(actor + 0x56) += Vec_turn_step(pos, D_800B5558, *(u16 *)(actor + 0x56) & 0xFFF, 0x40);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0xB] = (rand() & 0x1F) + 0x64;
        *(u16 *)(actor + 0x56) += Vec_turn_step(pos, D_800B5558, *(u16 *)(actor + 0x56) & 0xFFF, 0x800);
    }
    actor[0xA]++;
    if (actor[0xA] >= 3) {
        actor[0xA] = 0;
    }
    if (*(u16 *)0x1F800002 & 2) {
        Sound_call2(0xFA, pos);
    }
}

/* Homes on the player and bursts when close or out of time. */
void Shot03_mode3(u8 *actor)
{
    s16 heading;
    u8 *pos = actor + 0x14;
    s32 radius;

    *(u16 *)(actor + 0x56) += Vec_turn_step(pos, D_800B5558, *(u16 *)(actor + 0x56) & 0xFFF, 0x20);
    *(s16 *)(actor + 0x44) = (u32)(-rsin(*(s16 *)(actor + 0x56)) * 5) >> 2;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = (u32)(-rcos(*(s16 *)(actor + 0x56)) * 5) >> 2;
    *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 8;
    *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 8;
    *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 8;
    *(u16 *)(actor + 0xAC) = *(u16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
    *(u16 *)(actor + 0xAE) = *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
    *(u16 *)(actor + 0xB0) = *(u16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
    radius = *(s8 *)(actor + 0xC) * 4;
    if (--actor[0xB] == 0 || *(u32 *)(actor + 0x80) < (u32)(radius * radius)) {
        actor[0xB] = 0xF0;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        *(s16 *)(actor + 0x4C) = 0;
        *(s16 *)(actor + 0x4E) = 0x180;
        *(s16 *)(actor + 0x50) = 0;
        actor[8]++;
        Sound_call2(0xFB, pos);
    }
    if (++actor[0xA] >= 3) {
        actor[0xA] = 0;
    }
    if (*(u16 *)0x1F800002 & 2) {
        Sound_call2(0xFA, actor + 0x14);
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 stage, life;
    u8 padC[0x14 - 0xC];
    s16 x, y, z, pad1A;
    union { s32 word; struct { u16 low; s16 high; } half; } fx, fy, fz;
    u8 pad28[0x44 - 0x28];
    s16 vx, vy, vz, pad4A;
    s16 ax, ay, az;
    u8 pad52[0xAC - 0x52];
    s16 hx, hy, hz;
} Piece_80111680;
M2C_UNK func_80051BAC(void *);
void func_801118B4(u8 *actor);
/* Moves the falling piece and bursts it when its life ends. */
void Shot03_mode4(Piece_80111680 *actor) {
    s32 limit;

    actor->fx.word += actor->vx << 8;
    actor->fy.word += actor->vy << 8;
    actor->fz.word += actor->vz << 8;
    actor->hx = actor->x = actor->fx.half.high;
    actor->hy = actor->y = actor->fy.half.high;
    actor->hz = actor->z = actor->fz.half.high;
    actor->vx += actor->ax;
    actor->vy += actor->ay;
    actor->vz += actor->az;
    limit = 0x3200;
    if (actor->vy > limit) {
        actor->vy = limit;
    }
    if (--actor->life == 0) {
        func_801118B4((u8 *)actor);
        Shot_free(actor);
    } else {
        actor->stage = 3;
        func_80051BAC(actor);
    }
}

#include "stage_shell_80111788.h"

/* Bursts on impact, otherwise rebuilds its matrix. */
void func_80111788(u8 *actor) {
    s32 scale[4];

    if ((*(s32 *)(actor + 0xC4) & 0x1A000000) || func_80049C24(actor) != 0 ||
        *(s16 *)(actor + 0x7C) != 0) {
        func_801118B4(actor);
        Shot_free(actor);
    } else {
        ((Actor_80111788 *)actor)->prevFixed = ((Actor_80111788 *)actor)->fixed;
        ((Actor_80111788 *)actor)->prevPos = ((Actor_80111788 *)actor)->pos;
        RotMatrixYXZ(actor + 0x54, actor + 0x8C);
        actor += 0x8C;
        scale[0] = scale[1] = scale[2] = 0x200;
        ScaleMatrix(actor, scale);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111864(void *arg0) {
    Hit_sphere_add(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0xC4, 0x04000005, 0, 0);
}

typedef struct { s16 x, y, z, pad; } Vec_801118B4;

/* Spawns an effect at the actor's position. */
void func_801118B4(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        *(Vec_801118B4 *)(effect + 0x38) = *(Vec_801118B4 *)(actor + 0x14);
    }
}

extern void (*Shot06_mode_tbl[])(UpdateActor *);
/* Entry of shot kind 0x06: runs the mode (byte 8). With bit 0 of the variant clear it also steps a
 * six-frame count, adds a hit sphere (another target mask once byte 0xA is set) and queues the test
 * against solid objects. Always queues a shadow. */
void Shot06_main(UpdateActor *shot) {
    u16 spherePos[4];

    Shot06_mode_tbl[shot->routine](shot);
    if (!(shot->pad3[0] & 1)) {
        shot->padE[1]++;
    }
    if ((s8) shot->padE[1] == 6) {
        shot->padE[1] = 0;
    }
    spherePos[0] = M2C_FIELD(shot, u16 *, 0x90);
    spherePos[1] = M2C_FIELD(shot, u16 *, 0x92);
    spherePos[2] = M2C_FIELD(shot, u16 *, 0x94);
    if (!(shot->pad3[0] & 1)) {
        if (shot->padA[0] != 0) {
            Hit_sphere_add(spherePos, 0x20, 0, 0x4000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(spherePos, 0x20, 0, 0x8000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        }
        func_80051BAC(shot);
    }
    Shadow_queue_obj(shot, 0x3C, 0x200, 0);
}

extern TextureOffset D_80116500[], D_80116518[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 Shot06_map_step(ThrownObject *);

/* Mode 0: turns the launch speed (0x9C) along the heading at 0x64, and the lift (0xA0), into
   a velocity with gravity 0x200, sets up the picture and tests the map once. The two words are
   reused afterwards (0x9C takes the hit result). If it is already at rest it writes mode 3,
   which the increment at the end turns into 4. */
void Shot06_init(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
    object->speedX = (u32)(-rsin(object->angle) * object->launchSpeed) >> 4;
    object->speedY = -object->launchLift << 8;
    object->speedZ = (u32)(-rcos(object->angle) * object->launchSpeed) >> 4;
    object->accelX = 0;
    object->accelY = 0x200;
    object->accelZ = 0;
    object->launchSpeed = 0;
    object->texture = 0x3D48000E;
    object->color = 0x2C808080;
    Vec_fixed_to_short(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    Vec_fixed_to_short(&object->prevFixed, &object->prevPos);
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = D_80116518[object->frame].u;
        object->v = D_80116518[object->frame].v;
    } else {
        object->u = D_80116500[object->frame].u;
        object->v = D_80116500[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 Player_heading;
s32 Obj_move_accel_limited(ThrownObject *);
void func_8011272C(ThrownObject *object, void *request);

/* Mode 1, flying. Hit bit 0x20000000 sends it off along the player's heading (guess: a
   kick). Certain other hit bits, or (byte 3 even) touching a solid object, burst it: a blast
   and the slot is freed. Otherwise it moves and bounces; once at rest, or after 0x96 frames,
   it goes to mode 3. */
void Shot06_play(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (!(obj->launchSpeed & 0x1C000000)) {
            goto alive;
        }
        goto burst;
    } else if (obj->launchSpeed & 0x1A000000) {
        goto burst;
    }
alive:
    obj->launchSpeed = 0;
    if (!(obj->kind & 1)) {
        if (obj->x7C == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = Effect_alloc();
        if (effect != NULL) {
            func_8011272C(obj, effect);
        }
        obj->flags = 0;
        Shot_free((s32)obj);
        return;
    }
    obj->x7C = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = D_80116518[obj->frame].u;
        obj->v = D_80116518[obj->frame].v;
    } else {
        obj->u = D_80116500[obj->frame].u;
        obj->v = D_80116500[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (Shot06_map_step(obj)) {
        obj->routine = 3;
        obj->xD = 0;
    }
    if (obj->xC >= 0x96) {
        obj->routine = 3;
        obj->xD = 0;
    } else {
        obj->xC++;
    }
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    obj->pad75[1] = 0;
}

/* Mode 2: places the sprite where the object is, spawns its blast and frees the shot. */
void Shot06_free(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_80116518[obj->frame].u;
        obj->v = D_80116518[obj->frame].v;
    } else {
        obj->u = D_80116500[obj->frame].u;
        obj->v = D_80116500[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        func_8011272C(obj, work);
    }
    obj->flags = 0;
    Shot_free((s32)obj);
}

/* Bursts a thrown object: hands its sprite to a free effect and removes it.
   Written out at each place it happens, as the original was: the compiler
   merges the copies, and the way it merges them is what gives the original
   layout. One shared `goto` target merges the other way round and does not match. */
#define BURST_THROWN_OBJECT(obj, effect) \
    effect = Effect_alloc(); \
    if (effect != NULL) { \
        func_8011272C(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* Mode 3, lying after the flight. A hit with bit 0x20000000 sends it flying again along the
   player's heading (mode 1); certain other hit bits burst it. It flashes for 30 frames (every
   other frame for the first 15, then every frame) and then bursts. */
void Shot06_mode3(ThrownObject *obj) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 *facing;
    void *effect;
    s8 timer;
    s16 every;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (obj->launchSpeed & 0x1C000000) {
            obj->launchSpeed = 0;
            BURST_THROWN_OBJECT(obj, effect);
            return;
        }
    } else if (obj->launchSpeed & 0x1A000000) {
        obj->launchSpeed = 0;
        BURST_THROWN_OBJECT(obj, effect);
        return;
    }
    obj->launchSpeed = 0;
    if (*(s32 *)&obj->speedX != 0 || obj->speedZ != 0) {
        if (obj->kind & 0x80) {
            obj->u = D_80116518[obj->frame].u;
            obj->v = D_80116518[obj->frame].v;
        } else {
            obj->u = D_80116500[obj->frame].u;
            obj->v = D_80116500[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    Shot06_map_step(obj);
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    timer = obj->xD;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->xD++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

#include "stage_effect_vec.h"
/* Mode 4: copies the current position over the previous ones and rebuilds the picture, and
   marks it visible. It does not move or change mode here. Shot06_init ends in this mode when
   the object is at rest at once; whether anything else sets it is unknown. */
void Shot06_mode4(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = D_80116518[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80116518[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_80116500[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80116500[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void func_8004AC8C(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Checks a thrown shot against the map and handles what it touched. On the floor
   it bounces at five eighths of its vertical speed and half its ground speed; a
   slow one stops, and only then is 1 returned. Each touch makes a sound and a
   small effect, and the speed is turned back from the sides that were hit. In
   stage 0x0B, touching the floor at height -1 removes it with effect kind 0x19. */
s16 Shot06_map_step(ThrownObject *object) {
    s16 landed = 0;
    s32 touched = func_8004B414((void *)object);
    LandingEffect *effect;

    if (touched != 0) {
        if (touched & 0x1000) {
            if (ABS_BY_SIGN(object->speedY) <= 0xA00) {
                landed = 1;
                object->speedX = 0;
                object->speedY = 0;
                object->speedZ = 0;
                object->accelX = 0;
                object->accelY = 0;
                object->accelZ = 0;
            } else {
                object->speedY = ABS_BY_SIGN(object->speedY * 0xA0) >> 8;
                object->speedX >>= 1;
                object->speedZ >>= 1;
            }
            if (*(s8 *)&Game_stage_no == 0xB && object->pos.y == -1) {
                Pl_shot_free(object);
                Sound_call2(0x102, &object->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                Effect19_fill(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (*(s8 *)&Game_stage_no != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = (LandingEffect *)Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&object->texture;
            }
        }
        func_8004AC8C(&object->speedX, touched);
    }
    return landed;
}

#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Adds the acceleration (0x4C) to the velocity (0x44), limits each axis to
   0x6000 either way and moves the 16.16 position. The s16 position is not
   updated: the last three lines copy it onto itself, as the original does.
   Declared s32 but returns nothing. */
s32 Obj_move_accel_limited(ThrownObject *object) {
    W4A(0x44) += W4A(0x4C);
    W4A(0x46) += W4A(0x4E);
    W4A(0x48) += W4A(0x50);
    if (W4S(0x44) < -0x6000) {
        W4S(0x44) = -0x6000;
    } else if (W4S(0x44) > 0x6000) {
        W4S(0x44) = 0x6000;
    }
    if (W4S(0x46) < -0x6000) {
        W4S(0x46) = -0x6000;
    } else if (W4S(0x46) > 0x6000) {
        W4S(0x46) = 0x6000;
    }
    if (W4S(0x48) < -0x6000) {
        W4S(0x48) = -0x6000;
    } else if (W4S(0x48) > 0x6000) {
        W4S(0x48) = 0x6000;
    }
    W4L(0x1C) += W4S(0x44) << 8;
    W4L(0x20) += W4S(0x46) << 8;
    W4L(0x24) += W4S(0x48) << 8;
    W4A(0x14) = W4A(0x14);
    W4A(0x16) = W4A(0x16);
    W4A(0x18) = W4A(0x18);
}

#include "stage_w5_request.h"

/* Fills a new effect slot as a blast (effect kind 0x80) at the object's position: variant
   0x42 while the object's byte 0xA is 0, else 2. */
void func_8011272C(ThrownObject *object, void *request) {
#define work ((W5Source *)object)
#define req ((W5Request *)request)
    req->kind = 5;
    req->size = 0x80;
    if (work->state == 0) {
        req->type = 0x42;
    } else {
        req->type = 2;
    }
    req->pos = work->pos;
#undef work
#undef req
}

#include "stage_drop_pos.h"

/* Fills a new effect slot as effect kind 0x19, variant 0, at the object's position. */
void Effect19_fill(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

/* Entry: runs the mode routine. */
void Shot09_main(u8 *obj) {
    Shot09_mode_tbl[obj[0x8]](obj);
}

extern u8 Player_work[];
s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80113A3C;
typedef struct { s32 w[4]; } Words4_80113A3C;

/* First frame of the shot: sets up its picture and takes its motion from the
   variant. 0 and 3 fly along the given heading (mode 1) with the height speed
   aimed at a point of the player; 3 is larger, red and has a higher attack value.
   1 flies forward at a fixed speed (mode 2); 2 takes its speed from the script
   byte (mode 3). Freed at once if it starts inside the map. Plays a sound. */
void Shot09_init(u8 *shot) {
    u8 *player = Player_work;

    *(s32 *)(shot + 0x88) = 0x3D08000E;
    *(s32 *)(shot + 0x8C) = 0x2C808080;
    *(s32 *)(shot + 0x10) = 0;
    *(s32 *)(shot + 0x78) = 0;
    shot[0] |= 0x22;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = *(s32 *)(shot + 0x1C) >> 16;
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = *(s32 *)(shot + 0x20) >> 16;
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = *(s32 *)(shot + 0x24) >> 16;
    *(Words4_80113A3C *)(shot + 0x34) = *(Words4_80113A3C *)(shot + 0x1C);
    *(Bytes8_80113A3C *)(shot + 0x2C) = *(Bytes8_80113A3C *)(shot + 0x14);
    shot[0x96] = 0xE0;
    shot[0x97] = 0x20;
    *(s16 *)(shot + 0x98) = 0x20;
    shot[0xD] = 0x14;
    *(s16 *)(shot + 0x9A) = 0;
    switch (shot[3]) {
    case 3:
        *(s16 *)(shot + 0x98) = 0x30;
        *(s32 *)(shot + 0x8C) = 0x2C8080FF;
        shot[0xD] = 0x28;
    case 0:
        shot[8] = 1;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xB] = 0x78;
        shot[0xE] = 0;
        *(s16 *)(shot + 0x44) = (u32)(-rsin(*(s16 *)(shot + 0x64)) * 9) >> 10;
        *(s16 *)(shot + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(shot + 0x16)) / ((Obj_distance(shot, player) + 0x24) / 36);
        *(s16 *)(shot + 0x48) = (u32)(-rcos(*(s16 *)(shot + 0x64)) * 9) >> 10;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        break;
    case 1:
        shot[8] = 2;
        shot[0xB] = 0x3C;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xE] = 0;
        *(s16 *)(shot + 0x44) = 0x200;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x54) = 0;
        *(s16 *)(shot + 0x58) = 0;
        *(s16 *)(shot + 0x56) = *(u16 *)(shot + 0x64);
        break;
    case 2:
        shot[8] = 3;
        shot[0xB] = 0x3C;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xE] = 0;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x54) = 0;
        *(s16 *)(shot + 0x58) = 0;
        *(s16 *)(shot + 0x44) = *(s8 *)(shot + 0xC) << 4;
        *(s16 *)(shot + 0x56) = *(u16 *)(shot + 0x64);
        break;
    }
    if (func_80049C24(shot)) {
        Shot_free(shot);
    }
    *(s32 *)(shot + 0x9C) = 0;
    Sound_call2(0x1AF, shot + 0x14);
}

extern u8 D_80116558[];
void Shot_free(void *);

typedef struct { s16 x, y, z; } Point_80113D08;
typedef struct { s16 x, y, z, pad; } Vec16_80113D08;
typedef struct { s32 x, y, z, pad; } Vec32_80113D08;

typedef struct {
    u8 state, x1, kind, sub;
    u8 pad4[8];
    u8 xC;
    u8 padD[0xF];
    s16 x, y, z;
} Trail_80113D08;

typedef struct {
    u8 flags, slot;
    u8 pad2[6];
    u8 state, x9, stage, life;
    u8 padC;
    s8 team, trailWait;
    u8 padF[5];
    Vec16_80113D08 pos;
    Vec32_80113D08 fixed;
    Vec16_80113D08 prevPos;
    Vec32_80113D08 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX;
    u8 pad4E[2];
    s16 pushZ;
    u8 pad52[0x90 - 0x52];
    Point_80113D08 last;
    u8 frameU, frameV;
    u16 size;
    u16 spin;
    s32 hit;
} Shot_80113D08;

/* Mode 1: a shot flying at a fixed velocity, with a second x and z term added.
   Each frame it steps its four-frame picture and moves, and every second frame
   leaves a trail effect where it was a frame before. It is freed when its life
   runs out. On entering the map or touching the player it goes to mode 4;
   otherwise it adds its attack as a hit sphere. */
void Shot09_play(Shot_80113D08 *shot) {
    Trail_80113D08 *trail;
    s32 stage, next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->life == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        stage = shot->stage;
        if (stage == 6) {
            next = 0;
        } else {
            next = stage + 2;
        }
        shot->stage = next;
        shot->frameU = ((u8 *)&D_80116558)[shot->stage];
        shot->frameV = ((u8 *)&D_80116558)[shot->stage + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        shot->fixed.x += (shot->speedX + shot->pushX) << 16;
        shot->fixed.y += shot->speedY << 16;
        shot->fixed.z += (shot->speedZ + shot->pushZ) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&shot->fixed, &shot->pos);
        if (shot->trailWait == 0 || --shot->trailWait == 0) {
            trail = ((Trail_80113D08 *(*)(void))Effect_alloc)();
            if (trail != 0) {
                trail->state = 1;
                trail->kind = 0xF;
                trail->sub = 4;
                trail->xC = 0;
                trail->x = shot->last.x;
                trail->y = shot->last.y;
                trail->z = shot->last.z;
                shot->trailWait = 2;
            }
        }
        shot->last.x = shot->pos.x;
        shot->last.y = shot->pos.y;
        shot->last.z = shot->pos.z;
    }
    if (((s32 (*)(void *))func_80049C24)(shot) != 0 || (shot->hit & 0x2000000)) {
        shot->state = 4;
        shot->frameU = 0;
        shot->frameV = 0x40;
    } else if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &shot->pos, shot->size + 0x10, 0, 0xA000, shot->slot, &shot->hit, shot->team | 0x08000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80116558[];
void Obj_move_by_heading(void *, s32, s32, s32);

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode2(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80116558[shot->frame];
        shot->v = D_80116558[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80116558[];

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode3(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80116558[shot->frame];
        shot->v = D_80116558[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

/* Mode 2: gives the shot slot back. */
void Shot09_mode4(void) {
    ((void (*)())Shot_free)();
}

M2C_UNK func_80051BAC(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(void *shot) {
    Shot2E_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    func_80051BAC(shot);
}

s32 func_80113744(void *arg);
void func_80113888(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
extern u8 D_80116560[];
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
    shot->x78 = D_80116560;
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
    func_80113888(shot, 0);
    func_80113744(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

s32 Shot_hit_check(void *, s32);
s32 func_80113744(void *);
void func_80113888(void *arg, s32 variant);

/* Mode 1: frees the shot with an effect on a hit or a touch with a solid object. Else counts down the
 * life at 0xB (freed without effect at 0), moves and adds its attack. Variant bit 0x40 means it is
 * from the shot pool and not the player's. */
void Shot2E_play(u8 *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        func_80113888(shot, 1);
        return;
    }
    M2C_FIELD(shot, ActorFixed *, 0x34) = M2C_FIELD(shot, ActorFixed *, 0x1C);
    M2C_FIELD(shot, ActorVector *, 0x2C) = M2C_FIELD(shot, ActorVector *, 0x14);
    life = shot[0xB];
    shot[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(shot, s32 *, 0x1C) += M2C_FIELD(shot, s16 *, 0x44) << 8;
        M2C_FIELD(shot, s32 *, 0x20) += M2C_FIELD(shot, s16 *, 0x46) << 8;
        M2C_FIELD(shot, s32 *, 0x24) += M2C_FIELD(shot, s16 *, 0x48) << 8;
        M2C_FIELD(shot, u16 *, 0xAC) = M2C_FIELD(shot, u16 *, 0x14) = M2C_FIELD(shot, u16 *, 0x1E);
        M2C_FIELD(shot, u16 *, 0xAE) = M2C_FIELD(shot, u16 *, 0x16) = M2C_FIELD(shot, u16 *, 0x22);
        M2C_FIELD(shot, u16 *, 0xB0) = M2C_FIELD(shot, u16 *, 0x18) = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    func_80113744(shot);
}

extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_80113744(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = Weapon_attack_get(Player_work, 2);

    mirrored.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    mirrored.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    mirrored.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        mode = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        mode = 0x8000005;
        Hit_capsule_add(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        Hit_capsule_add(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    }
}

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
} Actor_80127054;

/* Makes effect 0x85 at the shot with its speed and a side angle (heading plus or minus a quarter turn,
 * or none) chosen by the variant. `variant` passed in is 0 at firing and 1 at a hit. */
void func_80113888(void *arg, s32 variant) {
#define actor ((Actor_80127054 *)arg)
    Actor_80127054 *child = ((void *(*)(void))Effect_alloc)();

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

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void func_80113988(u8 *actor) {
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

/* Mode 0 of an emitter's piece: makes it visible, moves to mode 1 and runs mode 1 once. */
void func_80113A14(void *record) {
    u8 *piece = record;

    piece[0] |= 2;
    piece[8]++;
    ((void (*)(void *))func_80113988)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_80113A48(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void func_80113A68(u8 *obj) {
    D_80116574[obj[0x8]](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void func_80113AA4(u8 *work) {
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
                func_80113A68(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void func_80113AA4(u8 *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(u8 *effect) {
    if (effect[0x3] == 1) {
        func_80113A68(effect);
    } else if (effect[0x8] != 2) {
        func_80113AA4(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
u8 *func_80113C4C(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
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
            func_80113AA4(work);
        }
    }
    return work;
}

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(02);
#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Mode 2: picks red, green or yellow by byte 0xC, then brightens while the size grows by 6 up to 0x20 or more;
 * then sets the size to 0 and stays. */
void Effect0F_mode2(ColorFade *fade) {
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

/* Mode 3: each frame shrinks by 8 and takes the value at +0x26 off the colour; freed when the size is 0 or less. */
void Effect0F_mode3(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_mode4(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Runs the routine for the variant byte. */
void Eve_work0D_main(u8 *obj) {
    D_80116594[obj[0x3]](obj);
}

RODATA_FILE(03);
extern s16 Screen_fade_state;
extern u8 Sound_fade_bits;
s32 Sce_flag_test(M2C_UNK);
void Close_EVE_WORK();
void MojiTaskKill();
void Sound_call();
void Screen_fade_start();
void Sound_fade_request();

/* Event: once the player passes x -0x900, starts the talk, sounds an alarm every five frames, then sets flag 0x10 and closes. */
void func_80114268(u8 *event) {
    u8 *player = Player_work;

    switch (event[8]) {
    case 0:
        *(u32 *)(event + 0x1C) = 0;
        event[8]++;
        break;
    case 1:
        if (*(s16 *)(player + 0x14) < -0x900) {
            if (Pl_invincible_on()) {
                player[0xBD] |= 0x40;
                Sound_fade_request(0x10);
                Sce_flag_on(0x26);
                event[8]++;
            } else {
                Close_EVE_WORK(event);
            }
        }
        break;
    case 2:
        if (Sce_flag_test(0x604)) {
            player[0xBD] |= 0x40;
            MojiTaskKill();
            event[8]++;
        }
        break;
    case 3:
        Screen_fade_start(0xE);
        Sound_fade_request(0x10);
        event[8]++;
    case 4:
        if (*(u32 *)(event + 0x1C) % 5 == 0) {
            Sound_call(0xA1, 0, 0);
        }
        if (++*(u32 *)(event + 0x1C) == 0x2E) {
            event[8]++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Sce_flag_on(0x10);
            Close_EVE_WORK(event);
        }
        break;
    }
}

/* Stops the player at the area's edge, shows message 11, then asks for the change to area 2-7. */
void func_801143F8(void *arg) {
    typedef struct {
        u8 pad0[0x8];
        u8 mode, step;
        u8 padA[0x14 - 0xA];
        s16 x;
        u8 pad16[0xBD - 0x16];
        u8 hold;
    } Player_801143F8;
    extern s16 Screen_fade_state;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern s8 Area_change_pos_from_list;
    extern s8 Area_change_stage_no;
    extern s8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    void Close_EVE_WORK();
    void Screen_fade_start();
    s32 func_80042238();
    void func_80042314();
    u8 *work = arg;
    Player_801143F8 *player = (Player_801143F8 *)Player_work;

    switch (work[8]) {
    case 0:
        if (player->x < -0x7CF) {
            break;
        }
        if (Pl_invincible_on()) {
            player->hold |= 0x40;
            work[8]++;
        } else {
            Close_EVE_WORK(work);
        }
        break;
    case 1:
        if (func_80042238(player)) {
            player->mode = 3;
            player->step = 0;
            work[8]++;
        }
        break;
    case 2:
        MojiTaskExec2(0, 0xB);
        work[8]++;
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Screen_fade_start(0xA);
            work[8]++;
        }
        break;
    case 4:
        if (Screen_fade_state == 0) {
            work[8]++;
        }
        break;
    case 5:
        func_80042314(player);
        Area_change_state = 2;
        Area_change_stage_no = 7;
        Area_change_area_no = 5;
        Area_change_pos = 0;
        Area_change_pos_y = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        Close_EVE_WORK(work);
        break;
    }
}

#include "stage_w11_scale.h"
extern Scale_80114580 D_80100304;
void ScaleMatrix(void *, Scale_80114580 *);

/* Rebuilds the scaled matrix each frame and draws the object. */
void Small_obj12_main(u8 *actor) {
    Scale_80114580 scale;

    scale = D_80100304;
    if (actor[8] == 0) {
        actor[0] |= 6;
        Obj_model_set_extra(actor, actor + 3);
        *(s32 *)(actor + 0x40) = 0x808080;
        actor[8]++;
    }
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    ScaleMatrix(actor + 0x18, &scale);
    if (actor[3] == 0) {
        Shadow_queue_pos(actor + 0x38, 0x140, 0x200, 0);
    }
}

