#include "common.h"
#include "stage_actor_update.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_hazard.h"
#include "stage_thrown_object.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
extern SCE_TBL D_80119890;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801198A0[])(u8 *);
extern void (*D_80119D08[])(u8 *);
extern void (*D_8011A2E8[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_8011B1A0[])(u8 *);
extern void (*D_8011B1F0[])(u8 *);
extern void (*D_8011B28C[])(u8 *);
extern void (*D_8011B2E8[])(u8 *);
extern void (*D_8011B354[])(u8 *);
extern void (*D_8011B364[])(u8 *);
extern void (*D_8011B370[])(u8 *);
extern void (*D_8011B388[])(u8 *);
extern void (*D_8011B39C[])(u8 *);
extern void (*Actor31_mode_tbl[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*Shot10_mode_tbl[])(u8 *);
extern void (*D_8011BC60[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Effect10_mode_tbl[])(u8 *);
extern void (*D_8011BE54[])(u8 *);
extern void (*D_8011BE60[])(u8 *);
extern void (*D_8011BE6C[])(u8 *);
extern void (*Effect19_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work09_mode_tbl[])(u8 *);
extern void (*Eve_work09_act_tbl[])(u8 *);
extern void (*Eve_work0C_mode_tbl[])(u8 *);
extern void (*D_8011C40C[])(u8 *);
extern void (*D_8011C41C[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];

/* Stores this stage's six kind tables (actor, big actor, shot, effect, event work, small object) in
   the scratchpad, where the object loops read them. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
}

#include "stage_area_picture.h"
void func_80100570(void);
extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern s8 Player_weapon_mode;
extern s8 D_800C1B88;
extern s8 Game_exit_stage_no;
extern s8 Game_exit_area_no;
extern s32 D_80119354[];
extern s32 D_80119554[];
extern s32 D_801195EC[];
extern u8 D_8011960C[][0x28];
extern u8 D_8011974C[][8];
extern s32 D_80119774[];
extern StageAreaPicture Map_area_grids[];

/* Put up the picture for the current area. */
void Stage_area_enter(void) {
    s8 *current = &Game_area_no;
    s32 area;
    s32 handle;
    s32 index;
    s32 mode;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 address = 0x8015C000;

    Bg_init(D_80119354[*current]);
    area = *current;
    width = Map_area_grids[area].w;
    scratch->width = width;
    height = Map_area_grids[area].h;
    scratch->height = height;
    u = Map_area_grids[area].x;
    scratch->u0 = u;
    v = Map_area_grids[area].y;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    handle = Map_area_grids[area].image;
    *(s32 *)0x1F80004C = address;
    Player_weapon_mode = 1;
    scratch->image = handle;
    if (D_800C1B88 != 0) {
        Game_exit_stage_no = 8;
        Game_exit_area_no = 0;
    }
    handle = D_80119554[area];
    mode = *(s8 *)&Area_change_pos_from_list;
    *(s32 *)0x1F800050 = D_801195EC[area];
    Obj_list_create(handle, mode);
    Area_look_load(D_8011974C[D_80119774[*current]], D_8011960C[*current]);
    func_8005DC10(0);
    func_80100570();
}

M2C_UNK Sce_actor_tbl_clear();
extern s32 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100570(void) {
    Sce_actor_tbl_clear();
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80119814[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_80119814[Game_story_phase][Game_area_no](&Sce_area_work);
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Plays the area's one-off messages as their flags come on. */
void func_801005EC(u8 *work) {
    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x1C) != 0) {
            work[4] = 2;
        } else {
            work[4] = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x1B) != 0) {
            Sce_event_start(0x21);
            work[4] = 0xFF;
        }
        break;
    case 2:
        if (Sce_flag_test(0x1F) != 0) {
            Sce_event_start(0x26);
            work[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010069C(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 5) == 0) && (Sce_flag_test(0x1D) != 0)) {
        Sce_event_start(0x23);
        M2C_FIELD(arg0, u8 *, 5) = 0xFFU;
    }
}

extern SCE_TBL D_80119898;

void func_801006F0(u8 *actor) {
    switch (actor[4]) {
    case 0:
        if (Sce_flag_test(0x27) != 0) {
            Sce_actor_spawn_table(Sce_flag_test(0x54) != 0 ? &D_80119890 : &D_80119898);
            actor[4] = 0xFF;
        } else {
            Sce_actor_spawn_table(&D_80119890);
            if (Sce_flag_test(0x29) != 0) {
                actor[4] = 0xFF;
            } else {
                actor[4] = 1;
            }
        }
        break;
    case 1:
        if (Sce_flag_test(0x29) != 0) {
            Sce_event_start(0x27);
            actor[4] = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

void func_801007BC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80119890);
        evp->x4 = 0xFF;
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene21_main(u8 *scene) {
    D_801198A0[scene[0x4]](scene);
}

#include "stage_w6_scene0b.h"

/* Loads the room's scene: resets the display, holds the player, reads the picture file, then starts the script. */
void func_80100844(u8 *scene) {
    M2C_UNK Cd_read_comb(M2C_UNK);
    s32 Cd_read_sync2(void);
    extern s16 Screen_fade_state;
    extern u8 *Sce_camera_script;
    extern W6Scene100E8C D_801198AC[];
    extern u8 D_80119960[];
    extern u8 D_801199B0[];
    extern u8 D_80119C9C[];
    extern u8 D_80119CAC[];
    extern u8 D_80119D04;
    void Obj_work_flag_change(s32, s32);
    M2C_UNK Screen_fade_start(M2C_UNK);
    M2C_UNK Cd_xa_play(M2C_UNK);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check();
    void Sce_camera_start(s32, s32, s32);
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    void Sce_cue_reset(void);
    M2C_UNK Big_actor_free(s32);
    s32 func_80042238(struct PL_WORK2 *);
    M2C_UNK func_80101070(M2C_UNK, M2C_UNK);
    void func_80101110(u8 r, u8 g, u8 b, u16 abr);
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0: {
        u8 *part;

        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        scene[0xA] = 0x80;
        *(s32 *)(scene + 0xC) = 0;
        Sce_camera_script = D_80119960;
        *(u8 **)(scene + 0xA4) = D_80119C9C;
        Sce_actor_spawn((M2C_UNK *)&D_801198AC[0]);
        part = *(u8 **)(scene + 0x24);
        part[9] = 9;
        part[0xA] = 0;
        func_80101070(0, 0);
        scene[5]++;
        break;
    }
    case 1:
        if (func_80042238((struct PL_WORK2 *)player)) {
            player[8] = 3;
            player[9] = 0;
            player[0] |= 1;
            player[0xBD] |= 0x10;
            scene[5]++;
        }
        break;
    case 2:
        Screen_fade_start(2);
        Cd_read_comb(0x7D);
        scene[5]++;
        break;
    case 3:
        if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
            Cd_xa_play(0x2000000D);
            Big_actor_free(*(s32 *)(scene + 0x24));
            Sce_actor_spawn((M2C_UNK *)&D_801198AC[0]);
            Sce_actor_spawn((M2C_UNK *)&D_801198AC[1]);
            Sce_actor_spawn((M2C_UNK *)&D_801198AC[2]);
            scene[5]++;
        }
        break;
    case 4:
        if (Cd_reading_check()) {
            Sce_cue_reset();
            Sce_camera_script = D_801199B0;
            *(u8 **)(scene + 0xA4) = D_80119CAC;
            scene[5] = 0;
            scene[0xA] &= 1;
            scene[4]++;
        }
        break;
    }
    func_80101110(D_80119D04, D_80119D04, D_80119D04, 2);
    if (Sce_skip_check()) {
        scene[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Runs the actor's handler and ends the state once it is done. */
void func_80100A64(u8 *actor) {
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

extern s16 Screen_fade_state;
extern u8 Camera_mode;
extern u8 D_800B5226;
M2C_UNK Cd_read_comb(M2C_UNK);
s32 Cd_read_sync2(void);
void Obj_work_flag_change(s32, s32);
void Cd_xa_control(s32, s32, s32);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
void Draw_scale_1();
void Camera_reset();
void func_80042314();
M2C_UNK func_80101070(M2C_UNK tilted, M2C_UNK mode);
// Loads the scene data, restores the player and then removes itself.
void func_80100AF8(u8 *work) {
    if (Screen_fade_state == 0) {
        switch (work[5]) {
        case 0:
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            Cd_read_comb(0x7E);
            work[5]++;
            break;
        case 1:
            if (Cd_read_sync2() == 0) {
                Draw_scale_1();
                work[5]++;
            }
            break;
        case 2:
            Camera_mode = 1;
            Camera_reset();
            func_80042314(&Player_work);
            D_800B5226 = 0;
            *(u8 *)&Player_work |= 3;
            work[5]++;
            break;
        case 3:
            func_80101070(1, 2);
            work[0] = 0;
            break;
        }
    }
    if (work[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

void func_80101110(u8 r, u8 g, u8 b, u16 abr);
extern u8 D_80119D04;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C34(void *arg0) {
    if (D_80119D04 != 0) {
        func_80101110(D_80119D04, D_80119D04, D_80119D04, 2);
        D_80119D04 -= 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x64) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
    }
}

/* Cues the three linked objects at set times. */
void func_80100CAC(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0: {
        u8 *object = *(u8 **)(scene + 0x24);
        object[9] = 2;
        object[0xA] = 0;
        object[0xD] = 0;
        break;
    }
    case 0x28: {
        u8 *object = *(u8 **)(scene + 0x28);
        object[0xD] = 0;
        break;
    }
    case 0x32: {
        u8 *object = *(u8 **)(scene + 0x2C);
        object[0xD] = 0;
        break;
    }
    }
}

M2C_UNK Actor_free(s32);
M2C_UNK Big_actor_free(s32);
M2C_UNK func_80101070(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D10(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Actor_free(M2C_FIELD(arg0, s32 *, 0x2C));
        func_80101070(0, 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D74(void *arg0) {
    u8 *temp_v0;
    u8 *temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        temp_v0 = Effect_alloc();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, u8 *, 0) = 1;
            M2C_FIELD(temp_v0, s8 *, 2) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = -0x1068;
            M2C_FIELD(temp_v0, s16 *, 0x1E) = -0x1CF;
            M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0, s16 *, 0x20) = -0x15EF;
        }
        temp_v0_2 = Effect_alloc();
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, u8 *, 0) = 1;
            M2C_FIELD(temp_v0_2, s8 *, 2) = 5;
            M2C_FIELD(temp_v0_2, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0_2, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0_2, s16 *, 0x1C) = -0x1068;
            M2C_FIELD(temp_v0_2, s16 *, 0x1E) = -0x1CF;
            M2C_FIELD(temp_v0_2, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x20) = -0x1630;
        }
    }
}

extern u8 D_801198FC[];
M2C_UNK Sce_actor_spawn(M2C_UNK *);

/* Loads the five pictures on the first frame. */
void func_80100E2C(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 0) {
        Sce_actor_spawn((M2C_UNK *)D_801198FC);
        Sce_actor_spawn((M2C_UNK *)(D_801198FC + 0x14));
        Sce_actor_spawn((M2C_UNK *)(D_801198FC + 0x28));
        Sce_actor_spawn((M2C_UNK *)(D_801198FC + 0x3C));
        Sce_actor_spawn((M2C_UNK *)(D_801198FC + 0x50));
    }
}

#include "stage_w6_scene0b.h"
extern W6Scene100E8C D_801198AC[];

/* Releases the old models and then loads the scene, setting the parts' states. */
void func_80100E8C(u8 *actor) {
    u8 *part;
    u8 *last;

    if (*(s32 *)(actor + 0x10) == 0) {
        Big_actor_free(*(s32 *)(actor + 0x28));
        Actor_free(*(s32 *)(actor + 0x2C));
        Actor_free(*(s32 *)(actor + 0x30));
        Actor_free(*(s32 *)(actor + 0x34));
        Actor_free(*(s32 *)(actor + 0x38));
        func_80101070(0, 0);
        actor[6] = 0;
    }
    if (actor[6] == 0) {
        Sce_actor_spawn((M2C_UNK *)&D_801198AC[0]);
        part = *(u8 **)(actor + 0x24);
        part[9] = 3;
        part[0xA] = 0;
        Sce_actor_spawn((M2C_UNK *)&D_801198AC[1]);
        part = *(u8 **)(actor + 0x28);
        part[9] = 2;
        part[0xA] = 0;
        Sce_actor_spawn((M2C_UNK *)&D_801198AC[2]);
        last = *(u8 **)(actor + 0x2C);
        last[9] = 0;
        last[0xA] = 0;
        actor[6]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100F84(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xA) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100FA8(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 5;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 4;
    }
}

/* Changes the linked object's state at three points of the timer. */
void func_80100FDC(u8 *work)
{
    u8 *other;

    switch (*(s32 *)(work + 0x10)) {
    case 0:
        other = *(u8 **)(work + 0x24);
        other[9] = 6;
        other[0xA] = 0;
        break;
    case 0x50:
        other = *(u8 **)(work + 0x24);
        other[9] = 7;
        other[0xA] = 0;
        break;
    case 0x104:
        other = *(u8 **)(work + 0x24);
        other[9] = 8;
        other[0xA] = 0;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101048(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 5;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Sets up the view block, tilted or level. */
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern u8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

M2C_UNK func_80101070(M2C_UNK tilted, M2C_UNK mode) {
    *(s8 *)&Area_change_state = -1;
    Area_change_stage_no = 0xB;
    Area_change_area_no = mode;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    if (tilted != 0) {
        Area_change_pos = 0xA00;
        Area_change_pos_y = -0x262;
        Area_change_pos_z = -0x2000;
        Area_change_heading = 0x600;
    } else {
        Area_change_pos = 0;
        Area_change_pos_y = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0;
    }
}

#include "stage_w3_tag.h"
extern u8 *Draw_buf_now;
void SetDrawMode(void *, s32, s32, s32, void *);

/* Draws a half-transparent rectangle over the whole 320x240 screen in the colour
   (r, g, b), mixed by the console's blend mode abr (0 to 3). Lasts one frame. */
void func_80101110(u8 r, u8 g, u8 b, u16 abr) {
    u8 *tile = *(u8 **)0x1F800070;
    u8 *mode;
    u8 *context;

    tile[3] = 3;
    tile[7] = 0x60;
    *(s16 *)(tile + 0xC) = 0x140;
    tile[5] = g;
    *(s16 *)(tile + 0xA) = 0;
    *(s16 *)(tile + 8) = 0;
    *(s16 *)(tile + 0xE) = 0xF0;
    tile[4] = r;
    tile[6] = b;
    tile[7] |= 2;
    *(u8 **)0x1F800070 += 0x28;
    mode = *(u8 **)0x1F800070;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, 0);
    *(u8 **)0x1F800070 += 0x28;
    context = Draw_buf_now;
    ((W3Tag *)tile)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)tile;
    ((W3Tag *)mode)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)mode;
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene23_main(u8 *scene) {
    D_80119D08[scene[0x4]](scene);
}

RODATA_FILE(01);
/* Runs the scene's opening: starts the disc read, poses the player, waits for the load and hands over. */
void func_80101270(void *arg) {
    extern u8 *Sce_camera_script;
    extern u8 D_80119D14[];
    extern u8 D_80119DDC[];
    extern u8 D_80119E2C[];
    extern u8 D_8011A238[];
    extern u8 D_8011A248[];
    extern M2C_UNK Screen_fade_start(M2C_UNK);
    extern M2C_UNK Cd_xa_play(M2C_UNK);
    extern s32 Cd_reading_check(void);
    extern s32 Sce_skip_check();
    extern void Sce_camera_start(s32, s32, s32);
    extern s32 Sce_cue_reset();
    extern s32 func_80042238(struct PL_WORK2 *);
    extern void func_80101E2C(s32 mode);
    u8 *scene = arg;
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        scene[0xA] = 0x80;
        *(s32 *)(scene + 0xC) = 0;
        Sce_camera_script = D_80119DDC;
        *(u8 **)(scene + 0xA4) = D_8011A238;
        func_80101E2C(4);
        Cd_read_comb(0x7F);
        scene[5]++;
        break;
    case 1:
        if (func_80042238((struct PL_WORK2 *)player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0] &= 0xFC;
            player[0xBD] |= 0x10;
            scene[5]++;
        }
        break;
    case 2:
        player[9]++;
        scene[5]++;
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            Sce_actor_spawn((M2C_UNK *)D_80119D14);
            Sce_actor_spawn((M2C_UNK *)(D_80119D14 + 0x14));
            Sce_actor_spawn((M2C_UNK *)(D_80119D14 + 0x28));
            Cd_xa_play(0x2000000C);
            scene[5]++;
        }
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            Screen_fade_start(2);
            Sce_cue_reset();
            Sce_camera_script = D_80119E2C;
            *(u8 **)(scene + 0xA4) = D_8011A248;
            scene[5]++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[0xA] &= 1;
            scene[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Screen_fade_start(M2C_UNK);
s32 Sce_skip_check();

/* Waits for the message to finish, then fades and moves to the next step. */
void func_80101480(u8 *actor) {
    if (actor[8] == 0xFF) {
        Screen_fade_start(0xA);
        actor[5] = 0;
        actor[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
        if (actor[8] != 2 && Sce_skip_check() != 0) {
            Screen_fade_start(8);
            actor[5] = 0;
            actor[4]++;
        } else if (actor[0xA] == 1) {
            Screen_fade_start(8);
            actor[5] = 0;
            actor[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern u8 D_800C1B93;
void Sce_phase_advance();

/* Runs the hand-over sequence, then keeps the overlay effects going. */
void func_80101524(u8 *actor) {
    u8 *player;

    if (Screen_fade_state == 0) {
        switch (actor[5]) {
        case 0:
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            actor[5]++;
            break;
        case 1:
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            func_80042314((u8 *)&Player_work);
            actor[5]++;
            break;
        case 2:
            Area_change_state = 2;
            Area_change_stage_no = 0xB;
            Area_change_pos = -0x200;
            Area_change_pos_y = -0x101;
            Area_change_pos_z = -0x300;
            Area_change_area_no = 2;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            D_800B5226 = 0;
            D_800C1B93 = 0;
            player = (u8 *)&Player_work;
            *player |= 3;
            Sce_phase_advance();
            actor[0] = 0;
            break;
        }
    }
    if (actor[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

extern s16 D_8011A2C0[];
extern s32 D_800BC7D4;

// Follows the animation frame counter: frame 0x1E ends three parts and starts a shake, later frames flash the screen.
void func_801016A4(u8 *work) {
    switch (M2C_FIELD(work, s32 *, 0x10)) {
    case 0x1E:
        M2C_FIELD(work, u8 **, 0x24)[0xD] = 0;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 0;
        M2C_FIELD(work, u8 **, 0x3C)[0xD] = 0;
        work[6]++;
        break;
    case 0x23:
    case 0x3A:
    case 0x3E:
        work[7]++;
        break;
    case 0x37:
    case 0x3B:
    case 0x3F:
        work[7] = 0;
        break;
    }
    if (work[6] != 0) {
        D_800BC7D4 = D_8011A2C0[*(u16 *)0x1F800002 & 3] << 16;
    }
    if (work[7] != 0) {
        func_80101E90(0x80, 0x80, 0x80, 2);
    }
}

extern s16 D_8011A2C8[];

/* Times the shake and scrolls while it runs. */
void func_8010179C(u8 *actor) {
    u8 *obj;

    switch (*(s32 *)(actor + 0x10)) {
    case 0:
        actor[6] = 0;
        D_800BC7D4 = 0;
        obj = *(u8 **)(actor + 0x24);
        obj[9] = 2;
        obj[0xA] = 0;
        obj[0xD] = 0;
        break;
    case 0xB4:
        actor[6]++;
        break;
    case 0xFA:
        actor[6] = 0;
        D_800BC7D4 = 0;
        break;
    }
    if (actor[6] != 0) {
        D_800BC7D4 = D_8011A2C8[*(u16 *)0x1F800002 & 3] << 0x10;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101864(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101890(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x3c);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801018BC(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x3;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801018E8(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x4;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
void func_80101E2C(s32 mode);
void func_80101FB4(void *arg);
extern M2C_UNK D_80119D50;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101914(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x24));
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Actor_free(M2C_FIELD(arg0, s32 *, 0x3C));
        Sce_actor_spawn(&D_80119D50);
        M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), s8 *, 9) = 2;
        func_80101E2C(5);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x46) {
        Screen_fade_start(0xE);
    }
    func_80101FB4(arg0);
}

extern u8 D_80119D14[];
extern u8 D_80119D64[];
extern u8 D_80119D3C[];
M2C_UNK Cd_xa_play(M2C_UNK);
M2C_UNK Sce_cue_next();
void Shot_free(void *work);
s32 Cd_reading_check(void);
s32 Sce_skip_check(void);

/* Play the scene: load its sound, run it, then clear the props. */
void func_801019B0(u8 *actor) {
    s32 i;

    switch (actor[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            Big_actor_free(*(s32 *)(actor + 0x24));
            Obj_work_flag_change(0x7E, 0x80);
            actor[0xA] = 0x80;
            Screen_fade_start(7);
            Cd_read_comb(0x80);
            actor[5]++;
        }
        break;
    case 1:
        if (Cd_read_sync2() == 0 && Screen_fade_state == 0) {
            Cd_xa_play(0x20000010);
            *(s32 *)(actor + 0x10) = 0;
            actor[5]++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            if (*(s32 *)(actor + 0x10) == 0x14) {
                for (i = 0; i < 4; i++) {
                    Sce_actor_spawn((M2C_UNK *)(D_80119D64 + i * 0x14));
                }
                Sce_actor_spawn((M2C_UNK *)D_80119D3C);
                Sce_actor_spawn((M2C_UNK *)(D_80119D3C + 0x8C));
                actor[0xA] &= 1;
                actor[5]++;
            }
        } else {
            *(s32 *)(actor + 0x10) = 0;
        }
        break;
    case 3:
        if (*(s32 *)(actor + 0x10) == 0x1F4) {
            actor[5] = 0;
            Sce_cue_next();
            for (i = 0; i < 4; i++) {
                Actor_free(*(s32 *)(actor + i * 4 + 0x24));
            }
            Actor_free(*(s32 *)(actor + 0x3C));
            Shot_free(*(void **)(actor + 0x38));
            Sce_actor_spawn((M2C_UNK *)D_80119D14);
            func_80101E2C(1);
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        actor[0xA] |= 1;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80119D28;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101BD0(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0x96:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
        return;
    case 0xB4:
        Sce_actor_spawn(&D_80119D28);
        return;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C24(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xD) + 1);
    }
}

/* Releases the parts and queues the next sounds on the first frame. */
void func_80101C54(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0) {
        Big_actor_free(*(s32 *)(work + 0x24));
        Big_actor_free(*(s32 *)(work + 0x28));
        Sce_actor_spawn((M2C_UNK *)D_80119D64);
        Sce_actor_spawn((M2C_UNK *)(D_80119D64 - 0x28));
        Sce_actor_spawn((M2C_UNK *)(D_80119D64 + 0x64));
        func_80101E2C(5);
    }
}

void func_80101CC8(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 0) {
        Actor_free(*(s32 *)(actor + 0x3C));
        Shot_free(*(void **)(actor + 0x38));
        Actor_free(*(s32 *)(actor + 0x24));
        Sce_actor_spawn((M2C_UNK *)D_80119D14);
        Sce_actor_spawn((M2C_UNK *)(D_80119D14 + 0x14));
        func_80101E2C(1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D40(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 7;
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xD) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xD) = 0;
    }
}

// At the start of the event, releases two objects and queues the messages.
void func_80101D98(u8 *work) {
    s32 i;
    u8 *message;

    if (*(s32 *)(work + 0x10) == 0) {
        Big_actor_free(*(s32 *)(work + 0x24));
        Big_actor_free(*(s32 *)(work + 0x28));
        Sce_actor_spawn(D_80119D3C);
        Sce_actor_spawn(D_80119D3C + 0x8C);
        for (i = 0, message = D_80119D3C + 0x28; i < 5; i++, message += 0x14) {
            Sce_actor_spawn(message);
        }
        func_80101E2C(5);
    }
}

/* Sets up the screen fade in the given mode. */
void func_80101E2C(s32 mode) {
    Area_change_stage_no = 0xB;
    *(s8 *)&Area_change_state = -1;
    Area_change_area_no = mode;
    Area_change_pos_from_list = 0;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Draws a half-transparent rectangle over the whole 320x240 screen in the colour
   (r, g, b), mixed by the console's blend mode abr (0 to 3). Lasts one frame. */
void func_80101E90(u8 r, u8 g, u8 b, u16 abr) {
    u8 *tile = *(u8 **)0x1F800070;
    u8 *mode;
    u8 *context;

    tile[3] = 3;
    tile[7] = 0x60;
    *(s16 *)(tile + 0xC) = 0x140;
    tile[5] = g;
    *(s16 *)(tile + 0xA) = 0;
    *(s16 *)(tile + 8) = 0;
    *(s16 *)(tile + 0xE) = 0xF0;
    tile[4] = r;
    tile[6] = b;
    tile[7] |= 2;
    *(u8 **)0x1F800070 += 0x28;
    mode = *(u8 **)0x1F800070;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, 0);
    *(u8 **)0x1F800070 += 0x28;
    context = Draw_buf_now;
    ((W3Tag *)tile)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)tile;
    ((W3Tag *)mode)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)mode;
}

RODATA_WORDS(D_801000B8, "0xFF9CFF48, 0x0000FE0C, 0xFD440064, 0x000000C8, 0xFF8800DC, 0x0000FFF6, 0xFF38FF4C, 0x000000FA, 0xFF6A0082, 0x0000FED4, 0xFE5CFF24, 0x0000FF24, 0xFE70FF38, 0x0000FED4, 0xFCE0FFD7, 0x00000078");
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Spot_80101FB4;

typedef struct {
    Spot_80101FB4 at[8];
} Spots_80101FB4;

typedef struct {
    u8 active;
    u8 pad01;
    u8 kind;
    u8 variant;
    u8 step;
    u8 pad05[7];
    u8 frame;
    u8 size;
    u8 pad0E[0x2A];
    s16 x;
    s16 y;
    s16 z;
} Effect_80101FB4;

typedef struct {
    u8 pad00[0x10];
    s32 time;
} Scene_80101FB4;

/* Sets off the blasts of the scene at fixed times: a large one from the list, then a small one at random. */
void func_80101FB4(void *arg) {
    extern Spots_80101FB4 D_801000B8;
    extern Spot_80101FB4 D_8011A2D0[];
    u8 *Effect_alloc(void);
    s32 rand(void);
    Scene_80101FB4 *scene = arg;
    Spots_80101FB4 spots = D_801000B8;
    Effect_80101FB4 *effect;

    switch (scene->time) {
    case 20:
    case 28:
    case 36:
    case 40:
    case 48:
    case 56:
    case 60:
    case 68:
    case 76:
        effect = (Effect_80101FB4 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 5;
            effect->kind = 0x80;
            effect->variant = 0x41;
            effect->step = 0;
            effect->frame = 0;
            effect->size = 3;
            effect->x = D_8011A2D0[scene->time / 20 - 1].x + (rand() & 0x1F);
            effect->y = D_8011A2D0[scene->time / 20 - 1].y + (rand() & 0x1F);
            effect->z = D_8011A2D0[scene->time / 20 - 1].z - 0x1F;
        }
    case 10:
    case 30:
    case 52:
    case 70:
    case 80:
    case 88:
        effect = (Effect_80101FB4 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 5;
            effect->kind = 0x80;
            effect->step = 0;
            effect->variant = 0x40;
            effect->frame = 0;
            effect->size = 0;
            effect->x = spots.at[rand() & 7].x;
            effect->y = spots.at[rand() & 7].y;
            effect->z = spots.at[rand() & 7].z;
        }
        break;
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene26_main(u8 *scene) {
    D_8011A2E8[scene[0x4]](scene);
}

s32 func_80042238(struct PL_WORK2 *);
extern u8 Player_mode;
extern u8 Player_action;
extern u8 *Sce_camera_script;
void Sce_camera_start(s32, s32, s32);
extern M2C_UNK D_8011A2F8;
extern u8 D_8011A30C[];
extern u8 D_8011A394[];
extern u8 D_8011A3C4[];
extern u8 D_8011A410[];
extern s16 D_8012034C;

/* Runs the opening scene: hold the player, load, play, then hand over. */
void func_80102270(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *picture;

    switch (actor[5]) {
    case 0:
        if (func_80042238((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            player[0] &= 0xFD;
            actor[5]++;
            D_8012034C = 0x190;
        }
        break;
    case 1:
        Obj_work_flag_change(0x56, 0x80);
        picture = (u8 *)Sce_actor_spawn(&D_8011A2F8);
        picture[6] &= 0xDF;
        Cd_xa_play((M2C_UNK)0x20010008);
        actor[5]++;
        break;
    case 2:
        Sce_camera_start(0, 0, 0);
        *(s32 *)(actor + 0xC) = 0;
        Sce_camera_script = D_8011A3C4;
        *(u8 **)(actor + 0xA4) = D_8011A410;
        Screen_fade_start((M2C_UNK)2);
        Sce_camera_move();
        Sce_cue_update();
        actor[5]++;
    case 3:
        Sce_camera_move();
        Sce_cue_update();
        if (Screen_fade_state == 0) {
            Sce_camera_script = D_8011A30C;
            *(u8 **)(actor + 0xA4) = D_8011A394;
            actor[5] = 0;
            actor[6] = 0;
            actor[7] = 0;
            actor[4]++;
        }
        break;
    }
}

/* Runs the actor's handler and moves on once its message has been shown. */
void func_80102430(u8 *actor) {
    u8 flags;

    if (actor[8] != 0xFF) {
        (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
        if (Sce_skip_check() != 0) {
            flags = actor[0xA];
            if (!(flags & 0x80)) {
                actor[0xA] = flags | 1;
                Screen_fade_start(0xA);
                actor[5] = 0;
                actor[4]++;
            }
        }
    } else {
        actor[5] = 0;
        actor[4] += 2;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
extern s16 Screen_fade_state;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801024DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(), 4)();
    }
    if (Screen_fade_state == 0) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Sce_flag_off(s32);

/* Starts the scene, then places the camera and ends the event. */
void func_8010255C(u8 *actor)
{
    switch (actor[5]) {
    case 0:
        actor[5]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            if (actor[0xA] & 1) {
                Draw_scale_1();
            }
            Sce_cue_next();
            func_80042314(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            actor[5]++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 0xD;
        Area_change_area_no = 0;
        Area_change_pos = 0x708;
        Area_change_pos_y = -0x81;
        Area_change_pos_z = -0x28;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        D_800B5226 = 0;
        D_800C1B93 = 0;
        *(u8 *)&Player_work |= 3;
        Sce_flag_off(0x1F);
        actor[0] = 0;
        break;
    }
}

M2C_UNK Sce_cue_next();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801026E4(void) {
    Sce_cue_next();
}

/* Widens or narrows the orbit and carries the target along it. */
void Vec_offset_by_heading(void *, s32, s32, s32, s32);
void Vec_fixed_to_short(void *, void *);

void func_80102704(u8 *actor) {
    u8 *target = *(u8 **)(actor + 0x24);
    u8 offset[0x10];
    u8 moved[0x8];
    s32 radius;

    switch (actor[6]) {
    case 0:
        radius = D_8012034C;
        if (radius < 0xC9) {
            if (*(s32 *)(actor + 0x10) >= 0x74) {
                actor[6]++;
            }
        } else {
            D_8012034C = D_8012034C - 8;
        }
        break;
    case 1:
        radius = D_8012034C;
        if (radius < 0x3C0) {
            D_8012034C = D_8012034C + 0x10;
        }
        break;
    }
    Vec_offset_by_heading(offset, *(s16 *)(target + 0x56), D_8012034C, 0, 0);
    Vec_fixed_to_short(offset, moved);
    *(s16 *)(target + 0x14) += *(u16 *)(moved + 0);
    *(s16 *)(target + 0x18) += *(u16 *)(moved + 4);
}

/* Steps through the opening, then drifts the parent along its heading. */
void func_801027F4(u8 *actor) {
    u8 step = actor[6];
    u8 *parent = *(u8 **)(actor + 0x24);
    s16 matrix[8];
    u16 move[4];

    switch (step) {
    case 0:
    case 1:
        actor[6] = step + 1;
        break;
    case 2:
        Screen_fade_start(0xA);
        actor[6]++;
        break;
    case 3:
        if (Screen_fade_state == 0) {
            Sce_cue_next();
        }
        break;
    }
    Vec_offset_by_heading(matrix, *(s16 *)(parent + 0x56), D_8012034C, 0, 0);
    Vec_fixed_to_short(matrix, move);
    *(u16 *)(parent + 0x14) += move[0];
    *(u16 *)(parent + 0x18) += move[2];
}

extern void (*D_8011A420[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void Big_actor09_r8_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011A420[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    func_80102DD8(actor, face);
}

extern u8 Scene_shot;
void Obj_model_set(s32, s32);
void func_80102D90(s32 unused, ChannelPair *channels, s32 index);

/* Picks the opening animation for the current variant. */
void func_8010295C(u8 *actor) {
    ChannelPair *channels;

    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    channels = (ChannelPair *)(actor + 0x4E0);
    switch (Scene_shot) {
    case 0:
        Obj_anim_set(actor, 8, 0);
        func_80102D90((s32)actor, channels, 3);
        actor[9] = 1;
        break;
    case 3:
        Obj_anim_set(actor, 0xA, 0);
        func_80102D90((s32)actor, channels, 4);
        *(s16 *)(actor + 0x14) = 0x104;
        *(s16 *)(actor + 0x16) = 0x14;
        *(s16 *)(actor + 0x18) = 0xD2;
        actor[9] = 3;
        break;
    case 5:
        Obj_anim_set(actor, 0xB, 0);
        func_80102D90((s32)actor, channels, 7);
        *(s16 *)(actor + 0x14) = 0x104;
        *(s16 *)(actor + 0x16) = 0x14;
        *(s16 *)(actor + 0x18) = 0xD2;
        actor[9] = 4;
        break;
    }
    actor[0xA] = 0;
    actor[0xD]++;
}

extern s32 Scene_cue_time;

void func_80102AA8(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        func_80102D90((s32)actor, channels, 3);
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x1E) {
        func_80102D90((s32)actor, channels, 0);
    }
}

extern s32 Scene_cue_time;
/* Starts the attack animation and fires its effects on the right frames. */
void func_80102B30(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 9, 0);
        func_80102D90((s32)actor, channels, 1);
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x19) {
        func_80102D90((s32)actor, channels, 2);
    }
    if (Scene_cue_time == 0x91) {
        func_80102D90((s32)actor, channels, 5);
    }
}

void func_80102D90(s32, ChannelPair *, s32);

/* Sets the channel pair from the sequence time. */
void func_80102BDC(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xA, 0);
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 1:
        func_80102D90((s32)actor, channels, 4);
        actor[0xD] = 0;
        break;
    case 0x55:
        func_80102D90((s32)actor, channels, 4);
        break;
    case 0x48:
        func_80102D90((s32)actor, channels, 6);
        break;
    case 0xAA:
        func_80102D90((s32)actor, channels, 6);
        break;
    }
}

extern u8 Scene_part;

/* Pick the face animation from the script's cues. */
void func_80102CB4(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xB, 0);
        func_80102D90((s32)actor, channels, 7);
        actor[0xA]++;
    }
    if (Scene_part == 1) {
        switch (Scene_cue_time) {
        case 0x20:
            func_80102D90((s32)actor, channels, 8);
            break;
        case 0x12C:
            func_80102D90((s32)actor, channels, 9);
            break;
        case 0x15E:
            func_80102D90((s32)actor, channels, 9);
            break;
        }
    }
}

extern s32 D_8011A520[];
extern s32 D_8011A548[];

/* Resets both channels and selects their scripts by index. */
void func_80102D90(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011A520[index];
    channels->secondScript = D_8011A548[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80102DD8(u8 *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*D_8011A570[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void Big_actor09_r9_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011A570[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    func_80103410(actor, face);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102F98(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    Obj_anim_set(arg0, 1, 0);
    func_801033C8((s32) arg0, arg0 + 0x4E0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

void func_801033C8();

/* Starts the animation once, then switches channels at set frames. */
void func_80103020(u8 *work) {
    u8 *channels = work + 0x4E0;

    if (work[0xA] == 0) {
        Obj_anim_set(work, 1, 0);
        work[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x28:
        func_801033C8(work, channels, 1);
        break;
    case 0x41:
        func_801033C8(work, channels, 0);
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801030BC(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    Obj_anim_set(arg0, 2, 0);
    func_801033C8((s32) arg0, arg0 + 0x4E0, 0xB);
    M2C_FIELD(arg0, s8 *, 9) = 3;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

void func_801033C8(s32 unused, ChannelPair *channels, s32 index);

void func_80103144(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        func_801033C8((s32)actor, channels, 2);
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0xA:
    case 0x2D:
    case 0x96:
        func_801033C8((s32)actor, channels, 3);
        break;
    case 0x1E:
    case 0x87:
    case 0xC0:
        func_801033C8((s32)actor, channels, 0xB);
        break;
    }
}

/* Does nothing. */
void func_80103238(EVE_WORK *work) {
}

// Starts the channels once, then changes them at fixed times of the event timer.
void func_80103240(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        func_801033C8(actor, channels, 5);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x64:
        func_801033C8(actor, channels, 6);
        break;
    case 0x50:
    case 0x91:
        func_801033C8(actor, channels, 7);
        break;
    case 0x9B:
    case 0xD2:
        func_801033C8(actor, channels, 0xC);
        break;
    case 0xB4:
    case 0x11D:
        func_801033C8(actor, channels, 5);
        break;
    case 0x12C:
        func_801033C8(actor, channels, 8);
        break;
    case 0x140:
        func_801033C8(actor, channels, 0xD);
        break;
    case 0x16D:
        func_801033C8(actor, channels, 0xE);
        break;
    case 0x190:
        func_801033C8(actor, channels, 0xA);
        break;
    }
}

extern s32 D_8011A6E4[];
extern s32 D_8011A720[];

/* Resets both channels and selects their scripts by index. */
void func_801033C8(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011A6E4[index];
    channels->secondScript = D_8011A720[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80103410(u8 *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*D_8011A75C[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void Big_actor0B_r5_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011A75C[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    func_80103C10(actor, face);
}

void func_80103BC8();

/* Starts the pose that matches the current scene number. */
void func_801035D0(u8 *actor) {
    u8 *channels;

    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    channels = actor + 0x4E0;
    switch (Scene_shot) {
    case 0:
        Obj_anim_set(actor, 8, 0);
        func_80103BC8(actor, channels, 1);
        actor[9] = 1;
        break;
    case 3:
        Obj_anim_set(actor, 0xC, 0);
        func_80103BC8(actor, channels, 6);
        *(s16 *)(actor + 0x14) = 0xFF;
        *(s16 *)(actor + 0x16) = 0;
        *(s16 *)(actor + 0x18) = 0x190;
        Obj_anim_step((UpdateActor *)actor);
        actor[9] = 5;
        break;
    case 5:
        Obj_anim_set(actor, 0xD, 0);
        func_80103BC8(actor, channels, 8);
        *(s16 *)(actor + 0x14) = 0xFF;
        *(s16 *)(actor + 0x16) = 0;
        *(s16 *)(actor + 0x18) = 0x190;
        Obj_anim_step((UpdateActor *)actor);
        actor[9] = 6;
        break;
    }
    actor[0xA] = 0;
    actor[0xD]++;
}

void func_80103724(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        func_80103BC8((s32)actor, channels, 1);
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x1E) {
        func_80103BC8((s32)actor, channels, 0);
    }
}

/* Starts the attack animation and fires its effects on the right frames. */
void func_801037AC(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 9, 0);
        func_80103BC8((s32)actor, channels, 1);
        actor[0xA]++;
    }
    if (Scene_cue_time == 0xa) {
        func_80103BC8((s32)actor, channels, 2);
    }
    if (Scene_cue_time == 0x23) {
        func_80103BC8((s32)actor, channels, 1);
    }
}

/* Starts the animation and channel pair, then advances the sub state. */
void func_80103858(u8 *work) {
    ChannelPair *channels = (ChannelPair *)(work + 0x4E0);

    if (work[0xA] == 0) {
        Obj_anim_set(work, 0xA, 0);
        func_80103BC8((s32)work, channels, 3);
        work[0xA]++;
    }
}

/* Starts pose 11, then moves the channels when the counter reaches its marks. */
void func_801038C0(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xB, 0);
        actor[0xA]++;
    }
    if (Scene_cue_time == 7) {
        func_80103BC8(actor, channels, 4);
    }
    if (Scene_cue_time == 0x4B) {
        func_80103BC8(actor, channels, 5);
    }
}

/* Starts the pose once, then changes it on the message that asks for it. */
void func_8010395C(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xC, 0);
        func_80103BC8(actor, channels, 6);
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 5:
    case 0x8C:
        func_80103BC8(actor, channels, 7);
        break;
    case 0x80:
        func_80103BC8(actor, channels, 6);
        break;
    }
}

/* Drives the actor's face channels along the scene timer. */
void func_80103A1C(u8 *actor)
{
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xD, 0);
        func_80103BC8(actor, channels, 8);
        actor[0xA]++;
    }
    if (Scene_part == 0) {
        switch (Scene_cue_time) {
        case 0x14:
        case 0x46:
            func_80103BC8(actor, channels, 0xB);
            break;
        case 0x32:
            func_80103BC8(actor, channels, 8);
            actor[0xD] = 0;
            break;
        case 0x50:
            func_80103BC8(actor, channels, 9);
            break;
        case 0x10E:
            func_80103BC8(actor, channels, 9);
            actor[0xD] = 0;
            break;
        case 0x39:
        case 0x11D:
            actor[0xD]++;
            break;
        case 0xF0:
        case 0x172:
            func_80103BC8(actor, channels, 0xC);
            break;
        case 0x190:
            func_80103BC8(actor, channels, 0xA);
            actor[0xD] = 0;
            break;
        }
    }
}

/* Does nothing. */
void func_80103BC0(EVE_WORK *work) {
}

extern s32 D_8011A8D0[];
extern s32 D_8011A904[];

/* Resets both channels and selects their scripts by index. */
void func_80103BC8(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011A8D0[index];
    channels->secondScript = D_8011A904[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80103C10(u8 *actor, WideFaceAnim *face) {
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

/* Runs the current step, then animates the face unless paused. */
extern u8 D_800C4C4F;
extern void (*D_8011A938[])(u8 *);
void func_8010444C();

void Big_actor0B_r6_main(u8 *actor) {
    u8 *face = actor + 0x4E0;

    D_8011A938[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (D_800C4C4F == 0) {
        func_8010444C(actor, face);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DE0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    Obj_anim_set(arg0, 1, 0);
    func_80104404((s32) arg0, arg0 + 0x4E0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

void func_80104404();

/* Sets the pose, then switches channel tracks at points of the scene. */
void func_80103E68(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        func_80104404((s32)actor, channels, 0);
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x50:
    case 0xAA:
        func_80104404((s32)actor, channels, 1);
        break;
    case 0x96:
    case 0x104:
        func_80104404((s32)actor, channels, 2);
        break;
    }
}

extern s32 Scene_cue_time;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F3C(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 2, 0);
        func_80104404((s32) arg0, temp_s1, 3);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x28) {
        func_80104404((s32) arg0, temp_s1, 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FC4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    Obj_anim_set(arg0, 3, 0);
    M2C_FIELD(arg0, s8 *, 9) = 4;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

/* Runs the current motion step and picks the follow-up by the stage number. */
void func_8010403C(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        func_80104404((s32)actor, channels, 4);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x14:
        func_80104404((s32)actor, channels, 5);
        break;
    case 0xC3:
        func_80104404((s32)actor, channels, 4);
        break;
    }
}

void func_80104404(s32 unused, ChannelPair *channels, s32 index);

/* Starts the gesture, then switches channel pose on cue. */
void func_801040E8(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        func_80104404((s32)actor, channels, 7);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x19:
    case 0xAA:
        func_80104404((s32)actor, channels, 6);
        break;
    case 0x28:
        func_80104404((s32)actor, channels, 7);
        break;
    }
}

/* Runs the current motion step and picks the follow-up by the stage number. */
void func_801041A8(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        func_80104404((s32)actor, (void *)channels, 8);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0xA:
        func_80104404((s32)actor, (void *)channels, 9);
        break;
    case 0x4B:
        func_80104404((s32)actor, (void *)channels, 0xA);
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104254(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 6, 0);
        func_80104404((s32) arg0, temp_s1, 9);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0xDC) {
        func_80104404((s32) arg0, temp_s1, 0xA);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801042DC(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 7, 0);
        func_80104404((s32) arg0, temp_s1, 9);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x127) {
        func_80104404((s32) arg0, temp_s1, 0xB);
    }
}

void Obj_model_set_extra(u8 *, s32);
void func_80104404(s32, ChannelPair *, s32);

/* Sets the actor up on its first frame. */
void func_80104364(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        actor[0] |= 2;
        Obj_model_set_extra(actor, 0);
        Obj_anim_set(actor, 0, 0);
        func_80104404((s32)actor, channels, 0);
        actor[0xD]++;
        actor[0xA]++;
    }
}

extern s32 D_8011AA90[];
extern s32 D_8011AAC0[];

/* Resets both channels and selects their scripts by index. */
void func_80104404(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011AA90[index];
    channels->secondScript = D_8011AAC0[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010444C(u8 *actor, WideFaceAnim *face) {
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

extern s32 (*Big_actor0C_r1_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor0C_r1_main(void *arg0) {
    Big_actor0C_r1_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x464) = 0;
    M2C_FIELD(arg0, s32 *, 0x418) = 0;
    M2C_FIELD(arg0, s32 *, 0x398) = 0;
    M2C_FIELD(arg0, s32 *, 0x3AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x3F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x404) = 0;
}

#include "stage_pos_1045f8.h"
extern u8 **Big_actor_param_tbl;
extern u8 D_8011AAF0[];
extern u8 D_8011AB48[];
void Big_actor0C_r1_play(u8 *actor);
u8 *Actor_alloc(void);
void *Obj_work_get(s8);
void Sight_probe_init(void *, s32, s32);

/* Set up the boss part and its companion shadow. */
void Big_actor0C_r1_init(Actor_1045F8 *actor) {
    Work_1045F8 *work = &actor->work;
    Actor_1045F8 *shadow;
    s32 i;
    s32 life;
    s16 color;

    actor->flags |= 2;
    actor->unk6 |= 0x20;
    Obj_model_set((s32)actor, 0);
    actor->unk158 = 0x02800280;
    actor->unk15C = 0x280;
    *((s16 *)&actor->unk15C + 1) = 0;
    color = 0x4210;
    for (i = 8; i >= 0; i--) {
        actor->parts[i].color = color;
    }
    actor->angle.x = 0;
    actor->angle.z = 0;
    actor->unk64 = 0;
    actor->unk44 = 0;
    actor->unk48 = 0;
    actor->unkD = 0;
    work->flags = 0x467C;
    work->unkD8 = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    Sight_probe_init(work->unk38, 0, -0x60);
    work->unkC = 0;
    work->motion = Obj_work_get(actor->message);
    work->unkE = 0;
    *(s32 *)((u8 *)work + 0xA4) = 0;
    *(s32 *)((u8 *)work + 0xAC) = 0;
    work->unkF = 0;
    *(s32 *)((u8 *)work + 0xB4) = 0;
    work->unk64 = 0;
    work->unkCC = 0;
    work->unkE4 = 0;
    work->unkE8 = 0;
    work->unk98 = 0;
    work->unk9C = 0;
    work->unkA0 = work->unkA2 = actor->unkB0;
    work->unkDC = 0;
    work->table = D_8011AAF0;
    for (i = 0; i < 2; i++) {
        work->slots[i].x = 0;
        work->slots[i].y = 0;
        work->moreSlots[i].x = 0;
        work->moreSlots[i].y = 0;
        work->slots[i].size = work->slots[i].maxSize = Big_actor_param_tbl[actor->moveSet][0xA] << 5;
        work->moreSlots[i].size = work->moreSlots[i].maxSize = Big_actor_param_tbl[actor->moveSet][0xB] << 5;
    }
    life = Big_actor_param_tbl[actor->moveSet][8] << 5;
    actor->unk78 = D_8011AB48;
    actor->unk10 = 0;
    actor->life = life;
    actor->unkB0 = life;
    actor->unkB2 = life;
    switch (actor->kind) {
    case 0:
        actor->state = 3;
        actor->routine = 1;
        *(s16 *)&actor->stage = 0;
        Obj_anim_set(actor, 0, 0);
        actor->unkE = 0;
        work->unkDA = -1;
        break;
    case 1:
        actor->state = 1;
        actor->routine = 0;
        *(s16 *)&actor->stage = 0;
        Obj_anim_set(actor, actor->action, actor->frame);
        work->unkDA = -1;
        work->flags |= 0x2000;
        break;
    }
    shadow = (Actor_1045F8 *)Actor_alloc();
    if (shadow != NULL) {
        work->shadow = (u8 *)shadow;
        shadow->flags = 1;
        shadow->moveSet = 0x31;
        shadow->unk4 = 0;
        shadow->kind = 0;
        shadow->pos = actor->pos;
        shadow->fixed = actor->fixed;
        shadow->angle = actor->angle;
        shadow->message = actor->unk1;
    } else {
        Big_actor_free((s32)actor);
    }
    Big_actor0C_r1_play((u8 *)actor);
}

typedef struct { s16 x, y, z, pad; } Vec16_801048FC;
typedef struct { s32 x, y, z, pad; } Vec32_801048FC;
/* A body sphere: its centre and the damage it took. */
typedef struct { Vec16_801048FC pos; s32 hit; s32 padC[2]; } Sphere_801048FC;
typedef struct { u8 step, pad[7]; } Gun_801048FC;
typedef struct Actor_801048FC Actor_801048FC;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[6];
    s16 wait;
    u16 delay;
    u8 gun, padF;
    Sphere_801048FC left, right;
    u8 pad38[0x68 - 0x38];
    Sphere_801048FC leftFoot, rightFoot, blast;
    Gun_801048FC guns[2];
    u8 mode;
    u8 padB5[7];
    u8 volley;
    u8 padBD[0xCC - 0xBD];
    s32 bob;
    Actor_801048FC *partner;
    u8 padD4[4];
    u16 said;
} Work_801048FC;
struct Actor_801048FC {
    u8 flags, layer, kind, pad3[6], step;
    s16 phase;
    u8 padC;
    s8 partsLost, talks;
    u8 padF[5];
    Vec16_801048FC pos;
    Vec32_801048FC fixed;
    Vec16_801048FC prevPos;
    Vec32_801048FC prevFixed;
    u8 pad44[0x10];
    Vec16_801048FC rot;
    Vec16_801048FC prevRot;
    u8 pad64[0xAC - 0x64];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x20];
    Vec16_801048FC joints[64];
    Work_801048FC work;
};

#define actor ((Actor_801048FC *)arg0)
#define TEST_801048FC(SPHERE, RADIUS, TAIL) \
    ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)( \
        &work->SPHERE.pos, RADIUS, 0, 0x8000, actor->layer, &work->SPHERE.hit, 0x4080000, 0, TAIL);
#define SAY_801048FC(n) ((s32 (*)(s32, s32))MojiTaskExec2)(4, n)

/* Per-frame update of the boss: saves its pose, bobs and turns it, runs its step, guns, volley and mode, animates it, tests its spheres and speaks as it loses parts. */
void Big_actor0C_r1_play(u8 *arg0) {
    extern void (*D_8011AB30[])();
    extern void (*D_8011AB40[])();
    extern s16 D_8011AB54;
    extern s16 D_8011AB56;
    extern s16 D_8011AB58;
    extern s16 Sin64_tbl[];
    extern void (*Big_actor0C_r1_act_tbl[])(UpdateActor *);
    extern void (*D_8011AB38[])(UpdateActor *);
    void Vec_move_by_heading(u8 *, u8 *, s32, s32, s32, s32);
    s32 Vec_facing_check(void *, s32, s32, void *, s32, s32);
    void Obj_anim_set_pose();
    void Obj_anim_step_pose();
    void Obj_model_build_yaw();
    void Obj_pose_unpack(UpdateActor *);
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    void func_8005D4C0(void);
    s32 func_80106550(void *arg);
    void func_80106E4C(u8 *actor_);
    s32 rand(void);
    Work_801048FC *work = &actor->work;
    u8 *player = (u8 *)&Player_work;
    s32 i;
    s32 tint;
    s16 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (work->flags & 0x4000) {
        tint = 0x4210;
        for (i = 8; i >= 0; i--) {
            actor->joints[i].pad = tint;
        }
    } else {
        actor->tint = 0x4210;
    }
    work->partner->tint = 0x4210;
    work->random = rand();
    func_8005D4C0();
    if (work->flags & 0x40) {
        func_80106550(actor);
    }
    if (work->flags & 0x1000) {
        if (Vec_facing_check(&actor->pos, actor->rot.y, 0x20, player + 0x14, *(s16 *)(player + 0x56), 0x800) != 0) {
            work->flags = (work->flags & 0xEFFF) | 2;
        }
    }
    actor->rot.y = ((u16)actor->rot.y - 2) & 0xFFF;
    y = (Sin64_tbl[work->bob++] >> 8) - 1;
    actor->pos.y = y;
    actor->fixed.y = y << 16;
    work->bob &= 0x3F;
    Big_actor0C_r1_act_tbl[actor->step]((UpdateActor *)actor);
    for (i = 0; i < 2; i++) {
        work->gun = i;
        if (work->flags & (0x10 << i)) {
            D_8011AB30[work->guns[i].step](actor);
        }
    }
    if (work->flags & 2) {
        D_8011AB40[work->volley](actor);
    }
    if (work->flags & 0x400) {
        D_8011AB38[work->mode]((UpdateActor *)actor);
    }
    if (work->flags & 1) {
        switch (actor->step) {
        case 0:
            actor->step = 2;
            actor->phase = 0;
            break;
        case 2:
            actor->step = 0;
            actor->phase = 0;
            break;
        default:
            actor->step = 0;
            actor->phase = 0;
            break;
        }
        work->flags &= 0xFFFE;
    }
    if (work->delay) {
        work->delay--;
    }
    if (work->wait) {
        work->wait--;
    }
    if (work->flags & 0x200) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose(actor, actor->action, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        *(u16 *)0x1F80016A = *(u16 *)((u8 *)work + 0xA8);
        *(u16 *)0x1F800162 = *(u16 *)((u8 *)work + 0xB0);
        Obj_model_build_yaw(actor);
    } else {
        Obj_pose_unpack((UpdateActor *)actor);
        Obj_model_build_yaw(actor);
    }
    func_80051B68((UpdateActor *)actor, 1, 0, 0);
    if (actor->flags & 1) {
        if (work->flags & 2) {
            work->partner->flags |= 2;
            work->partner->pos = actor->pos;
            work->partner->fixed = actor->fixed;
            *(s16 *)((u8 *)work->partner + 0x56) = actor->rot.y;
            Vec_move_by_heading((u8 *)&work->partner->pos, (u8 *)&work->partner->fixed, actor->rot.y, D_8011AB54 << 4, D_8011AB56 << 4, D_8011AB58 << 4);
            work->blast.pos = work->partner->pos;
            work->blast.pos.y = work->partner->pos.y - 0x40;
            TEST_801048FC(blast, 0x60, 0x80)
        } else {
            work->partner->flags &= 0xFD;
            work->partner->pos = actor->pos;
            work->partner->fixed = actor->fixed;
        }
        if (work->flags & 4) {
            work->left.pos = actor->joints[4];
            TEST_801048FC(left, 0xA0, 0)
        }
        if (work->flags & 8) {
            work->right.pos = actor->joints[6];
            TEST_801048FC(right, 0xA0, 0)
        }
        if (work->flags & 0x10) {
            work->leftFoot.pos = actor->joints[8];
            work->leftFoot.pos.y -= 0x40;
            TEST_801048FC(leftFoot, 0x60, 0)
        }
        if (work->flags & 0x20) {
            work->rightFoot.pos = actor->joints[7];
            work->rightFoot.pos.y -= 0x40;
            TEST_801048FC(rightFoot, 0x60, 0)
        }
    }
    if (actor->talks != 0 && *(s32 *)&Moji_flag >= 0) {
        if (!(work->said & 8) && actor->partsLost >= 4) {
            work->said |= 0xF;
            SAY_801048FC(0x10);
            work->flags &= 0xDFFF;
        }
        if (!(work->said & 4) && actor->partsLost == 3) {
            work->said |= 7;
            SAY_801048FC(0xE);
        }
        if (!(work->said & 2) && actor->partsLost == 1) {
            work->said |= 3;
            SAY_801048FC(0xA);
        }
        if (!(work->said & 1) && actor->partsLost == 0) {
            work->said |= 1;
            SAY_801048FC(0xD);
        }
    }
    func_80106E4C((u8 *)actor);
}
#undef SAY_801048FC
#undef TEST_801048FC
#undef actor

extern s16 Sin64_tbl[];
void Obj_anim_set_pose();
void Obj_anim_step_pose();
void Obj_model_build_yaw();
void func_80106E4C(u8 *actor);
s32 rand(void);
void Obj_pose_unpack(UpdateActor *);
void func_8005D4C0(void);
extern void (*Big_actor0C_r1_act_tbl[])(UpdateActor *);
extern void (*D_8011AB38[])(UpdateActor *);

typedef struct {
    s16 pad0[3];
    s16 color;
} PartTint_80105118;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[0xA - 4];
    s16 wait;
    u16 delay;
    u8 padE[0xB4 - 0xE];
    u8 mode;
    u8 padB5[0xCC - 0xB5];
    s32 bob;
    UpdateActor *partner;
    u8 padD4[0xDA - 0xD4];
    s16 baseY;
} HoverWork_80105118;

/* Update of the hovering boss: saves its pose, bobs it, runs its step and mode, then animates it. */
void Big_actor0C_r1_mode3(UpdateActor *actor) {
    HoverWork_80105118 *work;
    s32 i;
    s16 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (HoverWork_80105118 *)((u8 *)actor + 0x380);
    if (work->flags & 0x4000) {
        s32 tint = 0x4210;

        for (i = 8; i >= 0; i--) {
            ((PartTint_80105118 *)((u8 *)actor + 0x180))[i].color = tint;
        }
    } else {
        actor->x15E = 0x4210;
    }
    work->partner->x15E = 0x4210;
    work->random = rand();
    func_8005D4C0();
    y = work->baseY + (Sin64_tbl[work->bob++] >> 8);
    actor->pos.y = y;
    actor->fixed.y = y << 16;
    work->bob &= 0x3F;
    Big_actor0C_r1_act_tbl[actor->step](actor);
    if (work->flags & 0x400) {
        D_8011AB38[work->mode](actor);
    }
    if (work->flags & 1) {
        switch (actor->step) {
        case 1:
            actor->step = 3;
            *(s16 *)((u8 *)actor + 0xA) = 0;
            break;
        case 3:
            actor->routine = 0;
            ((u8 *)actor)[3] = 1;
            *(s16 *)((u8 *)actor + 0xA) = 0;
            break;
        default:
            *(s16 *)((u8 *)actor + 0xA) = 0;
            break;
        }
        work->flags &= 0xFFFE;
    }
    if (work->delay) {
        work->delay--;
    }
    if (work->wait) {
        work->wait--;
    }
    if (work->flags & 0x200) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose(actor, actor->action, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
    } else {
        Obj_pose_unpack(actor);
    }
    Obj_model_build_yaw(actor);
    func_80051B68(actor, 1, 0, 0);
    func_80106E4C((u8 *)actor);
}

/* Releases the actor and its attached part. */
void Big_actor0C_r1_free(work)
    u8 *work;
{
    Big_actor_free((s32)work);
    Actor_free(*(s32 *)(work + 0x450));
}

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
/* Action that only sets animation 0, once. */
void Big_actor0C_r1_act4(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);
s32 Vec_facing_check(void *, s32, s32, void *, s32, s32);

void Big_actor0C_r1_act0(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0x380);
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 3;
        *(u16 *)(actor + 0x380) = (*(u16 *)(actor + 0x380) | 0x200) & 0xFBFF;
    case 1:
        if (*flags & 0xC) {
            if (Vec_facing_check(actor + 0x14, *(s16 *)(actor + 0x56), 0x100, player + 0x14, *(s16 *)(player + 0x56), 0x800) != 0) {
                *flags |= 1;
            }
        } else if (!(*flags & 0x3C)) {
            *flags |= 0x400;
        }
        break;
    }
    if ((*flags & 4) && *(s8 *)(actor + 0xA6) == 1) {
        Sound_call2(0x143, actor + 0x14);
    }
    if ((*flags & 8) && *(s8 *)(actor + 0xA6) == 2) {
        Sound_call2(0x146, actor + 0x14);
    }
}

#include "stage_point_8010552c.h"
extern s16 Player_heading;
u8 *Effect_alloc(void);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
void func_80106C90(u8 *actor);
// Runs the attack: picks the motion, spawns the effects, then checks for the player.
void Big_actor0C_r1_act2(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *work = actor + 0x380;
    u8 state = actor[0xA];
    u8 *effect;
    s32 part;
    u16 flags;

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        *(u16 *)(actor + 0x380) |= 0x600;
    case 1:
        flags = *(u16 *)work;
        if ((flags & 0xC) == 0xC) {
            actor[0xAC] = work[0xF] + 1;
            work[0xF] ^= 1;
        } else {
            actor[0xAC] = (flags & 4) ? 1 : 2;
        }
        actor[0xA]++;
        break;
    case 2:
        {
            s32 bits = *(s8 *)(actor + 0xA6) & 0xF0;

            part = bits >> 4;
            if (bits == 0) {
                break;
            }
        }
        {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 9;
                effect[2] = 0xF;
                effect[3] = 3;
                effect[0xC] = 0;
                *(u16 *)(effect + 0x1C) = ((Part_8010552C *)actor)->point[part].x;
                *(u16 *)(effect + 0x1E) = ((Part_8010552C *)actor)->point[part].y;
                *(u16 *)(effect + 0x20) = ((Part_8010552C *)actor)->point[part].z;
            }
            func_80106C90(actor);
            actor[0xA]++;
            Hit_sphere_add(player + 0x14, 0x60, 0, 0x8000, actor[1], (s32 *)(actor + 0x464), Big_actor_param_tbl[actor[2]][0xE] | 0x4000000, 0, 0x80);
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) < 0) {
            if (Vec_facing_check(actor + 0x14, *(s16 *)(actor + 0x56), 0x100, player + 0x14, Player_heading, 0x800) == 0) {
                *(u16 *)(actor + 0x380) |= 1;
            } else {
                actor[0xA] = 1;
                actor[0xAC] = 0;
            }
        }
        break;
    }
    if ((actor[0xA6] & 0xF) == 1) {
        Sound_call2(0x152, actor + 0x14);
    }
    if ((actor[0xA6] & 0xF) == 2) {
        Sound_call2(0x153, actor + 0x14);
    }
}

s32 Vec_distance_xz_sq(void *, void *);
void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Chases the player, speeding up while far and slowing while near. */
void Big_actor0C_r1_act1(u8 *actor) {
    u8 *part = actor + 0x380;
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 3;
        *(s16 *)(actor + 0x44) = 0x80;
        *(s16 *)(actor + 0x4C) = 0x20;
        *(s32 *)(actor + 0x3E4) = 0;
        *(u16 *)(actor + 0x380) |= 0x200;
    case 1:
        if (Vec_distance_xz_sq(actor + 0x14, player + 0x14) < 0x800000) {
            if (*(s16 *)(actor + 0x44) != 0) {
                *(s16 *)(actor + 0x44) -= 0x20;
            }
        } else {
            if (*(s16 *)(actor + 0x44) < 0x100) {
                *(s16 *)(actor + 0x44) += 0x10;
            }
        }
        *(u16 *)(actor + 0x56) =
            (*(u16 *)(actor + 0x56) +
             Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x40)) & 0xFFF;
        Obj_move_by_heading((NpcActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(u32 *)(part + 0x64) >= 0x5AB) {
            *(u16 *)part = (*(u16 *)part | 1) & 0xFBFF;
        }
        break;
    }
    *(u32 *)(part + 0x64) += 1;
}

typedef struct { s16 x, y, z, turn; } Point_801058E4;
typedef struct {
    u8 pad0[0xA];
    u8 phase, group;
    u8 padC[8];
    Point_801058E4 pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 heading;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0xFB - 0xAD];
    struct { s8 shown; u8 pad[3]; } parts[9];
} Actor_801058E4;
typedef struct {
    u16 flags, random;
    s16 index, bumps;
    u8 pad8[0x64 - 8];
    s32 age;
    u8 pad68[0xD4 - 0x68];
    Point_801058E4 *target;
    u8 padD8[2];
    s16 baseY;
    u8 padDC[4];
    u16 *script;
} Work_801058E4;

/* Leaves the arena: jumps to its start, follows the route of this area, then sinks and sheds its parts group by group. */
void Big_actor0C_r1_act3(u8 *arg) {
    extern Point_801058E4 D_8011AB24[][4];
    extern Point_801058E4 D_8011AB5C;
    extern u16 D_8011ABA4[][4];
    extern u8 D_8011ABA6[][8];
    void func_80106F6C(u8 *work);
    Actor_801058E4 *actor = (Actor_801058E4 *)arg;
    Work_801058E4 *work = (Work_801058E4 *)((u8 *)actor + 0x380);
    u8 *player = (u8 *)&Player_work;
    u8 phase = actor->phase;
    s32 i; /* also the distance along x */
    u32 dx, dz;

    switch (phase) {
    case 0:
        actor->phase = phase + 1;
        actor->action = 3;
        actor->speed = 0x180;
        actor->accel = 0x40;
        work->index = 0;
        work->bumps = 0;
        work->baseY = 0x45F;
        work->flags |= 0x200;
        work->script++;
        work->flags &= 0xFBFF;
        actor->pos.x = D_8011AB5C.x;
        actor->pos.y = D_8011AB5C.y;
        actor->pos.z = D_8011AB5C.z;
        actor->fixedX = D_8011AB5C.x << 16;
        actor->fixedY = D_8011AB5C.y << 16;
        actor->fixedZ = D_8011AB5C.z << 16;
        actor->heading = D_8011AB5C.turn;
        actor->parts[0].shown = -1;
        actor->parts[1].shown = -1;
        actor->parts[3].shown = -1;
        actor->parts[4].shown = -1;
        actor->parts[5].shown = -1;
        actor->parts[6].shown = -1;
        actor->parts[7].shown = -1;
        actor->parts[8].shown = -1;
    case 1:
        work->target = &D_8011AB24[Game_area_no][work->index];
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->pos, work->target, actor->heading, 0x40)) & 0xFFF;
        if (Vec_distance_xz_sq(&actor->pos, player + 0x14) < 0x800000) {
            if (actor->speed != 0) {
                actor->speed -= 0x40;
            }
        } else {
            if (actor->speed < 0x300) {
                actor->speed += 0x20;
            }
        }
        Obj_move_by_heading((NpcActor *)actor, actor->speed, 0, 0);
        i = actor->pos.x - (work->target->x - 0x200);
        dz = actor->pos.z - (work->target->z - 0x200);
        if ((u32)i < 0x400 && dz < 0x400) {
            work->index++;
            if (work->target[1].turn < 0) {
                work->target++;
                actor->group = 0;
                actor->phase++;
                work->index = D_8011ABA4[0][0];
            }
        } else if (work->index == 2) {
            if (work->bumps == 0) {
                func_80106C90((u8 *)actor);
            }
            work->bumps = (work->bumps + 1) & 0x3F;
            work->flags |= 0x400;
        }
        break;
    case 2:
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->pos, work->target, actor->heading, 0x40)) & 0xFFF;
        if (Vec_distance_xz_sq(&actor->pos, work->target) < 0x20000) {
            if (actor->speed != 0) {
                actor->speed -= 0x40;
            }
        } else {
            if (actor->speed < 0x300) {
                actor->speed += 0x20;
            }
        }
        if (actor->speed != 0) {
            Obj_move_by_heading((NpcActor *)actor, actor->speed, 0, 0);
        }
        if (actor->group != 4) {
            work->baseY -= 0x20;
            if ((*(u16 *)0x1F800002 & 0xF) < 8u) {
                func_80106F6C((u8 *)actor);
            }
        }
        if (actor->group != 4) {
            if (--work->index == 0) {
                for (i = 0; D_8011ABA6[actor->group][i] != 0xFF; i++) {
                    actor->parts[D_8011ABA6[actor->group][i]].shown = 0;
                }
                actor->group++;
                if (actor->group < 4) {
                    work->index = D_8011ABA4[actor->group][0];
                }
            }
        }
        if (actor->speed == 0 && actor->group == 4) {
            actor->phase++;
            work->flags |= 1;
            work->script++;
        }
        break;
    }
    work->age++;
}

/* Clears the current channel's timers and moves it to its next state. */
void func_80105DC8(u8 *actor) {
    u8 *channel = actor + actor[0x38E] * 8;

    channel += 0x424;
    *(s16 *)(channel + 4) = 0;
    *(s16 *)(channel + 6) = 0;
    channel[0]++;
}

#include "stage_w6_gun.h"
extern u8 D_8011ABC4[];
extern s16 D_8011ABCC;
extern s16 D_8011ABCE;
extern s16 D_8011ABD0;
s32 Vec_distance_xz(void *, void *);
void Vec_move_by_heading(u8 *, u8 *, s32, s32, s32, s32);
u8 *Shot_alloc(void);
s32 rand(void);

/* Sweeps one gun and fires at the player when the aim lines up. */
void func_80105DF4(u8 *actor) {
    u8 *state = actor + 0x380;
    W6Gun105DF4 *gun = (W6Gun105DF4 *)(state + (state[0xE] * 8 + 0xA4));
    u8 *player = (u8 *)&Player_work;
    u8 *shot;
    s32 aim;
    s32 heading;

    switch (gun->step) {
    case 0:
        gun->step++;
        gun->sweep = (s8)D_8011ABC4[*(u16 *)(actor + 0x382) & 7];
        gun->wait = 0;
        gun->delay = (rand() & 0x1F) + 0x10;
    case 1:
        if (gun->wait != 0) {
            gun->wait--;
        }
        if (gun->delay == 0) {
            if (((gun->angle + gun->sweep + 0x190) & 0xFFF) < 0x320) {
                gun->angle = (gun->angle + gun->sweep) & 0xFFF;
                aim = ((s32 (*)(u8 *, u8 *, s32, s32))Vec_turn_step)(actor + 0x180 + (8 - state[0xE]) * 8, player + 0x14,
                                    (*(s16 *)(actor + 0x56) + gun->angle + 0x800) & 0xFFF, 0x800);
                if (gun->wait == 0 && (u16)(aim + 0x9F) < 0x7F) {
                    shot = Shot_alloc();
                    if (shot != NULL) {
                        gun->wait = 0x14;
                        shot[0] = 3;
                        shot[2] = 6;
                        shot[3] = 0x80;
                        *(W6Muzzle105DF4 *)(shot + 0x14) = *(W6Muzzle105DF4 *)(actor + 0x180 + (8 - state[0xE]) * 8);
                        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                        heading = (*(u16 *)(actor + 0x56) + *(u16 *)&gun->angle + 0x800) & 0xFFF;
                        *(s16 *)(shot + 0x64) = heading;
                        Vec_move_by_heading(shot + 0x14, shot + 0x1C, heading, D_8011ABCC << 4, D_8011ABCE << 4, D_8011ABD0 << 4);
                        *(s32 *)(shot + 0x9C) = Vec_distance_xz(player + 0x14, actor + 0x14) / 24;
                        *(s32 *)(shot + 0xA0) = (*(s16 *)(player + 0x16) - *(s16 *)(actor + 0x16) >= 0
                                                     ? *(s16 *)(player + 0x16) - *(s16 *)(actor + 0x16)
                                                     : *(s16 *)(actor + 0x16) - *(s16 *)(player + 0x16)) / 20;
                        Sound_call2(0x145, shot + 0x14);
                    }
                }
            } else {
                gun->step = 0;
            }
        } else {
            gun->delay--;
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801060E0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x438) = 0;
    M2C_FIELD(arg0, s16 *, 0x43A) = 0;
    M2C_FIELD(arg0, u8 *, 0x434) = (u8) (M2C_FIELD(arg0, u8 *, 0x434) + 1);
}

s32 func_80106B08(u8 *actor, s32 side);

/* Runs the volley: fires from alternating sides until the shots run out. */
void func_801060F8(u8 *actor)
{
    u8 *work = actor + 0x380;
    u8 *volley = actor + 0x434;

    switch (volley[1]) {
    case 0:
        volley[1]++;
        volley[2] = 0;
    case 1:
        if (*(u16 *)(work + 0xC) == 0) {
            volley[1]++;
            volley[3] = **(u8 **)(work + 0xE0) + 1;
            *(u16 *)(volley + 4) = (*(u8 **)(work + 0xE0))[1];
            *(u16 *)(volley + 6) = (*(u8 **)(work + 0xE0))[1];
        }
        break;
    case 2:
        if (--*(s16 *)(volley + 4) < 0) {
            if (--volley[3] == 0) {
                volley[1] = 1;
                *(s16 *)(work + 0xC) = 0x78;
            } else {
                func_80106B08(actor, volley[3] & 1);
            }
            *(u16 *)(volley + 4) = *(u16 *)(volley + 6);
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106228(void *arg0) {
    u8 *temp_v1;

    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s16 *, 0x440) = 0;
    M2C_FIELD(arg0, s16 *, 0x442) = 0;
    M2C_FIELD(arg0, u8 *, 0x43C) = (u8) (M2C_FIELD(arg0, u8 *, 0x43C) + 1);
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 **, 0x450);
    M2C_FIELD(arg0, u16 *, 0x380) = (u16) (M2C_FIELD(arg0, u16 *, 0x380) & 0xBFFF);
    *temp_v1 |= 2;
    M2C_FIELD(arg0, s16 *, 0x45E) = 0;
}

/* Fires at the player when in range, tracks the shot and waits. */
#include "stage_shot_80106278.h"
extern s16 D_8011ABD4;
extern s16 D_8011ABD6;
extern s16 D_8011ABD8;

void func_80106278(u8 *actor) {
    u8 *work = actor + 0x380;
    u8 *player = (u8 *)&Player_work;
    u8 *state = actor + 0x43C;
    u8 *shot;
    u16 value;

    switch (actor[0x43D]) {
    case 0:
        actor[0x43D]++;
        actor[0x43E] = 0;
    case 1:
        if (Vec_facing_check((void *)(*(s32 *)(work + 0xD0) + 0x14), (*(s16 *)(actor + 0x56) + 0x800) & 0xFFF, 0x400,
                          player + 0x14, *(s16 *)(player + 0x56), 0x800) != 0) {
            *(u8 **)(work + 0x60) = Shot_alloc();
            if (*(u8 **)(work + 0x60) != NULL) {
                shot = *(u8 **)(work + 0x60);
                shot[0] = 1;
                shot[2] = 2;
                shot[4] = 0;
                shot[3] = 0;
                shot[0xD] = 1;
                *(Short80106278 *)(shot + 0x14) = *(Short80106278 *)(actor + 0x14);
                *(Long80106278 *)(shot + 0x1C) = *(Long80106278 *)(actor + 0x1C);
                Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(s16 *)(actor + 0x56), D_8011ABD4 << 4, D_8011ABD6 << 4,
                              D_8011ABD8 << 4);
                *(u16 *)work |= 0x800;
                state[1]++;
            }
        }
        break;
    case 2:
        shot = *(u8 **)(actor + 0x3E0);
        if (*(u16 *)(actor + 0x380) & 0x800) {
            if (*(s8 *)(shot + 0xC) != 0) {
                actor[0x43D]++;
                *(s8 *)(shot + 0xC) += -0x80;
                value = Big_actor_param_tbl[actor[2]][0xD];
                *(u16 *)(actor + 0x380) &= 0xF7FF;
                *(u16 *)(actor + 0x442) = value;
            }
            *(Short80106278 *)(shot + 0x14) = *(Short80106278 *)(actor + 0x14);
            *(Long80106278 *)(shot + 0x1C) = *(Long80106278 *)(actor + 0x1C);
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(s16 *)(actor + 0x56), D_8011ABD4 << 4, D_8011ABD6 << 4,
                          D_8011ABD8 << 4);
        } else {
            actor[0x43D]++;
            *(u16 *)(actor + 0x442) = Big_actor_param_tbl[actor[2]][0xD];
        }
        break;
    case 3:
        if (--*(s16 *)(actor + 0x442) < 0) {
            actor[0x43D] = 0;
            actor[0x43E] = 0;
            *(s16 *)(actor + 0x45E) = 0;
        }
        break;
    }
}

typedef struct {
    u8 pad00[8];
    s32 hit;        /* 0x08, damage in the low 24 bits, kind of hit above */
    u8 pad0C[4];
    s16 life;       /* 0x10 */
    u8 pad12[2];
} HitZone_80106550;

typedef struct {
    u8 pad00[6];
    u16 color;      /* 0x06 */
} Part_80106550;

typedef struct {
    u8 pad00[0x15E];
    u16 color;      /* 0x15E */
} Holder_80106550;

typedef struct {
    u8 pad00[2];
    u8 kind;        /* 0x02 */
    u8 pad03[0x11];
    s16 pos[4];     /* 0x14 */
    u8 pad1C[0x52];
    s16 life;       /* 0x6E */
    u8 pad70[0xEE];
    u16 color;      /* 0x15E */
    u8 pad160[0x20];
    Part_80106550 parts[8]; /* 0x180 */
} Actor_80106550;

typedef struct {
    u16 flags;      /* 0x00 */
    u8 pad02[8];
    s16 damage;     /* 0x0A, damage added up since the last heavy hit */
    u8 pad0C[4];
    HitZone_80106550 zoneB; /* 0x10 */
    HitZone_80106550 zoneC; /* 0x24 */
    u8 pad38[0x28];
    void *effect;   /* 0x60 */
    u8 pad64[4];
    HitZone_80106550 zoneD; /* 0x68 */
    HitZone_80106550 zoneE; /* 0x7C */
    HitZone_80106550 zoneA; /* 0x90 */
    u8 padA4[0x2C];
    Holder_80106550 *body;  /* 0xD0 */
    u8 padD4[0xA];
    u16 timer;      /* 0xDE */
} Work_80106550;

#define START_80106550(actor) ((Work_80106550 *)((u8 *)(actor) + 0x380))

/* Takes the hits on the actor's five hit zones: lowers each zone's life, breaks a part
 * whose life is gone, plays the hit sound and flashes the part. */
s32 func_80106550(void *arg) {
    extern void (*D_8011AB1C[])();
    extern u8 D_8011ABDC[];
    M2C_UNK Sound_call2();
    Actor_80106550 *actor = arg;
    Work_80106550 *work;
    HitZone_80106550 *zones[5] = {
        &START_80106550(actor)->zoneA, &START_80106550(actor)->zoneB, &START_80106550(actor)->zoneC, &START_80106550(actor)->zoneD, &START_80106550(actor)->zoneE,
    };
    HitZone_80106550 *zone;
    s32 damage;
    s32 i;

    work = START_80106550(actor);
    for (i = 0; i < 5; i++) {
        zone = zones[i];
        if (zone->life > 0) {
            damage = zone->hit & 0xFFFFFF;
            if (damage != 0) {
                if (zone->hit & 0x38000000) {
                    zone->life -= damage;
                    if (zone->life <= 0) {
                        zone->life = 0;
                        damage = Big_actor_param_tbl[actor->kind][9];
                        work->flags &= ~(2 << i);
                        D_8011AB1C[i](actor);
                        work->timer = Big_actor_param_tbl[actor->kind][0xC];
                    }
                    if (work->flags & 0x800) {
                        work->timer++;
                        if (work->timer >= Big_actor_param_tbl[actor->kind][0xC]) {
                            work->timer = 0;
                            Shot_free(work->effect);
                            work->flags &= 0xF7FF;
                        }
                    }
                    if (work->flags & 0x80) {
                        work->damage += damage;
                        if ((zone->hit & 0x20000000) || work->damage >= Big_actor_param_tbl[actor->kind][9]) {
                            Sound_call2(0xA2, actor->pos);
                            work->damage = 0;
                        } else {
                            Sound_call2(0xA0, actor->pos);
                        }
                    } else {
                        Sound_call2(0xA0, actor->pos);
                    }
                    if (i != 0) {
                        if (!(work->flags & 0x3C)) {
                            work->flags |= 0x1000;
                        }
                        actor->parts[D_8011ABDC[i]].color = 0x7FFF;
                        if (i < 3) {
                            actor->parts[D_8011ABDC[i] - 1].color = 0x7FFF;
                        }
                    } else {
                        work->body->color = 0x7FFF;
                        actor->color = 0x7FFF;
                        actor->life = work->zoneA.life;
                    }
                } else {
                    Sound_call2(0xA3, actor->pos);
                }
            }
        }
    }
    return 1;
}
#undef START_80106550

u8 *Effect_alloc(void);

/* Spawns an effect at the actor's anchor and advances the step. */
void func_80106838(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        effect[0xC] = 1;
        effect[0xD] = 2;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x1A0);
    }
    *(s8 *)(actor + 0x107) = -1;
    *(s8 *)(actor + 0x10B) = -1;
    actor[0xD]++;
}

/* Spawns an effect at the actor's anchor and advances the step. */
void func_801068C8(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        effect[0xC] = 1;
        effect[0xD] = 2;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x1b0);
    }
    *(s8 *)(actor + 0x10f) = -1;
    *(s8 *)(actor + 0x113) = -1;
    actor[0xD]++;
}

/* Spawns an effect at the actor's hand and advances the step. */
void func_80106958(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        effect[0xC] = 1;
        effect[0xD] = 2;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x1C0);
    }
    *(s8 *)(actor + 0x11B) = -1;
    actor[0xD]++;
}

/* Spawns an effect at the actor's hand and advances the step. */
void func_801069E4(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        effect[0xC] = 1;
        effect[0xD] = 2;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x1b8);
    }
    *(s8 *)(actor + 0x117) = -1;
    actor[0xD]++;
}

