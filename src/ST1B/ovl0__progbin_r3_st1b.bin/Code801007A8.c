#include "common.h"
#include "auto_draft.h"

/* Does nothing. */
void func_8010021C(void *arg) {
}

/* Does nothing. */
void func_80100224(void *arg) {
}

/* Runs the actor's second behaviour function unless its state byte is 0xFF. */
void func_8010022C(void *arg) {
    u8 *work = arg;
    if (work[8] != 0xFF) {
        (*(void (**)())(*(u8 **)(work + 0xA4) + 4))();
    }
}

/* Scene start: waits, raises a scene flag, then sets up a screen fade and switches this object off. */
void Scene54_main(u8 *actor) {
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
    s32 Sce_flag_on(s32);
    s32 Screen_fade_start(s32);

    switch (actor[4]) {
    case 0:
        Screen_fade_start(0xA);
        actor[4]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_flag_on(0x22D);
            actor[4]++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 8;
        Area_change_area_no = 1;
        Area_change_pos = -0x100;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0x80;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        actor[0] = 0;
        break;
    }
}

/* Once the player is ready, saves the player position, starts the scene and sets its camera values. */
void func_80100378(u8 *work) {
    extern struct PL_WORK2 Player_work;
    extern s8 Player_mode;
    extern s8 Player_action;
    extern u16 Player_pos_y;
    extern u16 Player_pos_z;
    extern u8 Player_status_flag;
    extern s32 Player_place_x_fixed;
    extern s32 Player_place_y_fixed;
    extern s32 Player_place_z_fixed;
    extern u16 Player_place_x;
    extern u16 Player_place_y;
    extern u16 Player_place_z;
    extern s16 Player_place_rot_x;
    extern s16 Player_place_heading;
    extern s16 Player_place_rot_z;
    extern s32 D_800BC740;
    extern s32 D_800BC744;
    extern s32 D_800BC748;
    extern s32 D_800BC770;
    extern s32 D_800BC774;
    extern s32 D_800BC778;
    extern s32 Player_pos;
    s32 func_80042238();
    void Sce_camera_start(s32, s32, s32);

    if (func_80042238(&Player_work) != 0) {
        Player_mode = 3;
        Player_action = 1;
        Player_place_heading = 0xB2C;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Player_status_flag |= 0x10;
        Player_place_x = *(u16 *)&Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = Player_place_x << 16;
        Player_place_y_fixed = Player_place_y << 16;
        Player_place_z_fixed = Player_place_z << 16;
        Sce_camera_start(0, 0, 0);
        D_800BC740 = 0xFFEE0000;
        D_800BC744 = 0xFF690000;
        D_800BC748 = 0xFFCC0000;
        D_800BC770 = 0x10000000;
        D_800BC774 = 0;
        D_800BC778 = 0;
        work[5] = 0;
        work[6] = 0;
        work[7] = 0;
        work[4]++;
    }
}

struct PL_WORK2;
extern struct PL_WORK2 Player_work;
extern u8 Moji_flag[8];
s32 MojiTaskExec2(s32, s32);

typedef struct {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    s32 x18;
    u8 pad1C[0x40 - 0x1C];
    s32 x40;
} Camera_801004B4;

typedef struct {
    u8 pad0[8];
    s16 x8;
    s16 xA;
    s16 xC;
    u8 padE[0x12 - 0xE];
    s16 x12;
    s8 step;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 x18;
    u8 x19;
} Fade_801004B4;

/* Runs the opening scene one step at a time: messages, a camera move, a screen fade, then the next routine. */
void func_801004B4(u8 *work) {
    extern s16 Screen_fade_state;
    extern u8 Camera_mode;
    extern Camera_801004B4 D_800BC730;
    extern u8 Area_change_work[];
    void Camera_reset();
    Camera_801004B4 *camera = &D_800BC730;
    Fade_801004B4 *fade = (Fade_801004B4 *)Area_change_work;
    u8 *player = (u8 *)&Player_work;
    s8 step;

    switch (work[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            MojiTaskExec2(0, 0xA);
            work[5]++;
        }
        break;
    case 1:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player[8] = 3;
            player[9] = 1;
            player[0x448] = 0x30;
            player[0x168] = 0xC;
            player[0x169] = 0xC;
            player[0xBD] |= 0x10;
            *(s32 *)(work + 0x10) = 8;
            work[5]++;
        }
        break;
    case 2:
        camera->x40 += (s32)0xFF658000;
        camera->x10 += (s32)0xFFE74000;
        camera->x14 += 0x52000;
        camera->x18 += (s32)0xFFF7A000;
        if (--*(s32 *)(work + 0x10) == 0) {
            camera->x10 = 0xFF280000;
            camera->x14 = 0xFF920000;
            camera->x18 = 0xFF890000;
            camera->x40 = 0x0B2C0000;
            MojiTaskExec2(0, 0xB);
            work[5]++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            fade->step = 1;
            fade->x16 = 0x1B;
            fade->x17 = 7;
            fade->x8 = 0xC1;
            fade->xA = -1;
            fade->xC = -0x101;
            fade->x12 = 0;
            fade->x15 = 0;
            fade->x19 = 9;
            fade->x18 = 1;
            work[5]++;
        }
        break;
    case 4:
        step = fade->step;
        if (step == 2) {
            fade->step = step + 1;
            Camera_mode = 1;
            Camera_reset();
            work[5]++;
        }
        break;
    case 5:
        if (fade->step == 0) {
            MojiTaskExec2(0, 0x2D);
            player[0x448] = 0;
            player[0x168] = 0;
            player[0x169] = 0;
            work[5]++;
        }
        break;
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work[5]++;
        }
        break;
    case 7:
        work[5] = 0;
        work[4]++;
        break;
    }
}
/* Resets the player, issues a system request, then clears the caller's flag. */
void func_80100724(u8 *flag) {
    extern struct PL_WORK2 Player_work;
    void func_80042314();
    void Cd_xa_control();

    ((void (*)(void *))func_80042314)(&Player_work);
    Cd_xa_control(0, 1, 0);
    *flag = 0;
}

/* Calls the handler for the object's current step. */
void Scene56_main(void *arg) {
    extern void (*D_8010C574[])();
    u8 *work = arg;
    D_8010C574[work[4]]();
}

#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_path_actor.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
extern SCE_TBL D_8010D938;
extern SCE_TBL D_8010D8C0;
extern SCE_TBL D_8010D8E0;
extern SCE_TBL D_8010D900;
extern SCE_TBL D_8010D928;
extern SCE_TBL D_8010D8C8;
extern SCE_TBL D_8010D8E8;
extern SCE_TBL D_8010D908;
extern SCE_TBL D_8010D8D0;
extern SCE_TBL D_8010D8F0;
extern SCE_TBL D_8010D910;
extern SCE_TBL D_8010D8D8;
extern SCE_TBL D_8010D8F8;
extern SCE_TBL D_8010D918;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_8010E4E4[])(u8 *);
extern void (*D_8010E534[])(u8 *);
extern void (*D_8010E5D0[])(u8 *);
extern void (*D_8010E62C[])(u8 *);
extern void (*D_8010E698[])(u8 *);
extern void (*D_8010E6A8[])(u8 *);
extern void (*D_8010E6B4[])(u8 *);
extern void (*D_8010E6CC[])(u8 *);
extern void (*D_8010E6E0[])(u8 *);
extern void (*D_8010E910[])(u8 *);
extern void (*D_8010E92C[])(u8 *);
extern void (*D_8010EA5C[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Eve_work11_mode_tbl[])(u8 *);
extern void (*Eve_work14_mode_tbl[])(u8 *);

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

extern u8 Player_weapon_mode;
extern u8 D_800B55FF;
extern u8 Game_exit_stage_no, Game_exit_area_no;
extern u8 D_800C1B8B;
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 func_8005DC10();
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern s8 Area_change_pos_from_list;
void func_80100A20(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_80100818;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_80100818;
typedef struct { u8 b[0x28]; } Panel_80100818;
typedef struct { u8 b[8]; } Part_80100818;

/* Loads the selected screen: fills the texture slot in scratch memory from the
   screen's rectangle, uploads it, sets the player's flag for the room, then
   sets up the panel and the stage data. */
void Stage_area_enter(void) {
    extern u8 D_800C1B88;
    extern s32 D_8010C8C4[];
    extern void *D_8010CB18[];
    extern void *D_8010CD7C[];
    extern Panel_80100818 D_8010CDA0[];
    extern Part_80100818 D_8010CF08[];
    extern s32 D_8010D108[];
    extern TexRect_80100818 Map_area_grids[];
    s8 *room = &Game_area_no;
    s32 i;
    TexSlot_80100818 *slot = (TexSlot_80100818 *)0x1F800040;
    u8 *player;
    u8 width, height, x, y;
    void *data;
    u32 buffer = 0x8015C000;

    ((void (*)(s32))Bg_init)(D_8010C8C4[*room]);
    i = *room;
    width = Map_area_grids[i].w;
    slot->w = width;
    height = Map_area_grids[i].h;
    slot->h = height;
    x = Map_area_grids[i].x;
    slot->x = x;
    y = Map_area_grids[i].y;
    slot->right = width + x;
    slot->y = y;
    slot->bottom = height + y;
    data = Map_area_grids[i].data;
    slot->buffer = buffer;
    slot->data = data;
    player = (u8 *)&Player_work;
    if (Game_story_phase != 0xB) {
        switch (i) {
        case 1:
            Game_exit_stage_no = 0x1B;
            Game_exit_area_no = 1;
            D_800C1B8B = 0;
        case 0:
        case 2:
            player[0x44E] = 1;
            break;
        default:
            player[0x44E] = 0;
            break;
        }
    } else {
        D_800C1B88 = 0;
        D_800C1B8B = 0;
        Player_weapon_mode = 0;
        D_800B55FF = 0;
    }
    room = &Game_area_no;
    *(void **)0x1F800050 = D_8010CD7C[*room];
    ((void (*)(void *, s32))Obj_list_create)(D_8010CB18[*room], Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_8010CF08[D_8010D108[*room]], &D_8010CDA0[*room]);
    ((void (*)(s32))func_8005DC10)(0);
    func_80100A20();
}

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 D_8010DAA0[];
extern u8 D_8010DAA8[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Set up the stage's data for the current area. */
void func_80100A20(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(D_8010DAA0, D_8010DAA8 + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

extern u8 Sce_area_work[];
extern s32 *D_8010D204[];
extern void (*D_8010D950[])(void *);
extern M2C_UNK Sce_flag_on(M2C_UNK);
extern s8 Game_area_no;

// Run the room's entry handler, then the per-area handler once flag 0x1FF is set.
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        if (Game_story_phase != 0xB) {
            D_8010D950[Game_area_no](Sce_area_work);
        } else {
            Sce_flag_on(0x1FF);
        }
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_8010D204[Game_story_phase];
        ((void (*)(void *)) row[Game_area_no])(Sce_area_work);
    }
}

void func_80100B30(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D938);
        evp->x4++;
    }
}

extern SCE_TBL D_8010D940;
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Plays scene 0x48 on the first visit, sets the room up after that, then plays scene 0x49 on flag 0x4E. */
void func_80100B84(u8 *work) {
    switch (work[4]) {
    case 0:
        if (!Sce_flag_test(0x4D)) {
            Sce_flag_on(0x4D);
            Sce_event_start(0x48);
        } else {
            Sce_actor_spawn_table(&D_8010D940);
            if (!Sce_flag_test(0x70)) {
                Sce_flag_on(0x70);
                Screen_fade_start(2);
            }
            work[4] = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x4E) && !(*(s32 *)Moji_flag & 0x08000000)) {
            Sce_flag_on(0x4E);
            Sce_event_start(0x49);
            work[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_actor_remove(M2C_UNK);
extern SCE_TBL D_8010D948;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C68(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        Sce_actor_spawn_table(&D_8010D948);
        if (Sce_flag_test(0x6F) == 0) {
            Sce_actor_remove(0);
            Sce_actor_remove(1);
            Sce_actor_remove(2);
        }
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

void func_80100CE4(EVE_WORK *evp) {
}

void func_80100CEC(EVE_WORK *evp) {
}

void func_80100CF4(EVE_WORK *evp) {
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100CFC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if ((Sce_flag_test(0x33) == 0) && (Sce_flag_test(0x21) != 0)) {
            Sce_event_start(0x56);
            Sce_flag_on(0x33);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80100D68(EVE_WORK *evp) {
}

void func_80100D70(EVE_WORK *evp) {
}

void func_80100D78(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8C0);
        evp->x4 = 0xFF;
    }
}

void func_80100DC4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8E0);
        evp->x4 = 0xFF;
    }
}

void func_80100E10(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D900);
        evp->x4 = 0xFF;
    }
}

void func_80100E5C(EVE_WORK *evp) {
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern SCE_TBL D_8010D920;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E64(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if ((Sce_flag_test(0x33) == 0) && (Sce_flag_test(0x21) != 0)) {
            Sce_event_start(0x56);
            Sce_flag_on(0x33);
        } else {
            Sce_actor_spawn_table(&D_8010D920);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80100EE8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D928);
        evp->x4 = 0xFF;
    }
}

void func_80100F34(EVE_WORK *evp) {
}

void func_80100F3C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8C8);
        evp->x4 = 0xFF;
    }
}

void func_80100F88(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8E8);
        evp->x4 = 0xFF;
    }
}

void func_80100FD4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D908);
        evp->x4 = 0xFF;
    }
}

void func_80101020(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8D0);
        evp->x4 = 0xFF;
    }
}

void func_8010106C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8F0);
        evp->x4 = 0xFF;
    }
}

void func_801010B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D910);
        evp->x4 = 0xFF;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101104(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80101120(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D928);
        evp->x4 = 0xFF;
    }
}

void func_8010116C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8D8);
        evp->x4 = 0xFF;
    }
}

void func_801011B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D8F8);
        evp->x4 = 0xFF;
    }
}

