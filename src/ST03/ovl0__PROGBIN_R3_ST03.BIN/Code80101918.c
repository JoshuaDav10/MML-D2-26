#include "common.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80115370[])(u8 *);
extern void (*D_801166A8[])(u8 *);
extern void (*D_801166B4[])(u8 *);

#include "stage_sprite_def.h"
u8 *func_8010FD1C(StageSpriteDef *, u8, u8, s16, s32, s32);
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
extern u8 *D_8011CA70[];

/* Builds the four objects of the chosen set from their definitions. */
void func_80101918(s32 set) {
    StageSpriteDef *def;

    D_801152E0 = 1;
    switch (set) {
    case 0:
        def = D_80115148;
        D_8011CA70[0] = func_8010FD1C(def, D_80115150, D_80115151, D_80115152, D_80115154, 0);
        D_8011CA70[1] = func_8010FD1C(++def, D_80115160, D_80115161, D_80115162, D_80115164, 0);
        D_8011CA70[2] = func_8010FD1C(++def, D_80115170, D_80115171, D_80115172, D_80115174, 0);
        D_8011CA70[3] = func_8010FD1C(++def, D_80115180, D_80115181, D_80115182, D_80115184, 0);
        break;
    case 1:
        def = D_80115188;
        D_8011CA70[0] = func_8010FD1C(def, D_80115190, D_80115191, D_80115192, D_80115194, 0);
        D_8011CA70[1] = func_8010FD1C(++def, D_801151A0, D_801151A1, D_801151A2, D_801151A4, 0);
        D_8011CA70[2] = func_8010FD1C(++def, D_801151B0, D_801151B1, D_801151B2, D_801151B4, 0);
        D_8011CA70[3] = func_8010FD1C(++def, D_801151C0, D_801151C1, D_801151C2, D_801151C4, 0);
        break;
    }
}

/* Puts the four tracked objects into state 2. */
void func_80101B2C(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        D_8011CA70[i][8] = 2;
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

/* Advances a three-stage flag cycle on a timer and spawns that stage's entries. */
void func_80101B70(void) {
    s32 bits;
    u8 *count;
    u8 first;
    u8 i;

    bits = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch ((u8)bits) {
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
        count = &D_80115368[(u8)bits];
        first = 0xA;
    } else {
        count = &D_80115364[(u8)bits];
        first = 2;
    }
    for (i = 0; i < *count; i++) {
        Sce_actor_spawn_unslotted(&D_801151C8[first + i]);
    }
}

void Scene08_main(u8 *work) {
    D_80115370[work[0x4]](work);
}

extern M2C_UNK Player_work;
extern s8 Camera_mode;
extern M2C_UNK *Sce_camera_script;
extern u8 *D_8011CB30[];
extern u8 *D_8011CB34[];
extern s32 Moji_flag;
extern s8 D_800C1B11;
extern u8 D_80115FB4[];
extern u8 D_80115FC4[];
extern u8 D_8011600C[];
extern u8 D_80116034[];
s32 func_80042238(M2C_UNK *);
s32 Sce_skip_check(void);
void MojiTaskExec2(s32, s32);
void MojiTaskKill();
void Sound_call();
void Sound_effect_off_all();
void Cd_xa_control();
void Sce_cue_next();
void Sce_cue_reset();
void func_80063BA8();
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Vec_fixed_to_short(void *, void *);
M2C_UNK func_80042314(M2C_UNK *);
void func_80103AB0(s8 set);
void func_80103BA0();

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

/* Plays a story scene: takes hold of the player, places the two other
   people, steps through four messages and lets the player go. The skip
   button cuts the scene short at any point once it is under way. */
void func_80101D54(void *arg) {
    Scene_80101D54 *scene = arg;
    Player_80101D54 *player = (Player_80101D54 *)&Player_work;
    Npc_80101D54 *npc;

    switch (scene->step) {
    case 0:
        scene->step++;
    case 1:
        if (!((s32 (*)(void *))func_80042238)(player)) {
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
        npc = *(Npc_80101D54 **)&D_8011CB30;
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
        npc = *(Npc_80101D54 **)&D_8011CB30;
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
        npc = *(Npc_80101D54 **)&D_8011CB30;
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
            ((void (*)(void *))func_80042314)(player);
            scene->active = 0;
            *(u8 *)&Camera_mode = 1;
            ((void (*)(s32))Sce_flag_on)(3);
            ((void (*)(void))func_80103BA0)();
            ((void (*)(s32))func_80103AB0)(0);
        }
        break;
    }
    if (scene->step >= 2 && scene->line->cmd != 0xFF) {
        scene->line->run(scene);
    }
    if (scene->step >= 3 && scene->step < 11 && ((s32 (*)(void))Sce_skip_check)()) {
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))func_80063BA8)();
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
s32 func_80048E6C();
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