/* Spawns an effect on the linked part and stops hiding it. */
void func_80106A70(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        effect[0xC] = 1;
        effect[0xD] = 2;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(*(u8 **)(actor + 0x450) + 0x14);
    }
    (*(u8 **)(actor + 0x450))[0] &= 0xFD;
}

extern u8 D_800B5558[];
extern s16 D_8011ABE4;
extern s16 D_8011ABE6;
extern s16 D_8011ABE8;
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
typedef struct { s16 x, y, z, pad; } Vec_80106B08;

/* Fires a projectile from the actor's muzzle, mirrored on request. */
s32 func_80106B08(u8 *actor, s32 side) {
    u8 *shot = Shot_alloc();
    u8 *state = actor + 0x380;
    u8 *matrix;

    if (shot != 0) {
        shot[0] = 1;
        shot[3] = 4;
        shot[2] = 0;
        *(u8 **)(shot + 0xB8) = D_800B5558;
        *(Vec_80106B08 *)(shot + 0x14) = *(Vec_80106B08 *)(actor + 0x190);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        if (side != 0) {
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(s16 *)(actor + 0x56), D_8011ABE4 << 4, D_8011ABE6 << 4, D_8011ABE8 << 4);
        } else {
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(s16 *)(actor + 0x56), D_8011ABE4 << 4, D_8011ABE6 << 4, -D_8011ABE8 << 4);
        }
        matrix = shot + 0x8C;
        *(s32 *)(state + 0x48) = 0;
        *(s32 *)(state + 0x4C) = 0;
        *(s16 *)(state + 0x48) = 0xC00;
        *(s16 *)(state + 0x4A) = *(u16 *)(actor + 0x56);
        *(s16 *)(state + 0x4C) = 0;
        RotMatrixYXZ(state + 0x48, matrix);
        *(s32 *)(state + 0x50) = 0x200;
        *(s32 *)(state + 0x54) = 0x200;
        *(s32 *)(state + 0x58) = 0x200;
        *(s32 *)(state + 0x5C) = 0;
        ScaleMatrix(matrix, (s32 *)(state + 0x50));
        Sound_call2(0x144, actor + 0x14);
        return 1;
    }
    return 0;
}

