#include "common.h"
#include "rock_neo/scene_work.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80115370[])(u8 *);
extern void (*D_801166A8[])(u8 *);
extern void (*D_801166B4[])(u8 *);

#include "stage_sprite_def.h"
u8 *Effect00_emitter_spawn(StageSpriteDef *, u8, u8, s16, s32, s32);
extern StageSpriteDef D_80115148[];
extern StageSpriteDef D_80115188[];
extern s32 D_801152E0;
extern u8 D_80115150;
extern u8 D_80115151;
extern s16 D_80115152;
extern s32 D_80115154;
extern u8 D_80115160;
extern u8 D_80115161;
extern s16 D_80115162;
extern s32 D_80115164;
extern u8 D_80115170;
extern u8 D_80115171;
extern s16 D_80115172;
extern s32 D_80115174;
extern u8 D_80115180;
extern u8 D_80115181;
extern s16 D_80115182;
extern s32 D_80115184;
extern u8 D_80115190;
extern u8 D_80115191;
extern s16 D_80115192;
extern s32 D_80115194;
extern u8 D_801151A0;
extern u8 D_801151A1;
extern s16 D_801151A2;
extern s32 D_801151A4;
extern u8 D_801151B0;
extern u8 D_801151B1;
extern s16 D_801151B2;
extern s32 D_801151B4;
extern u8 D_801151C0;
extern u8 D_801151C1;
extern s16 D_801151C2;
extern s32 D_801151C4;
extern u8 *St03_emitter_ptr_tbl[];

/* Spawns one of two sets of four effect 0x00 emitters, keeps their pointers so they can be ended
 * later, and marks that they exist. */
void St03_emitter_set_spawn(s32 set) {
    StageSpriteDef *def;

    D_801152E0 = 1;
    switch (set) {
    case 0:
        def = D_80115148;
        St03_emitter_ptr_tbl[0] = Effect00_emitter_spawn(def, D_80115150, D_80115151, D_80115152, D_80115154, 0);
        St03_emitter_ptr_tbl[1] = Effect00_emitter_spawn(++def, D_80115160, D_80115161, D_80115162, D_80115164, 0);
        St03_emitter_ptr_tbl[2] = Effect00_emitter_spawn(++def, D_80115170, D_80115171, D_80115172, D_80115174, 0);
        St03_emitter_ptr_tbl[3] = Effect00_emitter_spawn(++def, D_80115180, D_80115181, D_80115182, D_80115184, 0);
        break;
    case 1:
        def = D_80115188;
        St03_emitter_ptr_tbl[0] = Effect00_emitter_spawn(def, D_80115190, D_80115191, D_80115192, D_80115194, 0);
        St03_emitter_ptr_tbl[1] = Effect00_emitter_spawn(++def, D_801151A0, D_801151A1, D_801151A2, D_801151A4, 0);
        St03_emitter_ptr_tbl[2] = Effect00_emitter_spawn(++def, D_801151B0, D_801151B1, D_801151B2, D_801151B4, 0);
        St03_emitter_ptr_tbl[3] = Effect00_emitter_spawn(++def, D_801151C0, D_801151C1, D_801151C2, D_801151C4, 0);
        break;
    }
}

/* Sets mode 2 on the four effect 0x00 emitters the area keeps, which makes each free itself. */
void St03_emitter_set_remove(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        St03_emitter_ptr_tbl[i][8] = 2;
    }
}

#include "stage_st03_prop_entry.h"
extern s32 Sce_flag_test(s32);
extern void Sce_flag_on(s32);
extern void Sce_flag_off(s32);
extern void Sce_actor_spawn_unslotted(St03PropEntry *);
extern s8 Game_area_no;
extern u16 D_800C1B72;
extern St03PropEntry D_801151C8[];
extern u8 D_80115364[];
extern u8 D_80115368[];

/* Spawns a group of scene entries. Flags 0x23A and 0x23B hold a level 0 to 3; when the count at
 * 0x800C1B72 reaches 11, 21 or 31 (by level) the level moves on and the count restarts. The level
 * read on entry, and whether the area is 8, decide how many entries are spawned. */
