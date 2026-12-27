#include "common.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011DD64[])(u8 *);
extern void (*D_8011E060[])(u8 *);
extern void (*Actor3D_mode_tbl[])(u8 *);
extern void (*D_8011E0D8[])(u8 *);
extern void (*D_8011E134[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Shot13_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*D_8011E3AC[])(u8 *);
extern void (*Eve_work02_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
}

#include "stage_area_page_80100398.h"
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern u8 Player_work[];
s32 Sce_flag_test(M2C_UNK);
void func_801005F4(void);
extern AreaPage80100398 Map_area_grids[];
extern s8 Area_change_pos_from_list;
extern u8 D_8011D4B2;
extern u8 D_8011D542;
extern u8 D_8011D67B;
extern s32 D_8011BBB4[];
extern s32 D_8011D488[];
extern s32 D_8011DAAC[];
extern u8 D_8011DAD0[][40];
extern u8 D_8011DC38[][8];
extern s32 D_8011DC90[];
void Obj_list_create(s32, s32);
void Area_look_load(u8 *, u8 *);
void func_8005DC10(s32);

/* Loads the picture, palette and tables for the current area. */
typedef struct { u8 u0, v0, u1, v1; s16 w, h; s32 data, clut; } Scratch80100398;
#define SP ((Scratch80100398 *)0x1F800040)
void Stage_area_enter(void) {
    u8 *player;
    AreaByte80100398 *area;
    u8 w, h, x, y;

    SP->w = w = Map_area_grids[Game_area_no].w;
    SP->h = h = Map_area_grids[Game_area_no].h;
    SP->u0 = x = Map_area_grids[Game_area_no].x;
    y = Map_area_grids[Game_area_no].y;
    SP->u1 = w + x;
    SP->v0 = y;
    SP->v1 = h + y;
    SP->data = Map_area_grids[Game_area_no].data;
    SP->clut = 0x8015C000;
    player = Player_work;
    switch (Game_area_no) {
    case 0:
        if (Game_story_phase >= 7) {
            D_8011D4B2 = 0x1B;
        } else {
            D_8011D4B2 = 3;
        }
        break;
    case 1:
        if (Game_story_phase >= 7) {
            D_8011D542 = 0x1B;
        } else {
            D_8011D542 = 3;
        }
        break;
    case 2:
        if (Sce_flag_test(6) != 0 && Sce_flag_test(0x2C) == 0) {
            D_8011D67B = 1;
        } else {
            D_8011D67B = 0;
        }
        break;
    }
    area = (AreaByte80100398 *)&Game_area_no;
    player[0x44E] = 1;
    *(s32 *)0x1F800050 = D_8011DAAC[area->number];
    Obj_list_create(D_8011D488[area->number], Area_change_pos_from_list);
    Area_look_load(D_8011DC38[D_8011DC90[area->number]], D_8011DAD0[area->number]);
    func_8005DC10(D_8011BBB4[area->number]);
    func_801005F4();
}
#undef SP

M2C_UNK Sce_flag_on(M2C_UNK);
extern s32 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801005F4(void) {
    Sce_flag_on(0x16);
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_8011DD20[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_8011DD20[Game_story_phase][Game_area_no](&Sce_area_work);
}

extern s8 Scene_step;
void func_80100B20();
M2C_UNK Sce_event_start(M2C_UNK);

void func_80100670(u8 *actor) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
        return;
    }
    switch (actor[4]) {
    case 0:
        if (Sce_flag_test(0xC) != 0) {
            actor[4] = 0xFF;
        } else {
            func_80100B20(0);
            actor[4] = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x60C) != 0) {
            Sce_event_start(0x17);
            Scene_step = 0;
            actor[4] = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010071C(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

void Scene17_main(u8 *work) {
    D_8011DD64[work[0x4]](work);
}

#include "stage_event_skip_80100788.h"

/* Runs the scripted meeting: places the player, turns them toward the other actor, and ends early when skipped. */
void func_80100788(void *arg0) {
    extern s8 Camera_mode;
    extern void *Sce_camera_script;
    extern EventStep_80100788 D_8011DD7C[];
    extern u8 D_8011DD8C[];
    extern u8 *D_8011EA60[];
    extern s32 func_80042238();
    extern s32 Sce_skip_check();
    extern s32 Vec_turn_step();
    extern void Sce_cue_reset();
    extern void Sce_camera_start();
    extern void Vec_fixed_to_short();
    extern void func_80042314();
    extern void func_80063BA8();
    extern void func_80100BF0();
    extern void Sound_effect_off_all();
    extern void Cd_xa_control();
    extern void Obj_work_flag_change();
    extern void MojiTaskKill();
    EventTask_80100788 *task = arg0;
    EventPlayer_80100788 *player = (EventPlayer_80100788 *)Player_work;
    EventActor_80100788 *other = *(EventActor_80100788 **)&D_8011EA60;

    switch (task->step) {
    case 0:
        if (func_80042238(player)) {
            Sce_cue_reset();
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = D_8011DD8C;
            task->script = D_8011DD7C;
            player->routine = 3;
            player->stage = 1;
            player->place[0] = 0x58620000;
            player->place[1] = 0xFDBF0000;
            player->place[2] = 0x1D8B0000;
            player->status |= 0x10;
            Vec_fixed_to_short(player->place, player->cell);
            player->rotY = 0xDD4;
            player->rotX = 0;
            player->rotZ = 0;
            player->motion = 0x30;
            task->timer = 0x1E;
            task->step++;
            Obj_work_flag_change(0x3FE, 5);
            other->flags |= 3;
            other->state |= 3;
        }
        break;
    case 1:
        if (--task->timer == 0) {
            task->timer = 0x24;
            task->step++;
            other->routine = 1;
            other->phase = 0;
        }
        break;
    case 2:
        if (Sce_flag_test(0x60D)) {
            if (task->timer == 0x24) {
                player->motion = 0xD;
            }
            if (task->timer != 0 && --task->timer != 0) {
                player->rotY = (player->rotY + Vec_turn_step(player->pos, other->pos, player->rotY, 0x20)) & 0xFFF;
            } else {
                player->motion = 0x30;
                task->step++;
            }
        }
    case 3:
        if (Sce_flag_test(0xC)) {
            func_80042314(player);
            task->active = 0;
            Camera_mode = 1;
            Obj_work_flag_change(0x3FE, 0xA);
            other->flags |= 3;
            other->state |= 3;
        }
        break;
    }
    if (task->step != 0 && task->step < 3) {
        if (task->script->kind != 0xFF) {
            task->script->run(task);
        }
    }
    if (task->step != 0 && task->step < 3) {
        if (Sce_skip_check()) {
            func_80100BF0();
            MojiTaskKill();
            func_80063BA8();
            Cd_xa_control(0, 1, 0);
            Sound_effect_off_all();
            task->step = 3;
            Sce_flag_on(0xC);
            player->place[0] = 0x58620000;
            player->place[1] = 0xFDBF0000;
            player->place[2] = 0x1D8B0000;
            Vec_fixed_to_short(player->place, player->cell);
            player->rotY = 0x961;
            player->rotX = 0;
            player->rotZ = 0;
            player->motion = 0x30;
        }
    }
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AF8(void) {
    Sce_camera_move();
    Sce_cue_update();
}

extern u32 D_8011DD60;
extern u8 *D_8011EA60[];
extern u8 *Scene_actors[];
typedef struct { u8 id; u8 pad1[0x13]; } Entry_80100B20;
extern Entry_80100B20 D_8011DD68[];
void Sce_actor_spawn(void *);
// Loads the model of the first set and marks its slot.
void func_80100B20(set)
    s8 set;
{
    s16 i;
    s32 id;
    u8 *model;

    D_8011DD60 = 0;
    if (set == 0) {
        for (i = 0; i < 1; i++) {
            id = D_8011DD68[i].id;
            Sce_actor_spawn(&D_8011DD68[i]);
            model = D_8011EA60[id] = Scene_actors[id];
            model[6] &= 0xDF;
            D_8011DD60 |= 0x80000000 >> id;
        }
    }
}

extern u32 D_8011DD60;
extern u8 *D_8011EA60[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80100BF0(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8011DD60 != 0; i++) {
        if (D_8011DD60 & (0x80000000 >> i)) {
            obj = D_8011EA60[i];
            kind = Obj_class_from_id(obj[1]);
            switch (kind) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            D_8011DD60 &= ~(0x80000000 >> i);
        }
    }
}

/* Fires a pending actor event once and clears its slot bit. */
M2C_UNK func_80100D14(slot)
    s8 slot;
{
    u8 *actor;
    s32 kind;

    if (D_8011DD60 & (0x80000000U >> slot)) {
        actor = D_8011EA60[slot];
        kind = Obj_class_from_id(actor[1]);
        if (kind == 0x20 || kind == 0x60) {
            actor[8] = 2;
            (*(void (****)(u8 *))0x1F800058)[actor[2]][actor[4]](actor);
        }
        D_8011DD60 &= ~(0x80000000U >> slot);
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Obj_model_build_yaw();
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
s32 rand(void);
extern s32 D_8011E930[];
extern s32 D_8011E938[];
s32 Obj_anim_set_pose();
s32 Obj_anim_step_pose();

typedef struct { s16 x, y, z, pad; } Vec16_80100DF4;
typedef struct { s32 x, y, z, pad; } Vec32_80100DF4;

typedef struct {
    u8 pad0[0x1C];
    u16 x, y, z;
} Part_80100DF4;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u16 color;
    u8 padA[2];
    Vec16_80100DF4 spot;
    s32 shade;
    u8 pad18[0x3C - 0x18];
    u16 turn;
    u8 pad3E[0x44 - 0x3E];
    Part_80100DF4 *parts[2];
    s32 index;
} Work_80100DF4;

typedef struct {
    u8 flags;
    u8 layer;
    u8 pad2[6];
    u8 routine;
    u8 pad9[0x14 - 9];
    Vec16_80100DF4 pos;
    Vec32_80100DF4 fixed;
    Vec16_80100DF4 prevPos;
    Vec32_80100DF4 prevFixed;
    u8 pad44[0x10];
    Vec16_80100DF4 rot;
    Vec16_80100DF4 prevRot;
    u16 savedAngle;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec16_80100DF4 center;
    u8 pad188[8];
    Vec16_80100DF4 joint;
    u8 pad198[0x328 - 0x198];
    Work_80100DF4 work;
} Actor_80100DF4;

#define actor ((Actor_80100DF4 *)arg)
/* Per-frame update: remembers the last position and turn, runs the actor's
   current routine, animates and draws it, then places its two attached parts
   beside the joint and draws the shadow. */
void Actor02_main(void *arg) {
    extern void (*Actor02_mode_tbl[])();
    extern s16 D_8011DE2C[];
    Work_80100DF4 *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->tint = 0x4210;
    actor->work.random = ((s32 (*)(void))rand)();
    Actor02_mode_tbl[actor->routine](actor);
    work = &actor->work;
    if (actor->prevAction != actor->action) {
        ((s32 (*)(void *, s32, s32))Obj_anim_set_pose)(actor, actor->action, 0);
    } else {
        ((s32 (*)(void *))Obj_anim_step_pose)(actor);
    }
    *(u16 *)0x1F80013A = work->turn;
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    work->index = 0;
    do {
        *(Vec16_80100DF4 *)&D_8011E930 = actor->pos;
        *(Vec32_80100DF4 *)&D_8011E938 = actor->fixed;
        actor->savedAngle = actor->rot.y;
        actor->pos = actor->joint;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->rot.y = (work->turn + actor->rot.y) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, -0x200, D_8011DE2C[work->index]);
        work->parts[work->index]->x = actor->pos.x;
        work->parts[work->index]->y = actor->pos.y;
        work->parts[work->index]->z = actor->pos.z;
        actor->pos = *(Vec16_80100DF4 *)&D_8011E930;
        actor->fixed = *(Vec32_80100DF4 *)&D_8011E938;
        actor->rot.y = actor->savedAngle;
    } while (++work->index < 2);
    if ((actor->flags & 2) && (work->flags & 4)) {
        work->spot = actor->center;
        work->spot.y += 0x1E;
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &work->spot, 0x50, 0, 0x8000, actor->layer, &work->shade, work->color | 0x4880000, 0x800000, 0);
    }
    work->shade = 0;
}
#undef actor

u8 *Obj_work_get(s32);
void Sight_probe_init(u8 *, s32, s32);
void Obj_model_set(u8 *, s32);
extern u8 **Actor_param_tbl;
extern u8 D_8011DE20[];

/* Initialises the actor, its script cursor and its three message chains. */
void Actor02_init(u8 *actor) {
    u8 value;
    u8 index;
    u8 **table;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    index = actor[2];
    *(s16 *)(actor + 0x328) = 0x26;
    *(s32 *)(actor + 0x32C) = 0;
    *(s32 *)(actor + 0x330) = 0;
    table = Actor_param_tbl;
    *(s32 *)(actor + 0x33C) = 0;
    *(s32 *)(actor + 0x340) = 0;
    Sight_probe_init(actor + 0x34C, table[index][0xF], -0x60);
    *(s16 *)(actor + 0x35C) = 0;
    *(s16 *)(actor + 0x35E) = 0;
    *(s16 *)(actor + 0x364) = 0;
    *(s16 *)(actor + 0x360) = 4;
    *(u8 **)(actor + 0x368) = Obj_work_get(*(s8 *)(actor + 0xD));
    *(u8 **)(actor + 0x36C) = Obj_work_get(*(s8 *)(*(u8 **)(actor + 0x368) + 0xD));
    *(u8 **)(actor + 0x370) = Obj_work_get(*(s8 *)(*(u8 **)(actor + 0x368) + 0xE));
    value = Actor_param_tbl[actor[2]][8];
    *(u8 **)(actor + 0x78) = D_8011DE20;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s16 *)(actor + 0x6E) = value << 4;
    *(s16 *)(actor + 0xB0) = value << 4;
    *(s16 *)(actor + 0xB2) = value << 4;
    Obj_anim_set(actor, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x4210;
}

extern M2C_UNK Player_pos;
M2C_UNK Sound_call2();
TrailEffect * Effect_alloc();
M2C_UNK Actor_free();
void Effect_free(void *work);
s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
void func_80047228(void *, void *, s32);
s32 func_801031E8(u8 *actor);
s32 Sight_probe_check_heading();

typedef struct {
    s16 x, y, z, w;
} Vec_801012B4;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[0xB];
    u8 flags;
    u8 pad10[0x28];
    Vec_801012B4 pos;
} Object_801012B4;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x24 - 0xC];
    u8 sight[0x10];
    s16 wait;
    s16 total;
    s16 fuse;
    u8 pad3A[2];
    u16 turn;
    u8 pad3E[2];
    Object_801012B4 *base;
    void *partA;
    void *partB;
    u8 pad4C[4];
    Object_801012B4 *effect;
} Work_801012B4;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[8];
    Vec_801012B4 pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnStep;
    u8 pad66[0x180 - 0x66];
    Vec_801012B4 centre;
    u8 pad188[0x328 - 0x188];
    Work_801012B4 work;
} Actor_801012B4;

/* Update a turret: look for the player, turn its head, run its routine, choose the next one and blow up when its fuse ends. */
void Actor02_play(Actor_801012B4 *actor) {
    extern void (*Actor02_act_tbl[])();
    Work_801012B4 *work = &actor->work;
    s16 turn;

    if (((s32 (*)(void *, void *, s32))Sight_probe_check_heading)(work->sight, actor, (actor->angle + work->turn) & 0xFFF) != 0) {
        work->flags |= 0x100;
    } else {
        work->flags &= ~0x100;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))func_801031E8)(actor);
    }
    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, (actor->angle + work->turn) & 0xFFF, 0x40);
    actor->turnStep = turn;
    if (((work->turn + turn + 0x500) & 0xFFF) < 0xA00) {
        work->turn += turn;
    }
    Actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 6:
            actor->routine = 8;
            break;
        case 7:
            actor->routine = 9;
            break;
        case 4:
            actor->routine = 1;
            break;
        case 12:
            actor->routine = 3;
            break;
        case 0:
        case 3:
        case 11:
        case 13:
            if (work->flags & 0x100) {
                actor->routine = 4;
            } else {
                actor->routine = 0;
            }
            break;
        case 8:
        case 9:
            actor->routine = 4;
            break;
        default:
            actor->routine = 0;
            break;
        }
        actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (work->total != 0) {
        work->total--;
    }
    if ((work->flags & 0x800) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *))Effect_free)(work->partA);
        ((void (*)(void *))Effect_free)(work->partB);
        work->base->flags |= 2;
        ((void (*)(void *, void *, s32))func_80047228)(actor, &actor->centre, 0);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80101580;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_80101580 pos;
} Effect_80101580;

typedef struct {
    u8 pad0[0xF];
    u8 flags;
} Target_80101580;

typedef struct {
    u16 flags;
    u8 spin, pad3;
    u8 pad4[6];
    s16 wait;
    u8 padC[0x2A];
    s16 fuse;
    u8 pad38[4];
    u16 turn;
    u8 pad3E[2];
    Target_80101580 *target;
    void *parts[2];
    u8 pad4C[4];
    Effect_80101580 *effect;
} Work_80101580;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_80101580 pos;
    u8 pad1C[0x180 - 0x1C];
    Vec16_80101580 centre;
    u8 pad188[0x328 - 0x188];
    Work_80101580 work;
} Actor_80101580;

/* Runs the actor's current routine and picks the next one when it ends. When
   the death fuse runs out, it blows up the actor and removes its parts. */
void Actor02_mode4(Actor_80101580 *actor) {
    extern void (*Actor02_act_tbl[])();
    Work_80101580 *work = &actor->work;

    if (work->flags & 2) {
        ((s32 (*)())func_801031E8)();
    }
    work->turn = (work->turn - 0x80 - work->spin) & 0xFFF;
    Actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 6:
            actor->routine = 8;
            break;
        case 7:
            actor->routine = 9;
            break;
        default:
            actor->routine = 2;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if ((work->flags & 0x800) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *))Effect_free)(work->parts[0]);
        ((void (*)(void *))Effect_free)(work->parts[1]);
        work->target->flags |= 2;
        ((void (*)(void *, void *, s32))func_80047228)(actor, &actor->centre, 1);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
    }
}

M2C_UNK Actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor02_free(void *arg0) {
    Actor_free();
    Effect_free(M2C_FIELD(arg0, void **, 0x36C));
    Effect_free(M2C_FIELD(arg0, void **, 0x370));
}

/* Holds still for thirty frames, then raises the done flag. */
void Actor02_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32c) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

s32 func_80048E6C(u8 *);
M2C_UNK Sound_call2();
M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
s8 *Shot_alloc();
s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 func_8004B414();
s32 func_80103170();

typedef struct { s16 x, y, z, pad; } Vec16_801017F0;
typedef struct { s32 x, y, z, pad; } Fine_801017F0;

typedef struct {
    u8 active;
    u8 pad1;
    u8 kind, variant;
    u8 pad4[5];
    u8 state;
    u8 padA[5];
    u8 events;
    u8 pad10[4];
    Vec16_801017F0 pos;
    Fine_801017F0 fine;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0xC];
    s16 turn;
} Body_801017F0;

typedef struct {
    u16 flags, seed;
    u8 pad4[4];
    s16 pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x1C];
    s16 shotWait, rushWait;
    u8 pad38[4];
    u16 aim;
    u8 pad3E[2];
    Body_801017F0 *parts[3];
    u8 pad4C[8];
    Body_801017F0 *shot;
    Body_801017F0 *target;
    s32 touch;
} Work_801017F0;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage, step, count;
    u8 padC[8];
    Vec16_801017F0 pos;
    Fine_801017F0 fine;
    Vec16_801017F0 oldPos;
    Fine_801017F0 oldFine;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turn;
    u8 pad66[0x1A];
    u32 distance;
    u8 pad84[0x20];
    u8 height;
    u8 padA5;
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_801017F0 work;
} Actor_801017F0;

/* Walks toward the player. Turns back at a ledge or a wall, moves on to an
   attack when the player is close or in front, and the second kind fires a
   shot when the player is in its line of fire. */
void Actor02_act1(void *arg) {
    Actor_801017F0 *actor = arg;
    Work_801017F0 *work = &actor->work;
    s32 y;

    work->target = (Body_801017F0 *)&Player_work;
    if (work->hit & 0x2000000) {
        work->pause = 0;
    }
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 1;
        work->pause = 0;
        work->rushWait = (work->seed & 0x1F) + 0x10;
        if (actor->kind == 0) {
            work->shotWait = 0x12C;
        }
    case 1:
        if (actor->frame == 2) {
            ((void (*)(s32, void *))Sound_call2)(0xB6, &actor->pos);
        }
        actor->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &work->target->pos, actor->angle, 0x10);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x100, 0, 0);
        work->touch = ((s32 (*)(void *))func_8004B414)(actor);
        y = ((s32 (*)(void *))func_80048E6C)(actor);
        actor->pos.y = y;
        actor->fine.y = y << 16;
        if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
            actor->stage = 0xA;
            *(s16 *)&actor->step = 0;
            actor->pos.y = actor->oldPos.y;
            actor->fine.y = actor->oldFine.y;
            break;
        }
        if (work->touch & 0xF00) {
            actor->pos = actor->oldPos;
            actor->fine = actor->oldFine;
            actor->stage = 0xB;
            *(s16 *)&actor->step = 0;
            break;
        }
        if (actor->kind == 0 && work->shotWait == 0) {
            actor->stage = 4;
            *(s16 *)&actor->step = 0;
            break;
        }
        if (actor->distance <= 0x1FFFF) {
            actor->stage = 0xC;
            *(s16 *)&actor->step = 0;
            if (actor->height < 0xF) {
                work->flags |= 8;
            } else {
                work->flags &= ~8;
            }
            break;
        }
        if (actor->kind == 0 && work->rushWait == 0
            && ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fine, actor->angle, 0x100, &work->target->fine, work->target->angle, 0x100)) {
            switch (((s32 (*)(void *))func_80103170)(actor)) {
            case 0:
                work->flags |= 0x40;
            case 1:
                actor->stage = 0xC;
                *(s16 *)&actor->step = 0;
                work->flags |= 0x200;
                if (actor->height < 0xF) {
                    work->flags |= 8;
                } else {
                    work->flags &= ~8;
                }
                break;
            }
        }
        if (actor->kind == 1 && work->shotWait == 0
            && ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fine, (actor->angle + work->aim) & 0xFFF, 0x18, &work->target->fine, work->target->angle, 0x300)) {
            work->shot = ((Body_801017F0 *(*)(void))Shot_alloc)();
            if (work->shot != NULL) {
                work->shot->active = 1;
                work->shot->kind = 9;
                work->shot->variant = 0;
                work->shot->pos = actor->pos;
                work->shot->fine = actor->fine;
                ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->shot->pos, &work->shot->fine, (actor->angle + work->aim) & 0xFFF, 0x6E0, -0xD00, 0);
                work->shot->turn = actor->angle;
                work->shotWait = 0x3C;
                work->parts[0]->events |= 1;
                work->parts[1]->state = 0;
                work->parts[2]->state = 0;
            }
        }
        break;
    }
}

#include "stage_effect_vec.h"
extern u8 Player_work[];
#define HEIGHT_GAP(x) ((x) < 0 ? -(x) : (x))
/* Charges at the player while staying on level ground. */
void Actor02_act3(u8 *actor) {
    u8 *state = actor + 0x328;
    s16 height;

    *(u8 **)(actor + 0x380) = Player_work;
    if (*(s32 *)(actor + 0x33C) & 0x2000000) {
        *(s16 *)(actor + 0x330) = 0;
    }
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x330) = Actor_param_tbl[actor[2]][0xA];
    case 1:
        if (*(s8 *)(actor + 0xA6) == 2) {
            Sound_call2(0xB6, actor + 0x14);
        }
        if (!(*(u16 *)state & 0x100)) {
            *(u16 *)state |= 1;
            break;
        }
        Obj_move_by_heading(actor, 0x200, 0, 0);
        *(s32 *)(state + 0x5C) = func_8004B414((UpdateActor *)actor);
        height = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        if (HEIGHT_GAP(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            actor[9] = 0xA;
            *(s16 *)(actor + 0xA) = 0;
            *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
            *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
        } else if ((*(s32 *)(state + 0x5C) & 0xF00) || (*(s32 *)(state + 0x14) & 0x2000000)) {
            *(EffectVecS *)(actor + 0x14) = *(EffectVecS *)(actor + 0x2C);
            *(EffectVecL *)(actor + 0x1C) = *(EffectVecL *)(actor + 0x34);
            actor[9] = 0xB;
            *(s16 *)(actor + 0xA) = 0;
        } else if (*(u32 *)(actor + 0x80) > 0x480000) {
            u8 *target = *(u8 **)(state + 0x58);

            if (Vec_facing_away_check_fixed(target + 0x1C, *(s16 *)(target + 0x56), 0x800, actor + 0x1C,
                              *(s16 *)(actor + 0x56), 0x400)) {
                actor[9] = 0xD;
                *(s16 *)(actor + 0xA) = 0;
                if (*(s8 *)(actor + 0xA6) == 1) {
                    *(u16 *)state |= 8;
                } else {
                    *(u16 *)state &= 0xFFF7;
                }
            }
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor02_act2(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, s16 *, 0x330) = 0;
    }
}

s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);

/* Turns toward the player, then keeps turning while a timer runs down. */
void Actor02_act4(u8 *actor) {
    u8 *st = actor + 0x328;
    s32 speed;

    *(u8 **)(actor + 0x380) = Player_work;
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x66) = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, *(u8 **)(actor + 0x380) + 0x14, *(s16 *)(actor + 0x56), 0x800) >> 2;
        *(s16 *)(actor + 0x32C) = 4;
        *(s16 *)(actor + 0x330) = 0;
        (*(u8 **)(actor + 0x368))[0xF] |= 1;
        (*(u8 **)(actor + 0x36C))[9] = 0;
        (*(u8 **)(actor + 0x370))[9] = 0;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)st |= 1;
        }
        speed = *(s16 *)(actor + 0x66);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)(*(u8 **)(st + 0x58) + 0x14), *(s16 *)(actor + 0x56), speed < 0 ? -speed : speed)) & 0xFFF;
        break;
    }
}

/* Spins the actor and flags the state when the timer runs out. */
void Actor02_act5(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x32C) = 0x10;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x80) & 0xFFF;
        if ((s16)--state[2] <= 0) {
            state[0] |= 1;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x52];
    s32 hit;
} Work_80102050;
typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x39];
    s16 speedX, speedY;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_80102050 work;
} Actor_80102050;

/* Thrown back by a hit: flies off, lands, bounces once and lies still. The
   word returned by the move tells what was touched (0xF00 a wall, 0x1000 the
   ground). */
void Actor02_act6(void *arg) {
    Actor_80102050 *actor = arg;
    Work_80102050 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->anim = 0x20;
        work->count = 0;
        work->flags &= ~0x20;
        actor->angle &= 0xFFF;
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x460, 0, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        break;
    case 1:
        actor->stage = 2;
        actor->speedX = -0x190;
        actor->speedY = 0;
        work->timer = 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, -0x960, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        break;
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->speedY = 0x158;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY, 0);
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->anim = 0x21;
                actor->stage = 4;
                actor->speedX = -0xA0;
                actor->speedY = 0;
                work->timer = 6;
            }
        }
        break;
    case 4:
        if (work->timer != 0) {
            work->timer--;
        }
        actor->speedY = (3 - work->timer) << 4;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY * 0x10, 0);
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->stage = 5;
                work->timer = 0xA;
            }
        }
        break;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x52];
    s32 hit;
} Work_80102288;
typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x39];
    s16 speedX, speedY;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_80102288 work;
} Actor_80102288;

/* Thrown forward by a hit: flies off, lands, bounces once and lies still. The
   word returned by the move tells what was touched (0xF00 a wall, 0x1000 the
   ground). */
void Actor02_act7(void *arg) {
    Actor_80102288 *actor = arg;
    Work_80102288 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->anim = 0x1E;
        work->count = 0;
        work->flags &= ~0x20;
        actor->angle &= 0xFFF;
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x460, 0, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        break;
    case 1:
        actor->stage = 2;
        actor->speedX = 0x190;
        actor->speedY = 0;
        work->timer = 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, -0x960, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        break;
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->speedY = 0x158;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY, 0);
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->anim = 0x1F;
                actor->stage = 4;
                actor->speedX = 0xA0;
                actor->speedY = 0;
                work->timer = 6;
            }
        }
        break;
    case 4:
        if (work->timer != 0) {
            work->timer--;
        }
        actor->speedY = (3 - work->timer) << 4;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY * 0x10, 0);
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->stage = 5;
                work->timer = 0xA;
            }
        }
        break;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

/* Ends a leap: three short waits, then slides forward until the ground drops or rises too much. */
void Actor02_act8(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0x328;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x1C;
        *(s16 *)(work + 4) = 7;
        *(s16 *)(work + 8) = 0;
    case 1:
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA] = 2;
            *(s16 *)(work + 4) = 6;
        } else {
            break;
        }
    case 2:
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA] = 3;
            *(s16 *)(work + 4) = 0xA;
        } else {
            break;
        }
    case 3:
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA] = 4;
            *(s16 *)(work + 4) = 7;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xF0, 0, 0);
            ((s32 (*)(void *))func_8004B414)(actor);
            *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = ((s32 (*)(void *))func_80048E6C)(actor)) << 16;
            if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0
                    ? *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20
                    : *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20) {
                actor[9] = 0xA;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            }
            break;
        }
    case 4:
        if (--*(s16 *)(work + 4) < 0) {
            *(u16 *)work |= 0x21;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
} Work_8010265C;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC[8];
    s16 x;
    s16 y;
    s16 z, pad1A;
    s32 fixedX, fixedY, fixedZ, pad28;
    s16 prevX, prevY, prevZ, pad32;
    s32 prevFixedX, prevFixedY, prevFixedZ, pad40;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010265C work;
} Actor_8010265C;

#define ABS_8010265C(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces and puts it on the ground. If the
   ground changed height by more than 32 it goes back up and starts to fall. */
#define SLIDE_8010265C(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))func_8004B414)(actor); \
    actor->y = ((s32 (*)(void *))func_80048E6C)(actor); \
    actor->fixedY = actor->y << 16; \
    if (ABS_8010265C(actor->y - actor->prevY) > 0x20) { \
        actor->routine = 0xA; \
        *(s16 *)&actor->stage = 0; \
        actor->y = actor->prevY; \
        actor->fixedY = actor->prevFixedY; \
    }

/* A hop back: slides slowly for 13 frames, waits, then slides faster for
   five frames and ends the routine. */
void Actor02_act9(Actor_8010265C *actor) {
    Work_8010265C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x1D;
        work->timer = 0xD;
        work->pause = 0;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            work->timer = 3;
        } else {
            SLIDE_8010265C(actor, -0x50);
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 3;
        work->timer = 8;
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 4;
        work->timer = 4;
        break;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 0x21;
        }
        SLIDE_8010265C(actor, -0x80);
        break;
    }
}
#undef ABS_8010265C
#undef SLIDE_8010265C

typedef struct { s16 x, y, z, pad; } Vec16_80102844;

typedef struct {
    u8 pad0[0x14];
    Vec16_80102844 pos;
} Target_80102844;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x58 - 0xA];
    Target_80102844 *target;
} Work_80102844;

typedef struct {
    u8 pad0[0xA];
    u8 stage, step;
    u8 padC[8];
    Vec16_80102844 pos;
    u8 pad1C[0x46 - 0x1C];
    s16 rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x66 - 0x58];
    s16 turn;
    u8 pad68[0xAC - 0x68];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102844 work;
} Actor_80102844;

/* A leap: rises for ten frames, falls until it lands, then turns towards the
   player in three steps and ends the routine. */
void Actor02_act10(Actor_80102844 *actor) {
    Work_80102844 *work = &actor->work;

    work->target = (Target_80102844 *)&Player_work;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x11;
        work->timer = 0xA;
        work->pause = 0;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
        } else {
            actor->rise = 0xA - work->timer;
        }
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->rise << 7, 0);
        if (!(((s32 (*)(void *))func_8004B414)(actor) & 0x1000)) {
            break;
        }
        actor->stage = 3;
        actor->action = 0x12;
        work->timer = 3;
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 4;
        actor->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &actor->pos, &work->target->pos, actor->angle, 0x800) / 3;
        work->timer = 3;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &actor->pos, &work->target->pos, actor->angle,
            actor->turn < 0 ? -actor->turn : actor->turn)) & 0xFFF;
        break;
    }
}

#include "stage_work_1029f0.h"

/* Drifts the actor along the floor until time runs out or the floor drops. */
void Actor02_act11(u8 *actor) {
    Work1029F0 *work = (Work1029F0 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x13;
        *(s16 *)(actor + 0x32C) = 0xD;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        if ((s16)--work->timer < 0) {
            actor[0xA] = 2;
            actor[0xAC] = 0;
            work->timer = 6;
        } else {
            Obj_move_by_heading(actor, -0xF0, 0, 0);
            func_8004B414((UpdateActor *)actor);
            *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
            if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0
                    ? *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20
                    : *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20) {
                actor[9] = 0xA;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            }
            break;
        }
    case 2:
        if ((s16)--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct { s16 x, y, z, w; } Vec16_80102B4C;
typedef struct { s32 x, y, z, w; } Vec32_80102B4C;
typedef struct {
    u8 active;
    u8 pad1;
    u8 kind, mode;
    u8 pad4[5];
    u8 routine;
    u8 padA[5];
    u8 flags;
    u8 pad10[4];
    Vec16_80102B4C pos;
    Vec32_80102B4C pos32;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0xC];
    s16 heading;
} Part_80102B4C;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x32];
    u16 turn;
    u8 pad3E[2];
    Part_80102B4C *arm, *left, *right;
    u8 pad4C[8];
    Part_80102B4C *shot;
    Part_80102B4C *player;
} Work_80102B4C;
typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_80102B4C pos;
    Vec32_80102B4C pos32;
    Vec16_80102B4C oldPos;
    Vec32_80102B4C oldPos32;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0x54];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_80102B4C work;
} Actor_80102B4C;

/* A side jump: runs up, leaps to the side given by flag 8, throws its load at
   the player if the player is in range, lands and turns a quarter round. */
void Actor02_act12(void *arg) {
    Actor_80102B4C *actor = arg;
    Work_80102B4C *work = &actor->work;
    Part_80102B4C *shot;

    work->player = (Part_80102B4C *)&Player_work;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        if (work->flags & 8) {
            actor->anim = 0x18;
            actor->speedZ = -0x1C;
        } else {
            actor->anim = 0x14;
            actor->speedZ = 0x1C;
        }
        work->timer = 5;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->anim++;
            work->timer = 0xA;
            ((void (*)(s32, void *))Sound_call2)(0xB7, &actor->pos);
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x200, 0, 0);
            ((s32 (*)(void *))func_8004B414)(actor);
            actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
            actor->pos32.y = actor->pos.y << 16;
            if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20
                                                    : actor->oldPos.y - actor->pos.y > 0x20) {
                actor->routine = 0xA;
                *(s16 *)&actor->stage = 0;
                actor->pos.y = actor->oldPos.y;
                actor->pos32.y = actor->oldPos32.y;
            }
        }
        break;
    case 2:
        work->timer--;
        actor->speedY = (5 - work->timer) << 2;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speedY * 0x10, actor->speedZ * 0x10);
        if (((s32 (*)(void *))func_8004B414)(actor) & 0x1000) {
            ((void (*)(s32, void *))Sound_call2)(0xB8, &actor->pos);
            if (work->flags & 0x200) {
                if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->pos32, (actor->angle + work->turn) & 0xFFF, 0x18,
                        &work->player->pos32, work->player->angle, 0x300)) {
                    work->flags &= ~0x200;
                    shot = ((Part_80102B4C *(*)(void))Shot_alloc)();
                    work->shot = shot;
                    if (shot != NULL) {
                        work->shot->active = 1;
                        work->shot->kind = 9;
                        work->shot->mode = 0;
                        work->shot->pos = actor->pos;
                        work->shot->pos32 = actor->pos32;
                        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->shot->pos, &work->shot->pos32,
                            (actor->angle + work->turn) & 0xFFF, 0x6E0, -0xD00, 0);
                        work->shot->heading = actor->angle;
                        work->arm->flags |= 1;
                        work->left->routine = 0;
                        work->right->routine = 0;
                    }
                }
            }
            actor->stage = 3;
            actor->anim++;
            work->timer = 4;
        }
        break;
    case 3:
        if (--work->timer < 0 && (work->flags & 0x40)) {
            actor->stage = 4;
            work->timer = 0xF;
        }
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
            if (work->flags & 0x40) {
                if (work->flags & 8) {
                    actor->angle += 0x400;
                } else {
                    actor->angle -= 0x400;
                }
                actor->angle &= 0xFFF;
            }
            work->flags &= ~0x40;
        }
        break;
    }
}

s32 func_80048E6C(u8 *);
void Obj_move_by_heading(void *, s32, s32, s32);
s32 func_8004B414(UpdateActor *);

/* Turns toward the target and walks until the height changes. */
void Actor02_act13(u8 *actor) {
    u8 *state = actor + 0x328;
    s16 height;
    s32 turn;

    *(u8 **)(actor + 0x380) = Player_work;
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (*(u16 *)(actor + 0x328) & 8) {
            actor[0xAC] = 0x1B;
        } else {
            actor[0xAC] = 0x17;
        }
        *(s16 *)(state + 4) = 6;
        *(s16 *)(state + 8) = 0;
    case 1:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            actor[0xA] = 2;
            *(s16 *)(state + 4) = 4;
        } else {
            Obj_move_by_heading(actor, 0x180, 0, 0);
            *(s32 *)(state + 0x5C) = func_8004B414((UpdateActor *)actor);
            height = func_80048E6C(actor);
            *(s16 *)(actor + 0x16) = height;
            *(s32 *)(actor + 0x20) = height << 16;
            if ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0
                     ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                     : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
                actor[9] = 0xA;
                *(u16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            } else if (*(s32 *)(state + 0x5C) & 0xF00) {
                actor[9] = 0xB;
                *(u16 *)(actor + 0xA) = 0;
            }
            break;
        }
    case 2:
        if ((s16)--*(u16 *)(state + 4) >= 0) {
            break;
        }
        actor[0xA] = 3;
        *(s16 *)(actor + 0x66) =
            ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, (M2C_UNK *)(*(u8 **)(state + 0x58) + 0x14), *(s16 *)(actor + 0x56), 0x800) / 3;
        *(s16 *)(state + 4) = 3;
    case 3:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, (M2C_UNK *)(*(u8 **)(state + 0x58) + 0x14), *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66) < 0 ? -*(s16 *)(actor + 0x66) : *(s16 *)(actor + 0x66))) & 0xFFF;
        break;
    }
}