#include "stage_w11_vec106c.h"
extern u8 Player_pos_fixed[];
extern int rand(void);
s32 Vec_heading(ActorVector *, ActorVector *);
void func_80115068(s32 kind, s32 type, s32 count, u16 *pos);
void Swing_Camera2(s32, s32, s32, u8 *);

/* Launches two pieces from the player's position and shakes the camera. */
void func_80106C90(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *effect;
    s32 speed;
    s32 angle;

    *(ActorVector *)(actor + 0x3C8) = *(ActorVector *)(player + 0x14);
    *(Vec32_80106C90 *)(actor + 0x3D0) = *(Vec32_80106C90 *)Player_pos_fixed;
    speed = ((rand() & 3) << 7) + 0x100;
    angle = Vec_heading((ActorVector *)(player + 0x14), (ActorVector *)(actor + 0x14));
    Vec_move_by_heading(actor + 0x3C8, actor + 0x3D0, (angle + ((rand() & 3) << 5)) & 0xFFF, speed << 4, 0, 0);
    effect = Effect_alloc();
    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x10;
        effect[3] = 0;
        effect[0xC] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x3C8);
        *(s16 *)(effect + 0x3A) = -1;
    }
    effect = Effect_alloc();
    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x10;
        effect[3] = 1;
        effect[0xC] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x3C8);
        *(s16 *)(effect + 0x3A) = -1;
    }
    Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
    func_80115068(1, 0, 8, (u16 *)(actor + 0x3C8));
}

#include "stage_pos_106e4c.h"

/* Fire a shot from the muzzle when the timer has run out. */
void func_80106E4C(u8 *actor) {
    u8 *work = actor + 0x380;
    u8 *effect;

    if (*(s16 *)(actor + 0x45C) == 0) {
        effect = Effect_alloc();
        if (effect != NULL) {
            *(Pos106E4C *)(actor + 0x3C8) = *(Pos106E4C *)(actor + 0x14);
            *(Long106E4C *)(actor + 0x3D0) = *(Long106E4C *)(actor + 0x1C);
            Vec_move_by_heading(actor + 0x3C8, actor + 0x3D0, *(s16 *)(actor + 0x56), 0x1000, 0, 0);
            effect[0] = 5;
            effect[2] = 0x10;
            effect[3] = 1;
            if (*(s16 *)(actor + 0x45A) != -1) {
                effect[0xC] = 1;
            } else {
                effect[0xC] = 2;
            }
            *(Pos106E4C *)(effect + 0x38) = *(Pos106E4C *)(actor + 0x14);
            *(s16 *)(effect + 0x3A) = -1;
        }
    }
    *(u16 *)(work + 0xDC) = (*(u16 *)(work + 0xDC) + 1) & 0xF;
}

/* Leaves two marks at the actor's position and throws debris. */
void func_80106F6C(u8 *work) {
    typedef struct { s16 x, y, z, pad; } SVec80106F6C;
    typedef struct { s32 x, y, z, pad; } Vec80106F6C;
    u8 *effect;
    u8 *pos;

    *(SVec80106F6C *)(work + 0x3C8) = *(SVec80106F6C *)(work + 0x14);
    *(Vec80106F6C *)(work + 0x3D0) = *(Vec80106F6C *)(work + 0x1C);
    pos = work + 0x3C8;
    Vec_move_by_heading(pos, work + 0x3D0, *(s16 *)(work + 0x56), 0x1000, 0, 0);
    effect = Effect_alloc();
    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x10;
        effect[3] = 0;
        effect[0xC] = 0;
        *(SVec80106F6C *)(effect + 0x38) = *(SVec80106F6C *)(work + 0x3C8);
        *(s16 *)(effect + 0x3A) = -1;
    }
    effect = Effect_alloc();
    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x10;
        effect[3] = 1;
        effect[0xC] = 0;
        *(SVec80106F6C *)(effect + 0x38) = *(SVec80106F6C *)(work + 0x3C8);
        *(s16 *)(effect + 0x3A) = -1;
    }
    func_80115068(1, 0, 8, (u16 *)pos);
}

void Big_actor0C_r1_free();

/* Has no code of its own: only calls Big_actor0C_r1_free. */
void func_801070B0(void) {
    Big_actor0C_r1_free();
}

extern void (*D_8011ABEC[])();

void Big_actor0C_r2_main(u8 *actor) {
    D_8011ABEC[actor[9]](actor, actor + 0x380);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107130(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, (s32) (arg0 + 3));
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071A0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 2);
        M2C_FIELD(arg0, u16 *, 0x16) = (u16) (M2C_FIELD(arg0, u16 *, 0x16) - 1);
    }
}

extern u8 D_8011ABFC[];
void *func_80109CB0();
// Clears the slot bytes, moves to the next step and spawns its helper.
void func_801071D0(u8 *actor, s32 *out) {
    u8 *table[4];
    u32 i;
    s32 helper;

    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    Obj_anim_set(actor, 0, 0);
    for (i = 3; i < 9; i++) {
        ((s8 *)actor)[i * 4 + 0xFB] = -1;
    }
    actor[9] = 3;
    actor[0xA] = 0;
    actor[0xD]++;
    table[0] = D_8011ABFC;
    helper = func_80109CB0(actor, 3, table[0]);
    *out = helper;
    *(u8 *)(helper + 0xC) = 7;
}

/* Does nothing. */
void func_80107298(EVE_WORK *work) {
}

/* Entry: runs the mode routine. */
void Npc_main(u8 *obj) {
    Npc_mode_tbl[obj[0x8]](obj);
}

