#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Step 0 of scene 0, the walk through an exit: removes the player's shots and asks for
 * control of the player (Pl_control_take_try, which stops the pad). Once that is given, sets the
 * scene's cue list and the leaving camera script for the exit's quarter turn, then goes to
 * step 1. */
void Sce_exit_scene_start(void *arg) {
    typedef struct {
        u8 pad0[6];
        u8 flags;
    } Player_80048620;
    extern s32 Player_work;
    extern u8 Area_change_work[];
    extern s32 Sce_exit_scene_leave_camera_tbl[];
    extern u8 Sce_exit_scene_cue_tbl[];
    extern s32 Sce_camera_script;
    void Obj_work_flag_change();
    s32 Pl_control_take_try();
    EXIT_SCENE *scene = arg;
    AREA_CHANGE *area_change = Area_change_work;

    switch (scene->substep) {
    case 0:
        ((Player_80048620 *)&Player_work)->flags |= 3;
        Obj_work_flag_change(8, 0x80);
        scene->substep++;
    case 1:
        if (Pl_control_take_try(&Player_work) != 0) {
            Sce_camera_script = Sce_exit_scene_leave_camera_tbl[area_change->exit_heading >> 10];
            scene->cue = Sce_exit_scene_cue_tbl;
            M2C_FIELD(scene, s32 *, 0xC) = 0;
            scene->substep = 0;
            scene->step++;
        }
        break;
    }
}

/* Step 1 of scene 0: puts the scripted player 0x40 units from the exit's point, asks the
 * doors to open (flag 0x7B1; 0x7B2 is waited on), walks the player forward, asks for the
 * area change, then does the same from the arrival point and goes to step 2. */
