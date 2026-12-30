#include "common.h"
#include "memory_map.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Zeroes the panel parts at 0x801EF000 and the menu work (0xA0 bytes). The main program calls it
 * once, when this program's file has been read. */
void Support_work_clear(void) {
    void func_800177CC();
    extern u8 Support_menu_work;

    func_800177CC(MEM_MENU_PARTS, (MEM_MENU_PARTS + 0xFFC));
    func_800177CC(&Support_menu_work, &Support_menu_work + 0xA0);
}

extern s32 (*Support_state_tbl[])();
extern u8 Support_menu_work;
extern s16 Support_exit_code;

/* The program's frame: runs the routine of the state in the first byte of Support_menu_work and
 * returns the exit code. 0 keeps the menu open, a positive number leaves it, and -1 makes the main
 * program read the file again (set after a ride to another area). */
s16 Support_run(void) {
    Support_state_tbl[Support_menu_work]();
    return Support_exit_code;
}

extern u8 Support_menu_step;
extern s8 Game_stage_no;
extern s8 Support_stage_place_tbl[];
extern s32 Support_camera_target;
extern s32 Support_camera_target_y;
extern s32 Support_camera_target_z;
extern s32 Support_camera_distance;
extern s32 Support_camera_pitch;
extern s32 Support_camera_yaw;
extern u8 Support_figure1_mode;
extern u8 Support_figure2_mode;
void Sound_call();
void Sound_effect_off_all();
void Support_player_place();

/* State 0. Its first step places the two figures' records and the view, puts the player on the
 * spot listed for this stage and stops the sound effects. The next waits for the sound fade to end
 * and goes to state 1. */
void Support_state_start(void)
{
    extern s32 Support_figure1_work;
    extern s32 Support_figure1_flags;
    extern s32 Support_figure2_work;
    extern s32 Support_figure2_flags;
    extern u8 Sound_fade_bits;

    u8 *step = &Support_menu_step;

    switch (*step) {
    case 0:
    default:
        (*step)++;
        Support_figure1_work = 0x112003;
        Support_camera_distance = 0x180;
        Support_camera_yaw = 0x80;
        Support_camera_target = 0x40;
        Support_camera_target_y = -0x96;
        Support_camera_pitch = 0;
        Support_camera_target_z = 0;
        *(s32 *)&Support_figure1_mode = 0;
        Support_figure1_flags = 0x30000;
        *(s32 *)&Support_figure2_mode = 0;
        Support_figure2_work = 0x52003;
        Support_figure2_flags = 0x30000;
        Support_player_place(Support_stage_place_tbl[Game_stage_no]);
        Sound_effect_off_all();
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            *step = 0;
            Support_menu_work++;
            Sound_call(0x2B, 1, 0);
        }
        break;
    }
}

/* State 1. With story flag 0x24 set it clears the flag and goes to state 5. Otherwise it shows
 * message 1, the choice of whom to talk to, and takes the next state from the answer: 3, 4 or 2. */
void Support_state_greet(void)
{
    extern s32 Support_greet_state_tbl[];
    extern s32 Moji_flag;
    s32 Sce_flag_test(s32);
    void Sce_flag_off(s32);
    void MojiTaskExec(s32, s32, s32);
    u8 *step = &Support_menu_step;

    if (*step == 0) {
        if (Sce_flag_test(0x24) != 0) {
            *(s32 *)&Support_menu_work = 5;
            Sce_flag_off(0x24);
            goto done;
        }
        (*step)++;
        MojiTaskExec(0, MEM_MENU_MSG, 1);
    }
    if (Moji_flag >= 0) {
        *(s32 *)&Support_menu_work = Support_greet_state_tbl[Moji_flag & 0xFF];
    }
done:
    Support_draw();
}

/* State 2: shows the farewell message 0x1C, waits for it and then sets exit code 1. */
void Support_state_leave(void) {
    void MojiTaskExec(s32, s32, s32);
    void Support_draw();
    extern s32 Moji_flag;
    u8 *step = &Support_menu_step;
    u8 state = *step;

    switch (state) {
    case 0:
        MojiTaskExec(0, MEM_MENU_MSG, 0x1C);
        (*step)++;
        break;
    case 1:
        if (Moji_flag >= 0) {
            *step = state + 1;
        }
        break;
    case 2:
        Support_exit_code = 1;
        break;
    }
    Support_draw();
}

void Support_draw();
extern u8 Support_script_exit_code;
extern s32 Moji_flag;

/* State 6: once the text is done, takes the exit code from the byte a message script stored.
 * Message 0xB5 sets both this state and the code 2. */
void Support_state_script_exit(void) {
    if (Moji_flag >= 0) {
        Support_exit_code = (s16) (s8) Support_script_exit_code;
    }
    Support_draw();
}

typedef struct { u32 addr : 24; u32 len : 8; } A3Tag;
void Support_fixed_model_draw(void);
void Support_figures_draw(void);
void Support_figure1_run(void);
void Support_figure2_run(void);

/* Draws one frame of the scene: runs both figures, draws the fixed model and the figures, then
 * links the packet list at Draw_buf_now+0x80 into the ordering table of the current buffer. */
void Support_draw()
{
    extern u8 *Draw_buf_now;
    extern u32 Main_ot_tbl[][0x1000];
    s32 length;

    Support_figure1_run();
    Support_figure2_run();
    Support_fixed_model_draw();
    Support_figures_draw();
    length = 0x1000; /* entries in one ordering table */
    ((A3Tag *)Main_ot_tbl[*(u8 *)0x1F800000])->addr = ((A3Tag *)(Draw_buf_now + 0x80))->addr;
    ((A3Tag *)(Draw_buf_now + 0x80))->addr = (u32)&Main_ot_tbl[*(u8 *)0x1F800000][length - 1];
}

void Map_fixed_model_draw(void *, s32, s32, s32);
extern s32 Support_camera_target;
extern s32 Support_camera_distance;
extern s32 Support_camera_pitch;
extern s32 Support_camera_yaw;

/* Draws the fixed model, seen from the menu's camera. */
void Support_fixed_model_draw(void) {
    Map_fixed_model_draw(&Support_camera_target, Support_camera_distance, Support_camera_pitch, Support_camera_yaw);
}

void Actor_model_draw_unclipped(s32);

/* Draws the two figures. */
void Support_figures_draw(void) {
    Actor_model_draw_unclipped(MEM_MENU_FIGURE1);
    Actor_model_draw_unclipped(MEM_MENU_FIGURE2);
}

extern s32 (*Support_figure1_mode_tbl[])();
extern u8 Support_figure1_mode;

/* Runs the first figure's routine for its mode. This is the figure the camera turns to for the
 * menu of state 4. */
void Support_figure1_run(void) {
    Support_figure1_mode_tbl[Support_figure1_mode](MEM_MENU_FIGURE1);
}

typedef struct { s16 x, y, z, w; } Short4_801D85D4;
typedef struct { s32 x, y, z, w; } Fixed4_801D85D4;
typedef struct {
    u8 pad00[8];
    u8 state;                  /* 0x08 */
    u8 pad09[0x14 - 9];
    Short4_801D85D4 pos;       /* 0x14: whole part of the position */
    Fixed4_801D85D4 fine;      /* 0x1C: position in 1/65536 */
    Short4_801D85D4 last;      /* 0x2C */
    Fixed4_801D85D4 lastFine;  /* 0x34 */
    u8 pad44[0x54 - 0x44];
    s16 x54, x56, x58;         /* 0x54 */
    u8 pad5A[0x158 - 0x5A];
    s32 x158, x15C;            /* 0x158: drawing words */
} Object_801D85D4;

/* Mode 0 of the first figure: puts it at (-0x30, -0x48, 0x22) with heading -0x150, sets its
 * model, scale and animation 1, and goes to mode 1. */
void Support_figure1_init(Object_801D85D4 *object)
{
    void Obj_model_set();
    void Obj_anim_set();

    object->pos.x = object->last.x = -0x30;
    object->pos.y = object->last.y = -0x48;
    object->pos.z = object->last.z = 0x22;
    object->x58 = 0;
    object->x54 = 0;
    object->x56 = -0x150;
    object->fine.x = object->lastFine.x = object->pos.x << 16;
    object->fine.y = object->lastFine.y = object->pos.y << 16;
    object->fine.z = object->lastFine.z = object->pos.z << 16;
    Obj_model_set(object, 0);
    object->x158 = 0x2000200;
    object->x15C = 0x42100200;
    Obj_anim_set(object, 1, 0);
    object->state++;
}