/* Runs the scene that takes over the player: waits for a landing, turns the
   player, shows a line, moves the player to the marked spot, plays the cue
   list and hands control back. The scene can be skipped (Sce_skip_check). */
void func_80102224(void *arg) {
    extern Partner_80102224 *D_8011CB3C[];
    Player_80102224 *player = (Player_80102224 *)&Player_work;
    s16 turn;

    switch (event->state) {
    case 0:
    case 1:
        if (((s32 (*)(void *))func_80042238)(player) == 0) {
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
            if (player->pos.y == ((s32 (*)(void *))func_80048E6C)(player)) {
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
            ((void (*)(void))func_80103BA0)();
            ((void (*)(s32))func_80103AB0)(1);
        }
        break;
    case 6:
        event->state++;
        player->goalRot.y = 0;
        Sce_flag_on(4);
        ((void (*)(void))func_80103BA0)();
        ((void (*)(s32))func_80103AB0)(1);
        break;
    case 7:
        event->active = 0;
        ((void (*)(void *))func_80042314)(player);
        break;
    }
    if (event->state == 4 && event->cue->kind != 0xFF) {
        event->cue->run(event);
    }
    if (event->state >= 2 && event->state < 6 && ((s32 (*)(void))Sce_skip_check)() != 0) {
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))func_80063BA8)();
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
void func_80103CC4();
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
#define cast ((Cast_8010263C *)D_8011CB30)
/* The scene with four actors: the player turns to the speaker, the view
   changes, the dialogue pages move the actors along, and the scene ends by
   itself (11) or is skipped with a button (12). */
void func_8010263C(void *arg) {
    Actor_8010263C *player = (Actor_8010263C *)&Player_work;
    Actor_8010263C *obj;
    Vec32_8010263C focus;
    Vec16_8010263C pos;

    switch (work->step) {
    case 0:
        obj = cast->speaker;
        pos = obj->pos;
        focus.x = obj->pos.x;
        focus.y = obj->pos.y - 0x50;
        focus.z = obj->pos.z;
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
        if (!(*(s32 *)&Moji_flag & 0x8000000) && ((s32 (*)(void *))func_80042238)(player) != 0) {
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
            ((void (*)(void))func_80103BA0)();
            ((void (*)(s32))func_80103AB0)(1);
            ((void (*)(s32))Sce_flag_off)(0x606);
            ((void (*)(s32))Sce_flag_off)(0x607);
            obj = cast->first;
            obj->active = 1;
            obj->routine = 0;
            obj = cast->second;
            obj->active = 1;
            obj->routine = 0;
            obj = cast->speaker;
            obj->active = 1;
            obj->routine = 0;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            player->flags |= 2;
            ((void (*)(void))Sce_cue_next)();
            obj = cast->first;
            obj->stage = 1;
            obj->state.both = 0;
            obj = cast->speaker;
            obj->stage = 2;
            obj->state.both = 0;
            obj->target = cast->first->slot;
        }
        break;
    case 4:
        if (((s32 (*)(s32))Sce_flag_test)(0x606) != 0) {
            ((void (*)(s32))Sce_flag_off)(0x606);
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x2F);
            obj = cast->first;
            obj->stage = 3;
            obj->state.both = 0;
            obj = cast->speaker;
            obj->stage = 0;
            obj->state.both = 0;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x31);
            obj = cast->first;
            obj->stage = 0;
            obj->state.both = 0;
            obj = cast->second;
            obj->stage = 2;
            obj->state.both = 0;
        }
        break;
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x33);
            obj = cast->first;
            obj->stage = 3;
            obj->state.both = 0;
            obj = cast->second;
            obj->stage = 0;
            obj->state.both = 0;
        }
        break;
    case 7:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->step++;
            obj = cast->first;
            obj->stage = 2;
            obj->state.both = 0;
            obj->target = cast->second->slot;
            obj->other = cast->target->slot;
            work->timer = 0xC8;
        }
        break;
    case 8:
        if (--work->timer == 0x8C) {
            obj = cast->speaker;
            obj->stage = 1;
            obj->state.both = 0;
            obj->target = cast->target->slot;
        }
        if (work->timer == 0x50) {
            work->step++;
            obj = cast->second;
            obj->stage = 1;
            obj->state.both = 0;
            obj->target = cast->target->slot;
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
            ((void (*)(s32))func_80103CC4)(3);
            ((void (*)(s32))func_80103CC4)(4);
            ((void (*)(s32))func_80103CC4)(1);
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
        ((void (*)(void *))func_80042314)(player);
        *(s8 *)&Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        ((void (*)(s32))func_80103CC4)(5);
        work->active = 0;
        ((void (*)(s32))Sce_flag_on)(0);
        break;
    case 12:
        ((void (*)(void))Camera_return)();
        ((void (*)(void *))func_80042314)(player);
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
        ((void (*)(s32))func_80103CC4)(3);
        ((void (*)(s32))func_80103CC4)(4);
        ((void (*)(s32))func_80103CC4)(1);
        ((void (*)(s32))func_80103CC4)(5);
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))func_80063BA8)();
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