extern u8 D_8011DE30[];

// Count frames into the phase table and return the phase reached.
s32 func_80103170(u8 *actor) {
    u8 *sub = actor + 0x328;
    u8 *times = D_8011DE30;

    *(u16 *) (actor + 0x64) = 0;
    *(s32 *) (actor + 0x374) = 0;
    for (; *(s32 *) (sub + 0x4C) < 2; (*(s32 *) (sub + 0x4C))++) {
        *(u16 *) (actor + 0x64) += *(u8 *) (*(s32 *) (sub + 0x4C) + (s32) times);
        if ((*(u16 *) (sub + 2) & 0xF) < *(s16 *) (actor + 0x64)) {
            break;
        }
    }
    return *(s32 *) (sub + 0x4C);
}

/* Takes the pending damage, staggering or turning the actor when it adds up. */
s32 func_801031E8(u8 *actor) {
    extern u8 D_8011DE34[];
    s32 Vec_heading(void *, void *);
    M2C_UNK Sound_call2(M2C_UNK, void *);
    u8 *state = actor + 0x328;

    *(s32 *)(actor + 0x374) = *(u32 *)(actor + 0x33C) & 0xFFFFFF;
    if (*(s32 *)(actor + 0x374) != 0) {
        if (*(u32 *)(actor + 0x33C) & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= *(s32 *)(actor + 0x374);
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x328) = (*(u16 *)(actor + 0x328) & 0xFFFD) | 0x820;
                *(s32 *)(actor + 0x374) = Actor_param_tbl[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x328) & 0x20) {
                *(u16 *)(actor + 0x332) += *(s32 *)(actor + 0x374);
                if ((*(u32 *)(actor + 0x33C) & 0x20000000) || *(s16 *)(actor + 0x332) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                    if (*(u16 *)(actor + 0x34A) & 1) {
                        *(s16 *)(actor + 0x64) = Vec_heading(actor + 0x14, actor + 0x344);
                        if (((*(s16 *)(actor + 0x56) - *(s16 *)(actor + 0x64) + 0x400) & 0xFFF) < 0x800) {
                            actor[9] = 6;
                            *(u16 *)(actor + 0x56) = *(u16 *)(actor + 0x64);
                        } else {
                            actor[9] = 7;
                            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x64) + 0x800) & 0xFFF;
                        }
                    } else {
                        *(s16 *)(actor + 0x64) = Vec_heading(D_8011DE34, actor + 0x344);
                        if (((*(s16 *)(actor + 0x64) - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                            actor[9] = 7;
                            *(u16 *)(actor + 0x56) = *(u16 *)(actor + 0x64);
                        } else {
                            actor[9] = 6;
                            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x64) + 0x800) & 0xFFF;
                        }
                    }
                    *(u16 *)(actor + 0xA) = 0;
                    *(u16 *)(state + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            } else {
                if ((*(u32 *)(actor + 0x33C) & 0x20000000) || *(s16 *)(actor + 0x332) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            }
            *(u16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

s32 rand(void);
extern s32 (*Actor03_mode_tbl[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void Actor03_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    Actor03_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x328;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 4)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x50, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_8011DE74[];

/* Set up the actor: clear its motion, load its health, pick a first state. */
void Actor03_init(u8 *work) {
    u8 *st = work + 0x328;
    s32 health;
    s32 y;

    work[0] |= 2;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    Obj_model_set(work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    if (work[3] & 0x20) {
        M2C_FIELD(work, s16 *, 0x328) = 0;
    } else {
        M2C_FIELD(work, s16 *, 0x328) = 0xE;
    }
    M2C_FIELD(st, s32 *, 4) = 0;
    if (work[0xC] & 0x10) {
        M2C_FIELD(st, s16 *, 6) = 1;
    }
    M2C_FIELD(st, s32 *, 8) = 0;
    M2C_FIELD(st, s32 *, 0x14) = 0;
    M2C_FIELD(st, s32 *, 0x18) = 0;
    Sight_probe_init(st + 0x24, ((u8 (*)[16])Actor_param_tbl[work[2]])[M2C_FIELD(st, s16 *, 6)][0xF], -0x60);
    M2C_FIELD(st, s16 *, 0x34) = 0;
    M2C_FIELD(st, s16 *, 0x36) = 0;
    M2C_FIELD(st, s16 *, 0x38) = 4;
    M2C_FIELD(st, u16 *, 0x3A) = M2C_FIELD(work, u16 *, 0x1A);
    M2C_FIELD(st, s32 *, 0x40) = 0;
    M2C_FIELD(st, s16 *, 0x44) = 0;
    M2C_FIELD(st, s32 *, 0x48) = 0;
    health = ((u8 (*)[16])Actor_param_tbl[work[2]])[M2C_FIELD(st, s16 *, 6)][8] * 16;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = health * ((work[0xF] & 0x7F) + 1);
    M2C_FIELD(work, u8 **, 0x78) = D_8011DE74;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    if (work[3] & 0x40) {
        work[8] = 1;
        work[9] = 8;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        M2C_FIELD(work, u16 *, 0x16) += 0x20;
        M2C_FIELD(work, s32 *, 0x20) = M2C_FIELD(work, u16 *, 0x16) << 16;
        Obj_anim_set(work, 0xC, 0);
    } else {
        y = func_80048E6C(work);
        M2C_FIELD(work, s16 *, 0x16) = y;
        M2C_FIELD(work, s32 *, 0x20) = y << 16;
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
    }
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
}

s32 Sight_probe_check();
TrailEffect * Effect_alloc();
void func_80047228(void *, void *, s32);
s32 func_80105190();
s32 func_80105394();

typedef struct { s16 x, y, z, pad; } Vec16_801037E4;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_801037E4 pos;
} Effect_801037E4;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_801037E4 *effect;
} Work_801037E4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_801037E4 pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_801037E4 centre;
    u8 pad188[0x328 - 0x188];
    Work_801037E4 work;
} Actor_801037E4;

/* The enemy's update. It notes whether it can see the player (flag 0x10),
   takes a pending hit (flag 2), runs the current routine from the table,
   and when the routine reports that it is done (flag 1) picks the next
   one. Three countdowns run every frame. When flag 0x40 is set and its
   fuse runs out, the enemy bursts and is removed. */
void Actor03_play(Actor_801037E4 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_801037E4 *work = &actor->work;

    if (!(actor->kind & 0x20) && ((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= ~0x10;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))func_80105394)(actor);
    }
    Actor03_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 1:
            actor->routine = actor->blocked;
            break;
        case 6:
            if (actor->life < 0x33) {
                actor->routine = 5;
            } else if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))func_80105190)(actor);
            }
            break;
        default:
            if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))func_80105190)(actor);
            }
            break;
        }
        *(s16 *)&actor->stage = 0;
        actor->kind &= ~0x40;
        work->flags &= ~1;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->total != 0) {
        work->total--;
    }
    if ((work->flags & 0x40) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *, s32))func_80047228)(actor, &actor->centre, work->move);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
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
 * These bodies recur across the whole game -- Actor03_free alone has 144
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
s32  MojiTaskKill();

void Actor03_free(void) {
    Actor_free();
}

/* Waits out a delay or a story flag, then moves to the next routine. */
void Actor03_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);
    s32 ready;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (actor[3] & 0x80) {
            actor[0xA] = 2;
        }
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32C) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
        actor[3] &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x328) |= 0x20;
        if (actor[3] & 0x20) {
            ready = Sce_flag_test(*(u16 *)(actor + 0x362));
        } else {
            if (*(u32 *)(actor + 0x80) <= 0x31FFFF) {
                goto advance;
            }
            ready = *(s32 *)(actor + 0x33C) & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

/* Turning state: on the first call works out a turn speed from the angle to the target, then counts a timer down and turns the actor each call. */
void Actor03_act1(void *arg) {
    typedef struct {
        u16 flags;
        u8 pad2[2];
        s16 timer;
        u8 pad6[2];
        s16 count;
        u8 padA[0x3A];
        s16 turn;
    } Work_80103B98;
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[9];
        s16 pos[4];
        u8 pad1C[0x3A];
        s16 angle;
        u8 pad58[0xE];
        s16 speed;
        u8 pad68[0x44];
        u8 action;
        u8 padAD[0x27B];
        Work_80103B98 work;
    } Actor_80103B98;
    Actor_80103B98 *actor = arg;
    Work_80103B98 *work = &actor->work;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 1;
        actor->speed = (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800) < 0
            ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)
            : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)) >> 3;
        work->timer = 8;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->speed);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        break;
    }
}

#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Walk forward; return to the start when the floor height changes too much. */
void Actor03_act2(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x330) = 0;
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB0, actor + 0x14);
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->hit & 0xF00) {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(01);
extern M2C_UNK Player_pos;

typedef struct { s16 x, y, z, pad; } Vec16_80103E80;
typedef struct { s32 x, y, z, pad; } Vec32_80103E80;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80103E80;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x1C];
    s16 rest;
    u8 pad36[0xE];
    s16 turn;
    u8 pad46[2];
    s32 ground;
} Work_80103E80;

typedef struct {
    u8 pad0[2];
    u8 moveSet, bits;
    u8 pad4[5];
    u8 routine, stage, sub;
    u8 padC;
    u8 wait;
    u8 padE[6];
    Vec16_80103E80 pos;
    Vec32_80103E80 fixed;
    Vec16_80103E80 prevPos;
    Vec32_80103E80 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103E80 work;
} Actor_80103E80;

#define ABS_80103E80(x) ((x) < 0 ? -(x) : (x))

/* A jumping attack. Stages 0 to 2 are the wind-up, 3 and 4 the leap toward
   the player, turning at a rate that starts when four frames are left, and
   5 the landing. The leap is called off if the actor is hit, and it is put
   back where it was if the ground under it changes height by more than 32
   in one frame. */
void Actor03_act3(Actor_80103E80 *actor) {
    Work_80103E80 *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        actor->turnRate = 0;
        work->timer = 5;
        work->pause = ((Move_80103E80 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        work->timer = 5;
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        ((void (*)(s32, void *))Sound_call2)(0xB4, &actor->pos);
        if (work->flags & 0x20) {
            work->timer = (s8)actor->wait;
            work->flags &= ~0x20;
        } else {
            work->timer = 0x2D;
        }
        break;
    case 3:
        if (work->timer < 4) {
            actor->stage = 4;
            actor->turnRate = 0x100;
        }
    case 4:
        if (--work->timer < 0) {
            actor->stage = 5;
            actor->action++;
            work->timer = 0xA;
            work->pause = 0;
        } else {
            if (work->hit & 0x2000000) {
                actor->routine = 6;
                *(s16 *)&actor->stage = 0;
                break;
            }
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->angle, actor->turnRate);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x300, 0, 0);
            work->ground = ((s32 (*)(void *))func_8004B414)(actor);
            actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
            actor->fixed.y = actor->pos.y << 16;
            if (ABS_80103E80(actor->pos.y - actor->prevPos.y) > 0x20) {
                actor->routine = 8;
                *(s16 *)&actor->stage = 0;
                actor->bits |= 0x40;
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                work->timer = -1;
            }
            if (work->ground & 0xF00) {
                work->timer = -1;
            }
            break;
        }
    case 5:
        if (actor->bits & 0x20) {
            ((void (*)(void *))Actor_free)(actor);
        }
        if (--work->timer < 0) {
            work->rest = 0x1E;
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80103E80

void func_8010525C();

typedef struct { s16 x, y, z, pad; } Vec16_80102FC0;
typedef struct { s32 x, y, z, pad; } Vec32_80102FC0;

typedef struct {
    u8 pad0[0xC];
    u8 rest;
    u8 padD[3];
} Move_80102FC0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x2A];
    s16 rest;
} Work_80102FC0;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_80102FC0 pos;
    Vec32_80102FC0 fixed;
    Vec16_80102FC0 prevPos;
    Vec32_80102FC0 prevFixed;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102FC0 work;
} Actor_80102FC0;

#define ABS_80102FC0(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces, puts it on the ground, and puts
   it back where it was if the ground changed height by more than 32. It is
   written out at each of its three uses, as the original's layout shows. */
#define SLIDE_80102FC0(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))func_8004B414)(actor); \
    actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor); \
    actor->fixed.y = actor->pos.y << 16; \
    if (ABS_80102FC0(actor->pos.y - actor->prevPos.y) > 0x20) { \
        actor->pos = actor->prevPos; \
        actor->fixed = actor->prevFixed; \
    }

/* A short charge: step back for 14 frames, wait, attack (stage 2 starts the
   hit), slow down over 12 frames, then run on for 7 and rest. */
void Actor03_act4(Actor_80102FC0 *actor) {
    Work_80102FC0 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x15;
        work->timer = 0xD;
        work->pause = 0;
        ((void (*)(s32, void *))Sound_call2)(0xB1, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            if (work->move != 0) {
                work->timer = 0;
            } else {
                work->timer = 0x10;
            }
        } else {
            SLIDE_80102FC0(actor, -0x70);
            break;
        }
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        actor->action++;
        work->timer = 0xB;
        ((void (*)(void *))func_8010525C)(actor);
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 6;
        } else {
            SLIDE_80102FC0(actor, -work->timer << 5);
            break;
        }
    case 4:
        if (--work->timer < 0) {
            work->rest = ((Move_80102FC0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].rest;
            work->flags |= 1;
            break;
        }
        SLIDE_80102FC0(actor, 0xE0);
        break;
    }
}
#undef SLIDE_80102FC0
#undef ABS_80102FC0

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);
s32 rcos(s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010324C;
typedef struct { s32 x, y, z, pad; } Vec32_8010324C;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_8010324C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x20];
    s16 x38;
    u8 pad3A[0xE];
    s32 ground;
} Work_8010324C;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_8010324C pos;
    Vec32_8010324C fixed;
    u8 pad2C[0x18];
    s16 speedX, speedY, speedZ;
    u8 pad4A[4];
    s16 gravity;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x16];
    s16 power;
    u8 pad70[0x36];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010324C work;
} Actor_8010324C;

/* Knocked back. Stage 0 throws the actor away from the way it faces; stage
   1 slides it for up to 115 frames, falling while there is no floor under
   it and bouncing its speed off any wall it touches; stage 2 ends the move.
   It also ends early when the actor is hit, or at once if it has no power
   left. The two starting speeds are shifted as unsigned values: the original
   uses a logical shift there. */
void Actor03_act5(Actor_8010324C *actor) {
    Work_8010324C *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 4;
        actor->speedX = (u32)-((s32 (*)(s32))rsin)(actor->angle) >> 7;
        actor->speedY = 0x20;
        actor->gravity = 0x10;
        actor->speedZ = (u32)-((s32 (*)(s32))rcos)(actor->angle) >> 7;
        actor->work.timer = 0x73;
        actor->work.pause = ((Move_8010324C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[actor->work.move].pause;
        actor->work.flags &= ~8;
    case 1:
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB5, &actor->pos);
        }
        if (--work->timer < 0 || (work->hit & 0x2000000)) {
            work->pause = 0;
            actor->stage = 2;
            work->timer = 2;
        } else {
            if (actor->power <= 0) {
                work->flags |= 1;
                break;
            }
            if (work->timer < 100) {
                actor->fixed.x += actor->speedX << 16;
                if (actor->pos.y != ((s32 (*)(void *))func_80048E6C)(actor)) {
                    actor->fixed.y += actor->speedY << 16;
                    actor->speedY += actor->gravity;
                } else {
                    actor->speedY = 0x20;
                }
                actor->fixed.z += actor->speedZ << 16;
                ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            }
            if ((work->ground = ((s32 (*)(void *))func_8004B414)(actor)) != 0) {
                if (work->ground & 0xF00) {
                    ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
                }
                if (work->ground & 0x100) {
                    actor->speedX = -__builtin_abs(actor->speedX);
                } else if (work->ground & 0x200) {
                    actor->speedX = __builtin_abs(actor->speedX);
                }
                if (work->ground & 0x400) {
                    actor->speedZ = -__builtin_abs(actor->speedZ);
                } else if (work->ground & 0x800) {
                    actor->speedZ = __builtin_abs(actor->speedZ);
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->power = 0;
            work->x38 = 0;
            work->flags |= 0x41;
        }
        break;
    }
}

/* Leap: rise for ten ticks, drift, and flag the landing. */
void Actor03_act6(u8 *work) {
    u8 *st = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 6;
        M2C_FIELD(work, s16 *, 0x32C) = 0xA;
        M2C_FIELD(work, s16 *, 0x330) = 0;
        /* fallthrough */
    case 1:
        if (--M2C_FIELD(st, s16 *, 4) < 0) {
            work[0xA] = 2;
        } else {
            M2C_FIELD(work, s16 *, 0x46) = 0xA - M2C_FIELD(st, s16 *, 4);
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(work, 0, M2C_FIELD(work, s16 *, 0x46) << 7, 0);
        if ((func_8004B414(work) & 0x1000) && M2C_FIELD(st, s16 *, 4) < 0) {
            M2C_FIELD(st, u16 *, 0) |= 1;
        }
        break;
    }
}

extern M2C_UNK Player_pos;
extern u8 D_8011DE80[];
extern u8 D_8011DE81[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80104838;

/* Bounces the thrown actor a few times, then tracks the player. */
void Actor03_act7(u8 *actor) {
    BounceState_80104838 *state = (BounceState_80104838 *)(actor + 0x328);
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = D_8011DE80[0];
        *(s16 *)(actor + 0x330) = 0;
        state->flags &= 0xFFF7;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor[0xA] = 2;
        }
    case 2:
        state->timer--;
        *(s16 *)(actor + 0x46) = (D_8011DE81[actor[0xB]] - state->timer) << 3;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = func_8004B414((UpdateActor *)actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                *(s16 *)(actor + 0x44) = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, actor + 0x14);
                actor[0xB] += 2;
                if (actor[0xB] < 0xA) {
                    actor[0xA] = 1;
                    *(s16 *)(actor + 0x44) = -0x10;
                    actor[0xAC]++;
                    state->timer = D_8011DE80[actor[0xB]];
                    state->flags |= 8;
                } else if (*(s16 *)(actor + 0x6E) <= 0) {
                    state->flags |= 1;
                } else {
                    actor[0xA] = 3;
                    actor[0xAC] = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--*(u16 *)(actor + 0x32C) < 0) {
            *(u16 *)(actor + 0x328) |= 9;
        } else {
            turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80);
            *(s16 *)(actor + 0x36C) = turn;
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        break;
    }
}

extern u8 D_8011DE8C[];
extern u8 D_8011DE98[];

typedef struct { s16 x, y, z, pad; } Vec16_8010388C;

typedef struct {
    u8 pad0[0xB];
    u8 pause;
    u8 padC[4];
} Move_8010388C;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x32];
    u8 *steps;
    u8 pad40[4];
    s16 turn;
    u8 pad46[2];
    s32 hit;
} Work_8010388C;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[6];
    u8 stage, step;
    u8 padC[8];
    Vec16_8010388C pos;
    u8 pad1C[0x28];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010388C work;
} Actor_8010388C;

/* A run of hops. Each hop reads its length and its height from a table of
   byte pairs; landing starts the next hop until the table's fifth pair,
   after which the actor turns toward the player for a while (or simply
   ends the move when it has no life left). Kind bit 0x40 uses the slower,
   shorter table. */
void Actor03_act8(Actor_8010388C *actor) {
    Work_8010388C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0xC;
        work->pause = 0;
        work->flags &= ~8;
        if (actor->kind & 0x40) {
            actor->speed = 8;
            work->steps = (u8 *)&D_8011DE98;
            work->timer = work->steps[0];
            work->count = 7;
            work->pause = ((Move_8010388C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
        } else {
            actor->speed = 0x10;
            work->steps = (u8 *)&D_8011DE8C;
            work->timer = work->steps[0];
        }
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
    case 1:
        if (work->timer < 0) {
            actor->stage = 2;
        }
    case 2:
        work->timer--;
        actor->climb = (work->steps[actor->step + 1] - work->timer) << 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed << 4, actor->climb << 4, 0);
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (work->hit == 0) {
            break;
        }
        if (work->hit & 0xF00) {
            actor->speed = 0;
        }
        if (work->hit & 0x1000) {
            ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
            actor->step += 2;
            if (actor->step < 10) {
                actor->stage = 1;
                actor->action++;
                if (actor->kind & 0x40) {
                    actor->speed = 8;
                } else {
                    actor->speed = 0x10;
                }
                work->timer = work->steps[actor->step];
                work->flags |= 8;
            } else if (actor->life <= 0) {
                work->flags |= 1;
            } else {
                actor->stage = 3;
                actor->action = 0x11;
                work->timer = 0x12;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            work->flags |= 9;
        } else {
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, actor->angle, 0x80);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
        }
        break;
    }
}

extern s16 Player_heading;
s32 Vec_heading(void *, void *);

typedef struct { s16 x, y, z, pad; } Vec16_80103B58;
typedef struct { s32 x, y, z, pad; } Vec32_80103B58;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x2A];
    s16 rest, wait;
    u8 pad38[0xC];
    s16 turn, aim;
    s32 hit;
} Work_80103B58;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80103B58 pos;
    Vec32_80103B58 fixed;
    Vec16_80103B58 prevPos;
    Vec32_80103B58 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x28];
    u32 range;
    u8 pad84[0x22];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103B58 work;
} Actor_80103B58;

#define ABS_80103B58(x) ((x) < 0 ? -(x) : (x))

/* Walks toward the player, turning a little each frame. It hands over to
   another routine when the player is far away (3), when a wall or a step
   in the ground stops it (1), when the player is very close (10), or when
   the player is close and nearly straight ahead (4). Otherwise it marks
   the move as finished unless flag 0x10 holds it. */
void Actor03_act9(Actor_80103B58 *actor) {
    Work_80103B58 *work = &actor->work;
    Vec16_80103B58 *pos;

    work->aim = ((s32 (*)(void *, void *))Vec_heading)((void *)&Player_pos, &actor->pos) - *(u16 *)&Player_heading;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 1;
        work->timer = 0x5A;
        work->pause = 0;
    case 1:
        pos = &actor->pos;
        if (actor->range > 0x480000 && (work->flags & 0x10)) {
            actor->routine = 3;
            *(s16 *)&actor->stage = 0;
            break;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, (void *)&Player_pos, actor->angle, 0x20);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x34, 0, 0);
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB0, pos);
        }
        actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_80103B58(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->hit & 0xF00) {
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->wait == 0 && actor->range < 0x12000) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            work->flags &= ~1;
            break;
        }
        if (work->rest == 0 && actor->range < 0x120000 && ABS_80103B58(work->turn) < 0x10
            && ((work->aim + 0x400) & 0xFFF) < 0x800) {
            actor->routine = 4;
            *(s16 *)&actor->stage = 0;
            break;
        }
        if (!(work->flags & 0x10)) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80103B58

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
/* Chase the player for a while, staying on level ground. */
void Actor03_act10(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *) (actor + 0x32C) = 0x2D;
        *(s16 *) (actor + 0x330) = ((u8 *) (*(s16 *) (actor + 0x32E) * 0x10 + Actor_param_tbl[actor[2]]))[0xA];
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB5, actor + 0x14);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = ((s32 (*)(void *, void *, s32, s32)) Vec_turn_step)(actor + 0x14, &Player_pos, *(s16 *) (actor + 0x56), 0x20);
        state->turn = turn;
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        }
        break;
    }
}

extern u8 D_8011DEA4[];

/* Choose the next move from a weighted table: straight, left, right or stop. */
s32 func_80105190(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(work, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011DEA4[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    M2C_FIELD(work, s16 *, 0xA) = 0;
    switch (i) {
    case 0:
        M2C_FIELD(work, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x66) = 0x10;
        break;
    case 2:
        M2C_FIELD(work, s16 *, 0x66) = -0x10;
        break;
    default:
        work[9] = 0;
        break;
    }
    return 1;
}

M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
s8 *Shot_alloc();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010525C(void *arg0) {
    s8 *temp_v0;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_s1;

    temp_v0 = Shot_alloc();
    temp_s1 = arg0 + 0x328;
    M2C_FIELD(arg0, s8 **, 0x374) = temp_v0;
    if (temp_v0 != NULL) {
        *temp_v0 = 1;
        if (M2C_FIELD(arg0, s16 *, 0x32E) == 0) {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 6;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 0;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFC40000);
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x9C) = 0x20;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0xA0) = 0x10;
            Sound_call2(0xB2, arg0 + 0x14);
        } else {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 9;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 3;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFB00000);
        }
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x24);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), u16 *, 0x64) = (u16) M2C_FIELD(arg0, u16 *, 0x56);
        temp_a1 = M2C_FIELD(temp_s1, void **, 0x4C);
        Vec_fixed_to_short(temp_a1 + 0x1C, temp_a1 + 0x14);
        temp_a1_2 = M2C_FIELD(temp_s1, void **, 0x4C);
        Vec_move_by_heading(temp_a1_2 + 0x14, temp_a1_2 + 0x1C, (s16) M2C_FIELD(temp_a1_2, u16 *, 0x64), 0x6E0, 0, 0);
    }
}

extern u8 D_8011DEA8[];

typedef struct { s16 x, y, z, flag; } Vec16_801041B0;

typedef struct {
    u8 pad0[9];
    u8 limit;
    u8 padA[6];
} Move_801041B0;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[8];
    s32 hit;
    u8 pad18[4];
    Vec16_801041B0 from;
    u8 pad24[0x20];
    s16 turn;
} Work_801041B0;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_801041B0 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x42];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x328 - 0x160];
    Work_801041B0 work;
} Actor_801041B0;

#define LIMIT_801041B0 (((Move_801041B0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].limit)

/* Takes a hit. The low 24 bits of the hit word are the damage. A hit that
   cannot hurt only makes a sound. Otherwise life goes down, and while the
   actor is open to being knocked back (flag 8) the damage adds up: a heavy
   hit, or enough small ones, throws it backward or forward depending on
   which side the hit came from; smaller ones make it flinch. */
s32 func_80105394(Actor_801041B0 *actor) {
    Work_801041B0 *work = &actor->work;
    Vec16_801041B0 *pos;
    s32 damage;

    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        if (work->hit & 0x38000000) {
            actor->lifeBefore = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 0x48;
                damage = LIMIT_801041B0;
            }
            if (work->flags & 8) {
                work->total += damage;
                if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                    if (work->move == 0) {
                        if (actor->routine != 6) {
                            *(s16 *)&actor->stage = 0;
                        }
                        actor->routine = 6;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else if (actor->routine == 5) {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else {
                    pos = &actor->pos;
                    ((void (*)(s32, void *))Sound_call2)(0xA2, pos);
                    if (work->from.flag & 1) {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)(pos, &work->from);
                        if (((actor->angle - work->turn + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 7;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 8;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    } else {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)((void *)&D_8011DEA8, &work->from);
                        if (((work->turn - actor->angle + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 8;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 7;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    }
                    *(s16 *)&actor->stage = 0;
                    work->total = 0;
                }
            } else if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            } else if (actor->routine != 5) {
                ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
            actor->kind &= ~0x40;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0xA3, &actor->pos);
        }
    }
    return 1;
}
#undef LIMIT_801041B0

#include "stage_vec_105658.h"
extern void (*Actor04_mode_tbl[])(u8 *);

/* Per-frame update of the boss: state, animation, scaling and hit box. */
void Actor04_main(u8 *actor) {
    u8 *part;

    actor[0xAD] = actor[0xAC];
    *(SVec105658 *)(actor + 0x2C) = *(SVec105658 *)(actor + 0x14);
    *(Vec105658 *)(actor + 0x34) = *(Vec105658 *)(actor + 0x1C);
    *(SVec105658 *)(actor + 0x5C) = *(SVec105658 *)(actor + 0x54);
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)(actor + 0x34A) = rand();
    Actor04_mode_tbl[actor[8]](actor);
    part = actor + 0x348;
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (*(u16 *)part & 0x20) {
        ScaleMatrix(actor + 0x208, (s32 *)(part + 0x34));
        ScaleMatrix(actor + 0x228, (s32 *)(part + 0x34));
        ScaleMatrix(actor + 0x248, (s32 *)(part + 0x34));
    }
    if (actor[0] & 2) {
        *(u16 *)(actor + 0x16) += *(u16 *)(part + 0x44);
        *(s32 *)(actor + 0x20) = *(u16 *)(actor + 0x16) << 16;
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
        *(u16 *)(actor + 0x16) -= *(u16 *)(part + 0x44);
        *(s32 *)(actor + 0x20) = *(u16 *)(actor + 0x16) << 16;
    }
    if (actor[0] & 1) {
        if (*(u16 *)part & 4) {
            *(SVec105658 *)(part + 0xC) = *(SVec105658 *)(actor + 0x180);
            Hit_sphere_add(part + 0xC, 0x30, 0, 0x8000, actor[1], (s32 *)(part + 0x14),
                          *(u16 *)(part + 8) | 0x4880000, 0x800000, 0);
        }
    }
    *(u32 *)(part + 0x14) = 0;
}

#include "stage_w5_row_80105870.h"
extern Saved_80105870 D_8011E948[];
extern u8 D_8011DEE4[];

/* Sets up the actor from its kind's table entry and places it on the floor. */
void Actor04_init(u8 *work) {
    Actor_80105870 *actor = (Actor_80105870 *)work;

    actor->rx = 0;
    actor->rz = 0;
    actor->speed = 0;
    actor->flags |= 2;
    D_8011E948[actor->slot].a = *(u8 *)0x1F800000;
    D_8011E948[actor->slot].b = 0;
    Obj_model_set(work, 0);
    actor->size = 0x02000200;
    actor->size2 = 0x200;
    actor->x37c = 0x1000;
    actor->x380 = 1;
    actor->x384 = 0x1000;
    actor->sound = 0xEE;
    *(s32 *)(work + 0x34C) = 0;
    *(s32 *)(work + 0x350) = 0;
    actor->x35c = 0;
    actor->x360 = 0;
    Sight_probe_init(work + 0x36C, Actor_param_tbl[actor->kind][0xF], -0x60);
    actor->wb2 = actor->wb0 = actor->w6e = Actor_param_tbl[actor->kind][8];
    actor->anim = D_8011DEE4;
    actor->script = 0;
    actor->y = func_80048E6C(work) + 0x32;
    actor->drop = -0x32;
    actor->fy = actor->y << 16;
        actor->state = 1;
    actor->step = 1;
    actor->timer = 0;
    Obj_anim_set(work, 0xC, 0);
    *(s16 *)(work + 0x15E) = 0x4210;
}

RODATA_FILE(02);
typedef struct {
    u16 flags;
    s16 pad02, pad04;
    u16 blink;
    s16 pad08;
    s16 cooldown;
} Work_801059D4;

typedef struct {
    u8 pad00[9];
    u8 routine;
    s16 step;
    u8 pad0C;
    s8 slot;
    u8 pad0E[0x72];
    u32 distance;
    u8 pad84[0x84];
    u8 shade;
    u8 pad109[0x55];
    s16 tint;
    u8 pad160[0x20];
    u8 parts[0x1C8];
    Work_801059D4 work;
    u8 pad354[0x18];
    u8 hitBox[4];
} Actor_801059D4;

/* Updates an enemy: takes hits, picks its next routine when the current one is done, runs it, and counts down its respawn wait.
 * D_8011E948 holds, for each enemy, the area it was last seen in (a) and the wait that is left (b). */
void Actor04_play(void *arg) {
    extern void (*Actor04_act_tbl[])();
    void func_80047148(void *, void *);
    s32 func_80106C44();
    s32 func_80106D1C();
    Actor_801059D4 *actor = arg;
    Work_801059D4 *work = &actor->work;
    u8 area;

    if ((work->flags & 0x100) && ((s32 (*)(void *, void *))Sight_probe_check)(actor->hitBox, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= 0xFFEF;
    }
    if (work->flags & 2) {
        func_80106D1C((void *)actor);
    }
    if ((work->flags & 0x40) && actor->routine >= 2 && actor->routine != 6 && actor->distance <= 0xAFC8) {
        actor->routine = 5;
        actor->step = 0;
        work->flags &= 0xFF3F;
        D_8011E948[actor->slot].b = 0x96;
    }
    if ((work->flags & 0x80) && D_8011E948[actor->slot].b != 0) {
        if (actor->routine >= 2) {
            actor->routine = 7;
            actor->step = 0;
        }
        work->flags &= 0xFF7F;
    }
    Actor04_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 0:
            actor->routine = 1;
            break;
        case 1:
            if (work->flags & 0x10) {
                actor->routine = 7;
            } else {
                actor->routine = 0;
            }
            break;
        case 4:
        case 5:
        case 8:
            func_80047148(actor, actor->parts);
            Actor_free(actor);
            break;
        case 6:
        case 9:
            actor->routine = 7;
            break;
        default:
            if (D_8011E948[actor->slot].b != 0 || (work->flags & 0x10)) {
                actor->routine = 7;
            } else {
                func_80106C44((void *)actor);
            }
            break;
        }
        actor->step = 0;
        work->flags &= 0xFFFE;
    }
    if (work->cooldown != 0) {
        work->cooldown--;
    }
    area = *(u8 *)0x1F800000;
    if (D_8011E948[actor->slot].a != area && D_8011E948[actor->slot].b != 0) {
        D_8011E948[actor->slot].a = area;
        D_8011E948[actor->slot].b--;
    }
    if (work->flags & 0x200) {
        if (work->blink++ & 3) {
            actor->shade = 5;
            actor->tint = 0x1F;
        } else {
            actor->shade = 6;
        }
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor04_free alone has 144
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

void Actor04_free(void) {
    Actor_free();
}

/* Bounces the actor: squashes it, lifts it along a height table, drops it and lands it. */
typedef struct {
    u16 flags;
    s16 pad2;
    s16 timer;
    s16 pad6;
    s16 speed;
    u8 padA[0x2E];
    s32 scale;
    u8 pad3C[8];
    s16 lift;
} Work_80105D40;
void Actor04_act0(void *arg) {
    extern s16 D_8011DEF0[];
    extern s8 D_8011DEF8[];
    u8 *actor = arg;
    Work_80105D40 *work = (Work_80105D40 *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xB;
        work->speed = 0;
        work->timer = 0xB;
        work->flags &= 0xFFF7;
        Sound_call2(0xBC, actor + 0x14);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor[0xA] = 2;
        work->timer = 4;
        work->flags |= 0x20;
        work->scale = 0x1000;
    case 2:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x16) += D_8011DEF8[work->timer];
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            work->lift -= D_8011DEF8[work->timer];
            work->scale = D_8011DEF0[work->timer];
            break;
        }
        actor[0xA] = 3;
        work->timer = 3;
        Sound_call2(0xBB, actor + 0x14);
    case 3:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x16) += 0x11;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            work->lift -= 0x11;
            work->scale -= 0x555;
            break;
        }
        actor[0xA] = 4;
        actor[0x108] = 4;
        work->scale = 1;
        work->timer = 0;
    case 4:
        if (--work->timer < 0) {
            *(s16 *)(actor + 0x16) = func_80048E6C(actor) + 0x32;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            work->lift = -0x32;
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    s16 pad02;
    s16 timer;
    s16 pad06;
    s16 speed;
    u8 pad0A[0x1A];
    u8 track[0x14];
    s32 scale;
    u8 pad3C[8];
    s16 lift;
} Work_80105F58;

/* Pops the buried actor up when the player is near: rise, bounce, wait, turn to the player, then sink again. */
void Actor04_act1(void *arg) {
    extern s16 D_8011DEFC[];
    extern s8 D_8011DF04[];
    extern u8 D_8011E949[][2];
    extern void Sight_probe_reset(u8 *);
    u8 *actor = arg;
    Work_80105F58 *work = (Work_80105F58 *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        work->speed = 0;
        work->flags &= 0xFFF7;
        work->flags |= 0x400;
        if (D_8011E949[*(s8 *)(actor + 0xD)][0] == 0 && *(u32 *)(actor + 0x80) > 0x20000) {
            break;
        }
        actor[0xA] = 1;
        actor[0x108] = 5;
        work->timer = 3;
        work->flags |= 0x100;
        Sight_probe_reset(work->track);
        Sound_call2(0xBB, actor + 0x14);
    case 1:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x16) -= 0x11;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            work->lift += 0x11;
            work->scale += 0x555;
            break;
        }
        actor[0xA] = 2;
        actor[0x108] = 6;
        work->timer = 4;
        work->scale = 0x1000;
    case 2:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x16) += D_8011DF04[work->timer];
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            work->lift -= D_8011DF04[work->timer];
            work->scale = D_8011DEFC[work->timer];
            break;
        }
        actor[0xA] = 3;
        work->timer = 5;
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor[0xA] = 4;
        work->timer = 0xB;
        actor[0xAC] = 0;
        Sound_call2(0xBC, actor + 0x14);
        work->flags |= 8;
        work->flags &= 0xFBDF;
    case 4:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x56) =
                (*(s16 *)(actor + 0x56) +
                 ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80)) &
                0xFFF;
            break;
        }
        actor[0xA] = 5;
        *(s16 *)(actor + 0x16) = func_80048E6C(actor);
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        work->lift = 0;
        work->timer = 0x3C;
    case 5:
        if (--work->timer < 0 || (work->flags & 0x10)) {
            work->flags |= 1;
            work->flags &= 0xFEFF;
        }
        break;
    }
}