#include "stage_actor_update.h"
/* Steps the object's animation by one frame. */
void Support_figure1_play(UpdateActor *arg0) {
    Obj_anim_step(arg0);
}

/* Does nothing. */
void Support_figure1_mode2(void) {
}

extern s32 (*Support_figure2_mode_tbl[])();
extern u8 Support_figure2_mode;

/* Runs the second figure's routine for its mode. This is the figure the camera turns to for the
 * menu of state 3. */
void Support_figure2_run(void) {
    Support_figure2_mode_tbl[Support_figure2_mode](MEM_MENU_FIGURE2);
}

/* Mode 0 of the second figure: puts it at (0x40, 0, 0x60), sets its model, scale and animation 0,
 * clears the animation request and goes to mode 1. */
void Support_figure2_init(OBJ_WORK *obj) {
    void Obj_model_set();
    void Obj_anim_set();
    extern s16 Support_figure2_anim;

    obj->prev_x = obj->x = 0x40;
    obj->prev_y = obj->y = 0;
    obj->z = obj->prev_z = 0x60;
    obj->heading = 0;
    obj->roll = 0;
    obj->pitch = 0;
    obj->x_fixed = obj->prev_x_fixed = obj->x << 16;
    obj->y_fixed = obj->prev_y_fixed = obj->y << 16;
    obj->z_fixed = obj->prev_z_fixed = obj->z << 16;
    Obj_model_set(obj, 0);
    *(u32 *)&obj->scale_x = 0x2000200;
    *(u32 *)&obj->scale_z = 0x42100200;
    Obj_anim_set(obj, 0, 0);
    obj->mode++;
    Support_figure2_anim = 0;
}

extern s16 Support_figure2_anim;
void Obj_anim_set();
void Obj_anim_step();

/* Mode 1 of the second figure: starts the animation that the menu asked for and clears the
 * request, or else steps the running one. */
void Support_figure2_play(s32 figure)
{
    s16 *anim = &Support_figure2_anim;

    if (*anim != 0) {
        Obj_anim_set(figure, *anim, 0);
        *anim = 0;
    } else {
        Obj_anim_step(figure);
    }
}

/* Does nothing. */
void Support_figure2_mode2(void) {
}

#include "stage_support_menu.h"

void MojiTaskExec(s32, s32, s32);

/* State 3, one step for each call. 0 and 1 move the camera to the second figure over 16 frames,
 * 2 opens message 5 and 3 waits for a choice. 4 to 7 run the chosen part: talk, the weapon menu,
 * item development and the support car, which is passed over in stage 0x13, area 0xB. 9 and 10
 * move the camera back and 11 goes to state 1. */
void Support_state_figure2_menu(void) {
    extern void Support_camera_move(void);
    extern void Support_talk();
    extern void Support_weapon_menu(void);
    extern void Support_develop_menu();
    extern void Support_car_menu(void);
    extern s8 Game_stage_no;
    extern u8 Support_menu_step;
    extern s16 Support_figure2_x, Support_figure2_y, Support_figure2_z;

    switch (SUPPORT_MENU.step[1]) {
    case 0:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = Support_figure2_x;
        SUPPORT_MENU.to_eye.y = Support_figure2_y - 0x76;
        SUPPORT_MENU.to_eye.z = Support_figure2_z;
        SUPPORT_MENU.to_x = 0x100;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[1]++;
        break;
    case 2:
        MojiTaskExec(0, MEM_MENU_MSG, 5);
        SUPPORT_MENU.x94 = 8;
        SUPPORT_MENU.step[1]++;
        break;
    case 3:
        if (Moji_flag >= 0) {
            SUPPORT_MENU.step[1] = Moji_flag + 4;
        }
        break;
    case 4:
        Support_talk();
        break;
    case 5:
        Support_weapon_menu();
        break;
    case 6:
        Support_develop_menu();
        break;
    case 7:
        if (*(u16 *)&Game_stage_no == 0xB13) {
            SUPPORT_CELL(u8, step[1]) += 2;
        } else {
            Support_car_menu();
        }
        break;
    case 8:
    default:
        SUPPORT_CELL(u8, step[1])++;
        break;
    case 9:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = 0x40;
        SUPPORT_MENU.to_eye.y = -0x96;
        SUPPORT_MENU.to_eye.z = 0;
        SUPPORT_MENU.to_x = 0x180;
        SUPPORT_MENU.to_y = 0;
        SUPPORT_MENU.to_z = 0x80;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[1]++;
        break;
    case 1:
    case 10:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[1]++;
        }
        Support_camera_move();
        break;
    case 11:
        *(s32 *)&Support_menu_work = 1;
        break;
    }
    if (Support_exit_code >= 0) {
        Support_draw();
    }
}

extern s16 Support_timer;
extern s32 Support_camera_target;
extern s32 Support_camera_target_y;
extern s32 Support_camera_target_z;
extern s32 Support_camera_from_x;
extern s32 Support_camera_from_y;
extern s32 Support_camera_from_z;
extern s32 Support_camera_from_distance;
extern s32 Support_camera_from_pitch;
extern s32 Support_camera_from_yaw;
extern s32 Support_camera_to_x;
extern s32 Support_camera_to_y;
extern s32 Support_camera_to_z;
extern s32 Support_camera_to_distance;
extern s32 Support_camera_to_pitch;
extern s32 Support_camera_to_yaw;

/* One frame of a camera move: sets the six values of the view (the point looked at, then distance, pitch
 * and yaw) between the saved start and the end, by the frames left of 16. The caller counts the timer down. */
void Support_camera_move(void) {
    s32 left;

    left = 0x10 - Support_timer;
    Support_camera_target = (s32) ((Support_camera_from_x * Support_timer) + (Support_camera_to_x * left)) >> 4;
    Support_camera_target_y = (s32) ((Support_camera_from_y * Support_timer) + (Support_camera_to_y * left)) >> 4;
    Support_camera_target_z = (s32) ((Support_camera_from_z * Support_timer) + (Support_camera_to_z * left)) >> 4;
    Support_camera_distance = (s32) ((Support_camera_from_distance * Support_timer) + (Support_camera_to_distance * left)) >> 4;
    Support_camera_pitch = (s32) ((Support_camera_from_pitch * Support_timer) + (Support_camera_to_pitch * left)) >> 4;
    Support_camera_yaw = (s32) ((Support_camera_from_yaw * Support_timer) + (Support_camera_to_yaw * left)) >> 4;
}

typedef struct { s32 x, y, z, w; } Vec_801D8CC8;
typedef struct { s32 x, y, z, a, b, c, pad, d, e, f; } Work_801D8CC8;
typedef struct { s16 v[6]; } Row_801D8CC8;

/* Starts a camera move of 16 frames from the present view to row `index` of the view table: the point
 * looked at, then distance, pitch and yaw. No call to it was found. */
void Support_camera_move_set(s32 index)
{
    extern Row_801D8CC8 Support_view_tbl[];
    extern s16 Support_timer;

    *(Vec_801D8CC8 *)&Support_camera_from_x = *(Vec_801D8CC8 *)&Support_camera_target;
    do {
    } while (0);
    ((Work_801D8CC8 *)&Support_camera_from_distance)->x = Support_camera_distance;
    ((Work_801D8CC8 *)&Support_camera_from_distance)->y = Support_camera_pitch;
    ((Work_801D8CC8 *)&Support_camera_from_distance)->z = Support_camera_yaw;
    ((Work_801D8CC8 *)&Support_camera_from_distance)->a = Support_view_tbl[index].v[0];
    ((Work_801D8CC8 *)&Support_camera_from_distance)->b = Support_view_tbl[index].v[1];
    ((Work_801D8CC8 *)&Support_camera_from_distance)->c = Support_view_tbl[index].v[2];
    ((Work_801D8CC8 *)&Support_camera_from_distance)->d = Support_view_tbl[index].v[3];
    ((Work_801D8CC8 *)&Support_camera_from_distance)->e = Support_view_tbl[index].v[4];
    Support_timer = 0x10;
    ((Work_801D8CC8 *)&Support_camera_from_distance)->f = Support_view_tbl[index].v[5];
}