/* Runs a cutscene step by step: camera, messages, timed sounds and the other
   actors' poses. The player can skip it, which jumps to the last steps. */
void func_80102DBC(void *arg) {
    extern Actor_80102DBC *D_8011CB38, *D_8011CB3C;
    extern Cue_80102DBC *D_8011CA80;
    Event_80102DBC *event = arg;
    Actor_80102DBC *player = (Actor_80102DBC *)&Player_work;
    Vec32_80102DBC target;
    Vec16_80102DBC from;
    Actor_80102DBC *guide, *other;

    switch (event->step) {
    case 0:
        guide = ACTOR_80102DBC(D_8011CB30);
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
        if (!MOJI_BUSY_80102DBC && ((s32 (*)(void *))func_80042238)(player)) {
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
            ((void (*)(void))func_80103BA0)();
            ((void (*)(s32))func_80103AB0)(0xD);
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
            ((void (*)(void))func_80103BA0)();
            ((void (*)(s32))func_80103AB0)(0xE);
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
            ((void (*)(void))func_80103BA0)();
            ((void (*)(s32))func_80103AB0)(0xF);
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
        guide = ACTOR_80102DBC(D_8011CB30);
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
            ((void (*)(void *))func_80042314)(player);
            event->active = 0;
            *(s8 *)&Camera_mode = 1;
            ((void (*)(void))Camera_reset)();
            ((void (*)(void))func_80103BA0)();
            Sce_flag_on(6);
            Sce_flag_on(0xB);
            ((void (*)(s32))func_80103AB0)(0x10);
        }
        break;
    case 17:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            ((void (*)(void))Camera_return)();
            ((void (*)(void *))func_80042314)(player);
            event->active = 0;
            ((void (*)(void))func_80103BA0)();
            Sce_flag_on(6);
            Sce_flag_on(0xB);
            ((void (*)(s32))func_80103AB0)(0x10);
        }
        break;
    }
    if (event->step >= 3 && event->step < 0x10 && event->script->kind != 0xFF) {
        event->script->run(event);
    }
    if (event->step < 0x10 && ((s32 (*)(void))Sce_skip_check)()) {
        Sce_flag_on(0x607);
        ((void (*)(void))MojiTaskKill)();
        ((void (*)(void))func_80063BA8)();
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
#define PERSON_80103578(n) ((Person_80103578 *)D_8011CB30[n])
#define PLACE_80103578 ((void (*)(void *, void *))Vec_fixed_to_short)
#define SAY_80103578 ((void (*)(s32, s32))MojiTaskExec2)
#define SHOW_80103578 ((void (*)(s32))func_80103AB0)

/* Runs the meeting scene: takes over the player, places and walks them to the
   two people waiting, plays the cue list, turns the player toward the first
   person and hands control back. Flag 0x16 picks which of two spots is used.
   The scene can be skipped (Sce_skip_check). */
void func_80103578(void *arg) {
    Person_80103578 *person = PERSON_80103578(0);
    Person_80103578 *partner = PERSON_80103578(0);
    Player_80103578 *player = (Player_80103578 *)&Player_work;
    s16 turn;

    switch (event->state) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player) == 0) {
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
            ((void (*)(void))func_80103BA0)();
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
                ((void (*)(void *))func_80042314)(player);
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
        ((void (*)(void))func_80063BA8)();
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
        ((void (*)(void))func_80103BA0)();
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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A88(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_st03_model_set.h"
extern void Sce_actor_spawn(St03ModelEntry *);
extern u8 *Scene_actors[];
extern u32 D_8011536C;
extern St03ModelSet D_80116578[];
extern u8 *D_8011CB30[];

/* Loads every model of a set, records its pointer and marks its slot bit. */
void func_80103AB0(s8 set) {
    St03ModelSet *models;
    s16 i;
    s32 id;
    u8 *model;

    models = &D_80116578[set];
    D_8011536C = 0;
    for (i = 0; i < models->count; i++) {
        id = models->entries[i].id;
        Sce_actor_spawn(&models->entries[i]);
        model = D_8011CB30[id] = Scene_actors[id];
        model[6] &= 0xDF;
        D_8011536C |= 0x80000000 >> id;
    }
}

extern u32 D_8011536C;
extern u8 *D_8011CB30[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80103BA0(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8011536C != 0; i++) {
        if (D_8011536C & (0x80000000 >> i)) {
            obj = D_8011CB30[i];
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
            D_8011536C &= ~(0x80000000 >> i);
        }
    }
}

/* Runs the start routine of slot n when its bit is set in the waiting mask, then clears that bit. */
void func_80103CC4(n) s8 n; {
    u8 *entry;

    if (D_8011536C & (0x80000000U >> n)) {
        entry = D_8011CB30[n];
        switch (((s32 (*)(u8))Obj_class_from_id)(entry[1])) {
        case 0x20:
            entry[8] = 2;
            (*(void (****)())0x1F800058)[entry[2]][entry[4]](entry);
            break;
        case 0x60:
            entry[8] = 2;
            (*(void (***)())0x1F800060)[entry[2]](entry);
            break;
        }
        D_8011536C &= ~(0x80000000U >> n);
    }
}

u8 *Actor_alloc(void);
s32 func_80042238(M2C_UNK *);
extern u8 Player_status_flag;
extern s16 Pad_script_held;
extern s16 D_800C0F9A;
extern u8 D_8011CA88;
extern M2C_UNK Player_work;

/* Spawns the object for the next cutscene step and locks the player. */
void func_80103DC4(u8 *actor) {
    u8 *obj;

    if (func_80042238(&Player_work) != 0) {
        obj = Actor_alloc();
        if (obj != NULL) {
            obj[0] = 1;
            obj[2] = 0x24;
            obj[4] = 4;
            M2C_FIELD(obj, s16 *, 0x14) = 0x1884;
            M2C_FIELD(obj, s16 *, 0x16) = -1;
            M2C_FIELD(obj, s16 *, 0x18) = 0x5CDF;
            obj[3] = 0;
            M2C_FIELD(obj, s16 *, 0x56) = 0;
            obj[0xE] = 0;
            M2C_FIELD(obj, s32 *, 0x1C) = M2C_FIELD(obj, s16 *, 0x14) << 16;
            M2C_FIELD(obj, s32 *, 0x20) = M2C_FIELD(obj, s16 *, 0x16) << 16;
            M2C_FIELD(obj, s32 *, 0x24) = M2C_FIELD(obj, s16 *, 0x18) << 16;
            M2C_FIELD(actor, u8 **, 0x24) = obj;
        }
        D_800C0F9A = 0;
        Pad_script_held = 0;
        D_8011CA88 = 0;
        Player_status_flag = (Player_status_flag | 0x20) & 0xBF;
        actor[5] = 0;
        actor[6] = 0;
        actor[7] = 0;
        actor[4]++;
    }
}

extern u8 D_800BC730[];
void func_80053AA4(s32);

/* Runs the short scene: talks, walks the actor and the player into place, sets the camera, talks again, then moves on to the next stage of the event. */
void func_80103EBC(void *arg) {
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
    Event_80103EBC *event = arg;
    Camera_80103EBC *camera = (Camera_80103EBC *)&D_800BC730;
    Player_80103EBC *player = (Player_80103EBC *)&Player_work;

    switch (event->step) {
    case 0:
        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x6D);
        event->step++;
        break;
    case 1:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            event->prop->speed = 0x320;
            event->prop->action = 1;
            event->prop->phase = 2;
            if (player->angle < 0x800) {
                *(u16 *)&Pad_script_held = player->right;
            } else {
                *(u16 *)&Pad_script_held = player->left;
            }
            event->step++;
        }
        break;
    case 2:
        if (event->prop->z < 0x4588) {
            event->prop->speed = 0;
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
        if (*(u16 *)&Pad_script_held == 0 && event->prop->speed == 0) {
            event->prop->action = 1;
            event->prop->phase = 0;
            event->step++;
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
        event->prop->action = 1;
        event->prop->phase = 8;
        event->prop->z = 0x413C;
        event->prop->fixedZ = 0x413C0000;
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        camera->eye[0] = 0x19A10000;
        camera->eye[1] = 0xFF740000;
        camera->eye[2] = 0x41B20000;
        camera->target[0] = 0xA8E0000;
        camera->target[1] = 0x400000;
        camera->target[2] = 0;
        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x68);
        event->step++;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            event->step = 0;
            event->stage++;
        }
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() && event->stage == 1) {
        ((void (*)(s32))func_80053AA4)(0);
        *(u8 *)&D_8011CA88 = 1;
        event->step = 0;
        event->stage++;
    }
}