/* Walks forward and turns back when it leaves its ledge. */
void Actor04_act2(u8 *actor) {
    u8 *state = actor + 0x348;
    s32 flags;
    s32 y;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x34C) = 0x40;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (--*(s16 *)(state + 4) <= 0) {
            *(u16 *)state |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + *(u16 *)(actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x48, 0, 0);
        flags = func_8004B414((UpdateActor *)actor);
        y = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = y;
        *(s32 *)(actor + 0x20) = y << 16;
        *(s16 *)(state + 0x44) = 0;
        if (!(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0
                  ? *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0x21
                  : *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) < 0x21)
            || (flags & 0xF00)) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(EffectVecS *)(actor + 0x14) = *(EffectVecS *)(actor + 0x2C);
            *(EffectVecL *)(actor + 0x1C) = *(EffectVecL *)(actor + 0x34);
        }
        break;
    }
}

#include "stage_w7_801063a4.h"

/* Counts a short delay, then raises the done flags. */
void Actor04_act3(u8 *actor)
{
    Timer801063A4 *timer = (Timer801063A4 *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        timer->time = 4;
        timer->step = 0;
        timer->flags &= 0xFFF7;
    case 1:
        if (--timer->time < 0) {
            timer->flags |= 9;
        }
        break;
    }
}

/* Swings the arm back, then drops a puff when the swing ends. */
#include "stage_vec_80106424.h"
TrailEffect *Effect_alloc(void);

void Actor04_act4(u8 *actor) {
    u8 *work = actor + 0x348;
    s32 count;
    s32 angle;
    u8 *puff;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        *(s16 *)(actor + 0x44) = 0x100;
        *(s16 *)(actor + 0x34C) = 0xC;
        *(s16 *)(actor + 0x350) = 0;
        *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFF3D) | 0x200;
        *(u16 *)(actor + 0x56) &= 0xFFF;
    case 1:
        count = *(u16 *)(work + 4) - 1;
        angle = 5 - count;
        *(s16 *)(work + 4) = count;
        *(s16 *)(actor + 0x46) = angle << 6;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), (s16)(angle << 6), 0);
        if (func_8004B414((UpdateActor *)actor) != 0) {
            puff = (u8 *)Effect_alloc();
            if (puff != NULL) {
                puff[0] = 5;
                puff[2] = 0x80;
                puff[3] = 2;
                *(StageVec80106424 *)(puff + 0x38) = *(StageVec80106424 *)(actor + 0x180);
            }
            *(u16 *)work |= 9;
        }
        break;
    }
}

#include "stage_charge_80106550.h"
extern M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8005D4C0(void);

/* Charges at the player, recoils from walls and throws out debris. */
void Actor04_act5(u8 *arg) {
#define actor ((Actor_80106550 *)arg)
    Body_80106550 *body = &actor->body;
    u8 *debris;
    s32 hit;
    s32 floor;

    switch (arg[0xA]) {
    case 0:
        arg[0xA] = 1;
        arg[0xAC] = 1;
        actor->body.timer = 0x3C;
        actor->body.count = 0;
        actor->body.flags |= 0x200;
    case 1:
        func_8005D4C0();
        if (*(s8 *)(arg + 0xA6) == 1) {
            Sound_call2(0xBD, arg + 0x14);
        }
        *(u16 *)(arg + 0x56) =
            (*(u16 *)(arg + 0x56) +
             Vec_turn_step(arg + 0x14, &Player_pos, *(s16 *)(arg + 0x56), 0x20)) & 0xFFF;
        Obj_move_by_heading(arg, 0x80, 0, 0);
        hit = func_8004B414((UpdateActor *)arg);
        floor = func_80048E6C(arg);
        actor->pos.y = floor;
        actor->fixed.y = floor << 16;
        body->speed = 0;
        if ((actor->pos.y - actor->prevPos.y >= 0 ? actor->pos.y - actor->prevPos.y > 0x20
                                                  : actor->prevPos.y - actor->pos.y > 0x20) ||
            (hit & 0xF00)) {
            *(u16 *)(arg + 0x56) = (*(u16 *)(arg + 0x56) + 0x800) & 0xFFF;
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        if (--body->timer >= 0 && !(body->hit & 0x02000000)) {
            break;
        }
        arg[0xA] = 2;
        arg[0xAC] = 4;
        body->timer = 0xA;
    case 2:
        if (--body->timer < 0) {
            debris = (u8 *)Effect_alloc();
            if (debris != NULL) {
                debris[0] = 5;
                debris[2] = 0x80;
                debris[3] = 2;
                *(Short_80106550 *)(debris + 0x38) = *(Short_80106550 *)(arg + 0x180);
            }
            body->flags |= 9;
        } else {
            if (*(s8 *)(arg + 0xA6) == 1) {
                Sound_call2(0xBE, arg + 0x14);
            }
            Obj_move_by_heading(arg, 0, 0x200, 0);
            func_8004B414((UpdateActor *)arg);
        }
        break;
    }
}
#undef actor

/* Rears up, lunges while slowing, then waits before settling. */
void Actor04_act6(u8 *work) {
    u8 *state = work + 0x348;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 6;
        *(s16 *)(work + 0x44) = 0x100;
        *(s16 *)(work + 0x34C) = 0xC;
        *(s16 *)(work + 0x350) = 0;
        *(u16 *)(work + 0x348) &= 0xFFF7;
    case 1:
        *(s16 *)(work + 0x46) = (7 - --*(s16 *)(state + 4)) << 6;
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), 0);
        if (!(func_8004B414((UpdateActor *)work) & 0x1000)) {
            break;
        }
        work[0xA] = 2;
        work[0xAC] = 7;
        *(s16 *)(state + 4) = 5;
    case 2:
        if (--*(s16 *)(state + 4) < 0) {
            *(u16 *)state |= 9;
        }
        break;
    }
}

#include "stage_w11_vec106.h"

/* Walks toward the target, turning back at ledges and walls. */
void Actor04_act7(u8 *work) {
    u8 *state = work + 0x348;
    s32 hit;
    s32 floor;
    s32 drop;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(work + 0x34C) = 0x78;
        *(s16 *)(work + 0x350) = 0;
    case 1:
        func_8005D4C0();
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + Vec_turn_step(work + 0x14, (M2C_UNK *)&Player_pos, *(s16 *)(work + 0x56), 0x20)) & 0xFFF;
        Obj_move_by_heading(work, 0x80, 0, 0);
        hit = func_8004B414((UpdateActor *)work);
        floor = func_80048E6C(work);
        *(s16 *)(work + 0x16) = floor;
        *(s32 *)(work + 0x20) = floor << 16;
        *(s16 *)(state + 0x44) = 0;
        drop = *(s16 *)(work + 0x16) - *(s16 *)(work + 0x2E);
        if (drop > 0x20) {
            work[9] = 6;
            *(s16 *)(work + 0xA) = 0;
            *(Vec16_80106904 *)(work + 0x14) = *(Vec16_80106904 *)(work + 0x2C);
            *(Vec32_80106904 *)(work + 0x1C) = *(Vec32_80106904 *)(work + 0x34);
            break;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && *(s16 *)(work + 0x2E) - *(s16 *)(work + 0x16) > 0x20) || (hit & 0xF00)) {
            *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            *(Vec16_80106904 *)(work + 0x14) = *(Vec16_80106904 *)(work + 0x2C);
            *(Vec32_80106904 *)(work + 0x1C) = *(Vec32_80106904 *)(work + 0x34);
        }
        if (--*(s16 *)(state + 4) < 0) {
            *(u16 *)state |= 0x81;
        }
        break;
    }
}

#include "stage_vec_106afc.h"

/* Spawn the effect and mark the actor. */
void Actor04_act8(u8 *actor) {
    u8 *effect;

    *(s16 *)(actor + 0x350) = 0;
    effect = (u8 *)Effect_alloc();
    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 2;
        *(Vec106AFC *)(effect + 0x38) = *(Vec106AFC *)(actor + 0x180);
    }
    *(u16 *)(actor + 0x348) |= 1;
}

/* Turns toward the camera and flags when nearly facing it. */
void Actor04_act9(u8 *work) {
    u16 *flags = (u16 *)(work + 0x348);
    s16 turn;
    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(work + 0x350) = 0;
    case 1:
        turn = Vec_turn_step(work + 0x14, &Player_pos, *(s16 *)(work + 0x56), 0x20);
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
        if (turn >= 0 ? turn < 0x20 : -turn < 0x20) {
            *flags |= 1;
        }
        break;
    }
}

extern u8 D_8011DF08[];

s32 func_80106C44(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = *(u16 *)(work + 0x34A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011DF08[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    switch (i) {
    case 0:
        work[9] = 0;
        break;
    case 1:
        *(s16 *)(work + 0x66) = 0;
    case 2:
        *(s16 *)(work + 0x66) = 0x10;
        break;
    case 3:
        *(s16 *)(work + 0x66) = -0x10;
        break;
    }
    return 1;
}

extern ActorVector D_8010014C;
M2C_UNK Sound_call2(M2C_UNK, void *);
// Applies a hit: damage, the death or flinch choice, the turn toward the source and the sound.
s32 func_80106D1C(u8 *actor) {
    ActorVector spot = D_8010014C;
    s32 hit = *(s32 *)(actor + 0x35C);
    s32 damage = hit & 0xFFFFFF;
    u8 *work = actor + 0x348;

    if (damage != 0) {
        if (!(*(u16 *)(actor + 0x348) & 0x400) && (hit & 0x38000000)) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFD) | 8;
                damage = Actor_param_tbl[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x348) & 8) {
                *(u16 *)(actor + 0x352) += damage;
                if (!(*(u16 *)(actor + 0x348) & 0x200) && !(*(s32 *)(actor + 0x35C) & 0x20000000) &&
                    *(s16 *)(actor + 0x352) < Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA0, actor + 0x14);
                    if (actor[9] != 3) {
                        actor[9] = 3;
                        *(s16 *)(actor + 0xA) = 0;
                    }
                } else {
                    u8 *pos = actor + 0x14;
                    s16 angle;

                    Sound_call2(0xA2, pos);
                    if (*(u16 *)(work + 0x22) & 1) {
                        angle = Vec_heading(pos, work + 0x1C);
                        if (((*(s16 *)(actor + 0x56) - (s16)angle + 0x400) & 0xFFF) < 0x800) {
                            *(u16 *)(actor + 0x56) = angle;
                        } else {
                            *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        angle = Vec_heading(&spot, work + 0x1C);
                        if ((((s16)angle - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                            *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                        } else {
                            *(u16 *)(actor + 0x56) = angle;
                        }
                    }
                    actor[9] = 4;
                    *(s16 *)(actor + 0xA) = 0;
                    *(s16 *)(work + 0xA) = 0;
                }
            } else {
                if (!(*(u16 *)(actor + 0x348) & 0x200) && !(*(s32 *)(actor + 0x35C) & 0x20000000) &&
                    *(s16 *)(actor + 0x352) < Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA0, actor + 0x14);
                } else {
                    Sound_call2(0xA2, actor + 0x14);
                }
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
            actor[0x108] = 6;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

extern u8 D_8011E950[];
extern u8 D_8011E958[];
void Mem_copy_words();
void Actor02_main();

typedef struct { s16 x, y, z, pad; } Vec16_80106FCC;
typedef struct { s32 v[4]; } Fine_80106FCC;

typedef struct {
    u8 pad0[9];
    u8 state;
    u8 padA[0x12];
    s16 x, y, z;
} Part_80106FCC;

typedef struct {
    u16 flags, seed;
    u8 pad4[4];
    u16 color;
    u8 padA[2];
    Vec16_80106FCC mark;
    s32 hit;
    u8 pad18[0x1C];
    u8 path[0x12];
    u16 turn;
    u8 pad48[4];
    void *beam;
    Part_80106FCC *parts[2];
} Work_80106FCC;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 state;
    u8 pad9[6];
    u8 events;
    u8 pad10[4];
    Vec16_80106FCC pos;
    Fine_80106FCC fine;
    Vec16_80106FCC oldPos;
    Fine_80106FCC oldFine;
    u8 pad44[0x10];
    s16 rotX;
    u16 angle;
    s16 rotZ, rotPad;
    Vec16_80106FCC oldRot;
    u8 pad64[0x48];
    u8 action, oldAction;
    u8 padAE[0xB0];
    s16 color;
    u8 pad160[0x28];
    Vec16_80106FCC target;
    u8 pad190[0x198];
    Work_80106FCC work;
} Actor_80106FCC;

/* Per-frame update of a flying enemy with two attached parts: remembers last
   frame's pose, runs its state, draws the target mark and, unless hidden,
   places each part by moving ahead from the body and taking the move back. */
void Actor0E_main(void *arg) {
    Actor_80106FCC *actor = arg;
    Work_80106FCC *work;
    s16 i;
    u16 angle;
    extern void (*Actor0E_mode_tbl[])(void *);
    extern s16 D_8011DF30[];

    actor->oldAction = actor->action;
    actor->oldPos = actor->pos;
    actor->oldFine = actor->fine;
    actor->oldRot = *(Vec16_80106FCC *)&actor->rotX;
    actor->color = 0x4210;
    work = &actor->work;
    work->seed = ((s32 (*)(void))rand)();
    Actor0E_mode_tbl[actor->state](actor);
    ((void (*)(void *, s32, s32))Mem_copy_words)(work->path, 0x1F800120, 6);
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    if (actor->flags & 1) {
        if (work->flags & 4) {
            work->mark = actor->target;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
                &work->mark, 0x50, 0, 0x8000, actor->layer, &work->hit, work->color | 0x4880000, 0x800000, 0);
        }
        if ((actor->flags & 1) && !(actor->events & 0x40)) {
            if (!(actor->events & 2)) {
                ((void (*)(void *))Actor02_main)(work->beam);
            }
            if (actor->events & 1) {
                if (!(actor->events & 4)) {
                    work->parts[0]->state = 0;
                    work->parts[1]->state = 0;
                }
                actor->events &= ~1;
            }
            for (i = 0; i < 2; i++) {
                *(Vec16_80106FCC *)&D_8011E950 = actor->pos;
                *(Fine_80106FCC *)&D_8011E958 = actor->fine;
                angle = actor->angle;
                actor->angle = (work->turn + angle) & 0xFFF;
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, D_8011DF30[i], -0x8A0, 0);
                work->parts[i]->x = actor->pos.x;
                work->parts[i]->y = actor->pos.y;
                work->parts[i]->z = actor->pos.z;
                actor->pos = *(Vec16_80106FCC *)&D_8011E950;
                actor->fine = *(Fine_80106FCC *)&D_8011E958;
                actor->angle = angle;
            }
        }
    }
    work->hit = 0;
}

#include "stage_spawn_pose.h"
extern u8 D_8011C9A0[];
extern u8 D_8011DF24[];
u8 *Actor_alloc(void);

/* Creates the four effects and the helper model, then sets up the actor. */
void Actor0E_init(u8 *work) {
    u8 *part = work + 0x328;
    u8 *effect;
    u8 *entry;
    s16 i;

    if (!(work[0xF] & 0x40)) {
        for (i = 0; i < 4; i++) {
            effect = (u8 *)Effect_alloc();
            *(u8 **)(part + 0x50 + i * 4) = effect;
            if (effect != NULL) {
                (*(u8 **)(part + 0x50 + i * 4))[0] = 9;
                (*(u8 **)(part + 0x50 + i * 4))[2] = 0xF;
                (*(u8 **)(part + 0x50 + i * 4))[3] = 1;
                (*(u8 **)(part + 0x50 + i * 4))[0xC] = work[3] >> 4;
            } else {
                Actor_free(work);
                while (i == 0) {
                    i--;
                    Effect_free(*(u8 **)(part + 0x50 + i * 4));
                }
                return;
            }
        }
        work[0xD] = (*(u8 **)(part + 0x58))[1];
        work[0xE] = (*(u8 **)(part + 0x5C))[1];
        *(u8 **)(part + 0x4C) = Actor_alloc();
        if (*(u8 **)(part + 0x4C) != NULL) {
            entry = &D_8011C9A0[*(s8 *)(work + 0xC) * 20];
            (*(u8 **)(part + 0x4C))[0] = entry[0];
            (*(u8 **)(part + 0x4C))[2] = entry[2];
            (*(u8 **)(part + 0x4C))[3] = entry[3];
            (*(u8 **)(part + 0x4C))[4] = entry[4];
            (*(u8 **)(part + 0x4C))[5] = entry[5];
            *(s32 *)(*(u8 **)(part + 0x4C) + 0xC) = *(s32 *)(entry + 8);
            {
                u8 *model = *(u8 **)(part + 0x4C);

                *(SpawnSVec *)(model + 0x2C) = *(SpawnSVec *)(entry + 0xC);
                *(SpawnSVec *)(model + 0x14) = *(SpawnSVec *)(model + 0x2C);
            }
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x1C) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x34) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x14) << 16;
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x20) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x38) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x16) << 16;
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x24) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x3C) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x18) << 16;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x54) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x5C) = 0;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x56) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x5E) = entry[7] << 4;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x58) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x60) = 0;
            (*(u8 **)(part + 0x4C))[0xD] = work[1];
        } else {
            Actor_free(work);
            for (i = 0; i < 4; i++) {
                Effect_free(*(u8 **)(part + 0x50 + i * 4));
            }
            return;
        }
    }
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s32 *)(part + 0x34) = 0;
    *(s32 *)(part + 0x38) = 0;
    *(s32 *)(part + 0x3C) = 0;
    *(s32 *)(part + 0x40) = 0;
    *(s32 *)(part + 0x44) = 0;
    *(s32 *)(part + 0x48) = 0;
    *(u16 *)part = 6;
    *(s32 *)(part + 4) = 0;
    *(s32 *)(part + 8) = 0;
    *(s32 *)(part + 0x14) = 0;
    *(s32 *)(part + 0x18) = 0;
    *(s32 *)(part + 0x28) = 0;
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = Actor_param_tbl[work[2]][8] << 4;
    *(u8 **)(work + 0x78) = D_8011DF24;
    *(s32 *)(work + 0x20) = (*(s16 *)(work + 0x16) = func_80048E6C(work)) << 16;
    work[8] = 1;
    if (work[0xF] & 0x40) {
        work[9] = 2;
    } else {
        work[9] = 0;
    }
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(work + 0x15E) = 0x4210;
}

M2C_UNK func_80107C28();
extern s32 (*Actor0E_act_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0E_play(UpdateActor *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u16 *, 0x328) & 2) {
        func_80107C28();
    }
    Actor0E_act_tbl[arg0->step](arg0);
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x332);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x332) = (s16) (temp_v0 - 1);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x328) & 8)) {
        func_80051B68(arg0, 3, -1, 0);
    }
}

void Effect_free(void *work);

/* Releases the actor and, unless flagged to keep them, its attached parts. */
void Actor0E_free(u8 *actor) {
    Actor_free(actor);
    if (!(actor[0xF] & 0x40)) {
        Effect_free(*(void **)(actor + 0x378));
        Effect_free(*(void **)(actor + 0x37C));
        if (!(actor[0xF] & 2)) {
            Actor_free(*(void **)(actor + 0x374));
            Effect_free(*(void **)(actor + 0x380));
            Effect_free(*(void **)(actor + 0x384));
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0E_act0(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x330) = 0;
    M2C_FIELD(arg0, u16 *, 0x36E) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36E) + 0x40) & 0xFFF);
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
}

/* Throws two fragments each time the spin reaches a quarter turn. */
void Actor0E_act2(u8 *actor) {
    u8 *work = actor + 0x328;
    u8 *shot;
    s16 i;

    *(s16 *)(actor + 0x330) = 0;
    switch (actor[0xA]) {
    case 0:
        *(u16 *)(actor + 0x36E) = (*(u16 *)(actor + 0x36E) + 0x40) & 0xFFF;
        if ((*(s16 *)(actor + 0x56) + *(u16 *)(actor + 0x36E)) & 0x3FF) {
            break;
        }
        actor[0xA] = 1;
        *(s16 *)(actor + 0x32C) = 0xF;
    case 1:
        if (--*(s16 *)(work + 4) >= 0) {
            break;
        }
        i = 0;
        do {
            shot = (u8 *)Shot_alloc();
            if (shot != 0) {
                shot[0] = 1;
                shot[2] = 9;
                shot[3] = 1;
                *(ActorVector *)(shot + 0x14) = *(ActorVector *)(actor + 0x14);
                *(ActorFixed *)(shot + 0x1C) = *(ActorFixed *)(actor + 0x1C);
                if (i != 0) {
                    *(u16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + *(u16 *)(work + 0x46) + 0x800) & 0xFFF;
                } else {
                    *(u16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + *(u16 *)(work + 0x46)) & 0xFFF;
                }
                Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(s16 *)(shot + 0x64), 0x600, -0x7C0, 0);
            }
        } while (++i < 2);
        actor[0xA] = 0;
        break;
    }
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
}

#include "stage_w4_drop_vec.h"

/* Jumps with a trail, lands, and then removes itself and its parts. */
void Actor0E_act1(u8 *work) {
    u8 *state = work + 0x328;
    u8 *effect;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(work + 0x46) = -0x1E;
        *(s16 *)(work + 0x4E) = 3;
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x41;
            *(DropVec *)(effect + 0x38) = *(DropVec *)(work + 0x180);
        }
        *(s8 *)(work + 0xFB) = -1;
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 0xA;
        *(u16 *)(work + 0x328) = (*(u16 *)(work + 0x328) & 0xFFFB) | 8;
    case 1:
        if (--*(s16 *)(state + 4) < 0) {
            work[0xA] = 2;
            work[0] &= 0xFD;
            work[0xF] |= 4;
            effect = (u8 *)Effect_alloc();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                *(DropVec *)(effect + 0x38) = *(DropVec *)(work + 0x188);
            }
            func_80047148(work, work + 0x180);
            if (!(work[0xF] & 0x42)) {
                (*(u8 **)(state + 0x4C))[8] = 4;
            }
        } else {
            Obj_move_by_heading(work, 0, *(s16 *)(work + 0x46) << 4, 0);
            *(s16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
            func_8004B414((UpdateActor *)work);
            break;
        }
    case 2:
        if (!(work[0xF] & 0x40)) {
            if (work[0xF] & 2) {
                Actor_free(work);
                Effect_free(*(void **)(state + 0x50));
                Effect_free(*(void **)(state + 0x54));
            }
        } else {
            Actor_free(work);
        }
        break;
    }
}

/* Takes the pending hit, plays its sound and reports it handled. */
M2C_UNK func_80107C28(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x33C);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0) {
        if (hit & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            if ((s16)(*(u16 *)(actor + 0x6E) -= damage) <= 0) {
                actor[9] = 1;
                *(u16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x328) &= 0xFFFD;
                Sound_call2(0xA2, actor + 0x14);
            } else {
                Sound_call2(0xA0, actor + 0x14);
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

extern s32 (*Actor13_r1_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor13_r1_main(void *arg0) {
    Actor13_r1_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

#include "stage_w5_rect_80107d28.h"
extern u8 D_8011DF4C[];
extern u8 D_8011DF58[];
void Actor13_r1_play(u8 *);

/* Sets up the actor and its attached part, then places the part. */
void Actor13_r1_init(u8 *actor) {
    u8 *part = actor + 0x348;
    Rect_80107D28 saved;

    actor[0] |= 2;
    if (actor[3] != 0) {
        Obj_model_set(actor, (s32)(actor + 3));
    } else {
        Obj_model_set(actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)part |= 2;
    *(s32 *)(part + 4) = 0;
    *(s32 *)(part + 8) = 0;
    *(s32 *)(part + 0x14) = 0;
    *(s32 *)(part + 0x18) = 0;
    saved = *(Rect_80107D28 *)(actor + 0x1C);
    *(s16 *)(part + 0x34) = 0x5905;
    *(s16 *)(part + 0x38) = 0x26A2;
    *(s16 *)(part + 0x36) = 0;
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = D_8011DF4C;
    *(u8 **)(actor + 0x10) = D_8011DF58;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0x14, 0);
    Actor13_r1_play(actor);
}

extern void (*Actor13_r1_act_tbl[])();

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 seed;
    /* 0x04 */ u8 pad04[8];
    /* 0x0C */ ActorVector shadow;
    /* 0x14 */ s32 shadowWork;
} Body_80107E54;

/* Updates the actor: runs its step, moves on when the step is done, plays its animation and draws its shadow. */
void Actor13_r1_play(u8 *arg0) {
    UpdateActor *actor = (UpdateActor *)arg0;
    Body_80107E54 *body;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    Actor13_r1_act_tbl[actor->step](actor);
    body = (Body_80107E54 *)((u8 *)actor + 0x348);
    if (body->flags & 1) {
        switch (actor->step) {
        case 2:
            Actor_free(actor);
            Sce_flag_on(0xC);
            break;
        case 0:
            actor->step = 1;
            break;
        case 1:
            actor->step = 2;
            break;
        }
        *(s16 *)((u8 *)actor + 0xA) = 0;
        body->flags &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->flags & 1) {
        func_80051B68(actor, 3, -1, 0);
    }
    if ((actor->flags & 1) && (body->flags & 2)) {
        body->shadow = actor->pos;
        body->shadow.y -= 0x50;
        Hit_sphere_add(&body->shadow, 0x50, 0, 0x8000, actor->x1, &body->shadowWork, 0x4000000, 0x800000, 0x80);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor13_r1_free alone has 144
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

void Actor13_r1_free(void) {
    Actor_free();
}

extern s32 Actor_live_bits;
extern s32 Moji_flag;
s32 Sce_flag_off(s32);
void MojiTaskExec2(s32, s32);

typedef struct {
    u8 pad0[2];
    u8 kind;
    u8 pad3[0x14 - 3];
    s16 x, y, z;
    u8 pad1A[0x3C0 - 0x1A];
} Prop_801080B8;
typedef struct {
    s8 x, z;
    u8 width, depth;
} Zone_801080B8;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 wait;
    u8 pad6[0x14 - 6];
    s32 hit;
} Work_801080B8;
extern Prop_801080B8 Actor_pool[];
extern Zone_801080B8 D_8011DF64;

/* Guard of a zone: notes whether a prop stands in it, and speaks when the player touches or hits it, enters or leaves. */
void Actor13_r1_act0(u8 *actor) {
    u8 *player = Player_work;
    Work_801080B8 *work = (Work_801080B8 *)(actor + 0x348);
    Prop_801080B8 *prop;
    u8 step;
    s16 i;
    s32 dx, dz;

    step = actor[0xA];
    switch (step) {
    case 0:
        actor[0xA] = step + 1;
        actor[0xAC] = 0x14;
        work->wait = 0x3C;
    case 1:
        for (i = 0, prop = Actor_pool; i < 0x10; i++, prop++) {
            if ((Actor_live_bits & (0x80000000U >> i)) && prop->kind != 0x13 &&
                (u8)((prop->x >> 9) - D_8011DF64.x) < D_8011DF64.width &&
                (u8)((prop->z >> 9) - D_8011DF64.z) < D_8011DF64.depth) {
                break;
            }
        }
        if (i == 0x10) {
            work->flags |= 8;
        } else {
            work->flags &= 0xFFF7;
        }
        if (work->wait) {
            work->wait--;
        }
        dx = (*(s16 *)(player + 0x14) >> 9) - D_8011DF64.x;
        dz = (*(s16 *)(player + 0x18) >> 9) - D_8011DF64.z;
        if (*(u8 **)(player + 0x184) == actor) {
            *(u8 **)(player + 0x184) = 0;
            if (work->flags & 8) {
                if (Moji_flag >= 0) {
                    Sce_flag_on(0x60C);
                    *(s16 *)(actor + 0x56) = 0x5D4;
                }
            } else {
                if (Moji_flag >= 0) {
                    work->wait = 0x1C2;
                    MojiTaskExec2(4, *(s8 *)(actor + 0xC) + 4);
                }
            }
        } else if (work->hit & 0xFFFFFF) {
            if (Moji_flag >= 0) {
                work->wait = 0x1C2;
                MojiTaskExec2(4, *(s8 *)(actor + 0xC) + 5);
            }
        } else if ((u32)dx >= D_8011DF64.width || (u32)dz >= D_8011DF64.depth) {
            if (work->wait == 0) {
                work->wait = 0x1C2;
                work->flags &= 0xFFFB;
                MojiTaskExec2(4, *(s8 *)(actor + 0xC));
            }
        } else {
            if (!(work->flags & 4)) {
                work->flags |= 4;
                Sce_flag_off(0x60A);
                Sce_flag_off(0x60B);
                MojiTaskExec2(4, *(s8 *)(actor + 0xC));
            }
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK func_80063BC8(void *, M2C_UNK, M2C_UNK, s32);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor13_r1_act1(void *arg0) {
    s32 temp_a0;
    u8 temp_a0_2;
    u8 temp_a1;

    temp_a1 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_a0 = temp_a1 & 0xFF;
    switch (temp_a0) {                              /* irregular */
    case 0:
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 0xA4);
        if ((temp_a0_2 == 0xF) || (temp_a0_2 == 0x23)) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a1 + 1);
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
            func_80063BC8(arg0 + 0x14, 2, 0, M2C_FIELD(arg0, s8 *, 0xC) + 6);
            return;
        }
        return;
    case 1:
        if (Moji_flag >= 0) {
            M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 1);
        }
        break;
    }
}

#include "stage_w6_charge.h"
extern W6Kind108430 D_8011DF68[];
extern W6Spot108430 D_8011E968;
extern W6Fix108430 D_8011E970;
extern s16 D_8011E96A;
extern s16 D_8011E96C;

/* Charges around the area, dropping embers until it reaches its mark. */
void Actor13_r1_act2(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *effect;
    s32 flags;
    s32 dx;
    s32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x44) = 0x180;
        *(s16 *)(actor + 0x46) = 0x180;
        *(s16 *)(actor + 0x4E) = 0xC0;
        *(s16 *)(state + 4) = 8;
        Sce_flag_on(0x60D);
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)(state + 0x34), *(s16 *)(actor + 0x56), 0x60)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
        flags = func_8004B414((UpdateActor *)actor);
        if (*(s16 *)(actor + 0x16) != *(s16 *)(actor + 0x2E)) {
            *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        }
        if (flags & 0x1000) {
            if (*(s16 *)(actor + 0x46) != 0x180) {
                Sound_call(0x117, 0, 0);
            }
            *(s16 *)(actor + 0x46) = 0x180;
        }
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(state + 0x34);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(state + 0x38);
        if (*(s16 *)(state + 4) == 0 || --*(s16 *)(state + 4) == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect != NULL) {
                s32 angle;
                s32 drop;

                effect[0] = 3;
                effect[2] = 0x83;
                effect[3] = 0;
                D_8011E968 = *(W6Spot108430 *)(actor + 0x14);
                D_8011E970 = *(W6Fix108430 *)(actor + 0x1C);
                drop = rand();
                angle = *(s16 *)(actor + 0x56);
                Vec_move_by_heading(&D_8011E968, &D_8011E970, (angle + 0x800) & 0xFFF,
                              D_8011DF68[*(u16 *)(state + 2) & 3].a, -((drop & 0x1F) << 4),
                              D_8011DF68[*(u16 *)(state + 2) & 3].b);
                *(s16 *)(effect + 0x1C) = D_8011E968.x;
                *(s16 *)(effect + 0x1E) = D_8011E96A;
                *(s16 *)(effect + 0x20) = D_8011E96C;
            }
        }
        if (dx * dx + dz * dz < 0x800) {
            *(u16 *)state |= 1;
        }
        break;
    }
    if (*(s8 *)(actor + 0xA6) == 1) {
        Sound_call(0x116, 0, 0);
    }
}

extern s32 (*Actor19_mode_tbl[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void Actor19_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x34a) = rand();
    Actor19_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 4)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x30, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 D_8011DFAC[];

/* Sets up the actor; it starts differently depending on its kind and event flag. */
void Actor19_init(u8 *work) {
    s32 height;
    s32 hp;
    u8 **table;

    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(u16 *)(work + 0x348) = 0xE;
    *(s32 *)(work + 0x34C) = 0;
    *(s32 *)(work + 0x350) = 0;
    table = (u8 **)(work[2] * 4 + (s32)Actor_param_tbl);
    *(s32 *)(work + 0x35C) = 0;
    *(s32 *)(work + 0x360) = 0;
    Sight_probe_init(work + 0x36C, (*table)[0xF], -0x60);
    *(u16 *)(work + 0x37C) = *(u16 *)(work + 0x1A);
    *(s16 *)(work + 0x37E) = 4;
    *(s16 *)(work + 0x1A) = 0;
    hp = Actor_param_tbl[work[2]][8];
    *(u8 **)(work + 0x78) = D_8011DFAC;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = hp;
    switch (work[3]) {
    case 0:
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        if (!Sce_flag_test(*(u16 *)(work + 0x37C))) {
            work[8] = 1;
            work[9] = 4;
            work[0xA] = 0xFF;
            work[0xB] = 0;
            work[0] &= 0xFD;
            Obj_anim_set(work, 0, 0);
            *(u16 *)(work + 0x348) = (*(u16 *)(work + 0x348) | 0x40) & 0xFFF9;
            break;
        }
    default:
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        work[8] = 1;
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        *(s16 *)(work + 0x66) = 0;
        break;
    }
    *(s16 *)(work + 0x15E) = 0x4210;
}

void func_80047148(void *, void *);
s32 func_80109BB8(u8 *work);
s32 func_80109C94(u8 *actor);

typedef struct { s16 x, y, z, pad; } Vec_80104BE4;
typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec_80104BE4 pos;
} Effect_80104BE4;
typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x18];
    u8 sight[0x12];
    s16 fuse;
} Work_80104BE4;
typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[8];
    Vec_80104BE4 pos;
    u8 pad1C[0x164];
    u8 centre[0x1C8];
    Work_80104BE4 work;
} Actor_80104BE4;

/* Runs one frame of the enemy: looks for the player, runs its routine, picks the next one and burns its fuse. */
void Actor19_play(void *arg) {
    extern void (*Actor19_act_tbl[])();
    Actor_80104BE4 *actor = arg;
    Work_80104BE4 *work = &actor->work;
    Effect_80104BE4 *effect;

    if (work->flags & 0x20) {
        if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
            work->flags |= 0x10;
        } else {
            work->flags &= 0xFFEF;
        }
    }
    if (work->flags & 2) {
        ((void (*)(void *))func_80109C94)(actor);
    }
    Actor19_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 4:
            actor->routine = 3;
            break;
        case 5:
            actor->routine = 3;
            break;
        case 3:
            if (work->flags & 0x10) {
                actor->routine = 2;
            } else {
                ((void (*)(void *))func_80109BB8)(actor);
            }
            break;
        default:
            ((void (*)(void *))func_80109BB8)(actor);
            break;
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if ((work->flags & 0x80) && --work->fuse < 0) {
        effect = ((void *(*)(void))Effect_alloc)();
        if (effect != 0) {
            effect->kind = 5;
            effect->size = 0x80;
            effect->look = 0x41;
            effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *))func_80047148)(actor, actor->centre);
        ((void (*)(s32, void *))Sound_call2)(0xA1, actor->centre);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor19_free alone has 144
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

void Actor19_free(void) {
    Actor_free();
}

#include "stage_w3_timer.h"

/* Runs a short timed state and raises the done flag. */
void Actor19_act0(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        timer->time = 0x3C;
        timer->step = 0;
        timer->flags &= 0xFFDF;
    case 1:
        if (--timer->time < 0) {
            timer->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_step_back.h"
#define W4S ((StepBackActor *)work)
/* Walks the actor forward, turning back at walls and ledges. */
void Actor19_act1(u8 *work) {
    u8 *state = work + 0x348;
    s32 hit;
    s32 drop;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(work + 0x44) = 0x30;
        *(s16 *)(work + 0x4C) = 4;
        *(s16 *)(work + 0x34C) = 0x32;
        *(s16 *)(work + 0x34E) = 0x19;
        *(s16 *)(work + 0x350) = 0;
        *(u16 *)(work + 0x348) &= 0xFFDF;
    case 1:
        if (--*(s16 *)(state + 6) < 0) {
            *(s16 *)(state + 6) = 0x19;
            *(s16 *)(work + 0x44) = 0x30;
        }
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), 0, 0);
        *(s16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        hit = func_8004B414(work);
        W4S->pos.y = func_80048E6C(work);
        W4S->fpos.y = W4S->pos.y << 16;
        if (hit & 0xF00) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        drop = W4S->pos.y - W4S->prevPos.y;
        if (drop > 0x20) {
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
            work[9] = 4;
            *(s16 *)(work + 0xA) = 0;
            return;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && W4S->prevPos.y - W4S->pos.y > 0x20)) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        if (--*(s16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

#include "stage_w5_vec.h"

/* Walks toward the player, turning back at walls and ledges. */
void Actor19_act2(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *player = Player_work;
    s32 hit;
    s32 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        *(u16 *)(actor + 0x44) = 0x100;
        *(u16 *)(actor + 0x4C) = 0x10;
        *(s16 *)(actor + 0x34C) = 0xC;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)(actor + 0x44) = 0x100;
            *(s16 *)(st + 4) = 0xC;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x30)) & 0xFFF;
        Obj_move_by_heading(actor, actor[0xA6], 0, 0);
        *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        if (hit & 0xF00) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
        }
        if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20) {
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
            actor[9] = 4;
            *(u16 *)(actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        if ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0 && *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20) || (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0 && *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20)) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
        }
        if (*(u32 *)(actor + 0x80) <= 0x1E847) {
            if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x40, player + 0x1C, *(s16 *)(player + 0x56), 0x400) != 0) {
                actor[9] = 5;
                *(u16 *)(actor + 0xA) = 0;
                actor[0xAC] = actor[0xAD];
                break;
            }
        }
        if (!(*(u16 *)st & 0x10)) {
            *(u16 *)st = (*(u16 *)st | 1) & 0xFFDF;
        }
        break;
    }
}

RODATA_WORDS(D_8010014C, "0x00000000, 0x00000000");
extern void Sight_probe_reset(u8 *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801053B8;
typedef struct { s32 x, y, z, pad; } Vec32_801053B8;

typedef struct {
    u16 flags, random;
    s16 timer, count, step;
    u8 padA[0x1A];
    u8 effect[8];
} Work_801053B8;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[9];
    Vec16_801053B8 pos;
    Vec32_801053B8 fixed;
    Vec16_801053B8 prevPos;
    Vec32_801053B8 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_801053B8 work;
} Actor_801053B8;