void Actor62_group_spawn(void) {
    s32 level;
    u8 *count;
    u8 start;
    u8 i;

    level = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch ((u8)level) {
    case 0:
        count = (u8 *)&D_800C1B72;
        if (*(u16 *)count >= 0xB) {
            Sce_flag_on(0x23A);
            Sce_flag_off(0x23B);
            *(u16 *)count = 0;
        }
        break;
    case 1:
        count = (u8 *)&D_800C1B72;
        if (*(u16 *)count >= 0x15) {
            Sce_flag_off(0x23A);
            Sce_flag_on(0x23B);
            *(u16 *)count = 0;
        }
        break;
    case 2:
        count = (u8 *)&D_800C1B72;
        if (*(u16 *)count >= 0x1F) {
            Sce_flag_on(0x23A);
            Sce_flag_on(0x23B);
            *(u16 *)count = 0;
        }
        break;
    }
    if (Game_area_no == 8) {
        count = &D_80115368[(u8)level];
        start = 0xA;
    } else {
        count = &D_80115364[(u8)level];
        start = 2;
    }
    for (i = 0; i < *count; i++) {
        Sce_actor_spawn_unslotted(&D_801151C8[start + i]);
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene08_main(SCENE_WORK *scene) {
    D_80115370[scene->step](scene);
}

extern M2C_UNK Player_work;
extern s8 Camera_mode;
extern M2C_UNK *Sce_camera_script;
extern u8 *Sce_actor_set_slot_tbl[];
extern u8 *D_8011CB34[];
extern s32 Moji_flag;
extern s8 D_800C1B11;
extern u8 D_80115FB4[];
extern u8 D_80115FC4[];
extern u8 D_8011600C[];
extern u8 D_80116034[];
s32 Pl_control_take_try(M2C_UNK *);
s32 Sce_skip_check(void);
void MojiTaskExec2(s32, s32);
void MojiTaskKill();
void Sound_call();
void Sound_effect_off_all();
void Cd_xa_control();
void Sce_cue_next();
void Sce_cue_reset();
void Talk_reset();
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Vec_fixed_to_short(void *, void *);
M2C_UNK Pl_control_return(M2C_UNK *);
void Sce_actor_set_spawn(s8 set);
void Sce_actor_set_remove();

typedef struct {
    u8 cmd, sub;
    u8 pad2[2];
    void (*run)(void *);
} Line_80101D54;

typedef struct {
    u8 active;
    u8 pad1[5];
    u8 step, seen;
    u8 pad8[4];
    s32 timer;
    u8 pad10[0x94];
    Line_80101D54 *line;
} Scene_80101D54;

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[3];
    u8 state, pose;
    s16 step;
    u8 padC[0x4A];
    s16 angle;
} Npc_80101D54;

typedef struct {
    u8 pad0[8];
    u8 state, step;
    u8 padA[0xB3];
    u8 lock;
    u8 padBE[0x36A];
    s32 walkTo[4];
    s16 walkPos[4];
    s16 turnX, turnY, turnZ, turnPad;
    u8 action;
} Player_80101D54;

#define TALKING_80101D54 (*(s32 *)&Moji_flag & 0x8000000)

/* Scene 0x08, step 0. Takes over the player once that is possible, puts them on
   a fixed spot, gives two of the spawned characters a new routine (byte 4) and
   shows messages 1 to 4 in turn while the cue list runs. Then it sets flag 3,
   removes the spawned characters and spawns set 0. Once the player is placed,
   the skip button cuts straight to the end (and sets flag 10). */
void Scene08_step0(void *arg) {
    Scene_80101D54 *scene = arg;
    Player_80101D54 *player = (Player_80101D54 *)&Player_work;
    Npc_80101D54 *npc;

    switch (scene->step) {
    case 0:
        scene->step++;
    case 1:
        if (!((s32 (*)(void *))Pl_control_take_try)(player)) {
            break;
        }
        ((void (*)(void))Sce_cue_reset)();
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        *(void **)&Sce_camera_script = &D_80115FC4;
        scene->line = (Line_80101D54 *)&D_80115FB4;
        scene->step++;
    case 2:
        player->state = 3;
        player->step = 1;
        player->walkTo[0] = 0xEE180000;
        player->walkTo[1] = 0xFFFF0000;
        player->walkTo[2] = 0x5970000;
        player->lock |= 0x10;
        ((void (*)(void *, void *))Vec_fixed_to_short)(player->walkTo, player->walkPos);
        player->action = 0x30;
        player->turnX = 0;
        player->turnY = 0;
        player->turnZ = 0;
        npc = *(Npc_80101D54 **)&Sce_actor_set_slot_tbl;
        npc->kind = 2;
        npc->state = 0;
        npc->angle = 0xE77;
        npc = *(Npc_80101D54 **)&D_8011CB34;
        npc->kind = 1;
        npc->state = 0;
        npc->angle = 0xECE;
        scene->step++;
        break;
    case 3:
        if (*(s8 *)&D_800C1B11 != 2) {
            break;
        }
        scene->seen = 1;
        scene->step++;
        ((void (*)(void))Sce_cue_reset)();
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        *(void **)&Sce_camera_script = &D_80116034;
        scene->line = (Line_80101D54 *)&D_8011600C;
    case 4:
        if (scene->line->sub == 1) {
            scene->step++;
            player->walkTo[0] = 0xEE180000;
            player->walkTo[1] = 0xFFFF0000;
            player->walkTo[2] = 0x5970000;
            ((void (*)(void *, void *))Vec_fixed_to_short)(player->walkTo, player->walkPos);
            player->turnY = 0x4E7;
            scene->timer = 0xF;
        }
        break;
    case 5:
        if (--scene->timer < 0) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 1);
            scene->step++;
            npc = *(Npc_80101D54 **)&D_8011CB34;
            npc->pose = 3;
            npc->step = 0;
        }
        break;
    case 6:
        if (TALKING_80101D54) {
            goto wait;
        }
        ((void (*)(s32, s32))MojiTaskExec2)(0, 2);
        scene->step++;
        npc = *(Npc_80101D54 **)&Sce_actor_set_slot_tbl;
        npc->pose = 1;
        npc->step = 0;
        npc = *(Npc_80101D54 **)&D_8011CB34;
        npc->pose = 0;
        npc->step = 0;
    case 7:
        if (TALKING_80101D54) {
            goto wait;
        }
        ((void (*)(void))Sce_cue_next)();
        ((void (*)(s32, s32))MojiTaskExec2)(0, 3);
        scene->step++;
        npc = *(Npc_80101D54 **)&Sce_actor_set_slot_tbl;
        npc->pose = 0;
        npc->step = 0;
        npc = *(Npc_80101D54 **)&D_8011CB34;
        npc->pose = 3;
        npc->step = 0;
    case 8:
        if (TALKING_80101D54) {
            goto wait;
        }
        ((void (*)(void))Sce_cue_next)();
        scene->step++;
        npc = *(Npc_80101D54 **)&D_8011CB34;
        npc->pose = 4;
        npc->step = 0;
    case 9:
    wait:
        if (scene->line->cmd == 0xFF) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 4);
            scene->step++;
        }
        break;
    case 10:
        if (!TALKING_80101D54) {
            scene->timer = 8;
            scene->step++;
        }
        break;
    case 11:
        if (--scene->timer == 0) {
            ((void (*)(void *))Pl_control_return)(player);
            scene->active = 0;
            *(u8 *)&Camera_mode = 1;
            ((void (*)(s32))Sce_flag_on)(3);
            ((void (*)(void))Sce_actor_set_remove)();
            ((void (*)(s32))Sce_actor_set_spawn)(0);
        }
        break;
    }
    if (scene->step >= 2 && scene->line->cmd != 0xFF) {
        scene->line->run(scene);
    }
    if (scene->step >= 3 && scene->step < 11 && ((s32 (*)(void))Sce_skip_check)()) {
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))Talk_reset)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Sound_effect_off_all)();
        ((void (*)(s32, s32, s32))Sound_call)(0x108, 0, 0);
        scene->step = 11;
        scene->timer = 1;
        ((void (*)(s32))Sce_flag_on)(10);
        player->walkTo[0] = 0xEE180000;
        player->walkTo[1] = 0xFFFF0000;
        player->walkTo[2] = 0x5970000;
        ((void (*)(void *, void *))Vec_fixed_to_short)(player->walkTo, player->walkPos);
        player->turnY = 0x4E7;
    }
}
#undef TALKING_80101D54

s32 Vec_turn_step();
s32 Obj_ground_height_get();
extern u8 D_8011614C[];
extern u8 D_80116164[];
extern u8 D_801164DC[];

typedef struct { s16 x, y, z, pad; } Vec16_80102224;
typedef struct { s32 x, y, z, pad; } Vec32_80102224;

/* One step of the event's cue list. */
typedef struct {
    u8 kind, wait;
    u8 pad2[2];
    void (*run)();
} Cue_80102224;

typedef struct {
    u8 active;
    u8 pad1[5];
    u8 state, timer;
    u8 pad8[0xA4 - 8];
    Cue_80102224 *cue;
} Event_80102224;

typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0xA];
    Vec16_80102224 pos;
    Vec32_80102224 fixed;
    u8 pad2C[0x28];
    Vec16_80102224 rot;
    u8 pad5C[0xBD - 0x5C];
    u8 options;
    u8 padBE[0x428 - 0xBE];
    Vec32_80102224 goalFixed;
    Vec16_80102224 goalPos;
    Vec16_80102224 goalRot;
    u8 turnTime;
} Player_80102224;

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 timer;
    u8 padC[0x4A];
    s16 angle;
} Partner_80102224;

#define event ((Event_80102224 *)arg)
#define PLACE_80102224 ((void (*)(void *, void *))Vec_fixed_to_short)
#define SOUND_80102224 ((void (*)(s32, s32, s32))Sound_call)
#define SAY_80102224 ((void (*)(s32, s32))MojiTaskExec2)

/* Scene 0x08, step 1. Takes over the player, waits until they stand on the
   floor, turns them toward a fixed point and shows message 0x1F. Then moves
   them to a marked spot, runs the cue list (turning them while the cue's part
   is 1), shows message 0x20, sets flag 4, removes the spawned characters,
   spawns set 1 and lets the player go. Can be skipped. */