/* The talk part of state 3: shows message 0xA with animation 8, waits for the text, then reopens
 * the menu of state 3. */
void Support_talk(void) {
    void MojiTaskExec(s32, s32, s32);
    extern u8 Support_menu_step2;
    u8 *step = &Support_menu_step2;
    u8 state = *step;

    switch (state) {
    case 0:
        MojiTaskExec(0, MEM_MENU_MSG, 0xA);
        Support_figure2_anim = 8;
        (*step)++;
        break;
    case 1:
        if (Moji_flag < 0) {
            break;
        }
    case 2:
        *step = state + 1;
        break;
    case 3:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

void MojiTaskExec(s32, s32, s32);
void Support_weapon_change(void);
void Support_weapon_enhance(void);
extern u8 Support_menu_step2;

/* The weapon menu of state 3: shows messages 0xF and 0x10 and waits for the answer. It then runs
 * the change panel or the enhance panel, or goes back to the menu of state 3. */
void Support_weapon_menu(void) {
    switch (Support_menu_step2) {
    case 0:
        MojiTaskExec(0, MEM_MENU_MSG, 0xF);
        MojiTaskExec(1, MEM_MENU_MSG, 0x10);
        Support_figure2_anim = 8;
        Support_menu_step2 += 1;
        break;
    case 1:
        if (Moji_flag >= 0) {
            Support_menu_step2 = Moji_flag + 2;
        }
        break;
    case 2:
        Support_weapon_change();
        break;
    case 3:
        Support_weapon_enhance();
        break;
    case 4:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

/* The panel for changing the special weapon, one step for each call: 0 and 1 move the camera in
 * over 16 frames and turn the second figure, 2 and 3 slide the panel in and open its text, 4 waits
 * for the disc and takes input, 6 waits for the text to end after a weapon was picked, 7 and 8 move the
 * camera back, and 9 returns to the weapon menu. Nothing sets step 5. */
void Support_weapon_change(void) {
    extern s32 Cd_read_sync2();
    extern void Support_panel_init();
    extern void Support_weapon_change_input();
    extern s16 Support_figure2_x, Support_figure2_y, Support_figure2_z;
    OBJ_WORK *object = (u8 *)MEM_MENU_FIGURE2;

    switch (SUPPORT_MENU.step[3]) {
    case 0:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = Support_figure2_x - 0x40;
        SUPPORT_MENU.to_eye.y = Support_figure2_y - 0x76;
        SUPPORT_MENU.to_eye.z = Support_figure2_z;
        SUPPORT_MENU.to_x = 0xE0;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 1:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        Support_camera_move();
        object->heading += 0x24;
        break;
    case 2:
        SUPPORT_MENU.panel_x = -0xD0;
        SUPPORT_MENU.panel_y = 8;
        SUPPORT_MENU.scale.x = 0;
        SUPPORT_MENU.scale.y = 0x1000;
        SUPPORT_MENU.scale.z = 0;
        SUPPORT_MENU.model_scale.x = 0x100;
        SUPPORT_MENU.model_scale.y = 0x100;
        SUPPORT_MENU.model_scale.z = 0x100;
        SUPPORT_MENU.turn_x = SUPPORT_MENU.turn_y = SUPPORT_MENU.turn_z = 0;
        Support_panel_init();
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 3:
        SUPPORT_CELL(s32, scale.x) += 0x100;
        SUPPORT_MENU.scale.z += 0x100;
        SUPPORT_MENU.panel_x += 0xD;
        if (SUPPORT_MENU.panel_x >= 0) {
            SUPPORT_MENU.step[3]++;
            MojiTaskExec(0, MEM_MENU_MSG, 0x64);
            SUPPORT_MENU.x94 = 8;
            SUPPORT_MENU.choice = 0;
        }
        Support_panel_run_change();
        break;
    case 4:
        if (Cd_read_sync2() == 0) {
            switch (SUPPORT_MENU.choice) {
            case 0:
            default:
                Support_weapon_change_input();
                break;
            case 1:
                SUPPORT_MENU.step[3] = 6;
                break;
            case 2:
                SUPPORT_MENU.step[3] = 7;
                break;
            }
        }
        Support_panel_run_change();
        break;
    case 6:
        Support_panel_run_change();
        if (Moji_flag < 0) {
            break;
        }
    case 5:
        SUPPORT_CELL(u8, step[3])++;
        break;
    case 7:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = Support_figure2_x;
        SUPPORT_MENU.to_eye.y = Support_figure2_y - 0x76;
        SUPPORT_MENU.to_eye.z = Support_figure2_z;
        SUPPORT_MENU.to_x = 0x100;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 8:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        Support_camera_move();
        object->heading -= 0x24;
        break;
    case 9:
        *(s32 *)&Support_menu_work = 0x503;
        break;
    }
}

#include "stage_a3_menu.h"
extern u32 Support_item_no;
s32 Sce_flag_test(s32);

/* Sets up the panel's 40 parts at 0x801EF000: place and model from a table, a matrix of an eighth
 * of full size, plain grey. Parts 13 to 25 stand for the 13 weapons of the list and get model 5
 * while the weapon is not owned. Also clears the list's scroll and shows the equipped weapon. */
void Support_panel_init(void)
{
    extern void Obj_model_set_menu();
    extern struct { s16 x, y, z; u16 model; } Support_panel_part_tbl[];
    extern u16 Support_weapon_tbl[];
    extern u16 Support_weapon_row_tbl[];
    extern s16 Support_weapon_scroll_dir;
    extern s8 Player_weapon_special_no;
    A3MenuObj *objects = (A3MenuObj *)MEM_MENU_PARTS;
    A3MenuObj *object;
    s32 model;
    s32 i;

    for (i = 0; i < 40; i++) {
        object = &objects[i];
        object->kind = 7;
        object->b1 = 0xE0;
        object->b2 = 0x11;
        model = Support_panel_part_tbl[i].model;
        object->model = model;
        if (i >= 13 && i < 26) {
            if (Sce_flag_test(Support_weapon_tbl[i - 13] + 0x4C0)) {
                model = Support_panel_part_tbl[i].model;
                object->model = model;
            } else {
                object->model = 5;
            }
        } else {
            model = Support_panel_part_tbl[i].model;
            object->model = model;
        }
        *(s32 *)&object->count = 0;
        object->pos = *(A3Pos *)&Support_panel_part_tbl[i];
        object->color = 0x808080;
        object->matrix[0] = 0x200;
        object->matrix[1] = 0;
        object->matrix[2] = 0x200;
        object->matrix[3] = 0;
        object->matrix[4] = 0x200;
        Obj_model_set_menu(object, &object->model);
        object->count++;
    }
    Support_timer = 0;
    Support_weapon_scroll_dir = 0;
    Support_item_no = Support_weapon_row_tbl[Player_weapon_special_no];
}

void Support_panel_run(void);

/* Moves and draws the panel. */
void Support_panel_run_change(void) {
    Support_panel_run();
}

/* Does nothing. */
void Support_weapon_change_empty(void) {
}

typedef struct { s16 value; } Cell_801D952C;
#define MENU_801D952C(type, offset) (*(type *)(&Support_menu_work + (offset)))
#include "stage_pad_801d9794.h"
/* Input of the weapon list, while it is not scrolling. Up and down step through the 13 weapons and
 * pass over those not owned. Triangle chooses to go back. Cross or Start equips the shown weapon
 * and refills its ammo; if the player has a special weapon ready, its file is loaded at once. */
void Support_weapon_change_input(void) {
    extern void Moji_task_kill();
    extern void Pl_equip_file_load();
    extern void Weapon_ammo_refill();
    extern void Obj_work_flag_change();
    s32 Sce_flag_test();
    extern Pad_801D9794 Pad_held;
    extern u8 Support_weapon_msg_tbl[];
    extern u16 Support_weapon_tbl[];
    extern u32 Support_item_no;
    extern u8 Player_weapon_right_no;
    extern u8 Player_weapon_special_no[];
    extern u8 Player_weapon_on;
    extern s8 Player_weapon_mode;

    if (MENU_801D952C(s16, 0x0A) == 0) {
        if (Pad_held.held & 0x10) {
            MENU_801D952C(s16, 0x92) = -1;
        }
        if (Pad_held.held & 0x40) {
            MENU_801D952C(s16, 0x92) = 1;
        }
        Support_item_no += MENU_801D952C(s16, 0x92);
        if ((s32)Support_item_no >= 0xD) {
            Support_item_no = 0;
        }
        if ((s32)Support_item_no < 0) {
            Support_item_no = 0xC;
        }
        if (!Sce_flag_test(Support_weapon_tbl[Support_item_no] + 0x4C0)) {
            MENU_801D952C(s16, 0x0A) = MENU_801D952C(s16, 0x92) * 16;
            return;
        }
        if (MENU_801D952C(s16, 0x92) != 0) {
            MENU_801D952C(s16, 0x0A) = MENU_801D952C(s16, 0x92) * 16;
            MENU_801D952C(s16, 0x92) = 0;
            Moji_task_kill(0);
            MojiTaskExec(0, MEM_MENU_MSG, Support_weapon_msg_tbl[Support_item_no * 2]);
            MENU_801D952C(s16, 0x88) = MENU_801D952C(s16, 0x8A) = MENU_801D952C(s16, 0x8C) = 0;
        }
        if (Pad_held.pressed & 0x1000) {
            MENU_801D952C(s16, 0x90) = 2;
            Moji_task_kill(0);
        }
        if (Pad_held.pressed & 0x4008) {
            Moji_task_kill(0);
            MojiTaskExec(0, MEM_MENU_MSG, 0x65);
            Sound_call(0x88, 0, 0);
            MENU_801D952C(s16, 0x94) = 8;
            ((Cell_801D952C *)&MENU_801D952C(s16, 0x90))->value = 1;
            Player_weapon_special_no[0] = Support_weapon_tbl[Support_item_no];
            Weapon_ammo_refill();
            if (Player_weapon_mode > 0) {
                Obj_work_flag_change(8, 0x80);
                Player_weapon_right_no = Player_weapon_special_no[0];
                if ((s8)Player_weapon_right_no > 0) {
                    Player_weapon_on = 1;
                } else {
                    Player_weapon_on = 0;
                }
                Pl_equip_file_load();
            }
        }
    }
}

#define MENU_801D9794(type, offset) (*(type *)(&Support_menu_work + (offset)))
/* Input of the weapon list in the enhance panel, while it is not scrolling. Up and down step
 * through the owned weapons. Triangle goes back. Cross or Start goes on to the weapon's lines and
 * states the price of its first line. */
void Support_weapon_enhance_input(void) {
    extern void Moji_task_kill();
    extern void Text_arg_money_set(s32);
    void Text_arg_index_set();
    s32 Sce_flag_test();
    extern u8 Player_weapon_level_tbl[];
    extern u16 Weapon_enhance_price_tbl[];
    extern Pad_801D9794 Pad_held;
    extern u16 Support_weapon_tbl[];
    extern u32 Support_item_no;

    if (MENU_801D9794(s16, 0x0A) == 0) {
        if (Pad_held.held & 0x10) {
            MENU_801D9794(s16, 0x92) = -1;
        }
        if (Pad_held.held & 0x40) {
            MENU_801D9794(s16, 0x92) = 1;
        }
        MENU_801D9794(s32, 0x60) += MENU_801D9794(s16, 0x92);
        if (MENU_801D9794(s32, 0x60) >= 0xD) {
            MENU_801D9794(s32, 0x60) = 0;
        }
        if (MENU_801D9794(s32, 0x60) < 0) {
            MENU_801D9794(s32, 0x60) = 0xC;
        }
        if (!Sce_flag_test(Support_weapon_tbl[Support_item_no] + 0x4C0)) {
            MENU_801D9794(s16, 0x0A) = MENU_801D9794(s16, 0x92) * 16;
            return;
        }
        if (MENU_801D9794(s16, 0x92) != 0) {
            MENU_801D9794(s16, 0x0A) = MENU_801D9794(s16, 0x92) * 16;
            MENU_801D9794(s16, 0x92) = 0;
            Moji_task_kill(0);
            Text_arg_index_set(MENU_801D9794(s32, 0x60));
            MojiTaskExec(0, MEM_MENU_MSG, 0x83);
            MENU_801D9794(s16, 0x88) = MENU_801D9794(s16, 0x8A) = MENU_801D9794(s16, 0x8C) = 0;
        }
        if (Pad_held.pressed & 0x1000) {
            MENU_801D9794(s16, 0x90) = 2;
            MENU_801D9794(u8, 3)++;
            Moji_task_kill(0);
            Moji_task_kill(1);
        }
        if (Pad_held.pressed & 0x4008) {
            Moji_task_kill(0);
            Text_arg_money_set(((u16 (*)[20])Weapon_enhance_price_tbl)[Support_item_no][Player_weapon_level_tbl[Support_weapon_tbl[Support_item_no] * 8]] * 10);
            MojiTaskExec(0, MEM_MENU_MSG, 0x99);
            MENU_801D9794(s16, 0x94) = 8;
            MENU_801D9794(s16, 0x90) = 1;
        }
    }
}
#undef MENU_801D9794

/* The step byte and the chosen line as members of their own. The compiler then
   holds their address in a register, as the original does. */
typedef struct {
    u8 value;
} StepCell_801D99CC;
typedef struct {
    s16 value;
} LineCell_801D99CC;
#define LINE (((LineCell_801D99CC *)&Support_line_no)->value)

/* Input while one of the weapon's five lines is being picked. Up and down move the line, and a
 * move shows that line's price and text. Triangle goes back (choice 2). Cross or Start picks the
 * line, but only while text flag 0x20000 is set: the text clears it for a line that cannot be raised or is
 * at its highest level. Choice 1 when the money is short, choice 3, with the price kept, when it is enough. */
void Support_weapon_enhance_line_input(void) {
    extern void Moji_task_kill();
    extern s32 Game_money_short_check(s32);
    extern void Text_arg_money_set(s32);
    extern u16 Weapon_enhance_price_tbl[];
    extern u8 Player_weapon_level_tbl[];
    extern u16 Pad_pressed[];
    extern u16 Support_weapon_tbl[];
    extern u8 Support_menu_step3;
    extern s16 Support_line_no;
    extern u8 Support_line1_msg_tbl[];
    extern u8 Support_line4_msg_tbl[];
    s32 redraw = 0;
    s32 offset;
    s32 price;
    s32 message;

    if (SUPPORT_MENU.x9C != 0) {
        redraw = 1;
    } else {
        if (*(u16 *)Pad_pressed & 0x10) {
            SUPPORT_MENU.line--;
            redraw = 1;
        }
        if (*(u16 *)Pad_pressed & 0x40) {
            SUPPORT_MENU.line++;
            redraw = 1;
        }
        if (SUPPORT_MENU.line < 0) {
            SUPPORT_MENU.line = 4;
        }
        if (SUPPORT_MENU.line >= 5) {
            SUPPORT_MENU.line = 0;
        }
    }
    /* Byte offset of the price: five lines for each item, four levels of two
       bytes for each line. */
    offset = Player_weapon_level_tbl[Support_weapon_tbl[SUPPORT_MENU.item] * 8 + LINE];
    offset <<= 1;
    offset += (LINE + SUPPORT_MENU.item * 5) << 3;
    price = *(u16 *)((u8 *)Weapon_enhance_price_tbl + offset) * 10;
    if (redraw) {
        Moji_task_kill(0);
        switch (LINE) {
        case 0:
        default:
            message = 0x99;
            break;
        case 1:
            message = Support_line1_msg_tbl[SUPPORT_MENU.item];
            break;
        case 2:
            message = 0x9C;
            break;
        case 3:
            message = 0x9D;
            break;
        case 4:
            message = Support_line4_msg_tbl[SUPPORT_MENU.item];
            break;
        }
        Text_arg_money_set(price);
        MojiTaskExec(0, MEM_MENU_MSG, message);
    }
    if (Pad_pressed[0] & 0x1000) {
        SUPPORT_MENU.choice = 2;
        ((StepCell_801D99CC *)&Support_menu_step3)->value++;
        Moji_task_kill(0);
    }
    if ((Moji_flag & 0x20000) && (Pad_pressed[0] & 0x4008)) {
        Moji_task_kill(0);
        if (Game_money_short_check(-price) != 0) {
            MojiTaskExec(0, MEM_MENU_MSG, 0x85);
            SUPPORT_MENU.choice = 1;
        } else {
            SUPPORT_MENU.price = price;
            MojiTaskExec(0, MEM_MENU_MSG, 0x86);
            SUPPORT_MENU.choice = 3;
        }
        SUPPORT_MENU.x94 = 8;
    }
}
#undef LINE

/* One textured rectangle of the GPU, as the drawing list holds it. */
typedef struct {
    u32 tag;
    u32 color;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Quad_801D9C74;

/* The first word of a GPU packet: the packet drawn after it, and its length. */
typedef struct {
    u32 next : 24;
    u32 length : 8;
} Link_801D9C74;

/* The frame counter in the scratchpad. */
typedef struct {
    u16 x0;
    u16 frame;
} Clock_801D9C74;

/* One drawn part of the panel, 40 of them from 0x801EF000: 0 to 12 and 13 to
   25 are the two halves of the item list, 26 to 38 the items' models. */
typedef struct {
    s8 flags;
    u8 pad01[0x13];
    s32 x14;
    s32 matrix[8];
    s16 x, y, z, pad;
    s32 color;
    u8 pad44[0xC];
} Part_801D9C74;

/* A colour word: the GPU command byte and one shade for red, green, blue. */
#define GREY_801D9C74(code, shade) ((code) | ((shade) << 16) | ((shade) << 8) | (shade))

/* Links a rectangle at a place relative to the panel into a drawing list. */
/* Takes the next free packet of the frame. */
#define NEW_QUAD_801D9C74() \
    quad = (*(Quad_801D9C74 **)0x1F800070)++; \
    quad->tag = 0x09000000
#define PANEL_QUAD_801D9C74(list, code_color, left, right, top, bottom, \
                            u_left, u_right, v_top, v_bottom, palette) \
    quad->color = (code_color); \
    quad->x0 = quad->x2 = SUPPORT_CELL(s16, panel_x) + (left); \
    quad->x1 = quad->x3 = SUPPORT_CELL(s16, panel_x) + (right); \
    { \
        s32 down = (top); \
        quad->y0 = quad->y1 = SUPPORT_MENU.panel_y + down; \
    } \
    { \
        s32 down = (bottom); \
        quad->y2 = quad->y3 = SUPPORT_MENU.panel_y + down; \
    } \
    quad->u0 = quad->u2 = (u_left); \
    quad->u1 = quad->u3 = (u_right); \
    quad->v0 = quad->v1 = (v_top); \
    quad->v2 = quad->v3 = (v_bottom); \
    quad->clut = (palette); \
    quad->tpage = 0xC; \
    ((Link_801D9C74 *)quad)->next = ((Link_801D9C74 *)(list))->next; \
    ((Link_801D9C74 *)(list))->next = (u32)quad

/* Sets a matrix, reached here as whole words, to an eighth of full size. */
#define SMALL_MATRIX_801D9C74(m) \
    (m)[0] = 0x200; \
    (m)[1] = 0; \
    (m)[2] = 0x200; \
    (m)[3] = 0; \
    (m)[4] = 0x200

/* Moves and draws the weapon panel. In order: counts the scroll timer toward 0, with a sound at the
 * end; while a line is being picked, a marker beside it; for an owned weapon, its five value bars
 * and its label; the value the picked line would have one level higher; three pieces of the
 * panel's frame; the turning model of the weapon on show; the list of 13, which wraps around; all
 * 40 parts at the panel's scale; and a dark backdrop in another drawing list. */
void Support_panel_run(void) {
    extern s32 Sce_flag_test();
    extern void Sound_call();
    extern void Support_value_bar_draw();
    extern void Model_draw();
    extern void RotMatrix();
    extern void RotMatrixY();
    extern void ScaleMatrix();
    extern u8 Weapon_gauge_tbl[][5][4];
    extern u8 *Draw_buf_now;
    extern s8 Player_weapon_level_tbl[][8];
    extern s16 Sin64_tbl[][2];
    extern u16 Support_weapon_tbl[];
    extern u8 Support_label_uv_tbl[][2];
    Part_801D9C74 *parts = (Part_801D9C74 *)MEM_MENU_PARTS;
    s32 item = SUPPORT_MENU.item;
    Quad_801D9C74 *quad;
    s32 i;
    s32 row;
    Part_801D9C74 *part;
    s32 *matrix;

    if (SUPPORT_MENU.timer != 0) {
        if (SUPPORT_MENU.timer > 0) {
            SUPPORT_MENU.timer--;
        } else {
            SUPPORT_MENU.timer++;
        }
        if (SUPPORT_MENU.timer == 0) {
            Sound_call(0x87, 0, 0);
        }
    }
    if (SUPPORT_MENU.step[2] == 3 && SUPPORT_MENU.step[3] >= 5 && SUPPORT_MENU.step[3] < 10) {
        NEW_QUAD_801D9C74();
        i = Sin64_tbl[((Clock_801D9C74 *)0x1F800000)->frame & 0xF][0] >> 5;
        PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, GREY_801D9C74(0x2E000000, i), 0x11, 0x31,
                            SUPPORT_MENU.line * 12 + 0x60, SUPPORT_MENU.line * 12 + 0x68,
                            0, 8, 0xF8, 0xFF, 0x3D09);
    }
    if (Sce_flag_test(Support_weapon_tbl[SUPPORT_MENU.item] + 0x4C0)) {
        Support_value_bar_draw(Weapon_gauge_tbl[item][0][Player_weapon_level_tbl[Support_weapon_tbl[item]][0]], 0, 0);
        Support_value_bar_draw(Weapon_gauge_tbl[item][1][Player_weapon_level_tbl[Support_weapon_tbl[item]][1]], 12, 0);
        Support_value_bar_draw(Weapon_gauge_tbl[item][2][Player_weapon_level_tbl[Support_weapon_tbl[item]][2]], 24, 0);
        Support_value_bar_draw(Weapon_gauge_tbl[item][3][Player_weapon_level_tbl[Support_weapon_tbl[item]][3]], 36, 0);
        Support_value_bar_draw(Weapon_gauge_tbl[item][4][Player_weapon_level_tbl[Support_weapon_tbl[item]][4]], 48, 0);
        NEW_QUAD_801D9C74();
        i = (SUPPORT_MENU.timer < 0 ? SUPPORT_MENU.timer + 16 : 16 - SUPPORT_MENU.timer) * 8;
        PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, GREY_801D9C74(0x2C000000, i), 0x1A, 0x62, 0x51, 0x58,
                            Support_label_uv_tbl[SUPPORT_MENU.item][0], Support_label_uv_tbl[SUPPORT_MENU.item][0] + 0x48,
                            Support_label_uv_tbl[SUPPORT_MENU.item][1], Support_label_uv_tbl[SUPPORT_MENU.item][1] + 7, 0x3D08);
    }
    if (SUPPORT_MENU.step[2] == 3 && SUPPORT_MENU.step[3] >= 5 && SUPPORT_MENU.step[3] < 8) {
        u8 level = ((u8 *)Player_weapon_level_tbl)[Support_weapon_tbl[item] * 8 + SUPPORT_MENU.line];

        /* The entry after this level's in Weapon_gauge_tbl[item][line]. */
        i = ((u8 *)Weapon_gauge_tbl)[SUPPORT_MENU.line * 4 + item * 20 + level + 1];
        if (i != 0) {
            Support_value_bar_draw(i, SUPPORT_MENU.line * 12, 1);
        }
    }
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, 0x2C808080, 0, 0x80, 0, 0x5D, 0, 0x80, 0, 0x5D, 0x3D09);
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, 0x2C808080, 0x80, 0xC8, 0x18, 0x50, 0x80, 0xC8, 0x18, 0x50, 0x3D09);
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, 0x2C808080, 8, 0x3A, 0x5D, 0x9C, 8, 0x3A, 0x5D, 0x9C, 0x3D09);

    for (i = 0; i < 13; i++) {
        part = &parts[i];
        if (i == item && SUPPORT_CELL(s16, panel_x) >= 0) {
            if (Sce_flag_test(Support_weapon_tbl[SUPPORT_MENU.item] + 0x4C0)) {
                if (SUPPORT_CELL(s16, timer) != 0) {
                    s32 light;

                    if (SUPPORT_CELL(s16, timer) > 0) {
                        light = SUPPORT_CELL(s16, timer);
                    } else {
                        light = -SUPPORT_CELL(s16, timer);
                    }
                    light = (16 - light) * 8;
                    part[26].color = (light << 16) | (light << 8) | light;
                } else {
                    part[26].color = 0x808080;
                }
                part[26].flags = 7;
                matrix = part[26].matrix;
                RotMatrix(&SUPPORT_MENU.turn_x, matrix);
                ScaleMatrix(matrix, &SUPPORT_MENU.model_scale);
                SUPPORT_MENU.turn_y += 0x30;
            }
        } else {
            part[26].flags = 0;
        }
    }
    for (i = 0; i < 13; i++) {
        part = &parts[i];
        row = i;
        if (i - item >= 7) {
            row = i - 13;
        }
        if (row - item < -6) {
            row = i + 13;
        }
        {
            s32 top = SUPPORT_CELL(s16, timer) * 2 - 0x97;

            part[0].y = part[13].y = top - (item - row) * 32;
        }
        SMALL_MATRIX_801D9C74(part->matrix);
        RotMatrixY(SUPPORT_CELL(s16, timer) << 8, part->matrix);
        SMALL_MATRIX_801D9C74(part[13].matrix);
        RotMatrixY(SUPPORT_CELL(s16, timer) << 8, part[13].matrix);
        if (i == item && SUPPORT_CELL(s16, timer) == 0) {
            part[13].color = 0x808080;
        } else {
            part[13].color = 0x4040;
        }
    }
    i = 0;
    part = parts;
    SMALL_MATRIX_801D9C74(part[39].matrix);
    for (; i < 40; i++, part++) {
        ScaleMatrix(part->matrix, &SUPPORT_MENU.scale);
        if (part->flags & 2) {
            Model_draw(&part->x14, part->flags);
        }
    }
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(*(u8 **)0x1F80003C + 0xA0, 0x2C010101, 0x10, 0x70, 0x10, 0x50, 0x88, 0x90, 0, 7, 0x3D09);
}
#undef NEW_QUAD_801D9C74
#undef GREY_801D9C74
#undef PANEL_QUAD_801D9C74
#undef SMALL_MATRIX_801D9C74