#define ABS_801053B8(x) ((x) < 0 ? -(x) : (x))

/* A jump back, a few poses of random length and a step forward again. The
   actor poses fewer times when it faces the player. A move that would climb
   or drop more than 0x20 is undone. */
void Actor19_act3(void *arg) {
    Actor_801053B8 *actor = arg;
    Work_801053B8 *work = &actor->work;
    Actor_801053B8 *player = (Actor_801053B8 *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 7;
        work->timer = 0xC;
        work->step = 0;
        ((void (*)(void *))Sight_probe_reset)(work->effect);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action = (work->random & 1) + 0xC;
            work->timer = 6;
            work->flags |= 0x20;
        } else {
            if (work->timer >= 3) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x50, 0, 0);
                ((s32 (*)(void *))func_8004B414)(actor);
                actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
                actor->fixed.y = actor->pos.y << 16;
                if (ABS_801053B8(actor->pos.y - actor->prevPos.y) > 0x20) {
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->action += 2;
            work->timer = (work->random & 7) + 8;
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fixed, actor->angle, 0x400, &player->fixed, player->angle, 0x800)) {
                work->count = (work->random & 3) + 1;
            } else {
                work->count = (work->random & 7) + 3;
            }
        } else {
            break;
        }
    case 3:
        if (--work->timer < 0) {
            if (--work->count < 0) {
                actor->stage = 4;
                actor->action += 2;
                work->timer = 0xD;
            } else {
                actor->action ^= 1;
                work->timer = (work->random & 7) + 7;
                break;
            }
        } else {
            if (work->flags & 0x10) {
                work->count = 0;
            }
            break;
        }
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x33, 0, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_801053B8(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_801053B8

#include "stage_hop_debris.h"

/* Debris that waits for its flag, then hops and settles. */
void Actor19_act4(u8 *actor) {
    HopDebris *debris = (HopDebris *)(actor + 0x348);
    s32 hit;

    switch (actor[0xA]) {
    case 0xFF:
        if (Sce_flag_test(*(u16 *)(actor + 0x37C)) == 0) {
            break;
        }
        actor[0] |= 2;
        *(u16 *)(actor + 0x348) |= 6;
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        if (debris->flags & 0x40) {
            *(s16 *)(actor + 0x44) = (debris->random & 3) << 7;
            *(s16 *)(actor + 0x46) = (-(debris->random & 0x30) + 1) << 4;
            *(s16 *)(actor + 0x4E) = (((debris->random >> 3) & 6) + 1) << 4;
            debris->flags &= 0xFFBF;
        } else {
            *(s16 *)(actor + 0x44) = 0x200;
            *(s16 *)(actor + 0x46) = -0x100;
            *(s16 *)(actor + 0x4E) = 0x40;
            *(u16 *)(actor + 0x56) &= 0xFFF;
        }
        debris->timer = 0x10;
        debris->bounces = 0;
        debris->unk08 = 0;
        debris->flags &= 0xFFD7;
    case 2:
        if ((s16)--debris->timer < 0) {
            actor[0xA] = 1;
            *(s16 *)(actor + 0x44) = 0x88;
            *(s16 *)(actor + 0x46) = -0xF0;
            *(s16 *)(actor + 0x4E) = 0x30;
        }
    case 1:
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        hit = func_8004B414(actor);
        if (hit & 0xF00) {
            *(s16 *)(actor + 0x44) = 0;
        }
        if (hit & 0x1000) {
            if ((s16)++debris->bounces == 1) {
                actor[0xA] = 2;
                actor[0xAC] = 5;
                *(s16 *)(actor + 0x44) = 0xF0;
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x4E) = 0;
                debris->timer = 2;
            } else {
                debris->flags |= 9;
            }
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80105974;
typedef struct { s32 x, y, z, pad; } Fine_80105974;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
} Move_80105974;

typedef struct {
    u16 flags, seed;
    s16 timer, pad6, pause;
    u8 padA[0xA];
    s32 hit;
} Work_80105974;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[6];
    u8 stage, step, count;
    u8 padC[8];
    Vec16_80105974 pos;
    Fine_80105974 fine;
    Vec16_80105974 oldPos;
    Fine_80105974 oldFine;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_80105974 work;
} Actor_80105974;

/* A leap: crouches back, jumps, falls along a curve until it lands, then
   slides to a stop. A step that would change the ground height by more than
   0x20 is taken back; hitting something in the air turns the actor round. */
void Actor19_act5(void *arg) {
    Actor_80105974 *actor = arg;
    Work_80105974 *work = &actor->work;
    s32 hit;
    s32 y;

    if (work->hit & 0x2000000) {
        work->pause = 0;
    }
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 7;
        work->timer = 9;
        work->pause = (*(Move_80105974 ***)&Actor_param_tbl)[actor->moveSet]->pause;
        work->flags &= ~0x20;
    case 1:
        if (--work->timer < 0) {
            actor->step = 2;
            actor->action = 8;
            work->timer = 0xB;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x50, 0, 0);
            ((s32 (*)(void *))func_8004B414)(actor);
            y = ((s32 (*)(void *))func_80048E6C)(actor);
            actor->pos.y = y;
            actor->fine.y = y << 16;
            if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
                actor->pos = actor->oldPos;
                actor->fine = actor->oldFine;
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->step = 3;
            actor->action = 9;
            work->timer = -3;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x640, -0x5A0, 0);
            ((s32 (*)(void *))func_8004B414)(actor);
            ((void (*)(s32, void *))Sound_call2)(0xBA, &actor->pos);
        }
        break;
    case 3:
        work->timer++;
        if (work->timer < 0) {
            actor->pos.y -= work->timer * work->timer * 4;
        } else {
            actor->pos.y += work->timer * work->timer * 4;
        }
        actor->fine.y = actor->pos.y << 16;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x370, 0, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit & 0xF00) {
            actor->speed = 0;
        }
        if (hit & 0x1000) {
            actor->step = 4;
            actor->action = 0xA;
            work->timer = 0xA;
            work->pause = 0;
        }
        if (work->hit & 0x2000000) {
            actor->stage = 4;
            *(s16 *)&actor->step = 0;
            actor->angle = (actor->angle + 0x800) & 0xFFF;
            work->pause = 0;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xA0, 0, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        y = ((s32 (*)(void *))func_80048E6C)(actor);
        actor->pos.y = y;
        actor->fine.y = y << 16;
        if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
            actor->pos = actor->oldPos;
            actor->fine = actor->oldFine;
        }
        if (--work->timer <= 0) {
            work->flags |= 1;
        }
        break;
    }
}

extern u8 D_8011DFB8[];