void Scene08_step1(void *arg) {
    extern Partner_80102224 *D_8011CB3C[];
    Player_80102224 *player = (Player_80102224 *)&Player_work;
    s16 turn;

    switch (event->state) {
    case 0:
    case 1:
        if (((s32 (*)(void *))Pl_control_take_try)(player) == 0) {
            break;
        }
        event->timer = 10;
        event->state += 2;
        player->routine = 3;
        player->step = 1;
        player->options |= 0x10;
        player->goalPos = player->pos;
        player->goalFixed = player->fixed;
        player->goalRot = player->rot;
        player->turnTime = 0x30;
    case 2:
        if (event->timer == 0) {
            if (player->pos.y == ((s32 (*)(void *))Obj_ground_height_get)(player)) {
                turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&player->pos, (void *)&D_801164DC, player->rot.y, 0x20);
                if (turn == 0) {
                    player->turnTime = 0x30;
                    event->state++;
                    SAY_80102224(0, 0x1F);
                } else {
                    player->turnTime = 0xD;
                    player->goalRot.y = (player->goalRot.y + turn) & 0xFFF;
                }
            }
        } else {
            event->timer--;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            SOUND_80102224(0x10E, 0, 0);
            ((void (*)(void))Sce_cue_reset)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            *(void **)&Sce_camera_script = (void *)&D_80116164;
            event->cue = (Cue_80102224 *)&D_8011614C;
            player->goalFixed.x = 0xF6400000;
            player->goalFixed.y = 0xFFFF0000;
            player->goalFixed.z = 0x13C90000;
            PLACE_80102224(&player->goalFixed, &player->goalPos);
            player->goalRot.y = 0x8C0;
            D_8011CB3C[0]->step = 1;
            D_8011CB3C[0]->timer = 0;
            D_8011CB3C[0]->angle = 0x600;
            event->timer = 10;
            event->state++;
        }
        break;
    case 4:
        if (event->cue->wait == 1) {
            if (event->timer == 0) {
                player->goalRot.y = (player->goalRot.y + 0x20) & 0xFFF;
            } else {
                event->timer--;
            }
        } else if (event->cue->kind == 0xFF) {
            event->state++;
            SAY_80102224(0, 0x20);
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            event->state += 2;
            player->goalRot.y = 0;
            *(u8 *)&Camera_mode = 1;
            Sce_flag_on(4);
            ((void (*)(void))Sce_actor_set_remove)();
            ((void (*)(s32))Sce_actor_set_spawn)(1);
        }
        break;
    case 6:
        event->state++;
        player->goalRot.y = 0;
        Sce_flag_on(4);
        ((void (*)(void))Sce_actor_set_remove)();
        ((void (*)(s32))Sce_actor_set_spawn)(1);
        break;
    case 7:
        event->active = 0;
        ((void (*)(void *))Pl_control_return)(player);
        break;
    }
    if (event->state == 4 && event->cue->kind != 0xFF) {
        event->cue->run(event);
    }
    if (event->state >= 2 && event->state < 6 && ((s32 (*)(void))Sce_skip_check)() != 0) {
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))Talk_reset)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Sound_effect_off_all)();
        SOUND_80102224(0x108, 0, 0);
        if (event->state < 4) {
            event->state = 6;
        } else {
            event->state = 5;
        }
        player->goalFixed.x = 0xF6400000;
        player->goalFixed.y = 0xFFFF0000;
        player->goalFixed.z = 0x13C90000;
        PLACE_80102224(&player->goalFixed, &player->goalPos);
    }
}
#undef event
#undef PLACE_80102224
#undef SOUND_80102224
#undef SAY_80102224

M2C_UNK Camera_reset();
s32 Camera_return();
s32 Camera_move_to();
void Sce_actor_set_remove_one();
s16 Vec_heading(u8 *, void *);
s32 Camera_in_move();
extern s32 Camera_pitch;
extern u8 D_801161D0[];
extern u8 D_801161F8[];

typedef struct { s16 x, y, z, pad; } Vec16_8010263C;
typedef struct { s32 x, y, z, pad; } Vec32_8010263C;

typedef struct {
    u8 code;
    u8 pad1[3];
    void (*run)();
} Cue_8010263C;

typedef struct {
    u8 active;
    u8 pad1[5];
    u8 step;
    u8 pad7[5];
    s32 timer;
    u8 pad10[0xA4 - 0x10];
    Cue_8010263C *cue;
} Work_8010263C;

typedef struct {
    u8 flags;
    u8 slot;
    u8 pad2[2];
    u8 active;
    u8 pad5[3];
    u8 routine;
    u8 stage;
    union {
        s16 both;
        struct { u8 step, count; } part;
    } state;
    u8 target;
    u8 other;
    u8 padE;
    u8 marks;
    u8 pad10[4];
    Vec16_8010263C pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xBD - 0x58];
    u8 locks;
    u8 padBE[0x428 - 0xBE];
    Vec32_8010263C camera;
    Vec16_8010263C cameraPos;
    Vec16_8010263C cameraRot;
    u8 cameraTime;
} Actor_8010263C;

typedef struct {
    Actor_8010263C *none, *speaker, *unused, *first, *second, *target;
} Cast_8010263C;

#define work ((Work_8010263C *)arg)
#define cast ((Cast_8010263C *)Sce_actor_set_slot_tbl)
/* Scene 0x08, step 2. Turns the camera to the character in slot 1, shows
   message 0x2D, then moves the player to a spot and plays the cue list while
   messages 0x2E to 0x33 set the actions of the characters in slots 1, 3, 4 and
   5. Ends by removing them and setting flag 0. A skip goes to the same end;
   one made before step 2 uses the short exit (step 12).
   In the structs here camera, cameraPos, cameraRot and cameraTime are really
   the player's scripted place, its angles and its animation; on the cast,
   active is the routine byte (4), routine the mode and stage the action. */