M2C_UNK Camera_reset();
M2C_UNK func_80042314(M2C_UNK *);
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
extern u8 D_8011CA88;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801041C8(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (D_8011CA88 != 0) {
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
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x18) = 0x413C;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x24) = 0x413C0000;
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xC) = 0x69;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 4) = 0;
        D_800C0F9A = 0;
        Pad_script_held = 0;
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        return;
    case 1:
        func_80042314(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        return;
    }
}

void Scene1C_main(u8 *work) {
    D_801166A8[work[0x4]](work);
}

#include "stage_find_object.h"
extern StageFindObject Actor_pool[];
extern u16 Player_pos;
extern u16 Player_pos_y;
extern u16 Player_pos_z;
extern u16 Player_heading;
extern s8 D_8011CA90;

/* Finds the type 9 object of kind 2 and copies the camera setup for it. */
void func_80104364(u8 *actor) {
    StageFindObject *obj;
    s32 i;

    if (func_80042238(&Player_work) != 0) {
        for (i = 0, obj = Actor_pool; i < 16; i++, obj++) {
            if (obj->active && obj->type == 9 && obj->kind == 2) {
                break;
            }
        }
        M2C_FIELD(actor, StageFindObject **, 0x24) = obj;
        Player_status_flag |= 0x10;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        D_8011CA90 = 0;
        Player_place_x = Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = Player_pos << 16;
        Player_place_y_fixed = Player_pos_y << 16;
        Player_place_z_fixed = Player_pos_z << 16;
        Player_place_heading = Player_heading;
        actor[5] = 0;
        actor[6] = 0;
        actor[7] = 0;
        actor[4]++;
    }
}