/* Picks the actor's next move from a random roll. */
s32 func_80109BB8(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = *(u16 *)(work + 0x34A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011DFB8[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 1;
    switch (i) {
    case 0:
        work[9] = 3;
        break;
    case 1:
        *(s16 *)(work + 0x66) = 0;
    case 2:
        *(s16 *)(work + 0x66) = 0x10;
        break;
    case 3:
        *(s16 *)(work + 0x66) = -0x10;
        break;
    }
    return 1;
}

#include "stage_effect_pos.h"
extern EffectPos D_80100180;
M2C_UNK Sound_call2(M2C_UNK, void *);
s32 Vec_heading(void *, void *);

/* Applies a pending hit: takes damage, builds up stagger and turns the actor to react. */
s32 func_80109C94(u8 *actor) {
    EffectPos spot = D_80100180;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;
    s16 turn;

    damage = hit & 0xFFFFFF;
    if (damage) {
        if (hit & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFD) | 0x88;
                damage = Actor_param_tbl[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x348) & 8) {
                *(u16 *)(actor + 0x352) += damage;
                if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                    if (*(u16 *)(state + 0x22) & 1) {
                        angle = Vec_heading(actor + 0x14, state + 0x1C);
                        turn = angle;
                        if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                            /* The nested loops only weigh this use, which puts turn in a0. */
                            do { do { *(s16 *)(actor + 0x56) = turn; } while (0); } while (0);
                        } else {
                            *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        *(u16 *)(actor + 0x56) = Vec_heading(&spot, state + 0x1C);
                    }
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    *(u16 *)(state + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            } else {
                if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            }
            *(u16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

extern void (*D_8011DFBC[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8011DFBC[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *func_8010AB1C(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 D_8011DFD8[];
extern u8 D_8011DFE4[];

/* Initialises the actor, its trail point offset and its health-like value. */
void func_80109FA0(u8 *actor) {
    Bytes8_80106974 out;
    s32 value;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(void **)(actor + 0x78) = D_8011DFE4;
    *(void **)(actor + 0x10) = D_8011DFD8;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    Sight_probe_init(actor + 0x328, 0, -0x60);
    func_8010AB1C(&out, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = out;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    value = Actor_param_tbl[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = value;
    *(s16 *)(actor + 0xB0) = value;
    *(s16 *)(actor + 0xB2) = value;
}

RODATA_FILE(03);
RODATA_WORDS(D_80100180, "0x00000000, 0x00000000");
s32 func_8010A9D0(void *arg0);
s32 func_8010AA1C(u8 *actor);
s32 func_80042238(u8 *);
void func_80042314(u8 *);
void func_8005C150(s32, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80106B10;

/* A character who gives the player something when spoken to. Each value of
   actor[8] is one step: get ready, wait until the player talks to it, freeze
   the player, play the hand-over, give the thing, talk again, let go.
   What is given comes from three bytes of the actor: 0xD says what kind (none,
   a plain thing, or with bit 0x80 an amount of money whose low byte is 0xE),
   0xE which one, and 0xC the scenario flag that is set afterwards.
   `kind` and `item` are one-byte variables that are also tested as whole
   numbers; the compiler keeps a second copy of each (the `move` after the
   `lb`) and sets aside eight bytes of stack for each. A draft that needs a
   spare array to reach the frame size is missing a variable like these. */
void func_8010A13C(u8 *actor) {
    TalkState_80106B10 *state = (TalkState_80106B10 *)(actor + 0x308);
    u8 *player = Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor[8]) {
    case 0:
        func_80109FA0(actor);
        actor[8]++;
    case 1:
        if (func_8010A9D0(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor[8]++;
    case 2:
        if (*(u8 **)(player + 0x184) == actor) {
            if (func_8010AA1C(actor) & 0xFF) {
                actor[8]++;
            } else {
                *(u8 **)(player + 0x184) = NULL;
            }
        }
        break;
    case 3:
        if (func_80042238(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0x448] = 0x30;
            *(s32 *)(player + 0xC) = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor[0] |= 1;
            actor[6] |= 1;
            actor[8]++;
        }
        break;
    case 4:
        actor[8]++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, actor + 0x14);
        } else {
            actor[8]++;
        }
        actor[8]++;
        break;
    case 7:
        if (func_8010A9D0(actor) & 0xFF) {
            kind = actor[0xD];
            if (kind == 0) {
                func_80063BC8(actor + 0x14, 2, 0, (s8)actor[0xE]);
            } else if (kind == 1) {
                func_80063BC8(actor + 0x14, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | actor[0xE]) * 10;
                func_8005C150(2, 1, amount / 10, 0);
                Sce_flag_on((s8)actor[0xC] + 0x400);
            } else {
                item = actor[0xE];
                if (item == -1) {
                    func_8005C150(2, 2, 0, 0);
                } else {
                    if ((s8)actor[0xC] == 0x40 || (s8)actor[0xC] == 0x42) {
                        func_80063BC8(actor + 0x14, 2, 0, 0xC);
                    } else {
                        func_8005C150(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)actor[0xC] + 0x400);
                    player[0x448] = 0x35;
                }
            }
        } else {
            func_8005C150(2, 2, 0, 0);
        }
        actor[8]++;
        break;
    case 8:
        if (!(Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, actor + 0x14);
            } else {
                actor[8]++;
            }
            actor[8]++;
        }
        break;
    case 6:
    case 9:
        if ((s8)actor[0xA7] < 0) {
            actor[8]++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        func_80042314(player);
        *(u8 **)(player + 0x184) = NULL;
        player[0] |= 2;
        state->flags &= 0xFFFD;
        actor[8] = 1;
        break;
    }
    func_80051B68((void *)actor, 1, 0, 0);
    Hit_sphere_add(actor + 0x14, 0x28, 0, 0x8000, actor[1], &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

/* Actor update: records the previous action, runs the state routine, then sends the sprite and clears a timer. */
s32 Sight_probe_check(void *, UpdateActor *);
extern s32 (*D_8011DFC4[])();

void func_8010A574(UpdateActor *arg0) {
    u8 *s1;
    u16 flags;

    arg0->prevAction = arg0->action;
    s1 = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (Sight_probe_check((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)s1 | 1;
        } else {
            flags = *(u16 *)s1 & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    D_8011DFC4[arg0->routine](arg0);
    if (arg0->routine == 0) {
        func_80051B68(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(s1 + 8, *(s16 *)(s1 + 0x16), 0, 0x8000, arg0->x1, s1 + 0x18, *(s32 *)(s1 + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        Obj_anim_step(arg0);
    }
    *(s32 *)(s1 + 0x18) = 0;
}

s32 MojiTaskExec();
extern s32 D_8008CE74;

typedef struct {
    s32 unk0;
    s32 item;
} Work_80107060;

typedef struct {
    u8 pad0[8];
    u8 state, step;
    u8 timer;
    u8 padB[0x14 - 0xB];
    s16 pos[4];
    u8 pad1C[0x308 - 0x1C];
    Work_80107060 work;
} Actor_80107060;

typedef struct {
    u8 pad0[0x184];
    void *target;
} Player_80107060;

/* Picking up an item the player is standing at: wait until the player acts
   on it, show message 4 and play the pickup sound, then hand over to the
   item-taken state with a delay of 0x2D frames. */
void func_8010A68C(Actor_80107060 *actor) {
    Player_80107060 *player = (Player_80107060 *)&Player_work;
    Work_80107060 *work = &actor->work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))func_80109FA0)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
        actor->step++;
        break;
    case 1:
        if (player->target == actor) {
            if (((u8 (*)(void *))func_8010AA1C)(actor) != 0) {
                actor->step++;
            } else {
                player->target = NULL;
            }
        }
        break;
    case 2:
        actor->step++;
        break;
    case 3:
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&D_8008CE74, -1);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        ((s32 (*)(s32, void *))Sound_call2)(0x103, actor->pos);
        actor->step++;
    case 4:
        player->target = NULL;
        actor->timer = 1;
        actor->step++;
        break;
    case 5:
        actor->timer--;
        if (actor->timer == 0) {
            actor->state = 1;
            actor->step = 0;
            actor->timer = 0x2D;
            work->item = 0x48C0002;
        }
        break;
    }
}

M2C_UNK func_8010AAB4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A7EC(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, u8 *, 9);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (temp_v0 + 1);
        /* fallthrough */
    case 1:
        temp_v0_2 = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = temp_v0_2;
        if (!(temp_v0_2 & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    func_8010AAB4();
}

// Three rounds of: wait for the check to pass, then count four frames down. Then back to routine 1.
void func_8010A85C(u8 *work) {
    u16 *state = (u16 *)(work + 0x308);

    switch (work[9]) {
    case 0:
        if (*state & 1) {
            work[9]++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (func_8010ABFC(work) & 0xFF) {
            work[0xA] = 4;
            work[9]++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work[0xA]--;
        if (work[0xA] == 0) {
            work[9]++;
        }
        break;
    case 7:
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0x1E;
        break;
    }
    func_8010AAB4(work);
}

void func_80047148(void *, void *);

/* Leaves an effect at the actor's anchor and removes the actor. */
void func_8010A938(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x310);
        func_80047148(actor, actor + 0x14);
        Actor_free(actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_8010A9B0 alone has 144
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

void func_8010A9B0(void) {
    Actor_free();
}

/* True while the flag is clear and the slot is used. */
s32 func_8010A9D0(void *arg0) {
    if (Sce_flag_test(*(s8 *)((u8 *)arg0 + 0xC) + 0x400) == 0) {
        if (*(s8 *)((u8 *)arg0 + 0xE) != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

extern u8 Player_aim_point[];
extern s32 Obj_aim_bearing_flags(u8 *, u8 *, s16 *, u8 *);

/* Records the positions and reports whether the probe around the player is clear. */
s32 func_8010AA1C(u8 *actor) {
    u8 out[16];
    s16 size[4];

    *(EffectVecS *)(actor + 0xC4) = *(EffectVecS *)(actor + 0x180);
    *(EffectVecS *)Player_aim_point = *(EffectVecS *)&Player_pos;
    size[0] = 2;
    size[1] = 9;
    size[2] = 4;
    if (Obj_aim_bearing_flags(actor, Player_work, size, out) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes the damage of a hit and starts the death step when empty. */
M2C_UNK func_8010AAB4(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x320);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
        *(u16 *)(actor + 0x6E) -= damage;
        *(s16 *)(actor + 0x30A) = 0xA;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[8] = 4;
            actor[9] = 0;
        }
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat801074F0;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

// Rotate a local offset by a heading, mirroring it when the side is negative.
Bytes8_80106974 *func_8010AB1C(Bytes8_80106974 *out, s32 angle, s32 side, s32 height, s32 depth) {
    EffectVecS in;
    EffectVecS rotated;
    Mat801074F0 matrix;
    s16 x = side;
    s16 z = depth;
    s16 y = height;

    if (x < 0) {
        x = -x;
        z = -z;
        angle += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(angle, &matrix);
    ((s16 *) &in)[0] = z;
    ((s16 *) &in)[1] = y;
    ((s16 *) &in)[2] = -x;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_80106974 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Drops a pickup where the actor stood and sends the actor home. */
s32 func_8010ABFC(u8 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s8 *item;

    item = Shot_alloc();
    if (item != NULL) {
        item[0] = 3;
        item[2] = 6;
        item[3] = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        *(u16 *)(work + 0x16) -= 0x3C;
        *(HomeShortVec *)(item + 0x14) = *(HomeShortVec *)(work + 0x14);
        *(s32 *)(item + 0x1C) = *(s16 *)(item + 0x14) << 16;
        *(s32 *)(item + 0x20) = *(s16 *)(item + 0x16) << 16;
        *(s32 *)(item + 0x24) = *(s16 *)(item + 0x18) << 16;
        *(u16 *)(item + 0x64) = *(u16 *)(work + 0x56);
        *(s32 *)(item + 0x9C) = 0x20;
        *(s32 *)(item + 0xA0) = 0x10;
        *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
        *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
        Sound_call2(0xB2, work + 0x14);
    }
    return item != NULL;
}

extern void (*Actor37_mode_tbl[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010AD14;
typedef struct { s32 x, y, z, pad; } Vec32_8010AD14;

typedef struct {
    s8 red, green, blue, sounding;
} Glow_8010AD14;

typedef struct {
    u8 pad0[8];
    u32 hit;
} Work_8010AD14;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[0xB];
    Vec16_8010AD14 pos;
    Vec32_8010AD14 fixed;
    Vec16_8010AD14 prevPos;
    Vec32_8010AD14 prevFixed;
    u8 pad44[0x10];
    Vec16_8010AD14 angle, prevAngle;
    Glow_8010AD14 glow;
    u8 pad68[0x15E - 0x68];
    s16 color;
    u8 pad160[0x1DA - 0x160];
    s16 noise;
    u8 pad1DC[0x348 - 0x1DC];
    Work_8010AD14 work;
} Actor_8010AD14;

/* One frame of this actor: remember the old position and angles, run the
   current state, then for kind 2 start or stop the glow sound, hide the
   actor once the glow is gone, and flash it when it was hit. */
void Actor37_main(Actor_8010AD14 *actor) {
    Work_8010AD14 *work = &actor->work;
    Glow_8010AD14 *glow = &actor->glow;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevAngle = actor->angle;
    actor->color = 0x4210;
    actor->noise = ((s32 (*)(void))rand)();
    if (actor->kind == 2 && actor->state != 0) {
        actor->flags |= 2;
    }
    ((void (**)(void *))Actor37_mode_tbl)[actor->state](actor);
    if (actor->kind == 2 && actor->state != 0) {
        if (glow->sounding != 0 && glow->red == 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x190, &actor->pos);
            glow->sounding = 0;
        }
        if (glow->sounding == 0 && glow->red > 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x191, &actor->pos);
            glow->sounding = 1;
        }
        if ((actor->color & 0x8000) && glow->blue == 0) {
            actor->flags &= ~2;
        }
    }
    if (actor->kind == 2 && (work->hit & 0xFFFFFF)) {
        actor->color = 0x7FFF;
    }
    work->hit = 0;
}

extern u8 D_8011DFF0[];
void Obj_part_scale_init(void *);
void Actor37_play(void *);

/* Initialises the enemy from its kind table and picks its opening routine. */
void Actor37_init(u8 *actor) {
    u8 *state;

    Obj_part_scale_init(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_8011DFF0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    Sight_probe_init(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    Actor37_play(actor);
}

extern s16 Player_heading;
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Hit_side_calc(void *, void *, s32, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
void func_8010D4FC(UpdateActor *arg0);
void ApplyMatrix(void *, void *, void *);
extern void (*Actor37_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010B084;
typedef struct { s32 x, y, z, pad; } Vec32_8010B084;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_8010B084;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_8010B084;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_8010B084;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_8010B084 pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_8010B084;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_8010B084 pos;
    Vec32_8010B084 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_8010B084 turn;
    u8 pad67[0x6E - 0x67];
    s16 hp;
    u8 pad70[3];
    s8 x73;
    u8 pad74[0x80 - 0x74];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    u8 xA6;
    u8 padA7[0xAC - 0xA7];
    u8 action;
    u8 padAD[0xB2 - 0xAD];
    s16 prevHp;
    u8 padB4[0xC4 - 0xB4];
    Body_8010B084 body;
    u8 padCC[0x15E - 0xCC];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B084 x180;
    u8 pad188[8];
    Vec16_8010B084 part1;
    u8 pad198[8];
    Vec16_8010B084 part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_8010B084 hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_8010B084 touch;
} Actor_8010B084;

/* The whole frame of a large enemy.
   First what happened to it: a hit takes health, and then it dies, is knocked
   back (a heavy hit, or many light ones in a short time), flinches, or turns on
   the player. Without a hit, and while the player touches it, it picks what to
   do next from how far away and where the player is. Then the routine for the
   chosen step runs, and last the hit boxes for the next frame are handed to
   the engine: the body, and two more that follow two of its moving parts.
   Where a field is reached through `actor` and where through one of the four
   pointers into it is as the original has it; each choice shows in the base
   register of the instruction. */
void Actor37_play(void *arg) {
    Actor_8010B084 *actor = arg;
    Touch_8010B084 *touch = &actor->touch;
    Body_8010B084 *body = &actor->body;
    Hurt_8010B084 *hurt = &actor->hurt;
    Turn_8010B084 *turn = &actor->turn;
    u8 *player = Player_work;
    s32 damage;
    s32 angle;
    Vec16_8010B084 in;
    Vec32_8010B084 out;

    actor->body.flags &= 0xF7;
    if (Sight_probe_check(actor->touch.x20, (void *)actor) != 0) {
        actor->body.flags |= 8;
    }
    if (actor->hurt.cooldown != 0) {
        actor->hurt.cooldown--;
    }
    if (actor->hurt.taken != 0) {
        actor->hurt.taken--;
    }
    damage = actor->touch.hit & 0xFFFFFF;
    if (damage != 0) {
        if (actor->step == 1) {
            actor->hurt.hits++;
        }
        actor->prevHp = actor->hp;
        actor->hp -= damage;
        actor->hurt.taken += damage;
        if (actor->hp <= 0) {
            actor->step = 7;
            actor->body.flags &= 0xFD;
        } else {
            actor->x15E = 0x7FFF;
            if ((!(actor->body.flags & 0x10) && actor->hurt.taken >= Actor_param_tbl[actor->kind][9]) ||
                (actor->touch.hit & 0x20000000)) {
                if (actor->step != 5) {
                    Sound_call2(0xA2, &actor->pos);
                    body->flags = (body->flags | 0x10) & 0xDF;
                    hurt->taken = 0;
                    hurt->hits = 0;
                    hurt->cooldown = 0x1E;
                    actor->step = 6;
                    angle = Hit_side_calc(&actor->pos, touch->x10, actor->angle, 0);
                    actor->speed = 0xC0;
                    actor->rise = -0xC0;
                    body->flags &= 0xFD;
                    actor->angle = (angle + 0x800) & 0xFFF;
                    if (!(angle & 0xFFFF0000)) {
                        actor->stage = 0;
                        actor->action = 8;
                        Obj_anim_set(actor, 8, 0);
                    } else {
                        actor->stage = 1;
                        actor->action = 0xA;
                        Obj_anim_set(actor, 0xA, 0);
                    }
                }
            } else {
                Sound_call2(0xA0, &actor->pos);
                if (actor->hurt.cooldown != 0) {
                    if (actor->hurt.hits == 2 && actor->step != 5) {
                        actor->step = 5;
                        actor->stage = 0;
                        actor->action = 6;
                        Obj_anim_set(actor, 6, 0);
                        actor->body.flags |= 0x40;
                    }
                } else {
                    actor->hurt.cooldown = 0x1E;
                    actor->hurt.hits = 0;
                    if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) == 0 &&
                        actor->step != 8) {
                        actor->step = 6;
                        actor->stage = 4;
                        Vec_turn_step(&actor->pos, (void *)(player + 0x14), actor->angle, actor->touch.x3A);
                        actor->action = 0xD;
                        Obj_anim_set(actor, 0xD, 0);
                    }
                }
            }
        }
    } else if (actor->step != 2 && actor->step != 3 && actor->step != 4 && actor->step != 5 &&
               !(actor->body.flags & 0x10) && actor->step != 8) {
        if (actor->touch.x3E != 0) {
            actor->touch.x3E--;
        }
        if (actor->body.flags & 8) {
            if (actor->step != 1) {
                if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) != 0) {
                    if (actor->distance > 0x80000) {
                        actor->step = 1;
                        actor->stage = 0;
                    } else if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        touch->x3A = 0x80;
                    } else {
                        actor->step = 0;
                        actor->stage = 6;
                        if (!(body->flags & 0x80)) {
                            body->x7 = 0;
                            body->flags |= 0x80;
                        }
                        touch->x3A = 0x10;
                        if (actor->variant != 2 && !(body->flags & 1)) {
                            actor->step = 4;
                            actor->action = 5;
                            body->flags = (body->flags | 3) & 0x7F;
                            Obj_anim_set(actor, actor->action, 0);
                        }
                    }
                } else {
                    actor->step = 0;
                    actor->stage = 6;
                    if (!(actor->body.flags & 0x80)) {
                        actor->body.x7 = 0;
                        actor->body.flags |= 0x80;
                    }
                    actor->touch.x3A = 0x10;
                    if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        body->flags &= 0x7F;
                        touch->x3A = 0x80;
                    }
                }
            }
            if (actor->step == 0 && actor->stage == 6 && actor->action != 1) {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
            }
        } else if (actor->step == 0) {
            if (actor->stage == 6) {
                actor->speed = 0x50;
                actor->stage = 0;
                actor->xF = 0;
                actor->touch.x3D = 0x78;
                actor->touch.x3C = 0;
                actor->body.flags &= 0x7E;
            }
        }
    }
    Actor37_act_tbl[actor->step](actor);
    if (actor->xA6 & 4) {
        Sound_call2(0x159, &actor->pos);
    } else if (actor->xA6 & 8) {
        Sound_call2(0x15A, &actor->pos);
    }
    if (actor->step != 5 && actor->step != 6 && actor->step != 7) {
        func_8010D4FC((void *)actor);
    }
    if (actor->variant == 2) {
        if ((actor->x15E & 0x8000) && turn->x2 == 0) {
            actor->flags &= 0xFD;
        }
        if (!(actor->flags & 2)) {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0x80);
        } else {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
        }
    } else {
        touch->pos = actor->x180;
        Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
    }
    if (body->flags & 2) {
        in.x = 0;
        in.y = 0x4D0;
        in.z = -0x20;
        ApplyMatrix(actor->m228, &in, &out);
        touch->pos.x = actor->part1.x + out.x;
        touch->pos.y = actor->part1.y + out.y;
        touch->pos.z = actor->part1.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
        ApplyMatrix(actor->m268, &in, &out);
        touch->pos.x = actor->part2.x + out.x;
        touch->pos.y = actor->part2.y + out.y;
        touch->pos.z = actor->part2.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
    }
    if (actor->variant != 2 && (actor->flags & 2)) {
        Shadow_queue_obj((void *)actor, 0xA0, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor37_free alone has 144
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

void Actor37_free(void) {
    Actor_free();
}

/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 Game_stage_no;

void Actor37_mode3(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || Game_stage_no == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        Obj_anim_set(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        Obj_anim_step(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_8011E030[])(u8 *);
/* Run the current state, then fade the colour of variant 2. */
void Actor37_act0(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_8011E030[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 func_8010BE3C(void *);

/* Walk; turn around when blocked, or stop at the end of a walk cycle. */
void func_8010BB60(u8 *work) {
    s32 unused[1];

    if (M2C_FIELD(work, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(work, s16 *, 0x380) = (M2C_FIELD(work, u16 *, 0x56) + 0x800) & 0xFFF;
        work[0xA] = 5;
        if (M2C_FIELD(work, s16 *, 0x56) > M2C_FIELD(work, s16 *, 0x380)) {
            work[0xAC] = 0xE;
        } else {
            work[0xAC] = 0xD;
        }
        Obj_anim_set(work, work[0xAC], 0);
        func_8010BE3C(work);
        return;
    }
    Obj_move_by_heading((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(work, s8 *, 0x385) == 0) {
        if (M2C_FIELD(work, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(work, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(work, s8 *, 0xF) == 0) {
                    work[0x384]++;
                }
                if (work[0x384] != 1) {
                    work[0x385] = 0x78;
                    work[0xF] = 0;
                    return;
                }
            }
            work[0xA] = 3;
            M2C_FIELD(work, s8 *, 0xD) = -0x80;
            work[0xE] = 0;
            work[0xF] = 3;
            M2C_FIELD(work, ActorVector *, 0x378) = M2C_FIELD(work, ActorVector *, 0x14);
            M2C_FIELD(work, u16 *, 0x380) = M2C_FIELD(work, u16 *, 0x56);
            work[0x385] = 0xA;
            work[0x384] = 0;
        }
    } else {
        M2C_FIELD(work, s8 *, 0x385)--;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BCC8(void *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_v1 != ((M2C_FIELD(arg0, s16 *, 0x380) - 0x400) & 0xFFF)) {
            var_v0 = temp_v1 - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x56);
    if (temp_v1_2 == ((M2C_FIELD(arg0, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        M2C_FIELD(arg0, s8 *, 0x385) = 5;
    } else {
        var_v0 = temp_v1_2 + 0x40;
block_6:
        M2C_FIELD(arg0, s16 *, 0x56) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x56) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BD50(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x385) - 1;
    M2C_FIELD(arg0, u8 *, 0x385) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, u8 *, 0x385) = 0x78U;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFE);
        Obj_anim_set(arg0, 1, 0);
    }
}

/* Picks the turning motion from a status bit. */
void func_8010BDB4(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    Obj_anim_set(actor, actor[0xAC], 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE0C(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

/* Turns the actor toward its target angle in steps of 0x80. On arrival it goes back to its first step and pose. */
s32 func_8010BE3C(void *arg) {
    u8 *actor = arg;
    s16 heading = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x380);

    if (heading == target) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *)(actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *)(actor + 0x56) = heading + 0x80;
    }
    *(u16 *)(actor + 0x56) &= 0xFFF;
}

typedef struct {
    u8 pad00[3];
    u8 kind;
    u8 pad04[4];
    s32 id;
    u8 pad0C[8];
    s16 pos[4];
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    u16 angle;
    u8 pad58[0x72];
    u8 flags;
    u8 count;
} Actor_8010BED8;
typedef struct {
    u8 pad00[0x3A];
    s16 turn;
} Work_8010BED8;

/* Turns toward the target and walks. A type 6 actor of kind 2 does so for 180 frames, then goes to its next routine. */
void func_8010BED8(void *arg) {
    Actor_8010BED8 *actor = arg;
    Work_8010BED8 *work = (Work_8010BED8 *)((u8 *)arg + 0x348);

    if (actor->kind == 2 && (actor->id & 0xFFFF00) == 0x60000) {
        if (actor->count < 0xB4) {
            actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            actor->count++;
        } else {
            actor->count = 0;
            ((u8 *)actor)[9] = 1;
            ((u8 *)actor)[0xA] = 0;
            actor->flags &= 0x7F;
        }
    } else {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

typedef struct {
    u8 pad0[3];
    u8 variant;
    u8 pad4[6];
    u8 step;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0x15E - 0x67];
    s16 color;
    u8 pad160[0x387 - 0x160];
    s8 delay;
} Actor_8010BFE4;

/* Run the current step. Variant 2 then waits out its delay and fades its colour in. */
void Actor37_act1(void *arg) {
    extern void (*D_8011E04C[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    D_8011E04C[actor->step]();
    if (actor->variant == 2) {
        delay = actor->delay;
        if (delay == 0) {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
            actor->blue++;
            actor->color |= 0x8000;
            if (actor->blue >= 0x10) {
                s8 red;

                actor->color &= 0x7FFF;
                actor->blue = 0x10;
                red = actor->red;
                if (red != 0x10) {
                    actor->red = red + 4;
                    actor->green += 4;
                }
            }
        } else {
            actor->delay = delay - 1;
            actor->color = -0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        }
    }
}
#undef actor

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C0F4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

/* Turn toward the player until the wait ends, then start walking. */
void func_8010C144(u8 *work) {
    s8 state;

    M2C_FIELD(work, s8 *, 0x387) = 1;
    if (M2C_FIELD(work, s8 *, 0x385) != 0) {
        M2C_FIELD(work, s8 *, 0x385)--;
        M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(work + 0x14, &Player_pos, M2C_FIELD(work, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        state = 2;
        work[0xAC] = state;
        Obj_anim_set(work, 2, 0);
        if (work[3] == 2) {
            work[0x387] = 7;
            work[0x64] = 0;
            work[0x65] = 0;
            work[0x66] = 0;
        }
        M2C_FIELD(work, s16 *, 0x44) = 0x1E0;
        work[0xA] = state;
        M2C_FIELD(work, s16 *, 0x382) = 0x10;
    }
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
void func_8010BED8(void *);
void func_8010C37C(u8 *);
void Actor37_act2(void *);
extern u8 Player_pos_fixed[];
extern s16 Player_heading;
/* Watch for the player and pick the attack while the timer runs. */
void func_8010C20C(u8 *actor) {
    if ((Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, Player_pos_fixed, Player_heading, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            Obj_anim_set(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            func_8010C37C(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            Obj_anim_set(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = Actor_param_tbl[actor[2]][0xC];
            Actor37_act2(actor);
        } else {
            func_8010BED8(actor);
        }
    }
}

/* Turns back on hitting a wall, otherwise keeps moving. */
void func_8010C37C(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        func_8010BE3C(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C470(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

typedef struct {
    u8 pad0[0x3A];
    s16 delay;
    u8 pad3C[2];
    u8 count;
} Work_8010C4A4;

typedef struct {
    u8 pad0[6];
    u8 flags, hit;
} Body_8010C4A4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[0x39];
    s16 speedY;
    u8 pad46[0x1E];
    s8 red, green, blue;
    u8 pad67[0x3F];
    s8 frame, ended;
    u8 padA8[0x1C];
    Body_8010C4A4 body;
    u8 padCC[0x15E - 0xCC];
    s16 color;
    u8 pad160[0x348 - 0x160];
    Work_8010C4A4 work;
} Actor_8010C4A4;

/* Runs the opening animation. Kind 2 fades its colour in one step a frame.
   When the animation ends the actor goes to its next routine. */
void Actor37_act2(void *arg) {
    Actor_8010C4A4 *actor = arg;
    Work_8010C4A4 *work = &actor->work;
    Body_8010C4A4 *body = &actor->body;

    if (actor->frame == 0) {
        work->delay = 0x20;
        ((void (*)(void *))func_8010BED8)(actor);
    }
    if (actor->kind == 2) {
        actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->color |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->color &= 0x7FFF;
            actor->blue = 0x10;
            if (actor->red != 0x10) {
                actor->red += 4;
                actor->green += 4;
            }
        }
    }
    if (actor->ended == -1) {
        if (actor->kind != 2) {
            body->flags &= ~2;
            actor->speedY = 0x50;
            actor->routine = 0;
            work->delay = 0x10;
            work->count = 0x3C;
            body->hit = 0;
            body->flags |= 0x80;
        } else {
            actor->routine = 8;
            actor->stage = 0;
        }
    }
}

void Actor37_act3(u8 *work) {
    D_8011E060[work[0xa]](work);
}

/* Turns toward the target and starts the next animation once facing it. */
void func_8010C634(u8 *actor)
{
    s16 delta;

    delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382));
    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
    if (delta == 0) {
        actor[0xAC] = 3;
        actor[0xCA] |= 2;
        Obj_anim_set(actor, actor[0xAC], 0);
        *(u16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
        actor[0xA] = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C6DC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C6F8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C720(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

/* On animation end, choose the next state for this variant. */
void func_8010C758(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        Obj_anim_set(actor, 1, 0);
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0xAC - 0x67];
    u8 action;
    u8 padAD[0x15E - 0xAD];
    s16 colour;
} Actor_8010C7F4;

/* Starts the hit animation and fades the actor's colour in one step. */
void func_8010C7F4(Actor_8010C7F4 *actor) {
    s8 red;

    actor->action = 5;
    Obj_anim_set(actor, 5, 0);
    actor->stage = 6;
    actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->colour |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->colour &= 0x7FFF;
        actor->blue = 0x10;
        red = actor->red;
        if (red != 0x10) {
            actor->red = red + 4;
            actor->green += 4;
        }
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[9];
    s16 pos[4];
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xC];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 frame;
    u8 padA8[0x15E - 0xA8];
    s16 color;
    u8 pad160[0x382 - 0x160];
    s16 turnSpeed;
} Actor_8010C8BC;

/* Turns towards the player and fades its colour up. */
void func_8010C8BC(Actor_8010C8BC *actor) {
    actor->angle = (actor->angle
        + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
    if (actor->frame == -1) {
        actor->step = 0;
    }
    actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->color |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->color &= 0x7FFF;
        actor->blue = 0x10;
        if (actor->red != 0x10) {
            actor->red += 4;
            actor->green += 4;
        }
    }
}

/* Turns toward the target and, for one kind, fades its colour out. */
void Actor37_act4(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382))) & 0xFFF;
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[9] = 1;
        actor[0xA] = 0;
    }
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        *(u16 *)(actor + 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8)actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            *(u16 *)(actor + 0x15E) |= 0x8000;
        }
        if (*(s16 *)(actor + 0x15E) & 0x8000) {
            if ((s8)--actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

extern void (*D_8011E07C[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010CAB4;
typedef struct { s32 x, y, z, pad; } Vec32_8010CAB4;

typedef struct {
    s32 hit;
    u8 pad4[2];
    u8 flags;
} Ground_8010CAB4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, step;
    u8 padB[9];
    Vec16_8010CAB4 pos;
    Vec32_8010CAB4 fixed;
    Vec16_8010CAB4 prevPos;
    u8 pad34[0x64 - 0x34];
    s8 red, green, blue;
    u8 pad67[0x74 - 0x67];
    u8 unk74;
    u8 pad75[0xAC - 0x75];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Ground_8010CAB4 ground;
    u8 padCC[0x15E - 0xCC];
    s16 color;
} Actor_8010CAB4;

/* Runs the current step, fades the colour of kind 2 down to nothing, then
   moves the actor and keeps it on the ground: it starts falling (action 6)
   when the ground drops away and lands (action 7) when it is close again. */
void Actor37_act5(Actor_8010CAB4 *actor) {
    Ground_8010CAB4 *ground = &actor->ground;
    s32 y;

    ((void (**)(void *))D_8011E07C)[actor->step](actor);
    if (actor->kind == 2) {
        s8 blue = actor->blue;

        if (blue == 0) {
            actor->color = 0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        } else {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((blue & 0x1F) << 10);
            actor->red -= 4;
            actor->green -= 4;
            if (actor->red < 0) {
                actor->red = 0;
                actor->green = 0;
                *(u16 *)&actor->color |= 0x8000;
            }
            if (actor->color & 0x8000) {
                actor->blue--;
                if (actor->blue < 0) {
                    actor->blue = 0;
                }
            }
        }
    }
    ((void (*)(void *))Obj_anim_step)(actor);
    ground->hit = ((s32 (*)(void *))func_8004B414)(actor);
    y = ((s32 (*)(void *))func_80048E6C)(actor);
    if (!(ground->flags & 0x40)) {
        if (y - actor->prevPos.y >= 0x10) {
            if (actor->routine != 5) {
                actor->routine = 5;
                actor->step = 0;
                actor->action = 6;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
            }
        } else {
            if (actor->routine == 5 && actor->step != 2) {
                actor->step = 2;
                actor->action = 7;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 7, 0);
                actor->unk74 = 0;
            }
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC98(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

/* Falls with gravity, turning toward the target until it starts to drop. */
void func_8010CCE0(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s16 *)(actor + 0x46) >= 0) {
        if (actor[0x1DC] == 2) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)&Player_pos, *(s16 *)(actor + 0x56), 0x10)) & 0xFFF;
        }
        actor[0xCA] &= 0xBF;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD7C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        Obj_anim_set(arg0, 1, 0);
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        M2C_FIELD(arg0, s8 *, 0x385) = 0x78;
        M2C_FIELD(arg0, s8 *, 0x384) = 0;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFC);
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_8010CDEC;
typedef struct { s32 x, y, z, pad; } Vec32_8010CDEC;

typedef struct {
    s32 ground;
    union {
        s32 word;
        struct { u8 b0, b1, flags, b3; } b;
    } touch;
} Body_8010CDEC;

typedef struct {
    u8 pad0[0x3C];
    u8 x3C, x3D;
    u8 pad3E[0x4D - 0x3E];
    u8 x4D;
} State_8010CDEC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[4];
    u8 xF;
    u8 pad10[4];
    Vec16_8010CDEC pos;
    Vec32_8010CDEC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Body_8010CDEC body;
    u8 padCC[0x15E - 0xCC];
    s16 colour;
    u8 pad160[0x348 - 0x160];
    State_8010CDEC state;
} Actor_8010CDEC;

/* A walker's "knocked back" routine. Kind 2 fades its colour in while it
   runs. Stage 0 slides it backwards and stage 1 forwards, both falling; on
   landing it plays the landing action (stage 2), then the get-up (stage 3 or
   4), and when that ends it goes back to walking, or to routine 8 if it is
   kind 2 and was hit again. Stage 4 also turns it toward the player.
   The stage reset is written in both arms because the original keeps it
   ahead of the stores that follow the join; one copy after the join is
   scheduled in among them. The angle sum is its own statement because the
   original loads the angle signed there and unsigned in the next case. */
void Actor37_act6(Actor_8010CDEC *actor) {
    State_8010CDEC *state = &actor->state;
    Body_8010CDEC *body = &actor->body;
    s32 ground;
    s8 red;
    s32 angle;

    if (actor->kind == 2) {
        actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->colour |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->colour &= 0x7FFF;
            actor->blue = 0x10;
            red = actor->red;
            if (red != 0x10) {
                actor->red = red + 4;
                actor->green += 4;
            }
        }
    }
    switch (actor->stage) {
    case 0:
        angle = actor->angle + 0x800;
        Vec_move_by_heading(&actor->pos, &actor->fixed, angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 1:
        Vec_move_by_heading(&actor->pos, &actor->fixed, actor->angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 2:
        if (actor->animEnd == -1) {
            actor->action = 0xC;
            Obj_anim_set(actor, 0xC, 0);
            actor->stage = 3;
        }
        break;
    case 3:
    case 4:
        if (actor->animEnd == -1) {
            if (actor->kind == 2 && (body->touch.b.flags & 0x10)) {
                actor->routine = 8;
                actor->stage = 0;
            } else {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
                actor->routine = 0;
                actor->stage = 0;
            }
            actor->speed = 0x50;
            actor->xF = 0;
            state->x3D = 0x78;
            state->x3C = 0;
            body->touch.b.flags = 0;
            actor->state.x4D = 0x20;
        }
        if (actor->stage == 4) {
            actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &Player_pos, actor->angle, 0x80)) & 0xFFF;
        }
        break;
    }
    Obj_anim_step((UpdateActor *)actor);
    body->ground = func_8004B414((UpdateActor *)actor);
    ground = func_80048E6C((u8 *)actor);
    if ((body->touch.word & 0x300000) == 0x100000 && ground == actor->pos.y) {
        if (actor->stage == 0) {
            actor->action = 9;
            Obj_anim_set(actor, 9, 0);
        } else {
            actor->action = 0xB;
            Obj_anim_set(actor, 0xB, 0);
        }
        actor->stage = 2;
        body->touch.b.flags |= 0x20;
    }
}

#include "stage_vec_10d0c0.h"

/* Burst into an effect and retire the actor. */
void Actor37_act7(u8 *actor) {
    u8 *effect = (u8 *)Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Vec10D0C0 *)(effect + 0x38) = *(Vec10D0C0 *)(actor + 0x180);
        func_80047148(actor, actor + 0x180);
    }
    actor[8] = 2;
    actor[0] &= 0xFD;
}

extern s32 (*D_8011E088[])();

/* Run the state handler, then fade the actor's tint out step by step. */
void Actor37_act8(u8 *work) {
    s8 delay;

    D_8011E088[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Starts the hit reaction on the side chosen by a status bit and tints the actor. */
void func_8010D248(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        Obj_anim_set(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        Obj_anim_set(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D2FC(void *arg0) {
    func_8010BCC8(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D33C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    Obj_anim_set(arg0, 2, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 3;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(arg0, s16 *, 0x382) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x387) = 0xF;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[0x39];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x28];
    u32 distance;
    u8 pad84[0x28];
    u8 action;
    u8 padAD[0x17];
    s32 contact;
} Actor_8010D3A4;
typedef struct {
    u8 pad00[0x38];
    s16 goal;
} Work_8010D3A4;

/* Walks on. When it touches something or is too far away, picks a turning action and aims for the opposite direction. */
void func_8010D3A4(void *arg) {
    Actor_8010D3A4 *actor = arg;
    Work_8010D3A4 *work = (Work_8010D3A4 *)((u8 *)arg + 0x348);

    if ((actor->contact & 0xF00) || actor->distance > 0x200000) {
        work->goal = (actor->angle + 0x800) & 0xFFF;
        if (work->goal < actor->angle) {
            actor->action = 0xE;
        } else {
            actor->action = 0xD;
        }
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        actor->step = 4;
        work->goal = (actor->angle + 0x800) & 0xFFF;
    } else {
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

/* Turn toward the stored heading, then switch state when it is reached. */
void func_8010D45C(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        Obj_anim_set(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D4FC(UpdateActor *arg0) {
    s32 temp_v0;

    Obj_anim_step(arg0);
    M2C_FIELD(arg0, s32 *, 0xC4) = func_8004B414(arg0);
    temp_v0 = func_80048E6C(&arg0->flags);
    if ((temp_v0 - arg0->prevPos.y) >= 0x10) {
        arg0->step = 5;
        arg0->padA[0] = 0;
        arg0->action = 6;
        Obj_anim_set(arg0, 6, 0);
        return;
    }
    arg0->pos.y = (s16) temp_v0;
    arg0->fixed.y = temp_v0 << 0x10;
}

void Actor3D_main(u8 *work) {
    Actor3D_mode_tbl[work[0x8]](work);
}

extern u8 D_8011E0A8[];

/* Initializes the actor: render scale and color, health and sound data from its type table.
 * The fields are read as array elements because plain casts change the order of the loads. */
void Actor3D_init(u8 *actor) {
    s32 health;
    s32 sound;
    u8 *entry;

    ((s16 *)actor)[0x158 / 2] = 0x200;
    ((s16 *)actor)[0x15A / 2] = 0x200;
    ((s16 *)actor)[0x15C / 2] = 0x200;
    ((s16 *)actor)[0x15E / 2] = 0x4210;
    ((s16 *)actor)[0x54 / 2] = 0;
    ((s16 *)actor)[0x58 / 2] = 0;
    ((s16 *)actor)[0x48 / 2] = 0;
    ((s16 *)actor)[0x46 / 2] = 0;
    ((s16 *)actor)[0x44 / 2] = 0;
    ((s16 *)actor)[0x50 / 2] = 0;
    ((s16 *)actor)[0x4E / 2] = 0;
    ((s16 *)actor)[0x4C / 2] = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    Sight_probe_init(actor + 0x348, 4, -0x60);
    ((u8 * *)actor)[0x78 / 4] = D_8011E0A8;
    ((s16 *)actor)[0x6E / 2] = ((s16 *)actor)[0xB0 / 2] = Actor_param_tbl[actor[2]][8] * 16;
    actor[0x74] = 0;
    ((s16 *)actor)[0xB2 / 2] = 0;
    ((s32 *)actor)[0x358 / 4] = 0;
    ((s32 *)actor)[0x35C / 4] = 0;
    ((s32 *)actor)[0x368 / 4] = 0;
    ((s32 *)actor)[0x36C / 4] = 0;
    entry = Actor_param_tbl[actor[2]];
    sound = entry[0xB];
    ((s16 *)actor)[0x37C / 2] = 0x100;
    ((s16 *)actor)[0x37E / 2] = 0x40;
    ((s32 *)actor)[0x378 / 4] = sound | 0x1000000;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

extern void (*Actor3D_act_tbl[])(UpdateActor *);
void func_8010DAFC(UpdateActor *actor);
/* Updates an actor: saves its pose, runs its step routine and refreshes its animation. */
M2C_UNK Actor3D_play(void *arg0) {
#define actor ((UpdateActor *)arg0)
    UpdateState *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    actor->pad75[0] = actor->x74;
    func_8010D838(actor);
    if (actor->routine != 2) {
        state = &actor->state;
        *(s32 *)((u8 *)actor + 0x358) = Sight_probe_check(state, actor);
        Actor3D_act_tbl[actor->step](actor);
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        func_8010DB84(actor);
        if (state != NULL) {
            func_8010DAFC(actor);
        } else {
            func_8010DAFC(actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x78, 0x200, 0);
        }
    }
#undef actor
}

typedef struct { u8 pad0[0xB2]; s16 timer; u8 padB4[0x386 - 0xB4]; s16 total; } Hit10D838;
extern void func_8010DA68(u8 *);

/* Applies the damage received this frame and picks the reaction. */
void func_8010D838(u8 *actor) {
    TrailEffect *effect;
    s32 damage;
    s32 guarded;
    u8 limit;

    if (*(s16 *)(actor + 0xB2) != 0) {
        *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB2) - 1;
    }
    damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;
    if (damage != 0) {
        guarded = actor[9] == 6;
        if (actor[9] == 8) {
            guarded = 1;
        }
        if (!guarded) {
            limit = Actor_param_tbl[actor[2]][9];
            if (actor[9] == 7) {
                *(s16 *)(actor + 0x6E) -= damage;
                Sound_call2(0xA0, actor + 0x14);
                *(s16 *)(actor + 0x15E) = 0x7FFF;
                if (*(s16 *)(actor + 0x6E) <= 0) {
                    effect = Effect_alloc();
                    if (effect != NULL) {
                        effect->flags = 5;
                        effect->type = 0x80;
                        effect->kind = 0;
                        *(EffectVecS *)((u8 *)effect + 0x38) = *(EffectVecS *)(actor + 0x14);
                    }
                    func_80047148(actor, actor + 0x14);
                    actor[8] = 2;
                    actor[9] = 0;
                    actor[0xA] = 0;
                } else {
                    *(s16 *)(actor + 0x386) += damage;
                    if ((*(s32 *)(actor + 0x368) & 0x20000000) || *(s16 *)(actor + 0x386) >= limit * 16) {
                        actor[0xAC] = 5;
                        func_8010DA68(actor);
                        actor[9] = 8;
                        actor[0xA] = 0;
                    }
                }
            } else {
                *(s16 *)(actor + 0xB2) += damage;
                if ((*(s32 *)(actor + 0x368) & 0x20000000) || *(s16 *)(actor + 0xB2) >= limit * 16) {
                    actor[0xAC] = 3;
                    ((Hit10D838 *)actor)->timer = 0;
                    ((Hit10D838 *)actor)->total = 0;
                    *(s32 *)(actor + 0x378) = Actor_param_tbl[actor[2]][0xB] | 0x1000000;
                    func_8010DA68(actor);
                    actor[9] = 6;
                    actor[0xA] = 0;
                } else {
                    Sound_call2(0xA3, actor + 0x14);
                }
            }
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
}

void func_8010E360(u8 *actor);

/* Plays a sound, turns toward the target and starts a jump. */
void func_8010DA68(u8 *actor) {
    s32 angle;

    Sound_call2(0x197, actor + 0x14);
    angle = Hit_side_calc(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
    if (angle & 0xFFFF0000) {
        *(s16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
    } else {
        *(s16 *)(actor + 0x56) = angle;
    }
    *(s16 *)(actor + 0x44) = 0x80;
    *(s16 *)(actor + 0x46) = -0x280;
    *(s16 *)(actor + 0x4E) = 0x40;
    func_8010E360(actor);
}

/* Spawns the dust effect just above the actor. */
void func_8010DAFC(UpdateActor *actor) {
    typedef struct { s16 x, y, z, pad; } SVec8010DAFC;
    u8 *work = (u8 *)actor;

    *(s32 *)(work + 0x368) = 0;
    *(SVec8010DAFC *)(work + 0x360) = *(SVec8010DAFC *)(work + 0x14);
    *(u16 *)(work + 0x362) -= 0x50;
    Hit_sphere_add(work + 0x360, 0x50, 0, 0x8000, work[1], (s32 *)(work + 0x368),
                  *(s32 *)(work + 0x378) | 0x4080000, 0x800000, 0);
}

/* Check the ground and walls, stepping back if the floor height changed. */
void func_8010DB84(UpdateActor *actor) {
    u8 *st = (u8 *)actor + 0x348;
    s32 y;

    M2C_FIELD(actor, s32 *, 0x35C) = 0;
    if (func_8004B414(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x35C) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = func_80048E6C((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x35C) |= 4;
            }
        } else {
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
        M2C_FIELD(st, s32 *, 0x14) |= 2;
    }
}

M2C_UNK func_8010DC7C(actor)
    u8 *actor;
{

    if (*(s32 *)(actor + 0x358) != 0) {
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x20;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        actor[9] = 3;
        actor[0xA] = 0;
    }
}

M2C_UNK func_8010DC7C();
void func_8010E3D0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor3D_act0(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37C) - 1;
    M2C_FIELD(arg0, u16 *, 0x37C) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E3D0();
        return;
    }
    func_8010DC7C();
}

M2C_UNK func_8010DC7C(void *);
M2C_UNK func_8010E3B8(void *);
M2C_UNK func_8010E3FC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor3D_act1(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x35C) & 5) {
        func_8010E3FC();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37E) - 1;
    M2C_FIELD(arg0, u16 *, 0x37E) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E3B8(arg0);
        return;
    }
    Obj_move_by_heading(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), (s32) M2C_FIELD(arg0, s16 *, 0x46), (s32) M2C_FIELD(arg0, s16 *, 0x48));
    func_8010DC7C(arg0);
}

/* Turns the facing angle one step toward the target angle. */
void Actor3D_act2(u8 *actor) {
    s16 angle = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x384);
    s16 current;

    if (angle == target) {
        func_8010E3D0(actor);
    } else {
        current = angle;
        if (target < angle) {
            *(s16 *)(actor + 0x56) = current - 0x10;
        } else {
            *(s16 *)(actor + 0x56) = current + 0x10;
        }
        *(s16 *)(actor + 0x56) &= 0xFFF;
        func_8010DC7C(actor);
    }
}

/* Turns toward the player and switches to the attack state when in view. */
void Actor3D_act3(u8 *actor) {
    u8 *player = Player_work;
    if (*(s32 *)(actor + 0x35C) & 5) {
        func_8010E3FC(actor);
    } else {
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)(player + 0x14), *(s16 *)(actor + 0x56), 0x40)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0
            && *(u32 *)(actor + 0x80) <= 0xF4240) {
            *(s16 *)(actor + 0x380) = 0x10;
            actor[0xAC] = 2;
            actor[9] = 4;
            actor[0xA] = 0;
        }
    }
}

void Actor3D_act4(u8 *work) {
    D_8011E0D8[work[0xa]](work);
}

// Turns toward the target with a step sound, then reloads the attack on a timer.
void func_8010DF14(u8 *actor) {
    u8 *pos = actor + 0x14;
    s16 turn = Vec_turn_step(pos, &Player_pos, *(s16 *)(actor + 0x56), 0x40);
    s32 step;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    step = actor[0xA4] == 0;
    if (actor[0xA4] == 4) {
        step = 1;
    }
    if (step) {
        Sound_call2(0x196, pos);
    }
    if (--*(u16 *)(actor + 0x380) == 0) {
        *(u16 *)(actor + 0x380) = 0x3C;
        *(s16 *)(actor + 0x44) = 0x200;
        ((s16 *)actor)[0x46 / 2] = 0;
        ((s16 *)actor)[0x4E / 2] = 0;
        *(s32 *)(actor + 0x378) = Actor_param_tbl[actor[2]][0xA] | 0x1000000;
        actor[0xA]++;
    }
}

void Swing_Camera2(s32 mode, s32 a, s32 b, void *pos);

/* Flies until it hits something or its timer runs out, then moves on to the next step. */
void func_8010DFF4(u8 *actor) {
    u8 *part = actor + 0x348;
    s32 done = 0;
    s32 noisy;

    if (*(s32 *)(actor + 0x35C) & 1) {
        done = 1;
        if (actor[6] & 0x80) {
            Swing_Camera2(0x1E, 0x3E8, 0x1388, actor + 0x14);
        }
    }
    noisy = actor[0xA4] == 0;
    if (actor[0xA4] == 4) {
        noisy = 1;
    }
    if (noisy) {
        Sound_call2(0x196, actor + 0x14);
    }
    if (*(s32 *)(part + 0x14) & 4) {
        done = 1;
    }
    if (--*(u16 *)(part + 0x38) == 0) {
        done = 1;
    }
    if (done) {
        actor[0xAC] = 0;
        *(s32 *)(part + 0x30) = Actor_param_tbl[actor[2]][0xB] | 0x1000000;
        *(u16 *)(part + 0x38) = 0x30;
        actor[0xA]++;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

M2C_UNK func_8010E430();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E12C(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x380) - 1;
    M2C_FIELD(arg0, u16 *, 0x380) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E430();
    }
}

/* Turns toward the player while a timer runs, then changes state. */
void Actor3D_act5(u8 *actor) {
    u8 *player = Player_work;

    if (*(s32 *)(actor + 0x35C) & 5) {
        *(s16 *)(actor + 0x44) = 0;
    }
    if (--*(u16 *)(actor + 0x382) == 0) {
        func_8010E3D0(actor);
    } else {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
            Vec_turn_step(actor + 0x14, (M2C_UNK *)(player + 0x14), *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

void func_8010E248(u8 *work);
void func_8010E2C8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010E208(u8 *work) {
    if (work[0xA] == 0) {
        func_8010E248(work);
    } else {
        func_8010E2C8(work);
    }
}

#include "stage_w4_launch.h"
#define W4A ((LaunchActor *)work)
/* Once the busy flag clears, sets the launch velocity and advances. */
void func_8010E248(u8 *work) {
    func_8010E33C(work);
    if (W4A->busy == 0) {
        if (W4A->sub == 6) {
            W4A->velX = 0x40;
            W4A->velY = -0xE0;
        } else {
            W4A->velX = 0x40;
            W4A->velY = -0xA0;
        }
        do {
            W4A->accel = 0x20;
        } while (0);
        W4A->step++;
    }
    func_8010E360(work);
}

M2C_UNK func_8010E33C();
void func_8010E360(u8 *actor);
M2C_UNK func_8010E3FC(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E2C8(u8 *work) {
    func_8010E33C();
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        if (M2C_FIELD(work, u8 *, 9) == 6) {
            M2C_FIELD(work, s8 *, 0xAC) = 4;
            M2C_FIELD(work, u8 *, 9) = 7U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            return;
        }
        func_8010E3FC(work);
        return;
    }
    func_8010E360(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E33C(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x35C) & 1;
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
    }
    return temp_v0;
}

/* Moves the piece and applies its vertical speed. */
void func_8010E360(u8 *actor) {
    actor[0x74] = 1;
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
}

/* Does nothing. */
void Actor3D_act7(void) {
}

/* Resets the actor's glow and pose counters. */
M2C_UNK func_8010E3B8(void *arg) {
    u8 *actor = arg;

    *(s16 *)(actor + 0x37C) = 0x100;
    actor[0xAC] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
}

/* Starts the next stage of the attack. */
void func_8010E3D0(u8 *actor) {
    actor[0xAC] = 1;
    *(s16 *)(actor + 0x44) = 0x18;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x37E) = 0x40;
    actor[9] = 1;
    actor[0xA] = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E3FC(u8 *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xAC) != 1) {
        M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x384) = temp_v0;
    return (s32) temp_v0;
}

/* Starts the backward hop. */
M2C_UNK func_8010E430(u8 *actor)
{
    actor[0xAC] = 2;
    *(s16 *)(actor + 0x44) = -0x80;
    *(s16 *)(actor + 0x382) = 0xC;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 5;
    actor[0xA] = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor3D_free alone has 144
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

void Actor3D_free(void) {
    Actor_free();
}

typedef struct { s16 x, y, z, pad; } Vec16_8010E480;
typedef struct { s32 x, y, z, pad; } Vec32_8010E480;

typedef struct {
    u16 flags;
    s16 seed;
    u8 pad4[0xC];
    u16 bodyHit;
    u8 pad12[2];
    s16 reachHit;
    u8 pad16[2];
    Vec16_8010E480 hitPos;
    s32 bodyWork[4];
    s32 reachWork[4];
    u8 sight[4];
} Work_8010E480;

typedef struct {
    u8 pad0;
    u8 slot, pad2, kind;
    u8 pad4[4];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010E480 pos;
    Vec32_8010E480 fixed;
    Vec16_8010E480 prevPos;
    Vec32_8010E480 prevFixed;
    u8 pad44[0x10];
    Vec16_8010E480 rot, prevRot;
    u8 pad64[0x10];
    s8 airborne, prevAirborne;
    u8 pad76[0xAC - 0x76];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    u16 color;
    u8 pad160[0x20];
    Vec16_8010E480 bodyPos;
    u8 pad188[0x348 - 0x188];
    Work_8010E480 work;
} Actor_8010E480;

#define actor ((Actor_8010E480 *)arg)
#define ABS_8010E480(v) ((v) < 0 ? -(v) : (v))
#define HIT_8010E480 ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)

/* Per-frame update: saves the last pose, runs the current routine, looks for
   the player, plays the animation, settles on the ground and, while the two
   attack flags are up, places the body hit and the one 100 units ahead. */
void Actor43_main(void *arg) {
    extern void (*Actor43_mode_tbl[])();
    Work_8010E480 *work = &actor->work;
    s32 ground;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAirborne = actor->airborne;
    actor->color = 0x4210;
    work->seed = ((s32 (*)(void))rand)();
    Actor43_mode_tbl[actor->routine](actor);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor)) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (actor->prevAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    ((s32 (*)(void *))func_8004B414)(actor);
    ground = ((s32 (*)(void *))func_80048E6C)(actor);
    if (actor->airborne == 0) {
        if (ABS_8010E480(actor->pos.y - (s16)ground) > 0x100) {
            actor->kind = 0;
        }
        if (actor->pos.y < (s16)ground) {
            actor->pos.y += 0x28;
            if (actor->pos.y > (s16)ground) {
                actor->pos.y = ground;
            }
        } else {
            actor->pos.y = ground;
        }
    }
    ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x80, 0x200, 0);
    if (work->flags & 1) {
        work->hitPos = actor->bodyPos;
        HIT_8010E480(&work->hitPos, 0x6E, 0, 0x8000, actor->slot, work->bodyWork, work->bodyHit | 0x04880000, 0x800000, 0);
        if (work->flags & 2) {
            work->hitPos.x += (((s32 (*)(s32))rsin)(actor->rot.y + 0x800) * 100) >> 12;
            work->hitPos.z += (((s32 (*)(s32))rcos)(actor->rot.y + 0x800) * 100) >> 12;
            HIT_8010E480(&work->hitPos, 0x50, 0, 0x8000, actor->slot, work->reachWork, work->reachHit | 0x04880000, 0x800000, 0);
        }
    }
    work->bodyWork[0] = 0;
    work->reachWork[0] = 0;
}
#undef actor
#undef ABS_8010E480
#undef HIT_8010E480

#include "stage_w5_hit.h"

extern u8 D_8011E0E4[];

/* Sets up the actor's model, animation and hit state. */
void Actor43_init(u8 *actor) {
    s16 height;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0;
    *(s16 *)(actor + 0x66) = 0;
    actor[0x74] = 0;
    actor[0x75] = 0;
    Obj_model_set(actor, 0);
    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    Sight_probe_init(actor + 0x388, 3, -0xC8);
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    *(u8 **)(actor + 0x78) = D_8011E0E4;
    height = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x15E) = 0x4210;
    Obj_anim_set(actor, 5, 0);
    ((W5Hit *)(actor + 0x348))->timer = 0xB4;
    ((W5Hit *)(actor + 0x348))->x34E = 0;
    ((W5Hit *)(actor + 0x348))->flags |= 1;
    ((W5Hit *)(actor + 0x348))->x358 = Actor_param_tbl[actor[2]][0xB];
    ((W5Hit *)(actor + 0x348))->x35C = Actor_param_tbl[actor[2]][0xC];
    ((W5Hit *)(actor + 0x348))->x35A = 0;
    ((W5Hit *)(actor + 0x348))->x35E = 0;
    *(s32 *)(actor + 0x368) = 0;
    *(s32 *)(actor + 0x36C) = 0;
    *(s32 *)(actor + 0x378) = 0;
    *(s32 *)(actor + 0x37C) = 0;
    ((W5Hit *)(actor + 0x348))->x350 = 0;
    *(W5Vec16 *)(actor + 0x398) = *(W5Vec16 *)(actor + 0x14);
}

s32 Vec_distance(void *, void *);

/* Chases the target, turning toward it until the animation ends. */
void Actor43_play(u8 *actor) {
    u8 *body = actor + 0x348;
    s8 result;

    if (actor[3] != 0 && Vec_distance(actor + 0x14, actor + 0x398) >= 0xB) {
        actor[8] = 6;
        actor[9] = 0;
    } else {
        result = func_8010F8E8(actor);
        if (result != 0) {
            if (result < 0) {
                actor[8] = 5;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
                actor[0xAC] = 0;
            }
        } else if (*(u16 *)body & 0x20) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x34)) & 0xFFF;
            if (*(s8 *)(actor + 0xA7) < 0) {
                actor[0xAC] = 0;
                actor[8]++;
            }
        }
    }
}

extern void (*D_8011E110[])(u8 *);

/* Runs the actor's current step and counts down its two timers. */
void Actor43_mode2(u8 *actor) {
    if ((s8)func_8010F8E8(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    D_8011E110[actor[9]](actor);
    if (*(s16 *)(actor + 0x34C)) {
        *(s16 *)(actor + 0x34C) -= 1;
    }
    if (*(s16 *)(actor + 0x350)) {
        *(s16 *)(actor + 0x350) -= 1;
    }
}

/* Arms the next step once the actor has finished. */
void func_8010EAC8(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) < 0) {
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x350) = 0;
        *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x1F) + 0x1E;
        actor[9]++;
    }
}

s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
extern M2C_UNK Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB04(void *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), 0x400);
        if (temp_v0 >= 0) {
            if (temp_v0 < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-temp_v0 >= 0x69) {
block_5:
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x10;
        }
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

/* Turns toward the target and advances the step once nearly facing it. */
void func_8010EB94(u8 *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x34);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (turn >= 0 ? turn < 0x34 : -turn < 0x34) {
        actor[0xAC] = 3;
        actor[9]++;
    }
}

/* Fires a shot from the muzzle once the animation reaches its end. */
void func_8010EC64(u8 *actor) {
    u8 *shot;

    if (*(s8 *)(actor + 0xA7) < 0 && *(s16 *)(actor + 0x350) == 0) {
        shot = (u8 *)Shot_alloc();
        if (shot != NULL) {
            shot[0] = 1;
            shot[2] = 9;
            shot[3] = 3;
            *(ActorVector *)(shot + 0x14) = *(ActorVector *)(actor + 0x188);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0x140, 0);
            *(u16 *)(shot + 0x64) = *(u16 *)(actor + 0x56);
        }
        *(s16 *)(actor + 0x350) = 0xF;
        actor[0xAC] = 4;
        actor[9]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED68(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

/* When the animation ends, returns to idle or picks the next routine. */
void func_8010ED90(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) < 0) {
        actor[0xAC] = 1;
        actor[9] = 1;
        if (*(s16 *)(actor + 0x34C) == 0) {
            if (actor[3] == 0) {
                actor[8] = 6;
            } else {
                actor[8] = 3;
            }
            actor[9] = 0;
        }
    }
}

extern void (*D_8011E128[])(u8 *);
/* Leaves this behaviour when a check says so, else runs the current step. */
void Actor43_mode3(u8 *actor) {
    s8 state = func_8010FA68(actor);

    if (state != 0) {
        if (state < 0) {
            actor[8] = 4;
            actor[9] = 0;
            actor[0xAC] = 9;
            *(u16 *)(actor + 0x34C) = 0;
            *(u16 *)(actor + 0x348) &= 0xFFFD;
            return;
        }
    } else if ((s8)func_8010F8E8(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    D_8011E128[actor[9]](actor);
}

/* Starts the wait step with a random delay. */
void func_8010EE7C(u8 *actor) {
    actor[0xAC] = 5;
    *(u16 *)(actor + 0x348) |= 2;
    *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x1F) + 0x1E;
    actor[9]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEB0(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = M2C_FIELD(arg0, u16 *, 0x34C) - 1;
        M2C_FIELD(arg0, u16 *, 0x34C) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0;
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEF4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 1;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

/* Slides the actor backwards with a slowing speed, then picks the next routine. */
void Actor43_mode4(u8 *actor) {
    s16 speed;
    s16 frames;

    if ((s8)func_8010F8E8(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
    } else {
        frames = ++*(u16 *)(actor + 0x34C);
        speed = frames < 0x1B ? 3 : 0;
        if (frames < 0x15) {
            speed = 6;
        }
        if (frames < 0xF) {
            speed = 9;
        }
        if (frames < 9) {
            speed = 7;
        }
        if (frames < 4) {
            speed = 0;
        }
        *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        if (*(s8 *)(actor + 0xA7) < 0) {
            if (actor[3] != 0) {
                actor[8] = 6;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
            }
        }
    }
}

void Actor43_mode5(u8 *work) {
    D_8011E134[work[0x9]](work);
}

/* Picks the animation from the body flag and advances the step. */
void func_8010F05C(u8 *actor) {
    u16 *body = (u16 *)(actor + 0x348);

    if (body[0] & 8) {
        actor[0xAC] = 0xD;
    } else {
        actor[0xAC] = 0xA;
    }
    actor[0x74] = 1;
    body[2] = 0;
    body[3] = 0;
    actor[9]++;
}

extern s32 rcos(s32);
extern s32 rsin(s32);

/* Swing forward and bob, then pick the landing animation. */
void func_8010F0A4(u8 *actor) {
    s32 rise = 0;
    s16 swing;
    s16 bob;
    s16 reach;

    swing = *(s16 *)(actor + 0x34C);
    reach = swing < 9 ? 0x18 : 0;
    if (swing < 5) {
        reach = 0x38;
    }
    bob = *(s16 *)(actor + 0x34E);
    if (bob < 9) {
        rise = 0x15;
    }
    if (bob < 5) {
        rise = -0x15;
    }
    *(s16 *)(actor + 0x34C) = swing + 1;
    ((u16 *)actor)[0x34E / 2]++;
    *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * reach >> 12;
    *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * reach >> 12;
    *(u16 *)(actor + 0x16) += rise;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(u16 *)(actor + 0x348) & 8) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xB;
        }
        actor[0x74] = 0;
        actor[9]++;
    }
}

extern s32 rsin(s32);
extern s32 rcos(s32);
typedef struct { s16 x[4]; } Pos8010F1B8;

// Drift along the heading; on the end flag, burst or switch to the next step.
void func_8010F1B8(u8 *actor)
{
    u8 *sub;
    u8 *effect;

    sub = actor + 0x348;
    *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(s16 *)(actor + 0x6E) == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x41;
                *(Pos8010F1B8 *)(effect + 0x38) = *(Pos8010F1B8 *)(actor + 0x14);
            }
            actor[8] = 7;
            actor[9] = 0;
        } else {
            if (*(u16 *)sub & 8) {
                actor[0xAC] = 0xF;
            } else {
                actor[0xAC] = 0xC;
            }
            *(s16 *)(sub + 4) = 0;
            actor[9]++;
        }
    }
}

/* Sways the actor, less as the timer runs, then picks the next state. */
/* Sways the actor, less as the timer runs, then picks the next state. */
void func_8010F2D4(u8 *work) {
    s16 amp;
    s16 time = *(s16 *)(work + 0x34C);

    amp = time < 0xE ? 0xA : 0;
    if (time < 0xB) {
        amp = 0x15;
    }
    if (time < 5) {
        amp = 0;
    }
    *(s16 *)(work + 0x34C) = time + 1;
    *(u16 *)(work + 0x14) += (rsin(*(s32 *)(work + 0x354)) * amp) >> 12;
    *(u16 *)(work + 0x18) += (rcos(*(s32 *)(work + 0x354)) * amp) >> 12;
    if (*(s8 *)(work + 0xA7) < 0) {
        if (work[3] != 0) {
            work[8] = 6;
        } else {
            work[8] = 2;
        }
        work[9] = 0;
    }
}

/* Plays the step sounds or checks for a new state, then runs the current step. */
void Actor43_mode6(u8 *actor) {
    extern void (*D_8011E144[])(u8 *);
    s8 func_8010F8E8(u8 *actor);
    s8 result;

    if (actor[3] != 0) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
        if (*(s32 *)(actor + 0x378) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
    } else {
        result = func_8010FA68(actor);
        if (result != 0) {
            if (result < 0) {
                actor[8] = 4;
                actor[9] = 0;
                actor[0xAC] = 9;
                *(s16 *)(actor + 0x34C) = 0;
                *(u16 *)(actor + 0x348) &= 0xFFFD;
                return;
            }
        } else if (func_8010F8E8(actor) < 0) {
            actor[8] = 5;
            actor[9] = 0;
            return;
        }
    }
    D_8011E144[actor[9]](actor);
}

void func_8010F4A4(u8 *actor) {
    if (actor[3] != 0) {
        *(u16 *)(actor + 0x56) =
            (*(u16 *)(actor + 0x56) +
             Vec_turn_step(actor + 0x14, (M2C_UNK *)(actor + 0x398), *(s16 *)(actor + 0x56), 0x100)) & 0xFFF;
    }
    *(u16 *)(actor + 0x348) |= 2;
    actor[0xAC] = 6;
    actor[9]++;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010F51C;

typedef struct {
    u16 flags;
    u16 delay;
    s16 timer;
    u8 pad6[0x4A];
    Vec16_8010F51C target;
} Work_8010F51C;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage;
    u8 padA[0xA];
    Vec16_8010F51C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 done;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F51C work;
} Actor_8010F51C;

#define actor ((Actor_8010F51C *)arg)
#define ABS_8010F51C(v) ((v) < 0 ? -(v) : (v))

/* Turns toward the target point. Once the current animation has ended, works
   out how many frames the walk there takes along the longer axis, or waits a
   random-looking delay when the actor has no target, and starts moving. */
void func_8010F51C(void *arg) {
    Work_8010F51C *work = &actor->work;

    if (actor->kind != 0) {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->work.target, actor->angle, 0x100)) & 0xFFF;
    }
    if (actor->done < 0) {
        if (actor->kind != 0) {
            s16 framesZ = 0;
            s16 framesX = 0;
            s16 step;

            step = ABS_8010F51C((((s32 (*)(s32))rsin)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesX = ABS_8010F51C(actor->pos.x - work->target.x) / step;
            }
            step = ABS_8010F51C((((s32 (*)(s32))rcos)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesZ = ABS_8010F51C(actor->pos.z - work->target.z) / step;
            }
            if (framesX < framesZ) {
                work->timer = framesZ;
            } else {
                work->timer = framesX;
            }
        } else {
            actor->work.timer = (actor->work.delay & 0x1F) + 0x1E;
        }
        actor->action = 8;
        actor->stage++;
    }
}
#undef actor
#undef ABS_8010F51C

#include "stage_delay_8010f780.h"

/* Backs away from the facing direction while the delay runs, then advances the step. */
void func_8010F780(u8 *actor) {
    Delay_8010F780 *work = (Delay_8010F780 *)(actor + 0x348);

    if (actor[3] == 0) {
        *(u16 *)(actor + 0x14) += (rsin(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
        *(u16 *)(actor + 0x18) += (rcos(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
    } else if (work->delay != 0) {
        *(u16 *)(actor + 0x14) += (rsin(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
        *(u16 *)(actor + 0x18) += (rcos(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
    }
    if (work->delay != 0) {
        work->delay--;
    }
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (*(s8 *)(actor + 0xA7) < 0 && work->delay == 0) {
        actor[0xAC] = 7;
        actor[9]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F888(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

/* Saves the actor's part position and removes the actor. */
void Actor43_mode7(u8 *actor) {
    func_80047148(actor, actor + 0x180);
    Actor_free(actor);
}

/* Applies pending damage; returns -1 when the part breaks, 1 when it only takes the hit. */
s32 func_8010F8E8(u8 *actor) {
    s8 result = 0;
    s32 limit = Actor_param_tbl[actor[2]][9];
    u8 *part = actor + 0x348;
    s32 damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            *(u16 *)(actor + 0x35A) += damage;
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) < 0) {
                *(u16 *)(actor + 0x6E) = 0;
            }
            *(s32 *)(actor + 0x354) = Hit_side_calc(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
            *(u16 *)(actor + 0x15E) = 0x7FFF;
            if (*(u16 *)(actor + 0x35A) > limit || *(s16 *)(actor + 0x6E) == 0) {
                result = -1;
                *(u16 *)(actor + 0x35A) = 0;
                Sound_call2(0xA2, actor + 0x14);
                if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
                    *(u16 *)(actor + 0x348) |= 0x10;
                } else {
                    *(u16 *)(actor + 0x348) |= 8;
                }
            } else {
                result = 1;
                Sound_call2(0xA0, actor + 0x14);
            }
            if (*(s32 *)(part + 0xC) & 0xFFFF0000) {
                *(s32 *)(part + 0xC) += 0x800;
            }
            *(s32 *)(part + 0xC) = *(u16 *)(part + 0xC);
        }
    }
    return result;
}

s32 rcos(s32);
s32 rsin(s32);

/* Takes a hit: adds up damage and pushes the actor back until it breaks. */
s8 func_8010FA68(u8 *actor) {
    u8 limit = Actor_param_tbl[actor[2]][0xA];
    s8 result = 0;
    s32 damage = *(s32 *)(actor + 0x378) & 0xFFFFFF;

    if (damage != 0 && (*(s32 *)(actor + 0x378) & 0x38000000)) {
        *(u16 *)(actor + 0x35E) += damage;
        *(s32 *)(actor + 0x354) = Hit_side_calc(actor + 0x14, actor + 0x380, *(s16 *)(actor + 0x56), 0);
        if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
            *(s32 *)(actor + 0x354) += 0x800;
        }
        *(s32 *)(actor + 0x354) = *(u16 *)(actor + 0x354);
        if (*(s16 *)(actor + 0x35E) > limit || (*(s32 *)(actor + 0x378) & 0x20000000)) {
            result = -1;
            *(s16 *)(actor + 0x35E) = 0;
        } else {
            result = 1;
            *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
            *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
        }
        Sound_call2(0xA3, actor + 0x14);
    }
    return result;
}

extern void (*Big_actor02_mode_tbl[])(UpdateActor *);
void Obj_model_build_yaw(UpdateActor *actor);
void Obj_pose_unpack(UpdateActor *actor);
/* Updates an actor with an effect: pose, routine, animation and a glow sprite. */
void Big_actor02_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x4E2) = rand();
    Big_actor02_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x4E0;
    if (*(u16 *)st & 0x10) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x100, 0x200, 0);
    }
    if ((actor->flags & 1) && (*(u16 *)st & 8)) {
        *(ActorVector *)(st + 0xC) = *(ActorVector *)((u8 *)actor + 0x180);
        Hit_sphere_add(st + 0xC, 0xD0, 0, 0x8000, actor->x1, st + 0x14, *(u16 *)(st + 8) | 0x04880008, 0x800000, 0);
    }
    *(s32 *)(st + 0x14) = 0;
}

#include "stage_work_1078b8.h"
extern u8 **Big_actor_param_tbl;
extern u8 D_8011E1A4[];
extern void func_8005D620(u8 *, s32, s32, s32, s32);

/* Sets up the actor and the two effects attached to it. */
void Big_actor02_init(u8 *actor) {
    Work1078B8 *work;
    s8 *effect;
    u8 hp;

    effect = Shot_alloc();
    work = (Work1078B8 *)(actor + 0x4E0);
    *(s8 **)(actor + 0x514) = effect;
    if (effect != NULL) {
        effect[0] = 0x25;
        (*(s8 **)(actor + 0x514))[2] = 0xA;
        (*(s8 **)(actor + 0x514))[3] = 0;
        (*(s8 **)(actor + 0x514))[0xC] = actor[1];
        (*(s8 **)(actor + 0x514))[0xD] = 2;
        (*(s8 **)(actor + 0x514))[0xE] = 0x40;
        (*(s8 **)(actor + 0x514))[0xF] = 1;
    } else {
        Big_actor_free(actor);
    }
    effect = Shot_alloc();
    work->second = effect;
    if (effect != NULL) {
        effect[0] = 0x25;
        work->second[2] = 0xA;
        work->second[3] = 1;
        work->second[0xC] = actor[1];
        work->second[0xD] = 4;
        if (actor[3] != 0) {
            work->second[0xE] = 1;
        } else {
            work->second[0xE] = 0;
        }
    } else {
        Big_actor_free(actor);
        Shot_free((s32)work->first);
    }
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    work->timer = 0x1E;
    work->x4 = 0;
    work->x8 = 0;
    work->x14 = 0;
    work->x18 = 0;
    Sight_probe_init(work->buf, Big_actor_param_tbl[actor[2]][actor[3] * 16 + 0xF], -0x60);
    hp = Big_actor_param_tbl[actor[2]][actor[3] * 16 + 8];
    *(u8 **)(actor + 0x78) = D_8011E1A4;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = hp << 5;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    if (actor[3] != 0) {
        *(s8 *)(actor + 0x107) = -1;
        actor[8] = 1;
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        func_8005D620(actor, 0, 0, 0x51, 0x203050);
    } else {
        actor[8] = 4;
        actor[9] = 0xE;
        *(s16 *)(actor + 0xA) = 0;
        Obj_anim_set(actor, 1, 0);
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
}

void func_8005D6E8();
s32 func_80112918(u8 *work);

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x18];
    u8 sight[4];
} Work_80110018;
typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC;
    u8 next;
    u8 padE[0x60];
    s16 life;
    u8 pad70[0x470];
    Work_80110018 work;
} Actor_80110018;

/* Runs one frame of the boss: looks for the player, runs its routine and picks the next one. */
void Big_actor02_play(void *arg) {
    extern void (*Big_actor02_act_tbl[])();
    Actor_80110018 *actor = arg;
    Work_80110018 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= 0xFFDF;
    }
    if (work->flags & 2) {
        ((void (*)(void *))func_80112918)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        if (actor->life <= 0) {
            actor->routine = 0;
            if (*(s8 *)&Game_stage_no == 0 && !(work->flags & 0x40)) {
                work->flags |= 0x40;
                ((void (*)(s32))Sce_flag_on)(0x606);
                ((void (*)(void *))func_8005D6E8)(actor);
            }
        } else {
            switch (actor->routine) {
            case 2:
                actor->routine = 1;
                break;
            case 3:
                actor->routine = actor->next;
                break;
            case 0:
            case 4:
                actor->routine = 3;
                actor->next = 1;
                break;
            default:
                if (work->flags & 0x20) {
                    actor->routine = 1;
                } else {
                    actor->routine = 0;
                }
                break;
            }
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80107D04;

typedef struct {
    u16 flags;
    u8 pad2[6];
    u16 color;
    s16 wait;
    Vec16_80107D04 glow;
    s32 turn;
    u8 pad18[0xC];
    u8 sight[0x18];
    s16 rest;
} Work_80107D04;

typedef struct {
    u8 kind, group;
    u8 pad2[7];
    u8 routine, stage, step;
    u8 padC;
    u8 next;
    u8 padE[0x6E - 0xE];
    s16 life;
    u8 pad70[0x180 - 0x70];
    Vec16_80107D04 centre;
    u8 pad188[0x4E0 - 0x188];
    Work_80107D04 work;
} Actor_80107D04;

/* Runs the actor's current routine, picks the next one when it ends, counts
   its timers down and draws its shadow and glow. */
void Big_actor02_mode4(Actor_80107D04 *actor) {
    extern void (*Big_actor02_act_tbl[])();
    Work_80107D04 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))func_80112918)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 3:
        case 10:
            actor->routine = actor->next;
            break;
        case 4:
            if (actor->life > 0) {
                actor->routine = 8;
            } else {
                actor->routine = 5;
            }
            break;
        default:
            actor->routine = 8;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->kind & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x100, 0x200, 0);
    }
    if ((actor->kind & 1) && (work->flags & 8)) {
        work->glow = actor->centre;
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
            &work->glow, 0xD0, 0, 0x8000, actor->group, &work->turn,
            work->color | 0x4880000, 0x800000, 0);
    }
    work->turn = 0;
}

M2C_UNK Big_actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor02_free(void *arg0) {
    Big_actor_free();
    Shot_free(M2C_FIELD(arg0, void **, 0x514));
    Shot_free(M2C_FIELD(arg0, void **, 0x518));
}

#include "stage_bits_state.h"

/* Starts the state, then raises its done bit. */
void Big_actor02_act0(u8 *actor) {
    BitsState *state = (BitsState *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        if ((state->flags & 0x20) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern M2C_UNK Sound_call2(M2C_UNK, void *);
#define ABS80107FAC(x) ((x) < 0 ? -(x) : (x))

// Stand off from the player, then turn toward them and walk.
void Big_actor02_act1(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u8 *player = Player_work;
    s32 hit;
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x4E4) = 0x50;
        *(s16 *) (actor + 0x4E8) = 0;
    case 1:
        if (*(u32 *) (actor + 0x80) <= 0xC7FFF) {
            actor[0xAC] = actor[0xAD];
            if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x80, player + 0x1C, *(s16 *) (player + 0x56), 0x800)) {
                actor[9] = 6;
            } else {
                actor[9] = 3;
                actor[0xD] = 6;
            }
            *(s16 *) (actor + 0xA) = 0;
            break;
        }
        if ((s16) --*(u16 *) (sub + 4) < 0) {
            if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x80, player + 0x1C, *(s16 *) (player + 0x56), 0x800)) {
                actor[9] = 2;
            } else {
                actor[9] = 3;
                actor[0xD] = 2;
            }
            *(s16 *) (actor + 0xA) = 0;
            *(s16 *) (sub + 6) = 0x3C;
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *) (actor + 0x56), 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x100, 0, 0);
        hit = func_8004B414(actor);
        if ((actor[0xA4] & 3) == 0) {
            Sound_call2(0xC8, actor + 0x14);
        }
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS80107FAC(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            actor[9] = 3;
            actor[0xD] = 1;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        } else if (hit & 0xF00) {
            actor[9] = 3;
            actor[0xD] = 1;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
        }
        break;
    }
}

/* Chooses the next attack from where the player stands, or returns home. */
void Big_actor02_act8(u8 *work) {
    extern u16 Player_pos_z;
    extern u8 Player_work[];
    extern s16 D_8011E1B4, D_8011E1B6, D_8011E1B8, D_8011E1BA;
    extern s16 D_8011E1C0, D_8011E1C2, D_8011E1C4, D_8011E1C6;
    extern s16 D_8011E22C, D_8011E22E, D_8011E230, D_8011E232;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
    u8 *sub = work + 0x4E0;
    u8 *player = Player_work;
    s32 dx;
    s32 dz;
    s32 height;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(sub + 8) = 0;
    case 1:
        dx = *(s16 *)(player + 0x14) - D_8011E1B4;
        dz = *(s16 *)(player + 0x18) - D_8011E1B6;
        if ((u32)dx < (u32)D_8011E1B8 && (u32)dz < (u32)D_8011E1BA) {
            work[9] = 0xA;
            work[0xD] = 9;
            *(s16 *)(work + 0xA) = 0;
            break;
        }
        dx = *(s16 *)&Player_pos - D_8011E22C;
        dz = *(s16 *)&Player_pos_z - D_8011E22E;
        if ((u32)D_8011E230 < (u32)dx || (u32)D_8011E232 < (u32)dz) {
            work[9] = 0;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            break;
        }
        if (*(u32 *)(work + 0x80) <= 0xC7FFF) {
            work[0xAC] = work[0xAD];
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x80, player + 0x1C, *(s16 *)(player + 0x56), 0x800) == 0) {
                work[9] = 3;
                work[0xD] = 0xD;
                *(s16 *)(work + 0xA) = 0;
            } else {
                work[9] = 0xD;
                *(s16 *)(work + 0xA) = 0;
            }
            break;
        }
        if (*(s16 *)(sub + 0x3C) == 0 && *(u32 *)(work + 0x80) > 0x200000) {
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, *(s16 *)(player + 0x56), 0x800) == 0) {
                work[9] = 3;
                work[0xD] = 0xC;
                *(s16 *)(work + 0xA) = 0;
            } else {
                work[9] = 0xC;
                *(s16 *)(work + 0xA) = 0;
            }
            break;
        }
        Obj_move_by_heading(work, 0x100, 0, 0);
        func_8004B414(work);
        if (!(work[0xA4] & 3)) {
            Sound_call2(0xC8, work + 0x14);
        }
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        dx = *(s16 *)(work + 0x14) - D_8011E1C0;
        dz = *(s16 *)(work + 0x18) - D_8011E1C2;
        if ((u32)D_8011E1C4 < (u32)dx || (u32)D_8011E1C6 < (u32)dz) {
            *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
            *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
            work[9] = 0xB;
            *(s16 *)(work + 0xA) = 0;
        }
        break;
    }
}

#include "stage_burst_vec.h"
extern s16 D_8011E24C[];
void Swing_Camera2(s32, s32, s32, void *);
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);

/* Homes in on the player and, on impact, scatters three pieces. */
void Big_actor02_act2(u8 *work) {
    u8 *part = work + 0x4E0;
    u8 *player = Player_work;
    u8 *piece;
    s32 flags;
    s32 diff;
    s32 i;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 2;
        *(s16 *)(work + 0x4E8) = 0;
        *(u16 *)(work + 0x4E4) = *(u16 *)(work + 0x4E6);
    case 1:
        if (--*(s16 *)(part + 4) < 0 || (*(s32 *)(part + 0x14) & 0x2000000) || *(u32 *)(work + 0x80) <= 0x47FFF) {
            *(u16 *)part |= 1;
            break;
        }
        Obj_move_by_heading(work, 0x200, 0, 0);
        flags = func_8004B414(work);
        *(s16 *)(work + 0x16) = diff = func_80048E6C(work);
        *(s32 *)(work + 0x20) = diff << 16;
        diff = *(s16 *)(work + 0x16) - *(s16 *)(work + 0x2E);
        if (diff >= 0 ? diff > 0x20 : *(s16 *)(work + 0x2E) - *(s16 *)(work + 0x16) > 0x20) {
            work[9] = 3;
            work[0xD] = 2;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(BurstSVec *)(work + 0x14) = *(BurstSVec *)(work + 0x2C);
            *(BurstVec *)(work + 0x1C) = *(BurstVec *)(work + 0x34);
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (flags & 0xF00) {
            work[9] = 3;
            work[0xD] = 2;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (Vec_facing_away_check_fixed(player + 0x1C, *(s16 *)(player + 0x56), 0x800, work + 0x1C, *(s16 *)(work + 0x56), 0x400)) {
            work[9] = 3;
            work[0xD] = 1;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (*(s8 *)(work + 0xA6) == 1) {
            for (i = 0; i < 3; i++) {
                piece = Effect_alloc();
                if (piece != NULL) {
                    piece[0] = 5;
                    piece[2] = 0x80;
                    piece[3] = 0x42;
                    Obj_move_by_heading(work, D_8011E24C[i], 0, 0);
                    *(BurstSVec *)(piece + 0x38) = *(BurstSVec *)(work + 0x14);
                    *(s16 *)(piece + 0x3A) = func_80048E6C(work);
                    *(BurstSVec *)(work + 0x14) = *(BurstSVec *)(work + 0x2C);
                    *(BurstVec *)(work + 0x1C) = *(BurstVec *)(work + 0x34);
                }
            }
            Swing_Camera2(0x1E, 0x7D0, 0x1388, work + 0x14);
            Sound_call2(0xC2, work + 0x14);
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_801087D0;
typedef struct { s32 x, y, z, pad; } Vec32_801087D0;

/* One leg of the walk: how fast to turn while inside the box, and the box. */
typedef struct { s16 turn, pad, x, z, width, depth; } Leg_801087D0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 pause;
    u8 padA[0x34];
    s16 leg;
    Leg_801087D0 *legs;
} Work_801087D0;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[9];
    Vec16_801087D0 pos;
    Vec32_801087D0 fixed;
    Vec16_801087D0 prevPos;
    Vec32_801087D0 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xA6 - 0x58];
    u8 events;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_801087D0 work;
} Actor_801087D0;

typedef struct {
    u8 active, x1, kind, variant;
    u8 pad4[9];
    u8 group;
    u8 padE[0x2A];
    Vec16_801087D0 pos;
} Dust_801087D0;

#define actor ((Actor_801087D0 *)arg)
#define MOVE_801087D0 ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)
#define HIT_801087D0 ((s32 (*)(void *))func_8004B414)
#define GROUND_801087D0 ((s32 (*)(void *))func_80048E6C)
#define DUST_801087D0 ((Dust_801087D0 *(*)(void))Effect_alloc)
#define SHAKE_801087D0 ((void (*)(s32, s32, s32, void *))Swing_Camera2)
#define SOUND_801087D0 ((void (*)(s32, void *))Sound_call2)

/* A heavy actor walks a four-leg path, turning inside each leg's box, then
   walks straight on until its timer runs out. Every footfall throws up three
   puffs of dust, shakes the camera and makes a sound. */
void Big_actor02_act9(void *arg) {
    extern Leg_801087D0 D_8011E1C8[], D_8011E1F8[];
    extern s16 D_8011E254[];
    Work_801087D0 *work = &actor->work;
    Dust_801087D0 *dust;
    u32 x, z;
    s32 i;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        work->timer = 0x20;
        work->pause = 0;
        work->leg = 0;
        work->flags &= ~4;
        if (actor->angle > 0x800) {
            work->legs = D_8011E1C8;
        } else {
            work->legs = D_8011E1F8;
        }
    case 1:
        x = actor->pos.x - work->legs[work->leg].x;
        z = actor->pos.z - work->legs[work->leg].z;
        if (x < work->legs[work->leg].width && z < work->legs[work->leg].depth) {
            if (--work->timer < 0) {
                work->timer = 0x20;
                if (++work->leg >= 4) {
                    actor->stage = 2;
                    actor->action = 2;
                    work->timer = 0x20;
                    goto leave;
                }
            } else {
                actor->action = 3;
                actor->angle = (actor->angle + work->legs[work->leg].turn) & 0xFFF;
                break;
            }
        } else {
            actor->action = 2;
            MOVE_801087D0(actor, 0x200, 0, 0);
            HIT_801087D0(actor);
            actor->fixed.y = (actor->pos.y = GROUND_801087D0(actor)) << 16;
        }
        if (actor->events & 1) {
            for (i = 0; i < 3; i++) {
                dust = DUST_801087D0();
                if (dust != NULL) {
                    dust->active = 5;
                    dust->kind = 0x80;
                    dust->variant = 0x42;
                    dust->group = 2;
                    MOVE_801087D0(actor, D_8011E254[i], 0, 0);
                    dust->pos = actor->pos;
                    dust->pos.y = GROUND_801087D0(actor);
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            SHAKE_801087D0(0x1E, 0x7D0, 0x1388, &actor->pos);
            SOUND_801087D0(0xC2, &actor->pos);
        }
        break;
    case 2:
    leave:
        MOVE_801087D0(actor, 0x200, 0, 0);
        HIT_801087D0(actor);
        actor->fixed.y = (actor->pos.y = GROUND_801087D0(actor)) << 16;
        if (actor->events & 1) {
            for (i = 0; i < 3; i++) {
                dust = DUST_801087D0();
                if (dust != NULL) {
                    dust->active = 5;
                    dust->kind = 0x80;
                    dust->variant = 0x42;
                    dust->group = 2;
                    MOVE_801087D0(actor, D_8011E254[i], 0, 0);
                    dust->pos = actor->pos;
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            SHAKE_801087D0(0x1E, 0x7D0, 0x1388, &actor->pos);
            SOUND_801087D0(0xC2, &actor->pos);
        }
        if (--work->timer < 0) {
            work->flags |= 5;
        }
        break;
    }
}
#undef actor
#undef MOVE_801087D0
#undef HIT_801087D0
#undef GROUND_801087D0
#undef DUST_801087D0
#undef SHAKE_801087D0
#undef SOUND_801087D0

/* Turns toward the player for a while, then sets the done flag. */
void Big_actor02_act3(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x4E0);
    u8 *player = Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        {
            s16 turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) / 12;

            timer->time = 0xC;
            timer->step = 0;
            *(s16 *)(actor + 0x66) = __builtin_abs(turn);
        }
    case 1:
        if (--timer->time <= 0) {
            timer->flags |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
            ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66))) & 0xFFF;
        if (actor[0xA4] & 1) {
            Sound_call2(0xC8, actor + 0x14);
        }
        break;
    }
}

#include "stage_w4_turn_rect.h"
extern TurnRect D_8011E1CC;
extern TurnRect D_8011E1F0;

/* Turns toward one of two areas, then walks its arc until the timer ends. */
void Big_actor02_act10(u8 *work) {
    u8 *state = work + 0x4E0;
    u8 *player = Player_work;
    TurnPos target;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 3;
        if (*(s16 *)(work + 0x56) > 0x800) {
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) == 0) {
                target.y = 0;
                target.x = D_8011E1F0.x + (D_8011E1F0.w >> 1);
                target.z = D_8011E1F0.z + (D_8011E1F0.d >> 1);
            } else {
                target.y = 0;
                target.x = D_8011E1CC.x + (D_8011E1CC.w >> 1);
                target.z = D_8011E1CC.z + (D_8011E1CC.d >> 1);
            }
        } else {
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
                target.y = 0;
                target.x = D_8011E1F0.x + (D_8011E1F0.w >> 1);
                target.z = D_8011E1F0.z + (D_8011E1F0.d >> 1);
            } else {
                target.y = 0;
                target.x = D_8011E1CC.x + (D_8011E1CC.w >> 1);
                target.z = D_8011E1CC.z + (D_8011E1CC.d >> 1);
            }
        }
        *(s16 *)(work + 0x66) = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(work + 0x14, &target, *(s16 *)(work + 0x56), 0x800) / 12;
        *(s16 *)(state + 4) = 0xC;
        *(s16 *)(state + 8) = 0;
    case 1:
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        if (work[0xA4] & 1) {
            Sound_call2(0xC8, work + 0x14);
        }
        if (--*(s16 *)(state + 4) <= 0) {
            if (*(s16 *)(work + 0x56) > 0x800) {
                *(s16 *)(work + 0x56) = 0xC00;
            } else {
                *(s16 *)(work + 0x56) = 0x400;
            }
            *(u16 *)state |= 1;
        }
        break;
    }
}

/* Spins in place while the timer runs, then flags that it has finished. */
void Big_actor02_act11(u8 *actor) {
    u8 *st = actor + 0x4E0;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x80) & 0xFFF;
        if (actor[0xA4] & 1) {
            Sound_call2(0xC8, actor + 0x14);
        }
        if (--*(s16 *)(st + 4) <= 0) {
            *(u16 *)st |= 1;
        }
        break;
    }
}

/* Walker settling onto the ground. Step 0 sets a 28-frame wait. Step 1 counts
 * it down, moves forward, snaps to the floor height, and goes back to its
 * last good position if the floor is more than 32 units above or below it. */
void Big_actor02_act4(u8 *actor) {
    u16 *wait = (u16 *)(actor + 0x4E0);
    s32 floor;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *)(actor + 0x44) = 0;
        wait[2] = 0x1C;
        wait[4] = 0;
        wait[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--wait[2] <= 0) {
            wait[0] |= 5;
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 3, 0, 0);
        func_8004B414(actor);
        floor = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = floor;
        *(s32 *)(actor + 0x20) = floor << 16;
        if (((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0)
                 ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                 : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
        }
        break;
    }
}

RODATA_FILE(04);
void Shot_free(void *);
void func_8005D6E8();

typedef struct { s16 x, y, z, pad; } Vec16_80111650;
typedef struct { s32 x, y, z, pad; } Vec32_80111650;
typedef struct { u8 b0, b1, b2; s8 shown; } Slot_80111650;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[2];
    u8 state;
} Part_80111650;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 life;
    u8 size;
    u8 pad4[0x34];
    Vec16_80111650 pos;
} Effect_80111650;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x34 - 6];
    Part_80111650 *left;
    Part_80111650 *right;
} Work_80111650;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 slot;
    u8 pad4[6];
    u8 stage;
    u8 count;
    u8 padC[8];
    Vec16_80111650 pos;
    Vec32_80111650 fixed;
    u8 pad2C[0x44 - 0x2C];
    Vec16_80111650 speed;
    Vec16_80111650 accel;
    Vec16_80111650 rot;
    u8 pad5C[0xAC - 0x5C];
    u8 action;
    u8 prevAction;
    u8 padAE[0xF8 - 0xAE];
    Slot_80111650 slots[12];
    u8 pad128[0x180 - 0x128];
    Vec16_80111650 joints[12];
    u8 pad1E0[0x4E0 - 0x1E0];
    Work_80111650 work;
} Actor_80111650;

