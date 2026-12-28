#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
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
 * Actor10_talker_run and no later than Actor12_sides_run. */

extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Effect00_piece_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Eve_work0D_variant_tbl[])(u8 *);

void Actor12_particle_run();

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

/* Variant 1: six sources, switched by bits 0 to 2 of the actor's bytes 0xC and 0xD. It writes 1 or 2 to
 * byte 0 of the block before each source, which picks that side's particle motion (the struct calls the
 * byte `delay`). A source that is on grows to level 0x40 with one particle for every 8; one switched off
 * drops to 7 and its particles are cleared. */
void Actor12_sides_run(void *arg, void *arg1) {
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
                ((void (*)(void *, s32, s32))Actor12_particle_run)(jets, i, j);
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

/* Variant 2: each source runs while its bit in the actor's byte 0xC is set, growing to level 0x40 with one
 * particle for every 8. A source switched off drops to level 7 and its particles are cleared. */
void Actor12_masked_run(void *arg, u8 *arg1) {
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
                ((void (*)(void *, s32, s32))Actor12_particle_run)(arg1, i, j);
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

/* Variant 3: all six sources always run, each growing to level 0x40 with one particle for every 8, and
 * the block's frame count at 0xC goes up by one. */
void Actor12_all_run(s32 unused, PARTICLE_EMITTER *emitter) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)emitter)->length[i] >> 3) {
            count = ((Trails_80108B14 *)emitter)->length[i] >> 3;
            do {
                Actor12_particle_run(emitter, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)emitter)->length[i] < 0x40) {
            ((Trails_80108B14 *)emitter)->length[i]++;
        }
    }
    emitter->frame_count += 1;
}

extern s32 (*Actor12_particle_move_tbl[])();
extern s32 (*Actor12_particle_draw_tbl[])();

/* Updates particle `arg2` of source `arg1`: moves it by the routine that block byte 0 picks, and draws it
 * with the routine of byte 0xB if the source's bit in byte 1 is set. */
void Actor12_particle_run(OBJ_WORK *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = (u8 *)arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    Actor12_particle_move_tbl[(s8)((u8 *)arg0)[0]](arg0, s2);
    if (((s32)((u8 *)arg0)[1] >> s0) & 1) {
        Actor12_particle_draw_tbl[(s8)((u8 *)arg0)[0xB]](s2, (s32)arg0->examine_box);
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

/* Particle motion: starts near its source point, then rises and drifts toward +Z, growing, until its
 * life of about 0x40 frames ends and it starts again. */
void Actor12_particle_move_rise_z(s32 unused, Spark_80108C88 *spark) {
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

/* Particle motion: starts near its source point, then rises and drifts toward -X and +Z, growing, and
 * starts again when its life ends. */
void Actor12_particle_move_rise_minus_x(s32 unused, void *arg) {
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

/* Particle motion: the mirror of the -X one; starts near its source point, rises and drifts toward +X and
 * +Z, growing, and starts again when its life ends. */
void Actor12_particle_move_rise_plus_x(s32 unused, Spark_80108EB8 *spark) {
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

/* Particle motion: starts near its source point, then rises straight up, growing, and starts again when
 * its life ends. */
void Actor12_particle_move_rise(s32 unused, Spark_80108EB8 *spark) {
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

/* Particle motion: small and slow, rising one unit a frame. When its life ends it starts again, or stops
 * for good (state 2) once the block's frame count at 0xC is past 300. */
void Actor12_particle_move_rise_slow(PARTICLE_EMITTER *emitter, PARTICLE_SPARK *particle) {
    s32 random;
    s32 bits;
    s32 state;
    u8 oldState;

    random = rand();
    oldState = particle->state;
    state = oldState & 0xFF;
    if (state == 0) {
        particle->state = (u8) (oldState + 1);
        bits = random << 0x10;
        particle->life_left = (u16) (0x40 - (random & 3));
        particle->size = (s16) (7 - ((bits >> 0x12) & 1));
        particle->age = 0U;
        particle->pos_x = (s16) (((PARTICLE_ORIGIN *)particle->source_point)->pos_x - ((bits >> 0x14) & 3));
        particle->pos_y = (u16) (((PARTICLE_ORIGIN *)particle->source_point)->pos_y - ((bits >> 0x16) & 3));
        particle->pos_z = (s16) (((PARTICLE_ORIGIN *)particle->source_point)->pos_z - ((bits >> 0x18) & 3));
        return;
    } else if (state == 1) {
        particle->age = (u8) (particle->age + 1);
        particle->life_left = (u16) (particle->life_left - 1);
        particle->pos_y = (u16) (particle->pos_y - 1);
        if ((s16) particle->life_left == 0) {
            if (emitter->frame_count >= 0x12D) {
                particle->state = 2U;
                return;
            }
            particle->state = 0U;
        } else {
            return;
        }
    }
}

s32 *Sprite_queue_alloc();

/* Particle drawing: queues a sprite with one fixed 32-pixel picture at the particle's position and size,
 * darker the older it is. */
void Actor12_particle_draw_fixed(PARTICLE_SPARK *particle, s32 color) {
    s32 *sprite = Sprite_queue_alloc();

    sprite[1] = color - particle->age * 0x10101;
    sprite[2] = particle->pos_x | ((s16)particle->pos_y << 16);
    sprite[4] = (s16)particle->pos_z;
    sprite[7] = 0x1F40;
    sprite[3] = 0x3D480040;
    sprite[5] = 0x4E005F;
    sprite[9] = 0x1F5F;
    sprite[6] = particle->size;
    sprite[8] = 8;
}

extern u8 Actor12_frame_u_tbl[];
s32 *Sprite_queue_alloc();
    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Actor12_particle_draw_frames(PARTICLE_SPARK *particle, s32 color) {
    s32 u = Actor12_frame_u_tbl[(s16)(u16)particle->life_left >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle->age * 0x10101;
    y = (s16)particle->pos_y << 16;
    sprite[2] = particle->pos_x | y;
    sprite[4] = (s16)particle->pos_z;
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = particle->size;
    sprite[8] = 8;
}

/* Particle drawing: like the picture-by-life sprite but with another palette, and nothing is drawn for a
 * stopped particle (state 2 or more). */
void Actor12_particle_draw_frames_live(PARTICLE_SPARK *particle, s32 color) {
    s32 *sprite;
    s32 uv;

    if (particle->state < 2) {
        uv = Actor12_frame_u_tbl[particle->life_left >> 2];
        sprite = Sprite_queue_alloc();
        sprite[1] = color - particle->age * 0x10101;
        sprite[2] = particle->pos_x | ((s16)particle->pos_y << 16);
        sprite[4] = (s16)particle->pos_z;
        sprite[3] = uv | 0x3D480000;
        sprite[5] = (uv + 0x1F) | 0x2E0000;
        sprite[7] = uv | 0x1F00;
        sprite[9] = (uv + 0x1F) | 0x1F00;
        sprite[6] = particle->size;
        sprite[8] = 8;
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

/* Saves last frame's position and angles, sets the colour word to 0x4210, runs the
   routine for the actor's mode, then clears the hit word of its hit sphere. */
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
extern u8 Actor33_body_box[];

/* Mode 0: loads the model (from the second model list in stage 0xA), sets the hit
   and sight work at 0x2E8, takes its life from the parameter table, sets the body
   box and starts the first animation. Variant 1 also gets speed 0xA0. */
void Actor33_init(ACTOR33_WORK *actor) {
    ACTOR33_STATE *body;
    s16 reach;

    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    body = (u8 *)actor + 0x2E8;
    if (Game_stage_no == 0xA) {
        Obj_model_set_extra(actor, 0);
    } else {
        Obj_model_set(actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x03000300;
    *(s32 *)&actor->scale_z = 0x300;
    body->body_flags = 8;
    body->view_shifts[0] = 2;
    body->view_shifts[1] = 9;
    body->turret_yaw = 0;
    body->hit_word = 0;
    body->unk_2F4 = 0;
    body->view_shifts[2] = 4;
    body->burst_delay = 0;
    body->cannon_cooldown = 0;
    body->player_near = 0;
    body->gun_flags = 0;
    body->tread_sound_wait = 0;
    body->unk_331 = 0;
    body->damage_pile = 0;
    switch (actor->variant) {
    case 0:
        break;
    case 1:
        actor->speed_x = 0xA0;
        break;
    }
    body->unk_32A = 0;
    Sight_probe_init(&body->sight_probe[0], 0xB, -0x60);
    reach = Actor_param_tbl[actor->kind][8] << 4;
    actor->anim_no = 0;
    actor->mode = 1;
    actor->color = 0x4210;
    actor->last_anim = 0;
    actor->act = 0;
    actor->airborne = 0;
    actor->body_box = Actor33_body_box;
    actor->life = reach;
    actor->life_max = reach;
    actor->life_before = reach;
    Obj_anim_set_pose(actor, actor->anim_no, 0);
    Obj_model_build_yaw(actor);
}

extern u8 Player_work[];
extern u8 Scene_work[];
void Sound_call2(s32, void *);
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

/* Mode 1: notes whether the player is in sight, then takes any damage. Life at 0
   starts action 6; otherwise, unless the player stands on it (player 0x76 and 0xC0), damage adds up
   and past a per-kind limit starts action 5, reacting to the side the hit came from.
   Runs the action (not while a scene runs), turns the model's turret, queues itself
   for the solid-object test, draws the shadow and adds its hit sphere. */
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
        ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0x1000008);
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
extern s8 Talk_work[];

s32  Camera_in_move(void);
s32  Talk_start(void *, s32, s32, s32);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor33_free(void) {
    Actor_free();
}

/* Action 0: waits until the player is in sight. Then starts action 1, or, when the
   variant's high digit is set, action 2 with a timer of byte 0xD times 60 frames. */
void Actor33_act_wait(ACTOR33_WORK *actor) {
    if (!(actor->variant & 0xF0)) {
        if (actor->state.body_flags & 0x10) {
            actor->act = 1;
        }
    } else if (actor->state.body_flags & 0x10) {
        actor->act = 2;
        actor->state.action_timer = (s16) ((s8)actor->xD * 0x3C);
    }
}

extern s32 Player_pos;
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Vec_turn_step(void *, void *, s32, s32);
s32 Obj_map_collide(u8 *);
void Actor33_attack_pick();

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

/* Action 1: turns the body and the turret toward the player and runs the weapons.
   The variant's low digit picks the movement: 0 turns on the spot, 1 also drives
   forward and starts action 4 when it meets a wall, 2 drives while turning by byte
   0xE each frame. Variants 0 and 1 do nothing while the player is out of sight. The
   tread and the turret each have a sound with its own repeat count. */
void Actor33_act_attack(void *arg) {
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
        ((void (*)(void *))Actor33_attack_pick)(actor);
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
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (!(hit & 0x3000)) {
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->fixed.y = actor->pos.y << 16;
        }
        if (hit & 0xF00) {
            actor->routine = 4;
            work->stun = 0x3C;
            return;
        }
        ((void (*)(void *))Actor33_attack_pick)(actor);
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
        ((void (*)(void *))Actor33_attack_pick)(actor);
    }
}
#undef AIM_801099DC
#undef SOUND_801099DC
#undef TICK_801099DC
#undef HEAD_801099DC

void Sound_call2(s32, void *);
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Vec_turn_step(void *, void *, s32, s32);
void Actor33_act_attack(void *);
extern s32 Player_pos;

/* Action 2: turns and drives toward the player until the timer set by action 0 runs
   out, going over to action 1 as soon as the player is in sight. When the timer is 0
   it returns to action 0. */
void Actor33_act_chase(ACTOR33_WORK *actor) {
    s32 turretStep;
    s32 heading;

    if (actor->state.action_timer != 0) {
        if ((actor->state.slide_timer & 0x18) == 0x18) {
            Sound_call2(0xDB, &actor->x);
        }
        heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Player_pos, (u16)actor->heading & 0xFFF, 0xC)) & 0xFFF;
        actor->heading = heading;
        turretStep = Vec_turn_step(&actor->x, &Player_pos, (heading + actor->state.turret_yaw) & 0xFFF, 0xC);
        actor->speed_x = 0xA0;
        actor->state.turret_yaw = (s16) (((u16) actor->state.turret_yaw + turretStep) & 0xFFF);
        Obj_move_by_heading(actor, 0xA0, 0, 0);
        actor->state.action_timer = (s16) ((u16) actor->state.action_timer - 1);
        if (actor->state.body_flags & 0x10) {
            actor->act = 1;
            Actor33_act_attack(actor);
        }
    } else {
        actor->act = 0;
        actor->state.tread_sound_wait = 0;
        Actor33_act_wait(actor);
    }
}

extern u8 Player_work[];
extern s16 Player_aim_point_y;
extern s16 Player_aim_point_z;
s32 Vec_move_by_heading(void *, void *, s32, s32, s32, s32);
s32 Obj_bearing_flags_heading(void *, void *, void *, void *, s32);
void Obj_aim_velocity(void *, void *, s32);
u8 *Shot_alloc(void);
void *Effect_alloc(void);

/* Action 3, the cannon. On an animation change it launches one shot from the muzzle,
   straight ahead along the turret's heading, with a flash. When the animation ends it
   returns to the action and step saved at body 0x4C and sets a 30 frame cooldown.
   The test for firing again needs body 0x52 to be 0, but it is set to 3 on the way in,
   so the repeat does not seem to happen. */
void Actor33_act_shoot(OBJ_WORK *arg) {
    OBJ_WORK *actor = arg;
    u8 *body = (u8 *)actor + 0x2E8;
    u8 *player = Player_work;
    SHOT_WORK *shot;
    EFFECT_WORK *flash;
    u8 *aim;

    body[0x48] = 0;
    if (actor->prev_anim_no != actor->anim_no) {
        if (body[0x53] == 0) {
            Obj_anim_set_pose(actor, actor->anim_no, 0);
            actor->prev_anim_no = actor->anim_no;
            shot = Shot_alloc();
            if (shot != NULL) {
                Sound_call2(0xDD, &actor->x);
                shot->flags = 3;
                shot->kind = 1;
                shot->x4 = 0;
                shot->xF = 3;
                shot->x = ((ACTOR33_WORK *)actor)->muzzle_x;
                shot->y = ((ACTOR33_WORK *)actor)->muzzle_y - 0x41;
                shot->z = ((ACTOR33_WORK *)actor)->muzzle_z;
                shot->x_fixed = shot->x << 16;
                shot->y_fixed = shot->y << 16;
                shot->z_fixed = shot->z << 16;
                Vec_move_by_heading(&shot->x, &shot->x_fixed, (actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 0xFFF, 0xC00, 0, 0);
                *(ActorVector *)&((PLAYER_WORK *)player)->aim_x = *(ActorVector *)&shot->x;
                aim = (u8 *)&((PLAYER_WORK *)player)->aim_x;
                *(s32 *)&((ACTOR33_STATE *)body)->aim_fixed[0] = ((PLAYER_WORK *)player)->aim_x << 16;
                /* 0x34 of the state is aim_fixed[1]. Read by offset: a struct member here changes the code. */
                *(s32 *)(body + 0x34) = Player_aim_point_y << 16;
                ((ACTOR33_STATE *)body)->aim_fixed[2] = Player_aim_point_z << 16;
                Vec_move_by_heading(aim, body + 0x30, (actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 0xFFF, 0x2000, 0, 0);
                Player_aim_point_y += 0x50;
                Obj_aim_velocity(shot, aim, 0x30);
                flash = Effect_alloc();
                if (flash != NULL) {
                    flash->flags = 3;
                    flash->kind = 0xF;
                    flash->variant = 3;
                    flash->xC = 1;
                    flash->x = shot->x;
                    flash->y = shot->y;
                    flash->z = shot->z;
                }
            }
        } else {
            body[0x53]--;
            if (!(Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 2)) {
                actor->anim_no = 0;
                Obj_anim_set_pose(actor, 0, 0);
                actor->prev_anim_no = actor->anim_no;
                actor->act = body[0x4C];
                actor->step = body[0x4D];
                body[0x53] = 0x1E;
            }
        }
    } else if (actor->anim_end == -1) {
        if ((Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 2) && body[0x52] == 0) {
            actor->anim_no = 1;
            actor->prev_anim_no = 0;
            body[0x4E] |= 4;
            body[0x52]--;
        } else {
            actor->anim_no = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor->prev_anim_no = actor->anim_no;
            actor->act = body[0x4C];
            actor->step = body[0x4D];
            body[0x53] = 0x1E;
        }
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s32, s32, s32);
s32 Obj_map_collide(u8 *);

/* Action 4, after running into a wall: drives backward while the timer lasts, with
   the tread sound, keeping to the floor. Then returns to action 1. */
void Actor33_act_back_away(ACTOR33_WORK *actor) {
    s16 floorY;
    s8 soundTimer;
    ACTOR33_STATE *body = &actor->state;

    if (actor->state.action_timer != 0) {
        soundTimer = actor->state.tread_sound_wait;
        if (soundTimer == 0) {
            Sound_call2(0xDB, &actor->x);
            actor->state.tread_sound_wait = 0x30;
        } else {
            actor->state.tread_sound_wait = soundTimer - 1;
        }
        Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->heading + 0x800, actor->speed_x, 0, 0);
        if (!(Obj_map_collide(actor) & 0x3000)) {
            floorY = Obj_ground_height_get(actor);
            actor->y = floorY;
            actor->y_fixed = (s32) (floorY << 0x10);
        }
        body->action_timer--;
        return;
    }
    actor->act = 1;
    actor->state.gun_flags = 0;
    actor->state.cannon_cooldown = 0;
}

/* Action 5, the reaction to heavy damage. Steps 0 and 1 slide it backward or forward
   for the frames counted at body 0x4B, losing speed; step 2 waits for its animation
   to end. Each then goes back to action 1. The actor is put on the floor unless the
   map test reports an up or down push. */
void Actor33_act_hurt(ACTOR33_WORK *actor) {
    ACTOR33_STATE *body = &actor->state;
    s32 y;

    body->tread_sound_wait = 0;
    switch (actor->step) {
    case 0:
        if (body->slide_timer != 0) {
            body->slide_timer--;
            Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->heading + 0x800, actor->speed_x, 0, 0);
            actor->speed_x -= 0xA;
        } else {
            actor->act = 1;
            body->gun_flags = 0;
            body->cannon_cooldown = 0;
            body->body_flags &= ~4;
        }
        break;
    case 1:
        if (body->slide_timer != 0) {
            body->slide_timer--;
            Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->heading, actor->speed_x, 0, 0);
            actor->speed_x -= 0xA;
        } else {
            actor->act = 1;
            body->gun_flags = 0;
            body->cannon_cooldown = 0;
            body->body_flags &= ~4;
        }
        break;
    case 2:
        if (actor->last_anim != actor->anim_no) {
            Obj_anim_set_pose(actor, actor->anim_no, 0);
            actor->last_anim = actor->anim_no;
        } else if (actor->anim_end == -1) {
            actor->act = 1;
            body->gun_flags = 0;
            body->cannon_cooldown = 0;
            body->body_flags &= ~4;
            actor->anim_no = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor->last_anim = actor->anim_no;
        }
        break;
    }
    if (!(Obj_map_collide(actor) & 0x3000)) {
        y = Obj_ground_height_get(actor);
        actor->y = y;
        actor->y_fixed = y << 16;
    }
}

#include "stage_w5_pos_8010a5b0.h"
void Obj_drops_spawn(u8 *, u8 *, u8 *);
void Obj_riders_release(u8 *);

/* Action 6, death: leaves a blast at its centre and throws out its pickups. Then it
   turns its own record into actor kind 0, variant 1, routine 1, placed at the point
   at 0x190 and moved back and up from there. */
void Actor33_act_die(ACTOR33_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x40;
        *(Pos_8010A5B0 *)&effect->pos_x = *(Pos_8010A5B0 *)&actor->muzzle_x;
        Obj_drops_spawn(actor, &actor->body_x, effect);
    }
    Obj_riders_release(actor);
    actor->flags = 1;
    actor->kind = 0;
    actor->variant = 1;
    actor->x4 = 1;
    *(s32 *)&actor->mode = 0;
    *(s32 *)&actor->xC = 0;
    *(Pos_8010A5B0 *)&actor->x = *(Pos_8010A5B0 *)&actor->wreck_x;
    actor->x_fixed = actor->muzzle_x << 16;
    actor->y_fixed = actor->muzzle_y << 16;
    actor->z_fixed = actor->muzzle_z << 16;
    Obj_move_by_heading(actor, (s32)-0x300, (s32)-0x400, (s32)0);
    *(Pos_8010A5B0 *)&actor->pitch = *(Pos_8010A5B0 *)&actor->pitch;
}

s32 Obj_aim_bearing_flags(void *, void *, void *, void *);
void Actor33_act_shoot(OBJ_WORK *arg);
s32 Actor33_gun_run(ACTOR33_WORK *);
extern ActorVector Player_aim_point;

/* Picks the attack for this frame. With the player ahead of the turret, the actor on
   screen and no cooldown, saves the action and step and starts the cannon (action 3).
   Outside action 3, a player ahead of the body queues a gun burst, which is then
   counted down and fired here. */
void Actor33_attack_pick(ACTOR33_WORK *actor) {
    u8 action;
    u8 gunFlags;
    ACTOR33_STATE *body;
    u8 *player;

    Player_aim_point = *(ActorVector *)&Player_pos;
    *(ActorVector *)&actor->aim_origin_x = *(ActorVector *)&actor->muzzle_x;
    body = (u8 *)actor + 0x2E8;
    player = Player_work;
    if (((u32) actor->player_dist <= 0x7FFFFFU) && (actor->enable & 0x80)) {
        if (Obj_bearing_flags_heading(actor, player, &actor->state.view_shifts[0], &actor->state.aim_fixed[0], actor->heading + actor->state.turret_yaw) & 2) {
            if (actor->state.cannon_cooldown == 0) {
                action = actor->act;
                actor->act = 3U;
                actor->state.saved_action = action;
                actor->state.saved_step = (u8) actor->step;
                actor->state.gun_flags = (u8) (actor->state.gun_flags | 4);
            } else {
                goto block_6;
            }
        } else if (actor->state.cannon_cooldown != 0) {
block_6:
            body->cannon_cooldown--;
        }
    }
    if (actor->act != 3) {
        *(ActorVector *)&actor->aim_origin_x = *(ActorVector *)&actor->body_x;
        if (Obj_aim_bearing_flags(actor, player, &body->view_shifts[0], &body->aim_fixed[0]) & 2) {
            gunFlags = body->gun_flags;
            if (!(gunFlags & 0xA)) {
                body->gun_flags = (u8) (gunFlags | 2);
                body->burst_delay = 0x14;
                body->gun_bursts = 3;
                body->shot_delay = 0;
            }
        }
    }
    if (actor->act == 3) {
        actor->anim_no = 1;
        body->cannon_repeat = 3;
        body->cannon_cooldown = 0U;
        body->gun_flags = (u8) (body->gun_flags & 0xF5);
        Actor33_act_shoot(actor);
    } else {
        Actor33_gun_run(actor);
    }
}

/* The gun burst. While bit 1 or 3 of the gun flags at body 0x4E is set it waits out
   two counters, then spawns a pair of shots, one to each side, and counts down the
   bursts at body 0x4F. When the player is near, the pair starts lower and closer
   together and shot field 0x66 is 0 instead of 0x80. */
s32 Actor33_gun_run(ACTOR33_WORK *arg) {
    ACTOR33_WORK *actor = arg;
    ACTOR33_STATE *body = &actor->state;
    SHOT2E_WORK *shot;
    s8 side;

    if (actor->player_dist <= 0x1FFFFF) {
        body->player_near = 1;
    } else {
        body->player_near = 0;
    }
    if (body->gun_flags & 0xA) {
        if ((u8)body->burst_delay == 0) {
            body->gun_flags |= 8;
            if ((u8)body->shot_delay == 0) {
                body->shot_delay = 5;
                if ((u8)body->gun_bursts != 0) {
                    side = 1;
                    do {
                        shot = Shot_alloc();
                        if (shot != NULL) {
                            Sound_call2(0xEB, &actor->x);
                            shot->flags = 1;
                            shot->kind = 0x2E;
                            shot->variant = 0x42;
                            shot->aim_heading = actor->heading;
                            shot->x = actor->muzzle_x;
                            shot->z = actor->muzzle_z;
                            shot->x_fixed = shot->x << 16;
                            shot->z_fixed = shot->z << 16;
                            if (body->player_near == 0) {
                                s32 y = (u16)actor->muzzle_y + 0x22;

                                shot->aim_pitch = 0x80;
                                shot->y = y;
                                shot->y_fixed = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, 0x8F0);
                                } else {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, -0x8F0 & 0xFFFFF);
                                }
                            } else {
                                s32 y = (u16)actor->muzzle_y + 0x78;

                                shot->aim_pitch = 0;
                                shot->y = y;
                                shot->y_fixed = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, 0x280);
                                } else {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, -0x280 & 0xFFFFF);
                                }
                            }
                        }
                    } while (--side >= 0);
                    body->gun_bursts--;
                } else {
                    body->gun_flags &= 0xF5;
                }
            } else {
                body->shot_delay--;
            }
        } else {
            body->burst_delay--;
        }
    }
}