void func_80101204(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010D918);
        evp->x4 = 0xFF;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK Sce_actor_spawn_unslotted(M2C_UNK *);
extern M2C_UNK D_8010D974;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101250(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x235) != 0) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        } else if (Sce_flag_test(0x22D) == 0) {
            if ((Sce_flag_test(0x22C) != 0) && (Sce_flag_test(0x22E) == 0)) {
                Sce_actor_spawn_unslotted(&D_8010D974);
            }
        } else if ((Sce_flag_test(0x22C) != 0) && (Sce_flag_test(0x22E) == 0)) {
            Sce_event_start(0x54);
            M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

s32 func_80101340(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

s32 func_801013A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

extern M2C_UNK D_8010D988;
extern M2C_UNK D_8010DA8C;
void func_8010157C(void);

/* Starts the scene's event when its flags allow it. Returns 1 once the event
 * is over. */
s32 func_80101400(u8 *work) {
    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x239) != 0) {
            func_8010157C();
        }
        if (Sce_flag_test(0x2A) != 0 && Sce_flag_test(0x249) == 0) {
            Sce_actor_spawn_unslotted(&D_8010DA8C);
            Sce_flag_on(0x249);
            work[4] = 0xFF;
        } else if (Sce_flag_test(0x238) != 0 && Sce_flag_test(0x239) == 0) {
            Sce_flag_on(0x239);
            Sce_actor_spawn_unslotted(&D_8010D988);
        }
        break;
    case 0xFF:
        return 1;
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
void func_8010157C(void);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_801014E4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if ((Sce_flag_test(0x2A) != 0) && (Sce_flag_test(0x249) == 0)) {
            Sce_flag_off(0x22D);
        } else if (Sce_flag_test(0x239) != 0) {
            func_8010157C();
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

s32 func_8010155C(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

#include "stage_st03_prop_entry.h"
s32 Sce_flag_test(s32);
extern s8 Game_area_no;
extern u16 D_800C1B72;
extern u8 D_8010DB08[];
extern u8 D_8010DB0C[];

/* Advances a three-stage flag cycle on a timer and spawns that stage's entries. */
void func_8010157C(void) {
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
        count = &D_8010DB0C[(u8)bits];
        first = 0xA;
    } else {
        count = &D_8010DB08[(u8)bits];
        first = 2;
    }
    for (i = 0; i < *count; i++) {
        Sce_actor_spawn_unslotted((M2C_UNK *)&((St03PropEntry *)&D_8010D974)[first + i]);
    }
}

/* Drives the second object's animation state on three cue times. */
void func_80101724(u8 *cue) {
    u8 *obj;

    if (*(s32 *)(cue + 0x10) == 0) {
        obj = *(u8 **)(cue + 0x2C);
        obj[9] = 5;
        obj[0xA] = 0;
        obj = *(u8 **)(cue + 0x38);
        obj[0] &= 0xFD;
    }
    if (*(s32 *)(cue + 0x10) == 0xC8) {
        obj = *(u8 **)(cue + 0x2C);
        obj[0xA]++;
    }
    if (*(s32 *)(cue + 0x10) == 0x15F) {
        obj = *(u8 **)(cue + 0x2C);
        obj[9] = 0;
        obj[0xA] = 0;
        *(s32 *)(obj + 0x20) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017B0(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xF0420000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFF380000;
    }
}

#define actor ((u8 *)arg0)
/* Cues the partner objects at set frames of the scene. */
void func_801017E8(void *arg0) {
    u8 *obj;

    if (*(s32 *)(actor + 0x10) == 0) {
        obj = *(u8 **)(actor + 0x2C);
        obj[9] = 2;
        *(s32 *)(obj + 0x1C) = 0xF0920000;
        obj[0xA] = 0;
        *(s32 *)(obj + 0x24) = 0xFD120000;
    }
    if (*(s32 *)(actor + 0x10) == 0x64) {
        obj = *(u8 **)(actor + 0x30);
        obj[0xD] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x19) {
        obj = *(u8 **)(actor + 0x30);
        obj[0xC] = 1;
    }
    if (*(s32 *)(actor + 0x10) == 0x82) {
        obj = *(u8 **)(actor + 0x30);
        obj[0xC] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x8C) {
        obj = *(u8 **)(actor + 0x30);
        obj[0xC] = 1;
    }
    if (*(s32 *)(actor + 0x10) == 0x13B) {
        obj = *(u8 **)(actor + 0x30);
        obj[0xC] = 0;
    }
}
#undef actor

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801018AC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x34);
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0xA8C;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xEF980000;
        M2C_FIELD(temp_v1, s8 *, 9) = 0;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFCAE0000;
    }
}

#include "stage_cue_801018e8.h"
// At frame 0x78 puts both cutscene models into pose 1.
void func_801018E8(Scene_801018E8 *scene) {
    Model_801018E8 *model;

    if (scene->timer == 0x78) {
        model = scene->first;
        model->state = 1;
        model->step = 0;
        model = scene->second;
        model->state = 1;
        model->step = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101920(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xF0920000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFD120000;
        M2C_FIELD(temp_v1, s8 *, 9) = 0;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0x320;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s32 *, 0x1C) = 0xF0600000;
        M2C_FIELD(temp_v1_2, s32 *, 0x24) = 0xFD440000;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1_2, s16 *, 0x56) = 0x258;
    }
}

/* Poses the fourth part as the scene timer passes each mark. */
void func_80101984(u8 *actor) {
    u8 *part;

    if (*(s32 *)(actor + 0x10) == 0) {
        part = *(u8 **)(actor + 0x30);
        part[9] = 2;
        part[0xA] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x22) {
        part = *(u8 **)(actor + 0x30);
        part[0xD] = 1;
    }
    if (*(s32 *)(actor + 0x10) == 0x3C) {
        part = *(u8 **)(actor + 0x30);
        part[0xD] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0xF) {
        part = *(u8 **)(actor + 0x30);
        part[0xC] = 1;
    }
    if (*(s32 *)(actor + 0x10) == 0x9F) {
        part = *(u8 **)(actor + 0x30);
        part[0xC] = 0;
    }
}

/* Scene script: change the person's routine twice and its switch in between. */
void func_80101A1C(u8 *scene) {
    u8 *person;

    if (*(s32 *)(scene + 0x10) == 0) {
        person = *(u8 **)(scene + 0x34);
        person[9] = 2;
        person[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x19) {
        person = *(u8 **)(scene + 0x34);
        person[0xD] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x37) {
        person = *(u8 **)(scene + 0x34);
        person[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0xC8) {
        person = *(u8 **)(scene + 0x34);
        person[9] = 4;
        person[0xA] = 0;
    }
}

/* Scene script: starts the fourth actor's action with its effect on, and turns the effect off on frame 0x55. */
void func_80101A9C(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        part = *(u8 **)(scene + 0x30);
        part[9] = 3;
        part[0xA] = 0;
        part[0xFC] = 0xC;
        part = *(u8 **)(scene + 0x30);
        part[0xC] = 1;
        part[0xE] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x55) {
        part = *(u8 **)(scene + 0x30);
        part[0xC] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101AF8(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 3;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Places the scene's actors at the start and changes their actions at three
   set times. */
void func_80101B30(u8 *scene) {
    u8 *obj;

    if (*(s32 *)(scene + 0x10) == 0) {
        obj = *(u8 **)(scene + 0x28);
        obj[9] = 2;
        obj[0xA] = 0;
        *(s32 *)(obj + 0x1C) = 0xF0920000;
        *(s32 *)(obj + 0x24) = 0xFCE00000;
        *(s16 *)(obj + 0x56) = 0x514;
        obj = *(u8 **)(scene + 0x2C);
        *(s32 *)(obj + 0x1C) = 0xF0C40000;
        *(s32 *)(obj + 0x24) = 0xFD440000;
        *(s16 *)(obj + 0x56) = 0x258;
        obj = *(u8 **)(scene + 0x34);
        obj[0xD] = 1;
        obj[9] = 3;
        obj[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 5) {
        obj = *(u8 **)(scene + 0x2C);
        obj[9] = 4;
        obj[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x3C) {
        obj = *(u8 **)(scene + 0x34);
        obj[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x41) {
        obj = *(u8 **)(scene + 0x30);
        obj[9] = 4;
        obj[0xA] = 0;
    }
}

extern u8 D_8010DD68[];
extern u8 D_8010DB10[];
extern u8 D_8010DCF0[];
void Sce_camera_start(s32, s32, s32);
void Sce_script_set(void *, void *);
void Sce_actor_spawn(u8 *);

/* Loads the stage's seven extra models. */
void func_80101C00(void) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(D_8010DD68, D_8010DB10);
    for (i = 0; i < 7; i++) {
        Sce_actor_spawn(&D_8010DCF0[i * 0x14]);
    }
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

void func_80101C70(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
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
} Scene_80101CB0;

/* Runs the scene that places the player at its mark, plays its script and gives control back. */
void Scene48_main(void *arg) {
    extern s16 Screen_fade_state;
    extern u8 Camera_mode;
    extern u8 Player_mode;
    extern u8 Player_action;
    extern s16 D_800B521E;
    extern u16 D_800B5260;
    extern s32 Player_place_x_fixed;
    extern s32 Player_place_y_fixed;
    extern s32 Player_place_z_fixed;
    extern s16 Player_place_x;
    extern s16 Player_place_y;
    extern s16 Player_place_z;
    extern s16 Player_place_heading;
    s32 func_80042238();
    void func_80042314();
    void Obj_work_flag_change();
    void Cd_xa_control();
    void Cd_xa_play();
    s32 Sce_skip_check();
    void Sce_camera_move();
    void Sce_cue_update();
    void Camera_reset();
    void func_8005D9C4();
    void func_80101C70();
    Scene_80101CB0 *scene = arg;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(&Player_work)) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_x_fixed = -0xE40 << 16;
            Player_place_y_fixed = -1 << 16;
            Player_place_z_fixed = -0x87 << 16;
            Player_place_x = -0xE40;
            Player_place_y = -1;
            Player_place_z = -0x87;
            Player_place_heading = 0x800;
            *(u8 *)&Player_work &= 0xFD;
            Cd_xa_play(0x20010009);
            scene->step++;
        }
        break;
    case 1:
        scene->timer = 0x32;
        scene->step++;
        break;
    case 2:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 3:
        ((void (*)(void *))func_80101C00)(scene);
        scene->step++;
    case 4:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 5:
        func_80101C70(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 5 && Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            Camera_mode = 1;
            Camera_reset();
            *(u8 *)&Player_work |= 2;
            ((void (*)(void *))func_80042314)(&Player_work);
            D_800B521E = D_800B5260;
            func_8005D9C4();
            Obj_work_flag_change(0x56, 0x80);
            scene->step++;
        }
        break;
    case 6:
        scene->active = 0;
        break;
    }
}

/* Scene timeline: starts the third actor's routine 6 and switches its flags by frame. */
void func_80101EFC(u8 *work) {
    u8 *part;

    if (*(s32 *)(work + 0x10) == 0) {
        part = *(u8 **)(work + 0x30);
        part[9] = 6;
        part[0xA] = 0;
        part[0xD] = 1;
    }
    if (*(s32 *)(work + 0x10) == 0x64) {
        part = *(u8 **)(work + 0x30);
        part[0xD] = 0;
    }
    if (*(s32 *)(work + 0x10) == 0xA) {
        part = *(u8 **)(work + 0x30);
        part[0xC] = 1;
    }
    if (*(s32 *)(work + 0x10) == 0x5A) {
        part = *(u8 **)(work + 0x30);
        part[0xC] = 0;
    }
    if (*(s32 *)(work + 0x10) == 0x69) {
        part = *(u8 **)(work + 0x30);
        part[0xC] = 1;
        part[0xE] = 1;
    }
    if (*(s32 *)(work + 0x10) == 0xA3) {
        part = *(u8 **)(work + 0x30);
        part[0xC] = 0;
    }
}

/* Starts and stops the event's actors at set frames, then changes the music at
 * frame 175. */
void func_80101FBC(u8 *event) {
    u8 *actor;

    if (*(s32 *)(event + 0x10) == 0) {
        actor = *(u8 **)(event + 0x28);
        actor[9] = 3;
        actor[0xA] = 0;
        actor = *(u8 **)(event + 0x2C);
        actor[9] = 6;
        actor[0xA] = 0;
        actor[0xD] = 1;
        actor = *(u8 **)(event + 0x34);
        actor[9] = 5;
        actor[0xA] = 0;
        actor[0xD] = 1;
    }
    if (*(s32 *)(event + 0x10) == 0x20) {
        actor = *(u8 **)(event + 0x2C);
        actor[0xD] = 0;
    }
    if (*(s32 *)(event + 0x10) == 0x34) {
        actor = *(u8 **)(event + 0x34);
        actor[0xD] = 0;
    }
    if (*(s32 *)(event + 0x10) == 0x6E) {
        actor = *(u8 **)(event + 0x38);
        actor[9] = 1;
        actor[0xA] = 0;
    }
    if (*(s32 *)(event + 0x10) == 0xAF) {
        Screen_fade_start(0xA);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010208C(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Screen_fade_start(2);
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x28));
        Big_actor_free(M2C_FIELD(arg0, s32 *, 0x2C));
        Actor_free(M2C_FIELD(arg0, void **, 0x34));
        Actor_free(M2C_FIELD(arg0, void **, 0x38));
        temp_v1 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0x65E;
        M2C_FIELD(temp_v1, s8 *, 9) = 7;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 1;
        M2C_FIELD(temp_v1_2, u8 *, 0xA) = 0U;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x4B) {
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_3, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1_3, u8 *, 0xA) + 1);
    }
}

/* Switches the second object's effect on and off at two cue times. */
void func_80102148(u8 *cue) {
    u8 *obj;

    if (*(s32 *)(cue + 0x10) == 5) {
        obj = *(u8 **)(cue + 0x30);
        obj[0xC] = 1;
        obj[0xE] = 0;
    }
    if (*(s32 *)(cue + 0x10) == 0x32) {
        obj = *(u8 **)(cue + 0x30);
        obj[0xC] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010218C(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0xa) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xa) + 1);
    }
}