#define actor ((Actor_80111650 *)arg)
/* Break-up of a large actor: throws off six pieces one after another (1),
   hides its limbs (2), falls until it lands and knocks its two attached parts
   loose (3), then waits for both and removes everything (4). */
void Big_actor02_act5(void *arg) {
    extern u16 D_8011E25C[];
    Work_80111650 *work = &actor->work;
    Actor_80111650 *player = (Actor_80111650 *)&Player_work;
    Effect_80111650 *effect;
    Vec16_80111650 pos;
    Vec32_80111650 fixed;
    s16 i;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->count = 0;
        work->timer = 0x12;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action = 4;
            actor->prevAction = 0xFF;
            work->timer = 4;
        } else {
            if (!(work->timer & 3)) {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect != NULL) {
                    effect->kind = 5;
                    effect->life = 0x80;
                    effect->size = 0x40;
                    pos = actor->pos;
                    fixed = actor->fixed;
                    actor->rot.y = (actor->rot.y + D_8011E25C[actor->count]) & 0xFFF;
                    actor->pos = actor->joints[actor->count];
                    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xB40, 0, 0);
                    effect->pos = actor->pos;
                    actor->pos = pos;
                    actor->fixed = fixed;
                    actor->rot.y = (actor->rot.y - D_8011E25C[actor->count]) & 0xFFF;
                }
                actor->count++;
            }
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 3;
        actor->speed.y = 0;
        actor->accel.y = 4;
        for (i = 6; i < 12; i++) {
            actor->slots[i].shown = -1;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speed.y * 16, 0);
        actor->speed.y += actor->accel.y;
        actor->pos.y -= 0x46;
        actor->fixed.y = actor->pos.y << 16;
        if (((s32 (*)(void *))func_8004B414)(actor) & 0x1000) {
            actor->flags &= 0xFD;
            i = ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_away_check_fixed)(
                &player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400);
            {
                Part_80111650 *part = work->left;

                if (!(part->state & 1)) {
                    if (!(part->state & 0x10) && i == 0) {
                        part->routine = 1;
                    } else {
                        part->routine = 2;
                    }
                }
            }
            {
                Part_80111650 *part = work->right;

                if (!(part->state & 1)) {
                    if (!(part->state & 0x10) && i == 0) {
                        part->routine = 1;
                    } else {
                        part->routine = 2;
                    }
                }
            }
            work->left->stage = 0;
            work->right->stage = 0;
            for (i = 0; i < 6; i++) {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect == NULL) {
                    break;
                }
                effect->kind = 5;
                effect->life = 0x80;
                effect->size = 0x40;
                effect->pos = actor->joints[i];
                actor->slots[i].shown = -1;
            }
            actor->stage = 4;
        }
        actor->pos.y += 0x46;
        actor->fixed.y = actor->pos.y << 16;
        break;
    case 4:
        if ((work->left->state & 1) && (work->right->state & 1)) {
            ((void (*)(void *))func_8005D6E8)(actor);
            ((void (*)(void *))Big_actor_free)(actor);
            ((void (*)(void *))Shot_free)(work->left);
            ((void (*)(void *))Shot_free)(work->right);
            ((void (*)(void *, void *, s32))func_80047228)(actor, actor->joints, actor->slot);
        }
        break;
    }
}
#undef actor

typedef struct { s16 x, y, z, pad; } Vec_80109638;
typedef struct { s32 x, y, z, pad; } Fixed_80109638;
typedef struct {
    u8 pad00[9];
    u8 routine;
    u8 step;
    u8 pad0B[9];
    Vec_80109638 pos;
    Fixed_80109638 fixed;
    Vec_80109638 prevPos;
    Fixed_80109638 prevFixed;
    u8 pad44[0x68];
    u8 action;
} Actor_80109638;
typedef struct {
    u8 state;
    u8 pad01;
    u8 kind;
    u8 type;
    u8 pad04[0x34];
    Vec_80109638 pos;
} Effect_80109638;
typedef struct {
    u16 flags;
    u8 pad02[2];
    s16 timer;
    u8 pad06[2];
    s16 count;
    u8 pad0A[0x2A];
    u8 *left;
    u8 *right;
} Work_80109638;

/* Slam attack: raises both arms, strikes, throws three dust clouds with a camera shake, then sets the finished flag. */
void Big_actor02_act6(void *arg) {
    extern s16 D_8011E268[];
    Actor_80109638 *actor = arg;
    Work_80109638 *work = (Work_80109638 *)((u8 *)arg + 0x4E0);
    Effect_80109638 *effect;
    s32 i;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 0xB;
        work->timer = 0xD;
        work->count = 0;
        ((void (*)(s32, void *))Sound_call2)(0xBF, &actor->pos);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 0xA;
        work->left[9] = 3;
        work->right[9] = 3;
        *(s16 *)(work->left + 0xA) = 0;
        *(s16 *)(work->right + 0xA) = 0;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->action++;
        work->timer = 0x14;
        ((void (*)(s32, void *))Sound_call2)(0xC0, &actor->pos);
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
            work->timer = 0xA;
        } else {
            if (work->timer == 3) {
                for (i = 0; i < 3; i++) {
                    effect = ((void *(*)())Effect_alloc)();
                    if (effect != NULL) {
                        effect->state = 5;
                        effect->kind = 0x80;
                        effect->type = 0x42;
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, D_8011E268[i], 0, 0);
                        effect->pos = actor->pos;
                        actor->pos = actor->prevPos;
                        actor->fixed = actor->prevFixed;
                    }
                }
                ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x7D0, 0x1388, &actor->pos);
                ((void (*)(s32, void *))Sound_call2)(0xC1, &actor->pos);
            }
            break;
        }
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 5;
        actor->action++;
        work->timer = 0xF;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, w;
} Vec_801098F0;

typedef struct {
    s32 v[4];
} Quad_801098F0;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    u8 padC;
    u8 variant;
    u8 padE[0x38 - 0xE];
    Vec_801098F0 pos;
} Object_801098F0;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x34 - 0xA];
    Object_801098F0 *left;
    Object_801098F0 *right;
} Work_801098F0;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 step;
    u8 stage;
    u8 padC;
    u8 variant;
    u8 padE[6];
    Vec_801098F0 pos;
    Quad_801098F0 turn;
    Vec_801098F0 homePos;
    Quad_801098F0 homeTurn;
    u8 pad44[0x80 - 0x44];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action;
    u8 nextAction;
    u8 padAE[0x4E0 - 0xAE];
    Work_801098F0 work;
} Actor_801098F0;

/* Slam attack: wind up, start both arms, strike with three effects and a camera shake, then recover. */
void Big_actor02_act13(Actor_801098F0 *actor) {
    extern s16 D_8011E270[];
    Work_801098F0 *work = &actor->work;
    Object_801098F0 *effect;
    s32 i;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 0xB;
        work->timer = 0xD;
        work->count = 0;
        ((void (*)(s32, void *))Sound_call2)(0xBF, &actor->pos);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 0xA;
        work->left->routine = 3;
        work->right->routine = 3;
        work->left->stage = 0;
        work->right->stage = 0;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->action++;
        work->timer = 0x14;
        ((void (*)(s32, void *))Sound_call2)(0xC0, &actor->pos);
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
            work->timer = 0xA;
        } else {
            if (work->timer == 3) {
                for (i = 0; i < 3; i++) {
                    effect = ((void *(*)(void))Effect_alloc)();
                    if (effect != 0) {
                        effect->kind = 5;
                        effect->size = 0x80;
                        effect->look = 0x42;
                        effect->variant = 2;
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, D_8011E270[i], 0, 0);
                        effect->pos = actor->pos;
                        actor->pos = actor->homePos;
                        actor->turn = actor->homeTurn;
                    }
                }
                ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x7D0, 0x1388, &actor->pos);
                ((void (*)(s32, void *))Sound_call2)(0xC1, &actor->pos);
            }
            break;
        }
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 5;
        actor->action++;
        work->timer = 0xF;
    case 5:
        if (--work->timer < 0) {
            if (actor->distance < 0xC8000) {
                actor->routine = 3;
                actor->variant = 0xD;
                *(s16 *)&actor->step = 0;
                actor->action = actor->nextAction;
            } else {
                actor->routine = 0xA;
                actor->variant = 8;
                *(s16 *)&actor->step = 0;
                actor->action = actor->nextAction;
            }
        }
        break;
    }
}

typedef struct {
    u8 pad0[9];
    u8 state;
    s16 step;
    u8 padC[2];
    s8 flags;
} Leg_80109BD8;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    s16 rest;
    s16 count;
    u8 padA[0x34 - 0xA];
    Leg_80109BD8 *left;
    Leg_80109BD8 *right;
} Work_80109BD8;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage;
    u8 step;
    u8 padC;
    u8 kind;
    u8 padE[6];
    s16 pos[4];
    s32 fixed[4];
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_80109BD8 work;
} Actor_80109BD8;

/* Stomp attack: raises the body, drops both legs when the player is in
   range, waits until both have landed and been pulled back, and then picks
   the next routine by whether the player is still in front. */
void Big_actor02_act7(void *arg) {
    Actor_80109BD8 *actor = arg;
    Work_80109BD8 *work = &actor->work;
    Actor_80109BD8 *player = (Actor_80109BD8 *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 6;
        work->timer = 0x32;
        work->count = 0;
        work->flags &= ~4;
        ((void (*)(s32, void *))Sound_call2)(0xC3, actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action++;
            work->timer = 0x14;
        } else {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(actor->fixed, actor->angle, 0x100, player->fixed, player->angle, 0x800) == 0) {
                actor->stage = 4;
                actor->action = 9;
                work->timer = 0xB;
            } else if (work->timer == 8) {
                if ((work->left->flags & 1) == 0) {
                    work->left->state = 4;
                }
                if ((work->right->flags & 1) == 0) {
                    work->right->state = 4;
                }
                work->left->step = 0;
                work->right->step = 0;
                ((void (*)(s32, void *))Sound_call2)(0xC4, actor->pos);
            }
            break;
        }
    case 2:
        if (work->timer == 0 && (work->left->flags & 5) && (work->right->flags & 5)) {
            actor->stage = 3;
            actor->action++;
            work->timer = 0xA;
            work->left->flags &= ~4;
            work->right->flags &= ~4;
        } else {
            if (work->timer != 0) {
                work->timer--;
            }
            break;
        }
    case 3:
        if (work->timer == 0 && (work->left->flags & 3) && (work->right->flags & 3)) {
            actor->stage = 4;
            actor->action++;
            work->timer = 0xB;
            work->left->flags &= ~2;
            work->right->flags &= ~2;
        } else {
            if (work->timer != 0) {
                work->timer--;
            } else {
                work->left->flags |= 8;
                work->right->flags |= 8;
            }
            break;
        }
    case 4:
        if (--work->timer < 0) {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(actor->fixed, actor->angle, 0x80, player->fixed, player->angle, 0x800) != 0) {
                actor->routine = 2;
            } else {
                actor->routine = 3;
                actor->kind = 2;
            }
            *(s16 *)&actor->stage = 0;
            work->rest = 0x3C;
            work->flags |= 4;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80109F6C;
typedef struct { s32 x, y, z, pad; } Vec32_80109F6C;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[2];
    s8 flags;
} Arm_80109F6C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, rest, step;
    u8 padA[0x2A];
    Arm_80109F6C *left, *right;
    s16 delay;
} Work_80109F6C;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC;
    u8 next;
    u8 padE[6];
    Vec16_80109F6C pos;
    Vec32_80109F6C fixed;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_80109F6C work;
} Actor_80109F6C;