void Scene08_step2(void *arg) {
    Actor_8010263C *player = (Actor_8010263C *)&Player_work;
    Actor_8010263C *chara;
    Vec32_8010263C focus;
    Vec16_8010263C pos;

    switch (work->step) {
    case 0:
        chara = cast->speaker;
        pos = chara->pos;
        focus.x = chara->pos.x;
        focus.y = chara->pos.y - 0x50;
        focus.z = chara->pos.z;
        ((void (*)(void *, s32, s32, s32))Camera_move_to)(
            &focus, 0x12C, ((s32 (*)(void *, void *))Vec_heading)(&pos, &player->pos) + 0x20, *(s32 *)&Camera_pitch + 0x61);
        player->locks |= 0x40;
        player->flags &= 0xFD;
        work->step++;
        break;
    case 1:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x2D);
        }
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000) && ((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            ((void (*)(void))Camera_return)();
            player->locks &= 0xBF;
            work->step++;
            ((void (*)(void))Sce_cue_reset)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            *(void **)&Sce_camera_script = &D_801161F8;
            work->cue = (Cue_8010263C *)&D_801161D0;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x2E);
            player->routine = 3;
            player->stage = 1;
            player->camera.x = 0xF4940000;
            player->camera.y = 0xFFFF0000;
            player->camera.z = 0x48C0000;
            player->locks |= 0x10;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&player->camera, &player->cameraPos);
            player->cameraRot.x = 0;
            player->cameraRot.y = 0x82C;
            player->cameraRot.z = 0;
            player->cameraTime = 0x30;
            ((void (*)(void))Sce_actor_set_remove)();
            ((void (*)(s32))Sce_actor_set_spawn)(1);
            ((void (*)(s32))Sce_flag_off)(0x606);
            ((void (*)(s32))Sce_flag_off)(0x607);
            chara = cast->first;
            chara->active = 1;
            chara->routine = 0;
            chara = cast->second;
            chara->active = 1;
            chara->routine = 0;
            chara = cast->speaker;
            chara->active = 1;
            chara->routine = 0;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            player->flags |= 2;
            ((void (*)(void))Sce_cue_next)();
            chara = cast->first;
            chara->stage = 1;
            chara->state.both = 0;
            chara = cast->speaker;
            chara->stage = 2;
            chara->state.both = 0;
            chara->target = cast->first->slot;
        }
        break;
    case 4:
        if (((s32 (*)(s32))Sce_flag_test)(0x606) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x606);
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x2F);
            chara = cast->first;
            chara->stage = 3;
            chara->state.both = 0;
            chara = cast->speaker;
            chara->stage = 0;
            chara->state.both = 0;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x31);
            chara = cast->first;
            chara->stage = 0;
            chara->state.both = 0;
            chara = cast->second;
            chara->stage = 2;
            chara->state.both = 0;
        }
        break;
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x33);
            chara = cast->first;
            chara->stage = 3;
            chara->state.both = 0;
            chara = cast->second;
            chara->stage = 0;
            chara->state.both = 0;
        }
        break;
    case 7:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            chara = cast->first;
            chara->stage = 2;
            chara->state.both = 0;
            chara->target = cast->second->slot;
            chara->other = cast->target->slot;
            work->timer = 0xC8;
        }
        break;
    case 8:
        if (--work->timer == 0x8C) {
            chara = cast->speaker;
            chara->stage = 1;
            chara->state.both = 0;
            chara->target = cast->target->slot;
        }
        if (work->timer == 0x50) {
            work->step++;
            chara = cast->second;
            chara->stage = 1;
            chara->state.both = 0;
            chara->target = cast->target->slot;
        }
        break;
    case 9:
        if (--work->timer < 0) {
            ((void (*)(void))Sce_cue_next)();
            work->step++;
            player->camera.x = 0xF5D70000;
            player->camera.y = 0xFFFF0000;
            player->camera.z = 0x4540000;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&player->camera, &player->cameraPos);
            player->angle = 0x6CC;
            ((void (*)(s32))Sce_actor_set_remove_one)(3);
            ((void (*)(s32))Sce_actor_set_remove_one)(4);
            ((void (*)(s32))Sce_actor_set_remove_one)(1);
            work->timer = 0xB4;
            ((void (*)(s32, s32, s32))Sound_call)(0x10F, 0, 0);
            cast->target->angle = 0x800;
            cast->target->marks |= 0x40;
            cast->target->stage = 1;
            cast->target->state.part.step = 0;
            cast->target->state.part.count = 0;
        }
        break;
    case 10:
        if (--work->timer < 0) {
            player->cameraRot.y = 0x800;
            work->step++;
        }
        break;
    case 11:
        ((void (*)(void *))Pl_control_return)(player);
        *(s8 *)&Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        ((void (*)(s32))Sce_actor_set_remove_one)(5);
        work->active = 0;
        ((void (*)(s32))Sce_flag_on)(0);
        break;
    case 12:
        ((void (*)(void))Camera_return)();
        ((void (*)(void *))Pl_control_return)(player);
        work->active = 0;
        ((void (*)(s32))Sce_flag_on)(0);
        player->locks &= 0xBF;
        player->flags |= 2;
        break;
    }
    if ((u32)(work->step - 3) < 8 && work->cue->code != 0xFF) {
        work->cue->run(work);
    }
    if (work->step < 11 && ((s32 (*)(void))Sce_skip_check)() != 0) {
        ((void (*)(s32))Sce_actor_set_remove_one)(3);
        ((void (*)(s32))Sce_actor_set_remove_one)(4);
        ((void (*)(s32))Sce_actor_set_remove_one)(1);
        ((void (*)(s32))Sce_actor_set_remove_one)(5);
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))Talk_reset)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Sound_effect_off_all)();
        ((void (*)(s32, s32, s32))Sound_call)(0x108, 0, 0);
        if (work->step < 2) {
            work->step = 12;
        } else {
            work->step = 11;
        }
        player->routine = 3;
        player->stage = 1;
        player->camera.x = 0xF5D70000;
        player->camera.y = 0xFFFF0000;
        player->camera.z = 0x4540000;
        player->locks |= 0x10;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&player->camera, &player->cameraPos);
        player->cameraRot.x = 0;
        player->cameraRot.y = 0x800;
        player->cameraRot.z = 0;
        player->cameraTime = 0;
    }
}
#undef work
#undef cast

extern u8 D_8011642C[];
extern u8 D_8011644C[];
extern u8 D_801164E4[];
extern s16 D_8011CA84;
s32 Sound_call2();
s32 Pl_place_move_by_heading();

typedef struct { s16 x, y, z, w; } Vec16_80102DBC;
typedef struct { s32 x, y, z, w; } Vec32_80102DBC;
typedef struct { s16 time, sound; } Cue_80102DBC;
typedef struct { u8 kind; u8 pad1[3]; void (*run)(); } Script_80102DBC;
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, stage;
    s16 step;
    u8 padC[8];
    Vec16_80102DBC pos;
    u8 pad1C[0xBD - 0x1C];
    u8 state;
    u8 padBE[0x428 - 0xBE];
    s32 cameraPos[4];
    u8 view[8];
    s16 rotX, rotY, rotZ;
    u8 pad446[2];
    u8 speed;
} Actor_80102DBC;
typedef struct {
    u8 active;
    u8 pad1[5];
    u8 step;
    u8 pad7[5];
    s32 timer;
    u8 pad10[0x94];
    Script_80102DBC *script;
} Event_80102DBC;
#define MOJI_BUSY_80102DBC (*(s32 *)&Moji_flag & 0x8000000)
#define ACTOR_80102DBC(name) (*(Actor_80102DBC **)&name)

/* Scene 0x08, step 4. Camera on the character in slot 0 and message 0x5F,
   then a long cue scene: the player is placed and turned, the other characters
   are given action 2, flag 0x609 is set at several points, sounds play from a
   timed list and messages 0x35 to 0x39 are shown. It waits on flag 0x607 for
   two of them. Ends with flags 6 and 0xB, spawned set 0x10 and the player
   free. A skip jumps to the last step. cameraPos, view, rot and speed in the
   structs here are the player's scripted place, angles and animation. */
