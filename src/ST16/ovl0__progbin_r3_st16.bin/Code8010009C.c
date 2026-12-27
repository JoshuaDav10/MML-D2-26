#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void Sce_event_start(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80103BAC[])(u8 *);
extern void (*D_80103C5C[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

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

#include "stage_screen_setup.h"

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern u8 Player_weapon_mode[];
extern s32 D_801034C4[];
extern void *D_80103570[];
extern void *D_80103594[];
extern StageScreenEntry D_801035A0[];
extern StageScreenPart D_80103618[];
extern s32 D_80103698[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);
void func_80100270(void);

/* Loads the current room's texture window and screen tables. */
void Stage_area_enter(void) {
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    void *data;

    Bg_init(D_801034C4[*room]);
    i = *room;
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    data = Map_area_grids[i].data;
    Player_weapon_mode[0] = 0;
    tex = D_80103570[i];
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->data = data;
    STAGE_TEX_SLOT->table = D_80103594[i];
    Obj_list_create(tex, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_80103618[D_80103698[*room]], &D_801035A0[*room]);
    func_8005DC10(0);
    func_80100270();
}

extern s32 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100270(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_801036BC[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_801036BC[Game_story_phase][Game_area_no](&Sce_area_work);
}

void func_801002D4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_event_start(49);
        evp->x4++;
    }
}

/* Area routine that does nothing. */
void func_80100320(EVE_WORK *work) {
}

void func_80100328(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_event_start(50);
        evp->x4++;
    }
}