/* Swings both arms at the player. The arms are started when the player is in
   front, and each stage waits until both arms report that they are ready.
   When the player is not in front, or the arms are done, the actor rests. */
void Big_actor02_act12(void *arg) {
    Actor_80109F6C *actor = arg;
    Work_80109F6C *work = &actor->work;
    Actor_80109F6C *player = (Actor_80109F6C *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 6;
        work->timer = 0x32;
        work->step = 0;
        work->flags &= ~4;
        ((void (*)(s32, void *))Sound_call2)(0xC3, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action++;
            work->timer = 0x14;
        } else {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fixed, actor->angle, 0x100, &player->fixed, player->angle, 0x800) == 0) {
                actor->stage = 4;
                actor->action = 9;
                work->timer = 0xB;
            } else if (work->timer == 8) {
                if (!(work->left->flags & 1)) {
                    work->left->routine = 4;
                }
                if (!(work->right->flags & 1)) {
                    work->right->routine = 4;
                }
                work->left->stage = 0;
                work->right->stage = 0;
                ((void (*)(s32, void *))Sound_call2)(0xC4, &actor->pos);
            }
            break;
        }
    case 2:
        if (work->timer == 0 && (work->left->flags & 5) && (work->right->flags & 5)) {
            actor->stage = 3;
            actor->action++;
            work->timer = 0xA;
            work->left->flags &= ~4;
            work->right->flags &= ~4;
        } else {
            if (work->timer != 0) {
                work->timer--;
            }
            break;
        }
    case 3:
        if (work->timer == 0 && (work->left->flags & 3) && (work->right->flags & 3)) {
            actor->stage = 4;
            actor->action++;
            work->timer = 0xB;
            work->left->flags &= ~2;
            work->right->flags &= ~2;
        } else {
            if (work->timer != 0) {
                work->timer--;
            } else {
                work->left->flags |= 8;
                work->right->flags |= 8;
            }
            break;
        }
    case 4:
        if (--work->timer < 0) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            actor->next = 8;
            work->rest = 0x3C;
            work->delay = 0x78;
            work->flags |= 4;
        }
        break;
    }
}

#include "stage_trigger_box.h"

extern TriggerBox D_8011E238;
extern TriggerBox D_8011E244;

/* Waits for the player to enter one of the two doorway boxes. */
void Big_actor02_act14(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u8 *player = Player_work;
    u32 dx;
    u32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        dx = *(s16 *)(player + 0x14) - D_8011E238.x;
        dz = *(s16 *)(player + 0x18) - D_8011E238.z;
        if (dx < D_8011E238.width && dz < D_8011E238.depth) {
            actor[9] = 9;
            actor[0xA] = 1;
            actor[0xAC] = 2;
            *(s16 *)(sub + 4) = 0x20;
            *(u16 *)sub &= 0xFFFB;
            *(s16 *)(actor + 0x56) = 0;
            *(s16 *)(sub + 0x3E) = 3;
            *(u8 **)(sub + 0x40) = (u8 *)&D_8011E238 - 0x70;
        } else {
            dx = *(s16 *)(player + 0x14) - D_8011E244.x;
            dz = *(s16 *)(player + 0x18) - D_8011E244.z;
            if (dx < D_8011E244.width && dz < D_8011E244.depth) {
                actor[9] = 9;
                actor[0xA] = 1;
                actor[0xAC] = 2;
                *(s16 *)(actor + 0x18) += 0x200;
                *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
                *(s16 *)(sub + 4) = 0x20;
                *(u16 *)sub &= 0xFFFB;
                *(s16 *)(actor + 0x56) = 0x800;
                *(s16 *)(sub + 0x3E) = 1;
                *(u8 **)(sub + 0x40) = (u8 *)&D_8011E244 - 0x4C;
            }
        }
        break;
    }
}

s32 Pl_invincible_on();

/* Takes the pending damage and plays the matching hit sound. */
s32 func_80112918(u8 *work) {
    u8 *extra = work + 0x4E0;
    s32 damage = *(s32 *)(work + 0x4F4) & 0xFFFFFF;
    s32 limit;

    if (damage != 0) {
        if (*(s32 *)(work + 0x4F4) & 0x18000000) {
            *(u16 *)(work + 0xB2) = *(u16 *)(work + 0x6E);
            *(u16 *)(work + 0x6E) -= damage;
            if (*(s16 *)(work + 0x6E) <= 0) {
                ;
                if (*(s8 *)&Game_stage_no != 0) {
                    *(u16 *)(work + 0x6E) = 0;
                    *(u16 *)(work + 0x4E0) = (*(u16 *)(work + 0x4E0) & 0xFFFD) | 4;
                    damage = Big_actor_param_tbl[work[2]][work[3] * 16 + 9];
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                } else if (Pl_invincible_on()) {
                    *(u16 *)(work + 0x6E) = 0;
                    *(u16 *)(work + 0x4E0) &= 0xFFFD;
                } else {
                    *(u16 *)(work + 0x6E) = 1;
                }
            }
            if (*(u16 *)extra & 4) {
                *(s16 *)(extra + 0xA) = *(s16 *)(extra + 0xA) + (damage < 10 ? 10 : damage);
                limit = Big_actor_param_tbl[work[2]][work[3] * 16 + 9] * 4;
                if (damage >= limit || *(s16 *)(extra + 0xA) >= limit) {
                    Sound_call2(0xA2, work + 0x14);
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                    *(s16 *)(extra + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, work + 0x14);
                }
            } else {
                limit = Big_actor_param_tbl[work[2]][work[3] * 16 + 9] * 4;
                if (damage >= limit || *(s16 *)(extra + 0xA) >= limit) {
                    Sound_call2(0xA2, work + 0x14);
                } else {
                    Sound_call2(0xA0, work + 0x14);
                }
            }
            *(s16 *)(work + 0x15E) = 0x7FFF;
            (*(u8 **)(extra + 0x34))[0xE] |= 0x20;
            (*(u8 **)(extra + 0x38))[0xE] |= 0x20;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*Shot06_mode_tbl[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void Shot06_main(UpdateActor *actor) {
    u16 pos[4];

    Shot06_mode_tbl[actor->routine](actor);
    if (!(actor->pad3[0] & 1)) {
        actor->padE[1]++;
    }
    if ((s8) actor->padE[1] == 6) {
        actor->padE[1] = 0;
    }
    pos[0] = M2C_FIELD(actor, u16 *, 0x90);
    pos[1] = M2C_FIELD(actor, u16 *, 0x92);
    pos[2] = M2C_FIELD(actor, u16 *, 0x94);
    if (!(actor->pad3[0] & 1)) {
        if (actor->padA[0] != 0) {
            Hit_sphere_add(pos, 0x20, 0, 0x4000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(pos, 0x20, 0, 0x8000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        }
        func_80051BAC(actor);
    }
    Shadow_queue_obj(actor, 0x3C, 0x200, 0);
}

extern TextureOffset D_8011E278[], D_8011E290[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 func_801135DC(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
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
        object->u = D_8011E290[object->frame].u;
        object->v = D_8011E290[object->frame].v;
    } else {
        object->u = D_8011E278[object->frame].u;
        object->v = D_8011E278[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801135DC(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

s32 Obj_move_accel_limited(ThrownObject *);
void func_8011396C(ThrownObject *object, void *request);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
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
            func_8011396C(obj, effect);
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
        obj->u = D_8011E290[obj->frame].u;
        obj->v = D_8011E290[obj->frame].v;
    } else {
        obj->u = D_8011E278[obj->frame].u;
        obj->v = D_8011E278[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (func_801135DC(obj)) {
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

/* Turns the object into a sprite at its position, spawns the follow-up and removes it. */
void Shot06_free(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_8011E290[obj->frame].u;
        obj->v = D_8011E290[obj->frame].v;
    } else {
        obj->u = D_8011E278[obj->frame].u;
        obj->v = D_8011E278[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        func_8011396C(obj, work);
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
        func_8011396C(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* A thrown object lying on the ground. A hit sends it flying away from the
   player again; a destroying hit, or the end of its time, bursts it. Near the
   end of its time it flashes, faster in the last half. */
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
            obj->u = D_8011E290[obj->frame].u;
            obj->v = D_8011E290[obj->frame].v;
        } else {
            obj->u = D_8011E278[obj->frame].u;
            obj->v = D_8011E278[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    func_801135DC(obj);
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

/* Start the effect sprite: colour, position history and texture frame. */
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
        M2C_FIELD(actor, u8 *, 0x96) = D_8011E290[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011E290[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_8011E278[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011E278[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void func_8004AC8C(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Handles what a thrown object touched this frame. On the floor it bounces at
   five eighths of its speed, or stops when it is slow. It makes its sound and
   a puff of dust with its own sprite. Returns 1 once it has come to rest. */
s16 func_801135DC(ThrownObject *object) {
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

#undef W4A
#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#undef W4S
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

/* Fills an effect request at the object's position. */
void func_8011396C(ThrownObject *object, void *request) {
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

/* Fills an effect request at the object's position. */
void Effect19_fill(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

void Shot09_main(u8 *work) {
    Shot09_mode_tbl[work[0x8]](work);
}

extern u8 Player_work[];
s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80113A3C;
typedef struct { s32 w[4]; } Words4_80113A3C;

/* Sets up a shot's sprite, then aims its velocity according to its kind. */
void Shot09_init(u8 *obj) {
    u8 *player = Player_work;

    *(s32 *)(obj + 0x88) = 0x3D08000E;
    *(s32 *)(obj + 0x8C) = 0x2C808080;
    *(s32 *)(obj + 0x10) = 0;
    *(s32 *)(obj + 0x78) = 0;
    obj[0] |= 0x22;
    *(s16 *)(obj + 0x90) = *(s16 *)(obj + 0x14) = *(s32 *)(obj + 0x1C) >> 16;
    *(s16 *)(obj + 0x92) = *(s16 *)(obj + 0x16) = *(s32 *)(obj + 0x20) >> 16;
    *(s16 *)(obj + 0x94) = *(s16 *)(obj + 0x18) = *(s32 *)(obj + 0x24) >> 16;
    *(Words4_80113A3C *)(obj + 0x34) = *(Words4_80113A3C *)(obj + 0x1C);
    *(Bytes8_80113A3C *)(obj + 0x2C) = *(Bytes8_80113A3C *)(obj + 0x14);
    obj[0x96] = 0xE0;
    obj[0x97] = 0x20;
    *(s16 *)(obj + 0x98) = 0x20;
    obj[0xD] = 0x14;
    *(s16 *)(obj + 0x9A) = 0;
    switch (obj[3]) {
    case 3:
        *(s16 *)(obj + 0x98) = 0x30;
        *(s32 *)(obj + 0x8C) = 0x2C8080FF;
        obj[0xD] = 0x28;
    case 0:
        obj[8] = 1;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xB] = 0x78;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = (u32)(-rsin(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(obj + 0x16)) / ((Obj_distance(obj, player) + 0x24) / 36);
        *(s16 *)(obj + 0x48) = (u32)(-rcos(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        break;
    case 1:
        obj[8] = 2;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = 0x200;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    case 2:
        obj[8] = 3;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x44) = *(s8 *)(obj + 0xC) << 4;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    }
    if (func_80049C24(obj)) {
        Shot_free(obj);
    }
    *(s32 *)(obj + 0x9C) = 0;
    Sound_call2(0x1AF, obj + 0x14);
}

extern u8 D_8011E2D0[];
s32 func_80049C24(void *);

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

/* A shot that flies straight, pushed sideways by a steady drift. Each frame
   it keeps its last position, steps its four-frame picture from the table,
   moves, and every second frame leaves a trail piece where it was a frame
   ago. It ends when its life runs out, when it touches the ground or when
   it has hit something; otherwise it registers itself as a hit box. */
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
        shot->frameU = ((u8 *)&D_8011E2D0)[shot->stage];
        shot->frameV = ((u8 *)&D_8011E2D0)[shot->stage + 1];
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

extern u8 D_8011E2D0[];
void Shot_free(void *);
void Obj_move_by_heading(void *, s32, s32, s32);
TrailEffect *Effect_alloc(void);
s32 func_80049C24(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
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
        shot->u = D_8011E2D0[shot->frame];
        shot->v = D_8011E2D0[shot->frame + 1];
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

extern u8 D_8011E2D0[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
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
        shot->u = D_8011E2D0[shot->frame];
        shot->v = D_8011E2D0[shot->frame + 1];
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

void Shot09_mode4(void) {
    ((void (*)())Shot_free)();
}

extern s32 (*Shot0A_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot0A_main(void *arg0) {
    Shot0A_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
}

extern u8 D_8011E2F8[];
extern u8 *Obj_work_get(s32);
extern void Sight_probe_reset(u8 *);
extern void Shot0A_play(u8 *);

/* Sets up the actor and runs its first update. */
void Shot0A_init(u8 *actor) {
    *(u8 **)(actor + 0xF0) = Obj_work_get(*(s8 *)(actor + 0xC));
    if (!(actor[0xE] & 1)) {
        actor[0] |= 2;
    }
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s32 *)(actor + 0x88) = *(s32 *)(*(u8 **)(actor + 0xF0) + 0x88);
    *(s16 *)(actor + 0xB2) = *(s8 *)(actor + 0xD);
    *(s16 *)(actor + 0xBC) = 0x10;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xD0) = 0;
    Sight_probe_reset(actor + 0xE0);
    *(s32 *)(actor + 0xF4) = 0x1000;
    *(s32 *)(actor + 0xF8) = 0x1000;
    *(s32 *)(actor + 0xFC) = 0x1000;
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_8011E2F8;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
    Shot0A_play(actor);
}

void RotMatrix();
s32 func_801157F0(u8 *);
void Hit_capsule_add();

typedef struct { s16 x, y, z, pad; } Vec16_801144E8;
typedef struct { s32 x, y, z, pad; } Vec32_801144E8;
typedef struct { s32 word[8]; } Matrix_801144E8;

typedef struct {
    u8 pad0[0x180];
    Vec16_801144E8 spots[0x18];
    Matrix_801144E8 matrices[1];
} Parent_801144E8;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u8 tint;
    u8 pad9;
    s16 wait;
    Vec16_801144E8 ahead;
    u8 trail[0x20];
    Parent_801144E8 *parent;
} Work_801144E8;

typedef struct {
    u8 flags;
    u8 size;
    u8 pad2[7];
    u8 routine;
    u8 stage;
    u8 step;
    u8 padC;
    s8 part;
    u8 status;
    u8 padF[5];
    Vec16_801144E8 pos;
    Vec32_801144E8 fixed;
    Vec16_801144E8 prevPos;
    Vec32_801144E8 prevFixed;
    u8 pad44[0x10];
    Vec16_801144E8 rot;
    Vec16_801144E8 prevRot;
    u8 pad64[0x8C - 0x64];
    Matrix_801144E8 matrix;
    Vec16_801144E8 place;
    s32 colour;
    u8 padB8[4];
    Work_801144E8 work;
} Actor_801144E8;

/* Per-frame update: keeps the previous place, flashes when hit, follows the
   parent's part while attached, runs the current routine, rebuilds the
   matrix, and probes the ground and the way ahead. */
extern void Shot0A_play(u8 *arg) {
    extern void (*Shot0A_act_tbl[])(void *);
    extern Vec16_801144E8 D_8011E988;
    void ScaleMatrix(void *, void *);
    extern Vec32_801144E8 D_8011E990;
    Actor_801144E8 *actor = arg;
    Work_801144E8 *work = &actor->work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->status & 0x20) {
        actor->status &= ~0x20;
        actor->colour = 0xFFFFFF;
    } else {
        actor->colour = 0x808080;
    }
    work->random = ((s32 (*)(void))rand)();
    if ((actor->flags & 2) && (work->flags & 0x10)) {
        actor->pos = work->parent->spots[actor->part];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->place = actor->pos;
        actor->matrix = work->parent->matrices[actor->part];
        actor->place.pad = actor->part;
    }
    if (work->flags & 2) {
        ((void (*)(void *))func_801157F0)(actor);
    }
    Shot0A_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        actor->routine = 0;
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (!(work->flags & 0x10)) {
        actor->place = actor->pos;
        actor->place.pad = actor->part;
        D_8011E988.x = actor->rot.z;
        D_8011E988.y = actor->rot.x;
        D_8011E988.z = actor->rot.y;
        ((void (*)(void *, void *))RotMatrix)(&D_8011E988, &actor->matrix);
        D_8011E990.x = 0x200;
        D_8011E990.y = 0x200;
        D_8011E990.z = 0x200;
        ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, &D_8011E990);
    }
    if (work->flags & 0x40) {
        D_8011E988 = actor->pos;
        D_8011E990 = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        actor->pos = D_8011E988;
        actor->fixed = D_8011E990;
    }
    if ((actor->flags & 1) && (work->flags & 8)) {
        D_8011E988 = actor->pos;
        D_8011E990 = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        work->ahead = actor->pos;
        actor->pos = D_8011E988;
        actor->fixed = D_8011E990;
        ((void (*)(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_capsule_add)(&work->ahead, 0x50, &actor->pos, 0x40, 0x200, 0xA000, actor->size, work->trail, work->tint | 0x9880000, 0x800000, 0);
    }
}

void Shot0A_free(void) {
    ((void (*)())Shot_free)();
}

/* Does nothing. */
void Shot0A_act0(void) {
}

#include "stage_grab_vec.h"

extern GrabVec8011085C D_8011E9A0;
extern GrabBlock8011085C D_8011E9A8;

/* Pulls the player toward the actor, then releases an effect. */
void Shot0A_act1(u8 *actor) {
    u8 *state = actor + 0xBC;
    GrabPlayer8011085C *player = (GrabPlayer8011085C *)Player_work;
    u8 *actorPos;
    u8 *effect;
    s16 heading;
    s32 timer;
    GrabVec8011085C *playerPos;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        D_8011E9A0 = player->pos;
        D_8011E9A8 = *(GrabBlock8011085C *)Player_pos_fixed;
        do {
            playerPos = &player->pos;
            actorPos = actor + 0x14;
            heading = Player_heading;
            *(s16 *)(actor + 0x54) = 0;
            *(s16 *)(actor + 0x58) = 0xC00;
            Player_heading = Vec_heading(playerPos, actorPos);
        } while (0);
        if (actor[0xE] & 0x40) {
            Obj_move_by_heading(player, 0, 0, 0x800);
        } else {
            Obj_move_by_heading(player, 0, 0, -0x800);
        }
        *(s16 *)(actor + 0x56) = Vec_heading(actorPos, playerPos);
        *(s16 *)(actor + 0x44) = (player->pos.x - *(s16 *)(actor + 0x14)) / 32;
        *(s16 *)(actor + 0x48) = (player->pos.z - *(s16 *)(actor + 0x18)) / 32;
        player->pos = D_8011E9A0;
        player->block = D_8011E9A8;
        player->heading = heading;
        *(s16 *)(state + 4) = 0x15;
        state[8] = 0;
        *(u16 *)state = (*(u16 *)state & 0xFFEF) | 0x40;
    case 1:
        timer = *(u16 *)(state + 4) - 1;
        *(s16 *)(state + 4) = timer;
        *(s16 *)(actor + 0x46) = (0x10 - timer) * 2;
        *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
        *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
        *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        if (!(func_8004B414((UpdateActor *)actor) & 0x3F00) && !(*(s32 *)(state + 0x14) & 0x2000000)) {
            break;
        }
        actor[0xA] = 2;
    case 2:
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0;
            Obj_move_by_heading(actor, 0x1000, 0, 0);
            *(GrabVec8011085C *)(effect + 0x38) = *(GrabVec8011085C *)(actor + 0x14);
        }
        actor[0] &= 0xFD;
        actor[0xE] |= 1;
        *(u16 *)state = (*(u16 *)state | 1) & 0xFFA1;
        break;
    }
}

typedef struct { s16 x[4]; } Pos80110BA0;

// Rise while a timer runs, then burst and hide.
void Shot0A_act2(u8 *actor) {
    u8 *sub = actor + 0xBC;
    u8 *effect;
    u8 *other;

    switch (actor[0xA]) {
    case 0:
        other = *(u8 **) (actor + 0xF0);
        actor[0xA] = 1;
        *(s16 *) (actor + 0x48) = 0;
        *(s16 *) (actor + 0x54) = 0;
        *(u16 *) (actor + 0x56) = *(u16 *) (other + 0x56);
        *(s16 *) (actor + 0x58) = 0xC00;
        *(s16 *) (actor + 0xC0) = 0x20;
        actor[0xC4] = 0;
        *(u16 *) (actor + 0xBC) = (*(u16 *) (actor + 0xBC) & 0xFFEF) | 0x40;
    case 1:
        if ((s16) --*(u16 *) (sub + 4) >= 0) {
            *(s16 *) (actor + 0x46) = (0x20 - *(u16 *) (sub + 4)) << 1;
            *(u16 *) (actor + 0x16) += *(u16 *) (actor + 0x46);
            *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x16) << 0x10;
            if (!(func_8004B414(actor) & 0x3F00) && !(*(s32 *) (sub + 0x14) & 0x2000000)) {
                break;
            }
        }
        actor[0xA] = 2;
    case 2:
        effect = Effect_alloc();
        if (effect) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0;
            *(Pos80110BA0 *) (effect + 0x38) = *(Pos80110BA0 *) (actor + 0x14);
        }
        actor[0] &= 0xFD;
        actor[0xE] |= 1;
        *(u16 *) sub = (*(u16 *) sub | 1) & 0xFFA1;
        break;
    }
}

/* Swells the part up and lets it shrink back, then applies the scale. */
void Shot0A_act3(u8 *work) {
    void ScaleMatrix(void *, void *);
    u8 *sub = work + 0xBC;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(sub + 4) = 0xA;
        sub[8] = 0;
        *(s32 *)(sub + 0x38) = 0x1000;
        *(s32 *)(sub + 0x3C) = 0x1000;
        *(s32 *)(sub + 0x40) = 0x1000;
    case 1:
        if (--*(s16 *)(sub + 4) >= 0) {
            *(s32 *)(sub + 0x3C) += 0x199;
            break;
        }
        work[0xA] = 2;
        *(s16 *)(sub + 4) = 0x1E;
        *(s32 *)(sub + 0x3C) = 0x2000;
    case 2:
        if (--*(s16 *)(sub + 4) >= 0) {
            break;
        }
        work[0xA] = 3;
        *(s16 *)(sub + 4) = 0xF;
    case 3:
        if (--*(s16 *)(sub + 4) < 0) {
            *(s32 *)(sub + 0x3C) = 0x1000;
            *(u16 *)sub |= 1;
        } else {
            *(s32 *)(sub + 0x3C) -= 0x111;
        }
        break;
    }
    ScaleMatrix(work + 0x8C, sub + 0x38);
}

RODATA_FILE(05);
M2C_UNK Camera_swing_set(M2C_UNK);

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 life;
    u8 size;
    u8 pad4[0x18];
    s16 x, y, z;
} Puff_80110E58;

typedef struct Actor_80110E58 Actor_80110E58;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u16 frame;
    u8 power;
    u8 pad9[0xB];
    s32 hit;
    u8 pad18[0x34 - 0x18];
    Actor_80110E58 *owner;
} Work_80110E58;

struct Actor_80110E58 {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[2];
    s8 slot;
    u8 state;
    u8 padF[5];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    u8 pad2C[0x44 - 0x2C];
    Vec16_80110E58 speed;
    Vec16_80110E58 accel;
    Vec16_80110E58 rot;
    u8 pad5C[0xBC - 0x5C];
    Work_80110E58 work;
    u8 padF4[0x180 - 0xF4];
    Vec16_80110E58 joints[8];
};

#define actor ((Actor_80110E58 *)arg)
/* A fist that its owner fires off: it shakes (0, 1), pulls back (2), flies
   until it hits something or passes the player (3, 4), then turns to its
   owner (5), flies home in two legs (6, 7) and settles (8). It leaves a puff
   of smoke every other frame on the way out. */
void Shot0A_act4(void *arg) {
    Work_80110E58 *work = &actor->work;
    Actor_80110E58 *player = (Actor_80110E58 *)&Player_work;
    Puff_80110E58 *puff;
    Vec16_80110E58 pos;
    Vec16_80110E58 rot;
    Vec32_80110E58 fixed;
    s32 turn;

    if (work->hit & 0x2000000) {
        work->power = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->rot.x = 0;
        actor->rot.y = work->owner->rot.y;
        actor->rot.z = 0xC00;
        actor->state |= 0x10;
        work->timer = 0xA;
        work->frame = 0;
        work->flags = (work->flags & 0xFFEF) | 0x48;
        ((void (*)(s32, void *))Sound_call2)(0xC5, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->speed.x = 0x100;
            work->power = 0x20;
            work->timer = 0x14;
        } else {
            if (work->timer & 1) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x40, 0, 0);
            } else {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x40, 0, 0);
            }
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            actor->speed.x >>= 1;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, (actor->speed.x + 8) << 4, 0xA0, 0);
            break;
        }
        actor->stage = 3;
        actor->speed.y = 0xC;
        actor->accel.y = 4;
        actor->speed.x = 0x30;
        actor->accel.x = 0x10;
        work->timer = 8;
    case 3:
        if (work->timer != 0) {
            actor->speed.x += actor->accel.x;
            work->timer--;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed.x << 4, 0, 0);
        if ((((s32 (*)(void *))func_8004B414)(actor) & 0x3F00) || (work->hit & 0x2000000)) {
            if (work->timer == 0) {
                actor->stage = 5;
                actor->state |= 4;
                ((void (*)(s32))Camera_swing_set)(0xA);
                ((void (*)(s32, void *))Sound_call2)(0xC6, &actor->pos);
            }
        }
        if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_away_check_fixed)(
                &player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400) != 0) {
            actor->stage = 4;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, (actor->speed.x + 8) << 4, 0, 0);
        turn = ((s32 (*)(void *))func_8004B414)(actor);
        actor->speed.x >>= 1;
        if (turn & 0x3F00) {
            actor->stage = 5;
            actor->state |= 4;
            ((void (*)(s32))Camera_swing_set)(0xA);
            ((void (*)(s32, void *))Sound_call2)(0xC6, &actor->pos);
        }
        if (actor->speed.x == 0) {
            actor->stage = 5;
            actor->state |= 4;
        }
        break;
    case 5:
        if (!(actor->state & 8)) {
            break;
        }
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &work->owner->joints[actor->slot], &actor->pos, actor->rot.y, 0x20);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if ((s16)turn != 0) {
            break;
        }
        actor->stage = 6;
        pos = actor->pos;
        fixed = actor->fixed;
        rot = actor->rot;
        actor->rot = work->owner->rot;
        actor->pos = work->owner->joints[actor->slot];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x400, 0, 0);
        actor->speed.x = (actor->pos.x - pos.x) / 32;
        actor->speed.y = (actor->pos.y - pos.y) / 32;
        actor->speed.z = (actor->pos.z - pos.z) / 32;
        actor->pos = pos;
        actor->fixed = fixed;
        actor->rot = rot;
        work->timer = 0x20;
    case 6:
        if (--work->timer >= 0) {
            actor->pos.x += actor->speed.x;
            actor->pos.y += actor->speed.y;
            actor->pos.z += actor->speed.z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            break;
        }
        actor->stage = 7;
        actor->speed.x = (work->owner->joints[actor->slot].x - actor->pos.x) / 16;
        actor->speed.y = (work->owner->joints[actor->slot].y - actor->pos.y) / 16;
        actor->speed.z = (work->owner->joints[actor->slot].z - actor->pos.z) / 16;
        work->timer = 0x10;
    case 7:
        if (--work->timer >= 0) {
            actor->pos.x += actor->speed.x;
            actor->pos.y += actor->speed.y;
            actor->pos.z += actor->speed.z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            break;
        }
        actor->stage = 8;
        work->timer = 4;
        ((void (*)(s32, void *))Sound_call2)(0xC7, &actor->pos);
    case 8:
        if (--work->timer < 0) {
            work->flags = (work->flags | 0x11) & 0xFFB7;
            actor->state = (actor->state | 2) & 0xE7;
        } else if (work->timer & 1) {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x40, 0, 0);
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x40, 0, 0);
        }
        break;
    }
    if (actor->stage < 5 && !(work->frame++ & 1)) {
        puff = ((void *(*)(void))Effect_alloc)();
        if (puff != NULL) {
            pos = actor->pos;
            fixed = actor->fixed;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x300, 0, 0);
            puff->kind = 9;
            puff->life = 0xF;
            puff->size = 0;
            puff->x = actor->pos.x;
            puff->y = actor->pos.y;
            puff->z = actor->pos.z;
            actor->pos = pos;
            actor->fixed = fixed;
        }
    }
}
#undef actor

/* Takes a hit: subtracts the damage and plays the matching sound. */
s32 func_801157F0(u8 *work) {
    s32 damage = *(s32 *)(work + 0xD0) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(work + 0xD0) & 0x38000000) {
            if ((s16)(*(u16 *)(work + 0x6E) -= damage) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                Sound_call2(0xA2, work + 0x14);
            } else {
                Sound_call2(0xA0, work + 0x14);
            }
            *(s32 *)(work + 0xB4) = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

extern s32 (*Shot0B_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot0B_main(void *arg0) {
    Shot0B_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xbc) = 0;
}

#include "stage_w5_pair_801158e4.h"
void RotMatrix(void *, void *);
void ScaleMatrix(void *, s32 *);
void Shot0B_play(u8 *actor);

/* Sets up the actor's matrix from the offsets stored in bytes 0xC to 0xF. */
void Shot0B_init(u8 *actor) {
    s32 scale[4];
    u8 param = 0;
    u8 *matrix;

    actor[0] |= 6;
    *(Pair_801158E4 *)(actor + 0xAC) = *(Pair_801158E4 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    Obj_model_set(actor, (s32)&param);
    matrix = actor + 0x8C;
    *(s16 *)(actor + 0x6E) = 0x400;
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[8] = 1;
    *(s16 *)(actor + 0xCC) = 0;
    *(s16 *)(actor + 0xD8) = 0;
    *(s32 *)(actor + 0x78) = 0;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xBC) = 0;
    *(s16 *)(actor + 0xD0) = (s8)actor[0xC];
    *(s16 *)(actor + 0xD2) = (s8)actor[0xD];
    *(s16 *)(actor + 0xD4) = (s8)actor[0xE];
    *(s16 *)(actor + 0xD6) = (s8)actor[0xF];
    *(u16 *)(actor + 0xDA) = *(u16 *)(actor + 0x56);
    RotMatrix(actor + 0x54, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    Shot0B_play(actor);
}

extern void (*Shot0B_act_tbl[])(u8 *);
extern s32 D_8011E9B8[];
extern s32 D_8011E9BC;
extern s32 D_8011E9C0;

/* Updates the shot, scales its model and tests what it hits. */
void Shot0B_play(u8 *actor) {
    s16 *pos;
    u8 *matrix;

    *(EffectVecS *)(actor + 0x2C) = *(EffectVecS *)(actor + 0x14);
    *(EffectVecL *)(actor + 0x34) = *(EffectVecL *)(actor + 0x1C);
    *(EffectVecS *)(actor + 0x5C) = *(EffectVecS *)(actor + 0x54);
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(s16 *)(actor + 0xCE) = rand();
    pos = (s16 *)(actor + 0x14);
    matrix = actor + 0x54;
    if (*(s32 *)(actor + 0xBC) & 0x39000000) {
        Sound_call2(0xA3, pos);
    }
    Shot0B_act_tbl[actor[9]](actor);
    *(EffectVecS *)(actor + 0xAC) = *(EffectVecS *)(actor + 0x14);
    RotMatrix(matrix, actor + 0x8C);
    matrix = actor + 0x8C;
    D_8011E9B8[0] = 0x200;
    D_8011E9BC = 0x200;
    D_8011E9C0 = 0x200;
    ScaleMatrix(matrix, D_8011E9B8);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x50, 0x200, 0);
    }
    if (actor[0] & 1) {
        Hit_sphere_add(pos, 0x50, 0, 0xE000, actor[1], (s32 *)(actor + 0xBC),
                      0x29000000 | ((actor[3] & 0x7F) << 1), 0, 0x80);
    }
}

void Shot0B_free(void) {
    ((void (*)())Shot_free)();
}

#include "stage_w7_80115bf0.h"

/* Swings the platform back and forth while it spins. */
void Shot0B_act0(u8 *actor)
{
    Swing80115BF0 *swing = (Swing80115BF0 *)(actor + 0xCC);

    *(u16 *)(actor + 0x56) = swing->heading;
    switch (actor[0xA]) {
    case 0:
        if (--swing->delay >= 0) {
            break;
        }
        actor[0xA] = 1;
    case 1:
        if (*(s32 *)(actor + 0xBC) & 0x04000000) {
            swing->speed = -swing->speed;
            swing->moving = *(s8 *)(actor + 0xD) - swing->moving >= 0
                                ? *(s8 *)(actor + 0xD) - swing->moving
                                : swing->moving - *(s8 *)(actor + 0xD);
        }
        if (--swing->moving >= 0) {
            Obj_move_by_heading(actor, swing->speed << 4, 0, 0);
            break;
        }
        actor[0xA] = 2;
    case 2:
        if (--swing->rest < 0) {
            actor[0xA] = 1;
            swing->moving = (s8)actor[0xD];
            swing->rest = (s8)actor[0xE];
            swing->speed = -swing->speed;
        }
        break;
    }
    *(u16 *)(actor + 0x56) = swing->spin;
    swing->spin = (swing->spin + ((actor[3] & 0x7F) << 4)) & 0xFFF;
}

void Shot13_main(u8 *work) {
    Shot13_mode_tbl[work[0x8]](work);
}

M2C_UNK func_8011600C(u8 *);
extern u8 D_8011E320[];

/* Resets the actor's motion and starts its first state. */
void Shot13_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    Sight_probe_init(actor + 0xD8, 9, -0x60);
    *(u8 **)(actor + 0x78) = D_8011E320;
    actor[0x74] = 0;
    actor[0xCC] = 0;
    *(s32 *)(actor + 0xE8) = 0;
    *(s32 *)(actor + 0xEC) = 0;
    *(s32 *)(actor + 0xF8) = 0;
    *(s32 *)(actor + 0xFC) = 0;
    *(s16 *)(actor + 0x108) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    func_8011600C(actor);
}

extern void (*Shot13_act_tbl[])(u8 *);
extern u16 D_8011E348[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
M2C_UNK func_80116104();
M2C_UNK func_801161E0();
M2C_UNK func_801162EC();

/* Runs the actor's step, bobs it and draws it. */
void Shot13_play(u8 *actor) {
    s32 scale[3];

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[0x75] = actor[0x74];
    func_80116104(actor);
    *(s32 *)(actor + 0xE8) = Sight_probe_check(actor + 0xD8, (UpdateActor *)actor);
    Shot13_act_tbl[actor[9]](actor);
    if (actor[8] != 2) {
        *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
        *(u16 *)(actor + 0xAE) += D_8011E348[actor[0xCC]++];
        actor[0xCC] &= 0x1F;
        RotMatrixYXZ(actor + 0x54, actor + 0x8C);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix(actor + 0x8C, scale);
        func_801161E0(actor);
        if (actor[9] != 6) {
            func_801162EC(actor);
        }
        if (actor[0] & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
        }
    }
}

extern u16 D_8011E388[];

/* Picks a random move and wait time, then runs the next state. */
M2C_UNK func_8011600C(u8 *actor) {
    if ((rand() & 0xF) < 0xE) {
        actor[0xCD] = rand() & 1;
        *(s16 *)(actor + 0x44) = 0x64;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(u16 *)(actor + 0xCE) = D_8011E388[rand() & 7];
        actor[9] = 0;
    } else {
        *(u16 *)(actor + 0xD0) = D_8011E388[rand() & 7];
        actor[9] = 2;
    }
    actor[0xA] = 0;
    Shot13_play(actor);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801160BC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xE8) != 0) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0x40;
        M2C_FIELD(arg0, s16 *, 0x44) = 0xC8;
        M2C_FIELD(arg0, s16 *, 0x10A) = 0x20;
        M2C_FIELD(arg0, s16 *, 0xD2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x46) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 4;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
    }
}

/* Turns the actor toward its target and starts the leap state when it is blocked. */
M2C_UNK func_80116104(work)
    u8 *work;
{
    u8 *part = work + 0xCC;
    s32 angle;

    if (work[9] != 6 && (*(s32 *)(work + 0xF8) & 0x38000000)) {
        *(s16 *)(work + 0x108) = 0;
        angle = Hit_side_calc(work + 0x14, work + 0x100, *(s16 *)(work + 0x56), 0);
        if (angle & 0xFFFF0000) {
            *(s16 *)(work + 0x56) = (angle + 0x800) & 0xFFF;
        } else {
            *(s16 *)(work + 0x56) = angle;
        }
        *(s16 *)(work + 0x44) = 0x80;
        *(s16 *)(work + 0x46) = -0x300;
        *(s16 *)(work + 0x4E) = 0x80;
        *(s16 *)(part + 8) = 8;
        work[0x74] = 1;
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        work[9] = 6;
        work[0xA] = 0;
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
    }
}

/* Settles the actor on the ground, rolling back the position if it moved off level. */
M2C_UNK func_801161E0(UpdateActor *actor) {
    u8 *st = (u8 *)actor + 0xCC;
    u16 saved = M2C_FIELD(actor, u16 *, 0x54);
    s32 y;

    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s32 *, 0xEC) = 0;
    if (func_8004B414(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0xEC) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = func_80048E6C((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0xEC) |= 4;
            }
        } else {
            actor->pos.y = y;
            M2C_FIELD(actor, s32 *, 0x38) = y << 16;
        }
        M2C_FIELD(st, s32 *, 0x20) |= 2;
    }
    M2C_FIELD(actor, u16 *, 0x54) = saved;
}

/* Draws the glow slightly above the actor. */
#include "stage_vec_801162ec.h"

M2C_UNK func_801162EC(u8 *actor) {
    *(s32 *)(actor + 0xF8) = 0;
    *(StageVec801162EC *)(actor + 0xF0) = *(StageVec801162EC *)(actor + 0x14);
    *(s16 *)(actor + 0xF2) -= 0x28;
    Hit_sphere_add(actor + 0xF0, 0x28, 0, 0x8000, actor[1], (s32 *)(actor + 0xF8),
                  *(u16 *)(actor + 0x108) | 0x4080000, 0x800000, 0);
}

void func_801163B4(u8 *work);
void func_801163F0(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void Shot13_act0(u8 *work) {
    if (work[0xA] == 0) {
        func_801163B4(work);
    } else {
        func_801163F0(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801163B4(u8 *work) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(work, s16 *, 0x54);
    if (temp_v1 == 0xC0) {
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(work, s16 *, 0x54) = (s16) (temp_v1 + 0x20);
}

/* Wanders: turns now and then while a timer runs. */
void func_801163F0(u8 *work) {
    if (func_801164BC(work) == 0) {
        if (--*(u16 *)(work + 0xCE) == 0) {
            func_8011600C(work);
            return;
        }
        if ((rand() & 0xF) >= 10) {
            if (*(s8 *)(work + 0xCD) != 0) {
                *(u16 *)(work + 0x56) += 0x40;
            } else {
                *(u16 *)(work + 0x56) -= 0x40;
            }
            *(u16 *)(work + 0x56) &= 0xFFF;
        }
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        func_801160BC(work);
    }
}

extern void func_8011650C(u8 *);
extern void func_8011656C(u8 *);

/* Runs the handler for the pending request and reports which one ran. */
s32 func_801164BC(u8 *actor) {
    if (*(s32 *)(actor + 0xEC) & 1) {
        func_8011650C(actor);
        return 1;
    }
    if (*(s32 *)(actor + 0xEC) & 4) {
        func_8011656C(actor);
        return -1;
    }
    return 0;
}

#include "stage_back_8011650c.h"

/* Puts the actor back where it was and turns it round. */
void func_8011650C(u8 *arg) {
    Actor_8011650C *actor = (Actor_8011650C *)arg;

    actor->pos = actor->prevPos;
    actor->fixed = actor->prevFixed;
    actor->step = 1;
    actor->state = 0;
    actor->heading = (actor->angle + 0x800) & 0xFFF;
}

extern u8 **D_80098928;

/* Knocks the actor up and back, then starts the recovery step. */
void func_8011656C(u8 *actor) {
    u8 value;

    *(s16 *)(actor + 0x44) = 0x180;
    *(s16 *)(actor + 0x46) = -0x200;
    *(s16 *)(actor + 0x4E) = 0x50;
    *(s16 *)(actor + 0x54) = 0xE80;
    Sound_call2(0x15C, actor + 0x14);
    actor[0x74] = 1;
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    value = D_80098928[actor[2]][0xA];
    actor[9] = 5;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x108) = value;
}

/* Levels the pitch and turns toward the target heading, then moves on. */
void Shot13_act1(u8 *actor) {
    s16 *target = (s16 *)(actor + 0xCC);

    if (*(s16 *)(actor + 0x56) == *(s16 *)(actor + 0xD6)) {
        func_8011600C(actor);
    } else {
        if (*(s16 *)(actor + 0x54) != 0) {
            if (*(s16 *)(actor + 0x54) < 0x800) {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
            *(u16 *)(actor + 0x54) &= 0xFFF;
        }
        if (target[5] < *(s16 *)(actor + 0x56)) {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) - 0x40;
        } else {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) + 0x40;
        }
        *(u16 *)(actor + 0x56) &= 0xFFF;
    }
}

// Ease the heading back to zero and run the countdown.
void func_801166C4(u8 *actor)
{
    u8 *sub = actor + 0xCC;

    if (*(s16 *)(actor + 0x54) != 0) {
        if (*(s16 *)(actor + 0x54) < 0x800) {
            *(s16 *)(actor + 0x54) -= 0x20;
        } else {
            *(s16 *)(actor + 0x54) += 0x20;
        }
        *(u16 *)(actor + 0x54) &= 0xFFF;
    }
    if (*(u16 *)(sub + 4) == 0) {
        func_8011600C(actor);
    } else {
        (*(u16 *)(sub + 4))--;
        if (actor[9] == 2) {
            func_801160BC(actor);
        }
    }
}

void func_8011678C(u8 *work);
void func_80116800(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void Shot13_act4(u8 *work) {
    if (work[0xA] == 0) {
        func_8011678C(work);
    } else {
        func_80116800(work);
    }
}

extern s32 Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011678C(u8 *work) {
    s16 temp_v0;

    temp_v0 = Vec_turn_step(work + 0x14, &Player_pos, M2C_FIELD(work, s16 *, 0x56), 0x80);
    if ((temp_v0 << 0x10) != 0) {
        M2C_FIELD(work, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(work, s16 *, 0x56) + temp_v0) & 0xFFF);
        return;
    }
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

/* Climbs or sinks, then turns to attack when the player comes into view. */
void func_80116800(u8 *work) {
    u8 *player = Player_work;
    s32 func_801164BC(u8 *work);
    void func_8011656C(u8 *work);

    if (func_801164BC(work) != 0) {
        return;
    }
    *(s16 *)(work + 0x54) += *(u16 *)(work + 0x10A);
    if (*(s16 *)(work + 0x54) == 0x40) {
        *(s16 *)(work + 0x10A) = 0x20;
    }
    if (*(s16 *)(work + 0x54) == 0x180) {
        *(s16 *)(work + 0x10A) = -0x20;
    }
    if (*(u16 *)(work + 0xD2) != 0) {
        (*(u16 *)(work + 0xD2))--;
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            if (*(u32 *)(work + 0x80) <= 0x9C40) {
                func_8011656C(work);
            }
            return;
        }
        if (*(u32 *)(work + 0x80) <= 0x3D08F) {
            return;
        }
    }
    *(s16 *)(work + 0xD0) = 0x1E;
    work[9] = 3;
    work[0xA] = 0;
}

void func_80116968(u8 *work);
void func_80116A30(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void Shot13_act5(u8 *work) {
    if (work[0xA] == 0) {
        func_80116968(work);
    } else {
        func_80116A30(work);
    }
}

/* Walks along until it must turn back or stop. */
void func_80116968(u8 *work) {
    if (*(s32 *)(work + 0xEC) & 1) {
        *(s16 *)(work + 0x44) = 0;
    }
    if (*(s8 *)(work + 0x74) == 0) {
        *(s16 *)(work + 0xD0) = 0x1E;
        *(s16 *)(work + 0x108) = 0;
        work[9] = 3;
        work[0xA] = 0;
    } else if (*(s32 *)(work + 0xF8) & 0x2000000) {
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
        work[0xA]++;
        *(s16 *)(work + 0x108) = 0;
    } else {
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), *(s16 *)(work + 0x46), *(s16 *)(work + 0x48));
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116A30(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0xEC) & 1) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        M2C_FIELD(work, s16 *, 0xD0) = 0x1E;
        M2C_FIELD(work, s8 *, 9) = 3;
        M2C_FIELD(work, s8 *, 0xA) = 0;
        return;
    }
    Obj_move_by_heading(work, (s32) M2C_FIELD(work, s16 *, 0x44), (s32) M2C_FIELD(work, s16 *, 0x46), (s32) M2C_FIELD(work, s16 *, 0x48));
    M2C_FIELD(work, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(work, s16 *, 0x46) + M2C_FIELD(work, u16 *, 0x4E));
}

#include "stage_w3_pos8.h"

/* Spins a falling object until it expires, then spawns a burst. */
void Shot13_act6(u8 *actor) {
    u16 timer;
    s32 done;
    u8 *effect;

    timer = *(u16 *)(actor + 0xD4) - 1;
    done = timer == 0;
    *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) + 0x200) & 0xFFF;
    *(u16 *)(actor + 0xD4) = timer;
    if (*(s32 *)(actor + 0xEC) & 1) {
        done = 1;
    }
    if (*(s8 *)(actor + 0x74) == 0) {
        done = 1;
    }
    if (done) {
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0;
            *(W3Pos8 *)(effect + 0x38) = *(W3Pos8 *)(actor + 0x14);
        }
        func_80047148(actor, actor + 0x14);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

void Shot13_free(void) {
    ((void (*)())Shot_free)();
}

void Effect0F_main(u8 *work) {
    Effect0F_mode_tbl[work[0x8]](work);
}

RODATA_FILE(06);
#include "stage_effect_init.h"
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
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

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void Effect0F_mode3(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void Effect0F_mode4(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_801170B0(u8 *work) {
    D_8011E3AC[work[0x8]](work);
}

#include "stage_event_tables.h"

/* Fetches the shared resource and caches its two tables, or closes the event. */
void func_801170EC(EventTableWork *work) {
    extern s32 D_8011E9C8;
    extern s32 D_8011E9CC;
    s32 Model_find(s32);
    void Close_EVE_WORK(void *work);
    EventResource *res;

    res = (EventResource *)Model_find(0x50000);
    if (res == NULL) {
        Close_EVE_WORK(work);
        return;
    }
    res = (EventResource *)((u32)res & 0xFFFFFF);
    work->step++;
    D_8011E9C8 = (s32)res->first;
    D_8011E9CC = (s32)res->second;
    work->firstData = res->first->data;
    work->secondData = res->second->data;
}

/* Brightens the two sprite primitives, clamping their colour words. */
void func_80117180(u8 *work)
{
    s32 i;
    u32 *prim;
    u32 first;
    u32 second;

    for (i = 0; i < 2; i++) {
        prim = ((u32 **)(work + 0x1C))[i];
        first = prim[0];
        second = prim[1];
        first += 0x10001;
        second += 0x10001;
        if (first > 0xC0C0FEBF) {
            first = 0xC080FE80;
            second = 0xC0BFFEBF;
        }
        prim[0] = first;
        prim[1] = second;
        prim[2] = first;
        prim[3] = second;
        prim[4] = first;
        prim[5] = second;
        prim[6] = first;
        prim[7] = second;
    }
}

/* Does nothing. */
void func_801171FC(void) {
}

/* Does nothing. */
void func_80117204(void) {
}

void Eve_work02_main(u8 *work) {
    Eve_work02_mode_tbl[work[0x8]](work);
}

extern u8 D_8011E3C8[][8];
extern s16 D_8015C002[][6];

/* Allocates the three moving parts and spreads their phases. */
void Eve_work02_mode0(u8 *actor) {
    u32 i;

    for (i = 0; i < 3; i++) {
        ((u16 *)(actor + 0xC))[i] = func_80048C60((M2C_UNK *)D_8011E3C8[i]);
        ((s16 *)(actor + 0x14))[i] = 0x80;
        *(actor + i + 5) = i << 6;
        D_8015C002[((u16 *)(actor + 0xC))[i]][0] = -0x180;
    }
    *(s32 *)(actor + 8) = 0;
    actor[4]++;
}

s32 func_80048C60(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work02_mode1(void *arg0) {
    if (func_80048C60(&Player_pos) == M2C_FIELD(arg0, u16 *, 0xC)) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

/* Swing the three parts back and forth, each after its own delay. */
void Eve_work02_mode2(u8 *actor) {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (*(actor + i + 5) != 0) {
            (*(actor + i + 5))--;
        } else {
            switch (*(s8 *)(actor + i + 8)) {
            case 0:
                D_8015C002[((u16 *)(actor + 0xC))[i]][0] -= 3;
                if (D_8015C002[((u16 *)(actor + 0xC))[i]][0] < -0x2FF) {
                    actor[8 + i] = 1;
                }
                break;
            case 1:
                D_8015C002[((u16 *)(actor + 0xC))[i]][0] += 3;
                if (D_8015C002[((u16 *)(actor + 0xC))[i]][0] >= -0x180) {
                    actor[8 + i] = 0;
                }
                break;
            }
        }
    }
}

void Eve_work0E_main(u8 *work) {
    Eve_work0E_mode_tbl[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work0E_init(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

#include "stage_texture_scroll.h"
extern ScrollEntry D_8011E3E0[];
extern u8 *Draw_buf_now;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* Scroll a wrapping texture, at full and half size, by moving video memory. */
void Eve_work0E_play(u8 *work) {
    ScrollRect rect;
    s32 kind = work[3];
    s32 scroll = work[0xA];
    ScrollMovePrim *prim;

    if (Sce_flag_test(D_8011E3E0[kind].flag) == 0) {
        return;
    }
    if (M2C_FIELD(work, s8 *, 0xC) != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_8011E3E0[kind].bigX;
        rect.y = D_8011E3E0[kind].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, D_8011E3E0[kind].bigX, D_8011E3E0[kind].bigY - 0x40);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_8011E3E0[kind].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_8011E3E0[kind].bigX, D_8011E3E0[kind].bigY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    scroll >>= 1;
    if (M2C_FIELD(work, s8 *, 0xC) != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_8011E3E0[kind].smallX;
        rect.y = D_8011E3E0[kind].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, D_8011E3E0[kind].smallX, D_8011E3E0[kind].smallY - 0x20);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_8011E3E0[kind].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_8011E3E0[kind].smallX, D_8011E3E0[kind].smallY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    if (work[0xB] != 0) {
        work[0xA] = (work[0xA] + D_8011E3E0[kind].speed) & 0x3F;
    } else {
        work[0xA] = (work[0xA] - D_8011E3E0[kind].speed) & 0x3F;
    }
}

void Small_obj00_main(u8 *work) {
    Small_obj00_mode_tbl[work[0x8]](work);
}

RODATA_FILE(07);
extern s32 *D_8011E430[];
extern s8 D_8011E9E0;
extern u8 D_8011E9E1;
s32 Sce_flag_off(s32);

/* This file declares the area number as a 16-bit value. Here it is read as a signed byte
   through its address, which is how the original holds that address in a register. */
typedef struct {
    s8 number;
} AreaByte78B4;

// Set-up: take this area's table entry, then clear the scenario flag that belongs to the stage.
void Small_obj00_init(u8 *work) {
    work[0] = 1;
    M2C_FIELD(work, s8 *, 0x1D) = -1;
    M2C_FIELD(work, s8 *, 0x1C) = -1;
    M2C_FIELD(work, s32 *, 0x14) = D_8011E430[((AreaByte78B4 *)&Game_stage_no)->number][Game_area_no];
    M2C_FIELD(work, s32 *, 0x18) = 0;
    D_8011E9E0 = -1;
    D_8011E9E1 = 0xFF;
    switch (((AreaByte78B4 *)&Game_stage_no)->number) {
    case 0:
        Sce_flag_off(0x630);
        break;
    case 9:
        Sce_flag_off(0x610);
        break;
    case 14:
        Sce_flag_off(0x610);
        break;
    case 19:
        Sce_flag_off(0x620);
        break;
    case 20:
        Sce_flag_off(0x609);
        break;
    case 26:
        Sce_flag_off(0x605);
        break;
    case 29:
        Sce_flag_off(0x604);
        break;
    }
    work[8] = 1;
    Small_obj00_play(work);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern u16 Player_pos_z;
extern s32 D_8011E9D0, D_8011E9D4, D_8011E9D8, D_8011E9DC;

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_801179AC;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_801179AC *events;
} MapArea_801179AC;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_801179AC;

typedef void (*AreaHandler_801179AC)(u8 *);

#define WATCHED_801179AC ((WatchedObject_801179AC *)&D_8011E9E0)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_801179AC(now, before) \
    found = ((u8 *(*)(u8))Obj_work_get)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_801179AC(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_801179AC() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the areas of the map.
   Entering a new area: every watched object that is still there is restarted
   through its handler, and for every one that has gone the area's event flag
   is set. Staying in the current area: only the flags are set. At the end the
   four sets of "still there" bits are remembered for the next look. */
void Small_obj00_play(u8 *actor) {
    u8 *work = actor + 0x14;
    MapArea_801179AC *area;
    WatchedObject_801179AC *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 z;
    u8 *obj;

    for (area = *(MapArea_801179AC **)(actor + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            z = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)z < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_801179AC(Actor_live_bits, D_8011E9D4);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_801179AC(Big_actor_live_bits, D_8011E9D0);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_801179AC(Shot_live_bits, D_8011E9D8);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_801179AC(Small_obj_live_bits, D_8011E9DC);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_801179AC **)(work + 4) = area;
                actor[8] = 2;
            }
        } else {
            for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_801179AC(Actor_live_bits, D_8011E9D4);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x40:
                    GONE_801179AC(Big_actor_live_bits, D_8011E9D0);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x60:
                    GONE_801179AC(Shot_live_bits, D_8011E9D8);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0xE0:
                    GONE_801179AC(Small_obj_live_bits, D_8011E9DC);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                }
            }
        }
    }
    D_8011E9D4 = Actor_live_bits;
    D_8011E9D0 = Big_actor_live_bits;
    D_8011E9D8 = Shot_live_bits;
    D_8011E9DC = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 id;
    u8 kind;
    u8 x2, x3, x4, x5, x6;
    u8 turn;
    s32 x8;
    ActorVector pos;
    s32 flag; /* the thing is not created once this scenario flag is set */
} AreaSpawn_80111CD0;

typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaSpawn_80111CD0 *spawns;
} MapArea_80111CD0;

typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111CD0;

#define BYTES_80111CD0 ((u8 *)obj)

/* Puts the new object where its record says, standing still and facing its turn. */
#define PLACE_80111CD0() \
    obj->fixed.x = obj->prevFixed.x = spawn->pos.x << 16; \
    obj->fixed.y = obj->prevFixed.y = spawn->pos.y << 16; \
    obj->fixed.z = obj->prevFixed.z = spawn->pos.z << 16; \
    obj->pos = obj->prevPos = spawn->pos; \
    obj->rot.x = obj->prevRot.x = 0; \
    obj->rot.y = obj->prevRot.y = spawn->turn << 4; \
    obj->rot.z = obj->prevRot.z = 0

/* Adds the new object to the watched list, with the number of its record. */
#define LIST_80111CD0() \
    watch->object = BYTES_80111CD0[1]; \
    watch->event = i; \
    watch++

/* Creates everything that belongs to the area the player has just entered,
   and lists what was created so that func_80111810 can watch it. */
void Small_obj00_mode2(u8 *actor) {
    u8 *work = actor + 0x14;
    s32 i = 0;
    MapArea_80111CD0 *area = *(MapArea_80111CD0 **)(actor + 0x18);
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&D_8011E9E0;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->id != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    *(ActorVector *)(BYTES_80111CD0 + 0x38) = spawn->pos;
                    *(s16 *)(BYTES_80111CD0 + 0x1C) = spawn->pos.x;
                    *(s16 *)(BYTES_80111CD0 + 0x1E) = spawn->pos.y;
                    *(s16 *)(BYTES_80111CD0 + 0x20) = spawn->pos.z;
                    LIST_80111CD0();
                }
                break;
            }
        }
    }
    watch->event = -1;
    watch->object = 0xFF;
    work[8] = area->id;
    work[9] = area->start;
    actor[8] = 1;
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_80118308;
typedef struct { s32 x, y, z, pad; } Vec_80118308;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80118308;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80118308 pos;
    s32 color;
    s32 slot;
} Door_80118308;