/* Takes the next free packet of the frame. */
#define NEW_QUAD_801DA7DC() \
    quad = (*(Quad_801D9C74 **)0x1F800070)++; \
    quad->tag = 0x09000000

/* Links an 8 high rectangle at a place relative to the panel into the panel's drawing list. */
#define BAR_QUAD_801DA7DC(left, right, top, u_left, u_right, v_top, v_bottom) \
    quad->color = 0x2C808080; \
    quad->x0 = quad->x2 = SUPPORT_CELL(s16, panel_x) + left; \
    quad->x1 = quad->x3 = SUPPORT_CELL(s16, panel_x) + right; \
    quad->y0 = quad->y1 = SUPPORT_MENU.panel_y + (top); \
    quad->y2 = quad->y3 = SUPPORT_MENU.panel_y + (top) + 8; \
    quad->u0 = quad->u2 = (u_left); \
    quad->u1 = quad->u3 = (u_right); \
    quad->v0 = quad->v1 = (v_top); \
    quad->v2 = quad->v3 = (v_bottom); \
    quad->clut = 0x3D09; \
    quad->tpage = 0xC; \
    ((Link_801D9C74 *)quad)->next = ((Link_801D9C74 *)(Draw_buf_now + 0x78))->next; \
    ((Link_801D9C74 *)(Draw_buf_now + 0x78))->next = (u32)quad