extern u8 D_8011B164[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a townsperson: model, scale by kind, home point and facing, and how near
 * the player must be for it to run (more when options bit 4 is set). The low three
 * bits of the options pick its first action. Runs one frame at once. */
void Npc_init(SpawnActor *actor) {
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
    actor->table = D_8011B164;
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
    Npc_play((UpdateActor *)actor);
}

extern ActorParams D_8011AC14[];
s32 func_80109C08(struct ACTOR_WORK *, s16, s32);
void func_80109A60(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_8011AC14[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80109C08((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80109A60(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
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
 * These bodies recur across the whole game -- Npc_free alone has 144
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
s16  Angle_turn_step(s16, s16, s16);
s32  MojiTaskKill();

/* Trap mode 2: frees the actor. */
void Npc_free(void) {
    ((void (*)())Actor_free)();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act0(u8 *work) {
    D_8011B1A0[work[0xa]](work);
}

extern u8 D_8011B1B0[][16];

s32 func_80109B68(u8 kind);
s32 rand(void);

/* Standing, step 0: plays the idle animation and picks a random wait from the row
 * that the placement byte at 0xE selects. */
void func_801076B4(StageNpc *npc) {
    u8 *waits = D_8011B1B0[npc->param0 & 3];

    npc->action = func_80109B68(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80109AC8(u8 kind);

/* Standing, step 1: when the wait ends, plays a gesture animation. Kind 0x49 then
 * waits 120 frames in the next step and every other kind 1. */
void func_80107724(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80109AC8(npc->kind);
        npc->step++;
    }
}

/* Standing, step 2: waits for the timer and the end of the animation. Kind 0x49 plays
 * animation 9 and goes to step 3; other kinds start again at step 0. */
void func_80107798(void *actor) {
    s16 timer;
    s16 left;

    timer = M2C_FIELD(actor, s16 *, 0x350);
    if (((timer == 0) || (left = timer - 1, M2C_FIELD(actor, s16 *, 0x350) = left, ((left << 0x10) == 0))) && (M2C_FIELD(actor, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(actor, u8 *, 2) == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(actor, u8 *, 0xA) = 0U;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void func_80107800(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act1(u8 *work) {
    D_8011B1F0[work[0xa]](work);
}

s32 func_80109BB8(void *, s32);

/* Patrol, step 0: the path is a straight line of (byte 0xE) * 8 frames of walking.
 * Sets the walking speed and the frames left to the far end. */
void func_80107858(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80109BB8(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8011B21C[], D_8011B25C[], D_8011B27C[];
s32 func_80109B78(u8 kind);

/* Patrol, step 1: picks at random to walk on, stand, or turn back (not when at the
 * start of the line) and how long. Options bits 4 and 5 choose the row of choices. */
void func_801078B0(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = D_8011B25C;
    u8 *choices = D_8011B21C + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80109B78(actor->kind);
        actor->speed = func_80109BB8(actor, 1);
        break;
    case 1:
        waits += 0x10;
        actor->action = func_80109B68(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80109B78(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            waits = D_8011B27C;
        }
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Townsperson patrol, walking: one frame forward. At the end of the line it
   takes a facing from the placement byte and goes to step 5; when the walk
   time is up it picks again (step 1); with the player just ahead it stands
   and goes to step 9. */
void func_80107A14(NpcActor *actor) {
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--actor->state.patrol.lane == 0) {
        if (actor->state.patrol.returning != 0) {
            actor->targetAngle = (actor->padE[1] & 0xF) << 8;
        } else {
            actor->targetAngle = ((u8) actor->padE[1] >> 4) << 8;
        }
        actor->phase = 5;
    } else if (--actor->state.patrol.timer == 0) {
        actor->phase = 1;
    } else if (func_80109C08((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80109B68(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_80107AF8(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Patrol, step 4: turns round on the spot, then walks the other way. The frames left
 * become the frames already walked. */
void func_80107B20(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = 1;
        actor->x35C = 1 - actor->x35C;
        actor->x35E = actor->x366 - actor->x35E;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

s16 Angle_turn_step(s16 target, s16 current, s16 step);

/* Patrol, step 5: turns at the end of the line, then stands for 20 frames. */
void func_80107B9C(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80109B68(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* Patrol, step 6: after the wait, plays a gesture animation for 70 frames. */
void func_80107C18(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80109AC8(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Patrol, step 7: when the 70 frames end, sets the facing to go back along the line.
 * Kind 0x49 first plays animation 9 (step 10); other kinds turn at once (step 8). */
void func_80107C7C(void *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = actor + 0x348;
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        kind = M2C_FIELD(actor, u8 *, 2);
        if (kind != 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = func_80109B68(kind);
        }
    }
    timer = M2C_FIELD(state, u16 *, 8) - 1;
    M2C_FIELD(state, u16 *, 8) = timer;
    if ((timer << 0x10) == 0) {
        kind_now = M2C_FIELD(actor, u8 *, 2);
        if (kind_now == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(actor, s8 *, 0xAC) = func_80109B78(kind_now);
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(state, s16 *, 0x14) != 0) {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) M2C_FIELD(state, u16 *, 0xA);
        } else {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) ((M2C_FIELD(state, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(state, u16 *, 0x16) = (u16) M2C_FIELD(state, u16 *, 0x1E);
    }
}

/* Patrol, step 8: turns to the new direction. After a walk back it is also put at its
 * home point and facing again, so that errors do not build up. */
void func_80107D64(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    actor->angle = (actor->angle + turn) & 0xFFF;
    if (turn == 0) {
        actor->xA = 1;
        if (actor->x35C != 0) {
            actor->pos = actor->homePos;
            actor->posFxX = actor->pos.x << 16;
            actor->posFxY = actor->pos.y << 16;
            actor->posFxZ = actor->pos.z << 16;
            actor->angle = actor->homeAngle;
        }
        actor->x35C = 1 - actor->x35C;
    }
}

/* Townsperson patrol, blocked by the player: when the wait ends and the
   player is still just ahead, either waits 60 frames more (within 5 frames of
   the start of the line) or turns back (step 4). With the way clear it picks
   again (step 1). */
void func_80107E20(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_80109C08(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(actor, s8 *, 0xAC) = func_80109B78(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, s8 *, 0xA) = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void func_80107EC4(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80109B78(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act2(u8 *work) {
    D_8011B28C[work[0xa]](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void func_80107F44(WORK *actor) {
    actor->x35C = 0;
    actor->x35E = 0;
    actor->x362 = 0;
    actor->x46 = 0;
    actor->x48 = 0;
    actor->x366 = actor->xE * 8;
    actor->x360 = actor->x366;
    actor->xA++;
}

extern u8 D_8011B2A8[], D_8011B2B8[];

/* Circuit, step 1: picks at random to go on (straight or round the bend), stand, or
 * turn back the other way, and how long. Options bit 3 makes it run. */
void func_80107F78(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = D_8011B2B8;

    switch (D_8011B2A8[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80109BB8(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80109BB8(actor, 1);
            actor->action = func_80109B78(actor->kind);
        }
        waits = D_8011B2B8;
        break;
    case 1:
        actor->action = func_80109B68(actor->kind);
        waits += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80109B78(actor->kind);
        waits += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = waits[rand() & 0xF];
}

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Circuit, step 2: walks a straight side, then goes on to the half turn. At the home end
 * of the first side (its start, or its last frame the other way round) the position and
 * facing are set back to the home point. With the player in the way it stops for 60 frames. */
void func_801080E4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_80109C08((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80109B68(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void func_801082B8(u8 *actor) {
    u8 *state = actor + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x64), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s8 *, 0xF));
    if ((M2C_FIELD(actor, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(actor, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(state, s16 *, 0x14) = 1 - M2C_FIELD(state, u16 *, 0x14);
        M2C_FIELD(state, s16 *, 0x18) = M2C_FIELD(state, u16 *, 0x1E);
        M2C_FIELD(state, s16 *, 0x16) = 1 - M2C_FIELD(state, u16 *, 0x16);
        actor[0xA] = 1;
    } else if (--M2C_FIELD(state, s16 *, 8) != 0) {
        if ((u8)func_80109C08((void *)actor, 0x40, 0x64)) {
            actor[0xAC] = func_80109B68(actor[2]);
            M2C_FIELD(state, s16 *, 8) = 0x3C;
            actor[0xA] = 6;
            return;
        }
    } else {
        actor[0xA] = 1;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_801083E8(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Circuit, step 5: turns round on the spot to go round the course the other way, at the
 * rate in the word at 0x350. */
void func_80108410(WORK *actor) {
    s16 turn = Angle_turn_step(actor->x364, actor->angle, actor->x350);

    if (turn == 0) {
        if (actor->x35E != 0) {
            actor->x35C = 1 - actor->x35C;
        }
        actor->xA = 1;
        actor->x362 = 1 - actor->x362;
        actor->x360 = actor->x366 - actor->x360 + 1;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Townsperson circuit, blocked by the player: when the wait ends and the
   player is still just ahead it turns to go round the other way (step 5),
   writing 0x64 to the timer word that the turn uses as its rate. With the way
   clear it picks again (step 1). */
void func_801084B8(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_80109C08(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = func_80109B78(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            M2C_FIELD(actor, s8 *, 0xA) = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act3(u8 *work) {
    D_8011B2E8[work[0xa]](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void func_80108580(StageNpc *npc) {
    npc->speedX = func_80109BB8(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8011B304[], D_8011B314[], D_8011B324[], D_8011B334[], D_8011B344[];

/* Wander, step 1: picks at random to walk or run, stand, or turn to a random angle, and
 * how long. Kind 0x2A can also run in a circle, when it is near its home point. */
void func_801085DC(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *waits;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8011B314;
        runChances = D_8011B334;
        waits = D_8011B344;
    } else {
        choices = D_8011B304;
        runChances = D_8011B324;
        waits = D_8011B344;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80109BB8(actor, 2);
        } else {
            actor->action = func_80109B78(actor->kind);
            actor->speed = func_80109BB8(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80109B68(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80109BB8(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80109B78(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Wander, step 2: walks or runs forward and turns off the edges of its area. With the
 * player in the way it picks again; kind 0x2A turns round instead. */
void func_80108804(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80109C08((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_801089A4(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Wandering townsperson, running in a circle: moves forward while turning
   0x80 a frame, until the time is up (step 1). With the player just ahead it
   goes to step 6, the half turn; it first stores the step and animation, but
   no step of the wander action reads them back. */
void func_801089CC(struct ACTOR_WORK *actor) {
    u16 time_left;
    u8 step;

    if (func_80109C08(actor, 0x40, 0x64) & 0xFF) {
        step = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) step;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = func_80109B68(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading((NpcActor *) actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void func_80108A74(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = actor->x366;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void func_80108AD8(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80109B78(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act4(u8 *actor) {
    D_8011B354[actor[0x34b]](actor);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void func_80108B64(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80109B68(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void func_80108C50(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80109AC8(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = func_80109B68(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void func_80108D24(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = func_80109B68(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u8 *, 0x34B) = 3U;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, s8 *, 0xAC) = func_80109B68(M2C_FIELD(actor, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the interrupted animation and step are ones where the actor was already
 * turning (animation 1 at step 4, 5 or 8; animation 3 at step 4 or 5). */
u8 func_80108DC8(NpcActor *arg) {
    Actor_801096AC *actor = (void *)arg;

    switch (actor->savedAction) {
    case 1:
        switch (actor->phase) {
        case 4:
        case 5:
        case 8:
            return 1;
        }
        break;
    case 3:
        switch (actor->phase) {
        case 4:
        case 5:
            return 1;
        }
        break;
    }
    return 0;
}

u8 func_80108DC8(NpcActor *actor);

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void func_80108E4C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80108DC8(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act5(u8 *actor) {
    D_8011B364[actor[0x34b]](actor);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void func_80108F4C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80109B68(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void func_80109038(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80109AC8(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = func_80109B68(actor[2]);
    }
}

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void func_8010910C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80108DC8(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act6(u8 *actor) {
    D_8011B370[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void func_8010920C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80109C08((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80109B68(actor->kind);
        state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 Talk_work[];

/* Talk from the side, step 4: when the message has ended, plays animation 5 or 6, to
 * match the side chosen at the start. */
void func_80109360(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (Talk_work[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* Talk from the side, step 5: when that animation ends, resumes the old animation and
 * the action in the options. */
void func_801093B0(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80109B68(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act7(u8 *actor) {
    D_8011B388[actor[0x34b]](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Talk with a camera shot, first step: puts the player in action 0x10, aims the camera at
 * the speaker and works out the turn rate toward the player. */
void func_80109450(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    Camera_shot_start(&target, 0x100, Vec_heading(&pos, &player->pos), Camera_pitch + 0x6C);
    actor->action = func_80109B68(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

/* Talk with a camera shot, step 1: faces the player and starts the message once the
 * camera has stopped moving. */
void func_801095B0(ACTOR_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        func_80063BC8(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &player->x14, work->x56, work->x34E)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Talk with the camera on the speaker, while the message shows: keeps turning
   to the player. When the message closes it ends the camera shot and skips to
   the turn back. If the game goes to its save routine (6) it moves on one
   step to wait for the return. */
void func_80109638(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = func_80109B68(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void func_801096F0(void *actor_ptr) {
    u8 *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor[0x34B]--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void func_80109748(ACTOR_WORK *actor) {
    PL_WORK2 *player = &Player_work;
    s16 turn = Angle_turn_step(actor->x34C, actor->x56, actor->x34E);

    if ((turn == 0) || (actor->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            player->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            actor->xAC = actor->x34A;
            actor->x348 |= 2;
            actor->x9 = actor->xD & 7;
        }
    }
    actor->x56 = (actor->x56 + turn) & 0xFFF;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act8(u8 *actor) {
    D_8011B39C[actor[0x34b]](actor);
}

/* Talk with animation 8, first step: starts the animation and the message and keeps the
 * facing and animation to return to. */
void func_80109858(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Talk with animation 8, step 1: faces the player until the message ends, then plays
 * animation 9. */
void func_80109940(ACTOR_WORK *actor) {
    actor->x56 = (actor->x56 + Vec_turn_step(&actor->x14, &Player_work.x14, actor->x56, actor->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->xAC = 9;
        actor->x348 &= ~4;
        actor->x34B++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void func_801099C0(void *actor) {
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x34C), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E));
    if ((M2C_FIELD(actor, s8 *, 0xA7) < 0) && ((turn << 0x10) == 0)) {
        M2C_FIELD(actor, u8 *, 0xAC) = func_80109B68(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0xAC) = (u8) M2C_FIELD(actor, u8 *, 0x34A);
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) | 2);
        M2C_FIELD(actor, s8 *, 9) = (s8) (M2C_FIELD(actor, u8 *, 0xD) & 7);
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void func_80109A60(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *examined = (u8 *)Player_examine_obj;
    u8 *talk_state = work + 0x348;

    if (examined == work) {
        if (examined[2] == 0x34) {
            examined[9] = 6;
        } else if (examined[2] == 0x11) {
            examined[9] = 7;
        } else if (examined[2] == 0x49) {
            examined[9] = 8;
        } else {
            examined[9] = 4;
        }
        talk_state[3] = 0;
        M2C_FIELD(talk_state, u16 *, 0) = (M2C_FIELD(talk_state, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Returns the number of the gesture animation for a kind; random (8 or 9) for kind 0x53. */
s32 func_80109AC8(u8 kind) {
    switch (kind) {
    case 0x0:
    case 0x50:
        return 0;
    case 0x11:
        return 1;
    case 0x39:
        return 0;
    case 0x2A:
        return 9;
    case 0x53:
        return (rand() & 1) | 8;
    default:
        return 8;
    }
}

/* Returns the number of the idle animation: 1 for kind 0x11 and 0 for the others. */
s32 func_80109B68(u8 kind) {
    return kind == 0x11;
}

/* Returns the number of the walk animation: 0 for kinds 0x39, 0x4C and 0x4D and 1 for others. */
s32 func_80109B78(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_8011B0F4[];
/* Returns a speed for the actor's kind: mode 1 is the walking speed from a table, any
 * other mode a faster (running) speed. */
s32 func_80109BB8(void *obj, s32 mode) {
    NpcActor *actor = obj;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return D_8011B0F4[actor->kind];
}

/* Tests whether the point `ahead` world units in front of the object is within `range` of the player on both X and Z.
   Height is not looked at. */
s32 func_80109C08(struct ACTOR_WORK *obj, s16 ahead, s32 range) {
    extern void Vec_offset_by_heading(void *, s32, s32, s32, s32);
    extern s16 Player_pos_z;
    u8 *work = (u8 *)obj;
    struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; } ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, *(s16 *)(work + 0x56), (s16)(ahead << 4), 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (*(u16 *)(work + 0x14) + ox - *(u16 *)&Player_pos);
    dz = range + (*(u16 *)(work + 0x18) + oz - *(u16 *)&Player_pos_z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

#include "stage_trail_work.h"

/* Start a trail effect with the given number of rows, or return NULL. */
void *func_80109CB0(arg, count, data)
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
u8 *func_80109DF4(u8 *owner, u8 style, s32 data) {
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
void func_80109FA0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011B3A8[])();

void Actor12_main(u8 *actor) {
    D_8011B3A8[actor[3]](actor, actor + 0x88);
}

extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
void func_8010A558(u8 *arg0, s32 arg1, s32 arg2);

/* Draw one to three smoke columns, more as health falls, growing each. */
void func_80109FE8(void *unused, u8 *smoke) {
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
            func_8010A558(smoke, i, j);
        }
        level = smoke + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

RODATA_FILE(02);
void func_8010A558();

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
void func_8010A110(void *arg, void *arg1) {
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
                ((void (*)(void *, s32, s32))func_8010A558)(jets, i, j);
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
void func_8010A2D4(void *arg, u8 *arg1) {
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
                ((void (*)(void *, s32, s32))func_8010A558)(arg1, i, j);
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
void func_8010A490(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_8010A558(trail, i, j);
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
extern s32 (*D_8011B3B8[])();
extern s32 (*D_8011B3CC[])();

void func_8010A558(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_8011B3B8[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_8011B3CC[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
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
void func_8010A604(s32 unused, Spark_80108C88 *spark) {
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
void func_8010A70C(s32 unused, void *arg) {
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
void func_8010A834(s32 unused, Spark_80108EB8 *spark) {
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
void func_8010A95C(s32 unused, Spark_80108EB8 *spark) {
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

void func_8010AA4C(void *arg0, void *arg1) {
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

/* Queues a primitive record built from the actor's settings. */
void func_8010AB6C(u8 *actor, s32 colour) {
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

extern u8 D_8011B3D8[];
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_8010AC10(u8 *part, s32 color) {
    s32 u = D_8011B3D8[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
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
void func_8010ACE0(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8011B3D8[*(s16 *)(record + 6) >> 2];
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

extern void func_8010AE94(UpdateActor *, void *);
extern void func_8010AF98(UpdateActor *, void *);

/* Saves the previous transform, then initializes or updates the actor. */
void Actor1D_r3_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        func_8010AE94(actor, &actor->state);
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        func_8010AF98(actor, &actor->state);
        Obj_anim_step(actor);
    }
}

/* Sets the effect's size by its kind and fills in its box record. */
void func_8010AE94(UpdateActor *self, void *box) {
    u8 *actor = (u8 *)self;
    s16 *out = box;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x1000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(u16 *)(actor + 0x15E) = 0x4210;
    actor[0xD] = 5;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xE] = 0x14;
    if (actor[3] != 0) {
        actor[0xC] = 0x1C;
        *(s8 *)(actor + 0xF) = -0x10;
    } else {
        actor[0xC] = 0x20;
        actor[0xF] = 0x10;
    }
    out[0] = *(s8 *)(actor + 0xC) * 10;
    out[1] = *(s8 *)(actor + 0xD) * 10;
    out[2] = *(s8 *)(actor + 0xE) * 10;
    out[3] = *(s8 *)(actor + 0xF);
    out[4] = 0;
    out[5] = *(u16 *)(actor + 0x16);
}

extern s16 Sin64_tbl[];

/* Moves the actor along its turning path and bobs its height. */
void func_8010AF98(UpdateActor *self, void *path) {
    u8 *actor = (u8 *)self;
    s16 *orbit = path;

    Obj_move_by_heading((NpcActor *)actor, orbit[0], 0, 0);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + (u16)orbit[3]) & 0xFFF;
    if (orbit[2] > 0) {
        *(u16 *)(actor + 0x16) = (u16)orbit[5] + ((orbit[1] * Sin64_tbl[(orbit[4] << 6) / orbit[2]]) >> 12);
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        orbit[4]++;
        orbit[4] %= orbit[2];
    }
}

extern void (*D_8011B3EC[])(void *);

/* Runs the current step, then frees the actor unless it is kept. */
void Actor2B_main(u8 *actor) {
    D_8011B3EC[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

#include "stage_w6_move.h"
extern u8 Scene_work[];

/* Sets up the actor for the current stage of the fight. */
void func_8010B118(u8 *actor) {
    u8 *scene;
    u8 *other;

    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    scene = Scene_work;
    switch (Scene_shot) {
    case 0:
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        Obj_anim_set(actor, 2, 0);
        actor[9] = 1;
        break;
    case 2:
    case 4:
    case 6:
        *(s32 *)(actor + 0x158) = 0x04000400;
        *(s32 *)(actor + 0x15C) = 0x400;
        *(s16 *)(actor + 0x15E) = 0x4210;
        Obj_anim_set(actor, 0, 0);
        other = *(u8 **)(scene + 0x24);
        *(W6SVec *)(actor + 0x14) = *(W6SVec *)(other + 0x14);
        *(u16 *)(actor + 0x16) += 0x39A;
        *(W6LVec *)(actor + 0x1C) = *(W6LVec *)(other + 0x1C);
        *(s32 *)(actor + 0x20) += 0x39A;
        Obj_anim_step((UpdateActor *)actor);
        actor[9] = 3;
        break;
    }
    actor[0xA] = 0;
    actor[0xD]++;
}

/* On the first step, starts animation 2 and advances. */
void func_8010B288(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B2D4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 3, 0);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

extern u8 *Scene_actors;

/* Places the actor above the target object. */
void func_8010B320(UpdateActor *actor)
{
    UpdateActor *target;

    ((u8 *)actor)[0xD] = 0;
    target = (UpdateActor *)Scene_actors;
    actor->pos = target->pos;
    actor->pos.y += 0x39A;
    actor->fixed = target->fixed;
    actor->fixed.y += 0x39A;
}

extern void (*D_8011B3FC[])(void *);

/* Runs the current step, then frees the actor unless it is kept. */
void Actor2B_r1_main(u8 *actor) {
    D_8011B3FC[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B3F4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    Obj_anim_set(arg0, 1, 0);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

/* On the first step starts animation 1; after that does nothing. */
void func_8010B470(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Runs the state handler, then animates and draws the actor and its glow. */
#include "stage_vec_8010b4bc.h"
extern void (*Actor2C_mode_tbl[])(u8 *, u8 *);
void func_8010B8D4(void *arg0, s16 arg1);
void Obj_anim_set_pose();
void Obj_anim_step_pose();
void Obj_model_build_yaw();

void Actor2C_main(u8 *actor) {
    u8 *work;
    u8 *scratch;
    Long8010B4BC offset;
    s32 flag;

    *(Short8010B4BC *)(actor + 0x2C) = *(Short8010B4BC *)(actor + 0x14);
    *(Long8010B4BC *)(actor + 0x34) = *(Long8010B4BC *)(actor + 0x1C);
    *(Short8010B4BC *)(actor + 0x5C) = *(Short8010B4BC *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    *(s16 *)(actor + 0x31E) = rand();
    func_8010B8D4(actor, 0x4210);
    work = actor + 0x308;
    Actor2C_mode_tbl[actor[8]](actor, work);
    if (actor[3] == 0 && (*(u16 *)(actor + 0x31C) & 4)) {
        scratch = (u8 *)0x1F800140;
        if (actor[0xAD] != actor[0xAC]) {
            Obj_anim_set_pose(actor, actor[0xAC], 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        *(u16 *)(scratch + 2) = (*(u16 *)(work + 0x1A) - (*(u16 *)(actor + 0x56) - 0x800)) & 0xFFF;
        Obj_model_build_yaw(actor);
    } else if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    Vec_offset_by_heading(&offset, *(s16 *)(actor + 0x56), 0x400, 0, 0);
    Vec_fixed_to_short(&offset, work + 0x2C);
    *(s16 *)(work + 0x2C) += *(u16 *)(actor + 0x14);
    *(s16 *)(work + 0x30) += *(u16 *)(actor + 0x18);
    *(s16 *)(work + 0x2E) = *(u16 *)(actor + 0x16) - 0x80;
    flag = (*(u16 *)(work + 0x14) & 0xC00) != 0;
    Hit_sphere_add(work + 0x2C, 0x100, 0, 0x8000, actor[1], (s32 *)(work + 0x34), 0x4880000, 0,
                  flag << 7);
    *(s32 *)(work + 0x34) = 0;
}

extern u8 **Actor_param_tbl;

/* Initialises a thrown object from its placement parameters. */
void Actor2C_init(u8 *actor, u8 *body) {
    s32 reach;
    s32 speed;

    *(u16 *)(body + 0x14) = 0;
    *(u16 *)(body + 0x18) = 0;
    *(u16 *)(body + 0x1A) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
    *(u16 *)(body + 0x1E) = *(s8 *)(actor + 0xC) * 16;
    *(u16 *)(body + 0x1C) = *(s8 *)(actor + 0xD) * 100;
    if (actor[0xE] & 1) {
        *(u16 *)(body + 0x14) |= 0x80;
    } else if (actor[0xE] & 2) {
        *(u16 *)(body + 0x14) |= 0x100;
    }
    if (*(u16 *)(body + 0x14) & 0x180) {
        if (actor[0xE] & 4) {
            *(u16 *)(body + 0x20) = 1;
            *(u16 *)(body + 0x22) = 0x200;
        } else {
            *(u16 *)(body + 0x20) = 2;
            *(u16 *)(body + 0x22) = 0x100;
        }
    } else {
        *(u16 *)(body + 0x20) = 0;
        *(u16 *)(body + 0x22) = 0;
    }
    reach = *(s8 *)(actor + 0xF);
    *(u16 *)(body + 0x24) = 0x2D;
    *(u16 *)(body + 0x26) = 0;
    *(s32 *)(body + 0x34) = 0;
    *(s32 *)(body + 0x38) = 0;
    *(u16 *)(body + 0x28) = reach * 20;
    *(u16 *)(body + 0x14) |= 8;
    Sight_probe_init(body + 0x3C, 0xA, 0);
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x64) = 0;
    func_8010B8D4(actor, 0x4210);
    if (actor[3] == 1) {
        *(s8 *)(actor + 0x107) = -1;
    }
    actor[0xAD] = 0xFF;
    actor[0xAC] = 0;
    speed = Actor_param_tbl[actor[2]][8] * 4;
    *(s32 *)(actor + 0x78) = 0;
    *(s16 *)(actor + 0x44) = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(u16 *)(actor + 0x16) += 0x100;
    *(s32 *)(actor + 0x20) = *(u16 *)(actor + 0x16) << 16;
    actor[8] = 1;
    *(s16 *)(actor + 0x6E) = speed;
    *(s16 *)(actor + 0xB0) = speed;
    *(s16 *)(actor + 0xB2) = speed;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B8D4(void *arg0, s16 arg1) {
    s32 var_a2;
    void *var_v1;

    var_a2 = 0;
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        M2C_FIELD(arg0, s16 *, 0x15E) = arg1;
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x15E) = 0;
    var_v1 = arg0;
    do {
        M2C_FIELD(var_v1, s16 *, 0x186) = arg1;
        var_a2 += 1;
        var_v1 += 8;
    } while (var_a2 < 3);
    M2C_FIELD(arg0, s16 *, 0x19E) = 0;
}

void func_8010BAFC(u8 *actor, u8 *body);
void func_8010BBA0();
extern s32 (*Actor2C_act_tbl[])();

/* Picks the actor's animation from its state flags, runs its current step and chooses the next step when it is done. */
void Actor2C_play(u8 *actor, u8 *body) {
    if (*(u16 *)(body + 0x14) & 2) {
        if (*(u16 *)(body + 0x14) & 0x40) {
            func_8010BBA0(actor, body);
        }
        func_8010BAFC(actor, body);
    }
    if (actor[0xAC] == 0) {
        if (actor[3] == 1 && (*(u16 *)(body + 0x14) & 4)) {
            actor[0xAC] = 1;
        }
        if (*(u16 *)(body + 0x14) & 0x800) {
            actor[0xAC] = 2;
        }
    } else if (actor[0xAC] == 1) {
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 0;
        }
        if (*(u16 *)(body + 0x14) & 0x800) {
            actor[0xAC] = 2;
        }
    }
    Actor2C_act_tbl[actor[9]](actor, body);
    if (*(u16 *)(body + 0x14) & 1) {
        switch (actor[9]) {
        case 1:
            if (*(u16 *)(body + 0x14) & 0x800) {
                actor[9] = 4;
            } else {
                if (*(u16 *)(body + 0x14) & 0x200) {
                    actor[9] = 3;
                } else {
                    if (*(u16 *)(body + 0x14) & 4) {
                        actor[9] = 2;
                    }
                }
            }
            break;
        case 2:
            if (*(u16 *)(body + 0x14) & 0x800) {
                actor[9] = 4;
            } else {
                if (*(u16 *)(body + 0x14) & 0x200) {
                    actor[9] = 3;
                } else {
                    actor[9] = 1;
                    *(s16 *)(body + 0x24) = 0x2D;
                    *(u16 *)(body + 0x14) |= 8;
                }
            }
            break;
        case 3:
            if (*(u16 *)(body + 0x14) & 0x400) {
                actor[8] = 2;
                actor[9] = 0;
            } else {
                actor[9] = 4;
            }
            break;
        case 4:
            actor[8] = 2;
            actor[9] = 0;
            break;
        }
        actor[0xA] = 0;
        *(u16 *)(body + 0x14) &= 0xFFFE;
    }
}

/* Takes a hit on one part, marking it broken when the health runs out. */
void func_8010BAFC(u8 *actor, u8 *body) {
    s32 hit = *(s32 *)(body + 0x34);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0) {
        if (hit & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(body + 0x14) = (*(u16 *)(body + 0x14) & 0xFFC9) | 0x801;
            }
            Sound_call2(0xA0, body + 0x2C);
            func_8010B8D4(actor, 0x7FFF);
        } else {
            Sound_call2(0xA3, body + 0x2C);
        }
    }
}

typedef struct {
    u8 pad00;
    u8 owner;
    u8 pad02[9];
    u8 step;
    u8 pad0C[0x38];
    s16 pitch;
    u8 pad46[0x10];
    s16 heading;
} Actor_8010BBA0;

typedef struct {
    u8 pad00[0x14];
    u16 flags;
    u8 pad16[6];
    s16 distance;
    s16 topPitch;
    s16 slow;
    s16 turns;
} Work_8010BBA0;

/* Rolls the actor forward: speed up, coast, turn on the spot, slow down and stop, with two dust puffs at a start. */
void func_8010BBA0(void *arg0, void *arg1) {
    Actor_8010BBA0 *actor = arg0;
    Work_8010BBA0 *work = arg1;
    u8 *puff;

    switch (actor->step) {
    case 0:
        if (work->topPitch == 0 || work->distance == 0) {
            if (work->flags & 0x180) {
                work->flags |= 0x1000;
                actor->pitch = work->slow == 1 ? 0xFB : 0x97;
                actor->step = 2;
            } else {
                actor->pitch = 0;
                actor->step = 4;
            }
        } else {
            actor->pitch = 8;
            work->flags |= 0x1000;
            actor->step = 1;
        }
        break;
    case 1:
        if (actor->pitch < work->topPitch) {
            actor->pitch += 8;
        } else {
            actor->pitch = work->topPitch;
        }
        Obj_move_by_heading((NpcActor *)actor, actor->pitch, 0, 0);
        work->distance -= actor->pitch >> 4;
        if (work->distance <= 0) {
            if (work->flags & 0x180) {
                actor->pitch = work->slow == 1 ? 0xFB : 0x97;
                actor->step = 2;
            } else {
                actor->step = 3;
            }
        }
        break;
    case 2:
        actor->pitch = work->slow == 1 ? 0xFB : 0x97;
        if (work->turns > 0) {
            if (work->flags & 0x80) {
                actor->heading += work->slow == 1 ? 2 : 8;
            } else {
                actor->heading -= work->slow == 1 ? 2 : 8;
            }
            actor->heading &= 0xFFF;
            Obj_move_by_heading((NpcActor *)actor, actor->pitch, 0, 0);
            work->turns--;
        } else {
            actor->step = 3;
        }
        break;
    case 3:
        if (actor->pitch <= 0) {
            actor->step = 4;
        } else {
            Obj_move_by_heading((NpcActor *)actor, actor->pitch, 0, 0);
            actor->pitch -= 0x10;
        }
        break;
    case 4:
        work->flags &= 0xFFBF;
        work->flags |= 0x201;
        break;
    }
    if (work->flags & 0x1000) {
        puff = Effect_alloc();
        if (puff != NULL) {
            puff[0] = 1;
            puff[2] = 0x15;
            puff[3] = 0;
            puff[0xC] = actor->owner;
            puff[0xD] = 1;
        }
        puff = Effect_alloc();
        if (puff != NULL) {
            puff[0] = 1;
            puff[2] = 0x15;
            puff[3] = 2;
            puff[0xC] = actor->owner;
            puff[0xD] = 1;
        }
        work->flags &= 0xEFFF;
    }
}

/* Bobs the actor's height from the wave table. */
M2C_UNK func_8010BE88(actor, wave)
    u8 *actor;
    u8 *wave;
{
    s16 height;

    height = ((Sin64_tbl[*(u16 *)(wave + 0x26) & 0x3F] * 5) >> 12) - 1;
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    (*(u16 *)(wave + 0x26))++;
}

/* Fade the four colours, then let the effect sink away. */
void Actor2C_act0(u8 *actor, u8 *state) {
    s32 i;
    s32 level;
    s32 half;
    u8 *effect;

    *(s16 *)(actor + 0x15E) = 0;
    for (i = 0; i < 4; i++) {
        *(s16 *)(actor + i * 8 + 0x186) = -0x7DF0;
        if (*(s16 *)(actor + i * 8 + 0x182) > 0) {
            level = 0x1F - (*(s16 *)(actor + i * 8 + 0x182) >> 5);
            half = level >> 1;
            if (level < 0) {
                level = 0;
            }
            *(u16 *)(actor + i * 8 + 0x186) = (level << 10) | ((half << 5) | -0x8000) | half;
        }
    }
    switch (actor[0xA]) {
    case 0:
        actor[0] |= 2;
        effect = Effect_alloc();
        *(u8 **)(state + 4) = effect;
        if (effect != NULL) {
            effect[0] = 5;
            (*(u8 **)(state + 4))[2] = 0x10;
            (*(u8 **)(state + 4))[3] = 5;
            *(u16 *)(*(u8 **)(state + 4) + 0x38) = *(u16 *)(actor + 0x14);
            *(s16 *)(*(u8 **)(state + 4) + 0x3A) = 0;
            *(u16 *)(*(u8 **)(state + 4) + 0x3C) = *(u16 *)(actor + 0x18);
            Sound_call2(0x149, actor + 0x14);
        }
        actor[0xA]++;
    case 1:
        *(s16 *)(actor + 0x16) -= 0x10;
        if (*(s16 *)(actor + 0x16) < 0) {
            *(u16 *)(state + 0x14) |= 0x42;
            *(s16 *)(actor + 0x16) = -1;
            actor[9] = 1;
            actor[0xA] = 0;
            *(s16 *)(actor + 0x15E) = 0x4210;
        }
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        break;
    }
}

void Sight_probe_reset(void *);

/* Drives the enemy's turning, attack choice and cooldown. */
void Actor2C_act1(u8 *work, u8 *state) {
    u8 *player;

    func_8010BE88(work, state);
    player = (u8 *)&Player_work;
    if (work[0xA] == 0) {
        *(u16 *)(state + 0x1A) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
        *(u16 *)(state + 0x18) = 0;
        work[0xA]++;
    }
    if (!(*(u16 *)(state + 0x14) & 0x800)) {
        if (*(u16 *)(state + 0x14) & 8) {
            Sight_probe_reset(state + 0x3C);
            if (--*(s16 *)(state + 0x24) <= 0) {
                *(u16 *)(state + 0x18) = 0;
                *(u16 *)(state + 0x14) &= 0xFFF7;
            }
        } else if (work[3] == 0) {
            if (Sight_probe_check_heading((s32)(state + 0x3C), work, *(s16 *)(state + 0x1A))) {
                *(u16 *)(state + 0x18) = 0;
                if (Vec_turn_step(work + 0x14, player + 0x14, *(s16 *)(state + 0x1A), 0x800) > 0) {
                    *(u16 *)(state + 0x14) |= 0x15;
                } else {
                    *(u16 *)(state + 0x14) |= 0x25;
                }
            }
        } else if (Sight_probe_check((s32)(state + 0x3C), work)) {
            if (!(*(u16 *)(state + 0x18) & 0xF) && !(*(u16 *)(state + 0x16) & 3)) {
                *(u16 *)(state + 0x14) |= 5;
            }
            *(u16 *)(state + 0x18) += 1;
        }
    }
}

M2C_UNK Sight_probe_check(s32, void *);
M2C_UNK Sight_probe_check_heading(s32, void *, s16);
M2C_UNK func_8010BE88();
void func_8010C264(void *arg0, void *arg1);
void func_8010C3B0(void *arg0, void *arg1);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor2C_act2(void *arg0, void *arg1) {
    s32 temp_a0;

    func_8010BE88();
    temp_a0 = arg1 + 0x3C;
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        Sight_probe_check_heading(temp_a0, arg0, M2C_FIELD(arg1, s16 *, 0x1A));
        func_8010C3B0(arg0, arg1);
        return;
    }
    Sight_probe_check(temp_a0, arg0);
    func_8010C264(arg0, arg1);
}

#include "stage_vec_8010c264.h"

#define self8010C264 ((u8 *)arg0)
void func_8010C264(void *arg0, void *arg1) {
    u8 *state = arg1;
    s32 i;

    switch (self8010C264[0xA]) {
    case 0:
        if (self8010C264[0xA4] == 9) {
            self8010C264[0xA]++;
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            u8 *obj = Shot_alloc();

            if (obj != 0) {
                obj[0] = 1;
                obj[2] = 0x20;
                *(Vec8010C264 *)(obj + 0x14) = *(Vec8010C264 *)(self8010C264 + 0x14);
                *(u16 *)(obj + 0x56) = *(u16 *)(self8010C264 + 0x56) + (i * 0x200 - 0x100);
            }
        }
        Sound_call2(0x14A, self8010C264 + 0x14);
        self8010C264[0xA]++;
        break;
    case 2:
        if (*(s8 *)(self8010C264 + 0xA7) == -1) {
            *(u16 *)(state + 0x14) = (*(u16 *)(state + 0x14) & 0xFFFB) | 1;
        }
        break;
    }
}
#undef self8010C264

typedef struct {
    s16 x, y, z, pad;
} Vec_8010C3B0;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8010C3B0;

typedef struct {
    u8 pad00[0xA];
    u8 stage;           /* 0x0A */
    u8 pad0B[0x49];
    Vec_8010C3B0 rot;   /* 0x54 */
    u8 pad5C[0x13C];
    Vec_8010C3B0 muzzle;    /* 0x198 */
} Actor_8010C3B0;

typedef struct {
    u8 pad00[0x14];
    u16 flags;          /* 0x14 */
    u8 pad16[2];
    s16 timer;          /* 0x18 */
    s16 heading;        /* 0x1A */
} Work_8010C3B0;

typedef struct {
    u8 used;            /* 0x00 */
    u8 pad01;
    u8 kind;            /* 0x02 */
    u8 step;            /* 0x03 */
    u8 pad04[0x10];
    Vec_8010C3B0 pos;   /* 0x14 */
    u8 pad1C[0x70];
    s32 matrix[8];      /* 0x8C */
    u8 padAC[0xC];
    void *target;       /* 0xB8 */
} Shot_8010C3B0;

typedef struct {
    u8 pad00[0x1C];
    Fixed_8010C3B0 fixed;   /* 0x1C */
    u8 pad2C[0x37C];
    s32 body;               /* 0x3A8 */
} Player_8010C3B0;

#define TURN_OFF_8010C3B0(a, b) ((a) - (b) < 0 ? (b) - (a) < 0x20 : (a) - (b) < 0x20)

#define AHEAD_8010C3B0(a, b) ((a) - (b) >= 0 ? (a) - (b) < 0x20 : (b) - (a) < 0x20)
#define actor ((Actor_8010C3B0 *)arg0)
#define work ((Work_8010C3B0 *)arg1)

/* Swings the gun round until it points at the player, fires one shot, waits, then
 * swings the gun back to rest. */
void func_8010C3B0(void *arg0, void *arg1) {
    s32 Vec_heading_fixed(void *, void *);
    M2C_UNK Sound_call2();
    Player_8010C3B0 *player = (Player_8010C3B0 *)&Player_work;
    Shot_8010C3B0 *shot;
    Fixed_8010C3B0 from;
    Fixed_8010C3B0 scale;
    Vec_8010C3B0 angle;

    switch (actor->stage) {
    case 0:
        if (work->timer < 0x30) {
            if (work->flags & 0x10) {
                work->heading = (work->heading + 0x20) & 0xFFF;
            } else {
                work->heading = (work->heading - 0x20) & 0xFFF;
            }
            from.x = actor->muzzle.x << 16;
            from.y = actor->muzzle.y << 16;
            from.z = actor->muzzle.z << 16;
            if (TURN_OFF_8010C3B0(work->heading, Vec_heading_fixed(&from, &player->fixed))) {
                work->timer = 0;
                actor->stage = 1;
            } else {
                work->timer++;
            }
        } else {
            work->timer = 0;
            actor->stage = 2;
        }
        break;
    case 1:
        if (work->timer == 0) {
            shot = (Shot_8010C3B0 *)Shot_alloc();
            if (shot != NULL) {
                shot->used = 1;
                shot->kind = 0;
                shot->step = 0;
                shot->target = &player->body;
                shot->pos.x = actor->muzzle.x;
                shot->pos.y = actor->muzzle.y - 0x28;
                shot->pos.z = actor->muzzle.z;
                angle.x = angle.z = 0;
                angle.y = work->heading;
                RotMatrixYXZ(&angle, shot->matrix);
                scale.x = scale.y = scale.z = 0x200;
                ScaleMatrix(shot->matrix, (s32 *)&scale);
                Sound_call2(0x14C, &actor->muzzle);
            }
        }
        work->timer++;
        if (work->timer == 0x3C) {
            work->timer = 0;
            actor->stage = 2;
        }
        break;
    case 2:
        if (work->flags & 0x10) {
            work->heading = (work->heading - 0x20) & 0xFFF;
        } else {
            work->heading = (work->heading + 0x20) & 0xFFF;
        }
        if (AHEAD_8010C3B0((actor->rot.y + 0x800) & 0xFFF, work->heading)) {
            work->heading = (actor->rot.y + 0x800) & 0xFFF;
            actor->stage = 3;
        }
        break;
    case 3:
        work->flags = (work->flags & 0xFFCB) | 1;
        break;
    }
}
#undef TURN_OFF_8010C3B0
#undef AHEAD_8010C3B0
#undef work
#undef actor

extern s16 D_8011B424[];
#include "stage_rise_8010c69c.h"
// Waits, rises with a flash, then fades the palette entries as it goes up.
void Actor2C_act3(u8 *actor, Rise_8010C69C *work) {
    s32 i;

    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        if (work->delay > 0) {
            work->delay--;
        } else {
            actor[0xA]++;
        }
        break;
    case 1:
        if (*(u32 *)(actor + 0x80) > 0x240000) {
            work->flags = (work->flags | 0x400) & 0xFFFD;
            *(s16 *)(actor + 0x46) = 0x12;
            actor[0xA]++;
        }
        break;
    case 2:
        work->effect = Effect_alloc();
        if (work->effect != NULL) {
            work->effect[0] = 5;
            work->effect[2] = 0x10;
            work->effect[3] = 5;
            *(u16 *)(work->effect + 0x38) = *(u16 *)(actor + 0x14);
            *(u16 *)(work->effect + 0x3A) = 0;
            *(u16 *)(work->effect + 0x3C) = *(u16 *)(actor + 0x18);
        }
        actor[0xA]++;
    case 3:
        if (*(s16 *)(actor + 0x16) > 0x258) {
            work->flags |= 1;
        }
        break;
    }
    if (actor[0xA] != 0) {
        *(u16 *)(actor + 0x15E) = 0;
        for (i = 0; i < 4; i++) {
            s32 height = *(s16 *)(actor + i * 8 + 0x182);

            *(u16 *)(actor + i * 8 + 0x186) = 0x4210;
            if (D_8011B424[i] < height) {
                s32 level = 0x1F - (height - 0x6A) / 16;
                s32 half;

                if (level < 0) {
                    level = 0;
                }
                half = level >> 1;
                *(u16 *)(actor + i * 8 + 0x186) = (level << 10) | ((half << 5) | 0x8000) | half;
            }
        }
        *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    }
}

#include "stage_rising_actor_8010c8c0.h"

/* Raises the actor out of the ground: starts three effects, grows them as it nears the top, and shades its four parts by height. */
void Actor2C_act4(RisingActor_8010C8C0 *actor, RisingWork_8010C8C0 *work) {
    extern u8 *Effect_alloc(void);
    extern M2C_UNK Sound_call2(M2C_UNK, void *);
    s32 i;
    s32 height;
    s32 shade;
    s32 half;

    switch (actor->step) {
    case 0:
        actor->speedX = 0;
        actor->speedY = 0;
        work->effects[0] = (RisingEffect_8010C8C0 *)Effect_alloc();
        if (work->effects[0]) {
            work->effects[0]->kind = 5;
            work->effects[0]->group = 0x10;
            work->effects[0]->number = 2;
            work->effects[0]->pos = actor->pos;
        }
        work->effects[1] = (RisingEffect_8010C8C0 *)Effect_alloc();
        if (work->effects[1]) {
            work->effects[1]->kind = 5;
            work->effects[1]->group = 0x10;
            work->effects[1]->number = 3;
            work->effects[1]->pos = actor->pos;
        }
        work->effects[2] = (RisingEffect_8010C8C0 *)Effect_alloc();
        if (work->effects[2]) {
            work->effects[2]->kind = 5;
            work->effects[2]->group = 0x10;
            work->effects[2]->number = 4;
            work->effects[2]->pos = actor->pos;
        }
        Sound_call2(0x14D, &actor->pos);
        actor->step++;
        break;
    case 1:
        if (actor->trigger == -1 && actor->distance > 0x240000) {
            Sound_call2(0x14E, &actor->pos);
            actor->speedY = 8;
            actor->step++;
        }
        break;
    case 2:
        if (actor->distance <= 0x240000) {
            actor->speedY = 0x10;
        }
        if (actor->pos.y > 600) {
            actor->step++;
        } else if (actor->pos.y > 300) {
            for (i = 0; i < 3; i++) {
                if (work->effects[i]) {
                    work->effects[i]->state = 4;
                    work->effects[i]->size = (600 - actor->pos.y) * 128 / 300;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            if (work->effects[i]) {
                work->effects[i]->state = 5;
                work->effects[i]->phase = 0;
                work->effects[i]->size = 0x10;
            }
        }
        work->flags |= 1;
        break;
    }
    actor->turn = 0;
    for (i = 0; i < 4; i++) {
        actor->parts[i].color = 0x4210;
        height = actor->parts[i].height;
        if (height > 0x20) {
            shade = 0x1F - (height - 0x6A) / 16;
            if (shade < 0) {
                shade = 0;
            }
            half = shade >> 1;
            actor->parts[i].color = ((shade << 10) | ((half << 5) | 0x8000)) | half;
        }
    }
    actor->pos.y += actor->speedY;
    actor->fixedY = actor->pos.y << 16;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor2C_free alone has 144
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

/* Trap mode 2: frees the actor. */
void Actor2C_free(void) {
    ((void (*)())Actor_free)();
}

/* Entry: runs the mode routine. */
void Actor31_main(u8 *obj) {
    Actor31_mode_tbl[obj[0x8]](obj);
}

#include "stage_vec_10cc94.h"
extern Vec10CC94 D_80120350;
void Actor31_play();

/* Resets the actor's motion and remembers where it started. */
void Actor31_init(u8 *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)(actor + 0x348) = 0;
    *(s32 *)(actor + 0x34C) = 0;
    D_80120350 = *(Vec10CC94 *)(actor + 0x1C);
    *(SVec10CC94 *)(actor + 0x354) = *(SVec10CC94 *)(actor + 0x14);
    Vec_move_by_heading(actor + 0x354, (u8 *)&D_80120350, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(u16 *)(actor + 0x54) = 0;
    *(u16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(u16 *)(actor + 0x6E) = 0;
    *(u16 *)(actor + 0xB0) = 0;
    *(u16 *)(actor + 0xB2) = 0;
    *(s32 *)(actor + 0x78) = 0;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor31_play(actor);
}

#include "stage_w5_copy_8010cd90.h"
extern void (*Actor31_act_tbl[])(u8 *);

/* Per-frame update: keeps the old position, runs the step and picks the pose. */
void Actor31_play(u8 *actor) {
    actor[0xAD] = actor[0xAC];
    *(Pair_8010CD90 *)(actor + 0x2C) = *(Pair_8010CD90 *)(actor + 0x14);
    *(Rect_8010CD90 *)(actor + 0x34) = *(Rect_8010CD90 *)(actor + 0x1C);
    *(Pair_8010CD90 *)(actor + 0x5C) = *(Pair_8010CD90 *)(actor + 0x54);
    *(s16 *)(actor + 0x34A) = rand();
    Actor31_act_tbl[actor[9]](actor);
    if (*(u16 *)(actor + 0x348) & 1) {
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0x348) &= 0xFFFE;
    }
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor31_free alone has 144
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

/* Trap mode 2: frees the actor. */
void Actor31_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor31_act0(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

extern void (*Actor32_r2_mode_tbl[])();
s32 func_8004B414();

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u16 flags;
    /* 0x16 */ s16 seed;
    /* 0x18 */ u8 pad18[6];
    /* 0x1E */ u16 color;
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s32 hit;
    /* 0x30 */ s32 onGround;
    /* 0x34 */ s32 hasGround;
    /* 0x38 */ s32 shadow;
} Body_8010CEE0;

/* Updates the actor: runs its routine, plays its animation, notes whether it stands on the ground and draws its shadow. */
void Actor32_r2_main(UpdateActor *actor) {
    Body_8010CEE0 *body;
    ActorVector *pose;
    s16 ground;
    s32 dim;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x31E) = rand();
    body = (Body_8010CEE0 *)((u8 *)actor + 0x308);
    Actor32_r2_mode_tbl[actor->routine](actor, body);
    if ((*(u16 *)((u8 *)actor + 0x31C) & 0x80) || actor->action == 1) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        pose = (ActorVector *)0x1F800128;
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose(actor, actor->action, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        pose->x = actor->rot.x;
        pose->z = actor->rot.x ? 0 : actor->rot.z;
        Obj_model_build_yaw(actor);
    }
    ground = func_80048E6C((u8 *)actor);
    body->onGround = 0;
    body->hit = func_8004B414(actor);
    if (!(body->hit & 0x1000) && actor->pos.y == ground) {
        body->onGround = 1;
    }
    dim = body->flags & 0x80;
    body->hasGround = ground != -1;
    Hit_sphere_add((u8 *)actor + 0x180, 0xC0, 0, 0x8000, actor->x1, &body->shadow, body->color | 0x5880000, 0x800000, dim);
    body->shadow = 0;
}

extern u8 D_8011B454[];

/* Sets up the actor and its state block from the room's tables. */
void Actor32_r2_init(u8 *actor, u8 *state) {
    s32 health;

    *(s16 *)(state + 0x14) = 2;
    *(s16 *)(state + 0x18) = 0;
    *(s16 *)(state + 0x1A) = 0;
    *(s16 *)(state + 0x1E) = Actor_param_tbl[actor[2]][0xA];
    if (*(s8 *)(actor + 0xC) == 1) {
        *(s16 *)(state + 0x26) = *(s8 *)(actor + 0xD) * 0x200;
    } else {
        *(s16 *)(state + 0x26) = 0;
    }
    *(s16 *)(state + 0x22) = 8;
    *(s16 *)(state + 0x20) = 8;
    *(s16 *)(state + 0x28) = *(s8 *)(actor + 0xE) * 200 - 1700;
    *(s32 *)(state + 0x2C) = 0;
    *(s32 *)(state + 0x30) = 0;
    *(s32 *)(state + 0x34) = 0;
    *(s16 *)(state + 0x2A) = -1;
    *(s32 *)(state + 0x38) = 0;
    *(s32 *)(state + 0x3C) = 0;
    Sight_probe_init(state + 0x40, 0xB, 0);
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAD] = 0xFF;
    *(s32 *)(actor + 0x64) = 0;
    actor[0xAC] = 0;
    health = Actor_param_tbl[actor[2]][0xB];
    *(u8 **)(actor + 0x78) = D_8011B454;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x6E) = health << 4;
    *(s16 *)(actor + 0xB0) = health << 4;
    *(s16 *)(actor + 0xB2) = health << 4;
}

void func_8010D494(u8 *actor, u8 *body);
void func_8010D558(u8 *actor, u16 *part);
void func_8010D8D0(u8 *work, u8 *params);
void func_8010DA20(u8 *actor, u8 *work);
extern s32 (*Actor32_r2_act_tbl[])();

/* Updates the actor's parts, picks its animation from its state flags, runs its current step and chooses the next one. */
void Actor32_r2_play(u8 *actor, u8 *body) {
    if (*(u16 *)(body + 0x14) & 2) {
        func_8010D494(actor, body);
    }
    if (!(*(u16 *)(body + 0x14) & 0x80)) {
        func_8010D558(actor, (u16 *)body);
        func_8010D8D0(actor, body);
        func_8010DA20(actor, body);
    }
    switch (actor[0xAC]) {
    case 0:
        if (*(u16 *)(body + 0x14) & 4) {
            actor[0xAC] = 1;
        }
        if (*(u16 *)(body + 0x14) & 0x100) {
            actor[0xAC] = 2;
        }
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) == -1) {
            if (*(u16 *)(body + 0x14) & 4) {
                actor[0xAC] = 1;
                actor[0xAD] = 0xFF;
            } else {
                actor[0xAC] = 0;
            }
        }
        if (*(u16 *)(body + 0x14) & 0x100) {
            actor[0xAC] = 2;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 3;
        }
        break;
    }
    Actor32_r2_act_tbl[actor[9]](actor, body);
    if (*(u16 *)(body + 0x14) & 1) {
        switch (actor[9]) {
        case 0:
            if (!(*(u16 *)(body + 0x14) & 0x80)) {
                actor[9] = 1;
            } else {
                actor[9] = 2;
            }
            break;
        case 1:
            if (!(*(u16 *)(body + 0x14) & 0x80)) {
                actor[9] = 0;
            } else {
                actor[9] = 2;
            }
            break;
        case 2:
            actor[8] = 2;
            actor[9] = 0;
            break;
        }
        *(s16 *)(actor + 0xA) = 0;
        *(u16 *)(body + 0x14) &= 0xFFFE;
    }
}

/* Takes a hit: lowers the actor's health and plays the hit or block sound. */
void func_8010D494(u8 *actor, u8 *body) {
    s32 damage = *(s32 *)(body + 0x38) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(body + 0x38) & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(body + 0x14) = (*(u16 *)(body + 0x14) & 0xFFC5) | 0x81;
            }
            Sound_call2(0xA0, actor + 0x14);
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
        *(u16 *)(body + 0x14) |= 4;
    } else {
        *(u16 *)(body + 0x14) &= 0xFFFB;
    }
}

void func_8010D6AC(u8 *, u16 *);

/* Tips the part over while its flag is set and tips it back when clear. */
void func_8010D558(u8 *actor, u16 *part) {

    if (actor[0xAC] == 1) {
        part[10] &= 0xFFDF;
    }
    if (part[10] & 0x20) {
        if (part[10] & 0x40) {
            if (!(part[13] & 3)) {
                func_8010D6AC(actor, part);
            }
            part[13]++;
        } else {
            if (*(s16 *)(actor + 0x54) >= 0x200) {
                *(s16 *)(actor + 0x54) = 0x200;
                part[10] |= 0x40;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
        }
    } else {
        part[13] = 0;
        part[10] &= 0xFFBF;
        if (*(s16 *)(actor + 0x54) > 0) {
            *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
        }
    }
    if (*(u32 *)(actor + 0x80) <= 0x8FFFF) {
        if (!(part[10] & 0x200)) {
            part[10] |= 0x200;
            Sound_call2(0x150, (void *)(actor + 0x14));
        }
    }
    if (*(u32 *)(actor + 0x80) > 0x240000) {
        part[10] &= 0xFDFF;
    }
}

void Vec_offset_by_heading(void *, s32, s32, s32, s32);
typedef struct { s32 v[4]; } Fix8011986C;

/* Spawns two shots of kind 1, one at each side of the actor, moving its way and
 * downward, with one sound. When only the first shot got a slot, the sound's place is
 * read through a null pointer. */
void func_8010D6AC(u8 *actor, u16 *unused) {
    s32 spawned;
    s32 forward[4];
    s16 forwardShort[4];
    s32 offset[4];
    u8 *shot;

    spawned = 0;
    Vec_offset_by_heading(forward, *(s16 *)(actor + 0x56), 0x600, 0, 0);
    Vec_fixed_to_short(forward, forwardShort);
    shot = (u8 *)Shot_alloc();
    if (shot != 0) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x24;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0x1900, 0x480);
        *(Fix8011986C *)(shot + 0x1C) = *(Fix8011986C *)offset;
        *(s32 *)(shot + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(shot + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(shot + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&forwardShort[0] << 8;
        *(s16 *)(shot + 0x46) = 0x6000;
        *(s16 *)(shot + 0x48) = *(u16 *)&forwardShort[2] << 8;
        *(s16 *)(shot + 0x4A) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        spawned = 1;
    }
    shot = (u8 *)Shot_alloc();
    if (shot != 0) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x24;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0x1900, -0x480);
        *(Fix8011986C *)(shot + 0x1C) = *(Fix8011986C *)offset;
        *(s32 *)(shot + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(shot + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(shot + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&forwardShort[0] << 8;
        *(s16 *)(shot + 0x46) = 0x6000;
        *(s16 *)(shot + 0x48) = *(u16 *)&forwardShort[2] << 8;
        *(s16 *)(shot + 0x4A) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        spawned = 1;
    }
    if (spawned) {
        Sound_call2(0xD0, (s16 *)(shot + 0x14));
    }
}

extern u16 D_8011B460[];

/* Steers the actor from the input bits, or plays its idle sway. */
void func_8010D8D0(u8 *work, u8 *params) {
    if (*(u16 *)(params + 0x14) & 0x10) {
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x20) & 0xFFF;
        if (*(s16 *)(work + 0x58) >= -0x7F) {
            *(s16 *)(work + 0x58) -= 8;
        }
        *(s16 *)(params + 0x2A) = -1;
    } else if (*(u16 *)(params + 0x14) & 0x8) {
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) - 0x20) & 0xFFF;
        if (*(s16 *)(work + 0x58) < 0x80) {
            *(s16 *)(work + 0x58) += 8;
        }
        *(s16 *)(params + 0x2A) = -1;
    } else if (*(s16 *)(params + 0x2A) == -1) {
        if (*(s16 *)(work + 0x58)) {
            if (*(s16 *)(work + 0x58) > 0) {
                *(s16 *)(work + 0x58) -= 8;
            } else {
                *(s16 *)(work + 0x58) += 8;
            }
            if (*(s16 *)(work + 0x58)) {
                return;
            }
        }
        *(u16 *)(params + 0x2A) = (*(u16 *)(params + 0x16) >> 4) & 3;
    } else {
        *(u16 *)(work + 0x58) = D_8011B460[*(s16 *)(params + 0x2A) % 36];
        *(u16 *)(params + 0x2A) = (*(u16 *)(params + 0x2A) + 1) & 0x7FFF;
    }
}

#define ABS8010DA20(x) ((x) < 0 ? -(x) : (x))

/* Eases the platform's height toward the water or floor level. */
/* Eases the platform's height toward its target level. */
void func_8010DA20(u8 *actor, u8 *work)
{
    s16 target;

    if (ABS8010DA20(*(s16 *)(actor + 0x14) - 0x1200) < 0x2C00 && ABS8010DA20(*(s16 *)(actor + 0x18) + 0x600) < 0x2A00) {
        target = *(u16 *)(work + 0x28);
    } else {
        target = -0x7D0;
    }
    if (*(s16 *)(actor + 0x16) > target) {
        if (*(s16 *)(work + 0x20) < 0x20) {
            *(s16 *)(work + 0x20) += 8;
        }
        *(s16 *)(work + 0x22) = 8;
        *(s16 *)(actor + 0x16) -= *(u16 *)(work + 0x20);
        if (*(s16 *)(actor + 0x16) < target) {
            *(s16 *)(actor + 0x16) = target;
        }
    } else if (*(s16 *)(actor + 0x16) < target) {
        if (*(s16 *)(work + 0x22) < 0x20) {
            *(s16 *)(work + 0x22) += 8;
        }
        *(s16 *)(work + 0x20) = 8;
        *(s16 *)(actor + 0x16) += *(u16 *)(work + 0x22);
        if (target < *(s16 *)(actor + 0x16)) {
            *(s16 *)(actor + 0x16) = target;
        }
    } else {
        *(s16 *)(work + 0x22) = 8;
        *(s16 *)(work + 0x20) = 8;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}
#undef ABS8010DA20

/* Returns 1 when the actor faces the target within 0x50. */
extern u8 Player_pos_fixed[];
s32 Vec_heading_fixed(void *, void *);

/* Returns 1 when the actor faces the target within 0x50. */
#define actor ((u8 *)arg)
/* Returns 1 when the heading is within 0x50 of the direction to the player. The
 * difference is not wrapped, so it can fail across heading 0. */
s32 func_8010DB7C(void *arg) {
    if (*(s16 *)(actor + 0x56) - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0) {
 if (Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) - *(s16 *)(actor + 0x56) < 0x50) goto yes;
 return 0;
    } else {
 if (*(s16 *)(actor + 0x56) - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0x50) goto yes;
    }
    goto no;
yes:
    return 1;
no:
    return 0;
#undef actor
}

/* Turns toward the player and picks the pad buttons of the walker. */

void Actor32_r2_act0(u8 *actor, u8 *work) {
    u8 *player = (u8 *)&Player_work;
    s32 moved;
    s16 speed;

    if (actor[0xA] == 0) {
        *(s16 *)(work + 0x18) = *(s16 *)(work + 0x16) % 40 + 0x5A;
        actor[0xA]++;
    }
    moved = Sight_probe_check((s32)(work + 0x40), actor);
    Obj_move_by_heading((NpcActor *)actor, 0x300, 0, 0);
    speed = *(s16 *)(work + 0x26);
    if (speed >= 0) {
        *(s16 *)(work + 0x26) = speed - 0x30;
    }
    if (moved != 0) {
        *(u16 *)(work + 0x14) |= 0x20;
    } else {
        *(u16 *)(work + 0x14) &= 0xFFDF;
        if (*(s8 *)(actor + 0xC) == 2 && *(s16 *)(work + 0x18) < 0 && *(s8 *)(actor + 0xF) == 0) {
            if (Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) > 0) {
                *(u16 *)(work + 0x14) |= 0x11;
            } else {
                *(u16 *)(work + 0x14) |= 9;
            }
        }
    }
    if (*(s8 *)(actor + 0xC) == 1 && *(s16 *)(work + 0x26) < 0) {
        *(u16 *)(work + 0x14) = (*(u16 *)(work + 0x14) & 0xFFDF) | 9;
    }
    *(s16 *)(work + 0x18) -= 1;
}

/* Walks until its timer runs out or it hits something. */
void Actor32_r2_act1(u8 *actor, u8 *body) {
    if (actor[0xA] == 0) {
        if (*(s8 *)(actor + 0xC) == 1) {
            *(u16 *)(body + 0x18) = 0x40;
        } else {
            *(u16 *)(body + 0x18) = (*(u16 *)(body + 0x16) & 0x1F) + 0x40;
        }
        actor[0xA]++;
    }
    Obj_move_by_heading((NpcActor *)actor, 0x120, 0, 0);
    if (*(s8 *)(actor + 0xC) == 1 || *(s8 *)(actor + 0xF) == 1) {
        Sight_probe_reset(body + 0x40);
        if (*(s16 *)(body + 0x18) == 0) {
            actor[0xC] = 0;
            *(u16 *)(body + 0x14) = (*(u16 *)(body + 0x14) & 0xFFE7) | 1;
        }
    } else if (*(s8 *)(actor + 0xC) == 2) {
        Sight_probe_check((s32)(body + 0x40), actor);
        if (func_8010DB7C(actor) != 0 || *(s16 *)(body + 0x18) == 0) {
            *(u16 *)(body + 0x14) = (*(u16 *)(body + 0x14) & 0xFFE7) | 1;
        }
    }
    (*(u16 *)(body + 0x18))--;
}

typedef struct { s16 x, y, z, pad; } Pos_8010DEF4;
typedef struct { s32 x, y, z, pad; } Fixed_8010DEF4;

typedef struct {
    u8 type;
    u8 unk1;
    u8 kind;
    u8 variant;
    u8 pad04[5];
    u8 depth;
    u8 pad0A[2];
    u8 stepX;
    u8 stepY;
    u8 life;
    u8 fade;
    u8 pad10[0xC];
    s16 x, y, z;
    u8 pad22[0x38 - 0x22];
    Pos_8010DEF4 pos;
} Effect_8010DEF4;

typedef struct {
    u8 flags;
    u8 pad01[9];
    u8 step;
    u8 pad0B[9];
    Pos_8010DEF4 pos;
    Fixed_8010DEF4 fixed;
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
} Actor_8010DEF4;

typedef struct {
    u8 pad00[4];
    Effect_8010DEF4 *blast;
    u8 pad08[0x14 - 8];
    u16 flags;
    u8 depth;
    u8 pad17;
    s16 timer;
    u8 pad1A[2];
    s16 count;
    u8 pad1E[6];
    s16 fall;
    u8 pad26[6];
    s32 ground;
    s32 landed;
    s32 inWater;
} Work_8010DEF4;

/* Drops a wrecked flyer: throws it forward, lets it fall faster and faster with a trail of smoke, then bursts it on the ground or in the water. */
void Actor32_r2_act2(void *arg, void *arg1) {
    s32 Sound_call2();
    Actor_8010DEF4 *actor = arg;
    Work_8010DEF4 *work = arg1;
    Effect_8010DEF4 *effect;
    Fixed_8010DEF4 fixed;
    Pos_8010DEF4 pos;

    switch (actor->step) {
    case 0:
        effect = (Effect_8010DEF4 *)Effect_alloc();
        if (effect != NULL) {
            effect->type = 5;
            effect->kind = 0x80;
            effect->variant = 0x41;
            effect->pos = actor->pos;
        }
        Sound_call2(0xA1, &actor->pos);
        work->flags |= 0x100;
        work->timer = 0x78;
        work->fall = 8;
        work->count = 0;
        Vec_offset_by_heading(&fixed, actor->angle, 0x3C00, 0, 0);
        fixed.x += actor->fixed.x;
        fixed.z += actor->fixed.z;
        Vec_fixed_to_short(&fixed, &pos);
        actor->step++;
        break;
    case 1:
        if (work->count == 0xA) {
            work->fall = 8;
        }
        if (work->count == 0x1E) {
            work->fall = 0xC;
        } else if (work->count == 0x32) {
            work->fall = 0x10;
        }
        if (work->count < 0x3C) {
            Obj_move_by_heading((void *)actor, 0x100, 0, 0);
        }
        actor->pos.y += work->fall;
        actor->fixed.y = actor->pos.y << 16;
        if ((work->ground & 0x1000) || work->landed == 1) {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 2:
        if (work->inWater == 1) {
            if (!(work->timer & 3)) {
                effect = (Effect_8010DEF4 *)Effect_alloc();
                if (effect != NULL) {
                    effect->type = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    effect->pos.x = actor->pos.x + (rand() & 0x3F);
                    effect->pos.y = actor->pos.y + (rand() & 0x3F);
                    effect->pos.z = actor->pos.z + (rand() & 0x3F);
                }
                Sound_call2(0xA1, &effect->pos);
            }
        } else if (work->timer == 0) {
            effect = (Effect_8010DEF4 *)Effect_alloc();
            if (effect != NULL) {
                effect->type = 5;
                effect->kind = 0x80;
                effect->variant = 0x42;
                effect->pos.x = actor->pos.x + (rand() & 0x3F);
                effect->pos.y = actor->pos.y + (rand() & 0x3F);
                effect->pos.z = actor->pos.z + (rand() & 0x3F);
            }
            work->blast = (Effect_8010DEF4 *)Effect_alloc();
            if (work->blast != NULL) {
                work->blast->type = 5;
                work->blast->kind = 0x10;
                work->blast->variant = 5;
                work->blast->pos.x = actor->pos.x;
                work->blast->pos.y = 0;
                work->blast->pos.z = actor->pos.z;
            }
            Sound_call2(0x14D, &effect->pos);
        }
        if (work->timer == 2) {
            actor->flags &= ~2;
        } else if (work->timer == 7) {
            actor->step++;
        }
        work->timer++;
        break;
    case 3:
        work->flags |= 1;
        break;
    }
    if (actor->step < 2) {
        effect = (Effect_8010DEF4 *)Effect_alloc();
        if (effect != NULL) {
            effect->type = 1;
            effect->kind = 0xB;
            effect->variant = 3;
            effect->stepX = 0;
            effect->stepY = 0;
            effect->life = 0x14;
            effect->fade = 8;
            effect->x = actor->pos.x;
            effect->y = actor->pos.y;
            effect->z = actor->pos.z;
            effect->depth = work->depth & 0xF;
        }
    }
    work->count++;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor32_r2_free alone has 144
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

/* Trap mode 2: frees the actor. */
void Actor32_r2_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct { s16 v[5]; } Heights_8010E36C;
typedef struct { s16 x, y, z, pad; } Vec_8010E36C;
typedef struct { s32 x, y, z, pad; } Fix_8010E36C;
extern Heights_8010E36C D_80100278;
extern void (*D_8011B4A8[])(u8 *);
void func_8010E574(void *arg0);

/* Bobs the platform at its height and shakes it when asked. */
void Actor32_r4_main(u8 *actor) {
    Heights_8010E36C heights = D_80100278;

    if (actor[9] == 0) {
        func_8010E574(actor);
    }
    D_8011B4A8[*(s8 *)(actor + 0xC)](actor);
    if (*(s8 *)(actor + 0xC) != 0) {
        if (*(s8 *)(actor + 0xD) != 0) {
            *(u16 *)(actor + 0x16) -= *(s8 *)(actor + 0xE);
            *(u16 *)(actor + 0x18) -= *(s8 *)(actor + 0xF);
        }
        *(s16 *)(actor + 0x16) = heights.v[*(s8 *)(actor + 0xC)] + ((Sin64_tbl[(actor[0xB] + *(s8 *)(actor + 0xC) * 7) & 0x3F] * 16) >> 12);
    } else {
        if (*(s8 *)(actor + 0xD) != 0) {
            *(u16 *)(actor + 0x16) -= *(s8 *)(actor + 0xE);
            *(u16 *)(actor + 0x18) -= *(s8 *)(actor + 0xF);
        } else {
            *(s16 *)(actor + 0x16) = heights.v[0] + ((Sin64_tbl[actor[0xB] & 0x3F] * 16) >> 12);
        }
    }
    *(Vec_8010E36C *)(actor + 0x2C) = *(Vec_8010E36C *)(actor + 0x14);
    *(Fix_8010E36C *)(actor + 0x34) = *(Fix_8010E36C *)(actor + 0x1C);
    *(Vec_8010E36C *)(actor + 0x5C) = *(Vec_8010E36C *)(actor + 0x54);
    actor[0xB]++;
    Obj_anim_step((UpdateActor *)actor);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E574(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, arg0 + 3);
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

/* Counts the phase on the first frame and clears it at the scene's end. */
void func_8010E5F0(u8 *actor) {
    u8 *scene = Scene_work;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0, 0);
        if (Scene_shot == 2) {
            actor[0xD]++;
        } else {
            actor[0xD] = 0;
        }
        actor[0xA]++;
    }
    if (scene[8] == 2 && *(s32 *)(scene + 0x10) == 0xDE) {
        actor[0xD] = 0;
    }
}

extern u8 Scene_shot;

/* Steps the talk face at set frames of the event. */
void func_8010E698(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0, 0);
        actor[0xA]++;
    }
    if (Scene_shot == 2) {
        if (Scene_cue_time == 0x64) {
            actor[0xD]++;
        } else if (Scene_cue_time == 0x17C) {
            actor[0xD] = 0;
        }
    }
}

/* Steps the talk face at set frames of the event. */
void func_8010E72C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0, 0);
        actor[0xA]++;
    }
    if (Scene_shot == 2) {
        if (Scene_cue_time == 0x64) {
            actor[0xD]++;
        } else if (Scene_cue_time == 0x118) {
            actor[0xD] = 0;
        }
    }
}

/* Steps the talk face at set frames of the event. */
void func_8010E7C0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0, 0);
        actor[0xA]++;
    }
    if (Scene_shot == 2) {
        if (Scene_cue_time == 0x1e) {
            actor[0xD]++;
        } else if (Scene_cue_time == 0x8c) {
            actor[0xD] = 0;
        }
    }
}

/* Starts animation 0 once and lets it run. */
void func_8010E854(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Entry: runs the mode routine. */
void Shot00_main(u8 *obj) {
    Shot00_mode_tbl[obj[0x8]](obj);
}

extern u8 D_8011B5F0[];
void ApplyMatrix();
s32 VectorNormal();
void Obj_model_set();
void func_8010F1F4();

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

extern Kind_80109AA8 D_8011B4BC[];
#define KINDS_80109AA8 D_8011B4BC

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
    ((void (*)(void *))func_8010F1F4)(shot);
    ((void (**)(void *))&D_8011B5F0)[KINDS_80109AA8[shot->kind].routine](shot);
}
#undef KINDS_80109AA8

void func_8010F1F4(u8 *actor);
void func_8010F3B8(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void func_8010F29C(void *);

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

extern ShotKind_8011B998 D_8011B4C0[];
extern void (*D_8011B5F8[])(void *);
extern void (*D_8011B600[])(void *);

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

#define KIND_8011B998 D_8011B4C0[shot->opts]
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
                D_8011B600[KIND_8011B998.handler](shot);
                Shot_free((s32)shot);
            }
        } else {
            D_8011B600[KIND_8011B998.handler](shot);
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
        func_8010F29C(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        D_8011B600[KIND_8011B998.handler](shot);
        Shot_free((s32)shot);
        return;
    }
    func_8010F1F4((u8 *)shot);
    func_8010F3B8((u8 *)shot);
    D_8011B5F8[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

/* Does nothing. */
void Shot00_mode2(EVE_WORK *work) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F104(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F128(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

/* Does nothing. */
void func_8010F158(EVE_WORK *work) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F160(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

void func_8010F34C();

/* Has no code of its own: only calls func_8010F34C. */
void func_8010F1B4(void) {
    func_8010F34C();
}

void func_8010F34C();

/* Has no code of its own: only calls func_8010F34C. */
void func_8010F1D4(void) {
    func_8010F34C();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_8011B4DB[];
extern u8 D_8011B4DD[];
/* Test this part's hit box using its table entry. */
void func_8010F1F4(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        actor + 0x14, D_8011B4DB[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_8011B4DD[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the model along its velocity and rebuilds its matrix. */
void func_8010F29C(void *arg) {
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
void func_8010F34C(actor)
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

extern u8 D_8011B608[][2];

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_8010F3B8(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_8011B608[i][0];
        v = D_8011B608[i][1];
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

extern u8 D_8011B61C[], D_8011B628[];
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
            hazard->u = D_8011B61C[0];
            hazard->v = D_8011B61C[1];
        } else {
            hazard->u = D_8011B628[0];
            hazard->v = D_8011B628[1];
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
extern u8 D_8011B61D[], D_8011B629[];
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
            M2C_FIELD(actor, u8 *, 0x96) = D_8011B61C[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011B61D[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_8011B628[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011B629[frame * 2];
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
void func_8010F9CC(u8 *work, u8 *spawned);
void func_8010FA0C(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(u8 *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work[0xF] & 1) {
            func_8010F9CC(work, effect);
        } else {
            func_8010FA0C(work, effect);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

/* Sets up the effect as a blast (kind 0x80, variant 0x42) at the shot's position. */
void func_8010F9CC(u8 *work, u8 *effect) {
    typedef struct { s16 x, y, z, w; } Pos_801209F8;
    effect[0] = 7;
    effect[2] = 0x80;
    effect[3] = 0x42;
    *(Pos_801209F8 *)(effect + 0x38) = *(Pos_801209F8 *)(work + 0x14);
}

/* Sets up the effect as a puff (kind 0x83) at the x and z of the shot, at height -1. */
void func_8010FA0C(u8 *work, u8 *effect) {
    effect[0] = 3;
    effect[2] = 0x83;
    effect[3] = 0;
    *(s16 *)(effect + 0x1C) = *(u16 *)(work + 0x14);
    *(s16 *)(effect + 0x1E) = -1;
    *(s16 *)(effect + 0x20) = *(u16 *)(work + 0x18);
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

ActorVector func_8011010C(u8 *actor);
void func_801102A4(u8 *actor);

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
        *(ActorVector *)(actor + 0xA4) = func_8011010C(actor);
        Sound_call2(0xF1, actor + 0x14);
    } else {
        func_801102A4(actor);
    }
}

void func_801101EC();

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
    extern s32 D_8011B64C[], D_8011B640[];
    Actor_80110438 *actor = arg;
    Vec32_80110438 *fixed;
    Vec16_80110438 *pos;
    Vec16_80110438 heading;
    Vec16_80110438 target;
    s32 hit;

    hit = ((s32 (*)(void *))func_80049C24)(actor);
    if (hit != 0) {
        ((void (*)(s32, s32))Map_break_hit)(hit, D_8011B64C[actor->kind]);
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
        target = ((Vec16_80110438 (*)(void *))func_8011010C)(actor);
        heading = ((Vec16_80110438 (*)(void *, void *, s32, s32))Vec_turn_toward)(&target, &actor->heading, 0x32, 0xFFFB10B);
        actor->heading = heading;
        actor->speedX = (heading.x * 25) >> 2;
        actor->speedY = (heading.y * 25) >> 2;
        actor->speedZ = (heading.z * 25) >> 2;
        actor->fixed.x += actor->speedX << 8;
        actor->fixed.y += actor->speedY << 8;
        actor->fixed.z += actor->speedZ << 8;
        ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, pos);
        ((void (*)(void *))func_801101EC)(actor);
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
            D_8011B640[actor->kind] | 0x49000000, 0, 0x80);
    }
    actor->hitFlags = 0;
}

void func_80110540(u8 *actor);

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
        func_80110540(actor);
    }
}

extern s16 Player_pos_y;
extern s16 Player_pos_z;

/* Returns the unit vector from the actor towards the camera point. */
ActorVector func_8011010C(u8 *actor) {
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

void func_801101EC(u8 *actor) {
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

extern LeapSpark D_8011B668[24];

/* Leaper in flight: draws its ring of 24 sparks. Each spark lives for 16
 * frames from its own start frame, closing in on the body while it turns
 * and brightens. When a spark ends, one pending step is used up. */
void func_801102A4(u8 *actor) {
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
        if (D_8011B668[i].start < frame && frame < D_8011B668[i].start + 0x10) {
            prim = Sprite_queue_alloc();
            frame = *(s32 *)(actor + 0xCC) - D_8011B668[i].start;
            angle = (D_8011B668[i].angle + frame * 0x18) & 0xFFF;
            rise = D_8011B668[i].height - frame * (D_8011B668[i].height / 16);
            radius = D_8011B668[i].radius - frame * (D_8011B668[i].radius / 16);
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
        if (frame == D_8011B668[i].start + 0x10) {
            actor[0xB]--;
            *(u16 *)(actor + 0x98) += 8;
        }
    }
}

/* Draws the 24 leap sparks. Each one waits for its start frame, growing
 * slowly; for the 16 frames after that it grows at half the rate and fades.
 * A spark that reaches its last frame is counted off. */
void func_80110540(u8 *actor) {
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
        if (*(u32 *)(actor + 0xCC) < D_8011B668[i].start + 0x10) {
            prim = Sprite_queue_alloc();
            if (*(u32 *)(actor + 0xCC) < D_8011B668[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = D_8011B668[i].angle;
                rise = (D_8011B668[i].height / 16) * *(u32 *)(actor + 0xCC);
                radius = (D_8011B668[i].radius / 16) * *(u32 *)(actor + 0xCC);
            } else {
                elapsed = *(u32 *)(actor + 0xCC) - D_8011B668[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = D_8011B668[i].angle;
                rise = D_8011B668[i].start * (D_8011B668[i].height / 16);
                radius = D_8011B668[i].start * (D_8011B668[i].radius / 16);
                rise += elapsed * (D_8011B668[i].height / 32);
                radius += elapsed * (D_8011B668[i].radius / 32);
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
        if (*(u32 *)(actor + 0xCC) == D_8011B668[i].start + 0x10) {
            actor[0xB]--;
        }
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

extern TextureOffset D_8011B728[], D_8011B740[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 func_801112BC(ThrownObject *);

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
        object->u = D_8011B740[object->frame].u;
        object->v = D_8011B740[object->frame].v;
    } else {
        object->u = D_8011B728[object->frame].u;
        object->v = D_8011B728[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801112BC(object)) {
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
void func_8011164C(ThrownObject *object, void *request);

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
            func_8011164C(obj, effect);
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
        obj->u = D_8011B740[obj->frame].u;
        obj->v = D_8011B740[obj->frame].v;
    } else {
        obj->u = D_8011B728[obj->frame].u;
        obj->v = D_8011B728[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (func_801112BC(obj)) {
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
        obj->u = D_8011B740[obj->frame].u;
        obj->v = D_8011B740[obj->frame].v;
    } else {
        obj->u = D_8011B728[obj->frame].u;
        obj->v = D_8011B728[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        func_8011164C(obj, work);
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
        func_8011164C(obj, effect); \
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
            obj->u = D_8011B740[obj->frame].u;
            obj->v = D_8011B740[obj->frame].v;
        } else {
            obj->u = D_8011B728[obj->frame].u;
            obj->v = D_8011B728[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    func_801112BC(obj);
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
        M2C_FIELD(actor, u8 *, 0x96) = D_8011B740[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011B740[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_8011B728[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011B728[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void func_8004AC8C(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Moves a thrown object against the map and handles what it touched. On the floor it stops
   if its vertical speed is 0xA00 or less, else bounces at five eighths of it with half the
   sideways speed. A touch makes sound 0xB3 and a puff (effect 0x83) with the object's picture.
   In stage 0x0B, on the floor at height -1, it instead frees the object with Pl_shot_free,
   plays sound 0x102 and spawns effect 0x19. Returns 1 once it has stopped. */
s16 func_801112BC(ThrownObject *object) {
    extern s8 Game_stage_no;
    s16 landed = 0;
    s32 touched = func_8004B414(object);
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
            if (Game_stage_no == 0xB && object->pos.y == -1) {
                Pl_shot_free(object);
                Sound_call2(0x102, &object->pos);
                effect = Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                Effect19_fill(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (Game_stage_no != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = Effect_alloc();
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
void func_8011164C(ThrownObject *object, void *request) {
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
void Shot10_main(u8 *obj) {
    Shot10_mode_tbl[obj[0x8]](obj);
}

extern u8 *Scene_actors;
extern s32 D_8011B778[];

// Take over the owner's place, set up the matrix and scale it.
void Shot10_init(u8 *actor) {
    u8 *owner = Scene_actors;

    *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (owner + 0x14);
    *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (owner + 0x1C);
    actor[0] |= 6;
    Obj_model_set((s32) actor, 0);
    *(s32 *) (actor + 0xB4) = 0x808080;
    *(s32 *) (actor + 0x78) = 0;
    *(s32 *) (actor + 0x8C) = 0x1000;
    *(s32 *) (actor + 0x90) = 0;
    *(s32 *) (actor + 0x94) = 0x1000;
    *(s32 *) (actor + 0x98) = 0;
    *(s32 *) (actor + 0x9C) = 0x1000;
    *(s32 *) (actor + 0xA0) = 0;
    *(s32 *) (actor + 0xA4) = 0;
    *(s32 *) (actor + 0xA8) = 0;
    actor[8]++;
    ScaleMatrix(actor + 0x8C, D_8011B778);
    *(EffectVecS *) (actor + 0xAC) = *(EffectVecS *) (actor + 0x14);
}

#include "stage_w5_copy_8011f3dc.h"

/* Takes over the position of the followed object. */
void Shot10_play(u8 *actor) {
    u8 *source = Scene_actors;

    *(Pair_8011F3DC *)(actor + 0x14) = *(Pair_8011F3DC *)(source + 0x14);
    *(Rect_8011F3DC *)(actor + 0x1C) = *(Rect_8011F3DC *)(source + 0x1C);
    *(s16 *)(actor + 0x58) = 0;
    *(Pair_8011F3DC *)(actor + 0xAC) = *(Pair_8011F3DC *)(actor + 0x14);
}

#include "stage_home_vec.h"

/* Snaps to the owner's position and jitters the drawn copy sideways. */
void Shot10_mode2(u8 *work) {
    extern u8 *Scene_actors;
    u8 *owner = Scene_actors;

    *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(owner + 0x14);
    *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(owner + 0x1C);
    work[0xC] ^= 1;
    *(HomeShortVec *)(work + 0xAC) = *(HomeShortVec *)(work + 0x14);
    if (work[0xC] & 1) {
        *(u16 *)(work + 0xAC) += 8;
    } else {
        *(u16 *)(work + 0xAC) -= 8;
    }
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011BB84[])();

void Shot12_main(u8 *actor) {
    D_8011BB84[actor[3]](actor, actor + 0xcc);
}

extern ActorFixed D_80100284;
extern void (*D_8011BB98[])(void *, s32);
extern void RotMatrixYXZ(void *, void *);
extern void ScaleMatrix(void *, s32 *);

// Keep the previous pose, run the state handler and rebuild the matrix.
void func_80111970(u8 *actor, s32 arg1) {
    ActorFixed scale = D_80100284;

    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x5C) = *(EffectVecS *) (actor + 0x54);
    D_8011BB98[actor[8]](actor, arg1);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *) &scale);
    *(EffectVecS *) (actor + 0xAC) = *(EffectVecS *) (actor + 0x14);
    func_80051B68((UpdateActor *) actor, 1, -1, 0);
}

/* Sets up the pair of attached parts, or the single one in area 13. */
void func_80111A9C(u8 *work, u8 *record) {
    extern s8 Game_stage_no;
    void Obj_model_set_extra(u8 *, s32);
    u8 *part;

    work[0] |= 6;
    if (Game_stage_no == 0xD) {
        Obj_model_set_extra(work, 0);
    } else {
        Obj_model_set((s32)work, 0);
    }
    *(s32 *)(work + 0xB4) = 0x808080;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)record = 0;
    *(u16 *)(record + 2) = *(u16 *)(work + 0x16);
    *(s16 *)(work + 0x44) = 0;
    *(s16 *)(work + 0x46) = 0;
    *(s16 *)(work + 0x48) = 0;
    part = Effect_alloc();
    if (part != NULL) {
        part[0] = 1;
        part[2] = 0x15;
        part[3] = 0;
        part[0xC] = work[1];
        part[6] |= 0x20;
        part[0xD] = 0;
    }
    part = Effect_alloc();
    if (part != NULL) {
        part[0] = 1;
        part[2] = 0x15;
        part[3] = 1;
        part[0xC] = work[1];
        part[6] |= 0x20;
    }
    work[8]++;
}

extern s16 Sin64_tbl[];
extern u8 Scene_work[];

/* Bobs in place, then rises and turns as the scene timer advances. */
void func_80111BB4(u8 *work, u16 *bob) {
    u8 *scene = Scene_work;

    switch (work[9]) {
    case 0:
        *(s16 *)(work + 0x16) = bob[1] + ((Sin64_tbl[bob[0] & 0x3F] * 5) >> 12);
        bob[0]++;
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        break;
    case 1:
        work[0xC] = 1;
        *(s16 *)(work + 0x16) = bob[1];
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        work[9]++;
    case 2:
        if (*(s16 *)(work + 0x44) < 0x190) {
            *(s16 *)(work + 0x44) += 8;
        }
        if ((u32)(*(s32 *)(scene + 0x10) - 0x14) < 0x64) {
            *(u16 *)(work + 0x56) += 8;
        } else if (*(s32 *)(scene + 0x10) == 0x78) {
            work[9]++;
        }
        break;
    case 3:
        if (*(s16 *)(work + 0x44) < 0x300) {
            *(s16 *)(work + 0x44) += 0x10;
        }
        break;
    }
    Obj_move_by_heading((NpcActor *)work, *(s16 *)(work + 0x44), 0, 0);
    Vec_fixed_to_short(work + 0x1C, work + 0x14);
}

extern void (*D_8011BBA0[])(void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void func_8011250C(void *, void *);

/* Saves the pose, runs the routine and builds the scaled rotation matrix. */
void func_80111D44(UpdateActor *actor) {
    ActorFixed scale = D_80100284;
    u8 *work;
    u8 *matrix;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0xCC;
    D_8011BBA0[actor->routine](actor, work);
    matrix = (u8 *)actor + 0x8C;
    RotMatrixYXZ((u8 *)actor + 0x54, matrix);
    ScaleMatrix(matrix, (s32 *)&scale);
    *(ActorVector *)((u8 *)actor + 0xAC) = actor->pos;
    func_80051B68(actor, 1, -1, 0);
    func_8011250C(actor, work);
    *(s32 *)((u8 *)actor + 0xBC) = 0;
    *(s32 *)((u8 *)actor + 0xC4) = 0;
}

#include "stage_w4_spawn_fx.h"
void *func_80109CB0();
void func_801123C0(u8 *, u8 *);
extern u8 D_8011B788[];
extern u8 D_8011B9EC[];

/* Sets up the actor's work area and spawns its two helpers. */
void func_80111E90(u8 *actor, u8 *work) {
    SpawnFx *fx;
    u8 *points[2];

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0x44) = 0x100;
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s32 *)(work + 0x10) = *(s16 *)(actor + 0x44) << 16;
    *(s32 *)(work + 0x14) = *(s16 *)(actor + 0x48) << 16;
    *(s32 *)(work + 0x20) = *(s16 *)(actor + 0x56) << 16;
    if (actor[3] == 1) {
        *(u8 **)(work + 0x2C) = D_8011B788;
    } else {
        *(u8 **)(work + 0x2C) = D_8011B9EC;
    }
    func_801123C0(actor, work);
    *(s32 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC8) = 0;
    fx = (SpawnFx *)Effect_alloc();
    if (fx != 0) {
        fx->active = 1;
        fx->type = 0x15;
        fx->param = 0;
        fx->owner = actor[1];
        fx->flags |= 0x20;
        fx->slot = 0;
    }
    fx = (SpawnFx *)Effect_alloc();
    if (fx != 0) {
        fx->active = 1;
        fx->type = 0x15;
        fx->param = 1;
        fx->owner = actor[1];
        fx->flags |= 0x20;
    }
    points[0] = points[1] = actor + 0x14;
    *(s32 *)(work + 0x28) = func_80109CB0(actor, 2, actor + 0x14);
    actor[9] = 0;
    actor[8]++;
}

extern u16 Game_stage_vars;
extern s16 D_8011BBB8[];

typedef struct { s16 x, y, z, pad; } Vec16_80112004;
typedef struct { s32 x, y, z, pad; } Vec32_80112004;

typedef struct {
    s16 jump, x, z, angle;
    u16 time;
    s16 next;
} Step_80112004;

typedef struct {
    Vec32_80112004 fixed;
    Vec16_80112004 prevPos;
    Vec32_80112004 prevFixed;
} Place_80112004;

typedef struct {
    u8 pad0[0xC];
    u8 flags;
} Owner_80112004;

typedef struct {
    u8 pad0[4];
    s16 timer;
    s16 nextX, nextZ, nextAngle, link;
    u8 padE[2];
    s32 speedX, speedZ, accelX, accelZ;
    s32 angle, turn;
    Owner_80112004 *owner;
    Step_80112004 *step;
} Move_80112004;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_80112004 pos;
    Vec32_80112004 fixed;
    Vec16_80112004 prevPos;
    Vec32_80112004 prevFixed;
    s16 forward, up, side, pad4A;
    u8 pad4C[8];
    Vec16_80112004 rot;
    u8 pad5C[0xBC - 0x5C];
    s32 hitA;
    u8 padC0[4];
    s32 hitB;
} Actor_80112004;

#define actor ((Actor_80112004 *)arg0)
#define move ((Move_80112004 *)arg1)
#define place ((Place_80112004 *)&Player_pos_fixed)
/* Drives along a list of steps. A step with a jump moves the actor and the
   player together by the same distance. Hits on either side shake the camera
   and take life from the player's side; at half life the owner is told. */
void func_80112004(void *arg0, void *arg1) {
    extern Step_80112004 D_8011BB48[];
    s32 damageA = 0;
    s32 damageB = 0;
    s32 dx;
    s32 dz;
    s16 link;
    Vec32_80112004 *fixed;
    Vec32_80112004 *prevFixed;

    if (--move->timer <= 0) {
        if (move->timer == 0) {
            move->speedX = move->nextX << 16;
            move->speedZ = move->nextZ << 16;
            move->angle = move->nextAngle << 16;
            link = move->link;
            if (link < 0) {
                if (link != -1) {
                    move->step = &D_8011BB48[link & 0x7F];
                }
            } else {
                move->step++;
            }
        }
        if (move->step->jump != 0) {
            dx = (move->step->x - actor->pos.x) << 16;
            dz = (move->step->z - actor->pos.z) << 16;
            actor->fixed.x += dx;
            actor->fixed.z += dz;
            actor->prevFixed.x += dx;
            actor->prevFixed.z += dz;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->prevFixed, &actor->prevPos);
            fixed = &place->fixed;
            fixed->x += dx;
            fixed->z += dz;
            prevFixed = &place->prevFixed;
            prevFixed->x += dx;
            prevFixed->z += dz;
            ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, (u8 *)fixed - 8);
            ((void (*)(void *, void *))Vec_fixed_to_short)(prevFixed, &place->prevPos);
            move->step++;
        }
        ((void (*)(void *, void *))func_801123C0)(actor, move);
    }
    move->speedX += move->accelX;
    actor->forward = move->speedX >> 16;
    move->speedZ += move->accelZ;
    actor->side = move->speedZ >> 16;
    move->angle += move->turn;
    actor->rot.y = move->angle >> 16;
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward, 0, actor->side);
    if (actor->routine == 0 && ((u32 (*)(void *, void *))Vec_distance_xz)(&actor->pos, (void *)&D_8011BBB8) < 0x40) {
        move->step = D_8011BB48;
        if (move->step->jump != 0) {
            move->timer = D_8011BB48[0].time;
        } else {
            ((void (*)(void *, void *))func_801123C0)(actor, move);
        }
        actor->routine++;
    }
    if ((actor->hitA & 0xFFFFFF) && (actor->hitA & 0x1C000000)) {
        damageA = actor->hitA & 0xFFFFFF;
    }
    if ((actor->hitB & 0xFFFFFF) && (actor->hitB & 0x1C000000)) {
        damageB = actor->hitB & 0xFFFFFF;
    }
    if (damageA < damageB) {
        damageA = damageB;
    }
    if (damageA != 0 && *(u16 *)&Game_stage_vars == 0) {
        ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x400, 0x2800, &actor->pos);
        *(s16 *)&D_800C1B6C -= damageA;
        if (*(s16 *)&D_800C1B6C < 0) {
            *(s16 *)&D_800C1B6C = 0;
        }
        if (*(s16 *)&D_800C1B6C <= *(s16 *)&D_800C1B6E / 2) {
            move->owner->flags |= 1;
        }
    }
}
#undef actor
#undef move
#undef place

/* Work out the per-frame steps toward the next key pose. */
void func_801123C0(u8 *actor, u8 *move) {
    s16 *key = *(s16 **)(move + 0x2C);
    s32 turn;

    *(s16 *)(move + 4) = key[4];
    *(s16 *)(move + 6) = key[1];
    *(s16 *)(move + 8) = key[2];
    *(s16 *)(move + 0xA) = key[3];
    *(s16 *)(move + 0xC) = key[5];
    *(s32 *)(move + 0x18) = ((*(s16 *)(move + 6) - *(s16 *)(actor + 0x44)) << 16) / *(s16 *)(move + 4);
    *(s32 *)(move + 0x1C) = ((*(s16 *)(move + 8) - *(s16 *)(actor + 0x48)) << 16) / *(s16 *)(move + 4);
    turn = (*(s16 *)(move + 0xA) - *(s16 *)(actor + 0x56)) & 0xFFF;
    if (turn > 0x800) {
        turn -= 0x1000;
    }
    if (turn < -0x800) {
        turn = 0x1000 - turn;
    }
    *(s32 *)(move + 0x24) = (turn << 16) / *(s16 *)(move + 4);
}

/* Draws the two shadows under the carried object. */
void func_8011250C(void *actor, void *part) {
    typedef struct { s16 x, y, z, pad; } SVec8011250C;
    u8 *work = actor;
    u8 *data = part;

    if (work[0] & 1) {
        *(SVec8011250C *)(data + 0x38) = *(SVec8011250C *)(work + 0x14);
        *(SVec8011250C *)(data + 0x30) = *(SVec8011250C *)(data + 0x38);
        *(u16 *)(data + 0x3A) -= 0x280;
        Hit_sphere_add(data + 0x30, 0x100, 0, 0, work[1], (s32 *)(work + 0xBC), 0x2000000, 0, 0);
        Hit_sphere_add(data + 0x38, 0x60, 0, 0, work[1], (s32 *)(work + 0xC4), 0x2000000, 0, 0);
    }
}

extern void (*D_8011BBA8[])(u8 *, u16 *);

/* Bobs the actor on a sine wave, rebuilds its matrix and draws it. */
void func_80112608(u8 *actor, u16 *bob) {
    ActorFixed scale = D_80100284;

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8011BBA8[actor[8]](actor, bob);
    *(u16 *)(actor + 0x16) = bob[1] + ((Sin64_tbl[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    func_80051B68((UpdateActor *)actor, 1, -1, 0);
}

extern s8 Game_stage_no;
void Obj_model_set_extra(u8 *, s32);
extern u8 D_8011BBC0[];

/* Sets up the actor and its float height, choosing the palette by area. */
void func_801127A0(u8 *actor, u16 *bob) {
    actor[0] |= 6;
    if (Game_stage_no == 0xD) {
        Obj_model_set_extra(actor, 0);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(u8 **)(actor + 0x10) = D_8011BBC0;
    actor[0xC] = 0;
    actor[0xE] = 1;
    bob[0] = 0;
    bob[1] = *(u16 *)(actor + 0x16);
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[9] = 0;
    actor[8]++;
}

RODATA_WORDS(D_80100278, "0xF448F76B, 0xF510F2B8, 0x0000F254");
RODATA_WORDS(D_80100284, "0x00000200, 0x00000200, 0x00000200");
void Sce_flag_on();
s32 func_80052528();

typedef struct {
    u16 posX, posY, posZ, angle;
    u8 stage, area, entry;
} Exit_8011285C;

typedef struct {
    u8 pad0[0xBD];
    u8 flags;
    u8 padBE[0x184 - 0xBE];
    void *target;
} Player_8011285C;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[3];
    s8 kind;
    s8 done;
} Actor_8011285C;

typedef struct {
    s16 posX, posY, posZ;
    u8 pad6[4];
    s16 angle;
    u8 stage, mode, area, entry, effect, sound;
} Request_8011285C;

/* Run a talk spot: hold the player, show its message, wait for the answer, then set its flag and leave through its exit. */
void func_8011285C(Actor_8011285C *actor) {
    extern s32 D_8011BBCC[];
    extern s32 D_8011BBE0[];
    extern Exit_8011285C *D_8011BC18[];
    extern s32 D_8011BC2C[];
#define REQUEST ((Request_8011285C *)&Area_change_pos)
    Player_8011285C *player = (Player_8011285C *)&Player_work;
    s32 message = D_8011BBCC[actor->kind];
    s32 doneFlag = D_8011BBE0[actor->kind];
    s32 testFlag = D_8011BC2C[actor->kind];
    Exit_8011285C *exit;

    switch (actor->step) {
    case 0:
        if (player->target == actor) {
            player->target = 0;
            player->flags |= 0x40;
            actor->step++;
        }
        break;
    case 1:
        if (message != 0x7FFFFFFF) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, message);
        }
        actor->step++;
        break;
    case 2:
        if (message != 0x7FFFFFFF) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                if (testFlag != 0x7FFFFFFF) {
                    if (((s32 (*)(s32))Sce_flag_test)(testFlag) != 0) {
                        ((void (*)(s32))Screen_fade_start)(0xA);
                        actor->step = 3;
                    } else {
                        actor->done = 0;
                        actor->step = 4;
                    }
                } else {
                    actor->step = 4;
                }
            }
        } else {
            if (testFlag != 0x7FFFFFFF) {
                if (((s32 (*)(s32))Sce_flag_test)(testFlag) != 0) {
                    ((void (*)(s32))Screen_fade_start)(0xA);
                    actor->step = 3;
                } else {
                    actor->done = 0;
                    actor->step = 4;
                }
            } else {
                actor->step = 4;
            }
        }
        break;
    case 3:
        if (*(s16 *)&Screen_fade_state == 0) {
            actor->step++;
        }
        break;
    case 4:
        player->flags &= ~0x40;
        actor->step++;
        break;
    case 5:
        if (doneFlag != 0x7FFFFFFF) {
            if (testFlag == 0x7FFFFFFF || ((s32 (*)(s32))Sce_flag_test)(testFlag) != 0) {
                ((void (*)(s32))Sce_flag_on)(doneFlag);
            }
        }
        if (actor->done == 1) {
            exit = D_8011BC18[actor->kind];
            if ((s32)exit != 0x7FFFFFFF) {
                REQUEST->stage = exit->stage;
                REQUEST->area = exit->area;
                REQUEST->entry = exit->entry;
                REQUEST->posX = exit->posX;
                REQUEST->posY = exit->posY;
                REQUEST->posZ = exit->posZ;
                REQUEST->angle = exit->angle;
                REQUEST->mode = 0;
                REQUEST->sound = 0xFF;
                if (actor->kind == 4) {
                    REQUEST->effect = 0xFF;
                } else {
                    REQUEST->effect = 2;
                }
            }
            ((void (*)(void *))func_80052528)(actor);
            ((void (*)(void *))Shot_free)(actor);
        } else {
            actor->done = 1;
            actor->step = 0;
        }
        break;
    }
}
#undef REQUEST

extern void (*D_8011BBB0[])(u8 *, s32);

/* Saves the previous transform, runs the state and rebuilds the matrix. */
void func_80112B00(u8 *actor, s32 arg1) {
    ActorFixed scale = D_80100284;

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8011BBB0[actor[8]](actor, arg1);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
}

/* Bobs the actor up and down, or holds it, and updates its fixed position. */
void func_80112C18(u8 *actor, u16 *bob) {
    if (*(s8 *)(actor + 0xC) == 0) {
        *(u16 *)(actor + 0x16) = bob[1] + (Sin64_tbl[bob[0] & 0x3F] * 5 >> 12);
        bob[0]++;
    } else {
        *(u16 *)(actor + 0x16) = bob[1];
    }
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
}

extern void (*Shot20_mode_tbl[])();
void func_80113120(u8 *actor);
void func_801131F0(u8 *actor);

void Shot20_main(u8 *actor) {
    if (actor[8] != 0) {
        func_80113120(actor);
    }
    Shot20_mode_tbl[actor[8]](actor);
    func_801131F0(actor);
}

extern u8 D_8011BC40[];
extern u8 D_8011BC4C;
extern u8 D_8011BC4D;
// Sets up the projectile: trail points, colours and velocity from its facing.
void Shot20_init(u8 *actor) {
    UpdateActor *a = (UpdateActor *)actor;
    s32 unused[4];

    *(u8 **)(actor + 0x78) = D_8011BC40;
    *(s32 *)(actor + 0x88) = 0x3DC8002A;
    *(s32 *)(actor + 0x8C) = 0x2E808080;
    actor[0] |= 2;
    a->fixed.x = a->pos.x << 16;
    a->fixed.y = a->pos.y << 16;
    a->fixed.z = a->pos.z << 16;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC8) = 0;
    *(u16 *)(actor + 0x90) = a->pos.x;
    *(u16 *)(actor + 0x92) = a->pos.y;
    *(u16 *)(actor + 0x94) = a->pos.z;
    a->prevFixed = a->fixed;
    a->prevPos = a->pos;
    *(ActorVector *)(actor + 0xCC) = a->pos;
    *(ActorVector *)(actor + 0xD4) = *(ActorVector *)(actor + 0xCC);
    *(ActorVector *)(actor + 0xDC) = *(ActorVector *)(actor + 0xD4);
    *(ActorVector *)(actor + 0xE4) = *(ActorVector *)(actor + 0xDC);
    *(ActorVector *)(actor + 0xEC) = *(ActorVector *)(actor + 0xE4);
    actor[0x96] = D_8011BC4C;
    actor[0x97] = D_8011BC4D;
    *(s16 *)(actor + 0x98) = 0x64;
    *(s16 *)(actor + 0x44) = (u32)(-rsin(a->rot.y) * 5) >> 1;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = (u32)(-rcos(a->rot.y) * 5) >> 1;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x50) = 0;
    actor[0xA] = 0;
    actor[0xB] = 0xB4;
    *(s16 *)(actor + 0x7C) = 0;
    actor[8]++;
    func_801131F0(actor);
}

#include "stage_vec_112f18.h"
void func_80113324();
void func_8011325C(u8 *actor);

/* Records the trail, homes on the target and expires the missile. */
void Shot20_play(u8 *actor) {
    *(SVec112F18 *)(actor + 0xEC) = *(SVec112F18 *)(actor + 0xE4);
    *(SVec112F18 *)(actor + 0xE4) = *(SVec112F18 *)(actor + 0xDC);
    *(SVec112F18 *)(actor + 0xDC) = *(SVec112F18 *)(actor + 0xD4);
    *(SVec112F18 *)(actor + 0xD4) = *(SVec112F18 *)(actor + 0xCC);
    *(SVec112F18 *)(actor + 0xCC) = *(SVec112F18 *)(actor + 0x14);
    *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 8;
    *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 8;
    *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 8;
    *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
    *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
    *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
    *(u16 *)(actor + 0x56) +=
        Vec_turn_step(actor + 0x14, D_800B5558, *(u16 *)(actor + 0x56) & 0xFFF, 0x40);
    *(u16 *)(actor + 0x44) = (u32)(-rsin(*(s16 *)(actor + 0x56)) * 5) >> 1;
    *(u16 *)(actor + 0x46) = 0;
    *(u16 *)(actor + 0x48) = (u32)(-rcos(*(s16 *)(actor + 0x56)) * 5) >> 1;
    if (--actor[0xB] == 0) {
        func_8011325C(actor);
        Shot_free(actor);
    } else {
        if (actor[0xB] < 0x9D) {
            if (++actor[0xA] >= 0xA) {
                actor[0xA] = 0;
                Sound_call2(0x14B, actor + 0x14);
            }
        }
        func_80113324(actor);
    }
}

#include "stage_w5_copy_80113120.h"
s32 func_80048EA4(u8 *, s32, s32, s32);

/* Ends the piece when it lands, otherwise keeps the old position. */
void func_80113120(u8 *actor) {
    s32 unused[4];

    if ((*(s32 *)(actor + 0xC4) & 0x1A000000) || func_80048EA4(actor + 0x14, 0, 0, 0xFFFF) < -0x10 ||
        *(s16 *)(actor + 0x7C) != 0 || *(u32 *)(actor + 0x80) <= 0xFFFF) {
        func_8011325C(actor);
        Shot_free(actor);
    } else {
        *(Rect_80113120 *)(actor + 0x34) = *(Rect_80113120 *)(actor + 0x1C);
        *(Pair_80113120 *)(actor + 0x2C) = *(Pair_80113120 *)(actor + 0x14);
    }
}

extern u8 **Shot_param_tbl;

/* Draws the actor's glow with the colour of its kind. */
void func_801131F0(u8 *actor) {
    Hit_sphere_add(actor + 0x14, 0x64, 0, 0x8000, actor[1], (s32 *)(actor + 0xC4),
                  Shot_param_tbl[actor[2]][9] | 0x04000000, 0, 0);
}

/* Spawns the pair of effects at the actor and scatters debris. */
void func_8011325C(u8 *actor)
{
    u8 *effect;

    effect = Effect_alloc();
    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x10;
        effect[3] = 0;
        effect[0xC] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x14);
    }
    effect = Effect_alloc();
    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x10;
        effect[3] = 1;
        effect[0xC] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x14);
    }
    func_80115068(1, 0, 8, (u16 *)(actor + 0x14));
}

/* Emits five textured strips between the actor's point pairs, one texture corner (u, v) each. */
void *Sprite_queue_alloc();

void func_80113324(u8 *actor) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;
    s32 offset;

    for (i = 0; i < 5; i++) {
        offset = (i + 1) * 2;
        u = (&D_8011BC4C)[offset];
        v = (&D_8011BC4D)[offset];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = *(s32 *)(actor + i * 8 + 0xCC);
        prim[4] = *(s32 *)(actor + i * 8 + 0xD0);
        row = v << 8;
        uv0 = u | 0x3DC80000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2A0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x64;
    }
}

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void func_80113410(u8 *actor) {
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
void func_8011349C(void *record) {
    u8 *piece = record;

    piece[0] |= 2;
    piece[8]++;
    ((void (*)(void *))func_80113410)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_801134D0(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void func_801134F0(u8 *obj) {
    D_8011BC60[obj[0x8]](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void func_8011352C(u8 *work) {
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
                func_801134F0(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void func_8011352C(u8 *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(u8 *effect) {
    if (effect[0x3] == 1) {
        func_801134F0(effect);
    } else if (effect[0x8] != 2) {
        func_8011352C(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
u8 *func_801136D4(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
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
            func_8011352C(work);
        }
    }
    return work;
}

extern void (*Effect05_mode_tbl[])();
extern void (*D_8011BC74[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect05_main(u8 *effect) {
    void (*handler)();

    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        handler = D_8011BC74[effect[3]];
    } else {
        handler = Effect05_mode_tbl[effect[8]];
    }
    handler();
}

/* Emitter: spawns one particle of its kind and variant when the counter is 0 and 16, then frees itself. */
void func_80113848(u8 *emitter) {
    u8 *particle;

    if (!(emitter[0xB] & 0xF)) {
        particle = Effect_alloc();
        particle[0] = 3;
        particle[2] = emitter[0xC];
        particle[3] = emitter[3];
        particle[0xC] = emitter[0xC];
        particle[0xD] = 1;
        particle[0xE] = emitter[0xE];
        *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C);
        *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
        *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20);
        if (*(s8 *)(particle + 0xE) == 7) {
            *(s32 *)(particle + 0x14) = 0x3D48000E;
        } else {
            *(s32 *)(particle + 0x14) = 0x3D48002E;
        }
        *(s32 *)(particle + 0x18) = 0x2E000000;
        particle[0x22] = 0xA0;
        particle[0x23] = 0x60;
        *(s16 *)(particle + 0x24) = 0x10;
        if (particle[3] == 0) {
            particle[0xB] = 0x4E;
        } else {
            particle[0xB] = 0xF0;
        }
    }
    if (emitter[0xB] >= 0x10) {
        Effect_free(emitter);
    }
    emitter[0xB]++;
}

extern s32 D_8011BC7C[];

/* A particle's mode 0, run every frame: fades its colour in over the first 16 frames. Variant 0 also fades out
 * over the last 32. Byte 0xB counts the life down, then mode 1. */
void Effect05_init(void *arg0) {
    u8 *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a[3]) {
    case 0:
        c = a[0xB];
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - (D_8011BC7C[(s8)a[0xE]] << 2);
        }
        break;
    case 1:
        if (a[0xB] < 0xE1) {
            break;
        }
add:
        *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + (D_8011BC7C[(s8)a[0xE]] << 3);
        break;
    }
    a[0xB] = a[0xB] - 1;
    if (a[0xB] == 0) {
        a[8] = a[8] + 1;
    }
}

/* Mode 1: frees the effect. */
void Effect05_mode1(void) {
    ((void (*)())Effect_free)();
}

extern void (*D_8011BCAC[])();
extern void (*D_8011BC9C[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011BC9C[work[3]];
    } else {
        handler = D_8011BCAC[work[3]];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void func_80113ACC(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 8;
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20);
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void func_80113BC4(u8 *particle) {
    if ((s8)particle[0xE] > 0) {
        if ((s8)particle[0xE] % 3 == 0) {
            if (particle[0x22] < 0x80) {
                particle[0x22] += 0x20;
            }
        }
        M2C_FIELD(particle, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(particle, u16 *, 0x20) += rand() & 1;
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x24) += 1;
        }
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFDFDFE;
        particle[0xE]--;
    } else {
        Effect_free(particle);
    }
}

/* Variant 1 emitter: while its counter (byte 9) is a multiple of 16 it adds a particle a few
 * units off its position each frame; the counter rises by 0 to 3 and it frees itself at 0x30. */
void func_80113D00(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x10;
                *(s16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 1 particle: as the variant 0 one (rise, drift, grow, darken, free at the end of its
 * life) but it moves to the next picture (u in byte 0x22) only every sixth frame. */
void func_80113E24(void *particle) {
#define work ((u8 *)particle)

    if (*(s8 *)&work[0xE] > 0) {
        if (*(s8 *)&work[0xE] % 6 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        *(u16 *)(work + 0x1C) += ((s32 (*)(void))rand)() & 1;
        *(u16 *)(work + 0x20) += ((s32 (*)(void))rand)() & 1;
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 2) - (((s32 (*)(void))rand)() & 1);
        } else {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 1) - (((s32 (*)(void))rand)() & 1);
        }
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x24) += 1;
        }
        *(s32 *)(work + 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        ((void (*)(void *))Effect_free)(work);
    }
}
#undef work

/* Variant 2 emitter: while byte 0xF is 1 it adds large particles, up to 0x7F units off down x
 * and z, while its counter is a multiple of 8 (it rises by 0 to 3 a frame). It never frees
 * itself here. */
void func_80113F64(u8 *emitter) {
    u8 *particle;

    if (*(s8 *)(emitter + 0xF) == 1) {
        if (!(emitter[9] & 7)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x40 - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) - (rand() & 0x7F);
                *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) - (rand() & 0x7F);
                *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 0x3F) + 0xDC;
            }
        }
        emitter[9] += rand() & 3;
    }
}

/* Variant 2 particle: rises 10 to 17 units a frame, drifts down x and z, grows and darkens;
 * frees itself when its life (byte 0xE) runs out. */
void func_8011408C(u8 *particle) {
    s32 r;
    u16 y;

    if (M2C_FIELD(particle, s8 *, 0xE) > 0) {
        M2C_FIELD(particle, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(particle, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(particle, u16 *, 0x1E) - 0xA;
        M2C_FIELD(particle, u16 *, 0x1E) = y - r;
        particle[0xE]--;
        M2C_FIELD(particle, u16 *, 0x24) += 2;
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Variant 3 emitter: like the variant 0 one, but its particles are large, spread up to 0x3F
 * units and take their life and rising speed from the emitter's bytes 0xE and 0xF. */
void func_8011413C(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = (u8 *)Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = emitter[0xE] - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

#include "stage_fading_spark.h"

/* Variant 3 particle: rises by its speed plus 0 to 3, drifts down x and z, grows and darkens;
 * frees itself when its life runs out. */
void func_80114268(FadingSpark *particle) {
    if (particle->life > 0) {
        particle->x -= rand() & 3;
        particle->z -= rand() & 3;
        particle->y -= particle->speed + (rand() & 3);
        particle->life--;
        particle->size += 2;
        particle->color += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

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

/* Entry: runs the mode routine. */
void Effect10_main(u8 *obj) {
    Effect10_mode_tbl[obj[0x8]](obj);
}

extern u16 D_8011BCD0[][4];
extern u16 D_8011BCE8[][4];
extern u16 D_8011BD00[];
extern u16 D_8011BD18[][4];

/* Sets up a sparkle: collapsed matrix, and for the small kinds a path and sound. */
void Effect10_init(u8 *actor) {
    s32 param;

    actor[0] |= 2;
    if (actor[3] >= 2) {
        actor[8] = 3;
        switch (actor[3] - 2) {
        case 0:
        case 1:
            param = 0;
            break;
        case 2:
            param = 1;
            break;
        case 3:
            param = 0;
            actor[8] = 4;
            break;
        }
        Obj_model_set((s32)actor, (s32)&param);
        *(s32 *)(actor + 0x18) = 0x1000;
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x20) = 0x1000;
        *(s32 *)(actor + 0x24) = 0;
        *(s32 *)(actor + 0x28) = 0x1000;
        *(s16 *)(actor + 0x28) = 0;
        *(s16 *)(actor + 0x20) = 0;
        *(s16 *)(actor + 0x18) = 0;
        *(s32 *)(actor + 0x40) = 0x02808080;
    } else {
        *(u16 *)(actor + 0x30) = 0;
        *(u16 *)(actor + 0x2C) = D_8011BCD0[actor[3]][*(s8 *)(actor + 0xC)];
        *(u16 *)(actor + 0x2E) = D_8011BCE8[actor[3]][*(s8 *)(actor + 0xC)];
        if (actor[3] == 0) {
            *(u16 *)(actor + 0x32) = D_8011BD00[*(s8 *)(actor + 0xC)];
            *(u16 *)(actor + 0x34) = D_8011BD18[actor[3]][*(s8 *)(actor + 0xC)];
            *(u16 *)(actor + 0x36) = 0;
            Sound_call2(0x14F, actor + 0x38);
        }
        Obj_model_set((s32)actor, (s32)(actor + 3));
        *(s32 *)(actor + 0x18) = 0x1000;
        *(s32 *)(actor + 0x20) = 0x1000;
        *(s32 *)(actor + 0x28) = 0x1000;
        *(s32 *)(actor + 0x40) = 0x02808080;
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x24) = 0;
        *(s16 *)(actor + 0x28) = 0;
        *(s16 *)(actor + 0x20) = 0;
        *(s16 *)(actor + 0x18) = 0;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xB] = 0x20;
        actor[8]++;
    }
}

void RotMatrixY(s32, void *);

/* Updates a fading, growing ring and frees it when it is done. */
void Effect10_play(u8 *actor) {
    u8 *state = actor + 0x2C;
    u8 fade;
    s32 level;

    *(u16 *)(actor + 0x2C) += *(u16 *)(actor + 0x2E);
    *(u16 *)(actor + 0x30) += *(u16 *)(actor + 0x2C);
    if (actor[3] == 0) {
        *(u16 *)(actor + 0x32) += *(u16 *)(actor + 0x34);
        *(u16 *)(actor + 0x36) += *(u16 *)(actor + 0x32);
    } else {
        fade = actor[0xB];
        level = fade << 2;
        if (fade != 0) {
actor[0xB] = fade - 1;
}
        *(s32 *)(actor + 0x40) = 0x2000000 | (level << 16) | (level << 8) | level;
    }
    if (*(s16 *)(state + 0xA) < 0 || *(s16 *)state < 0) {
        Effect_free(actor);
        return;
    }
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = *(u16 *)(state + 4);
    *(s16 *)(actor + 0x20) = *(u16 *)(state + 0xA);
    RotMatrixY(++actor[9] << 7, actor + 0x18);
}

/* Mode 1: frees the effect. */
void Effect10_free(void) {
    ((void (*)())Effect_free)();
}

/* Grows and pulses the ring, then turns it. */
void Effect10_mode3(u8 *actor) {
    s32 size;
    s32 grow;
    s32 angle;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    grow = actor[0xA];
    if (grow == 0x80) {
        size = 0x80;
    } else {
        grow += 0x10;
        size = grow - actor[9];
        if (size >= 0x80) {
            size = 0x80;
        }
        actor[0xA] = size;
    }
    angle = (u8)++actor[9] * 128;
    switch (actor[3] - 2) {
    case 0:
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x300;
        *(s16 *)(actor + 0x20) = size * 12 + rsin(angle) / 32;
        break;
    case 1:
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x200;
        *(s16 *)(actor + 0x20) = size * 16 + rcos(angle) / 16;
        break;
    case 2:
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x300;
        break;
    }
    RotMatrixY(actor[9] << 7, actor + 0x18);
}

extern u8 D_8011BD30[];

/* Grow, spin and finally remove the piece. */
void Effect10_mode4(u8 *actor) {
    s32 count;
    s32 type;
    u8 size;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    actor[9]++;
    count = actor[9];
    type = actor[3] - 2;
    size = actor[0xA];
    switch (type) {
    case 0:
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x300;
        *(s16 *)(actor + 0x20) = size * 12;
        break;
    case 1:
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x200;
        *(s16 *)(actor + 0x20) = size << 4;
        break;
    case 2:
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x300;
        break;
    case 3:
        if ((u8)count >= 0x20) {
            Effect_free(actor);
            return;
        }
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x28) = 0x300;
        *(s16 *)(actor + 0x20) = D_8011BD30[actor[9]] << 4;
        break;
    }
    RotMatrixY(actor[9] << 7, actor + 0x18);
}

/* Counts down the fading spark and updates its colour. */
void Effect10_mode5(u8 *work) {
    u8 count;
    s32 low;
    work[9]++;
    count = --work[0xA];
    if (count == 0) {
        Effect_free(work);
    } else {
        low = count << 3;
        if (work[3] == 4) {
            *(u16 *)(work + 0x18) = *(u16 *)(work + 0x28) = (work[9] + 0xC) << 6;
        }
        *(s32 *)(work + 0x40) = (count << 19) | 0x2000000 | (count << 11) | low;
    }
}

/* Mode 1: frees the effect. */
void Effect10_mode6(void) {
    ((void (*)())Effect_free)();
}

void *Sprite_queue_alloc();
extern s32 (*Effect11_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect11_main(void *arg0) {
    u32 temp_v1;
    void *temp_v0;

    Effect11_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        temp_v0 = Sprite_queue_alloc();
        M2C_FIELD(temp_v0, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(temp_v0, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
        M2C_FIELD(temp_v0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0x34);
        M2C_FIELD(temp_v0, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x38);
        temp_v1 = M2C_FIELD(arg0, u32 *, 0x3C);
        M2C_FIELD(temp_v0, s32 *, 0x1C) = (s32) (temp_v1 & 0xFFFF);
        M2C_FIELD(temp_v0, u32 *, 0x24) = (u32) (temp_v1 >> 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x18) = (s32) M2C_FIELD(arg0, u16 *, 0x24);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect11_init(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    }
    M2C_FIELD(arg0, s16 *, 0x30) = 0x10;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect11_play(void *arg0) {
    u16 temp_v0;

    M2C_FIELD(arg0, u16 *, 0x1C) = (u16) (M2C_FIELD(arg0, u16 *, 0x1C) + M2C_FIELD(arg0, u16 *, 0x28));
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x2A) + M2C_FIELD(arg0, u16 *, 0x2E);
    M2C_FIELD(arg0, u16 *, 0x2A) = temp_v0;
    M2C_FIELD(arg0, u16 *, 0x1E) = (u16) (M2C_FIELD(arg0, u16 *, 0x1E) + temp_v0);
    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) + M2C_FIELD(arg0, u16 *, 0x2C));
    if ((s16) M2C_FIELD(arg0, u16 *, 0x2A) >= 0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

#include "stage_spark_80114fb4.h"

// Fades and moves one spark until its life runs out.
void Effect11_mode2(Spark80114FB4 *spark) {
    s32 shade;

    if (--spark->life == 0) {
        spark->routine++;
    }
    shade = spark->life << 3;
    spark->color = (((shade << 16)|0x2E000000)|(shade << 8))|shade;
    spark->x += spark->vx;
    spark->vy += spark->gravity;
    spark->y += spark->vy;
    spark->z += spark->vz;
}

/* Mode 1: frees the effect. */
void Effect11_mode3(void) {
    ((void (*)())Effect_free)();
}

#include "stage_burst_115270.h"
extern BurstA115270 D_8011BD6C[];
extern BurstB115270 D_8011BE0C[];

/* Scatters a full ring of pieces around a point. */
void func_80115068(s32 kind, s32 type, s32 count, u16 *pos) {
    s32 angle = rand() & 0xFFF;
    s32 step = 0x1000 / count;
    s32 i;
    u8 *piece;
    BurstA115270 *entry;

    for (i = 0; i < count; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x11;
            piece[3] = kind;
            piece[0xC] = type;
            *(s32 *)(piece + 0x18) = 0x2E808080;
            *(u16 *)(piece + 0x1C) = pos[0];
            *(u16 *)(piece + 0x1E) = pos[1];
            *(u16 *)(piece + 0x20) = pos[2];
            if (kind != 0) {
                entry = (BurstA115270 *)&D_8011BE0C[type];
                *(s32 *)(piece + 0x34) = ((BurstB115270 *)entry)->x8;
                *(s32 *)(piece + 0x38) = ((BurstB115270 *)entry)->xC;
                *(s32 *)(piece + 0x3C) = ((BurstB115270 *)entry)->x10;
            } else {
                entry = &D_8011BD6C[type];
                *(s32 *)(piece + 0x14) = entry->x8;
                piece[0x22] = entry->xC;
                piece[0x23] = entry->xD;
            }
            *(s16 *)(piece + 0x28) = rsin(angle) * entry->radius >> 12;
            *(s16 *)(piece + 0x2C) = rcos(angle) * entry->radius >> 12;
            *(u16 *)(piece + 0x2A) = entry->y;
            *(u16 *)(piece + 0x2E) = entry->vz;
            *(u16 *)(piece + 0x24) = entry->life;
        }
        angle += step + (rand() & 0x3F);
    }
}

/* Scatters a ring of pieces around a point, between two angles. */
void func_80115270(s32 kind, s32 type, s32 count, u16 *pos, s32 angle, s32 end) {
    s32 step = (end - angle) / count;
    s32 i;
    u8 *piece;
    BurstA115270 *entry;

    for (i = 0; i < count; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x11;
            piece[3] = kind;
            piece[0xC] = type;
            *(s32 *)(piece + 0x18) = 0x2E808080;
            *(u16 *)(piece + 0x1C) = pos[0];
            *(u16 *)(piece + 0x1E) = pos[1];
            *(u16 *)(piece + 0x20) = pos[2];
            if (kind != 0) {
                entry = (BurstA115270 *)&D_8011BE0C[type];
                *(s32 *)(piece + 0x34) = ((BurstB115270 *)entry)->x8;
                *(s32 *)(piece + 0x38) = ((BurstB115270 *)entry)->xC;
                *(s32 *)(piece + 0x3C) = ((BurstB115270 *)entry)->x10;
            } else {
                entry = &D_8011BD6C[type];
                *(s32 *)(piece + 0x14) = entry->x8;
                piece[0x22] = entry->xC;
                piece[0x23] = entry->xD;
            }
            *(s16 *)(piece + 0x28) = rsin(angle) * entry->radius >> 12;
            *(s16 *)(piece + 0x2C) = rcos(angle) * entry->radius >> 12;
            *(u16 *)(piece + 0x2A) = entry->y;
            *(u16 *)(piece + 0x2E) = entry->vz;
            *(u16 *)(piece + 0x24) = entry->life;
        }
        angle += step + (rand() & 0x3F);
    }
}

void *Obj_work_get(s8);
extern s8 Game_stage_no;
extern s32 (*D_8011BE48[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect15_main(void *arg0) {
    void *temp_a0;

    temp_a0 = Obj_work_get(M2C_FIELD(arg0, s8 *, 0xC));
    if ((Game_stage_no != 0xD) || (M2C_FIELD(temp_a0, s8 *, 0xC) != 0)) {
        D_8011BE48[M2C_FIELD(arg0, u8 *, 3)](arg0);
    }
}

/* Entry: runs the mode routine. */
void func_801154F4(u8 *obj) {
    D_8011BE54[obj[0x8]](obj);
}

// Resets the state bytes and the sixteen slots.
void func_80115530(u8 *actor) {
    u32 i = 0;
    u8 *slot = actor + 0x28;

    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[0xF] = 0;
    do {
        slot[0] = 0;
        slot[1] = 0;
        slot += 2;
    } while (++i < 0x10);
}

typedef struct { u8 flags; s8 frame; } TrailSlot80115570;
void func_80115780(void *, s32, s8);
extern s32 D_8011BE30[];
extern s32 D_8011BE40[];

/* Follows its owner and spawns the trail pieces behind it. */
void func_80115570(u8 *actor) {
    TrailSlot80115570 *slots = (TrailSlot80115570 *)(actor + 0x28);
    TrailSlot80115570 *slot;
    u8 *owner = Obj_work_get(*(s8 *)(actor + 0xC));
    s32 speed;
    u32 i;
    s32 mode;
    s32 state;

    mode = *(s8 *)(actor + 0xD);
    if (mode == 0) {
        state = owner[0] & 1;
    } else if (mode == 1) {
        state = *(s16 *)(owner + 0x44);
    } else {
        goto follow;
    }
    if (state == 0) {
        actor[8]++;
        return;
    }
follow:
    if (*(s8 *)(actor + 0xF) < 0x40) {
        actor[0xF]++;
    }
    *(u16 *)(actor + 0x1C) = *(u16 *)(owner + 0x14);
    *(u16 *)(actor + 0x1E) = *(u16 *)(owner + 0x16);
    *(u16 *)(actor + 0x20) = *(u16 *)(owner + 0x18);
    speed = D_8011BE30[*(s8 *)(actor + 0xD)];
    *(u16 *)(actor + 0x1C) += (u32)(rsin((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    *(u16 *)(actor + 0x20) += (u32)(rcos((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    *(u16 *)(actor + 0x1E) -= D_8011BE40[*(s8 *)(actor + 0xD)];
    for (i = 0; i < 6; i++) {
            slot = &slots[i];
        if (slot->flags & 1) {
            func_80115780(actor, (*(u16 *)(owner + 0x56) + 0x800) & 0xFFF, slot->frame);
            if (++slot->frame >= 0x19) {
                slot->frame = 0;
            }
        } else if (i < (*(s8 *)(actor + 0xF) >> 2)) {
            slot->flags |= 1;
        }
    }
}

/* Mode 1: frees the effect. */
void func_80115760(void) {
    ((void (*)())Effect_free)();
}

extern s32 D_8011BE38[];
typedef struct { s16 x; s16 y; s16 z; s16 pad; } Vec80115780;

/* Queue the two textured quads of one ring segment. */
void func_80115780(void *actor, s32 heading, s8 index) {
    Vec80115780 pos;
    s16 angle;
    s8 step = index;
    s16 radius;
    s32 turn;
    s32 lift;
    s32 *prim;
    u8 r = 0xF0;
    u8 g = 0xA0;
    u8 b = 0xA0;
    u8 u = 0x80;
    u8 v = 0x40;

    turn = step * 16 + 0x400;
    angle = (heading + turn) & 0xFFF;
    lift = (step << 7) & 0xFFF;
    radius = step * 15;
    pos.x = *(u16 *) ((u8 *) actor + 0x1C) + ((rsin(angle) * radius) >> 12);
    pos.z = *(u16 *) ((u8 *) actor + 0x20) + ((rcos(angle) * radius) >> 12);
    if (step < 0x11) {
        pos.y = *(u16 *) ((u8 *) actor + 0x1E) - ((rsin(lift) * 0x28) >> 12);
    } else {
        pos.y = *(u16 *) ((u8 *) actor + 0x1E);
    }
    prim = Sprite_queue_alloc();
    {
        s32 high = r << 16;
        s32 low = (g << 8) | 0x2E000000;
        s32 row = v << 8;
        s32 left = u | 0x3D480000;
        s32 right = (u + 0x1F) | 0xE0000;

        prim[1] = b | (high | low);
        prim[3] = row | left;
        prim[5] = row | right;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
    }
    prim[2] = *(s32 *) &pos.x;
    prim[4] = *(s32 *) &pos.z;
    prim[6] = D_8011BE38[*(s8 *) ((u8 *) actor + 0xD)] - step * 2;
    prim[8] = 0;

    angle -= 0x800;
    angle = (angle - step * 32) & 0xFFF;
    pos.x = *(u16 *) ((u8 *) actor + 0x1C) + ((rsin(angle) * radius) >> 12);
    pos.z = *(u16 *) ((u8 *) actor + 0x20) + ((rcos(angle) * radius) >> 12);
    prim = Sprite_queue_alloc();
    {
        s32 high = r << 16;
        s32 low = (g << 8) | 0x2E000000;
        s32 row = v << 8;
        s32 left = u | 0x3D480000;
        s32 right = (u + 0x1F) | 0xE0000;

        prim[1] = b | (high | low);
        prim[3] = row | left;
        prim[5] = row | right;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
    }
    prim[2] = *(s32 *) &pos.x;
    prim[4] = *(s32 *) &pos.z;
    prim[6] = D_8011BE38[*(s8 *) ((u8 *) actor + 0xD)] - step * 2;
    prim[8] = 0;
}

/* Entry: runs the mode routine. */
void func_801159EC(u8 *obj) {
    D_8011BE60[obj[0x8]](obj);
}

#include "stage_trail_piece.h"

/* Follows the owner and cycles the six trail pieces. */
void func_80115A28(u8 *work) {
    void func_80115BCC(u8 *, s32, s32);
    TrailPieceState *piece = (TrailPieceState *)(work + 0x28);
    u8 *owner;
    u32 i;
    s8 age;

    owner = Obj_work_get(*(s8 *)(work + 0xC));
    if (!(owner[0] & 1)) {
        work[8]++;
        return;
    }
    age = *(s8 *)(work + 0xF);
    if (age < 0x40) {
        work[0xF] = age + 1;
    }
    *(u16 *)(work + 0x1C) = *(u16 *)(owner + 0x14);
    *(u16 *)(work + 0x1E) = *(u16 *)(owner + 0x16);
    *(u16 *)(work + 0x20) = *(u16 *)(owner + 0x18);
    *(u16 *)(work + 0x1C) += (rsin(*(u16 *)(owner + 0x56) & 0xFFF) * 500) >> 12;
    *(u16 *)(work + 0x20) += (rcos(*(u16 *)(owner + 0x56) & 0xFFF) * 500) >> 12;
    *(u16 *)(work + 0x1E) -= 0x60;
    for (i = 0; i < 6; i++) {
        if (piece[i].flags & 1) {
            func_80115BCC(work, *(u16 *)(owner + 0x56) & 0xFFF, piece[i].frame);
            piece[i].frame++;
            if (piece[i].frame >= 0xD) {
                piece[i].frame = 0;
            }
        } else if (i < (u32)(*(s8 *)(work + 0xF) >> 1)) {
            piece[i].flags |= 1;
        }
    }
}

#include "stage_pos_115bcc.h"

/* Draws the two glowing lines at either side of the actor's beam. */
void func_80115BCC(u8 *actor, s32 angle, s8 radius) {
    Pos115BCC pos;
    s32 *record;
    s16 heading = angle;
    s32 colour0 = 0x2EF0A0A0;
    s32 colour1 = 0x3D484080;
    s32 uv = 0xE409F;

    pos.x = *(u16 *)(actor + 0x1C) + (((rsin(heading) * 15) << 1) * radius >> 12);
    pos.z = *(u16 *)(actor + 0x20) + (((rcos(heading) * 15) << 1) * radius >> 12);
    pos.y = *(u16 *)(actor + 0x1E) + radius * 4;
    angle += 0x400;
    angle &= 0xFFF;
    pos.x += rsin(angle) * 100 >> 12;
    pos.z += rcos(angle) * 100 >> 12;
    record = Sprite_queue_alloc();
    record[7] = 0x5F80;
    record[1] = colour0;
    record[3] = colour1;
    record[5] = uv;
    record[9] = 0x5F9F;
    record[6] = 0x80 - radius * 4;
    record[8] = 0;
    record[2] = *(s32 *)&pos.x;
    record[4] = *(s32 *)&pos.z;
    pos.x = *(u16 *)(actor + 0x1C) + (((rsin(heading) * 15) << 1) * radius >> 12);
    pos.z = *(u16 *)(actor + 0x20) + (((rcos(heading) * 15) << 1) * radius >> 12);
    angle -= 0x800;
    angle &= 0xFFF;
    pos.x += rsin(angle) * 100 >> 12;
    pos.z += rcos(angle) * 100 >> 12;
    record = Sprite_queue_alloc();
    record[7] = 0x5F80;
    record[1] = colour0;
    record[3] = colour1;
    record[5] = uv;
    record[9] = 0x5F9F;
    record[6] = 0x80 - radius * 4;
    record[8] = 0;
    record[2] = *(s32 *)&pos.x;
    record[4] = *(s32 *)&pos.z;
}

/* Entry: runs the mode routine. */
void func_80115E60(u8 *obj) {
    D_8011BE6C[obj[0x8]](obj);
}

#include "stage_trail_slot.h"
void func_8011602C(void *, s32, s8);

/* Follows a parent actor and keeps up to four trail particles running. */
void func_80115E9C(u8 *work) {
    TrailSlot *slot = (TrailSlot *)(work + 0x28);
    u8 *parent = Obj_work_get(*(s8 *)(work + 0xC));
    u32 i;

    if (*(s16 *)(parent + 0x44) == 0) {
        work[8]++;
        return;
    }
    if (*(s8 *)(work + 0xF) < 0x40) {
        work[0xF]++;
    }
    *(u16 *)(work + 0x1C) = *(u16 *)(parent + 0x14);
    *(u16 *)(work + 0x1E) = *(u16 *)(parent + 0x16);
    *(u16 *)(work + 0x20) = *(u16 *)(parent + 0x18);
    *(u16 *)(work + 0x1C) += (rsin(*(u16 *)(parent + 0x56) & 0xFFF) * 0x140) >> 12;
    *(u16 *)(work + 0x20) += (rcos(*(u16 *)(parent + 0x56) & 0xFFF) * 0x140) >> 12;
    *(u16 *)(work + 0x1E) -= 0x10;
    for (i = 0; i < 4; i++) {
        if (slot[i].flags & 1) {
            func_8011602C(work, *(u16 *)(parent + 0x56) & 0xFFF, slot[i].frame);
            slot[i].frame++;
            if (slot[i].frame >= 9) {
                slot[i].frame = 0;
            }
        } else if (i < (u32)(*(s8 *)(work + 0xF) >> 1)) {
            slot[i].flags |= 1;
        }
    }
}

/* Draws a beam of the given length from the actor towards the given heading. */
void func_8011602C(void *arg, s32 angle, s8 length) {
    u8 *actor = arg;
    s16 end[4];
    s32 *prim;
    s32 reach;

    reach = rsin((s16)angle) * 30;
    end[0] = *(u16 *)(actor + 0x1C) + ((reach * length) >> 12);
    reach = rcos((s16)angle) * 30;
    end[2] = *(u16 *)(actor + 0x20) + ((reach * length) >> 12);
    end[1] = *(u16 *)(actor + 0x1E) + length * 4;
    prim = Sprite_queue_alloc();
    prim[1] = 0x2EF0A0A0;
    prim[3] = 0x3D484080;
    prim[5] = 0x000E409F;
    prim[7] = 0x5F80;
    prim[9] = 0x5F9F;
    prim[6] = 0x40 - length * 4;
    prim[8] = 0;
    prim[2] = *(s32 *)&end[0];
    prim[4] = *(s32 *)&end[2];
}

/* Entry: runs the mode routine. */
void Effect19_main(u8 *obj) {
    Effect19_mode_tbl[obj[0x8]](obj);
}

extern u8 D_8011BE78;
extern u8 D_8011BE79;
extern u8 D_8011BE84;
extern u8 D_8011BE8C;

/* Sets up the flash and plays its sound when the actor asks for one. */
void Effect19_init(u8 *actor) {
    actor[0] |= 2;
    *(s32 *)(actor + 0x14) = 0x3DC8000A;
    *(s32 *)(actor + 0x18) = 0x2E808080;
    actor[0x22] = D_8011BE78;
    actor[0x23] = D_8011BE79;
    *(s16 *)(actor + 0x24) = D_8011BE8C;
    actor[0xB] = D_8011BE84;
    actor[0xA] = 0;
    actor[9] = 0;
    actor[8]++;
    if (*(s8 *)(actor + 0xC) != 0) {
        Sound_call2(0x9B, actor + 0x1C);
    }
    actor[0xD] = *(u16 *)(actor + 0x1E);
}

/* Steps the sprite animation and frees it after the last frame. */
void Effect19_play(u8 *actor)
{
    s32 unused[2];
    u8 frame;

    actor[9]++;
    if (--actor[0xB] == 0) {
        frame = ++actor[0xA];
        if (frame >= 6) {
            Effect_free(actor);
        } else {
            actor[0xB] = ((u8 *)&D_8011BE84)[frame];
            actor[0x22] = ((u8 *)&D_8011BE78)[frame * 2];
            actor[0x23] = ((u8 *)&D_8011BE79)[frame * 2];
            *(u16 *)(actor + 0x24) = ((u8 *)&D_8011BE8C)[actor[9]];
            *(s16 *)(actor + 0x1E) = (s8)actor[0xD] - (((u8 *)&D_8011BE8C)[actor[9]] >> 1);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_8011C054[];

/* Starts the palette animation for this variant and goes to mode 1. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011C054[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80116638(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80116638(PaletteAnim *anim);
void func_80116444(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80116638(work)) {
        Close_EVE_WORK(work);
    }
    func_80116444((PaletteAnim *)work);
}

extern PaletteTarget D_8011C0C0[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_80116444(PaletteAnim *anim) {
    s32 first = D_8011C0C0[anim->kind].first;
    u16 blend = D_8011C0C0[anim->kind].blend;
    s32 count = D_8011C0C0[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 func_80116638(PaletteAnim *anim) {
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

/* Entry: runs the mode routine. */
void Eve_work09_main(u8 *obj) {
    Eve_work09_mode_tbl[obj[0x8]](obj);
}

/* Starts the scene once the story flags allow it and places the player. */
extern u8 D_800B55F9;
extern u8 *D_80120364;
extern u8 D_800A395E;
void Sound_call(s32, s32, s32);
void func_80117938(u8 *actor);
void Sce_flag_on();
void func_8005D844();
void func_80117A74();

#include "stage_vec_80116728.h"

void Eve_work09_init(u8 *actor) {
    u8 *player;

    if (Sce_flag_test(0x1D) != 0 || Game_story_phase != 5) {
        actor[8] = 2;
        return;
    }
    if (Scene_work[0] != 0) {
        return;
    }
    Game_stage_vars = 0;
    D_800C1B6E = Shot_param_tbl[0x12][8] << 4;
    actor[6] |= 0x20;
    if (Sce_flag_test(0x1B) == 0) {
        D_800C1B6C = D_800C1B6E;
        actor[3] = 0;
    } else {
        if (Sce_flag_test(0x1C) == 0) {
            actor[3] = 1;
            Sce_flag_on(0x1C);
            Screen_fade_start(2);
        } else {
            actor[3] = 2;
            D_800C1B6C = D_800C1B6E;
        }
        Sound_call(0x10, 0, 0);
    }
    Sound_call(0x100, 0, 0);
    func_8005D844(0, 0, Shot_param_tbl[0x12][0xA]);
    func_80117938(actor);
    if (actor[3] != 0) {
        func_80117A74(actor);
    }
    player = (u8 *)&Player_work;
    player[0] |= 3;
    *(s8 *)&D_800B55F9 = -1;
    if (actor[3] == 0) {
        *(s16 *)&Player_pos = 0x3200;
        Player_pos_y = -0x262;
        Player_pos_z = 0x400;
        Player_heading = 0x400;
    } else {
        *(s16 *)&Player_pos = 0xA00;
        Player_pos_y = -0x262;
        Player_pos_z = -0x2000;
        Player_heading = 0x600;
    }
    *(s16 *)(player + 0x58) = 0;
    *(s16 *)(player + 0x54) = 0;
    *(s32 *)(player + 0x1C) = *(s16 *)(player + 0x14) << 16;
    *(s32 *)(player + 0x20) = *(s16 *)(player + 0x16) << 16;
    *(s32 *)(player + 0x24) = *(s16 *)(player + 0x18) << 16;
    *(Short80116728 *)(player + 0x2C) = *(Short80116728 *)(player + 0x14);
    *(Long80116728 *)(player + 0x34) = *(Long80116728 *)(player + 0x1C);
    *(Short80116728 *)(player + 0x5C) = *(Short80116728 *)(player + 0x54);
    player[0x76] = 1;
    player[0x74] = 0;
    *(u8 **)(player + 0xC0) = D_80120364;
    *(s32 *)(actor + 0x1C) = 0;
    D_800A395E = 1;
    D_800C1B93 = 1;
    actor[8] = 1;
    actor[0xC] = 0;
    switch (actor[3]) {
    case 0:
        actor[9] = 0;
        break;
    case 1:
        actor[9] = 2;
        break;
    case 2:
        actor[9] = 4;
        break;
    }
    actor[0xA] = 0;
    actor[0xB] = 0;
}

/* Runs the routine for the action byte. */
void Eve_work09_play(u8 *obj) {
    Eve_work09_act_tbl[obj[0x9]](obj);
}

void Eve_work09_free(EVE_WORK *evp) {
    Close_EVE_WORK(evp);
}

RODATA_FILE(03);
/* The object that walks through the phases of this scene. */
typedef struct {
    u8 pad0[9];
    u8 step;
    u8 phase;
    u8 padB;
    u8 shown;
    u8 padD[0xF];
    u32 timer;
} WaveActor_80116A88;

/* An object spawned by the scene. */
typedef struct {
    s8 active;
    u8 pad1;
    u8 kind;
    u8 pad3[0xC];
    u8 leave;
} WaveEnemy_80116A88;

/* Runs the waves of spawned objects: each phase waits for the last wave, places the next one and shows a message. */
void Eve_work09_act0(WaveActor_80116A88 *actor) {
    extern u16 D_8011C204[][4];
    extern u16 D_8011C2D4[][4];
    extern WaveEnemy_80116A88 *D_801203D4[];
    s32 func_8004324C();
    void func_80053AA4(s32);
    s32 func_80117B14(u8 *, s32);
    void func_80117C50(void *parent, s32 kind, s32 index, u16 *pos);
    void func_80117DD8(void *arg0);
    s32 done;
    s32 i;
    u8 *player = (u8 *)&Player_work;

    done = func_80117B14((u8 *)actor, 0);
    switch (actor->phase) {
    case 0:
        if (actor->timer < 0x14) {
            actor->timer++;
        } else {
            MojiTaskExec2(4, 1);
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 1:
        if (done) {
            func_80117C50(actor, 0x2C, 0, D_8011C204[0]);
            actor->shown++;
            actor->timer = 0;
            if (*(s32 *)Moji_flag & 0x800000) {
                func_80053AA4(4);
                Cd_xa_control(0, 1, 0);
            }
            MojiTaskExec2(4, 0);
            actor->phase++;
        }
        break;
    case 2:
        if (done && !(*(s32 *)Moji_flag & 0x800000)) {
            actor->timer = 0;
            player[0xBD] |= 0x40;
            actor->phase++;
        }
        break;
    case 3:
        if (func_8004324C(player) == 0) {
            Sound_call(0x101, 0, 0);
            MojiTaskExec2(0, 0x18);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            player[0xBD] &= 0xBF;
            Sound_call(0x100, 0, 0);
            Sound_call(0xE, 0, 0);
            actor->phase++;
        }
        break;
    case 5:
        if (done) {
            for (i = 1; i < 4; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            actor->shown++;
            actor->phase++;
        }
        break;
    case 6:
        if (done) {
            for (i = 4; i < 7; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            for (i = 0; i < 4; i++) {
                func_80117C50(actor, 0x32, i, D_8011C2D4[i]);
            }
            MojiTaskExec2(4, 0x19);
            actor->shown++;
            actor->phase++;
        }
        break;
    case 7:
        if (done) {
            for (i = 0; i < 4; i++) {
                if (D_801203D4[i]->active != 0 && D_801203D4[i]->kind == 0x32) {
                    Actor_free((s32)D_801203D4[i]);
                }
            }
            for (i = 7; i < 10; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            MojiTaskExec2(4, 0x1A);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 8:
        if (actor->timer < 0x258) {
            actor->timer++;
        } else if (actor->timer == 0x258 && Player_pos_z > 0) {
            MojiTaskExec2(4, 0xB);
            actor->timer++;
        }
        if (done) {
            for (i = 4; i < 8; i++) {
                func_80117C50(actor, 0x32, i, D_8011C2D4[i]);
            }
            MojiTaskExec2(4, 0x1B);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 9:
        if (done) {
            for (i = 10; i < 13; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            MojiTaskExec2(4, 0x1A);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 10:
        if (done) {
            for (i = 13; i < 17; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            MojiTaskExec2(4, 0x19);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 11:
        if (actor->timer < 0x352) {
            actor->timer++;
        } else if (actor->timer == 0x352) {
            if (D_800C1B6E / 2 < D_800C1B6C) {
                MojiTaskExec2(4, 0xC);
            }
            actor->timer++;
        }
        if (done) {
            for (i = 17; i < 20; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            MojiTaskExec2(4, 0x1A);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 12:
        if (done) {
            for (i = 20; i < 24; i++) {
                func_80117C50(actor, 0x2C, i, D_8011C204[i]);
            }
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 13:
        if (done) {
            func_80117C50(actor, 0x2C, 0x18, D_8011C204[0x18]);
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 14:
        if (done) {
            func_80117C50(actor, 0x2C, 0x19, D_8011C204[0x19]);
            for (i = 4; i < 8; i++) {
                if (D_801203D4[i]->active != 0 && D_801203D4[i]->kind == 0x32) {
                    D_801203D4[i]->leave = 1;
                }
            }
            actor->shown++;
            actor->timer = 0;
            actor->phase++;
        }
        break;
    case 15:
        if (done) {
            actor->timer = 0;
            actor->step = 1;
            actor->phase = 0;
            actor->shown++;
        }
        break;
    }
    func_80117DD8(actor);
}

/* Shows a message, loads the next screen, then hands control back to the player and sets flag 0x1B. */
void Eve_work09_act1(void *arg) {
    typedef struct {
        u8 pad0[0x8];
        u8 routine, step, phase;
        u8 padB[0x1C - 0xB];
        s32 timer;
    } Actor_801170A8;
    typedef struct {
        u8 flags;
        u8 pad1[0x8 - 0x1];
        u8 mode, step;
        u8 padA[0x44 - 0xA];
        s16 forward, rise, side;
        u8 pad4A[0x76 - 0x4A];
        u8 x76;
        u8 pad77[0xBD - 0x77];
        u8 hold;
        u8 padBE[0x449 - 0xBE];
        u8 x449;
    } Player_801170A8;
    extern u8 Sound_fade_bits;
    void Sound_fade_request(s32);
    s32 func_80117DFC(void);
    void func_8005D87C();
    Actor_801170A8 *actor = arg;
    Player_801170A8 *player = (Player_801170A8 *)&Player_work;

    switch (actor->phase) {
    case 0:
        if (func_80117DFC()) {
            player->hold |= 0x40;
            MojiTaskExec2(0, 2);
            actor->timer = 0;
            actor->phase++;
        } else {
            actor->step = 5;
            actor->phase = 0;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sound_call(0x101, 0, 0);
            actor->phase++;
        }
        break;
    case 2:
        Sound_fade_request(0x10);
        Screen_fade_start(0xA);
        actor->phase++;
        break;
    case 3:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            func_8005D87C();
            actor->phase++;
        }
        break;
    case 4:
        if (func_80042238((struct PL_WORK2 *)player)) {
            player->mode = 3;
            player->step = 0;
            actor->phase++;
        }
        break;
    case 5:
        player->x76 = 0;
        player->x449 = 0;
        player->forward = 0;
        player->rise = 0;
        player->side = 0;
        player->flags &= 0xFC;
        Sce_flag_on(0x1B);
        actor->routine = 2;
        actor->step = 0;
        actor->phase = 0;
        break;
    }
}

extern u8 Player_status_flag;
s32 func_80117B14(u8 *, s32);
void func_80117DD8(void *arg0);

/* Waits, shows a message, then records that the step was finished. */
void Eve_work09_act2(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        if (*(u32 *)(actor + 0x1C) < 0x168) {
            *(u32 *)(actor + 0x1C) += 1;
        } else {
            MojiTaskExec2(4, 3);
            *(u32 *)(actor + 0x1C) = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        if (func_80117B14(actor, 1) != 0) {
            u8 *flags = &Player_status_flag;

            *flags |= 0x40;
            *(u32 *)(actor + 0x1C) = 0;
            actor[9] = 3;
            actor[0xA] = 0;
            actor[0xC]++;
        }
        break;
    }
    if (actor[0xA] < 2) {
        func_80117DD8(actor);
    }
}

typedef struct {
    u8 pad00[8];
    u8 state;
    u8 step;
    u8 phase;
    u8 pad0B[0x11];
    s32 timer;
} Scene_80117300;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0x3A];
    s16 speedX;
    s16 speedY;
    s16 speedZ;
    u8 pad4A[0x2C];
    u8 locked;
    u8 pad77[0x46];
    u8 modes;
    u8 padBE[0x38B];
    u8 carried;
} Player_80117300;

/* Runs the talk scene: opens the window, asks, waits for the answer and hands control back. */
void Eve_work09_act3(void *arg) {
    extern u8 Sound_fade_bits;
    void Sound_fade_request(s32);
    void func_80053AA4(s32);
    s32 func_80117DFC(void);
    s32 func_8004324C();
    void func_8005D87C();
    Scene_80117300 *scene = arg;
    Player_80117300 *player = (Player_80117300 *)&Player_work;

    switch (scene->phase) {
    case 0:
        if (func_80117DFC()) {
            player->modes |= 0x40;
            scene->phase++;
        } else {
            scene->step = 5;
            scene->phase = 0;
        }
        break;
    case 1:
        if (((s32 (*)(void *))func_8004324C)(player) == 0) {
            Obj_work_flag_change(0x7F, 1);
            if (*(s32 *)Moji_flag & 0x8000000) {
                func_80053AA4(0);
                Cd_xa_control(0, 1, 0);
            }
            MojiTaskExec2(0, 4);
            Sound_call(0x101, 0, 0);
            scene->timer = 0;
            scene->phase++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Obj_work_flag_change(0x7F, 2);
            if (Sce_flag_test(0x604)) {
                MojiTaskExec2(4, 5);
                scene->phase = 4;
            } else {
                MojiTaskExec2(4, 6);
                Sound_call(0x100, 0, 0);
                scene->phase = 3;
            }
        }
        break;
    case 3:
        Game_stage_vars = 0;
        player->modes &= 0xBF;
        scene->step = 4;
        scene->phase = 0;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x800000)) {
            Sound_fade_request(0x10);
            Screen_fade_start(10);
            scene->phase++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            func_8005D87C();
            scene->phase++;
        }
        break;
    case 6:
        if (((s32 (*)(void *))func_80042238)(player)) {
            player->state = 3;
            player->step = 0;
            scene->phase++;
        }
        break;
    case 7:
        player->locked = 0;
        player->carried = 0;
        player->speedX = 0;
        player->speedY = 0;
        player->speedZ = 0;
        player->flags &= 0xFC;
        ((void (*)(s32))Sce_flag_on)(0x1F);
        scene->state = 2;
        scene->step = 0;
        scene->phase = 0;
        break;
    }
}

/* Runs the shop talk of the actor: two spoken lines, a wait for the crowd, then the scene that leaves the area. */
void Eve_work09_act4(void *arg) {
    extern u8 Sound_fade_bits;
    extern u8 *D_80120368;
    void Sound_fade_request(s32);
    void func_80053AA4(s32);
    void func_8005D620();
    void func_8005D6E8();
    void func_8005D87C();
    s32 func_80117DFC(void);
    void func_80117E2C(u8 *actor);
    u8 *actor = arg;
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        if (Game_area_no == 3) {
            actor[0xC] = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        if (func_80117B14(actor, 2)) {
            MojiTaskExec2(4, 7);
            actor[0xC]++;
            actor[0xA]++;
        }
        break;
    case 2:
        if (func_80117B14(actor, 2)) {
            if (*(s32 *)Moji_flag & 0x800000) {
                func_80053AA4(4);
                Cd_xa_control(0, 1, 0);
            }
            MojiTaskExec2(4, 9);
            func_8005D620(D_80120368, 0, 0, 0x50, 0x2C400040);
            D_80120368[0xE] = 1;
            *(s32 *)(actor + 0x1C) = 0;
            actor[0xB] = 0;
            actor[0xC]++;
            actor[0xA]++;
        }
        break;
    case 3:
        func_80117E2C(actor);
        if (*(s16 *)(D_80120368 + 0x6E) <= 0) {
            if (func_80117DFC()) {
                if (*(s32 *)Moji_flag & 0x800000) {
                    func_80053AA4(4);
                    Cd_xa_control(0, 1, 0);
                }
                actor[0xB] = 0;
                actor[0xA]++;
            } else {
                actor[9] = 5;
                actor[0xA] = 0;
            }
        }
        break;
    case 4:
        if (func_80042238((struct PL_WORK2 *)player)) {
            MojiTaskExec2(0, 0x1F);
            actor[0xA]++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_fade_request(0x10);
            Sound_call(0x101, 0, 0);
            Screen_fade_start(10);
            actor[0xA]++;
        }
        break;
    case 6:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            D_80120368[8] = 2;
            func_8005D87C();
            func_8005D6E8(D_80120368);
            actor[0xA]++;
        }
        break;
    case 7:
        if (func_80042238((struct PL_WORK2 *)player)) {
            player[8] = 3;
            player[9] = 0;
            actor[0xA]++;
        }
        break;
    case 8:
        Sce_flag_on(0x1D);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
        break;
    }
    if (actor[0xA] < 4) {
        func_80117DD8(actor);
    }
}

extern u8 D_800B5325;
extern u8 D_800C1B11;
void Pl00_shot_enable_off(void *);
void Sound_fade_request(s32);
void func_80053AA4(s32);

/* Freezes the player for the message, then leaves the area. */
void Eve_work09_act5(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        Pl00_shot_enable_off(&Player_work);
        D_800B55F9 = 1;
        D_800B5325 = 0;
        Sound_fade_request(0x10);
        if (*(s32 *)Moji_flag & 0x08000000) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0x12);
        actor[0xA]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_call(0x101, 0, 0);
            Game_work = 0xA;
            D_800C1B11 = 0;
            actor[8] = 2;
            actor[9] = 0;
            actor[0xA] = 0;
        }
        break;
    }
}

#include "stage_w11_vec117.h"

/* Spawns the piece on the side given by the actor's kind. */
void func_80117938(u8 *actor) {
    u8 *piece = Shot_alloc();

    if (piece != 0) {
        piece[0] = 1;
        piece[2] = 0x12;
        if (actor[3] == 0) {
            *(s16 *)(piece + 0x14) = 0x3200;
            piece[3] = 1;
            *(s16 *)(piece + 0x18) = 0x400;
            *(s16 *)(piece + 0x56) = 0x400;
        } else {
            piece[3] = 2;
            *(s16 *)(piece + 0x14) = 0xA00;
            *(s16 *)(piece + 0x18) = -0x2000;
            *(s16 *)(piece + 0x56) = 0x600;
            piece[6] |= 0x20;
        }
        *(s16 *)(piece + 0x16) = -1;
        *(s16 *)(piece + 0x58) = 0;
        *(s16 *)(piece + 0x54) = 0;
        *(s16 *)(piece + 0x44) = 0;
        *(s16 *)(piece + 0x46) = 0;
        *(s16 *)(piece + 0x48) = 0;
        *(s32 *)(piece + 0x1C) = *(s16 *)(piece + 0x14) << 16;
        *(s32 *)(piece + 0x20) = *(s16 *)(piece + 0x16) << 16;
        *(s32 *)(piece + 0x24) = *(s16 *)(piece + 0x18) << 16;
        *(Vec16_80117938 *)(piece + 0x2C) = *(Vec16_80117938 *)(piece + 0x14);
        *(Vec32_80117938 *)(piece + 0x34) = *(Vec32_80117938 *)(piece + 0x1C);
        *(Vec16_80117938 *)(piece + 0x5C) = *(Vec16_80117938 *)(piece + 0x54);
        D_80120364 = piece;
    }
}

#include "stage_spawn_117a74.h"
u8 *Big_actor_alloc(void);
extern u8 *D_80120368;

/* Spawn the fixed piece and remember it. */
void func_80117A74() {
    Spawn117A74 *effect = (Spawn117A74 *)Big_actor_alloc();

    if (effect != NULL) {
        effect->kind = 0xC;
        effect->x = -0x200;
        effect->flags = 1;
        effect->fx = effect->x << 16;
        effect->state = 1;
        effect->y = -1;
        effect->z = -0x1600;
        effect->fy = effect->y << 16;
        effect->fz = effect->z << 16;
        effect->angle = 0xC00;
        effect->variant = 0;
        effect->xC = D_80120364[1];
        effect->xF = 1;
        D_80120368 = (u8 *)effect;
    }
}

#include "stage_area_edge.h"
/* Tests whether the player is past one of the edge lines of the current area. */
s32 func_80117B14(u8 *actor, s32 kind) {
    extern AreaEdge_80117B14 D_8011C190[];
    extern AreaEdge_80117B14 D_8011C1E4[];
    extern AreaEdge_80117B14 D_8011C1F0[];
    s32 past = 0;
    AreaEdge_80117B14 *edge;
    s16 *pos;

    switch (kind) {
    case 0:
        edge = &D_8011C190[(s8)actor[0xC]];
        break;
    case 1:
        edge = &D_8011C1E4[(s8)actor[0xC]];
        break;
    default:
        edge = &D_8011C1F0[(s8)actor[0xC]];
        break;
    }
    if (edge->axis == 0xFF) {
        return 0;
    }
    pos = (s16 *)&Player_pos;
    if (edge->axis == 1) {
        if (edge->side == 3) {
            if (Player_pos_z > edge->z) {
                past = 1;
            }
        } else {
            if (Player_pos_z < edge->z) {
                past = 1;
            }
        }
    } else {
        if (edge->axis == 0) {
          if (pos[0] > edge->x) {
            if (edge->side == 3) {
                if (Player_pos_z > edge->z) {
                    past = 1;
                }
            } else if (edge->side == 5) {
                if (Player_pos_z < edge->z) {
                    past = 1;
                }
            } else {
                past = 1;
            }
          }
        } else {
          if (pos[0] < edge->x) {
            if (edge->side == 3) {
                if (Player_pos_z > edge->z) {
                    past = 1;
                }
            } else if (edge->side == 5) {
                if (Player_pos_z < edge->z) {
                    past = 1;
                }
            } else {
                past = 1;
            }
          }
        }
    }
    return past;
}

/* Spawns a child object at a position and registers it in its slot table by kind. */
void func_80117C50(void *parent, s32 kind, s32 index, u16 *pos) {
    typedef struct { s32 type; u8 b4, b5, b6, b7; } Big_80117C50;
    typedef struct { u8 a, b, c, pad; } Small_80117C50;
    typedef struct { u8 pad0[0x14]; s16 x, y, z, pad1A; s32 fx, fy, fz; u8 pad28[0x2C]; s16 h54, angle, h58; } Obj_80117C50;
    extern Big_80117C50 D_8011C334[];
    extern Small_80117C50 D_8011C314[];
    extern u8 *D_8012036C[];
    extern u8 *D_801203D4[];
    u8 *obj = ((u8 *(*)(void))Actor_alloc)();

    if (obj != NULL) {
        Obj_80117C50 *o = (Obj_80117C50 *)obj;
        obj[0] = 1;
        o->x = pos[0];
        o->y = pos[1];
        o->z = pos[2];
        o->fx = o->x << 16;
        o->fy = o->y << 16;
        o->fz = o->z << 16;
        o->h58 = 0;
        o->h54 = 0;
        o->angle = pos[3];
        if (kind == 0x2C) {
            Big_80117C50 *entry;
            D_8012036C[index] = obj;
            obj[2] = 0x2C;
            entry = &D_8011C334[index];
            obj[4] = 0;
            obj[3] = entry->type;
            obj[0xC] = entry->b4;
            obj[0xD] = entry->b5;
            obj[0xE] = entry->b6;
            obj[0xF] = entry->b7;
        } else {
            D_801203D4[index] = obj;
            obj[2] = 0x32;
            obj[3] = 0;
            obj[4] = 2;
            obj[0xC] = D_8011C314[index].a;
            obj[0xD] = D_8011C314[index].b;
            obj[0xE] = D_8011C314[index].c;
        }
        *(void **)(obj + 0x308) = parent;
    }
}

extern s16 D_800C1B6C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117DD8(void *arg0) {
    if (D_800C1B6C == 0) {
        M2C_FIELD(arg0, s8 *, 9) = 5;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
    }
}

extern u16 Game_stage_vars;

/* Takes the pending value when one is waiting. */
s32 func_80117DFC(void) {
    if (D_800C1B6C > 0) {
        Game_stage_vars = 0xFFFF;
        return 1;
    }
    return 0;
}

// Waits 60 ticks, plays a cue, then sounds the alert once the gate is clear.
void func_80117E2C(u8 *actor) {
    extern u8 Sound_fade_bits;

    switch (actor[0xB]) {
    case 0:
        if (*(u32 *)(actor + 0x1C) < 0x3C) {
            (*(u32 *)(actor + 0x1C))++;
            break;
        }
        Sound_fade_request(0x10);
        *(u32 *)(actor + 0x1C) = 0;
        actor[0xB]++;
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0x2A, 0, 0);
            actor[0xB]++;
        }
        break;
    case 2:
        break;
    }
}

/* Entry: runs the mode routine. */
void Eve_work0C_main(u8 *obj) {
    Eve_work0C_mode_tbl[obj[0x8]](obj);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work0C_init(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

#include "stage_texture_scroll.h"

/* Scroll one wrapping texture column by moving video memory in two pieces. */
#define SCROLL_80117F30(X, Y, W, H, FROM) \
    prim = (*(ScrollMovePrim **)0x1F800070)++; \
    rect.x = X; \
    rect.y = Y + scroll; \
    rect.w = W; \
    rect.h = H - scroll; \
    func_8007C8A8(prim, &rect, X, FROM); \
    SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim); \
    if (scroll != 0) { \
        prim = (*(ScrollMovePrim **)0x1F800070)++; \
        rect.y = Y; \
        rect.h = scroll; \
        func_8007C8A8(prim, &rect, X, Y - scroll); \
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim); \
    }

/* Scroll two textures, each at full and half size, one step upwards. */
void Eve_work0C_play(u8 *work) {
    s32 func_8007C8A8();
    ScrollRect rect;
    ScrollMovePrim *prim;
    s32 scroll;

    scroll = work[0xA];
    SCROLL_80117F30(0x2D0, 0x140, 0x10, 0x40, 0x100)
    if (scroll == 0) {
        work[0xA] = 0x3E;
    } else {
        work[0xA] -= 2;
    }
    scroll = work[0xB];
    SCROLL_80117F30(0x2C8, 0x120, 8, 0x20, 0x100)
    if (scroll == 0) {
        work[0xB] = 0x1F;
    } else {
        work[0xB] -= 1;
    }
    scroll = *(s8 *)(work + 0xC);
    SCROLL_80117F30(0x370, 0x140, 0x10, 0x40, 0x100)
    if (scroll == 0) {
        work[0xC] = 0x3E;
    } else {
        work[0xC] -= 2;
    }
    scroll = *(s8 *)(work + 0xD);
    SCROLL_80117F30(0x368, 0x160, 8, 0x20, 0x140)
    if (scroll == 0) {
        work[0xD] = 0x1F;
    } else {
        work[0xD] -= 1;
    }
}
#undef SCROLL_80117F30

/* Does nothing. */
void func_801183FC(EVE_WORK *work) {
}

typedef struct SWEEP_WORK {
    u8  pad0[0x9];
    u8  x9;                      /* 0x009 routine */
    u8  padA[0xC - 0xA];
    s16 xC;                      /* 0x00C */
    u8  padE[0x22 - 0xE];
    u8  x22;                     /* 0x022 */
    u8  pad23[0x38 - 0x23];
    s16 x38;                     /* 0x038 */
    s16 x3A;                     /* 0x03A */
} SWEEP_WORK;
#include "types.h"
void func_80118404(SWEEP_WORK *work) {
    work->x38 += 2;
    work->x3A -= 1;
    if (work->x3A == -0x64) {
        work->x9++;
    }
}

/* Does nothing. */
void func_80118448(EVE_WORK *work) {
}

void func_80118450(SWEEP_WORK *work) {
    work->x38 -= 2;
    if (++work->x3A == 0) {
        work->x9 = 0;
    }
}

/* Runs the routine for the action byte. */
void func_8011847C(u8 *obj) {
    D_8011C40C[obj[0x9]](obj);
}

/* Does nothing. */
void func_801184B8(EVE_WORK *work) {
}

void func_801184C0(SWEEP_WORK *work) {
    work->x38 -= 2;
    work->x3A += 1;
    if (work->x3A == 0x64) {
        work->x9++;
    }
}

/* Does nothing. */
void func_80118504(EVE_WORK *work) {
}

void func_8011850C(SWEEP_WORK *work) {
    work->x38 += 2;
    work->x3A -= 1;
    if (work->x38 == 0) {
        work->x9 = 0;
    }
}

/* Runs the routine for the action byte. */
void func_8011853C(u8 *obj) {
    D_8011C41C[obj[0x9]](obj);
}

/* Does nothing. */
void func_80118578(EVE_WORK *work) {
}

void func_80118580(SWEEP_WORK *work) {
    work->xC += 0x11;
}

void func_80118578(EVE_WORK *evp);
void func_80118580(SWEEP_WORK *work);

/* Runs the setup step first and the update step afterwards. */
void func_80118594(u8 *work) {
    if (work[0x9] == 0) {
        func_80118578(work);
    } else {
        func_80118580(work);
    }
}

void MulMatrix(void *, void *);
void func_8007BE08(s32, void *);
extern void (*D_8011C42C[])(u8 *);

#define W4M(p, n) (*(s32 *)((u8 *)(p) + (n)))
/* Sets up once, runs its action, then rebuilds the scale and turn matrix. */
void Small_obj15_main(u8 *actor) {
    s32 scale[4];
    s16 spare[4];
    s32 turn[8];
    s32 unused[16];

    if (actor[8] == 0) {
        actor[0] |= 4;
        Obj_model_set((s32)actor, (s32)actor + 3);
        *(s16 *)(actor + 0x10) = 0;
        *(s32 *)(actor + 0x40) = 0x808080;
        actor[8]++;
    }
    D_8011C42C[actor[3]](actor);
    W4M(actor, 0x18) = 0x1000;
    W4M(actor, 0x1C) = 0;
    W4M(actor, 0x20) = 0x1000;
    W4M(actor, 0x24) = 0;
    W4M(actor, 0x28) = 0x1000;
    W4M(actor, 0x2C) = 0;
    W4M(actor, 0x30) = 0;
    W4M(actor, 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x1000;
    ScaleMatrix(actor + 0x18, scale);
    turn[0] = 0x1000;
    turn[1] = 0;
    turn[2] = 0x1000;
    turn[3] = 0;
    turn[4] = 0x1000;
    turn[5] = 0;
    turn[6] = 0;
    turn[7] = 0;
    func_8007BE08(*(s16 *)(actor + 0xC), turn);
    MulMatrix(actor + 0x18, turn);
}

/* Resets the fade state with the given value. */
void func_801186E8(s32 arg0) {
    *(s8 *)&Area_change_state = -1;
    Area_change_area_no = arg0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_stage_no = *(u8 *)&Game_stage_no;
}

typedef struct LATCH_WORK {
    u8  pad0[0xD];
    s8  xD;                      /* 0x00D pending-next-routine */
    u8  padE[0x168 - 0xE];
    u8  x168;
    u8  x169;
    u8  pad16A[0x448 - 0x16A];
    u8  x448;                    /* 0x448 requested action */
} LATCH_WORK;
void func_80118730(LATCH_WORK *work) {
    if (work->xD == 0) {
        /* Store first: writing xD++ first reuses the cached lb and emits a
         * spurious frame; store-first forces a genuine lbu reload of xD and the
         * scheduler sinks the store into its load-delay slot. See LESSONS. */
        work->x448 = 0;
        work->xD++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118758(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0x448) = 0xD;
        M2C_FIELD(arg0, u8 *, 0xE) = 0U;
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xD) + 1);
        return;
    case 1:
        M2C_FIELD(arg0, u8 *, 0xE) = (u8) (M2C_FIELD(arg0, u8 *, 0xE) + 1);
        M2C_FIELD(arg0, s32 *, 0x430) = (s32) (M2C_FIELD(arg0, s32 *, 0x430) + 0xFFFB0000);
        if ((s8) M2C_FIELD(arg0, u8 *, 0xE) == 0x1E) {
            M2C_FIELD(arg0, s8 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 0xD) = 0;
        }
        return;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801187D4(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0x448) = 0xC;
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xD) + 1);
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x430) = (s32) (M2C_FIELD(arg0, s32 *, 0x430) + 0x50000);
        return;
    }
}

void func_80118824(LATCH_WORK *work) {
    if (work->xD == 0) {
        work->x448 = 0x80;
        work->x168 = 0;
        work->x169 = 0;
        work->xD++;
    }
}

extern s32 (*D_80120314[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80118854(void *player) {
    D_80120314[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;

/* Sets the fog colours for the event and holds the player partway through. */
void func_801188B4(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(work + 0x10) == 0) {
        if (Game_stage_no == 0xB) {
            func_801186E8(2);
            Player_place_x_fixed = 0xFE000000;
            Player_place_z_fixed = 0xFE000000;
            Player_place_y_fixed = 0xFEFF0000;
        } else {
            func_801186E8(0);
            Player_place_x_fixed = 0x0C000000;
            Player_place_z_fixed = 0x14000000;
            Player_place_y_fixed = 0xFFFF0000;
        }
        *(s16 *)(player + 0x442) = 0x800;
    }
    if (*(s32 *)(work + 0x10) == 0xA) {
        player[0xC] = 1;
        player[0xD] = 0;
    }
}

void func_801186E8(s32);

/* Plays the timed cues of the sequence and toggles its partner's animation. */
void func_80118978(u8 *actor) {
    u8 *partner;
    u8 *effect;

    if (*(s32 *)(actor + 0x10) == 0) {
        func_801186E8(Game_stage_no == 0xB ? 6 : 1);
        partner = *(u8 **)(actor + 0x24);
        partner[0] |= 2;
    }
    if (*(s32 *)(actor + 0x10) == 5) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 1;
            effect[2] = 5;
            effect[0xC] = 5;
            effect[0xE] = 2;
            *(s16 *)(effect + 0x1C) = 0x85;
            *(s16 *)(effect + 0x1E) = -0x16E;
            effect[0xD] = 0;
            *(s16 *)(effect + 0x20) = -0xC8;
        }
    }
    if (*(s32 *)(actor + 0x10) == 0x72) {
        partner = *(u8 **)(actor + 0x24);
        partner[9] = 1;
    }
    if (*(s32 *)(actor + 0x10) == 0xAC) {
        partner = *(u8 **)(actor + 0x24);
        partner[9] = 0;
    }
}

/* Drives the scripted player state as the event timer advances. */
void func_80118A74(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(actor + 0x10) == 0) {
        if (Game_stage_no == 0xB) {
            func_801186E8(2);
        } else {
            func_801186E8(0);
        }
        **(u8 **)(actor + 0x24) &= 0xFD;
        player[0xC] = 3;
        player[0xD] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 1) {
        player[0] &= 0xFE;
    }
    if (*(s32 *)(actor + 0x10) == 0x14) {
        player[0] |= 1;
    }
}

/* Timed player sequence: sets flags at the start and advances two parts later. */
void func_80118B38(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(actor + 0x10) == 0) {
        **(u8 **)(actor + 0x28) |= 2;
        **(u8 **)(actor + 0x2C) |= 2;
        if (Game_stage_no == 0xB) {
            func_801186E8(7);
        } else {
            func_801186E8(2);
        }
        *(s32 *)(player + 0x428) = 0;
        *(s32 *)(player + 0x430) = 0;
        *(s32 *)(player + 0x42C) = 0;
        player[0xD] = 0;
        player[0xC] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0xF) {
        (*(u8 **)(actor + 0x28))[9]++;
        (*(u8 **)(actor + 0x2C))[9]++;
    }
    if (*(s32 *)(actor + 0x10) == 0x46) {
        player[0xC] = 2;
        player[0xD] = 0;
    }
}

void Sce_camera_start(s32, s32, s32);
void Obj_work_flag_change(s32, s32);
extern u8 Player_mode;
extern u8 Player_action;
extern s32 D_800B51BC;
extern u8 *Sce_camera_script;
extern u8 D_801200D8[];
extern u8 D_80120114[];
extern u8 D_80120214[];
extern u8 D_80120324[];
/* Loads the models and sounds of a scene and sets its sequence state. */
void func_80118C34(u8 *actor) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Obj_work_flag_change(0x56, 0x80);
    if (Game_stage_no == 0xB) {
        Sce_camera_script = D_80120214;
    } else {
        Sce_camera_script = D_80120114;
    }
    *(u8 **)(actor + 0xA4) = D_80120324;
    for (i = 0; i < 10; i++) {
        Sce_actor_spawn((M2C_UNK *)(D_801200D8 + i * 0x14));
    }
    Player_mode = 3;
    Player_action = 1;
    D_800B51BC = 0;
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */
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

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_80118D00(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(04);
extern s16 D_800B55DA;
extern s16 D_800B55DE;
extern s16 D_800B55E2;
extern s16 Player_place_heading;
extern u8 Sound_fade_bits;
void Sound_effect_off_all();
void func_80118D00();

typedef struct {
    u8 active;
    u8 pad1[3];
    u8 step;
    u8 pad5[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_80118D40;

typedef struct {
    s8 mode;
} Request_80118D40;

/* Plays a talking scene: takes hold of the player, loads the scene's picture,
   waits for it, runs the script to its end, then asks for the next area and
   lets the player go. */
void Scene27_main(void *arg) {
    Scene_80118D40 *scene = arg;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(&Player_work)) {
            ((void (*)(s32))Sound_fade_request)(0x10);
            ((void (*)(void))Sound_effect_off_all)();
            if (*(s8 *)&Game_stage_no == 0xB) {
                ((void (*)(s32))Cd_xa_play)(0x20010013);
            } else {
                ((void (*)(s32))Cd_xa_play)(0x2000000E);
            }
            scene->step++;
        }
        break;
    case 1:
        if (((s32 (*)(void))Cd_reading_check)()) {
            scene->timer = 0x17;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 3:
        ((void (*)(void *))func_80118C34)(scene);
        scene->step++;
    case 4:
        if (*(s16 *)&Screen_fade_state == 0 && (*scene->script == 0xFF || ((s32 (*)(void))Sce_skip_check)())) {
            ((void (*)(s32))Screen_fade_start)(10);
            scene->step++;
        }
    case 5:
        ((void (*)(void *))func_80118D00)(scene);
        ((void (*)(void *))func_80118854)(&Player_work);
        if (((Request_80118D40 *)&Area_change_state)->mode == -1) {
            s32 x = *(s16 *)&D_800B55DA;
            s32 y = *(s16 *)&D_800B55DE;
            s32 z = *(s16 *)&D_800B55E2;
            u16 angle = *(u16 *)&Player_place_heading;
            *(s16 *)&Area_change_pos = x;
            *(s16 *)&Area_change_pos_y = y;
            *(s16 *)&Area_change_pos_z = z;
            *(s16 *)&Area_change_heading = angle;
        }
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 5 && *(s16 *)&Screen_fade_state == 0 && *(u8 *)&Sound_fade_bits == 0) {
            if (*(s8 *)&Game_stage_no == 0xB) {
                ((Request_80118D40 *)&Area_change_state)->mode = 2;
                *(u8 *)&Area_change_stage_no = 0x14;
                *(s16 *)&Area_change_pos = 0x100;
                *(s16 *)&Area_change_pos_y = -1;
                *(s16 *)&Area_change_pos_z = -0x7300;
                *(u8 *)&Area_change_area_no = 0;
                *(s16 *)&Area_change_heading = 0;
                *(u8 *)&Area_change_pos_from_list = 0;
                *(u8 *)&Area_change_fade_out = 0xFF;
                *(u8 *)&Area_change_fade_in = 2;
            } else {
                ((Request_80118D40 *)&Area_change_state)->mode = 2;
                *(u8 *)&Area_change_stage_no = 0xE;
                *(s16 *)&Area_change_pos = -0xC6B;
                *(s16 *)&Area_change_pos_y = -0x181;
                *(s16 *)&Area_change_pos_z = 0xB00;
                *(s16 *)&Area_change_heading = 0x400;
                *(u8 *)&Area_change_area_no = 0;
                *(u8 *)&Area_change_pos_from_list = 0;
                *(u8 *)&Area_change_fade_out = 0xFF;
                *(u8 *)&Area_change_fade_in = 2;
            }
            scene->active = 0;
            ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
            *(u8 *)&Player_work |= 1;
            ((void (*)(void *))func_80042314)(&Player_work);
        }
        break;
    }
}

