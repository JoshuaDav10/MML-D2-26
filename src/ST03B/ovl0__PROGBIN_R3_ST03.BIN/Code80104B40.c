#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

typedef struct ENTITY_FUNCS {
    void (*init)(void *);
    void (*act)(void *);
} ENTITY_FUNCS;

typedef struct ENTITY_WORK {
    u8             pad0[0x8];
    u8             routine;      /* 0x008; 0xFF = dead */
    u8             pad9[0xA4 - 0x9];
    ENTITY_FUNCS  *funcs;        /* 0x0A4 */
} ENTITY_WORK;

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene60_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

s32 Sce_flag_on();
s32 Cd_xa_control();
s32 Sce_skip_check();
s32 Sce_camera_move();
s32 Sce_cue_update();
s32 Camera_reset();
s32 Draw_scale_1();
s32 Pl_control_take_try();
s32 Pl_control_return();
s32 Moji_task_kill();
s32 Scene60_cue_start();
s32 Scene60_player_run();
extern u8 Player_work[];

typedef struct { u8 pad0[6]; u8 flags; } Door_80104B80;

typedef struct {
    u8 active, pad1[3];
    u8 step, pad5[0x1F];
    Door_80104B80 *door;
    u8 pad28[0xA4 - 0x28];
    u8 *script;
} Scene_80104B80;

/* Scene 0x60. Waits until the player can be taken over, sets the scene up and
   runs the cue, the player's script and the camera until the shot byte of the
   cue is 0xFF. A skip instead closes the text, stops the voice, resets the
   camera and clears bit 0 of byte 6 of the slot 0 actor. Both ways end by
   releasing the player, asking for the support menu (byte 0x81 of the game
   work) and setting flag 0x45. */
void Scene60_main(void *arg) {
    extern s8 Camera_mode;
    extern s8 Game_support_menu_request;
    Scene_80104B80 *scene = arg;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(Player_work) != 0) {
            ((void (*)(void *))Scene60_cue_start)(scene);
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
        ((void (*)(void *))Scene60_cue_run)(scene);
        ((void (*)(void *))Scene60_player_run)(Player_work);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 2) {
            scene->step = 11;
        }
        break;
    case 10:
        ((void (*)(s32))Moji_task_kill)(0);
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Draw_scale_1)();
        Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        scene->door->flags &= ~1;
        scene->step++;
        break;
    case 11:
        ((void (*)(void *))Pl_control_return)(Player_work);
        Game_support_menu_request = 1;
        scene->active = 0;
        ((void (*)(s32))Sce_flag_on)(0x45);
        break;
    }
}

/* Does nothing. */
void Scene61_cue_none(void) {
}

extern u8 *Scene_actors;
extern u8 *Scene_actor_slot1;
s32 MojiTaskExec2();
extern u8 Moji_flag[8];
extern u8 Scene_work[];
s32 Sce_cue_next();
s32 Vec_turn_step();

#define TURN_80104D04(target) (((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, (target) + 0x14, *(s16 *)(actor + 0x56), 0x800))

/* The player's part in scene 0x61, stepped by player byte 0xD: put the player at a fixed place, turn
 * them to one scene actor and later to another, and start messages 0xB3 and 0xB8 when the cue reaches
 * its parts 1 and 6. Moves to the next cue once the message window has closed. */
void Scene61_player_talk(void *arg) {
    u8 *actor = arg;
    u8 *scene = (u8 *)&Scene_work;

    switch ((s8)((PLAYER_WORK *)actor)->script_step) {
    case 0:
        ((PLAYER_WORK *)actor)->saved_x = 0x16F7;
        ((PLAYER_WORK *)actor)->saved_y = -1;
        ((PLAYER_WORK *)actor)->saved_z = 0x4E9A;
        ((PLAYER_WORK *)actor)->saved_pitch = 0;
        ((PLAYER_WORK *)actor)->saved_heading = 0xC1C;
        ((PLAYER_WORK *)actor)->saved_roll = 0;
        ((PLAYER_WORK *)actor)->script_anim = 0x30;
        ((PLAYER_WORK *)actor)->examine_obj = 0;
        ((PLAYER_WORK *)actor)->saved_x_fixed = ((PLAYER_WORK *)actor)->saved_x << 16;
        ((PLAYER_WORK *)actor)->saved_y_fixed = ((PLAYER_WORK *)actor)->saved_y << 16;
        ((PLAYER_WORK *)actor)->saved_z_fixed = ((PLAYER_WORK *)actor)->saved_z << 16;
        ((PLAYER_WORK *)actor)->script_step++;
        break;
    case 1:
        ((PLAYER_WORK *)actor)->saved_heading = (*(u16 *)&((PLAYER_WORK *)actor)->saved_heading + TURN_80104D04(*(u8 **)&Scene_actor_slot1)) & 0xFFF;
        ((PLAYER_WORK *)actor)->script_step++;
    case 2:
        if (((SCENE_WORK *)scene)->part == 1) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB3);
            ((PLAYER_WORK *)actor)->script_step++;
        }
        break;
    case 4:
        if (((SCENE_WORK *)scene)->part == 5) {
            ((PLAYER_WORK *)actor)->saved_heading = (*(u16 *)&((PLAYER_WORK *)actor)->saved_heading + TURN_80104D04(*(u8 **)&Scene_actors)) & 0xFFF;
            ((PLAYER_WORK *)actor)->script_step++;
        }
        break;
    case 5:
        if (((SCENE_WORK *)scene)->part == 6) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB8);
            ((PLAYER_WORK *)actor)->script_step++;
        }
        break;
    case 3:
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((PLAYER_WORK *)actor)->script_step++;
            ((void (*)(void))Sce_cue_next)();
        }
        break;
    }
}
#undef TURN_80104D04

void Vec_fixed_to_short(void *, void *);
extern s32 (*Scene61_player_script_tbl[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void Scene61_player_run(PLAYER_WORK *player) {
    Scene61_player_script_tbl[(s8)player->script_no]();
    Vec_fixed_to_short(&player->saved_x_fixed, &player->saved_x);
    Vec_fixed_to_short(&player->x_fixed, &player->x);
}

void Sce_camera_start(s32, s32, s32);
void *Sce_actor_spawn(u8 *);
extern s8 Player_mode;
extern s8 Player_action;
extern s32 Player_script_step;
extern u8 *Sce_camera_script;
extern u8 Scene61_camera_script[];
extern u8 Scene61_actor_entry_tbl[];
extern u8 Scene61_cue_tbl[];

/* First frame of scene 0x61: takes the camera, sets the camera script and the cue list, spawns the
 * two scene actors (clearing bit 0x20 of byte 6 of the first) and puts the player in scripted mode
 * with the scene's own player routine and step reset to 0. */
void Scene61_cue_start(SCENE_WORK *actor) {
    OBJ_WORK *obj;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene61_camera_script;
    actor->cue = Scene61_cue_tbl;
    obj = Sce_actor_spawn(Scene61_actor_entry_tbl);
    obj->enable &= 0xDF;
    Sce_actor_spawn(Scene61_actor_entry_tbl + 0x14);
    Player_mode = 3;
    Player_action = 0;
    Player_script_step = 0;
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene61_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_WORDS(D_80100174, "0x00000000");