/* Draws one value bar of the panel: `width` long on line `y`, in the colours of texture row `row`,
 * with an end cap. A width of 0xFF is a full bar, which in row 0 gets a label too once the panel is
 * still. The bar is shorter while the list scrolls. */
void Support_value_bar_draw(s32 width, s32 y, s32 row)
{
    extern u8 *Draw_buf_now;
    Quad_801D9C74 *quad;

    if (width == 0xFF) {
        if (SUPPORT_MENU.timer == 0 && row == 0) {
            s32 top = y + 0x60;

            NEW_QUAD_801DA7DC();
            BAR_QUAD_801DA7DC(0x4E, 0x76, top, 0, 0x28, 0xE8, 0xF0);
        }
        width = 0x58;
    }
    width = width * (SUPPORT_MENU.timer < 0 ? SUPPORT_MENU.timer + 16 : 16 - SUPPORT_MENU.timer) / 16;
    if (width >= 4) {
        s32 right = width + 0x36;
        s32 top = y + 0x60;

        NEW_QUAD_801DA7DC();
        BAR_QUAD_801DA7DC(0x36, right - 2, top, 0x88, 0xB8, row * 8, row * 8 + 8);
        NEW_QUAD_801DA7DC();
        BAR_QUAD_801DA7DC(right - 2, right, top, 0xB8, 0xBA, row * 8, row * 8 + 8);
    }
}
#undef NEW_QUAD_801DA7DC
#undef BAR_QUAD_801DA7DC