/* Sets up the scene: loads its models, bumps the visit count and flags a fast clear. */
void func_801021BC(void) {
    void Sce_actor_remove_all();
    extern u32 D_800C1B1C;
    extern u32 D_800C1B24;
    extern u16 D_800C1B28;
    extern s16 D_800C1B2A;
    extern s8 D_800C1B6B;
    extern u8 D_8010DDC8[];
    extern u8 D_8010DEB0[];
    extern u8 D_8010DF28[];
    u16 *count;
    s32 i;

    Sce_actor_remove_all();
    Sce_camera_start(0, 0, 0);
    Sce_script_set(D_8010DF28, D_8010DDC8);
    for (i = 0; i < 6; i++) {
        Sce_actor_spawn(D_8010DEB0 + i * 0x14);
    }
    count = &D_800C1B28;
    if (*count != 0xFFFF) {
        (*count)++;
    }
    D_800C1B24 = D_800C1B1C;
    if (D_800C1B1C < 0x4F1A0 || D_800C1B6B == 2) {
        D_800C1B2A = 1;
    }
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

s32 func_80102294(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(01);
/* Runs a talk scene from its fade-in to its end, then asks for the next area and frees the player. */
void Scene49_main(void *arg) {
    extern s16 Screen_fade_state;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern s8 Area_change_stage_no;
    extern s8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern s32 func_80042238();
    extern void func_80042314();
    extern s32 Obj_work_flag_change();
    extern s32 Cd_xa_control();
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_camera_move();
    extern s32 Sce_cue_update();
    extern s32 func_80102294();
    extern void func_801021BC(void);
    extern s8 Area_change_pos_from_list;
    u8 *scene = arg;

    switch (scene[4]) {
    case 0:
        Screen_fade_start(0xA);
        scene[4]++;
        break;
    case 1:
        if (func_80042238(&Player_work) != 0) {
            *(u8 *)&Player_work &= 0xFC;
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_play(0x20000020);
            scene[4]++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            *(s32 *)(scene + 0xC) = 0x14;
            scene[4]++;
        }
        break;
    case 3:
        if (--*(s32 *)(scene + 0xC) == 0) {
            Screen_fade_start(2);
            scene[4]++;
        }
        break;
    case 4:
        ((void (*)(void *))func_801021BC)(scene);
        scene[4]++;
    case 5:
        if (Screen_fade_state == 0 && **(u8 **)(scene + 0xA4) == 0xFF) {
            Screen_fade_start(0xB);
            scene[4]++;
        }
    case 6:
        func_80102294(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene[4] == 6 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x1E;
            Area_change_area_no = 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_in = Area_change_fade_out = 0xFF;
            scene[0] = 0;
            Cd_xa_control(0, 1, 0);
            *(u8 *)&Player_work |= 1;
            func_80042314(&Player_work);
        }
        break;
    }
}

void Npc_main(u8 *work) {
    Npc_mode_tbl[work[0x8]](work);
}

extern u8 D_8010E4A8[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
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
    actor->table = D_8010E4A8;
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

extern ActorParams D_8010DF58[];
s32 func_80104E4C(struct ACTOR_WORK *, s16, s32);
void func_80104CA4(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_8010DF58[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104E4C((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80104CA4(actor);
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
extern PL_WORK2 Player_work;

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
s32  func_80063BC8(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

void Npc_free(void) {
    Actor_free();
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act0(u8 *work) {
    D_8010E4E4[work[0xa]](work);
}

extern u8 D_8010E4F4[][16];

s32 func_80104DAC(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801028F8(StageNpc *npc) {
    u8 *waits = D_8010E4F4[npc->param0 & 3];

    npc->action = func_80104DAC(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80104D0C(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80102968(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80104D0C(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801029DC(void *arg0) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x350);
    if (((temp_v0 == 0) || (temp_v0_2 = temp_v0 - 1, M2C_FIELD(arg0, s16 *, 0x350) = temp_v0_2, ((temp_v0_2 << 0x10) == 0))) && (M2C_FIELD(arg0, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(arg0, u8 *, 2) == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xA) = 0U;
    }
}

void func_80102A44(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act1(u8 *work) {
    D_8010E534[work[0xa]](work);
}

s32 func_80104DFC(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80102A9C(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80104DFC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010E560[], D_8010E5A0[], D_8010E5C0[];
s32 func_80104DBC(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80102AF4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E5A0;
    u8 *choices = D_8010E560 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80104DBC(actor->kind);
        actor->speed = func_80104DFC(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80104DAC(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80104DBC(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010E5C0;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_80102C58(NpcActor *actor) {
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
    } else if (func_80104E4C((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80104DAC(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

void func_80102D3C(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80102D64(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = 1;
        w->x35C = 1 - w->x35C;
        w->x35E = w->x366 - w->x35E;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80102DE0(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80104DAC(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80102E5C(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80104D0C(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102EC0(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DAC(temp_a0);
        }
    }
    temp_v0 = M2C_FIELD(temp_s1, u16 *, 8) - 1;
    M2C_FIELD(temp_s1, u16 *, 8) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0_2 == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DBC(temp_a0_2);
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(temp_s1, s16 *, 0x14) != 0) {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) M2C_FIELD(temp_s1, u16 *, 0xA);
        } else {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) ((M2C_FIELD(temp_s1, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(temp_s1, u16 *, 0x16) = (u16) M2C_FIELD(temp_s1, u16 *, 0x1E);
    }
}

void func_80102FA8(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    w->angle = (w->angle + turn) & 0xFFF;
    if (turn == 0) {
        w->xA = 1;
        if (w->x35C != 0) {
            w->pos = w->homePos;
            w->posFxX = w->pos.x << 16;
            w->posFxY = w->pos.y << 16;
            w->posFxZ = w->pos.z << 16;
            w->angle = w->homeAngle;
        }
        w->x35C = 1 - w->x35C;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103064(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80104E4C(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DBC(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80103108(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80104DBC(npc->kind);
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act2(u8 *work) {
    D_8010E5D0[work[0xa]](work);
}

void func_80103188(WORK *w) {
    w->x35C = 0;
    w->x35E = 0;
    w->x362 = 0;
    w->x46 = 0;
    w->x48 = 0;
    w->x366 = w->xE * 8;
    w->x360 = w->x366;
    w->xA++;
}

extern u8 D_8010E5EC[], D_8010E5FC[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010E5FC holds sixteen delays for each. */
void func_801031BC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E5FC;

    switch (D_8010E5EC[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80104DFC(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80104DFC(actor, 1);
            actor->action = func_80104DBC(actor->kind);
        }
        delays = D_8010E5FC;
        break;
    case 1:
        actor->action = func_80104DAC(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80104DBC(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void Obj_move_by_heading(void *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80103328(NpcActor *actor) {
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
    } else if ((u8)func_80104E4C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80104DAC(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_801034FC(u8 *work) {
    u8 *st = work + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(work, s16 *, 0x64), M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s8 *, 0xF));
    if ((M2C_FIELD(work, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(work, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(st, s16 *, 0x14) = 1 - M2C_FIELD(st, u16 *, 0x14);
        M2C_FIELD(st, s16 *, 0x18) = M2C_FIELD(st, u16 *, 0x1E);
        M2C_FIELD(st, s16 *, 0x16) = 1 - M2C_FIELD(st, u16 *, 0x16);
        work[0xA] = 1;
    } else if (--M2C_FIELD(st, s16 *, 8) != 0) {
        if ((u8)func_80104E4C((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_80104DAC(work[2]);
            M2C_FIELD(st, s16 *, 8) = 0x3C;
            work[0xA] = 6;
            return;
        }
    } else {
        work[0xA] = 1;
    }
    M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
}

void func_8010362C(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80103654(WORK *w) {
    s16 turn = Angle_turn_step(w->x364, w->angle, w->x350);

    if (turn == 0) {
        if (w->x35E != 0) {
            w->x35C = 1 - w->x35C;
        }
        w->xA = 1;
        w->x362 = 1 - w->x362;
        w->x360 = w->x366 - w->x360 + 1;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801036FC(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80104E4C(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DBC(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act3(u8 *work) {
    D_8010E62C[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801037C4(StageNpc *npc) {
    npc->speedX = func_80104DFC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010E648[], D_8010E658[], D_8010E668[], D_8010E678[], D_8010E688[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80103820(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010E658;
        runChances = D_8010E678;
        delays = D_8010E688;
    } else {
        choices = D_8010E648;
        runChances = D_8010E668;
        delays = D_8010E688;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80104DFC(actor, 2);
        } else {
            actor->action = func_80104DBC(actor->kind);
            actor->speed = func_80104DFC(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80104DAC(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80104DFC(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80104DBC(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Walks a wandering actor forward and turns it round at the edge of its area.
 * It stops when the player is in the way. */
void func_80103A48(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80104E4C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

void func_80103BE8(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103C10(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80104E4C(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80104DAC(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading((NpcActor *) arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80103CB8(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = w->x366;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Prepares a half turn, after which step 1 follows. */
void func_80103D1C(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80104DBC(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void Npc_act4(u8 *work) {
    D_8010E698[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80103DA8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104DAC(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80103E94(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80104D0C(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80104DAC(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F68(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DAC(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DAC(M2C_FIELD(arg0, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the saved action is at a step that counts as busy: steps
   4, 5 and 8 of action 1, or steps 4 and 5 of action 3. */
u8 func_8010400C(NpcActor *arg) {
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

u8 func_8010400C(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80104090(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010400C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act5(u8 *work) {
    D_8010E6A8[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80104190(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104DAC(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010427C(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80104D0C(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80104DAC(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80104350(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010400C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act6(u8 *work) {
    D_8010E6B4[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80104450(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104E4C((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80104DAC(actor->kind);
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

/* Once Talk_work clears, picks the closing action and advances the talk. */
void func_801045A4(StageNpc *npc) {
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

/* When the animation ends, leaves the talk and enters the next routine. */
void func_801045F4(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80104DAC(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void Npc_act7(u8 *work) {
    D_8010E6CC[work[0x34b]](work);
}

extern s32 Camera_pitch;
s32 Vec_heading(void *, void *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80104694(NpcActor *actor) {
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
    actor->action = func_80104DAC(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

void func_801047F4(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;

    if (Camera_in_move() == 0) {
        func_80063BC8(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &pl->x14, work->x56, work->x34E)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010487C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80104DAC(M2C_FIELD(arg0, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

/* In main mode 3, restarts the message task and steps the counter back. */
void func_80104934(void *arg) {
    u8 *work = arg;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        work[0x34B]--;
    }
}

void func_8010498C(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;
    s16 turn = Angle_turn_step(work->x34C, work->x56, work->x34E);

    if ((turn == 0) || (work->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            pl->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            work->xAC = work->x34A;
            work->x348 |= 2;
            work->x9 = work->xD & 7;
        }
    }
    work->x56 = (work->x56 + turn) & 0xFFF;
}

void Npc_act8(u8 *work) {
    D_8010E6E0[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_80104A9C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

void func_80104B84(ACTOR_WORK *work) {
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &Player_work.x14, work->x56, work->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        work->xAC = 9;
        work->x348 &= ~4;
        work->x34B++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104C04(void *arg0) {
    s16 temp_s1;

    temp_s1 = Angle_turn_step(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80104DAC(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_80104CA4(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *talk = (u8 *)Player_examine_obj;
    u8 *st = work + 0x348;

    if (talk == work) {
        if (talk[2] == 0x34) {
            talk[9] = 6;
        } else if (talk[2] == 0x11) {
            talk[9] = 7;
        } else if (talk[2] == 0x49) {
            talk[9] = 8;
        } else {
            talk[9] = 4;
        }
        st[3] = 0;
        M2C_FIELD(st, u16 *, 0) = (M2C_FIELD(st, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Picks the talking motion number for a character kind. */
s32 func_80104D0C(u8 kind) {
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

s32 func_80104DAC(u8 a) {
    return a == 0x11;
}

/* Return 0 for kinds 0x39, 0x4C and 0x4D, and 1 for every other kind. */
s32 func_80104DBC(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_8010E438[];
/* Pick a height or size value for this actor kind. */
s32 func_80104DFC(void *arg, s32 mode) {
    NpcActor *actor = arg;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return D_8010E438[actor->kind];
}

s32 func_80104E4C(ACTOR_WORK *work, s16 arg1, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, work->x56, arg1 << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (work->x14 + ox - Player_work.x14);
    dz = range + (work->x18 + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

// Saves the previous transform, runs the routine, updates the animation and reports the actor.
void Actor0A_r8_main(UpdateActor *actor) {
    extern void (*Actor0A_r8_mode_tbl[])(UpdateActor *, u8 *);
    u8 action;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Actor0A_r8_mode_tbl[actor->routine](actor, (u8 *)actor + 0x328);
    action = actor->action;
    if (action != actor->prevAction) {
        Obj_anim_set(actor, action, 0);
    } else {
        Obj_anim_step(actor);
    }
    func_80051B68(actor, 1, -1, 0);
}

/* Sets up the actor's sprite, clears its motion and records its height. */
void Actor0A_r8_init(u8 *actor, u16 *height) {
    actor[0] |= 0x42;
    ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
    actor[0xC] = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *height = *(u16 *)(actor + 0x16);
    actor[9] = 0;
    actor[8]++;
}

M2C_UNK Vec_fixed_to_short(void *, void *);
s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0A_r8_play(void *arg0, s16 *arg1) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) ((rsin((s32) (temp_v0 << 0x18) >> 0x12) * 0x140) + (*arg1 << 0x10));
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor0A_r8_free alone has 144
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

void Actor0A_r8_free(void) {
    Actor_free();
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105108(u8 *work) {
    M2C_FIELD(work, u8 *, 0) |= 2;
    Obj_model_set((s32) work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    Obj_anim_set(work, 0, 0);
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105178(void *arg0) {
    u8 temp_a0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    temp_a0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_a0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) ((rsin((s32) (temp_a0 << 0x18) >> 0x12) * 0x140) + 0xFC180000);
}

/* Keep the actor out of sight, let it sink, or throw it up and pull it on. */
void func_801051F4(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        *(s32 *)(actor + 0x20) = -0x3E80000;
        break;
    case 1:
        *(s32 *)(actor + 0x20) -= 0x10000;
        break;
    case 2:
        *(s16 *)(actor + 0x46) = -0x2000;
        actor[0xA]++;
    case 3:
        *(s16 *)(actor + 0x46) -= 0x88;
        *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 4;
        break;
    }
}

/* Runs the current step, then drops the shadow while no option is set. */
void func_80105290(u8 *work) {
    extern void (*D_8010E6F8[])(void);

    D_8010E6F8[work[9]]();
    if (*(s8 *)(work + 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step((UpdateActor *)work);
    }
}

void func_80105108(u8 *work);
void func_80105290(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Actor0A_main(u8 *work) {
    if (work[0x8] == 0) {
        func_80105108(work);
    }
    func_80105290(work);
}

extern void (*D_8010E700[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010E700[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 D_8010E710[];
/* Set up the actor: flags, drawing values and starting height. */
void func_80105408(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_8010E710;
    height = func_80048E6C(&actor->flags);
    actor->pos.y = height;
    actor->fixed.y = height << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void func_80105408(UpdateActor *);
void func_80105BF4(UpdateActor *, s32);
void func_80105BD4(UpdateActor *, s32);
u8 func_80105DC0(FlyingActor *actor, u32 *height);
void func_80105A84(UpdateActor *, u32);
void func_80105B0C(UpdateActor *);
void func_80105D4C(UpdateActor *, u32);

RODATA_FILE(02);
void func_801054DC(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80105408, func_80105BF4, func_80105BD4,
                         func_80105DC0, func_80105A84, func_80105B0C,
                         func_80105D4C);
}

s32 func_80105C1C(UpdateActor *);

void func_8010591C(UpdateActor *actor) {
    updateTalkingActor(actor, func_80105408, func_80105C1C, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_80105A84(UpdateActor *actor, u32 mask) {
    u8 *work = (u8 *)actor;
    s32 flags = mask;
    u8 *st = work + 0x348;
    s32 rate = M2C_FIELD(work, u16 *, 0x362);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        flags >>= 0xC;
        if (flags & 1) {
            rate = 0x10;
        }
        if (flags & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(st, s16 *, 0x18) = 0;
    M2C_FIELD(st, s16 *, 0x1A) = rate;
    M2C_FIELD(st, s16 *, 0x1C) = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Chooses the routine from the distance to the player. */
void func_80105B0C(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            func_80105BF4(actor, 0);
            func_80105BD4(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        func_80105BF4(actor, 0);
        func_80105BD4(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_80105BD4(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_80105BF4(UpdateActor *actor, s32 flag) {
    if (flag & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80113E64;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80105C1C(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80113E64.x = actor->head.x;
        D_80113E64.y = actor->head.y - 0x20;
        D_80113E64.z = actor->head.z;
        Camera_shot_start(&D_80113E64, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*D_80117104[])(void);
extern void (*D_80117140[])(void);
extern void (*D_80117460[])(void);
extern void (*D_8011734C[])(void);
extern void (*D_801170E0[])(void);
extern void (*D_801171D8[])(void);

/* ST03 ovl0, second high-duplicate cluster (119 functions).
 * 7 functions in this range use jump tables and MUST stay INCLUDE_ASM: a C
 * file's .rodata can only be a TAIL of the rodata section, so C-ifying a switch
 * here would shift every jump table after it.
 *
 * The tail-call wrappers below are the single most duplicated shape in the game:
 * the Shot_free one appears 6x in ST03 and 60x across all level files.
 * `void f(void)` and `void f(WORK *p) { callee(p); }` are byte-indistinguishable
 * here ($a0 is already in place), so the parameter is not recoverable from the
 * bytes; the void form is used for consistency.
 *
 * Mirror lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
void Shot_free(void);
void Effect_free(void);

/* Merged from the three handlers in this cluster. NOTE: the 0x38 identifier
 * block is declared 8 bytes, not 0x10 -- only its OFFSET matters for codegen
 * (it is just passed as a pointer), and 0x10 would overlap unk46 at 0x46. */
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;

extern s32  rand(void);
extern void Obj_anim_step_pose(ENEMY_WORK *);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  Sce_flag_test(s32);

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */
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

extern void *func_80049C24(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sound_call2(s32, s16 *);

void func_80105D4C(UpdateActor * arg0_, u32 arg1_) {
    ENEMY_WORK * work = (ENEMY_WORK *)arg0_;
    s32 enable = (s32)arg1_;
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            work->routine = 8;
        }
    }
}

void Actor_free(void *actor);
s32 func_80048DAC(s16 *position);
s32 func_8004B414(FlyingActor *actor);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_80105DC0(FlyingActor *actor, u32 *height) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

void func_80105E30(ENEMY_WORK *work) {
    work->unk46 += 4;
    work->speed += 0x20;
    if (work->speed > 0x400) {
        work->speed = 0x400;
    }
    Obj_anim_step_pose(work);
    Obj_model_build_rot(work);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_8010E708[])();

void func_80105E94(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8010E708[actor[8]](actor);
}

void Obj_anim_set();

typedef struct { s16 x, y, z, pad; } Vec16_8010C560;
typedef struct { s32 x, y, z, pad; } Vec32_8010C560;

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010C560 pos;
    Vec32_8010C560 fixed;
    u8 pad2C[0x1A];
    s16 speedY;
    u8 pad48[0x2C];
    u8 airborne;
} Actor_8010C560;

/* Starts a hop: picks one of four animations at random, lifts the actor a
   little, gives it an upward speed, plays a sound and moves on. */
void func_80105F30(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))func_80105408)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))func_80105BF4)(actor, 1);
    ((void (*)(void *, s32))func_80105BD4)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_80105FC4(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!func_80105DC0(actor, &height)) {
        Obj_anim_step(actor);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010603C(u8 *work) {
    M2C_FIELD(work, u8 *, 0) |= 2;
    Obj_model_set((s32) work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    Obj_anim_set(work, 0, 0);
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

/* On the first step, starts animation 1 and advances. */
void func_801060AC(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801060F8(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 0:
        Obj_anim_set(arg0, 8, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    case 1:
        if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x12) {
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
        return;
    }
}

/* Runs the current step, then drops the shadow while no option is set. */
void func_8010617C(u8 *work) {
    extern void (*D_8010E71C[])(void);

    D_8010E71C[work[9]]();
    if (*(s8 *)(work + 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step((UpdateActor *)work);
    }
}

void func_8010603C(u8 *work);
void func_8010617C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Actor11_main(u8 *work) {
    if (work[0x8] == 0) {
        func_8010603C(work);
    }
    func_8010617C(work);
}

/* First step of an actor: loads its model, sets neutral colours, and goes on to the next routine. */
M2C_UNK func_80106228(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[8]++;
}

/* On the first step, starts animation 21 and advances. */
void func_80106284(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_801062D0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_8010631C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 24 and advances. */
void func_80106368(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_801063B4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 25, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 29 and advances. */
void func_80106400(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 29, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 26 and advances. */
void func_8010644C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 26, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 27 and advances. */
void func_80106498(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 27, 0);
        actor[0xA]++;
    }
}

#define actor ((u8 *)arg)
/* Runs the actor's current step, moves and animates it, and picks its shade
   from a 32-frame cycle or a fixed table. */
M2C_UNK func_801064E4(UpdateActor *arg) {
    extern u8 D_8010E724[][32];
    extern u8 D_8010E764[];
    extern void (*D_8010E768[])(void);

    D_8010E768[actor[9]]();
    if (((s8 *)actor)[0xD] == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step((UpdateActor *)actor);
    }
    if (((s8 *)actor)[0xC] != 0) {
        actor[0xF] = (actor[0xF] + 1) & 0x1F;
        actor[0xFC] = D_8010E724[((s8 *)actor)[0xE]][actor[0xF]];
    } else {
        actor[0xFC] = D_8010E764[((s8 *)actor)[0xE]];
    }
}
#undef actor

M2C_UNK func_80106228();
M2C_UNK func_801064E4(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor14_main(UpdateActor *arg0) {
    if (arg0->routine == 0) {
        func_80106228();
    }
    func_801064E4(arg0);
    Shadow_queue_obj(arg0, 0x32, 0x2AB, 0);
}

extern void (*Actor25_r5_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor25_r5_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor25_r5_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

/* Sets the actor up: turns toward the player over eight frames, stands on the ground, starts to idle. */
void Actor25_r5_init(u8 *actor) {
    s16 ground;
    s32 turn;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    if (Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x800) < 0) {
        turn = (u32)-Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x800) >> 3;
    } else {
        turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x800) >> 3;
    }
    *(s16 *)(actor + 0x64) = turn;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    ground = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = ground;
    *(s32 *)(actor + 0x20) = ground << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
}

RODATA_FILE(03);
/* Runs a talk with this person: hold the player, move the camera, turn both to face each other, show the message, let go. */
void Actor25_r5_play(u8 *actor) {
    extern s16 Screen_fade_state;
    s32 func_80042238();
    void func_80042314();
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        if (func_80042238(player)) {
            player[8] = 3;
            player[9] = 0;
            *(s32 *)(player + 0xC) = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        if (Screen_fade_state == 0) {
            ActorFixed target;

            player[0x448] = 0x30;
            target.x = *(s16 *)(actor + 0x180);
            target.y = *(s16 *)(actor + 0x182) - 0x20;
            target.z = *(s16 *)(actor + 0x184);
            Camera_shot_start(&target, 0x100, Vec_heading(player + 0x14, actor + 0x14) + 0x800, Camera_pitch);
            player[0] &= 0xFD;
            actor[0xA]++;
        }
        break;
    case 2: {
        s16 turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        s16 playerTurn = Vec_turn_step(player + 0x14, actor + 0x14, *(s16 *)(player + 0x56), *(s16 *)(actor + 0x64));

        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        *(u16 *)(player + 0x442) = (*(u16 *)(player + 0x442) + playerTurn) & 0xFFF;
        if (turn + playerTurn == 0 && Camera_in_move() == 0) {
            MojiTaskExec2(0, 0x35);
            Obj_anim_set(actor, 8, 0);
            actor[9] = 0;
            actor[0xA]++;
        }
        break;
    }
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Camera_shot_end();
            actor[0xA]++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            func_80042314(player);
            player[0] |= 2;
            actor[8] = actor[9] = actor[0xA] = actor[0xB] = 0;
            actor[0xC] = 0;
            actor[0xD] = actor[0xE] = actor[0xF] = 0;
            actor[4] = 1;
        }
        break;
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor25_r5_free alone has 144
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

void Actor25_r5_free(void) {
    ((void (*)())Actor_free)();
}

/* First step of an actor: loads its model, sets neutral colours, and goes on to the next routine. */
M2C_UNK func_80106A54(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[8]++;
}

/* On the first step, starts animation 20 and advances. */
void func_80106AB0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 20, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 21 and advances. */
void func_80106AFC(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_80106B48(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_80106B94(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 26 and advances. */
void func_80106BE0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 26, 0);
        actor[0xA]++;
    }
}

/* Plays the turning pose, backs the actor away from animation frame 49 on, and
 * goes on to the walking pose at frame 69. */
void func_80106C2C(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 0x18, 0);
        actor[0xA]++;
        break;
    case 1:
        if (**(u8 **)(actor + 0x98) >= 0x31) {
            Obj_move_by_heading(actor, -0x40, 0, 0);
        }
        if (**(u8 **)(actor + 0x98) == 0x45) {
            Obj_anim_set(actor, 0x19, 0);
            actor[0xA]++;
        }
        break;
    case 2:
        Obj_move_by_heading(actor, -0x40, 0, 0);
        break;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_80106D08(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 25, 0);
        actor[0xA]++;
    }
}

/* Runs the current step, then drops the shadow while no option is set. */
void func_80106D54(u8 *work) {
    extern void (*D_8010E794[])(void);

    D_8010E794[work[9]]();
    if (*(s8 *)(work + 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step((UpdateActor *)work);
    }
}

M2C_UNK func_80106A54();
void func_80106D54(u8 *work);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor25_main(UpdateActor *arg0) {
    if (arg0->routine == 0) {
        func_80106A54();
    }
    func_80106D54(arg0);
    Shadow_queue_obj(arg0, 0x32, 0x2AB, 0);
}

extern void (*Actor39_r1_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor39_r1_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor39_r1_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

RODATA_FILE(04);
s32 Sce_flag_off();
s32 Camera_shot_end();
s32 Camera_in_move();
void func_8010706C(u8 *arg0);
s32 func_80107114();

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[2];
    s8 item;
    u8 padD[7];
    s16 pos[4];
} Actor_8010E198;

typedef struct {
    u8 state;
    u8 pad1[0xBC];
    u8 flags;
} Player_8010E198;

/* Run an examined spot: open it, wait for its message, act on the answer, and give control back to the player. */
void Actor39_r1_mode0(void *arg) {
#define actor ((Actor_8010E198 *)arg)
    Player_8010E198 *player = (Player_8010E198 *)&Player_work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))func_8010706C)(actor);
        actor->step++;
        break;
    case 1:
        if (((s32 (*)(void *))func_80107114)(actor) != 0) {
            actor->step++;
        }
        break;
    case 2:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 5, 0, actor->item);
            actor->step++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Camera_shot_end)();
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            if (*(u8 *)&Moji_flag == 0) {
                actor->step++;
                *(s8 *)&Sce_area_step = 0;
                ((void (*)(s32))Sce_flag_off)(0x1FF);
            } else {
                player->flags &= ~0x40;
                actor->step = 0;
            }
            player->state |= 2;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
#undef actor
}

extern M2C_UNK D_8010E7B4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010706C(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_8010E7B4;
    Obj_anim_set(arg0, 3, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80113E74;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80107114(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80113E74.x = actor->head.x;
        D_80113E74.y = actor->head.y - 0x20;
        D_80113E74.z = actor->head.z;
        Camera_shot_start(&D_80113E74, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor4E_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor4E_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void Obj_anim_set();

// Spawns the actor above the floor with a random drift and timer.
void Actor4E_init(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void func_8010758C(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_8010758C(actor);
}

/* Track the target point: wait until out of range, then turn until reached. */
void Actor4E_mode3(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *target = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)target) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, target, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_80107668((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_8010758C((void *)work);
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

void Actor4E_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* Moves the actor forward and keeps it between 0x64 and 0x190 above the
   ground, with a little random jitter. */
void func_8010758C(SpinningActor *arg) {
    extern u16 D_8010E7D0[];
#define actor ((Actor_8010E820 *)arg)
    s16 ground;
    u16 jitter;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))func_80048DAC)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))func_80048E6C)(actor);
    jitter = D_8010E7D0[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + jitter;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + jitter;
            actor->rise = 0x10;
        } else {
            actor->y += jitter;
        }
    }
}
#undef actor

#undef actor

void func_80107668(BOSS_WORK *work) {
    work->wobble = (rand() & 0x7F) | 1;
    work->pitch = (rand() & 0xF) + 8;
    work->targetPitch = (rand() & 0xF) - 8;
}

extern s32 (*Actor62_mode_tbl[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void Actor62_main(AnimActor *actor) {
    u8 *st;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    M2C_FIELD(actor, u8 *, 0xAD) = M2C_FIELD(actor, u8 *, 0xAC);
    Actor62_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (M2C_FIELD(actor, u8 *, 0xB) != 0) {
        Obj_anim_step((void *)actor);
    } else {
        M2C_FIELD(actor, u8 *, 0xB)++;
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x30, 0x200, 0);
    }
    if (actor->routine != 7) {
        func_80051B68((void *)actor, 2, -1, 0);
    }
    if (actor->routine == 1) {
        M2C_FIELD(st, AnimVector *, 0x14) = actor->pos;
        M2C_FIELD(st, u16 *, 0x16) -= 0x1E;
    }
    M2C_FIELD(st, s32 *, 0xC) = 0;
}

extern u8 D_8010E800[];
extern u8 D_8010E80C[];
extern u16 D_8010E818[];
typedef struct { u8 b[8]; } Bytes8_8010876C;

/* Initialises the actor and picks its starting routine from its kind. */
void Actor62_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x15C) = D_8010E818[*(s8 *)(actor + 0xE)];
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(void **)(actor + 0x78) = D_8010E80C;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(Bytes8_8010876C *)(actor + 0x36C) = *(Bytes8_8010876C *)(actor + 0x14);
    *(void **)(actor + 0x10) = D_8010E800;
    *(s32 *)(actor + 0x350) = 0x7FFFFFFF;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    actor[8] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x348) = 0;
    *(s32 *)(actor + 0x354) = 0;
    *(s32 *)(actor + 0x358) = 0;
    switch (actor[3]) {
    case 0:
    default:
        Obj_anim_set(actor, 1, 0);
        actor[8] = 1;
        break;
    case 1:
        Obj_anim_set(actor, 3, 0);
        actor[8] = 3;
        break;
    case 2:
        Obj_anim_set(actor, 2, 0);
        actor[8] = 7;
        actor[0] &= 0xFD;
        break;
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor62_free alone has 144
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

void Actor62_free(void) {
    ((void (*)())Actor_free)();
}

RODATA_FILE(05);
void Sce_karma_add();
s32 func_801084A0();
u32 Obj_distance();
s32 func_80108654();
s32 func_8004B414();
void func_80108558();
s32 Vec_distance();
void func_80108424();
void func_801085E4();
s16 Angle_turn_step(s16 target, s16 current, s16 step);

typedef struct {
    u16 flags;
    s16 heading;
    s16 timer;
    s16 pad6;
    u32 distance;
    s32 hit;
    u8 pad10[0x24 - 0x10];
    s16 target[4];
} Walk_80108C68;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[3];
    u8 reach;
    u8 padE[6];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    s16 turn;
    u8 pad68[0xA7 - 0x68];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Walk_80108C68 walk;
} Actor_80108C68;

/* The walking-about routine of an enemy that patrols.
   A hit with bit 0x20000000 or a sighting ends it (routines 6 and 4).
   Stage 0 and 1: walk, faster when the player is nearer than 300, turning by
   `turn` each frame; when the home point is farther than `reach`, go to stage
   10. Every so often stop for a while (stages 2 and 3).
   Stage 10, 11, 15: turn to the home point, walk towards it for a time.
   Stage 20: turn to the heading kept in `walk`, then walk again.
   The countdown at the end of stages 3 and 15 is written out twice, as the
   original has it: the compiler folds the two copies into the later one,
   which is why the code of stage 3 sits after that of stage 15. One copy
   shared through a fall from 15 into 3 gives a different order of two
   instructions in stage 15, and a third copy in stage 2 moves `walk` to
   another register. */
void Actor62_play(Actor_80108C68 *actor) {
    Walk_80108C68 *walk = &actor->walk;
    s32 floor;
    s8 reach;
    s16 turn;

    if (actor->walk.hit & 0x20000000) {
        ((void (*)(s32))Sce_karma_add)(2);
        actor->routine = 6;
        actor->stage = 0;
        return;
    }
    if (((s32 (*)(void *))func_801084A0)(actor) != 0) {
        actor->routine = 4;
        actor->stage = 0;
        return;
    }
    actor->walk.distance = ((u32 (*)(void *, void *))Obj_distance)(&Player_work, actor);
    switch (actor->stage) {
    case 0:
        walk->timer = rand() & 0xFF;
        actor->stage++;
    case 1:
        if ((u8)((s32 (*)(void *))func_80108654)(actor) == 0) {
            break;
        }
        if (walk->distance < 0x12C) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
            }
        } else {
            actor->speed = 0x40;
            if (actor->action != 1) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
            }
        }
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        floor = ((s32 (*)(void *))func_8004B414)(actor);
        ((void (*)(void *, s32))func_80108558)(actor, floor);
        reach = actor->reach;
        if (reach != 0 && reach < ((s32 (*)(void *, void *))Vec_distance)(actor->pos, walk->target) >> 7) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
            }
            walk->timer = (s8)actor->reach << 2;
            actor->stage = 0xA;
            break;
        }
        ((void (*)(void *, s32))func_80108424)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))func_801085E4)(actor, floor);
        if (actor->rise != 0) {
            break;
        }
        if (walk->timer == 0) {
            actor->stage++;
            walk->timer = (rand() & 0x1F) + 1;
        } else {
            walk->timer--;
        }
        break;
    case 2:
        if (actor->animEnd < 0) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->speed = 0;
            actor->rise = 0;
            actor->stage++;
        }
    case 3:
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 10:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor->pos, walk->target, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage++;
        }
        break;
    case 11:
        if ((u8)((s32 (*)(void *))func_80108654)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))func_80108558)(actor, ((s32 (*)(void *))func_8004B414)(actor));
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 20:
        turn = ((s16 (*)(s16, s16, s16))Angle_turn_step)(walk->heading, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage = 1;
        }
        break;
    }
}

void Actor62_mode3(UpdateActor *arg0) {
    u32 distance;
    s32 step;

    distance = Obj_distance(&Player_work, arg0);
    step = arg0->step;
    M2C_FIELD(arg0, u32 *, 0x350) = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            Obj_anim_set(arg0, 4, 0);
            arg0->padA[1] = 0;
            arg0->step += 1;
            return;
        }
        return;
    case 1:
        if (arg0->seqCode < 0) {
            Obj_anim_set(arg0, 0, 0);
            arg0->routine = 1;
            arg0->step = 0;
            arg0->padA[1] = 0;
        }
        break;
    }
}

extern u16 Game_stage_no;
extern struct PL_WORK2 Player_work;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA;
    u8 count;
    s8 message;
    u8 padD[0x56 - 0xD];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
} Actor_80108D18;

typedef struct {
    u8 flags;
    u8 pad1[0xBC];
    u8 hold;
} Player_80108D18;

/* Runs a talking character's conversation: stop the walk, open the message,
   wait for it to close, then give control back to the player. Step 20 is the
   ending used when the message asked for the special exit; it sets scenario
   flag 0x238 and removes the character. */
void Actor62_mode4(Actor_80108D18 *actor) {
    s16 turn = 0;
    Player_80108D18 *player = (Player_80108D18 *)&Player_work;

    switch (actor->step) {
    case 0:
        if (actor->action != 3) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->count = 0;
            actor->step++;
        }
    case 1:
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, actor->message);
            actor->step++;
        }
        break;
    case 2:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            break;
        }
        if (*(s8 *)&Game_stage_no == 0x12 && actor->message == 0 && !(*(s32 *)&Moji_flag & 0xFF)) {
            actor->step = 0x14;
        } else {
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            player->flags |= 2;
            if (actor->action != 3) {
                actor->state = 1;
                actor->step = 0;
            }
        }
        break;
    case 20:
        actor->flags &= ~2;
        actor->step++;
        break;
    case 3:
    case 21:
        ((void (*)(void))Camera_shot_end)();
        actor->step++;
        break;
    case 22:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            ((void (*)(s32))Sce_flag_on)(0x238);
            player->flags |= 2;
            ((void (*)(void *))Actor_free)(actor);
        }
        break;
    }
}

void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

extern s16 Player_heading;
void func_8004AC8C();

typedef struct { s16 x, y, z, pad; } Vec16_80105F88;
typedef struct { s32 x, y, z, pad; } Vec32_80105F88;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    s16 drag, x1E, x20;
    u8 pad22[2];
    Vec16_80105F88 start;
} Work_80105F88;

typedef struct {
    u8 pad0[8];
    u8 state, routine, padA, xB;
    u8 padC[8];
    Vec16_80105F88 pos;
    Vec32_80105F88 fixed;
    Vec16_80105F88 prevPos;
    Vec32_80105F88 prevFixed;
    s16 speed, rise, x48;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_80105F88 work;
} Actor_80105F88;

#define SET_ACTION_80105F88(a, n, f) ((void (*)(void *, s32, s32))Obj_anim_set)(a, n, f)

/* Thrown clear of the player: routine 0 sets the speeds, the drag and the
   player's heading, routine 1 slides it along that heading, slowing by the
   drag each frame, until its animation ends. It is put back where it was
   last frame if it has moved more than 0x1000 from its start, or while
   bit 25 of its flags is set. */
void Actor62_mode6(Actor_80105F88 *actor) {
    Work_80105F88 *work = &actor->work;
    s32 hit;
    s16 speed, drag;

    switch (actor->routine) {
    case 0:
        actor->rise = 0x200;
        actor->speed = 0x200;
        actor->work.drag = 0x18;
        actor->work.x20 = 0;
        actor->work.x1E = 0;
        actor->angle = *(s16 *)&Player_heading;
        SET_ACTION_80105F88(actor, 4, 0);
        actor->xB = 0;
        actor->routine++;
    case 1:
        if (work->flags & 0x2000000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            if (actor->action != 0) {
                SET_ACTION_80105F88(actor, 0, 0);
                actor->xB = 0;
            }
            break;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))func_8004AC8C)(&actor->speed, hit);
        }
        speed = actor->speed;
        drag = work->drag;
        if (__builtin_abs(speed) <= __builtin_abs(drag)) {
            work->drag = 0;
            actor->speed = 0;
        } else if (speed < 0) {
            actor->speed = speed + drag;
        } else {
            actor->speed = speed - drag;
        }
        if (((s32 (*)(void *, void *))Vec_distance)(&actor->pos, &work->start) > 0x1000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        ((void (*)(void *, s32))func_80108558)(actor, hit);
        if (actor->animEnd < 0) {
            SET_ACTION_80105F88(actor, 0, 0);
            actor->x48 = 0;
            actor->rise = 0;
            actor->speed = 0;
            actor->state = 1;
            actor->routine = 0;
            actor->xB = 0;
        }
        break;
    }
}
#undef SET_ACTION_80105F88

extern s16 Screen_fade_state;
s32 func_80042238();
void func_80042314();
s32 func_80063BC8();

typedef struct { s16 x, y, z, pad; } Vec16_80109488;
typedef struct { s32 x, y, z, pad; } Vec32_80109488;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[2];
    s32 xC;
    u8 pad10[4];
    Vec16_80109488 pos;
    Vec32_80109488 fixed;
    u8 pad2C[0x448 - 0x2C];
    u8 x448;
} Player_80109488;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x24 - 6];
    Vec16_80109488 start;
} State_80109488;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[0xA];
    Vec16_80109488 pos;
    Vec32_80109488 fixed;
    Vec16_80109488 prevPos;
    Vec32_80109488 prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x348 - 0x58];
    State_80109488 work;
} Actor_80109488;

/* The carried-off scene: something picks the player up and flies away.
   Routine 0 waits until the player can be taken and freezes them, 1 sets the
   player's animation, 2 waits for the message to close and then places this
   actor on the player, 3 counts 180 frames, and 3 and 4 fly it forward until
   the screen has faded, then release the player and set scene flag 0x239. */
void Actor62_mode7(Actor_80109488 *actor) {
    State_80109488 *work = &actor->work;
    Player_80109488 *player = (Player_80109488 *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player) != 0) {
            player->state = 3;
            player->routine = 0;
            player->xC = 0;
            actor->routine++;
        }
        break;
    case 1:
        player->x448 = 0x30;
        actor->routine++;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 2, 0, 5);
            actor->speed = 0x200;
            actor->angle = 0xA8C;
            actor->flags |= 2;
            work->timer = 0xB4;
            actor->pos = player->pos;
            actor->prevPos = actor->pos;
            work->start = actor->prevPos;
            actor->fixed = player->fixed;
            actor->prevFixed = actor->fixed;
            actor->pos.y -= 0x32;
            actor->routine++;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            actor->routine++;
        }
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))func_80108558)(actor, ((s32 (*)(void *))func_8004B414)(actor));
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(void *))func_80042314)(player);
            player->flags |= 2;
            ((void (*)(s32))Sce_flag_on)(0x239);
            actor->state = 1;
            actor->routine = 0;
        }
        break;
    }
}

/* Pick the actor's turn rate: random when no flags are set, else by flag. */
void func_80108424(u8 *work, s32 flags) {
    s32 rate = M2C_FIELD(work, u16 *, 0x66);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        if (flags & 0x500) {
            rate = 0x10;
        }
        if (flags & 0xA00) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(work, s16 *, 0x66) = rate;
}

typedef struct { s32 x, y, z; } LookTarget_801093EC;
extern LookTarget_801093EC D_80113E84;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_801093EC;

/* If this actor is waiting for the camera, aims the camera at its head. */
s32 func_801084A0(u8 *actor) {
    u8 *target = (u8 *)Player_examine_obj;
    PlayerHead_801093EC *player = (PlayerHead_801093EC *)&Player_work;

    if (target == actor) {
        ((struct { NpcActor *p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_801093EC *)&Player_work)->state |= 0x40;
        D_80113E84.x = *(s16 *)(target + 0x180);
        D_80113E84.y = *(s16 *)(target + 0x182) - 0x20;
        D_80113E84.z = *(s16 *)(target + 0x184);
        Camera_shot_start((void *)&D_80113E84, 0x100, Vec_heading((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

// Applies gravity and snaps the actor to the floor once it lands.
void func_80108558(u8 *actor, s32 flags) {
    s32 floor = func_80048E6C(actor);
    s32 speed, y;

    if (!(flags & 0x1000)) {
        speed = *(u16 *)(actor + 0x46) + 4;
        y = *(u16 *)(actor + 0x16) + speed;
        *(s16 *)(actor + 0x16) = y;
        *(s16 *)(actor + 0x46) = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    *(s16 *)(actor + 0x16) = floor;
    *(s16 *)(actor + 0x46) = 0;
done:
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

void func_801085E4(BOSS_WORK *work, s32 enable) {
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            work->step = 0x14;
        }
    }
}

extern struct PL_WORK2 Player_work;
void Obj_anim_set(void *, s32, s32);
s32 Obj_aim_bearing_flags(void *, void *, s16 *, u8 *);
extern ActorVector Player_aim_point;

/* Steps toward the player while the chase timer is under 100. Returns 1 when
 * the timer is up or the step was blocked, 0 otherwise. A step that leaves it
 * standing 61 frames in a row turns it around and moves it to step 0x14. */
s32 func_80108654(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 idle;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        Player_aim_point = *(ActorVector *)&Player_pos;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(Obj_aim_bearing_flags(actor, &Player_work, probe, hit) & 0x10)) {
            /* Not blocked: go back to the position saved at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                Obj_anim_set(actor, 0, 0);
                actor->xB = 0;
            } else {
                idle = actor->xB + 1;
                actor->xB = idle;
                if (idle >= 61) {
                    Obj_anim_set(actor, 1, 0);
                    actor->step = 0x14;
                    *(s16 *)((u8 *)actor + 0x34A) = ((u16)actor->rot.y + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

extern ScriptState D_80113E94;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_801087C4(u8 *actor) {
    s32 value;

    D_80113E94.frame = 0;
    value = Uv_cell_offset(*D_80113E94.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80113E9C;

/* Restarts the current animation script and applies its first entry. */
void func_80108820(u8 *actor) {
    s32 value;

    D_80113E9C.frame = 0;
    value = Uv_cell_offset(*D_80113E9C.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_8010887C(void *actor) {
    if (FRAMES_801031F0(D_80113E94) != 0) {
        if (FRAMES_801031F0(D_80113E94) < 0) {
            D_80113E94.entry += FRAMES_801031F0(D_80113E94) * 4;
            ((void (*)(void *))func_801087C4)(actor);
        } else if (++D_80113E94.frame == FRAMES_801031F0(D_80113E94)) {
            D_80113E94.entry += 4;
            ((void (*)(void *))func_801087C4)(actor);
        }
    }
    if (FRAMES_801031F0(D_80113E9C) != 0) {
        if (FRAMES_801031F0(D_80113E9C) < 0) {
            D_80113E9C.entry += FRAMES_801031F0(D_80113E9C) * 4;
            ((void (*)(void *))func_80108820)(actor);
        } else if (++D_80113E9C.frame == FRAMES_801031F0(D_80113E9C)) {
            D_80113E9C.entry += 4;
            ((void (*)(void *))func_80108820)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80113EA4, *D_80113EA8;
extern u8 *D_8010E864[], *D_8010E870[];
extern ScriptState D_80113E94, D_80113E9C;
void func_8010887C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_801089A4(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80113EA4->scene != 0xFF && D_80113EA4->scene == scene->scene &&
        D_80113EA4->time == scene->time) {
        D_80113E94.entry = D_8010E864[D_80113EA4->frames];
        func_801087C4(actor);
        D_80113EA4++;
    }
    if (*(u8 *)&D_80113EA8->scene != 0xFF && D_80113EA8->scene == scene->scene &&
        D_80113EA8->time == scene->time) {
        D_80113E9C.entry = D_8010E870[D_80113EA8->frames];
        func_80108820(actor);
        D_80113EA8++;
    }
    func_8010887C(actor);
}

extern u8 D_800C4C49;
extern FaceCue D_8010E87C;
extern FaceCue D_8010E89C;
extern FaceCue D_8010E8C0;
extern FaceCue D_8010E8CC;

/* Picks the face cues for this room and sets the sprite size. */
void func_80108AEC(u8 *actor) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    if (D_800C4C49 == 0x48) {
        D_80113EA4 = &D_8010E87C;
        D_80113EA8 = &D_8010E89C;
    } else {
        D_80113EA4 = &D_8010E8C0;
        D_80113EA8 = &D_8010E8CC;
    }
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[8]++;
}

/* On the first step, starts animation 16 and advances. */
void func_80108B9C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 16, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 17 and advances. */
void func_80108BE8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 17, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 18 and advances. */
void func_80108C34(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 18, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 19 and advances. */
void func_80108C80(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 19, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_8010E8E0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108CCC(u8 *work) {
    D_8010E8E0[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
    func_801089A4(work);
}

// Run the state-entry hook on the first tick, draw and animate.
void Big_actor05_main(u8 *actor) {
    if (actor[8] == 0) {
        func_80108AEC(actor);
    }
    func_80108CCC(actor);
    Shadow_queue_obj((UpdateActor *) actor, 0x32, 0x2AB, 0);
}

extern s32 (*Big_actor06_r1_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor06_r1_main(void *arg0) {
    Big_actor06_r1_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    Model_part_uv_copy(M2C_FIELD(arg0, void **, 0x88), 0x110010, Uv_cell_offset(0U, 0x33, 0x37, 5));
    Model_part_uv_copy(M2C_FIELD(arg0, void **, 0x88), 0x130012, Uv_cell_offset(0U, 0x33, 0x37, 5));
}

extern M2C_UNK D_8010E8F0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor06_r1_init(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x4E0) = 2;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_8010E8F0;
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    M2C_FIELD(arg0, u16 *, 0x4EA) = (u16) M2C_FIELD(arg0, u16 *, 0x56);
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Saves the actor's pose, runs its current step, then animates and draws it. */
void Big_actor06_r1_play(UpdateActor *actor) {
    extern s32 (*Big_actor06_r1_act_tbl[])();
    void func_801093EC();
    u16 *flags;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    flags = (u16 *)((u8 *)actor + 0x4E0);
    if (*flags & 2) {
        func_801093EC(actor);
    }
    Big_actor06_r1_act_tbl[actor->step](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
    if (!(*flags & 4)) {
        func_80051B68(actor, 1, -1, 0);
    }
}

M2C_UNK Big_actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor06_r1_free(void) {
    Big_actor_free();
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Big_actor06_r1_act0(u8 *work) {
    D_8010E910[work[0xa]](work);
}

/* Picks a random wait from the table and moves to the next step. */
void func_80109084(void *arg0) {
    extern u8 D_8010E91C[];
    u8 *actor = arg0;

    actor[0xAC] = 0;
    *(s16 *)(actor + 0x4E8) = D_8010E91C[rand() & 0xF];
    actor[0xA]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801090D0(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x4E8) - 1;
    M2C_FIELD(arg0, u16 *, 0x4E8) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 9;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void func_80109104(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}

void Big_actor06_r1_act1(u8 *work) {
    D_8010E92C[work[0x4e3]](work);
}

// Stops the current action and starts turning toward the player.
void func_8010915C(NpcActor *actor) {
    NpcTalkState *state = (NpcTalkState *)((u8 *)actor + 0x4E0);
    u8 old = actor->action;

    actor->action = 0;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(((s32 (*)(ActorVector *, void *, s16, s16))Vec_turn_step)(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns toward the player, stepping the face on a message flag and resetting when it ends. */
void func_80109228(u8 *actor) {
    extern s8 Talk_work[];
    extern u8 Moji_flag[8];
    s16 Vec_turn_step(void *, void *, s16, s16);
    s32 turn;

    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x4E6));
    ((u16 *)actor)[0x56 / 2] = (((u16 *)actor)[0x56 / 2] + turn) & 0xFFF;
    if (*(s32 *)Moji_flag & 0x200000) {
        actor[0xAC] = 9;
        actor[0x4E3]++;
    }
    if (Talk_work[0] == 0) {
        actor[0x4E3] = 3;
        actor[0xAC] = 0;
        *(u16 *)(actor + 0x4E0) &= 0xFFFB;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801092C8(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x4E6))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, u8 *, 0x4E3) = (u8) (M2C_FIELD(arg0, u8 *, 0x4E3) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u8 *, 0x4E3) = 3U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, u16 *, 0x4E0) = (u16) (M2C_FIELD(arg0, u16 *, 0x4E0) & 0xFFFB);
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109358(void *arg0) {
    s16 temp_v0;

    temp_v0 = Angle_turn_step(M2C_FIELD(arg0, s16 *, 0x4E4), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x4E6));
    if (((temp_v0 << 0x10) == 0) || (Sce_flag_test(0x4E) != 0)) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x4E2);
        M2C_FIELD(arg0, u16 *, 0x4E0) = (u16) (M2C_FIELD(arg0, u16 *, 0x4E0) | 2);
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_v0) & 0xFFF);
}

/* When this actor is the one being talked to, put it back to step 1. */
void func_801093EC(NpcActor *actor) {
    NpcActor *talking = Player_examine_obj;

    if (talking == actor) {
        talking->step = 1;
        M2C_FIELD(talking, u8 *, 0x4E3) = 0;
        M2C_FIELD(talking, u16 *, 0x4E0) = (M2C_FIELD(talking, u16 *, 0x4E0) | 4) & 0xFFFD;
    }
}

extern ScriptState D_80113EAC;

/* Restarts the current animation script and applies its first entry. */
void func_80109420(u8 *actor) {
    s32 value;

    D_80113EAC.frame = 0;
    value = Uv_cell_offset(*D_80113EAC.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80113EB4;

/* Restarts the current animation script and applies its first entry. */
void func_8010947C(u8 *actor) {
    s32 value;

    D_80113EB4.frame = 0;
    value = Uv_cell_offset(*D_80113EB4.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_801094D8(void *actor) {
    if (FRAMES_80103C6C(D_80113EAC) != 0) {
        if (FRAMES_80103C6C(D_80113EAC) < 0) {
            D_80113EAC.entry += FRAMES_80103C6C(D_80113EAC) * 4;
            ((void (*)(void *))func_80109420)(actor);
        } else if (++D_80113EAC.frame == FRAMES_80103C6C(D_80113EAC)) {
            D_80113EAC.entry += 4;
            ((void (*)(void *))func_80109420)(actor);
        }
    }
    if (FRAMES_80103C6C(D_80113EB4) != 0) {
        if (FRAMES_80103C6C(D_80113EB4) < 0) {
            D_80113EB4.entry += FRAMES_80103C6C(D_80113EB4) * 4;
            ((void (*)(void *))func_8010947C)(actor);
        } else if (++D_80113EB4.frame == FRAMES_80103C6C(D_80113EB4)) {
            D_80113EB4.entry += 4;
            ((void (*)(void *))func_8010947C)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80113EBC, *D_80113EC0;
extern u8 *D_8010E990[], *D_8010E9A0[];
extern ScriptState D_80113EAC, D_80113EB4;
void func_801094D8(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80109600(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80113EBC->scene != 0xFF && D_80113EBC->scene == scene->scene &&
        D_80113EBC->time == scene->time) {
        D_80113EAC.entry = D_8010E990[D_80113EBC->frames];
        func_80109420(actor);
        D_80113EBC++;
    }
    if (*(u8 *)&D_80113EC0->scene != 0xFF && D_80113EC0->scene == scene->scene &&
        D_80113EC0->time == scene->time) {
        D_80113EB4.entry = D_8010E9A0[D_80113EC0->frames];
        func_8010947C(actor);
        D_80113EC0++;
    }
    func_801094D8(actor);
}

extern FaceCue D_8010E9B0;
extern FaceCue D_8010E9D0;
extern FaceCue D_8010EA14;
extern FaceCue D_8010EA28;

/* Picks the face cues for this room and sets the sprite size. */
M2C_UNK func_80109748(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    if (D_800C4C49 == 0x48) {
        D_80113EBC = &D_8010E9B0;
        D_80113EC0 = &D_8010E9D0;
    } else {
        D_80113EBC = &D_8010EA14;
        D_80113EC0 = &D_8010EA28;
    }
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[8]++;
}

/* On the first step, starts animation 1 and advances. */
void func_801097F8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109844(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 2, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Obj_move_by_heading(arg0, 0x3D, 0, 0);
}

/* On the first step, starts animation 3 and advances. */
void func_801098A4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801098F0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_8010993C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

RODATA_FILE(06);
typedef struct {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u8 phase;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ s8 timer;
    /* 0x0D */ u8 pad0D[0xF];
    /* 0x1C */ s32 fixedX;
    /* 0x20 */ s32 fixedY;
    /* 0x24 */ s32 fixedZ;
    /* 0x28 */ u8 pad28[0x2E];
    /* 0x56 */ s16 angle;
    /* 0x58 */ u8 pad58[0x40];
    /* 0x98 */ u8 *animFrame;
} Actor_80109988;

/* Walks an actor down a set path: a slanted move, a quarter turn, then a straight move along z. */
void func_80109988(Actor_80109988 *actor) {
    switch (actor->phase) {
    case 0:
        Obj_anim_set(actor, 7, 0);
        actor->timer = 0x50;
        actor->phase++;
        break;
    case 1:
        break;
    case 2:
        actor->fixedX += 0x3AEE;
        actor->fixedY += 0x39DCC;
        if (--actor->timer == 0) {
            actor->phase++;
        }
        break;
    case 3:
        Obj_anim_set(actor, 8, 0);
        actor->angle -= 0x400;
        actor->phase++;
        break;
    case 4:
        if (*actor->animFrame == 0x11) {
            actor->timer = 0x16;
            actor->phase++;
        }
        break;
    case 5:
        if (--actor->timer == 0) {
            actor->phase++;
        }
        actor->fixedZ += -0x32000;
        break;
    case 6:
        break;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80109AC8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_8010EA40[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109B14(u8 *work) {
    D_8010EA40[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
    func_80109600(work);
}

M2C_UNK func_80109748();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor06_main(u8 *arg0) {
    u8 temp_v1;

    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        func_80109748();
    }
    func_80109B14(arg0);
    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    if ((temp_v1 != 0) && (temp_v1 != 5)) {
        Shadow_queue_obj((UpdateActor *) arg0, 0x32, 0x2AB, 0);
    }
}

void Shot11_main(u8 *work) {
    D_8010EA5C[work[0x3]](work);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_8010EA64[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

void func_80109C2C(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8010EA64[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x01000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x104, 0x200, 1);
    }
}

extern u8 D_8010EB0C[];
extern u8 D_8010EB18[];
void func_80109E8C(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_8010EB0C;
    *(void **)(p + 0x10) = D_8010EB18;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_80109E8C(p);
}

/* Resets the actor's motion, builds its scaled matrix and starts the fade. */
void func_80109D74(u8 *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)(actor + 0xAC) = *(Bytes8_80110D70 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x4C) = 2;
    Obj_model_set((s32)actor, 0);
    actor[0xEC] = 1;
    *(s16 *)(actor + 0xEA) = 0x140;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 D_800B521E;
extern u16 D_800B5260;
extern void (*D_8010EA74[])();
extern u8 D_8010EB08[];

/* Runs the current routine of the actor, then its messages: a warning when the
   player's life is under half, a hint each time the player's flag byte goes
   negative, and the parting message when the player lets go of the actor. */
void func_80109E8C(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(actor + 0xC) != 0) {
        return;
    }
    func_8010AAC0(actor);
    D_8010EA74[actor[9]](actor);
    if (actor[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        actor[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, D_8010EB08[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == actor) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            func_80042238(player);
            MojiTaskExec2(0, 0x13);
            actor[8] = 3;
            actor[9] = 0;
        }
    }
}

void func_8010A054(void) {
    Shot_free();
}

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
extern u8 Game_exit_stage_no, Game_exit_area_no;

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_8010A074;

/* While no message is on screen: starts the fade, sets up the camera move,
   and closes the scene when the move has finished. */
void func_8010A074(void *arg) {
#define actor ((Actor_8010A074 *)arg)

    if (*(s32 *)&Moji_flag & 0x08000000) {
        return;
    }
    if (actor->step == 0) {
        ((void (*)(s32))Screen_fade_start)(0xA);
        actor->step++;
    } else if (actor->step == 1) {
        *(s8 *)&Area_change_state = 1;
        *(s8 *)&Area_change_stage_no = 3;
        *(s8 *)&Area_change_area_no = 1;
        *(s8 *)&Area_change_pos_from_list = 0;
        *(s16 *)&Area_change_pos = -0xCA0;
        *(s16 *)&Area_change_pos_y = -1;
        *(s16 *)&Area_change_pos_z = 0x600;
        *(s16 *)&Area_change_heading = 0xC00;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(s8 *)&Area_change_fade_in = 2;
        *(s8 *)&Game_exit_stage_no = 3;
        *(s8 *)&Game_exit_area_no = 1;
        actor->step++;
    } else if (*(s8 *)&Area_change_state == 2 && *(s16 *)&Screen_fade_state == 0) {
        *(s8 *)&Area_change_state += 1;
        ((void (*)(void *))func_80042314)(&Player_work);
    }
}
#undef actor

extern PathPoint D_8010EA98[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_8010A1A8(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &D_8010EA98[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&D_8010EA98[actor->pathIndex - 1], &D_8010EA98[actor->pathIndex]);
}

void func_8010AA54(BOSS_WORK *work);
/* Fly along the path; at each point choose the next heading. */
void func_8010A220(u8 *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = M2C_FIELD(actor, s16 *, 0x44);
    if (speed != M2C_FIELD(actor, s16 *, 0xEA)) {
        M2C_FIELD(actor, s16 *, 0x44) = speed + M2C_FIELD(actor, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) func_8010AA54)(actor);
    M2C_FIELD(actor, s32 *, 0xE0) = M2C_FIELD(actor, s32 *, 0xDC);
    dist = ((s32 (*)(void *, void *)) Vec_distance)((void *) (actor + 0x14), ((u8 *) D_8010EA98 + M2C_FIELD(actor, u8 *, 0xEC) * 8));
    M2C_FIELD(actor, s32 *, 0xDC) = dist;
    if (M2C_FIELD(actor, s32 *, 0xE0) < dist) {
        if (++M2C_FIELD(actor, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(actor, u8 *, 9) = 3;
            M2C_FIELD(actor, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (actor + 0x14));
        } else {
            M2C_FIELD(actor, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (actor + 0x14), ((u8 *) D_8010EA98 + M2C_FIELD(actor, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE4) = angle;
            diff = __builtin_abs(M2C_FIELD(actor, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE6) = diff;
            if (diff >= 0x800) {
                M2C_FIELD(actor, s16 *, 0xE6) = 0x1000 - diff;
            }
            M2C_FIELD(actor, s16 *, 0xE8) = M2C_FIELD(actor, s16 *, 0xE6) / 2;
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    s16 heading;
    s16 limit, reach;
    u8 pad1E[2];
    u8 point;
} Patrol_80109974;

typedef struct {
    u8 pad0[9];
    u8 stage;
    u8 padA[0xA];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 angle;
    u8 pad58[0xCC - 0x58];
    Patrol_80109974 patrol;
} Actor_80109974;

#define ABS_80109974(x) __builtin_abs(x)
#define ARRIVE_80109974() \
    actor->angle = actor->patrol.heading; \
    actor->stage = 3; \
    func_8010A528(actor)

/* Turns the actor towards the heading of its patrol, 20 units a frame and
   the short way round, and calls func_8010A528 when it gets there. Then it
   speeds up or slows down and moves, and takes the heading to the next
   patrol point.
   The arrival is written out in each of the four arms, as the original has
   it. The frame has 40 spare bytes with no local to account for them: this
   compiler sets them aside by itself here. */
void func_8010A380(Actor_80109974 *actor) {
    Patrol_80109974 *patrol = &actor->patrol;

    if (ABS_80109974(actor->angle - actor->patrol.heading) >= 0x800) {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        }
    } else {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        }
    }
    if (patrol->limit > patrol->reach) {
        actor->speed -= actor->accel;
    } else {
        actor->speed += actor->accel;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    func_8010AA54(actor);
    patrol->heading = Vec_heading(actor->pos, &D_8010EA98[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

RODATA_FILE(07);
extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 D_8010EA90[];

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80123A20;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint_80123A20 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80123A20 script;
} ScriptedActor_80123A20;

#define TALKING_80123A20 (*(s32 *)&Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80123A20(bit) \
    if (!(script->blocked & (bit))) { \
        actor->stage++; \
    } else { \
        if (script->warned == 0) { \
            Sound_call2(0x17D, (void *)&actor->pos); \
            script->warned = 1; \
        } \
        actor->speed = 0; \
    } \
    if (actor->stage != 0) { \
        actor->step = 0; \
        if (actor->speed == 0) { \
            Sound_call2(0x17C, (void *)&actor->pos); \
        } \
        script->warned = 0; \
        func_8010A1A8((void *)actor); \
        actor->stage = 0

/* Drives an actor along its scripted path: `pathIndex` is the point it is
   heading for and `stage` counts the steps taken at that point. At some points
   it talks first, at some it waits while the way is blocked, and at the last
   one it slows to a stop and hands over to the next routine.
   The three waits are the same statements written out three times, as the
   original has them: the compiler folds the first two together by itself, and
   it can not fold the third, which has one more call at the end. */
void func_8010A528(ScriptedActor_80123A20 *actor) {
    PathScript_80123A20 *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80123A20) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80123A20) {
                actor->stage++;
                Cd_xa_seek(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80123A20) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                func_8010A1A8((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80123A20(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80123A20(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80123A20(8);
            Cd_xa_seek(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80123A20) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    Vec_distance((void *)&D_8010EA90[script->pathIndex], (void *)&D_8010EA90[script->pathIndex + 2]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80123A20) {
                actor->step = 4;
                Sound_call2(0x17B, (void *)&actor->pos);
                actor->stage++;
            }
        } else if (script->wait != 0) {
            script->wait--;
        } else {
            actor->step = 1;
            actor->slowdown = 0xF;
            Sound_call2(0x17E, (void *)&actor->pos);
            actor->stage = 0;
        }
        break;
    case 13:
        if (actor->speed > 0) {
            Obj_move_by_heading((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            Game_exit_stage_no = 0xC;
            Game_exit_area_no = 0;
        }
        break;
    default:
        actor->step = 0;
        func_8010A1A8((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 D_8010EAA0[][8];

/* Speed up along the path and move on when the next point is close. */
void func_8010A934(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    Vec_move_by_heading(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    func_8010AA54((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8010EAA0[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8010EAA0[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

void func_8010AA54(BOSS_WORK *work) {
    void *obj = func_80049C24();

    if (obj != 0) {
        Map_hit_life_get(work);
        Map_break_hit(obj, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AAC0(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_8010EA88[])();

void func_8010AB68(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8010EA88[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Stops the actor where it is and picks its next routine. */
void func_8010ACB0(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(void **)(actor + 0x78) = D_8010EB0C;
    *(void **)(actor + 0x10) = D_8010EB18;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern s16 Player_heading;
extern u16 Game_stage_no;
extern u8 D_800C1B91;

/* Notices the player addressing this actor from in front. In area 0x1B it
 * opens message 0xD2 first and reports once the reply is in; anywhere else it
 * reports at once. */
void func_8010AD68(NpcActor *actor) {
    s32 flag;
    s32 diff;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (actor->phase == 0) {
            if (Player_examine_obj == actor) {
                Player_examine_obj = NULL;
                diff = ((Player_heading & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    func_80063BC8(&Player_work, 0, 0, 0xD2);
                    actor->phase = 1;
                }
            }
        } else {
            flag = *(u32 *)&Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    actor->phase = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == actor) {
            Player_examine_obj = NULL;
            diff = ((Player_heading & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

/* Wait for the player to touch this actor, then show its message. */
void func_8010AEC0(u8 *actor) {
    u8 *player = (u8 *) &Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

void func_8010AF7C(void) {
    Shot_free();
}

#include "stage_orbit_1050e8.h"
extern Scale1050E8 D_801001D8;
extern s32 rcos(s32);
extern s32 rsin(s32);

/* Circles the actor around the point where it started. */
void Shot14_main(u8 *actor) {
    Scale1050E8 scale = D_801001D8;
    Orbit1050E8 *orbit = (Orbit1050E8 *)(actor + 0xCC);

    if (actor[8] == 0) {
        orbit->angle = 0x800;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x58) = 0;
        actor[0] |= 6;
        orbit->x = *(s16 *)(actor + 0x14);
        orbit->y = *(s16 *)(actor + 0x16);
        orbit->z = *(s16 *)(actor + 0x18);
        orbit->radius = *(s8 *)(actor + 0xD) * 10;
        if (*(s8 *)(actor + 0xF) == 0) {
            *(s16 *)(actor + 0x56) = 0x400;
            orbit->speed = *(s8 *)(actor + 0xE);
        } else {
            *(s16 *)(actor + 0x56) = 0xC00;
            orbit->speed = -*(s8 *)(actor + 0xE);
        }
        *(s16 *)(actor + 0x14) = orbit->x + (orbit->radius * rsin(0x800) >> 12);
        *(s16 *)(actor + 0x18) = orbit->z + (orbit->radius * rcos(0x800) >> 12);
        *(ActorVector *)(actor + 0xAC) = *(ActorVector *)(actor + 0x14);
        if (*(s8 *)(actor + 0xC) == 0) {
            Obj_model_set((s32)actor, 0);
        } else {
            Obj_model_set_extra(actor, 0);
        }
        *(s32 *)(actor + 0xB4) = 0x808080;
        actor[8]++;
    } else {
        *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
        *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
        *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x54);
        orbit->angle = (orbit->angle + orbit->speed) & 0xFFF;
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + orbit->speed) & 0xFFF;
        *(s16 *)(actor + 0x14) = orbit->x + (orbit->radius * rsin((s16)orbit->angle) >> 12);
        *(s16 *)(actor + 0x18) = orbit->z + (orbit->radius * rcos((s16)orbit->angle) >> 12);
    }
    ((ActorFixed *)(actor + 0x1C))->x = *(s16 *)(actor + 0x14) << 16;
    ((ActorFixed *)(actor + 0x1C))->y = *(s16 *)(actor + 0x16) << 16;
    ((ActorFixed *)(actor + 0x1C))->z = *(s16 *)(actor + 0x18) << 16;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(ActorVector *)(actor + 0xAC) = *(ActorVector *)(actor + 0x14);
}

void Small_obj0B_main(u8 *work) {
    Small_obj0B_mode_tbl[work[0x8]](work);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void Small_obj0B_init(u8 *actor) {
    s32 *prim;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    prim = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = prim;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *prim = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *prim = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *prim = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *prim = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048C60(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj0B_play(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_8010EB40[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void Small_obj0B_mode2(u8 *work) {
    s32 unused[4];
    s32 i;
    u8 *prim;

    if (work[0xB] != 0) {
        work[0xB]--;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x20) = (work[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        for (i = 0; i < 4; i++) {
            prim = M2C_FIELD(work, u8 **, 0x44) + i * 0xC;
            prim[1] += D_8010EB40[i][0];
            prim[3] += D_8010EB40[i][1];
            prim[5] += D_8010EB40[i][2];
            prim[7] += D_8010EB40[i][3];
        }
    } else {
        work[8]++;
    }
}

/* Advances the routine once the name matches and event flag 0x7B1 is off. */
void Small_obj0B_mode3(void *arg) {
    u8 *work = arg;
    if (func_80048C60((void *)(work + 0x38)) == func_80048C60((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            work[8]++;
            work[0xB] = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_8010EB40[][4];

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void Small_obj0B_mode4(SinkEffect *fx) {
    s32 pad[4];
    s32 i;

    if (fx->count < 0x18) {
        fx->count++;
        fx->matrix[0] = 0x1000;
        fx->matrix[1] = 0;
        fx->matrix[2] = 0x1000;
        fx->matrix[3] = 0;
        fx->matrix[4] = 0x1000;
        *(s16 *)&fx->matrix[2] = (fx->count << 12) / 24;
        RotMatrixY(fx->dir << 10, fx->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *p = &fx->prims[i];

            p->u0 -= D_8010EB40[i][0];
            p->v0 -= D_8010EB40[i][1];
            p->u1 -= D_8010EB40[i][2];
            p->v1 -= D_8010EB40[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

void Small_obj0B_mode5(EVE_WORK *evp) {
}

void Small_obj0B_mode6(EVE_WORK *evp) {
}

extern void (**D_80113CD0[])(u8 *);

/* Dispatches to the handler for this object's kind and routine. */
void Eve_work10_main(u8 *actor) {
    D_80113CD0[actor[3]][actor[8]](actor);
}

extern s32 D_80113BF0[];
extern u8 *D_80113CAC[];
u8 *Model_find(s32);
void Close_EVE_WORK(void *work);

/* Loads the script resource and selects the sequence for this kind. */
void func_8010B8E8(u8 *actor) {
    u8 *res = Model_find(D_80113BF0[actor[3]]);

    *(u8 **)(actor + 0x20) = res;
    if (res == 0) {
        Close_EVE_WORK(actor);
        return;
    }
    if (actor[3] == 0) {
        actor[0xC] = 0;
    } else if (actor[3] == 2) {
        actor[0xC] = 3;
    } else {
        actor[0xC] = 1;
    }
    actor[0xD] = 0;
    actor[0xE] = D_80113CAC[*(s8 *)(actor + 0xC)][0];
    actor[8]++;
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B998(void *arg0) {
    if (Sce_flag_test(0x60D) != 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

RODATA_WORDS(D_801001D8, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
void func_8010BB34(u8 *actor);
void func_8010BD54(void);

/* Steps a short scripted sequence: takes hold of the player, plays two picture sequences with a talk between them, then lets the player go. */
void func_8010B9DC(void *arg) {
    typedef struct {
        u8 pad0[8];
        u8 mode;
        u8 step;
        u8 padA[2];
        s8 sequence;
        s8 frame;
        u8 timer;
    } Sequence_801138D8;
    typedef struct {
        u8 flags;
        u8 pad1[7];
        u8 mode;
        u8 step;
        u8 padA[2];
        s32 action;
        u8 pad10[0x438];
        u8 timer;
    } Player_801138D8;
    Sequence_801138D8 *work = arg;
    Player_801138D8 *player = (Player_801138D8 *)&Player_work;

    switch (work->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player)) {
            player->mode = 3;
            player->step = 0;
            player->timer = 0x30;
            player->action = 0;
            work->step++;
        }
        break;
    case 2:
        ((void (*)(void))func_8010BD54)();
        work->step++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->sequence = 2;
            work->frame = 0;
            work->timer = D_80113CAC[work->sequence][0];
            work->step++;
        }
        break;
    case 1:
    case 4:
        ((void (*)(void *))func_8010BB34)(work);
        if (work->frame == 4) {
            work->step++;
        }
        break;
    case 5:
        ((void (*)(void *))func_80042314)(player);
        player->flags |= 2;
        ((void (*)(s32))Sce_flag_off)(0x60D);
        work->sequence = 1;
        work->frame = 0;
        work->timer = D_80113CAC[work->sequence][0];
        work->mode = 1;
        break;
    }
}

#include "stage_st03_panel.h"
extern u8 D_80113CFC[];
extern St03PanelRect D_80113BFC[];

/* Plays one step of a panel animation script. */
void func_8010BB34(u8 *actor) {
    St03PanelRect rect;
    St03Panel panel;
    u8 *step;

    step = D_80113CAC[*(s8 *)(actor + 0xC)] + *(s8 *)(actor + 0xD) * 2;
    if (step[0] == 0) {
        return;
    }
    Model_quads_get(&panel, *(void **)(actor + 0x20), 0, D_80113CFC[actor[3]]);
    if (--*(s8 *)(actor + 0xE) == 0) {
        step += 2;
        actor[0xD]++;
        if (step[0] == 0xFF) {
            actor[0xD] = 0;
            step = D_80113CAC[*(s8 *)(actor + 0xC)];
        } else if (step[0] == 0) {
            return;
        }
        actor[0xE] = D_80113CAC[*(s8 *)(actor + 0xC)][0];
    }
    Quad_uv_get(&rect, panel.data, 0);
    rect.b0 = D_80113BFC[((s8 *)step)[1]].b0;
    rect.b1 = D_80113BFC[((s8 *)step)[1]].b1;
    rect.b2 = D_80113BFC[((s8 *)step)[1]].b2;
    rect.b3 = D_80113BFC[((s8 *)step)[1]].b3;
    rect.b4 = D_80113BFC[((s8 *)step)[1]].b4;
    rect.b5 = D_80113BFC[((s8 *)step)[1]].b5;
    rect.b6 = D_80113BFC[((s8 *)step)[1]].b6;
    rect.b7 = D_80113BFC[((s8 *)step)[1]].b7;
    Quad_uv_set(panel.data, 0, &rect);
}

extern u8 D_800C1B88;
u8 func_8010BDFC(void);

/* Picks which event message to show and records the first visit. */
void func_8010BD54(void) {
    if (func_8010BDFC()) {
        if (!Sce_flag_test(0x235)) {
            func_80063BC8(0, 2, 0, 1);
            Sce_flag_on(0x7E5);
            Sce_flag_on(0x7E6);
            Sce_flag_on(0x7E7);
            Sce_flag_on(0x235);
            Sce_flag_on(0x212);
            D_800C1B88 = 0;
        } else {
            func_80063BC8(0, 2, 0, 2);
        }
    } else {
        func_80063BC8(0, 2, 0, 0x22);
    }
}

s32 Map_state_get(s32, s32);

/* Reports whether the story has reached the point that unlocks this event. */
u8 func_8010BDFC(void) {
    if (*(s8 *)&Game_stage_no == 0x13) {
        goto none;
    }
    if (Sce_flag_test(0x214)) {
        return 0;
    }
    if (!Sce_flag_test(0x52)) {
        return 0;
    }
    if (!Sce_flag_test(0x522) || Map_state_get(6, 0xFC) != 3) {
    none:
        return 0;
    }
    return Map_state_get(6, 0x120) == 3;
}

void Eve_work11_main(u8 *work) {
    Eve_work11_mode_tbl[work[0x8]](work);
}

extern u8 D_80113D01[];
extern u8 D_80113D3B[];
extern u8 D_80113D75[];
extern u8 D_80113DAF[];
extern u8 D_80113DE9[];

/* Loads both resources and resets the five animation tracks. */
void Eve_work11_init(u8 *actor) {
    if ((*(u8 **)(actor + 0x1C) = Model_find(0x130000)) == 0
        || (*(u8 **)(actor + 0x20) = Model_find(0x130200)) == 0) {
        Close_EVE_WORK(actor);
        return;
    }
    actor[0xD] = 0;
    actor[0x10] = 0;
    actor[0xF] = 0;
    actor[0xE] = 0;
    actor[0xC] = 0;
    actor[0x11] = D_80113D01[0];
    actor[0x12] = D_80113D3B[actor[0xD] * 2];
    actor[0x13] = D_80113D75[actor[0xE] * 2];
    actor[0x14] = D_80113DAF[actor[0xF] * 2];
    actor[0x15] = D_80113DE9[actor[0x10] * 2];
    actor[8]++;
}

#include "stage_st03_track.h"
extern St03TrackStep D_80113D00[][29];
extern u8 D_80113E24[][4];
extern u8 D_80113E25[][4];
extern u8 D_80113E26[][4];
extern u8 D_80113E27[][4];
extern u8 D_80113E38[];
extern u8 D_80113E40[];
void Model_quads_get(St03TrackWork *, void *, s32, s32);
void Quad_uv_get(u8 *, void *, s32);
void Quad_uv_set(void *, s32, u8 *);

/* Advances the five texture animation tracks. */
void Eve_work11_play(u8 *actor) {
    u8 rect[8];
    St03TrackWork work;
    u8 *track;
    s16 i;

    for (i = 0; i < 5; i++) {
        track = actor + i;
        if (--track[0x11] == 0) {
            if (D_80113D00[i][++track[0xC]].frame == 0xFF) {
                track[0xC] = 0;
            }
            track[0x11] = D_80113D00[i][track[0xC]].time;
            Model_quads_get(&work, *(void **)(actor + D_80113E40[i] * 4 + 0x1C), 0, 2);
            Quad_uv_get(rect, work.data, D_80113E38[i]);
            rect[0] = D_80113E24[i][0] + (D_80113D00[i][track[0xC]].frame << 6);
            rect[2] = D_80113E25[i][0] + (D_80113D00[i][track[0xC]].frame << 6);
            rect[4] = D_80113E26[i][0] + (D_80113D00[i][track[0xC]].frame << 6);
            rect[6] = D_80113E27[i][0] + (D_80113D00[i][track[0xC]].frame << 6);
            Quad_uv_set(work.data, D_80113E38[i], rect);
        }
    }
}

void Eve_work14_main(u8 *work) {
    Eve_work14_mode_tbl[work[0x8]](work);
}

/* Marks the object's first routine byte as ended. */
void Eve_work14_init(void *arg) {
    *(s8 *)((u8 *)arg + 8) = 1;
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work14_play(void *arg0) {
    if (Sce_flag_test(0x60C) != 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
    }
}

s32 MojiTaskExec();
extern s32 D_8008CE04;
extern s32 D_8008CE3C;
s32 Sound_call();
s32 func_80043340();

typedef struct {
    u8 state;
    u8 pad01[7];
    u8 routine;
    u8 step;
    u8 pad0A[2];
    s32 phase;
    u8 pad10[0x97];
    s8 animEnd;
    u8 padA8[8];
    s16 item;
    u8 padB2[0xD2];
    s32 talkTo;
    u8 pad188[0x2C0];
    u8 pose;
} Player_80114140;

/* Item event: poses the player, shows two messages in turn, then puts the player back in control and clears flag 0x60C. */
void Eve_work14_mode2(void *arg) {
    u8 *actor = arg;
    Player_80114140 *player = (Player_80114140 *)&Player_work;

    switch (actor[9]) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player)) {
            player->routine = 3;
            player->step = 0;
            player->phase = 0;
            actor[9]++;
        }
        break;
    case 1:
        player->pose = 0x30;
        actor[9]++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->pose = 0x36;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE04, -1);
            ((void (*)(s32, s32, s32))Sound_call)(0x13F, 0, 0);
            actor[9]++;
        }
        break;
    case 3:
        if (player->animEnd < 0) {
            ((void (*)(s32, s32))func_80043340)(player->item, 0);
            actor[9]++;
        }
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE3C, -1);
            player->pose = 0x35;
            actor[9]++;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000) && player->animEnd < 0) {
            actor[9]++;
        }
        break;
    case 6:
        if (((s32 (*)())Camera_in_move)() == 0) {
            ((void (*)(void *))func_80042314)((void *)&Player_work);
            player->talkTo = 0;
            player->state |= 2;
            actor[8] = 1;
            actor[9] = 0;
            ((void (*)(s32))Sce_flag_off)(0x60C);
        }
        break;
    }
}

/* Sets the story flag, waits for text, then starts the scene change. */
void Eve_work1C_main(u8 *work) {
    extern s32 D_80113E5C[];
    extern u8 Sound_fade_bits;
    extern s16 Screen_fade_state;
    extern u8 Player_status_flag;
    extern s16 Area_change_pos, Area_change_pos_y, Area_change_pos_z, Area_change_heading;
    extern s8 Area_change_state, Area_change_stage_no, Area_change_area_no;
    extern s8 Area_change_pos_from_list;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    void Sound_fade_request(s32);
    u8 *flags;
    u8 kind; /* whether this is the first kind of trigger */

    switch (work[8]) {
    case 0:
        if (Sce_flag_test(D_80113E5C[work[3]]) != 0) {
            flags = &Player_status_flag;
            *flags |= 0x40;
            work[8]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Screen_fade_start(0xA);
            Sound_fade_request(0x10);
            work[8]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x16;
            kind = work[3] == 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            Area_change_area_no = kind * 2;
            Close_EVE_WORK(work);
        }
        break;
    }
}