void Scene08_step4(void *arg) {
    extern Actor_80102DBC *D_8011CB38, *D_8011CB3C;
    extern Cue_80102DBC *D_8011CA80;
    Event_80102DBC *event = arg;
    Actor_80102DBC *player = (Actor_80102DBC *)&Player_work;
    Vec32_80102DBC target;
    Vec16_80102DBC from;
    Actor_80102DBC *guide, *other;

    switch (event->step) {
    case 0:
        guide = ACTOR_80102DBC(Sce_actor_set_slot_tbl);
        from = guide->pos;
        target.x = guide->pos.x;
        target.y = guide->pos.y - 0x80;
        target.z = guide->pos.z;
        ((void (*)(void *, s32, s32, s32))Camera_move_to)(&target, 0x140,
            ((s32 (*)(void *, void *))Vec_heading)(&from, &player->pos), *(s32 *)&Camera_pitch - 0x30);
        player->state |= 0x40;
        player->flags &= ~2;
        event->step++;
        break;
    case 1:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            event->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x5F);
        }
        break;
    case 2:
        if (!MOJI_BUSY_80102DBC && ((s32 (*)(void *))Pl_control_take_try)(player)) {
            ((void (*)(void))Camera_return)();
            ((void (*)(void))Sce_cue_reset)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            *(void **)&Sce_camera_script = &D_8011644C;
            event->script = (Script_80102DBC *)&D_8011642C;
            player->routine = 3;
            player->stage = 1;
            player->cameraPos[0] = 0x18BD0000;
            player->cameraPos[1] = 0xFFFF0000;
            player->cameraPos[2] = 0x50290000;
            player->flags |= 2;
            player->state |= 0x10;
            ((void (*)(void *, void *))Vec_fixed_to_short)(player->cameraPos, player->view);
            player->rotY = 0xDE8;
            player->rotX = 0;
            player->rotZ = 0;
            player->speed = 0x30;
            ((void (*)(void))Sce_actor_set_remove)();
            ((void (*)(s32))Sce_actor_set_spawn)(0xD);
            event->step++;
        }
        break;
    case 3:
        other = ACTOR_80102DBC(D_8011CB34);
        other->stage = 2;
        other->step = 0;
        ((void (*)(s32, s32, s32))Sound_call)(0x150, 0, 0);
        event->timer = 0x5A;
        event->step++;
    case 4:
        if (--event->timer < 0) {
            ((void (*)(s32, s32, s32))Sound_call)(0x150, 0, 0);
            event->timer = 0x28;
            event->step++;
        }
        break;
    case 5:
        if (--event->timer < 0) {
            other = D_8011CB38;
            other->stage = 2;
            other->step = 0;
            Sce_flag_on(0x609);
            event->timer = 0x14;
            event->step++;
        }
        break;
    case 6:
        if (--event->timer < 0) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x35);
            event->step++;
        }
        break;
    case 7:
        if (!MOJI_BUSY_80102DBC) {
            player->cameraPos[0] = 0x18220000;
            player->cameraPos[1] = 0xFFFF0000;
            player->cameraPos[2] = 0x4F7C0000;
            player->flags &= ~2;
            ((void (*)(void *, void *))Vec_fixed_to_short)(player->cameraPos, player->view);
            player->rotY = 0x9B2;
            ((void (*)(void))Sce_cue_next)();
            ((void (*)(s32, s32, s32))Sound_call)(0x150, 0, 0);
            ((void (*)(s32, s32, s32))Sound_call)(0x150, 0, 0);
            ((void (*)(void))Sce_actor_set_remove)();
            ((void (*)(s32))Sce_actor_set_spawn)(0xE);
            event->step++;
        }
        break;
    case 8:
        other = ACTOR_80102DBC(D_8011CB34);
        other->stage = 2;
        other->step = 0;
        other = D_8011CB38;
        other->stage = 2;
        other->step = 0;
        other = D_8011CB3C;
        other->stage = 2;
        other->step = 0;
        event->timer = 0x14;
        event->step++;
        break;
    case 9:
        if (--event->timer < 0) {
            Sce_flag_on(0x609);
            event->timer = 0x168;
            event->step++;
            D_8011CA80 = (Cue_80102DBC *)&D_801164E4;
        }
        break;
    case 10:
        if (event->timer != 0 && --event->timer != 0) {
            if (event->timer == D_8011CA80->time) {
                ((void (*)(s32, void *))Sound_call2)(D_8011CA80->sound, &player->pos);
                D_8011CA80++;
            }
        }
        if (event->timer == 0x96) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x36);
            Sce_flag_on(0x609);
            ((void (*)(s32, s32, s32))Sound_call)(0x15, 0, 0);
        }
        if (event->timer <= 0x5A && !MOJI_BUSY_80102DBC) {
            event->step++;
            Sce_flag_on(0x609);
        }
        break;
    case 11:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x37);
            event->step++;
        }
        break;
    case 12:
        if (!MOJI_BUSY_80102DBC) {
            ((void (*)(void))Sce_cue_next)();
            ((void (*)(void))Sce_actor_set_remove)();
            ((void (*)(s32))Sce_actor_set_spawn)(0xF);
            event->timer = 0x1E;
            event->step++;
            player->flags |= 2;
        }
        break;
    case 13:
        if (--event->timer < 0) {
            Sce_flag_on(0x609);
            event->timer = 0x14;
            event->step++;
        }
        break;
    case 14:
        if (--event->timer < 0) {
            player->speed = 1;
            event->timer = 0xC;
            event->step++;
        }
        break;
    case 15:
        guide = ACTOR_80102DBC(Sce_actor_set_slot_tbl);
        *(s16 *)&D_8011CA84 = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(player->view, &guide->pos, player->rotY, 0x50);
        player->rotY = (player->rotY + *(s16 *)&D_8011CA84) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Pl_place_move_by_heading)(player, 0x200, 0, 0);
        if (--event->timer < 0) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x39);
            player->speed = 0x32;
            player->rotY = 0x800;
            event->step++;
        }
        break;
    case 16:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            ((void (*)(void *))Pl_control_return)(player);
            event->active = 0;
            *(s8 *)&Camera_mode = 1;
            ((void (*)(void))Camera_reset)();
            ((void (*)(void))Sce_actor_set_remove)();
            Sce_flag_on(6);
            Sce_flag_on(0xB);
            ((void (*)(s32))Sce_actor_set_spawn)(0x10);
        }
        break;
    case 17:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            ((void (*)(void))Camera_return)();
            ((void (*)(void *))Pl_control_return)(player);
            event->active = 0;
            ((void (*)(void))Sce_actor_set_remove)();
            Sce_flag_on(6);
            Sce_flag_on(0xB);
            ((void (*)(s32))Sce_actor_set_spawn)(0x10);
        }
        break;
    }
    if (event->step >= 3 && event->step < 0x10 && event->script->kind != 0xFF) {
        event->script->run(event);
    }
    if (event->step < 0x10 && ((s32 (*)(void))Sce_skip_check)()) {
        Sce_flag_on(0x607);
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))Talk_reset)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Sound_effect_off_all)();
        ((void (*)(s32, s32, s32))Sound_call)(0x108, 0, 0);
        if (event->step >= 2) {
            event->step = 0x10;
        } else {
            event->step = 0x11;
        }
        player->routine = 3;
        player->stage = 1;
        player->cameraPos[0] = 0x18820000;
        player->cameraPos[1] = 0xFFFF0000;
        player->cameraPos[2] = 0x510A0000;
        player->state |= 0x10;
        ((void (*)(void *, void *))Vec_fixed_to_short)(player->cameraPos, player->view);
        player->rotX = 0;
        player->rotY = 0x800;
        player->rotZ = 0;
    }
}
#undef MOJI_BUSY_80102DBC
#undef ACTOR_80102DBC

extern u8 D_801162EC[];
extern u8 D_8011630C[];
extern u8 D_8011639C[];

typedef struct { s16 x, y, z, pad; } Vec16_80103578;
typedef struct { s32 x, y, z, pad; } Vec32_80103578;

/* One step of the event's cue list. */
typedef struct {
    u8 kind, wait;
    u8 pad2[2];
    void (*run)();
} Cue_80103578;

typedef struct {
    u8 active;
    u8 pad1[5];
    u8 state;
    u8 pad7[5];
    s32 timer;
    u8 pad10[0xA4 - 0x10];
    Cue_80103578 *cue;
} Event_80103578;

typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0xBD - 0xA];
    u8 options;
    u8 padBE[0x428 - 0xBE];
    Vec32_80103578 goalFixed;
    Vec16_80103578 goalPos;
    Vec16_80103578 goalRot;
    u8 action;
} Player_80103578;

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 timer;
    u8 padC[8];
    Vec16_80103578 pos;
    u8 pad1C[0x3A];
    s16 angle;
} Person_80103578;

#define event ((Event_80103578 *)arg)
#define PERSON_80103578(n) ((Person_80103578 *)Sce_actor_set_slot_tbl[n])
#define PLACE_80103578 ((void (*)(void *, void *))Vec_fixed_to_short)
#define SAY_80103578 ((void (*)(s32, s32))MojiTaskExec2)
#define SHOW_80103578 ((void (*)(s32))Sce_actor_set_spawn)

/* Scene 0x08, step 3. Spawns set 0xB, shows message 0x5E, puts the player on a
   spot and walks them forward while the cue list runs. Then shows message
   0x47, swaps the characters for set 0xC, turns the player toward the one in
   slot 0, lets go and sets flag 0x17. Flag 0x16 picks between two versions of
   the spots and angles. Can be skipped. person and partner are both slot 0. */