void Sce_exit_scene_walk(void *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_80048704;
    typedef struct {
        u8 pad0[8];
        u8 mode, mode_step;
        u8 padA[0xC];
        s16 height;
        u8 pad18[0x410];
        s32 fixedX, fixedY, fixedZ, pad434;
        s16 x, y, z, pad43E;
        s16 rotX, rotY, rotZ, pad446;
        u8 script_anim;
    } Player_80048704;
    typedef struct {
        Vec_80048704 from;
        Vec_80048704 to;
        s16 fromYaw, toYaw;
        u8 state, pad15[3], count, mode;
    } Warp_80048704;
    extern s32 Player_work;
    extern Warp_80048704 Area_change_work;
    extern s8 Area_change_state;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern s32 Sce_exit_scene_arrive_camera_tbl[];
    extern s32 Sce_camera_script;
    extern s32 rsin();
    extern s32 rcos();
    s32 Sce_flag_test();
    M2C_UNK Sce_flag_on();
    M2C_UNK Sce_flag_off();
    void Sce_camera_start();
    void Sce_camera_move();
    void Sce_cue_update();
    void Sce_exit_scene_forward_hold();
    u8 *scene = arg;
    Player_80048704 *player = (Player_80048704 *)&Player_work;
    Warp_80048704 *warp = &Area_change_work;

    switch (scene[5]) {
    case 0:
        Sce_camera_start(warp->from.x, warp->from.y, warp->from.z);
        player->mode = 3;
        player->mode_step = 1;
        player->x = warp->from.x + ((rsin(warp->fromYaw) * 0x40) >> 12);
        player->y = player->height;
        player->z = warp->from.z + ((rcos(warp->fromYaw) * 0x40) >> 12);
        player->rotX = 0;
        player->rotZ = 0;
        player->script_anim = 0x30;
        player->fixedX = player->x << 16;
        player->fixedY = player->y << 16;
        player->fixedZ = player->z << 16;
        player->rotY = warp->fromYaw;
        scene[5]++;
        break;
    case 2:
        if (Sce_flag_test(0x7B2) == 0) {
            player->mode_step++;
            scene[0xA] = 0;
            scene[5]++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x7B2) == 0) {
            Area_change_state = 1;
            Area_change_fade_out = 0xA;
            Area_change_fade_in = 2;
            scene[5]++;
        }
        break;
    case 6:
        if (Area_change_state == 2) {
            scene[5]++;
        }
        break;
    case 7:
        if (Sce_flag_test(0x7B2) == 0) {
            Area_change_state = 3;
            scene[5]++;
        }
        break;
    case 8:
        if (Area_change_state == 0) {
            Sce_camera_script = Sce_exit_scene_arrive_camera_tbl[warp->toYaw >> 10];
            Sce_camera_start(warp->to.x, warp->to.y, warp->to.z);
            player->mode = 3;
            player->mode_step = 1;
            player->x = warp->to.x + ((rsin(warp->toYaw) * 0x40) >> 12);
            player->y = warp->to.y - 1;
            player->z = warp->to.z + ((rcos(warp->toYaw) * 0x40) >> 12);
            player->rotX = 0;
            player->rotZ = 0;
            player->script_anim = 0x30;
            player->fixedX = player->x << 16;
            player->fixedY = player->y << 16;
            player->fixedZ = player->z << 16;
            player->rotY = warp->toYaw;
            scene[5]++;
        }
        break;
    case 1:
    case 9:
        scene[5]++;
        Sce_flag_on(0x7B1);
        break;
    case 10:
        if (Sce_flag_test(0x7B2) == 0) {
            player->mode_step++;
            scene[5]++;
        }
        break;
    case 3:
    case 11:
        Sce_exit_scene_forward_hold(scene);
        break;
    case 4:
    case 12:
        Sce_flag_off(0x7B1);
        scene[5]++;
        break;
    case 13:
        if (Sce_flag_test(0x7B2) == 0) {
            Sce_flag_off(0x7B0);
            Sce_flag_on(0x7B3);
            scene[5] = 0;
            scene[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Camera_reset();
M2C_UNK Pl_control_return(M2C_UNK *);
extern s8 Camera_mode;
extern M2C_UNK Player_work;

/* Step 2 of scene 0, the end: resets the player's action state and sets mode, action and
 * step to 0, gives the camera back, clears flag 0x7B3 and ends the scene. */
void Sce_exit_scene_end(s8 *scene) {
    Pl_control_return(&Player_work);
    (*(s32 *)&((PLAYER_WORK *)&Player_work)->mode) = 0;
    Camera_mode = 1;
    Camera_reset();
    Sce_flag_off(0x7B3);
    *scene = 0;
}

/* Holds the forward key down for the player, as a scene, and moves scene 0 on when done.
 * The first walk ends when the scene's cue clock reaches 0x25; the second when it passes
 * the byte table's entry for the stage that was left (read as the first walk starts). The
 * clock runs from the start of the scene, so an entry of 0, which most stages have, ends
 * the second walk at once. Both leave the player with the pad ignored. */
void Sce_exit_scene_forward_hold(void *arg) {
    typedef struct {
        u8 pad0[0xBD];
        u8 control;
        u8 padBE[0x66];
        u16 key_forward;
    } Player_80048A9C;
    typedef struct {
        u8 pad0[0x50];
        s8 stage_no;
    } Game_80048A9C;
    extern s32 Player_work;
    extern Game_80048A9C Game_work;
    extern u8 Sce_exit_scene_walk_time_tbl[];
    extern u16 Pad_script_held[];
    EXIT_SCENE *scene = arg;
    u16 *pad;
    Player_80048A9C *player = (Player_80048A9C *)&Player_work;

    Pad_script_held[0] = 0;
    switch (M2C_FIELD(scene, u8 *, 0xA)) {
    case 0:
        scene->walk_frames = Sce_exit_scene_walk_time_tbl[Game_work.stage_no];
        ((Player_80048A9C *)&Player_work)->control |= 0x20;
        M2C_FIELD(scene, u8 *, 0xA)++;
    case 1:
        pad = Pad_script_held;
        *pad = player->key_forward;
        if (scene->cue_time >= 0x25) {
            goto release;
        }
        break;
    case 2:
        ((Player_80048A9C *)&Player_work)->control |= 0x20;
        M2C_FIELD(scene, u8 *, 0xA)++;
    case 3:
        pad = Pad_script_held;
        *pad = player->key_forward;
        if (scene->walk_frames < scene->cue_time) {
        release:
            scene->substep++;
            M2C_FIELD(scene, u8 *, 0xA)++;
            {
                u8 control = player->control;

                *pad = 0;
                player->control = (control & 0xDF) | 0x40;
            }
        }
        break;
    }
}