/* Runs the door's routine, then draws the door dim and see-through while the player stands behind it. */
void Small_obj01_main(void *arg) {
    extern u8 D_8011E4B0[];
    extern EventSlot Map_block_models[];
    s32 Sce_flag_test();
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    Door_80118308 *actor = arg;
    SVec_80118308 playerScreen;
    SVec_80118308 besideScreen;
    SVec_80118308 doorScreen;
    SVec_80118308 beside;
    Vec_80118308 offset;
    Vec_80118308 playerView;
    Vec_80118308 besideView;
    Vec_80118308 doorView;
    Matrix_80118308 turn;

    /* The routine table follows the sixteen glow levels at D_8011E4B0. */
    (*(void (**)())&D_8011E4B0[0x10 + actor->routine * 4])();
    if (actor->step == 0xA) {
        actor->flags &= 0xFD;
        Map_block_models[actor->slot].value = actor->value;
    }
    if (Sce_flag_test(0x606) != 0 && actor->step == 0x17) {
        actor->flags &= 0xFD;
    }
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = 0x100;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)(((actor->facing << 10) + 0x800) + (actor->side << 11), &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += actor->pos.x;
        beside.y = offset.y += actor->pos.y;
        beside.z = offset.z += actor->pos.z;
        gte_SetRotMatrix((Matrix_80118308 *)0x1F800008);
        gte_SetTransMatrix((Matrix_80118308 *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&actor->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            actor->color = 0x2404040;
            return;
        }
    }
    actor->color = 0x808080;
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];
s32 Model_find(s32);

/* Sets up a piece of scenery with its matrix and event handle. */
void Small_obj01_init(u8 *obj) {
    M2C_UNK RotMatrixY();

    obj[0] |= 6;
    Obj_model_set(obj, (s32)(obj + 3));
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    ((void (*)(s32, void *))RotMatrixY)(*(s8 *)(obj + 0xC) << 10, obj + 0x18);
    *(s32 *)(obj + 0x44) = func_80048C60((u16 *)(obj + 0x38));
    obj[8]++;
    *(s32 *)(obj + 0x2C) = Map_block_models[*(s32 *)(obj + 0x44)].value;
    *(s32 *)(obj + 0x30) = Model_find(*(s32 *)(*(s32 *)(obj + 0x2C) & 0xFFFFFF) & ~0x1000);
}

#include "stage_glow_pos.h"
extern s32 Prim_queue_count;
extern void *Prim_queue[];
extern u8 D_8011E4B0[];

/* Opens the way once the flags allow it, and draws the glow sprite. */
void Small_obj01_play(u8 *actor) {
    GlowPos pos[7];
    s32 *prim;
    s32 word;

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(actor + 0x44) == func_80048C60(&Player_pos) &&
        Sce_flag_test(*(s8 *)(actor + 0xD) + 0x7E0) == 0) {
        actor[8] = 2;
        actor[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, actor + 0x38);
    }
    if (*(s8 *)(actor + 0xD) == 4 && actor[3] != 0 && Sce_flag_test(0x7E1) != 0) {
        prim = *(s32 **)0x1F800070;
        Prim_queue[Prim_queue_count] = prim;
        *(s32 **)0x1F800070 = prim + 10;
        Prim_queue_count += 1;
        word = D_8011E4B0[actor[9]];
        actor[9] = (actor[9] + 1) & 0xF;
        word |= 0x2E000000;
        prim[1] = word;
        pos[0].x = 0x4F80;
        pos[0].y = -0x216;
        word = ((s32 *)pos)[0];
        pos[0].z = 0x2BF0;
        prim[2] = word;
        word = ((s32 *)pos)[1];
        prim[3] = 0x3EC0E0E0;
        prim[5] = 0x25E0FF;
        prim[7] = 0xFFE0;
        prim[9] = 0xFFFF;
        prim[6] = 0x20;
        prim[8] = 0;
        prim[4] = word;
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Spins the object and retires it when its timer ends. */
void Small_obj01_mode2(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

/* Start opening once the event flag is set or the carried object changes. */
void Small_obj01_mode3(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&Player_pos)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

s32 RotMatrixY();
/* Shrinks a turning part, then finishes with a sound. */
void Small_obj01_mode4(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    *(s16 *)(actor + 0x18) = (0x10 - actor[0xB]) << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Writes this event's value into its slot of the table, then marks the event finished. */
void Small_obj01_mode5(u8 *work) {
    Map_block_models[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

extern s32 (*Small_obj05_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj05_main(void *arg0) {
    Small_obj05_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

void Small_obj05_play(void *arg);

/* Sets up the effect's matrix, colour and size, then draws it. */
void Small_obj05_init(u8 *actor) {
    u8 *st = actor + 0x2C;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(u32 *)(actor + 0x40) = 0x808080;
    *(s16 *)(actor + 0x2C) = 0xE;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    if (actor[3] & 0xF0) {
        *(s16 *)(actor + 0x44) = 0x22;
    } else {
        *(s16 *)(actor + 0x44) = 0xA0;
    }
    *(u16 *)(actor + 0x46) = *(u16 *)(actor + 0x3E);
    *(s32 *)(st + 4) = 0;
    *(s32 *)(st + 8) = 0;
    Small_obj05_play(actor);
}

s32 func_80118FC0(u8 *work);

typedef struct { u16 x, y, z, pad; } Vec16_80113FEC;

typedef struct {
    u8 kind, group, pad2, look;
    u8 pad4[5];
    u8 routine;
    u8 padA[0x2C - 0xA];
    u16 flags;
    s16 random;
    u8 matrix[8];
    Vec16_80113FEC pos;
    s32 color;
} Actor_80113FEC;

#define actor ((Actor_80113FEC *)arg)

/* Updates a small object: rolls its random number, runs its routine, and
   draws its glow a little above it while it is visible. */
void Small_obj05_play(void *arg) {
    extern void (*Small_obj05_act_tbl[])();
    extern s32 D_8011E4EC[];
    extern s32 D_8011E4F4[];

    if (actor->flags & 8) {
        actor->color = 0x808080;
    }
    actor->random = ((s32 (*)(void))rand)();
    if (actor->flags & 2) {
        ((s32 (*)(void *))func_80118FC0)(actor);
    }
    Small_obj05_act_tbl[actor->routine](actor);
    if (actor->kind & 1) {
        if (actor->routine != 1) {
            ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 5, -1, 0);
        }
        if ((actor->kind & 1) && (actor->flags & 4)) {
            actor->pos.y -= 0x80;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
                &actor->pos, 0xA0, 0, D_8011E4F4[actor->look >> 4], actor->group,
                actor->matrix, D_8011E4EC[actor->look >> 4], 0, 0x80);
            actor->pos.y += 0x80;
        }
    }
}
#undef actor

M2C_UNK Small_obj_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj05_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj05_act0(void) {
}

#include "stage_pop_item.h"

void func_80047228(void *, void *, s32);
void func_80052528(void *);
extern PopScale D_8011E4FC;

/* Container that flashes, swells and breaks open. */
void Small_obj05_act1(u8 *actor) {
    u8 *sub = actor + 0x2C;
    u8 *effect;
    s32 type;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xC] = 1;
        *(s32 *)(actor + 0x40) = 0x808080;
        *(u16 *)(actor + 0x2C) &= 0xFFF7;
        func_80052528(actor);
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x42;
            *(PopVec *)(effect + 0x38) = *(PopVec *)(actor + 0x38);
            *(u16 *)(effect + 0x3A) -= 0x80;
        }
    case 1:
        if (--*(s8 *)(actor + 0xC) != 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xC] = 1;
        *(s32 *)(actor + 0x40) = 0x2E808080;
    case 2:
        if (++*(s8 *)(actor + 0xC) == 5) {
            Small_obj_free(actor);
            type = actor[3] & 0xF;
            if (type == 1) {
                func_80047228(actor, actor + 0x38, 2);
                Sce_flag_on(*(s16 *)(actor + 0x46));
            } else {
                if (type == 2) {
                    Sce_flag_on(*(s16 *)(actor + 0x46));
                }
                func_80047228(actor, actor + 0x38, *(u16 *)(sub + 2) & 1);
            }
        } else {
            *(s32 *)(actor + 0x40) += 0xFFDFDFE0;
            D_8011E4FC.x += *(s8 *)(actor + 0xC) * 0x14;
            D_8011E4FC.y = D_8011E4FC.z = D_8011E4FC.x;
            ScaleMatrix(actor + 0x18, &D_8011E4FC);
        }
        break;
    }
}

/* Takes pending damage and plays the matching hit sound. */
s32 func_80118FC0(u8 *work) {
    s32 damage = *(s32 *)(work + 0x30) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(work + 0x30) & 0x1C000000) {
            *(u16 *)(work + 0x44) -= damage;
            if (*(s16 *)(work + 0x44) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                *(u16 *)(work + 0x2C) &= 0xFFFD;
                Sound_call2(0xA2, work + 0x38);
            } else {
                Sound_call2(0xA0, work + 0x38);
            }
            *(s32 *)(work + 0x40) = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, work + 0x38);
        }
    }
    return 1;
}

typedef struct { s16 x, y, z, pad; } SVec_80119074;
typedef struct { s32 x, y, z, pad; } Vec_80119074;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80119074;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80119074 pos;
    s32 color;
    s32 slot;
} Door_80119074;

/* Runs the door's routine, then draws the door dim and see-through while the player stands behind it. */
void Small_obj21_main(void *arg) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 corners[8][2]; void (*routines[6])(); } D_8011E5AC;
    s32 Sce_flag_test();
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    void func_801196C0();
    Door_80119074 *actor = arg;
    SVec_80119074 playerScreen;
    SVec_80119074 besideScreen;
    SVec_80119074 doorScreen;
    SVec_80119074 beside;
    Vec_80119074 offset;
    Vec_80119074 playerView;
    Vec_80119074 besideView;
    Vec_80119074 doorView;
    Matrix_80119074 turn;

    if (actor->side == 0xFF) {
        ((void (*)(void))func_801196C0)();
        ((void (*)(void *))Small_obj_free)(actor);
        return;
    }
    D_8011E5AC.routines[actor->routine](actor);
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = 0x100;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)(((actor->facing << 10) + 0x800) + (actor->side << 11), &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += actor->pos.x;
        beside.y = offset.y += actor->pos.y;
        beside.z = offset.z += actor->pos.z;
        gte_SetRotMatrix((Matrix_80119074 *)0x1F800008);
        gte_SetTransMatrix((Matrix_80119074 *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&actor->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            actor->color = 0x2404040;
            return;
        }
    }
    actor->color = 0x808080;
}

/* Marks the actor visible and moves to the next state. */
void Small_obj21_init(u8 *work) {
    u8 state = work[8] + 1;

    work[0] |= 2;
    work[8] = state;
}

void Small_obj21_play(u8 *actor) {
    s32 unused[14];

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(actor + 0x44) == func_80048C60((M2C_UNK *)&Player_pos)) {
        actor[8] = 2;
        actor[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, actor + 0x38);
    }
}

/* Spins the object and retires it when its timer ends. */
void Small_obj21_mode2(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

/* Start opening once the event flag is set or the carried object changes. */
void Small_obj21_mode3(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&Player_pos)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

// Counts down, then announces; the matrix shrinks with the counter.
void Small_obj21_mode4(u8 *actor) {
    if (--actor[0xB] == 0) {
        actor[8]++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    *(s16 *)(actor + 0x18) = (0x10 - actor[0xB]) << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
}

/* Writes this event's value into its slot of the table, then marks the event finished. */
void Small_obj21_mode5(u8 *work) {
    Map_block_models[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

#include "stage_prop_pair_801196c0.h"

#define SCRATCH_801196C0 ((AreaScratch_801196C0 *)0x1F800040)

/* Looks up the current room's list of two-leaf props (doors). For every map
   cell in view whose model is on that list, creates the two leaves in it. */
void func_801196C0(void) {
    extern PropList_801196C0 D_8011E55C[];
    extern Offset_801196C0 D_8011E5AC[][2];
    extern u8 D_800C1B8E;
    extern s16 D_8015C004[][6];
    Vec16_801196C0 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, group, model;
    Prop_801196C0 *props = (Prop_801196C0 *)1;
    s32 found = 0;
    Object_801196C0 *object;

    for (i = 0; D_8011E55C[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == D_8011E55C[i].area && ((s8 *)&Game_stage_no)[1] == D_8011E55C[i].room) {
            props = D_8011E55C[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        group = *(u8 *)&D_800C1B8E;
        left = SCRATCH_801196C0->u0;
        right = SCRATCH_801196C0->u1;
        top = SCRATCH_801196C0->v0;
        bottom = SCRATCH_801196C0->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_801196C0->cells + (x - left))[(y - top) * SCRATCH_801196C0->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                object = ((Object_801196C0 *(*)(void))Small_obj_alloc)();
                                if (object != NULL) {
                                    object->kind = 5;
                                    object->routine = 0x21;
                                    object->stage = i;
                                    ((void (*)(void *, void *))Obj_model_set)(object, &object->stage);
                                    object->side = props[n].parts[i];
                                    object->group = group;
                                    pos = *(Vec16_801196C0 *)(0x8015C000 + cell * 12);
                                    object->x = (((Vec16_801196C0 *)(0x8015C000 + cell * 12))->x + props[n].x) + D_8011E5AC[object->side][object->stage].x;
                                    object->z = D_8011E5AC[object->side][object->stage].z + (D_8015C004[cell][0] + props[n].z);
                                    object->y = D_8015C002[cell][0] + props[n].y;
                                    object->matrix[0] = 0x1000;
                                    object->matrix[1] = 0;
                                    object->matrix[2] = 0x1000;
                                    object->matrix[3] = 0;
                                    object->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix);
                                    object->cell = cell;
                                    object->model = ((s32 *)Map_block_models[cell].value);
                                    object->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            group++;
                            ((Count_801196C0 *)&D_800C1B8E)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}

#undef SCRATCH_801196C0

typedef struct { s16 x, y, z, pad; } SVec_80119A5C;
typedef struct { s32 x, y, z, pad; } Vec_80119A5C;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80119A5C;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80119A5C pos;
    s32 color;
    s32 slot;
} Door_80119A5C;

/* Runs the door's routine, then draws the door dim and see-through while the player stands behind it. */
void Small_obj2F_main(void *arg) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 offsets[2][4]; void (*routines[6])(); } D_8011E904;
    s32 Sce_flag_test();
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    void func_8011A09C();
    Door_80119A5C *actor = arg;
    SVec_80119A5C playerScreen;
    SVec_80119A5C besideScreen;
    SVec_80119A5C doorScreen;
    SVec_80119A5C beside;
    Vec_80119A5C offset;
    Vec_80119A5C playerView;
    Vec_80119A5C besideView;
    Vec_80119A5C doorView;
    Matrix_80119A5C turn;

    if (actor->side == 0xFF) {
        ((void (*)(void))func_8011A09C)();
        ((void (*)(void *))Small_obj_free)(actor);
        return;
    }
    D_8011E904.routines[actor->routine](actor);
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = -0x200;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)((actor->facing << 10) + 0x800, &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += actor->pos.x;
        beside.y = offset.y += actor->pos.y;
        beside.z = offset.z += actor->pos.z;
        gte_SetRotMatrix((Matrix_80119A5C *)0x1F800008);
        gte_SetTransMatrix((Matrix_80119A5C *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&actor->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            actor->color = 0x2404040;
            return;
        }
    }
    actor->color = 0x808080;
}

/* Marks the actor visible and moves to the next state. */
void Small_obj2F_init(u8 *work) {
    u8 state = work[8] + 1;

    work[0] |= 2;
    work[8] = state;
}

void Small_obj2F_play(u8 *actor) {
    s32 unused[14];

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(actor + 0x44) == func_80048C60((M2C_UNK *)&Player_pos)) {
        actor[8] = 2;
        actor[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, actor + 0x38);
    }
}

/* Spins the object and retires it when its timer ends. */
void Small_obj2F_mode2(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

/* Start opening once the event flag is set or the carried object changes. */
void Small_obj2F_mode3(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&Player_pos)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

// Counts down, then announces; the matrix shrinks with the counter.
void Small_obj2F_mode4(u8 *actor) {
    if (--actor[0xB] == 0) {
        actor[8]++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    *(s16 *)(actor + 0x18) = (0x10 - actor[0xB]) << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
}

/* Writes this event's value into its slot of the table, then marks the event finished. */
void Small_obj2F_mode5(u8 *work) {
    Map_block_models[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

extern u8 D_800C1B8E;
extern s16 D_8015C004[][6];

typedef struct { s16 x, y, z, pad; } Vec16_8011A09C;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_8011A09C;

typedef struct { u8 area, room; Prop_8011A09C *props; } PropList_8011A09C;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_8011A09C;

typedef struct {
    u8 kind, x1, routine, stage;
    u8 pad4[8];
    s8 side;
    u8 group;
    u8 padE[0xA];
    s32 matrix[5];
    s32 *model;
    s32 image;
    u8 pad34[4];
    s16 x, y, z, pad3E;
    u8 pad40[4];
    s32 cell;
} Object_8011A09C;

typedef struct { u8 value; } Count_8011A09C;

typedef struct { s16 x, z; } Offset_8011A09C;

#define SCRATCH_8011A09C ((AreaScratch_8011A09C *)0x1F800040)

/* Looks up the current room's list of two-part props. For every map cell in
   view whose model is on that list, creates the two halves beside the cell. */
void func_8011A09C(void) {
    extern PropList_8011A09C D_8011E7C4[];
    extern Offset_8011A09C D_8011E904[];
    Vec16_8011A09C pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, group, model;
    Prop_8011A09C *props = (Prop_8011A09C *)1;
    s32 found = 0;
    Object_8011A09C *object;

    for (i = 0; D_8011E7C4[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == D_8011E7C4[i].area && ((s8 *)&Game_stage_no)[1] == D_8011E7C4[i].room) {
            props = D_8011E7C4[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        group = *(u8 *)&D_800C1B8E;
        left = SCRATCH_8011A09C->u0;
        right = SCRATCH_8011A09C->u1;
        top = SCRATCH_8011A09C->v0;
        bottom = SCRATCH_8011A09C->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_8011A09C->cells + (x - left))[(y - top) * SCRATCH_8011A09C->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                object = ((Object_8011A09C *(*)(void))Small_obj_alloc)();
                                if (object != NULL) {
                                    object->kind = 5;
                                    object->routine = 0x2F;
                                    object->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(object, &object->stage);
                                    object->side = props[n].parts[i] & 0xF;
                                    object->group = group;
                                    pos = *(Vec16_8011A09C *)(0x8015C000 + cell * 12);
                                    object->x = (((Vec16_8011A09C *)(0x8015C000 + cell * 12))->x + props[n].x) + D_8011E904[object->side].x;
                                    object->z = D_8011E904[object->side].z + (D_8015C004[cell][0] + props[n].z);
                                    object->y = D_8015C002[cell][0] + props[n].y;
                                    object->matrix[0] = 0x1000;
                                    object->matrix[1] = 0;
                                    object->matrix[2] = 0x1000;
                                    object->matrix[3] = 0;
                                    object->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix);
                                    object->cell = cell;
                                    object->model = ((s32 *)Map_block_models[cell].value);
                                    object->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            group++;
                            ((Count_8011A09C *)&D_800C1B8E)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_8011A09C

void *Small_obj_alloc_at(s32);
/* Spawn a follow-up effect in a free slot, then close this one. */
void Eve_work21_main(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