/* The panel for enhancing a weapon, one step for each call. 0 to 3 open it and 10 to 12 close it.
 * 4 picks a weapon, 5 one of its lines, 7 asks yes or no. 8 raises the level of the picked line by
 * one, takes the price and refills ammo. 6 and 9 wait for the text to end and go back to 5. */
void Support_weapon_enhance(void) {
    extern void Text_arg_index_set();
    extern void Moji_task_kill();
    extern void Game_money_add();
    extern void Weapon_ammo_refill();
    extern void Sound_call();
    extern void Support_panel_init();
    extern void Support_weapon_enhance_input();
    extern void Support_weapon_enhance_line_input();
    extern void Support_panel_run_enhance(void);
    extern u8 Player_weapon_level_tbl[];
    extern u16 Support_weapon_tbl[];
    extern s16 Support_figure2_x, Support_figure2_y, Support_figure2_z;
    OBJ_WORK *object = (u8 *)MEM_MENU_FIGURE2;

    switch (SUPPORT_MENU.step[3]) {
    case 0:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = Support_figure2_x - 0x40;
        SUPPORT_MENU.to_eye.y = Support_figure2_y - 0x76;
        SUPPORT_MENU.to_eye.z = Support_figure2_z;
        SUPPORT_MENU.to_x = 0xE0;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 1:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        Support_camera_move();
        object->heading += 0x24;
        break;
    case 2:
        SUPPORT_MENU.panel_x = -0xD0;
        SUPPORT_MENU.panel_y = 8;
        SUPPORT_MENU.scale.x = 0;
        SUPPORT_MENU.scale.y = 0x1000;
        SUPPORT_MENU.scale.z = 0;
        SUPPORT_MENU.model_scale.x = 0x100;
        SUPPORT_MENU.model_scale.y = 0x100;
        SUPPORT_MENU.model_scale.z = 0x100;
        SUPPORT_MENU.turn_x = SUPPORT_MENU.turn_y = SUPPORT_MENU.turn_z = 0;
        Support_panel_init();
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 3:
        SUPPORT_CELL(s32, scale.x) += 0x100;
        SUPPORT_MENU.scale.z += 0x100;
        SUPPORT_MENU.panel_x += 0xD;
        if (SUPPORT_MENU.panel_x >= 0) {
            SUPPORT_MENU.step[3]++;
            Text_arg_index_set(SUPPORT_MENU.item);
            MojiTaskExec(0, MEM_MENU_MSG, 0x83);
            MojiTaskExec(1, MEM_MENU_MSG, 0x82);
            SUPPORT_MENU.x94 = 8;
            SUPPORT_MENU.choice = 0;
        }
        Support_panel_run_change();
        break;
    case 4:
        MojiTaskExec(3, MEM_MENU_MSG, 2);
        Support_weapon_enhance_input();
        Support_panel_run_enhance();
        switch (SUPPORT_CELL(s16, choice)) {
        case 0:
            break;
        case 1:
            MojiTaskExec(1, MEM_MENU_MSG, 0x84);
            SUPPORT_MENU.step[3] = 5;
            SUPPORT_CELL(s16, choice) = 0;
            SUPPORT_MENU.line = 0;
            SUPPORT_MENU.x9C = 1;
            break;
        case 2:
            SUPPORT_MENU.step[3] = 10;
            SUPPORT_CELL(s16, choice) = 0;
            break;
        }
        break;
    case 5:
        Support_weapon_enhance_line_input();
        SUPPORT_MENU.x9C = 0;
        Support_panel_run_enhance();
        switch (SUPPORT_MENU.choice) {
        case 0:
            break;
        case 1:
            SUPPORT_MENU.choice = 0;
            SUPPORT_MENU.step[3] = 6;
            Moji_task_kill(1);
            break;
        case 2:
            Text_arg_index_set(SUPPORT_MENU.item);
            MojiTaskExec(0, MEM_MENU_MSG, 0x83);
            MojiTaskExec(1, MEM_MENU_MSG, 0x82);
            SUPPORT_MENU.x94 = 8;
            SUPPORT_MENU.choice = 0;
            SUPPORT_MENU.step[3] = 4;
            break;
        case 3:
            SUPPORT_MENU.choice = 0;
            SUPPORT_MENU.step[3] = 7;
            Moji_task_kill(1);
            break;
        }
        break;
    case 7:
        Support_panel_run_enhance();
        if (!(Moji_flag & 0x08000000)) {
            if ((Moji_flag & 0xFF) == 0) {
                SUPPORT_MENU.step[3] = 8;
            } else {
                MojiTaskExec(1, MEM_MENU_MSG, 0x84);
                SUPPORT_MENU.step[3] = 5;
                SUPPORT_MENU.x9C = 1;
            }
        }
        break;
    case 8:
        Player_weapon_level_tbl[Support_weapon_tbl[SUPPORT_MENU.item] * 8 + SUPPORT_MENU.line]++;
        Game_money_add(-SUPPORT_MENU.price, 0, 0);
        Support_panel_run_enhance();
        Weapon_ammo_refill();
        MojiTaskExec(0, MEM_MENU_MSG, 0x87);
        Sound_call(0x89, 0, 0);
        SUPPORT_MENU.step[3]++;
        break;
    case 6:
    case 9:
        Support_panel_run_enhance();
        if (!(Moji_flag & 0x08000000)) {
            MojiTaskExec(1, MEM_MENU_MSG, 0x84);
            SUPPORT_MENU.step[3] = 5;
            SUPPORT_MENU.x9C = 1;
        }
        break;
    case 10:
        Moji_task_kill(3);
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = Support_figure2_x;
        SUPPORT_MENU.to_eye.y = Support_figure2_y - 0x76;
        SUPPORT_MENU.to_eye.z = Support_figure2_z;
        SUPPORT_MENU.to_x = 0x100;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 11:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        Support_camera_move();
        object->heading -= 0x24;
        break;
    case 12:
        *(s32 *)&Support_menu_work = 0x503;
        break;
    }
}

