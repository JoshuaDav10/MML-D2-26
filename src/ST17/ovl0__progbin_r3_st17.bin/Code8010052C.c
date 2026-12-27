#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011AEE4[])(u8 *);
extern void (*D_8011B028[])(u8 *);
extern void (*D_8011B0AC[])(u8 *);
extern void (*Big_actor0F_mode_tbl[])(u8 *);
extern void (*D_8011BD08[])(u8 *);
extern void (*D_8011BD1C[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*D_8011C250[])(u8 *);
extern void (*D_8011C288[])(u8 *);
extern void (*D_8011C290[])(u8 *);
extern void (*D_8011C2B0[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work0A_mode_tbl[])(u8 *);
extern void (*D_8011C63C[])(u8 *);
extern void (*D_8011C648[])(u8 *);
extern void (*D_80121230[])(u8 *);
extern void (*D_80121A38[])(u8 *);
extern void (*D_80121FDC[])(u8 *);
extern void (*D_80122A7C[])(u8 *);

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

extern s8 Game_area_no;
extern u8 Player_weapon_mode[];
extern u8 Area_change_pos_from_list;
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 func_8005DC10();
void func_80100704(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_8010037C;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_8010037C;
typedef struct { u8 b[0x28]; } Panel_8010037C;
typedef struct { u8 b[8]; } Part_8010037C;
typedef struct { u8 on; } Flag_8010037C;
#define SLOT_8010037C ((TexSlot_8010037C *)0x1F800040)

/* Loads the selected screen: fills the texture slot in scratch memory from the
   screen's rectangle, uploads it, then sets up its panel. */
void Stage_area_enter(void) {
    extern s32 D_8011ABB8[];
    extern void *D_8011AD1C[];
    extern void *D_8011AD44[];
    extern Panel_8010037C D_8011AD54[];
    extern Part_8010037C D_8011ADF4[];
    extern s32 D_8011AE74[];
    extern TexRect_8010037C Map_area_grids[];
    s8 *room = (s8 *)&Game_area_no;
    s32 i;
    void *tex;
    void *data;

    ((void (*)(s32))Bg_init)(D_8011ABB8[*room]);
    i = *room;
    SLOT_8010037C->w = Map_area_grids[i].w;
    SLOT_8010037C->h = Map_area_grids[i].h;
    SLOT_8010037C->x = Map_area_grids[i].x;
    SLOT_8010037C->y = Map_area_grids[i].y;
    SLOT_8010037C->right = SLOT_8010037C->w + SLOT_8010037C->x;
    SLOT_8010037C->bottom = SLOT_8010037C->h + SLOT_8010037C->y;
    data = Map_area_grids[i].data;
    ((Flag_8010037C *)&Player_weapon_mode)->on = 1;
    tex = D_8011AD1C[i];
    SLOT_8010037C->buffer = 0x8015C000;
    SLOT_8010037C->data = data;
    SLOT_8010037C->table = D_8011AD44[i];
    ((void (*)(void *, s32))Obj_list_create)(tex, *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_8011ADF4[D_8011AE74[*room]], &D_8011AD54[*room]);
    ((void (*)(s32))func_8005DC10)(0);
    func_80100704();
}
#undef SLOT_8010037C

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80100704(void) {
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_8011AEA4[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_8011AEA4[Game_story_phase][Game_area_no](&Sce_area_work);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80100760(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80100768(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80100770(void) {
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

// Steps through four messages. The last three wait for their scenario flag.
void func_80100778(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_event_start(0x34);
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x605)) {
            Sce_event_start(0x35);
            work[4]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_event_start(0x36);
            work[4]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x607)) {
            Sce_event_start(0x37);
            work[4]++;
        }
        break;
    case 4:
        break;
    }
}

void Obj_model_set();

typedef struct { s16 x, y, z, pad; } Vec16_80100828;
typedef struct { s32 x, y, z, pad; } Vec32_80100828;

/* Remembers the pose, sets the actor up on its first frame, then starts or advances its action. */
void Actor00_r7_main(u8 *actor) {
    *(Vec16_80100828 *)(actor + 0x2C) = *(Vec16_80100828 *)(actor + 0x14);
    *(Vec32_80100828 *)(actor + 0x34) = *(Vec32_80100828 *)(actor + 0x1C);
    *(Vec16_80100828 *)(actor + 0x5C) = *(Vec16_80100828 *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    if (actor[8] == 0) {
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 0;
        actor[0xAD] = 0xFF;
        actor[8]++;
    }
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Runs the routine for the action byte. */
void Actor00_r9_main(u8 *obj) {
    D_8011AEE4[obj[0x9]](obj);
}

/* Starts the actor's animation, then moves it by its kind each frame. */
void func_80100978(UpdateActor *actor) {
    if (((u8 *)actor)[0xA] == 0) {
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, ((u8 *)actor)[3], 0);
        ((u8 *)actor)[0xA]++;
    }
    switch (((s8 *)actor)[0xC]) {
    case 1:
        actor->pos.x++;
        break;
    case 2:
        actor->pos.z -= 6;
        break;
    case 3:
        actor->pos.z += 2;
        break;
    }
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Obj_anim_step(actor);
}

extern int rand(void);
extern void (*Actor0A_r1_mode_tbl[])(UpdateActor *, void *);

/* Saves last frame's position, runs the actor's routine, then updates its animation and shadow. */
void Actor0A_r1_main(UpdateActor *actor) {
    s16 *work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (s16 *)((u8 *)actor + 0x328);
    work[3] = rand();
    Actor0A_r1_mode_tbl[actor->routine](actor, work);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, ((s8 *)actor)[0xC]);
    } else {
        Obj_anim_step(actor);
    }
    func_80051B68(actor, 1, -1, 0);
    actor->prevAction = actor->action;
}

void Obj_model_set_extra();
u8 *func_80101B58(u8 *owner, u8 style, s32 data);

typedef struct { s16 x, y, z, pad; } Vec_80100BD0;
typedef struct { s32 speed, turn; } Motion_80100BD0;
typedef struct {
    u8 pad0[4];
    s16 active;
    u8 pad6[0xC - 6];
    Vec_80100BD0 pos[3];
    Vec_80100BD0 target[3];
    Motion_80100BD0 motion[3];
} Chain_80100BD0;

/* Sets up the actor and its chain of three points, then spawns the object
 * that follows them. */
void Actor0A_r1_init(UpdateActor *actor, Chain_80100BD0 *chain) {
    s8 i;

    actor->flags |= 0x42;
    Obj_model_set_extra(actor, 0);
    *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
    *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    chain->active = 1;
    for (i = 0; i < 3; i++) {
        chain->pos[i].x = actor->pos.x;
        chain->pos[i].y = actor->pos.y;
        chain->pos[i].z = 0x200;
        chain->target[i].x = 0;
        chain->target[i].y = actor->pos.y - 0xC8;
        chain->target[i].z = (i - 1) * 0x190 - 0xC8;
        chain->motion[i].turn = 0;
        chain->motion[i].speed = 0;
    }
    chain->pos[0].x -= 0x100;
    chain->pos[1].x += 0x100;
    func_80101B58((u8 *)actor, 0, (s32)&chain->pos[0]);
    actor->routine++;
}

M2C_UNK func_80100D2C();
M2C_UNK func_80100E5C(s32, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0A_r1_play(s32 arg0, M2C_UNK arg1) {
    func_80100D2C();
    func_80100E5C(arg0, arg1);
}

#include "stage_hit_80100d2c.h"
/* Applies a pending hit from the part's three hit slots: damages the shield or clanks off. */
M2C_UNK func_80100D2C(u8 *actor, u8 *part) {
    extern s16 D_800C1B6C;
    extern u16 Game_stage_vars;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    void Swing_Camera2();
    s8 i = 0;
    s16 damage = 0;

    do {
        s32 hit = ((Hit_80100D2C *)part)->slot[i].mask;

        if ((hit & 0xFFFFFF) && (hit & 0x1C000000)) {
            damage = hit;
        }
        i++;
    } while (i < 3);
    if (damage != 0) {
        if (*(u16 *)(part + 4) & 1) {
            if (Game_stage_vars == 0) {
                Swing_Camera2(0x1E, 0x400, 0x2800, actor + 0x14);
                D_800C1B6C -= damage;
                if (D_800C1B6C <= 0) {
                    D_800C1B6C = 0;
                    *(u16 *)(part + 4) &= 0xFFFE;
                }
                Sound_call2(0xA0, actor + 0x14);
            }
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
}

/* Draws the three face layers and clears each one's pending word. */
M2C_UNK func_80100E5C(s32 arg0, M2C_UNK arg1) {
    typedef struct { s32 a, b; } Slot_80100E5C;
    typedef struct { u8 pad0[0x24]; Slot_80100E5C uv[3]; Slot_80100E5C state[3]; } Faces_80100E5C;
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    Faces_80100E5C *faces = (Faces_80100E5C *)arg1;
    s8 i;

    for (i = 0; i < 3; i++) {
        Hit_sphere_add(&faces->uv[i], 0x140, 0, 0, ((u8 *)arg0)[1], &faces->state[i].a,
                      0x02000000, 0, 0x80);
        faces->state[i].a = 0;
    }
}

RODATA_FILE(01);
/* Updates a craft that waits, drifts sideways, or dives while it slows down and banks. */
void Actor0A_r3_main(void *arg) {
#define SPEED_Z(a) (*(s16 *)&(a)->pad48[0])
#define BANK_TIME(a) (*(s8 *)&(a)->padA[2])
#define SLOW_TIME(a) (*(s8 *)&(a)->options)
    M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
    M2C_UNK Obj_anim_step_pose();
    void Obj_model_build_rot(void *);
    UpdateActor *actor = arg;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->forward = -0x10E;
        SPEED_Z(actor) = -0x10E;
        actor->action = 1;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        BANK_TIME(actor) = 0;
        SLOW_TIME(actor) = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
        break;
    case 1:
        break;
    case 2:
        actor->pos.x += 0xC;
        actor->fixed.x = actor->pos.x << 16;
        break;
    case 3:
        break;
    case 4:
        if (BANK_TIME(actor) < 0x40) {
            actor->rot.z -= 3;
            BANK_TIME(actor)++;
        }
        if (SLOW_TIME(actor) < 0x3C) {
            actor->forward -= 9;
            SPEED_Z(actor) -= 9;
            SLOW_TIME(actor)++;
        }
        Obj_move_by_heading(actor, actor->forward, 0, SPEED_Z(actor));
        break;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, 1, 0x2E);
        actor->prevAction = actor->action;
    } else if (actor->routine == 4) {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    } else {
        Obj_anim_step(actor);
    }
    func_80051B68(actor, 1, -1, 0);
#undef SPEED_Z
#undef BANK_TIME
#undef SLOW_TIME
}

RODATA_FILE(02);
/* Per-frame update: saves the last pose, then runs the routine: set up, animate, walk on, speed up and turn, or remove. */
void Actor0A_r5_main(UpdateActor *actor) {
    M2C_UNK Obj_move_by_heading();
    M2C_UNK Obj_anim_step_pose();
    void Obj_model_build_rot();
#define speedZ (*(s16 *)((u8 *)actor + 0x48))
#define turnCount (*(s8 *)((u8 *)actor + 0xC))
#define speedCount (*(s8 *)((u8 *)actor + 0xD))

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->forward = 0;
        speedZ = 0xC0;
        Obj_anim_set(actor, 1, 0x2E);
        actor->routine++;
        break;
    case 2:
        Obj_move_by_heading(actor, actor->forward, 0, speedZ);
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        break;
    case 3:
        if (turnCount < 0x40) {
            actor->rot.z += 3;
            turnCount++;
        }
        if (speedCount < 0x3C) {
            actor->forward -= 8;
            speedZ += 0x10;
            speedCount++;
        }
        Obj_move_by_heading(actor, actor->forward, 0, speedZ);
        /* fallthrough */
    case 4:
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
        break;
    }
    func_80051B68(actor, 1, -1, 0);
}
#undef speedZ
#undef turnCount
#undef speedCount

// Actor update: sets up the model, then backs it off a step while keeping the camera on it.
void Actor0A_r6_main(UpdateActor *actor) {
    extern s32 D_800C4C74;
    void Obj_model_set_extra();
    void func_80053158();

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        *(s16 *)((u8 *)actor + 0x44) = 0;
        *(s16 *)((u8 *)actor + 0x46) = 0;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        *((u8 *)actor + 0xC) = 0;
        *((u8 *)actor + 0xD) = 0;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
        break;
    case 1:
        actor->pos.x -= 5;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        do {
            func_80053158(D_800C4C74, actor);
        } while (0);
    case 2:
        Obj_anim_step(actor);
        break;
    }
}

extern void (*D_8011AEF0[])(void *);
void Obj_model_build_rot(void *);

/* Runs the current step routine and saves the pose. */
void Actor0A_r7_main(UpdateActor *actor) {
    D_8011AEF0[actor->step](actor);
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

extern u8 Scene_shot;
void func_80101990(u8 *actor);

/* Places the actor above the floor and picks its kind and spin from the current scene. */
void func_80101534(u8 *actor) {
    s32 kind;
    s32 spin;

    actor[0] |= 2;
    kind = 0;
    switch (*(u8 *)&Scene_shot) {
    case 5:
        kind = 1;
        ((void (*)(void *))func_80101990)(actor);
        break;
    case 7:
        kind = 2;
        ((void (*)(void *))func_80101990)(actor);
        break;
    case 10:
        spin = 0x40;
        kind = 3;
        goto store;
    case 0:
        spin = 0x20;
    store:
        *(s16 *)(actor + 0x58) = spin;
        break;
    }
    *(s16 *)(actor + 0x16) = -0x1F40;
    *(s16 *)(actor + 0x14) = 0;
    *(s16 *)(actor + 0x18) = 0;
    actor[9] = kind + 1;
    ((void (*)(void *, void *))Obj_model_set_extra)(actor, actor + 3);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
}

extern s16 Sin64_tbl[];
extern s32 Scene_cue_time;

/* Bob the actor up and down with the sine table, and swing it when set to. */
void func_80101630(u8 *actor) {
    *(u16 *)(actor + 0x16) += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 10;
    if (*(s8 *)(actor + 0xC) != 0) {
        *(u16 *)(actor + 0x58) -= Sin64_tbl[Scene_cue_time & 0x3F] >> 10;
    }
}

extern s16 D_8011AF0C[];

/* Makes the actor bob up and down, and tremble between the marked frames of the scene. */
void func_801016B4(u8 *actor) {
    u16 clock;

    switch (Scene_cue_time) {
    case 0xA:
    case 0x28:
    case 0x46:
        actor[0xC]++;
        break;
    case 0x19:
    case 0x3C:
    case 0x5A:
        actor[0xC] = 0;
        break;
    }
    clock = *(u16 *)0x1F800002;
    *(s16 *)(actor + 0x16) += Sin64_tbl[clock & 0x3F] >> 10;
    if (*(s8 *)(actor + 0xC) != 0) {
        *(s16 *)(actor + 0x58) += D_8011AF0C[clock & 3];
    }
}

extern s32 Scene_cue_time;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017A0(void *arg0) {
    if (Scene_cue_time < 0x18) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) - 4);
        return;
    }
    if (Scene_cue_time < 0x38) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 6);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0xA);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101808(void *arg0) {
    if (Scene_cue_time < 0x64) {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x10);
        return;
    }
    if (Scene_cue_time < 0x7C) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) - 4);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 8);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 0x30);
}

/* Puts the object at its start position, then moves it back each frame. */
void func_80101870(u8 *actor) {
    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x16) = -0x7D0;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x18) = -0x4B0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        *(s16 *)(actor + 0x58) = 0;
        actor[0xA]++;
    }
    *(s16 *)(actor + 0x18) -= 0x20;
}

/* Scene path: bobs in place, turns away, then flies off to the left. */
void func_801018BC(u8 *actor) {
    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x16) = -0x1F40;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x18) = -0x1B58;
        actor[0xA]++;
    }
    if (Scene_cue_time < 0x6E) {
        *(s16 *)(actor + 0x16) += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 10;
    } else if (Scene_cue_time < 0x86) {
        *(s16 *)(actor + 0x58) += 3;
    } else if (Scene_cue_time < 0xA6) {
        *(s16 *)(actor + 0x58) -= 6;
        *(s16 *)(actor + 0x14) -= 0xA;
    } else {
        *(s16 *)(actor + 0x14) -= 0x19;
    }
}

u8 *Effect_alloc(void);

/* Spawns the actor's twenty-four numbered particles. */
void func_80101990(u8 *actor) {
    u32 i;
    u8 *part;

    for (i = 0; i < 0x18; i++) {
        part = Effect_alloc();
        if (part != NULL) {
            part[0] = 1;
            part[2] = 0x1A;
            part[3] = 1;
            part[0xC] = actor[1];
            part[0xD] = i;
        }
    }
}

u8 *Actor_alloc(void);
M2C_UNK Actor_free(s32);

#include "stage_trail_work.h"