void Scene08_step3(void *arg) {
    Person_80103578 *person = PERSON_80103578(0);
    Person_80103578 *partner = PERSON_80103578(0);
    Player_80103578 *player = (Player_80103578 *)&Player_work;
    s16 turn;

    switch (event->state) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player) == 0) {
            break;
        }
        SHOW_80103578(0xB);
        ((void (*)(void))Sce_cue_reset)();
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        if (Sce_flag_test(0x16) != 0) {
            *(void **)&Sce_camera_script = (void *)&D_8011639C;
        } else {
            *(void **)&Sce_camera_script = (void *)&D_8011630C;
        }
        event->cue = (Cue_80103578 *)&D_801162EC;
        event->state++;
        SAY_80103578(0, 0x5E);
    case 1:
        player->routine = 3;
        player->step = 1;
        player->options |= 0x10;
        if (Sce_flag_test(0x16) != 0) {
            player->goalFixed.x = 0x1CDC0000;
            player->goalFixed.y = 0xFFFF0000;
            player->goalFixed.z = 0x50400000;
            PLACE_80103578(&player->goalFixed, &player->goalPos);
            player->goalRot.y = 0x59C;
            player->goalRot.x = 0;
            player->goalRot.z = 0;
            event->timer = 10;
        } else {
            player->goalFixed.x = 0x170B0000;
            player->goalFixed.y = 0xFFFF0000;
            player->goalFixed.z = 0x5E9F0000;
            PLACE_80103578(&player->goalFixed, &player->goalPos);
            player->goalRot.y = 0x1D1;
            player->goalRot.x = 0;
            player->goalRot.z = 0;
            event->timer = 12;
        }
        player->action = 0x30;
        event->state++;
        break;
    case 2:
        if (*(s8 *)&D_800C1B11 != 2) {
            break;
        }
        event->state++;
        player->action = 1;
    case 3:
        ((void (*)(void *, s32, s32, s32))Pl_place_move_by_heading)(player, 0x200, 0, 0);
        if (event->timer == 5) {
            ((void (*)(void))Sce_cue_next)();
            partner->step = 3;
            partner->timer = 0;
        }
        if (--event->timer == 0) {
            player->action = 0x30;
            event->state++;
        }
        break;
    case 4:
        if (event->cue->kind == 0xFF) {
            SAY_80103578(0, 0x47);
            ((void (*)(void))Sce_actor_set_remove)();
            SHOW_80103578(0xC);
            person = PERSON_80103578(0);
            if (Sce_flag_test(0x16) != 0) {
                person->angle = 0xBB8;
            } else {
                person->angle = 0x767;
            }
            person = PERSON_80103578(1);
            if (Sce_flag_test(0x16) != 0) {
                person->angle = 0x800;
            } else {
                person->angle = 0x727;
            }
            *(u8 *)&Camera_mode = 1;
            event->timer = 0x1E;
            event->state++;
        }
        break;
    case 5:
        if (--event->timer == 0) {
            player->action = 0xD;
            event->state++;
        }
        break;
    case 6:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&player->goalPos, &person->pos, player->goalRot.y, 0x20);
        player->goalRot.y = (player->goalRot.y + turn) & 0xFFF;
        if (turn == 0) {
            player->action = 0x31;
            event->timer = 0x1E;
            event->state++;
        }
        break;
    case 7:
        if (event->timer == 0 || --event->timer == 0) {
            if (!(*(s32 *)&Moji_flag & 0x08000000)) {
                ((void (*)(void *))Pl_control_return)(player);
                event->active = 0;
                Sce_flag_on(0x17);
            }
        }
        break;
    }
    if (event->state != 0 && event->state < 5 && event->cue->kind != 0xFF) {
        event->cue->run(event);
    }
    if (event->state != 0 && event->state < 7 && ((s32 (*)(void))Sce_skip_check)() != 0) {
        if (event->state < 5) {
            *(u8 *)&Camera_mode = 1;
        }
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))Talk_reset)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Sound_effect_off_all)();
        ((void (*)(s32, s32, s32))Sound_call)(0x108, 0, 0);
        event->state = 7;
        event->timer = 0;
        player->routine = 3;
        player->step = 1;
        player->options |= 0x10;
        if (Sce_flag_test(0x16) != 0) {
            player->goalFixed.x = 0x1BDA0000;
            player->goalFixed.y = 0xFFFF0000;
            player->goalFixed.z = 0x50FD0000;
            PLACE_80103578(&player->goalFixed, &player->goalPos);
            player->goalRot.y = 0x315;
        } else {
            player->goalFixed.x = 0x16100000;
            player->goalFixed.y = 0xFFFF0000;
            player->goalFixed.z = 0x5D7D0000;
            PLACE_80103578(&player->goalFixed, &player->goalPos);
            player->goalRot.y = 0xFCF;
        }
        player->goalRot.x = 0;
        player->goalRot.z = 0;
        ((void (*)(void))Sce_actor_set_remove)();
        SHOW_80103578(0xC);
        person = PERSON_80103578(0);
        if (Sce_flag_test(0x16) != 0) {
            person->angle = 0xBB8;
        } else {
            person->angle = 0x767;
        }
        person = PERSON_80103578(1);
        if (Sce_flag_test(0x16) != 0) {
            person->angle = 0x800;
        } else {
            person->angle = 0x727;
        }
    }
}
#undef event
#undef PERSON_80103578
#undef PLACE_80103578
#undef SAY_80103578
#undef SHOW_80103578

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void Sce_cue_camera_run(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_st03_model_set.h"
extern void Sce_actor_spawn(St03ModelEntry *);
extern u8 *Scene_actors[];
extern u32 Sce_actor_set_live_bits;
extern St03ModelSet Sce_actor_set_tbl[];
extern u8 *Sce_actor_set_slot_tbl[];

/* Spawns every actor of one set for a scene, keeps a pointer to each by its scene slot, clears bit
 * 0x20 of its byte 6 and marks the slot in a bit mask of actors to remove later. */
void Sce_actor_set_spawn(s8 set) {
    St03ModelSet *list;
    s16 i;
    s32 id;
    u8 *actor;

    list = &Sce_actor_set_tbl[set];
    Sce_actor_set_live_bits = 0;
    for (i = 0; i < list->count; i++) {
        id = list->entries[i].id;
        Sce_actor_spawn(&list->entries[i]);
        actor = Sce_actor_set_slot_tbl[id] = Scene_actors[id];
        actor[6] &= 0xDF;
        Sce_actor_set_live_bits |= 0x80000000 >> id;
    }
}

extern u32 Sce_actor_set_live_bits;
extern u8 *Sce_actor_set_slot_tbl[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Removes every actor still marked in the mask: sets mode 2 and runs the object's own routine, for
 * the actor and shot pools. */
void Sce_actor_set_remove(void) {
    s32 i;
    u8 *obj;
    s32 pool_class;

    for (i = 0; Sce_actor_set_live_bits != 0; i++) {
        if (Sce_actor_set_live_bits & (0x80000000 >> i)) {
            obj = Sce_actor_set_slot_tbl[i];
            pool_class = Obj_class_from_id(obj[1]);
            switch (pool_class) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            Sce_actor_set_live_bits &= ~(0x80000000 >> i);
        }
    }
}

/* Removes the marked actor in one scene slot (mode 2 and its own routine) and clears its mark. Does
 * nothing for a slot that is not marked. */
void Sce_actor_set_remove_one(slot) s8 slot; {
    u8 *obj;

    if (Sce_actor_set_live_bits & (0x80000000U >> slot)) {
        obj = Sce_actor_set_slot_tbl[slot];
        switch (((s32 (*)(u8))Obj_class_from_id)(obj[1])) {
        case 0x20:
            obj[8] = 2;
            (*(void (****)())0x1F800058)[obj[2]][obj[4]](obj);
            break;
        case 0x60:
            obj[8] = 2;
            (*(void (***)())0x1F800060)[obj[2]](obj);
            break;
        }
        Sce_actor_set_live_bits &= ~(0x80000000U >> slot);
    }
}

u8 *Actor_alloc(void);
s32 Pl_control_take_try(M2C_UNK *);
extern u8 Player_status_flag;
extern s16 Pad_script_held;
extern s16 D_800C0F9A;
extern u8 Scene1C_skipped;
extern M2C_UNK Player_work;

/* Scene 0x1C, step 0. Once the player can be taken over, spawns an actor (kind
   0x24, routine 4) at a fixed spot, keeps it in scene slot 0, switches the pad
   to the script's buttons with none held, and goes to the next step. */
void Scene1C_step0(SCENE_WORK *scene) {
    u8 *chara;

    if (Pl_control_take_try(&Player_work) != 0) {
        chara = Actor_alloc();
        if (chara != NULL) {
            chara[0] = 1;
            chara[2] = 0x24;
            chara[4] = 4;
            M2C_FIELD(chara, s16 *, 0x14) = 0x1884;
            M2C_FIELD(chara, s16 *, 0x16) = -1;
            M2C_FIELD(chara, s16 *, 0x18) = 0x5CDF;
            chara[3] = 0;
            M2C_FIELD(chara, s16 *, 0x56) = 0;
            chara[0xE] = 0;
            M2C_FIELD(chara, s32 *, 0x1C) = M2C_FIELD(chara, s16 *, 0x14) << 16;
            M2C_FIELD(chara, s32 *, 0x20) = M2C_FIELD(chara, s16 *, 0x16) << 16;
            M2C_FIELD(chara, s32 *, 0x24) = M2C_FIELD(chara, s16 *, 0x18) << 16;
            scene->actors[0] = chara;
        }
        D_800C0F9A = 0;
        Pad_script_held = 0;
        Scene1C_skipped = 0;
        Player_status_flag = (Player_status_flag | 0x20) & 0xBF;
        scene->substep = 0;
        scene->cue_step = 0;
        scene->x7 = 0;
        scene->step++;
    }
}

extern u8 Sce_camera_work[];
void Moji_task_kill(s32);

/* Scene 0x1C, step 1. After message 0x6D, walks the slot 0 actor in and holds
   the player's turn button until they face heading 0x800, then places both,
   sets a fixed camera view and shows message 0x68. The actor is steered
   through its bytes 0xD and 0xE and its speed. The skip button also ends this
   step and leaves a mark for the next one to place everybody. In the local
   camera struct, eye is the point looked at and target holds the heading,
   pitch and distance. */
void Scene1C_step1(void *arg) {
    typedef struct {
        u8 pad0[0xD];
        u8 action;
        u8 phase;
        u8 padF[9];
        s16 z;
        u8 pad1A[0xA];
        s32 fixedZ;
        u8 pad28[0x1C];
        s16 speed;
    } Prop_80103EBC;
    typedef struct {
        u8 pad0[4];
        u8 stage;
        u8 step;
        u8 pad6[0x1E];
        Prop_80103EBC *prop;
    } Event_80103EBC;
    typedef struct {
        u8 pad0[8];
        u8 mode;
        u8 step;
        u8 padA[0x4C];
        s16 angle;
        u8 pad58[0x65];
        u8 flagsBD;
        u8 padBE[0x6A];
        u16 left;
        u16 right;
        u8 pad12C[0x2FC];
        s32 fixed[3];
        u8 pad434[4];
        s16 pos[4];
        s16 rot[3];
        u8 pad446[2];
        u8 timer;
    } Player_80103EBC;
    typedef struct {
        u8 pad0[0x10];
        s32 eye[3];
        u8 pad1C[0x24];
        s32 target[3];
    } Camera_80103EBC;
    Event_80103EBC *scene = arg;
    Camera_80103EBC *camera = (Camera_80103EBC *)&Sce_camera_work;
    Player_80103EBC *player = (Player_80103EBC *)&Player_work;

    switch (scene->step) {
    case 0:
        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x6D);
        scene->step++;
        break;
    case 1:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            scene->prop->speed = 0x320;
            scene->prop->action = 1;
            scene->prop->phase = 2;
            if (player->angle < 0x800) {
                *(u16 *)&Pad_script_held = player->right;
            } else {
                *(u16 *)&Pad_script_held = player->left;
            }
            scene->step++;
        }
        break;
    case 2:
        if (scene->prop->z < 0x4588) {
            scene->prop->speed = 0;
        }
        if (*(u16 *)&Pad_script_held & player->left) {
            if (player->angle <= 0x800) {
                *(u16 *)&Pad_script_held = 0;
            }
        } else {
            if (player->angle >= 0x800) {
                *(u16 *)&Pad_script_held = 0;
            }
        }
        if (*(u16 *)&Pad_script_held == 0 && scene->prop->speed == 0) {
            scene->prop->action = 1;
            scene->prop->phase = 0;
            scene->step++;
        }
        break;
    case 3:
        player->mode = 3;
        player->step = 1;
        player->pos[0] = 0x1884;
        player->pos[1] = -1;
        player->pos[2] = 0x407E;
        player->rot[0] = 0;
        player->rot[1] = 0x800;
        player->rot[2] = 0;
        player->timer = 0x30;
        player->flagsBD |= 0x10;
        player->fixed[0] = player->pos[0] << 16;
        player->fixed[1] = player->pos[1] << 16;
        player->fixed[2] = player->pos[2] << 16;
        scene->prop->action = 1;
        scene->prop->phase = 8;
        scene->prop->z = 0x413C;
        scene->prop->fixedZ = 0x413C0000;
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        camera->eye[0] = 0x19A10000;
        camera->eye[1] = 0xFF740000;
        camera->eye[2] = 0x41B20000;
        camera->target[0] = 0xA8E0000;
        camera->target[1] = 0x400000;
        camera->target[2] = 0;
        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x68);
        scene->step++;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            scene->step = 0;
            scene->stage++;
        }
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() && scene->stage == 1) {
        ((void (*)(s32))Moji_task_kill)(0);
        *(u8 *)&Scene1C_skipped = 1;
        scene->step = 0;
        scene->stage++;
    }
}