extern void (*Actor3B_mode_tbl[])(u8 *);
void Mem_copy_words(void *, void *, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Entry of the second turret actor. Saves last frame's position and turret angles,
   runs the routine for its mode, builds the model and draws the shadow. While flag 8
   at 0x36A is set it plays a sound as the turret turns, adds its hit sphere and
   clears the hit word. */
void Actor3B_main(ACTOR3B_WORK *actor) {
    ACTOR3B_STATE *body = &actor->state.sphere_pos[0];
    s16 *pos = (s16 *)(&actor->x);

    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->state.turret_pitch;
    actor->color = 0x4210;
    Actor3B_mode_tbl[actor->mode](actor);
    Mem_copy_words((u8 *)actor + 0x310, (void *)0x1F800120, 8);
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x50, 0x200, 0);
    }
    if (actor->state.body_flags & 8) {
        if (*(s32 *)&actor->prev_pitch != *(s32 *)&actor->state.turret_pitch) {
            if (actor->state.sound_timer == 0) {
                Sound_call2(0x147, pos);
                actor->state.sound_timer = 0xA;
            } else {
                (actor->state.sound_timer)--;
            }
        } else {
            actor->state.sound_timer = 0;
        }
        *(ActorVector *)&body->sphere_pos[0] = *(ActorVector *)&actor->body_point_x;
        Hit_sphere_add(body, 0xA0, 0, 0x8000, actor->id, (s32 *)(&body->hit_word),
                      body->contact_attack | 0x04080000, 0, 0);
    }
    body->hit_word = 0;
}

/* Mode 0 of the second turret actor: loads the model, clears the turret angles and
   work at 0x308, takes its contact attack and life from the parameter table and sets
   up its sight probe. */
void Actor3B_init(ACTOR3B_WORK *actor) {
    u8 value;
    s32 link;
    u16 size;

    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->state.gun_pitch = 0;
    size = (u16)actor->state.gun_pitch;
    link = (s32)actor->player_dist;
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->state.body_flags = 8;
    actor->state.shot_speed = 0x28;
    actor->state.view_shifts[0] = 2;
    actor->state.view_shifts[1] = 9;
    actor->state.view_shifts[2] = 4;
    actor->state.unk_310 = 0;
    actor->state.unk_314 = 0;
    actor->state.unk_318 = 0;
    actor->state.unk_31C = 0;
    *(s32 *)&actor->state.turret_pitch = 0;
    *(s32 *)&actor->state.turret_roll = 0;
    actor->state.unk_32C = 0;
    actor->state.hit_word = 0;
    actor->state.unk_334 = 0;
    actor->state.cooldown_timer = 0;
    actor->state.notice_timer = 0;
    actor->state.sound_timer = 0;
    actor->state.gun_pitch_wanted = size;
    ((s32 *)actor)[0x348 / 4] = link;
    actor->state.contact_attack = Actor_param_tbl[actor->kind][0xA];
    Sight_probe_init(&actor->state.sight_probe[0], 0xC, -0x60);
    value = Actor_param_tbl[actor->kind][8];
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->color = 0x4210;
    actor->body_box = 0;
    actor->life = value << 4;
    actor->life_max = value << 4;
    actor->life_before = value << 4;
}

s32 Sight_probe_check_heading(void *, void *, s32);
extern void (*Actor3B_act_tbl[])(u8 *);

/* Mode 1 of the second turret actor. Notes whether the player is in sight along the
   turret's heading, takes off any damage (low 24 bits of the hit word), starts action
   3 when life is gone, then runs the action. */