/* Start a trail effect with the given number of rows, or return NULL. */
void *func_80101A14(arg, count, data)
    void *arg;
    u8 count;
    s32 data;
{
    u8 *owner = arg;
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = (u8 *)((void *(*)(void))Actor_alloc)();
    if (effect == NULL) {
        return NULL;
    }
    if (count == 0 || count > 6) {
        ((void (*)(void *))Actor_free)(effect);
        return NULL;
    }
    trail = (TrailWork *)(effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[3] = 2;
    effect[4] = 0;
    *(s32 *)(effect + 0xC) = 0;
    *(s32 *)(effect + 0x10) = 0;
    effect[0x88] = 3;
    effect[6] |= 0x20;
    effect[0x89] = 0x3F;
    trail->owner = owner[1];
    effect[0x8B] = count;
    effect[0x93] = 0;
    *(s32 *)(effect + 0x98) = 0x2E808080;
    *(s32 *)(effect + 0x94) = 0;
    for (i = 0; i < count; i++) {
        trail->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &trail->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return effect;
}

#include "stage_trail_work.h"
u8 *Actor_alloc(void);
/* Spawn a trail effect of the given style. */
u8 *func_80101B58(u8 *owner, u8 style, s32 data) {
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = Actor_alloc();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[4] = 0;
    effect[3] = style;
    *(s32 *) (effect + 0xC) = 0;
    switch ((s8) style) {
    case 0:
        effect[0x88] = 0;
        effect[0x8B] = 3;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E808080;
        break;
    case 1:
        effect[0x88] = 1;
        effect[0x8B] = 6;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    case 3:
        effect[0x88] = 4;
        effect[0x8B] = 6;
        effect[0x93] = 2;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    default:
        Actor_free(effect);
        return NULL;
    }
    trail->alpha = 0x3F;
    trail->owner = owner[1];
    trail->timer = 0;
    for (i = 0; i < trail->count; i++) {
        trail->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &trail->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return effect;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D04(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011AF14[])();

void Actor12_main(u8 *actor) {
    D_8011AF14[actor[3]](actor, actor + 0x88);
}

extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
void func_801022BC(u8 *arg0, s32 arg1, s32 arg2);

/* Draw one to three smoke columns, more as health falls, growing each. */
void func_80101D4C(void *unused, u8 *smoke) {
    s16 max = D_800C1B6E;
    u8 columns;
    u8 count;
    u8 i;
    u8 j;
    u8 *column;
    u8 *level;

    if (max / 4 >= D_800C1B6C) {
        columns = 3;
    } else if (max / 2 >= D_800C1B6C) {
        columns = 2;
    } else {
        columns = max / 4 * 3 >= D_800C1B6C;
    }
    for (i = 0; i < columns; i++) {
        column = smoke + i;
        count = column[4] >> 3;
        for (j = 0; j < count; j++) {
            func_801022BC(smoke, i, j);
        }
        level = smoke + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

RODATA_FILE(03);
void func_801022BC();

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
void func_80101E74(void *arg, void *arg1) {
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
                ((void (*)(void *, s32, s32))func_801022BC)(jets, i, j);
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
void func_80102038(void *arg, u8 *arg1) {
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
                ((void (*)(void *, s32, s32))func_801022BC)(arg1, i, j);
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
void func_801021F4(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_801022BC(trail, i, j);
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
extern s32 (*D_8011AF24[])();
extern s32 (*D_8011AF38[])();

void func_801022BC(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_8011AF24[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_8011AF38[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

typedef struct { u16 x, y, z; } Point_80108C88;
typedef struct {
    Point_80108C88 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108C88;

/* Starts a spark at a random offset from its origin, then lets it rise and
   drift away until its life runs out. */
void func_80102368(s32 unused, Spark_80108C88 *spark) {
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
void func_80102470(s32 unused, void *arg) {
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
void func_80102598(s32 unused, Spark_80108EB8 *spark) {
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
void func_801026C0(s32 unused, Spark_80108EB8 *spark) {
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

void func_801027B0(void *arg0, void *arg1) {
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
void func_801028D0(u8 *actor, s32 colour) {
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

extern u8 D_8011AF44[];
s32 *Sprite_queue_alloc();
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_80102974(u8 *part, s32 color) {
    s32 u = D_8011AF44[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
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
void func_80102A44(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8011AF44[*(s16 *)(record + 6) >> 2];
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

/* Updates a scene prop: saves its last pose, moves it up and down by the scene's step and animates it. */
typedef struct { s16 x, y, z, pad; } Vec_80102B28;
typedef struct { s32 x, y, z, pad; } Fixed_80102B28;
typedef struct {
    u8 flags, pad1[2], shown, pad4[4], routine, pad9[0xB];
    Vec_80102B28 pos;
    Fixed_80102B28 fixed;
    Vec_80102B28 prevPos;
    Fixed_80102B28 prevFixed;
    u8 pad44[0x10];
    Vec_80102B28 rot;
    Vec_80102B28 prevRot;
    u8 pad64[0x14];
    s32 x78;
    u8 pad7C[0x30];
    u8 action, prevAction;
} Actor_80102B28;
void Actor27_r1_main(void *arg) {
    extern u8 Scene_work[];
    extern M2C_UNK Obj_anim_step_pose();
    extern s32 Obj_anim_set_pose();
    Actor_80102B28 *actor = arg;
    u8 *scene = Scene_work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    switch (actor->routine) {
    case 0:
        actor->shown = 1;
        actor->flags |= 2;
        Obj_model_set(actor, &actor->shown);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        actor->x78 = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        actor->rot.z = -0x13F;
        actor->routine++;
        break;
    case 1:
        if (scene[7] == 1) {
            actor->routine++;
        }
        break;
    case 2:
        actor->rot.z += 0x3F;
        if (scene[7] == 2) {
            actor->routine++;
        }
        break;
    case 3:
        actor->rot.z = 0x1F4;
        if (scene[7] == 3) {
            actor->routine++;
        }
        break;
    case 4:
        actor->rot.z -= 0xAB;
        if (scene[7] == 4) {
            actor->routine++;
        }
        break;
    case 5:
        actor->shown = 0;
        Obj_model_set(actor, &actor->shown);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        actor->x78 = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
    case 6:
        actor->rot.z -= 0xAB;
        break;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set_pose(actor, actor->action, 0);
    } else {
        Obj_anim_step_pose(actor, actor->action);
    }
    Obj_model_build_rot(actor);
}

RODATA_FILE(04);
/* Floats a part along a height table for its opening, then switches it to its resting animation. */
void Actor27_r2_main(u8 *actor) {
    typedef struct { s16 x, y, z, w; } Pos_80102D3C;
    typedef struct { s32 x, y, z, w; } Fixed_80102D3C;
    extern u16 D_8011AF58[];
    void Obj_anim_set_pose();
    M2C_UNK Obj_anim_step_pose();

    *(Pos_80102D3C *)(actor + 0x2C) = *(Pos_80102D3C *)(actor + 0x14);
    *(Fixed_80102D3C *)(actor + 0x34) = *(Fixed_80102D3C *)(actor + 0x1C);
    *(Pos_80102D3C *)(actor + 0x5C) = *(Pos_80102D3C *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    switch (actor[8]) {
    case 0:
        actor[3] = 1;
        actor[0] |= 2;
        ((void (*)())Obj_model_set)(actor, actor + 3);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 0;
        actor[0xAD] = 0xFF;
        actor[0xC] = 0;
        actor[0xD] = 1;
        actor[0xE] = 0x38;
        actor[0xF] = 0;
        actor[8]++;
    case 1:
        *(s16 *)(actor + 0x58) = D_8011AF58[*(s8 *)(actor + 0xE)] - 0x222;
        (*(s8 *)(actor + 0xE))++;
        if (*(s8 *)(actor + 0xF) < 2) {
            if (*(s8 *)(actor + 0xE) == 0x44) {
                actor[0xE] = 0;
                actor[0xF]++;
            }
        } else {
            if (*(s8 *)(actor + 0xE) == 0x67) {
                actor[8]++;
            }
        }
        break;
    case 2:
        actor[0xAC] = 8;
        actor[0xC] = 0;
        actor[0xD] = 0;
        actor[8]++;
        break;
    case 3:
        if (actor[0xA4] == 8) {
            actor[3] = 0;
            ((void (*)())Obj_model_set)(actor, actor + 3);
            *(s32 *)(actor + 0x158) = 0x2000200;
            *(s32 *)(actor + 0x15C) = 0x200;
            *(s16 *)(actor + 0x15E) = 0x4210;
            *(s32 *)(actor + 0x78) = 0;
            actor[0xAC] = 8;
            actor[0xAD] = 0xFF;
            actor[0xC] = 8;
            actor[8]++;
        }
        break;
    case 4:
        break;
    }
    if (actor[0xAC] != actor[0xAD]) {
        if (*(s8 *)(actor + 0xD) == 0) {
            Obj_anim_set(actor, actor[0xAC], *(s8 *)(actor + 0xC));
        } else {
            Obj_anim_set_pose(actor, actor[0xAC], *(s8 *)(actor + 0xC));
            Obj_model_build_rot(actor);
        }
    } else {
        if (*(s8 *)(actor + 0xD) == 0) {
            Obj_anim_step((UpdateActor *)actor);
        } else {
            Obj_anim_step_pose(actor);
            Obj_model_build_rot(actor);
        }
    }
}

/* Runs the routine for the action byte. */
void Actor27_r5_main(u8 *obj) {
    D_8011B028[obj[0x9]](obj);
}

/* Sets up the actor's colours and animation, then moves to the next step. */
void func_80103014(u8 *actor) {
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 1, 0);
    actor[9]++;
}

/* Picks the animation for the current scene time, then updates the actor. */
void func_80103084(UpdateActor *self) {
    switch (Scene_cue_time) {
    case 0x14:
    case 0x50:
        Obj_anim_set(self, 2, 0);
        break;
    case 0x64:
        Obj_anim_set(self, 3, 0);
        break;
    }
    Obj_anim_step(self);
}

typedef struct {
    u8 pad00[4];
    u16 flags;      /* 0x04 */
    u16 random;     /* 0x06 */
    u16 color;      /* 0x08 */
    u8 pad0A[2];
    s16 frame;      /* 0x0C, step in the sway table, or -1 when not swaying */
    u8 pad0E[0x1A];
    s32 hit;        /* 0x28 */
} FlyWork_80103108;

/* Updates a flying actor: runs its routine, leans it with its speed or sways it by a
 * table, plays its animation and tests it for hits. */
void Actor32_r3_main(UpdateActor *actor) {
    extern void (*Actor32_r3_mode_tbl[])();
    extern u16 D_8011B060[];
    M2C_UNK Obj_anim_set_pose();
    M2C_UNK Obj_anim_step_pose();
    FlyWork_80103108 *work;
    s32 side;

    saveActorPose(actor);
    work = (FlyWork_80103108 *)((u8 *)actor + 0x308);
    work->random = rand();
    Actor32_r3_mode_tbl[actor->routine](actor, work);
    if (actor->action == 0) {
        if (actor->forward == 0) {
            if (work->frame == -1) {
                if (actor->rot.z != 0) {
                    if (actor->rot.z > 0) {
                        actor->rot.z -= 8;
                    } else {
                        actor->rot.z += 8;
                    }
                }
                if (actor->rot.z == 0) {
                    if (!(actor->options & 1)) {
                        work->frame = (work->random >> 4) & 3;
                    } else {
                        work->frame = ((work->random >> 6) & 3) + 0x12;
                    }
                }
            } else {
                actor->rot.z = D_8011B060[work->frame % 36];
                work->frame = (work->frame + 1) & 0x7FFF;
            }
        } else {
            if (actor->forward < 0) {
                if (actor->rot.z >= -0x5F) {
                    actor->rot.z -= 8;
                }
            } else {
                if (actor->rot.z < 0x60) {
                    actor->rot.z += 8;
                }
            }
            work->frame = -1;
        }
        if (actor->prevAction != actor->action) {
            ((void (*)(void *, s32, s32))Obj_anim_set_pose)(actor, actor->action, 0);
        } else {
            ((void (*)(void *))Obj_anim_step_pose)(actor);
        }
        Obj_model_build_rot(actor);
    } else {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    }
    side = (work->flags * 8) & 0x80;
    Hit_sphere_add((u8 *)actor + 0x180, 0xDC, 0, 0x8000, actor->x1, &work->hit, work->color | 0x5880000, 0x800000,
                  side);
    work->hit = 0;
}

#include "stage_rot_801033e4.h"
// Initialises the actor and its work block from the enemy parameter table.
void Actor32_r3_init(u8 *actor, u8 *state) {
    extern u8 **Actor_param_tbl;
    extern u8 D_8011B054[];
    void Sight_probe_init();
    void Obj_model_set();
    s32 health;

    *(s16 *)(state + 0x4) = 0;
    *(s16 *)(state + 0xE) = 0;
    *(s16 *)(state + 0x10) = 0;
    *(s16 *)(state + 0xA) = 0;
    *(s16 *)(state + 0xC) = -1;
    *(s16 *)(state + 0x8) = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(state + 0x18) = 0;
    *(s16 *)(state + 0x16) = 0;
    *(s16 *)(state + 0x14) = 0;
    *(s16 *)(state + 0x12) = 0;
    *(s16 *)(state + 0x1A) = 0;
    *(s16 *)(state + 0x1C) = 0;
    *(s16 *)(state + 0x1E) = 0;
    *(s16 *)(state + 0x24) = 0;
    *(s16 *)(state + 0x22) = 0;
    *(s16 *)(state + 0x20) = 0;
    *(s32 *)(state + 0x28) = 0;
    *(s32 *)(state + 0x2C) = 0;
    Sight_probe_init(state + 0x30, 0, 0);
    actor[0] |= 2;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0xAD] = 0xFF;
    *(s32 *)(actor + 0x64) = 0;
    actor[0xAC] = 0;
    ((Rot_801033E4 *)(actor + 0x44))->z = 0;
    ((Rot_801033E4 *)(actor + 0x44))->y = 0;
    ((Rot_801033E4 *)(actor + 0x44))->x = 0;
    health = Actor_param_tbl[actor[2]][0xC];
    *(u8 **)(actor + 0x78) = D_8011B054;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x6E) = health << 4;
    *(s16 *)(actor + 0xB0) = health << 4;
    *(s16 *)(actor + 0xB2) = health << 4;
}

void func_8010483C(u8 *actor, u8 *body);
extern s32 (*Actor32_r3_act_tbl[])();

/* Picks the actor's animation from its state flags, runs its current step and moves on when the step reports it is done. */
void Actor32_r3_play(u8 *actor, u8 *body) {
    if (*(u16 *)(body + 4) & 2) {
        func_8010483C(actor, body);
    }
    switch (actor[0xAC]) {
    case 0:
        if (*(u16 *)(body + 4) & 0x20) {
            actor[0xAC] = 2;
        } else if (*(u16 *)(body + 4) & 4) {
            actor[0xAC] = 1;
        }
        break;
    case 1:
        if (*(u16 *)(body + 4) & 0x10) {
            *(u16 *)(body + 4) &= 0xFFFB;
            actor[0xAC] = 0;
        } else if (*(u16 *)(body + 4) & 0x20) {
            actor[0xAC] = 2;
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            if (*(u16 *)(body + 4) & 4) {
                actor[0xAC] = 1;
                actor[0xAD] = 0xFF;
            } else {
                actor[0xAC] = 0;
            }
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 3;
        }
        break;
    }
    Actor32_r3_act_tbl[actor[9]](actor, body);
    if (*(u16 *)(body + 4) & 1) {
        switch (actor[9]) {
        case 0:
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
            break;
        case 1:
            actor[8] = 2;
            actor[9] = 0;
            *(s16 *)(actor + 0xA) = 0;
            break;
        default:
            *(s16 *)(actor + 0xA) = 0;
            break;
        }
        *(u16 *)(body + 4) &= 0xFFFE;
    }
}

/* Sets the bit for this object in its owner's flags and notifies it. */
void Actor32_r3_free(u8 *actor, u8 **link) {
    u8 *owner = *link;

    owner[0xC] |= 1 << *(s8 *)(actor + 0xC);
    ((void (*)(void *))Actor_free)(actor);
}

M2C_UNK Sight_probe_check(s32, void *);
M2C_UNK func_80104900(void *, void *);
extern s32 (*D_8011B044[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor32_r3_act0(void *arg0, void *arg1) {
    Sight_probe_check(arg1 + 0x30, arg0);
    D_8011B044[M2C_FIELD(arg0, u8 *, 0xA)](arg0, arg1);
    if (M2C_FIELD(arg0, u8 *, 0xAC) == 1) {
        M2C_FIELD(arg1, u16 *, 4) = (u16) (M2C_FIELD(arg1, u16 *, 4) & 0xFFF7);
    }
    if (M2C_FIELD(arg1, u16 *, 4) & 8) {
        if (!(M2C_FIELD(arg1, u16 *, 0xA) & 3)) {
            func_80104900(arg0, arg1);
        }
        M2C_FIELD(arg1, u16 *, 0xA) = (u16) (M2C_FIELD(arg1, u16 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(arg1, u16 *, 0xA) = 0U;
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[0x14 - 0xB];
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speedX, speedY, speedZ;
} Flyer_801037B4;

typedef struct {
    u8 pad00[4];
    u16 flags;
    u8 pad06[0xE - 6];
    s16 timer;
} FlyerWork_801037B4;

typedef struct {
    u8 kind, x1, life, type;
    u8 pad04[0x38 - 4];
    ActorVector pos;
} Puff_801037B4;

/* Fly in towards the wall, burst into smoke at it, then sink out of sight. */
void Actor32_r3_act1(Flyer_801037B4 *actor, FlyerWork_801037B4 *work) {
    Puff_801037B4 *puff;

    switch (actor->step) {
    case 0:
        puff = (Puff_801037B4 *)Effect_alloc();
        if (puff != NULL) {
            puff->kind = 5;
            puff->life = 0x80;
            puff->type = 0x41;
            puff->pos = actor->pos;
        }
        work->timer = 0;
        if (actor->pos.z < 0x400) {
            actor->speedY = 0;
            if (actor->pos.x < 0) {
                actor->speedX = -0x100;
            } else {
                actor->speedX = 0x100;
            }
            actor->speedZ = -0x80;
            actor->speedY = 0;
            actor->step = 1;
        } else {
            work->flags |= 0x20;
            actor->speedY = 0x80;
            actor->speedZ = -0x200;
            actor->speedX = 0;
            actor->step = 2;
        }
        break;
    case 1:
        Obj_move_by_heading(actor, actor->speedZ, 0, actor->speedX);
        if (__builtin_abs(actor->pos.x) > 0x600 || actor->pos.z >= 0x400) {
            puff = (Puff_801037B4 *)Effect_alloc();
            if (puff != NULL) {
                puff->kind = 5;
                puff->life = 0x80;
                puff->type = 0x41;
                puff->pos = actor->pos;
            }
            work->flags |= 0x20;
            actor->speedY = 0x80;
            actor->speedZ = -0x200;
            actor->speedX = 0;
            actor->step = 2;
        }
        break;
    case 2:
        actor->speedY += 4;
        if (work->timer == 0x3C) {
            actor->speedZ = -0x400;
        }
        work->timer++;
        Obj_move_by_heading(actor, actor->speedZ, actor->speedY, 0);
        if (actor->pos.y >= -0x7F) {
            work->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(05);
#include "stage_escort_801039e0.h"

/* Entrance of one escort: flies in, climbs, waits for its leader's cues, moves to its place in the formation and starts its attack. */
void func_801039E0(void *arg0, void *arg1) {
#define actor ((EscortActor_801039E0 *)arg0)
#define work ((EscortWork_801039E0 *)arg1)
    M2C_UNK Sound_call2(M2C_UNK, void *);

    if (actor->step != 0 && actor->step < 6) {
        if (work->leader->cue > 0) {
            actor->step = 6;
        }
    }
    switch (actor->step) {
    case 0:
        actor->speedX = 0;
        work->timer = 0;
        work->wait = 0;
        actor->step++;
    case 1:
        if (work->leader->routine == 2) {
            actor->step++;
        }
        break;
    case 2:
        actor->z -= 0x80;
        if (++work->timer == 0x60) {
            actor->y = 0;
            switch (actor->place) {
            case 1:
                actor->z = 0xA00;
                break;
            case 0:
                actor->z = 0x800;
                break;
            case 2:
                actor->z = 0xA00;
                break;
            case 3:
            case 4:
                actor->z = 0xC00;
                break;
            }
            if (actor->place == 0) {
                work->timer = 0;
                work->wait = 0x10;
            } else if (actor->place == 1 || actor->place == 2) {
                work->timer = 8;
                work->wait = 8;
            } else {
                work->timer = 0x10;
                work->wait = 0;
            }
            actor->step++;
        }
        break;
    case 3:
        if (work->timer == 0) {
            actor->step++;
        } else {
            work->timer--;
        }
        break;
    case 4:
        actor->y -= 0x10;
        if (actor->y <= -0x800) {
            actor->y = -0x800;
            actor->step++;
        } else if (actor->speedY >= 3) {
            actor->speedY--;
        }
        break;
    case 5:
        if (work->wait == 0) {
            actor->step = 8;
        } else {
            work->wait--;
        }
        break;
    case 6:
        if (work->leader->cue == 2) {
            actor->step++;
        }
        break;
    case 7:
        actor->y = 0;
        switch (actor->place) {
        case 1:
            actor->z = 0xA00;
            break;
        case 0:
            actor->z = 0x800;
            break;
        case 2:
            actor->z = 0xA00;
            break;
        case 3:
        case 4:
            actor->z = 0xC00;
            break;
        }
        actor->y = -0x800;
        actor->step++;
        break;
    case 8:
        if (work->leader->routine == 3) {
            work->timer = 0x80;
            actor->speedY = 4;
            switch (actor->place) {
            case 0:
                actor->speedX = 0;
                actor->speedZ = 0;
                break;
            case 1:
                actor->speedX = 4;
                actor->speedZ = 0;
                break;
            case 2:
                actor->speedX = -4;
                actor->speedZ = 4;
                break;
            case 3:
                actor->speedX = 8;
                actor->speedZ = 4;
                break;
            case 4:
                actor->speedX = -8;
                actor->speedZ = 8;
                break;
            }
            actor->step++;
        }
        break;
    case 9:
        if (work->timer == 0) {
            actor->speedX = 0;
            actor->speedZ = 0;
            actor->speedY = 0;
            actor->step++;
        } else {
            actor->x += actor->speedX;
            actor->y += actor->speedY;
            actor->z += actor->speedZ;
            work->timer--;
        }
        break;
    case 10:
        work->flags |= 2;
        actor->speedX = actor->speedY = actor->speedZ = 0;
        work->timer = work->x12 = work->x14 = work->x16 = 0;
        work->wait = actor->place * 0x40;
        actor->step++;
        break;
    case 11:
        if (work->wait == 0) {
            Sound_call2(0x1A0, &actor->x);
            actor->speedZ = 0;
            work->x1C = work->x6 & 0xF00;
            actor->phase++;
            actor->step = 0;
        } else {
            actor->speedZ = -8;
            work->wait--;
        }
        actor->z += actor->speedZ;
        break;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
#undef actor
#undef work
}

#include "stage_circle_80103e6c.h"

/* Flies the actor forward and back on a widening circle by a timed script, puts it back at the end, and sounds when the player is near. */
void func_80103E6C(CircleActor_80103E6C *actor, CircleBody_80103E6C *body) {
    extern M2C_UNK Sound_call2(M2C_UNK, void *);
    extern s32 rcos(s16);
    extern s32 rsin(s16);

    switch (actor->step) {
    case 0:
        body->frame = 0;
        body->unk10 = 0;
        body->radius = 0;
        body->accel = 0;
        body->widen = 0;
        if (body->kind & 1) {
            body->turn = (body->kind >> 2) & 7;
        } else {
            body->turn = -((body->kind >> 4) & 7);
        }
        actor->step++;
    case 1:
        if (body->frame < 0x140) {
            switch (body->frame) {
            case 0:
                body->accel = -1;
                body->widen = 0x14;
                break;
            case 0x20:
                body->accel = 0;
                break;
            case 0x40:
                body->widen = 0;
                break;
            case 0x60:
                body->widen = -0x14;
                break;
            case 0x80:
                body->accel = 1;
                break;
            case 0xA0:
                body->flags |= 0x40;
                break;
            case 0xC0:
                body->accel = 0;
                break;
            case 0xE0:
                body->widen = 0;
                break;
            case 0x100:
                body->widen = 0x14;
                break;
            case 0x120:
                body->accel = -1;
                break;
            }
            body->angle += body->turn;
            body->frame++;
        } else {
            body->accel = 0;
            body->widen = 0;
            body->flags |= 0x40;
            if (actor->phase < 3 && actor->ready != 0) {
                actor->routine++;
            }
            actor->step = 0;
        }
        break;
    }
    actor->speedZ += body->accel;
    actor->z += actor->speedZ;
    body->radius += body->widen;
    actor->x = (body->radius * rsin(body->angle)) >> 12;
    actor->y = ((body->radius * rcos(body->angle)) >> 12) - 0x600;
    actor->side = actor->x > actor->beforeX ? 1 : -1;
    if (body->flags & 0x40) {
        if (body->frame == 0xA1) {
            actor->x = 0;
            actor->y = -0x600;
            actor->z = -0x800;
        } else {
            actor->x = 0;
            actor->y = -0x600;
            actor->z = 0x800;
        }
        body->flags &= 0xFFBF;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
    if (actor->z < 0x300) {
        body->flags &= 0xFFF7;
    } else if ((body->kind & 1) && actor->y < -0x600) {
        body->flags |= 8;
    }
    if (actor->distance <= 0x8FFFF && !(body->flags & 0x80)) {
        body->flags |= 0x80;
        Sound_call2(0x150, &actor->x);
    }
    if (actor->distance > 0x240000) {
        body->flags &= 0xFF7F;
    }
}

typedef struct {
    u8 pad00[0xA];
    u8 phase;
    u8 step;
    u8 pad0C;
    s8 mirrored;
    u8 pad0E[6];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[2];
    s32 fixedX;
    s32 fixedY;
    s32 fixedZ;
    u8 pad28[0x1C];
    s16 speedX;
    s16 speedY;
    s16 speedZ;
} Actor_8010421C;

typedef struct {
    u8 pad00[0xF];
    s8 waiting;
} Parent_8010421C;

typedef struct {
    Parent_8010421C *parent;
    u16 flags;
    u8 pad06[8];
    s16 timer;
    s16 count;
    s16 pushX;
    s16 pushY;
    s16 pushZ;
} Work_8010421C;

/* Moves the actor along a fixed curve, waits for the others, then sways it once. */
void func_8010421C(void *arg0, void *arg1) {
    Actor_8010421C *actor = arg0;
    Work_8010421C *work = arg1;

    switch (actor->step) {
    case 0:
        work->flags &= 0xFFF7;
        work->timer = work->count = 0;
        actor->speedX = actor->speedY = actor->speedZ = 0;
        actor->step++;
    case 1:
        if (work->timer < 0x40) {
            switch (work->timer) {
            case 0:
                work->pushX = actor->mirrored == 0 ? -1 : 1;
                work->pushY = -1;
                work->pushZ = 2;
                break;
            case 0xC:
                work->pushZ = 0;
                break;
            case 0x10:
                work->pushX = 0;
                work->pushY = 0;
                break;
            case 0x20:
                work->pushY = 1;
                break;
            case 0x30:
                work->pushX = actor->mirrored == 0 ? 1 : -1;
                work->pushY = 0;
                break;
            case 0x34:
                work->pushZ = -2;
                break;
            }
            work->timer++;
        } else {
            work->pushX = 0;
            work->pushY = 0;
            work->pushZ = 0;
            work->parent->waiting--;
            actor->step++;
        }
        break;
    case 2:
        if (work->parent->waiting <= 0) {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 3:
        if (work->timer < 0x28) {
            switch (work->timer) {
            case 0:
                work->pushY = actor->mirrored == 0 ? 1 : -1;
                break;
            case 8:
                work->pushY = 0;
                break;
            case 0x20:
                work->pushY = actor->mirrored == 0 ? -1 : 1;
                break;
            }
            work->timer++;
        } else {
            work->pushY = 0;
            actor->step++;
        }
        break;
    case 4:
        actor->phase++;
        actor->step = 0;
        break;
    }
    actor->speedX += work->pushX;
    actor->speedY += work->pushY;
    actor->speedZ += work->pushZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

#include "stage_sway_80104498.h"

/* Moves a swaying part: plays its timed push and return, adds up speed and place, and sounds when the player comes near. */
void func_80104498(SwayActor_80104498 *actor, SwayBody_80104498 *body) {
    extern M2C_UNK Sound_call2(M2C_UNK, void *);
    extern void func_80104BBC();
    extern void func_80104D78();

    switch (actor->step) {
    case 0:
        body->frame = 0;
        body->accelX = 0;
        body->accelY = 0;
        body->accelZ = 0;
        if (actor->x < 0) {
            body->homeX = 0x300;
            body->homeY = actor->y - 0x200;
        } else {
            body->homeX = -0x300;
            body->homeY = actor->y + 0x200;
        }
        body->homeZ = actor->z;
        body->mirrored = body->kind & 1;
        actor->step++;
    case 1:
        if (body->mirrored == 0) {
            func_80104BBC(actor, body);
        } else {
            func_80104D78(actor, body);
        }
        break;
    case 2:
        if (body->frame < 0x50) {
            switch (body->frame) {
            case 0:
                if (actor->x < 0) {
                    body->accelX = 1;
                    body->accelY = 0;
                    body->homeX = 0x300;
                    body->homeY = actor->y - 0x200;
                } else {
                    body->accelX = -1;
                    body->accelY = 0;
                    body->homeX = -0x300;
                    body->homeY = actor->y + 0x200;
                }
                body->homeZ = actor->z;
                break;
            case 8:
                body->flags |= 8;
                break;
            case 0x20:
                body->accelX = 0;
                if (actor->x < 0) {
                    body->accelY = -1;
                } else {
                    body->accelY = 1;
                }
                break;
            case 0x30:
                if (actor->x < 0) {
                    body->accelX = 1;
                    body->accelY = 0;
                } else {
                    body->accelX = -1;
                    body->accelY = 0;
                }
                break;
            case 0x40:
                if (actor->x < 0) {
                    body->accelY = -1;
                } else {
                    body->accelY = 1;
                }
                break;
            case 0x48:
                body->flags &= 0xFFF7;
                break;
            }
            body->frame++;
        } else {
            body->accelX = 0;
            body->accelY = 0;
            body->accelZ = 0;
            body->frame = 0;
            body->flags |= 0x40;
            actor->step = 0;
        }
        break;
    }
    actor->speedX += body->accelX;
    actor->speedY += body->accelY;
    actor->speedZ += body->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (body->flags & 0x40) {
        actor->x = body->homeX;
        actor->y = body->homeY;
        actor->z = body->homeZ;
        body->flags &= 0xFFBF;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
    if (actor->distance <= 0x8FFFF && !(body->flags & 0x80)) {
        body->flags |= 0x80;
        Sound_call2(0x150, &actor->x);
    }
    if (actor->distance > 0x240000) {
        body->flags &= 0xFF7F;
    }
}

/* Takes a hit: lowers the actor's health and plays the hit or block sound. */
void func_8010483C(u8 *actor, u8 *body) {
    s32 damage = *(s32 *)(body + 0x28) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(body + 0x28) & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(body + 4) = (*(u16 *)(body + 4) & 0xFFF5) | 0x11;
            }
            Sound_call2(0xA0, actor + 0x14);
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
        *(u16 *)(body + 4) |= 4;
    } else {
        *(u16 *)(body + 4) &= 0xFFFB;
    }
}

void Vec_fixed_to_short();
void func_80104B34();

typedef struct { s32 x, y, z, pad; } Fixed_80104900;

#define actor ((u8 *)arg)
/* Fires one shot from each side of the actor, with a flash at each muzzle and one sound. */
M2C_UNK func_80104900(void *arg, void *unused) {
    s32 fired;
    s32 base[4];
    s16 step[4];
    s32 offset[4];
    u8 *part;

    fired = 0;
    Vec_offset_by_heading(base, *(s16 *)(actor + 0x56), 0x600, 0, 0);
    Vec_fixed_to_short(base, step);
    part = (u8 *)Shot_alloc();
    if (part != NULL) {
        part[0] = 3;
        part[2] = 1;
        part[4] = 0;
        part[0xF] = 0x34;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0xD00, 0x440);
        *(Fixed_80104900 *)(part + 0x1C) = *(Fixed_80104900 *)offset;
        *(s32 *)(part + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(part + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(part + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(part + 0x1C, part + 0x14);
        *(s16 *)(part + 0x44) = *(u16 *)&step[0] << 8;
        *(s16 *)(part + 0x46) = 0;
        *(s16 *)(part + 0x48) = *(u16 *)&step[2] << 8;
        *(s16 *)(part + 0x4A) = 0;
        *(s16 *)(part + 0x50) = 0;
        *(s16 *)(part + 0x4E) = 0;
        *(s16 *)(part + 0x4C) = 0;
        fired = 1;
        func_80104B34(part + 0x14);
    }
    part = (u8 *)Shot_alloc();
    if (part != NULL) {
        part[0] = 3;
        part[2] = 1;
        part[4] = 0;
        part[0xF] = 0x34;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0xD00, -0x440);
        *(Fixed_80104900 *)(part + 0x1C) = *(Fixed_80104900 *)offset;
        *(s32 *)(part + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(part + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(part + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(part + 0x1C, part + 0x14);
        *(s16 *)(part + 0x44) = *(u16 *)&step[0] << 8;
        *(s16 *)(part + 0x46) = 0;
        *(s16 *)(part + 0x48) = *(u16 *)&step[2] << 8;
        *(s16 *)(part + 0x4A) = 0;
        *(s16 *)(part + 0x50) = 0;
        *(s16 *)(part + 0x4E) = 0;
        *(s16 *)(part + 0x4C) = 0;
        fired = 1;
        func_80104B34(part + 0x14);
    }
    if (fired) {
        Sound_call2(0xD0, part + 0x14);
    }
}
#undef actor

/* Queues a draw record for one sprite at the given position. */
void func_80104B34(u8 *pos) {
    s32 *record = Sprite_queue_alloc();

    record[1] = 0x2C808080;
    record[2] = *(u16 *)pos | (*(s16 *)(pos + 2) << 16);
    record[4] = *(s16 *)(pos + 4);
    record[7] = 0x5FC0;
    record[3] = 0x3D0840C0;
    record[5] = 0xE40DF;
    record[9] = 0x5FDF;
    record[6] = 0x40;
    record[8] = 8;
}

/* Sets the actor's speed on each axis at fixed times of a 0x8A frame flight and then moves on to its next step. */
void func_80104BBC(u8 *actor, u8 *body) {
    if (*(s16 *)(body + 0xE) < 0x8A) {
        switch (*(s16 *)(body + 0xE)) {
        case 0:
            *(s16 *)(body + 0x12) = 0;
            *(s16 *)(body + 0x14) = 0;
            *(s16 *)(body + 0x16) = -4;
            break;
        case 0x15:
            *(s16 *)(body + 0x16) = 0;
            break;
        case 0x30:
            *(s16 *)(body + 0x16) = 4;
            *(u16 *)(body + 4) |= 8;
            break;
        case 0x5A:
            *(s16 *)(body + 0x16) = 0;
            *(u16 *)(body + 4) &= 0xFFF7;
            *(s16 *)(body + 0x14) = *(s16 *)(actor + 0x14) < 0 ? 1 : -1;
            break;
        case 0x75:
            *(s16 *)(body + 0x16) = -4;
            break;
        case 0x31:
            *(s16 *)(body + 0x12) = *(s16 *)(actor + 0x14) < 0 ? 4 : -4;
            break;
        case 0x49:
            *(s16 *)(body + 0x12) = *(s16 *)(actor + 0x14) > 0 ? -4 : 4;
            break;
        case 0x41:
        case 0x59:
            *(s16 *)(body + 0x12) = 0;
            break;
        case 0x6A:
            *(s16 *)(body + 0x14) = 0;
            break;
        case 0x7A:
            *(s16 *)(body + 0x14) = *(s16 *)(actor + 0x14) < 0 ? -1 : 1;
            break;
        }
        (*(s16 *)(body + 0xE))++;
    } else {
        *(s16 *)(body + 0x12) = 0;
        *(s16 *)(body + 0x14) = 0;
        *(s16 *)(body + 0x16) = 0;
        *(s16 *)(body + 0xE) = 0;
        *(u16 *)(body + 4) |= 0x40;
        actor[0xB]++;
    }
}

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xE - 6];
    s16 frame;
    u8 pad10[2];
    s16 x, y, z;
} Motion_80104D78;

/* Sets the actor's speed at set frames of its flight. Ends the flight after frame 0x89. */
void func_80104D78(u8 *actor, Motion_80104D78 *motion) {
    if (motion->frame < 0x8A) {
        switch (motion->frame) {
        case 0:
            motion->x = 0;
            motion->y = 0;
            motion->z = -3;
            break;
        case 0x20:
            motion->z = 0;
            break;
        case 0x25:
            motion->z = 3;
            motion->flags |= 8;
            break;
        case 0x65:
            motion->z = 0;
            motion->flags &= 0xFFF7;
            break;
        case 0x6A:
            motion->y = 0;
            motion->z = -3;
            break;
        case 0x31:
            motion->x = *(s16 *)(actor + 0x14) < 0 ? 4 : -4;
            break;
        case 0x49:
            motion->x = *(s16 *)(actor + 0x14) > 0 ? -4 : 4;
            break;
        case 0x41:
        case 0x59:
            motion->x = 0;
            break;
        case 0x5A:
            motion->y = *(s16 *)(actor + 0x14) < 0 ? 1 : -1;
            break;
        case 0x7A:
            motion->y = *(s16 *)(actor + 0x14) < 0 ? -1 : 1;
            break;
        }
        motion->frame++;
    } else {
        motion->x = 0;
        motion->y = 0;
        motion->z = 0;
        motion->frame = 0;
        motion->flags |= 0x40;
        actor[0xB]++;
    }
}

extern void (*D_8011B0A8[])(UpdateActor *);

/* Runs the actor's current step, then animates it while its animation is switched on. */
void Actor4F_main(UpdateActor *actor) {
    D_8011B0A8[actor->step](actor);
    if (((s8 *)actor)[0xC] != 0) {
        Obj_anim_step(actor);
    }
}

/* Sets up the actor with three pairs of particles, and shows its next pose at
 * frame 15 of the scene. */
void func_80104F98(u8 *actor) {
    u8 group, i;
    u8 *part;

    if (actor[0xA] == 0) {
        actor[0] |= 2;
        actor[0xC] = 0;
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, 0, 0);
        actor[0xA]++;
        for (group = 0; group < 3; group++) {
            for (i = 0; i < 2; i++) {
                part = Effect_alloc();
                if (part != NULL) {
                    part[0] = 1;
                    part[2] = 0x1A;
                    part[3] = 0;
                    part[0xC] = actor[1];
                    part[0xD] = group + 1;
                }
            }
        }
    }
    if (Scene_cue_time == 0xF) {
        actor[0xC]++;
    }
}

/* Drifts the object along z toward its slot's resting depth, then updates its animation. */
void Actor66_main(UpdateActor *actor) {
    s32 slot;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        actor->flags |= 0x42;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x0C000C00;
        *(s32 *)((u8 *)actor + 0x15C) = 0xC00;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        actor->step = 0;
        actor->routine++;
    }
    slot = *(s8 *)((u8 *)actor + 0xC);
    if (slot < 5) {
        if (actor->pos.z > slot * 0x3B0 + 0x1E00) {
            *(s16 *)((u8 *)actor + 0x48) = -((5 - slot) * 4);
        } else if (*(s16 *)((u8 *)actor + 0x48) < 0) {
            *(s16 *)((u8 *)actor + 0x48) += 8;
            if (*(s16 *)((u8 *)actor + 0x48) > 0) {
                *(s16 *)((u8 *)actor + 0x48) = 0;
            }
        }
    }
    actor->pos.z += *(s16 *)((u8 *)actor + 0x48);
    actor->fixed.z = actor->pos.z << 16;
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void func_8010526C(u8 *actor) {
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
void func_801052F8(void *record) {
    u8 *piece = record;

    piece[0] |= 2;
    piece[8]++;
    ((void (*)(void *))func_8010526C)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_8010532C(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void func_8010534C(u8 *obj) {
    D_8011B0AC[obj[0x8]](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void func_80105388(u8 *work) {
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
                func_8010534C(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void func_80105388(u8 *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(u8 *effect) {
    if (effect[0x3] == 1) {
        func_8010534C(effect);
    } else if (effect[0x8] != 2) {
        func_80105388(effect);
    } else {
        Effect_free(effect);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
M2C_UNK func_80105530(M2C_UNK *position, M2C_UNK type, M2C_UNK variant, M2C_UNK frames, s32 param, s32 flag) {
    s16 count = frames;
    u8 enable = flag;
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
        *(u16 *)(work + 0x1C) = ((u16 *)position)[0];
        *(u16 *)(work + 0x1E) = ((u16 *)position)[1];
        *(u16 *)(work + 0x20) = ((u16 *)position)[2];
        *(s16 *)(work + 0x26) = count;
        if (enable != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < count; i++) {
            func_80105388(work);
        }
    }
    return (M2C_UNK)work;
}

/* Draws the thirty-two falling square particles of the burst and fades them out. */
void Effect12_main(void *arg0) {
    typedef struct { s16 pos[4]; s16 vel[4]; u16 shade; s16 shadeVel; u8 tile; u8 pad15[3]; } Flake_80105638;
    extern Flake_80105638 D_8011B0B8[];
    u8 *actor = arg0;
    u16 xy[4];
    s32 *prim;
    s32 i;
    u32 shade;
    u8 u0;
    s32 u1;
    Flake_80105638 *flake;

    switch (actor[8]) {
    case 0:
        *(s32 *)(actor + 0x28) = 0;
        actor[8]++;
    case 1:
        ++*(s32 *)(actor + 0x28);
        for (i = 0; i < 0x20; i++) {
            flake = &D_8011B0B8[i];
            xy[0] = (u32)(flake->pos[0] + flake->vel[0] * *(s32 *)(actor + 0x28)) >> 4;
            xy[1] = ((u32)(flake->pos[1] + flake->vel[1] * *(s32 *)(actor + 0x28)) >> 4) - 0x1B1C;
            xy[2] = (u32)(flake->pos[2] + flake->vel[2] * *(s32 *)(actor + 0x28)) >> 4;
            xy[3] = (u32)(flake->pos[3] + flake->vel[3] * *(s32 *)(actor + 0x28)) >> 4;
            shade = (u32)(flake->shade + flake->shadeVel * *(s32 *)(actor + 0x28)) >> 4;
            if (shade < 0x80) {
                prim = Sprite_queue_alloc();
                prim[1] = 0x2E808080 - shade * 0x10101;
                prim[2] = xy[0] | ((s16)xy[1] << 16);
                prim[4] = (s16)xy[2];
                u0 = (flake->tile << 5) + 0x20;
                prim[8] = 0;
                u1 = u0 + 0x1F;
                prim[3] = u0 | 0x3D480000;
                prim[5] = u1 | 0x4E0000;
                prim[7] = u0 | 0x1F00;
                prim[9] = u1 | 0x1F00;
                prim[6] = (s16)xy[3];
            }
        }
        break;
    }
}

#include "stage_debris_80105830.h"
// Flies a debris piece along its table path, spinning and scaling it.
void Effect16_main(u8 *actor) {
    extern DebrisPath_80105830 D_8011B3B8[];
    DebrisPath_80105830 *path = &D_8011B3B8[*(s8 *)(actor + 0xC)];
    s16 angle[4];
    s32 scale[4];
    s32 time;
    s16 size;
    void Obj_model_set();

    switch (actor[8]) {
    case 0:
        actor[0] |= 6;
        actor[3] = path->model;
        ((void (*)(u8 *, u8 *))Obj_model_set)(actor, actor + 3);
        *(s32 *)(actor + 0x40) = 0x808080;
        *(u16 *)(actor + 0xE) = 0;
        actor[0xD] = 0;
        actor[8]++;
    case 1:
        time = ++*(u16 *)(actor + 0xE);
        *(s16 *)(actor + 0x38) = (path->pos[0] + path->speed[0] * time) >> 4;
        *(s16 *)(actor + 0x3A) = ((path->pos[1] + path->speed[1] * time) >> 4) - 0x1B1C;
        *(s16 *)(actor + 0x3C) = (path->pos[2] + path->speed[2] * time) >> 4;
        angle[0] = path->angle[0] + ((path->spin[0] * time) << 7);
        angle[1] = path->angle[1] + ((path->spin[1] * time) << 7);
        angle[2] = path->angle[2] + ((path->spin[2] * time) << 7);
        RotMatrixYXZ(angle, actor + 0x18);
        size = (path->pos[3] + path->speed[3] * time) >> 4;
        if (size < 0) {
            size = 0;
        }
        scale[0] = size;
        scale[1] = size;
        scale[2] = size;
        ScaleMatrix(actor + 0x18, scale);
        break;
    }
}

RODATA_FILE(06);
typedef struct {
    u8 *point;
    u8 unk4;
    u8 unk5;
    s16 unk6;
    u8 pad08[8];
} Slot_80105A0C;

typedef struct {
    u8 shape;
    u8 owner;
    u8 count;
    u8 life[9];
    s16 unkC;
    u8 kind;
    u8 pad0F[3];
    s16 unk12;
    s32 color;
    Slot_80105A0C slots[1][8];
} Trail_80105A0C;

/* Spawns a ribbon object of one of four kinds and points its rows at the owner's joint positions. */
s32 func_80105A0C(owner, kind, points)
    u8 *owner;
    s8 kind;
    u8 *points;
{
    extern u8 *Big_actor_alloc();
    extern M2C_UNK Big_actor_free(s32);
    u8 *object = Big_actor_alloc();
    Trail_80105A0C *trail;
    Slot_80105A0C *slot;
    u8 i;
    u8 j;

    if (object == NULL) {
        return 0;
    }
    object[0] = 1;
    object[2] = 3;
    object[4] = 0;
    object[3] = kind;
    *(s32 *)(object + 0xC) = 0;
    *(s32 *)(object + 0x10) = 0;
    object[6] |= 0x20;
    trail = (Trail_80105A0C *)(object + 0x88);
    switch (kind) {
    case 0:
        trail->shape = 0;
        trail->kind = 1;
        trail->color = 0x2E404040;
        trail->count = 9;
        break;
    case 1:
        trail->shape = 3;
        trail->kind = 1;
        trail->color = 0x2E404040;
        trail->count = 9;
        break;
    case 2:
        trail->shape = 4;
        trail->kind = 2;
        trail->color = 0x2E808080;
        trail->count = 9;
        break;
    case 3:
        trail->shape = 5;
        trail->kind = 3;
        trail->color = 0x2E808080;
        trail->count = 9;
        break;
    default:
        Big_actor_free((s32)object);
        return 0;
    }
    trail->unkC = 0x3FF;
    trail->owner = owner[1];
    trail->unk12 = 0;
    if (kind == 0) {
        for (i = 0; i < trail->count; i++) {
            trail->life[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80105A0C *)((u8 *)trail + ((i << 7) + 0x18) + (j << 4));
                switch (i) {
                case 0:
                    slot->point = points + 0x10;
                    break;
                case 3:
                    slot->point = points + 0x70;
                    break;
                case 6:
                    slot->point = points + 0x78;
                    break;
                case 1:
                    slot->point = points;
                    break;
                case 4:
                    slot->point = points + 0x50;
                    break;
                case 7:
                    slot->point = points + 0x60;
                    break;
                case 2:
                    slot->point = points + 8;
                    break;
                case 5:
                    slot->point = points + 0x58;
                    break;
                case 8:
                    slot->point = points + 0x68;
                    break;
                }
                slot->unk4 = 0;
                slot->unk5 = 0;
                slot->unk6 = 0;
            }
        }
    } else {
        for (i = 0; i < trail->count; i++) {
            trail->life[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80105A0C *)((u8 *)trail + ((i << 7) + 0x18) + (j << 4));
                slot->point = points;
                slot->unk4 = 0;
                slot->unk5 = 0;
                slot->unk6 = 0;
            }
            points += 8;
        }
    }
    return (s32)object;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105CF8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s16 *, 0x94) = (s16) (arg1 & 0x3FF);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011B4FC[])();

void Big_actor03_main(u8 *actor) {
    D_8011B4FC[actor[3]](actor, actor + 0x88);
}

void func_80106120(u8 *, s32, s32);

/* Grows each of the nine trail rows that its switch bit turns on, then advances the trail clock. */
void func_80105D40(u8 *actor, u8 *trail) {
    typedef struct { u8 kind, pad1[2]; u8 heat[9]; } Trail_80105D40;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;

    for (i = 0; i < 9; i++) {
        switch ((u8)(i % 3)) {
        case 0:
            on = actor[0xC] & 1;
            trail[0] = 0;
            break;
        case 1:
            on = (actor[0xC] >> 1) & 1;
            trail[0] = 1;
            break;
        case 2:
            on = (actor[0xC] >> 2) & 1;
            trail[0] = 2;
            break;
        }
        if (on) {
            count = ((Trail_80105D40 *)trail)->heat[i] >> 3;
            for (j = 0; j < count; j++) {
                ((void (*)(void *, s32, s32))func_80106120)(trail, i, j);
            }
            if (((Trail_80105D40 *)trail)->heat[i] < 0x40) {
                ((Trail_80105D40 *)trail)->heat[i]++;
            }
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

void func_80106120(u8 *, s32, s32);
typedef struct { u8 pad[3]; u8 length[9]; } W4Trails;

/* Draws and grows each of the nine trails. */
void func_80105EC8(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 9; i++) {
        j = 0;
        if (((W4Trails *)trail)->length[i] >> 3) {
            count = ((W4Trails *)trail)->length[i] >> 3;
            do {
                func_80106120(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4Trails *)trail)->length[i] < 0x40) {
            ((W4Trails *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsB;

/* Draws and grows each of the nine trails. */
void func_80105F90(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 9; i++) {
        j = 0;
        if (((W4TrailsB *)trail)->length[i] >> 3) {
            count = ((W4TrailsB *)trail)->length[i] >> 3;
            do {
                func_80106120(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4TrailsB *)trail)->length[i] < 0x40) {
            ((W4TrailsB *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsC;

/* Draws and grows each of the nine trails. */
void func_80106058(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 7; i++) {
        j = 0;
        if (((W4TrailsC *)trail)->length[i] >> 3) {
            count = ((W4TrailsC *)trail)->length[i] >> 3;
            do {
                func_80106120(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4TrailsC *)trail)->length[i] < 0x40) {
            ((W4TrailsC *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

extern s32 (*D_8011B50C[])();
extern s32 (*D_8011B524[])();

/* Run the movement of one trail piece, and its drawing when its bit is set. */
void func_80106120(u8 *trail, s32 row, s32 column) {
    u8 *piece;
    s32 bit;

    bit = row & 0xFF;
    piece = trail + ((bit << 7) + 0x18) + ((column & 0xFF) << 4);
    D_8011B50C[*(s8 *)trail](trail, piece);
    if ((*(u16 *)(trail + 0xC) >> bit) & 1) {
        D_8011B524[*(s8 *)(trail + 0xE)](piece, *(s32 *)(trail + 0x14));
    }
}

typedef struct { s16 x, y, z; } Origin_801061CC;
typedef struct {
    Origin_801061CC *origin;
    u8 state;
    u8 frame;
    s16 life;
    u16 size;
    s16 x, y, z;
} Spark_801061CC;

/* Runs one spark: starts it at its origin, then lets it grow and drift until its life runs out. */
void func_801061CC(s32 unused, Spark_801061CC *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->frame = 0;
        spark->size = 0x100 - ((r >> 2) & 7);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
    } else {
        spark->frame++;
        spark->life--;
        spark->size += 3;
        if (spark->life >= 0x35) {
            spark->y += 8 + ((r >> 4) & 3);
        }
        spark->z += 0x10 + ((r >> 6) & 7);
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

typedef struct { s16 x, y, z; } Origin_801062CC;
typedef struct {
    Origin_801062CC *origin;
    u8 state, frame;
    s16 life, size;
    s16 x, y, z;
} Spark_801062CC;

/* Moves one spark: starts it at its origin, then drifts it until its time
   runs out. */
void func_801062CC(s32 unused, Spark_801062CC *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->frame = 0;
        spark->size = 0x100 - ((r >> 2) & 7);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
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

typedef struct {
    ActorVector *origin;
    u8 state, frame;
    s16 life, size;
    s16 x, y, z;
} Spark_801063D8;

/* One drifting spark: starts at its origin, then moves right, up and away until its life runs out. */
void func_801063D8(s32 unused, Spark_801063D8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->frame = 0;
        spark->size = 0x100 - ((r >> 2) & 7);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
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

typedef struct {
    s16 *origin;
    u8 state, frame;
    s16 life, size, x, y, z;
} Spark_801064E4;

/* Starts a spark near its origin, or lets it drift up until its life ends. */
void func_801064E4(s32 unused, Spark_801064E4 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x12C - ((r >> 2) & 0x1F);
        spark->frame = 0;
        spark->x = spark->origin[0] + ((r >> 4) & 0xF);
        spark->y = spark->origin[1] - ((r >> 6) & 0x1F);
        spark->z = spark->origin[2] + ((r >> 8) & 0x1F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xA;
        spark->x += (r >> 2) & 7;
        spark->y -= 0xA;
        spark->y -= (r >> 4) & 7;
        spark->z += 0x2A;
        spark->z += (r >> 6) & 0xF;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

#include "stage_puff_80106618.h"
/* Spawns one drifting puff near its origin and moves it until its life runs out. */
void func_80106618(u8 *actor, Puff_80106618 *puff) {
    s32 random = rand();
    u8 state = puff->state;

    if (state == 0) {
        puff->state = state + 1;
        puff->life = 0x40 - (random & 7);
        puff->frame = 0;
        puff->size = 0xC8 - (((s16)random >> 2) & 0x1F);
        puff->x = puff->origin[0];
        puff->y = puff->origin[1] - (((s16)random >> 6) & 0x1F);
        puff->z = puff->origin[2] - (((s16)random >> 8) & 0x1F);
    } else if (state == 1) {
        puff->frame += 2;
        puff->life--;
        puff->size += 2;
        puff->y -= 2;
        puff->y -= ((s16)random >> 4) & 7;
        puff->z += 0x18;
        puff->z += ((s16)random >> 6) & 0xF;
        if ((s16)puff->life == 0) {
            if (*(s16 *)(actor + 0x12) >= 0xB5) {
                puff->state = 2;
            } else {
                puff->state = 0;
            }
        }
    }
}

/* Spawns a spark at its origin, then moves it until its life runs out. */
void func_80106760(s32 unused, void *arg1) {
    typedef struct { u16 x, y, z; } Point_80106760;
    typedef struct {
        Point_80106760 *origin;
        u8 state, frame;
        s16 life, size, x, y, z;
    } Spark_80106760;
#define spark ((Spark_80106760 *)arg1)
    u32 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->frame = 0;
        spark->size = 0x50 - ((r >> 2) & 0x1F);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 4;
        spark->y = spark->y - 2 - ((r >> 4) & 7);
        spark->z += 0x18;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}
#undef spark

/* Queues a primitive record built from the actor's settings. */
void func_80106848(u8 *actor, s32 colour) {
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

extern u8 D_8011B534[];
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_801068EC(u8 *part, s32 color) {
    s32 u = D_8011B534[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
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
void func_801069BC(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8011B534[*(s16 *)(record + 6) >> 2];
        prim = Sprite_queue_alloc();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x4e0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_80106AA0(u8 *part, s32 color) {
    s32 u = D_8011B534[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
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

RODATA_FILE(07);
/* Runs a character in a scripted scene: waits for each cue, changes its face, and picks the scene's next line from its pose. */
void Big_actor06_r1_main(UpdateActor *actor) {
    extern u8 Scene_work[];
    extern void func_80106E94();
    extern void func_80106EBC();
    extern void func_80106EE4();
    FaceAnim *face;
    u8 *scene;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    scene = Scene_work;
    face = (FaceAnim *)((u8 *)actor + 0x4E0);
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 4;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        *(s16 *)&face->pad0[2] = 0;
        ((void (*)(void *, void *, s32))func_80106E94)(actor, face, 0);
        ((void (*)(void *, void *, s32))func_80106EBC)(actor, face, 0);
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (scene[9] == 3 && *(s32 *)&scene[0x10] == 0xA) {
            ((void (*)(void *, void *, s32))func_80106EBC)(actor, face, 2);
            actor->routine++;
        }
        break;
    case 2:
        if (scene[9] == 3 && *(s32 *)&scene[0x10] == 0x2D) {
            ((void (*)(void *, void *, s32))func_80106E94)(actor, face, 2);
            ((void (*)(void *, void *, s32))func_80106EBC)(actor, face, 0);
        } else if (scene[9] == 4 && *(s32 *)&scene[0x10] == 1) {
            ((void (*)(void *, void *, s32))func_80106E94)(actor, face, 1);
            ((void (*)(void *, void *, s32))func_80106EBC)(actor, face, 1);
            actor->action = 5;
            actor->routine++;
        }
        break;
    case 3:
        actor->prevAction = 0xFF;
        if (scene[9] == 4 && *(s32 *)&scene[0x10] == 0xA) {
            actor->routine++;
        }
        break;
    case 4:
        if (scene[9] == 5) {
            if (*(s32 *)&scene[0x10] == 1) {
                ((void (*)(void *, void *, s32))func_80106EBC)(actor, face, 3);
            } else if (*(s32 *)&scene[0x10] == 0x1E) {
                ((void (*)(void *, void *, s32))func_80106E94)(actor, face, 3);
            }
        }
        switch (((u8 *)actor)[0xA4]) {
        case 3:
            scene[7] = 1;
            break;
        case 0x11:
            scene[7] = 2;
            break;
        case 0x19:
            scene[7] = 3;
            break;
        case 0x20:
            scene[7] = 4;
            break;
        }
        break;
    }
    ((void (*)(void *, void *))func_80106EE4)(actor, face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)&face->pad0[2]);
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 D_8011B5A4[];

void func_80106E94(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B5A4[index];
}

extern s32 D_8011B5B4[];

void func_80106EBC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B5B4[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80106EE4(u8 *actor, FaceAnim *face) {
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
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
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
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(08);
/* Plays a scene character's part: walks through its poses and changes its face at set frames of the event. */
void Big_actor06_r2_main(u8 *actor) {
    typedef struct { s16 x, y, z, w; } Pos_8010702C;
    typedef struct { s32 x, y, z, w; } Fixed_8010702C;
    void func_801072E0();
    void func_80107308();
    void func_80107330();
    u8 *work = actor + 0x4E0;

    *(Pos_8010702C *)(actor + 0x2C) = *(Pos_8010702C *)(actor + 0x14);
    *(Fixed_8010702C *)(actor + 0x34) = *(Fixed_8010702C *)(actor + 0x1C);
    *(Pos_8010702C *)(actor + 0x5C) = *(Pos_8010702C *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        ((void (*)())Obj_model_set)(actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 6;
        actor[0xAD] = 0xFF;
        *(s16 *)(work + 2) = 0x37;
        *(s16 *)work = 0;
        func_801072E0(actor, work, 0);
        func_80107308(actor, work, 0);
        actor[8]++;
    case 1:
        if (*(s16 *)work == 0x92) {
            actor[8]++;
        }
        break;
    case 2:
        actor[0xAC] = 7;
        *(s16 *)(work + 2) = 0;
        actor[8]++;
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[8]++;
        }
        break;
    case 4:
        actor[0xAC] = 8;
        actor[8]++;
        break;
    case 5:
        break;
    }
    (*(s16 *)work)++;
    switch (Scene_cue_time) {
    case 0x1E:
        func_80107308(actor, work, 1);
        break;
    case 0x37:
        func_80107308(actor, work, 1);
        break;
    case 0x87:
        func_801072E0(actor, work, 1);
        func_80107308(actor, work, 0);
        break;
    case 0x91:
        func_80107308(actor, work, 1);
        break;
    case 0x2D:
    case 0xAF:
        func_80107308(actor, work, 0);
        break;
    }
    func_80107330(actor, work);
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], *(s16 *)(work + 2));
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

extern s32 D_8011B5F8[];

void func_801072E0(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B5F8[index];
}

extern s32 D_8011B600[];

void func_80107308(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B600[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107330(u8 *actor, FaceAnim *face) {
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
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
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
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 D_8011B618[];

/* Start the numbered animation from its first frame. */
void func_80107478(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = D_8011B618[index];
    anim[5] = 0;
}

extern s32 D_8011B63C[];

/* Start the numbered animation from its first frame. */
void func_80107498(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = D_8011B63C[index];
    anim[7] = 0;
}

/* Step the actor's two texture-animation tracks and upload changed cells. */
void func_801074B8(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x4) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x110010, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x5) = M2C_FIELD(track, u8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4) + 1];
            M2C_FIELD(track, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x6) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x130012, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x7) = M2C_FIELD(track, u8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6) + 1];
            M2C_FIELD(track, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x7) = wait1 - 1;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec_8010761C;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_8010761C;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 step;
    u8 pad09[3];
    u8 count;
    u8 options;
    u8 pad0E[6];
    Vec_8010761C pos;
    Fixed_8010761C fixed;
    Vec_8010761C lastPos;
    Fixed_8010761C lastFixed;
    s16 speedX;
    s16 speedY;
    s16 speed;
    u8 pad4A[0xA];
    Vec_8010761C turn;
    Vec_8010761C lastTurn;
    u8 pad64[0x14];
    s32 blend;
    u8 pad7C[0xDC];
    s32 light;
    s32 shade;
    u8 pad160[0x380];
    u8 face[1];
} Actor_8010761C;

typedef struct {
    u8 pad00[9];
    u8 step;
    u8 pad0A[6];
    s32 time;
} Scene_8010761C;

/* Updates the actor of the scene and changes its face at fixed times of step 6. */
void Big_actor06_r3_main(void *arg) {
    extern u8 Scene_work[];
    void Obj_model_set();
    void Obj_anim_set(void *, s32, s32);
    void Obj_model_build_yaw();
    void Obj_pose_unpack();
    Actor_8010761C *actor = arg;
    Scene_8010761C *scene = (Scene_8010761C *)Scene_work;
    u8 *face;

    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastTurn = actor->turn;
    face = actor->face;
    switch (actor->step) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        actor->light = 0x2000200;
        actor->shade = 0x200;
        ((u16 *)&actor->shade)[1] = 0x4210;
        actor->blend = 0;
        actor->speedX = 0;
        actor->speedY = 0;
        actor->speed = 0;
        actor->count = 0;
        actor->options = 0;
        func_80107478(face, 0);
        func_80107498(face, 0);
        Obj_anim_set(actor, 1, 0);
        actor->step++;
        break;
    case 2:
        actor->speed = 0x20;
        actor->step++;
    case 3:
        Obj_move_by_heading(actor, actor->speed, 0, 0);
        ((void (*)(void *))Obj_anim_step)(actor);
        break;
    case 1:
    case 4:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        break;
    }
    if (scene->step == 6) {
        if (scene->time == 0x2D) {
            func_80107478(face, 1);
        } else if (scene->time == 0x35) {
            func_80107478(face, 0);
        } else if (scene->time == 0x41) {
            func_80107498(face, 2);
        } else if (scene->time == 0x96) {
            func_80107498(face, 0);
        } else if (scene->time == 0xA0) {
            func_80107478(face, 1);
        } else if (scene->time == 0xA8) {
            func_80107478(face, 0);
        } else if (scene->time == 0xC8) {
            func_80107478(face, 1);
        } else if (scene->time == 0xD0) {
            func_80107478(face, 0);
        } else if (scene->time == 0xDA) {
            func_80107498(face, 1);
        } else if (scene->time == 0xE6) {
            func_80107498(face, 0);
        }
        ((void (*)(void *, void *))func_801074B8)(actor, face);
    }
}

extern void (*D_8011B648[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void Big_actor06_r5_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011B648[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    func_80107AEC(actor, face);
}

// Starts the actor's next behaviour step: animation, voice channel and counters.
void func_801078F0(u8 *actor) {
    void func_80107AA4();
    void Obj_model_set();

    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    Obj_anim_set(actor, 1, 0);
    ((void (*)(u8 *, u8 *, s32))func_80107AA4)(actor, actor + 0x4E0, 6);
    actor[0xD] = 0;
    actor[9]++;
}

void func_80107AA4();

/* Runs the next step of the cutscene's face channels when the timer reaches each mark. */
void func_80107970(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    switch (*(s32 *)&Scene_cue_time) {
    case 0x1E:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
        ((void (*)(void *, void *, s32))func_80107AA4)(actor, channels, 0);
        break;
    case 0x2D:
        ((void (*)(void *, void *, s32))func_80107AA4)(actor, channels, 1);
        break;
    case 0x5F:
        ((void (*)(void *, void *, s32))func_80107AA4)(actor, channels, 2);
        break;
    case 0x64:
        ((void (*)(void *, void *, s32))func_80107AA4)(actor, channels, 3);
        break;
    case 0x78:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, 0);
        break;
    case 0x8C:
        ((void (*)(void *, void *, s32))func_80107AA4)(actor, channels, 4);
        break;
    case 0xBE:
        ((void (*)(void *, void *, s32))func_80107AA4)(actor, channels, 5);
        break;
    }
}

extern s32 D_8011B700[];
extern s32 D_8011B71C[];

/* Resets both channels and selects their scripts by index. */
void func_80107AA4(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011B700[index];
    channels->secondScript = D_8011B71C[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107AEC(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern u8 Scene_part;
void func_80107EA8(s32 unused, s8 *entry, s32 index);
void func_80107ED0(s32 unused, s8 *entry, s32 index);
void func_80107EF8(u8 *actor, FaceAnim *face);

/* Scene actor: set up once, wait for step 3, then change its face on cue. */
void Big_actor09_r1_main(UpdateActor *actor) {
    s8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (s8 *)actor + 0x4E0;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 1;
        M2C_FIELD(actor, s32 *, 0x78) = 0;
        actor->prevAction = 0xFF;
        *(s16 *)(face + 2) = 0;
        func_80107EA8((s32)actor, face, 0);
        func_80107ED0((s32)actor, face, 0);
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (Scene_part == 3 && Scene_cue_time == 0xA) {
            func_80107EA8((s32)actor, face, 2);
            actor->routine++;
        }
        break;
    case 2:
        switch (Scene_cue_time) {
        case 0x1E:
            func_80107ED0((s32)actor, face, 2);
            break;
        case 0x32:
            func_80107EA8((s32)actor, face, 2);
            break;
        case 0x46:
            func_80107ED0((s32)actor, face, 2);
            break;
        case 0x8C:
            func_80107EA8((s32)actor, face, 2);
        case 0x3C:
            func_80107ED0((s32)actor, face, 1);
            break;
        }
        break;
    }
    func_80107EF8((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)(face + 2));
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 D_8011B774[];

void func_80107EA8(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B774[index];
}

extern s32 D_8011B780[];

void func_80107ED0(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B780[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107EF8(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Updates a talking actor through the ending scene: starts its face lists on the scene's
 * cues and plays its body animation. */
void Big_actor09_r2_main(UpdateActor *actor) {
    extern u8 Scene_work[];
    extern u8 Scene_part;
    extern s32 Scene_cue_time;
    extern void func_8010832C();
    extern void func_80108354();
    extern void func_8010837C();
    FaceAnim *face;
    u8 *scene;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    scene = Scene_work;
    face = (FaceAnim *)((u8 *)actor + 0x4E0);
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        *(s16 *)&face->pad0[2] = 0;
        ((void (*)(void *, void *, s32))func_8010832C)(actor, face, 1);
        ((void (*)(void *, void *, s32))func_80108354)(actor, face, 0);
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (Scene_part == 3) {
            switch (Scene_cue_time) {
            case 0x37:
                ((void (*)(void *, void *, s32))func_8010832C)(actor, face, 3);
                break;
            case 0x41:
                ((void (*)(void *, void *, s32))func_80108354)(actor, face, 2);
                actor->routine++;
                break;
            }
        }
        break;
    case 2:
        if (Scene_part == 3 && Scene_cue_time == 0x73) {
            ((void (*)(void *, void *, s32))func_80108354)(actor, face, 0);
        } else if (scene[9] == 4 && *(s32 *)&scene[0x10] == 1) {
            actor->action = 2;
            ((void (*)(void *, void *, s32))func_8010832C)(actor, face, 1);
            ((void (*)(void *, void *, s32))func_80108354)(actor, face, 1);
            actor->routine++;
        }
        break;
    case 3:
        switch (Scene_cue_time) {
        case 0xA:
        case 0x28:
            ((void (*)(void *, void *, s32))func_80108354)(actor, face, 3);
            break;
        case 0x1E:
        case 0x4B:
            ((void (*)(void *, void *, s32))func_80108354)(actor, face, 1);
            break;
        case 0x5A:
            ((void (*)(void *, void *, s32))func_8010832C)(actor, face, 3);
            break;
        }
        break;
    }
    ((void (*)(void *, void *))func_8010837C)(actor, face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)&face->pad0[2]);
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 D_8011B7F4[];

void func_8010832C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B7F4[index];
}

extern s32 D_8011B804[];

void func_80108354(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B804[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010837C(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 D_8011B820[];

/* Start the numbered animation from its first frame. */
void func_801084C4(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = D_8011B820[index];
    anim[5] = 0;
}

extern s32 D_8011B83C[];

/* Start the numbered animation from its first frame. */
void func_801084E4(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = D_8011B83C[index];
    anim[7] = 0;
}

/* Step the actor's two texture-animation tracks and upload changed cells. */
void func_80108504(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x4) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x10000f, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x5) = M2C_FIELD(track, u8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4) + 1];
            M2C_FIELD(track, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x6) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x120011, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x7) = M2C_FIELD(track, u8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6) + 1];
            M2C_FIELD(track, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x7) = wait1 - 1;
    }
}

extern u8 Scene_work[];

typedef struct { s16 x, y, z, pad; } Vec16_80108668;
typedef struct { s32 x, y, z, pad; } Vec32_80108668;

/* Runs a scene actor: remembers its pose, sets it up, and opens or closes its face on marked frames. */
void Big_actor09_r3_main(u8 *actor) {
    u8 *scene;
    u8 *track;

    *(Vec16_80108668 *)(actor + 0x2C) = *(Vec16_80108668 *)(actor + 0x14);
    *(Vec32_80108668 *)(actor + 0x34) = *(Vec32_80108668 *)(actor + 0x1C);
    *(Vec16_80108668 *)(actor + 0x5C) = *(Vec16_80108668 *)(actor + 0x54);
    scene = Scene_work;
    track = actor + 0x4E0;
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        actor[0xC] = 0;
        actor[0xD] = 0;
        func_801084C4(track, 0);
        func_801084E4(track, 0);
        Obj_anim_set(actor, 3, 0);
        actor[8]++;
        break;
    case 1:
    case 3:
        Obj_anim_step((UpdateActor *)actor);
        break;
    case 2:
        break;
    }
    if (*(s32 *)(scene + 0x10) == 0xA) {
        func_801084E4(track, 1);
    } else if (*(s32 *)(scene + 0x10) == 0x55) {
        func_801084E4(track, 0);
        func_801084C4(track, 1);
    } else if (*(s32 *)(scene + 0x10) == 0x69) {
        func_801084E4(track, 1);
    } else if (*(s32 *)(scene + 0x10) == 0x96) {
        func_801084E4(track, 0);
    } else if (*(s32 *)(scene + 0x10) == 0xA0 || *(s32 *)(scene + 0x10) == 0xAA) {
        func_801084C4(track, 1);
    }
    func_80108504(actor, track);
}

/* Sets the actor up standing still, waits one step, then runs its animation. */
void Big_actor0A_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->forward = 0;
        actor->rise = 0;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        ((u8 *)actor)[0xC] = 0;
        actor->options = 0;
        Obj_anim_set(actor, 1, 0);
        actor->routine++;
        break;
    case 1:
        break;
    case 2:
        Obj_anim_step(actor);
        break;
    }
}

/* Shows the actor and starts its idle animation, then keeps that animation running. */
void Big_actor0A_r1_main(UpdateActor *actor) {
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

extern u8 Scene_work[];
extern void (*Big_actor0B_r1_mode_tbl[])(UpdateActor *, u8 *, u8 *);
/* Updates an actor: saves its pose, runs its routine, its face and its animation. */
void Big_actor0B_r1_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    Big_actor0B_r1_mode_tbl[actor->routine](actor, Scene_work, face);
    func_801091EC((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
}

void func_8010919C();
void func_801091C4();

/* Sets up the actor's light, action and face, then starts its routine. */
void Big_actor0B_r1_init(u8 *actor, s32 unused, s8 *face) {
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAC] = 9;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(face + 0) = 0;
    *(s16 *)(face + 2) = 0;
    func_8010919C(actor, face, 6);
    func_801091C4(actor, face, 9);
    actor[9] = 0;
    actor[8]++;
}

RODATA_FILE(09);
typedef struct {
    u8 flags;
    u8 pad1[9 - 1];
    u8 step;
    u8 padA[0xA4 - 0xA];
    u8 frame;
    u8 padA5[0xA7 - 0xA5];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim, prevAnim;
} Actor_80108BD4;

typedef struct {
    u8 pad0[9];
    u8 cut;
    u8 padA[0x10 - 0xA];
    s32 clock;
} Scene_80108BD4;

typedef struct {
    s16 wait, held;
} Face_80108BD4;

/* Plays one actor's part of the scene: picks its animation per cut and changes its eyes and mouth at scripted frames. */
void Big_actor0B_r1_play(void *arg, void *arg1, void *arg2) {
    Actor_80108BD4 *actor = arg;
    Scene_80108BD4 *scene = arg1;
    Face_80108BD4 *face = arg2;

    switch (actor->step) {
    case 0:
        if (actor->frame == 0xE) {
            actor->prevAnim = 0xFF;
            face->held = 0xE;
            actor->step++;
        }
        break;
    case 1:
        actor->prevAnim = 0xFF;
        if (scene->cut == 0) {
            switch (scene->clock) {
            case 0x14:
                func_801091C4((s32)actor, (s8 *)face, 1);
                break;
            case 0x28:
                func_801091C4((s32)actor, (s8 *)face, 11);
                break;
            case 0x5F:
                func_801091C4((s32)actor, (s8 *)face, 0);
                break;
            case 0x78:
                func_8010919C((s32)actor, (s8 *)face, 1);
                func_801091C4((s32)actor, (s8 *)face, 10);
                break;
            case 0x8C:
                func_801091C4((s32)actor, (s8 *)face, 1);
                break;
            case 0x96:
                func_801091C4((s32)actor, (s8 *)face, 10);
                break;
            case 0xC8:
                func_801091C4((s32)actor, (s8 *)face, 1);
                break;
            case 0xDC:
                func_8010919C((s32)actor, (s8 *)face, 3);
                func_801091C4((s32)actor, (s8 *)face, 2);
                actor->step++;
                break;
            }
        }
        break;
    case 2:
        if (scene->cut == 1 && scene->clock == 1) {
            actor->anim = 0xA;
            face->held = 0;
            func_8010919C((s32)actor, (s8 *)face, 2);
            func_801091C4((s32)actor, (s8 *)face, 6);
            actor->step++;
        }
        break;
    case 3:
        if (actor->seqCode == -1) {
            if (face->wait < 30) {
                face->wait++;
            } else {
                face->wait = 0;
                actor->step++;
            }
        }
        break;
    case 4:
        actor->anim = 0xB;
        face->held = 0;
        func_8010919C((s32)actor, (s8 *)face, 0);
        func_801091C4((s32)actor, (s8 *)face, 11);
        actor->step++;
        break;
    case 5:
        if (scene->cut == 2) {
            switch (scene->clock) {
            case 0xA:
                func_8010919C((s32)actor, (s8 *)face, 8);
                func_801091C4((s32)actor, (s8 *)face, 4);
                break;
            case 0x19:
                func_801091C4((s32)actor, (s8 *)face, 11);
                break;
            case 0x30:
                func_801091C4((s32)actor, (s8 *)face, 4);
                break;
            }
        } else if (scene->cut == 4 && scene->clock == 1) {
            actor->anim = 0xC;
            face->held = 0;
            func_8010919C((s32)actor, (s8 *)face, 2);
            func_801091C4((s32)actor, (s8 *)face, 12);
            actor->step++;
        }
        break;
    case 6:
        actor->prevAnim = 0xFF;
        if (face->wait < 10) {
            face->wait++;
        } else {
            func_8010919C((s32)actor, (s8 *)face, 4);
            face->wait = 0;
            actor->step++;
        }
        break;
    case 7:
        if (scene->cut == 4) {
            switch (scene->clock) {
            case 0x19:
                func_801091C4((s32)actor, (s8 *)face, 1);
                break;
            case 0x37:
                func_801091C4((s32)actor, (s8 *)face, 12);
                break;
            case 0x55:
                func_8010919C((s32)actor, (s8 *)face, 2);
                func_801091C4((s32)actor, (s8 *)face, 5);
                break;
            case 0x7D:
                func_801091C4((s32)actor, (s8 *)face, 12);
                break;
            case 0xC3:
                func_801091C4((s32)actor, (s8 *)face, 1);
                break;
            }
        } else if (scene->cut == 5 && scene->clock == 1) {
            actor->anim = 0xD;
            face->held = 0;
            func_8010919C((s32)actor, (s8 *)face, 5);
            func_801091C4((s32)actor, (s8 *)face, 7);
            actor->step++;
        }
        break;
    case 8:
        if (actor->frame == 0xE) {
            actor->prevAnim = 0xFF;
            face->held = 0xE;
            func_8010919C((s32)actor, (s8 *)face, 7);
            func_801091C4((s32)actor, (s8 *)face, 13);
            actor->step++;
        }
        break;
    case 9:
        actor->prevAnim = 0xFF;
        switch (scene->clock) {
        case 0x32:
            func_8010919C((s32)actor, (s8 *)face, 5);
            func_801091C4((s32)actor, (s8 *)face, 7);
            break;
        case 0x3C:
            func_801091C4((s32)actor, (s8 *)face, 13);
            break;
        case 0x64:
            func_801091C4((s32)actor, (s8 *)face, 7);
            break;
        case 0x78:
            func_8010919C((s32)actor, (s8 *)face, 7);
            func_801091C4((s32)actor, (s8 *)face, 13);
            actor->step++;
            break;
        }
        break;
    case 10:
        if (actor->frame == 0x20) {
            actor->prevAnim = 0xFF;
            face->held = 0x20;
            actor->step++;
        }
        break;
    case 11:
        actor->prevAnim = 0xFF;
        if (scene->clock == 0xAA) {
            func_8010919C((s32)actor, (s8 *)face, 5);
            func_801091C4((s32)actor, (s8 *)face, 7);
        } else if (scene->clock == 0xC8) {
            func_8010919C((s32)actor, (s8 *)face, 7);
            func_801091C4((s32)actor, (s8 *)face, 13);
            actor->step++;
        }
        break;
    case 12:
        if (scene->clock == 0xF3) {
            func_8010919C((s32)actor, (s8 *)face, 5);
            func_801091C4((s32)actor, (s8 *)face, 8);
        }
        break;
    }
}

extern s32 D_8011B954[];

void func_8010919C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B954[index];
}

extern s32 D_8011B978[];

void func_801091C4(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B978[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801091EC(u8 *actor, FaceAnim *face) {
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

RODATA_FILE(10);
/* Plays one person's part in the scene: copies last frame's pose, then changes face and action at set times of the scene clock. */
void Big_actor0B_r2_main(void *arg) {
#define actor ((UpdateActor *)arg)
#define CLOCK_PAGE (clock[9])
#define CLOCK_TIMER (*(s32 *)(clock + 0x10))
#define EYES(index) ((void (*)(void *, void *, s32))func_8010971C)(actor, state, index)
#define MOUTH(index) ((void (*)(void *, void *, s32))func_80109744)(actor, state, index)
    extern u8 Scene_work[];
    void func_8010971C(s32 unused, s8 *entry, s32 index);
    void func_80109744(s32 unused, s8 *entry, s32 index);
    void func_8010976C(u8 *actor_, FaceAnim *face);
    u8 *clock;
    s16 *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    clock = Scene_work;
    actor->prevAction = actor->action;
    state = (s16 *)((u8 *)arg + 0x4E0);
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        *(s32 *)((u8 *)arg + 0x158) = 0x2000200;
        *(s32 *)((u8 *)arg + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)arg + 0x78) = 0;
        actor->prevAction = 0xFF;
        state[1] = 0;
        EYES(5);
        MOUTH(5);
        actor->routine++;
        break;
    case 1:
        if (((u8 *)arg)[0xA4] == 0x1D) {
            EYES(6);
            actor->prevAction = 0xFF;
            state[1] = 0x1D;
            actor->routine++;
        }
        break;
    case 2:
        actor->prevAction = 0xFF;
        if (CLOCK_TIMER == 50) {
            MOUTH(10);
        } else if (CLOCK_TIMER == 90) {
            EYES(0);
            MOUTH(6);
            actor->routine++;
        } else if (CLOCK_TIMER == 160) {
            actor->routine++;
        }
        break;
    case 3:
        switch (CLOCK_PAGE) {
        case 1:
            break;
        case 2:
            if (CLOCK_TIMER == 1) {
                actor->action = 2;
                state[1] = 0;
                MOUTH(0);
                actor->routine++;
            }
            break;
        }
        break;
    case 4:
        switch (CLOCK_TIMER) {
        case 10:
            EYES(7);
            MOUTH(7);
            break;
        case 60:
            EYES(8);
            MOUTH(8);
            break;
        case 130:
            EYES(2);
            MOUTH(2);
            actor->action = 3;
            state[1] = 0;
            actor->routine++;
            break;
        }
        break;
    case 5:
        if (CLOCK_PAGE == 2) {
            if (CLOCK_TIMER == 150) {
                EYES(8);
                MOUTH(8);
            } else if (CLOCK_TIMER == 200) {
                EYES(2);
                MOUTH(2);
            }
        } else if (CLOCK_PAGE == 3) {
            if (CLOCK_TIMER == 1) {
                actor->action = 4;
                state[1] = 0;
                actor->routine++;
            }
        }
        break;
    case 6:
        if (CLOCK_TIMER == 1) {
            EYES(9);
            MOUTH(9);
        } else if (CLOCK_TIMER == 60) {
            EYES(4);
            MOUTH(4);
        }
        break;
    }
    func_8010976C((u8 *)actor, (FaceAnim *)state);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, state[1]);
    } else {
        Obj_anim_step(actor);
    }
#undef actor
#undef CLOCK_PAGE
#undef CLOCK_TIMER
#undef EYES
#undef MOUTH
}

extern s32 D_8011BA68[];

void func_8010971C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011BA68[index];
}

extern s32 D_8011BA90[];

void func_80109744(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011BA90[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010976C(u8 *actor, FaceAnim *face) {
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

extern s32 D_8011BACC[];

/* Start the numbered animation from its first frame. */
void func_801098B4(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = D_8011BACC[index];
    anim[5] = 0;
}

extern s32 D_8011BAEC[];

/* Start the numbered animation from its first frame. */
void func_801098D4(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = D_8011BAEC[index];
    anim[7] = 0;
}

/* Step the actor's two texture-animation tracks and upload changed cells. */
void func_801098F4(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x4) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x110010, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)], 0x2A, 0x40, 6));
            M2C_FIELD(track, s8 *, 0x5) = M2C_FIELD(track, u8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4) + 1];
            M2C_FIELD(track, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x6) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x130012, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)], 0x2A, 0x40, 6));
            M2C_FIELD(track, s8 *, 0x7) = M2C_FIELD(track, u8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6) + 1];
            M2C_FIELD(track, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x7) = wait1 - 1;
    }
}

/* Runs one actor of the cutscene: resets it on the first frame, then plays its mouth and eye tracks at set frames. */
void Big_actor0B_r3_main(UpdateActor *actor) {
    extern u8 Scene_part;
    extern s32 Scene_cue_time;
    u8 *track = (u8 *)actor + 0x4E0;
    u8 *scene = Scene_work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (Scene_part == 2) {
        if (Scene_cue_time == 1) {
            actor->flags |= 2;
            Obj_model_set(actor, 0);
            *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
            *(s32 *)((u8 *)actor + 0x15C) = 0x200;
            actor->x15E = 0x4210;
            *(s32 *)((u8 *)actor + 0x78) = 0;
            actor->forward = 0;
            actor->rise = 0;
            *(s16 *)((u8 *)actor + 0x48) = 0;
            *((u8 *)actor + 0xC) = 0;
            actor->options = 0;
            func_801098B4(track, 0);
            func_801098D4(track, 0);
            Obj_anim_set(actor, 5, 0);
        } else if ((Scene_cue_time >= 0x16 && Scene_cue_time < 0x3E) || Scene_cue_time >= 0x1AF) {
            Obj_anim_step(actor);
        }
        switch (*(s32 *)(scene + 0x10)) {
        case 0x14:
        case 0x69:
        case 0xB4:
        case 0x12C:
        case 0x1AE:
            func_801098D4(track, 1);
            break;
        case 0x4B:
        case 0x10E:
        case 0x1F4:
            func_801098B4(track, 1);
        case 0xA5:
        case 0x17C:
            func_801098D4(track, 0);
            break;
        case 0x19A:
            func_801098B4(track, 1);
            break;
        }
        func_801098F4((u8 *)actor, track);
    }
}

extern void (*D_8011BAF4[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void Big_actor0B_r4_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011BAF4[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    func_8010A3A8(actor, face);
}

/* Sets up the actor's channels and starts the animation for the current scene number. */
void func_80109D18(u8 *actor) {
    extern u8 Scene_shot;
    void func_8010A364();
    u8 *channels;

    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    channels = actor + 0x4E0;
    switch (Scene_shot) {
    case 2:
        Obj_anim_set(actor, 1, 0);
        actor[9] = 1;
        break;
    case 4:
        *(s16 *)(actor + 0x18) = 0xFA;
        Obj_anim_set(actor, 3, 0);
        actor[9] = 3;
        break;
    case 8:
        *(s16 *)(actor + 0x18) = 0xF0;
        Obj_anim_set(actor, 4, 0);
        actor[9] = 4;
        break;
    case 11:
        Obj_anim_set(actor, 7, 0);
        actor[9] = 5;
        actor[0xD]++;
        break;
    }
    func_8010A364(actor, channels, 0);
    actor[0xA] = 0;
    actor[0xD]++;
}

/* Restarts the channel pair, then changes it at set times of the scene. */
void func_80109E5C(void *arg0) {
    void func_8010A364(s32 unused, ChannelPair *channels, s32 index);
    u8 *actor = arg0;
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        actor[0xD] = 0;
        actor[0xA]++;
        func_8010A364((s32)actor, channels, 0);
    }
    switch (Scene_cue_time) {
    case 0x14:
        actor[0xD]++;
        break;
    case 0x23:
        func_8010A364((s32)actor, channels, 1);
        break;
    case 0x122:
        func_8010A364((s32)actor, channels, 2);
        break;
    }
}

/* Runs the current motion step and picks the follow-up by the stage number. */
void func_80109F28(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        func_8010A364((s32)actor, (void *)channels, 3);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x19:
        func_8010A364((s32)actor, (void *)channels, 4);
        break;
    case 0x55:
        func_8010A364((s32)actor, (void *)channels, 5);
        break;
    }
}

// Starts the channel pair once and switches it at frame 0x37 of the scene clock.
void func_80109FD4(u8 *actor) {
    void func_8010A364();
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        ((void (*)(u8 *, u8 *, s32))func_8010A364)(actor, channels, 6);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x37) {
        ((void (*)(u8 *, u8 *, s32))func_8010A364)(actor, channels, 7);
    }
}

void func_8010A364();

/* Changes the face channels and animation when the cutscene timer reaches each mark. */
void func_8010A04C(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    switch (*(s32 *)&Scene_cue_time) {
    case 1:
    case 0x2D:
        ((void (*)(void *, void *, s32))func_8010A364)(actor, channels, 8);
        break;
    case 5:
        ((void (*)(void *, void *, s32))func_8010A364)(actor, channels, 9);
        actor[0xD] = 0;
        break;
    case 0x50:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 5, 0);
        actor[0xD] = 0;
        break;
    case 0x78:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
        ((void (*)(void *, void *, s32))func_8010A364)(actor, channels, 8);
        actor[0xD] = 0;
        break;
    case 0xB4:
        ((void (*)(void *, void *, s32))func_8010A364)(actor, channels, 9);
        actor[0xD]++;
        break;
    }
}

void func_8010A364(s32 unused, ChannelPair *channels, s32 index);

/* Once: start face script 10. */
void func_8010A168(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        func_8010A364((s32)actor, channels, 0xA);
        actor[0xA]++;
    }
}

/* Starts the actor's face and pose changes at set frames of the scene. */
void func_8010A1B4(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    switch (Scene_cue_time) {
    case 0x32:
    case 0xA5:
    case 0x1E0:
        func_8010A364((s32)actor, channels, 0xC);
        break;
    case 0x5A:
        func_8010A364((s32)actor, channels, 0xD);
        break;
    case 0xB9:
        Obj_anim_set(actor, 7, 0);
        actor[0xD] = 0;
        break;
    case 0xC8:
        func_8010A364((s32)actor, channels, 0xE);
        break;
    case 0x104:
        func_8010A364((s32)actor, channels, 0xE);
        break;
    case 0xEB:
    case 0x136:
        func_8010A364((s32)actor, channels, 0xF);
        break;
    case 0x140:
        Obj_anim_set(actor, 8, 0);
        func_8010A364((s32)actor, channels, 0xA);
        actor[0xD] = 0;
        break;
    case 0x168:
        func_8010A364((s32)actor, channels, 0xD);
        break;
    case 1:
    case 0x1AE:
        func_8010A364((s32)actor, channels, 0xB);
        break;
    }
}

extern s32 D_8011BC88[];

/* Restarts both animation channels on the same script. */
void func_8010A364(s32 unused, ChannelPair *channels, s32 index) {
    channels->second.current = -1;
    channels->first.current = -1;
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->firstScript = (void *)D_8011BC88[index];
    channels->secondScript = (void *)D_8011BC88[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010A3A8(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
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
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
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

/* Entry: runs the mode routine. */
void Big_actor0F_main(u8 *obj) {
    Big_actor0F_mode_tbl[obj[0x8]](obj);
}

void func_8005D4D4();
extern u8 **Big_actor_param_tbl;
typedef struct { s32 object, state; } Slot_8010A530;
typedef struct { s16 x, y, z, pad; } Vec16_8010A530;

/* Sets the boss up: colours, health from its table, home position, and its empty shot list. */
void Big_actor0F_init(u8 *actor) {
    extern Slot_8010A530 D_80122AC8[];
    u8 *work;
    u32 i;
    s16 health;
    u8 hp;
    u8 kind;
    u8 **table;

    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0x400;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    work = actor + 0x4E0;
    func_8005D4D4();
    kind = actor[2];
    actor[0xC] = 0;
    table = Big_actor_param_tbl;
    *(s32 *)(actor + 0x78) = 0;
    hp = table[kind][8];
    *(s16 *)(actor + 0xB2) = 0;
    actor[0x74] = 1;
    *(s16 *)(work + 8) = 0;
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(work + 0xC) = 0;
    health = hp * 16;
    *(s16 *)(actor + 0xB0) = health;
    *(s16 *)(actor + 0x6E) = health;
    *(Vec16_8010A530 *)(work + 0x10) = *(Vec16_8010A530 *)(work + 8);
    *(s16 *)work = *(s16 *)(actor + 0x56) + 0x400;
    *(s16 *)(actor + 0x14) = *(s16 *)(work + 8);
    *(s16 *)(actor + 0x18) = *(s16 *)(work + 0xC) - 0xE00;
    *(s16 *)(actor + 0x16) = *(s16 *)(work + 0xA) - 0x800;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    for (i = 0; i < 8; i++) {
        D_80122AC8[i].object = 0;
        D_80122AC8[i].state = 0;
    }
    *(s16 *)(work + 2) = 0x80;
    *(s16 *)(work + 4) = 0x3C;
    *(s16 *)(work + 6) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

extern void (*Big_actor0F_act_tbl[])(UpdateActor *);
void func_8010A7E4(UpdateActor *);
void func_8010A884(u8 *actor);

/* Runs the actor's current step, then its animation and its shared end. */
void Big_actor0F_play(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    func_8010A7E4(actor);
    Big_actor0F_act_tbl[actor->step](actor);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->routine != 2 && actor->step != 3) {
        func_8010A884(actor);
    }
}

typedef struct {
    s32 damage, x4;
} Hit_8010A7E4;
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
void func_8010B68C(void *arg0);

/* Takes the first recorded hit off the actor's life and starts its defeat when none is left. */
void func_8010A7E4(UpdateActor *target) {
    extern Hit_8010A7E4 D_80122AC8[];
    u8 *actor = (u8 *)target;
    s32 i;
    s32 damage;

    if (actor[9] == 3) {
        return;
    }
    i = 0;
    while (1) {
        damage = D_80122AC8[i].damage & 0xFFFFFF;
        if (damage != 0) {
            goto hit;
        }
        i++;
        if (i >= 8) {
            return;
        }
    }
hit:
    *(s16 *)(actor + 0x6E) -= damage;
    Sound_call(0xA0, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x7FFF;
    if (*(s16 *)(actor + 0x6E) <= 0) {
        func_8010B68C(actor);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_8010A884;
typedef struct { s32 state, pad; } Trail_8010A884;
extern s8 D_8011BCF0[];
extern s16 D_8011BCF8[];
extern Vec_8010A884 D_80122A88[];
extern Trail_8010A884 D_80122AC8[];
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Places a shadow under eight of the actor's body parts. */
void func_8010A884(u8 *actor) {
    u32 i;

    for (i = 0; i < 8; i++) {
        D_80122AC8[i].state = 0;
        D_80122A88[i] = *(Vec_8010A884 *)(actor + D_8011BCF0[i] * 8 + 0x180);
        if (i == 0) {
            Hit_sphere_add(&D_80122A88[0], D_8011BCF8[0], 0, 0x8000, actor[1],
                          &D_80122AC8[0].state, 0x04080000, 0, 0);
        } else {
            Hit_sphere_add(&D_80122A88[i], D_8011BCF8[i], 0, 0x8000, actor[1],
                          &D_80122AC8[i].state, 0x04080000, 0, 0x80);
        }
    }
}

#include "stage_orbit_8010a9cc.h"
/* Circles the actor around the centre, firing in bursts and now and then changing attack. */
void Big_actor0F_act0(u8 *actor) {
    void func_8010B58C();
    void func_8010B5DC();
    void func_8010BE04();
    s32 rcos(s16);
    s32 rsin(s16);
    Orbit_8010A9CC *orbit = (Orbit_8010A9CC *)(actor + 0x4E0);

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) - 0xC) & 0xFFF;
    orbit->heading = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
    *(s16 *)(actor + 0x14) = (u32)(rsin(orbit->heading) * 7) >> 3;
    *(s16 *)(actor + 0x16) = orbit->height - 0x800;
    *(s16 *)(actor + 0x18) = (u32)(rcos(orbit->heading) * 7) >> 3;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    if (orbit->delay == 0) {
        if (orbit->shots == 2) {
            orbit->delay = 0xC8;
            orbit->shots = 0;
        } else {
            orbit->delay = 0xF;
            orbit->shots++;
        }
        func_8010BE04(actor);
        Sound_call(0x1A3, 0, 0);
    } else {
        orbit->delay--;
    }
    if (orbit->wait == 0) {
        if ((rand() & 0x3F) == 0) {
            if (rand() & 1) {
                func_8010B5DC(actor);
            } else {
                func_8010B58C(actor);
            }
        }
    } else {
        orbit->wait--;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor0F_act1(u8 *work) {
    D_8011BD08[work[0xa]](work);
}

/* Moves the actor and, when the timer runs out, fires a shot from its position. */
void func_8010AB78(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Vec_8010AB78;
    typedef struct { u8 pad0[2]; s16 timer; s16 count; u8 pad6[0x1A - 6]; Vec_8010AB78 pos; s16 angle; } Work_8010AB78;
    M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
    void Vec_move_by_heading();
    u8 *actor = arg0;
    Work_8010AB78 *work = (Work_8010AB78 *)(actor + 0x4E0);
    s32 fixed[4];

    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (work->timer == 0) {
        actor[0xAC] = 1;
        work->pos = *(Vec_8010AB78 *)(actor + 0x14);
        work->angle = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
        fixed[0] = work->pos.x << 16;
        fixed[1] = work->pos.y << 16;
        fixed[2] = work->pos.z << 16;
        Vec_move_by_heading(&work->pos, fixed, work->angle, 0x7000, 0, 0);
        work->timer = 0x40;
        work->count = 0;
        work->angle = (work->angle + 0x800) & 0xFFF;
        actor[0xA]++;
    } else {
        work->timer--;
    }
}

#include "stage_vectors_8010ac6c.h"
// Moves the actor along its circling path, switching its pose as the timer runs out.
void func_8010AC6C(u8 *actor) {
    extern M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
    void Vec_move_by_heading();
    u8 *work = actor + 0x4E0;
    Pos_8010AC6C pos;
    Fixed_8010AC6C fixed;

    if (actor[0xAC] == 1 && *(s8 *)(actor + 0xA7) != 0) {
        actor[0xAC] = 3;
    }
    if (*(s16 *)(work + 2) == 0x14) {
        actor[0xAC] = 2;
    }
    if (actor[0xAC] == 2 && *(s8 *)(actor + 0xA7) != 0) {
        actor[0xAC] = 0;
    }
    if (*(s16 *)(work + 2) == 0) {
        actor[0xAC] = 0;
        Sound_call(0x1A4, 0, 0);
        *(s16 *)(work + 2) = 0x58;
        *(s16 *)(work + 4) = 0;
        actor[0xA]++;
    } else {
        pos = *(Pos_8010AC6C *)(work + 0x1A);
        fixed.x = pos.x << 16;
        fixed.y = pos.y << 16;
        fixed.z = pos.z << 16;
        Vec_move_by_heading(&pos, &fixed, *(s16 *)(work + 0x22), 0x7000, 0, 0);
        *(u16 *)(work + 0x22) = (*(u16 *)(work + 0x22) - 0x20) & 0xFFF;
        *(Pos_8010AC6C *)(actor + 0x14) = pos;
        *(Fixed_8010AC6C *)(actor + 0x1C) = fixed;
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) - 0x20) & 0xFFF;
        (*(u16 *)(work + 2))--;
    }
}

s32 Vec_move_by_heading();
void func_8010B968();

/* Moves the actor, and every 0x40 frames fires an effect from its position to one side. */
void func_8010AE0C(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_8010AE0C;
    typedef struct { s32 x, y, z, pad; } LVec_8010AE0C;
    LVec_8010AE0C fixed;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (*(s16 *)(actor + 0x4E2) == 0) {
        actor[0xAC] = 1;
        *(SVec_8010AE0C *)(actor + 0x4FA) = *(SVec_8010AE0C *)(actor + 0x14);
        *(s16 *)(actor + 0x502) = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
        fixed.x = *(s16 *)(actor + 0x4FA) << 16;
        fixed.y = *(s16 *)(actor + 0x4FC) << 16;
        fixed.z = *(s16 *)(actor + 0x4FE) << 16;
        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(actor + 0x4FA, &fixed, *(s16 *)(actor + 0x502), 0x7000, 0, 0);
        *(s16 *)(actor + 0x4E2) = 0x40;
        *(s16 *)(actor + 0x502) = (*(u16 *)(actor + 0x502) + 0x800) & 0xFFF;
        actor[0xA]++;
    } else {
        ((void (*)(void *))func_8010B968)(actor);
        (*(u16 *)(actor + 0x4E2))--;
    }
}

typedef struct {
    s16 x0;
    s16 timer;
    u8 pad04[0x1A - 4];
    s16 center[4];
    s16 angle;
} Circle_8010AF08;

/* Move round a circle for a set time, picking the animation as it goes. */
void func_8010AF08(UpdateActor *actor) {
    ActorVector pos;
    ActorFixed fixed;
    Circle_8010AF08 *circle = (Circle_8010AF08 *)((u8 *)actor + 0x4E0);

    if (actor->action == 1 && actor->seqCode != 0) {
        actor->action = 3;
    }
    if (circle->timer == 0x14) {
        actor->action = 2;
    }
    if (actor->action == 2 && actor->seqCode != 0) {
        actor->action = 0;
    }
    if (circle->timer == 0) {
        actor->action = 0;
        circle->timer = 0x18;
        actor->padA[0]++;
        return;
    }
    pos = *(ActorVector *)circle->center;
    fixed.x = pos.x << 16;
    fixed.y = pos.y << 16;
    fixed.z = pos.z << 16;
    Vec_move_by_heading(&pos, &fixed, circle->angle, 0x7000, 0, 0);
    circle->angle = (circle->angle - 0x20) & 0xFFF;
    actor->pos = pos;
    actor->fixed = fixed;
    actor->rot.y = (actor->rot.y - 0x20) & 0xFFF;
    circle->timer--;
}

M2C_UNK func_8010B520();

/* Moves the actor by its speed and counts its delay down, then goes on to the next phase. */
void func_8010B094(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (*(s16 *)(actor + 0x4E2) == 0) {
        func_8010B520(actor);
    } else {
        *(s16 *)(actor + 0x4E2) -= 1;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor0F_act2(u8 *work) {
    D_8011BD1C[work[0xa]](work);
}

/* Moves the actor by its speed and starts action 4 when its animation ends. */
void func_8010B130(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (((s8 *)actor)[0xA7] != 0) {
        actor[0xAC] = 4;
        *(s16 *)(actor + 0x4E2) = 0x22;
        actor[0xA]++;
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B190(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 7;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    Obj_move_by_heading(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    if (M2C_FIELD(arg0, s16 *, 0x4E2) >= 3) {
        M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) - 0x20) & 0xFFF);
    }
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B224(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x400;
        M2C_FIELD(arg0, s16 *, 0x46) = 0x900;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E2) = 0x20;
        Sound_call(0x1A7, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B290(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s16 *, 0x4E2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x4E4) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    Obj_move_by_heading(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

extern u8 D_8011BD38[];

/* Hovers up and down by the wave table until the timer runs out, then starts the leap. */
void func_8010B300(u8 *actor) {
    s16 timer = *(s16 *)(actor + 0x4E2);

    if (timer == 0) {
        *(s16 *)(actor + 0x44) = 0x500;
        *(s16 *)(actor + 0x46) = 0x180;
        *(s16 *)(actor + 0x4E2) = 0x40;
        Sound_call(0x1A8, 0, 0);
        actor[0xA]++;
    } else {
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) += (s8)D_8011BD38[timer & 0xF]) << 16;
        func_8010BC00(actor);
        (*(s16 *)(actor + 0x4E2))--;
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B3B4(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 8;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    Obj_move_by_heading(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

M2C_UNK func_8010B520();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B420(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) - 0x20) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        func_8010B520();
    }
}

M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK func_8005D4E8();
M2C_UNK func_8010B7A4();
extern u8 Sound_fade_bits;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor0F_act3(void *arg0) {
    s16 temp_v0;
    void *temp_s1;

    func_8010B7A4();
    temp_s1 = arg0 + 0x4E0;
    if ((M2C_FIELD(arg0, u8 *, 0xA) == 0) && (Sound_fade_bits == 0)) {
        Sound_fade_request(0x10);
        func_8005D4E8();
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    temp_v0 = M2C_FIELD(temp_s1, s16 *, 2);
    if (temp_v0 == 0) {
        if ((M2C_FIELD(arg0, u8 *, 0xA) != 0) && (Sound_fade_bits == 0)) {
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            M2C_FIELD(arg0, s8 *, 8) = 2;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
    } else {
        M2C_FIELD(temp_s1, s16 *, 2) = (s16) (temp_v0 - 1);
    }
}

/* Puts the actor back at its home position and angle and restarts its
 * routine. */
M2C_UNK func_8010B520(UpdateActor *actor) {
    actor->pos = *(ActorVector *)((u8 *)actor + 0x4F0);
    actor->rot.y = *(s16 *)((u8 *)actor + 0x4F8);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    *(s16 *)((u8 *)actor + 0x4E2) = 0x80;
    *(s16 *)((u8 *)actor + 0x4E4) = 0x1E;
    *(s16 *)((u8 *)actor + 0x4E6) = 0;
    actor->step = 0;
    actor->padA[0] = 0;
}

#include "stage_home_8010b58c.h"
/* Remembers where the actor is and starts its dive attack. */
void func_8010B58C(u8 *actor) {
    *(Vec_8010B58C *)(actor + 0x4F0) = *(Vec_8010B58C *)(actor + 0x14);
    *(s16 *)(actor + 0x4E2) = 0x40;
    *(s16 *)(actor + 0x44) = 0x600;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[9] = 1;
    actor[0xA] = 0;
    *(u16 *)(actor + 0x4F8) = *(u16 *)(actor + 0x56);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
s32 rcos(s16);
s32 rsin(s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B5DC(void *arg0) {
    s16 temp_a0;
    s16 temp_v0;

    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    temp_a0 = (temp_v0 - 0x400) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x4F8) = temp_v0;
    M2C_FIELD(arg0, s16 *, 0x4E0) = temp_a0;
    M2C_FIELD(arg0, s16 *, 0x4F0) = (s16) ((u32) (rsin(temp_a0) * 7) >> 3);
    M2C_FIELD(arg0, s16 *, 0x4F2) = (s16) (M2C_FIELD(arg0, u16 *, 0x4EA) - 0x800);
    M2C_FIELD(arg0, s16 *, 0x4F4) = (s16) ((u32) (rcos(M2C_FIELD(arg0, s16 *, 0x4E0)) * 7) >> 3);
    M2C_FIELD(arg0, s8 *, 0xAC) = 5;
    Sound_call(0x1A6, 0, 0);
    M2C_FIELD(arg0, s16 *, 0x46) = -0x600;
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

/* Starts the attack and launches four debris pieces from the model's joints. */
void func_8010B68C(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Vec_8010B68C;
    typedef struct { u8 joint, drop; } Piece_8010B68C;
    typedef struct { s16 pad0, timer, count; u8 pad6[0x24 - 6]; s32 handle[4]; } Work_8010B68C;
    extern Piece_8010B68C D_8011BCC8[];
    u8 *actor = arg0;
    M2C_UNK Sound_voice_off(M2C_UNK);
    Work_8010B68C *work = (Work_8010B68C *)(actor + 0x4E0);
    Vec_8010B68C pos;
    u32 i;

    Obj_anim_set(actor, 9, 0);
    work->timer = 0x96;
    *(s16 *)(actor + 0x44) = 0x280;
    work->count = 0;
    *(s16 *)(actor + 0x46) = 1;
    Sound_voice_off(0x11);
    Sound_voice_off(0x13);
    for (i = 0; i < 4; i++) {
        pos = *(Vec_8010B68C *)(actor + D_8011BCC8[i].joint * 8 + 0x180);
        pos.y -= D_8011BCC8[i].drop;
        work->handle[i] = ((s32 (*)(void *, s32, s32, s32, s32))func_80105530)(&pos, 0x80, 1, 0x10, -8);
    }
    actor[9] = 3;
    actor[0xA] = 0;
}

#include "stage_emitter_8010b7a4.h"
// Spawns sparks at random joints now and then and pins four effects to the body.
M2C_UNK func_8010B7A4(actor)
    u8 *actor;
{
    extern Anchor_8010B7A4 D_8011BCC8[];
    extern u8 D_8011BD48[];
    extern u8 D_8011BD50[];
    u8 *channels = actor + 0x4E0;
    Pos_8010B7A4 pos;
    u32 i;
    u8 joint;
    u8 *spark;
    u8 *Effect_alloc();

    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (*(s16 *)(actor + 0x4E4) == 0) {
        *(s16 *)(actor + 0x4E4) = (s8)D_8011BD48[rand() & 7];
        for (i = 0; i < 3; i++) {
            joint = D_8011BD50[rand() & 0xF];
            spark = Effect_alloc();
            if (spark != 0) {
                spark[0] = 5;
                spark[2] = 0x80;
                spark[3] = 2;
                *(Pos_8010B7A4 *)(spark + 0x38) = *(Pos_8010B7A4 *)(actor + joint * 8 + 0x180);
                spark[0xD] = 2;
            }
        }
    } else {
        (*(s16 *)(actor + 0x4E4))--;
    }
    for (i = 0; i < 4; i++) {
        pos = *(Pos_8010B7A4 *)(actor + D_8011BCC8[i].joint * 8 + 0x180);
        pos.y -= D_8011BCC8[i].drop;
        *(s16 *)(*(u8 **)(channels + i * 4 + 0x24) + 0x1C) = pos.x;
        *(s16 *)(*(u8 **)(channels + i * 4 + 0x24) + 0x1E) = pos.y;
        *(s16 *)(*(u8 **)(channels + i * 4 + 0x24) + 0x20) = pos.z;
    }
}

void func_8010BA40();

/* Every third frame while the gauge is low enough, spawns two effects at a level set by the gauge. */
void func_8010B968(u8 *actor) {
    s32 level;

    if (*(u32 *)(actor + 0x80) <= 0xF42400) {
        if (*(s16 *)(actor + 0x4E4) == 0) {
            *(s16 *)(actor + 0x4E4) = 2;
            level = *(u32 *)(actor + 0x80) <= 0x53EC60;
            if (*(u32 *)(actor + 0x80) <= 0x557300) {
                level = 2;
            }
            if (*(u32 *)(actor + 0x80) <= 0x225510) {
                level = 3;
            }
            ((void (*)(void *, s32, s32))func_8010BA40)(actor, 0, level);
            ((void (*)(void *, s32, s32))func_8010BA40)(actor, 1, level);
            ((void (*)(s32, s32, s32))Sound_call)(0x1A5, 0, 0);
        } else {
            (*(s16 *)(actor + 0x4E4))--;
        }
    }
}

typedef struct {
    s16 side, forward;
} MuzzleOffset_8010BA40;

typedef struct {
    u8 kind, x1, x2, x3, x4;
    u8 pad05[0xF - 5];
    u8 xF;
    u8 pad10[4];
    ActorVector pos;
    ActorFixed fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ, pad4A;
    s16 pushX, pushY, pushZ;
} Shot_8010BA40;

typedef struct {
    u8 pad00[0x56];
    s16 angle;
    u8 pad58[0x180 - 0x58];
    ActorVector joints[16];
} Thrower_8010BA40;

extern u8 D_8011BD60[];
extern s16 D_8011BD64[];
extern MuzzleOffset_8010BA40 D_8011BD6C[];

/* Throw one piece out of the left or right hand, spread by the table angle. */
void func_8010BA40(Thrower_8010BA40 *actor, s32 side, s32 spread) {
    s32 move[4];
    ActorVector step;
    Shot_8010BA40 *shot;

    if (side == 0) {
        Vec_offset_by_heading(move, (actor->angle - D_8011BD64[spread]) & 0xFFF, 0x400, 0, 0);
    } else {
        Vec_offset_by_heading(move, (actor->angle + D_8011BD64[spread]) & 0xFFF, 0x400, 0, 0);
    }
    Vec_fixed_to_short(move, &step);
    shot = Shot_alloc();
    if (shot != NULL) {
        shot->kind = 3;
        shot->x2 = 1;
        shot->x4 = 0;
        shot->xF = 4;
        shot->pos.x = actor->joints[D_8011BD60[side]].x;
        shot->pos.y = actor->joints[D_8011BD60[side]].y - 8;
        shot->pos.z = actor->joints[D_8011BD60[side]].z;
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
        Vec_move_by_heading(&shot->pos, &shot->fixed, actor->angle, D_8011BD6C[side].side, 0,
                      D_8011BD6C[side].forward);
        shot->speedX = step.x << 8;
        shot->speedY = 0x3000;
        shot->speedZ = step.z << 8;
        shot->pushX = 0;
        shot->pushY = 0;
        shot->pushZ = 0;
    }
}

void func_8010BC84();

/* Every third frame, fires from the next pair of barrels and plays the shot sound. */
void func_8010BC00(u8 *actor) {
    if (*(s16 *)(actor + 0x4E4) == 0) {
        *(s16 *)(actor + 0x4E4) = 2;
        func_8010BC84(actor, *(s16 *)(actor + 0x4E6));
        func_8010BC84(actor, *(s16 *)(actor + 0x4E6) + 4);
        *(s16 *)(actor + 0x4E6) = (*(s16 *)(actor + 0x4E6) + 1) & 3;
        Sound_call(0x1A9, 0, 0);
    } else {
        *(s16 *)(actor + 0x4E4) -= 1;
    }
}

s32 Vec_offset_by_heading();
s32 Shot_alloc();

typedef struct { s16 x, y, z, pad; } Vec_8010BC84;
typedef struct { s32 x, y, z, pad; } Fixed_8010BC84;
typedef struct { s16 forward, up; } Offset_8010BC84;
typedef struct {
    u8 active, x1, kind, x3, x4;
    u8 pad5[0xF - 5];
    u8 xF;
    u8 pad10[0x14 - 0x10];
    Vec_8010BC84 pos;
    Fixed_8010BC84 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Shot_8010BC84;

/* Throws one piece from the actor's hand in a slightly random direction. */
void func_8010BC84(u8 *actor, s32 index) {
    extern Offset_8010BC84 D_8011BD74[];
    extern s16 D_8011BD94[];
    extern s16 D_8011BD9C[];
    extern s16 D_8011BDAC[];
    Fixed_8010BC84 fixed;
    Vec_8010BC84 speed;
    Shot_8010BC84 *shot;

    ((void (*)(void *, s32, s32, s32, s32))Vec_offset_by_heading)(&fixed, (*(s16 *)(actor + 0x56) + D_8011BD9C[rand() & 7]) & 0xFFF, 0x400, 0, 0);
    Vec_fixed_to_short(&fixed, &speed);
    shot = ((Shot_8010BC84 *(*)(void))Shot_alloc)();
    if (shot != NULL) {
        shot->active = 3;
        shot->kind = 1;
        shot->x4 = 0;
        shot->xF = 4;
        shot->pos.x = *(u16 *)(actor + 0x1A8);
        shot->pos.y = *(u16 *)(actor + 0x1AA) - D_8011BD94[index & 3];
        shot->pos.z = *(u16 *)(actor + 0x1AC);
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&shot->pos, &shot->fixed, *(s16 *)(actor + 0x56), D_8011BD74[index].forward, 0, D_8011BD74[index].up);
        shot->speedX = speed.x << 8;
        shot->speedY = D_8011BDAC[rand() & 7];
        shot->speedZ = speed.z << 8;
        shot->accelX = 0;
        shot->accelY = 0;
        shot->accelZ = 0;
    }
}

void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
extern s32 D_800B5558;

/* Spawns one half-size piece above the actor's hit position, turned at random. */
void func_8010BE04(u8 *actor) {
    s32 scale[4];
    s16 rot[4];
    u8 *piece = Shot_alloc();

    if (piece != NULL) {
        piece[0] = 1;
        piece[3] = 6;
        piece[2] = 0;
        *(s32 **)(piece + 0xB8) = &D_800B5558;
        *(s16 *)(piece + 0x14) = *(s16 *)(actor + 0x1D0);
        *(s16 *)(piece + 0x16) = *(s16 *)(actor + 0x1D2) - 0x100;
        *(s16 *)(piece + 0x18) = *(s16 *)(actor + 0x1D4);
        *(s32 *)(piece + 0x1C) = *(s16 *)(piece + 0x14) << 16;
        *(s32 *)(piece + 0x20) = *(s16 *)(piece + 0x16) << 16;
        *(s32 *)(piece + 0x24) = *(s16 *)(piece + 0x18) << 16;
        rot[2] = 0;
        rot[0] = -(rand() & 0x3FF);
        rot[1] = rand() & 0xFFF;
        RotMatrixYXZ(rot, piece + 0x8C);
        scale[0] = scale[1] = scale[2] = 0x200;
        ScaleMatrix(piece + 0x8C, scale);
    }
}

M2C_UNK func_8010B7A4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor0F_mode2(void *arg0) {
    func_8010B7A4();
    Obj_anim_step(arg0);
}

extern void (*Big_actor0F_r1_mode_tbl[])();
void func_8010C30C();

/* Saves the actor's pose, runs its current routine, then advances its
 * animation and its attached parts. */
void Big_actor0F_r1_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Big_actor0F_r1_mode_tbl[actor->routine](actor, Scene_work, (u8 *)actor + 0x440);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s8 *)&actor->options);
    } else {
        Obj_anim_step(actor);
    }
    func_8010C30C(actor, (u8 *)actor + 0x440);
}

/* Sets up the actor and creates its second animation channel. */
void Big_actor0F_r1_init(u8 *actor, s32 unused, s32 *channels) {
    s32 func_80105A0C();

    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    actor[0xAD] = 0xFF;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    *(s16 *)(actor + 0x44) = 0x300;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0xC] = 0;
    actor[0xD] = 0;
    channels[0] = func_80105A0C(actor, 2, channels + 1);
    actor[9] = 0;
    actor[8]++;
}

#define actor ((u8 *)arg0)
#define other ((u8 *)arg1)
/* Follows the linked actor through its attack and releases the held object. */
void Big_actor0F_r1_play(void *arg0, void *arg1, void *arg2) {
    M2C_UNK Big_actor_free(s32);

    switch (actor[9]) {
    case 0:
        if (other[9] == 0 && *(s32 *)(other + 0x10) >= 0x3C) {
            Obj_move_by_heading(actor, 0x100, 0, 0);
            break;
        }
        if (other[9] == 1 && *(s32 *)(other + 0x10) == 1) {
            goto next;
        }
        break;
    case 1:
        Big_actor_free(*(s32 *)arg2);
    next:
        actor[9]++;
        break;
    case 2:
        if (other[9] == 5) {
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}
#undef actor
#undef other

#include "stage_swinger_8010c1c4.h"
// Swing attack step: winds up, tips the actor over and settles its pitch.
void Big_actor0F_r1_mode2(Swinger_8010C1C4 *actor, u8 *work) {
    switch (actor->step) {
    case 0:
        if (actor->timer < 0x20) {
            actor->timer++;
        } else {
            actor->timer = 0;
            actor->step++;
        }
        break;
    case 1:
        if (actor->timer >= 0x11) {
            actor->action = 5;
        }
        if (actor->timer < 0x40) {
            actor->pitch -= 0xC;
            actor->yaw -= 0xC;
            actor->timer++;
        } else {
            actor->step++;
        }
        break;
    case 2:
        actor->action = 4;
        actor->timer = 0;
        actor->flag = 0;
        actor->step++;
        return;
    case 3:
        if (*(s32 *)(work + 0x10) < 0x97) {
            actor->yaw = 0;
        } else {
            *(s16 *)&actor->yaw = -0x400;
        }
        break;
    default:
        return;
    }
    Obj_move_by_heading(actor, actor->pitch, actor->yaw, 0);
}

/* Copies the nine trail points out of the actor. */
void func_8010C30C(u8 *actor, u8 *trail) {
    typedef struct { s16 x, y, z, pad; } SVec_8010C30C;
    typedef struct { u8 pad[0x188]; SVec_8010C30C point[9]; } From_8010C30C;
    typedef struct { u8 pad[4]; SVec_8010C30C point[9]; } To_8010C30C;
    s8 i;

    for (i = 0; i < 9; i++) {
        ((To_8010C30C *)trail)->point[i] = *(SVec_8010C30C *)((i << 3) + actor + 0x188);
    }
}

RODATA_FILE(11);
/* Runs the airship in a scripted scene: waits, hovers up and down, then flies off, and keeps its seven smoke points in place. */
void Big_actor0F_r2_main(UpdateActor *actor) {
    typedef struct { s16 x, y, z, pad; } Vec;
    extern u8 Scene_work[];
    extern Vec D_8011BDC8[];
    extern Vec D_80122B08[];
    extern void ApplyMatrixSV();
    s32 func_80105A0C();
    M2C_UNK Obj_anim_step_pose();
    s32 matrix[8];
    Vec offset;
    s32 i;
    u8 *scene;
    u8 *effect;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    scene = Scene_work;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->forward = 0;
        actor->rise = 0;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        ((u8 *)actor)[0xC] = 0;
        ((u8 *)actor)[0xD] = 0;
        Obj_anim_set(actor, 9, 0);
        actor->routine++;
        effect = ((void *(*)(void *, s32, void *))func_80105A0C)(actor, 3, D_80122B08);
        *(void **)&scene[0xA0] = effect;
        effect[6] |= 0x20;
        break;
    case 1:
        Obj_anim_step(actor);
        break;
    case 2:
        break;
    case 3:
        actor->rot.z = 0x28;
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        actor->routine++;
        break;
    case 4:
        if (*(s32 *)&scene[0x10] & 8) {
            actor->rot.z += 0xA;
        } else {
            actor->rot.z -= 0xA;
        }
        if (*(s32 *)&scene[0x10] == 0x5A) {
            actor->forward = -0x14;
            actor->rise = 0x40;
            *(s16 *)((u8 *)actor + 0x4E) = 4;
            *(s16 *)((u8 *)actor + 0x48) = -0x140;
            *(s16 *)((u8 *)actor + 0x50) = -4;
            actor->routine++;
        }
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        break;
    case 5:
        *(s16 *)((u8 *)actor + 0x48) += *(s16 *)((u8 *)actor + 0x50);
        actor->rot.z += *(s16 *)((u8 *)actor + 0x48) >> 4;
        actor->pos.x += actor->forward;
        actor->rise += *(s16 *)((u8 *)actor + 0x4E);
        actor->pos.y += actor->rise >> 4;
        actor->pos.z += 0xF;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        break;
    }
    for (i = 0; i < 7; i++) {
        RotMatrixYXZ((u8 *)actor + 0x54, matrix);
        ((void (*)(void *, void *, void *))ApplyMatrixSV)(matrix, &D_8011BDC8[i], &offset);
        D_80122B08[i].x = actor->pos.x + offset.x;
        D_80122B08[i].y = actor->pos.y + offset.y;
        D_80122B08[i].z = actor->pos.z + offset.z;
    }
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011BE00[])();

void Big_actor12_main(u8 *actor) {
    D_8011BE00[actor[3]](actor, actor + 0x3c0);
}

/* Rolling prop: runs towards the camera while far away, then slows to a stop. */
void func_8010C6DC(UpdateActor *actor) {
    s8 row;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        actor->flags |= 0x42;
        Obj_model_set_extra(actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x0C000C00;
        M2C_FIELD(actor, s32 *, 0x15C) = 0xC00;
        actor->x15E = 0x4210;
        M2C_FIELD(actor, s32 *, 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        M2C_FIELD(actor, s16 *, 0x48) = 0;
        actor->step = 0;
        actor->routine++;
    }
    row = actor->padA[2];
    if (row < 5) {
        if (actor->pos.z > row * 0x540 + 0x1E00) {
            M2C_FIELD(actor, s16 *, 0x48) = -((5 - row) * 4);
        } else if (M2C_FIELD(actor, s16 *, 0x48) < 0) {
            M2C_FIELD(actor, s16 *, 0x48) += 8;
            if (M2C_FIELD(actor, s16 *, 0x48) > 0) {
                M2C_FIELD(actor, s16 *, 0x48) = 0;
            }
        }
    }
    actor->pos.z += M2C_FIELD(actor, s16 *, 0x48);
    actor->fixed.z = actor->pos.z << 16;
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

void func_8010EBC0();
extern void (*D_8011BE08[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010C880;
typedef struct { s32 x, y, z, pad; } Vec32_8010C880;

/* Remembers the pose, runs the actor's routine, then starts or advances its action. */
void func_8010C880(u8 *actor, u8 *work) {
    *(Vec16_8010C880 *)(actor + 0x2C) = *(Vec16_8010C880 *)(actor + 0x14);
    *(Vec32_8010C880 *)(actor + 0x34) = *(Vec32_8010C880 *)(actor + 0x1C);
    *(Vec16_8010C880 *)(actor + 0x5C) = *(Vec16_8010C880 *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    *(s16 *)(work + 0x16) = rand();
    func_8010EBC0(actor, work, 0xC, 0x4210);
    D_8011BE08[actor[8]](actor, work);
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    *(s16 *)(work + 0x142) += 1;
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010C994;

typedef struct {
    u8 pad00[8];
    u8 first;
    u8 pose;
    u8 kind0;
    u8 kind1;
    u8 kind2;
    u8 kind3;
} Setup_8010C994;

typedef struct {
    s32 a;
    s32 b;
} Pair_8010C994;

typedef struct {
    u8 pad00[4];
    s32 unk4;
    s32 unk8;
    void *model;
    void *effect;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
    u8 pose;
    u8 unk1F;
    Vec_8010C994 points[16];
    u16 life[12];
    u16 shown[12];
    Pair_8010C994 hits[12];
    u8 colors[12];
    u8 unk13C;
    u8 unk13D;
    u8 unk13E;
    u8 unk13F;
    u8 unk140;
    u8 unk141;
    s16 unk142;
    s32 unk144;
    u8 track[4];
} Work_8010C994;

/* Sets up the boss actor: life of its twelve parts, trail points, models and cleared motion. */
void func_8010C994(void *arg0, void *arg1) {
    extern Vec_8010C994 D_8011BE40[];
    void Sight_probe_init();
    s32 func_80105A0C();
    u8 *actor = arg0;
    Work_8010C994 *work = arg1;
    Setup_8010C994 *setup;
    s16 i;
    Vec_8010C994 *point;

    actor[0] |= 0x42;
    ((void (*)(void *, s32))Obj_model_set_extra)(actor, 0);
    *(s32 *)(actor + 0x158) = 0xC000C00;
    *(s32 *)(actor + 0x15C) = 0xC00;
    setup = ((Setup_8010C994 **)Big_actor_param_tbl)[actor[2]];
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 9:
            work->life[i] = setup->first * 16;
            break;
        case 0:
        case 10:
            work->life[i] = setup->kind0 * 16;
            break;
        case 1:
        case 11:
            work->life[i] = setup->kind1 * 16;
            break;
        case 2:
            work->life[i] = setup->kind2 * 16;
            break;
        default:
            work->life[i] = setup->kind3 * 16;
            break;
        }
        work->shown[i] = work->life[i];
        work->hits[i].b = 0;
        work->hits[i].a = 0;
        work->colors[i] = 0xFF;
    }
    *(s16 *)(actor + 0x6E) = *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) =
        work->shown[9] + work->shown[0] + work->shown[1] + work->shown[2];
    ((void (*)(void *, void *, s32, s32))func_8010EBC0)(actor, work, 12, 0x4210);
    for (i = 0; i < 16; i++) {
        point = &work->points[i];
        point->x = D_8011BE40[i].x + *(u16 *)(actor + 0x14);
        point->y = D_8011BE40[i].y + *(u16 *)(actor + 0x16);
        point->z = D_8011BE40[i].z + *(u16 *)(actor + 0x18);
    }
    work->pose = setup->pose;
    work->model = (void *)func_80105A0C(actor, 0, work->points);
    work->effect = ((void *(*)(void *, s32, void *))func_80101B58)(actor, 1, &work->points[3]);
    work->unk14 = 2;
    work->unk18 = 0;
    work->unk1A = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->unk1F = 0;
    work->unk13C = 0;
    work->unk13D = 0;
    work->unk13E = 0;
    work->unk13F = 0;
    work->unk141 = 0;
    work->unk140 = 0;
    work->unk142 = 0;
    work->unk144 = 0;
    Sight_probe_init(work->track, 0, 0);
    actor[0xAD] = 0xFF;
    actor[0xC] = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

#include "stage_cloud_work_8010cc54.h"

/* Runs the current step of the cloud, then picks the next step from the edge flags when it has ended. */
void func_8010CC54(u8 *actor, CloudWork_8010CC54 *work) {
    extern void (*D_8011BE14[])();
    void func_8010DD10();
    void func_8010E164();
    void func_8010E514();
    void func_8010E660(void *, void *);

    if (work->flags & 2) {
        func_8010DD10(actor, work);
    }
    func_8010E164(actor, work);
    D_8011BE14[actor[9]](actor, work);
    if (work->flags & 1) {
        switch (actor[9]) {
        case 0:
            actor[9] = 9;
            break;
        case 3:
        case 5:
            actor[9] = (work->flags & 0x40) ? 2 : 7;
            break;
        case 1:
        case 6:
            actor[9] = (work->flags & 0x40) ? 4 : 8;
            break;
        case 2:
        case 4:
            actor[9] = (work->flags & 0x40) ? 0xA : 9;
            break;
        case 7:
            if (work->flags & 0x40) {
                actor[9] = 2;
            } else if (work->flags & 0x10) {
                actor[9] = 1;
            } else if (work->flags & 0x20) {
                actor[9] = 2;
            }
            break;
        case 8:
            if (work->flags & 0x40) {
                actor[9] = 4;
            } else if (work->flags & 8) {
                actor[9] = 3;
            } else if (work->flags & 0x20) {
                actor[9] = 4;
            }
            break;
        case 9:
            if (work->flags & 0x40) {
                actor[9] = 0xA;
            } else if (work->flags & 8) {
                actor[9] = 5;
            } else if (work->flags & 0x10) {
                actor[9] = 6;
            }
            break;
        case 10:
            actor[8] = 2;
            actor[9] = 0;
            break;
        }
        actor[0xA] = 0;
        work->flags &= 0xFFC6;
    }
    if (work->flags & 2) {
        func_8010E514(actor, work);
    }
    func_8010E660(actor, work);
    work->phase = (work->phase + 2) & 0x1F;
}

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[0xC - 0xA];
    u8 started;
    u8 padD[0x14 - 0xD];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Flyer_8010CE88;
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    s16 pad16;
    s16 timer;
} Work_8010CE88;

/* Flies the actor along a timed path and puts it back at the start when the
   work flag asks for it. */
void func_8010CE88(Flyer_8010CE88 *actor, Work_8010CE88 *work) {
    switch (actor->step) {
    case 0:
        work->timer = 0;
        actor->accelX = 0;
        actor->accelY = 0;
        actor->accelZ = 0;
        actor->step++;
    case 1:
        if (work->timer < 0x1FC) {
            switch (work->timer) {
            case 0:
                actor->accelX = -1;
                actor->accelY = -1;
                break;
            case 0x10:
                actor->accelX = 0;
                actor->accelY = 0;
                actor->started = 1;
                break;
            case 0x30:
                actor->accelY = 1;
                break;
            case 0x40:
                actor->accelY = 0;
                break;
            case 0x88:
                actor->accelZ = -1;
                break;
            }
            work->timer++;
        } else {
            work->timer = 0;
            actor->accelX = 0;
            actor->accelY = 0;
            actor->accelZ = 0;
            actor->step++;
        }
        break;
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        actor->x = -0x1000;
        actor->y = -0x400;
        actor->z = 0x400;
        work->flags &= 0xFFFB;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x14 - 0xB];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Flyer_8010D04C;
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u8 pad1A[0x140 - 0x1A];
    u8 done;
} FlightWork_8010D04C;

/* Flies the actor along a timed path of accelerations, then puts it at the next start point. */
void func_8010D04C(Flyer_8010D04C *actor, FlightWork_8010D04C *work) {
    switch (actor->phase) {
    case 0:
        work->timer = 0;
        actor->accelX = 0;
        actor->accelY = 0;
        actor->accelZ = 0;
        actor->phase++;
        break;
    case 1:
        if (work->timer < 0xD0) {
            switch (work->timer) {
            case 0:
                actor->accelZ = -1;
                break;
            case 0x10:
                actor->accelZ = 0;
                break;
            case 0xC0:
                actor->accelZ = 1;
                break;
            }
            work->timer++;
        } else {
            work->timer = 0;
            work->flags |= 4;
            actor->accelX = 0;
            actor->accelY = 0;
            actor->accelZ = 0;
        }
        break;
    case 2:
        if (work->timer < 0x1F0) {
            switch (work->timer) {
            case 0:
                actor->accelZ = 1;
                break;
            case 0x10:
                actor->accelZ = 0;
                break;
            case 0x100:
                actor->accelY = 1;
                break;
            case 0x110:
                actor->accelY = 0;
                break;
            case 0x1E0:
                actor->accelY = -1;
                actor->accelZ = -1;
                break;
            }
            work->timer++;
        } else {
            work->timer = 0;
            work->flags |= 5;
            actor->accelX = 0;
            actor->accelY = 0;
            actor->accelZ = 0;
            work->done |= 1;
        }
        break;
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        if (actor->phase == 1) {
            actor->x = 0;
            actor->y = -0x1A00;
            actor->z = -0x600;
            actor->phase++;
        } else {
            actor->x = 0;
            actor->y = -0xC00;
            actor->z = 0x1800;
        }
        work->flags &= 0xFFFB;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

typedef struct {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 side;
    /* 0x0A */ u8 stage;
    /* 0x0B */ u8 pad0B[9];
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ s16 z;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ s32 fixedX;
    /* 0x20 */ s32 fixedY;
    /* 0x24 */ s32 fixedZ;
    /* 0x28 */ u8 pad28[0x1C];
    /* 0x44 */ s16 speedX;
    /* 0x46 */ s16 speedY;
    /* 0x48 */ s16 speedZ;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ s16 pushX;
    /* 0x4E */ s16 pushY;
    /* 0x50 */ s16 pushZ;
} Actor_8010D2CC;

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u16 flags;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ s16 frame;
} Work_8010D2CC;

/* Flies the actor along its timed course, setting its push at set frames, and moves it to the next start point when asked. */
void func_8010D2CC(Actor_8010D2CC *actor, Work_8010D2CC *work) {
    if (actor->stage == 0) {
        work->frame = 0;
        actor->pushX = 0;
        actor->pushY = 0;
        actor->pushZ = 0;
        actor->stage++;
    }
    if (work->frame < 0x2F8) {
        switch (work->frame) {
        case 0:
            actor->pushX = 0;
            actor->pushY = -1;
            break;
        case 0x74:
            actor->pushX = actor->side == 1 ? 1 : -1;
            break;
        case 0x16C:
            actor->pushY = 1;
            break;
        case 0x17C:
            work->flags |= 4;
            break;
        case 0x10:
        case 0x18C:
            actor->pushY = 0;
            break;
        case 0x274:
            actor->pushX = actor->side == 1 ? -1 : 1;
            break;
        case 0x84:
        case 0x284:
            actor->pushX = 0;
            break;
        case 0x2E8:
            actor->pushY = -1;
            break;
        }
        work->frame++;
    } else {
        work->frame = 0;
        work->flags |= 5;
        actor->pushX = 0;
        actor->pushY = 0;
    }
    actor->speedX += actor->pushX;
    actor->speedY += actor->pushY;
    actor->speedZ += actor->pushZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        if (actor->stage == 1) {
            actor->x = 0;
            actor->y = -0x1A00;
            actor->stage++;
        } else {
            actor->x = actor->side == 1 ? 0x1000 : -0x1000;
            actor->y = -0x340;
        }
        work->flags &= 0xFFFB;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

void func_8010E7F8(void *arg0, void *arg1);

typedef struct {
    u8 pad0[9];
    u8 routine, step;
    u8 padB[0x14 - 0xB];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ, pad28;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Flyer_8010D534;

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
} FlyerWork_8010D534;

/* Flies the actor by its speed and acceleration, and puts it back at its start point when asked. */
void func_8010D534(Flyer_8010D534 *actor, FlyerWork_8010D534 *work) {
    if (actor->step == 0) {
        work->timer = 0;
        actor->accelX = 0;
        actor->accelY = 0;
        actor->accelZ = 0;
        actor->step++;
    }
    if (actor->routine == 2 || actor->routine == 4) {
        func_8010E7F8(actor, work);
    } else {
        func_8010E924(actor, work);
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        switch (actor->routine) {
        case 5:
            actor->x = -0x1000;
            actor->y = -0x340;
            actor->z = 0x600;
            break;
        case 6:
            actor->x = 0x1000;
            actor->y = -0x340;
            actor->z = 0x600;
            break;
        case 2:
        case 4:
            actor->x = 0;
            actor->y = -0xC00;
            actor->z = 0x1800;
            break;
        }
        work->flags &= ~4;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u8 pad1A[2];
    s16 baseY;
    u8 pad1E[0x11E];
    u8 countA;
    u8 countB;
    u8 pad13E[2];
    u8 state;
    u8 pad141[3];
    s32 hits;
} Work_8010D6EC;
void func_8010ECD4();
void func_8010EE0C();

/* Hovers the actor on a sine wave and fires its three muzzles in turn at fixed times. */
void func_8010D6EC(u8 *actor, Work_8010D6EC *work) {
    extern s16 Sin64_tbl[];
    s32 muzzle = -1;

    if (actor[0xA] == 0) {
        work->hits = 0;
        if (actor[9] == 7) {
            work->countA++;
        } else {
            work->countB++;
        }
        work->baseY = *(s16 *)(actor + 0x16);
        work->timer = 0;
        if (work->flags & 0x40) {
            work->flags |= 1;
            return;
        }
        actor[0xA]++;
    }
    if (work->timer < 0xC0) {
        switch (work->timer) {
        case 0x14:
        case 0x74:
            muzzle = 0;
            break;
        case 0x28:
        case 0x88:
            muzzle = 1;
            break;
        case 0x3C:
        case 0x9C:
            muzzle = 2;
            break;
        }
        work->timer++;
    } else {
        work->timer = 0;
        func_8010ECD4(actor, work);
    }
    if (muzzle != -1) {
        func_8010EE0C(actor, work, muzzle);
    }
    if (work->timer == 0xC0 && !(work->state & 4) && work->hits != 0) {
        work->state |= 4;
    }
    if ((work->flags & 0x40) && !(work->timer & 0x3F)) {
        work->timer = 0;
        work->flags |= 1;
    }
    *(s16 *)(actor + 0x16) = work->baseY + ((Sin64_tbl[work->timer & 0x3F] * 0x40) >> 12);
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

void func_8010EFC8();

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u8 pad1A[2];
    s16 homeY;
    u8 pad1E[0x13E - 0x1E];
    u8 rounds;
} HoverWork_8010D908;

/* Bobs the actor up and down round its home height, firing one of eight shots
 * every 24 frames, until it is told to stop. */
void func_8010D908(UpdateActor *actor, HoverWork_8010D908 *work) {
    s32 shot = -1;

    if (actor->padA[0] == 0) {
        work->homeY = actor->pos.y;
        work->timer = 0;
        work->rounds++;
        if (work->flags & 0x40) {
            work->flags |= 1;
            return;
        }
        actor->padA[0]++;
    }
    if (work->timer < 0x100) {
        if (work->timer < 0xC0 && work->timer % 24 == 0) {
            shot = (s16)(work->timer / 24);
        }
        work->timer++;
    } else {
        work->timer = 0;
        func_8010ECD4(actor, work);
    }
    if (shot != -1) {
        func_8010EFC8(actor, work, shot);
    }
    if ((work->flags & 0x40) && !(work->timer & 0x3F)) {
        work->timer = 0;
        work->flags |= 1;
    }
    actor->pos.y = work->homeY + ((Sin64_tbl[work->timer & 0x3F] * 0x40) >> 12);
    actor->fixed.y = actor->pos.y << 16;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B;
    s8 flags;
    u8 pad0D[9];
    s16 y;
    u8 pad18[8];
    s32 fixedY;
    u8 pad24[0x2A];
    s16 swayX;
    s16 swayY;
} Actor_8010DA94;

typedef struct {
    u8 pad00[4];
    Actor_8010DA94 *left;
    Actor_8010DA94 *right;
    u8 pad0C[8];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u16 bob;
    u16 height;
    u8 pad1E[0x122];
    u8 options;
} Work_8010DA94;

/* Waits for the two parts of the actor to be hit, lets them go, and bobs all three up and down. */
void func_8010DA94(void *arg0, void *arg1) {
    extern s16 Sin64_tbl[];
    extern u16 D_8011BECA;
    void Shot_free(void *);
    void func_8010EA58(u8 *, u8 *);
    void func_8010F0D8();
    Actor_8010DA94 *actor = arg0;
    Work_8010DA94 *work = arg1;

    switch (actor->step) {
    case 0:
        work->timer = 0;
        work->bob = 0;
        actor->swayX = 0;
        actor->swayY = 0;
        actor->step++;
    case 1:
        func_8010EA58((u8 *)actor, (u8 *)work);
        break;
    case 2:
        work->options |= 0x40;
        ((void (*)(void *, void *))func_8010F0D8)(actor, work);
        actor->step++;
        break;
    case 3:
        if ((work->left != NULL && work->left->flags) || (work->right != NULL && work->right->flags)) {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 4:
        if (work->timer < 0x5A) {
            if (work->timer == 0) {
                if (work->left != NULL) {
                    *(u8 *)&work->left->flags |= 0x80;
                    work->left = NULL;
                }
                if (work->right != NULL) {
                    *(u8 *)&work->right->flags |= 0x80;
                    work->right = NULL;
                }
            }
            work->timer++;
        } else {
            actor->step = 2;
        }
        break;
    }
    if (actor->step >= 2) {
        actor->y = work->height + ((Sin64_tbl[work->bob & 0x3F] * 0x40) >> 12);
        actor->fixedY = actor->y << 16;
        if (work->left != NULL) {
            work->left->y = actor->y + D_8011BECA;
        }
        if (work->right != NULL) {
            work->right->y = actor->y + D_8011BECA;
        }
        work->bob++;
        if ((work->flags & 0x100) && !(work->bob & 0x3F)) {
            if (work->left != NULL) {
                Shot_free(work->left);
            }
            if (work->right != NULL) {
                Shot_free(work->right);
            }
            work->flags |= 1;
        }
    }
}

typedef struct {
    s16 x, y, z, pad;
} Pos_8010DD10;

typedef struct {
    u32 power;
    u32 from;
} Hit_8010DD10;

typedef struct {
    u8 pad0[0xC];
    u8 brokenC, brokenD;
} Gear_8010DD10;

typedef struct {
    u8 pad0[0x6E];
    s16 life;
    u8 pad70[0xB2 - 0x70];
    s16 oldLife;
} Boss_8010DD10;

typedef struct {
    u8 pad0[0xC];
    Gear_8010DD10 *left;
    Gear_8010DD10 *right;
    u16 flags;
    u8 pad16[0x20 - 0x16];
    Pos_8010DD10 pos[16];
    s16 armor[24];
    Hit_8010DD10 hits[12];
    u8 whole[16];
    u8 x140, x141;
} Work_8010DD10;

/* Takes the hits on the twelve parts of a boss: a part that is still whole
   loses armour, and when that is gone the part is marked as broken. Parts 0
   and 10 share one armour, 1 and 11 another, and part 9 only counts while the
   boss is open. Then the boss's life is added up again. */
void func_8010DD10(Boss_8010DD10 *actor, Work_8010DD10 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    Pos_8010DD10 *pos = work->pos;
    s16 i = 0;
    s32 coreHit = 0;
    s32 leftHit = 0;
    s32 rightHit = 0;
    s32 damage;

    do {
        damage = work->hits[i].power & 0xFFFFFF;
        if (damage != 0) {
            pos = &work->pos[i];
            if (work->whole[i] == 0xFF) {
                if (work->hits[i].power & 0x18000000) {
                    switch (i) {
                    case 9:
                        coreHit = damage;
                        break;
                    case 0:
                    case 10:
                        leftHit = damage;
                        break;
                    case 1:
                    case 11:
                        rightHit = damage;
                        break;
                    default:
                        work->armor[i] -= damage;
                        if (work->armor[i] <= 0) {
                            work->armor[i] = 0;
                            work->whole[i] = 0;
                            switch (i) {
                            case 2:
                                work->left->brokenC |= 1;
                                break;
                            case 3:
                                work->right->brokenC |= 1;
                                break;
                            case 4:
                                work->right->brokenC |= 2;
                                break;
                            case 5:
                                work->right->brokenC |= 4;
                                break;
                            case 6:
                                work->right->brokenD |= 1;
                                break;
                            case 7:
                                work->right->brokenD |= 2;
                                break;
                            case 8:
                                work->right->brokenD |= 4;
                                break;
                            }
                        }
                        Sound_call2(0xA0, pos);
                        func_8010EBC0(actor, work, i, 0x7FFF);
                        break;
                    }
                } else {
                    Sound_call2(0x9B, pos);
                }
            } else {
                Sound_call2(0x9B, pos);
            }
        }
        i++;
    } while (i < 12);
    if (leftHit != 0) {
        work->armor[0] -= leftHit;
        if (work->armor[0] <= 0) {
            work->armor[0] = 0;
            work->whole[10] = 0;
            work->whole[0] = 0;
            work->left->brokenC |= 2;
        }
        work->armor[10] = work->armor[0];
        Sound_call2(0xA0, &work->pos[10]);
        func_8010EBC0(actor, work, 0, 0x7FFF);
    }
    if (rightHit != 0) {
        work->armor[1] -= rightHit;
        if (work->armor[1] <= 0) {
            work->armor[1] = 0;
            work->whole[11] = 0;
            work->whole[1] = 0;
            work->left->brokenC |= 4;
        }
        work->armor[11] = work->armor[1];
        Sound_call2(0xA0, &work->pos[11]);
        func_8010EBC0(actor, work, 1, 0x7FFF);
    }
    if (coreHit != 0) {
        if (work->flags & 0x80) {
            work->armor[9] -= coreHit;
            if (work->armor[9] <= 0) {
                work->armor[9] = 0;
                work->whole[9] = 0;
                work->x141 |= 0x70;
                work->flags |= 0x100;
            }
            func_8010EBC0(actor, work, 9, 0x7FFF);
            Sound_call2(0xA0, &work->pos[9]);
        } else {
            Sound_call2(0x9B, pos);
        }
    }
    actor->oldLife = actor->life;
    actor->life = work->armor[9] + work->armor[0] + work->armor[1] + work->armor[2];
    if ((work->x141 & 1) && !(work->x141 & 2) && actor->oldLife != actor->life) {
        work->x140 |= 2;
        work->x141 |= 4;
    }
    if (!(work->flags & 0x40) && work->whole[0] == 1 && work->whole[1] == 1 && work->whole[2] == 1) {
        work->x141 |= 0xF;
        work->flags |= 0x40;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010E164;

typedef struct {
    u8 pad0[0xC];
    s8 leftParts, rightParts;
} Mask_8010E164;

typedef struct {
    u8 pad0[0x10];
    Mask_8010E164 *mask;
    u8 pad14[0x20 - 0x14];
    Vec_8010E164 points[10];
    u8 pad70[0xA0 - 0x70];
    u16 shown[12];
    u16 saved[12];
    u8 padD0[0x130 - 0xD0];
    u8 state[16];
    u8 flags, done;
    u16 mode;
} Work_8010E164;

typedef struct {
    u8 pad0[3];
    s8 hidden;
} Part_8010E164;

typedef struct {
    u8 pad0[0xF8];
    Part_8010E164 parts[11];
} Actor_8010E164;

typedef struct {
    u8 type, x1, kind, step;
    u8 x4;
    u8 pad5[0xD - 5];
    u8 xD, xE;
    u8 padF[0x38 - 0xF];
    Vec_8010E164 pos;
    u8 pad40[0x44 - 0x40];
    Vec_8010E164 *follow;
} Effect_8010E164;

/* Starts one burst effect at each of ten broken parts, then counts the parts back in and shows them again. */
void func_8010E164(void *arg, void *data) {
    M2C_UNK Sound_call2();
    Actor_8010E164 *actor = arg;
    Work_8010E164 *work = data;
    Effect_8010E164 *effect;
    s16 count = 0;
    s16 i;

    for (i = 0; i < 10; i++) {
        if (work->state[i] == 0) {
            effect = (Effect_8010E164 *)Effect_alloc();
            if (effect != 0) {
                effect->type = 1;
                effect->x4 = 0;
                switch (i) {
                case 2:
                    effect->kind = 0x14;
                    effect->step = 1;
                    effect->xE = 0;
                    effect->follow = &work->points[2];
                    break;
                case 0:
                    effect->kind = 0x14;
                    effect->step = 2;
                    effect->xE = 0;
                    effect->follow = &work->points[0];
                    break;
                case 1:
                    effect->kind = 0x14;
                    effect->step = 3;
                    effect->xE = 0;
                    effect->follow = &work->points[1];
                    break;
                case 9:
                    effect->kind = 0x14;
                    effect->step = 4;
                    effect->xE = 0;
                    effect->follow = &work->points[9];
                    break;
                default:
                    effect->type = 5;
                    effect->kind = 0x80;
                    effect->step = 0x41;
                    effect->pos = work->points[i];
                    effect->xD = 1;
                    actor->parts[i + 1].hidden = -1;
                    Sound_call2(0xA1, &work->points[i]);
                    break;
                }
            }
            work->state[i] = 1;
        } else if (work->state[i] == 1) {
            if (i == 2 || i == 0 || i == 1) {
                count++;
            }
        }
    }
    if (count == 3 && !(work->done & 0x10)) {
        work->flags |= 0x10;
    } else if (count == 1 && !(work->done & 8)) {
        work->flags |= 8;
    }
    if (work->mode & 1) {
        i = 3;
        do {
            if (work->state[i] != 0xFF) {
                work->state[i]++;
                if (work->state[i] == 0xFF) {
                    actor->parts[i + 1].hidden = 0;
                    work->shown[i] = work->saved[i];
                    switch (i) {
                    case 3:
                        work->mask->leftParts &= ~1;
                        break;
                    case 4:
                        work->mask->leftParts &= ~2;
                        break;
                    case 5:
                        work->mask->leftParts &= ~4;
                        break;
                    case 6:
                        work->mask->rightParts &= ~1;
                        break;
                    case 7:
                        work->mask->rightParts &= ~2;
                        break;
                    case 8:
                        work->mask->rightParts &= ~4;
                        break;
                    }
                }
            }
            i++;
        } while (i < 9);
    }
}

#include "stage_cloud_8010e514.h"
/* Places the cloud's points around the actor and draws a puff at each of the first twelve. */
void func_8010E514(u8 *actor, Cloud_8010E514 *cloud) {
    extern Offset_8010E514 D_8011BE40[];
    s16 i;

    for (i = 0; i < 16; i++) {
        Point_8010E514 *point = &cloud->points[i];

        point->x = D_8011BE40[i].x + *(u16 *)(actor + 0x14);
        point->y = D_8011BE40[i].y + *(u16 *)(actor + 0x16);
        point->z = D_8011BE40[i].z + *(u16 *)(actor + 0x18);
        if (i < 12) {
            cloud->trails[i].value = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        Hit_sphere_add(&cloud->points[i], D_8011BE40[i].size, 0, 0x8000, actor[1],
                      (s32 *)&cloud->trails[i], 0x04880000, 0, 0x80);
    }
    func_80051B68((UpdateActor *)actor, 1, -1, 0);
}

#define actor ((u8 *)arg0)
#define talk ((u8 *)arg1)
/* Speaks the next line not yet heard out of this character's set. */
void func_8010E660(void *arg0, void *arg1) {
    M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
    extern s32 Moji_flag;
    M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_80053AA4(M2C_UNK);
    extern s8 D_8011BED0[];

    switch (actor[0xB]) {
    case 0:
        if (talk[0x141] == 0x7F) {
            actor[0xB] = 3;
        } else {
            s32 wanted = talk[0x140];

            for (talk[0x13F] = 0; talk[0x13F] < 7; talk[0x13F]++) {
                if (((wanted >> talk[0x13F]) & 1) && !((talk[0x141] >> talk[0x13F]) & 1)) {
                    actor[0xB] = 1;
                    break;
                }
            }
        }
        break;
    case 1:
        if (!(Moji_flag & 0x800000)) {
            MojiTaskExec2(4, D_8011BED0[talk[0x13F]]);
            talk[0x141] |= 1 << talk[0x13F];
            actor[0xB] = 2;
        } else if ((talk[0x141] >> talk[0x13F]) & 1) {
            func_80053AA4(4);
            Cd_xa_control(0, 1, 0);
            actor[0xB] = 0;
        }
        break;
    case 2:
        if (!(Moji_flag & 0x800000)) {
            actor[0xB] = 0;
        }
        break;
    }
}
#undef actor
#undef talk

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E7F8(void *arg0, void *arg1) {
    s16 temp_v1;
    s16 var_a2;
    s16 var_a2_2;

    temp_v1 = M2C_FIELD(arg1, s16 *, 0x18);
    if (temp_v1 < 0x1BC) {
        switch (temp_v1) {                          /* irregular */
        case 0x0:
            M2C_FIELD(arg0, s16 *, 0x50) = 1;
            break;
        case 0xAC:
            var_a2 = -1;
            if (M2C_FIELD(arg0, u8 *, 9) == 2) {
                var_a2 = 1;
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = var_a2;
            break;
        case 0xBC:
            M2C_FIELD(arg0, s16 *, 0x4C) = 0;
            break;
        case 0x120:
            M2C_FIELD(arg0, s16 *, 0x4E) = -1;
            M2C_FIELD(arg0, s16 *, 0x50) = -1;
            break;
        case 0x130:
            M2C_FIELD(arg0, s16 *, 0x4E) = 0;
            /* fallthrough */
        case 0x10:
            M2C_FIELD(arg0, s16 *, 0x50) = 0;
            break;
        case 0x1AC:
            var_a2_2 = 1;
            if (M2C_FIELD(arg0, u8 *, 9) == 2) {
                var_a2_2 = -1;
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = var_a2_2;
            M2C_FIELD(arg0, s16 *, 0x4E) = 1;
            break;
        }
        M2C_FIELD(arg1, s16 *, 0x18) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 0x18) + 1);
        return;
    }
    M2C_FIELD(arg1, s16 *, 0x18) = 0;
    M2C_FIELD(arg1, u16 *, 0x14) = (u16) (M2C_FIELD(arg1, u16 *, 0x14) | 5);
    M2C_FIELD(arg0, s16 *, 0x4C) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s16 *, 0x50) = 0;
}

// Drives the part motion directions from the looping script timer.
void func_8010E924(u8 *actor, u8 *work) {
    s16 turn;

    if (*(s16 *)(work + 0x18) < 0x1BC) {
        switch (*(s16 *)(work + 0x18)) {
        case 0:
            turn = -1;
            if (actor[9] == 6) {
                turn = 1;
            }
            *(s16 *)(actor + 0x4C) = turn;
            *(s16 *)(actor + 0x4E) = 1;
            break;
        case 0x10:
            *(s16 *)(actor + 0x4C) = 0;
            *(s16 *)(actor + 0x4E) = 0;
            break;
        case 0x8C:
            *(s16 *)(actor + 0x4E) = -1;
            *(s16 *)(actor + 0x50) = -1;
            break;
        case 0x9C:
            *(s16 *)(actor + 0x4E) = 0;
            *(s16 *)(actor + 0x50) = 0;
            break;
        case 0x100:
            turn = 1;
            if (actor[9] == 6) {
                turn = -1;
            }
            *(s16 *)(actor + 0x4C) = turn;
            break;
        case 0x110:
            *(s16 *)(actor + 0x4C) = 0;
            break;
        case 0x1AC:
            *(s16 *)(actor + 0x50) = 1;
            break;
        }
        (*(u16 *)(work + 0x18))++;
    } else {
        *(u16 *)(work + 0x18) = 0;
        *(u16 *)(work + 0x14) |= 5;
        *(s16 *)(actor + 0x4C) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x50) = 0;
    }
}

/* Sways the object through its timed pattern, then ends the pattern and integrates the motion. */
void func_8010EA58(u8 *actor, u8 *script) {
    if (*(s16 *)(script + 0x18) < 0xB0) {
        switch (*(s16 *)(script + 0x18)) {
        case 0:
            script[0x140] |= 0x20;
            *(s16 *)(actor + 0x4E) = 1;
            *(s16 *)(actor + 0x50) = 1;
            break;
        case 0x10:
            *(s16 *)(actor + 0x4E) = 0;
        case 0x30:
            *(s16 *)(actor + 0x50) = 0;
            break;
        case 0x20:
            *(s16 *)(actor + 0x50) = -1;
            break;
        case 0xA0:
            *(s16 *)(actor + 0x4E) = -1;
            break;
        }
        (*(u16 *)(script + 0x18))++;
    } else {
        *(u16 *)(script + 0x18) = 0;
        *(u16 *)(script + 0x14) |= 0x84;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x50) = 0;
        actor[0xA]++;
    }
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    *(u16 *)(actor + 0x48) += *(u16 *)(actor + 0x50);
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    if (*(u16 *)(script + 0x14) & 4) {
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x16) = *(s16 *)(script + 0x1C) = -0x200;
        *(s16 *)(actor + 0x18) = 0x1A00;
        *(u16 *)(script + 0x14) &= 0xFFFB;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
}

typedef struct {
    s16 x0, x2, x4, color;
} Part_8010EBC0;

typedef struct {
    u8 pad00[0x6E];
    s16 life;
    u8 pad70[0x180 - 0x70];
    Part_8010EBC0 parts[12];
} Boss_8010EBC0;

typedef struct {
    u8 pad00[0x1F];
    u8 glow;
    u8 pad20[0x9E - 0x20];
    struct { s16 life; } armor[4];
} BossWork_8010EBC0;

/* Colour one part, or all twelve; parts whose armour is gone keep glowing. */
void func_8010EBC0(actor, work, part, color)
    Boss_8010EBC0 *actor;
    BossWork_8010EBC0 *work;
    s16 part;
    s16 color;
{
    s16 i;

    if (part == 12) {
        for (i = 0; i < 12; i++) {
            if (actor->life > 0) {
                switch (i) {
                case 1:
                case 2:
                case 3:
                    if (work->armor[i].life <= 0) {
                        if (work->glow < 0x10) {
                            actor->parts[i].color = work->glow + 0x4210;
                        } else {
                            actor->parts[i].color = 0x422F - work->glow;
                        }
                    } else {
                        actor->parts[i].color = color;
                    }
                    break;
                default:
                    actor->parts[i].color = color;
                    break;
                }
            } else {
                actor->parts[i].color = color;
            }
        }
    } else if (part == 9) {
        for (i = 0; i < 12; i++) {
            actor->parts[i].color = color;
        }
    } else {
        actor->parts[part + 1].color = color;
    }
}

/* Picks the next attack from three weights and a random step, according to the current one. */
void func_8010ECD4(u8 *actor, u8 *work) {
    s32 step = (*(u16 *)(work + 0x16) >> 5) & 7;

    switch (actor[9]) {
    case 7:
        if (work[0x13D] <= work[0x13E]) {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 0x21;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        } else {
            if (step != 0) {
                *(u16 *)(work + 0x14) |= 0x21;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        }
        break;
    case 8:
        if (work[0x13C] <= work[0x13E]) {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 0x21;
            } else {
                *(u16 *)(work + 0x14) |= 9;
            }
        } else {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 9;
            } else {
                *(u16 *)(work + 0x14) |= 0x21;
            }
        }
        break;
    case 9:
        if (work[0x13C] <= work[0x13D]) {
            if (step != 0) {
                *(u16 *)(work + 0x14) |= 9;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        } else {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 9;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        }
        break;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

typedef struct { s16 x, y, z, pad; } Vec_8010EE0C;
typedef struct {
    u8 active, x1, kind, side, x4;
    u8 pad5[0xC - 5];
    u8 row, frame, xE, owner;
    u8 pad10[0x14 - 0x10];
    Vec_8010EE0C pos;
    s32 fixedX, fixedY, fixedZ;
} Shot_8010EE0C;
typedef struct {
    u8 active, x1, kind, x3, x4;
    u8 pad5[0x1C - 5];
    s16 x, y, z;
} Flash_8010EE0C;
typedef struct {
    u8 pad0[0x16];
    s16 timer;
    u8 pad18[0x1E - 0x18];
    u8 owner;
    u8 pad1F;
    Vec_8010EE0C muzzles[(0x130 - 0x20) / 8];
    u8 busy[0x144 - 0x130];
    s32 shots;
} Work_8010EE0C;

/* Fires one shot from a free muzzle, with a flash and a sound. */
void func_8010EE0C(u8 *actor, Work_8010EE0C *work, s32 muzzle) {
    Shot_8010EE0C *shot;
    Flash_8010EE0C *flash;
    Vec_8010EE0C *pos;
    s32 index;

    if (actor[9] == 8) {
        index = muzzle + 3;
    } else {
        index = muzzle + 6;
    }
    if (work->busy[index] == 0xFF) {
        shot = ((Shot_8010EE0C *(*)(void))Shot_alloc)();
        if (shot != NULL) {
            shot->active = 1;
            shot->kind = 7;
            shot->x4 = 0;
            shot->side = work->timer & 1;
            if (actor[9] == 8) {
                shot->row = 0;
            } else {
                shot->row = 1;
            }
            shot->frame = (s16)(work->timer >> 4) % 3;
            shot->xE = 1;
            shot->owner = work->owner;
            shot->pos = work->muzzles[index];
            shot->fixedX = shot->pos.x << 16;
            shot->fixedY = shot->pos.y << 16;
            shot->fixedZ = shot->pos.z << 16;
            flash = (Flash_8010EE0C *)Effect_alloc();
            pos = &shot->pos;
            if (flash != NULL) {
                flash->active = 1;
                flash->kind = 0x14;
                flash->x4 = 0;
                flash->x3 = 0;
                flash->x = pos->x;
                flash->y = pos->y;
                flash->z = pos->z;
            }
            Sound_call2(0x1A2, pos);
            work->shots++;
        }
    }
}

extern u16 D_8011BEC0;
extern u16 D_8011BEC2;
extern u16 D_8011BEC4;

/* Launches shot number `index` from the actor; four shots stand side by side, 0xC8 apart. */
void func_8010EFC8(u8 *actor, u8 *work, s32 index) {
    u8 *shot = Shot_alloc();

    if (shot != NULL) {
        shot[0] = 1;
        shot[2] = 7;
        shot[3] = 2;
        shot[0xC] = index;
        shot[0xD] = (*(u16 *)(work + 0x16) >> 2) & 1;
        shot[0xE] = 1;
        shot[0xF] = work[0x1E];
        *(s32 **)(shot + 0xCC) = &D_800B5558;
        *(s16 *)(shot + 0x14) = *(u16 *)(actor + 0x14) + D_8011BEC0 + (s16)(index % 4) * 0xC8;
        *(s16 *)(shot + 0x16) = *(u16 *)(actor + 0x16) + D_8011BEC2;
        *(s16 *)(shot + 0x18) = *(u16 *)(actor + 0x18) + D_8011BEC4;
        Sound_call2(0x1A1, shot + 0x14);
    }
}

extern ActorVector D_8011BEC8;

/* Spawns the actor's left and right effects and keeps a pointer to each. */
void func_8010F0D8(UpdateActor *actor, UpdateActor **effects) {
    UpdateActor *effect;

    effects[1] = NULL;
    effects[2] = NULL;
    effect = Shot_alloc();
    if (effect != NULL) {
        effects[1] = effect;
        effect->flags = 1;
        effect->kind = 2;
        effect->pad3[1] = 0;
        effect->pad3[0] = 0;
        effect->options = 0;
        effect->pos.x = actor->pos.x - D_8011BEC8.x;
        effect->pos.y = actor->pos.y + D_8011BEC8.y;
        effect->pos.z = actor->pos.z + D_8011BEC8.z;
        effect->fixed.x = effect->pos.x << 16;
        effect->fixed.y = effect->pos.y << 16;
        effect->fixed.z = effect->pos.z << 16;
    }
    effect = Shot_alloc();
    if (effect != NULL) {
        effects[2] = effect;
        effect->flags = 1;
        effect->kind = 2;
        effect->pad3[1] = 0;
        effect->pad3[0] = 0;
        effect->options = 0;
        effect->pos.x = actor->pos.x + D_8011BEC8.x;
        effect->pos.y = actor->pos.y + D_8011BEC8.y;
        effect->pos.z = actor->pos.z + D_8011BEC8.z;
        effect->fixed.x = effect->pos.x << 16;
        effect->fixed.y = effect->pos.y << 16;
        effect->fixed.z = effect->pos.z << 16;
    }
}

/* Keeps the previous transform, sets the actor up once, then slides it in during step one. */
void Big_actor12_r1_main(UpdateActor *actor) {
    u8 *self = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)(self + 0x158) = 0x0C000C00;
        *(s32 *)(self + 0x15C) = 0xC00;
        actor->x15E = 0x4210;
        *(s32 *)(self + 0x78) = 0;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        if (actor->step == 1) {
            actor->pos.z -= 0x18;
            actor->fixed.x = actor->pos.x << 16;
        }
        Obj_anim_step(actor);
    }
}

extern void (*Big_actor12_r2_mode_tbl[])(UpdateActor *, u8 *);
void func_8010F600(UpdateActor *actor, u8 *work);
/* Saves an actor's pose, runs its routine and the follow-up step. */
void Big_actor12_r2_main(UpdateActor *actor) {
    u8 *work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0x400;
    Big_actor12_r2_mode_tbl[actor->routine](actor, work);
    func_8010F600(actor, work);
}

/* Sets up the actor's model and creates its two face animations. */
void Big_actor12_r2_init(void *arg0, void *arg1) {
    M2C_UNK func_80105A0C();
    u8 *actor = arg0;
    u8 *face = arg1;

    actor[0] |= 2;
    Obj_model_set_extra(actor, 0);
    *(s32 *)(actor + 0x158) = 0x0C000C00;
    *(s32 *)(actor + 0x15C) = 0xC00;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xC] = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s32 *)(face + 0) = func_80105A0C(actor, 1, face + 8);
    *(s32 *)(face + 4) = func_80105A0C(actor, 1, face + 0x50);
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

extern u8 Scene_part;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor12_r2_play(UpdateActor *arg0) {
    Obj_anim_step(arg0);
    if (Scene_part == 1) {
        arg0->routine += 1;
    }
}

// Raises the actor during scene steps 1 and 3, and advances its routine at step 4.
void Big_actor12_r2_mode2(u8 *actor) {
    void Obj_anim_step_pose();

    if (Scene_part == 1 || Scene_part == 3) {
        if (*(s8 *)(actor + 0xC) < 0x78) {
            (*(u16 *)(actor + 0x54))++;
            actor[0xC]++;
        }
        *(u16 *)(actor + 0x16) += 8;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    } else if (Scene_part == 4) {
        actor[0xC] = 0;
        actor[8]++;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

M2C_UNK Obj_anim_step_pose();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor12_r2_mode3(void *arg0) {
    Obj_anim_step_pose();
    Obj_model_build_rot(arg0);
}

/* Builds the scaled rotation matrix and places the eighteen points around the actor. */
void func_8010F600(UpdateActor *actor, u8 *work) {
    typedef struct { s16 x, y, z, pad; } SVec_8010F600;
    typedef struct { s32 x, y, z, pad; } LVec_8010F600;
    extern LVec_8010F600 D_801003B0;
    extern SVec_8010F600 D_8011BEE8[];
    void ApplyMatrixSV();
    void RotMatrixYXZ();
    void ScaleMatrix();
    s32 matrix[8];
    LVec_8010F600 scale;
    s8 i;

    scale = D_801003B0;
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    ((void (*)(void *, void *))RotMatrixYXZ)((u8 *)actor + 0x54, matrix);
    ((void (*)(void *, void *))ScaleMatrix)(matrix, &scale);
    for (i = 0; i < 0x12; i++) {
        ApplyMatrixSV(matrix, &D_8011BEE8[i], (SVec_8010F600 *)(work + 8) + i);
        *(u16 *)&(*(SVec_8010F600 *)(work + (i << 3) + 8)).x += *(u16 *)((u8 *)actor + 0x14);
        *(u16 *)&(*(SVec_8010F600 *)(work + (i << 3) + 8)).y += *(u16 *)((u8 *)actor + 0x16);
        *(u16 *)&(*(SVec_8010F600 *)(work + (i << 3) + 8)).z += *(u16 *)((u8 *)actor + 0x18);
    }
}

extern void (*D_8011BF78[])(void *);

/* Runs the current step routine and saves the pose. */
void Big_actor12_r3_main(UpdateActor *actor) {
    D_8011BF78[actor->step](actor);
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

void Obj_model_set_extra(void *, void *);
typedef struct {
    ActorVector place[3];
} Places_8010F7DC;
extern Places_8010F7DC D_801003C0;

/* Set the prop up at the place that belongs to the scene now running. */
void func_8010F7DC(u8 *actor) {
    Places_8010F7DC places = D_801003C0;
    s32 index;
    ActorVector *place;

    actor[0] |= 2;
    index = 0;
    switch (Scene_shot) {
    case 0:
        *(s16 *)(actor + 0x56) = -0x30;
        *(s16 *)(actor + 0x58) = 0x40;
        actor[0xC] = 0;
        break;
    case 9:
        index = 1;
        break;
    case 10:
        index = 2;
        *(s16 *)(actor + 0x58) = 0x30;
        break;
    }
    place = &places.place[index];
    *(s16 *)(actor + 0x14) = place->x;
    *(s16 *)(actor + 0x16) = place->y;
    *(s16 *)(actor + 0x18) = place->z;
    actor[9] = index + 1;
    Obj_model_set_extra(actor, actor + 3);
    *(s32 *)(actor + 0x158) = 0x0C000C00;
    *(s32 *)(actor + 0x15C) = 0xC00;
    *(s16 *)(actor + 0x15E) = 0x4210;
    Obj_anim_set(actor, 0, 0);
}

/* Slides the part in with a slowing step, or out while it turns. */
void func_8010F944(u8 *part) {
    if (*(s8 *)(part + 0xC) == 1) {
        *(s16 *)(part + 0x14) += 0x6E - ((Scene_cue_time - 0x186) / 20) * 0xF;
    } else if (*(s8 *)(part + 0xC) == 2) {
        *(s16 *)(part + 0x14) += 8;
        *(s16 *)(part + 0x58) -= 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F9C8(void *arg0) {
    if (Scene_cue_time < 0x30) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 2);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 5);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x18);
}

/* Moves the object by the scene's time: forward, then turning, then bobbing. */
void func_8010FA14(u8 *actor) {
    if (Scene_cue_time < 0x64) {
        *(s16 *)(actor + 0x14) += 0x28;
    } else if (Scene_cue_time < 0x8C) {
        *(s16 *)(actor + 0x58) -= 2;
        *(s16 *)(actor + 0x14) += 0xC;
    } else {
        *(s16 *)(actor + 0x16) += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 11;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FAA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s16 *, 0x58) = 0;
        M2C_FIELD(arg0, s16 *, 0x14) = 0;
        M2C_FIELD(arg0, s16 *, 0x16) = -0xBB8;
        M2C_FIELD(arg0, u16 *, 0x18) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 0x30);
}

/* Entry: runs the mode routine. */
void Shot00_main(u8 *obj) {
    Shot00_mode_tbl[obj[0x8]](obj);
}

extern u8 D_8011C0C0[];
void ApplyMatrix();
s32 VectorNormal();
void Obj_model_set();
void func_80110434();

typedef struct { s16 x, y, z; } Point_80109AA8;
typedef struct { s16 vx, vy, vz, pad; } SVec_80109AA8;
typedef struct { s32 vx, vy, vz, pad; } LVec_80109AA8;

/* One record per kind of shot, 44 bytes. */
typedef struct {
    u8 sound, soundData;
    s16 speed;
    s16 push;
    u8 pad6[0xA];
    u8 hitBox[0xC];
    u8 routine;
    u8 pad1D[3];
    u8 life;
    u8 pad21[0xB];
} Kind_80109AA8;

typedef struct {
    u8 flags, x1, sound, kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[2];
    u8 life;
    u8 padC[8];
    SVec_80109AA8 pos;
    LVec_80109AA8 fixed;
    SVec_80109AA8 prevPos;
    LVec_80109AA8 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX, pushY, pushZ;
    u8 pad52[0x6E - 0x52];
    s16 speed;
    u8 pad70[8];
    u8 *hitBox;
    u8 pad7C[0x10];
    u8 matrix[0x20];
    Point_80109AA8 last;
    u8 padB2[2];
    s32 colour;
    u8 padB8[4];
    s32 hit[4];
    SVec_80109AA8 heading;
    SVec_80109AA8 trail[4];
} Shot_80109AA8;

extern Kind_80109AA8 D_8011BF8C[];
#define KINDS_80109AA8 D_8011BF8C

/* Sets a shot up when it is fired. Its heading is the forward axis of its
   own matrix, made unit length; the speed and the sideways push come from
   the record for its kind, and so do its hit box, its life and which flight
   routine it starts with. Every remembered position starts where it is.
   One variable holds first the speed and then the push: the original keeps
   both in the same register, and two variables get two other registers. */
void Shot00_init(Shot_80109AA8 *shot) {
    SVec_80109AA8 v;
    LVec_80109AA8 unit;
    LVec_80109AA8 dir;
    s32 unused[8];
    s32 scale;

    shot->flags |= 6;
    shot->hit[0] = 0;
    shot->hit[1] = 0;
    shot->hit[2] = 0;
    shot->hit[3] = 0;
    shot->hitBox = KINDS_80109AA8[shot->kind].hitBox;
    v.vx = 0;
    v.vy = 0;
    v.vz = -0x1000;
    ((void (*)(void *, void *, void *))ApplyMatrix)(shot->matrix, &v, &dir);
    ((void (*)(void *, void *))VectorNormal)(&dir, &unit);
    v.vx = unit.vx;
    v.vy = unit.vy;
    v.vz = unit.vz;
    shot->heading = v;
    shot->speed = KINDS_80109AA8[shot->kind].speed;
    scale = shot->speed;
    shot->speedX = (v.vx * scale) >> 4;
    shot->speedY = (v.vy * scale) >> 4;
    shot->speedZ = (v.vz * scale) >> 4;
    scale = KINDS_80109AA8[shot->kind].push;
    shot->pushX = (v.vx * scale) >> 4;
    shot->pushY = (v.vy * scale) >> 4;
    shot->pushZ = (v.vz * scale) >> 4;
    shot->sound = KINDS_80109AA8[shot->kind].sound;
    ((void (*)(void *, void *))Obj_model_set)(shot, &KINDS_80109AA8[shot->kind].soundData);
    shot->sound = 0;
    shot->last.x = shot->pos.vx;
    shot->last.y = shot->pos.vy;
    shot->last.z = shot->pos.vz;
    shot->fixed.vx = shot->pos.vx << 16;
    shot->fixed.vy = shot->pos.vy << 16;
    shot->fixed.vz = shot->pos.vz << 16;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[0] = shot->pos;
    shot->trail[1] = shot->trail[0];
    shot->trail[2] = shot->trail[1];
    shot->trail[3] = shot->trail[2];
    shot->colour = 0x808080;
    shot->state++;
    shot->life = KINDS_80109AA8[shot->kind].life;
    ((void (*)(void *))func_80110434)(shot);
    ((void (**)(void *))&D_8011C0C0)[KINDS_80109AA8[shot->kind].routine](shot);
}
#undef KINDS_80109AA8

void func_80110434(u8 *actor);
void func_801105F8(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void func_801104DC(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8011B998;
typedef struct { s32 x, y, z, pad; } Vec32_8011B998;
typedef struct { u16 lo; s16 hi; } Halves_8011B998;

/* What each kind of homing shot is like. One record per kind, 44 bytes. */
typedef struct {
    s16 accel;
    u16 topSpeed;
    s32 turn, turnStep;
    u8 padC[0x18 - 0xC];
    u8 handler;
    u8 pad19[0x1E - 0x19];
    u8 hitKind;
    u8 pad1F;
    s32 hitMask;
    u8 pad24[0x2C - 0x24];
} ShotKind_8011B998;

extern ShotKind_8011B998 D_8011BF90[];
extern void (*D_8011C0C8[])(void *);
extern void (*D_8011C0D0[])(void *);

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[7];
    u8 life;
    u8 padC[8];
    Vec16_8011B998 pos;
    Vec32_8011B998 fixed;
    Vec16_8011B998 prevPos;
    Vec32_8011B998 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x6E - 0x4A];
    s16 speed;
    u8 pad70[0xAC - 0x70];
    s16 drawX, drawY, drawZ;
    u8 padB2[0xB8 - 0xB2];
    Vec16_8011B998 *target;
    u8 padBC[0xC4 - 0xBC];
    s32 hitBits;
    u8 padC8[4];
    Vec16_8011B998 aim;
    Vec16_8011B998 trail[4];
} Shot_8011B998;

#define KIND_8011B998 D_8011BF90[shot->opts]
#define TOO_FAR_8011B998(d) ((d) < -0x687E || (d) > 0x687E)

/* One frame of a homing shot.
   If it has hit something it bursts; a hit of the kind 0x7FFF bursts it only
   when one of the kind's bits is set. (That burst has no return in the
   original, so the frame goes on.) Otherwise, until its time runs out, it
   turns its aim a step towards the target, takes its speed along the aim,
   speeds up to the kind's top speed and moves; its last four positions are
   kept for the trail. Then the routine of its kind runs.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The burst is written out at each of its three places, as the original has
   it; the compiler folds the two that end in return into one. */
void Shot00_play(Shot_8011B998 *shot) {
    Vec16_8011B998 dir;
    Vec16_8011B998 unit;
    Vec32_8011B998 diff;
    s32 hit;
    s32 speed;

    hit = Shot_hit_check(shot, KIND_8011B998.hitKind);
    if (hit != 0) {
        if (hit == 0x7FFF) {
            if (shot->hitBits & KIND_8011B998.hitMask) {
                D_8011C0D0[KIND_8011B998.handler](shot);
                Shot_free((s32)shot);
            }
        } else {
            D_8011C0D0[KIND_8011B998.handler](shot);
            Shot_free((s32)shot);
            return;
        }
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[3] = shot->trail[2];
    shot->trail[2] = shot->trail[1];
    shot->trail[1] = shot->trail[0];
    shot->trail[0] = shot->pos;
    if (shot->life-- != 0) {
        diff.x = shot->target->x - shot->pos.x;
        diff.y = shot->target->y - shot->pos.y;
        diff.z = shot->target->z - shot->pos.z;
        if (TOO_FAR_8011B998(diff.x) || TOO_FAR_8011B998(diff.y) || TOO_FAR_8011B998(diff.z)) {
            diff.x >>= 2;
            diff.y >>= 2;
            diff.z >>= 2;
        }
        VectorNormalS(&diff, &unit);
        Vec_turn_toward(&dir, &unit, &shot->aim, KIND_8011B998.turn, KIND_8011B998.turnStep);
        shot->aim = dir;
        speed = shot->speed;
        shot->speedX = (dir.x * speed) >> 4;
        shot->speedY = (dir.y * speed) >> 4;
        shot->speedZ = (dir.z * speed) >> 4;
        speed = shot->speed + KIND_8011B998.accel;
        if (speed >= KIND_8011B998.topSpeed) {
            shot->speed = KIND_8011B998.topSpeed;
        } else {
            shot->speed = speed;
        }
        func_801104DC(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        D_8011C0D0[KIND_8011B998.handler](shot);
        Shot_free((s32)shot);
        return;
    }
    func_80110434((u8 *)shot);
    func_801105F8((u8 *)shot);
    D_8011C0C8[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void Shot00_mode2(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110344(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110368(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80110398(void) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103A0(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

void func_8011058C();

/* Has no code of its own: only calls func_8011058C. */
void func_801103F4(void) {
    func_8011058C();
}

void func_8011058C();

/* Has no code of its own: only calls func_8011058C. */
void func_80110414(void) {
    func_8011058C();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_8011BFAB[];
extern u8 D_8011BFAD[];
/* Test this part's hit box using its table entry. */
void func_80110434(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        actor + 0x14, D_8011BFAB[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_8011BFAD[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the model along its velocity and rebuilds its matrix. */
void func_801104DC(void *arg) {
    u8 *work = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = *(s16 *)(work + 0x44);
    dz = *(s16 *)(work + 0x48);
    rot[0] = ratan2(*(s16 *)(work + 0x46), SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, work + 0x8C);
    ScaleMatrix(work + 0x8C, scale);
}

/* Spawns a child effect at the actor's position. */
void func_8011058C(actor)
    u8 *actor;
{
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x3A) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x3C) = *(u16 *)(actor + 0x18);
    }
}

extern u8 D_8011C0D8[][2];

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_801105F8(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_8011C0D8[i][0];
        v = D_8011C0D8[i][1];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(work + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(work + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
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

extern u8 D_8011C0EC[], D_8011C0F8[];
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
            hazard->u = D_8011C0EC[0];
            hazard->v = D_8011C0EC[1];
        } else {
            hazard->u = D_8011C0F8[0];
            hazard->v = D_8011C0F8[1];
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
extern u8 D_8011C0ED[], D_8011C0F9[];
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
            M2C_FIELD(actor, u8 *, 0x96) = D_8011C0EC[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011C0ED[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_8011C0F8[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011C0F9[frame * 2];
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

u8 *Effect_alloc(void);
void Shot_free(void *work);
void func_80110C0C(u8 *work, u8 *spawned);
void func_80110C4C(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(u8 *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work[0xF] & 1) {
            func_80110C0C(work, effect);
        } else {
            func_80110C4C(work, effect);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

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
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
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
void func_80110C0C(u8 * arg0_, u8 * arg1_) {
    WORK * work = (WORK *)arg0_;
    EFFECT_REQ * req = (EFFECT_REQ *)arg1_;
    req->x0 = 7;
    req->x2 = 0x80;
    req->x3 = 0x42;
    req->pos = work->pos;
}

void func_80110C4C(u8 * arg0_, u8 * arg1_) {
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

ActorVector func_8011134C(u8 *actor);
void func_801114E4(u8 *actor);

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
        *(ActorVector *)(actor + 0xA4) = func_8011134C(actor);
        Sound_call2(0xF1, actor + 0x14);
    } else {
        func_801114E4(actor);
    }
}

void Vec_fixed_to_short();
void func_8011142C();

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 step;
    u8 pad9[2];
    u8 timer;
    s8 delay, kind;
    u8 padE[6];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    Vec16_80110E58 prevPos;
    Vec32_80110E58 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x46];
    s16 hitX, hitY, hitZ;
    u8 pad96[6];
    s32 hitFlags;
    u8 padA0[4];
    Vec16_80110E58 heading;
    u8 padAC[0x20];
    s32 unkCC;
    u8 padD0[4];
    Vec16_80110E58 trail[6];
} Actor_80110E58;

/* Moves a homing shot. It bursts when it hits something. Until its delay has
   run out it stays put with its whole trail on one point. After that it turns
   toward its target a little each frame, moves on and shifts the trail. */
void Shot02_mode2(void *arg) {
    extern s32 D_8011C11C[], D_8011C110[];
    Actor_80110E58 *actor = arg;
    Vec32_80110E58 *fixed;
    Vec16_80110E58 *pos;
    Vec16_80110E58 heading;
    Vec16_80110E58 target;
    s32 hit;

    hit = ((s32 (*)(void *))func_80049C24)(actor);
    if (hit != 0) {
        ((void (*)(s32, s32))Map_break_hit)(hit, D_8011C11C[actor->kind]);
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
        target = ((Vec16_80110E58 (*)(void *))func_8011134C)(actor);
        heading = ((Vec16_80110E58 (*)(void *, void *, s32, s32))Vec_turn_toward)(&target, &actor->heading, 0x32, 0xFFFB10B);
        actor->heading = heading;
        actor->speedX = (heading.x * 25) >> 2;
        actor->speedY = (heading.y * 25) >> 2;
        actor->speedZ = (heading.z * 25) >> 2;
        actor->fixed.x += actor->speedX << 8;
        actor->fixed.y += actor->speedY << 8;
        actor->fixed.z += actor->speedZ << 8;
        ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, pos);
        ((void (*)(void *))func_8011142C)(actor);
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
            D_8011C110[actor->kind] | 0x49000000, 0, 0x80);
    }
    actor->hitFlags = 0;
}

void func_80111780(u8 *actor);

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
        func_80111780(actor);
    }
}

extern M2C_UNK Player_pos;
extern s16 Player_pos_y;
extern s16 Player_pos_z;

/* Returns the unit vector from the actor towards the camera point. */
ActorVector func_8011134C(u8 *actor) {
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

void func_8011142C(u8 *actor) {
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

extern LeapSpark D_8011C138[24];

/* Leaper in flight: draws its ring of 24 sparks. Each spark lives for 16
 * frames from its own start frame, closing in on the body while it turns
 * and brightens. When a spark ends, one pending step is used up. */
void func_801114E4(u8 *actor) {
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
        if (D_8011C138[i].start < frame && frame < D_8011C138[i].start + 0x10) {
            prim = Sprite_queue_alloc();
            frame = *(s32 *)(actor + 0xCC) - D_8011C138[i].start;
            angle = (D_8011C138[i].angle + frame * 0x18) & 0xFFF;
            rise = D_8011C138[i].height - frame * (D_8011C138[i].height / 16);
            radius = D_8011C138[i].radius - frame * (D_8011C138[i].radius / 16);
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
        if (frame == D_8011C138[i].start + 0x10) {
            actor[0xB]--;
            *(u16 *)(actor + 0x98) += 8;
        }
    }
}

/* Draws the 24 leap sparks. Each one waits for its start frame, growing
 * slowly; for the 16 frames after that it grows at half the rate and fades.
 * A spark that reaches its last frame is counted off. */
void func_80111780(u8 *actor) {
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
        if (*(u32 *)(actor + 0xCC) < D_8011C138[i].start + 0x10) {
            prim = Sprite_queue_alloc();
            if (*(u32 *)(actor + 0xCC) < D_8011C138[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = D_8011C138[i].angle;
                rise = (D_8011C138[i].height / 16) * *(u32 *)(actor + 0xCC);
                radius = (D_8011C138[i].radius / 16) * *(u32 *)(actor + 0xCC);
            } else {
                elapsed = *(u32 *)(actor + 0xCC) - D_8011C138[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = D_8011C138[i].angle;
                rise = D_8011C138[i].start * (D_8011C138[i].height / 16);
                radius = D_8011C138[i].start * (D_8011C138[i].radius / 16);
                rise += elapsed * (D_8011C138[i].height / 32);
                radius += elapsed * (D_8011C138[i].radius / 32);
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
        if (*(u32 *)(actor + 0xCC) == D_8011C138[i].start + 0x10) {
            actor[0xB]--;
        }
    }
}

/* Calls the handler selected by byte 8, passing the actor and its sub-block at 0x88. */
extern s32 (*Shot07_mode_tbl[])();

void Shot07_main(u8 *actor) {
    Shot07_mode_tbl[actor[8]](actor, actor + 0xd0);
}

RODATA_WORDS(D_801003B0, "0x00001000, 0x00001000, 0x00001000, 0x00000000");
RODATA_WORDS(D_801003C0, "0xDCD8C950, 0x00000FA0, 0xE0C00000, 0x00000000, 0xE0C0F060, 0x00000000");
/* Sets up a flying spark or chip: random speed by its kind, its colour and texture, and its first frame. */
void Shot07_init(u8 *actor, u8 *work) {
    typedef struct { s16 x, y, z, w; } Pos_80111AB8;
    typedef struct { s32 x, y, z, w; } Fixed_80111AB8;
    extern u8 D_8011C210;
    extern u8 D_8011C211;
    extern u8 D_8011C21C;
    extern u8 D_8011C21D;
    s16 roll;
    s16 reach;

    actor[0] |= 2;
    *(Pos_80111AB8 *)(actor + 0x2C) = *(Pos_80111AB8 *)(actor + 0x14);
    *(Fixed_80111AB8 *)(actor + 0x34) = *(Fixed_80111AB8 *)(actor + 0x1C);
    work[0] = 0;
    work[1] = 0;
    *(s16 *)(work + 4) = 0;
    *(s16 *)(work + 6) = 0;
    roll = rand();
    switch (actor[3]) {
    case 0:
    case 1:
        if (*(s8 *)(actor + 0xC) == 0) {
            reach = (roll & 0xF) + 0x1900;
            *(s16 *)(work + 0xA) = *(s16 *)(actor + 0x14) - reach;
            *(s16 *)(actor + 0x44) = -0x50 - ((roll >> 2) & 3);
        } else {
            reach = (roll & 0xF) + 0x1900;
            *(s16 *)(work + 0xA) = *(s16 *)(actor + 0x14) + reach;
            *(s16 *)(actor + 0x44) = ((roll >> 2) & 3) + 0x50;
        }
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        *(s32 *)(actor + 0x88) = 0x3D08000E;
        *(s32 *)(actor + 0x8C) = 0x2C808080;
        actor[0x96] = D_8011C210;
        actor[0x97] = D_8011C211;
        break;
    case 2:
        switch (*(s8 *)(actor + 0xC)) {
        case 0:
        case 7:
            *(s16 *)(actor + 0x4C) = -0x20 - (roll & 0xF);
            break;
        case 1:
        case 6:
            *(s16 *)(actor + 0x4C) = -0x10 - (roll & 7);
            break;
        case 2:
        case 5:
            *(s16 *)(actor + 0x4C) = (roll & 7) + 0x10;
            break;
        case 3:
        case 4:
            *(s16 *)(actor + 0x4C) = (roll & 0xF) + 0x20;
            break;
        }
        if (!(actor[0xC] & 1)) {
            *(s16 *)(actor + 0x4E) = -0x20 - ((roll >> 3) & 0xF);
            *(s16 *)(actor + 0x50) = -0x10;
        } else {
            *(s16 *)(actor + 0x4E) = ((roll >> 3) & 0xF) + 0x20;
            *(s16 *)(actor + 0x50) = -0x10;
        }
        work[0xE] = (roll >> 6) & 0xF;
        *(s32 *)(actor + 0x88) = 0x3C48000E;
        *(s32 *)(actor + 0x8C) = 0x2C808080;
        actor[0x96] = D_8011C21C;
        actor[0x97] = D_8011C21D;
        break;
    }
    *(s16 *)(work + 0xC) = (s8)actor[0xF] + *(s8 *)(actor + 0xD) * 2;
    *(s16 *)(actor + 0x98) = 0x40;
    *(s32 *)(actor + 0xC8) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xBC) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x90) = *(s16 *)(actor + 0x14);
    *(s16 *)(actor + 0x92) = *(s16 *)(actor + 0x16);
    *(s16 *)(actor + 0x94) = *(s16 *)(actor + 0x18);
}

extern void (*D_8011C204[])(UpdateActor *, void *);

/* Saves last frame's position, runs the actor's kind handler, then updates its matrix position. */
void Shot07_play(UpdateActor *actor, u8 *work) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)(work + 2) = rand();
    D_8011C204[((u8 *)actor)[3]](actor, work);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    *(s16 *)((u8 *)actor + 0x90) = actor->pos.x;
    *(s16 *)((u8 *)actor + 0x92) = actor->pos.y;
    *(s16 *)((u8 *)actor + 0x94) = actor->pos.z;
    func_80112748(actor, work);
    if (work[0] & 1) {
        work[0] &= 0xFE;
        actor->routine = 2;
        actor->step = 0;
    }
}

/* Leaves one particle at the actor's position, then removes the actor. */
void Shot07_mode2(UpdateActor *actor) {
    u8 *part;

    switch (actor->step) {
    case 0:
        part = Effect_alloc();
        if (part != NULL) {
            part[0] = 5;
            part[2] = 0x80;
            part[3] = 0x41;
            *(ActorVector *)(part + 0x38) = actor->pos;
            part[0xD] = 0;
        }
        actor->step++;
        break;
    case 1:
        Shot_free(actor);
        break;
    }
}

#include "stage_pair_80111f2c.h"
/* Moves the particle by its velocity and picks the next of six colour pairs. */
void func_80111F2C(u8 *actor, u8 *state) {
    extern Pair_80111F2C D_8011C210[];

    u8 n;

    *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    n = (state[1] >> 1) % 6;
    actor[0x96] = D_8011C210[n].first;
    actor[0x97] = D_8011C210[n].second;
    state[1]++;
}

/* Patrols to one side, turns round, and flickers the two colour bytes. */
void func_80111FCC(void *arg0, void *arg1) {
    typedef struct { u8 r, g; } Pair_80111FCC;
    typedef struct { u8 pad0, frame; u8 pad2[2]; s16 count, pad6, limit; } Work_80111FCC;
    extern Pair_80111FCC D_8011C210[];
    u8 *actor = arg0;
    Work_80111FCC *work = arg1;
    u8 state = actor[9];
    u8 i;

    switch (state) {
    case 0:
        work->limit = (rand() & 7) * 0x84 + 0x3A0;
        if (*(s8 *)(actor + 0xC) == 1) {
            work->limit = -work->limit;
        }
        actor[9]++;
        break;
    case 1:
        if (*(s8 *)(actor + 0xC) == 0) {
            if (*(s16 *)(actor + 0x14) < work->limit) {
                actor[9] = state + 1;
            }
        } else {
            if (*(s16 *)(actor + 0x14) > work->limit) {
                actor[9] = state + 1;
            }
        }
        break;
    case 2:
        if (work->count < 0x10) {
            if (*(s8 *)(actor + 0xC) == 0) {
                *(u16 *)(actor + 0x44) += 1;
            } else {
                *(u16 *)(actor + 0x44) -= 1;
            }
            *(u16 *)(actor + 0x46) += 1;
            work->count++;
        } else {
            actor[9] = state + 1;
        }
        break;
    }
    *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    i = (work->frame >> 1) % 6;
    actor[0x96] = D_8011C210[i].r;
    actor[0x97] = D_8011C210[i].g;
    work->frame++;
}

typedef struct { s16 x, y, z; } Vec_801121CC;
typedef struct {
    u8 pad0[9];
    u8 state;
    u8 padA[0xA];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speedX, speedY, speedZ, pad4A;
    s16 growX, growY, growZ;
    u8 pad52[0x44];
    u8 u, v;
    u8 pad98[0x34];
    Vec_801121CC *target;
} Actor_801121CC;
typedef struct {
    u8 done, frame;
    u16 random;
    s16 timer;
    u8 pad6[8];
    u8 slow;
    u8 padF;
    s16 gapX, gapY, gapZ;
} Work_801121CC;
/* Moves a floating spark: slows down, bobs, then homes in on its target, with a small random drift and an animated picture. */
void func_801121CC(void *arg0, void *arg1) {
#define actor ((Actor_801121CC *)arg0)
#define work ((Work_801121CC *)arg1)
#define ABS_801121CC(x) ((x) < 0 ? -(x) : (x))
    extern u8 D_8011C21C[], D_8011C21D[];
    s32 near;

    work->gapX = actor->target->x - actor->x;
    work->gapY = actor->target->y - actor->y;
    work->gapZ = actor->target->z - actor->z;
    switch (actor->state) {
    case 0:
        if (work->timer < 0x10) {
            actor->speedX = actor->growX / 16 * (0x10 - work->timer);
            actor->speedY = actor->growY / 16 * (0x10 - work->timer);
            actor->speedZ = actor->growZ / 16 * (0x10 - work->timer);
            work->timer++;
        } else {
            work->timer = 0;
            actor->speedX = 0;
            actor->speedY = 0;
            actor->speedZ = 0;
            actor->growX = 0;
            actor->growY = 0;
            actor->growZ = 0;
            actor->state++;
        }
        break;
    case 1:
        if (work->timer < 0x40) {
            switch (work->timer >> 2) {
            case 6:
                actor->growY = -1;
                break;
            case 2:
            case 10:
                actor->growY = 0;
                break;
            case 0:
            case 14:
                actor->growY = 1;
                break;
            }
            work->timer++;
            actor->speedY += actor->growY;
        } else {
            work->timer = 0;
            actor->speedX = 0;
            actor->speedY = 0;
            actor->speedZ = 0;
            actor->growX = 0;
            actor->growY = 0;
            actor->growZ = 0;
            actor->state++;
        }
        break;
    case 2:
        near = work->gapX >> 6;
        if (work->gapX > 0) {
            actor->speedX = near + 4;
        } else {
            actor->speedX = near - 4;
        }
        near = work->gapY >> 6;
        if (work->gapY > 0) {
            actor->speedY = near + 4;
        } else {
            actor->speedY = near - 4;
        }
        near = work->gapZ >> 6;
        if (work->gapZ > 0) {
            actor->speedZ = near + 4;
        } else {
            actor->speedZ = near - 4;
        }
        if (ABS_801121CC(work->gapX) < 0x400 || ABS_801121CC(work->gapY) < 0x400 || ABS_801121CC(work->gapZ) < 0x400) {
            work->timer = 0;
            actor->state++;
        }
        break;
    case 3:
        if (work->slow == 0) {
            near = work->gapX >> 4;
        if (work->gapX > 0) {
            actor->speedX = near + 0xC;
        } else {
            actor->speedX = near - 0xC;
        }
            near = work->gapY >> 4;
        if (work->gapY > 0) {
            actor->speedY = near + 0xC;
        } else {
            actor->speedY = near - 0xC;
        }
            near = work->gapZ >> 4;
        if (work->gapZ > 0) {
            actor->speedZ = near + 0xC;
        } else {
            actor->speedZ = near - 0xC;
        }
        } else {
            near = work->gapX >> 5;
        if (work->gapX > 0) {
            actor->speedX = near + 8;
        } else {
            actor->speedX = near - 8;
        }
            near = work->gapY >> 5;
        if (work->gapY > 0) {
            actor->speedY = near + 8;
        } else {
            actor->speedY = near - 8;
        }
            near = work->gapZ >> 5;
        if (work->gapZ > 0) {
            actor->speedZ = near + 8;
        } else {
            actor->speedZ = near - 8;
        }
        }
        if (work->timer < 0x100) {
            work->timer++;
        } else {
            work->timer = 0;
            work->done |= 1;
        }
        if (ABS_801121CC(work->gapX) < 0x28 && ABS_801121CC(work->gapY) < 0x28 && ABS_801121CC(work->gapZ) < 0x28) {
            work->timer = 0;
            work->done |= 1;
        }
        break;
    }
    actor->x += actor->speedX + ((work->random >> 2) & 3);
    actor->y += actor->speedY + ((work->random >> 4) & 3);
    actor->z += actor->speedZ;
    if (actor->state == 0) {
        actor->u = D_8011C21C[0];
        actor->v = D_8011C21D[0];
    } else {
        s32 picture = work->frame & 0x1E;

        actor->u = D_8011C21C[picture];
        actor->v = D_8011C21D[picture];
        work->frame++;
    }
#undef ABS_801121CC
#undef actor
#undef work
}

// Moving hazard: flags it done on a hit or past its end point, else registers its collision.
void func_80112748(u8 *actor, u8 *work) {
    s32 size;
    s32 kind;

    if (*(s32 *)(actor + 0xBC) & 0xA000000) {
        work[0] |= 1;
    } else {
        size = (*(s8 *)(actor + 0xE) != 0) << 7;
        kind = actor[3];
        if (kind >= 0) {
        if (kind < 2) {
            if ((*(s8 *)(actor + 0xC) == 0 && *(s16 *)(actor + 0x14) < *(s16 *)(work + 0xA)) ||
                (*(s8 *)(actor + 0xC) == 1 && *(s16 *)(actor + 0x14) > *(s16 *)(work + 0xA))) {
                work[0] |= 1;
            }
        }
        }
        Hit_sphere_add(actor + 0x14, 0x40, 0, 0x8000, actor[1], (s32 *)(actor + 0xBC),
                      *(s16 *)(work + 0xC) | 0x4000000, 0, size);
    }
    *(s32 *)(actor + 0xBC) = 0;
    if (func_80049C24(actor)) {
        work[0] |= 1;
    }
}

M2C_UNK func_80051BAC(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(void *shot) {
    Shot2E_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    func_80051BAC(shot);
}

extern M2C_UNK Player_work;
s32 func_80112E44(void *arg);
void func_80112F88(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void Obj_model_set(s32, s32);
extern s8 D_800B56B7, D_800B56B8;
extern u8 D_8011C23C[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_801128C4;
typedef struct { s32 x, y, z, pad; } Vec32_801128C4;
typedef struct { u16 lo; s16 hi; } Halves_801128C4;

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
    Vec16_801128C4 pos;
    Vec32_801128C4 fixed;
    Vec16_801128C4 prevPos;
    Vec32_801128C4 prevFixed;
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
} Shot_801128C4;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_801128C4(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Mode 0. With bit 0x40 of the variant clear the shot is the player's (aiming pitch; faster from
 * weapon 2's repeat level 3; spread by its special level), else it keeps its own pitch, has a set
 * spread and starts 1.75 frames ahead. Sets the box and the life from the distance level, then the
 * first effect and attack and sound 0x120.
 * The `case 2` beside `default` and the order of the first five statements and of the three stores
 * into `dir` are there for the match. */
void Shot2E_init(Shot_801128C4 *shot) {
    Vec16_801128C4 rot;
    Vec32_801128C4 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = D_8011C23C;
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
        SPREAD_801128C4(7, 4);
    } else {
        switch (D_800B56B8) {
        case 0:
            SPREAD_801128C4(3, 2);
            break;
        case 1:
            SPREAD_801128C4(7, 4);
            break;
        case 2:
        default:
            SPREAD_801128C4(0xF, 8);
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
    shot->drawX = shot->pos.x = ((Halves_801128C4 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_801128C4 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_801128C4 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    Obj_model_set((s32)shot, 0);
    shot->kind = 0x2E;
    shot->xB = Weapon_range_get(&Player_work, 2);
    shot->routine++;
    func_80112F88(shot, 0);
    func_80112E44(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_801128C4

s32 Shot_hit_check(void *, s32);
s32 func_80112E44(void *);
void func_80112F88(void *arg, s32 variant);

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
        func_80112F88(shot, 1);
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
    func_80112E44(shot);
}

extern M2C_UNK Player_work;
extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Adds the shot's attack for this frame: a capsule of radius 0x20 from the place to the point as far
 * ahead as the last place is behind, with weapon 2's attack
 * (0x1000 while player byte 0x171 is 0). Variant bit 0x40 uses its own value and
 * mask. */
s32 func_80112E44(void *arg) {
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
void func_80112F88(void *arg, s32 variant) {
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

/* Runs the routine for the variant byte. */
void Effect14_main(u8 *obj) {
    D_8011C250[obj[0x3]](obj);
}

/* Sets up the sprite, then animates, drifts and fades it for twelve frames before removing it. */
void func_801130C4(u8 *actor) {
    extern u8 D_8011C264[][2];

    if (actor[8] == 0) {
        *(s32 *)(actor + 0x14) = 0x3D48000E;
        *(s32 *)(actor + 0x18) = 0x2E808080;
        actor[0] |= 2;
        actor[0x22] = D_8011C264[0][0];
        actor[0x23] = D_8011C264[0][1];
        *(s16 *)(actor + 0x24) = 0x60;
        actor[0xC] = 0;
        actor[0xD] = 0;
        actor[8]++;
    }
    if (*(s8 *)(actor + 0xC) < 0xC) {
        *(s8 *)(actor + 0xD) = (s8)(*(s8 *)(actor + 0xC) >> 1) % 6;
        actor[0x22] = D_8011C264[*(s8 *)(actor + 0xD)][0];
        actor[0x23] = D_8011C264[*(s8 *)(actor + 0xD)][1];
        *(u16 *)(actor + 0x1E) = (u16)(*(u16 *)(actor + 0x1E) - 6) - (rand() & 7);
        *(u16 *)(actor + 0x20) = (u16)(*(u16 *)(actor + 0x20) + 0xC) + (rand() & 7);
        actor[0xC]++;
        *(u16 *)(actor + 0x24) += 2;
        *(s32 *)(actor + 0x18) += 0xFFF7F7F8;
    } else {
        ((void (*)(void *))Effect_free)(actor);
    }
}

typedef struct {
    u8 kind, x1, life, type;
    u8 pad04[0xD - 4];
    u8 xD;
    u8 pad0E[0x38 - 0xE];
    ActorVector pos;
} Smoke_80113234;

typedef struct {
    u8 pad00[0xE];
    s8 timer;
    u8 pad0F[0x44 - 0xF];
    ActorVector *center;
} Source_80113234;

/* Every fifth frame, let a puff of smoke out near the centre; stop after 41. */
void func_80113234(Source_80113234 *source) {
    Smoke_80113234 *smoke;
    s16 noise;
    s32 x, z;
    s32 amount;
    s16 y;
    s8 phase;

    phase = source->timer % 5;
    if (phase == 0) {
        smoke = (Smoke_80113234 *)Effect_alloc();
        if (smoke != NULL) {
            smoke->kind = 5;
            smoke->life = 0x80;
            smoke->type = 0x41;
            smoke->xD = 2;
            smoke->pos = *source->center;
            noise = rand();
            amount = (noise >> 2) & 0x1FF;
            x = (noise & 1) ? amount : -amount;
            amount = (noise >> 6) & 0x1FF;
            z = ((noise >> 4) & 1) ? amount : -amount;
            smoke->pos.x += x;
            amount = z;
            y = smoke->pos.y + 0x400;
            smoke->pos.y = y - ((noise >> 8) & 0xFF);
            smoke->pos.z += amount;
        }
    }
    if (++source->timer == 0x29) {
        Effect_free(source);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_8011338C;

/* Every fifth frame, drops a spark near the target; after 0x29 frames the work is freed. */
void func_8011338C(u8 *work) {
    s8 phase;
    u8 *spark;
    s16 *pos;
    s16 r;
    s16 dx, dy, dz;

    phase = (s8)work[0xE] % 5;
    if (phase == 0) {
        spark = Effect_alloc();
        if (spark != NULL) {
            spark[0] = 5;
            spark[2] = 0x80;
            spark[3] = 0x41;
            spark[0xD] = 2;
            pos = (s16 *)(spark + 0x38);
            *(Vec_8011338C *)(spark + 0x38) = **(Vec_8011338C **)(work + 0x44);
            r = rand();
            if (r & 1) {
                dx = ((r >> 2) & 0xFF) - 0x300;
            } else {
                dx = -0x300 - ((r >> 2) & 0x1FF);
            }
            if ((r >> 4) & 1) {
                dy = 0x180 - ((r >> 6) & 0xFF);
            } else {
                dy = ((r >> 6) & 0xFF) - 0x180;
            }
            if ((r >> 8) & 1) {
                dz = 0x100 - ((r >> 10) & 0xFF);
            } else {
                dz = ((r >> 10) & 0xFF) - 0x100;
            }
            pos[0] += dx;
            pos[1] += dy;
            pos[2] += dz;
        }
    }
    work[0xE]++;
    if ((s8)work[0xE] == 0x29) {
        Effect_free(work);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80113528;
typedef struct {
    u8 pad0[0xE];
    s8 timer;
    u8 padF[0x44 - 0xF];
    Vec_80113528 *source;
} Emitter_80113528;
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0xD - 4];
    u8 xD;
    u8 padE[0x38 - 0xE];
    Vec_80113528 pos;
} Piece_80113528;

/* Every fifth frame throws a piece from the source at a random offset, and
   frees the emitter after 41 frames. */
void func_80113528(Emitter_80113528 *emitter) {
    Piece_80113528 *piece;
    Vec_80113528 *pos;
    s16 dx, dy, dz;
    s16 r;

    if ((s8)(emitter->timer % 5) == 0) {
        piece = (Piece_80113528 *)Effect_alloc();
        if (piece != NULL) {
            piece->active = 5;
            piece->kind = 0x80;
            piece->x3 = 0x41;
            piece->xD = 2;
            piece->pos = *emitter->source;
            pos = &piece->pos;
            r = rand();
            if (r & 1) {
                dx = 0x300 - ((r >> 2) & 0xFF);
            } else {
                dx = ((r >> 2) & 0x1FF) + 0x300;
            }
            if ((r >> 4) & 1) {
                dy = 0x180 - ((r >> 6) & 0xFF);
            } else {
                dy = ((r >> 6) & 0xFF) - 0x180;
            }
            if ((r >> 8) & 1) {
                dz = 0x100 - ((r >> 10) & 0xFF);
            } else {
                dz = ((r >> 10) & 0xFF) - 0x100;
            }
            pos->x += dx;
            pos->y += dy;
            pos->z += dz;
        }
    }
    if (++emitter->timer == 0x29) {
        Effect_free(emitter);
    }
}

/* Every fifth frame drops a spark near the actor's target, and removes the actor after 0x33 frames. */
void func_801136C4(u8 *actor) {
    u8 *spark;
    s16 r;
    s16 dx, dy;
    s32 offset;

    if ((s8)actor[0xE] % 5 == 0) {
        spark = Effect_alloc();
        if (spark != NULL) {
            spark[0] = 5;
            spark[2] = 0x80;
            spark[3] = 0x41;
            spark[0xD] = 2;
            *(ActorVector *)(spark + 0x38) = **(ActorVector **)(actor + 0x44);
            r = rand();
            offset = (r >> 2) & 0x1FF;
            dx = offset;
            if (!(r & 1)) {
                dx = -offset;
            }
            offset = (r >> 6) & 0x1FF;
            dy = offset;
            if (!((r >> 4) & 1)) {
                dy = -offset;
            }
            *(s16 *)(spark + 0x38) += dx;
            *(s16 *)(spark + 0x3A) += dy;
            *(s16 *)(spark + 0x3C) += ((r >> 8) & 0xFF) - 0x280;
        }
    }
    if ((s8)++actor[0xE] == 0x33) {
        Effect_free(actor);
    }
}

/* Runs the routine for the variant byte. */
void Effect1A_main(u8 *obj) {
    D_8011C288[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_80113858(u8 *obj) {
    D_8011C290[obj[0x8]](obj);
}

typedef struct { s16 x, y, z, pad; } Vec_80113894;
typedef struct { s32 x, y, z, pad; } Pos_80113894;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_80113894;
typedef struct { u8 u, v; } Texture_80113894;
typedef struct { s16 x, z; } Offset_80113894;
typedef struct {
    u8 pad0[6];
    u8 flags, pad7;
    s8 routine, step, x0A, x0B;
    s8 owner, part, x0E, frame;
    u8 pad10[4];
    s32 texture, color;
    s16 x, y, z;
    u8 u, v;
    s16 size, pad26;
    s32 depth;
} Glow_80113894;
typedef struct {
    u8 pad0[0x180];
    Vec_80113894 pos[13];
    Matrix_80113894 matrix[13];
} Owner_80113894;
extern Offset_80113894 D_8011C2A4[];
Owner_80113894 *Obj_work_get(s32);

/* Sets up a glow and places it on one of its owner's body parts. */
void func_80113894(Glow_80113894 *glow) {
    extern Texture_80113894 D_8011C270[];
    Vec_80113894 offset;
    Vec_80113894 base;
    Pos_80113894 world;
    Matrix_80113894 matrix;
    Owner_80113894 *owner;

    glow->routine = 1;
    glow->step = 0;
    glow->x0A = 0;
    glow->x0B = 0;
    glow->x0E = 2;
    glow->frame = 0;
    glow->flags |= 0x20;
    glow->color = 0x2E404040;
    glow->texture = 0x3D080029;
    glow->u = D_8011C270[glow->frame].u;
    glow->v = D_8011C270[glow->frame].v;
    glow->size = 0x30;
    owner = Obj_work_get(glow->owner);
    matrix = owner->matrix[glow->part];
    offset.x = D_8011C2A4[glow->part - 1].x;
    offset.y = 0;
    offset.z = D_8011C2A4[glow->part - 1].z;
    ApplyMatrix(&matrix, &offset, &world);
    base = owner->pos[glow->part];
    world.x += base.x;
    world.y += base.y;
    world.z += base.z;
    glow->x = world.x;
    glow->y = world.y;
    glow->z = world.z;
    glow->depth = glow->part * 10 + 0xA0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113A70(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x28) - 1;
    M2C_FIELD(arg0, s32 *, 0x28) = temp_v0;
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s32 *, 0x28) = 4;
    }
}

/* Plays the effect for the remaining count and retires the actor when it reaches zero. */
void func_80113A9C(u8 *actor) {
    void func_80114250();

    func_80114250(actor[0x28]);
    if (--*(s32 *)(actor + 0x28) == 0) {
        actor[8] = 3;
        actor[0] |= 2;
    }
}

/* Steps the sprite animation every other frame and ends it after eleven steps. */
void func_80113AF4(void *arg0) {
    typedef struct { u8 u, v; } Uv_80113AF4;
    extern Uv_80113AF4 D_8011C270[];
    u8 *actor = arg0;

    if (--*(s8 *)(actor + 0xE) == 0) {
        actor[0xE] = 2;
        actor[0xF]++;
        actor[0x22] = D_8011C270[*(s8 *)(actor + 0xF)].u;
        actor[0x23] = D_8011C270[*(s8 *)(actor + 0xF)].v;
        if (*(s8 *)(actor + 0xF) == 2) {
            *(s32 *)(actor + 0x18) = 0x2E808080;
        }
        *(s32 *)(actor + 0x14) = 0x3D480009;
    }
    ++*(u16 *)(actor + 0x24);
    if (*(s8 *)(actor + 0xF) == 0xB) {
        actor[8] = 4;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113BA4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xE) - 1;
    M2C_FIELD(arg0, u8 *, 0xE) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        Effect_free(arg0);
    }
}

/* Entry: runs the mode routine. */
void func_80113BE0(u8 *obj) {
    D_8011C2B0[obj[0x8]](obj);
}

// Initialises the sprite particle's colour words and sizes, keeping its old kind.
void func_80113C1C(u8 *actor) {
    s32 value;
    s32 code;

    value = 0x2EC0C0C0;
    *(s32 *)(actor + 0x18) = value;
    value = actor[0xD];
    code = 0x3D08002E;
    *(s32 *)(actor + 0x14) = code;
    code = *(s8 *)(actor + 0xD);
    actor[8] = 1;
    actor[0xE] = 0x10;
    actor[0x22] = 0xE0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xF] = 0;
    actor[0x23] = 0x60;
    actor[0xB] = value;
    actor[0xD] = code * 6 + 8;
}

/* When its delay runs out, throws a spark from the owner and fills its twelve streaks. */
void func_80113C84(u8 *actor) {
    typedef struct { u8 turn, length; } Streak_80113C84;
    Streak_80113C84 *streak = (Streak_80113C84 *)(actor + 0x28);
    s32 heading;
    s32 angle;
    s16 radius;
    s16 lift;
    u8 *owner;
    u32 i;
    extern u8 Scene_shot;

    actor[0xD]--;
    if (*(s8 *)(actor + 0xD) == 0) {
        actor[8] = 2;
        actor[0] |= 2;
        switch (Scene_shot) {
        case 5:
        default:
            heading = ((rand() & 0xF) + 0x10) << 6;
            angle = ((rand() & 7) + 0xD) << 7;
            lift = (rsin(angle) * 75) >> 8;
            radius = (rcos(angle) * 75) >> 8;
            *(s16 *)(actor + 0x24) = 0x32;
            break;
        case 7:
            heading = (rand() & 0x1F) << 6;
            angle = ((rand() & 7) + 0xC) << 7;
            lift = (rsin(angle) * 25) >> 6;
            radius = (rcos(angle) * 25) >> 6;
            *(s16 *)(actor + 0x24) = 0x64;
            break;
        }
        owner = (u8 *)((s32 (*)(s32))Obj_work_get)(*(s8 *)(actor + 0xC));
        *(s16 *)(actor + 0x1C) = *(u16 *)(owner + 0x14) + ((rcos(heading) * radius) >> 12);
        *(s16 *)(actor + 0x20) = *(u16 *)(owner + 0x18) + ((rsin(heading) * radius) >> 12);
        *(s16 *)(actor + 0x1E) = *(u16 *)(owner + 0x16) + lift;
        for (i = 0; i < 12; i++) {
            streak[i].turn = rand() & 0x1F;
            streak[i].length = (rand() & 7) + 0xC;
        }
        if (actor[0xB] & 1) {
            if (rand() & 1) {
                ((void (*)(s32, s32, s32))Sound_call)(0xA4, 0, 0);
            } else {
                ((void (*)(s32, s32, s32))Sound_call)(0xA5, 0, 0);
            }
        } else if (!(rand() & 0xF)) {
            ((void (*)(s32, s32, s32))Sound_call)(0xA4, 0, 0);
        }
    }
}

void func_80114060(void *);

/* Drift the ring outwards while its grey fades, and end it at zero. */
void func_80113EC8(u8 *ring) {
    s32 grey;

    *(u16 *)(ring + 0x1C) += rcos(0) * 10 >> 12;
    *(u16 *)(ring + 0x20) += rsin(0) * 10 >> 12;
    (*(s8 *)(ring + 0xE))--;
    grey = *(s8 *)(ring + 0xE) * 12;
    *(s32 *)(ring + 0x18) = 0x2E000000 + (grey << 16) + (grey << 8) + grey;
    *(u16 *)(ring + 0x24) += 8;
    ring[0xD]++;
    ring[0xF]++;
    func_80114060(ring);
    if (*(s8 *)(ring + 0xE) == 0) {
        ring[8] = 3;
        ring[0] &= 0xFD;
    }
}

void func_80114060();

/* Moves the piece forward, ages it by one frame, draws it, and removes it when its time is up. */
void func_80113FBC(u8 *piece) {
    *(s16 *)(piece + 0x1C) += (rcos(0) * 10) >> 12;
    *(s16 *)(piece + 0x20) += (rsin(0) * 10) >> 12;
    piece[0xD]++;
    piece[0xF]--;
    func_80114060(piece);
    if (*(s8 *)(piece + 0xF) == 0) {
        Effect_free(piece);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80114060;
typedef struct { u8 angle, tilt; } Ray_80114060;
typedef struct {
    u8 pad0[0xD];
    s8 size;
    u8 padE;
    s8 bright;
    u8 pad10[0x1C - 0x10];
    Vec_80114060 pos;
    u8 pad24[0x28 - 0x24];
    Ray_80114060 rays[12];
} Burst_80114060;

typedef struct { u8 mode; } Mode_80114060;

/* Draws twelve sprites on a sphere that grows around the burst's position. */
void func_80114060(void *arg) {
    Burst_80114060 *burst = arg;
    Vec_80114060 pos;
    Ray_80114060 *rays = burst->rays;
    Ray_80114060 *ray;
    u8 i = 0;
    u8 color = burst->bright * 6;
    u8 u = 0x40;
    u8 v = 0;
    s32 radius = burst->size * 2 + 0x64;
    s16 tilt, angle, flat, rise;
    s32 *record;
    s32 high, low, row;

    do {
        ray = (Ray_80114060 *)(i * 2 + (s32)rays);
        tilt = ray->tilt << 7;
        rise = rsin(tilt) * radius >> 12;
        flat = rcos(tilt) * radius >> 12;
        angle = ray->angle << 7;
        pos.x = burst->pos.x + (rcos(angle) * flat >> 12);
        pos.z = burst->pos.z + (rsin(angle) * flat >> 12);
        pos.y = burst->pos.y + rise;
        record = Sprite_queue_alloc();
        row = v << 8;
        high = color << 16;
        low = (color << 8) | 0x2E000000;
        record[1] = high | low | color;
        record[2] = *(s32 *)&pos.x;
        record[4] = *(s32 *)&pos.z;
        /* Corners of a 32-pixel square of the texture, with its palette and page. */
        record[3] = row | 0x3D480000 | u;
        record[5] = row | 0x4E0000 | (u + 0x1F);
        record[7] = ((v + 0x1F) << 8) | u;
        record[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        switch (((Mode_80114060 *)&Scene_shot)->mode) {
        case 5:
        default:
            record[6] = burst->size + 0x50;
            break;
        case 7:
            record[6] = burst->size + 0x82;
            break;
        }
        record[8] = 0;
        i++;
    } while (i < 12);
}

#include "stage_flash_prim.h"
extern u8 *Draw_buf_now;

/* Covers the screen with a see-through grey tile, 32 levels brighter per step of `shade`. */
void func_80114250(s32 shade) {
    FlashTile *tile;
    u8 *packet;
    u8 *mode;

    tile = *(FlashTile **)0x1F800070;
    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    shade &= 0xFF;
    shade <<= 5;
    tile->r0 = shade;
    tile->g0 = shade;
    tile->b0 = shade;
    tile->code |= 2;
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x28;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x2F, 0);
    *(u8 **)0x1F800070 += 0x28;
    ((PrimLink *)tile)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tile;
    ((PrimLink *)(packet + 0x28))->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_8011C478[];

/* Starts the palette animation for this variant and goes to mode 1. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011C478[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801146A8(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801146A8(PaletteAnim *anim);
void func_801144B4(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801146A8(work)) {
        Close_EVE_WORK(work);
    }
    func_801144B4((PaletteAnim *)work);
}

extern PaletteTarget D_8011C4E4[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_801144B4(PaletteAnim *anim) {
    s32 first = D_8011C4E4[anim->kind].first;
    u16 blend = D_8011C4E4[anim->kind].blend;
    s32 count = D_8011C4E4[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 func_801146A8(PaletteAnim *anim) {
    PaletteStep *step = anim->step;
    s8 next;

    anim->from = anim->to;
    next = step->next;
    if (next < 0) {
        if (next == -1) {
            if (anim->duration == anim->timer) {
                return -1;
            }
        } else {
            anim->step = &anim->steps[next & 0x7F];
        }
    } else {
        anim->step++;
    }
    step = anim->step;
    anim->duration = step->duration;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    return 0;
}

extern s8 Game_stage_no;
extern s32 D_8011C590[];
void *Eve_work_alloc(void);
s32 Model_find(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Spawns five event works of kind 6, variants 0 to 4, each with a model looked up from a list of ten ids
   (the second five when the stage number is not 2) and with this work's 0x20 flag, then closes itself.
   Old-style definition: the caller in this file passes its own argument straight through and is recorded
   as calling this with none. */
M2C_UNK func_8011475C(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (Game_stage_no != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = Eve_work_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = i;
            piece[0xD] = 0;
            piece[0xC] = 0;
            piece[0xF] = 1;
            *(s32 *)(piece + 0x1C) = Model_find(D_8011C590[i + first]);
            if (work[6] & 0x20) {
                piece[6] |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 0: moves the texture u of quad list entry 4 through four 64-wide columns, 8 frames each. */
void func_80114854(u8 *work) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    Model_quads_get(model, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(corner, model[2], 0);
    offset = (++work[0xC] & 0x18) << 3;
    corner[0] = offset + 6;
    corner[2] = offset + 1;
    corner[4] = offset + 0x3D;
    corner[6] = offset + 0x3F;
    Quad_uv_set(model[2], 0, (s32 *)corner);
}

typedef struct {
    u8 frame; /* which 48-wide cell of the texture strip to show */
    u8 hold;  /* frames to stay on it */
} StripStep;

extern StripStep D_8011C5B8[];

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 1: runs a 14-step strip of {cell, hold} and sets the left and right u of the first quad of list
   entry 4 to the 48-wide cell. */
void func_801148E0(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5B8[work[0xD]].hold) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 0xE) {
            work[0xD] = 0;
        }
    }
    left = D_8011C5B8[work[0xD]].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 D_8011C5D5[];

/* Variant 2: a 5-step strip on list entry 5, drawn mirrored. It takes the hold from its own table but the
   cell from the 14-step table of variant 1, which looks like a slip in the original game. */
void func_801149C0(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 5);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5D5[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 5) {
            work[0xD] = 0;
        }
    }
    left = D_8011C5B8[work[0xD]].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Variant 3: a 9-step strip on list entry 6. Like variant 2 it takes the hold from its own table but the
   cell from the 14-step table of variant 1. */
void func_80114AA0(s8 *work) {
    extern u8 D_8011C5E1[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 6);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5E1[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 9) {
            work[0xD] = 0;
        }
    }
    uv[0] = left = D_8011C5B8[work[0xD]].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

extern u8 D_8011C5F4[];
extern u8 D_8011C5F5[];

/* Variant 4: a 12-step animation. The cell picks a 40x40 square in a sheet 6 wide; rewrites the texture
   corners of the first two quads of list entry 7. */
void func_80114B80(u8 *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work[0xC] == D_8011C5F5[*(s8 *)&work[0xD] * 2]) {
        work[0xD] = *(s8 *)&work[0xD] + 1;
        work[0xC] = 0;
        if (*(s8 *)&work[0xD] == 0xC) {
            work[0xD] = 0;
        }
    }
    cell = D_8011C5F4[*(s8 *)&work[0xD] * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    Model_quads_get(out, *(s32 *)(work + 0x1C), 0, 7);
    Quad_uv_get(uv, out[2], 0);
    uv[0] = x + 0x23;
    uv[2] = x + 0x26;
    uv[4] = x + 4;
    uv[6] = x + 1;
    uv[1] = y + 0x54;
    uv[3] = y + 0x67;
    uv[5] = y + 0x54;
    uv[7] = y + 0x67;
    Quad_uv_set(out[2], 0, (s32 *)uv);
    Quad_uv_get(uv, out[2], 1);
    uv[0] = x + 0x20;
    uv[2] = x + 0x23;
    uv[4] = x + 7;
    uv[6] = x + 4;
    uv[1] = y + 0x41;
    uv[3] = y + 0x54;
    uv[5] = y + 0x41;
    uv[7] = y + 0x54;
    Quad_uv_set(out[2], 1, (s32 *)uv);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80114D30(void) {
}

M2C_UNK func_8011475C();
extern s32 (*D_8011C60C[])();

/* Entry of event work kind 0x06: while byte 0xF is 0 it spawns five copies of itself and closes; a copy
   (0xF is 1) animates a texture by its variant (byte 3). */
void Eve_work06_main(void *work) {
    if (M2C_FIELD(work, s8 *, 0xF) == 0) {
        func_8011475C();
        return;
    }
    D_8011C60C[M2C_FIELD(work, u8 *, 3)]();
}

/* Entry: runs the mode routine. */
void Eve_work0A_main(u8 *obj) {
    Eve_work0A_mode_tbl[obj[0x8]](obj);
}

extern u16 Game_stage_vars;
extern u8 Sce_area_step;
extern void (*D_8011C630[])();

/* Picks the actor's behaviour from the scene's mode, then runs it. */
void Eve_work0A_mode0(u8 *actor) {
    if (actor[9] == 0) {
        if (Scene_work[0] != 0) {
            return;
        }
        Game_stage_vars = 0;
        actor[6] |= 0x20;
        switch (Sce_area_step) {
        case 1:
            actor[3] = 0;
            break;
        case 2:
            actor[3] = 1;
            break;
        case 3:
            actor[3] = 2;
            break;
        default:
            actor[8] = 3;
            return;
        }
        *(s32 *)(actor + 0x1C) = 0;
        actor[0xA] = 0;
        actor[0xB] = 0;
        actor[9]++;
    }
    D_8011C630[actor[3]](actor);
}

/* Runs the routine for the variant byte. */
void Eve_work0A_mode1(u8 *obj) {
    D_8011C63C[obj[0x3]](obj);
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Pl00_shot_enable_off(M2C_UNK *);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_voice_off(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK func_80053AA4(M2C_UNK);
extern s8 D_800B5325;
extern s8 D_800B55F9;
extern s8 D_800C1B11;
extern s8 Game_work;
extern s32 Moji_flag;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work0A_mode2(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 0:
        Pl00_shot_enable_off(&Player_work);
        D_800B55F9 = 1;
        D_800B5325 = 0;
        Sound_fade_request(0x10);
        if (Moji_flag & 0x08000000) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0x10);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            Sound_call(0x182, 0, 0);
            Sound_voice_off(0x10);
            Game_work = 0xA;
            D_800C1B11 = 0;
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
            M2C_FIELD(arg0, s8 *, 0xA) = 0;
            M2C_FIELD(arg0, s8 *, 0xB) = 0;
        }
        return;
    }
}

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;
void Eve_work0A_mode3(EVE_WORK *evp) {
    Close_EVE_WORK(evp);
}

#include "stage_setup_80115034.h"
/* Places the player and camera for the event, waits for them, then hands control back. */
void func_80115034(u8 *actor) {
    extern s8 Player_mode, Player_action, D_800B5224, D_800B5226;
    extern u8 Player_status_flag;
    extern s32 D_800B5270;
    extern s32 Player_pos_fixed;
    extern s32 D_800B51D0;
    extern s32 D_800B51D4;
    extern Vec16_80115034 D_800B51DC;
    extern Vec32_80115034 D_800B51E4;
    extern s16 D_800B5204;
    extern s16 Player_heading;
    extern s16 D_800B5208;
    extern Vec16_80115034 D_800B520C;
    extern s16 Pad_script_held;
    extern s32 D_80122B48;
    s32 func_80042238(void *);
    void func_80115C24();
    u8 *player = (u8 *)&Player_work;
    s32 preset;

    switch (actor[0xA]) {
    case 0:
        func_80115C24(actor);
        Player_pos_y = -0x5C1;
        Player_pos_z = -0x100;
        D_800B51D0 = 0xFA3F0000;
        D_800B51D4 = 0xFF000000;
        ((Vec16_80115034 *)&Player_pos)->x = 0;
        Player_pos_fixed = 0;
        D_800B5208 = 0;
        D_800B5204 = 0;
        Player_heading = 0x800;
        player[0] |= 3;
        Player_status_flag |= 0x40;
        do {
            D_800B51DC = *(Vec16_80115034 *)(&Player_pos_y - 1);
            D_800B51E4 = *(Vec32_80115034 *)&Player_pos_fixed;
            D_800B520C = *(Vec16_80115034 *)&D_800B5204;
        } while (0);
        preset = D_80122B48;
        D_800B5226 = 1;
        D_800B5224 = 0;
        D_800B5270 = preset;
        actor[0xA]++;
        break;
    case 1:
        if (func_80042238(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            actor[0xA]++;
        }
        break;
    case 2:
        Player_action++;
        actor[0xA]++;
        break;
    case 3:
        Pad_script_held = 0;
        Player_status_flag = (Player_status_flag & 0xBF) | 0x20;
        actor[8] = 1;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xB] = 0;
        break;
    }
}

/* Places the camera for the scene, saves the placement and starts the next step. */
void func_80115274(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Short_80115274;
    typedef struct { s32 x, y, z, pad; } Long_80115274;
    typedef struct {
        u8 flags, pad1[0x14 - 1];
        Short_80115274 eye;
        Long_80115274 target;
        Short_80115274 savedEye;
        Long_80115274 savedTarget;
        u8 pad30[0x10];
        Short_80115274 turn;
        Short_80115274 savedTurn;
        u8 pad50[0x10];
        u8 mode, pad61, active;
        u8 pad63[0xAC - 0x63];
        s32 source;
    } Camera_80115274;
    void func_80115C24();
    extern s32 D_80122B48;
    u8 *actor = arg0;

    func_80115C24(actor);
#define camera ((Camera_80115274 *)&Player_work)
    camera->eye.x = 0;
    camera->eye.y = -0x5C1;
    camera->eye.z = -0x100;
    camera->target.x = 0;
    camera->target.y = 0xFA3F0000;
    camera->target.z = 0xFF000000;
    camera->turn.z = 0;
    camera->turn.x = 0;
    camera->turn.y = 0x800;
    camera->flags |= 3;
    camera->savedEye = camera->eye;
    camera->savedTarget = camera->target;
    camera->savedTurn = camera->turn;
    camera->active = 1;
    camera->mode = 0;
    camera->source = D_80122B48;
#undef camera
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

/* Places the camera for the scene, saves the placement and starts the next step. */
void func_801153D0(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Short_80115274;
    typedef struct { s32 x, y, z, pad; } Long_80115274;
    typedef struct {
        u8 flags, pad1[0x14 - 1];
        Short_80115274 eye;
        Long_80115274 target;
        Short_80115274 savedEye;
        Long_80115274 savedTarget;
        u8 pad30[0x10];
        Short_80115274 turn;
        Short_80115274 savedTurn;
        u8 pad50[0x10];
        u8 mode, pad61, active;
        u8 pad63[0xAC - 0x63];
        s32 source;
    } Camera_80115274;
    void func_80115C24();
    extern s32 D_80122B48;
    u8 *actor = arg0;

    func_80115C24(actor);
#define camera ((Camera_80115274 *)&Player_work)
    camera->eye.x = 0;
    camera->eye.y = -0x5C1;
    camera->eye.z = -0x100;
    camera->target.x = 0;
    camera->target.y = 0xFA3F0000;
    camera->target.z = 0xFF000000;
    camera->turn.z = 0;
    camera->turn.x = 0;
    camera->turn.y = 0x800;
    camera->flags |= 3;
    camera->savedEye = camera->eye;
    camera->savedTarget = camera->target;
    camera->savedTurn = camera->turn;
    camera->active = 1;
    camera->mode = 0;
    camera->source = D_80122B48;
#undef camera
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

RODATA_FILE(12);
typedef struct {
    u8 pad00[8];
    u8 state;
    u8 step;
    u8 phase;
    u8 count;
    s8 choice;
    s8 lastChoice;
    u8 page;
    u8 delay;
    u8 pad10[0xC];
    s32 timer;
} Menu_8011552C;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0x6C];
    u8 locked;
    u8 pad77[0x46];
    u8 modes;
} Player_8011552C;

/* Runs a full-screen menu from fade-in to fade-out and hands control back to the player. */
void func_8011552C(void *arg) {
    extern s16 Screen_fade_state;
    void Sce_flag_on();
    M2C_UNK Screen_fade_start(M2C_UNK);
    s32 func_80042238(void *);
    void func_8011606C(void *);
    void func_80116510(u8 *);
    s32 func_80116900(void);
    void func_8005D87C();
    void func_801161C8();
    s32 func_801166C8();
    Menu_8011552C *menu = arg;
    Player_8011552C *player = (Player_8011552C *)&Player_work;

    switch (menu->step) {
    case 0:
        Screen_fade_start(1);
        Sound_call(0x181, 0, 0);
        func_8011606C(menu);
        menu->lastChoice = 0;
        menu->choice = 0;
        menu->step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            menu->page = 0;
            menu->delay = 5;
            menu->timer = 0;
            menu->phase = 0;
            menu->count = 0;
            menu->step++;
        }
        break;
    case 2:
        func_801161C8(menu);
        break;
    case 3:
        func_80116510((u8 *)menu);
        if (menu->choice != menu->lastChoice && func_801166C8(menu)) {
            if (func_80116900()) {
                menu->step++;
            } else {
                menu->state = 2;
                menu->step = 0;
                menu->phase = 0;
            }
        }
        menu->lastChoice = menu->choice;
        break;
    case 4:
        if (++menu->timer == 0x78) {
            player->modes |= 0x40;
            menu->step++;
        }
        break;
    case 5:
        Sound_fade_request(0x10);
        Screen_fade_start(9);
        Sound_call(0x182, 0, 0);
        Sound_call(0x184, 0, 0);
        menu->step++;
        break;
    case 6:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && func_80042238(player)) {
            player->state = 3;
            player->step = 0;
            menu->step++;
        }
        break;
    case 7:
        if (*(s32 *)&Moji_flag & 0x800000) {
            func_80053AA4(4);
            Cd_xa_control(0, 1, 0);
        }
        func_8005D87C();
        player->locked = 0;
        player->flags &= 0xFE;
        ((void (*)(s32))Sce_flag_on)(0x605);
        menu->state = 3;
        menu->step = 0;
        menu->phase = 0;
        menu->count = 0;
        break;
    }
}

/* Runs the boss's opening: sounds and fade, waits for the talk, frees the player and ends the scene. */
void func_80115780(u8 *actor) {
    extern s16 Screen_fade_state;
    extern u8 *D_80122B50;
    void Sce_flag_on();
    void func_80116510();
    s32 func_80116900();
    s32 func_80042238();
    M2C_UNK Screen_fade_start();
    void Game_logo_kill();
    void func_8005D6E8();
    void func_8005D87C();
    u8 *player = (u8 *)&Player_work;

    switch (actor[9]) {
    case 0:
        Sound_call(0x13, 0, 0);
        Sound_call(0x181, 0, 0);
        Sound_call(0x183, 0, 0);
        ((void (*)())Screen_fade_start)(1);
        *(s32 *)(actor + 0x1C) = 0;
        actor[9]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            player[0xBD] &= 0xBF;
            MojiTaskExec2(4, 5);
            actor[0xB] = 0;
            actor[9]++;
        }
        break;
    case 2:
        func_80116510(actor);
        if (*(s8 *)(D_80122B50 + 0xC) == 1) {
            if (func_80116900() == 0) {
                actor[8] = 2;
                actor[9] = 0;
                actor[0xA] = 0;
            } else {
                actor[9]++;
            }
        }
        break;
    case 3:
        if (*(s32 *)(actor + 0x1C) == 0) {
            MojiTaskExec2(0, 3);
            Sound_fade_request(0x10);
        } else if (*(s32 *)(actor + 0x1C) == 0x78) {
            player[0xBD] |= 0x40;
            actor[9]++;
        }
        (*(s32 *)(actor + 0x1C))++;
        break;
    case 4:
        ((void (*)())Screen_fade_start)(9);
        Sound_call(0x182, 0, 0);
        Sound_call(0x184, 0, 0);
        actor[9]++;
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && func_80042238(player)) {
            if (Moji_flag & 0x8000000) {
                func_80053AA4(0);
                Game_logo_kill(-1);
            }
            player[8] = 3;
            player[9] = 0;
            actor[9]++;
        }
        break;
    case 6:
        if (Moji_flag & 0x800000) {
            func_80053AA4(4);
            Cd_xa_control(0, 1, 0);
        }
        func_8005D87C();
        func_8005D6E8(D_80122B50);
        player[0] &= 0xFE;
        player[0x76] = 0;
        Sce_flag_on(0x606);
        actor[8] = 3;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xB] = 0;
        break;
    }
}

/* Runs the end of the minigame: fades, asks whether to play again, and either restarts it or gives control back. */
void func_80115A24(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    extern u8 *D_80122B50;
    extern s16 Screen_fade_state;
    void Sce_flag_on();
    M2C_UNK Screen_fade_start();
    s32 func_80042238();
    void func_80116510();
    s32 func_80116900();
    M2C_UNK func_8005D87C();
    M2C_UNK func_8005D6E8();

    switch (actor[9]) {
    case 0:
        Sound_call(0x14, 0, 0);
        Sound_call(0x181, 0, 0);
        Screen_fade_start(1);
        actor[9]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            player[0xBD] &= 0xBF;
            MojiTaskExec2(4, 0xC);
            actor[0xB] = 0;
            actor[9]++;
        }
        break;
    case 2:
        func_80116510(actor);
        if (*(s8 *)(D_80122B50 + 0xC) == 1) {
            if (func_80116900() != 0) {
                player[0xBD] |= 0x40;
                actor[9]++;
            } else {
                actor[8] = 2;
                actor[9] = 0;
                actor[0xA] = 0;
            }
        }
        break;
    case 3:
        Screen_fade_start(9);
        Sound_call(0x182, 0, 0);
        actor[9]++;
        break;
    case 4:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && func_80042238(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            actor[9]++;
        }
        break;
    case 5:
        if (Moji_flag & 0x800000) {
            func_80053AA4(4);
            Cd_xa_control(0, 1, 0);
        }
        func_8005D87C();
        func_8005D6E8(D_80122B50);
        player[0] &= 0xFE;
        player[0x76] = 0;
        Sce_flag_on(0x607);
        actor[8] = 3;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xB] = 0;
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80115C24;
typedef struct { s32 x, y, z, pad; } Fixed_80115C24;

typedef struct {
    u8 active;
    u8 unk1;
    u8 kind;
    u8 variant;
    u8 unk4;
    u8 pad05[7];
    u8 step;
    u8 pad0D[7];
    Vec_80115C24 pos;
    Fixed_80115C24 fixed;
    Vec_80115C24 lastPos;
    Fixed_80115C24 lastFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x54 - 0x4A];
    Vec_80115C24 rot;
    Vec_80115C24 lastRot;
    u8 pad64[0x6E - 0x64];
    s16 unk6E;
    u8 pad70[0xAC - 0x70];
    u8 anim;
    u8 lastAnim;
    u8 padAE[2];
    s16 unkB0;
    u8 padB2[0x328 - 0xB2];
    void *owner;
    u8 pad32C[0x3C0 - 0x32C];
    void *leader;
} Actor_80115C24;

typedef struct {
    u8 pad00[8];
    u8 maxLife;
    u8 unk9;
    u8 music;
    u8 refill;
} Stage_80115C24;

typedef struct {
    u8 pad00[0x28];
    Stage_80115C24 *stage;
} Game_80115C24;

/* Sets up the boss: works out its life, then makes the body, and either the marker or the rider that go with it. */
void func_80115C24(u8 *source) {
    extern Game_80115C24 *Actor_param_tbl;
    extern Actor_80115C24 *D_80122B48;
    extern Actor_80115C24 *D_80122B4C;
    extern Actor_80115C24 *D_80122B50;
    extern u8 *Big_actor_alloc();
    extern void func_8005D620();
    extern void func_8005D844();
    Actor_80115C24 *actor;
    Actor_80115C24 *rider;

    D_800C1B6E = Actor_param_tbl->stage->maxLife << 5;
    actor = (Actor_80115C24 *)Actor_alloc();
    if (actor != NULL) {
        actor->active = 1;
        actor->kind = 0xA;
        actor->unk4 = 1;
        actor->variant = source[3];
        actor->pos.x = 0;
        if (source[3] == 0) {
        actor->pos.y = -0x400;
        } else {
        actor->pos.y = -0x400;
        }
        actor->pos.z = 0;
        actor->rot.x = actor->rot.y = actor->rot.z = 0;
        actor->speedX = actor->speedY = actor->speedZ = 0;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->lastPos = actor->pos;
        actor->lastFixed = actor->fixed;
        actor->lastRot = actor->rot;
        actor->owner = source;
        if (actor->variant == 0) {
            D_800C1B6C = D_800C1B6E;
            actor->anim = 0;
            actor->lastAnim = 0xFF;
            actor->step = 0;
        } else {
            s16 *life = &D_800C1B6C;

            *life += Actor_param_tbl->stage->refill << 5;
            if (*life > D_800C1B6E) {
                *life = D_800C1B6E;
            }
            actor->anim = 1;
            actor->lastAnim = 0xFF;
            actor->step = 0x2E;
        }
        D_80122B48 = actor;
    }
    func_8005D844(0, 0, Actor_param_tbl->stage->music);
    if (source[3] == 0) {
        actor = (Actor_80115C24 *)Actor_alloc();
        if (actor != NULL) {
            actor->active = 1;
            actor->kind = 0x66;
            actor->variant = 0;
            actor->pos.x = 0;
            actor->pos.y = -0xC00;
            actor->pos.z = 0x3070;
            actor->rot.x = actor->rot.y = actor->rot.z = 0;
            actor->speedX = actor->speedY = actor->speedZ = 0;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            actor->lastPos = actor->pos;
            actor->lastFixed = actor->fixed;
            actor->lastRot = actor->rot;
            actor->step = 5;
            D_80122B4C = actor;
        }
    } else {
        rider = (Actor_80115C24 *)Big_actor_alloc();
        if (rider != NULL) {
            rider->active = 1;
            if (source[3] == 1) {
                rider->kind = 0x12;
                rider->variant = 1;
                rider->pos.x = 0;
                rider->pos.y = -0x1A00;
                rider->pos.z = 0x600;
                rider->rot.y = 0;
                rider->unkB0 = 0;
                rider->unk6E = 0;
                func_8005D620(rider, 0, 0, 0x60, 0x2C004000);
            } else {
                rider->kind = 0xF;
                rider->variant = 0;
                rider->pos.x = 0;
                rider->pos.y = -0x800;
                rider->pos.z = 0x800;
                rider->rot.y = 0x400;
                rider->unkB0 = 0;
                rider->unk6E = 0;
                func_8005D620(rider, 0, 0, 0x50, 0x2C004080);
            }
            rider->unk4 = 0;
            rider->rot.x = rider->rot.z = 0;
            rider->speedX = rider->speedY = rider->speedZ = 0;
            rider->fixed.x = rider->pos.x << 16;
            rider->fixed.y = rider->pos.y << 16;
            rider->fixed.z = rider->pos.z << 16;
            rider->lastPos = rider->pos;
            rider->lastFixed = rider->fixed;
            rider->lastRot = rider->rot;
            if (rider->kind == 0x12) {
                rider->leader = source;
            }
            D_80122B50 = rider;
        }
    }
}

typedef struct {
    /* 0x000 */ u8 active;
    /* 0x001 */ u8 pad01;
    /* 0x002 */ u8 kind;
    /* 0x003 */ u8 variant;
    /* 0x004 */ u8 group;
    /* 0x005 */ u8 pad05[7];
    /* 0x00C */ u8 number;
    /* 0x00D */ u8 slot;
    /* 0x00E */ u8 count;
    /* 0x00F */ u8 flags;
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ s16 x;
    /* 0x016 */ s16 y;
    /* 0x018 */ s16 z;
    /* 0x01A */ u8 pad1A[2];
    /* 0x01C */ s32 fixedX;
    /* 0x020 */ s32 fixedY;
    /* 0x024 */ s32 fixedZ;
    /* 0x028 */ u8 pad28[0x2C];
    /* 0x054 */ s16 rotX;
    /* 0x056 */ s16 rotY;
    /* 0x058 */ s16 rotZ;
    /* 0x05A */ u8 pad5A[0x2AE];
    /* 0x308 */ void *parent;
} Actor_8011606C;

extern Actor_8011606C *D_80122B54[];

/* Spawns the five actors of a group in a V before their parent and lists them. */
void func_8011606C(void *parent) {
    s8 i;
    Actor_8011606C *actor;

    i = 0;
    do {
        actor = (Actor_8011606C *)Actor_alloc();
        if (actor != NULL) {
            actor->active = 1;
            actor->kind = 0x32;
            actor->variant = 0;
            actor->group = 3;
            actor->number = i;
            actor->slot = i;
            actor->count = 5;
            actor->flags = 0;
            switch (i) {
            case 3:
                actor->x = -0x400;
                actor->z = 0x2600;
                break;
            case 1:
                actor->x = -0x200;
                actor->z = 0x2300;
                break;
            case 0:
                actor->x = 0;
                actor->z = 0x2000;
                break;
            case 2:
                actor->x = 0x200;
                actor->z = 0x2300;
                break;
            case 4:
                actor->x = 0x400;
                actor->z = 0x2600;
                break;
            }
            actor->y = -0x880;
            actor->rotZ = 0;
            actor->rotY = 0;
            actor->rotX = 0;
            actor->parent = parent;
            actor->fixedX = actor->x << 16;
            actor->fixedY = actor->y << 16;
            actor->fixedZ = actor->z << 16;
            D_80122B54[i] = actor;
        }
        i++;
    } while (i < 5);
}

typedef struct {
    u8 pad00[9];
    u8 routine, step;
    u8 pad0B[3];
    u8 skipped;
    u8 pad0F[0xD];
    s32 frame;
} Scene_801161C8;

typedef struct {
    u8 pad00[0xC];
    u8 delay;
    u8 pad0D[0x9F];
    u8 anim, prevAnim;
} Actor_801161C8;

typedef struct {
    u16 held;
} Pad_801161C8;

/* Runs the opening of a scene with its sound cues, lets the player skip it, then hands control back. */
void func_801161C8(void *arg) {
    extern u16 Pad_script_held;
    extern Actor_801161C8 *D_80122B48;
    extern s16 Screen_fade_state;
    M2C_UNK Screen_fade_start(M2C_UNK);
    s32 Sce_skip_check();
    M2C_UNK func_80042314(void *);
    Scene_801161C8 *scene = arg;
    u8 *player = (u8 *)&Player_work;

    if (scene->step < 3 && Sce_skip_check() != 0) {
        if (Moji_flag & 0x8000000) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
        }
        Sound_voice_off(0x11);
        D_80122B48->anim = 1;
        D_80122B48->prevAnim = 0xFF;
        D_80122B48->delay = 0x2E;
        Screen_fade_start(9);
        scene->skipped = 1;
        scene->step = 3;
    }
    switch (scene->step) {
    case 0:
        ((Pad_801161C8 *)&Pad_script_held)->held = 0;
        scene->frame++;
        if (scene->frame == 6) {
            MojiTaskExec2(0, 1);
        } else if (scene->frame == 0xA) {
            Sound_call(0x19E, 0, 0);
        } else if (scene->frame == 0x28) {
            scene->step++;
        }
        break;
    case 1:
        ((Pad_801161C8 *)&Pad_script_held)->held = *(u16 *)(player + 0x126) | *(u16 *)(player + 0x13E) | *(u16 *)(player + 0x140);
        if (++scene->frame == 0x6C) {
            scene->step++;
        }
        break;
    case 2:
        ((Pad_801161C8 *)&Pad_script_held)->held = 0;
        scene->frame++;
        if (scene->frame == 0xA0) {
            Sound_call(0x19F, 0, 0);
        } else if (scene->frame == 0xB4) {
            D_80122B48->anim = 1;
            D_80122B48->prevAnim = 0xFF;
            D_80122B48->delay = 0;
        } else if (scene->frame == 0x140) {
            scene->step = 6;
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            ((Pad_801161C8 *)&Pad_script_held)->held = 0;
            scene->frame = 0;
            scene->skipped = 2;
            scene->step++;
        }
        break;
    case 4:
        if (++scene->frame == 0xF) {
            Screen_fade_start(1);
            scene->frame = 0;
            scene->step++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    case 6:
        if (Moji_flag & 0x8000000) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0);
        Sound_call(0x182, 0, 0);
        scene->step++;
        break;
    case 7:
        if (!(Moji_flag & 0x8000000)) {
            scene->step++;
        }
        break;
    case 8:
        func_80042314(player);
        Sound_call(0x12, 0, 0);
        Sound_call(0x19F, 0, 0);
        Sound_call(0x181, 0, 0);
        scene->frame = 0;
        scene->step = 0;
        scene->routine++;
        break;
    }
}

/* Shows one message each time the boss drops below 3/4, 1/2 and 1/4 of full life, and ends the fight at zero. */
void func_80116510(u8 *actor) {
    u16 life = D_800C1B6C;
    u16 full = D_800C1B6E;

    switch (actor[0xB]) {
    case 0:
        if ((s16)life > (s16)full / 4 * 3) {
            actor[0xB] = 1;
        } else if ((s16)life > (s16)full / 2) {
            actor[0xB] = 2;
        } else if ((s16)life > (s16)full / 4) {
            actor[0xB] = 3;
        } else {
            actor[0xB] = 5;
        }
        break;
    case 1:
        if ((s16)life <= (s16)full / 4 * 3) {
            MojiTaskExec2(4, 0xD);
            actor[0xB] = 4;
        }
        break;
    case 2:
        if ((s16)life <= (s16)full / 2) {
            MojiTaskExec2(4, 0xE);
            actor[0xB] = 4;
        }
        break;
    case 3:
        if ((s16)life <= (s16)full / 4) {
            MojiTaskExec2(4, 0xF);
            actor[0xB] = 4;
        }
        break;
    case 4:
        if (!(Moji_flag & 0x800000)) {
            actor[0xB] = 0;
        }
        break;
    case 5:
        break;
    }
    if (life == 0) {
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
    }
}

/* One of the five parts of the formation. */
typedef struct {
    /* 0x00 */ u8 pad00[0xD];
    /* 0x0D */ s8 order;
    /* 0x0E */ s8 formation;
    /* 0x0F */ s8 locked;
} Part_801166C8;

/* Counts the parts whose bit is clear and hands the remaining ones their new order and formation. */
s32 func_801166C8(u8 *actor) {
    extern u8 *D_80122B4C;
    s8 i;
    s8 count;
    s8 order;

    for (i = 0, count = 0; i < 5; i++) {
        if (!((*(s8 *)(actor + 0xC) >> i) & 1)) {
            count++;
        }
    }
    switch (count) {
    case 0:
        Sound_call(0x183, 0, 0);
        D_80122B4C[0xC] = 0;
        return 1;
    case 1:
        for (i = 0; i < 5; i++) {
            if (!((*(s8 *)(actor + 0xC) >> i) & 1) && ((Part_801166C8 **)D_80122B54)[i]->locked == 0) {
                ((Part_801166C8 **)D_80122B54)[i]->order = 0;
                ((Part_801166C8 **)D_80122B54)[i]->formation = 1;
                ((Part_801166C8 **)D_80122B54)[i]->locked = 1;
            }
        }
        actor[0xF] = 0;
        break;
    case 2:
        for (i = 0, order = 0; i < 5; i++) {
            if (!((*(s8 *)(actor + 0xC) >> i) & 1) && ((Part_801166C8 **)D_80122B54)[i]->locked == 0) {
                ((Part_801166C8 **)D_80122B54)[i]->order = order;
                ((Part_801166C8 **)D_80122B54)[i]->formation = 2;
                ((Part_801166C8 **)D_80122B54)[i]->locked = 1;
                order++;
            }
        }
        actor[0xF] = 2;
        break;
    default:
        for (i = 0, order = 0; i < 5; i++) {
            if (!((*(s8 *)(actor + 0xC) >> i) & 1)) {
                ((Part_801166C8 **)D_80122B54)[i]->order = order;
                ((Part_801166C8 **)D_80122B54)[i]->formation = count;
                order++;
            }
        }
        break;
    }
    D_80122B4C[0xC] = count;
    return 0;
}

extern u16 Game_stage_vars;

/* Takes the pending value when one is waiting. */
s32 func_80116900(void) {
    if (D_800C1B6C > 0) {
        Game_stage_vars = 0xFFFF;
        return 1;
    }
    return 0;
}

/* Runs the routine for the variant byte. */
void Eve_work1B_main(u8 *obj) {
    D_8011C648[obj[0x3]](obj);
}

/* Scrolls a strip of primitives sideways, wrapping it once it has passed the edge.
 * Both arms of the test of actor are the same: it only keeps the address in a variable of its
 * own before it is copied to scroll, as in the original. */
void func_8011696C(u8 *actor) {
    extern s16 D_800C1C86;
    u16 *strip;
    s16 *scroll;
    s16 *first;
    s32 edge = 0x200;

    if (actor[8] == 0) {
        first = &D_800C1C86;
        if (*first == 0) {
            *first = -0x200;
            strip = (u16 *)0x8015C010;
        down:
            if (*(s32 *)(strip + 2) != 0) {
                *strip -= 0x200;
                strip += 6;
                goto down;
            }
        }
        actor[8]++;
    } else {
        s16 *offset;

        if (actor != NULL) {
            strip = NULL;
            offset = &D_800C1C86;
        } else {
            strip = NULL;
            offset = &D_800C1C86;
        }
        scroll = offset;
        *scroll += 0x40;
        strip = (u16 *)0x8015C010;
    up:
        if (*(s32 *)(strip + 2) != 0) {
            if (*scroll == edge) {
                *strip -= 0x3C0;
            } else {
                *strip += 0x40;
            }
            strip += 6;
            goto up;
        }
        scroll = &D_800C1C86;
        if (*scroll == 0x200) {
            *scroll = -0x200;
        }
    }
}

/* Scrolls every queued record by the pending offset, clears it and closes the event work. */
void func_80116A64(u8 *work) {
    typedef struct { u16 x, y; s32 live; s32 pad8; } Record_80116A64;
    extern u16 D_800C1C86;
    void Close_EVE_WORK();
    u16 *shift = &D_800C1C86;
    Record_80116A64 *record = (Record_80116A64 *)0x8015C010;

next:
    if (record->live != 0) {
        record->x -= *shift;
        record++;
        goto next;
    }
    D_800C1C86 = 0;
    Close_EVE_WORK(work);
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene34_main(u8 *scene) {
    D_80121230[scene[0x4]](scene);
}

extern u8 Player_place_anim;
extern M2C_UNK *Sce_camera_script;
extern s16 Screen_fade_state;
extern s8 Player_mode, Player_action, D_800B5224, D_800B5226;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed, Player_place_y_fixed, Player_place_z_fixed;
extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_rot_x, Player_place_heading, Player_place_rot_z;
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Cd_xa_play(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_80042238(void *);
extern s8 Bg_layers;
extern s8 D_800BBAC8;
extern s16 D_800BBAB0, D_800BBAE8;
extern M2C_UNK D_8012123C;
extern M2C_UNK D_80121318, D_80121368, D_801218D0, D_801218E0;
s32 Cd_reading_check();
M2C_UNK Sce_cue_reset();
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Scene step: load its pictures, place the player, then swap to the second set. */
void func_80116B04(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        work[0xA] = 0x80;
        *(s32 *)(work + 0xC) = 0;
        Sce_camera_script = &D_80121318;
        *(M2C_UNK **)(work + 0xA4) = &D_801218D0;
        Sce_actor_spawn(&D_8012123C);
        Sce_actor_spawn(&D_8012123C + 5);
        func_80117BEC(0, 0);
        D_800BBAB0 = 0;
        Bg_layers = 3;
        func_80117BEC(1, 1);
        D_800BBAE8 = 0;
        D_800BBAC8 = 3;
        work[5]++;
        break;
    case 1:
        if (func_80042238(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            D_800B5226 = 0;
            D_800B5224 = 0;
            Player_place_x = 0;
            Player_place_y = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_y_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0;
            Player_place_rot_z = 0;
            Player_place_anim = 0x30;
            Player_status_flag |= 0x10;
            *player &= 0xFD;
            work[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20010002);
            work[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &D_80121368;
            *(M2C_UNK **)(work + 0xA4) = &D_801218E0;
            D_800BBAB0 = 0x8C;
            D_800BBAE8 = -0x3C;
            work[0xA] &= 1;
            work[5] = 0;
            work[6] = 0;
            work[7] = 0;
            work[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        work[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Runs the actor's handler and ends the state once it is done. */
void func_80116D94(u8 *actor) {
    if (actor[8] == 0xFF) {
        Screen_fade_start(0x14);
        actor[5] = 0;
        actor[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
        if (Sce_skip_check() != 0 || actor[0xA] == 1) {
            Screen_fade_start(8);
            actor[5] = 0;
            actor[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s8 Camera_mode;
extern s8 Player_mode;
extern s8 Player_action;
extern s8 D_800B5226;
extern s8 D_800B5318;
extern s8 D_800B5319;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Leaves this room: parks the player at the door, fades out, then requests the next area. */
void func_80116E28(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Bg_layers = 0;
            D_800BBAC8 = 0;
            Obj_work_flag_change(0x5E, 0x80);
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -0x5C1;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_y_fixed = 0xFA3F0000;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            Player_status_flag |= 0x10;
            Cd_xa_control(0, 1, 0);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            work[5]++;
        }
        break;
    case 1:
        func_80042314(player);
        D_800B5226 = 0;
        Player_status_flag |= 0x40;
        *player &= ~3;
        work[5]++;
        break;
    case 2:
        Area_change_state = -1;
        Area_change_stage_no = 0x17;
        Area_change_area_no = 3;
        Area_change_pos_y = -0x5C1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        work[0] = 0;
        break;
    }
    if (work[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

extern s8 D_800BBABF;

/* Starts the scene's actors on their next action at three set times. */
void func_80117058(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0x186:
        (*(u8 **)(scene + 0x28))[0xC] = 1;
        D_800BBABF = 2;
        break;
    case 0x1E0:
        (*(u8 **)(scene + 0x24))[0xC] = 1;
        break;
    case 0x212:
        (*(u8 **)(scene + 0x28))[0xC] = 2;
        break;
    }
}

M2C_UNK Big_actor_free(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
void func_80117AA4(s32 index);
void func_80117B08(u8 *actor);

/* Scene timeline: changes room set-up and places the player, then changes the player's pose by frame. */
void func_801170D4(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(work + 0x10)) {
    case 0:
        func_80117A40(0, 1);
        break;
    case 1:
        D_800BBAC8 = 0;
        func_80117BEC(5, 0);
        Bg_layers = 3;
        D_800BBABF = 6;
        Actor_free(*(s32 *)(work + 0x24));
        Big_actor_free(*(s32 *)(work + 0x28));
        Player_place_anim = 0x80;
        Player_place_x = -0x1A4;
        Player_place_y = 0x14;
        Player_place_z = -0x12C;
        Player_place_x_fixed = -0x1A4 << 16;
        Player_place_y_fixed = 0x14 << 16;
        Player_place_z_fixed = -0x12C << 16;
        Player_place_rot_x = 0;
        Player_place_heading = 0x400;
        Player_place_rot_z = 0;
        player[0] |= 2;
        func_80117AA4(0);
        break;
    case 0xF:
        func_80117AA4(1);
        break;
    case 0x1E:
        func_80117AA4(1);
        break;
    case 0x32:
        func_80117AA4(2);
        break;
    case 0x46:
        func_80117AA4(0);
        break;
    }
    func_80117B08(player);
}

extern M2C_UNK D_80121278;

/* At step 0, frees the player and starts the next part of the event. */
void func_80117264(u8 *event) {
    u8 *player;

    if (*(s32 *)(event + 0x10) == 0) {
        player = (u8 *)&Player_work;
        Bg_layers = 0;
        player[0] &= 0xFD;
        Sce_actor_spawn(&D_80121278);
        func_80117A40(0, 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801172C0(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xD) + 1);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBAC8;
extern s8 D_800BBAF7;
extern M2C_UNK D_801212DC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801172F4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(1, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        Sce_actor_spawn(&D_801212DC);
        func_80117A40(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121278;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117370(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        Sce_actor_spawn(&D_80121278);
        func_80117A40(0, 2);
    }
}

M2C_UNK Big_actor_free(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801173C4(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 |= 2;
        func_80117A40(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Actor_free(s32);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 Bg_layers;
extern M2C_UNK D_8012123C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117420(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        func_80117BEC(2, 1);
        D_800BBAC8 = 3;
        Actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Sce_actor_spawn(&D_8012123C);
    }
}

/* Starts the room's timed sequence and shakes the view while it runs. */
void func_8011748C(u8 *scene) {
    extern s8 Bg_layers;
    extern s8 D_800BBABF;
    extern s8 D_800BBAC8;
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Actor_free(s32);
    M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
    M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
    extern s32 D_800BC7D4;
    extern u8 D_801212F0[];
    extern s16 D_80121978[];

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        D_800BBAC8 = 0;
        func_80117BEC(3, 0);
        Bg_layers = 3;
        D_800BBABF = 6;
        Actor_free(*(s32 *)(scene + 0x24));
        ((void (*)(void *))Sce_actor_spawn)(D_801212F0);
        ((void (*)(void *))Sce_actor_spawn)(D_801212F0 + 0x14);
        func_80117A40(0, 1);
        break;
    case 0x1E:
        scene[6]++;
        break;
    case 0x50:
        scene[6] = 0;
        D_800BC7D4 = 0;
        break;
    }
    if (scene[6] != 0) {
        D_800BC7D4 = D_80121978[*(u16 *)0x1F800002 & 3] << 16;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Actor_free(s32);
M2C_UNK Big_actor_free(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801175B4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xC, 0);
        func_80117BEC(6, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        Actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Sce_actor_spawn(&D_8012123C);
        func_80117A40(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Actor_free(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117648(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 0;
        Actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        Sce_actor_spawn(&D_80121278);
        func_80117A40(0, 2);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121250;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801176A8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xD, 0);
        Bg_layers = 3;
        func_80117BEC(7, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        Sce_actor_spawn(&D_80121250);
        func_80117A40(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBABF;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117740(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(8, 0);
        Bg_layers = 3;
        D_800BBABF = 2;
        func_80117BEC(9, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Sce_actor_spawn(&D_8012123C);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x7C) {
        D_800BBABF = 6;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801177F0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117830(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xB, 0);
        Bg_layers = 3;
        D_800BBABF = 2;
        func_80117BEC(0xA, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        Sce_actor_spawn(&D_80121250);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x7A) {
        D_800BBABF = 6;
    }
}

M2C_UNK Actor_free(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801178EC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        Actor_free(M2C_FIELD(arg0, s32 *, 0x24));
    }
}

/* On the first frame, loads the five scene models and starts the sequence. */
void func_80117948(void *arg0) {
    u8 *actor = arg0;

    if (*(s32 *)(actor + 0x10) == 0) {
        Big_actor_free(*(s32 *)(actor + 0x28));
        Sce_actor_spawn((M2C_UNK *)&D_80121278);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x14));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x28));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x3C));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x50));
        func_80117A40(0, 2);
    }
}

M2C_UNK Actor_free(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801179C0(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Actor_free(M2C_FIELD(arg0, s32 *, 0x2C));
        Actor_free(M2C_FIELD(arg0, s32 *, 0x30));
        Actor_free(M2C_FIELD(arg0, s32 *, 0x34));
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 6;
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xD) + 1);
    }
}

// Sets up the fixed camera for this room shot.
M2C_UNK func_80117A40(M2C_UNK unused, M2C_UNK mode) {
    extern s8 Area_change_state;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;

    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_area_no = mode;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
}

#include "stage_script_cursors.h"

extern s32 D_801219B0[];
extern s32 D_801219BC[];
extern ScriptCursors D_80122B68;

/* Selects a pair of scripts and clears their cursors. */
void func_80117AA4(s32 index) {
    D_80122B68.b68 = D_80122B68.b69 = D_80122B68.b6A = 0;
    D_80122B68.first = D_801219B0[index];
    D_80122B68.b6B = D_80122B68.b6C = D_80122B68.b6D = 0;
    D_80122B68.second = D_801219BC[index];
}

#include "stage_face_script_st17.h"

/* Advances the two face animation tracks and copies their frames to the actor. */
void func_80117B08(u8 *actor) {
    FaceScript *face = (FaceScript *)&D_80122B68;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    actor[0x168] = face->track[0].frame;
    actor[0x169] = face->track[1].frame;
}

/* Loads one camera slot from the preset table. */
M2C_UNK func_80117BEC(s32 presetArg, s32 slotArg) {
    typedef struct { u16 x, y; } Pair_80117BEC;
    typedef struct { s32 x, y; } Long_80117BEC;
    extern s16 D_800BBAB0, D_800BBAE8;
    extern u8 D_800BBA94[], D_800BBA9C[], D_800BBAA8[], D_800BBAB2[];
    extern u16 D_801219C8[][4];
    s8 slot = slotArg;
    s8 preset = presetArg;
    s32 at = slot * 56;

    *(s32 *)(D_800BBA94 + at) = (*(u16 *)(D_800BBA9C + at) = D_801219C8[preset][0]) << 16;
    *(Pair_80117BEC *)(D_800BBAA8 + at) = *(Pair_80117BEC *)(D_800BBAA8 - 0xC + at);
    *(Long_80117BEC *)(D_800BBAA8 - 8 + at) = *(Long_80117BEC *)(D_800BBAA8 - 0x14 + at);
    *(u16 *)((u8 *)&D_800BBAB0 + at) = D_801219C8[preset][1];
    *(u16 *)(D_800BBAB2 + at) = D_801219C8[preset][2];
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene35_main(u8 *scene) {
    D_80121A38[scene[0x4]](scene);
}

extern s32 D_800B5270;
extern M2C_UNK D_80121A44, D_80121ABC, D_80121B08;

/* Scene step: load its pictures, put the player at the wall and start it. */
void func_80117CEC(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_80121ABC;
        *(M2C_UNK **)(work + 0xA4) = &D_80121B08;
        *(s32 *)(work + 0xC) = 0;
        Sce_actor_spawn(&D_80121A44);
        Sce_actor_spawn(&D_80121A44 + 5);
        work[0xA] = 0x80;
        work[5]++;
        break;
    case 1:
        if (func_80042238(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            D_800B5226 = 1;
            D_800B5224 = 0;
            Player_status_flag |= 0x10;
            *player |= 3;
            D_800B5270 = *(s32 *)(work + 0x28);
            Player_place_x = 0;
            Player_place_y = -0x5C1;
            Player_place_z = -0x100;
            Player_place_x_fixed = 0;
            Player_place_y_fixed = -0x5C10000;
            Player_place_z_fixed = -0x1000000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x400;
            Player_place_rot_z = 0;
            Player_place_anim = 0x30;
            work[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20010003);
            work[5] = 0;
            work[6] = 0;
            work[7] = 0;
            work[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        work[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Screen_fade_start(M2C_UNK);
extern M2C_UNK D_80121B18[];
extern u8 D_80121F08[];

/* Runs a cutscene script: sets it up, plays it each frame, and moves on when it ends or is skipped. */
void func_80117EFC(u8 *scene) {
    u8 flags;

    switch (scene[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = D_80121B18;
            *(u8 **)(scene + 0xA4) = D_80121F08;
            Screen_fade_start(1);
            scene[5] = 1;
        }
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene[0xA] &= 0x7F;
            scene[5]++;
        }
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        flags = scene[0xA];
        if (!(flags & 0x80) && (flags & 1)) {
            scene[0xA] = flags | 2;
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    case 3:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        Sce_camera_move();
        break;
    case 4:
        if (scene[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
            flags = scene[0xA];
            if (!(flags & 0x80) && (flags & 1)) {
                Screen_fade_start(8);
                scene[5] = 0;
                scene[4]++;
            }
        } else {
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_cue_update();
}

M2C_UNK Cd_read_comb();
s32 Cd_read_sync2();

/* Leaves this room, first loading the next area's data from disc when bit 1 of the option byte is set. */
void func_801180B4(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -0x5C1;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_y_fixed = 0xFA3F0000;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            Player_status_flag |= 0x10;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            if (work[0xA] & 2) {
                Cd_read_comb(0xB0);
            }
            work[5]++;
        }
        break;
    case 1:
        func_80042314(player);
        D_800B5226 = 0;
        *player &= ~3;
        Obj_work_flag_change(0x5E, 0x80);
        if (work[0xA] & 2) {
            work[5] = 2;
        } else {
            work[5] = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            work[5]++;
        }
        break;
    case 3:
        Area_change_state = -1;
        Area_change_stage_no = 0x17;
        Area_change_area_no = 3;
        Area_change_pos_y = -0x5C1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        Player_status_flag |= 0x40;
        work[0] = 0;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118310(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 2;
    }
}

void func_80118B44(s32 index);
void func_80118B7C(s32 index);
s32 func_80118BB4();

/* Places the scene's two actors and the saved player position at the start,
   changes the camera 30 frames in, and updates the scene each frame. */
void func_80118340(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *obj = *(u8 **)(scene + 0x28);
        u8 *other;

        *(s16 *)(obj + 0x14) = 0;
        *(s16 *)(obj + 0x16) = -0x400;
        *(s16 *)(obj + 0x18) = 0;
        *(s32 *)(obj + 0x1C) = 0;
        *(s32 *)(obj + 0x20) = -0x4000000;
        *(s32 *)(obj + 0x24) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x56) = 0;
        *(s16 *)(obj + 0x58) = 0;
        obj[8] = 3;
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = 0;
        Player_place_y = -0x5C1;
        Player_place_z = -0x100;
        Player_place_x_fixed = 0;
        Player_place_y_fixed = -0x5C10000;
        Player_place_z_fixed = -0x1000000;
        Player_place_rot_x = Player_place_rot_z = 0;
        Player_place_heading = 0x400;
        Player_place_anim = 0x81;
        Player_status_flag |= 0x10;
        func_80118B44(0);
        func_80118B7C(0);
        other = *(u8 **)(scene + 0x24);
        *(s16 *)(other + 0x14) = -0x1000;
        *(s16 *)(other + 0x16) = -0x1400;
        *(s16 *)(other + 0x18) = 0x1000;
        *(s32 *)(other + 0x1C) = -0x10000000;
        *(s32 *)(other + 0x20) = -0x14000000;
        *(s32 *)(other + 0x24) = 0x10000000;
        *(s16 *)(other + 0x54) = 0;
        *(s16 *)(other + 0x56) = 0;
        *(s16 *)(other + 0x58) = 0;
        other[9] = 0;
        scene[0xB] = 0;
        scene[6] = 0;
    } else if (*(s32 *)(scene + 0x10) == 0x1E) {
        func_80118B44(2);
        func_80118B7C(2);
    }
    func_801189F0(scene);
    func_80118BB4(&Player_work);
}

M2C_UNK func_80118BB4(void *);

/* Scene timeline: changes the player's face and mouth by frame, then updates camera and player. */
void func_801184CC(u8 *work) {
    switch (*(s32 *)(work + 0x10)) {
    case 0x19:
        Player_place_anim = 0x82;
        func_80118B7C(3);
        break;
    case 0x23:
        func_80118B44(2);
        func_80118B7C(1);
        break;
    case 0x2D:
        func_80118B7C(3);
        break;
    case 0x41:
        func_80118B7C(1);
        break;
    }
    func_801189F0(work);
    func_80118BB4(&Player_work);
}

extern u8 Player_place_anim;
extern u8 D_80121A6C[];
extern M2C_UNK Area_change_work;
void func_8011896C(M2C_UNK *, s32);

/* Starts the scene's sequences on the first tick and spawns an effect on the second. */
void func_80118578(u8 *work) {
    u8 *effect;

    if (*(s32 *)(work + 0x10) == 0) {
        Player_place_anim = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(work + 0x28) &= ~2;
        **(s8 **)(work + 0x24) &= ~2;
        Sce_actor_spawn((M2C_UNK *)D_80121A6C);
        Sce_actor_spawn((M2C_UNK *)(D_80121A6C + 0x14));
        func_8011896C(&Area_change_work, 1);
    } else if (*(s32 *)(work + 0x10) == 1) {
        effect = Eve_work_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 6;
            effect[0xF] = 0;
        }
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8011864C(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80118654(void) {
}

typedef struct {
    u8 flags;
    u8 pad1[8 - 1];
    u8 routine;
} SceneActor_8011865C;

typedef struct {
    u8 pad0[5];
    u8 phase, step;
    u8 pad7[0xA - 7];
    u8 flags;
    u8 padB[0x10 - 0xB];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    SceneActor_8011865C *first, *second;
    s32 third, fourth;
} Scene_8011865C;

/* Scene step: shows the player and two actors, removes the other two, plays sounds and loads from CD. */
void func_8011865C(Scene_8011865C *scene) {
    if (scene->timer == 0) {
        scene->step = 0;
    }
    switch (scene->step) {
    case 0:
        ((SceneActor_8011865C *)&Player_work)->flags |= 2;
        scene->second->flags |= 2;
        scene->second->routine = 4;
        scene->first->flags |= 2;
        Big_actor_free(scene->third);
        Actor_free(scene->fourth);
        scene->third = 0;
        scene->fourth = 0;
        func_8011896C(&Area_change_work, 3);
        scene->flags |= 0x80;
        Sound_call(0x181, 0, 0);
        Sound_call(0x183, 0, 0);
        scene->step++;
        break;
    case 1:
        if (scene->timer == 0x14) {
            Cd_read_comb(0xB0);
            scene->phase = 3;
            scene->step++;
        }
        break;
    case 2:
        if (scene->timer == 0x5A) {
            scene->step++;
        }
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010004);
            scene->step++;
        }
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            Sound_call(0x182, 0, 0);
            Sound_call(0x184, 0, 0);
            scene->step = 0;
            Sce_cue_next();
        }
        break;
    }
}

extern M2C_UNK D_80121A94;

/* At step 1, frees the player and the actor and starts the next part of the
 * event. */
void func_80118818(u8 *event) {
    if (*(s32 *)(event + 0x10) == 1) {
        event[5] = 4;
        event[0xA] &= 0x7F;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(event + 0x28) &= ~2;
        Big_actor_free(*(s32 *)(event + 0x24));
        Sce_actor_spawn(&D_80121A94);
        func_8011896C(&Area_change_work, 2);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801188B0(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801188B8(void) {
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80121AA8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801188C0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80121AA8);
    }
}

M2C_UNK Big_actor_free(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801188F8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x38));
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011892C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x154) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        Screen_fade_start(0xA);
    }
}

/* Queues a scene change to the given room from the current position. */
void func_8011896C(M2C_UNK *unused, s32 room) {
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_heading;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;

    Area_change_area_no = room;
    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = (u16)Player_place_x;
    Area_change_pos_y = (u16)Player_place_y;
    Area_change_pos_z = (u16)Player_place_z;
    Area_change_heading = (u16)Player_place_heading;
}

/* Fills the screen with a translucent tile whose brightness ramps up. */
void func_801189F0(void *arg0) {
    typedef struct { u32 addr; u8 r0, g0, b0, code; s16 x0, y0, w, h; } Tile_801189F0;
    extern u8 *Draw_buf_now;
    void SetDrawMode();
    u8 *actor = arg0;
    Tile_801189F0 *tile = *(Tile_801189F0 **)0x1F800070;
    u8 *packet;
    u8 *mode;

    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    tile->code |= 2;
    if (actor[0xB] < 0x1E) {
        tile->r0 = tile->g0 = tile->b0 = actor[0xB];
        actor[0xB]++;
    } else {
        tile->r0 = tile->g0 = tile->b0 = 0x1E;
    }
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x28;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x4F, 0);
    *(u8 **)0x1F800070 += 0x28;
    {
        typedef struct { u32 addr : 24, len : 8; } Link_801189F0;

        ((Link_801189F0 *)tile)->addr = ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr;
        ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr = (u32)tile;
        ((Link_801189F0 *)(packet + 0x28))->addr = ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr;
        ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr = (u32)mode;
    }
}

extern s32 D_80121FBC[];
extern struct { s32 script; s32 pad; s8 a, b, c; } D_80122B78;

/* Selects a script table and resets its three counters. */
void func_80118B44(s32 index) {
    D_80122B78.c = 0;
    D_80122B78.b = 0;
    D_80122B78.a = 0;
    D_80122B78.script = D_80121FBC[index];
}

extern s32 D_80121FCC[];
extern struct { s32 script; u8 pad[3]; s8 a, b, c; } D_80122B7C;

/* Selects a script table and resets its three counters. */
void func_80118B7C(s32 index) {
    D_80122B7C.c = 0;
    D_80122B7C.b = 0;
    D_80122B7C.a = 0;
    D_80122B7C.script = D_80121FCC[index];
}

#include "stage_face_80118bb4.h"
// Steps the two face animation tracks and copies their frames to the actor.
M2C_UNK func_80118BB4(void *arg) {
    u8 *actor = arg;
    Face_80118BB4 *face = (Face_80118BB4 *)&D_80122B78;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    actor[0x168] = face->track[0].frame;
    actor[0x169] = face->track[1].frame;
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene36_main(u8 *scene) {
    D_80121FDC[scene[0x4]](scene);
}

/* Runs the cutscene that places the player, then waits for the message to close. */
void func_80118CD0(u8 *actor) {
    extern u8 D_80121FE8[], D_80121FFC[], D_80122088[], D_801220D4[];
    extern s16 Screen_fade_state;
    extern M2C_UNK *Sce_camera_script;
    M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
    M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 func_80042238(void *);
    M2C_UNK Screen_fade_start(M2C_UNK);
    M2C_UNK Cd_xa_play(M2C_UNK);
    s32 Sce_skip_check();
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    u8 *player = (u8 *)&Player_work;

    switch (actor[5]) {
    case 0:
        ((void (*)(s32, s32))Obj_work_flag_change)(0x5E, 0x80);
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_80122088;
        *(u8 **)(actor + 0xA4) = D_801220D4;
        *(s32 *)(actor + 0xC) = 0;
        ((void (*)(void *))Sce_actor_spawn)(D_80121FE8);
        actor[0xA] = 0x80;
        actor[5]++;
        break;
    case 1:
        ((void (*)(void *))Sce_actor_spawn)(D_80121FFC);
        actor[5]++;
    case 2:
        if (((s32 (*)(void *))func_80042238)(player) != 0) {
            player[8] = 3;
            player[9] = 1;
            player[0x76] = 1;
            player[0x74] = 0;
            player[0xBD] |= 0x10;
            player[0] |= 3;
            *(s32 *)(player + 0xC0) = *(s32 *)(actor + 0x24);
            *(s16 *)(player + 0x43A) = -0x29C1;
            *(s16 *)(player + 0x43C) = -0x100;
            *(s32 *)(player + 0x42C) = 0xD63F0000;
            *(s32 *)(player + 0x430) = 0xFF000000;
            *(s16 *)(player + 0x442) = 0x400;
            *(s16 *)(player + 0x438) = 0;
            *(s32 *)(player + 0x428) = 0;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x444) = 0;
            player[0x448] = 0x30;
            ((void (*)(s32))Screen_fade_start)(1);
            actor[5]++;
        }
        break;
    case 3:
        if (*(s16 *)&Screen_fade_state == 0) {
            ((void (*)(s32))Cd_xa_play)(0x20010006);
            actor[5] = 0;
            actor[6] = 0;
            actor[7] = 0;
            actor[4]++;
        }
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() != 0) {
        actor[0xA] |= 1;
    }
    ((void (*)(void))Sce_camera_move)();
    ((void (*)(void))Sce_cue_update)();
}

extern u8 D_801220E4[];
extern u8 D_80122628[];

/* Loads the scene's script, then runs it each frame until it ends or is skipped. */
void func_80118EC0(u8 *work) {
    extern M2C_UNK *Sce_camera_script;

    switch (work[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check()) {
            Sce_cue_reset();
            Sce_camera_script = (M2C_UNK *)D_801220E4;
            *(u8 **)(work + 0xA4) = D_80122628;
            work[5] = 1;
            work[0xA] &= 0x7F;
        }
        break;
    case 1:
        (*(void (**)(u8 *))(*(u8 **)(work + 0xA4) + 4))(work);
        if (!(work[0xA] & 0x80) && (work[0xA] & 1)) {
            work[0xA] |= 2;
            Screen_fade_start(8);
            work[5] = 0;
            work[4]++;
        }
        Sce_camera_move();
        break;
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(work + 0xA4) + 4))(work);
        Sce_camera_move();
        break;
    case 3:
        if (work[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(work + 0xA4) + 4))(work);
            if (!(work[0xA] & 0x80) && (work[0xA] & 1)) {
                Screen_fade_start(8);
                work[5] = 0;
                work[4]++;
            }
        } else {
            work[5] = 0;
            work[4]++;
        }
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check()) {
        work[0xA] |= 1;
    }
    Sce_cue_update();
}

extern s8 Player_mode, Player_action, D_800B5226;
M2C_UNK Cd_read_comb(M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK func_80042314(void *);

/* End of the scene: put the player back, load the next file and change room. */
void func_80119068(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -0x5C1;
            Player_place_y_fixed = -0x5C10000;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            Player_status_flag |= 0x10;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            if (work[0xA] & 2) {
                Cd_read_comb(0xB1);
            }
            work[5]++;
        }
        break;
    case 1:
        func_80042314(player);
        *player &= 0xFC;
        D_800B5226 = 0;
        Obj_work_flag_change(0x5E, 0x80);
        if (work[0xA] & 2) {
            work[5] = 2;
        } else {
            work[5] = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            work[5]++;
        }
        break;
    case 3:
        Area_change_state = -1;
        Area_change_stage_no = 0x17;
        Area_change_area_no = 3;
        Area_change_pos_y = -0x5C1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        Player_status_flag |= 0x40;
        work[0] = 0;
        break;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801192B4(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801192BC(void) {
}

extern u8 D_80122010[];

/* Starts the scene's sequences on the first tick and spawns an effect on the second. */
void func_801192C4(u8 *work) {
    u8 *effect;

    if (*(s32 *)(work + 0x10) == 0) {
        Player_place_anim = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(work + 0x24) &= ~2;
        **(s8 **)(work + 0x28) &= ~2;
        Sce_actor_spawn((M2C_UNK *)D_80122010);
        Sce_actor_spawn((M2C_UNK *)(D_80122010 + 0x14));
        func_80119838(&Area_change_work, 1);
    } else if (*(s32 *)(work + 0x10) == 1) {
        effect = Eve_work_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 6;
            effect[0xF] = 0;
        }
    }
}

void func_80119838(M2C_UNK *unused, s32 room);

/* Scene script, frame 0: shows the player and two actors and drops the two leftover works. */
void func_80119398(u8 *scene) {
    u8 *actor = *(u8 **)(scene + 0x24);
    u8 *other;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
        actor[0] |= 2;
        actor[8]++;
        other = *(u8 **)(scene + 0x28);
        other[0] |= 2;
        Big_actor_free(*(s32 *)(scene + 0x2C));
        Actor_free(*(s32 *)(scene + 0x30));
        *(s32 *)(scene + 0x2C) = 0;
        *(s32 *)(scene + 0x30) = 0;
        func_80119838(&Area_change_work, 3);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119444(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0x8) = (u8) (M2C_FIELD(temp_v1, u8 *, 0x8) + 1);
    }
}

RODATA_FILE(13);

typedef struct {
    s8 flags;
    u8 pad1[8 - 1];
    u8 routine;
    u8 pad9[0x14 - 9];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
} SceneActor_80119474;

typedef struct {
    u8 pad0[5];
    u8 phase, step;
    u8 pad7[0xA - 7];
    u8 flags;
    u8 padB[0x10 - 0xB];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    SceneActor_80119474 *first, *second;
} Scene_80119474;

/* Scene step: hides the player, places the second actor and loads the next data from CD. */
void func_80119474(Scene_80119474 *scene) {
    SceneActor_80119474 *second;

    switch (scene->step) {
    case 0:
        ((SceneActor_80119474 *)&Player_work)->flags &= ~2;
        scene->first->flags &= ~2;
        scene->first->routine++;
        second = scene->second;
        second->x = -0x1000;
        second->y = -0x2800;
        second->z = 0x400;
        second->fixedX = -0x1000 << 16;
        second->fixedY = -0x2800 << 16;
        second->fixedZ = 0x400 << 16;
        scene->step++;
        break;
    case 1:
        if (scene->timer == 0x50) {
            scene->flags |= 0x80;
            Screen_fade_start(0xE);
            scene->phase = 2;
            scene->step++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(4, 0x80);
            scene->second = 0;
            scene->step++;
        }
        break;
    case 3:
        if (scene->timer >= 0xB4) {
            scene->step++;
        }
        break;
    case 4:
        Cd_read_comb(0xB1);
        scene->step++;
        break;
    case 5:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010007);
            scene->step++;
        }
        break;
    case 6:
        if (Cd_reading_check() != 0) {
            scene->step = 0;
            Screen_fade_start(7);
            Sce_cue_next();
        }
        break;
    }
}

extern M2C_UNK D_80122038;

/* Starts the fade object, then moves the scene on when the fade is over. */
void func_8011961C(u8 *scene) {
    switch (scene[6]) {
    case 0:
        Sce_actor_spawn(&D_80122038);
        scene[6]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene[5] = 3;
            scene[0xA] &= 0x7F;
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
void func_80119838(M2C_UNK *unused, s32 room);
extern M2C_UNK Area_change_work;
extern M2C_UNK D_8012204C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801196A8(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        Sce_actor_spawn(&D_8012204C);
        func_80119838(&Area_change_work, 0);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80122074;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119700(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80122074);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80122060;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119738(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80122060);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80119770(void) {
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Big_actor_free(s32);
void func_80119838(M2C_UNK *unused, s32 room);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119778(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x2C));
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x30));
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x34));
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x16) = -0x100;
        M2C_FIELD(temp_v0, s16 *, 0x14) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x18) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFF000000;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 2);
        func_80119838(&Area_change_work, 3);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xC8) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        Screen_fade_start(0xA);
    }
}

/* Queues a scene change to the given room from the current position. */
void func_80119838(M2C_UNK *unused, s32 room) {
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_heading;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;

    Area_change_area_no = room;
    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = (u16)Player_place_x;
    Area_change_pos_y = (u16)Player_place_y;
    Area_change_pos_z = (u16)Player_place_z;
    Area_change_heading = (u16)Player_place_heading;
}

extern s32 D_801226AC[];
extern s32 D_80122B90;
extern s8 D_80122B88[];

/* Selects a script table and resets its three counters. */
void func_801198BC(s32 index) {
    D_80122B88[2] = 0;
    D_80122B88[1] = 0;
    D_80122B88[0] = 0;
    D_80122B90 = D_801226AC[index];
}

extern s32 D_801226D0[];
extern s32 D_80122B94;
extern s8 D_80122B8B[];

/* Selects a script table and resets its three counters. */
void func_801198F4(s32 index) {
    D_80122B8B[2] = 0;
    D_80122B8B[1] = 0;
    D_80122B8B[0] = 0;
    D_80122B94 = D_801226D0[index];
}

#include "stage_face_pair_b.h"
/* Step both face animation tracks and show their frames on the player. */
void func_8011992C(void) {
    u8 *player = (u8 *) &Player_work;
    FacePairB *face = (FacePairB *) &D_80122B88;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Requests sound sequence `index` of bank 23 and resets the playback state. */
void func_80119A14(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 23;
    Area_change_area_no = index;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

M2C_UNK SetDrawMode(void *, s32, s32, s32, s32);

/* Covers the screen with a see-through tile that flickers between grey and blue-green. */
M2C_UNK func_80119A78() {
    FlashTile *tile;
    u8 *packet;
    u8 *mode;
    u16 frame;

    tile = *(FlashTile **)0x1F800070;
    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    frame = *(u16 *)0x1F800002;
    if (frame & 0x10) {
        if (frame & 7) {
            tile->r0 = 0;
        } else {
            tile->r0 = 0x64;
        }
    } else {
        if (frame & 3) {
            tile->r0 = 0;
        } else {
            tile->r0 = 0x64;
        }
    }
    tile->g0 = 0x64;
    tile->b0 = 0x64;
    tile->code |= 2;
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x28;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x4F, 0);
    *(u8 **)0x1F800070 += 0x28;
    ((PrimLink *)tile)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tile;
    ((PrimLink *)(packet + 0x28))->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80119BD4(void) {
}

typedef struct { s16 x, y, z, pad; } Vec_80119BDC;
extern M2C_UNK D_801226F0;
extern Vec_80119BDC D_80122A04[];
M2C_UNK func_80119A78();

/* Runs the steps of the event: hides the actor, spawns three effects, then
 * moves the second actor on twice. */
void func_80119BDC(u8 *event) {
    switch (*(s32 *)(event + 0x10)) {
    case 0:
        func_80119A14(0);
        **(u8 **)(event + 0x24) &= 0xFD;
        (*(u8 **)(event + 0x24))[8]++;
        Sce_actor_spawn(&D_801226F0);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        func_80105530((M2C_UNK *)&D_80122A04[0], 4, 1, 0x14, -3, 0);
        func_80105530((M2C_UNK *)&D_80122A04[1], 5, 2, 0x14, -4, 0);
        func_80105530((M2C_UNK *)&D_80122A04[2], 0xA, 3, 0x14, -6, 0);
        break;
    case 0x15:
    case 0x1F:
        (*(u8 **)(event + 0x28))[8]++;
        break;
    }
    func_80119A78();
}

/* Opens the event's message, then shows its two effects a step later. */
void func_80119D28(u8 *scene) {
    extern u8 D_80122704[];
    extern u8 D_80122A1C[];

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Big_actor_free(*(s32 *)(scene + 0x28));
        ((void (*)(void *))Sce_actor_spawn)(D_80122704);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        ((void (*)(void *, s32, s32, s32, s32, s32))func_80105530)(D_80122A1C, 0xA, 3, 0x14, -5, 0);
        ((void (*)(void *, s32, s32, s32, s32, s32))func_80105530)(D_80122A1C + 8, 5, 1, 0x14, -6, 0);
        break;
    case 2:
        break;
    }
    func_80119A78();
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK func_80105530(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK func_80119A78();
extern M2C_UNK D_80122718;
extern M2C_UNK D_80122A2C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119DE8(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0:
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x2C));
        Sce_actor_spawn(&D_80122718);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        func_80105530(&D_80122A2C, 0xA, 3, 0x14, -5, 0);
        break;
    case 20:
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, u8 *, 8) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 8) + 1);
        break;
    }
    func_80119A78();
}

/* Runs the four stages of the hand-over scene for this actor. */
void func_80119EB8(void *arg0) {
    extern s32 D_80122B98;
    extern s16 Screen_fade_state;
    extern u8 D_80122740[];
    void Sce_cue_next();
    u8 *actor = arg0;

    switch (actor[6]) {
    case 0:
        Big_actor_free(*(s32 *)(actor + 0x30));
        func_80119A14(3);
        **(u8 **)(actor + 0x24) |= 2;
        (*(u8 **)(actor + 0x24))[8]++;
        Obj_work_flag_change(0x60, 0x80);
        actor[6]++;
        break;
    case 1:
        if (*(s32 *)(actor + 0x10) == 0xAA) {
            D_80122B98 |= 0x80;
            Screen_fade_start(0xF);
            actor[6]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Big_actor_free(*(s32 *)(actor + 0x24));
            actor[0xA] = 0x1E;
            actor[6]++;
        }
        break;
    case 3:
        if (actor[0xA] != 0) {
            actor[0xA]--;
        } else {
            Sce_actor_spawn((M2C_UNK *)D_80122740);
            Sce_actor_spawn((M2C_UNK *)(D_80122740 + 0x14));
            Screen_fade_start(7);
            actor[6] = 0;
            Sce_cue_next();
        }
        break;
    }
}

// Sets up the boss room: camera, player flags and effects, then waits for the fade.
void func_8011A030(u8 *actor) {
    extern s32 D_80122B98;
    extern s16 Screen_fade_state;
    extern s8 Player_mode, Player_action, D_800B5224, D_800B5226;
    extern u8 Player_status_flag;
    extern s32 D_800B5270;
    extern u8 Player_weapon_right_no;
    extern s32 Player_place_x_fixed, Player_place_y_fixed, Player_place_z_fixed;
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_rot_x, Player_place_heading, Player_place_rot_z;
    extern u8 Player_place_anim;
    extern M2C_UNK Player_work;
    u8 *Effect_alloc(void);
    void func_801198BC(s32);
    void func_801198F4(s32);
    void func_8011992C(void);
    u8 *effect;
    s32 i;

    switch (actor[6]) {
    case 0:
        Player_mode = 3;
        Player_action = i = 1;
        Player_place_x = 0xA40;
        Player_place_y = -0x186B;
        Player_place_z = -0xB3C;
        Player_place_x_fixed = 0xA400000;
        Player_place_y_fixed = 0xE7950000;
        Player_place_z_fixed = 0xF4C40000;
        Player_place_heading = 0x800;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Player_place_anim = 0x84;
        D_800B5226 = i;
        D_800B5224 = 0;
        *(u8 *)&Player_work |= 3;
        Player_status_flag |= 0x10;
        D_800B5270 = *(s32 *)(actor + 0x28);
        Player_weapon_right_no = 0;
        func_801198BC(0);
        func_801198F4(0);
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = i;
            effect[2] = 0x12;
        }
        for (i = 0; i < 9; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 1;
                effect[2] = 0x16;
                effect[0xC] = i;
            }
        }
        actor[6]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            D_80122B98 &= ~0x80;
            actor[6]++;
        }
        break;
    case 2:
        break;
    }
    func_8011992C();
}

/* Steps the boss intro's parts as its timer passes each mark. */
void func_8011A210(u8 *actor) {
    switch (*(s32 *)(actor + 0x10)) {
    case 0:
        (*(u8 **)(actor + 0x28))[8]++;
        (*(u8 **)(actor + 0x2C))[8]++;
        break;
    case 0xA:
        ((void (*)(s32))func_801198BC)(3);
        break;
    case 0x1E:
        (*(u8 **)(actor + 0x2C))[8]++;
        break;
    case 0xA0:
        *(u8 *)&Player_place_anim = 0x83;
        ((void (*)(s32))func_801198BC)(1);
        ((void (*)(s32))func_801198F4)(1);
        break;
    case 0xD2:
        ((void (*)(s32))func_801198BC)(2);
        ((void (*)(s32))func_801198F4)(2);
        break;
    }
    ((void (*)(void))func_8011992C)();
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8011A2F4(void) {
}

extern s32 D_80122B98;
extern u8 D_80122B9C;
extern M2C_UNK D_801226DC, D_80122768, D_801227C4;

/* Scene step: hide the player, load its pictures, wait, then start it. */
void func_8011A2FC(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        *player &= 0xFD;
        D_80122B9C = Player_weapon_right_no;
        Player_weapon_right_no = 0;
        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_80122768;
        *(M2C_UNK **)(work + 0xA4) = &D_801227C4;
        *(s32 *)(work + 0xC) = 0;
        Sce_actor_spawn(&D_801226DC);
        work[5]++;
        break;
    case 1:
        if (func_80042238(player) != 0) {
            Screen_fade_start(1);
            work[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            D_80122B98 = 0;
            Cd_xa_play(0x20010005);
            work[5] = 0;
            work[6] = 0;
            work[7] = 0;
            work[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Cd_reading_check();
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Sce_cue_reset();
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_801227D4;
extern M2C_UNK D_80122A34;
extern s32 D_80122B98;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011A44C(void *arg0) {
    u8 temp_s1;

    temp_s1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_s1) {                              /* irregular */
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &D_801227D4;
            M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80122A34;
            M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
            if ((Sce_skip_check() != 0) && !(D_80122B98 & 0x80)) {
                D_80122B98 = (s32) temp_s1;
                M2C_FIELD(arg0, u8 *, 5) = 0U;
                M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
            }
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
        } else {
            M2C_FIELD(arg0, u8 *, 5) = 0U;
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

void Sce_flag_on();
void Sce_phase_advance();

typedef struct { s8 mode; } Request_8011A574;

/* Fades out, asks for the next area, and gives control back to the player once it has loaded. */
void func_8011A574(u8 *work) {
    switch (work[5]) {
    case 0:
        Cd_xa_control(0, 1, 0);
        work[5]++;
        break;
    case 1:
        Area_change_state = 1;
        Area_change_stage_no = 0x1B;
        Area_change_area_no = 8;
        Area_change_pos = 0x70;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0xD8;
        Area_change_heading = 0xC00;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xA;
        Area_change_fade_in = 2;
        work[5]++;
        break;
    case 2:
        if (((Request_8011A574 *)&Area_change_state)->mode == 2) {
            Draw_scale_1();
            func_80042314(&Player_work);
            D_800B5318 = 0;
            D_800B5319 = 0;
            Camera_mode = 1;
            *(u8 *)&Player_work |= 3;
            Player_weapon_right_no = D_80122B9C;
            Camera_reset();
            ((Request_8011A574 *)&Area_change_state)->mode++;
            Sce_phase_advance();
            Sce_flag_on(0x2A);
            work[0] = 0;
        }
        break;
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene37_main(u8 *scene) {
    D_80122A7C[scene[0x4]](scene);
}