M2C_UNK Camera_reset();
M2C_UNK Pl_control_return(M2C_UNK *);
extern s8 Camera_mode;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern s16 Pad_script_held;
extern s16 D_800C0F9A;
extern u8 Scene1C_skipped;
extern M2C_UNK Player_work;

/* Scene 0x1C, step 2. If the last step was skipped, puts the player and the
   actor on their final spots. Gives the actor its ordinary routine again
   (routine 0, byte 0xC = 0x69), then releases the player, resets the camera
   and ends the scene. */
void Scene1C_step2(SCENE_WORK *scene) {
    u8 step;

    step = scene->substep;
    switch (step) {                              /* irregular */
    case 0:
        if (Scene1C_skipped != 0) {
            Player_place_x = 0x1884;
            Player_place_y = -1;
            Player_place_z = 0x407E;
            Player_place_x_fixed = 0x18840000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x407E0000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_rot_z = 0;
            Player_status_flag |= 0x10;
            M2C_FIELD(*(void **)&scene->actors[0], s16 *, 0x18) = 0x413C;
            M2C_FIELD((void *)scene->actors[0], s32 *, 0x24) = 0x413C0000;
        }
        M2C_FIELD((void *)scene->actors[0], s8 *, 0xC) = 0x69;
        M2C_FIELD((void *)scene->actors[0], s8 *, 0xD) = 0;
        M2C_FIELD((void *)scene->actors[0], s8 *, 8) = 0;
        M2C_FIELD((void *)scene->actors[0], s8 *, 4) = 0;
        D_800C0F9A = 0;
        Pad_script_held = 0;
        scene->substep = (u8) (scene->substep + 1);
        return;
    case 1:
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        scene->active = 0;
        return;
    }
}

/* Scene 0x1C: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene1C_main(SCENE_WORK *scene) {
    D_801166A8[scene->step](scene);
}

#include "stage_find_object.h"
extern StageFindObject Actor_pool[];
extern u16 Player_pos;
extern u16 Player_pos_y;
extern u16 Player_pos_z;
extern u16 Player_heading;
extern s8 Scene1F_skipped;

/* Scene 0x1F, step 0. Once the player can be taken over, finds the actor of
   kind 9, routine 2 (the struct calls these type and kind), keeps it in scene
   slot 0 and holds the player where they stand. */