void MojiTaskExec2(s32, s32);
s32 Sce_skip_check(void);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
s16 Vec_heading(u8 *, void *);
void Actor_free(s32);
void func_80053AA4(s32);
extern s32 D_800BC740;
extern s32 D_800BC744;
extern s32 D_800BC748;
extern s32 D_800BC770;
extern s32 D_800BC774;
extern s32 D_800BC778;
extern s32 Moji_flag;

/* Cutscene: shows the message, then walks the companion and turns the camera to follow. */
void func_801044A4(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *obj;

    switch (actor[5]) {
    case 0:
        MojiTaskExec2(0, 0x70);
        M2C_FIELD(actor, u8 **, 0x24)[0xD] = 1;
        M2C_FIELD(actor, u8 **, 0x24)[0xE] = 8;
        Player_place_x = -0xB12;
        Player_place_y = -1;
        Player_place_z = -0x5289;
        Player_place_x_fixed = -0x0B120000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = 0xAD770000;
        Player_place_rot_x = 0;
        Player_status_flag |= 0x10;
        Player_place_heading = Vec_heading(player + 0x438, M2C_FIELD(actor, u8 **, 0x24) + 0x14);
        Player_place_rot_z = 0;
        Sce_camera_start(0, 0, 0);
        D_800BC740 = 0xF6400000;
        D_800BC744 = 0xFF7C0000;
        D_800BC748 = 0xAEB90000;
        D_800BC770 = 0x08000000;
        D_800BC774 = 0;
        D_800BC778 = 0;
        *player &= 0xFD;
        actor[5]++;
        break;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            *player |= 2;
            M2C_FIELD(actor, u8 **, 0x24)[0xD] = 1;
            M2C_FIELD(actor, u8 **, 0x24)[0xE] = 2;
            M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s16 *, 0x44) = 0x320;
            Camera_mode = 1;
            Camera_reset();
            actor[5]++;
        }
        break;
    case 2:
        obj = M2C_FIELD(actor, u8 **, 0x24);
        if (M2C_FIELD(obj, s16 *, 0x56) == 0x800) {
            Player_status_flag |= 0x10;
            Player_place_heading = Vec_heading(player + 0x14, M2C_FIELD(actor, u8 **, 0x24) + 0x14);
            if (M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s16 *, 0x18) >= -0x3B23) {
                M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s16 *, 0x56) = 0xC00;
            }
        } else if (M2C_FIELD(obj, s16 *, 0x14) >= 0x12D) {
            Actor_free((s32)obj);
        }
        if (M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s8 *, 0) == 0) {
            actor[5] = 0;
            actor[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0 && actor[4] == 1) {
        *(u8 *)&D_8011CA90 = 1;
        func_80053AA4(0);
        actor[5] = 0;
        actor[4]++;
    }
}