void Actor3B_play(ACTOR3B_WORK *actor) {
    ACTOR3B_STATE *body = &actor->state;
    s32 damage;

    if (Sight_probe_check_heading(&body->sight_probe[0], actor, actor->heading + body->turret_yaw) == 0) {
        body->body_flags &= ~0x10;
    } else {
        body->body_flags = (body->body_flags | 0x10) & ~4;
    }
    damage = body->hit_word & 0xFFFFFF;
    if (damage != 0) {
        actor->color = 0x7FFF;
        actor->life_before = actor->life;
        actor->life -= damage;
        body->body_flags |= 4;
        if (actor->life <= 0) {
            actor->act = 3;
            actor->step = 0;
            body->body_flags &= ~8;
        } else {
            Sound_call2(0xA0, &actor->x);
        }
    }
    Actor3B_act_tbl[actor->act](actor);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor3B_free alone has 144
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
void Actor3B_free(void) {
    Actor_free();
}

void Actor3B_gun_pitch_move(ACTOR3B_WORK *);

/* Action 0 of the second turret actor: waits. The player stays noticed for 180 frames
   after leaving sight. While in sight, in range, ahead of the turret and with no
   cooldown, it gets 3 shots and starts action 1. While noticed or hit, it turns the
   turret and aims the gun. */
void Actor3B_act_wait(ACTOR3B_WORK *actor) {
    s8 cooldown;
    u8 flags;
    u8 memory;
    ACTOR3B_STATE *body;
    PLAYER_WORK *player;

    body = &actor->state.sphere_pos[0];
    player = Player_work;
    cooldown = actor->state.cooldown_timer;
    if (cooldown != 0) {
        actor->state.cooldown_timer = (s8) (cooldown - 1);
    }
    flags = actor->state.body_flags;
    if (!(flags & 0x10)) {
        memory = actor->state.notice_timer;
        if (memory == 0) {
            actor->state.body_flags = (u8) (flags & 0xEF);
        } else {
            actor->state.notice_timer = (u8) (memory - 1);
            actor->state.body_flags = (u8) (actor->state.body_flags | 0x10);
        }
    } else {
        actor->state.notice_timer = 0xB4U;
        if ((u32) ((s32)actor->player_dist + 0xFFFF7FFF) <= 0xA17FFEU) {
            Player_aim_point = *(ActorVector *)&Player_pos;
            *(ActorVector *)&actor->aim_from[0] = *(ActorVector *)&actor->body_point_x;
            if ((Obj_bearing_flags_heading(actor, player, &actor->state.view_shifts[0], &actor->state.aim_fixed[0], actor->heading + actor->state.turret_yaw) & 2) && (actor->state.cooldown_timer == 0)) {
                actor->act = 1;
                actor->state.shot_wait_timer = 0;
                actor->state.shots_left = 3;
            }
        }
    }
    if (body->body_flags & 0x14) {
        body->turret_yaw = (s16) (((u16) body->turret_yaw + Vec_turn_step(&actor->x, &player->x, (actor->heading + body->turret_yaw) & 0xFFF, 0x10)) & 0xFFF);
        Actor3B_gun_pitch_move(actor);
    }
}

extern s16 Player_pos_y;
extern s16 Player_pos_z;
s32 SquareRoot0(s32);
void Obj_throw_at_gravity(void *, void *, s32, s32, s32);
s32 rcos(s32);
s32 rsin(s32);

/* Action 1 of the second turret actor: turns the turret a little toward the player
   and lobs a shot from the muzzle with a puff. The aim point is the player if ahead
   of the turret, otherwise a point straight ahead at the player's distance. Then it
   uses up one shot and starts action 2. */
void Actor3B_act_shoot(u8 *actor) {
    u8 *body = actor + 0x308;
    u8 *player = Player_work;
    u8 *shot;
    u8 *flash;
    s32 c;

    if (((ACTOR3B_STATE *)body)->shots_left != 0) {
        ((ACTOR3B_STATE *)body)->turret_yaw = (*(u16 *)&((ACTOR3B_STATE *)body)->turret_yaw + Vec_turn_step(actor + 0x14, player + 0x14, (((ACTOR3B_WORK *)actor)->heading + ((ACTOR3B_STATE *)body)->turret_yaw) & 0xFFF, 0x10)) & 0xFFF;
        shot = Shot_alloc();
        if (shot != NULL) {
            Sound_call2(0x148, actor + 0x14);
            shot[0] = 3;
            shot[2] = 1;
            shot[4] = 0;
            shot[0xF] = 3;
            ((SHOT01_WORK *)shot)->x = ((ACTOR3B_WORK *)actor)->muzzle_x;
            ((SHOT01_WORK *)shot)->y = ((ACTOR3B_WORK *)actor)->muzzle_y;
            ((SHOT01_WORK *)shot)->z = ((ACTOR3B_WORK *)actor)->muzzle_z;
            ((SHOT01_WORK *)shot)->x_fixed = ((SHOT01_WORK *)shot)->x << 16;
            ((SHOT01_WORK *)shot)->y_fixed = ((SHOT01_WORK *)shot)->y << 16;
            ((SHOT01_WORK *)shot)->z_fixed = ((SHOT01_WORK *)shot)->z << 16;
            *(ActorVector *)&((PLAYER_WORK *)Player_work)->aim_x = *(ActorVector *)&((PLAYER_WORK *)player)->x;
            *(ActorVector *)&((ACTOR3B_WORK *)actor)->aim_from[0] = *(ActorVector *)&((ACTOR3B_WORK *)actor)->body_point_x;
            if (Obj_bearing_flags_heading(actor, player, body + 0x44, body + 0x4C, ((ACTOR3B_WORK *)actor)->heading + ((ACTOR3B_STATE *)body)->turret_yaw) & 2) {
                Player_aim_point.x = ((PLAYER_WORK *)player)->x;
                Player_aim_point_y = Player_pos_y - 0x50;
                Player_aim_point_z = Player_pos_z;
            } else {
                ((ACTOR3B_WORK *)actor)->player_dist = SquareRoot0(((ACTOR3B_WORK *)actor)->player_dist);
                c = rcos(((ACTOR3B_WORK *)actor)->heading + 0x800 + ((ACTOR3B_STATE *)body)->turret_yaw);
                /* 0x14 is x and 0x80 is player_dist. Read by offset: a struct member here changes the code. */
                Player_aim_point.x = *(s16 *)(actor + 0x14) + ((rsin(((ACTOR3B_WORK *)actor)->heading + 0x800 + ((ACTOR3B_STATE *)body)->turret_yaw) * ((ACTOR3B_WORK *)actor)->player_dist) >> 12);
                Player_aim_point_y = Player_pos_y - 0x50;
                Player_aim_point_z = ((ACTOR3B_WORK *)actor)->z + ((c * *(u32 *)(actor + 0x80)) >> 12);
            }
            Obj_throw_at_gravity(shot, player, ((ACTOR3B_STATE *)body)->shot_speed, 0, 0xAC);
            Actor3B_gun_pitch_move(actor);
            flash = Effect_alloc();
            if (flash != NULL) {
                flash[0] = 3;
                flash[2] = 0x83;
                flash[3] = 0;
                ((EFFECT83_WORK *)flash)->pos_x = ((ACTOR3B_WORK *)actor)->muzzle_x;
                ((EFFECT83_WORK *)flash)->pos_y = ((ACTOR3B_WORK *)actor)->muzzle_y;
                ((EFFECT83_WORK *)flash)->pos_z = ((ACTOR3B_WORK *)actor)->muzzle_z;
            }
        }
        body[0x66] = 0x46;
        body[0x65]--;
        actor[0x9] = 2;
    }
}

/* Action 2 of the second turret actor: the pause after a shot. Once the timer is
   below 60 it turns and aims again while it notices the player. At 0 it starts action
   1 if shots are left, else reloads 3, sets a 60 frame cooldown and starts action 0. */
void Actor3B_act_shoot_wait(ACTOR3B_WORK *actor) {
    u8 timer;
    ACTOR3B_STATE *body;
    PLAYER_WORK *player;

    body = &actor->state.sphere_pos[0];
    player = Player_work;
    if ((actor->state.body_flags & 0x14) && ((u8) actor->state.shot_wait_timer < 0x3CU)) {
        actor->state.turret_yaw = (s16) (((u16) actor->state.turret_yaw + Vec_turn_step(&actor->x, &player->x, (actor->heading + actor->state.turret_yaw) & 0xFFF, 0x10)) & 0xFFF);
        Actor3B_gun_pitch_move(actor);
    }
    timer = body->shot_wait_timer;
    if (timer == 0) {
        if (body->shots_left != 0) {
            actor->act = 1;
            return;
        }
        body->shots_left = 3;
        body->cooldown_timer = 0x3C;
        actor->act = 0;
        return;
    }
    body->shot_wait_timer = (u8) (timer - 1);
}

/* Action 3 of the second turret actor, death: leaves a blast at its body point and
   throws out its pickups. Variant 0 then turns its own record into actor kind 0,
   variant 1, routine 1 at that point; other variants go to mode 2.
   The test of actor after the move does nothing. It keeps actor in use past the call,
   as the original must have, so that the lines before it read through the saved
   register. */
void Actor3B_act_die(ACTOR3B_WORK *actor) {
    EFFECT80_WORK *blast = Effect_alloc();

    if (blast != NULL) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 0x40;
        *(ActorVector *)&blast->pos_x = *(ActorVector *)&actor->body_point_x;
        Obj_drops_spawn(actor, (u8 *)actor + 0x180, blast);
    }
    if (actor->variant == 0) {
        actor->flags = 1;
        actor->kind = 0;
        actor->variant = 1;
        actor->x4 = 1;
        *(s32 *)&actor->mode = 0;
        *(s32 *)&actor->xC = 0;
        *(ActorVector *)&actor->x = *(ActorVector *)&actor->body_point_x;
        actor->x_fixed = actor->body_point_x << 16;
        actor->y_fixed = actor->body_point_y << 16;
        actor->z_fixed = actor->body_point_z << 16;
        Obj_move_by_heading(actor, -0x300, -0x400, 0);
        if (actor != NULL) {
            blast = NULL;
        }
    } else {
        actor->mode = 2;
    }
}

s32 Vec_throw_pitch(void *, void *, s32, s32, s32);
void Actor3B_gun_pitch_wrap_move(void *arg, s16 wanted, s16 current);
void Actor3B_gun_pitch_direct_move(void *, s32, s32);
void Actor3B_gun_pitch_wrap_limit(ACTOR3B_WORK *, s32, s32);
void Actor3B_gun_pitch_direct_limit(ACTOR3B_WORK *, s32, s32);

/* Aims the gun's pitch at the player. A new launch pitch is worked out only when the
   distance to the player has changed; otherwise the pitch keeps stepping toward the
   stored one. A change that crosses the 0 angle is stepped through 0. */
void Actor3B_gun_pitch_move(ACTOR3B_WORK *arg) {
    ACTOR3B_WORK *actor = arg;
    ACTOR3B_STATE *body = &actor->state;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s16 from;
    s16 to;

    if (actor->state.aim_distance == (s32)actor->player_dist) {
        if (actor->state.gun_pitch_wanted != actor->state.gun_pitch) {
            to = actor->state.gun_pitch & 0xFFF;
            from = actor->state.gun_pitch_wanted & 0xFFF;
            if (from >= 0 && from < 0x800) {
                if (to >= 0x800 && to < 0xFFF) {
                    Actor3B_gun_pitch_wrap_move(actor, from, to);
                } else {
                    Actor3B_gun_pitch_direct_move(actor, from, to);
                }
            }
            if (from >= 0x800 && from < 0xFFF) {
                if (to >= 0 && to < 0x800) {
                    Actor3B_gun_pitch_wrap_move(actor, from, to);
                } else {
                    Actor3B_gun_pitch_direct_move(actor, from, to);
                }
            }
        }
    } else {
        from = actor->state.gun_pitch & 0xFFF;
        *(ActorVector *)&player->aim_x = *(ActorVector *)&Player_pos;
        to = actor->state.gun_pitch = actor->state.gun_pitch_wanted = Vec_throw_pitch(&actor->muzzle_x, &player->aim_x, actor->state.shot_speed, 0, 0xAC) & 0xFFF;
        if (from >= 0 && from < 0x800) {
            if (to >= 0x800 && to < 0xFFF) {
                Actor3B_gun_pitch_wrap_limit(actor, from, to);
            } else {
                Actor3B_gun_pitch_direct_limit(actor, from, to);
            }
        }
        if (from >= 0x800 && from < 0xFFF) {
            if (to >= 0 && to < 0x800) {
                Actor3B_gun_pitch_wrap_limit(actor, from, to);
            } else {
                Actor3B_gun_pitch_direct_limit(actor, from, to);
            }
        }
    }
    body->aim_distance = (s32)actor->player_dist;
}

/* Steps the pitch toward the wanted one by 0x20 the way round through 0, or sets it
   when the two are within 0x20 as numbers. */
void Actor3B_gun_pitch_wrap_move(void *arg, s16 wanted, s16 current) {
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

/* Steps the pitch toward the wanted one by 0x20 without passing through 0, or sets it
   when the two are within 0x20. */
void Actor3B_gun_pitch_direct_move(arg, wanted, current)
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

/* For a new aim across the 0 angle: the caller has already stored the new pitch; if
   it is more than 0x20 from the old one (a1), puts the pitch 0x20 from the old one,
   toward the new one through 0. */
void Actor3B_gun_pitch_wrap_limit(ACTOR3B_WORK *arg, s32 a1, s32 a2) {
    s16 want = a1;
    s16 cur = a2;
    s32 diff;

    diff = want - cur;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff >= 0x21) {
        arg->state.gun_pitch = (cur < want) ? want + 0x20 : want - 0x20;
    }
}

/* For a new aim that does not cross 0: if the new pitch is more than 0x20 from the old
   one (a1), puts the pitch 0x20 from the old one toward the new one. */
