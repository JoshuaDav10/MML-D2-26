#include "common.h"
#include "stage_actor_update.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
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
void func_80100BA4(int);
extern SCE_TBL D_8010C798;
extern SCE_TBL D_8010C7A8;
extern SCE_TBL D_8010C7B8;
extern SCE_TBL D_8010C7C8;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010C840[])(u8 *);
extern void (*D_8010CF54[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_8010E214[])(u8 *);
extern void (*D_8010E264[])(u8 *);
extern void (*D_8010E300[])(u8 *);
extern void (*D_8010E35C[])(u8 *);
extern void (*D_8010E3C8[])(u8 *);
extern void (*D_8010E3D8[])(u8 *);
extern void (*D_8010E3E4[])(u8 *);
extern void (*D_8010E3FC[])(u8 *);
extern void (*D_8010E410[])(u8 *);
extern void (*Actor55_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_80112464[])(u8 *);
extern void (*D_801124CC[])(u8 *);
extern void (*D_801124D8[])(u8 *);
extern void (*D_801124E4[])(u8 *);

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

extern u8 Player_weapon_mode[];
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 func_8005DC10();
extern u8 Sce_area_step;
extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
void func_80100358(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_801001EC;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_801001EC;
typedef struct { u8 b[0x28]; } Panel_801001EC;
typedef struct { u8 b[8]; } Part_801001EC;
typedef struct { u8 on; } Flag_801001EC;
#define SLOT_801001EC ((TexSlot_801001EC *)0x1F800040)

/* Loads the selected screen: fills the texture slot in scratch memory from the
   screen's rectangle, uploads it, then sets up its panel and the stage data. */
void Stage_area_enter(void) {
    extern s32 D_8010BFA4[];
    extern void *D_8010C0D4[];
    extern void *D_8010C1DC[];
    extern Panel_801001EC D_8010C1F4[];
    extern Part_801001EC D_8010C2E4[];
    extern s32 D_8010C2F4[];
    extern TexRect_801001EC Map_area_grids[];
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    void *data;

    ((void (*)(s32))Bg_init)(D_8010BFA4[*room]);
    i = *room;
    SLOT_801001EC->w = Map_area_grids[i].w;
    SLOT_801001EC->h = Map_area_grids[i].h;
    SLOT_801001EC->x = Map_area_grids[i].x;
    SLOT_801001EC->y = Map_area_grids[i].y;
    SLOT_801001EC->right = SLOT_801001EC->w + SLOT_801001EC->x;
    SLOT_801001EC->bottom = SLOT_801001EC->h + SLOT_801001EC->y;
    data = Map_area_grids[i].data;
    ((Flag_801001EC *)&Player_weapon_mode)->on = 0;
    tex = D_8010C0D4[i];
    SLOT_801001EC->buffer = 0x8015C000;
    SLOT_801001EC->data = data;
    SLOT_801001EC->table = D_8010C1DC[i];
    ((void (*)(void *, s32))Obj_list_create)(tex, Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_8010C2E4[D_8010C2F4[*room]], &D_8010C1F4[*room]);
    ((void (*)(s32))func_8005DC10)(0);
    *(s32 *)&Sce_area_step = 0;
    func_80100358();
}
#undef SLOT_801001EC

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 D_8010C7D8[];
extern u8 D_8010C7E0[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Set up the stage's data for the current area. */
void func_80100358(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(D_8010C7D8, D_8010C7E0 + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_8010C3FC[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_8010C3FC[Game_story_phase][Game_area_no](&Sce_area_work);
}

extern SCE_TBL D_8010C770;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801003F8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        Sce_actor_spawn_table(&D_8010C770);
        func_80100BA4(0);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);
extern SCE_TBL D_8010C778;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100454(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C778);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004D8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        Sce_actor_spawn_table(&D_8010C770);
        func_80100BA4(0);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100534(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C778);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

M2C_UNK Sce_flag_off(M2C_UNK);
extern SCE_TBL D_8010C780;
void func_80100D54(s8 arg0, s8 arg1);

/* Runs the stage's opening scene script, then starts the follow-up once flag 0x606 is set. */
void func_801005B8(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_8010C780);
        func_80100BA4(1);
        work[4]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000) && Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            func_80100D54(0xD, 4);
            work[4]++;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100668(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C778);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK Sce_flag_pick_2E0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801006EC(void) {
    if (Sce_flag_test(0x11) == 0) {
        Sce_flag_on(0x11);
        Sce_event_start(0x20);
        Sce_flag_pick_2E0(0x2EA);
    }
}

extern SCE_TBL D_8010C788;

/* Runs the scene's opening event, then ends it once flag 0x605 is set. */
void func_8010072C(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_8010C788);
        func_80100BA4(2);
        work[4] = 1;
        break;
    case 1:
        if (Sce_flag_test(0x605) != 0) {
            Sce_event_start(0x22);
            work[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
extern SCE_TBL D_8010C790;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801007B0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C790);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100834(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7A0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100890(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C7A0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_801008E4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100940(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C7A0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100994(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010C7A8);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7B0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009F0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C7B0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100A44(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010C7B8);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7C0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C7C0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100AF4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8010C7C8);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7D0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100B50(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&D_8010C7D0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

#include "stage_prop_80100ba4.h"
/* Spawns the prop for the given scene phase and plays the matching cue at its spot. */
void func_80100BA4(int phase) {
    extern Vec_80100BA4 D_80100004;
    u8 *Shot_alloc();
    void Map_block_model_set();
    s32 func_80048C60();
    s32 sound = 0x1100;
    Vec_80100BA4 at = D_80100004;
    Prop_80100BA4 *prop;

    switch (phase) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        sound = 0x1200;
        prop = (Prop_80100BA4 *)Shot_alloc();
        if (prop != NULL) {
            prop->active = 1;
            prop->kind = 0x12;
            prop->model = 3;
            prop->x = 0x700;
            prop->y = -1;
            prop->z = -0x4AA;
            prop->rotZ = 0;
            prop->rotX = 0;
            prop->step = 0;
            prop->fx = prop->x << 16;
            prop->fy = prop->y << 16;
            prop->fz = prop->z << 16;
            if (Sce_flag_test(0x12) != 0) {
                prop->mode = 0;
            } else {
                prop->mode = 1;
            }
            prop->rotY = 0;
        }
        break;
    case 3:
        sound = 0x1200;
        prop = (Prop_80100BA4 *)Shot_alloc();
        if (prop != NULL) {
            prop->active = 1;
            prop->kind = 0x12;
            prop->model = 3;
            prop->x = 0x700;
            prop->y = -1;
            prop->z = -0x4AA;
            prop->rotZ = 0;
            prop->rotX = 0;
            prop->rotY = 0;
            prop->step = 0;
            prop->mode = 2;
            prop->fx = prop->x << 16;
            prop->fy = prop->y << 16;
            prop->fz = prop->z << 16;
        }
        break;
    }
    Map_block_model_set(func_80048C60(&at), sound);
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_pos_from_list;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern s8 Area_change_fade_in;
extern s8 Area_change_fade_out;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D54(s8 arg0, s8 arg1) {
    Area_change_state = 2;
    Area_change_stage_no = arg0;
    Area_change_area_no = arg1;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xA;
    Area_change_fade_in = 2;
}

void Scene20_main(u8 *work) {
    D_8010C840[work[0x4]](work);
}

/* Scene step: loads two models, then waits for the player before advancing the routine. */
void func_80100DF0(void *arg0) {
    extern u8 D_8010C84C[];
    extern u8 D_8010C8B0[];
    extern u8 D_8010C8FC[];
    extern void *Sce_camera_script;
    extern s8 Player_mode;
    extern s8 Player_action;
    u8 *work = arg0;
    M2C_UNK Cd_xa_play();
    M2C_UNK Sound_fade_request();
    M2C_UNK Sce_camera_start();
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    s32 func_80042238(void *);

    switch (work[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = D_8010C8B0;
        *(u8 **)(work + 0xA4) = D_8010C8FC;
        *(s32 *)(work + 0xC) = 0;
        Sce_actor_spawn((M2C_UNK *)D_8010C84C);
        Sce_actor_spawn((M2C_UNK *)(D_8010C84C + 0x14));
        Sound_fade_request(0x10);
        work[5]++;
        /* fallthrough */
    case 1: {
        u8 *player = (u8 *)&Player_work;

        if (func_80042238(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            *player &= 0xFD;
            work[0xA] = 0;
            Cd_xa_play(0x20000012);
            work[5] = 0;
            work[4]++;
        }
        break;
    }
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Scene object routine: loads the talk tables, runs the script and starts the event once.
 * Both arms of the test of actor are the same: it only keeps the two arguments in variables of
 * their own, set around the flag as in the original. */
void func_80100F00(u8 *actor) {
    extern u8 Sound_fade_bits;
    extern s16 Screen_fade_state;
    extern u8 Sce_camera_script[];
    extern u8 D_8010C90C[];
    extern u8 D_8010CEEC[];
    s32 Cd_reading_check();
    void Sce_cue_reset();
    u8 flags;
    s32 marked;
    s32 exit;
    s32 param;

    switch (actor[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            *(u8 **)Sce_camera_script = D_8010C90C;
            *(u8 **)(actor + 0xA4) = D_8010CEEC;
            actor[5]++;
        }
        break;
    case 1:
        if (actor[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
            if (Sce_skip_check() != 0) {
                flags = actor[0xA];
                if (!(flags & 0x80) && Sound_fade_bits == 0 && Screen_fade_state == 0) {
                    if (actor != NULL) {
                        exit = 1;
                        marked = flags | 1;
                        param = 0;
                    } else {
                        exit = 1;
                        marked = flags | 1;
                        param = 0;
                    }
                    actor[0xA] = marked;
                    func_80101548(exit, param);
                    goto advance;
                }
            }
        } else {
        advance:
            actor[5] = 0;
            actor[4]++;
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

extern u8 Camera_mode;
void Obj_work_flag_change();
void Cd_xa_control();
void Sce_phase_advance();
void Draw_scale_1();
void Camera_reset();
void func_80042314(void *);

/* Sets a flag and fades, then once the number reaches 2 hands control back and ends. */
void func_80101034(u8 *actor) {
    s8 *number;

    switch (actor[5]) {
    case 0:
        ((void (*)(s32, s32))Obj_work_flag_change)(0x56, 0x80);
        ((void (*)(void))Draw_scale_1)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        actor[5]++;
        break;
    case 1:
        number = (s8 *)&Area_change_state;
        if (*number == 2) {
            ((void (*)(void *))func_80042314)(&Player_work);
            *(u8 *)&Camera_mode = 1;
            ((void (*)(void))Camera_reset)();
            ((void (*)(void))Sce_phase_advance)();
            actor[0] = 0;
            (*number)++;
        }
        break;
    }
}

void func_80101110(EVE_WORK *evp) {
}

M2C_UNK func_80101548(M2C_UNK, M2C_UNK);

typedef struct {
    u8 pad00[0x14];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x2E];
    s16 heading;
} Person_80101118;

typedef struct {
    u8 pad00[0x10];
    s32 frame;
    u8 pad14[0x10];
    Person_80101118 *first;
    Person_80101118 *second;
} Scene_80101118;

/* On the first frame, put the two people at their marks and start them. */
void func_80101118(Scene_80101118 *scene) {
    Person_80101118 *person;

    if (scene->frame == 0) {
        person = scene->first;
        person->x = 0xAE;
        person->y = -0x18A;
        person->z = -0x105;
        person->fixedX = 0xAE0000;
        person->fixedY = -0x18A0000;
        person->fixedZ = -0x1050000;
        person->heading = 0x400;
        person = scene->second;
        person->x = 0x56;
        person->y = -0x1DD;
        person->z = -0x14B;
        person->fixedX = 0x560000;
        person->fixedY = -0x1DD0000;
        person->fixedZ = -0x14B0000;
        person->heading = 0x400;
        func_80101548(0, 2);
    }
}

void func_801011BC(EVE_WORK *evp) {
}

void func_801011C4(EVE_WORK *evp) {
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_8010C874;
extern M2C_UNK D_8010C89C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801011CC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s16 *, 0x14) = 0x84;
        M2C_FIELD(temp_v1, s16 *, 0x16) = -0x1DD;
        M2C_FIELD(temp_v1, s16 *, 0x18) = -0x104;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0x840000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFE230000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFEFC0000;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0x5C7;
        Sce_actor_spawn(&D_8010C874);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x5A) {
        Sce_actor_spawn(&D_8010C89C);
    }
}

M2C_UNK Actor_free(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101268(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Actor_free(M2C_FIELD(arg0, s32 *, 0x34));
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010129C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        Screen_fade_start(0xA);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern s16 Screen_fade_state;
extern M2C_UNK D_8010C888;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801012DC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_8010C888);
        Screen_fade_start(2);
    }
    if (Screen_fade_state == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) & 0x7F);
    }
}

void Shot_free(void *);

typedef struct {
    u8 pad00[0x14];
    s16 x, y, z;
    u8 pad1A[2];
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x2E];
    s16 angle;
} Part_8010134C;

typedef struct {
    u8 pad00[0x10];
    s32 frame;
    u8 pad14[0x10];
    Part_8010134C *parts[4];
} Scene_8010134C;

/* Scene script: places three actors on frame 0 and moves the second one on frame 0x82. */
void func_8010134C(Scene_8010134C *scene) {
    Part_8010134C *part;

    if (scene->frame == 0) {
        part = scene->parts[0];
        part->x = 0x30;
        part->y = -0x1DD;
        part->z = -0x122;
        part->fixedX = 0x300000;
        part->fixedY = 0xFE230000;
        part->fixedZ = 0xFEDE0000;
        part->angle = 0x4E3;
        part = scene->parts[1];
        part->x = 0;
        part->y = -0x17D;
        part->z = -0xA0;
        part->fixedX = 0;
        part->fixedY = 0xFE830000;
        part->fixedZ = 0xFF600000;
        part->angle = 0xC00;
        part = scene->parts[2];
        part->x = -0x16;
        part->y = -0x1DD;
        part->z = -0x14C;
        part->fixedX = 0xFFEA0000;
        part->fixedY = 0xFE230000;
        part->fixedZ = 0xFEB40000;
        part->angle = 0x7D0;
        Shot_free(scene->parts[3]);
    }
    if (scene->frame == 0x82) {
        part = scene->parts[1];
        part->x = 0;
        part->y = -0x1DD;
        part->z = -0x7A;
        part->fixedX = 0;
        part->fixedY = 0xFE230000;
        part->fixedZ = 0xFF860000;
        part->angle = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010146C(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s16 *, 0x56) = 0x872;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014A8(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_2 &= 0xFD;
    }
}

M2C_UNK func_80101548(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014F0(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        func_80101548(2, 0);
    }
}

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
    u8 padE[0x12 - 0xE];
    s16 angle;
    u8 pad14;
    u8 step, kind, param;
} Request_80101548;

/* Asks for a move to another area: picks the area for the exit used and sets
   the position the player arrives at. */
M2C_UNK func_80101548(s32 exit, s32 param) {
    extern Request_80101548 Area_change_work;
    Request_80101548 *request = &Area_change_work;

    switch (exit) {
    case 0:
        Area_change_state = -1;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(u8 *)&Area_change_fade_in = 0xFF;
        break;
    case 1:
        Area_change_state = 1;
        Area_change_fade_out = 8;
        Area_change_fade_in = 2;
        break;
    case 2:
        Area_change_state = 1;
        Area_change_fade_out = 0xA;
        Area_change_fade_in = 2;
        break;
    }
    request->kind = 0xD;
    request->x = 0x708;
    request->y = -0x81;
    request->param = param;
    request->z = -0x28;
    request->angle = 0;
    request->step = 0;
}

void Scene22_main(u8 *work) {
    D_8010CF54[work[0x4]](work);
}

typedef struct {
    u8 pad00[4];
    u8 routine, step, phase, x07;
    u8 pad08[2];
    u8 flags;
    u8 seenBefore;
    s32 timer;
    u8 pad10[0x14];
    s32 owner;
    u8 pad28[0x7C];
    void *script;
} Scene_80101644;

typedef struct {
    u8 pad00[8];
    u8 routine, step;
    u8 pad0A[0x6A];
    u8 x74, pad75, x76;
    u8 pad77[0x46];
    u8 modes;
    u8 padBE[2];
    s32 owner;
    u8 padC4[0x364];
    s32 fixed[4];
    s16 pos[4];
    s16 turn[3];
    s16 pad446;
    u8 walkSpeed;
} Player_80101644;

/* Opens a scene: places the player, picks the first or the repeat version of the talk, loads its data and hands over to the next routine. */
void func_80101644(void *arg) {
    extern void *Sce_camera_script;
    extern s32 D_8010CF60[];
    extern s32 D_8010CF88[];
    extern u8 D_8010D000[], D_8010D04C[], D_8010D05C[], D_8010D258[];
    extern u8 D_8010D278[], D_8010D2C4[], D_8010D430[];
    void Cd_read_comb();
    s32 Cd_read_sync2();
    void Sce_flag_on();
    void Cd_xa_play();
    void Sound_fade_request();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    void Sce_camera_start();
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    void Sce_cue_reset();
    s32 func_80042238(void *);
    M2C_UNK func_80101E04(M2C_UNK);
    Scene_80101644 *scene = arg;
    Player_80101644 *player = (Player_80101644 *)&Player_work;

    switch (scene->step) {
    case 0:
        Sound_fade_request(0x10);
        scene->step++;
    case 1:
        if (func_80042238(player) != 0) {
            player->routine = 3;
            player->step = 0;
            scene->step++;
        }
        break;
    case 2:
        Obj_work_flag_change(0x56, 0x80);
        scene->flags = 0x80;
        if (Sce_flag_test(0x12) == 0) {
            scene->seenBefore = 0;
            Sce_flag_on(0x12);
        } else {
            scene->seenBefore = 1;
        }
        Sce_flag_off(0x604);
        Sce_actor_spawn(D_8010CF60);
        func_80101E04(5);
        scene->step++;
        break;
    case 3:
        player->routine = 3;
        player->step = 1;
        player->pos[0] = 0x700;
        player->pos[1] = -0x25C;
        player->pos[2] = -0x4AA;
        player->turn[0] = 0;
        player->turn[1] = 0;
        player->turn[2] = 0;
        player->walkSpeed = 0;
        player->x74 = 0;
        player->x76 = 1;
        player->modes |= 0x10;
        player->fixed[0] = player->pos[0] << 16;
        player->fixed[1] = player->pos[1] << 16;
        player->fixed[2] = player->pos[2] << 16;
        player->owner = scene->owner;
        Sce_camera_start(0, 0, 0);
        scene->timer = 0;
        if (scene->seenBefore == 0) {
            Sce_camera_script = D_8010D000;
            scene->script = D_8010D04C;
            Sce_actor_spawn(D_8010CF88);
            Sce_actor_spawn(&D_8010CF88[5]);
            Cd_read_comb(0x8A);
        } else {
            Sce_camera_script = D_8010D278;
            scene->script = D_8010D04C;
        }
        Screen_fade_start(2);
        Sce_camera_move();
        Sce_cue_update();
        scene->step++;
        break;
    case 4:
        if (Sce_skip_check() != 0) {
            scene->flags |= 1;
        }
        Sce_camera_move();
        Sce_cue_update();
        if (scene->seenBefore == 0) {
            if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
                Cd_xa_play(0x20000014);
                scene->step++;
            }
        } else if (Screen_fade_state == 0) {
            Cd_xa_play(0x20000015);
            scene->step++;
        }
        break;
    case 5:
        if (Sce_skip_check() != 0) {
            scene->flags |= 1;
        }
        player->modes |= 0x20;
        Sce_camera_move();
        Sce_cue_update();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            if (scene->seenBefore == 0) {
                Sce_camera_script = D_8010D05C;
                scene->script = D_8010D258;
            } else {
                Sce_camera_script = D_8010D2C4;
                scene->script = D_8010D430;
            }
            scene->step = 0;
            scene->phase = 0;
            scene->x07 = 0;
            scene->flags &= 0x7F;
            scene->routine++;
        }
        break;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801019B4(void *arg0) {
    u8 temp_v1;

    if (Sce_skip_check() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
        temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
        if ((temp_v1 & 1) && !(temp_v1 & 0x80)) {
            Screen_fade_start(8);
            goto block_6;
        }
    } else {
block_6:
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern u8 Sound_fade_bits;
extern s8 D_800B5226;

/* Leaves the area: clears the object flags, waits for the fade, then requests the next area. */
void func_80101A60(u8 *actor) {
    switch (actor[5]) {
    case 0:
        Obj_work_flag_change(0x56, 0x80);
        Cd_xa_control(0, 1, 0);
        if (actor[0xA] & 1) {
            Draw_scale_1();
        }
        actor[5]++;
        break;
    case 1:
        if (Sound_fade_bits == 0 && Screen_fade_state == 0) {
            func_80042314(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            actor[5]++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 0xB;
        Area_change_area_no = 2;
        Area_change_pos = 0x3200;
        Area_change_pos_y = -0x262;
        Area_change_pos_z = 0x400;
        Area_change_heading = 0x400;
        Area_change_pos_from_list = 0;
        *(u8 *)&Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        D_800B5226 = 0;
        *(u8 *)&Player_work &= 0xFC;
        actor[0] = 0;
        break;
    }
}

void func_80101BE0(EVE_WORK *evp) {
}

extern M2C_UNK D_8010CF74;
M2C_UNK func_80101E04(M2C_UNK);

/* At step 0, frees the player and the two actors and moves the event on. */
void func_80101BE8(u8 *event) {
    if (*(s32 *)(event + 0x10) == 0) {
        *(u8 *)&Player_work &= 0xFD;
        Actor_free(*(s32 *)(event + 0x2C));
        Actor_free(*(s32 *)(event + 0x30));
        Sce_actor_spawn(&D_8010CF74);
        func_80101E04(3);
    }
}

/* Runs the event's three timed steps: open the message pair, the second pair, then close. */
void func_80101C64(void *arg) {
    extern u8 D_8010CFB0[];
    extern u8 D_8010CFD8[];
    s32 Big_actor_free();
    M2C_UNK func_80101E04();
#define scene ((u8 *)arg)

    s32 frame = *(s32 *)(scene + 0x10);

    if (frame == 0) {
        *(u8 *)&Player_work |= 2;
        Big_actor_free(*(s32 *)(scene + 0x28));
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFB0);
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFB0 + 0x14);
        *(*(u8 **)(scene + 0x24) + 9) = 1;
        ((void (*)(s32))func_80101E04)(5);
    } else if (frame == 0x5A) {
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFD8);
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFD8 + 0x14);
    } else if (frame == 0xFE) {
        scene[0xA] |= 0x80;
        ((void (*)(s32))Screen_fade_start)(0xA);
    }
#undef scene
}

#define work ((u8 *)arg0)
/* Timed cues of a scene: starts it, plays the second set of models, then ends it. */
void func_80101D3C(void *arg0) {
    extern u8 D_8010CFB0[];
    extern u8 D_8010CFD8[];
    M2C_UNK func_80101E04();

    if (*(s32 *)(work + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFB0);
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFB0 + 0x14);
        (*(u8 **)(work + 0x24))[9] = 1;
        ((void (*)(s32))func_80101E04)(5);
    } else if (*(s32 *)(work + 0x10) == 0x5A) {
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFD8);
        ((void (*)(void *))Sce_actor_spawn)(D_8010CFD8 + 0x14);
    } else if (*(s32 *)(work + 0x10) == 0xDD) {
        work[0xA] |= 0x80;
        ((void (*)(s32))Screen_fade_start)(0xA);
    }
}
#undef work

// Sets up the fixed camera shot for this scene.
M2C_UNK func_80101E04(M2C_UNK index) {
    Area_change_state = -1;
    Area_change_stage_no = 0xD;
    Area_change_pos = 0x700;
    Area_change_pos_y = -0x25C;
    Area_change_pos_z = -0x4AA;
    Area_change_area_no = index;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    *(u8 *)&Area_change_fade_out = 0xFF;
    *(u8 *)&Area_change_fade_in = 0xFF;
}

extern s8 Player_mode;
extern s8 Player_action;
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
extern s8 Player_place_anim;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E74(void) {
    Player_mode = 3;
    Player_action = 1;
    Player_place_x = -0x19F;
    Player_place_y = -0x81;
    Player_place_z = -0xED;
    Player_place_x_fixed = 0xFE610000;
    Player_place_y_fixed = 0xFF7F0000;
    Player_place_z_fixed = 0xFF130000;
    Player_place_rot_x = 0;
    Player_place_heading = 0x400;
    Player_place_rot_z = 0;
    Player_place_anim = 0;
    Player_status_flag |= 0x10;
}

u8 *Actor_alloc(void);
s32 func_80042238(void *);
void Sce_camera_start();
extern s32 D_800BC740;
extern s32 D_800BC744;
extern s32 D_800BC748;
extern s32 D_800BC770;
extern s32 D_800BC774;
extern s32 D_800BC778;

/* Waits for the player, spawns the event object, moves the camera and waits for the message to end. */
void func_80101F14(u8 *actor) {
    u8 state = actor[4];
    u8 *obj;

    switch (state) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(&Player_work) != 0) {
            ((void (*)(s32))Screen_fade_start)(9);
            actor[4]++;
        }
        break;
    case 1:
        if (*(s16 *)&Screen_fade_state == 0) {
            obj = ((u8 *(*)(void))Actor_alloc)();
            if (obj != NULL) {
                obj[0] = 1;
                obj[2] = 0x55;
            }
            ((void (*)(void))func_80101E74)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            *(s32 *)&D_800BC740 = 0xFE610000;
            *(s32 *)&D_800BC744 = 0xFEE90000;
            *(s32 *)&D_800BC748 = 0xFF130000;
            *(s32 *)&D_800BC770 = 0x0C000000;
            *(s32 *)&D_800BC774 = 0x01500000;
            *(s32 *)&D_800BC778 = 0x02000000;
            ((void (*)(s32))Screen_fade_start)(1);
            actor[4]++;
        }
        break;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            actor[4] = state + 1;
        }
        break;
    }
}

extern u8 Scene_work[];
extern void (*Big_actor05_r5_mode_tbl[])(UpdateActor *, u8 *, u8 *);
/* Updates an actor: saves its pose, runs its routine, its face and its animation. */
void Big_actor05_r5_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    Big_actor05_r5_mode_tbl[actor->routine](actor, Scene_work, face);
    func_8010288C((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
}

void Obj_model_set(s32, s32);
void func_8010283C(s32 unused, s8 *entry, s32 index);
void func_80102864(s32 unused, s8 *entry, s32 index);

/* Set the actor's colour and size, clear its face and go to the next routine. */
void Big_actor05_r5_init(u8 *actor, s32 unused, s8 *face) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAC] = 0x10;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(face + 2) = 0;
    func_8010283C((s32)actor, face, 0);
    func_80102864((s32)actor, face, 0);
    actor[9] = 0;
    actor[8]++;
}

typedef struct {
    u8 pad0[4];
    u8 loaded, started;
    u8 pad6[2];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_80102210;
typedef struct { u8 pad0[2]; s16 timer; } Face_80102210;
typedef struct {
    u8 pad0[8];
    u8 routine, state;
    u8 padA[0x9A];
    u8 animFrame;
    u8 padA5[7];
    u8 action, prevAction;
} Actor_80102210;
/* Runs the actor's part of the scene: at set frames of each shot it changes the action and both face scripts. */
void Big_actor05_r5_play(void *arg0, void *arg1, void *arg2) {
#define actor ((Actor_80102210 *)arg0)
#define cutscene ((Cutscene_80102210 *)arg1)
#define face ((Face_80102210 *)arg2)
    void Obj_move_by_heading();
    void func_8010283C();
    void func_80102864();

    switch (actor->state) {
    case 0:
        actor->prevAction = 0xFF;
        if (*(u16 *)&cutscene->loaded == 0x101) {
            actor->state++;
        }
        break;
    case 1:
        Obj_move_by_heading(actor, 0, -0x24, 0);
        if (cutscene->shot == 1 && cutscene->frame == 1) {
            actor->action = 0x11;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 2:
        if (actor->animFrame < 0x37) {
            Obj_move_by_heading(actor, 8, -0x18, 0);
        }
        if (cutscene->shot == 1) {
            if (cutscene->frame == 0x4B) {
                func_8010283C(actor, face, 8);
            } else if (cutscene->frame == 0xAA) {
                func_8010283C(actor, face, 9);
                func_80102864(actor, face, 1);
                actor->action = 0x12;
                face->timer = 0;
                actor->state++;
            }
        }
        break;
    case 3:
        if (cutscene->shot == 3 && cutscene->frame == 0x2D) {
            func_8010283C(actor, face, 2);
            func_80102864(actor, face, 2);
            actor->action = 0x13;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 4:
        if (cutscene->shot == 3) {
            if (cutscene->frame == 0x55) {
                func_80102864(actor, face, 6);
            } else if (cutscene->frame == 0xB4) {
                func_8010283C(actor, face, 10);
                func_80102864(actor, face, 2);
            }
        }
        if (cutscene->shot == 4 && cutscene->frame == 1) {
            func_8010283C(actor, face, 11);
            func_80102864(actor, face, 9);
            actor->action = 0x14;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 5:
        if (actor->animFrame == 0x19) {
            actor->action = 0x14;
            actor->prevAction = 0xFF;
            face->timer = 0x19;
            actor->state++;
        }
        break;
    case 6:
        actor->prevAction = 0xFF;
        face->timer = 0x19;
        if (cutscene->shot == 4 && cutscene->frame == 0x28) {
            func_8010283C(actor, face, 3);
            func_80102864(actor, face, 8);
            actor->state++;
        }
        break;
    case 7:
        if (cutscene->shot == 4 && cutscene->frame == 0x46) {
            func_80102864(actor, face, 3);
        } else if (cutscene->shot == 5 && cutscene->frame == 1) {
            func_8010283C(actor, face, 1);
            func_80102864(actor, face, 4);
            actor->action = 0x15;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 8:
        if (cutscene->shot == 5 && cutscene->frame == 0x14) {
            func_8010283C(actor, face, 12);
        } else if (cutscene->shot == 6 && cutscene->frame == 2) {
            actor->action = 0;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 9:
        if (cutscene->shot == 6 && cutscene->frame == 0xA) {
            actor->action = 2;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 10:
        Obj_move_by_heading(actor, 0x30, 0, 0);
        if (cutscene->scene == 1) {
            func_8010283C(actor, face, 0);
            func_80102864(actor, face, 0);
            actor->action = 0x16;
            actor->state = 0;
            actor->routine++;
        }
        break;
    }
#undef actor
#undef cutscene
#undef face
}

/* Follows the scene script: at each cue changes the actor's action and its two face entries. */
void Big_actor05_r5_mode2(void *arg, void *arg1, void *arg2) {
    u8 *actor = arg;
    u8 *scene = arg1;
    s8 *face = arg2;

    switch (actor[9]) {
    case 0:
        actor[9]++;
        break;
    case 1:
        if (scene[9] == 2 && *(s32 *)(scene + 0x10) == 1) {
            func_8010283C((s32)actor, face, 5);
            func_80102864((s32)actor, face, 5);
            actor[0xAC] = 0x17;
            actor[9]++;
        }
        break;
    case 2:
        if (scene[9] == 3 && *(s32 *)(scene + 0x10) == 0x14) {
            func_80102864((s32)actor, face, 0xB);
            actor[0xAC] = 0x18;
            actor[9]++;
        }
        break;
    case 3:
        if (actor[0xA4] == 0xB) {
            actor[0xAC] = 0x18;
            actor[0xAD] = 0xFF;
            *(s16 *)(face + 2) = 0xB;
            actor[9]++;
        }
        break;
    case 4:
        actor[0xAD] = 0xFF;
        *(s16 *)(face + 2) = 0xB;
        if (scene[9] == 3) {
            if (*(s32 *)(scene + 0x10) == 0x50) {
                func_80102864((s32)actor, face, 5);
            } else if (*(s32 *)(scene + 0x10) == 0x64) {
                func_8010283C((s32)actor, face, 0xD);
                actor[9]++;
            }
        }
        break;
    case 5:
        if (scene[9] == 3 && *(s32 *)(scene + 0x10) == 0xA0) {
            actor[0xAC] = 0x1A;
            *(s16 *)(face + 2) = 0;
            func_8010283C((s32)actor, face, 0xD);
            actor[9]++;
        }
        break;
    case 6:
        if (scene[9] == 4 && *(s32 *)(scene + 0x10) == 1) {
            func_8010283C((s32)actor, face, 7);
            func_80102864((s32)actor, face, 4);
            actor[0xAC] = 0x19;
            actor[9]++;
        }
        break;
    case 7:
        break;
    }
}

extern s32 D_8010D570[];

void func_8010283C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D570[index];
}

extern s32 D_8010D5A8[];

void func_80102864(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8010D5A8[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010288C(u8 *actor, FaceAnim *face) {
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
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x33, 6));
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
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*D_8010D5D8[])(UpdateActor *, u8 *, u8 *);
/* Updates an actor: saves its pose, runs its routine, its face and its animation. */
void Big_actor06_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    D_8010D5D8[((u8 *)actor)[3]](actor, Scene_work, face);
    func_801036E0((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
}

extern void (*D_8010D5E0[])(u8 *, u8 *);

void func_80102AD4(u8 *actor) {
    D_8010D5E0[actor[8]](actor, Scene_work);
}

void func_80103690(s32 unused, s8 *entry, s32 index);
void func_801036B8(s32 unused, s8 *entry, s32 index);

typedef struct {
    u8 pad00[0x186];
    struct { s16 color; s16 pad02[3]; } parts[0x12];
} Actor_80102B14;

/* Sets an actor up: model, neutral colours for all parts, and a cleared face. */
void func_80102B14(u8 *actor, s32 unused, s8 *face) {
    s8 i;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0;
    for (i = 0; i < 0x12; i++) {
        ((Actor_80102B14 *)actor)->parts[i].color = 0x4210;
    }
    *(s16 *)(actor + 0x216) = 0x4210;
    *(s16 *)(actor + 0x21E) = 0xC210;
    actor[0xAC] = 1;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(face + 2) = 0;
    *(s16 *)(face + 0) = 0;
    func_80103690((s32)actor, face, 0);
    func_801036B8((s32)actor, face, 0);
    actor[9] = 0;
    actor[8]++;
}

#include "stage_scene_person_80102c00.h"

/* Plays one person's part in a scene: changes face, action and walk at set times of the scene clock. */
void func_80102C00(void *arg0, void *arg1, void *arg2) {
#define person ((ScenePerson_80102C00 *)arg0)
#define clock ((SceneClock_80102C00 *)arg1)
#define CLOCK_PAGE (((u8 *)arg1)[9])
#define face ((s16 *)arg2)
#define EYES(index) ((void (*)(void *, void *, s32))func_80103690)(person, face, index)
#define MOUTH(index) ((void (*)(void *, void *, s32))func_801036B8)(person, face, index)
    void Obj_move_by_heading(NpcActor *, s16, s16, s16);
    switch (person->step) {
    case 0:
        person->shownAction = 0xFF;
        if (clock->cue == 0x101) {
            person->step++;
        }
        break;
    case 1:
        person->shownAction = 0xFF;
        if (CLOCK_PAGE == 1) {
            switch (clock->timer) {
            case 1:
                EYES(4);
                break;
            case 10:
                MOUTH(7);
                break;
            case 40:
                MOUTH(0);
                break;
            case 50:
                MOUTH(7);
                person->step++;
                break;
            }
        }
        break;
    case 2:
        if (CLOCK_PAGE == 1) {
            switch (clock->timer) {
            case 110:
                MOUTH(0);
                break;
            case 120:
                EYES(1);
                MOUTH(2);
                break;
            case 150:
                person->action = 2;
                face[1] = 0;
                person->step++;
                break;
            }
        }
        break;
    case 3:
        if (person->animState == -1) {
            person->speedX = 0;
            person->speedZ = 0;
            person->action = 3;
            face[1] = 0;
            person->step++;
        }
        break;
    case 4:
        if (person->frame == 4) {
            EYES(0);
            MOUTH(7);
            person->action = 3;
            person->shownAction = 0xFF;
            face[1] = 4;
            person->step++;
        }
        break;
    case 5:
        person->shownAction = 0xFF;
        face[1] = 4;
        if (CLOCK_PAGE == 1) {
            if (clock->timer == 175) {
                MOUTH(0);
            }
        } else if (CLOCK_PAGE == 3) {
            if (clock->timer == 1) {
                MOUTH(0);
            } else if (clock->timer == 10) {
                EYES(5);
                person->step++;
            }
        }
        break;
    case 6:
        if (person->frame == 5) {
            person->speedX = 0x56;
            person->speedZ = -0x6B;
        } else if (person->frame == 0x14) {
            person->speedX = 0;
            person->speedZ = 0;
        } else if (person->frame == 0x34) {
            person->speedX = 0;
            person->speedZ = -0x80;
        } else if (person->animState == -1) {
            person->x147 = person->x143 = -1;
            person->flags &= 0xFD;
            person->step++;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(person, person->speedX, 0, person->speedZ);
        break;
    case 7:
        if (clock->finished == 1) {
            person->flags |= 2;
            person->action = 5;
            face[1] = 0;
            EYES(2);
            MOUTH(3);
            person->step = 0;
            person->routine++;
        }
        break;
    }
#undef person
#undef clock
#undef CLOCK_PAGE
#undef face
#undef EYES
#undef MOUTH
}

typedef struct {
    u8 pad0[8];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_80102F88;
typedef struct { s16 count, timer; } Face_80102F88;
typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 state;
    u8 padA[2];
    u8 part;
    u8 padD[0xB];
    s16 z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x7C];
    u8 animFrame;
    u8 padA5[2];
    s8 animEnd;
    u8 padA8[4];
    u8 action, prevAction;
} Actor_80102F88;
/* Runs the actor's part of the scene: at set frames of each shot it changes the action and both face scripts. */
void func_80102F88(void *arg0, void *arg1, void *arg2) {
#define actor ((Actor_80102F88 *)arg0)
#define cutscene ((Cutscene_80102F88 *)arg1)
#define face ((Face_80102F88 *)arg2)
    void Obj_move_by_heading();
    void func_80103690();
    void func_801036B8();

    switch (actor->state) {
    case 0:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 1 && cutscene->frame == 1) {
            actor->state++;
        }
        break;
    case 1:
        if (actor->animFrame >= 0x11 && actor->animEnd != -1) {
            actor->z--;
            actor->fixedZ = actor->z << 16;
        }
        if (cutscene->shot == 1) {
            switch (cutscene->frame) {
            case 5:
                func_801036B8(actor, face, 8);
                break;
            case 0x28:
                func_801036B8(actor, face, 6);
                break;
            case 0x32:
                func_80103690(actor, face, 6);
                func_801036B8(actor, face, 9);
                break;
            case 0x82:
                func_80103690(actor, face, 3);
                func_801036B8(actor, face, 4);
                actor->action = 6;
                face->timer = 9;
                face->count = 0;
                actor->state++;
                break;
            }
        }
        break;
    case 2:
        if (face->count < 0x26) {
            Obj_move_by_heading(actor, 0x21, 0, 0);
            face->count++;
        } else {
            actor->action = 7;
            face->timer = 0;
            face->count = 0;
            actor->state++;
        }
        break;
    case 3:
        if (cutscene->shot == 1 && cutscene->frame == 0xD7) {
            actor->action = 8;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 4:
        if (cutscene->shot == 1 && cutscene->frame == 0x19A) {
            actor->action = 9;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 5:
        if (actor->animFrame == 0xA) {
            func_80103690(actor, face, 7);
            actor->action = 9;
            actor->prevAction = 0xFF;
            face->timer = 0xA;
            actor->state++;
        }
        break;
    case 6:
        actor->prevAction = 0xFF;
        face->timer = 0xA;
        if (cutscene->shot == 1 && cutscene->frame == 0x1C7) {
            func_80103690(actor, face, 7);
            actor->state++;
        }
        break;
    case 7:
        if (cutscene->shot == 1 && (cutscene->frame == 0x203 || cutscene->frame == 0x230)) {
            func_80103690(actor, face, 7);
        }
        if (cutscene->shot == 2 && cutscene->frame == 1) {
            func_80103690(actor, face, 2);
            func_801036B8(actor, face, 3);
            actor->action = 0xA;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 8:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 3 && cutscene->frame == 0x64) {
            func_80103690(actor, face, 8);
            actor->state++;
        }
        break;
    case 9:
        if (cutscene->frame == 0x78) {
            func_801036B8(actor, face, 0xA);
        }
        if (actor->animFrame == 0x23) {
            actor->action = 0xA;
            actor->prevAction = 0xFF;
            face->timer = 0x23;
            actor->state++;
        }
        break;
    case 10:
        actor->prevAction = 0xFF;
        face->timer = 0x23;
        if (cutscene->shot == 3) {
            switch (cutscene->frame) {
            case 0x9B:
                func_801036B8(actor, face, 3);
                break;
            case 0xA5:
                func_80103690(actor, face, 8);
                break;
            case 0xAF:
                actor->state++;
                break;
            }
        }
        break;
    case 11:
        switch (cutscene->frame) {
        case 0xB4:
            func_801036B8(actor, face, 0xA);
            break;
        case 0xFF:
            func_801036B8(actor, face, 0xA);
            break;
        case 0x145:
            func_80103690(actor, face, 8);
            break;
        case 0x140:
            func_801036B8(actor, face, 0xA);
            break;
        case 0xF5:
        case 0x12C:
        case 0x159:
            func_801036B8(actor, face, 3);
            break;
        }
        break;
    }
#undef actor
#undef cutscene
#undef face
}

typedef struct {
    u8 flags;
    u8 pad1[8 - 1];
    u8 routine;
    u8 pad9[0x78 - 9];
    s32 x78;
    u8 pad7C[0xA7 - 0x7C];
    s8 animState;
    u8 padA8[0xAC - 0xA8];
    u8 action, prevAction;
    u8 padAE[0x158 - 0xAE];
    s32 color0;
    s32 color1;
} Actor_80103474;
typedef struct { s16 frame, x2; } Face_80103474;
typedef struct { u8 pad0[0x10]; s32 time; } Scene_80103474;
#define SET_80103474(index) ((void (*)(void *, void *, s32))func_80103690)(actor, face, index)
#define ALT_80103474(index) ((void (*)(void *, void *, s32))func_801036B8)(actor, face, index)

/* Plays one character's part in a scene: sets it up, starts its actions, and
   changes its face at fixed times. */
void func_80103474(Actor_80103474 *actor, Scene_80103474 *scene, Face_80103474 *face) {
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        actor->color0 = 0x2000200;
        actor->color1 = 0x200;
        ((u16 *)&actor->color1)[1] = 0x4210;
        actor->action = 1;
        actor->x78 = 0;
        face->x2 = 0;
        actor->prevAction = 0xFF;
        SET_80103474(9);
        ALT_80103474(0xB);
        actor->routine++;
        break;
    case 1:
        if (actor->animState == -1) {
            actor->routine++;
        }
        break;
    case 2:
        actor->action = 2;
        face->x2 = 0;
        actor->routine++;
        break;
    }
    switch (scene->time) {
    case 0x14:
        ALT_80103474(0xE);
        break;
    case 0x23:
        ALT_80103474(0xB);
        break;
    case 0x32:
        ALT_80103474(0xE);
        break;
    case 0x4B:
        ALT_80103474(0xB);
        break;
    case 0x4D:
        SET_80103474(0xB);
        break;
    case 0x78:
        SET_80103474(0xC);
        ALT_80103474(0xF);
        break;
    case 0x82:
        ALT_80103474(0xD);
        break;
    }
}
#undef SET_80103474
#undef ALT_80103474

extern s32 D_8010D714[];

void func_80103690(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D714[index];
}

extern s32 D_8010D748[];

void func_801036B8(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8010D748[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801036E0(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3F) {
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
    if (next != 0x3F) {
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

void func_8010390C(UpdateActor *actor, u8 *arg1, void *arg2);
void func_80103CB8();

/* Saves last frame's position and action, runs the face script, then updates the animation. */
void Big_actor0E_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    func_8010390C(actor, Scene_work, (u8 *)actor + 0x4E0);
    func_80103CB8(actor, (u8 *)actor + 0x4E0);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

#include "stage_effect_vec.h"
typedef struct {
    u8 pad0[8];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_8010390C;
typedef struct { u8 pad0[2]; s16 timer; } Face_8010390C;
/* Runs the actor's part of the scene: starts, walks, turns and changes face at set frames of each shot. */
void func_8010390C(UpdateActor *actor, u8 *arg1, void *arg2) {
#define cutscene ((Cutscene_8010390C *)arg1)
#define face ((Face_8010390C *)arg2)
    void Obj_move_by_heading();
    void Vec_offset_by_heading();
    void Vec_fixed_to_short();
    void func_80103C90();
    EffectVecL step;
    EffectVecS whole;

    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        func_80103C90(actor, face, 0);
        actor->routine++;
        break;
    case 1:
        Obj_move_by_heading(actor, 0x2E, 0, 0);
        if (cutscene->frame > 0xC) {
            actor->rot.y -= 0x16;
        }
        if (cutscene->frame == 0x20) {
            actor->action = 2;
            actor->routine++;
        }
        break;
    case 2:
        if (*((u8 *)actor + 0xA4) < 0x11) {
            Vec_offset_by_heading(&step, actor->rot.y - 0x1B8, 0x2E, 0, 0);
            Vec_fixed_to_short(&step, &whole);
            actor->pos.x += whole.x;
            actor->pos.z += whole.z;
            actor->fixed.x += step.x;
            actor->fixed.z += step.z;
        }
        if (cutscene->shot == 4) {
            if (cutscene->frame == 0x69) {
                func_80103C90(actor, face, 1);
            } else if (cutscene->frame == 0xB4) {
                actor->action = 3;
                actor->routine++;
            }
        }
        break;
    case 3:
        if (*((u8 *)actor + 0xA4) == 0x19) {
            func_80103C90(actor, face, 2);
        } else if (*((u8 *)actor + 0xA4) == 0x1A) {
            func_80103C90(actor, face, 3);
        }
        if (*(u16 *)&cutscene->scene == 1) {
            actor->routine++;
        }
        break;
    case 4:
        if (cutscene->shot == 1) {
            switch (cutscene->frame) {
            case 0x78:
            case 0xB4:
            case 0x10E:
                func_80103C90(actor, face, 4);
                break;
            case 0x118:
                actor->routine++;
                break;
            }
        }
        break;
    case 5:
        if (cutscene->shot == 2 && cutscene->frame == 1) {
            actor->action = 6;
            face->timer = 0;
            actor->routine++;
        }
        break;
    case 6:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 2) {
            if (cutscene->frame == 0x23 || cutscene->frame == 0x46) {
                func_80103C90(actor, face, 4);
            } else if (cutscene->frame == 0x96) {
                actor->routine++;
            }
        }
        break;
    case 7:
        if (cutscene->shot == 2 && cutscene->frame == 0xE6) {
            actor->action = 4;
            face->timer = 0;
            func_80103C90(actor, face, 5);
            actor->routine++;
        }
        break;
    case 8:
        if (*(s8 *)((u8 *)actor + 0xA7) == -1) {
            actor->routine++;
        }
        break;
    case 9:
        func_80103C90(actor, face, 5);
        actor->routine++;
        break;
    case 10:
        break;
    }
#undef cutscene
#undef face
}

extern s32 D_8010D7B8[];

void func_80103C90(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D7B8[index];
}

typedef struct {
    u8 pad0[4];
    s8 *script;
    u8 pad8[4];
    u8 frame;
    s8 shown;
    s8 index;
} FaceScript80103CB8;

/* Steps the face script and reloads the picture when the frame changes. */
void func_80103CB8(u8 *actor, FaceScript80103CB8 *face) {
    s32 next;

    next = face->script[face->index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->index = 0;
        } else {
            face->index++;
        }
    }
    face->frame = face->script[face->index];
    if ((s8)face->frame != face->shown) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0xC000B, Uv_cell_offset((s8)face->frame, 0x1F, 0x21, 8));
    }
    face->shown = face->frame;
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8010DBCC[])();

void Shot12_main(u8 *actor) {
    D_8010DBCC[actor[3]](actor, actor + 0xcc);
}

#include "stage_effect_vec.h"
extern ActorFixed D_801000F0;
extern void (*D_8010DBE0[])(void *, s32);
extern void RotMatrixYXZ(void *, void *);
extern void ScaleMatrix(void *, s32 *);

// Keep the previous pose, run the state handler and rebuild the matrix.
void func_80103DB0(u8 *actor, s32 arg1) {
    ActorFixed scale = D_801000F0;

    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x5C) = *(EffectVecS *) (actor + 0x54);
    D_8010DBE0[actor[8]](actor, arg1);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *) &scale);
    *(EffectVecS *) (actor + 0xAC) = *(EffectVecS *) (actor + 0x14);
    func_80051B68((UpdateActor *) actor, 1, -1, 0);
}

/* Sets up the pair of attached parts, or the single one in area 13. */
void func_80103EDC(u8 *work, u8 *record) {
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

/* Bobs in place, then rises and turns as the scene timer advances. */
void func_80103FF4(u8 *work, u16 *bob) {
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

extern void (*D_8010DBE8[])(void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void func_8010494C(void *, void *);

/* Saves the pose, runs the routine and builds the scaled rotation matrix. */
void func_80104184(UpdateActor *actor) {
    ActorFixed scale = D_801000F0;
    u8 *work;
    u8 *matrix;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0xCC;
    D_8010DBE8[actor->routine](actor, work);
    matrix = (u8 *)actor + 0x8C;
    RotMatrixYXZ((u8 *)actor + 0x54, matrix);
    ScaleMatrix(matrix, (s32 *)&scale);
    *(ActorVector *)((u8 *)actor + 0xAC) = actor->pos;
    func_80051B68(actor, 1, -1, 0);
    func_8010494C(actor, work);
    *(s32 *)((u8 *)actor + 0xBC) = 0;
    *(s32 *)((u8 *)actor + 0xC4) = 0;
}

#include "stage_w4_spawn_fx.h"
void *func_80108468();
void func_80104800(u8 *, u8 *);
extern u8 D_8010D7D0[];
extern u8 D_8010DA34[];

/* Sets up the actor's work area and spawns its two helpers. */
void func_801042D0(u8 *actor, u8 *work) {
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
        *(u8 **)(work + 0x2C) = D_8010D7D0;
    } else {
        *(u8 **)(work + 0x2C) = D_8010DA34;
    }
    func_80104800(actor, work);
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
    *(s32 *)(work + 0x28) = func_80108468(actor, 2, actor + 0x14);
    actor[9] = 0;
    actor[8]++;
}

extern u8 Player_pos_fixed[];
extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
extern u16 Game_stage_vars;
void Swing_Camera2();
void Obj_move_by_heading(NpcActor *, s16, s16, s16);
void Vec_fixed_to_short();
s32 Vec_distance_xz();
extern s16 D_8010DC00[];

typedef struct { s16 x, y, z, pad; } Vec16_80104444;
typedef struct { s32 x, y, z, pad; } Vec32_80104444;

typedef struct {
    s16 jump, x, z, angle;
    u16 time;
    s16 next;
} Step_80104444;

typedef struct {
    Vec32_80104444 fixed;
    Vec16_80104444 prevPos;
    Vec32_80104444 prevFixed;
} Place_80104444;

typedef struct {
    u8 pad0[0xC];
    u8 flags;
} Owner_80104444;

typedef struct {
    u8 pad0[4];
    s16 timer;
    s16 nextX, nextZ, nextAngle, link;
    u8 padE[2];
    s32 speedX, speedZ, accelX, accelZ;
    s32 angle, turn;
    Owner_80104444 *owner;
    Step_80104444 *step;
} Move_80104444;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_80104444 pos;
    Vec32_80104444 fixed;
    Vec16_80104444 prevPos;
    Vec32_80104444 prevFixed;
    s16 forward, up, side, pad4A;
    u8 pad4C[8];
    Vec16_80104444 rot;
    u8 pad5C[0xBC - 0x5C];
    s32 hitA;
    u8 padC0[4];
    s32 hitB;
} Actor_80104444;

#define actor ((Actor_80104444 *)arg0)
#define move ((Move_80104444 *)arg1)
#define place ((Place_80104444 *)&Player_pos_fixed)
/* Drives along a list of steps. A step with a jump moves the actor and the
   player together by the same distance. Hits on either side shake the camera
   and take life from the player's side; at half life the owner is told. */
void func_80104444(void *arg0, void *arg1) {
    extern Step_80104444 D_8010DB90[];
    s32 damageA = 0;
    s32 damageB = 0;
    s32 dx;
    s32 dz;
    s16 link;
    Vec32_80104444 *fixed;
    Vec32_80104444 *prevFixed;

    if (--move->timer <= 0) {
        if (move->timer == 0) {
            move->speedX = move->nextX << 16;
            move->speedZ = move->nextZ << 16;
            move->angle = move->nextAngle << 16;
            link = move->link;
            if (link < 0) {
                if (link != -1) {
                    move->step = &D_8010DB90[link & 0x7F];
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
        ((void (*)(void *, void *))func_80104800)(actor, move);
    }
    move->speedX += move->accelX;
    actor->forward = move->speedX >> 16;
    move->speedZ += move->accelZ;
    actor->side = move->speedZ >> 16;
    move->angle += move->turn;
    actor->rot.y = move->angle >> 16;
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward, 0, actor->side);
    if (actor->routine == 0 && ((u32 (*)(void *, void *))Vec_distance_xz)(&actor->pos, (void *)&D_8010DC00) < 0x40) {
        move->step = D_8010DB90;
        if (move->step->jump != 0) {
            move->timer = D_8010DB90[0].time;
        } else {
            ((void (*)(void *, void *))func_80104800)(actor, move);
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
void func_80104800(u8 *actor, u8 *move) {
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
void func_8010494C(void *actor, void *part) {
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

#include "stage_w5_vec.h"
extern void (*D_8010DBF0[])(u8 *, u16 *);

/* Bobs the actor on a sine wave, rebuilds its matrix and draws it. */
void func_80104A48(u8 *actor, u16 *bob) {
    ActorFixed scale = D_801000F0;

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    D_8010DBF0[actor[8]](actor, bob);
    *(u16 *)(actor + 0x16) = bob[1] + ((Sin64_tbl[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
    func_80051B68((UpdateActor *)actor, 1, -1, 0);
}

extern s8 Game_stage_no;
void Obj_model_set_extra(u8 *, s32);
extern u8 D_8010DC08[];

/* Sets up the actor and its float height, choosing the palette by area. */
void func_80104BE0(u8 *actor, u16 *bob) {
    actor[0] |= 6;
    if (Game_stage_no == 0xD) {
        Obj_model_set_extra(actor, 0);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(u8 **)(actor + 0x10) = D_8010DC08;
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

RODATA_FILE(01);
RODATA_WORDS(D_801000F0, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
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
void func_80104C9C(Actor_8011285C *actor) {
    extern s32 D_8010DC14[];
    extern s32 D_8010DC28[];
    extern Exit_8011285C *D_8010DC60[];
    extern s32 D_8010DC74[];
#define REQUEST ((Request_8011285C *)&Area_change_pos)
    Player_8011285C *player = (Player_8011285C *)&Player_work;
    s32 message = D_8010DC14[actor->kind];
    s32 doneFlag = D_8010DC28[actor->kind];
    s32 testFlag = D_8010DC74[actor->kind];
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
            exit = D_8010DC60[actor->kind];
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

typedef struct { s16 x, y, z, pad; } SaveVec16;
typedef struct { s32 x, y, z, pad; } SaveVec32;
extern void (*D_8010DBF8[])(u8 *, s32);

/* Saves the previous transform, runs the state and rebuilds the matrix. */
void func_80104F40(u8 *actor, s32 arg1) {
    ActorFixed scale = D_801000F0;

    *(SaveVec16 *)(actor + 0x2C) = *(SaveVec16 *)(actor + 0x14);
    *(SaveVec32 *)(actor + 0x34) = *(SaveVec32 *)(actor + 0x1C);
    *(SaveVec16 *)(actor + 0x5C) = *(SaveVec16 *)(actor + 0x54);
    D_8010DBF8[actor[8]](actor, arg1);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(SaveVec16 *)(actor + 0xAC) = *(SaveVec16 *)(actor + 0x14);
}

/* Bobs the actor up and down, or holds it, and updates its fixed position. */
void func_80105058(u8 *actor, u16 *bob) {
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

#include "stage_orbit_1050e8.h"
extern Scale1050E8 D_80100118;
extern s32 rcos(s32);
extern s32 rsin(s32);

/* Circles the actor around the point where it started. */
void Shot14_main(u8 *actor) {
    Scale1050E8 scale = D_80100118;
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

void Shot25_main(EVE_WORK *evp) {
}

void Npc_main(u8 *work) {
    Npc_mode_tbl[work[0x8]](work);
}

extern u8 D_8010E1D8[];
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
    actor->table = D_8010E1D8;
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

extern ActorParams D_8010DC88[];
s32 func_80107D34(struct ACTOR_WORK *, s16, s32);
void func_80107B8C(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_8010DC88[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107D34((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80107B8C(actor);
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
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();

void Npc_free(void) {
    ((void (*)())Actor_free)();
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act0(u8 *work) {
    D_8010E214[work[0xa]](work);
}

extern u8 D_8010E224[][16];

s32 func_80107C94(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801057E0(StageNpc *npc) {
    u8 *waits = D_8010E224[npc->param0 & 3];

    npc->action = func_80107C94(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80107BF4(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80105850(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80107BF4(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801058C4(void *arg0) {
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

void func_8010592C(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act1(u8 *work) {
    D_8010E264[work[0xa]](work);
}

s32 func_80107CE4(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80105984(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80107CE4(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010E290[], D_8010E2D0[], D_8010E2F0[];
s32 func_80107CA4(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_801059DC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E2D0;
    u8 *choices = D_8010E290 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80107CA4(actor->kind);
        actor->speed = func_80107CE4(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80107C94(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80107CA4(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010E2F0;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_80105B40(NpcActor *actor) {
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
    } else if (func_80107D34((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80107C94(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

void func_80105C24(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_80105C4C(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = 1;
        w->x35C = 1 - w->x35C;
        w->x35E = w->x366 - w->x35E;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

s16 Angle_turn_step(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80105CC8(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80107C94(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80105D44(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80107BF4(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105DA8(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107CA4(temp_a0_2);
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

void func_80105E90(WORK *w) {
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
void func_80105F4C(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80107D34(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107CA4(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80105FF0(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80107CA4(npc->kind);
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act2(u8 *work) {
    D_8010E300[work[0xa]](work);
}

void func_80106070(WORK *w) {
    w->x35C = 0;
    w->x35E = 0;
    w->x362 = 0;
    w->x46 = 0;
    w->x48 = 0;
    w->x366 = w->xE * 8;
    w->x360 = w->x366;
    w->xA++;
}

extern u8 D_8010E31C[], D_8010E32C[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010E32C holds sixteen delays for each. */
void func_801060A4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E32C;

    switch (D_8010E31C[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80107CE4(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80107CE4(actor, 1);
            actor->action = func_80107CA4(actor->kind);
        }
        delays = D_8010E32C;
        break;
    case 1:
        actor->action = func_80107C94(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80107CA4(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80106210(NpcActor *actor) {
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
    } else if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80107C94(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_801063E4(u8 *work) {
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
        if ((u8)func_80107D34((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_80107C94(work[2]);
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

void func_80106514(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_8010653C(WORK *w) {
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
void func_801065E4(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80107D34(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107CA4(M2C_FIELD(arg0, u8 *, 2));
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
    D_8010E35C[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801066AC(StageNpc *npc) {
    npc->speedX = func_80107CE4(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010E378[], D_8010E388[], D_8010E398[], D_8010E3A8[], D_8010E3B8[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80106708(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010E388;
        runChances = D_8010E3A8;
        delays = D_8010E3B8;
    } else {
        choices = D_8010E378;
        runChances = D_8010E398;
        delays = D_8010E3B8;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80107CE4(actor, 2);
        } else {
            actor->action = func_80107CA4(actor->kind);
            actor->speed = func_80107CE4(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80107C94(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80107CE4(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80107CA4(actor->kind);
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
void func_80106930(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

void func_80106AD0(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106AF8(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80107D34(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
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

void func_80106BA0(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = w->x366;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Prepares a half turn, after which step 1 follows. */
void func_80106C04(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80107CA4(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void Npc_act4(u8 *work) {
    D_8010E3C8[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80106C90(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80106D7C(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80107BF4(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80107C94(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106E50(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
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
u8 func_80106EF4(NpcActor *arg) {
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

u8 func_80106EF4(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80106F78(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106EF4(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act5(u8 *work) {
    D_8010E3D8[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80107078(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80107164(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80107BF4(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80107C94(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80107238(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106EF4(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act6(u8 *work) {
    D_8010E3E4[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80107338(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80107C94(actor->kind);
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
void func_8010748C(StageNpc *npc) {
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
void func_801074DC(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80107C94(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void Npc_act7(u8 *work) {
    D_8010E3FC[work[0x34b]](work);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010757C(NpcActor *actor) {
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
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

void func_801076DC(ACTOR_WORK *work) {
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
void func_80107764(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

/* In main mode 3, restarts the message task and steps the counter back. */
void func_8010781C(void *arg) {
    u8 *work = arg;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        work[0x34B]--;
    }
}

void func_80107874(ACTOR_WORK *work) {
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
    D_8010E410[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_80107984(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

void func_80107A6C(ACTOR_WORK *work) {
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &Player_work.x14, work->x56, work->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        work->xAC = 9;
        work->x348 &= ~4;
        work->x34B++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107AEC(void *arg0) {
    s16 temp_s1;

    temp_s1 = Angle_turn_step(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern s32 Player_examine_obj;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_80107B8C(UpdateActor *actor) {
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
s32 func_80107BF4(u8 kind) {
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

s32 func_80107C94(u8 a) {
    return a == 0x11;
}

/* Return 0 for kinds 0x39, 0x4C and 0x4D, and 1 for every other kind. */
s32 func_80107CA4(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_8010E168[];
/* Pick a height or size value for this actor kind. */
s32 func_80107CE4(void *arg, s32 mode) {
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
    return D_8010E168[actor->kind];
}

s32 func_80107D34(ACTOR_WORK *work, s16 arg1, s32 range) {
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

void func_80107EF8(UpdateActor *, UpdateState *);
void func_80108040(UpdateActor *, UpdateState *);

/* Saves the actor's pose, runs its set-up or main routine, then moves it and
 * advances its animation. */
void func_80107DDC(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        func_80107EF8(actor, &actor->state);
    } else {
        func_80108040(actor, &actor->state);
    }
    func_80051B68(actor, 1, -1, 0);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

/* Sets up the actor and loads its update tables for the variant it was spawned as. */
void func_80107EF8(UpdateActor *actor, UpdateState *state) {
    extern s32 D_8010E41C[];
    extern s32 D_8010E428[];
    extern s32 D_8010E43C[];
    extern s32 D_8010E468[];
    extern s32 D_8010E47C[];
#define self ((u8 *)actor)
    s16 ground;

    actor->flags |= 2;
    if (*(s8 *)(self + 0xC) == 0) {
        Obj_model_set((s32)actor, (s32)(self + 3));
    } else {
        Obj_model_set_extra((u8 *)actor, (s32)(self + 3));
    }
    *(s32 *)(self + 0x158) = 0x02000200;
    *(s32 *)(self + 0x15C) = 0x200;
    *(u16 *)(self + 0x15E) = 0x4210;
    *(s32 *)(self + 0x78) = 0;
    ground = func_80048E6C((u8 *)actor);
    actor->pos.y = ground;
    actor->fixed.y = ground << 16;
    *(s32 **)(self + 0x10) = D_8010E41C;
    *(s16 *)(self + 0x6E) = 0;
    *(s16 *)(self + 0xB0) = 0;
    *(s16 *)(self + 0xB2) = 0;
    actor->action = 0;
    actor->prevAction = 0xFF;
    ((s32 *)state)[0] = D_8010E428[*(s8 *)(self + 0xD)];
    ((s32 *)state)[1] = D_8010E43C[*(s8 *)(self + 0xD)];
    ((s32 *)state)[2] = D_8010E47C[*(s8 *)(self + 0xD)];
    ((s32 *)state)[3] = 1;
    ((s32 *)state)[4] = D_8010E468[*(s8 *)(self + 0xD)];
    actor->step = 0;
    actor->routine += 1;
#undef self
}

RODATA_WORDS(D_80100118, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
typedef struct {
    u16 posX, posY, posZ, angle;
    u8 stage, area, entry;
} Exit_80108040;

typedef struct {
    s32 message, doneFlag, testFlag, done;
    Exit_80108040 *exit;
} Talk_80108040;

typedef struct {
    u8 state;
    u8 pad1[0x14 - 1];
    ActorVector pos;
    u8 pad1C[0xBD - 0x1C];
    u8 flags;
    u8 padBE[0x184 - 0xBE];
    void *target;
} Player_80108040;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[4];
    s8 kind;
    u8 padF[5];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x180 - 0xAD];
    ActorVector head;
} Actor_80108040;

typedef struct {
    s16 posX, posY, posZ;
    u8 pad6[4];
    s16 angle;
    s8 stage, mode, area, entry, effect;
    u8 sound;
} Request_80108040;

/* Runs a conversation with a person: when the player talks to them they turn
   to face the player, the camera closes in on the head, the message runs, and
   the answer sets a flag and may leave through an exit. */
void func_80108040(UpdateActor *arg0, UpdateState *arg1) {
#define actor ((Actor_80108040 *)arg0)
#define talk ((Talk_80108040 *)arg1)
#define REQUEST ((Request_80108040 *)&Area_change_pos)
#define NONE 0x7FFFFFFF
#define TURN Vec_turn_step(&actor->pos, &player->pos, actor->angle, 0x800)
    Player_80108040 *player = (Player_80108040 *)&Player_work;
    s16 turn;
    ActorFixed spot;

    switch (actor->step) {
    case 0:
        if (player->target == actor) {
            actor->turnRate = (TURN < 0 ? -TURN : TURN) >> 3;
            player->target = 0;
            player->state &= 0xFD;
            player->flags |= 0x80;
            spot.x = actor->head.x;
            spot.y = actor->head.y - 0x20;
            spot.z = actor->head.z;
            Camera_shot_start(&spot, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800,
                          Camera_pitch);
            actor->step++;
        }
        break;
    case 1:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            if (talk->message != NONE) {
                MojiTaskExec2(0, talk->message);
                actor->action = 8;
            }
            actor->step++;
        }
        break;
    case 2:
        if (talk->message != NONE) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                switch (actor->kind) {
                case 0:
                    Camera_shot_end();
                    actor->step = 4;
                    break;
                case 1:
                    Screen_fade_start(0xA);
                    actor->step = 3;
                    break;
                case 2:
                    if (talk->testFlag != NONE) {
                        if (Sce_flag_test(talk->testFlag) != 0) {
                            Screen_fade_start(0xA);
                            actor->step = 3;
                        } else {
                            talk->done = 0;
                            Camera_shot_end();
                            actor->step = 4;
                        }
                    } else {
                        Camera_shot_end();
                        actor->step = 4;
                    }
                    break;
                }
            }
        } else {
            switch (actor->kind) {
            case 0:
                Camera_shot_end();
                actor->step = 4;
                break;
            case 1:
                Screen_fade_start(0xA);
                actor->step = 3;
                break;
            case 2:
                if (talk->testFlag != NONE) {
                    if (Sce_flag_test(talk->testFlag) != 0) {
                        Screen_fade_start(0xA);
                        actor->step = 3;
                    } else {
                        talk->done = 0;
                        Camera_shot_end();
                        actor->step = 4;
                    }
                } else {
                    Camera_shot_end();
                    actor->step = 4;
                }
                break;
            }
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            Camera_shot_end();
            actor->step++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            player->flags &= 0x7F;
            player->state |= 2;
            actor->step++;
        }
        break;
    case 5:
        if (talk->doneFlag != NONE) {
            if (talk->testFlag != NONE) {
                if (Sce_flag_test(talk->testFlag) != 0) {
                    Sce_flag_on(talk->doneFlag);
                }
            } else {
                Sce_flag_on(talk->doneFlag);
            }
        }
        if (talk->done == 1) {
            if ((s32)talk->exit != NONE) {
                REQUEST->stage = talk->exit->stage;
                REQUEST->area = talk->exit->area;
                REQUEST->entry = talk->exit->entry;
                REQUEST->posX = talk->exit->posX;
                REQUEST->posY = talk->exit->posY;
                REQUEST->posZ = talk->exit->posZ;
                REQUEST->angle = talk->exit->angle;
                REQUEST->mode = 0;
                REQUEST->sound = 0xFF;
                REQUEST->effect = 2;
            }
            Actor_free((s32)actor);
        } else {
            talk->done = 1;
            actor->step = 0;
        }
        break;
    }
}
#undef actor
#undef talk
#undef REQUEST
#undef NONE
#undef TURN

#include "stage_trail_work.h"

/* Start a trail effect with the given number of rows, or return NULL. */
void *func_80108468(arg, count, data)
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
u8 *func_801085AC(u8 *owner, u8 style, s32 data) {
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
void func_80108758(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8010E490[])();

void Actor12_main(u8 *actor) {
    D_8010E490[actor[3]](actor, actor + 0x88);
}

extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
void func_80108D10(u8 *arg0, s32 arg1, s32 arg2);

/* Draw one to three smoke columns, more as health falls, growing each. */
void func_801087A0(void *unused, u8 *smoke) {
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
            func_80108D10(smoke, i, j);
        }
        level = smoke + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

void func_80108D10();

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
void func_801088C8(void *arg, void *arg1) {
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
                ((void (*)(void *, s32, s32))func_80108D10)(jets, i, j);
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
void func_80108A8C(void *arg, u8 *arg1) {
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
                ((void (*)(void *, s32, s32))func_80108D10)(arg1, i, j);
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
void func_80108C48(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_80108D10(trail, i, j);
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
extern s32 (*D_8010E4A0[])();
extern s32 (*D_8010E4B4[])();

void func_80108D10(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_8010E4A0[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_8010E4B4[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

extern int rand(void);

typedef struct { u16 x, y, z; } Point_80108C88;
typedef struct {
    Point_80108C88 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108C88;

/* Starts a spark at a random offset from its origin, then lets it rise and
   drift away until its life runs out. */
void func_80108DBC(s32 unused, Spark_80108C88 *spark) {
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
void func_80108EC4(s32 unused, void *arg) {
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
void func_80108FEC(s32 unused, Spark_80108EB8 *spark) {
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
void func_80109114(s32 unused, Spark_80108EB8 *spark) {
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

void func_80109204(void *arg0, void *arg1) {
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
void func_80109324(u8 *actor, s32 colour) {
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

extern u8 D_8010E4C0[];
s32 *Sprite_queue_alloc();
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_801093C8(u8 *part, s32 color) {
    s32 u = D_8010E4C0[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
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
void func_80109498(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8010E4C0[*(s16 *)(record + 6) >> 2];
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

extern void func_8010964C(UpdateActor *, void *);
extern void func_80109714(UpdateActor *, void *);

/* Saves the previous transform, then initializes or updates the actor. */
void Actor1D_r1_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        func_8010964C(actor, &actor->state);
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        func_80109714(actor, &actor->state);
        Obj_anim_step(actor);
    }
}

/* Sets up the actor's model flags and builds its collision box from the size bytes. */
void func_8010964C(UpdateActor *self, void *box) {
    u8 *actor = (u8 *)self;
    s16 *out = box;

    actor[0] |= 2;
    Obj_model_set_extra(actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    out[0] = *(s8 *)(actor + 0xC) * 10;
    out[1] = *(s8 *)(actor + 0xD) * 10;
    out[2] = *(s8 *)(actor + 0xE) * 10;
    out[3] = *(s8 *)(actor + 0xF);
    out[4] = 0;
    out[5] = *(u16 *)(actor + 0x16);
}

/* Moves the actor along its turning path and bobs its height. */
void func_80109714(UpdateActor *self, void *path) {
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

// Per-frame update: saves the old position, initialises on the first frame and animates.
void Actor46_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

/* Sets up the actor: stops it, puts it at its start height on the ground and starts its animation. */
void Actor55_init(u8 *actor) {
    s32 height;

    actor[0] |= 2;
    ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    *(s16 *)(actor + 0x14) = -0x4B0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x18) = -0xED;
    height = ((s32 (*)(void *))func_80048E6C)(actor);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s16 *)(actor + 0x16) = height;
    *(s16 *)(actor + 0x56) = 0xC00;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s8 *)(actor + 0x360) = 0;
    *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
    *(s32 *)(actor + 0x350) = 0;
    actor[8]++;
}

extern u16 Pad_held;
extern u16 Pad_pressed;

/* Debug mover: one button steps the pose, the others move the actor by 10. */
void Actor55_play(UpdateActor *actor) {
    if (Pad_pressed & 0x2000) {
        if (++actor->state.pad2[0x16] >= 4) {
            actor->state.pad2[0x16] = 0;
        }
        Obj_anim_set(actor, actor->state.pad2[0x16], 0);
        return;
    }
    if (Pad_held & 0x10) {
        actor->pos.x -= 0xA;
    }
    if (Pad_held & 0x40) {
        actor->pos.x += 0xA;
    }
    if (Pad_held & 0x80) {
        actor->pos.z -= 0xA;
    }
    if (Pad_held & 0x20) {
        actor->pos.z += 0xA;
    }
    if (Pad_held & 0x400) {
        actor->pos.y -= 0xA;
    }
    if (Pad_held & 0x100) {
        actor->pos.y += 0xA;
    }
    actor->fixed.x = (s16)actor->pos.x << 0x10;
    actor->fixed.z = (s16)actor->pos.z << 0x10;
    actor->fixed.y = (s16)actor->pos.y << 0x10;
    Obj_anim_step(actor);
}

void Actor55_main(u8 *work) {
    Actor55_mode_tbl[work[0x8]](work);
}

void Eve_work04_main(u8 *work) {
    Eve_work04_mode_tbl[work[0x8]](work);
}

extern u16 Palette_buf[];
extern PaletteStep *D_8010E694[];

/* Starts the palette animation chosen by the actor kind. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8010E694[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80109F20(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80109F20(PaletteAnim *anim);
void func_80109D2C(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80109F20 reports the
 * end, closes the work. The per-frame update runs either way. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80109F20(work)) {
        Close_EVE_WORK(work);
    }
    func_80109D2C((PaletteAnim *)work);
}

extern PaletteTarget D_8010E700[];

void func_80109D2C(PaletteAnim *anim) {
    s32 first = D_8010E700[anim->kind].first;
    u16 blend = D_8010E700[anim->kind].blend;
    s32 count = D_8010E700[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80109F20(PaletteAnim *anim) {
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

void Small_obj19_main(u8 *work) {
    Small_obj19_mode_tbl[work[0x8]](work);
}

extern u8 D_80112470[];
/* Set up the model matrix, colour and data table. */
void Small_obj19_init(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    if (actor[3] == 0) {
        s32 param = M2C_FIELD(actor, s16 *, 0x3E);

        M2C_FIELD(actor, s16 *, 0x3E) = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 6, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_80112470;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_80112458[])();

/* Run the handler for this kind, then draw it a little above its position. */
void Small_obj19_play(u8 *work) {
    ActorVector pos;

    D_80112458[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

u8 *Effect_alloc(void);
void Small_obj_free(void *);

/* Spawns an effect just above the actor, then removes the actor. */
void Small_obj19_mode2(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        Small_obj_free(actor);
    }
}

void func_8010A20C(u8 *work) {
    D_80112464[work[0x9]](work);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8010A670(void *arg0);
s32 func_8010A9CC(void *);
extern s32 Player_examine_obj;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A248(void *arg0) {
    s32 temp_v1;

    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_8010A9CC(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010A670(arg0);
        Sound_call2(0x13D, arg0 + 0x38);
        return;
    }
    if (temp_v1 < 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, step;
    u8 padA[2];
    s32 xC;
    u8 pad10[0x448 - 0x10];
    u8 x448;
} EventPlayer_801092F8;

/* Chest event: opens, hands out the contents, then releases the player. */
void func_8010A2EC(u8 *event) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (event[0xA]) {
    case 0:
        if (func_80042238(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            event[0xA]++;
        }
        break;
    case 1:
        if ((u8)func_8010A9CC(event)) {
            if (*(s8 *)(event + 0xD) == 0) {
                func_80063BC8(event + 0x38, 2, 0, *(s8 *)(event + 0xE));
            } else if (*(s8 *)(event + 0xD) != 1) {
                if (*(s8 *)(event + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(event + 0xD) & 0x7F) << 8) | event[0xE]) * 10;
                    func_8005C150(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else if (*(s8 *)(event + 0xE) != -1) {
                    func_8005C150(0, 0, (u8)*(s8 *)(event + 0xE), 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else {
                    func_8005C150(0, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(0, 2, 0, 0);
        }
        event[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            event[9] = 0;
            event[0xA] = 0;
        }
        break;
    }
}

extern s16 D_8011247C[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_8010A4CC(FallingPart *part) {

    switch (part->xA) {
    case 0:
        if (M2C_FIELD(part, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)part + 0x38);
        }
        M2C_FIELD(part, u8 *, 0xF) = (part->count + 0x10) & 0x3F;
        part->xA++;
        /* fall through */
    case 1:
        part->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(part, s8 *, 0xF) != part->count) {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)D_8011247C)[part->count & 7] >> 2, part->matrix);
            RotMatrixY(part->count << 6, part->matrix);
            part->count = (part->count + 1) & 0x3F;
        } else if (part->xA == 2) {
            part->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(part, s8 *, 0xD) == 1 && M2C_FIELD(part, s8 *, 0xE) != -1) {
            func_80063BC8((u8 *)part + 0x38, 2, 0, M2C_FIELD(part, s8 *, 0xE));
        }
        part->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            part->step = 0;
            part->xA = 0;
            M2C_FIELD(part, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *Small_obj_alloc(void);

/* Splits off a copy above the actor and re-initialises the actor's own model. */
void func_8010A670(void *arg0) {
    u8 *actor = arg0;
    u8 *copy = Small_obj_alloc();

    if (copy != NULL) {
        copy[0] = actor[0];
        copy[3] = 2;
        copy[2] = actor[2];
        M2C_FIELD(copy, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(copy, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x50;
        copy[9] = 0;
        copy[0xB] = 0;
        M2C_FIELD(copy, u8 **, 0x44) = actor;
        Obj_model_set((s32)copy, (s32)(copy + 3));
        actor[3] = 1;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x24) = 0;
        M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x2C) = 0;
        M2C_FIELD(actor, s32 *, 0x30) = 0;
        M2C_FIELD(actor, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)actor)[0xF] << 6, actor + 0x18);
        actor[9] = 0;
    }
}

void RotMatrixY(s32, void *);

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_8010A748;

/* Resets the actor's matrix to identity, tilts it by a table angle and turns it by its facing. */
void func_8010A748(void *arg) {
    Actor_8010A748 *actor = arg;
    extern s16 D_8011247C[];

    actor->m[0] = 0x1000;
    actor->m[1] = 0;
    actor->m[2] = 0x1000;
    actor->m[3] = 0;
    actor->m[4] = 0x1000;
    actor->t[0] = 0;
    actor->t[1] = 0;
    actor->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(D_8011247C[actor->facing & 7] >> 2, actor->m);
    ((void (*)(s32, void *))RotMatrixY)(actor->facing << 6, actor->m);
}

extern s16 D_8011247C[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010AA54(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010A7D4(FallingPart *part) {
    FallingPart *owner = part->owner;
    s16 landingY;

    switch (part->step) {
    case 0:
        part->fallSpeed = 0x200000;
        part->step = 1;
        part->height.fixed = part->y << 16;
        /* fallthrough */
    case 1:
        if ((owner->xC & 0xFFFF00) == 0x100100) {
            func_8010AA54(owner);
        }
        part->step++;
        /* fallthrough */
    case 2:
        landingY = owner->y - 0x50;
        part->height.fixed -= part->fallSpeed;
        part->fallSpeed -= 0x40000;
        part->y = part->height.part.high;
        if (landingY < part->y) {
            owner->x3 = 0;
            owner->routine = 1;
            owner->step = 0;
            owner->height.fixed = 0;
            owner->fallSpeed = 0;
            Obj_model_set(owner, &owner->x3);
            owner->matrix[0] = 0x1000;
            owner->matrix[1] = 0;
            owner->matrix[2] = 0x1000;
            owner->matrix[3] = 0;
            owner->matrix[4] = 0x1000;
            owner->matrix[5] = 0;
            owner->matrix[6] = 0;
            owner->matrix[7] = 0;
            func_8007BAC8(0, owner->matrix);
            RotMatrixY(owner->count << 6, owner->matrix);
            func_8007BE08(0, owner->matrix);
            Small_obj_free(part);
        } else {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08(D_8011247C[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_8010A9CC(void *arg0) {
    u32 kind = M2C_FIELD(arg0, u32 *, 0xC) & 0xFFFF00;
    s32 flag = M2C_FIELD(arg0, s32 *, 0x44);

    if (kind == 0x100100) {
        goto none;
    }
    if (flag != 0) {
        if (Sce_flag_test(flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)arg0)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)arg0)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

/* Drops three pieces around the broken object. */
void func_8010AA54(FallingPart *arg0) {
    u8 *source = (u8 *)arg0;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(source, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*Small_obj1C_mode_tbl[])();
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

void Small_obj1C_main(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    Small_obj1C_mode_tbl[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    Hit_sphere_add(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_8011249C[];
/* Set up the model matrix, colour and data table. */
void Small_obj1C_init(u8 *actor) {
    s32 unused[4];
    u8 flags = actor[0];
    s32 param = M2C_FIELD(actor, s16 *, 0x3E);

    M2C_FIELD(actor, s16 *, 0x3E) = 0;
    actor[0] = flags | 6;
    M2C_FIELD(actor, s32 *, 0x44) = param;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 10, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_8011249C;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj1C_play(void *arg0) {
    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) < 0) {
        M2C_FIELD(arg0, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010AF28(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void Small_obj1C_mode2(TreasureEvent *event) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (event->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            event->step++;
        }
        break;
    case 1:
        if ((u8)func_8010AF28(event)) {
            if (event->contents == 0) {
                func_80063BC8(&event->pos, 2, 0, event->amount);
            } else if (event->contents != 1) {
                if (event->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((event->contents & 0x7F) << 8) | (u8)event->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else if (event->amount != -1) {
                    func_8005C150(1, 0, (u8)event->amount, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        event->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            event->routine = 1;
            event->step = 0;
        }
        break;
    }
}

/* Spawns an effect just above the actor, then removes the actor. */
void Small_obj1C_mode3(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        Small_obj_free(actor);
    }
}

/* Tells whether the treasure event is available: its flag is set and it has not been taken. */
s32 func_8010AF28(TreasureEvent *event) {

    if (M2C_FIELD(event, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(event, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)event)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)event)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

void *Obj_work_get(s8);
extern s8 Game_stage_no;
extern s32 (*D_801124C0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect15_main(void *arg0) {
    void *temp_a0;

    temp_a0 = Obj_work_get(M2C_FIELD(arg0, s8 *, 0xC));
    if ((Game_stage_no != 0xD) || (M2C_FIELD(temp_a0, s8 *, 0xC) != 0)) {
        D_801124C0[M2C_FIELD(arg0, u8 *, 3)](arg0);
    }
}

void func_8010B010(u8 *work) {
    D_801124CC[work[0x8]](work);
}

// Resets the state bytes and the sixteen slots.
void func_8010B04C(u8 *actor) {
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

s32 rcos(s32);
s32 rsin(s32);
typedef struct { u8 flags; s8 frame; } TrailSlot80115570;
void func_8010B29C(void *, s32, s8);
extern s32 D_801124A8[];
extern s32 D_801124B8[];

/* Follows its owner and spawns the trail pieces behind it. */
void func_8010B08C(u8 *actor) {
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
    speed = D_801124A8[*(s8 *)(actor + 0xD)];
    *(u16 *)(actor + 0x1C) += (u32)(rsin((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    *(u16 *)(actor + 0x20) += (u32)(rcos((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    *(u16 *)(actor + 0x1E) -= D_801124B8[*(s8 *)(actor + 0xD)];
    for (i = 0; i < 6; i++) {
            slot = &slots[i];
        if (slot->flags & 1) {
            func_8010B29C(actor, (*(u16 *)(owner + 0x56) + 0x800) & 0xFFF, slot->frame);
            if (++slot->frame >= 0x19) {
                slot->frame = 0;
            }
        } else if (i < (*(s8 *)(actor + 0xF) >> 2)) {
            slot->flags |= 1;
        }
    }
}

void func_8010B27C(void) {
    Effect_free();
}

extern s32 D_801124B0[];
typedef struct { s16 x; s16 y; s16 z; s16 pad; } Vec80115780;

/* Queue the two textured quads of one ring segment. */
void func_8010B29C(void *actor, s32 heading, s8 index) {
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
    prim[6] = D_801124B0[*(s8 *) ((u8 *) actor + 0xD)] - step * 2;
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
    prim[6] = D_801124B0[*(s8 *) ((u8 *) actor + 0xD)] - step * 2;
    prim[8] = 0;
}

void func_8010B508(u8 *work) {
    D_801124D8[work[0x8]](work);
}

#include "stage_trail_piece.h"

/* Follows the owner and cycles the six trail pieces. */
void func_8010B544(u8 *work) {
    void func_8010B6E8(u8 *, s32, s32);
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
            func_8010B6E8(work, *(u16 *)(owner + 0x56) & 0xFFF, piece[i].frame);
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
void func_8010B6E8(u8 *actor, s32 angle, s8 radius) {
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

void func_8010B97C(u8 *work) {
    D_801124E4[work[0x8]](work);
}

#include "stage_trail_slot.h"
void func_8010BB48(void *, s32, s8);

/* Follows a parent actor and keeps up to four trail particles running. */
void func_8010B9B8(u8 *work) {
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
            func_8010BB48(work, *(u16 *)(parent + 0x56) & 0xFFF, slot[i].frame);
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
void func_8010BB48(void *arg, s32 angle, s8 length) {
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