/* Moves and draws the panel. */
void Support_panel_run_enhance(void) {
    Support_panel_run();
}

/* The item development part of state 3: shows message 0x14 and runs the development if the player
 * agrees, else reopens the menu of state 3. */
void Support_develop_menu(void)
{
    extern s32 Moji_flag;
    void Support_develop_run(void);
    u8 *step = &Support_menu_step2;

    switch (*step) {
    case 0:
        MojiTaskExec(0, MEM_MENU_MSG, 0x14);
        Support_figure2_anim = 8;
        (*step)++;
        break;
    case 1:
        if (Moji_flag >= 0) {
            *step = Moji_flag + 2;
        }
        break;
    case 2:
        Support_develop_run();
        break;
    case 3:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

void Screen_fade_start(s32);
s8 Support_develop_combine();
extern s16 Screen_fade_state;
extern u8 Support_menu_step3;
extern u8 Support_develop_timer;
extern s8 Support_develop_made;

/* Views a byte global as a one-member struct. The compiler then holds its
   address in a register, as the original does. */
typedef struct {
    u8 value;
} Step_801DB2AC;
typedef struct {
    s8 value;
} Timer_801DB2AC;
#define STEP (((Step_801DB2AC *)&Support_menu_step3)->value)
#define TIMER (((Timer_801DB2AC *)&Support_develop_timer)->value)

/* Develops items: fades out, waits 60 frames, combines what can be combined, fades in, shows
 * message 0x15 if something was made or 0x17 if nothing was, and reopens the menu of state 3. */
void Support_develop_run(void) {
    switch (Support_menu_step3) {
    case 0:
        Screen_fade_start(9);
        STEP++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Support_develop_timer = 60;
            STEP++;
        }
        break;
    case 2:
        if (--TIMER == 0) {
            Support_menu_step3 += 1;
        }
        break;
    case 3:
        Support_develop_made = Support_develop_combine();
        Screen_fade_start(1);
        Support_menu_step3 += 1;
        break;
    case 4:
        if (Screen_fade_state == 0) {
            STEP++;
        }
        break;
    case 5:
        if (Support_develop_made != 0) {
            MojiTaskExec(0, MEM_MENU_MSG, 0x15);
        } else {
            MojiTaskExec(0, MEM_MENU_MSG, 0x17);
        }
        Support_figure2_anim = 8;
        goto next_step;
    case 6:
        if (Moji_flag >= 0) {
        next_step:
            STEP++;
        }
        break;
    case 7:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}
#undef STEP
#undef TIMER

/* Goes through the table of combinations of up to three story flags from 0x500. Where all are set
 * it clears them and sets the result's flag from 0x2F4. Plays one of two sounds and returns 1 if
 * anything was made. */
s8 Support_develop_combine(void) {
    extern s32 Support_develop_tbl[][2];
    extern s32 Support_develop_result_tbl[][2];
    struct {
        u8 flag[4];
    } parts;
    s32 made = 0;
    s32 i;

    for (i = 0; *(s32 *)&parts = Support_develop_tbl[i][0], parts.flag[0] != 0xFF; i++) {
        if (parts.flag[2] == 0xFF) {
            if (parts.flag[1] == 0xFF) {
                if (Sce_flag_test(parts.flag[0] | 0x500)) {
                    goto clear_first;
                }
            } else if (Sce_flag_test(parts.flag[0] | 0x500) && Sce_flag_test(parts.flag[1] | 0x500)) {
                goto clear_second;
            }
        } else if (Sce_flag_test(parts.flag[0] | 0x500) && Sce_flag_test(parts.flag[1] | 0x500) &&
                   Sce_flag_test(parts.flag[2] | 0x500)) {
            Sce_flag_off(parts.flag[2] | 0x500);
        clear_second:
            Sce_flag_off(parts.flag[1] | 0x500);
        clear_first:
            Sce_flag_off(parts.flag[0] | 0x500);
            Sce_flag_on(Support_develop_result_tbl[i][0] + 0x2F4);
            made = 1;
        }
    }
    Sound_call(made ? 0x8A : 0x8B, 0, 0);
    return made;
}

void Sce_flag_off(s32);
void Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Map_state_save();
void Support_car_area_load();
extern u8 Game_area_no;
extern u8 Game_exit_stage_no;
extern u8 Game_exit_area_no;
extern u32 Support_item_no;

/* The support car part of state 3: shows message 0x19, the list of destinations, without the one
 * for the present stage. Entry 8 goes back; another entry sets the stage and area, records them as
 * the dungeon exit too, and loads that place. */
void Support_car_menu(void) {
    u8 *step = &Support_menu_step2;

    switch (*step) {
    case 0:
        Sce_flag_on(0x318);
        Sce_flag_on(0x319);
        Sce_flag_on(0x31A);
        Sce_flag_off(Support_stage_place_tbl[Game_stage_no] + 0x318);
        MojiTaskExec(0, MEM_MENU_MSG, 0x19);
        Support_figure2_anim = 8;
        (*step)++;
        break;
    case 1:
        if (Moji_flag >= 0) {
            Sce_flag_on(Support_stage_place_tbl[Game_stage_no] + 0x318);
            Support_item_no = (u8)Moji_flag;
            if (Support_item_no == 8) {
                *step = 3;
            } else {
                Map_state_save();
                (*step)++;
            }
        }
        break;
    case 2:
        switch (Support_item_no) {
        case 0:
            if (Sce_flag_test(0x55) != 0) {
                Game_stage_no = 0x1B;
            } else {
                Game_stage_no = 3;
            }
            Game_area_no = 1;
            break;
        case 1:
            Game_stage_no = 5;
            Game_area_no = 0;
            break;
        case 2:
            Game_stage_no = 6;
            Game_area_no = 0;
            break;
        case 3:
            Game_stage_no = 8;
            Game_area_no = 0;
            break;
        case 4:
            Game_stage_no = 0xC;
            Game_area_no = 0;
            break;
        case 5:
            Game_stage_no = 0x19;
            Game_area_no = 3;
            break;
        case 6:
            Game_stage_no = 0x19;
            Game_area_no = 2;
            break;
        case 7:
            Game_stage_no = 0x12;
            Game_area_no = 0;
            break;
        }
        Game_exit_stage_no = Game_stage_no;
        Game_exit_area_no = Game_area_no;
        Support_car_area_load();
        break;
    case 3:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

void Sound_fade_request();
void Sound_fade_wait();
void Sound_seq_stop_all();
void Sound_area_music_leave();
void Sce_stage_load();
void Sce_area_enter();

/* Leaves for the stage and area just chosen: fades out, then loads the stage and area, places the
 * player and sets exit code -1, so that the main program reads this program in again. */
void Support_car_area_load()
{
    extern s32 Sound_flags;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    u8 *step = &Support_menu_step3;
    s8 *choice;

    switch (*step) {
    case 0:
        Screen_fade_start(0x17);
        Sound_fade_request(0x10);
        (*step)++;
        break;
    case 1:
        Sound_fade_wait();
        Sound_seq_stop_all();
        Sound_effect_off_all();
        choice = &Game_stage_no;
        Sound_flags |= 0x800;
        Area_change_stage_no = *(u8 *)choice;
        Area_change_area_no = Game_area_no;
        Sound_area_music_leave();
        Sce_stage_load();
        Sce_area_enter();
        Support_player_place(Support_stage_place_tbl[*choice]);
        Support_exit_code = -1;
        break;
    }
}

void Support_card_menu();
extern s16 Support_figure1_x;
extern s16 Support_figure1_z;

typedef struct {
    s32 x, y, z, w;
} Vector_801DB8F8;
/* These views make the compiler hold the address in a register, as the
   original does. */
typedef struct {
    u8 value;
} Step_801DB8F8;
typedef struct {
    s16 value;
} Timer_801DB8F8;

/* State 4, the menu of the first figure. It moves the camera to that figure, shows message 0x8F and
 * acts on the answer: 1 opens the memory card menu, 3 moves the camera back and goes to state 1,
 * and any other answer shows the message again. */
void Support_state_figure1_menu(void) {
    switch (Support_menu_step) {
    case 0:
        *(Vector_801DB8F8 *)&Support_camera_from_x = *(Vector_801DB8F8 *)&Support_camera_target;
        Support_camera_from_distance = Support_camera_distance;
        Support_camera_from_pitch = Support_camera_pitch;
        Support_camera_from_yaw = Support_camera_yaw;
        Support_camera_to_x = Support_figure1_x;
        Support_camera_to_y = -0x96;
        Support_camera_to_z = Support_figure1_z;
        Support_camera_to_distance = 0x100;
        Support_camera_to_pitch = -0x150;
        Support_camera_to_yaw = -0x20;
        Support_timer = 16;
        Support_menu_step++;
        break;
    case 2:
        MojiTaskExec(0, MEM_MENU_MSG, 0x8F);
        ((Step_801DB8F8 *)&Support_menu_step)->value++;
        break;
    case 3:
        if (Moji_flag >= 0) {
            switch (Moji_flag & 0xFF) {
            case 1:
                Support_menu_step = 4;
                break;
            case 3:
                Support_menu_step = 9;
                break;
            default:
                Support_menu_step = 2;
                break;
            }
        }
        break;
    case 4:
        Support_card_menu();
        break;
    case 9:
        *(Vector_801DB8F8 *)&Support_camera_from_x = *(Vector_801DB8F8 *)&Support_camera_target;
        Support_camera_from_distance = Support_camera_distance;
        Support_camera_from_pitch = Support_camera_pitch;
        Support_camera_from_yaw = Support_camera_yaw;
        Support_camera_to_x = 0x40;
        Support_camera_to_y = -0x96;
        Support_camera_to_z = 0;
        Support_camera_to_distance = 0x180;
        Support_camera_to_pitch = 0;
        Support_camera_to_yaw = 0x80;
        Support_timer = 16;
        Support_menu_step++;
        break;
    case 1:
    case 10:
        if (--((Timer_801DB8F8 *)&Support_timer)->value == 0) {
            Support_menu_step++;
        }
        Support_camera_move();
        break;
    case 11:
        *(s32 *)&Support_menu_work = 1;
        break;
    }
    Support_draw();
}

/* Runs the memory card menu until it is done, then removes the text and reopens message 0x8F. */
void Support_card_menu(void)
{
    s32 Card_menu_run();
    void MojiTaskKill();
    u8 *step = &Support_menu_step2;

    switch (*step) {
    case 0:
        *step += Card_menu_run(1);
        break;
    case 1:
        MojiTaskKill();
        Support_menu_step = 2;
        *step = 0;
        break;
    }
}

#include "stage_spot_801dbc5c.h"
/* Puts the player at spot `index` of the spot table: position, previous position and heading. In
 * stage 0x13 area 0xB and stage 0x1B area 6 the spot is always 9. */
void Support_player_place(index) s32 index; {
    extern Spot_801DBC5C Support_spot_tbl[];
    extern u16 Player_pos[], Player_pos_y[], Player_pos_z[], Player_prev_pos[], Player_prev_pos_y[], Player_prev_pos_z[];
    extern u16 Player_pitch[], Player_heading[], Player_roll[], Player_prev_pitch[], Player_prev_heading[], Player_prev_roll[];
    extern s32 Player_pos_fixed[], Player_pos_fixed_y[], Player_pos_fixed_z[], Player_prev_pos_fixed[], Player_prev_pos_fixed_y[], Player_prev_pos_fixed_z[];
    extern u8 Player_airborne[], Player_was_airborne[], Player_on_carrier[], Player_was_on_carrier[];
    u16 value;

    if (*(u16 *)&Game_stage_no == 0xB13) {
        index = 9;
    }
    if (*(u16 *)&Game_stage_no == 0x61B) {
        index = 9;
    }
    value = Support_spot_tbl[index].x;
    Player_pos[0] = Player_prev_pos[0] = value;
    Player_pos_fixed[0] = Player_prev_pos_fixed[0] = value << 16;
    value = Support_spot_tbl[index].y;
    Player_pos_y[0] = Player_prev_pos_y[0] = value;
    Player_pos_fixed_y[0] = Player_prev_pos_fixed_y[0] = value << 16;
    value = Support_spot_tbl[index].z;
    Player_pitch[0] = Player_prev_pitch[0] = 0;
    Player_pos_z[0] = Player_prev_pos_z[0] = value;
    Player_pos_fixed_z[0] = Player_prev_pos_fixed_z[0] = value << 16;
    value = Support_spot_tbl[index].angle;
    Player_roll[0] = Player_prev_roll[0] = 0;
    Player_airborne[0] = Player_was_airborne[0] = 0;
    Player_on_carrier[0] = Player_was_on_carrier[0] = 0;
    Player_heading[0] = Player_prev_heading[0] = value;
}

void Pl_equip_file_load();
void Weapon_ammo_refill();

/* State 5, entered from state 1 when story flag 0x24 was set: shows message 0x1E, puts the player on
 * spot 8, equips weapon 0xB with full ammo and goes to state 2. The message itself marks the weapon as
 * owned (flag 0x4CB). */
void Support_state_weapon11_give(void)
{
    extern u8 Player_weapon_right_no;
    extern u8 Player_weapon_left_no;
    extern u8 Player_weapon_special_no;
    extern u8 Player_chosen_left_no;
    extern u8 Player_weapon_mode;
    extern u8 Player_weapon_on;
    u8 *step = &Support_menu_step;

    u8 state = *step;

    switch (state) {
    case 0:
        MojiTaskExec(0, MEM_MENU_MSG, 0x1E);
        (*step)++;
        break;
    case 1:
        if (Moji_flag < 0) {
            break;
        }
    case 2:
        *step = state + 1;
        break;
    case 3:
        Support_player_place(8);
        Player_weapon_special_no = 0xB;
        Player_weapon_right_no = 0xB;
        Player_chosen_left_no = 1;
        Player_weapon_left_no = 1;
        Player_weapon_mode = 1;
        Player_weapon_on = 1;
        Pl_equip_file_load();
        Weapon_ammo_refill();
        *(s32 *)&Support_menu_work = 2;
        break;
    }
    Support_draw();
}