void Actor3B_gun_pitch_direct_limit(ACTOR3B_WORK *arg, s32 a1, s32 a2) {
    s16 want = a1;
    s16 cur = a2;
    s32 diff;

    diff = want - cur;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff >= 0x21) {
        arg->state.gun_pitch = (cur < want) ? want - 0x20 : want + 0x20;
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

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_return(ACTOR4E_WORK *work) {
    u8 *pos = &work->x;
    u8 *home = &work->state.home_x;

    work->home_dist = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work->act) {
    case 0:
        if (work->home_dist < work->roam_range || work->roam_range == 0) {
            goto arrive;
        }
        work->act++;
        break;
    case 1:
        work->heading = ((u16)work->heading + Vec_turn_step(pos, home, work->heading, work->turn_limit)) & 0xFFF;
        if (work->home_dist < 2) {
arrive:
            Actor4E_wander_set((void *)work);
            work->mode = 1;
            work->act = 0;
        }
        break;
    }
    Actor4E_hover_move((void *)work);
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

s32 Map_outside_check();
s32 Actor_free();

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010BB90;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void Actor4E_hover_move(SpinningActor *obj) {
    extern u16 Actor4E_bob_tbl[];
#define actor ((Actor_8010BB90 *)obj)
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
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

/* Big actor 0x01. Mode 0 sets it up; mode 1 holds the start of the animation; mode 2
   only animates; mode 3 moves it 4 units down x and turns it by 0x20 a frame for 64
   frames. What sets the mode after init is not known. */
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02800280;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x280;
        actor->color = 0x4210;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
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

/* Entry of big actor 0x01, routine 1: runs the mode by byte 8, then clears the hit words that the
   spheres registered during the frame have filled (0x454, 0x490, 0x4A0 and six from 0x4D0). */
void Big_actor01_r1_main(BIG_ACTOR01_R1_WORK *actor) {
    s32 i;
    void *hit_row;

    Big_actor01_r1_mode_tbl[actor->mode]();
    i = 5;
    hit_row = &actor->state.hit_word_second;
    actor->state.hit_word = 0;
    actor->state.hit_word_second = 0;
    actor->state.hit_word_third = 0;
    do {
        ((HIT_ROW_BACK *)hit_row)->hit_word = 0;
        i -= 1;
        hit_row -= 0x10;
    } while (i >= 0);
}

extern u8 **Big_actor_param_tbl;
void Big_actor01_r1_play(BIG_ACTOR01_R1_WORK *actor);

/* Mode 0: model, scale, angles and the work block at 0x440; life and the separate pool of the six side
   spheres come from the actor's parameter row (bytes 8 and 0xE). Runs the play mode once at the end. */
void Big_actor01_r1_init(BIG_ACTOR01_R1_WORK *actor) {
    BIG_ACTOR01_R1_STATE *work = &actor->state;
    s32 i;
    s32 color;

    actor->flags |= 0x42;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x2800280;
    color = 0x4210;
    *(s32 *)&actor->scale_z = 0x280;
    actor->color = 0;
    for (i = 0xE; i >= 0; i--) {
        /* fourth short of each model joint: its colour */
        *(s16 *)((u8 *)actor + i * 8 + 0x186) = color;
    }
    *(s32 *)&actor->circle_speed = 0;
    actor->circle_speed = 0xC;
    actor->turn_b = 0x400;
    actor->heading = 0xC00;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    work->work_flags = 0x180C;
    work->notices = 0;
    *(s32 *)&work->action_timer = 0;
    work->unk_448 = 0;
    work->hit_word = 0;
    work->hit_state = 0;
    work->hit_word_second = 0;
    work->hit_state_second = 0;
    work->hit_word_third = 0;
    work->hit_state_third = 0;
    work->held_shot_first = 0;
    work->held_shot_second = 0;
    work->attack_delay = 0;
    work->flash_count = 0;
    for (i = 1; i >= 0; i--) {
        *(s32 *)&work->side_effects[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        work->side_hit_rows[i * 4] = 0;
        work->side_hit_rows[i * 4 + 1] = 0;
    }
    Sight_probe_init(work->sight_probe, 0, -0x320);
    work->model_turn = 0xC00;
    work->face_heading = ((u16)actor->heading + 0xC00) & 0xFFF;
    work->side_life = work->side_life_max = Big_actor_param_tbl[actor->kind][0xE] << 5;
    work->sound_timer = 0;
    actor->life_before = actor->life_max = actor->life = Big_actor_param_tbl[actor->kind][8] << 5;
    actor->body_box = 0;
    actor->examine_box = 0;
    work->life_shown = (u16)actor->life;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Big_actor01_r1_play(actor);
}

#include "stage_walker_8010c0a0.h"

/* Mode 1: takes pending damage, runs the action by byte 9 and, when the action says it is done (work flag 1),
   moves on: to the action picked, to 5, to 7 (player standing on it) or to 6. Then animation, hit spheres, shadow,
   the driving sound and one-time messages 1 to 6 as the side pool and the life drop. */
void Big_actor01_r1_play(BIG_ACTOR01_R1_WORK *arg) {
    extern void (*Big_actor01_r1_act_tbl[])();
    extern Vec_8010C0A0 Big_actor01_r1_side_sphere_tbl[];
    extern void Hud_alert_mark_once(void);
    extern s32 Big_actor01_r1_side_damage_take();
    extern s32 Big_actor01_r1_damage_take();
    extern s32 Big_actor01_r1_circle_side_set();
    extern void Big_actor01_r1_shot_carry();
    extern s32 Moji_flag[];
    extern s32 MojiTaskExec2();
    Actor_8010C0A0 *actor = (Actor_8010C0A0 *)arg;
    Work_8010C0A0 *work = (Work_8010C0A0 *)(&arg->state.work_flags);
    PLAYER_WORK *player = Player_work;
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
    Hud_alert_mark_once();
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
        Big_actor01_r1_side_damage_take(actor);
    }
    if (work->flags & 4) {
        Big_actor01_r1_damage_take(actor);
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
                if (player->ridden != 0 && (Actor_8010C0A0 *)player->carrier == actor) {
                    actor->state = 7;
                    break;
                }
            }
        default:
            Big_actor01_r1_circle_side_set(actor);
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
        Big_actor01_r1_shot_carry(actor, 3);
    }
    if (work->rightPart != 0) {
        Big_actor01_r1_shot_carry(actor, 8);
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
        Obj_solid_add((UpdateActor *)actor, 1, 0, Big_actor_param_tbl[actor->kind][0xC] | 0x1000000);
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
                Vec_move_by_heading(&work->pos, &work->fixed, (actor->rot.y + work->turn) & 0xFFF, Big_actor01_r1_side_sphere_tbl[i].x * 16,
                              Big_actor01_r1_side_sphere_tbl[i].y * 16, Big_actor01_r1_side_sphere_tbl[i].z * 16);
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

/* Mode 2: sets byte 0xA of the two effects made when the side pool ran out to 2 (they test byte 8 for
   that, so this does not close them), frees the two shots it may still hold, then frees the actor. */
void Big_actor01_r1_free(actor)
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

/* Does nothing. */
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

/* Action 0: after animation 0, waits up to 60 frames and puts the next action in byte 0xD: 3 or 4 when the
   time runs out; earlier, with no delay running: 1 (player at another height), 2 or 0xB (ahead, near or farther).
   While the player stands on the actor it only waits out the time. */
void Big_actor01_r1_act_wait(BIG_ACTOR01_R1_WORK *actor) {
    s32 Big_actor01_r1_attack_pick(BIG_ACTOR01_R1_WORK *actor);
    Work_8010CBBC *work = (Work_8010CBBC *)(&actor->state.work_flags);
    Player_8010CBBC *player = (Player_8010CBBC *)Player_work;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0;
        work->timer = 0x3C;
    case 1:
        if (player->holding != 0 && player->held == actor) {
            if (--work->timer < 0) {
                actor->next_action = Big_actor01_r1_attack_pick(actor);
                work->heading = (actor->heading + work->turn) & 0xFFF;
                work->flags |= 1;
            }
        } else if (--work->timer < 0) {
            actor->next_action = Big_actor01_r1_attack_pick(actor);
            work->heading = (actor->heading + work->turn) & 0xFFF;
            work->flags |= 1;
        } else if (work->busy == 0) {
            if (ABS_8010CBBC(Player_pos_y - actor->y) < 0x200) {
                turn = Vec_turn_step(&actor->x, player->pos, actor->heading, 0x80);
                if (ABS_8010CBBC(turn) < 0x80 && actor->player_dist <= 0x1FFFFF) {
                    actor->next_action = 2;
                    work->heading = (actor->heading + work->turn) & 0xFFF;
                    work->flags |= 1;
                } else if (ABS_8010CBBC(turn) < 0x80 && actor->player_dist <= 0x11FFFFF) {
                    actor->next_action = 0xB;
                    work->heading = (actor->heading + work->turn) & 0xFFF;
                    work->flags |= 1;
                }
            } else {
                turn = Vec_turn_step(&actor->x, player->pos, actor->heading, 0x600);
                if (ABS_8010CBBC(turn) < 0x600) {
                    actor->next_action = 1;
                    work->heading = (actor->heading + work->turn) & 0xFFF;
                    work->flags |= 1;
                }
            }
        }
        break;
    }
}
#undef ABS_8010CBBC

/* Action 1: turns toward the player, makes a homing shot at joint 3, waits until the shot's byte 0xC is
   set and 14 frames more, then lets it go. Ends with a 120 frame delay before the next pick. */
void Big_actor01_r1_act_shoot(BIG_ACTOR01_R1_WORK *actor) {
    BIG_ACTOR01_R1_STATE *work = &actor->state;
    PLAYER_WORK *player = Player_work;
    SHOT_WORK *held;
    s32 Big_actor01_r1_shot_spawn(BIG_ACTOR01_R1_WORK *actor, s32 index);

    switch (actor->step) {
    case 0:
        actor->anim_no = 2;
        actor->step++;
        break;
    case 1: {
        s32 turn;

        turn = Vec_turn_step(&actor->x, &player->x, actor->heading, 0x10);
        actor->heading = (actor->heading + turn) & 0xFFF;
        work->model_turn = (work->model_turn - turn) & 0xFFF;
        if (actor->anim_end < 0) {
            actor->anim_no = 3;
            actor->step++;
            Big_actor01_r1_shot_spawn(actor, 3);
        }
        break;
    }
    case 2: {
        s32 turn;

        turn = Vec_turn_step(&actor->x, &player->x, actor->heading, 0x10);
        actor->heading = (actor->heading + turn) & 0xFFF;
        work->model_turn = (work->model_turn - turn) & 0xFFF;
        held = work->held_shot_first;
        if (held == NULL) {
            actor->anim_no = 4;
            actor->step += 2;
        } else if ((s8)held->xC != 0) {
            actor->anim_no = 4;
            actor->step++;
            work->action_timer = 0xE;
        }
        break;
    }
    case 3:
        if (--work->action_timer == 0) {
            actor->step++;
            ((s8 *)work->held_shot_first)[0xC] -= 0x80;
            work->held_shot_first = NULL;
        }
        break;
    case 4:
        if (actor->anim_end < 0) {
            work->attack_delay = 0x78;
            work->work_flags |= 1;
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

/* Action 2: keeps going round the circle (radius 0x5000 about a fixed point) while it swings: the hit
   sphere of joint 8 is on first, then that of joint 3, and the heading turns one way and back. Ends with a
   90 frame delay before the next pick. */
void Big_actor01_r1_act_swing(void *arg) {
    extern Vec_8010CFE8 Big_actor01_r1_centre_pos;
    extern Fixed_8010CFE8 Big_actor01_r1_centre_fixed;
    s32 Vec_heading();
    Actor_8010CFE8 *actor = arg;
    Work_8010CFE8 *work = (Work_8010CFE8 *)((u8 *)actor + 0x440);
    s32 angle;

    work->pos = Big_actor01_r1_centre_pos;
    work->fixed = Big_actor01_r1_centre_fixed;
    angle = actor->homeAngle + Vec_heading(&Big_actor01_r1_centre_pos, &actor->pos);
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
/* Action 3: turns its back to the player, opens the hatch (work flag 2 puts on the sphere through which
   life is taken) and sends one actor of kind 0 (routine 6) out of it, facing backward; waits for that actor to
   set the 0x2 bit of byte 0xF, then closes. No turning while the player stands on it. With no actor slot free
   nothing is sent and the hatch stays open. */
void Big_actor01_r1_act_hatch_send(void *arg) {
#define actor ((Actor_8010D2F4 *)arg)
#define ABS_8010D2F4(x) ((x) < 0 ? -(x) : (x))
    void Big_actor01_r1_hatch_move();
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
        Big_actor01_r1_hatch_move(actor, 0);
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
        Big_actor01_r1_hatch_move(actor, 1);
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
/* Action 4: turns its back to the player, opens the hatch (work flag 2), puts four shots of kind 3 out of it
   at random angles from 0x200 to one side to 0x1FF to the other of straight behind, waits and closes. */
void Big_actor01_r1_act_hatch_shoot(void *arg) {
#define actor ((Actor_8010D6C0 *)arg)
#define ABS_8010D6C0(x) ((x) < 0 ? -(x) : (x))
    void Big_actor01_r1_hatch_move();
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
        Big_actor01_r1_hatch_move(actor, 0);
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
        Big_actor01_r1_hatch_move(actor, 1);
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

/* Action 5, entered after action 3 when the 0x4 bit of byte 0xF was set, that is when the actor it sent was
   driven back still holding its load. Takes the life of parameter byte 0xB (work flag 0x400), flashes white and shakes the
   camera, then sets a 120 frame delay. */
void Big_actor01_r1_act_hurt(BIG_ACTOR01_R1_WORK *actor) {
    s32 i;
    s32 color;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0xC;
        break;
    case 1:
        if (actor->anim_end < 0) {
            actor->step++;
            actor->anim_no = 8;
            Sound_call2(0xA1, &actor->x);
            Sound_call2(0xA2, &actor->x);
            actor->state.work_flags |= 0x400;
        }
        break;
    case 2:
        if (actor->anim_event != 0) {
            Sound_call2(0x151, &actor->x);
            Swing_Camera2(0x10, 0x400, 0x2000, &actor->x);
        }
        if (actor->anim_end < 0) {
            actor->anim_no = 0xB;
            actor->step++;
        }
        color = 0x7FFF;
        for (i = 0xE; i >= 0; i--) {
            *(s16 *)((u8 *)actor + i * 8 + 0x186) = color;
        }
        break;
    case 3:
        if (actor->anim_end < 0) {
            actor->state.attack_delay = 0x78;
            actor->state.work_flags |= 1;
        }
        break;
    }
}

void Sound_call2(s32, void *);
void Swing_Camera2(s32, s32, s32, void *);

/* Action 10, set when the pool of the six side spheres runs out: the same animations as action 5 with the
   step sound and camera shake, but no flash and no delay set. */
void Big_actor01_r1_act_side_break(BIG_ACTOR01_R1_WORK *actor) {
    s32 step_no;
    u8 step;
    void *pos;

    step = actor->step;
    step_no = step & 0xFF;
    switch (step_no) {                              /* irregular */
    case 0:
        actor->step = (u8) (step + 1);
        actor->anim_no = 0xC;
        return;
    case 1:
        if (actor->anim_end < 0) {
            actor->step = (u8) (step + 1);
            actor->anim_no = 8;
            return;
        }
        return;
    case 2:
        if (actor->anim_event != 0) {
            pos = &actor->x;
            Sound_call2(0x151, pos);
            Swing_Camera2(0x10, 0x400, 0x2000, pos);
        }
        if (actor->anim_end < 0) {
            actor->anim_no = 0xB;
            actor->step++;
            return;
        }
        break;
    case 3:
        if (actor->anim_end < 0) {
            actor->state.work_flags = (u16) (actor->state.work_flags | 1);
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

/* Action 6: drives round a circle (radius 0x5000 about a fixed point), the model turned along the path and
   the heading easing toward it; picks the next action as action 0 does, after at most 120 frames.
   Work flag 0x80 reverses the direction on entry. */
void Big_actor01_r1_act_circle(void *arg) {
    extern Pos_8010DD20 Big_actor01_r1_centre_pos;
    extern Fixed_8010DD20 Big_actor01_r1_centre_fixed;
    extern s32 Vec_heading();
    s32 Big_actor01_r1_attack_pick();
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
        work->pos = Big_actor01_r1_centre_pos;
        work->fixed = Big_actor01_r1_centre_fixed;
        angle = actor->orbit + Vec_heading(&Big_actor01_r1_centre_pos, &actor->pos);
        Vec_move_by_heading(&work->pos, &work->fixed, angle & 0xFFF, 0x5000, 0, 0);
        work->moveFlags |= 1;
        angle = (angle + actor->lean - actor->angle) & 0xFFF;
        work->turn = angle;
        actor->pos = work->pos;
        actor->fixed = work->fixed;
        if (player->holding != 0 && player->held == actor) {
            if (--work->timer < 0) {
                actor->next = Big_actor01_r1_attack_pick(actor);
                work->target = (actor->angle + work->turn) & 0xFFF;
                work->flags |= 1;
            }
        } else if (--work->timer < 0) {
            actor->next = Big_actor01_r1_attack_pick(actor);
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

/* Action 7, chosen when an action ends with the player standing on the actor after it took a hit through the
   hatch: swings on one side, animation 6 with the sphere of joint 3 or animation 7 with that of joint 8, by
   where the player is. */
void Big_actor01_r1_act_swing_side(BIG_ACTOR01_R1_WORK *actor) {
    u8 step = actor->step;
    u8 *player = Player_work;

    switch (step) {
    case 0:
        actor->step = step + 1;
        if (Vec_facing_check_fixed(&actor->x_fixed, (actor->heading + 0x400) & 0xFFF, 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            actor->anim_no = 6;
            actor->state.work_flags = (actor->state.work_flags | 0x40) & 0xFFDF;
        } else {
            actor->anim_no = 7;
            actor->state.work_flags = (actor->state.work_flags | 0x20) & 0xFFBF;
        }
        Sound_call2(0xFC, &actor->x);
        break;
    case 1:
        if (actor->anim_end < 0) {
            actor->state.work_flags = (actor->state.work_flags | 1) & 0xFE9F;
        }
        break;
    }
}

#include "stage_aim_10e254.h"
extern Shot10E254 Big_actor01_r1_blast_ring_tbl[];
extern s32 Moji_flag[];
s32 MojiTaskExec2(s32, s32);
s32 Sce_flag_on(s32);
s32 Hud_bar_free(u8 *);

/* Action 8, the death: shows message 8, spawns 32 blasts in four rings of eight, turns the hit spheres
   off, and when the message has closed goes to action 9, sets story flag 0x604 and removes the life gauge.
   The actor's colour flashes all the while. */
void Big_actor01_r1_act_die(BIG_ACTOR01_R1_WORK *actor) {
    BIG_ACTOR01_R1_STATE *work = &actor->state;
    EFFECT_WORK *effect;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0xC;
        actor->state.action_timer = 5;
        actor->state.ring_blast_count = 0;
        actor->blast_ring = 0;
        MojiTaskExec2(0, 8);
        actor->state.notices |= 0x7E;
        break;
    case 1:
        if (--actor->state.action_timer < 0) {
            *(Pos10E254 *)&actor->state.temp_point[0] = *(Pos10E254 *)&actor->x;
            *(Long10E254 *)&actor->state.temp_fixed[0] = *(Long10E254 *)&actor->x_fixed;
            Vec_move_by_heading(&actor->state.temp_point[0], &actor->state.temp_fixed[0], actor->heading, 0xD00,
                          -(actor->state.ring_blast_count << 9), 0);
            Vec_move_by_heading(&actor->state.temp_point[0], &actor->state.temp_fixed[0], actor->state.ring_blast_count << 9,
                          Big_actor01_r1_blast_ring_tbl[actor->blast_ring].speed, Big_actor01_r1_blast_ring_tbl[actor->blast_ring].lift, 0);
            effect = Effect_alloc();
            if (effect != NULL) {
                effect->flags = 5;
                effect->kind = 0x80;
                effect->variant = 0x41;
                effect->xC = 1;
                effect->xD = 0;
                *(Pos10E254 *)&((EFFECT80_WORK *)effect)->pos_x = *(Pos10E254 *)&actor->state.temp_point[0];
            }
            if (++actor->state.ring_blast_count >= 8) {
                if (++actor->blast_ring >= 4) {
                    actor->anim_no = 8;
                    actor->step++;
                    actor->state.work_flags &= 0xF7FD;
                }
                actor->state.ring_blast_count = 0;
            }
            work->action_timer = 2;
        }
        break;
    case 2:
        if (actor->anim_event != 0) {
            Sound_call2(0x151, &actor->x);
            Swing_Camera2(0x10, 0x400, 0x2000, &actor->x);
        }
        if (actor->anim_end < 0) {
            actor->anim_no = 9;
            actor->step++;
        }
        break;
    case 3:
        if (!(Moji_flag[0] & 0x08000000)) {
            actor->act = 9;
            Sce_flag_on(0x604);
            Obj_riders_release(actor);
            actor->state.work_flags = 0x200;
            Hud_bar_free(actor);
        } else if (actor->anim_end < 0) {
            actor->anim_no = 8;
            actor->step--;
        }
        break;
    }
    if (work->flash_count >= 8) {
        actor->color = 0x7FFF;
    } else {
        actor->color = 0x4210;
    }
    work->flash_count = ((u16)work->flash_count + 1) & 0xF;
}

/* Action 9, after the death: only asks for animation 10 each frame. */
void Big_actor01_r1_act_dead(OBJ_WORK *actor) {
    actor->anim_no = 10;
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

/* Action 11: turns toward the player, makes a homing shot at each of joints 3 and 8, waits until each
   one that exists has byte 0xC set, then lets them go. Ends with a 120 frame delay before the next pick. */
void Big_actor01_r1_act_shoot_pair(void *arg) {
    s32 Big_actor01_r1_shot_spawn(BIG_ACTOR01_R1_WORK *actor, s32 index);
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
            Big_actor01_r1_shot_spawn((u8 *)actor, 3);
            Big_actor01_r1_shot_spawn((u8 *)actor, 8);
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

extern s8 Player_on_carrier;
extern u8 *Player_carrier;

/* Called as an attack ends, before action 6: unless the player stands on the actor or is in front of the
   angle kept at 0x484, sets work flag 0x80 (action 6 then circles the other way) and adds half a turn to the
   model's turn at 0x482. Always returns 1. */
s32 Big_actor01_r1_circle_side_set(BIG_ACTOR01_R1_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.work_flags);
    u8 *player = Player_work;

    if ((Player_on_carrier != 0 && Player_carrier == actor) ||
        Vec_facing_check_fixed(&actor->x_fixed, actor->state.face_heading, 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
        *flags &= 0xFF7F;
    } else {
        actor->state.work_flags |= 0x80;
        actor->state.model_turn = ((u16)actor->state.model_turn + 0x800) & 0xFFF;
    }
    return 1;
}

/* Picks the hatch attack at random: returns 3 or 4. 4 comes 6 times in 16 while the player stands on the
   actor, 9 in 16 otherwise. */
s32 Big_actor01_r1_attack_pick(BIG_ACTOR01_R1_WORK *actor) {
    BIG_ACTOR01_R1_STATE *work = &actor->state;

    if (Player_on_carrier != 0 && Player_carrier == actor) {
        if ((((BIG_ACTOR01_R1_WORK *)Player_carrier)->state.random & 0xF) < 6) {
            return 4;
        }
        return 3;
    }
    if ((work->random & 0xF) < 9) {
        return 4;
    }
    return 3;
}

u8 *Model_face_get(s32, s32);
u8 *Model_vertex_get(s32, s32);
/* One frame of the hatch: in each of the three detail lists, moves two vertices of part 0xE and the v
   of two corners of one face. closing 0 opens, any other value shuts. */
void Big_actor01_r1_hatch_move(BIG_ACTOR01_R1_WORK *actor, s32 closing) {
    BIG_ACTOR01_R1_STATE *work = &actor->state;
    s16 i;
    HATCH_PART *part;

    for (i = 0; i < 3; i++) {
        work->hatch_face = Model_face_get((s32)actor->model, (i << 24) | 0x10E01);
        work->hatch_vertex_first = Model_vertex_get((s32)actor->model, (i << 24) | 0x10E04);
        work->hatch_vertex_second = Model_vertex_get((s32)actor->model, (i << 24) | 0x10E05);
        if (closing == 0) {
            part = work->hatch_vertex_first;
            part->vertex_y -= 0x58;
            part = work->hatch_vertex_second;
            part->vertex_y -= 0x58;
            part = work->hatch_face;
            part->face_v_first += 4;
            part = work->hatch_face;
            part->face_v_second += 4;
        } else {
            part = work->hatch_vertex_first;
            part->vertex_y += 0x58;
            part = work->hatch_vertex_second;
            part->vertex_y += 0x58;
            part = work->hatch_face;
            part->face_v_first -= 4;
            part = work->hatch_face;
            part->face_v_second -= 4;
        }
    }
}

u8 *Big_actor_alloc();
void Vec_fixed_to_short(void *, void *);
void Hud_bar_color_alloc();

/* Spawns a big actor of kind 1, routine 1, at a fixed place and gives it a HUD bar of kind
   0x50. Returns 1 when no slot is free. */
s32 Scene14_big_actor_spawn(void) {
    OBJ_WORK *big = Big_actor_alloc();

    if (big != 0) {
        big->flags = 1;
        big->kind = 1;
        big->variant = 0;
        big->x4 = 1;
        big->xC = 1;
        big->xD = 0;
        big->xE = 0;
        big->xF = 1;
        big->x_fixed = 0xEB000000;
        big->y_fixed = 0xFFFF0000;
        big->z_fixed = 0x1A000000;
        Vec_fixed_to_short(&big->x_fixed, &big->x);
        big->life_max = 0;
        big->life = 0;
        Hud_bar_color_alloc(big, 0, 0, 0x50, 0x208080);
        return 0;
    }
    return 1;
}

#include "stage_w5_hurt_8010ebe8.h"
s32 Pl_invincible_on();

/* Takes the life for the hit word at 0x454 (only with bits 0x18000000; other hits just sound). At 0 life
   sets action 8 if Pl_invincible_on agrees, else keeps 1. Damage adds up toward a second sound, and the
   joints flash white. Always returns 1. */
s32 Big_actor01_r1_damage_take(BIG_ACTOR01_R1_WORK *actor) {
    Part_8010EBE8 *part = (Part_8010EBE8 *)(&actor->state.work_flags);
    s32 hit = actor->state.hit_word;
    s32 damage = hit & 0xFFFFFF;
    s32 i;
    s32 full;

    if (damage != 0 && !(hit & 0x20000000)) {
        if (hit & 0x18000000) {
            actor->state.work_flags = (actor->state.work_flags | 0x100) & 0xBBFF;
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                if (Pl_invincible_on() != 0) {
                    ((Part_8010EBE8 *)(&actor->state.work_flags))->flags &= 0xFFF3;
                    ((s16 *)actor)[0x37] = 0;
                    damage = Big_actor_param_tbl[actor->kind][9];
                    actor->act = 8;
                    *(s16 *)&actor->step = 0;
                } else {
                    actor->life = 1;
                }
            }
            if (part->flags & 8) {
                part->count += damage;
                if ((part->state & 0x20000000) || (s16)part->count >= Big_actor_param_tbl[actor->kind][9]) {
                    Sound_call2((s32)0xA2, &actor->x);
                    part->count = 0;
                }
            } else {
                Sound_call2((s32)0xA0, &actor->x);
            }
            full = 0x7FFF;
            for (i = 0xE; i >= 0; i--) {
                *(s16 *)((u8 *)actor + i * 8 + 0x186) = full;
            }
            part->health = (u16)actor->life;
        } else {
            Sound_call2((s32)0xA3, &actor->x);
        }
    }
    return 1;
}

void ApplyMatrix(void *, void *, void *);

/* Keeps an unfired shot at its joint: writes the shot's position from the joint's matrix and place,
   0x7D0 along the joint's own y axis. */
void Big_actor01_r1_shot_carry(u8 *actor, s32 joint) {
    SHOT_WORK *shot = *(u8 **)((s32)actor + ((joint >> 3) << 2) + 0x4C0);

    shot->x = 0;
    shot->y = 0x7D0;
    shot->z = 0;
    ApplyMatrix(actor + 0x240 + joint * 32, &shot->x, &shot->x_fixed);
    actor += joint * 8;
    shot->x = ((ACTOR_JOINT_STEP *)actor)->joint_x + shot->x_fixed;
    shot->y = ((ACTOR_JOINT_STEP *)actor)->joint_y + shot->y_fixed;
    shot->z = ((ACTOR_JOINT_STEP *)actor)->joint_z + shot->z_fixed;
    shot->x_fixed = shot->x << 16;
    shot->y_fixed = shot->y << 16;
    shot->z_fixed = shot->z << 16;
}

#include "stage_w7_8010ee60.h"

/* Makes a shot of kind 2 at a joint's position and keeps it at 0x4C0 (joint 3) or 0x4C4 (joint 8).
   Returns 1, or 0 when no shot slot is free. */
s32 Big_actor01_r1_shot_spawn(BIG_ACTOR01_R1_WORK *actor, s32 joint)
{
    UpdateActor *child;
    Work8010EE60 *work = (Work8010EE60 *)(&actor->state.work_flags);

    child = (UpdateActor *)Shot_alloc();
    if (child) {
        work->child[joint >> 3] = child;
        child->flags = 1;
        child->kind = 2;
        child->pad3[1] = 0;
        child->pad3[0] = 0;
        child->options = 0;
        child->pos = *(ActorVector *)((u8 *)actor + joint * 8 + 0x180);
        child->fixed.x = child->pos.x << 16;
        child->fixed.y = child->pos.y << 16;
        child->fixed.z = child->pos.z << 16;
        return 1;
    }
    work->child[joint >> 3] = 0;
    return 0;
}

#include "stage_drop_8010ef3c.h"
extern Drop8010EF3C Big_actor01_r1_side_effect_tbl[];
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);
s32 MojiTaskExec2(s32, s32);

/* Adds up the hits on the six side spheres and takes them from their own pool (kept at 1 while work flag
   0x2000 is set). When it runs out: half the circling speed, two effects, action 10, message 7 and the life
   of parameter byte 0xF (work flag 0x4000). Always returns 1. */
s32 Big_actor01_r1_side_damage_take(BIG_ACTOR01_R1_WORK *actor) {
    BIG_ACTOR01_R1_STATE *work = &actor->state.work_flags;
    s32 kinds = 0;
    s32 damage = 0;
    s32 i;
    u8 *drop;

    for (i = 0; i < 6; i++) {
        damage += ((Slot8010EF3C *)work->side_hit_rows)[i].hit & 0xFFFFFF;
        kinds |= ((Slot8010EF3C *)work->side_hit_rows)[i].hit & 0x38000000;
    }
    if (damage != 0) {
        if (kinds & 0x38000000) {
            work->side_life -= damage;
            if (work->side_life <= 0) {
                if (work->work_flags & 0x2000) {
                    work->side_life = 1;
                } else {
                    work->side_life = 0;
                    work->work_flags = (work->work_flags | 0x8000) & 0xEFFF;
                    actor->circle_speed >>= 1;
                    for (i = 0; i < 2; i++) {
                        drop = &Big_actor01_r1_side_effect_tbl[i];
                        work->side_effects[i] = ((u8 *(*)(u16 *, u8, u8, s16, s32, s32))Effect00_emitter_spawn)((u16 *)((u8 *)actor + 0x1D8) /* model joint 11 */, ((BIG_ACTOR01_R1_SIDE_EFFECT *)drop)->type,
                                                                      ((BIG_ACTOR01_R1_SIDE_EFFECT *)drop)->variant, ((BIG_ACTOR01_R1_SIDE_EFFECT *)drop)->frames,
                                                                      ((BIG_ACTOR01_R1_SIDE_EFFECT *)drop)->param, 0);
                    }
                    actor->act = 0xA;
                    *(s16 *)&actor->step = 0;
                    MojiTaskExec2(4, 7);
                    work->notices |= 0xE;
                    work->work_flags |= 0x4000;
                }
            }
            Sound_call2(0xA2, &actor->x);
            /* fourth short of model joint 11 */
            M2C_FIELD(actor, s16 *, 0x1DE) = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

void Big_actor01_r1_free();

/* Has no code of its own: only calls Big_actor01_r1_free. */
void Big_actor01_r1_free_unused(void) {
    Big_actor01_r1_free();
}

extern void (*Big_actor0B_variant_tbl[])(UpdateActor *, void *, void *);
void Big_actor0B_face_step();

/* Entry of big actor 0x0B: runs the routine of its variant (byte 3) with Scene_work and the block at
   0x480, steps the face, and sets or steps the animation. */
void Big_actor0B_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Big_actor0B_variant_tbl[actor->pad3[0]](actor, Scene_work, (u8 *)actor + 0x480);
    Big_actor0B_face_step(actor, (u8 *)actor + 0x480);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

RODATA_FILE(01);
/* Variant 0 of the scene actor: byte 8 counts its steps. At set parts and times of the scene it changes
   face and animation and walks; the last step turns it while it moves backward. */
void Big_actor0B_v0_run(void *self, void *scene, void *face) {
#define actor ((UpdateActor *)self)
#define CLOCK_PAGE (((u8 *)scene)[9])
#define CLOCK_TIMER (*(s32 *)((u8 *)scene + 0x10))
#define FACE(index) ((void (*)(void *, void *, s32))Big_actor0B_face_set)(actor, face, index)
#define WALK(speed) ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0)
    void Big_actor0B_face_set(BIG_ACTOR0B_WORK *actor_, FACE_LISTS *slot, s32 index);

    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)self + 0x158) = 0x1400140;
        *(s32 *)((u8 *)self + 0x15C) = 0x140;
        actor->color = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)self + 0x78) = 0;
        actor->prevAction = 0xFF;
        FACE(0);
        actor->step = 0;
        ((u8 *)self)[0xA] = 0;
        ((u8 *)self)[0xB] = 0;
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

/* Variant 1 of the scene actor, byte 8 its step: faces by the scene's cue time, then animations 0x11 to
   0x13 as byte 7 of the scene reaches 1 and 2; it sets that byte to 3 itself, backs off and frees its particle
   emitter. Casts a shadow up to step 5. */
void Big_actor0B_v1_run(BIG_ACTOR0B_WORK *actor, SCENE_WORK *scene, OBJ_WORK *work) {
    void Big_actor0B_face_set();
    void Big_actor0B_emitter_spawn();

    switch (actor->mode) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 0x10;
        actor->prev_anim = 0xFF;
        Big_actor0B_face_set(actor, work, 1);
        Big_actor0B_emitter_spawn(actor, work);
        actor->act = 0;
        actor->step = 0;
        actor->xB = 0;
        actor->mode++;
        break;
    case 1:
        if (scene->part == 0) {
            switch (scene->cue_time) {
            case 0x2D:
            case 0x5F:
                Big_actor0B_face_set(actor, work, 0);
                break;
            case 0x41:
            case 0xEB:
                Big_actor0B_face_set(actor, work, 1);
                break;
            }
        } else if (scene->part == 1 && scene->x7 == 1) {
            Big_actor0B_face_set(actor, work, 0);
            *(s16 *)&work->flags = 0;
            actor->mode++;
        }
        break;
    case 2:
        actor->anim_no = 0x11;
        actor->mode++;
    case 3:
        if (scene->x7 == 2) {
            actor->mode++;
        }
        break;
    case 4:
        *(s16 *)&work->flags = 0;
        actor->anim_no = 0x12;
        actor->mode++;
        break;
    case 5:
        if (*(s16 *)&work->flags >= 0x1F) {
            scene->x7 = 3;
        }
        (*(s16 *)&work->flags)++;
        if (actor->anim_end == -1) {
            actor->mode++;
        }
        if (actor->anim_frame >= 0x10) {
            Obj_move_by_heading(actor, -0x37, 0, 0);
        }
        break;
    case 6:
        actor->anim_no = 0x13;
        Big_actor0B_face_set(actor, work, 2);
        actor->mode++;
        break;
    case 7:
        Actor_free(*(void **)&work->x);
        actor->mode++;
        break;
    case 8:
        break;
    }
    if (actor->mode < 6) {
        Shadow_queue_obj((UpdateActor *)actor, 0x40, 0x200, 0);
    }
}

extern s32 Big_actor0B_v0_face_a_tbl[];
extern s32 Big_actor0B_v0_face_b_tbl[];
extern s32 Big_actor0B_v1_face_a_tbl[];
extern s32 Big_actor0B_v1_face_b_tbl[];

/* Starts face pattern index: rewinds both face tracks and points them at the variant's two frame lists. */
void Big_actor0B_face_set(BIG_ACTOR0B_WORK *actor, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_a_shown = -1;
    if (actor->variant == 0) {
        face->face_a_list = Big_actor0B_v0_face_a_tbl[index];
        face->face_b_list = Big_actor0B_v0_face_b_tbl[index];
    } else {
        face->face_a_list = Big_actor0B_v1_face_a_tbl[index];
        face->face_b_list = Big_actor0B_v1_face_b_tbl[index];
    }
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

#include "stage_w11_spokes.h"
u8 *Actor12_spawn(u8 *, s32, Vec16_8010FBD0 *);
extern Vec16_8010FBD0 Big_actor0B_emitter_point_tbl[];

/* Makes a particle emitter of variant 3 with six sources, keeps it in the block, and places the source points
   around the actor from a table of offsets. Does not test whether the emitter was made. */
void Big_actor0B_emitter_spawn(OBJ_WORK *actor, Spokes_8010FBD0 *data) {
    u8 *effect;
    s8 i = 0;

    effect = Actor12_spawn(actor, 3, data->pos);
    data->effect = effect;
    effect[0xC] = 0x3F;
    for (; i < 6; i++) {
        data->pos[i] = *(Vec16_8010FBD0 *)&actor->x;
        data->pos[i].x += Big_actor0B_emitter_point_tbl[i].x;
        data->pos[i].y += Big_actor0B_emitter_point_tbl[i].y;
        data->pos[i].z += Big_actor0B_emitter_point_tbl[i].z;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Shot01_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Shot01_main(SHOT_WORK *actor) {
    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Shot01_mode_tbl[actor->mode](actor);
}

extern u8 Shot01_uv_tbl[], Shot01_uv2_tbl[];
s32 Obj_map_hit_check(void *);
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
            hazard->u = Shot01_uv_tbl[0];
            hazard->v = Shot01_uv_tbl[1];
        } else {
            hazard->u = Shot01_uv2_tbl[0];
            hazard->v = Shot01_uv2_tbl[1];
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
    if (Obj_map_hit_check(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

void Shadow_queue_pos(void *, s32, s32, s32);
void Map_break_hit(s32, s32);
extern u8 Shot01_v_tbl[], Shot01_v2_tbl[];
/* Moves the thrown shot by its speed and acceleration, turning it or cycling six frames. Frees it when its time ends
   or it reaches height 0; a hit or the map sends it to removal, and unless byte 0xF has 0x4 the block is damaged.
   After the free it still goes on to the hit tests. */
void Shot01_play(SHOT01_WORK *actor) {
    s32 frame;
    s32 hit;

    actor->life_timer--;
    if (!(actor->options & 1)) {
        actor->spin = (actor->spin + 8) & 0x3F;
    } else {
        frame = (0xF0 - actor->life_timer) % 6;
        if (!(actor->options & 8)) {
            actor->sprite_u = Shot01_uv_tbl[frame * 2];
            actor->sprite_v = Shot01_v_tbl[frame * 2];
        } else {
            actor->sprite_u = Shot01_uv2_tbl[frame * 2];
            actor->sprite_v = Shot01_v2_tbl[frame * 2];
        }
        actor->sprite_color = 0x2C808080;
        Shadow_queue_pos(&actor->x, 0x30, 0x200, 0);
    }
    if ((actor->life_timer != 0) && (actor->y < 0)) {
        actor->speed_x += (u16)actor->accel_x;
        actor->speed_y += (u16)actor->accel_y;
        actor->speed_z += (u16)actor->accel_z;
        actor->x_fixed += actor->speed_x << 8;
        actor->y_fixed += actor->speed_y << 8;
        actor->z_fixed += actor->speed_z << 8;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        actor->sprite_x = (u16)actor->x;
        actor->sprite_y = (u16)actor->y;
        actor->sprite_z = (u16)actor->z;
    } else {
        actor->flags = 0;
        Shot_free(actor);
    }
    if (actor->hit_word & 0x02000000) {
        actor->hit_word = 0;
        actor->mode++;
    } else {
        Hit_sphere_add(&actor->x, (u16)actor->sprite_size, 0, 0xA000, actor->id,
                      (s32 *) (&actor->hit_word), actor->attack | 0x08000000, 0, 0x80);
        actor->hit_word = 0;
        hit = Obj_map_hit_check(actor);
        if (hit != 0) {
            actor->mode++;
        }
        if (!(actor->options & 4)) {
            Map_break_hit(hit, 0x28);
        }
    }
}

void *Effect_alloc(void);
void Shot_free(void *work);
void Shot01_blast_set(u8 *work, u8 *spawned);
void Shot01_puff_set(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(SHOT01_WORK *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work->options & 1) {
            Shot01_blast_set(work, effect);
        } else {
            Shot01_puff_set(work, effect);
        }
    }
    work->flags = 0;
    Shot_free(work);
}

typedef struct EFFECT_REQ {
    u8      flags;                  /* 0x000 effect kind */
    u8      pad1;
    u8      kind;                  /* 0x002 sub-kind / flags */
    u8      variant;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x;                 /* 0x01C X */
    s16     y;                 /* 0x01E Y (-1 = use default) */
    s16     z;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;
/* Fills an allocated effect as a blast (kind 0x80, variant 0x42) at the shot. */
void Shot01_blast_set(u8 * arg0_, u8 * arg1_) {
    WORK * shot = (WORK *)arg0_;
    EFFECT_REQ * effect = (EFFECT_REQ *)arg1_;
    effect->flags = 7;
    effect->kind = 0x80;
    effect->variant = 0x42;
    effect->pos = shot->pos;
}

/* Fills an allocated effect as a puff (kind 0x83) at height -1 under the shot. */
void Shot01_puff_set(u8 * arg0_, u8 * arg1_) {
    WORK * shot = (WORK *)arg0_;
    EFFECT_REQ * effect = (EFFECT_REQ *)arg1_;
    effect->flags = 3;
    effect->kind = 0x83;
    effect->variant = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    effect->x = shot->pos.x;
    effect->y = -1;
    effect->z = shot->pos.z;
}

/* Entry: runs the mode routine. */
void Shot02_main(SHOT_WORK *obj) {
    Shot02_mode_tbl[obj->mode](obj);
}

#include "stage_pos_110298.h"

/* Mode 0 of shot kind 0x02, a homing shot that first charges where its holder keeps it: sets
   the sprite, clears the frame clock, counts 24 sparks still to gather and plays sound 0xF0. */
void Shot02_init(SHOT02_WORK *shot) {
    shot->mode = 1;
    shot->sparks_left = 0x18;
    shot->sprite_u = 0x60;
    shot->sprite_v = 0x20;
    shot->sprite_size = 8;
    shot->flags |= 2;
    shot->sprite_texture = 0x3D48002E;
    shot->sprite_color = 0x2E40E040;
    shot->act = 0;
    shot->step = 0;
    shot->charged = 0;
    shot->xE = 0;
    shot->xF = 0;
    shot->frame_count = 0;
    shot->sprite_x = shot->x = ((u16 *)&shot->x_fixed)[1];
    shot->sprite_y = shot->y = ((u16 *)&shot->y_fixed)[1];
    shot->sprite_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    *(Long110298 *)&shot->prev_x_fixed = *(Long110298 *)&shot->x_fixed;
    *(Pos110298 *)&shot->prev_x = *(Pos110298 *)&shot->x;
    shot->hit_word = 0;
    Sound_call2(0xF0, &shot->x);
}

ActorVector Shot02_player_dir_get(SHOT_WORK *actor);
void Shot02_charge_draw(SHOT02_WORK *actor);

/* Mode 1: the charge. Draws the gathering sparks until all 24 are in (byte 0xB is 0), then marks
   itself charged (byte 0xC = 1), aims at the player and goes on to the flight. */
void Shot02_charge(SHOT02_WORK *shot) {
    shot->frame_count += 1;
    shot->sprite_x = (u16)shot->x;
    shot->sprite_y = (u16)shot->y;
    shot->sprite_z = (u16)shot->z;
    if (shot->sparks_left == 0) {
        shot->charged = 1;
        shot->mode++;
        *(ActorVector *)&shot->aim_direction[0] = Shot02_player_dir_get(shot);
        Sound_call2(0xF1, &shot->x);
    } else {
        Shot02_charge_draw(shot);
    }
}

s32 Vec_turn_toward();
void Shot02_trail_draw();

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

/* Mode 2: the flight. A map hit (which can break a block) or a hit on a target starts the burst.
   While byte 0xC is not negative the holder still has it and the trail stays on one point;
   once released it turns toward the player, moves, shifts its trail and lasts 256 frames. */
void Shot02_fly(void *arg) {
    extern s32 Shot02_break_tbl[], Shot02_attack_tbl[];
    Actor_80110438 *shot = arg;
    Vec32_80110438 *fixed;
    Vec16_80110438 *pos;
    Vec16_80110438 heading;
    Vec16_80110438 wanted;
    s32 hit;

    hit = ((s32 (*)(void *))Obj_map_hit_check)(shot);
    if (hit != 0) {
        ((void (*)(s32, s32))Map_break_hit)(hit, Shot02_break_tbl[shot->kind]);
        shot->timer = 0x18;
        shot->unkCC = 0;
        shot->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &shot->pos);
        return;
    }
    if (shot->hitFlags & 0x2000000) {
        shot->timer = 0x18;
        shot->unkCC = 0;
        shot->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &shot->pos);
        return;
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    fixed = &shot->fixed;
    pos = &shot->pos;
    if (shot->delay >= 0) {
        shot->hitX = shot->pos.x;
        shot->hitY = shot->pos.y;
        shot->hitZ = shot->pos.z;
        shot->trail[0] = shot->pos;
        shot->trail[1] = shot->trail[0];
        shot->trail[2] = shot->trail[1];
        shot->trail[3] = shot->trail[2];
        shot->trail[4] = shot->trail[3];
        shot->trail[5] = shot->trail[4];
        return;
    }
    if (--shot->timer == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        wanted = ((Vec16_80110438 (*)(void *))Shot02_player_dir_get)(shot);
        heading = ((Vec16_80110438 (*)(void *, void *, s32, s32))Vec_turn_toward)(&wanted, &shot->heading, 0x32, 0xFFFB10B);
        shot->heading = heading;
        shot->speedX = (heading.x * 25) >> 2;
        shot->speedY = (heading.y * 25) >> 2;
        shot->speedZ = (heading.z * 25) >> 2;
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, pos);
        ((void (*)(void *))Shot02_trail_draw)(shot);
        shot->trail[5] = shot->trail[4];
        shot->trail[4] = shot->trail[3];
        shot->trail[3] = shot->trail[2];
        shot->trail[2] = shot->trail[1];
        shot->trail[1] = shot->trail[0];
        shot->trail[0] = shot->pos;
        shot->hitX = shot->pos.x;
        shot->hitY = shot->pos.y;
        shot->hitZ = shot->pos.z;
    }
    if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&shot->pos, 0xC0, 0, 0xA000, shot->layer, &shot->hitFlags,
            Shot02_attack_tbl[shot->kind] | 0x49000000, 0, 0x80);
    }
    shot->hitFlags = 0;
}

void Shot02_burst_draw(SHOT02_WORK *actor);

/* Mode 3: the burst. The sprite colour fades for four frames and the shot stops being drawn;
   the sparks fly out and the shot is freed when the last of the 24 has ended. */
void Shot02_burst(SHOT02_WORK *shot) {
    u8 red;
    u8 green;
    u8 blue;

    if ((u32)shot->frame_count < 4) {
        red = 0x40 - (u32)shot->frame_count * 0x10;
        green = 0xE0 - (u32)shot->frame_count * 0x38;
        blue = red;
        shot->sprite_color = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        shot->sprite_color = 0x2E000000;
        shot->flags &= ~2;
    }
    (shot->frame_count)++;
    if (shot->sparks_left == 0) {
        Shot_free(shot);
    } else {
        Shot02_burst_draw(shot);
    }
}

void VectorNormalS(void *, void *);

/* Returns the unit vector from the shot to the player's position. */
ActorVector Shot02_player_dir_get(SHOT_WORK *shot) {
    ActorVector dir;
    s32 delta[4];

    delta[0] = *(s16 *)&Player_pos - shot->x;
    delta[1] = Player_pos_y - shot->y;
    delta[2] = Player_pos_z - shot->z;
    if (delta[0] < -0x687E || delta[0] > 0x687E || delta[1] < -0x687E || delta[1] > 0x687E || delta[2] < -0x687E || delta[2] > 0x687E) {
        delta[0] >>= 2;
        delta[1] >>= 2;
        delta[2] >>= 2;
    }
    VectorNormalS(delta, &dir);
    return dir;
}

/* Queues the shot's trail: six sprites at the kept positions, each smaller than the one before. */
void Shot02_trail_draw(u8 *shot) {
    u8 i;

    for (i = 0; i < 6; i++) {
        s32 *sprite = Sprite_queue_alloc();

        sprite[1] = 0x2E80C080;
        sprite[2] = *(s32 *)(shot + 0xD4 + i * 8);
        sprite[4] = *(s32 *)(shot + 0xD8 + i * 8);
        sprite[3] = 0x3D482080;
        sprite[5] = 0x2E209F;
        sprite[7] = 0x3F80;
        sprite[9] = 0x3F9F;
        sprite[6] = 0xC0 - i * 24;
        sprite[8] = 0;
    }
}

typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark Shot02_spark_tbl[24];

/* Draws the 24 charging sparks. Each lives 16 frames from its own start frame, spiralling in on
   the shot and brightening; as one ends, byte 0xB counts down and the word at 0x98 grows by 8. */
void Shot02_charge_draw(SHOT02_WORK *shot) {
    ActorVector pos;
    s32 *sprite;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = shot->frame_count;
        if (Shot02_spark_tbl[i].start < frame && frame < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            frame = shot->frame_count - Shot02_spark_tbl[i].start;
            angle = (Shot02_spark_tbl[i].angle + frame * 0x18) & 0xFFF;
            rise = Shot02_spark_tbl[i].height - frame * (Shot02_spark_tbl[i].height / 16);
            radius = Shot02_spark_tbl[i].radius - frame * (Shot02_spark_tbl[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = shot->x + ((rsin(angle) * radius) >> 12);
            pos.z = shot->z + ((rcos(angle) * radius) >> 12);
            pos.y = shot->y + rise;
            sprite[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            sprite[2] = (pos.y << 16) + pos.x;
            sprite[4] = pos.z;
            sprite[3] = 0x3D482040;
            sprite[5] = 0x2E205F;
            sprite[7] = 0x3F40;
            sprite[9] = 0x3F5F;
            sprite[6] = 0x40;
            sprite[8] = 0;
        }
        if (frame == Shot02_spark_tbl[i].start + 0x10) {
            shot->sparks_left--;
            shot->sprite_size += 8;
        }
    }
}

/* Draws the 24 sparks of the burst. Until its start frame a spark moves out from the shot; for
   16 frames after that it moves at half the pace and fades, then byte 0xB counts it off. */
void Shot02_burst_draw(SHOT02_WORK *shot) {
    ActorVector pos;
    s32 *sprite;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if ((u32)shot->frame_count < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            if ((u32)shot->frame_count < Shot02_spark_tbl[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = Shot02_spark_tbl[i].angle;
                rise = (Shot02_spark_tbl[i].height / 16) * (u32)shot->frame_count;
                radius = (Shot02_spark_tbl[i].radius / 16) * (u32)shot->frame_count;
            } else {
                elapsed = (u32)shot->frame_count - Shot02_spark_tbl[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = Shot02_spark_tbl[i].angle;
                rise = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].height / 16);
                radius = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].radius / 16);
                rise += elapsed * (Shot02_spark_tbl[i].height / 32);
                radius += elapsed * (Shot02_spark_tbl[i].radius / 32);
            }
            pos.x = shot->x + ((rsin(angle) * radius) >> 12);
            pos.z = shot->z + ((rcos(angle) * radius) >> 12);
            pos.y = shot->y + rise;
            sprite[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            sprite[2] = (pos.y << 16) + pos.x;
            sprite[4] = pos.z;
            sprite[3] = 0x3D482040;
            sprite[5] = 0x2E205F;
            sprite[7] = 0x3F40;
            sprite[9] = 0x3F5F;
            sprite[6] = 0x30;
            sprite[8] = 0;
        }
        if ((u32)shot->frame_count == Shot02_spark_tbl[i].start + 0x10) {
            shot->sparks_left--;
        }
    }
}

extern void (*Shot03_mode_tbl[])(u8 *);
void Shot03_burst_try(u8 *);
void Shot03_hit_add(SHOT03_WORK *arg0);
/* Entry of shot kind 0x03, which flies, homes on the player and then falls: once launched tests for an
   impact, runs the mode, adds the hit sphere, picks the model for the animation frame (byte 0xA) and queues
   the shadow. */
void Shot03_main(SHOT03_WORK *shot) {
    ActorVector shadowPos;

    if (shot->mode != 0) {
        Shot03_burst_try(shot);
    }
    Shot03_mode_tbl[shot->mode](shot);
    Shot03_hit_add(shot);
    shot->state.model = ((s32 *)(&shot->state.frame_models[0]))[shot->step];
    shadowPos = *(ActorVector *)&shot->x;
    shadowPos.y += 0x320;
    Shadow_queue_pos(&shadowPos, 0x20, 0x200, 0);
}

#include "stage_vec_111118.h"
extern u8 Shot03_body_box[];
void RotMatrixYXZ();
void ScaleMatrix();

/* Mode 0: loads four models, sets 1/8 scale, a forward speed and an upward pull, and a
   random launch time (byte 0xB) and nearness limit (byte 0xC); plays sound 0xF9. */
void Shot03_init(SHOT03_WORK *shot) {
    SHOT03_STATE *body = &shot->state;
    s32 scale[4];
    u8 i;

    shot->state.hit_word = 0;
    shot->state.hit_state = 0;
    shot->body_box = Shot03_body_box;
    shot->flags |= 6;
    for (i = 0; i < 4; i++) {
        shot->variant = i;
        Obj_model_set(shot, (s32)&i);
        *(s32 *)&shot->state.frame_models[i] = (s32)body->model;
    }
    *(u16 *)shot->x1A = 0; /* fourth short of the position */
    shot->x_fixed = shot->x << 16;
    shot->y_fixed = shot->y << 16;
    shot->z_fixed = shot->z << 16;
    *(SVec111118 *)&body->model_pos[0] = *(SVec111118 *)&shot->x;
    body->model_color = 0x808080;
    RotMatrixYXZ(&shot->pitch, &body->matrix[0]);
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(&shot->state.matrix[0], scale);
    shot->speed_x = (u32)(-rsin(shot->heading) * 5) >> 2;
    shot->speed_y = 0;
    shot->speed_z = (u32)(-rcos(shot->heading) * 5) >> 2;
    shot->accel_x = 0;
    shot->accel_y = -0x180;
    shot->accel_z = 0;
    shot->step = 0;
    shot->mode++;
    shot->mode_timer = (rand() & 7) + 0x14;
    shot->near_range = (rand() & 0x1F) + 0xA;
    shot->contact = 0;
    Shot03_hit_add(shot);
    Sound_call2(0xF9, &shot->x);
}

#include "stage_w5_mover_801112c0.h"

/* Mode 1: the launch. Moves by its speed and acceleration and cycles three animation frames;
   when the time runs out goes to mode 2 with a random aiming time. */
void Shot03_launch(u8 *work) {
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

extern u8 Player_body_pos[];

/* Mode 2: stays in place and turns toward the player's first body part; after the aiming time snaps
   the heading on it and starts the chase. Sound 0xFA while flying. */
void Shot03_aim(SHOT03_WORK *shot) {
    s16 *pos = (s16 *)(&shot->x);

    shot->heading += Vec_turn_step(pos, Player_body_pos, (u16)shot->heading & 0xFFF, 0x40);
    if (--shot->mode_timer == 0) {
        shot->mode++;
        shot->mode_timer = (rand() & 0x1F) + 0x64;
        shot->heading += Vec_turn_step(pos, Player_body_pos, (u16)shot->heading & 0xFFF, 0x800);
    }
    shot->step++;
    if (shot->step >= 3) {
        shot->step = 0;
    }
    if (*(u16 *)0x1F800002 & 2) {
        Sound_call2(0xFA, pos);
    }
}

/* Mode 3: the chase. Flies forward, turning slowly toward the player; when near enough or out
   of time it stops, gets a downward pull and starts to fall, with sound 0xFB. */
void Shot03_chase(SHOT03_WORK *shot)
{
    s16 heading;
    u8 *pos = &shot->x;
    s32 limit;

    shot->heading += Vec_turn_step(pos, Player_body_pos, (u16)shot->heading & 0xFFF, 0x20);
    shot->speed_x = (u32)(-rsin(shot->heading) * 5) >> 2;
    shot->speed_y = 0;
    shot->speed_z = (u32)(-rcos(shot->heading) * 5) >> 2;
    shot->x_fixed += shot->speed_x << 8;
    shot->y_fixed += shot->speed_y << 8;
    shot->z_fixed += shot->speed_z << 8;
    shot->state.model_pos[0] = shot->x = ((u16 *)&shot->x_fixed)[1];
    shot->state.model_pos[1] = shot->y = ((u16 *)&shot->y_fixed)[1];
    shot->state.model_pos[2] = shot->z = ((u16 *)&shot->z_fixed)[1];
    limit = shot->near_range * 4;
    if (--shot->mode_timer == 0 || shot->player_dist < (u32)(limit * limit)) {
        shot->mode_timer = 0xF0;
        shot->speed_x = 0;
        shot->speed_y = 0;
        shot->speed_z = 0;
        shot->accel_x = 0;
        shot->accel_y = 0x180;
        shot->accel_z = 0;
        shot->mode++;
        Sound_call2(0xFB, pos);
    }
    if (++shot->step >= 3) {
        shot->step = 0;
    }
    if (*(u16 *)0x1F800002 & 2) {
        Sound_call2(0xFA, &shot->x);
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
void Obj_mover_add(void *);
void Shot03_blast_spawn(SHOT03_WORK *actor);
/* Mode 4: the fall, with the fall speed capped. Bursts when its time ends; otherwise queues
   itself for the test against solid objects. */
void Shot03_fall(Piece_80111680 *shot) {
    s32 limit;

    shot->fx.word += shot->vx << 8;
    shot->fy.word += shot->vy << 8;
    shot->fz.word += shot->vz << 8;
    shot->hx = shot->x = shot->fx.half.high;
    shot->hy = shot->y = shot->fy.half.high;
    shot->hz = shot->z = shot->fz.half.high;
    shot->vx += shot->ax;
    shot->vy += shot->ay;
    shot->vz += shot->az;
    limit = 0x3200;
    if (shot->vy > limit) {
        shot->vy = limit;
    }
    if (--shot->life == 0) {
        Shot03_blast_spawn((u8 *)shot);
        Shot_free(shot);
    } else {
        shot->stage = 3;
        Obj_mover_add(shot);
    }
}

#include "stage_shell_80111788.h"

/* Bursts and frees the shot on a hit, a map hit or a touch with a solid object; otherwise keeps
   the last position and rebuilds its scaled matrix for this frame. */
void Shot03_burst_try(u8 *shot) {
    s32 scale[4];

    if ((((SHOT03_WORK *)shot)->state.hit_word & 0x1A000000) || Obj_map_hit_check(shot) != 0 ||
        *(s16 *)&((SHOT03_WORK *)shot)->contact != 0) {
        Shot03_blast_spawn(shot);
        Shot_free(shot);
    } else {
        ((Actor_80111788 *)shot)->prevFixed = ((Actor_80111788 *)shot)->fixed;
        ((Actor_80111788 *)shot)->prevPos = ((Actor_80111788 *)shot)->pos;
        RotMatrixYXZ(shot + 0x54, shot + 0x8C);
        shot += 0x8C;
        scale[0] = scale[1] = scale[2] = 0x200;
        ScaleMatrix(shot, scale);
    }
}

/* Adds the flying shot's hit sphere for this frame. */
void Shot03_hit_add(SHOT03_WORK *shot) {
    Hit_sphere_add(&shot->x, 0x20, 0, 0x8000, (s32) shot->id, &shot->state.hit_word, 0x04000005, 0, 0);
}

typedef struct { s16 x, y, z, pad; } Vec_801118B4;

/* Makes a blast (effect kind 0x80, variant 0x42) at the shot. */
void Shot03_blast_spawn(SHOT03_WORK *shot) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x42;
        *(Vec_801118B4 *)&effect->pos_x = *(Vec_801118B4 *)&shot->x;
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
    spherePos[0] = *(u16 *)&((SHOT06_WORK *)shot)->sprite_x;
    spherePos[1] = *(u16 *)&((SHOT06_WORK *)shot)->sprite_y;
    spherePos[2] = *(u16 *)&((SHOT06_WORK *)shot)->sprite_z;
    if (!(shot->pad3[0] & 1)) {
        if (shot->padA[0] != 0) {
            Hit_sphere_add(spherePos, 0x20, 0, 0x4000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(spherePos, 0x20, 0, 0x8000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        }
        Obj_mover_add(shot);
    }
    Shadow_queue_obj(shot, 0x3C, 0x200, 0);
}

extern TextureOffset Shot06_uv_tbl[], Shot06_alt_uv_tbl[];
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
    object->step = 0;
    object->flight_time = 0;
    object->xE = 0;
    object->frame = 0;
    object->solid_touch = 0;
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
    object->body_box = 0;
    if (object->kind & 0x80) {
        object->u = Shot06_alt_uv_tbl[object->frame].u;
        object->v = Shot06_alt_uv_tbl[object->frame].v;
    } else {
        object->u = Shot06_uv_tbl[object->frame].u;
        object->v = Shot06_uv_tbl[object->frame].v;
    }
    object->radius = 0x20;
    object->airborne = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
        object->routine = 3;
        object->rest_time = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 Player_heading;
s32 Obj_move_accel_limited(ThrownObject *);
void Effect_blast_fill(ThrownObject *object, void *request);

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
        obj->step = 1;
        obj->launchSpeed = 0;
    } else if (obj->step != 0) {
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
        if (obj->solid_touch == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = Effect_alloc();
        if (effect != NULL) {
            Effect_blast_fill(obj, effect);
        }
        obj->flags = 0;
        Shot_free((s32)obj);
        return;
    }
    obj->solid_touch = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (Shot06_map_step(obj)) {
        obj->routine = 3;
        obj->rest_time = 0;
    }
    if (obj->flight_time >= 0x96) {
        obj->routine = 3;
        obj->rest_time = 0;
    } else {
        obj->flight_time++;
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
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        Effect_blast_fill(obj, work);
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
        Effect_blast_fill(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* Mode 3, lying after the flight. A hit with bit 0x20000000 sends it flying again along the
   player's heading (mode 1); certain other hit bits burst it. It flashes for 30 frames (every
   other frame for the first 15, then every frame) and then bursts. */
void Shot06_lie(ThrownObject *obj) {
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
        obj->step = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->step != 0) {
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
            obj->u = Shot06_alt_uv_tbl[obj->frame].u;
            obj->v = Shot06_alt_uv_tbl[obj->frame].v;
        } else {
            obj->u = Shot06_uv_tbl[obj->frame].u;
            obj->v = Shot06_uv_tbl[obj->frame].v;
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
    timer = obj->rest_time;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->rest_time++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

#include "stage_effect_vec.h"
/* Mode 4: copies the current position over the previous ones and rebuilds the picture, and
   marks it visible. It does not move or change mode here. Shot06_init ends in this mode when
   the object is at rest at once; whether anything else sets it is unknown. */
void Shot06_mode4(SHOT06_WORK *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    actor->sprite_texture = 0x3D48000E;
    actor->sprite_color = 0x2C808080;
    actor->solid_touch = 0;
    actor->unk_76 = 0;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    pos = (EffectVecS *) (&actor->x);
    old = (EffectVecS *) (&actor->sprite_x);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *)&actor->prev_x_fixed = *(EffectVecL *)&actor->x_fixed;
    *(EffectVecS *)&actor->prev_x = *(EffectVecS *)&actor->x;
    if (actor->variant & 0x80) {
        actor->sprite_u = Shot06_alt_uv_tbl[actor->picture_no].u;
        actor->sprite_v = Shot06_alt_uv_tbl[actor->picture_no].v;
    } else {
        actor->sprite_u = Shot06_uv_tbl[actor->picture_no].u;
        actor->sprite_v = Shot06_uv_tbl[actor->picture_no].v;
    }
    actor->sprite_size = 0x20;
    actor->flags |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Vec_map_reflect(void *, s32);
void Effect19_fill(EFFECT19_WORK *, void *);

/* Checks a thrown shot against the map and handles what it touched. On the floor
   it bounces at five eighths of its vertical speed and half its ground speed; a
   slow one stops, and only then is 1 returned. Each touch makes a sound and a
   small effect, and the speed is turned back from the sides that were hit. In
   stage 0x0B, touching the floor at height -1 removes it with effect kind 0x19. */
s16 Shot06_map_step(ThrownObject *object) {
    s16 landed = 0;
    s32 touched = Obj_map_collide((void *)object);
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
        Vec_map_reflect(&object->speedX, touched);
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
void Effect_blast_fill(ThrownObject *object, void *request) {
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
void Effect19_fill(EFFECT19_WORK *object, void *request) {
    EFFECT19_WORK *req = (u8 *)request;

    req->flags = 1;
    req->kind = 0x19;
    req->variant = 0;
    *(DropPos *)&req->spawn_pos[0] = *(DropPos *)&object->sprite_texture;
}

/* Entry: runs the mode routine. */
void Shot09_main(SHOT_WORK *obj) {
    Shot09_mode_tbl[obj->mode](obj);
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
void Shot09_init(SHOT09_WORK *shot) {
    u8 *player = Player_work;

    shot->sprite_texture = 0x3D08000E;
    shot->sprite_color = 0x2C808080;
    shot->examine_box = 0;
    shot->body_box = 0;
    shot->flags |= 0x22;
    shot->sprite_x = shot->x = shot->x_fixed >> 16;
    shot->sprite_y = shot->y = shot->y_fixed >> 16;
    shot->sprite_z = shot->z = shot->z_fixed >> 16;
    *(Words4_80113A3C *)&shot->prev_x_fixed = *(Words4_80113A3C *)&shot->x_fixed;
    *(Bytes8_80113A3C *)&shot->prev_x = *(Bytes8_80113A3C *)&shot->x;
    shot->sprite_u = 0xE0;
    shot->sprite_v = 0x20;
    shot->sprite_size = 0x20;
    shot->attack_value = 0x14;
    *(s16 *)&shot->spin = 0;
    switch (shot->variant) {
    case 3:
        shot->sprite_size = 0x30;
        shot->sprite_color = 0x2C8080FF;
        shot->attack_value = 0x28;
    case 0:
        shot->mode = 1;
        shot->act = 0;
        shot->step = 0;
        shot->life_timer = 0x78;
        shot->xE = 0;
        shot->speed_x = (u32)(-rsin(shot->aim_heading) * 9) >> 10;
        shot->speed_y = (((PLAYER_WORK *)player)->part_pos[8].y /* y of the player's hit point */ - shot->y) / ((Obj_distance(shot, player) + 0x24) / 36);
        shot->speed_z = (u32)(-rcos(shot->aim_heading) * 9) >> 10;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        break;
    case 1:
        shot->mode = 2;
        shot->life_timer = 0x3C;
        shot->act = 0;
        shot->step = 0;
        shot->xE = 0;
        shot->speed_x = 0x200;
        shot->speed_y = 0;
        shot->speed_z = 0;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        shot->pitch = 0;
        shot->roll = 0;
        shot->heading = (u16)shot->aim_heading;
        break;
    case 2:
        shot->mode = 3;
        shot->life_timer = 0x3C;
        shot->act = 0;
        shot->step = 0;
        shot->xE = 0;
        shot->speed_y = 0;
        shot->speed_z = 0;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        shot->pitch = 0;
        shot->roll = 0;
        shot->speed_x = shot->script_speed << 4;
        shot->heading = (u16)shot->aim_heading;
        break;
    }
    if (Obj_map_hit_check(shot)) {
        Shot_free(shot);
    }
    shot->hit_word = 0;
    Sound_call2(0x1AF, &shot->x);
}

extern u8 Shot09_frame_uv_tbl[];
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
        shot->frameU = ((u8 *)&Shot09_frame_uv_tbl)[shot->stage];
        shot->frameV = ((u8 *)&Shot09_frame_uv_tbl)[shot->stage + 1];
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
    if (((s32 (*)(void *))Obj_map_hit_check)(shot) != 0 || (shot->hit & 0x2000000)) {
        shot->state = 4;
        shot->frameU = 0;
        shot->frameV = 0x40;
    } else if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &shot->pos, shot->size + 0x10, 0, 0xA000, shot->slot, &shot->hit, shot->team | 0x08000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 Shot09_frame_uv_tbl[];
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
        shot->u = Shot09_frame_uv_tbl[shot->frame];
        shot->v = Shot09_frame_uv_tbl[shot->frame + 1];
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
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 Shot09_frame_uv_tbl[];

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
        shot->u = Shot09_frame_uv_tbl[shot->frame];
        shot->v = Shot09_frame_uv_tbl[shot->frame + 1];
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
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

/* Gives the shot slot back. */
void Shot09_mode4(void) {
    ((void (*)())Shot_free)();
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

s32 Shot_hit_check(void *, s32);
s32 Shot2E_hit_add(void *);
void Shot2E_effect_spawn(void *arg, s32 variant);

/* Mode 1: frees the shot with an effect on a hit or a touch with a solid object. Else counts down the
 * life at 0xB (freed without effect at 0), moves and adds its attack. Variant bit 0x40 means it is
 * from the shot pool and not the player's. */
void Shot2E_play(SHOT2E_WORK *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || shot->solid_hit != 0) {
        if (shot->variant & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    *(ActorFixed *)&shot->prev_x_fixed = *(ActorFixed *)&shot->x_fixed;
    *(ActorVector *)&shot->prev_x = *(ActorVector *)&shot->x;
    life = shot->range_timer;
    shot->range_timer = life + 0xFF;
    if (life != 0) {
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        shot->draw_x = shot->x = ((u16 *)&shot->x_fixed)[1];
        shot->draw_y = shot->y = ((u16 *)&shot->y_fixed)[1];
        shot->draw_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    } else {
        if (shot->variant & 0x40) {
            Shot_free((void *)shot);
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

/* Adds the shot's attack capsule, from its position to the point one frame's move ahead. The
   attack is weapon 2's, or 0x1000 while the player's byte 0x171 is 0; variant bit 0x40 gives
   0x8000005 instead. */
s32 Shot2E_hit_add(void *arg) {
    Vec_80126F10 ahead;
    s32 attack = Weapon_attack_get(Player_work, 2);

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
void Shot2E_effect_spawn(void *arg, s32 variant) {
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
void Effect00_piece_mode2(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void Effect00_piece_run(EFFECT_WORK *obj) {
    Effect00_piece_mode_tbl[obj->mode](obj);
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
                Effect00_piece_run(part);
            }
            work->pending_runs = 0;
            work->spawn_count = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void Effect00_emitter_run(EFFECT00_WORK *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(EFFECT_WORK *effect) {
    if (effect->variant == 1) {
        Effect00_piece_run(effect);
    } else if (effect->mode != 2) {
        Effect00_emitter_run(effect);
    } else {
        Effect_free(effect);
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

/* Entry: runs the mode routine. */
void Effect0F_main(EFFECT_WORK *obj) {
    Effect0F_mode_tbl[obj->mode](obj);
}

RODATA_FILE(02);
#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->phase.bytes.life_timer == 0) {
        Effect_free(effect);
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

/* Mode 3: each frame shrinks by 8 and takes the value at +0x26 off the colour; freed when the size is 0 or less. */
void Effect0F_shrink(StageEffect *effect) {
    s16 size = effect->size;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->size = size - 8;
        effect->sprite_color -= effect->color_step;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->act == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFF5F5F6;
        effect->size += effect->xC;
        effect->act--;
    }
}

/* Runs the routine for the variant byte. */
void Eve_work0D_main(EVE_OBJ_WORK *obj) {
    Eve_work0D_variant_tbl[obj->variant](obj);
}

RODATA_FILE(03);
extern s16 Screen_fade_state;
extern u8 Sound_fade_bits;
s32 Sce_flag_test(s32);
void Close_EVE_WORK();
void MojiTaskKill();
void Sound_call();
void Screen_fade_start();
void Sound_fade_request();

/* Event work 0x0D, variant 0: when the player is left of x -0x900, holds them and sets flag 0x26, on which
   the area's routine starts a scene; waits for flag 0x604, which the big actor's death sets; then closes the
   message, fades the screen with sound 0xA1 every fifth frame for 46 frames, sets flag 0x10 (the area's next
   scene) and closes itself. */
void Eve_work0D_flag_wait(EVE_WORK0D_OBJ_WORK *event) {
    PLAYER_WORK *player = Player_work;

    switch (event->mode) {
    case 0:
        event->timer = 0;
        event->mode++;
        break;
    case 1:
        if (player->x < -0x900) {
            if (Pl_invincible_on()) {
                player->control |= 0x40;
                Sound_fade_request(0x10);
                Sce_flag_on(0x26);
                event->mode++;
            } else {
                Close_EVE_WORK(event);
            }
        }
        break;
    case 2:
        if (Sce_flag_test(0x604)) {
            player->control |= 0x40;
            MojiTaskKill();
            event->mode++;
        }
        break;
    case 3:
        Screen_fade_start(0xE);
        Sound_fade_request(0x10);
        event->mode++;
    case 4:
        if (event->timer % 5 == 0) {
            Sound_call(0xA1, 0, 0);
        }
        if (++event->timer == 0x2E) {
            event->mode++;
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

/* Event work 0x0D, variant 1: when the player has come to x -0x7CF or beyond, takes control,
   shows message 11, fades out and asks for the change to stage 7, area 5. */
void Eve_work0D_area_leave(EVE_OBJ_WORK *arg) {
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
    s32 Pl_control_take_try();
    void Pl_control_return();
    EVE_OBJ_WORK *work = arg;
    Player_801143F8 *player = (Player_801143F8 *)Player_work;

    switch (work->mode) {
    case 0:
        if (player->x < -0x7CF) {
            break;
        }
        if (Pl_invincible_on()) {
            player->hold |= 0x40;
            work->mode++;
        } else {
            Close_EVE_WORK(work);
        }
        break;
    case 1:
        if (Pl_control_take_try(player)) {
            player->mode = 3;
            player->step = 0;
            work->mode++;
        }
        break;
    case 2:
        MojiTaskExec2(0, 0xB);
        work->mode++;
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Screen_fade_start(0xA);
            work->mode++;
        }
        break;
    case 4:
        if (Screen_fade_state == 0) {
            work->mode++;
        }
        break;
    case 5:
        Pl_control_return(player);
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
extern Scale_80114580 Small_obj12_scale;
void ScaleMatrix(void *, Scale_80114580 *);

/* Small object 0x12: takes its model from the second list on the first frame, rebuilds a 1/8
   scale matrix every frame and, for variant 0, queues a shadow under it. */
void Small_obj12_main(SMALL_OBJ12_WORK *obj) {
    Scale_80114580 scale;

    scale = Small_obj12_scale;
    if (obj->mode == 0) {
        obj->flags |= 6;
        Obj_model_set_extra(obj, &obj->variant);
        obj->color = 0x808080;
        obj->mode++;
    }
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    ScaleMatrix(obj->rotation, &scale);
    if (obj->variant == 0) {
        Shadow_queue_pos(&obj->x, 0x140, 0x200, 0);
    }
}