extern s16 Area_change_pos_z;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Requests sound sequence `index` of bank 16 and resets the playback state. */
void func_80100374(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 16;
    Area_change_area_no = index;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Clears the hold bit on the linked object and starts the partner's next action. */
void func_801003D8(void *arg0) {
    u8 *actor = arg0;
    s8 *flags;

    if (*(s32 *)(actor + 0x10) == 0) {
        u8 *partner;

        flags = *(s8 **)(actor + 0x28);
        *flags &= ~2;
        partner = *(u8 **)(actor + 0x24);
        *flags &= ~2;
        partner[9] = 1;
        partner[0xA] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100424(void *arg0) {
    u8 *temp_v1;
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80100374(1U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 &= 0xFC;
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 1;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 1;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100498(void *arg0) {
    void *temp_a0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 8) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_a0, s8 *, 9) = 2;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 1;
        M2C_FIELD(temp_a0, u8 *, 0) = (u8) (M2C_FIELD(temp_a0, u8 *, 0) | 2);
    }
}

// On the first frame, resets the three screen element flags.
void func_801004D0(u8 *work) {
    u8 *first;
    u8 *element;

    if (*(s32 *)(work + 0x10) == 0) {
        func_80100374(0);
        first = *(u8 **)(work + 0x28);
        *first &= 0xFC;
        element = *(u8 **)(work + 0x2C);
        *element &= 0xFD;
        element = *(u8 **)(work + 0x24);
        element[8] = 2;
        element[9] = 1;
        element[0xA] = 2;
        *element |= 3;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
extern s16 Screen_fade_state;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100560(void *arg0) {
    void *temp_v1;

    if ((M2C_FIELD(arg0, u8 *, 5) == 0) && (Screen_fade_state == 0)) {
        Screen_fade_start(3);
        func_80100374(2U);
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 8) = 2;
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 5;
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(void *);
extern u8 *Sce_camera_script;
extern u8 D_801036FC[];
extern u8 D_80103738[];
extern u8 D_801038C8[];
/* Load the stage's tables and register its ten sound entries. */
void func_801005E4(u8 *actor) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_80103738;
    *(u8 **) (actor + 0xA4) = D_801038C8;
    for (i = 0; i < 3; i++) {
        Sce_actor_spawn(&D_801036FC[i * 0x14]);
    }
}

/* Runs the current cue's routine (the word at +4 of the cue at 0xA4) unless the shot
   number at byte 8 is 0xFF. No argument is set up here; the routine gets the one passed in. */
void func_80100668(void *scene_arg) {
    u8 *scene = scene_arg;
    if (scene[8] != 0xFF) {
        (*(void (**)())(*(u8 **)(scene + 0xA4) + 4))();
    }
}

typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_801006A8;

/* Runs a talk scene that starts on one of four random voice tracks and then leaves for another area. */
void Scene31_main(void *arg) {
    extern u8 Player_work[];
    extern u8 Scene_work[];
    extern s8 D_800C1B8B;
    extern s16 D_8010E050;
    s32 rand(void);
    void Sce_flag_on(s32);
    void Sound_seq_stop_all();
    void Cd_xa_control();
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move();
    void Sce_cue_update();
    s32 func_80042238(u8 *);
    void func_80042314(u8 *);
    void func_80100668(void *);
    Scene_801006A8 *scene = arg;
    u8 *work = Scene_work;

    switch (scene->step) {
    case 0:
        if (func_80042238(Player_work)) {
            Sce_camera_start(0, 0, 0);
            scene->step++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        D_8010E050 = (rand() >> 8) & 3;
        work[0xA] = 0;
        switch (D_8010E050) {
        case 0:
            Cd_xa_play(0x20010010);
            break;
        case 2:
            work[0xA] = 0xFF;
            Cd_xa_play(0x20010012);
            break;
        case 1:
        case 3:
            Cd_xa_play(0x20010011);
            break;
        }
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->timer = 2;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 4:
        Screen_fade_start(2);
        scene->step++;
    case 5:
        func_801005E4((u8 *)scene);
        scene->step++;
    case 6:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step = 10;
            Sce_flag_on(0x25);
        }
    case 10:
        func_80100668(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 10 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x13;
            Area_change_area_no = 0xB;
            Area_change_pos = -0x40;
            Area_change_pos_y = -1;
            Area_change_pos_z = 0xC0;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            D_800C1B8B = 1;
            Cd_xa_control(0, 1, 0);
            func_80042314(Player_work);
        }
        break;
    }
}

extern s16 Area_change_pos_z;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Requests sound sequence `index` of bank 10 and resets the playback state. */
void func_80100970(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 10;
    Area_change_area_no = index;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009D4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 1;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 3);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100A08(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80100970(1U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 &= 0xFC;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1_2 |= 2;
    }
}

/* Area routine that does nothing. */
void func_80100A74(EVE_WORK *work) {
}

extern u8 Player_work[];

/* On the first state, plays effect 2 and switches the three children off and on. */
void func_80100A7C(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *child;

    if (*(s32 *)(actor + 0x10) == 0) {
        ((void (*)(s32))func_80100970)(2);
        child = *(u8 **)(actor + 0x24);
        child[9] = 2;
        child[0xA] = 0;
        child[0] |= 3;
        **(s8 **)(actor + 0x28) &= ~2;
        child = *(u8 **)(actor + 0x2C);
        *(s8 *)child &= ~2;
        player[0] &= 0xFE;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Skip the scene when flag 0x21 is set in area 7; otherwise start it once. */
void func_80100B24(u8 *scene) {
    u8 *person;

    if (scene[5] == 0) {
        if (Game_story_phase == 7 && Sce_flag_test(0x21) != 0) {
            **(u8 **)(scene + 0xA4) = 0xFF;
            return;
        }
        if (Screen_fade_state == 0) {
            Screen_fade_start(3);
            func_80100970(0);
            person = *(u8 **)(scene + 0x24);
            person[9] = 3;
            person[0xA] = 0;
            person[0] |= 3;
            scene[5]++;
        }
    }
}

extern u8 D_801038F8[];
extern u8 D_80103934[];
extern u8 D_80103AD4[];

/* Installs the animation tables of this scene and loads its three picture blocks. */
void func_80100BDC(u8 *actor) {
    s32 i = 0;
    u8 *block = D_801038F8;

    Sce_camera_script = D_80103934;
    *(u8 **)(actor + 0xA4) = D_80103AD4;
    do {
        Sce_actor_spawn(block);
        i++;
        block += 0x14;
    } while (i < 3);
}

/* Runs the current cue's routine (the word at +4 of the cue at 0xA4) unless the shot
   number at byte 8 is 0xFF. No argument is set up here; the routine gets the one passed in. */
void func_80100C44(void *scene_arg) {
    u8 *scene = scene_arg;
    if (scene[8] != 0xFF) {
        (*(void (**)())(*(u8 **)(scene + 0xA4) + 4))();
    }
}

RODATA_FILE(01);
typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_80100C84;

/* Runs a talk scene that starts on one of two random voice tracks and then picks the area to go to. */
void Scene32_main(void *arg) {
    extern s8 D_800C1B8B;
    s32 rand(void);
    void Sound_seq_stop_all();
    void Cd_xa_control();
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move();
    void Sce_cue_update();
    s32 func_80042238(u8 *);
    void func_80042314(u8 *);
    void func_80100C44(void *);
    Scene_80100C84 *scene = arg;
    u8 *player = Player_work;

    switch (scene->step) {
    case 0:
        if (func_80042238(Player_work)) {
            Sce_camera_start(0, 0, 0);
            scene->step++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        switch ((rand() >> 8) & 1) {
        case 0:
            Cd_xa_play(0x2001001C);
            break;
        case 1:
            Cd_xa_play(0x2001001D);
            break;
        }
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->timer = 2;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 4:
        Screen_fade_start(2);
        scene->step++;
    case 5:
        func_80100BDC((u8 *)scene);
        scene->step++;
    case 6:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step = 10;
        }
    case 10:
        func_80100C44(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 10 && Screen_fade_state == 0) {
            if (Game_story_phase == 7 && Sce_flag_test(0x21)) {
                Area_change_stage_no = 0x17;
                Area_change_area_no = 3;
                Area_change_pos = 0;
                Area_change_pos_y = 0;
                Area_change_pos_z = 0;
                Area_change_heading = 0;
            } else {
                Area_change_stage_no = 0x1B;
                Area_change_area_no = 6;
                Area_change_pos = -0x40;
                Area_change_pos_y = -1;
                Area_change_pos_z = 0xC0;
                Area_change_heading = 0x800;
            }
            Area_change_state = 2;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            D_800C1B8B = 0;
            player[0] |= 1;
            Cd_xa_control(0, 1, 0);
            func_80042314(Player_work);
        }
        break;
    }
}

/* Area routine that does nothing. */
void func_80100F60(EVE_WORK *work) {
}

RODATA_FILE(02);
/* Moves an object through its scripted path: bobs, sinks, then comes in from the side. */
void func_80100F68(void *arg) {
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[0xE - 0xB];
        s16 height;
        u8 pad10[0x14 - 0x10];
        s16 x, y, z;
    } Work_80100F68;
    Work_80100F68 *work = arg;

    switch (work->step) {
    case 0:
        work->height--;
        if (work->height < -0x31F) {
            work->step++;
        }
        break;
    case 1:
        work->height++;
        if (work->height >= -0x30C) {
            work->step--;
        }
        break;
    case 2:
        work->height = -0x44C;
        work->step++;
        break;
    case 3:
        work->height -= 6;
        if (work->height < -0x12BF) {
            Screen_fade_start(0xB);
            work->step++;
        }
        break;
    case 4:
        work->height -= 6;
        if (work->height < -0x176F) {
            work->step = 7;
        }
        break;
    case 5:
        work->height = -0x4E2;
        work->x = 0x3E8;
        work->z = 0xAF0;
        work->step++;
        break;
    case 6:
        work->z -= 8;
        if (work->z < -0x12B) {
            work->step++;
        }
        break;
    case 7:
        break;
    }
}

/* Area routine that does nothing. */
void func_801010CC(EVE_WORK *work) {
}

M2C_UNK Obj_model_set(void *, M2C_UNK);
M2C_UNK Obj_anim_set(void *, M2C_UNK, M2C_UNK);
extern s32 (*D_80103B04[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0A_r49_main(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 8);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
        Obj_model_set(arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
        M2C_FIELD(arg0, s32 *, 0x78) = 0;
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    case 1:
        break;
    case 2:
        M2C_FIELD(arg0, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        D_80103B04[M2C_FIELD(arg0, u8 *, 9)](arg0);
        break;
    }
    Obj_anim_set(arg0, 0, 0);
}

s32 Obj_model_build_yaw();
s32 Obj_pose_unpack();

/* Starts action 1 once, then runs the actor's animation each frame. */
void func_801011B4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
    Obj_pose_unpack(actor);
    Obj_model_build_yaw(actor);
}

M2C_UNK Obj_anim_step(void *);

// Start the animation on the first frame, then keep stepping it.
void func_80101210(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Obj_anim_step(arg0);
}

/* Runs the routine for the action byte. */
void func_80101264(u8 *obj) {
    D_80103BAC[obj[0x9]](obj);
}

typedef struct {
    s16 x, y, z, pad;
} ActorVec16_801012A0;
typedef struct {
    s32 x, y, z, pad;
} ActorVec32_801012A0;
extern u8 Scene_shot;
extern u8 Scene_part;
extern u8 D_800C4C52;
void func_801014A4();
void func_801014CC();
void func_801014F4();

/* Face shown during the opening scene: sets itself up, then picks eye and mouth scripts by frame. */
void Big_actor06_r49_main(u8 *work) {
    s16 *face;

    *(ActorVec16_801012A0 *)(work + 0x2C) = *(ActorVec16_801012A0 *)(work + 0x14);
    *(ActorVec32_801012A0 *)(work + 0x34) = *(ActorVec32_801012A0 *)(work + 0x1C);
    *(ActorVec16_801012A0 *)(work + 0x5C) = *(ActorVec16_801012A0 *)(work + 0x54);
    work[0xAD] = work[0xAC];
    face = (s16 *)(work + 0x4E0);
    if (work[8] == 0) {
        Obj_model_set(work, 0);
        *(s32 *)(work + 0x158) = 0x2000200;
        *(s32 *)(work + 0x15C) = 0x200;
        *(s16 *)(work + 0x15E) = 0x4210;
        *(s32 *)(work + 0x78) = 0;
        work[0xAC] = 0;
        work[0xAD] = 0xFF;
        face[0] = face[1] = 0;
        func_801014A4(work, face, 0);
        func_801014CC(work, face, 0);
        work[8]++;
    }
    func_80101264(work);
    if (Scene_shot == 1) {
        switch (Scene_part) {
        case 0:
            if (face[0] == 0xA) {
                if (D_800C4C52 == 0) {
                    func_801014CC(work, face, 1);
                    func_801014A4(work, face, 1);
                } else {
                    func_801014CC(work, face, 3);
                    func_801014A4(work, face, 1);
                }
            }
            break;
        case 1:
            switch (face[0]) {
            case 0x32:
                func_801014CC(work, face, 0);
                break;
            case 0x3C:
                func_801014A4(work, face, 1);
                break;
            }
            break;
        }
        func_801014F4(work, face);
        face[0]++;
    }
}

extern s32 D_80103B8C[];

void func_801014A4(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103B8C[index];
}

extern s32 D_80103B9C[];

void func_801014CC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103B9C[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801014F4(u8 *actor, FaceAnim *face) {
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

void Actor27_r49_play(void *);

/* Starts the actor off and gives it its lifetime. */
void Actor27_r49_init(u8 *work) {
    work[0] |= 3;
    work[8]++;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x58) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x56) = 0;
    *(s32 *)(work + 0x78) = 0;
    Actor27_r49_play(work);
    *(s16 *)(work + 0x58) = 0xB4;
}

extern s32 Scene_cue_time;

#define actor ((u8 *)arg)
/* Shows the actor's second pose when scene 1 of event 1 reaches frame 8, and
 * holds the first pose until then. */
void Actor27_r49_play(void *arg) {
    if (actor[9] == 0) {
        if (Scene_shot == 1) {
            if (Scene_part == Scene_shot && Scene_cue_time == 8) {
                actor[0xC] = 1;
                Obj_model_set(actor, (s32)(actor + 0xC));
                Obj_anim_set(actor, 1, 0);
                *(s16 *)(actor + 0x58) = 0;
                actor[9]++;
            }
        } else {
            actor[0xC] = 0;
            Obj_model_set(actor, (s32)(actor + 0xC));
            Obj_anim_set(actor, 0, 0);
        }
    }
}
#undef actor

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
 * These bodies recur across the whole game -- Actor27_r49_free alone has 144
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

void Actor_free(void);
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
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor27_r49_free(void) {
    Actor_free();
}

M2C_UNK Obj_anim_step_pose(void *);
M2C_UNK Obj_model_build_rot(void *);
extern s32 (*Actor27_r49_mode_tbl[])();

/* Entry of actor kind 0x27 (routine 4): runs the mode routine, rounds the position, steps the pose and
   builds the model. */
void Actor27_r49_main(void *actor) {
    Actor27_r49_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Area routine that does nothing. */
void func_801017F4(EVE_WORK *work) {
}

/* Area routine that does nothing. */
void func_801017FC(EVE_WORK *work) {
}

typedef struct {
    u8 pad00[8];
    s8 state;
} Glow_80101804;

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B;
    s16 timer;
    u8 pad0E[6];
    s16 x, y, z;
    u8 pad1A[0x3A];
    s16 pitch, yaw, roll;
} Actor_80101804;

/* Runs the ship's take-off: turns it, lights its two engines in three stages, then flies it away. */
void func_80101804(void *arg) {
    void *func_80102CF4();
    void Obj_move_by_heading();
    extern Glow_80101804 *D_8010E054;
    extern Glow_80101804 *D_8010E058;
    Actor_80101804 *actor = arg;

    switch (actor->step) {
    case 0:
        actor->yaw += 4;
        if (actor->yaw > 0xC41) {
            actor->step++;
        }
        break;
    case 1:
        actor->pitch--;
        actor->yaw += 4;
        if (actor->pitch < -0x1D) {
            actor->step++;
        }
        break;
    case 2:
        actor->timer = 0x46;
        actor->step++;
        break;
    case 3:
        if (--actor->timer == 0) {
            actor->timer = 0x40;
            D_8010E054 = ((void *(*)(void *, s32, s32, s32, s32))func_80102CF4)(actor, 0x14A, 0xA, 0x244, 0);
            D_8010E058 = ((void *(*)(void *, s32, s32, s32, s32))func_80102CF4)(actor, -0x14A, 0xA, 0x244, 0);
            actor->step++;
        }
        break;
    case 4:
        if (--actor->timer == 0) {
            D_8010E054->state = 2;
            D_8010E058->state = 2;
            D_8010E054 = ((void *(*)(void *, s32, s32, s32, s32))func_80102CF4)(actor, 0x14A, 0xA, 0x244, 1);
            D_8010E058 = ((void *(*)(void *, s32, s32, s32, s32))func_80102CF4)(actor, -0x14A, 0xA, 0x244, 1);
            actor->timer = 0x20;
            actor->step++;
        }
        break;
    case 5:
        if (--actor->timer == 0) {
            actor->timer = 0x28;
            D_8010E054->state = 2;
            D_8010E058->state = 2;
            D_8010E054 = ((void *(*)(void *, s32, s32, s32, s32))func_80102CF4)(actor, 0x14A, 0xA, 0x244, 2);
            D_8010E058 = ((void *(*)(void *, s32, s32, s32, s32))func_80102CF4)(actor, -0x14A, 0xA, 0x244, 2);
            actor->step++;
            if (Game_story_phase != 7 || Sce_flag_test(0x21) == 0) {
                Screen_fade_start(0xB);
            }
        }
        break;
    case 6:
        actor->y -= 2;
        actor->x += 0x18;
        actor->roll -= 0x10;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x900, -0xFA, 0);
        if (--actor->timer == 0) {
            D_8010E054->state = 2;
            D_8010E058->state = 2;
            actor->x = -0x12AC;
            actor->y = -0x76C;
            actor->z = 0x118;
            actor->step++;
        }
        break;
    case 7:
        break;
    }
}

/* Places the object on its first frame, then moves it down three units a frame. */
void func_80101B20(u8 *obj) {
    switch (obj[0xA]) {
    case 0:
        *(s16 *)(obj + 0x14) = -0x12AC;
        *(s16 *)(obj + 0x16) = -0x76C;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x56) = 0;
        *(s16 *)(obj + 0x18) = 0x118;
        obj[0xA]++;
        break;
    case 1:
        *(u16 *)(obj + 0x16) += 3;
        break;
    }
}

#define actor ((u8 *)arg0)
/* Initialises the model on the first pass, then runs the handler for the current action. */
void Actor0A_r50_main(void *arg0) {
    extern void (*D_80103BC4[])(void *);
    if (actor[8] == 0) {
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        *(s32 *)(actor + 0x78) = 0;
        *(s32 *)(actor + 0x10) = 0;
        *(s16 *)(actor + 0x15E) = 0x4210;
        actor[0] |= 2;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, 0, 0);
        *(s16 *)(actor + 0x56) = 0x800;
        actor[8]++;
    }
    D_80103BC4[actor[9]](actor);
    Obj_anim_step(actor);
}
#undef actor

// Starts the animation once, then plays it or hides the actor as the scene step asks.
void func_80101C4C(u8 *actor) {
    extern u8 Scene_shot;
    extern u8 Scene_part;
    M2C_UNK Obj_model_build_yaw();
    M2C_UNK Obj_pose_unpack();

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
    if (Scene_shot == 1) {
        if (Scene_part == Scene_shot) {
            Obj_anim_step(actor);
            return;
        }
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
}

/* Area routine that does nothing. */
void func_80101CE0(EVE_WORK *work) {
}

/* Runs the routine for the action byte. */
void func_80101CE8(u8 *obj) {
    D_80103C5C[obj[0x9]](obj);
}

#include "stage_st16_vec_80101d24.h"
/* Keeps the previous position and angles, then drives the face animation from the script timer. */
void Big_actor06_r50_main(u8 *actor) {
    u8 *face;
    extern u8 Scene_shot, Scene_part;
    void func_80101F34();
    void func_80101F5C();
    void func_80101F84();
    void func_80101FAC();
    void func_80101FD4();

    *(SVec_80101D24 *)(actor + 0x2C) = *(SVec_80101D24 *)(actor + 0x14);
    *(LVec_80101D24 *)(actor + 0x34) = *(LVec_80101D24 *)(actor + 0x1C);
    *(SVec_80101D24 *)(actor + 0x5C) = *(SVec_80101D24 *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    face = actor + 0x4E0;
    if (actor[8] == 0) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 0;
        actor[0xAD] = 0xFF;
        *(s16 *)(face + 2) = 0;
        *(s16 *)face = 0;
        ((void (*)(void *, void *, s32))func_80101F34)(actor, face, 0);
        ((void (*)(void *, void *, s32))func_80101F5C)(actor, face, 0);
        actor[8]++;
    }
    ((void (*)(void *))func_80101CE8)(actor);
    if (*(u8 *)&Scene_shot == 1) {
        switch (*(u8 *)&Scene_part) {
        case 0:
            switch (*(s16 *)face) {
            case 0x28:
                ((void (*)(void *, void *, s32))func_80101F5C)(actor, face, 1);
                ((void (*)(void *, void *, s32))func_80101F34)(actor, face, 1);
                break;
            case 0x78:
                ((void (*)(void *, void *, s32))func_80101F5C)(actor, face, 0);
                break;
            }
            break;
        case 1:
            switch (*(s16 *)face) {
            case 0xAA:
                ((void (*)(void *, void *, s32))func_80101FAC)(actor, face, 1);
                ((void (*)(void *, void *, s32))func_80101F84)(actor, face, 1);
                break;
            case 0xDC:
                ((void (*)(void *, void *, s32))func_80101F5C)(actor, face, 0);
                break;
            }
            break;
        }
        ((void (*)(void *, void *))func_80101FD4)(actor, face);
        (*(u16 *)face)++;
    }
}

extern s32 D_80103C3C[];

void func_80101F34(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103C3C[index];
}

extern s32 D_80103C4C[];

void func_80101F5C(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103C4C[index];
}

extern s32 D_80103C44[];

void func_80101F84(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103C44[index];
}

extern s32 D_80103C54[];

void func_80101FAC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103C54[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80101FD4(u8 *actor, FaceAnim *face) {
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

void Actor27_r50_play(void *);

/* Starts the actor off and gives it its lifetime. */
void Actor27_r50_init(u8 *work) {
    work[0] |= 3;
    work[8]++;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x58) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x56) = 0;
    *(s32 *)(work + 0x78) = 0;
    Actor27_r50_play(work);
    *(s16 *)(work + 0x58) = 0xB4;
}

#define actor ((u8 *)arg)
/* Take pose 1 once both switches are on; hold pose 0 while the first is off. */
void Actor27_r50_play(void *arg) {
    if (actor[9] == 0) {
        if (Scene_shot == 1) {
            if (Scene_part == Scene_shot) {
                actor[0xC] = 1;
                Obj_model_set(arg, (s32)(arg + 0xC));
                Obj_anim_set(arg, 1, 0);
                *(s16 *)(actor + 0x58) = 0;
                actor[9]++;
            }
        } else {
            actor[0xC] = 0;
            Obj_model_set(arg, (s32)(arg + 0xC));
            Obj_anim_set(arg, 0, 0);
        }
    }
}
#undef actor

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor27_r50_free alone has 144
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
void Actor27_r50_free(void) {
    Actor_free();
}

M2C_UNK Obj_anim_step_pose(void *);
M2C_UNK Obj_model_build_rot(void *);
extern s32 (*Actor27_r50_mode_tbl[])();

/* Entry of actor kind 0x27 (routine 4): runs the mode routine, rounds the position, steps the pose and
   builds the model. */
void Actor27_r50_main(void *actor) {
    Actor27_r50_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

#include "stage_effect_vec.h"
void Effect_free(void *work);
s32 rcos(s32);
s32 rsin(s32);
M2C_UNK RotMatrixY(s16, void *);
void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* A piece that circles its parent effect: angle and radius are stepped each frame (the radius speed keeps
 * falling), and it is freed when the radius goes below 0. The circle is turned to the stored heading. */
void func_801022C0(u8 *piece) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    s32 angle;
    s32 turn;
    s32 heading;

    *(s32 *)(piece + 0x34) += 0x8000;
    *(s32 *)(piece + 0x38) -= 0x147A;
    *(s16 *)(piece + 0x2E) += *(s32 *)(piece + 0x38) >> 16;
    turn = *(s16 *)(piece + 0x36);
    angle = (*(u16 *)(piece + 0x2C) + turn) & 0xFFF;
    *(s16 *)(piece + 0x2C) = angle;
    if (*(s16 *)(piece + 0x2E) < 0) {
        Effect_free(piece);
        return;
    }
    offset.x = (rcos(angle) * *(s16 *)(piece + 0x2E)) >> 12;
    offset.y = (rsin(*(s16 *)(piece + 0x2C)) * *(s16 *)(piece + 0x2E)) >> 12;
    offset.z = 0;
    matrix[1] = 0;
    matrix[3] = 0;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[2] = 0x1000;
    matrix[4] = 0x1000;
    heading = *(s16 *)(piece + 0x30);
    matrix[0] = 0x1000;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, &offset, &turned);
    *(s16 *)(piece + 0x1C) = *(s16 *)(*(u8 **)(piece + 0x28) + 0x1C) + turned.x;
    *(s16 *)(piece + 0x1E) = *(s16 *)(*(u8 **)(piece + 0x28) + 0x1E) + turned.y;
    *(s16 *)(piece + 0x20) = *(s16 *)(*(u8 **)(piece + 0x28) + 0x20) + turned.z;
}

typedef struct { u8 flags, pad1[7], step; } Actor_80117CCC;
#define actor ((Actor_80117CCC *)arg)
/* A spawned piece: marks it drawn on its first frame, then moves it around its parent. */
M2C_UNK func_80102404(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_801022C0)(actor);
}
#undef actor

extern s8 Game_stage_no;

/* Screen overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and the start size, then moves to the next step. */
/* First frame of the variant 0 glow: drawn, texture page by stage, grey, start values for the pieces it will
 * throw; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
M2C_UNK func_8010244C(glow)
    u8 *glow;
{
    glow[0xE] = 0;
    glow[0] |= 2;
    if (Game_stage_no == 0x16) {
        *(s32 *)(glow + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(glow + 0x14) = 0x3C880026;
    }
    *(s32 *)(glow + 0x18) = 0x2E808080;
    *(s32 *)(glow + 0x38) = 0xA0000;
    *(s16 *)(glow + 0x26) = 0;
    *(s32 *)(glow + 0x34) = 0;
    *(s32 *)(glow + 0x3C) = 0xFFFF0000;
    glow[8]++;
}

#include "stage_spin_frame.h"
extern SpinFrame D_80103C70[];
void *Effect_alloc();
s32 rand(void);

/* The thing that throws the pieces. It sits at a fixed offset from its
 * parent, turned to the parent's heading, and speeds up until it reaches
 * full speed. Its picture cycles through four frames, and every fourth
 * frame it throws one new piece at a random angle and distance. */
#define work ((u8 *)arg)
/* Each frame the glow sits at its offset from the parent, turned to the parent's heading; it grows up to 0x90
 * and cycles four pictures. Every 4th frame it spawns one circling piece at a random angle and radius. */
M2C_UNK func_801024B8(void *arg) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;
    s16 angle;
    s16 radius;
    s32 spin;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(work + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(work + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(work + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    if (*(s32 *)(work + 0x34) < 0x900000) {
        *(s32 *)(work + 0x34) += 0x170A3;
        *(s32 *)(work + 0x38) += 0x8000;
        *(s32 *)(work + 0x3C) -= 0x147A;
    }
    *(u16 *)(work + 0x26) = (*(u16 *)(work + 0x26) + 1) & 3;
    spin = *(s16 *)(work + 0x36);
    *(s16 *)(work + 0x24) = spin;
    work[0x22] = D_80103C70[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_80103C70[*(u16 *)(work + 0x26)].v;
    work[0xE]++;
    if ((s8)work[0xE] == 4) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = 0;
            piece[0xC] = 6;
            piece[0xD] = 1;
            angle = rand() & 0xFFF;
            radius = (rand() & 0x1F) + 0x64;
            *(s32 *)(piece + 0x14) = 0x3C48002E;
            *(s16 *)(piece + 0x24) = 0x12;
            piece[0x22] = 0x80;
            *(s32 *)(piece + 0x18) = 0x2E202020;
            piece[0x23] = 0xA0;
            *(u8 **)(piece + 0x28) = work;
            *(s16 *)(piece + 0x2C) = angle;
            *(s16 *)(piece + 0x2E) = radius;
            *(s16 *)(piece + 0x30) = heading;
            *(s32 *)(piece + 0x34) = *(s32 *)(work + 0x38);
            *(s32 *)(piece + 0x38) = *(s32 *)(work + 0x3C);
        }
        work[0xE] = 0;
    }
}
#undef work

M2C_UNK func_80102404(void *);
M2C_UNK func_8010244C();
M2C_UNK func_801024B8(void *);

/* Variant 0. The glow (byte 0xD is 0) is set up in mode 0 and run at once; a piece it spawned is moved. */
void func_801026CC(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
            func_8010244C();
        }
        func_801024B8(effect);
        return;
    }
    func_80102404(effect);
}

/* Second overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and moves to the next step. */
/* First frame of the variant 1 glow: drawn, texture page by stage, grey; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
M2C_UNK func_80102730(glow)
    u8 *glow;
{
    glow[0] |= 2;
    if (Game_stage_no == 0x16) {
        *(s32 *)(glow + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(glow + 0x14) = 0x3C880026;
    }
    *(s32 *)(glow + 0x18) = 0x2E808080;
    *(s16 *)(glow + 0x26) = 0;
    glow[8]++;
}

#include "stage_glow_frame.h"
extern GlowFrame D_80103C80[];

/* A glow that rides on its parent at a fixed offset turned to the parent's heading; its picture (texture
 * corner and size) cycles through four frames of a table. */
void func_80102788(u8 *glow) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    s16 heading;

    parent = *(u8 **)(glow + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(glow + 0x2C);
    offset.y = *(s16 *)(glow + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(glow + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(glow + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(glow + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(glow + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    (*(u16 *)(glow + 0x26))++;
    if (*(u16 *)(glow + 0x26) == 4) {
        *(u16 *)(glow + 0x26) = 0;
    }
    glow[0x22] = D_80103C80[*(u16 *)(glow + 0x26)].u;
    glow[0x23] = D_80103C80[*(u16 *)(glow + 0x26)].v;
    *(s16 *)(glow + 0x24) = D_80103C80[*(u16 *)(glow + 0x26)].size;
}

M2C_UNK func_80102730();
void func_80102788(u8 *work);

/* Variant 1: sets the glow up in mode 0 and runs it each frame; does nothing when byte 0xD is set. */
void func_801028C8(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
            func_80102730();
        }
        func_80102788(effect);
    }
}

extern s32 D_80103C90[];

/* Each frame takes the next colour from the table and grows by 16, up to 288; frees itself on the 8th. */
void func_8010291C(s8 *flash) {
    flash[0xF]++;
    if (flash[0xF] == 8) {
        Effect_free(flash);
    } else {
        *(s32 *)(flash + 0x18) = D_80103C90[flash[0xF]];
        *(u16 *)(flash + 0x24) += 0x10;
        if (*(u16 *)(flash + 0x24) > 0x120) {
            *(u16 *)(flash + 0x24) = 0x120;
        }
    }
}

typedef struct { u8 flags, pad1[7], step; } Actor_80118264;
#define actor ((Actor_80118264 *)arg)
/* A spawned piece: marks it drawn on its first frame, then moves it around its parent. */
M2C_UNK func_8010299C(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_8010291C)(actor);
}
#undef actor

/* Goes to the next mode. */
M2C_UNK func_801029E4(effect)
u8 *effect;
{
    effect[8]++;
}

/* Spawns two variant 2 pieces (sizes 0x90 and 0x24) at the stored offset from the parent, turned to the
 * parent's heading, in the stage's texture page. Does not free the emitter here. */
void func_801029F8(u8 *emitter) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;

    parent = *(u8 **)(emitter + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(emitter + 0x2C);
    offset.y = *(s16 *)(emitter + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(emitter + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    piece = Effect_alloc();
    if (piece != NULL) {
        piece[0] = 1;
        piece[2] = 6;
        piece[3] = 2;
        piece[0xC] = 6;
        piece[0xD] = 1;
        piece[0xE] = 0;
        piece[0xF] = 0;
        if (Game_stage_no == 0x16) {
            *(s32 *)(piece + 0x14) = 0x3CC80027;
        } else {
            *(s32 *)(piece + 0x14) = 0x3C880026;
        }
        *(s16 *)(piece + 0x24) = 0x90;
        piece[0x22] = 0xA0;
        piece[0x23] = 0x20;
        *(s16 *)(piece + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
        *(s16 *)(piece + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
        *(s16 *)(piece + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
        *(s32 *)(piece + 0x18) = 0x2E808080;
    }
    piece = Effect_alloc();
    if (piece != NULL) {
        piece[0] = 1;
        piece[2] = 6;
        piece[3] = 2;
        piece[0xC] = 6;
        piece[0xD] = 1;
        piece[0xE] = 1;
        piece[0xF] = 0;
        if (Game_stage_no == 0x16) {
            *(s32 *)(piece + 0x14) = 0x3CC80027;
        } else {
            *(s32 *)(piece + 0x14) = 0x3C880026;
        }
        *(s16 *)(piece + 0x24) = 0x24;
        piece[0x22] = 0xA0;
        piece[0x23] = 0x20;
        *(s16 *)(piece + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
        *(s16 *)(piece + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
        *(s16 *)(piece + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
        *(s32 *)(piece + 0x18) = 0x2E808080;
    }
}

M2C_UNK func_8010299C(void *);
M2C_UNK func_801029E4();
void func_801029F8(u8 *work);

/* Variant 0. The glow (byte 0xD is 0) is set up in mode 0 and run at once; a piece it spawned is moved. */
void func_80102BEC(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
            func_801029E4();
        }
        func_801029F8(effect);
        return;
    }
    func_8010299C(effect);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102C50(void) {
}

void func_80102C50(void);

/* Variant 3: a spawned piece (byte 0xD set) runs the same flash routine as variant 2; the emitter does nothing. */
void func_80102C58(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        func_80102C50();
        return;
    }
    func_8010299C(effect);
}

extern s32 (*D_80103CB0[])();

/* Entry: frees the effect in mode 2, else runs the routine for its variant. */
void Effect06_main(void *effect) {
    if (M2C_FIELD(effect, u8 *, 8) == 2) {
        Effect_free(effect);
        return;
    }
    D_80103CB0[M2C_FIELD(effect, u8 *, 3)]();
}

/* Starts an effect of kind 6 and the given variant, tied to `owner` at an
   offset from it. Returns the effect, or NULL when none is free. */
void *func_80102CF4(s32 owner, s16 x, s16 y, s16 z, u8 kind) {
    u8 *effect = Effect_alloc();
    if (effect != NULL) {
    effect[0] = 1;
    effect[2] = 6;
    effect[3] = kind;
    effect[0xD] = 0;
    *(s32 *)(effect + 0x28) = owner;
    *(s16 *)(effect + 0x2C) = x;
    *(s16 *)(effect + 0x2E) = y;
    *(s16 *)(effect + 0x30) = z;
        return effect;
    }
    return NULL;
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_80103E78[];

/* Starts the palette animation for this variant and goes to mode 1. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80103E78[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801030B4(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801030B4(PaletteAnim *anim);
void func_80102EC0(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the palette animation after its delay, closes itself at the end, and writes the colours. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801030B4(work)) {
        Close_EVE_WORK(work);
    }
    func_80102EC0((PaletteAnim *)work);
}

extern PaletteTarget D_80103EE4[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_80102EC0(PaletteAnim *anim) {
    s32 first = D_80103EE4[anim->kind].first;
    u16 blend = D_80103EE4[anim->kind].blend;
    s32 count = D_80103EE4[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. Returns -1 when
 * the last step (next = -1) has run its full time. */
s32 func_801030B4(PaletteAnim *anim) {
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