void Scene1F_step0(SCENE_WORK *scene) {
    StageFindObject *chara;
    s32 i;

    if (Pl_control_take_try(&Player_work) != 0) {
        for (i = 0, chara = Actor_pool; i < 16; i++, chara++) {
            if (chara->active && chara->type == 9 && chara->kind == 2) {
                break;
            }
        }
        *(StageFindObject **)&scene->actors[0] = chara;
        Player_status_flag |= 0x10;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Scene1F_skipped = 0;
        Player_place_x = Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = Player_pos << 16;
        Player_place_y_fixed = Player_pos_y << 16;
        Player_place_z_fixed = Player_pos_z << 16;
        Player_place_heading = Player_heading;
        scene->substep = 0;
        scene->cue_step = 0;
        scene->x7 = 0;
        scene->step++;
    }
}

void MojiTaskExec2(s32, s32);
s32 Sce_skip_check(void);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
s16 Vec_heading(u8 *, void *);
void Actor_free(s32);
void Moji_task_kill(s32);
extern s32 Sce_camera_target_x;
extern s32 Sce_camera_target_y;
extern s32 Sce_camera_target_z;
extern s32 D_800BC770;
extern s32 D_800BC774;
extern s32 D_800BC778;
extern s32 Moji_flag;

/* Scene 0x1F, step 1. Shows message 0x70, hides the player and looks from a
   fixed camera view; then shows the player, has the slot 0 actor move off and
   keeps the player turned toward it. The actor is turned at a set point and
   freed further on, which ends the step. The skip button ends it at once. */
void Scene1F_step1(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *chara;

    switch (scene[5]) {
    case 0:
        MojiTaskExec2(0, 0x70);
        M2C_FIELD(scene, u8 **, 0x24)[0xD] = 1;
        M2C_FIELD(scene, u8 **, 0x24)[0xE] = 8;
        Player_place_x = -0xB12;
        Player_place_y = -1;
        Player_place_z = -0x5289;
        Player_place_x_fixed = -0x0B120000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = 0xAD770000;
        Player_place_rot_x = 0;
        Player_status_flag |= 0x10;
        Player_place_heading = Vec_heading(player + 0x438, M2C_FIELD(scene, u8 **, 0x24) + 0x14);
        Player_place_rot_z = 0;
        Sce_camera_start(0, 0, 0);
        Sce_camera_target_x = 0xF6400000;
        Sce_camera_target_y = 0xFF7C0000;
        Sce_camera_target_z = 0xAEB90000;
        D_800BC770 = 0x08000000;
        D_800BC774 = 0;
        D_800BC778 = 0;
        *player &= 0xFD;
        scene[5]++;
        break;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            *player |= 2;
            M2C_FIELD(scene, u8 **, 0x24)[0xD] = 1;
            M2C_FIELD(scene, u8 **, 0x24)[0xE] = 2;
            M2C_FIELD(M2C_FIELD(scene, u8 **, 0x24), s16 *, 0x44) = 0x320;
            Camera_mode = 1;
            Camera_reset();
            scene[5]++;
        }
        break;
    case 2:
        chara = M2C_FIELD(scene, u8 **, 0x24);
        if (M2C_FIELD(chara, s16 *, 0x56) == 0x800) {
            Player_status_flag |= 0x10;
            Player_place_heading = Vec_heading(player + 0x14, M2C_FIELD(scene, u8 **, 0x24) + 0x14);
            if (M2C_FIELD(M2C_FIELD(scene, u8 **, 0x24), s16 *, 0x18) >= -0x3B23) {
                M2C_FIELD(M2C_FIELD(scene, u8 **, 0x24), s16 *, 0x56) = 0xC00;
            }
        } else if (M2C_FIELD(chara, s16 *, 0x14) >= 0x12D) {
            Actor_free((s32)chara);
        }
        if (M2C_FIELD(M2C_FIELD(scene, u8 **, 0x24), s8 *, 0) == 0) {
            scene[5] = 0;
            scene[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0 && scene[4] == 1) {
        *(u8 *)&Scene1F_skipped = 1;
        Moji_task_kill(0);
        scene[5] = 0;
        scene[4]++;
    }
}

void Sce_phase_advance(void);

/* Scene 0x1F, step 2. If the step before was skipped, places the player, frees
   the slot 0 actor and resets the camera. Then releases the player, advances
   the story phase and ends the scene. */
void Scene1F_step2(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        if (*(u8 *)&Scene1F_skipped != 0) {
            Player_place_x = -0xB12;
            Player_place_y = -1;
            Player_place_z = -0x5289;
            Player_place_x_fixed = -0x0B120000;
            Player_place_y_fixed = -0x10000;
            Player_place_z_fixed = 0xAD770000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_rot_z = 0;
            *player |= 2;
            Player_status_flag |= 0x10;
            Actor_free(*(s32 *)&scene->actors[0]);
            Camera_mode = 1;
            Camera_reset();
        }
        scene->substep++;
        break;
    case 1:
        Pl_control_return((M2C_UNK *)player);
        Sce_phase_advance();
        scene->active = 0;
        break;
    }
}

/* Scene 0x1F: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene1F_main(SCENE_WORK *scene) {
    D_801166B4[scene->step](scene);
}

/* Does nothing. */
void func_801048D8(void) {
}

RODATA_FILE(01);
RODATA_WORDS(D_80100108, "0xFFFF1637, 0x00004E3A");
extern u8 Scene_work[];

typedef struct {
    s16 x, y, z, pad;
} Spot_801048E0;

/* The player's script in scene 0x60: stands on a fixed spot, waits for part 3
   of the cue, turns to face a point, waits 10 frames and then moves forward
   for as long as the scene lasts. Step in byte 0xD, timer in byte 0xE. */
void Scene60_player_walk(void *arg) {
    extern Spot_801048E0 D_80100108;
    u8 *player = arg;
    u8 *scene = (u8 *)&Scene_work;

    switch (*(s8 *)(player + 0xD)) {
    case 0:
        *(s16 *)(player + 0x438) = 0x174B;
        *(s16 *)(player + 0x43A) = -1;
        *(s16 *)(player + 0x43C) = 0x4DA0;
        *(s16 *)(player + 0x440) = 0;
        *(s16 *)(player + 0x442) = 0x524;
        *(s16 *)(player + 0x444) = 0;
        *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
        *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
        *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
        player[0xD]++;
    case 1:
        player[0x448] = 0x30;
        *(s32 *)(player + 0x184) = 0;
        player[0xD]++;
        break;
    case 2:
        if (scene[9] == 3) {
            player[0xD]++;
        }
        break;
    case 3: {
        Spot_801048E0 point = D_80100108;
        s16 turn = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(player + 0x14, &point, *(s16 *)(player + 0x56), 0x40);

        *(s16 *)(player + 0x442) = (*(u16 *)(player + 0x442) + turn) & 0xFFF;
        if (turn == 0) {
            player[0x448] = 0xC;
            player[0xE] = 0xA;
            player[0xD]++;
        }
        break;
    }
    case 4:
        if (--*(s8 *)(player + 0xE) == 0) {
            player[0xD]++;
        }
        break;
    case 5:
        ((void (*)(void *, s32, s32, s32))Pl_place_move_by_heading)(player, 0x50, 0, 0);
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_80116790[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void Scene60_player_run(void *player) {
    D_80116790[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 Player_mode;
extern s8 Player_action;
extern s32 D_800B51BC;
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK Scene60_camera_script;
extern M2C_UNK Scene60_cue_tbl;

/* Sets up scene 0x60: takes the scene camera, sets its camera script and cue
   list, and puts the player in scripted mode with bytes 0xC to 0xF cleared,
   which starts the player's script. */
void Scene60_cue_start(SCENE_WORK *scene) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &Scene60_camera_script;
    scene->cue = &Scene60_cue_tbl;
    Player_mode = 3;
    Player_action = 0;
    D_800B51BC = 0;
}