void Sce_phase_advance(void);

/* Cutscene step: moves the camera and releases the player, then ends itself. */
void func_80104778(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    switch (actor[5]) {
    case 0:
        if (*(u8 *)&D_8011CA90 != 0) {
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
            Actor_free(M2C_FIELD(actor, s32 *, 0x24));
            Camera_mode = 1;
            Camera_reset();
        }
        actor[5]++;
        break;
    case 1:
        func_80042314((M2C_UNK *)player);
        Sce_phase_advance();
        actor[0] = 0;
        break;
    }
}

void Scene1F_main(u8 *work) {
    D_801166B4[work[0x4]](work);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801048D8(void) {
}

RODATA_FILE(01);
RODATA_WORDS(D_80100108, "0xFFFF1637, 0x00004E3A");
extern u8 Scene_work[];

typedef struct {
    s16 x, y, z, pad;
} Spot_801048E0;

/* Player's part in a stage scene: stand at a fixed spot, turn to a point in the room, wait, then walk off. */
void func_801048E0(void *arg) {
    extern Spot_801048E0 D_80100108;
    u8 *actor = arg;
    u8 *scene = (u8 *)&Scene_work;

    switch (*(s8 *)(actor + 0xD)) {
    case 0:
        *(s16 *)(actor + 0x438) = 0x174B;
        *(s16 *)(actor + 0x43A) = -1;
        *(s16 *)(actor + 0x43C) = 0x4DA0;
        *(s16 *)(actor + 0x440) = 0;
        *(s16 *)(actor + 0x442) = 0x524;
        *(s16 *)(actor + 0x444) = 0;
        *(s32 *)(actor + 0x428) = *(s16 *)(actor + 0x438) << 16;
        *(s32 *)(actor + 0x42C) = *(s16 *)(actor + 0x43A) << 16;
        *(s32 *)(actor + 0x430) = *(s16 *)(actor + 0x43C) << 16;
        actor[0xD]++;
    case 1:
        actor[0x448] = 0x30;
        *(s32 *)(actor + 0x184) = 0;
        actor[0xD]++;
        break;
    case 2:
        if (scene[9] == 3) {
            actor[0xD]++;
        }
        break;
    case 3: {
        Spot_801048E0 spot = D_80100108;
        s16 turn = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, &spot, *(s16 *)(actor + 0x56), 0x40);

        *(s16 *)(actor + 0x442) = (*(u16 *)(actor + 0x442) + turn) & 0xFFF;
        if (turn == 0) {
            actor[0x448] = 0xC;
            actor[0xE] = 0xA;
            actor[0xD]++;
        }
        break;
    }
    case 4:
        if (--*(s8 *)(actor + 0xE) == 0) {
            actor[0xD]++;
        }
        break;
    case 5:
        ((void (*)(void *, s32, s32, s32))Pl_place_move_by_heading)(actor, 0x50, 0, 0);
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_80116790[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104A74(void *arg0) {
    D_80116790[M2C_FIELD(arg0, s8 *, 0xC)]();
    Vec_fixed_to_short(arg0 + 0x428, arg0 + 0x438);
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 Player_mode;
extern s8 Player_action;
extern s32 D_800B51BC;
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_801166C0;
extern M2C_UNK D_80116768;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104AD4(void *arg0) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &D_801166C0;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80116768;
    Player_mode = 3;
    Player_action = 0;
    D_800B51BC = 0;
}

