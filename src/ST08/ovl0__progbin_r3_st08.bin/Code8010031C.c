#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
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
extern SCE_TBL D_80112F90;
extern SCE_TBL D_80112F70;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80113228[])(u8 *);
extern void (*D_8011330C[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_801138A4[])(u8 *);
extern void (*D_801138F4[])(u8 *);
extern void (*D_80113990[])(u8 *);
extern void (*D_801139EC[])(u8 *);
extern void (*D_80113A58[])(u8 *);
extern void (*D_80113A68[])(u8 *);
extern void (*D_80113A74[])(u8 *);
extern void (*D_80113A8C[])(u8 *);
extern void (*D_80113AA0[])(u8 *);
extern void (*D_80113AAC[])(u8 *);
extern void (*D_80113AB4[])(u8 *);
extern void (*D_80113AC4[])(u8 *);
extern void (*Actor4A_r1_act_tbl[])(u8 *);
extern void (*Shot04_mode_tbl[])(u8 *);
extern void (*D_80113FF8[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*D_80114134[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_80114178[])(u8 *);
extern void (*Small_obj1D_mode_tbl[])(u8 *);
extern void (*D_80114224[])(u8 *);
extern void (*Small_obj33_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work0F_mode_tbl[])(u8 *);
extern void (*Eve_work12_mode_tbl[])(u8 *);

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
void func_80100578(void);
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern s8 Area_change_pos_from_list;
extern s8 Player_weapon_right_no;
extern s8 D_800B5321;
extern s8 Player_weapon_mode;
extern s32 D_80112434[];
extern s32 D_8011262C[];
extern s32 D_801127DC[];
extern u8 D_801127F4[][0x28];
extern u8 D_801128E4[][8];
extern s32 D_8011295C[];
extern u8 D_80112974[];
extern StageAreaPicture Map_area_grids[];

/* Area set-up: starts the background, lays out the area's map picture, applies the settings of areas 0
   and 4, creates the area's objects and loads its looks, then runs this stage's own per-area set-up. */
void Stage_area_enter(void) {
    s8 *area_no = &Game_area_no;
    s8 *player;
    s32 area;
    s32 object_list;
    s32 index;
    s32 from_list;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    Bg_init(D_80112434[*area_no]);
    area = *area_no;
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
    image = Map_area_grids[area].image;
    scratch->address = address;
    scratch->image = image;
    player = (s8 *)&Player_work;
    switch (area) {
    case 0:
        Sce_flag_on(0x31B);
        Player_weapon_mode = 0;
        if (Game_story_phase >= 5) {
            Map_block_model_set(func_80048C60((M2C_UNK *)D_80112974), 0x93300);
        }
        break;
    case 4:
        D_800B5321 = 1;
        Player_weapon_right_no = 0;
        Player_weapon_mode = -1;
        break;
    default:
        player[0x44E] = 0;
        goto show;
    }
    area_no = &Game_area_no;
show:
    index = *area_no;
    from_list = Area_change_pos_from_list;
    object_list = D_8011262C[index];
    *(s32 *)0x1F800050 = D_801127DC[index];
    Obj_list_create(object_list, from_list);
    Area_look_load(D_801128E4[D_8011295C[*area_no]], D_801127F4[*area_no]);
    func_8005DC10(0);
    func_80100578();
}

M2C_UNK Sce_flag_off(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
void Sce_exit_lock_set(s32, s32, s32);
extern s32 Sce_area_step;
extern u8 D_80113128[];
extern u8 D_80113130[][8];
void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(u8 *, u8 *);

/* Per-area set-up of the scene state: empties the scene actor slots, clears story flags 0x604 and
   0x605, sets the exit locks from the list for the story phase (and unlocks exit 4 once flag 0x37 is
   set) and restarts the area routine's step. */
void func_80100578(void) {
    Sce_actor_tbl_clear();
    Sce_flag_off(0x604);
    Sce_flag_off(0x605);
    Sce_exit_lock_set_list(D_80113128, D_80113130[Game_story_phase]);
    if (Sce_flag_test(0x37) != 0) {
        Sce_exit_lock_set(4, 0, 0);
    }
    Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_80113110[])();
extern s32 *D_801130D0[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_80113110[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_801130D0[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

/* Area routine: once story flag 0x225 or 0x37 is set, unlocks exit 4 and stops. The step is byte 4. */
void func_80100690(u8 *work) {
    switch (work[4]) {
    case 0:
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void func_80100708(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern u16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_pos_from_list;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern s8 Area_change_fade_in;
extern s8 Area_change_fade_out;

/* Asks for a change to stage and area, arriving at x y z with heading 0; fades out and back in. */
void func_80100724(s8 stage, s8 area, s16 x, s16 y, u16 z) {
    Area_change_state = 2;
    Area_change_stage_no = stage;
    Area_change_area_no = area;
    Area_change_pos = x;
    Area_change_pos_y = y;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xA;
    Area_change_fade_in = 2;
    Area_change_pos_z = z;
}

extern u8 D_800C1B88;
extern SCE_TBL D_80112F78[];
void Sce_flag_on();
/* Area routine: spawns the area's actors, then whenever no message shows goes to stage 8 area 3 or 4 or to
   stage 5 by story flags 0x604 to 0x606. Flag 0x607 follows the dash bit of the player's options. */
void func_80100788(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(D_80112F78);
        work[4]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            if (Sce_flag_test(0x604)) {
                func_80100724(8, 3, 0, 0, 0);
            } else if (Sce_flag_test(0x605)) {
                func_80100724(8, 4, 0, 0, 0);
            } else if (Sce_flag_test(0x606)) {
                D_800C1B88 = 0;
                Sce_flag_on(0x200);
                func_80100724(5, 0, 0x426, -1, 0x239F);
            }
            Sce_flag_off(0x604);
            Sce_flag_off(0x605);
        }
        if (player[0x16B] & 2) {
            Sce_flag_on(0x607);
        } else {
            Sce_flag_off(0x607);
        }
        break;
    }
}

#include "stage_music_1008d8.h"
extern Music1008D8 D_8011297C[];
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine: starts the scene listed for the first set story flag in the area's table; with none set,
   starts scene 0x51 once. */
void func_801008D8(u8 *work) {
    Music1008D8 *entry;

    for (entry = D_8011297C; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test(entry->flag)) {
            Sce_event_start(entry->track);
            return;
        }
    }
    if (work[4] == 0) {
        Sce_event_start(0x51);
        work[4] = 0xFF;
    }
}

u8 *Small_obj_alloc(void);

/* Area routine: starts the scene listed for the first set story flag in the area's table; with none set,
   makes small object kind 0x33 once. */
void func_80100984(u8 *work) {
    Music1008D8 *entry;
    u8 *obj;

    for (entry = D_8011297C; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test((M2C_UNK)entry->flag) != 0) {
            Sce_event_start((M2C_UNK)entry->track);
            return;
        }
    }
    if (work[4] == 0) {
        obj = Small_obj_alloc();
        if (obj != NULL) {
            obj[0] = 1;
            obj[2] = 0x33;
        }
        work[4] = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100A48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80112F90);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80112F80;
void Sce_actor_remove(s32);
void Sce_exit_lock_set(s32, s32, s32);

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100A94(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100B48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100B94(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100C48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100C94(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100D48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100D94(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100E48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80112F88;

/* Area routine: spawns the area's actors (without the ones in slots 5 and 6 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100E94(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F88);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 5 and 6 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100F48(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F88);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

extern SCE_TBL D_80112F98;

/* Area routine: spawns the area's actors (without the ones in slots 5 and 6 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_80100FFC(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_actor_spawn_table(&D_80112F98);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

void func_80101424(void);
extern SCE_TBL D_80112FA0;

/* Area routine: swaps a map block's model, spawns the area's actors (without slots 5 and 6 when story
   flag 0x37 is set), then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_801010B0(u8 *work) {
    switch (work[4]) {
    case 0:
        func_80101424();
        Sce_actor_spawn_table(&D_80112FA0);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

extern SCE_TBL D_80112FA8;

/* Area routine: swaps a map block's model, spawns the area's actors (without slots 5 and 6 when story
   flag 0x37 is set), then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void func_8010116C(u8 *work) {
    switch (work[4]) {
    case 0:
        func_80101424();
        Sce_actor_spawn_table(&D_80112FA8);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Area set-up routine: sets story flag 0x22F when 0x22E is set and 0x22F is not, then sets flag 0x1FF. */
s32 func_80101228(void *work) {
    if ((M2C_FIELD(work, u8 *, 4) == 0) && (Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) == 0)) {
        Sce_flag_on(0x22F);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_off(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK Sce_actor_spawn_unslotted(M2C_UNK *);
extern s8 Game_story_phase;
extern M2C_UNK D_80113190;
extern M2C_UNK D_801131A4;

/* Area set-up routine: before story phase 8 clears flag 0x22D; by flags it starts scene 0x55 or spawns
   actors. It locks exit 6 (flag 0x7E6) and sets flag 0x1FF. */
s32 func_80101280(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        if (Game_story_phase < 8) {
            Sce_flag_off(0x22D);
        }
        if ((Sce_flag_test(0x22D) != 0) && (Sce_flag_test(0x22E) == 0)) {
            Sce_event_start(0x55);
        }
        if ((Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) != 0)) {
            Sce_actor_spawn_unslotted(&D_80113190);
        }
        if ((Sce_flag_test(0x55) != 0) && (Sce_flag_test(0x233) == 0)) {
            Sce_actor_spawn_unslotted(&D_801131A4);
        }
        Sce_flag_on(0x7E6);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

#include "stage_w6_scene.h"
extern W6Scene101360 D_801131B8[];
extern W6Scene101360 D_801131CC[];
extern W6Scene101360 D_801131E0[];

/* Area set-up routine: once story flag 0x233 is set it spawns the area's actors; the first of them
   depends on flag 0x234, and while that is clear the deeds meter is changed too. Sets flag 0x1FF. */
s32 func_80101360(u8 *work) {
    if (work[4] == 0 && Sce_flag_test(0x233) != 0) {
        if (Sce_flag_test(0x234) == 0) {
            Sce_actor_spawn_unslotted((M2C_UNK *)D_801131B8);
            Sce_karma_add(0xB);
        } else {
            Sce_actor_spawn_unslotted((M2C_UNK *)D_801131CC);
        }
        Sce_actor_spawn_unslotted((M2C_UNK *)&D_801131E0[0]);
        Sce_actor_spawn_unslotted((M2C_UNK *)&D_801131E0[1]);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 func_80101404(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

#include "stage_home_vec.h"

/* Changes the model of the map block that lies under one fixed position. */
void func_80101424(void) {
    extern HomeShortVec D_80100004;
    void Map_block_model_set(s32, s32);
    HomeShortVec pos = D_80100004;

    Map_block_model_set(func_80048C60((M2C_UNK *)&pos), 0x80100000);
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

/* Puts the player in scripted mode at the place x y z facing the given heading. */
void func_80101478(s16 x, s16 y, s16 z, s16 heading) {
    Player_mode = 3;
    Player_action = 1;
    Player_place_x = x;
    Player_place_y = y;
    Player_place_z = z;
    Player_place_x_fixed = x << 0x10;
    Player_place_y_fixed = y << 0x10;
    Player_place_z_fixed = z << 0x10;
    Player_place_rot_x = 0;
    Player_place_heading = heading;
    Player_place_rot_z = 0;
    Player_place_anim = 0;
    Player_status_flag |= 0x10;
}

#include "stage_w7_80101508.h"

/* Inserts a score into the three-entry ranking, moving lower entries down. Returns the place 0 to 2,
   or 3 when it does not make the list. The new entry's name is not written here. */
u8 func_80101508(Rank80101508 *table, u32 score)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++) {
        if (score >= table[i].score) {
            if (i < 2) {
                for (j = 2; j > i; j--) {
                    table[j].score = table[j - 1].score;
                    for (k = 0; k < 4; k++) {
                        table[j].name[k] = table[j - 1].name[k];
                    }
                }
            }
            table[i].score = score;
            return i;
        }
    }
    return 3;
}

/* Asks for a change to stage 8 area 2 at x y z facing heading. State 1: the stage gives the last step. */
void func_8010159C(s16 x, s16 y, u16 z, s16 heading) {
    Area_change_state = 1;
    Area_change_stage_no = 8;
    Area_change_area_no = 2;
    Area_change_pos = x;
    Area_change_pos_y = y;
    Area_change_pos_z = z;
    Area_change_heading = heading;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xA;
    Area_change_fade_in = 2;
}

extern u16 Pad_held;
extern u16 Pad_pressed;
extern s32 D_800C4C54;
extern M2C_UNK Player_pos;
u8 *Actor_alloc();

typedef struct { s32 value; } Counter80101604;
typedef struct { u16 value; } Mask80101604;

/* One frame of play in scene 0x51: ends it after 900 frames, spawns a crossing actor 8 every 300, lets
   only some pad buttons through and stops the player leaving x -200 to 200. */
void func_80101604(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *crossing;
    s32 count;
    s32 x;

    count = ++((Counter80101604 *)&D_800C4C54)->value;
    if (count >= 0x384) {
        scene[4] = 6;
        return;
    }
    if (count % 300 == 0) {
        crossing = Actor_alloc();
        if (crossing != NULL) {
            crossing[0] = 1;
            crossing[2] = 8;
            crossing[8] = 2;
        }
    }
    ((Mask80101604 *)&Pad_pressed)->value &= *(u16 *)(player + 0x12C) | *(u16 *)(player + 0x12E) | (*(u16 *)(player + 0x13A) | *(u16 *)(player + 0x13C)) | 9;
    Pad_held &= *(u16 *)(player + 0x134) | (*(u16 *)(player + 0x12C) | *(u16 *)(player + 0x12E) | (*(u16 *)(player + 0x13A) | *(u16 *)(player + 0x13C))) | 9;
    x = *(s16 *)&Player_pos;
    if (x < -0xC8) {
        Pad_held &= ~*(u16 *)(player + 0x12C);
        ((Mask80101604 *)&Pad_pressed)->value &= ~*(u16 *)(player + 0x12C);
    }
    if (x >= 0xC9) {
        Pad_held &= ~*(u16 *)(player + 0x12E);
        ((Mask80101604 *)&Pad_pressed)->value &= ~*(u16 *)(player + 0x12E);
    }
}

/* Spawns the objects of the ball game of scene 0x51 (actor 8 variants 0 and 1, shot 0x21, which is
   the first ball, and small object 0x1F) and places the player. */
void func_80101798(void) {
    u8 *target;
    u8 *shot;
    u8 *obj;
    s32 i;

    for (i = 0; i < 2; i++) {
        target = Actor_alloc();
        if (target != NULL) {
            target[0] = 1;
            target[2] = 8;
            target[3] = i;
        }
    }
    shot = Shot_alloc();
    if (shot != NULL) {
        shot[0] = 1;
        shot[2] = 0x21;
    }
    obj = Small_obj_alloc();
    if (obj != NULL) {
        obj[0] = 1;
        obj[2] = 0x1F;
        obj[3] = 1;
    }
    func_80101478(0, -1, -0xE0, 0x800);
}

extern s32 D_800C1C30;
extern u8 D_800C4C52;
extern s32 D_80113208[][2];
extern s32 D_80113220;
extern u8 D_80113224;
void func_8005C224(s32);

/* Sets the money the win message pays for the level; at level 3 it grows with the square of the hits
   over the level's par. */
void func_80101858(void) {
    s32 margin;

    if (D_800C1C30 == 3) {
        margin = D_800C4C52 - D_80113224;
        func_8005C224(D_80113220 + margin * margin * 2);
    } else {
        func_8005C224(D_80113208[D_800C1C30][0]);
    }
}

typedef struct {
    s32 x, y, z, pad;
} Fixed_801018CC;

typedef struct {
    u8 pad0[0x10];
    Fixed_801018CC pos;
    u8 pad20[0x40 - 0x20];
    Fixed_801018CC look;
} Camera_801018CC;

typedef struct {
    s8 mode;
} Fade_801018CC;

typedef struct {
    u32 level;
} Course_801018CC;

typedef struct {
    u8 needed;
    u8 pad1[7];
} Goal_801018CC;

/* Scene 0x51, the ball-kicking game: camera in, rules, play, then the result against the par of the rank,
   money, ranking and name entry, and play again or go back to area 2. Its step is byte 4. */
M2C_UNK func_801018CC(work)
    u8 *work;
{
    extern u8 D_800BC730[];
    extern s16 Screen_fade_state;
    extern u8 Sound_fade_bits;
    extern s8 Camera_mode;
    extern s16 D_800AD146;
    extern u8 D_800B55FB;
    extern s8 D_800C1B64;
    extern u8 D_800C1B93;
    extern s32 Scene_cue_time[];
    extern Goal_801018CC D_8011320C[];
    extern u8 D_80118510;
    M2C_UNK Sound_call();
    M2C_UNK Screen_fade_start();
    s32 Sound_seq_playing_check();
    M2C_UNK Cd_xa_play();
    M2C_UNK Sound_fade_request();
    M2C_UNK Sce_karma_add();
    M2C_UNK Sce_camera_start();
    M2C_UNK Camera_reset();
    s32 func_80042238();
    void func_80042314();
    M2C_UNK func_800425FC();
    M2C_UNK func_80053AA4();
    M2C_UNK func_8005C218();
    M2C_UNK func_8005C230();
    M2C_UNK func_8005C23C();
    M2C_UNK func_8005C24C();
    Camera_801018CC *camera = (Camera_801018CC *)D_800BC730;

    s32 slot = 0; /* first message task: its answer is read in case 9 */

    switch (work[4]) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            Sound_fade_request(0x10);
            func_80101798();
            D_800C1B93 = 2;
            func_800425FC(&Player_work, 0);
            D_800B55FB = 1;
            Sce_camera_start(0, 0, 0);
            camera->pos.x = 0;
            camera->pos.y = 0xFF000000;
            camera->pos.z = 0x4900000;
            camera->look.x = 0x8000000;
            camera->look.y = 0x700000;
            camera->look.z = 0x2000000;
            work[4] = 1;
        }
        break;
    case 1:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Sound_call(0x19, 1, 0);
            work[4] = 2;
        }
        break;
    case 2:
        if (work[5] == 0) {
            camera->pos.z -= 0x120000;
            if (camera->pos.z <= -0x20E0000) {
                camera->pos.z = -0x20E0000;
                work[5]++;
            }
        } else {
            camera->look.x -= 0x2D0000;
            if (camera->look.x <= 0) {
                camera->look.x = 0;
                MojiTaskExec2(0, 0);
                work[4] = 3;
                work[5] = 0;
            }
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sound_fade_request(0x10);
            MojiTaskExec2(0, D_800C1C30 + 9);
            work[4] = 4;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000) && Sound_fade_bits == 0) {
            Sound_call2(0x163, (s16 *)&Player_pos);
            D_800AD146 = 0x1E;
            Cd_xa_play(0x2001000F);
            D_800C4C52 = 0;
            Scene_cue_time[0] = 0;
            D_800C4C54 = 0;
            func_80042314((u8 *)&Player_pos - 0x14);
            MojiTaskExec2(2, 0x1A);
            MojiTaskExec2(1, 0x23);
            MojiTaskExec2(3, D_800C1C30 + 0x2D);
            work[4] = 5;
        }
        break;
    case 5:
        func_80101604(work);
        break;
    case 6:
        if (func_80042238(&Player_work) != 0) {
            Sound_call2(0x163, (s16 *)((u8 *)&Player_work + 0x14));
            Sound_fade_request(0x40);
            func_80053AA4(2);
            func_80053AA4(3);
            func_80053AA4(1);
            MojiTaskExec2(0, 0x1F);
            work[4] = 7;
        }
        break;
    case 7:
        if (!(*(s32 *)Moji_flag & 0x8000000) && Sound_fade_bits == 0) {
            if (D_800C4C52 < D_8011320C[((Course_801018CC *)&D_800C1C30)->level].needed) {
                Sound_call(0x1A, 1, 0);
                MojiTaskExec2(0, 3);
                D_80118510 = 0xFF;
            } else {
                D_80118510 = func_80101508((Rank80101508 *)((u8 *)&D_800C1C30 - 0xC), D_800C4C52);
                Sce_karma_add(7);
                if (Sce_flag_test(0x314) == 0) {
                    if (D_80118510 == 0) {
                        if (((Course_801018CC *)&D_800C1C30)->level == 3) {
                            func_8005C218(0x64);
                            MojiTaskExec2(0, 7);
                            Sce_flag_on(0x314);
                            Sound_call(0x1C, 1, 0);
                            Sound_call2(0x164, (s16 *)&Player_pos);
                        } else {
                            ((void (*)(void *))func_80101858)(work);
                            MojiTaskExec2(0, 6);
                            Sound_call(0x1C, 1, 0);
                            Sound_call2(0x164, (s16 *)&Player_pos);
                        }
                    } else {
                        if (((Course_801018CC *)&D_800C1C30)->level == 3) {
                            func_8005C218(0x64);
                            Sce_flag_on(0x314);
                            MojiTaskExec2(0, 5);
                            Sound_call(0x1B, 1, 0);
                        } else {
                            ((void (*)(void *))func_80101858)(work);
                            MojiTaskExec2(0, 4);
                            Sound_call(0x1B, 1, 0);
                        }
                    }
                } else {
                    if (D_80118510 == 0) {
                        ((void (*)(void *))func_80101858)(work);
                        MojiTaskExec2(0, 6);
                        Sound_call(0x1C, 1, 0);
                        Sound_call2(0x164, (s16 *)&Player_pos);
                    } else {
                        ((void (*)(void *))func_80101858)(work);
                        MojiTaskExec2(0, 4);
                        Sound_call(0x1B, 1, 0);
                    }
                }
                if (((Course_801018CC *)&D_800C1C30)->level < 3) {
                    ((Course_801018CC *)&D_800C1C30)->level++;
                }
            }
            work[4] = 8;
        }
        break;
    case 8:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            if (D_80118510 < 3) {
                func_8005C24C(D_80118510 + 9);
                MojiTaskExec2(0, 0x1C);
            } else {
                MojiTaskExec2(0, 0x1D);
            }
            work[4] = 9;
        }
        break;
    case 9:
        if (!(*(s32 *)Moji_flag & 0x8000000) && Sound_seq_playing_check(0) == 0) {
            if (Moji_flag[slot] == 0) {
                Screen_fade_start(9);
                work[4] = 0xA;
            } else {
                MojiTaskExec2(0, 8);
                work[4] = 0xD;
            }
        }
        break;
    case 10:
        if (Screen_fade_state == 0) {
            work[4] = 0xB;
        }
        break;
    case 11:
        func_80101798();
        Screen_fade_start(1);
        work[4] = 0xC;
        break;
    case 12:
        if (Screen_fade_state == 0) {
            work[4] = 3;
        }
        break;
    case 13:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            func_8010159C(-0xBE, -0x41, 0x296, 0x800);
            work[4] = 0xE;
        }
        break;
    case 14:
        if (((Fade_801018CC *)&Area_change_state)->mode == 2) {
            Sound_fade_request(0xA0);
            D_800C1B93 = 0;
            ((Fade_801018CC *)&Area_change_state)->mode++;
            func_80042314(&Player_work);
            Camera_mode = 1;
            D_800B55FB = 0;
            Camera_reset();
            D_800AD146 = 0x7F;
            func_800425FC(&Player_work, D_800C1B64);
            work[0] = 0;
        }
        break;
    }
    func_8005C230(D_800C4C54);
    func_8005C23C(D_800C4C52);
}

M2C_UNK func_801018CC();

/* Has no code of its own: only calls func_801018CC. */
void Scene51_main(void) {
    func_801018CC();
}

/* Scene 0x55: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene55_main(u8 *scene) {
    D_80113228[scene[0x4]](scene);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
u8 *Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();
s32 func_80042238(void *);
extern M2C_UNK *Sce_camera_script;
extern u8 D_80113238[];
extern u8 D_8011324C[];
extern u8 D_801132EC[];

/* Scene 0x55, step 0: spawns the scene's actor, starts the scripted camera and the cue list, then once
   the player can be taken over puts them in scripted mode with flag 0x02 of byte 0 cleared and moves
   to the first cue. */
void func_80101FE0(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *spawned;

    switch (scene[5]) {
    case 0:
        spawned = Sce_actor_spawn((M2C_UNK *)D_80113238);
        spawned[6] &= 0xDF;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_8011324C;
        *(u8 **)(scene + 0xA4) = D_801132EC;
        scene[5]++;
    case 1:
        if (func_80042238(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0] &= 0xFD;
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[4]++;
            Sce_cue_next();
        }
        break;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Scene 0x55, step 1: runs the current cue routine and the camera. A skip starts a fade and goes to
   the next step; a cue with shot 0xFF goes two steps on. */
void func_801020C4(void *scene) {
    u8 next_step;

    if (M2C_FIELD(scene, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0xA4), M2C_UNK (**)(), 4)();
        if (Sce_skip_check() != 0) {
            Screen_fade_start(0xA);
            M2C_FIELD(scene, s8 *, 5) = 0;
            next_step = M2C_FIELD(scene, u8 *, 4) + 1;
            goto block_4;
        }
    } else {
        M2C_FIELD(scene, s8 *, 5) = 0;
        next_step = M2C_FIELD(scene, u8 *, 4) + 2;
block_4:
        M2C_FIELD(scene, u8 *, 4) = next_step;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
extern s16 Screen_fade_state;

/* Scene 0x55, step 2 (reached by skipping): keeps the cue running until the screen fade is over. */
void func_80102158(void *scene) {
    if (M2C_FIELD(scene, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0xA4), M2C_UNK (**)(), 4)();
    }
    if (Screen_fade_state == 0) {
        M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s8 Camera_mode;
/* Scene 0x55, step 3: after the fade, gives the player and the game camera back, asks for the change
   to stage 8 area 1, sets story flag 0x22E and ends the scene. */
void func_801021D8(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 sub_step;

    sub_step = scene[5];
    switch (sub_step) {
    case 0:
        scene[5] = sub_step + 1;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Draw_scale_1();
            func_80042314(player);
            Camera_mode = 1;
            Camera_reset();
            scene[5]++;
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
        *(u8 *)&Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        player[0] |= 3;
        Sce_flag_on(0x22E);
        scene[0] = 0;
        break;
    }
}

/* Does nothing. */
void func_80102320(EVE_WORK *work) {
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_cue_next();

/* Routine of the third cue of scene 0x55: starts a screen fade and moves to the next cue when the fade
   is over. */
void func_80102328(void *scene) {
    u8 sub_step;

    sub_step = M2C_FIELD(scene, u8 *, 6);
    switch (sub_step) {                              /* irregular */
    case 0:
        Screen_fade_start(0xA);
        M2C_FIELD(scene, u8 *, 6) = (u8) (M2C_FIELD(scene, u8 *, 6) + 1);
        return;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_cue_next();
        }
        return;
    }
}

extern s16 Player_heading;
extern u8 D_800B51BA;
extern u8 D_80118514;
extern u16 Player_pos_y;
extern u16 Player_pos_z;

/* Scene 0x57, step 0: once the player can be taken over, makes their current position and heading the
   scene's place, clears the skip mark and goes on. */
void func_801023A4(u8 *scene) {
    if (func_80042238(&Player_work)) {
        Player_action = 0x10;
        Player_status_flag |= 0x10;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        D_800B51BA = 0;
        D_80118514 = 0;
        Player_place_x = *(u16 *)&Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = Player_place_x << 16;
        Player_place_y_fixed = Player_place_y << 16;
        Player_place_z_fixed = Player_place_z << 16;
        Player_place_heading = Player_heading;
        scene[5] = 0;
        scene[6] = 0;
        scene[7] = 0;
        scene[4]++;
    }
}

RODATA_FILE(01);
typedef struct {
    s16 x, y, z, pad;
} Vec_80102498;

typedef struct {
    s32 x, y, z, pad;
} Fixed_80102498;

typedef struct {
    u8 pad0[0xD];
    u8 command, changed;
    u8 padF[0x14 - 0xF];
    Vec_80102498 pos;
    Fixed_80102498 fixed;
    u8 pad2C[0x34 - 0x2C];
    Fixed_80102498 prevFixed;
    s16 speed;
    u8 pad46[0x54 - 0x46];
    Vec_80102498 rot;
} Person_80102498;

typedef struct {
    u8 pad0[4];
    u8 routine, step;
    u8 pad6[0x10 - 6];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    Person_80102498 *person;
    void *other;
} Scene_80102498;

typedef struct {
    u8 flags;
    u8 pad1[0x14 - 1];
    Vec_80102498 pos;
    u8 pad1C[0xBD - 0x1C];
    u8 xBD;
    u8 padBE[0x428 - 0xBE];
    Fixed_80102498 standFixed;
    Vec_80102498 stand;
    Vec_80102498 standRot;
} Player_80102498;

typedef struct {
    u8 pad0[0x10];
    Fixed_80102498 eye;
    u8 pad20[0x40 - 0x20];
    Fixed_80102498 target;
} Camera_80102498;

#define TALKING_80102498 (*(s32 *)&Moji_flag & 0x8000000)

/* Scene 0x57, step 1: the person (the message text is about a painting) turns to the player, asks for
   something, praises it, thanks the player and walks away in three legs and is freed. A skip closes the text and
   marks the scene as skipped. */
void func_80102498(void *work) {
    extern Camera_80102498 D_800BC730;
    void Camera_return();
    void Camera_move_to();
    M2C_UNK func_80053AA4();
    s32 Vec_heading(void *, void *);
    void Actor_free();
    Scene_80102498 *scene = work;
    Player_80102498 *player = (Player_80102498 *)&Player_work;
    Camera_80102498 *camera = &D_800BC730;
    Person_80102498 *person = scene->person;
    void *other = scene->other;
    Fixed_80102498 eye;
    Vec_80102498 place;

    switch (scene->step) {
    case 0:
        place = person->pos;
        eye.x = person->pos.x;
        eye.y = person->pos.y - 0x92;
        eye.z = person->pos.z;
        Camera_move_to(&eye, 0xD4, Vec_heading(&place, &player->pos), 0);
        player->flags &= 0xFD;
        scene->step++;
        break;
    case 1: {
        s16 turn_step = Vec_turn_step(&person->pos, &player->stand, person->rot.y, 0x80);
        person->rot.y += turn_step;
        if (Camera_in_move() == 0 && turn_step == 0) {
            person->command = 9;
            person->changed = 1;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    }
    case 2:
        if (--scene->timer == 0) {
            MojiTaskExec2(0, 0x1B);
            scene->step++;
        }
        break;
    case 3:
        if (!TALKING_80102498) {
            person->command = 5;
            person->changed = 1;
            scene->timer = 0x22;
            scene->step++;
        }
        break;
    case 4:
        if (--scene->timer == 0) {
            Camera_return();
            person->rot.y = 0xA78;
            person->command = 6;
            person->changed = 1;
            person->pos.x = -0x4CE;
            person->pos.z = 0x71C;
            person->fixed.x = person->prevFixed.x = person->pos.x << 16;
            person->fixed.z = person->prevFixed.z = person->pos.z << 16;
            player->stand.x = -0x514;
            player->stand.z = 0x692;
            player->flags |= 2;
            player->xBD |= 0x10;
            player->standFixed.x = player->stand.x << 16;
            player->standFixed.z = player->stand.z << 16;
            player->standRot.y = Vec_heading(&player->stand, &person->pos);
            Sce_camera_start(0, 0, 0);
            camera->eye.x = 0xFC9B0000;
            camera->eye.y = 0xFD2F0000;
            camera->eye.z = 0x73C0000;
            camera->target.x = 0xBA90000;
            camera->target.y = 0xF00000;
            camera->target.z = 0;
            scene->timer = 0x3C;
            scene->step++;
        }
        break;
    case 5:
        if (--scene->timer == 0) {
            person->command = 7;
            person->changed = 1;
            scene->timer = 0x2D;
            scene->step++;
        }
        break;
    case 6:
        if (--scene->timer == 0) {
            person->command = 9;
            person->changed = 1;
            scene->timer = 0x14;
            scene->step++;
        }
        break;
    case 7:
        if (--scene->timer == 0) {
            MojiTaskExec2(0, 0x1C);
            person->command = 0xA;
            person->changed = 1;
            scene->step++;
        }
        break;
    case 8:
        if (!TALKING_80102498) {
            person->command = 0xD;
            person->changed = 1;
            scene->timer = 0xA;
            scene->step++;
        }
        break;
    case 9: {
        s16 turn_step = Vec_turn_step(&person->pos, &player->stand, person->rot.y, 0x80);
        person->rot.y += turn_step;
        if (turn_step == 0) {
            MojiTaskExec2(0, 0x24);
            person->command = 8;
            person->changed = 1;
            scene->step++;
        }
        break;
    }
    case 10:
        if (!TALKING_80102498) {
            Actor_free(other);
            camera->eye.x = 0xFAD20000;
            camera->eye.y = 0xFD8F0000;
            camera->eye.z = 0x6A10000;
            camera->target.x = 0x9F90000;
            camera->target.y = 0x400000;
            camera->target.z = 0x1500000;
            person->pos.x = -0x4B0;
            person->pos.z = 0x5DC;
            person->fixed.x = person->pos.x << 16;
            person->fixed.z = person->pos.z << 16;
            place.x = -0xF9E;
            place.y = -0x2F0;
            place.z = -0x1E0;
            person->rot.y = Vec_heading(&person->pos, &place);
            person->speed = 0x320;
            person->command = 2;
            person->changed = 1;
            player->xBD |= 0x10;
            player->standRot.y = Vec_heading(&player->stand, &person->pos);
            scene->step++;
        }
        break;
    case 11:
        if (person->pos.x < -0xC1C) {
            person->rot.y = 0;
            scene->step++;
        } else {
            player->xBD |= 0x10;
            player->standRot.y = Vec_heading(&player->stand, &person->pos);
        }
        break;
    case 12:
        if (person->pos.z < -0x190) {
            person->rot.y = 0xC00;
            scene->step++;
        }
        break;
    case 13:
        if (person->pos.x >= -0x7CF) {
            Actor_free(person);
            scene->step = 0;
            scene->routine++;
        }
        break;
    }
    if (Sce_skip_check() != 0 && scene->routine == 1) {
        if (scene->step < 5) {
            Camera_return();
        }
        func_80053AA4(0);
        D_80118514 = 1;
        scene->step = 0;
        scene->routine++;
    }
}
#undef TALKING_80102498

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_pick_2E0(M2C_UNK);
M2C_UNK Sce_karma_add(M2C_UNK);
M2C_UNK Camera_reset();
extern s8 Camera_mode;
extern u8 D_800B51BA;
extern u8 D_80118514;

/* Scene 0x57, step 2: if skipped, places the player and frees both actors; then stops the streamed
   sound, sets story flag 0x37 (clears 0x549), adds deeds entry 0x18, picks flag 0x2E8, releases the
   player and ends the scene. */
void func_80102A24(void *scene) {
    u8 sub_step;

    sub_step = M2C_FIELD(scene, u8 *, 5);
    switch (sub_step) {                              /* irregular */
    case 0:
        Player_status_flag |= 0x10;
        if (D_80118514 != 0) {
            Player_place_x = -0x514;
            Player_place_z = 0x692;
            Player_place_x_fixed = 0xFAEC0000;
            Player_place_z_fixed = 0x06920000;
            Actor_free(M2C_FIELD(scene, void **, 0x24));
            Actor_free(M2C_FIELD(scene, void **, 0x28));
        }
        Player_place_heading = 0x400;
        M2C_FIELD(scene, u8 *, 5) = (u8) (M2C_FIELD(scene, u8 *, 5) + 1);
        return;
    case 1:
        Cd_xa_control(0, 1, 0);
        Sce_flag_off(0x549);
        Sce_flag_on(0x37);
        Sce_karma_add(0x18);
        Sce_flag_pick_2E0(0x2E8);
        func_80042314(&Player_work);
        Camera_mode = 1;
        D_800B51BA += 1;
        Camera_reset();
        M2C_FIELD(scene, s8 *, 0) = 0;
        return;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene57_main(u8 *scene) {
    D_8011330C[scene[0x4]](scene);
}

/* Entry: runs the mode routine. */
void Npc_main(u8 *obj) {
    Npc_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80113868[];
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
    actor->table = D_80113868;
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

extern ActorParams D_80113318[];
s32 func_801054FC(struct ACTOR_WORK *, s16, s32);
void func_80105354(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_80113318[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_801054FC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80105354(actor);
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
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Npc_free(void) {
    Actor_free();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act0(u8 *work) {
    D_801138A4[work[0xa]](work);
}

extern u8 D_801138B4[][16];

s32 func_8010545C(u8 kind);

/* Standing, step 0: plays the idle animation and picks a random wait from the row
 * that the placement byte at 0xE selects. */
void func_80102FA8(StageNpc *npc) {
    u8 *waits = D_801138B4[npc->param0 & 3];

    npc->action = func_8010545C(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_801053BC(u8 kind);

/* Standing, step 1: when the wait ends, plays a gesture animation. Kind 0x49 then
 * waits 120 frames in the next step and every other kind 1. */
void func_80103018(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_801053BC(npc->kind);
        npc->step++;
    }
}

/* Standing, step 2: waits for the timer and the end of the animation. Kind 0x49 plays
 * animation 9 and goes to step 3; other kinds start again at step 0. */
void func_8010308C(void *actor) {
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
void func_801030F4(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act1(u8 *work) {
    D_801138F4[work[0xa]](work);
}

s32 func_801054AC(void *, s32);

/* Patrol, step 0: the path is a straight line of (byte 0xE) * 8 frames of walking.
 * Sets the walking speed and the frames left to the far end. */
void func_8010314C(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_801054AC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80113920[], D_80113960[], D_80113980[];
s32 func_8010546C(u8 kind);

/* Patrol, step 1: picks at random to walk on, stand, or turn back (not when at the
 * start of the line) and how long. Options bits 4 and 5 choose the row of choices. */
void func_801031A4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = D_80113960;
    u8 *choices = D_80113920 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010546C(actor->kind);
        actor->speed = func_801054AC(actor, 1);
        break;
    case 1:
        waits += 0x10;
        actor->action = func_8010545C(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010546C(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            waits = D_80113980;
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
void func_80103308(NpcActor *actor) {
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
    } else if (func_801054FC((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_8010545C(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_801033EC(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Patrol, step 4: turns round on the spot, then walks the other way. The frames left
 * become the frames already walked. */
void func_80103414(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = 1;
        actor->x35C = 1 - actor->x35C;
        actor->x35E = actor->x366 - actor->x35E;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Patrol, step 5: turns at the end of the line, then stands for 20 frames. */
void func_80103490(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010545C(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* Patrol, step 6: after the wait, plays a gesture animation for 70 frames. */
void func_8010350C(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_801053BC(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Patrol, step 7: when the 70 frames end, sets the facing to go back along the line.
 * Kind 0x49 first plays animation 9 (step 10); other kinds turn at once (step 8). */
void func_80103570(void *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = actor + 0x348;
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        kind = M2C_FIELD(actor, u8 *, 2);
        if (kind != 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010545C(kind);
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
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010546C(kind_now);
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
void func_80103658(WORK *actor) {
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
void func_80103714(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_801054FC(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010546C(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, s8 *, 0xA) = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void func_801037B8(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010546C(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act2(u8 *work) {
    D_80113990[work[0xa]](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void func_80103838(WORK *actor) {
    actor->x35C = 0;
    actor->x35E = 0;
    actor->x362 = 0;
    actor->x46 = 0;
    actor->x48 = 0;
    actor->x366 = actor->xE * 8;
    actor->x360 = actor->x366;
    actor->xA++;
}

extern u8 D_801139AC[], D_801139BC[];

/* Circuit, step 1: picks at random to go on (straight or round the bend), stand, or
 * turn back the other way, and how long. Options bit 3 makes it run. */
void func_8010386C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = D_801139BC;

    switch (D_801139AC[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_801054AC(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_801054AC(actor, 1);
            actor->action = func_8010546C(actor->kind);
        }
        waits = D_801139BC;
        break;
    case 1:
        actor->action = func_8010545C(actor->kind);
        waits += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010546C(actor->kind);
        waits += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = waits[rand() & 0xF];
}

void Obj_move_by_heading(void *, s16, s16, s16);

/* Circuit, step 2: walks a straight side, then goes on to the half turn. At the home end
 * of the first side (its start, or its last frame the other way round) the position and
 * facing are set back to the home point. With the player in the way it stops for 60 frames. */
void func_801039D8(NpcActor *actor) {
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
    } else if ((u8)func_801054FC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010545C(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void func_80103BAC(u8 *actor) {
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
        if ((u8)func_801054FC((void *)actor, 0x40, 0x64)) {
            actor[0xAC] = func_8010545C(actor[2]);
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
void func_80103CDC(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Circuit, step 5: turns round on the spot to go round the course the other way, at the
 * rate in the word at 0x350. */
void func_80103D04(WORK *actor) {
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
void func_80103DAC(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_801054FC(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010546C(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            M2C_FIELD(actor, s8 *, 0xA) = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine of the current step (byte 0xA) from this action's table. */
void Npc_act3(u8 *work) {
    D_801139EC[work[0xa]](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void func_80103E74(StageNpc *npc) {
    npc->speedX = func_801054AC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_80113A08[], D_80113A18[], D_80113A28[], D_80113A38[], D_80113A48[];

/* Wander, step 1: picks at random to walk or run, stand, or turn to a random angle, and
 * how long. Kind 0x2A can also run in a circle, when it is near its home point. */
void func_80103ED0(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *waits;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_80113A18;
        runChances = D_80113A38;
        waits = D_80113A48;
    } else {
        choices = D_80113A08;
        runChances = D_80113A28;
        waits = D_80113A48;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_801054AC(actor, 2);
        } else {
            actor->action = func_8010546C(actor->kind);
            actor->speed = func_801054AC(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010545C(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_801054AC(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010546C(actor->kind);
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
void func_801040F8(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_801054FC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
void func_80104298(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Townsperson wander step 4: walks in a tight circle until the time is up (then step 1). With the player
   just ahead it saves the step and animation, stops and goes to step 6. */
void func_801042C0(struct ACTOR_WORK *actor) {
    u16 timer;
    u8 step;

    if (func_801054FC(actor, 0x40, 0x64) & 0xFF) {
        step = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) step;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = func_8010545C(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading(actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void func_80104368(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = actor->x366;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void func_801043CC(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010546C(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act4(u8 *actor) {
    D_80113A58[actor[0x34b]](actor);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void func_80104458(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010545C(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void func_80104544(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_801053BC(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = func_8010545C(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void func_80104618(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = func_8010545C(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u8 *, 0x34B) = 3U;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, s8 *, 0xAC) = func_8010545C(M2C_FIELD(actor, u8 *, 2));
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
u8 func_801046BC(NpcActor *arg) {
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

u8 func_801046BC(NpcActor *actor);

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void func_80104740(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_801046BC(actor)) {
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
    D_80113A68[actor[0x34b]](actor);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void func_80104840(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010545C(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void func_8010492C(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_801053BC(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = func_8010545C(actor[2]);
    }
}

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void func_80104A00(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_801046BC(actor)) {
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
    D_80113A74[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void func_80104B00(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_801054FC((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010545C(actor->kind);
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
void func_80104C54(StageNpc *npc) {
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
void func_80104CA4(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010545C(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act7(u8 *actor) {
    D_80113A8C[actor[0x34b]](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(void *, void *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Talk with a camera shot, first step: puts the player in action 0x10, aims the camera at
 * the speaker and works out the turn rate toward the player. */
void func_80104D44(NpcActor *actor) {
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
    actor->action = func_8010545C(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

/* Talk with a camera shot, step 1: faces the player and starts the message once the
 * camera has stopped moving. */
void func_80104EA4(ACTOR_WORK *work) {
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
void func_80104F2C(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = func_8010545C(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void func_80104FE4(void *actor_ptr) {
    u8 *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor[0x34B]--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void func_8010503C(ACTOR_WORK *actor) {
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
    D_80113AA0[actor[0x34b]](actor);
}

/* Talk with animation 8, first step: starts the animation and the message and keeps the
 * facing and animation to return to. */
void func_8010514C(NpcActor *actor) {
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
void func_80105234(ACTOR_WORK *actor) {
    actor->x56 = (actor->x56 + Vec_turn_step(&actor->x14, &Player_work.x14, actor->x56, actor->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->xAC = 9;
        actor->x348 &= ~4;
        actor->x34B++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void func_801052B4(void *actor) {
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x34C), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E));
    if ((M2C_FIELD(actor, s8 *, 0xA7) < 0) && ((turn << 0x10) == 0)) {
        M2C_FIELD(actor, u8 *, 0xAC) = func_8010545C(M2C_FIELD(actor, u8 *, 2));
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
void func_80105354(UpdateActor *actor) {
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
s32 func_801053BC(u8 kind) {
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
s32 func_8010545C(u8 kind) {
    return kind == 0x11;
}

/* Returns the number of the walk animation: 0 for kinds 0x39, 0x4C and 0x4D and 1 for others. */
s32 func_8010546C(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_801137F8[];
/* Returns a speed for the actor's kind: mode 1 is the walking speed from a table, any
 * other mode a faster (running) speed. */
s32 func_801054AC(void *obj, s32 mode) {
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
    return D_801137F8[actor->kind];
}

/* Tells whether the player is within `range` in x and in z of the point `ahead` in front
 * of the actor. Both are in whole position units; ahead 0 is the actor's own position. */
s32 func_801054FC(ACTOR_WORK *actor, s16 ahead, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, actor->x56, ahead << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (actor->x14 + ox - Player_work.x14);
    dz = range + (actor->x18 + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

#include "stage_vec_801055a4.h"

/* Actor 8 mode 0 action 0: sets up one of the two targets by variant (position and size) and gives it
   a small object 0x1F. */
void func_801055A4(u8 *actor) {
    Extra801055A4 *extra = (Extra801055A4 *)(actor + 0x348);
    u8 *obj;

    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s16 *)(actor + 0x18) = 0x328;
    *(s16 *)(actor + 0x14) = (actor[3] ^ 1) << 8;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0xF] = 0;
    extra->x = 0;
    *(s16 *)(actor + 0x56) = 0x400;
    extra->y = 0x400;
    extra->z = 0;
    if (actor[3] == 0) {
        *(s32 *)(actor + 0x158) = 0x05000500;
        *(s32 *)(actor + 0x15C) = 0x500;
        *(s16 *)(actor + 0x16) = -0x64;
    } else {
        *(s32 *)(actor + 0x158) = 0x03000300;
        *(s32 *)(actor + 0x15C) = 0x300;
        *(s16 *)(actor + 0x16) = -0x96;
    }
    *(Vec801055A4 *)(actor + 0x2C) = *(Vec801055A4 *)(actor + 0x14);
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
    Obj_anim_set(actor, 0, 0);
    obj = Small_obj_alloc();
    if (obj != 0) {
        obj[0] = 1;
        obj[2] = 0x1F;
        *(u8 **)(obj + 0x44) = actor;
    }
    extra->count = 0;
    actor[9]++;
}

typedef struct { s16 x, y, z, pad; } Vec_80105718;
typedef struct { s32 x, y, z, pad; } Fixed_80105718;

typedef struct {
    Vec_80105718 aim;
    s32 hit;
} Body_80105718;

typedef struct {
    u8 pad00;
    u8 area;
    u8 pad02;
    u8 kind;
    u8 pad04[9];
    s8 flinch;
    s8 count;
    s8 side;
    u8 pad10[4];
    Vec_80105718 pos;
    Fixed_80105718 fixed;
    Vec_80105718 lastPos;
    Fixed_80105718 lastFixed;
    u8 pad44[0x10];
    Vec_80105718 rot;
    Vec_80105718 lastRot;
    u8 pad64[0x348 - 0x64];
    Body_80105718 body;
} Actor_80105718;

/* A target of the ball game. In scene step 5 it goes round an oval track. A hit shakes it and changes the
   score: variant 0 adds 1 plus the bonus byte; variant 1 takes that away (to 0 when under 2). */
void func_80105718(void *arg) {
    extern u8 Scene_step;
    extern u8 D_800C4C53;
    extern s32 rcos(s32);
    extern s32 rsin(s32);
    extern void Hit_sphere_add();
    Actor_80105718 *actor = arg;
    Body_80105718 *body;
    Vec_80105718 pos;

    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastRot = actor->rot;
    body = &actor->body;
    if (Scene_step == 5) {
        switch (actor->side) {
        case 0:
            actor->pos.x -= 0xA;
            if (actor->pos.x < -0x100) {
                actor->count = 0;
                actor->side++;
            }
            break;
        case 1:
            actor->count++;
            actor->pos.x = ((rcos((actor->count + 8) << 7) * 40) >> 12) - 0x100;
            actor->pos.z = ((rsin((actor->count + 8) << 7) * 40) >> 12) + 0x300;
            body->aim.y -= 0x80;
            if (actor->count >= 0x10) {
                body->aim.y = 0xC00;
                actor->pos.z = 0x2D8;
                actor->side++;
            }
            break;
        case 2:
            actor->pos.x += 0xA;
            if (actor->pos.x > 0x100) {
                actor->count = 0;
                actor->side++;
            }
            break;
        case 3:
            actor->count++;
            actor->pos.x = ((rcos((actor->count + 0x18) << 7) * 40) >> 12) + 0x100;
            actor->pos.z = ((rsin((actor->count + 0x18) << 7) * 40) >> 12) + 0x300;
            body->aim.y -= 0x80;
            if (actor->count >= 0x10) {
                body->aim.y = 0x400;
                actor->pos.z = 0x328;
                actor->side = 0;
            }
            break;
        }
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->rot = body->aim;
        if (actor->flinch != 0) {
            actor->flinch--;
            if (actor->flinch & 1) {
                actor->rot.y = (u16)actor->rot.y + 0x100 + (actor->kind ^ 1) * 0x30;
            } else {
                actor->rot.y = (u16)actor->rot.y - 0x100 - (actor->kind ^ 1) * 0x30;
            }
        }
        if (body->hit & 0x08000000) {
            if (actor->kind == 0) {
                u8 *count = &D_800C4C52;
                s32 next = *count + 1;

                *count = D_800C4C53 + next;
            } else {
                u8 *count = &D_800C4C52;

                if (*count < 2) {
                    *count = 0;
                } else {
                    s32 next = *count - 1;

                    *count = next - D_800C4C53;
                }
            }
            actor->flinch = 0x10;
        }
    } else {
        actor->flinch = 0;
        actor->rot = body->aim;
    }
    pos = actor->pos;
    pos.y -= 0x28;
    Hit_sphere_add(&pos, 0x4B, 0, 0x8000, actor->area, &body->hit, 0x04800000, 0, 0x80);
    body->hit = 0;
    Obj_anim_step((void *)actor);
    Shadow_queue_obj((void *)actor, 0x50, 0x200, 0);
}

/* Runs the routine for the action byte. */
void Actor08_mode0(u8 *obj) {
    D_80113AAC[obj[0x9]](obj);
}

/* Adds the bonus ball's hit sphere and clears the hit bits read since the last frame. */
void func_80105B9C(u8 *actor, u8 *work) {
    ActorVector pos;

    pos = *(ActorVector *)(actor + 0x14);
    pos.y -= 0x1E;
    Hit_sphere_add(&pos, 0x1E, 0, 0x8000, actor[1], work + 8, 0x0C800000, 0x800000, 0x80);
    *(s32 *)(work + 8) = 0;
}

#include "stage_vec_105c2c.h"
void Obj_anim_set();

/* Actor 8 mode 1 action 0: sets up the bonus ball, which comes in place of every fifth ball. */
void func_80105C2C(u8 *actor) {
    *(s16 *)(actor + 0x14) = 0x1F4;
    *(s16 *)(actor + 0x16) = -1;
    *(s16 *)(actor + 0x18) = -0xA0;
    *(s32 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0x400;
    actor[3] = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 2;
    *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
    *(SVec105C2C *)(actor + 0x2C) = *(SVec105C2C *)(actor + 0x14);
    *(SVec105C2C *)(actor + 0x5C) = *(SVec105C2C *)(actor + 0x54);
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    Obj_anim_set(actor, 0, 0);
    *(s32 *)(actor + 0x350) = 0;
    actor[9]++;
}

#include "stage_w5_copy_80105d54.h"
u8 *Shot_alloc();
s32 rcos(s32);
s32 rsin(s32);
extern u8 D_800C4C53;
void func_80105B9C(u8 *, u8 *);
extern s32 Scene_cue_time[];

/* The bonus ball rolls along x to 0 and waits. When hit bit 0x20000000 comes (the kick) it flies off on the
   line between it and the player, the bonus byte is set to 1 (each hit then counts one more) and a shot
   0x21, the next ordinary ball, is made. */
void func_80105D54(u8 *actor) {
    u8 *work;
    u8 *shot;
    s32 angle;

    work = actor + 0x348;
    *(Pair_80105D54 *)(actor + 0x2C) = *(Pair_80105D54 *)(actor + 0x14);
    *(Rect_80105D54 *)(actor + 0x34) = *(Rect_80105D54 *)(actor + 0x1C);
    *(Pair_80105D54 *)(actor + 0x5C) = *(Pair_80105D54 *)(actor + 0x54);
    if (*(s32 *)(actor + 0x350) & 0x20000000) {
        Sound_call2(0x160, (s16 *)(actor + 0x14));
        Scene_cue_time[0]++;
        shot = Shot_alloc();
        if (shot != NULL) {
            shot[0] = 1;
            shot[2] = 0x21;
        }
        angle = Vec_heading((s16 *)(actor + 0x14), &Player_pos);
        D_800C4C53 = 1;
        *(s16 *)(actor + 0x44) = (u32)(rsin(angle) * 0x19) >> 11;
        *(s16 *)(actor + 0x46) = -0x10;
        *(s16 *)(actor + 0x48) = (u32)(rcos(angle) * 0xF) >> 9;
        actor[9]++;
    } else if (*(s16 *)(actor + 0x14) > 0) {
        *(s16 *)(actor + 0x14) -= 0x14;
    } else {
        *(s16 *)(actor + 0x14) = 0;
    }
    ((Actor_80105D54 *)actor)->fx = ((Actor_80105D54 *)actor)->x << 16;
    ((Actor_80105D54 *)actor)->fz = ((Actor_80105D54 *)actor)->z << 16;
    ((Actor_80105D54 *)actor)->fy = ((Actor_80105D54 *)actor)->y << 16;
    func_80105B9C(actor, work);
    Obj_anim_step((UpdateActor *)actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
}

#include "stage_w6_move.h"
void Obj_anim_step_pose(u8 *);
void Obj_model_build_yaw(u8 *);
void Obj_pose_unpack(u8 *);

/* The bonus ball in flight. At z 0x400 or on hit bit 0x04000000 (guess: a target was hit) it gets a new speed
   that sends it sideways and up. */
void func_80105F1C(u8 *actor) {
    u8 *work = actor + 0x348;
    s16 *pos = (s16 *)(actor + 0x14);

    *(W6SVec *)(actor + 0x2C) = *(W6SVec *)(actor + 0x14);
    *(W6LVec *)(actor + 0x34) = *(W6LVec *)(actor + 0x1C);
    *(W6SVec *)(actor + 0x5C) = *(W6SVec *)(actor + 0x54);
    pos[0] += *(u16 *)(actor + 0x44);
    pos[1] += *(u16 *)(actor + 0x46);
    pos[2] += *(u16 *)(actor + 0x48);
    *(s32 *)(actor + 0x1C) = pos[0] << 16;
    *(s32 *)(actor + 0x20) = pos[1] << 16;
    *(s32 *)(actor + 0x24) = pos[2] << 16;
    if (*(s16 *)(actor + 0x18) >= 0x400 || (*(s32 *)(actor + 0x350) & 0x04000000)) {
        if (*(s32 *)(actor + 0x350) & 0x04000000) {
            Sound_call2(0x162, pos);
        } else {
            Sound_call2(0x161, pos);
        }
        if (*(s16 *)(actor + 0x44) < 0) {
            *(s16 *)(actor + 0x44) = -0x50;
        } else {
            *(s16 *)(actor + 0x44) = 0x50;
        }
        *(s16 *)(actor + 0x48) = 0;
        *(s16 *)(actor + 0x46) = -0x3C;
        actor[9]++;
    } else {
        func_80105B9C(actor, work);
    }
    *(u16 *)(actor + 0x58) += 0x400;
    Obj_anim_step_pose(actor);
    Obj_pose_unpack(actor);
    *(u16 *)0x1F80012C = *(u16 *)(actor + 0x58);
    Obj_model_build_yaw(actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
}

void Actor_free(void *actor);

#define actor ((UpdateActor *)arg0)
/* The bonus ball after bouncing off: flies on, spinning, and is freed once above y -600 (up is negative). */
void func_801060C0(u8 *arg0)
{

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->pos.x += actor->forward;
    actor->pos.y += actor->rise;
    actor->pos.z += *(s16 *)(arg0 + 0x48);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (actor->pos.y < -0x257) {
        Actor_free(actor);
    } else {
        if (actor->forward > 0) {
            actor->rot.x += 0x400;
        } else {
            actor->rot.x -= 0x400;
        }
        Obj_anim_step_pose(arg0);
        Obj_pose_unpack(arg0);
        *(u16 *)0x1F800128 = actor->rot.x;
        Obj_model_build_yaw(arg0);
        Shadow_queue_obj(actor, 0x28, 0x200, 0);
    }
}
#undef actor

/* Runs the routine for the action byte. */
void Actor08_mode1(u8 *obj) {
    D_80113AB4[obj[0x9]](obj);
}

#include "stage_vec_80106254.h"
/* Actor 8 mode 2 action 0: sets up a crossing target at a random side, moving toward the other. */
void func_80106254(u8 *actor) {
    u8 *work;
    u8 *obj;

    actor[0] |= 2;
    actor[3] = 0;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    work = actor + 0x348;
    if (rand() & 1) {
        *(s16 *)(actor + 0x14) = 0x2BC;
        *(s16 *)(actor + 0x44) = -0x1E;
        *(s16 *)(actor + 0x56) = 0x400;
    } else {
        *(s16 *)(actor + 0x14) = -0x2BC;
        *(s16 *)(actor + 0x44) = 0x1E;
        *(s16 *)(actor + 0x56) = 0xC00;
    }
    *(s16 *)(actor + 0x16) = -1;
    *(s16 *)(actor + 0x18) = 0x258;
    *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
    *(s16 *)(work + 0) = 0;
    *(s16 *)(work + 2) = *(u16 *)(actor + 0x56);
    *(s16 *)(work + 4) = 0;
    *(s32 *)(actor + 0x15C) = 0x500;
    *(s32 *)(actor + 0x158) = 0x5000500;
    *(s16 *)(actor + 0x16) = -0x64;
    *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
    *(StageVec80106254 *)(actor + 0x2C) = *(StageVec80106254 *)(actor + 0x14);
    *(StageVec80106254 *)(actor + 0x5C) = *(StageVec80106254 *)(actor + 0x54);
    *(s16 *)(actor + 0x15E) = 0x4210;
    Obj_anim_set(actor, 0, 0);
    obj = Small_obj_alloc();
    if (obj != NULL) {
        obj[0] = 1;
        obj[2] = 0x1F;
        *(u8 **)(obj + 0x44) = actor;
        obj[3] = 0;
    }
    *(s32 *)(work + 8) = 0;
    actor[9]++;
}

#include "stage_bolt_80106428.h"

extern u8 Scene_step;

/* The crossing target: in scene step 5 it flashes and moves along x until it is off the far side. A hit
   adds 2 plus the bonus byte to the score and shakes it. */
void func_80106428(UpdateActor *actor) {
    Body_80106428 *body;
    ActorVector pos;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    body = &((Actor_80106428 *)actor)->body;
    if (Scene_step == 5) {
        if (D_800C4C54 & 4) {
            actor->x15E = 0x4210;
        } else {
            actor->x15E = 0x7FFF;
        }
        actor->pos.x += actor->forward;
        if (actor->forward < 0) {
            if (actor->pos.x < -0x2BB) {
                Actor_free(actor);
                return;
            }
        } else if (actor->pos.x >= 0x2BC) {
            Actor_free(actor);
            return;
        }
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->fixed.y = actor->pos.y << 16;
        *(Aim_80106428 *)&actor->rot = body->aim;
        if (*(s8 *)&actor->options != 0) {
            actor->options--;
            if (actor->options & 1) {
                actor->rot.y = *(u16 *)&actor->rot.y + 0x100 + (((u8 *)actor)[3] ^ 1) * 0x30;
            } else {
                actor->rot.y = *(u16 *)&actor->rot.y - 0x100 - (((u8 *)actor)[3] ^ 1) * 0x30;
            }
        }
        if (body->hit & 0x08000000) {
            u8 *count = &D_800C4C52;

            s32 next = *count + 2;

            *count = D_800C4C53 + next;
            actor->options = 0x10;
        }
    } else {
        actor->options = 0;
        *(Aim_80106428 *)&actor->rot = ((Actor_80106428 *)actor)->body.aim;
    }
    pos = actor->pos;
    pos.y -= 0x14;
    Hit_sphere_add(&pos, 0x4B, 0, 0x8000, ((u8 *)actor)[1], &body->hit, 0x04800000, 0, 0x80);
    body->hit = 0;
    Obj_anim_step(actor);
    Shadow_queue_obj(actor, 0x50, 0x200, 0);
}

/* Runs the routine for the action byte. */
void Actor08_mode2(u8 *obj) {
    D_80113AC4[obj[0x9]](obj);
}

extern u8 Scene_step;
extern s32 (*Actor08_mode_tbl[])();

/* Entry of actor 8: runs the mode, and frees the actor in scene step 0xB. */
void Actor08_main(void *actor) {
    if (Scene_step == 0xB) {
        Actor_free(actor);
        return;
    }
    Actor08_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
}

extern void (*D_80113AD8[])(UpdateActor *);

/* Actor kind 0x10, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80113AD8[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 D_80113AE8[];
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void func_8010683C(UpdateActor *actor) {
    s16 floorY;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80113AE8;
    floorY = func_80048E6C(&actor->flags);
    actor->pos.y = floorY;
    actor->fixed.y = floorY << 0x10;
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

void func_8010683C(UpdateActor *);
void func_80107028(UpdateActor *, s32);
void func_80107008(UpdateActor *, s32);
u8 func_801071F4(FlyingActor *actor, u32 *height);
void func_80106EB8(UpdateActor *, u32);
void func_80106F40(UpdateActor *);
void func_80107180(UpdateActor *, u32);

/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void func_80106910(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010683C, func_80107028, func_80107008,
                         func_801071F4, func_80106EB8, func_80106F40,
                         func_80107180);
}

s32 func_80107050(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void func_80106D50(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010683C, func_80107050, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void func_80106EB8(UpdateActor *actor, u32 contactBits) {
    u8 *bytes = (u8 *)actor;
    s32 contact = contactBits;
    u8 *state = bytes + 0x348;
    s32 rate = M2C_FIELD(bytes, u16 *, 0x362);

    if (contact == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        contact >>= 0xC;
        if (contact & 1) {
            rate = 0x10;
        }
        if (contact & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(state, s16 *, 0x18) = 0;
    M2C_FIELD(state, s16 *, 0x1A) = rate;
    M2C_FIELD(state, s16 *, 0x1C) = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Picks the mode by the distance to the player: under 400 mode 4; under 600 mode 3 (animation 2, parts 1
 * and 2 hidden); farther, back to mode 1 if in neither 1 nor 2. */
void func_80106F40(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            func_80107028(actor, 0);
            func_80107008(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        func_80107028(actor, 0);
        func_80107008(actor, 1);
    }
}

/* Shows (flag nonzero) or hides model part 3: writes its shown byte at 0x107. */
void func_80107008(UpdateActor *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    hidden = -1;
    *(s8 *)((u8 *)actor + 0x107) = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void func_80107028(UpdateActor *actor, s32 shown) {
    if (shown & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80118518;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 func_80107050(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80118518.x = actor->head.x;
        D_80118518.y = actor->head.y - 0x20;
        D_80118518.z = actor->head.z;
        Camera_shot_start(&D_80118518, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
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
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void func_80107180(UpdateActor * actor, u32 contact) {
    ENEMY_WORK * work = (ENEMY_WORK *)actor;
    s32 blocked = (s32)contact;
    if (blocked) {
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

/* One frame of motion: moves by the forward and vertical speeds. Outside the map grid the actor is freed
 * and 1 is returned; else the map test runs, its contact bits go to the argument and 0 is returned. */
u8 func_801071F4(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *contact = func_8004B414(actor);
    return 0;
}

/* No caller or table entry was found. Adds 4 to the vertical speed (down) and tips the actor forward by
 * 0x20 up to a quarter turn, then steps the pose and rebuilds the model. It does not move it. */
void func_80107264(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80113AE0[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void func_801072C8(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80113AE0[actor[8]](actor);
}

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

/* Take-off for good: runs the setup, starts animation 3 at a random step (0 to 3), changes which model
 * parts show, lifts the actor 0x50, gives it an upward speed, plays sound 0x109 and goes to the next mode. */
void func_80107364(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))func_8010683C)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))func_80107028)(actor, 1);
    ((void (*)(void *, s32))func_80107008)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Climbs away: the upward speed grows by 0x10 each frame, and the actor is freed once it is more than
 * 2000 above the floor. The comparison is unsigned, so a y of 0 or more may also pass it. */
void func_801073F8(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!func_801071F4(actor, &height)) {
        Obj_anim_step(actor);
    }
}

extern void (*Actor13_r2_mode_tbl[])(AnimActor *);

/* Entry, once a frame: keeps the last position and angles, runs the mode (byte 8), queues the
   shadow and steps the animation (not on the first frame). */
void Actor13_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor13_r2_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

M2C_UNK func_80107620(void *);

/* Sets the actor up, waits for the screen fade to end, shows message 3 and walks forward. The walk
   starts on the frame the wait begins and nothing here stops it. */
void Actor13_r2_mode0(void *actor) {
    u8 action;

    action = M2C_FIELD(actor, u8 *, 9);
    switch (action) {                              /* irregular */
    case 0:
        func_80107620(actor);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        return;
    case 1:
        if (Screen_fade_state == 0) {
            MojiTaskExec2(0, 3);
            M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(actor, 0x90, 0, 0);
        return;
    }
}

/* Sets up the actor: model, size, the height of the floor under it and animation 2. */
M2C_UNK func_80107620(void *arg) {
    u8 *actor = arg;
    s16 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    Obj_anim_set(actor, 2, 0);
    actor[0xA] = 0;
}

extern void (*Actor1B_r1_mode_tbl[])(AnimActor *);

/* Entry, once a frame: keeps the last position and angles, runs the mode (byte 8), queues the
   shadow and steps the animation (not on the first frame). */
void Actor1B_r1_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor1B_r1_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

RODATA_FILE(02);
typedef struct {
    u8 pad00[4];
    u8 active;
    u8 pad05[3];
    u8 routine, step, phase, x0B;
    s8 timer;
    u8 x0D, x0E, x0F;
    u8 pad10[4];
    s16 pos[4];
    u8 pad1C[0x3A];
    s16 heading;
    u8 pad58[0xC];
    s16 turnRate;
} Actor_801077AC;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 routine, step;
    u8 pad0A[2];
    s32 state;
    u8 pad10[4];
    s16 pos[4];
    u8 pad1C[0x3A];
    s16 heading;
    u8 pad58[0x3D0];
    s32 fixedX, fixedY, fixedZ, fixedPad;
    s16 x, y, z, pad;
    s16 pad440;
    s16 targetHeading;
    u8 pad444[4];
    u8 walkSpeed;
} Player_801077AC;

typedef struct {
    u8 pad00[0x10];
    s32 eyeX, eyeY, eyeZ;
    u8 pad1C[0x24];
    s32 lookX, lookY, lookZ;
} Camera_801077AC;

/* A talk scene run by the actor: places the player, turns the two to each other, walks and talks. At the
   end sets flag 0x234 and sets byte 4 (routine) to 0 and byte 0xC to 0x2C. */
void Actor1B_r1_mode0(void *arg) {
    extern u8 D_800BC730[];
    void func_80042314();
    void func_80107AE4();
    Actor_801077AC *actor = arg;
    Camera_801077AC *camera = (Camera_801077AC *)D_800BC730;
    Player_801077AC *player = (Player_801077AC *)&Player_work;
    u16 turn, playerTurn;

    switch (actor->step) {
    case 0:
        func_80107AE4((void *)actor);
        Sce_camera_start(0, 0, 0);
        camera->eyeX = 0xFF6D0000;
        camera->eyeY = 0xFF200000;
        camera->eyeZ = 0x018A0000;
        camera->lookX = 0x06F20000;
        camera->lookY = 0x00B60000;
        camera->lookZ = 0x02000000;
        actor->step++;
        break;
    case 1:
        if (func_80042238(player) != 0) {
            player->routine = 3;
            player->step = 0;
            player->state = 0;
            actor->step++;
        }
        break;
    case 2:
        player->walkSpeed = 0x30;
        player->x = 0x64;
        player->y = -1;
        player->z = -0xDE;
        player->targetHeading = 0x800;
        player->fixedX = player->x << 16;
        player->fixedY = player->y << 16;
        player->fixedZ = player->z << 16;
        actor->step++;
    case 3:
        if (Screen_fade_state == 0) {
            Obj_anim_set(actor, 1, 0);
            actor->phase = 0;
            actor->step++;
        }
        break;
    case 4:
        turn = Vec_turn_step(actor->pos, player->pos, actor->heading, actor->turnRate);
        actor->heading = (actor->heading + turn) & 0xFFF;
        playerTurn = Vec_turn_step(player->pos, actor->pos, player->heading, actor->turnRate);
        player->targetHeading = (player->heading + playerTurn) & 0xFFF;
        if (turn + playerTurn == 0) {
            MojiTaskExec2(0, 0x2A);
            Obj_anim_set(actor, 2, 0);
            actor->phase = 0;
            actor->timer = 0x28;
            actor->step++;
        }
        break;
    case 5:
        Obj_move_by_heading(actor, 0x80, 0, 0);
        if (--actor->timer == 0) {
            Obj_anim_set(actor, 0, 0);
            actor->phase = 0;
            actor->step++;
        }
        break;
    case 6:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            MojiTaskExec2(0, 0x2B);
            Obj_anim_set(actor, 8, 0);
            camera->eyeX = 0;
            camera->eyeY = 0xFF9C0000;
            camera->eyeZ = 0;
            camera->lookX = 0x0EEE0000;
            camera->lookY = 0x00300000;
            camera->lookZ = 0x00FA0000;
            player->flags &= 0xFD;
            actor->phase = 0;
            actor->step++;
        }
        break;
    case 7:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Camera_mode = 1;
            Camera_reset();
            func_80042314((void *)player);
            player->flags |= 2;
            actor->active = 0;
            actor->timer = 0x2C;
            actor->x0D = 0;
            actor->x0E = 0;
            actor->x0F = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->phase = 0;
            actor->x0B = 0;
            Sce_flag_on(0x234);
            Sce_flag_pick_2E0(0x2E9);
        }
        break;
    }
}

/* Sets up the actor: model, size, the height of the floor under it and animation 0. */
void func_80107AE4(u8 *actor) {
    s16 floor;

    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    M2C_FIELD(actor, u8 *, 0) |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(actor, s32 *, 0x78) = 0;
    floor = func_80048E6C(actor);
    M2C_FIELD(actor, s16 *, 0x16) = floor;
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (floor << 0x10);
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Frame routine of actor kind 0x4E: keeps last frame's positions and angles, runs the
 * routine of its mode, draws the shadow and steps the animation. The first frame only
 * counts itself and does not animate. */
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

/* Init: 100 above the floor, keeps that start point at 0x364, forward speed 0x10, random turn rate
 * (-8 to 7) and a random time (1 to 127 frames) to wander. */
void Actor4E_init(u8 *actor) {
    s32 startY;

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
    startY = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = startY;
    *(s32 *)(actor + 0x20) = startY << 16;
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

void func_80107EC8(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_80107EC8(actor);
}

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_mode3(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *home = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, home, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_80107FA4((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_80107EC8((void *)work);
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

/* Trap mode 2: frees the actor. */
void Actor4E_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void func_80107EC8(SpinningActor *obj) {
    extern u16 D_80113B0C[];
#define actor ((Actor_8010E820 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))func_80048DAC)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))func_80048E6C)(actor);
    bob = D_80113B0C[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + bob;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + bob;
            actor->rise = 0x10;
        } else {
            actor->y += bob;
        }
    }
}
#undef actor

#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void func_80107FA4(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

extern u8 Actor_pool[];

/* Returns the first live actor of kind 0x50. With none it returns the address past the last record. */
u8 *func_80107FF8(void) {
    u8 *obj = Actor_pool;
    s32 i;

    for (i = 0; i < 0x10; i++, obj += 0x3C0) {
        if (*(s8 *)obj != 0 && obj[2] == 0x50) {
            break;
        }
    }
    return obj;
}

#include "stage_blink_step_80108180.h"
extern BlinkStep80108180 D_80113B1C[];
extern u8 D_80113B24[];

/* Sets up the actor and starts the first entry of its table of animations and times. */
void Actor4A_r1_init(UpdateActor *actor) {
    u8 *bytes = (u8 *)actor;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(bytes + 0x64) = 0;
    *(s16 *)(bytes + 0x5C) = 0;
    actor->rot.x = 0;
    *(s32 *)(bytes + 0x58) = 0;
    *(s32 *)(bytes + 0x60) = 0;
    *(s32 *)(bytes + 0x44) = 0;
    *(s32 *)(bytes + 0x48) = 0;
    *(s32 *)(bytes + 0x64) = 0;
    *(s32 *)(bytes + 0x70) = 0;
    *(s32 *)(bytes + 0x74) = 0;
    *(s32 *)(bytes + 0x158) = 0x02000200;
    *(s32 *)(bytes + 0x15C) = 0x42100200;
    actor->prevRot = actor->rot;
    actor->prevPos = actor->pos;
    bytes[0x35A] = 0;
    actor->fixed.x = actor->prevFixed.x = actor->pos.x << 16;
    actor->fixed.z = actor->prevFixed.z = actor->pos.z << 16;
    actor->fixed.y = actor->prevFixed.y = actor->pos.y << 16;
    bytes[0x358] = D_80113B1C[0].frame;
    bytes[0x359] = D_80113B1C[bytes[0x35A]].time;
    Obj_anim_set(actor, bytes[0x358], 0);
    *(s32 *)(bytes + 0x78) = 0;
    *(u8 **)(bytes + 0x10) = D_80113B24;
    *(s32 *)(bytes + 0x348) = 0;
    actor->routine++;
}

extern u8 *Scene_actors;
extern u8 *D_800C4C70;

/* Plays through the animation table. When the player examines the actor: a message with flag 0x36,
   else scene 0x57 with flag 0x549, else the talk action. */
void Actor4A_r1_act0(u8 *work) {
    if (*(u8 **)&Player_examine_obj == work) {
        if (Sce_flag_test(0x36) != 0) {
            func_80063BC8(work + 0x14, 0, 0, 0x1A);
        } else if (Sce_flag_test(0x549) != 0) {
            Sce_event_start(0x57);
            Scene_actors = work;
            D_800C4C70 = func_80107FF8();
            work[9] = 2;
        } else {
            Player_status_flag |= 0x40;
            work[9]++;
        }
    } else {
        if (work[0x359] == 0) {
            work[0x35A]++;
            if (D_80113B1C[work[0x35A]].frame == 0xFF) {
                work[0x35A] = 0;
            }
            work[0x358] = D_80113B1C[work[0x35A]].frame;
            work[0x359] = D_80113B1C[work[0x35A]].time;
            Obj_anim_set(work, work[0x358], 0);
        } else {
            work[0x359]--;
            Obj_anim_step((UpdateActor *)work);
        }
        func_80051B68((UpdateActor *)work, 1, -1, 0);
    }
}

/* Talk: aims a camera shot beside the actor of kind 0x50, hides the player and this actor, shows message
   0x14, then puts them back and returns to action 0. */
void Actor4A_r1_act1(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 shotPos[3];
    s32 mask;

    switch (actor[0xA]) {
    case 0: {
        u8 *other = func_80107FF8();

        shotPos[0] = *(s16 *)(other + 0x14) + 0x20;
        shotPos[1] = *(s16 *)(other + 0x16) - 0x79;
        shotPos[2] = *(s16 *)(other + 0x18) + 0x18;
        Camera_shot_start((ActorFixed *)shotPos, 0x107, *(s16 *)(other + 0x56) - 0x800, 0x12);
        mask = ~2;
        player[0] &= mask;
        actor[0] &= mask;
        actor[0xA]++;
        break;
    }
    case 1:
        if (Camera_in_move() == 0) {
            func_80063BC8(actor + 0x14, 1, 0, 0x14);
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            player[0] |= 2;
            actor[0] |= 2;
            actor[0xA]++;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_status_flag &= 0xBF;
            actor[0x35A] = 0;
            actor[0x358] = D_80113B1C[0].frame;
            actor[0x359] = D_80113B1C[actor[0x35A]].time;
            Obj_anim_set(actor, actor[0x358], 0);
            actor[0xA] = 0;
            actor[9]--;
        }
        break;
    }
}

/* Action driven by scene 0x57, which writes these fields: moves at the speed at 0x44 on the floor,
   and changes to the animation in byte 0xD when byte 0xE is set. */
void Actor4A_r1_act2(u8 *actor) {
    s16 speed;
    s16 floor;

    speed = M2C_FIELD(actor, s16 *, 0x44);
    if (speed != 0) {
        Obj_move_by_heading(actor, speed, 0, 0);
        floor = func_80048E6C(actor);
        M2C_FIELD(actor, s16 *, 0x16) = floor;
        M2C_FIELD(actor, s32 *, 0x20) = (s32) (floor << 0x10);
    }
    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        Obj_anim_step((UpdateActor *) actor);
        return;
    }
    Obj_anim_set(actor, (s32) M2C_FIELD(actor, s8 *, 0xD), 0);
    M2C_FIELD(actor, s8 *, 0xE) = 0;
}

/* Runs the routine for the action byte. */
void Actor4A_r1_play(u8 *obj) {
    Actor4A_r1_act_tbl[obj[0x9]](obj);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor4A_r1_free alone has 144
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
void Actor4A_r1_free(void) {
    ((void (*)())Actor_free)();
}

extern s32 (*Actor4A_r1_mode_tbl[])();

/* Entry of the actor: runs the mode and queues the shadow while flag bit 1 is set. */
void Actor4A_r1_main(UpdateActor *actor) {
    Actor4A_r1_mode_tbl[actor->routine]();
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x3C, 0x200, 0);
    }
}

extern s32 (*Actor62_mode_tbl[])();

/* Actor 0x62 each frame: keeps the last position and angles, runs the routine of its mode, steps
 * the animation (not on the frame byte 0xB is still 0), queues the shadow, and except in mode 7
 * queues it as a solid object. In play it keeps at +0x35C a point 30 above itself (reader not
 * found). Ends by clearing the hit word at +0x354. */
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

extern u8 D_80113B68[];
extern u8 D_80113B74[];
extern u16 D_80113B80[];
typedef struct { u8 b[8]; } Bytes8_8010876C;

/* Sets up the actor with the size picked by byte 0xE. Variant 0 starts in mode 1 (walk about), 1 in
   mode 3 (wait for the player to come near), 2 in mode 7 (run off) and hidden. */
void Actor62_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x15C) = D_80113B80[*(s8 *)(actor + 0xE)];
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(void **)(actor + 0x78) = D_80113B74;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(Bytes8_8010876C *)(actor + 0x36C) = *(Bytes8_8010876C *)(actor + 0x14);
    *(void **)(actor + 0x10) = D_80113B68;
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

/* Trap mode 2: frees the actor. */
void Actor62_free(void) {
    ((void (*)())Actor_free)();
}

s32 func_801093EC();
s32 func_801095A0();
void func_801094A4();
s32 Vec_distance();
void func_80109370();
void func_80109530();

typedef struct {
    u16 flags;
    s16 heading;
    s16 timer;
    s16 pad6;
    u32 distance;
    s32 hit;
    u8 pad10[0x24 - 0x10];
    s16 target[4];
} Walk_8010890C;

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
    Walk_8010890C walk;
} Actor_8010890C;

/* Mode 1: walks about, faster while the player is within 300, and heads home when farther than byte 0xD
   allows. Steps 2 and 3 pause; 10, 11 and 15 go home; 20 turns about. A hit goes to mode 6, being
   examined to mode 4.
   The countdown at the end of steps 3 and 15 is written twice for the match: the compiler folds the two
   copies into the later one. A shared copy or a third one in step 2 changes the bytes. */
void Actor62_play(Actor_8010890C *actor) {
    Walk_8010890C *walk = &actor->walk;
    s32 floor;
    s8 reach;
    s16 turn;

    if (actor->walk.hit & 0x20000000) {
        ((void (*)(s32))Sce_karma_add)(2);
        actor->routine = 6;
        actor->stage = 0;
        return;
    }
    if (((s32 (*)(void *))func_801093EC)(actor) != 0) {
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
        if ((u8)((s32 (*)(void *))func_801095A0)(actor) == 0) {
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
        ((void (*)(void *, s32))func_801094A4)(actor, floor);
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
        ((void (*)(void *, s32))func_80109370)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))func_80109530)(actor, floor);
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
        if ((u8)((s32 (*)(void *))func_801095A0)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))func_801094A4)(actor, ((s32 (*)(void *))func_8004B414)(actor));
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

/* Mode 3: waits for the player to come within 300, plays animation 4, then goes to mode 1. */
void Actor62_mode3(UpdateActor *actor) {
    u32 distance;
    s32 step;

    distance = Obj_distance(&Player_work, actor);
    step = actor->step;
    M2C_FIELD(actor, u32 *, 0x350) = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            Obj_anim_set(actor, 4, 0);
            actor->padA[1] = 0;
            actor->step += 1;
            return;
        }
        return;
    case 1:
        if (actor->seqCode < 0) {
            Obj_anim_set(actor, 0, 0);
            actor->routine = 1;
            actor->step = 0;
            actor->padA[1] = 0;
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

/* Mode 4, talk: shows the message numbered by byte 0xC, waits for it to close, then ends the
 * camera shot and gives the player control back before going to play. In stage 0x12, message 0,
 * when the low byte of Moji_flag is then 0, it takes steps 20 to 22 instead: the actor is hidden,
 * story flag 0x238 is set and the actor is freed. */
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

/* Mode 5: goes straight back to play (mode 1, action 0). What sets mode 5 is unknown. */
void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

M2C_UNK func_8004AC8C();

typedef struct { s16 x, y, z, pad; } Vec16_80108F00;
typedef struct { s32 x, y, z, pad; } Vec32_80108F00;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    s16 drag, x1E, x20;
    u8 pad22[2];
    Vec16_80108F00 start;
} Work_80108F00;

typedef struct {
    u8 pad0[8];
    u8 state, routine, padA, xB;
    u8 padC[8];
    Vec16_80108F00 pos;
    Vec32_80108F00 fixed;
    Vec16_80108F00 prevPos;
    Vec32_80108F00 prevFixed;
    s16 speed, rise, x48;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_80108F00 work;
} Actor_80108F00;

#define SET_ACTION_80108F00(a, n, f) ((void (*)(void *, s32, s32))Obj_anim_set)(a, n, f)

/* Mode 6, hurt: slides along the player's heading at speed 0x200, slowing by 0x18 each frame and
 * bouncing off walls, until the animation ends; then back to play. It is put back where it was
 * last frame when more than 0x1000 from its start point, and does not move at all while bit 25 of
 * the hit word is set. */
void Actor62_mode6(Actor_80108F00 *actor) {
    Work_80108F00 *work = &actor->work;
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
        SET_ACTION_80108F00(actor, 4, 0);
        actor->xB = 0;
        actor->routine++;
    case 1:
        if (work->flags & 0x2000000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            if (actor->action != 0) {
                SET_ACTION_80108F00(actor, 0, 0);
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
        ((void (*)(void *, s32))func_801094A4)(actor, hit);
        if (actor->animEnd < 0) {
            SET_ACTION_80108F00(actor, 0, 0);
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
#undef SET_ACTION_80108F00

s32 func_80042238();
void func_80042314();

typedef struct { s16 x, y, z, pad; } Vec16_8010912C;
typedef struct { s32 x, y, z, pad; } Vec32_8010912C;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[2];
    s32 xC;
    u8 pad10[4];
    Vec16_8010912C pos;
    Vec32_8010912C fixed;
    u8 pad2C[0x448 - 0x2C];
    u8 x448;
} Player_8010912C;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x24 - 6];
    Vec16_8010912C start;
} State_8010912C;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[0xA];
    Vec16_8010912C pos;
    Vec32_8010912C fixed;
    Vec16_8010912C prevPos;
    Vec32_8010912C prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x348 - 0x58];
    State_8010912C work;
} Actor_8010912C;

/* Mode 7: takes control of the player, shows message 5 after the screen fade, starts above the player and
   runs off; when the message has ended gives control back and sets story flag 0x239. */
void Actor62_mode7(Actor_8010912C *actor) {
    State_8010912C *work = &actor->work;
    Player_8010912C *player = (Player_8010912C *)&Player_work;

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
        ((void (*)(void *, s32))func_801094A4)(actor, ((s32 (*)(void *))func_8004B414)(actor));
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

/* Updates the turn added to the heading each walking frame: random when the map test hit nothing,
 * +0x10 for hit bits 0x500, reversed for 0xA00, else unchanged. */
void func_80109370(u8 *actor, s32 flags) {
    s32 rate = M2C_FIELD(actor, u16 *, 0x66);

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
    M2C_FIELD(actor, s16 *, 0x66) = rate;
}

typedef struct { s32 x, y, z; } LookTarget_801093EC;
extern LookTarget_801093EC D_80118528;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_801093EC;

/* When the player examines this actor: takes control, hides the player and aims a camera shot at the
   point at 0x180. Returns 1 then. */
s32 func_801093EC(u8 *actor) {
    u8 *target = (u8 *)Player_examine_obj;
    PlayerHead_801093EC *player = (PlayerHead_801093EC *)&Player_work;

    if (target == actor) {
        ((struct { NpcActor *p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_801093EC *)&Player_work)->state |= 0x40;
        D_80118528.x = *(s16 *)(target + 0x180);
        D_80118528.y = *(s16 *)(target + 0x182) - 0x20;
        D_80118528.z = *(s16 *)(target + 0x184);
        Camera_shot_start((void *)&D_80118528, 0x100, Vec_heading((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Lets the actor fall: adds 4 to the fall speed and moves it down, stopping at the floor. Map hit
 * bit 0x1000 puts it on the floor at once. */
void func_801094A4(u8 *actor, s32 hit) {
    s32 floor = func_80048E6C(actor);
    s32 speed, y;

    if (!(hit & 0x1000)) {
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

/* While the walk keeps hitting the map, counts those frames; past 60 it sets the target heading to
 * about the opposite one and sends the actor to step 20 to turn there. The count is not cleared by
 * frames without a hit. */
void func_80109530(BOSS_WORK *actor, s32 hit) {
    if (hit) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            actor->step = 0x14;
        }
    }
}

extern struct PL_WORK2 Player_work;
void Obj_anim_set(void *, s32, s32);
s32 Obj_aim_bearing_flags(void *, void *, s16 *, u8 *);
extern ActorVector Player_aim_point;

/* Returns 0 while the actor is held because the player is within 100 and not behind it: puts it back where it
   was last frame and after 61 frames sends it to step 0x14 to turn about. Else returns 1. */
s32 func_801095A0(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 held;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        Player_aim_point = *(ActorVector *)&Player_pos;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(Obj_aim_bearing_flags(actor, &Player_work, probe, hit) & 0x10)) {
            /* The player is not behind: go back to last frame's position, kept at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                Obj_anim_set(actor, 0, 0);
                actor->xB = 0;
            } else {
                held = actor->xB + 1;
                actor->xB = held;
                if (held >= 61) {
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

/* Entry: runs the mode routine. */
void Shot04_main(u8 *obj) {
    Shot04_mode_tbl[obj[0x8]](obj);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK func_8010A418(void *, s32);
extern s32 D_80113F40[];
extern HoverSpawn *D_80113F6C[];
extern s32 D_80113F98[];

/* Mode 0 of shot kind 0x04. Picks its route tables by byte 0xC, stands at the grid cell and quarter-
 * turn heading of its record (byte 0xD; a cell is 0x200) with the record's top speed, snaps to the
 * floor and pitches to the slope, scales its matrix to 1/8 and sets the model. */
void Shot04_init(HoverActor *shot) {
    s32 scale[4];

    shot->unkCC = D_80113F40[shot->type];
    shot->spawns = D_80113F6C[shot->type];
    shot->unkD4 = D_80113F98[shot->type];
    shot->flags |= 2;
    shot->pos.x = (shot->spawns[shot->index].x - 0x40) << 9;
    shot->pos.y = 0;
    shot->pos.z = (shot->spawns[shot->index].z - 0x40) << 9;
    shot->fpos.x = shot->pos.x << 16;
    shot->fpos.y = shot->pos.y << 16;
    shot->fpos.z = shot->pos.z << 16;
    shot->rot.x = 0;
    shot->rot.y = (shot->spawns[shot->index].flags & 0x30) << 6;
    shot->rot.z = 0;
    shot->unkD8 = shot->unkD9 = (shot->spawns[shot->index].flags & 0x30) >> 4;
    shot->prevFpos = shot->fpos;
    shot->prevPos = shot->pos;
    shot->prevRot = shot->rot;
    shot->vel.x = 0;
    shot->vel.y = 0;
    shot->vel.z = 0;
    shot->vel.pad = 0;
    shot->range = shot->spawns[shot->index].range << 4;
    shot->unkDB = 0;
    shot->unk78 = 0;
    shot->pos.y = func_8004920C(&shot->pos);
    func_8010A418(shot, 0x100);
    shot->fpos.y = shot->pos.y << 16;
    shot->home = shot->pos;
    RotMatrix(&shot->rot, shot->matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot->matrix, scale);
    shot->kind = shot->spawns[shot->index].kind;
    shot->colour = 0x808080;
    Obj_model_set((s32)shot, (s32)shot + 3);
    shot->unkE8 = 0;
    shot->unkE6 = 0;
    shot->sub = 0;
    shot->state++;
}

extern void (*Shot04_act_tbl[])(u8 *);
s32 func_8004920C();
M2C_UNK func_8010A418();

/* Mode 1: keeps the last place and angles, runs the action (byte 9), puts the shot on the floor,
 * pitches it to the slope, builds the matrix and adds it to the frame's solid objects. */
void Shot04_play(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    *(s16 *)(shot + 0x58) = 0;
    *(s16 *)(shot + 0x54) = 0;
    Shot04_act_tbl[shot[9]](shot);
    *(s16 *)(shot + 0x16) = func_8004920C(shot + 0x14);
    func_8010A418(shot, 0x100);
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    func_80051B68((UpdateActor *)shot, 1, -1, 0x01000008);
}

/* Mode 2: gives the shot's slot back. */
void Shot04_free(void) {
    Shot_free();
}

/* Does nothing. */
void Shot04_mode3(EVE_WORK *work) {
}

M2C_UNK func_8010A54C();

/* Action 0: picks the first node of the route and goes to action 1. The picker is called with no
 * argument: the shot is still in the register. */
void Shot04_act0(void *shot) {
    func_8010A54C();
    M2C_FIELD(shot, u8 *, 9) = (u8) (M2C_FIELD(shot, u8 *, 9) + 1);
}

s32 func_80109DF4(void *);
M2C_UNK func_80109FBC(void *);
M2C_UNK func_8010A148();

/* Action 1, driving: sets the speed for the node ahead and moves along the heading. Where a turn
 * starts it goes to action 2 and makes the first piece of the arc (speed * 3 / 32 added to the arc
 * angle). */
void Shot04_act1(void *shot) {
    func_8010A148();
    if ((func_80109DF4(shot) << 0x10) == 0) {
        Obj_move_by_heading(shot, (s32) M2C_FIELD(shot, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(shot, s8 *, 9) = 2;
    M2C_FIELD(shot, u16 *, 0xDE) = (u16) (M2C_FIELD(shot, u16 *, 0xDE) + ((s32) (M2C_FIELD(shot, s16 *, 0x44) * 3) >> 5));
    func_80109FBC(shot);
}

#include "stage_grid_step.h"

/* Action 2, turning: runs round a quarter circle. When the arc angle passes 0x400 it takes the new
 * quarter heading, stands at the arc's end, picks the next node and returns to action 1. The distance
 * to the node is held at 0x7FFF meanwhile. */
void Shot04_act2(u8 *shot) {
    GridStep *step = (GridStep *)(shot + 0xCC);
    s32 angle;
    s8 dir;

    func_8010A148(shot);
    step->limit = 0x7FFF;
    step->distance += (*(s16 *)(shot + 0x44) * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        *(s16 *)(shot + 0x56) = angle & 0xFFF;
        *(s16 *)(shot + 0x14) = step->x;
        *(s16 *)(shot + 0x18) = step->z;
        if (step->heading == 0) {
            *(s16 *)(shot + 0x14) -= dir * step->distance;
            *(s16 *)(shot + 0x18) -= 0x200;
        } else if (step->heading == 1) {
            *(s16 *)(shot + 0x14) -= 0x200;
            *(s16 *)(shot + 0x18) += dir * step->distance;
        } else if (step->heading == 2) {
            *(s16 *)(shot + 0x14) += dir * step->distance;
            *(s16 *)(shot + 0x18) += 0x200;
        } else {
            *(s16 *)(shot + 0x14) += 0x200;
            *(s16 *)(shot + 0x18) -= dir * step->distance;
        }
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        func_8010A54C(shot);
        step->distance = 0;
        step->flags &= 0xFE;
        shot[9] = 1;
    } else {
        func_80109FBC(shot);
    }
}

#include "stage_tile_step.h"

/* Returns 1 and sets up the arc (centre, start angle, new heading) when the shot has just passed the node it
 * is driving to. Bit 0x10 of the node's flags gives the turn side; the start angle is the distance it is past
 * the node. After a timed wait at a node (bit 0x40 of the route flags left on) it first picks the next node
 * and returns 0. */
s32 func_80109DF4(void *shot) {
    u8 *work = shot;
    TileStepPart *part = (TileStepPart *)(work + 0xCC);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work[0xDB] & 0xE0) == 0x40) {
        func_8010A54C(work);
        work[0xDB] &= 0xBF;
        return 0;
    }
    result = 0;
    dir = *(s16 *)(work + 0x56) >> 10;
    tileX = *(s16 *)(work + 0x14) >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (*(s16 *)(work + 0x18) >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = (*(u16 *)(work + 0x14) & 0x1FF) + (*(u16 *)(work + 0x18) & 0x1FF);
        if (part->dir < 2) {
            part->offset = 0x200 - part->offset;
        }
        part->x = x - 0x40;
        part->z = z - 0x40;
        if (part->dir & 1) {
            base = z - 0x41;
            part->z = base + (((((part->dir >> 1) & 1) + flip + 1) & 1) << 1);
        } else {
            add = ((((part->dir >> 1) & 1) + flip) & 1);
            base = part->x - 1;
            part->x = base + add * 2;
        }
        part->x <<= 9;
        part->z <<= 9;
        if (flip) {
            part->nextDir = (part->dir + 3) & 3;
        } else {
            part->nextDir = (part->dir + 1) & 3;
        }
        result = 1;
    }
    return result;
}

/* Places the shot on its quarter circle of radius 0x200: centre plus sine and cosine of the arc angle,
 * turned by the quarter heading the arc began with and mirrored for a node with flag 0x10. Sets the
 * facing to match. */
M2C_UNK func_80109FBC(void *arg)
{
#define actor ((u8 *)arg)
    s8 dir;
    s32 side;
    s32 forward;
    s32 sine;
    u8 *part;

    dir = 1;
    part = actor + 0xCC;
    if ((*(u8 **)(actor + 0xCC))[actor[0xDA] * 8 + 2] & 0x10) {
        dir = -1;
    }
    side = rcos(*(s16 *)(actor + 0xDE)) << 13;
    sine = rsin(*(s16 *)(actor + 0xDE));
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0xE2) << 16;
    *(volatile s32 *)(actor + 0x24) = *(s16 *)(actor + 0xE4) << 16;
    forward = sine << 13;
    if (actor[0xD8] == 0) {
        *(s32 *)(actor + 0x24) -= forward;
        *(s32 *)(actor + 0x1C) += dir * side;
    } else if (actor[0xD8] == 1) {
        *(s32 *)(actor + 0x1C) -= forward;
        *(s32 *)(actor + 0x24) -= dir * side;
    } else if (actor[0xD8] == 2) {
        *(s32 *)(actor + 0x24) += forward;
        *(s32 *)(actor + 0x1C) -= dir * side;
    } else {
        *(s32 *)(actor + 0x1C) += forward;
        *(s32 *)(actor + 0x24) += dir * side;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    *(s16 *)(actor + 0x56) = (part[0xC] << 10) + dir * *(u16 *)(part + 0x12);
#undef actor
}

typedef struct {
    u8 x, z, kind, pad3[5];
} Node_801214A0;
typedef struct {
    Node_801214A0 *path;
    u8 pad4[0xA];
    u8 index;
    u8 flags;
    s16 topSpeed;
    u8 pad12[2];
    s16 distance;
} Route_801214A0;
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[0xCC - 0x4E];
    Route_801214A0 route;
} Actor_801214A0;
/* Speed control toward the next node: stores the grid distance to it, marks the route for stopping or
 * slowing once within braking distance, then eases the speed toward the route's allowed speed with an
 * acceleration that changes by steps. */
M2C_UNK func_8010A148(void *arg) {
    Actor_801214A0 *actor = arg;
    s32 limit = 8;
    Route_801214A0 *route = &actor->route;
    Node_801214A0 *node;
    u8 flags;
    u8 kind;
    s16 topSpeed;
    s16 distance;
    s32 brake;
    s32 turn;
    node = (Node_801214A0 *)(route->index * sizeof(Node_801214A0) + (s32)route->path);
    flags = route->flags;
    topSpeed = route->topSpeed;
    distance = __builtin_abs((node->x - 0x40) * 0x200 - actor->x) + __builtin_abs((node->z - 0x40) * 0x200 - actor->z);
    kind = node->kind;
    route->distance = distance + 0x1FF;
    if (flags & 4) {
        limit = 0x20;
    }
    if (!(flags & 0x11)) {
        turn = kind & 0xE0;
        if (turn != 0) {
            brake = actor->speed;
            brake = ((brake * ((brake >> 4) + 6)) >> 4) + 0x180;
            if (turn == 0x40) {
                brake += 0x200;
            } else if (turn == 0x60) {
                brake += 0x400;
            }
            if (distance <= brake) {
                route->flags |= 0x10;
                actor->accel = 0;
            }
        } else {
            brake = actor->speed - 0x140;
            brake = ((brake * brake) >> 7) - brake + 0x400;
            if (distance <= brake) {
                route->flags = flags | 1;
                if (actor->accel > 0) {
                    actor->accel = 0;
                }
            }
        }
    }
    if (actor->speed < topSpeed) {
        if (actor->accel < 0) {
            actor->accel = 0;
        }
        if (actor->speed < topSpeed - 0xD) {
            if (actor->accel < limit) {
                actor->accel++;
            }
        } else if (actor->accel >= 3) {
            actor->accel -= 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed > topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    } else if (actor->speed > topSpeed) {
        if (actor->accel > 0) {
            actor->accel = 0;
        }
        if (actor->speed > topSpeed + 0xD) {
            if (actor->accel > -limit) {
                actor->accel--;
            }
        } else if (actor->accel < -2) {
            actor->accel += 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed < topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    }
}

/* Pitches the shot to the ground: adds 3 times the floor height difference between two points `reach`
 * apart along its quarter heading, and takes off a share of the acceleration (half when speeding up,
 * double when braking). */
M2C_UNK func_8010A418(void *arg0, s32 reach) {
#define actor ((u8 *)arg0)
    s16 pos[3];
    s16 flags;
    s16 front;
    s16 back;
    s32 speed;

    if ((s16)reach != 0) {
        flags = *(s16 *)(actor + 0x56) >> 10;
        pos[0] = *(u16 *)(actor + 0x14);
        pos[1] = *(u16 *)(actor + 0x16) - 0x80;
        pos[2] = *(u16 *)(actor + 0x18);
        if (flags & 1) {
            pos[0] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[0] += reach;
            back = func_8004920C(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[2] += reach;
            back = func_8004920C(pos);
        }
        *(u16 *)(actor + 0x54) += ((flags & 2) - 1) * (back - front) * 3;
        speed = *(s16 *)(actor + 0x4C);
        if (speed > 0) {
            *(u16 *)(actor + 0x54) -= speed >> 1;
        } else {
            *(u16 *)(actor + 0x54) -= speed << 1;
        }
    }
#undef actor
}

#include "stage_pick_1218a4.h"
extern Len1218A4 D_80113B8C[];

/* Picks the route node to drive to next (byte 0xDA). A record of kind 6 walks a fixed list in a loop.
 * Else up to three or four neighbours are tried, each taken by the chance (in
 * sixteenths) in its low four flag bits, and always if that is 0 or it is the last one;
 * the neighbours come from the record while in action 0 and from the current node after. */
M2C_UNK func_8010A54C(u8 *actor) {
    Set1218A4 *set = (Set1218A4 *)(actor + 0xCC);
    Step1218A4 *step = (Step1218A4 *)(*(s8 *)(actor + 0xD) * 8 + *(s32 *)(actor + 0xD0));
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor[9] == 0) {
            *(s16 *)(actor + 0xE6) = step->b5;
        }
        actor[0xDA] = (*(u8 **)(actor + 0xD4))[*(s16 *)(actor + 0xE6)];
        *(s16 *)(actor + 0xE6) = (*(s16 *)(actor + 0xE6) + 1) % D_80113B8C[*(s8 *)(actor + 0xC)].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor[9] == 0) {
                move = ((Seq1218A4 *)set->steps)[*(s8 *)(actor + 0xD)].next[i];
                if (i == 2) {
                    break;
                }
            } else {
                move = ((Move1218A4 *)set->moves)[set->move].next[i];
                if (i == 3) {
                    break;
                }
            }
            roll = rand() >> (i * 4);
            chance = set->moves[move].b2 & 0xF;
            if ((roll & 0xF) < chance) {
                break;
            }
            if (chance == 0) {
                break;
            }
        }
        set->move = move;
    }
}

void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
extern void (*Shot2F_mode_tbl[])(u8 *);
/* Entry of shot kind 0x2F: keeps the last position and angles, runs its mode, builds its matrix at
   scale 0x200 and queues it for the test against solid objects. */
void Shot2F_main(u8 *actor) {
    s32 scale[4];

    *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
    *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x54);
    Shot2F_mode_tbl[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68((UpdateActor *)actor, 1, -1, 0x1000008);
}

#include "stage_vec_10a7e4.h"
extern u8 D_80113FEC[];

/* Sets the object up with the model of shot kind 4 (the cars' kind), facing one of 8 directions from
   byte 0xC, at scale 0x200. */
void Shot2F_init(u8 *actor) {
    s32 scale[4];

    *(SVec10A7E4 *)(actor + 0xAC) = *(SVec10A7E4 *)(actor + 0x14);
    actor[2] = 4;
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 6;
    *(u16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    actor[2] = 0x2F;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(u16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_80113FEC;
    *(s32 *)(actor + 0x10) = 0;
    *(u32 *)(actor + 0xB4) = 0x808080;
    actor[8]++;
}

/* Does nothing. */
void Shot2F_play(EVE_WORK *work) {
}

/* Mode 2: gives the shot's slot back. */
void Shot2F_free(void) {
    Shot_free();
}

/* Runs the routine for the variant byte. */
void Shot11_main(u8 *obj) {
    D_80113FF8[obj[0x3]](obj);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_80114000[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 0 of shot kind 0x11 (the one that drives a path): keeps the last place and angles, runs the
 * mode, builds the matrix at 1/8 size, then by bits 0 and 1 of byte 0 adds it to the solid objects and
 * draws a shadow. */
void func_8010A94C(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    D_80114000[shot[8]](shot);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    if (shot[0] & 1) {
        func_80051B68(shot, 1, -1, 0x01000008);
    }
    if (shot[0] & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

extern u8 D_801140A8[];
extern u8 D_801140B4[];
void func_8010ABAC(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_801140A8;
    *(void **)(p + 0x10) = D_801140B4;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_8010ABAC(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void func_8010AA94(u8 *actor) {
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
extern void (*D_80114010[])();
extern u8 D_801140A4[];

/* Mode 1 of the path variant, only while byte 0xC is 0: runs the action, then speaks. Message 0x15
 * once when the player's life is under half; a list of three hints, one each time player byte 0x71
 * turns negative; and when the player examines it, message 0x13 with input off, then mode 3. */
void func_8010ABAC(void *arg) {
    u8 *shot = arg;
    u8 *work = shot + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(shot + 0xC) != 0) {
        return;
    }
    func_8010B7E0(shot);
    D_80114010[shot[9]](shot);
    if (shot[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        shot[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, D_801140A4[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == shot) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            func_80042238(player);
            MojiTaskExec2(0, 0x13);
            shot[8] = 3;
            shot[9] = 0;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void func_8010AD74(void) {
    Shot_free();
}

extern u8 Game_exit_stage_no, Game_exit_area_no;
s32 Screen_fade_start();

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_80111070;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls func_80042314 on the player. */
void func_8010AD94(void *arg) {
#define actor ((Actor_80111070 *)arg)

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

extern PathPoint D_80114034[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Path action: turns at once to face the next path point, stores the length of that stretch and
   starts driving (action 1). */
void func_8010AEC8(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &D_80114034[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&D_80114034[actor->pathIndex - 1], &D_80114034[actor->pathIndex]);
}

void func_8010B774(BOSS_WORK *work);
/* Action 1 of the path variant: speeds up to the value at 0xEA, moves and breaks what block it hits.
 * When the distance to the path point grows again the point is passed: take the next one and go to
 * action 2 to turn to it, or to action 3 at point 0xD. */
void func_8010AF40(u8 *shot) {
    s16 speed;
    s32 distance;
    s32 angle;
    s32 turnGap;

    speed = M2C_FIELD(shot, s16 *, 0x44);
    if (speed != M2C_FIELD(shot, s16 *, 0xEA)) {
        M2C_FIELD(shot, s16 *, 0x44) = speed + M2C_FIELD(shot, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(shot, M2C_FIELD(shot, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) func_8010B774)(shot);
    M2C_FIELD(shot, s32 *, 0xE0) = M2C_FIELD(shot, s32 *, 0xDC);
    distance = ((s32 (*)(void *, void *)) Vec_distance)((void *) (shot + 0x14), ((u8 *) D_80114034 + M2C_FIELD(shot, u8 *, 0xEC) * 8));
    M2C_FIELD(shot, s32 *, 0xDC) = distance;
    if (M2C_FIELD(shot, s32 *, 0xE0) < distance) {
        if (++M2C_FIELD(shot, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(shot, u8 *, 9) = 3;
            M2C_FIELD(shot, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (shot + 0x14));
        } else {
            M2C_FIELD(shot, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (shot + 0x14), ((u8 *) D_80114034 + M2C_FIELD(shot, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE4) = angle;
            turnGap = __builtin_abs(M2C_FIELD(shot, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE6) = turnGap;
            if (turnGap >= 0x800) {
                M2C_FIELD(shot, s16 *, 0xE6) = 0x1000 - turnGap;
            }
            M2C_FIELD(shot, s16 *, 0xE8) = M2C_FIELD(shot, s16 *, 0xE6) / 2;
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
    func_8010B248(actor)

/* Path action: turns toward the new heading 0x14 a frame, the short way round, while driving on;
   on arrival it runs action 3. It compares the whole turn with half of it and neither changes here,
   so it slows down through any turn above 0 (possibly a fault of the original).
   The arrival is written out in all four arms and the frame has 40 unused bytes: both for the match. */
void func_8010B0A0(Actor_80109974 *actor) {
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
    func_8010B774(actor);
    patrol->heading = Vec_heading(actor->pos, &D_80114034[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

RODATA_FILE(03);
extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 D_8011402C[];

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
        func_8010AEC8((void *)actor); \
        actor->stage = 0

/* Path action at a path point: points 5 7 and 10 wait while that place is blocked, 2 shows messages
   around a wait, 12 talks, backs up and then charges at top speed 0x400, and after point 13 it brakes to a
   stop, becomes variant 1 and sets the game-exit stage and area. Others just drive on.
   The three waits are written out three times for the match. */
void func_8010B248(ScriptedActor_80123A20 *actor) {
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
                func_8010AEC8((void *)actor);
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
                    Vec_distance((void *)&D_8011402C[script->pathIndex], (void *)&D_8011402C[script->pathIndex + 2]);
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
        func_8010AEC8((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 D_8011403C[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void func_8010B654(u8 *work) {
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
    func_8010B774((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8011403C[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8011403C[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

/* Breaks a map block the object runs into (power 0x8000) and then sets story flags 0x30 and 0x31C
   with a sound. */
void func_8010B774(BOSS_WORK *work) {
    void *hit = func_80049C24();

    if (hit != 0) {
        Map_hit_life_get(work);
        Map_break_hit(hit, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* The work area starts with four object pointers; clears blocked bit i (byte 0xEE) once object i is
   no longer of kind 0x33. */
void func_8010B7E0(void *shot) {
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_80114024[])();

/* Variant 1 of shot kind 0x11 (stands to be examined): like the path variant's entry with its own mode
 * table, and another value when it is added to the solid objects. */
void func_8010B888(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    D_80114024[shot[8]](shot);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    if (shot[0] & 1) {
        func_80051B68(shot, 1, -1, 0x20000008);
    }
    if (shot[0] & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void func_8010B9D0(u8 *actor) {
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
    *(void **)(actor + 0x78) = D_801140A8;
    *(void **)(actor + 0x10) = D_801140B4;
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

/* Mode 1 of the examined variant. When the player examines it while heading the same way as it does (within
 * 0x180, so from behind), sets the byte at D_800C1B91. In stage 0x1B it first shows message 0xD2 and sets the
 * byte only if the answer is 0. */
void func_8010BA88(NpcActor *shot) {
    s32 textFlags;
    s32 facingGap;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (shot->phase == 0) {
            if (Player_examine_obj == shot) {
                Player_examine_obj = NULL;
                facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (facingGap < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    func_80063BC8(&Player_work, 0, 0, 0xD2);
                    shot->phase = 1;
                }
            }
        } else {
            textFlags = *(u32 *)&Moji_flag;
            if (!(textFlags & 0x08000000)) {
                if ((textFlags & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    shot->phase = 0;
                } else if ((textFlags & 0xFF) == 1) {
                    shot->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == shot) {
            Player_examine_obj = NULL;
            facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (facingGap < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

/* Mode 3 of the examined variant: when the player examines it, shows the message numbered by byte 0xC,
 * then waits for the talk to end before it can be asked again. */
void func_8010BBE0(u8 *shot) {
    u8 *player = (u8 *) &Player_work;

    switch (shot[0xA]) {
    case 0:
        shot[0xA]++;
        M2C_FIELD(shot, s32 *, 0x44) = 0;
        M2C_FIELD(shot, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == shot) {
            func_80063BC8(shot + 0x14, 0, 0, M2C_FIELD(shot, s8 *, 0xC));
            shot[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            shot[0xA] = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void func_8010BC9C(void) {
    Shot_free();
}

/* Builds the actor's matrix from its angles and a uniform scale. */
#include "stage_vec_80120a2c.h"
/* Copies the position to the drawn position and builds the matrix from the angles
   with the same scale `size` on all three axes. */
void func_8010BCBC(u8 *actor, s16 size) {
    s32 scale[4];
    u8 *matrix = actor + 0x8C;

    *(StageVec80120A2C *)(actor + 0xAC) = *(StageVec80120A2C *)(actor + 0x14);
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[2] = scale[1] = scale[0] = size;
    ScaleMatrix(matrix, scale);
}

#include "stage_w5_pos_8010bd3c.h"
M2C_UNK Hit_sphere_add(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8 *, s32, s32, s32);

/* Adds this frame's hit sphere (radius 0x1E, attack word 0x0C800000) at the ball and clears its hit words, so the
   next frame shows what touched it. */
void func_8010BD3C(u8 *actor) {
    Pos_8010BD3C pos;

    pos = *(Pos_8010BD3C *)(actor + 0x14);
    Hit_sphere_add((s32 *)&pos, (M2C_UNK)0x1E, (M2C_UNK)0, (M2C_UNK)0x8000, actor[1], actor + 0xBC,
                  0x0C800000, 0x800000, 0x80);
    *(s32 *)(actor + 0xBC) = 0;
}

#include "stage_w6_pose.h"
void func_8010BCBC(u8 *actor, s16 size);

/* The ball of the kicking game (going by the area's rules text): puts it at its start point with no
   motion, sets its model and matrix and clears its hit words. */
void Shot21_init(u8 *actor) {
    W6Posed10BDC0 *posed = (W6Posed10BDC0 *)actor;

    posed->pos.x = 0x1F4;
    posed->pos.y = -0x10;
    posed->pos.z = -0xA0;
    actor[3] = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    posed->fixed.x = posed->prevFixed.x = posed->pos.x << 16;
    posed->fixed.z = posed->prevFixed.z = posed->pos.z << 16;
    posed->fixed.y = posed->prevFixed.y = posed->pos.y << 16;
    posed->prevPos = posed->pos;
    posed->prevRot = posed->rot;
    *(s32 *)(actor + 0xB4) = 0x808080;
    func_8010BCBC(actor, 0x200);
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0xBC) = 0;
    actor[8]++;
}

u8 *Actor_alloc(void);
void func_8010BD3C(u8 *);

#define actor ((UpdateActor *)arg0)
/* Rolls the ball to the kick spot at x 0. On hit bit 0x20000000 (taken to be a kick) counts it, makes
   the next ball (every fifth one is actor kind 8 instead) and sends this one off away from the player. */
void Shot21_play(u8 *arg0)
{
    u8 *next_actor;
    u8 *next_ball;
    s32 angle;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (*(s32 *)(arg0 + 0xBC) & 0x20000000) {
        Sound_call2(0x160, (s16 *)(arg0 + 0x14));
        Scene_cue_time[0]++;
        if (Scene_cue_time[0] % 5 == 0) {
            next_actor = Actor_alloc();
            if (next_actor != 0) {
                next_actor[0] = 1;
                next_actor[2] = 8;
                next_actor[8] = 1;
            }
        } else {
            next_ball = Shot_alloc();
            if (next_ball != 0) {
                next_ball[0] = 1;
                next_ball[2] = 0x21;
            }
        }
        D_800C4C53 = 0;
        angle = Vec_heading(arg0 + 0x14, &Player_pos);
        actor->forward = (u32)(rsin(angle) * 25) >> 11;
        actor->rise = -0x10;
        *(s16 *)(arg0 + 0x48) = (u32)(rcos(angle) * 15) >> 9;
        actor->routine++;
    } else if (actor->pos.x > 0) {
        actor->rot.z -= 0x100;
        actor->pos.x -= 0x14;
    } else {
        actor->pos.x = 0;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.z = actor->pos.z << 16;
    actor->fixed.y = actor->pos.y << 16;
    func_8010BCBC(arg0, 0x200);
    func_8010BD3C(arg0);
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}
#undef actor

#include "stage_vec_8010c0e4.h"

/* The kicked ball in flight. When it reaches z 0x400 or gets hit bit 0x04000000 it plays a sound and
   rebounds sideways and up; until then it carries its hit sphere. */
void Shot21_mode2(u8 *actor) {
    *(Short8010C0E4 *)(actor + 0x2C) = *(Short8010C0E4 *)(actor + 0x14);
    *(Long8010C0E4 *)(actor + 0x34) = *(Long8010C0E4 *)(actor + 0x1C);
    *(Short8010C0E4 *)(actor + 0x5C) = *(Short8010C0E4 *)(actor + 0x54);
    *(s16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
    *(s16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(s16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    *(s16 *)(actor + 0x54) -= 0x100;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    if (*(s16 *)(actor + 0x18) >= 0x400 || (*(s32 *)(actor + 0xBC) & 0x4000000)) {
        Sound_call2((*(s32 *)(actor + 0xBC) & 0x4000000) ? 0x162 : 0x161, (s16 *)(actor + 0x14));
        if (*(s16 *)(actor + 0x44) >= 0) {
            *(s16 *)(actor + 0x44) = 0x50;
        } else {
            *(s16 *)(actor + 0x44) = -0x50;
        }
        *(s16 *)(actor + 0x48) = 0;
        *(s16 *)(actor + 0x46) = -0x3C;
        actor[8]++;
    } else {
        func_8010BD3C(actor);
    }
    func_8010BCBC(actor, 0x200);
    Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
}

/* The rebound: flies on at the same velocity and is freed once it is higher than 0x257 (y is negative
   upward). */
void Shot21_mode3(UpdateActor *self) {
    u8 *actor = (u8 *)self;

    self->prevPos = self->pos;
    self->prevFixed = self->fixed;
    self->prevRot = self->rot;
    self->pos.x += *(u16 *)(actor + 0x44);
    self->pos.y += *(u16 *)(actor + 0x46);
    self->pos.z += *(u16 *)(actor + 0x48);
    self->fixed.x = self->pos.x << 16;
    self->fixed.y = self->pos.y << 16;
    self->fixed.z = self->pos.z << 16;
    if (self->pos.y < -0x257) {
        Shot_free(actor);
    } else {
        func_8010BCBC(actor, 0x200);
        Shadow_queue_obj(self, 0x28, 0x200, 0);
    }
}

extern s32 (*Shot21_mode_tbl[])();

/* Entry of the kicking game's ball: freed while Scene_step is 0xB, otherwise runs the routine for its
   mode. */
void Shot21_main(void *actor) {
    if (Scene_step == 0xB) {
        Shot_free(actor);
        return;
    }
    Shot21_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
}

typedef struct { s16 v[3]; } Sizes_8010C3D8;
typedef struct { s16 x, y, z, pad; } Vec_8010C3D8;
extern Sizes_8010C3D8 D_801001D8;

/* Builds the balloon's matrix at the scale for its size (byte 0xD: 0x300, 0x240, 0x180). */
void func_8010C3D8(u8 *actor) {
    Sizes_8010C3D8 scales = D_801001D8;
    s32 scale[4];
    u8 *matrix;

    *(Vec_8010C3D8 *)(actor + 0xAC) = *(Vec_8010C3D8 *)(actor + 0x14);
    matrix = actor + 0x8C;
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[0] = scales.v[*(s8 *)(actor + 0xD)];
    scale[1] = scales.v[*(s8 *)(actor + 0xD)];
    scale[2] = scales.v[*(s8 *)(actor + 0xD)];
    ScaleMatrix(matrix, scale);
}

#include "stage_w11_vec10c4.h"

/* Adds the balloon's hit sphere for this frame (radius 0x78, 0x5A or 0x3C by size) and clears its hit
   words. */
void func_8010C4AC(u8 *actor) {
    Vec16_8010C4AC pos;

    pos = *(Vec16_8010C4AC *)(actor + 0x14);
    Hit_sphere_add((s32 *)&pos, 0x78 - *(s8 *)(actor + 0xD) * 0x1E, 0, 0x8000, actor[1], actor + 0xBC, 0x04880000, 0x800000, 0x80);
    *(s32 *)(actor + 0xBC) = 0;
}

#include "stage_pos_10c544.h"
/* Makes the second balloon when one splits: same colour, size and owner, at a random speed, sent at a
   right angle to the given heading. */
void func_8010C544(u8 *actor, s32 heading) {
    u8 *balloon = Shot_alloc();

    if (balloon != NULL) {
        balloon[0] = 1;
        balloon[2] = 0x26;
        balloon[0xC] = actor[0xC];
        balloon[0xD] = actor[0xD];
        balloon[0xE] = 1;
        balloon[0xF] = actor[0xF];
        *(Pos10C544 *)(balloon + 0x14) = *(Pos10C544 *)(actor + 0x14);
        if (*(s8 *)(balloon + 0xC) != 0) {
            *(s32 *)(balloon + 0xCC) = (rand() & 3) * 10 + 0x64;
        } else {
            *(s32 *)(balloon + 0xCC) = (rand() & 3) * 10 + 0x32;
        }
        *(s16 *)(balloon + 0x44) = (u32)(rsin(heading - 0x400) * *(s32 *)(balloon + 0xCC)) >> 12;
        *(s16 *)(balloon + 0x48) = (u32)(rcos(heading - 0x400) * *(s32 *)(balloon + 0xCC)) >> 12;
    }
}

extern u8 D_801140D0[][12];
void func_8010C3D8(u8 *);

/* A balloon of the balloon-popping game (going by the area's rules text): sets its body box and scale
   by size (byte 0xD), its model by colour (byte 0xC) and its hit sphere. */
void Shot26_init(u8 *work) {
    typedef struct { s16 x, y, z, pad; } SVec8010C670;

    work[0] |= 6;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x54) = 0;
    *(s32 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x70) = 0;
    *(s32 *)(work + 0x74) = 0;
    *(s16 *)(work + 0x56) = 0x400;
    *(SVec8010C670 *)(work + 0x2C) = *(SVec8010C670 *)(work + 0x14);
    *(s16 *)(work + 0x4E) = 0x10;
    *(s16 *)(work + 0x46) = 0;
    *(s16 *)(work + 0x4C) = 0;
    *(s16 *)(work + 0x50) = 0;
    *(s32 *)(work + 0xB4) = 0x808080;
    *(s32 *)(work + 0x1C) = *(s32 *)(work + 0x34) = *(s16 *)(work + 0x14) << 16;
    *(s32 *)(work + 0x24) = *(s32 *)(work + 0x3C) = *(s16 *)(work + 0x18) << 16;
    *(s32 *)(work + 0x20) = *(s32 *)(work + 0x38) = *(s16 *)(work + 0x16) << 16;
    *(u8 **)(work + 0x78) = D_801140D0[*(s8 *)(work + 0xD)];
    func_8010C3D8(work);
    {
        s32 colour = *(s8 *)(work + 0xC);

        work[3] = colour << 2;
    }
    Obj_model_set((s32)work, (s32)(work + 3));
    func_8010C4AC(work);
    work[8]++;
}

#include "stage_vec_8010c784.h"
M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Shot_free(u8 *);
M2C_UNK func_8004AC8C(u8 *, s32);

/* Drifts, falls and bounces off the map. Hits push it; hit bit 0x08000000 splits it in two smaller
   ones, and the smallest pops: colour not 0 counts one for the game object, colour 0 adds 30 frames to
   its time. */
void Shot26_play(u8 *actor, u8 *game) {
    s32 hits;
    s32 heading;
    s32 side;
    s32 hit;

    *(Vec8010C784 *)(actor + 0x2C) = *(Vec8010C784 *)(actor + 0x14);
    *(Fixed8010C784 *)(actor + 0x34) = *(Fixed8010C784 *)(actor + 0x1C);
    *(Vec8010C784 *)(actor + 0x5C) = *(Vec8010C784 *)(actor + 0x54);
    if (*(s8 *)(actor + 0xE) != 0 && !(*(u16 *)0x1F800002 & 3)) {
        if (++actor[3] > *(s8 *)(actor + 0xC) * 4 + 3) {
            actor[3] = *(s8 *)(actor + 0xC) * 4;
            actor[0xE] = 0;
        }
        Obj_model_set((s32)actor, (s32)(actor + 3));
    }
    hits = *(s32 *)(actor + 0xBC);
    if (hits & 0x20000000) {
        *(s32 *)(actor + 0xCC) = (rand() & 3) * 10 + 0x12C;
        heading = Vec_heading(actor + 0x14, &Player_pos);
        *(s16 *)(actor + 0x44) = (u32)(rsin(heading) * *(s32 *)(actor + 0xCC)) >> 12;
        *(s16 *)(actor + 0x48) = (u32)(rcos(heading) * *(s32 *)(actor + 0xCC)) >> 12;
        actor[0xE] = 1;
    } else if (hits & 0x02000000) {
        heading = Vec_heading(actor + 0x14, &Player_pos);
        *(s16 *)(actor + 0x44) = (u32)(rsin(heading) * *(s32 *)(actor + 0xCC)) >> 12;
        *(s16 *)(actor + 0x48) = (u32)(rcos(heading) * *(s32 *)(actor + 0xCC)) >> 12;
        actor[0xE] = 1;
    } else if (hits & 0x08000000) {
        if (*(s8 *)(actor + 0xC) != 0) {
            Sound_call2(0x16B, (s16 *)(actor + 0x14));
        } else {
            Sound_call2(0x16C, (s16 *)(actor + 0x14));
        }
        if (*(s8 *)(actor + 0xD) == 2) {
            if (*(s8 *)(actor + 0xC) != 0) {
                game[0xC]++;
            } else {
                *(s32 *)(game + 0x48) += 0x1E;
                MojiTaskExec2(4, 0x2C);
            }
            Shot_free(actor);
            return;
        }
        actor[0xD]++;
        actor[0xE] = 1;
        *(u8 **)(actor + 0x78) = D_801140D0[*(s8 *)(actor + 0xD)];
        heading = Vec_heading(actor + 0x14, &Player_pos);
        side = heading + 0x400;
        *(s16 *)(actor + 0x44) = (u32)(rsin(side) * *(s32 *)(actor + 0xCC)) >> 12;
        *(s16 *)(actor + 0x48) = (u32)(rcos(side) * *(s32 *)(actor + 0xCC)) >> 12;
        func_8010C544(actor, heading);
    } else if (hits & 0x04000000) {
        heading = Vec_heading(actor + 0x14, actor + 0xC4);
        *(s16 *)(actor + 0x44) = (u32)(rsin(heading) * *(s32 *)(actor + 0xCC)) >> 12;
        *(s16 *)(actor + 0x48) = (u32)(rcos(heading) * *(s32 *)(actor + 0xCC)) >> 12;
        actor[0xE] = 1;
    }
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 8) & 0xFFF;
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 12;
    *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 12;
    *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    hit = func_8004B414((FlyingActor *)actor);
    if (hit != 0) {
        actor[0xE] = 1;
        func_8004AC8C(actor + 0x44, hit);
    }
    func_8010C3D8(actor);
    func_8010C4AC(actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x64 - *(s8 *)(actor + 0xD) * 20, 0x200, 0);
}

s32 Obj_work_get(u8);
extern s32 (*Shot26_mode_tbl[])();

/* Entry of the balloon: runs the routine for its mode, handing it the object whose id is in byte 0xF
   (the game that made it). */
void Shot26_main(void *actor) {
    Shot26_mode_tbl[M2C_FIELD(actor, u8 *, 8)](actor, Obj_work_get(M2C_FIELD(actor, u8 *, 0xF)));
}

/* Entry: runs the mode routine. */
void Small_obj0B_main(u8 *obj) {
    Small_obj0B_mode_tbl[obj[0x8]](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(u8 *actor) {
    s32 *face;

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
    face = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = face;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *face = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *face = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *face = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *face = 0x87D087E7;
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

/* Waits until the map grid holds the same number under the player as under
   this object while story flag 0x7B1 is set, then starts a 24-frame countdown
   in byte 0xB and moves to mode 2, which shrinks it. */
void Small_obj0B_play(void *obj) {
    s32 own_cell;

    own_cell = func_80048C60(obj + 0x38);
    if ((own_cell == func_80048C60(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(obj, s8 *, 0xB) = 0x18;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
}

extern u8 D_80114118[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_mode2(u8 *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj[0xB] != 0) {
        obj[0xB]--;
        M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x1C) = 0;
        M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x24) = 0;
        M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
        M2C_FIELD(obj, s16 *, 0x20) = (obj[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(obj, s8 *, 0xC) << 0xA, obj + 0x18);
        for (i = 0; i < 4; i++) {
            face = M2C_FIELD(obj, u8 **, 0x44) + i * 0xC;
            face[1] += D_80114118[i][0];
            face[3] += D_80114118[i][1];
            face[5] += D_80114118[i][2];
            face[7] += D_80114118[i][3];
        }
    } else {
        obj[8]++;
    }
}

/* Shrunk, waiting: when the map grid holds the same number under the player as
   under this object and story flag 0x7B1 is clear, moves to mode 4, which
   grows it back. */
void Small_obj0B_mode3(void *obj) {
    u8 *bytes = obj;
    if (func_80048C60((void *)(bytes + 0x38)) == func_80048C60((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            bytes[8]++;
            bytes[0xB] = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80114118[][4];

/* Growing back: takes the Y scale from 0 up to 1 over 24 frames, moving the V texture coordinates
   back, then returns to mode 1. */
void Small_obj0B_mode4(SinkEffect *obj) {
    s32 pad[4];
    s32 i;

    if (obj->count < 0x18) {
        obj->count++;
        obj->matrix[0] = 0x1000;
        obj->matrix[1] = 0;
        obj->matrix[2] = 0x1000;
        obj->matrix[3] = 0;
        obj->matrix[4] = 0x1000;
        *(s16 *)&obj->matrix[2] = (obj->count << 12) / 24;
        RotMatrixY(obj->dir << 10, obj->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *face = &obj->prims[i];

            face->u0 -= D_80114118[i][0];
            face->v0 -= D_80114118[i][1];
            face->u1 -= D_80114118[i][2];
            face->v1 -= D_80114118[i][3];
        }
    } else {
        obj->mode = 1;
    }
}

/* Does nothing. */
void Small_obj0B_mode5(EVE_WORK *work) {
}

/* Does nothing. */
void Small_obj0B_mode6(EVE_WORK *work) {
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 80) to the effect helper. */
extern s32 (*Small_obj18_mode_tbl[])();

/* Vending machine (small object 0x18): joins the test against solid objects, runs the routine for byte 8 and
   adds a hit sphere 0x50 above its position, then clears the hit word the next frame reads. */
void Small_obj18_main(UpdateActor *machine) {
    ActorVector spherePos;

    func_80051B68(machine, 7, 0, 0);
    Small_obj18_mode_tbl[machine->routine](machine);
    spherePos = *(ActorVector *)&machine->prevFixed.y;
    spherePos.y -= 0x50;
    Hit_sphere_add(&spherePos, 0x64, 0, 0x8000, machine->x1, machine->pad48, 0x04000000, 0, 0x80);
    *(s32 *)machine->pad48 = 0;
}

extern u16 Game_stage_no;
extern u8 D_80114144[];
/* Sets up the vending machine, turned by the low two bits of byte 3. In stage 5 area 1 it applies the three story
   flags of this machine (byte 0xD): 0x681 gone, 0x682 broken (model variant + 4, bit 2 of byte 0xC),
   0x683 sold out (bit 1 of byte 0xC). */
void Small_obj18_init(u8 *machine) {
    s32 unused[4];
    s8 slot;

    machine[0] |= 6;
    Obj_model_set((s32) machine, (s32) (machine + 3));
    *(s32 *) (machine + 0x18) = 0x1000;
    *(s32 *) (machine + 0x1C) = 0;
    *(s32 *) (machine + 0x20) = 0x1000;
    *(s32 *) (machine + 0x24) = 0;
    *(s32 *) (machine + 0x28) = 0x1000;
    *(s32 *) (machine + 0x2C) = 0;
    *(s32 *) (machine + 0x30) = 0;
    *(s32 *) (machine + 0x34) = 0;
    RotMatrixY((machine[3] & 3) << 0xA, machine + 0x18);
    *(s32 *) (machine + 0x40) = 0x808080;
    *(u8 **) (machine + 0x10) = D_80114144;
    *(s32 *) (machine + 0x48) = 0;
    *(s32 *) (machine + 0x4C) = 0;
    machine[9] = 0;
    machine[0xA] = 0;
    machine[0xC] = 0;
    machine[0xF] = 0x28;
    machine[8]++;
    if (Game_stage_no == 0x105) {
        slot = *(s8 *) (machine + 0xD);
        if (Sce_flag_test(slot * 4 + 0x681) != 0) {
            Small_obj_free(machine);
        } else if (Sce_flag_test(slot * 4 + 0x682) != 0) {
            machine[0xC] |= 2;
            machine[3] += 4;
            Obj_model_set((s32) machine, (s32) (machine + 3));
        } else if (Sce_flag_test(slot * 4 + 0x683) != 0) {
            machine[0xC] |= 1;
        }
    }
}

s32 func_8010DED4(void *);

/* While the player and the machine face each other: being examined starts the action for its state, and a hit with
   bit 0x20000000 starts action 3 (struck). A hit with the sign bit set blows it up at once, from any side. */
void Small_obj18_play(u8 *machine) {
    if (func_8010DE88(machine, &Player_work) & 0xFF) {
        if (func_8010DED4(machine) != 0) {
            machine[8]++;
        }
        if (M2C_FIELD(machine, s32 *, 0x48) & 0x20000000) {
            machine[8]++;
            machine[9] = 3;
            machine[0xA] = 0;
        }
    }
    if (M2C_FIELD(machine, s32 *, 0x48) < 0) {
        machine[0xC] |= 8;
        machine[9] = 3;
        machine[0xA] = 0x1E;
        machine[8]++;
    }
}

/* Runs the routine for the action byte. */
void Small_obj18_mode2(u8 *obj) {
    D_80114134[obj[0x9]](obj);
}

extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Actions 0 and 1: the player examines a machine that cannot be used. Shows the message in byte 0xB and lets the
   player go when the camera is still. A player in action 0xB or 0xC (flinch or knockdown) closes the text. */
void func_8010D4B0(u8 *machine) {
    u8 *player = (u8 *)&Player_work;
    u8 step = machine[0xA];

    switch (step) {
    case 0:
        Player_action = 0x10;
        D_800B51BA = 0;
        machine[0xA]++;
        break;
    case 1:
        MojiTaskExec(0, Moji_script_tbl[machine[0xB]], -1);
        machine[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            machine[0xA] = step + 1;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_examine_obj = 0;
            Player_action = 0;
            D_800B51BA = 0;
            machine[8] = 1;
            machine[9] = 0;
            machine[0xA] = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        machine[8] = 1;
        machine[9] = 0;
        machine[0xA] = 0;
    }
}

RODATA_WORDS(D_801001D8, "0x02400300, 0x673A0180");
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
extern s32 D_8008CE08;
void func_80043340(s32, s32);
void func_8010DFE8(s32, s32);
s32 func_8004327C();
s32 func_80043294();

typedef struct {
    u8 pad0[8];
    u8 routine, stage, step, message, flags, slot;
    s8 timer;
    u8 padF[0x29];
    s16 pos[4];
} Actor_801280A8;
typedef struct {
    u8 pad0[9];
    u8 stage, step;
    u8 padB[0x9C];
    s8 signal;
    u8 padA8[8];
    s16 room;
    u8 padB2[0x184 - 0xB2];
    s32 talk;
} Player_801280A8;
#define MOJI_BUSY_801280A8 (*(s32 *)&Moji_flag & 0x8000000)

/* Action 2: buying a drink. Asks; on yes takes 10 zenny (or says there is not enough), plays the player's
   drinking poses and the messages, restores full life and marks the machine sold out. A flinch or knockdown of
   the player ends it. */
void func_8010D600(void *machineArg) {
    extern s32 Moji_script_tbl[];
    Actor_801280A8 *machine = machineArg;
    Player_801280A8 *player = (Player_801280A8 *)&Player_work;

    switch (machine->step) {
    case 0:
        player->stage = 0x10;
        player->step = 0;
        machine->step++;
        break;
    case 1:
        ((void (*)(s32, s32, s32))MojiTaskExec)(0, Moji_script_tbl[machine->message], -1);
        machine->step++;
        break;
    case 2:
        if (!MOJI_BUSY_801280A8) {
            if ((*(s32 *)&Moji_flag & 0xFF) == 0) {
                machine->step++;
            } else {
                machine->step = 0x14;
            }
        }
        break;
    case 3:
        if (((s32 (*)(s32))func_8004327C)(-0xA) < 0) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE08, -1);
            machine->step = 0x14;
        } else {
            ((void (*)(s32, s32, s32))func_80043294)(-0xA, 0, 0);
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 4:
        player->stage = 0x11;
        player->step = 0;
        machine->step++;
        break;
    case 5:
        if (player->signal < 0) {
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 6:
        if (machine->timer != 0) {
            machine->timer--;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0x13E, machine->pos);
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 7:
        if (machine->timer != 0) {
            machine->timer--;
        } else {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE00, -1);
            machine->step++;
        }
        break;
    case 8:
        if (!MOJI_BUSY_801280A8) {
            player->stage = 0x14;
            player->step = 0;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE04, -1);
            ((void (*)(s32, void *))Sound_call2)(0x13F, machine->pos);
            ((void (*)(s32, s32))func_80043340)(player->room, 0);
            machine->flags |= 1;
            ((void (*)(s32, s32))func_8010DFE8)(machine->slot, 2);
            machine->step++;
        }
        break;
    case 9:
        if (player->signal < 0) {
            machine->step++;
        }
        break;
    case 10:
        if (!MOJI_BUSY_801280A8) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE3C, -1);
            player->stage = 0x13;
            player->step = 0;
            machine->step++;
        }
        break;
    case 11:
        if (!MOJI_BUSY_801280A8 && player->signal < 0) {
            machine->step = 0x14;
        }
        break;
    case 20:
        if (!MOJI_BUSY_801280A8) {
            machine->step++;
        }
        break;
    case 21:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->stage = 0;
            player->step = 0;
            player->talk = 0;
            machine->routine = 1;
            machine->stage = 0;
            machine->step = 0;
        }
        break;
    }
    if (player->stage == 0xB || player->stage == 0xC) {
        ((void (*)(void))MojiTaskKill)();
        player->talk = 0;
        machine->routine = 1;
        machine->stage = 0;
        machine->step = 0;
    }
}
#undef MOJI_BUSY_801280A8

void Small_obj_free(void *);
void func_8010DF3C(void);
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
s32 func_8004324C(void *);
void func_80043340(s32, s32);
void func_8010DFE8(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 D_80114150[];

typedef struct {
    s8 active;
    u8 x1, kind, sub;
    u8 pad4[5];
    u8 x9;
    u8 padA[2];
    u8 xC, xD, xE, xF;
    u8 pad10[0x1C - 0x10];
    s16 x, y, z;
    u8 pad22[0x38 - 0x22];
    Vec16_801283B0 pos;
} Effect_801283B0;

typedef struct {
    u8 state, x1, x2, facing;
    u8 pad4[4];
    u8 routine, sub, stage, count, flags, who;
    s8 timer;
    u8 xF;
    u8 pad10[8];
    s32 matrix[8];
    Vec16_801283B0 pos;
    u8 pad40[4];
    Effect_801283B0 *effect;
} Actor_801283B0;

typedef struct {
    u8 pad0[9];
    u8 routine, stage;
    u8 padB[0xA7 - 0xB];
    s8 animEnd;
    u8 padA8[8];
    s16 xB0;
    u8 padB2[0xBD - 0xB2];
    u8 hold;
    u8 padBE[0x184 - 0xBE];
    s32 x184;
} Player_801283B0;

#define TALKING_801283B0 (*(s32 *)Moji_flag & 0x08000000)

/* Action 3: the machine was struck. The player is held. A machine already broken, or one hit with the sign bit,
   blows up (steps 30, 31): a blast, the model hidden and then the record freed. Otherwise one time in two it breaks
   (steps 20 to 24: model variant + 4, eight effects, a line of text) and one time in two it gives a free drink
   (steps 10 to 17: full life). Steps 40 and 41 let the player go. A flinch or knockdown closes the text and ends it.
   Every arm is written out in full, also where arms end alike. The compiler folds the alike ends together, and
   which copy it keeps gives the original's order of the code: writing a shared end once does not. */
void func_8010D908(Actor_801283B0 *machine) {
    Player_801283B0 *player = (Player_801283B0 *)&Player_work;
    Effect_801283B0 *effect;

    switch (machine->stage) {
    case 0:
        player->hold |= 0x40;
        if (func_8004324C(player) == 0) {
            player->routine = 0x10;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 1:
        if (machine->flags & 2) {
            machine->stage = 0x1E;
            break;
        }
        if (rand() & 1) {
            func_8010DFE8(machine->who, 1);
            machine->stage = 0x14;
            machine->flags |= 2;
            break;
        }
        machine->timer = 0x10;
        machine->stage = 0xA;
        break;
    case 10:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        Sound_call2(0x13E, (s16 *)&machine->pos);
        machine->timer = 0x10;
        machine->stage++;
        break;
    case 11:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        MojiTaskExec(0, D_8008CE00, -1);
        machine->stage++;
        break;
    case 12:
        if (!TALKING_801283B0) {
            player->routine = 0x14;
            player->stage = 0;
            MojiTaskExec(0, D_8008CE04, -1);
            Sound_call2(0x13F, (s16 *)&machine->pos);
            func_80043340(player->xB0, 0);
            machine->stage++;
        }
        break;
    case 13:
        if (player->animEnd < 0) {
            machine->stage++;
        }
        break;
    case 14:
        if (!TALKING_801283B0) {
            Sce_karma_add(0);
            machine->stage++;
        }
        break;
    case 15:
        if (!TALKING_801283B0) {
            MojiTaskExec(0, D_8008CE3C, -1);
            player->routine = 0x13;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 16:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            player->routine = 0x10;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 17:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            machine->stage = 0x28;
        }
        break;
    case 20:
        machine->facing += 4;
        Obj_model_set((s32)machine, (s32)&machine->facing);
        machine->matrix[0] = 0x1000;
        machine->matrix[1] = 0;
        machine->matrix[2] = 0x1000;
        machine->matrix[3] = 0;
        machine->matrix[4] = 0x1000;
        machine->matrix[5] = 0;
        machine->matrix[6] = 0;
        machine->matrix[7] = 0;
        RotMatrixY((machine->facing & 3) << 10, machine->matrix);
        machine->count = 0;
        machine->stage++;
        Sound_call2(0xA4, (s16 *)&machine->pos);
        break;
    case 21:
        effect = (Effect_801283B0 *)Effect_alloc();
        if (effect == NULL) {
            break;
        }
        effect->active = 1;
        effect->kind = 0xB;
        effect->sub = 3;
        effect->xE = 0x14;
        effect->xC = 0;
        effect->xD = 0;
        effect->xF = 8;
        effect->x = machine->pos.x + D_80114150[machine->facing & 3].x;
        effect->y = machine->pos.y - 0xC8;
        effect->z = machine->pos.z;
        effect->x9 = 4;
        machine->timer = 2;
        machine->stage++;
        break;
    case 22:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        if (machine->count < 8) {
            machine->stage--;
            machine->count++;
            break;
        }
        machine->count = 0;
        machine->stage++;
        break;
    case 23:
        MojiTaskExec(0, D_8008CE0C, -1);
        machine->stage++;
        break;
    case 24:
        if (!TALKING_801283B0) {
            machine->stage = 0x28;
        }
        break;
    case 30:
        effect = (Effect_801283B0 *)Effect_alloc();
        if (effect == NULL) {
            break;
        }
        effect->active = 5;
        effect->kind = 0x80;
        effect->sub = 0x41;
        effect->pos = machine->pos;
        effect->pos.y = machine->pos.y - 0x64;
        machine->effect = effect;
        machine->state &= 0xFD;
        if (!(machine->flags & 8)) {
            func_8010DF3C();
        }
        Sce_karma_add(1);
        machine->flags |= 4;
        func_8010DFE8(machine->who, 0);
        machine->stage++;
        break;
    case 31:
        effect = machine->effect;
        if (effect->active == 0) {
            machine->stage = 0x28;
        }
        break;
    case 40:
        if (Camera_in_move() == 0) {
            if (!(machine->flags & 8)) {
                player->routine = 0x10;
                player->stage = 2;
                player->x184 = 0;
                player->hold &= 0xBF;
            }
            machine->stage++;
        }
        break;
    case 41:
        machine->routine = 1;
        machine->sub = 0;
        machine->stage = 0;
        if (machine->flags & 4) {
            Small_obj_free(machine);
        }
        break;
    }
    if (player->routine == 0xB || player->routine == 0xC) {
        MojiTaskKill();
        player->x184 = 0;
        player->hold &= 0xBF;
        machine->routine = 1;
        machine->sub = 0;
        machine->stage = 0;
        if (machine->flags & 4) {
            Small_obj_free(machine);
        }
    }
}
#undef TALKING_801283B0

s32 Vec_facing_check(void *, s32, M2C_UNK, void *, s32, s32);

/* True when the machine and the player face each other (window 0x1FF each way); the machine's side comes from the
   low two bits of byte 3. */
s32 func_8010DE88(void *machine, void *player) {
    return Vec_facing_check(machine + 0x38, ((M2C_FIELD(machine, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, player + 0x14, (s32) M2C_FIELD(player, s16 *, 0x56), 0x1FF) & 0xFF;
}

/* Sets the step and the talk state from the talk flags when this actor is the one spoken to. Returns 1 when it is. */
#define actor ((u8 *)arg)
/* When the player examines this machine: picks the action and message by byte 0xC (broken, sold out, or for sale)
   and returns 1. */
s32 func_8010DED4(void *arg) {
    u8 flags;
    s32 state;

    if (*(void **)&Player_examine_obj == arg) {
        flags = actor[0xC];
        if (flags & 2) {
            actor[9] = 0;
            state = 0xCB;
        } else if (flags & 1) {
            actor[9] = 1;
            state = 0xCA;
        } else {
            actor[9] = 2;
            state = 0xCC;
        }
        actor[0xB] = state;
        return 1;
    }
    return 0;
}
#undef actor

/* Counts broken machines (small object 0x18) in story flags 0x220 (low bit) and 0x221: each call adds
   one; the fourth clears both and picks flag 0x2E0, whose headline is about vandalized machines. */
void func_8010DF3C(void) {
    if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_off(0x220);
        Sce_flag_off(0x221);
        ((void (*)(s32)) Sce_flag_pick_2E0)(0x2E0);
    } else if (Sce_flag_test(0x220) == 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_on(0x220);
    } else if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) == 0) {
        Sce_flag_off(0x220);
        Sce_flag_on(0x221);
    } else {
        Sce_flag_on(0x220);
    }
}

/* In stage 5 area 1, turns on one story flag of a machine: the first argument is the machine's number, the second
   is 0 for gone, 1 for broken, 2 for sold out. */
void func_8010DFE8(s32 machineNo, s32 which) {
    s32 bit;

    if (Game_stage_no == 0x105) {
        bit = (u8)machineNo * 4;
        bit += 0x681;
        Sce_flag_on(bit + (u8)which);
    }
}

/* Entry: runs the mode routine. */
void Small_obj19_main(u8 *obj) {
    Small_obj19_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80114184[];
/* Sets up a container that can be examined or hit. For variant 0 the
   placement's word at 0x3E is kept at 0x44 as a story flag that its contents
   need. Loads the model, turns it by byte 0xF and sets at 0x10 the box that
   Pl_examine_check tests. */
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
    M2C_FIELD(actor, u8 **, 0x10) = D_80114184;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_8011416C[])();

/* Runs the routine for the variant (container, container without its top, top
   in the air). All but the top also join the solid test and add a hit sphere
   0x2D above the position. */
void Small_obj19_play(u8 *obj) {
    ActorVector pos;

    D_8011416C[obj[3]]();
    if (obj[3] != 2) {
        func_80051B68((void *)obj, 7, 0, 0);
        pos = M2C_FIELD(obj, ActorVector *, 0x38);
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj[1], obj + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(obj, s32 *, 0x48) = 0;
    }
}

u8 *Effect_alloc(void);
void Small_obj_free(void *);

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj19_mode2(u8 *obj) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(obj, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(obj, u16 *, 0x3A) - 0x28;
        Small_obj_free(obj);
    }
}

/* Runs the routine for the action byte. */
void func_8010E260(u8 *obj) {
    D_80114178[obj[0x9]](obj);
}

void func_8010E6C4(void *arg0);
s32 func_8010EA20(void *);

/* Waiting container. Examined: goes to action 1. Hit with bit 0x20000000:
   rocks (action 2) if it has contents, else its top flies off with sound
   0x13D. A hit with bit 31 of the hit words moves it to mode 2, destroyed. */
void func_8010E29C(void *obj) {
    s32 hits;

    if (Player_examine_obj == obj) {
        M2C_FIELD(obj, s8 *, 9) = 1;
        M2C_FIELD(obj, s8 *, 0xA) = 0;
        return;
    }
    hits = M2C_FIELD(obj, s32 *, 0x48);
    if (hits & 0x20000000) {
        if (func_8010EA20(obj) & 0xFF) {
            M2C_FIELD(obj, s8 *, 9) = 2;
            return;
        }
        func_8010E6C4(obj);
        Sound_call2(0x13D, obj + 0x38);
        return;
    }
    if (hits < 0) {
        M2C_FIELD(obj, s8 *, 9) = 0;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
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

/* Examine the container: takes hold of the player, then shows the message for
   its contents (byte 0xD 0: message number in byte 0xE; 1: none; top bit:
   zenny; else item byte 0xE; nothing left: the empty message) and releases the
   player. Only zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void func_8010E340(u8 *obj) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (obj[0xA]) {
    case 0:
        if (func_80042238(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            obj[0xA]++;
        }
        break;
    case 1:
        if ((u8)func_8010EA20(obj)) {
            if (*(s8 *)(obj + 0xD) == 0) {
                func_80063BC8(obj + 0x38, 2, 0, *(s8 *)(obj + 0xE));
            } else if (*(s8 *)(obj + 0xD) != 1) {
                if (*(s8 *)(obj + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(obj + 0xD) & 0x7F) << 8) | obj[0xE]) * 10;
                    func_8005C150(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(obj + 0xC) + 0x400);
                } else if (*(s8 *)(obj + 0xE) != -1) {
                    func_8005C150(0, 0, (u8)*(s8 *)(obj + 0xE), 0);
                    Sce_flag_on(*(s8 *)(obj + 0xC) + 0x400);
                } else {
                    func_8005C150(0, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(0, 2, 0, 0);
        }
        obj[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            obj[9] = 0;
            obj[0xA] = 0;
        }
        break;
    }
}

extern s16 D_80114190[];
void func_8007BE08(s32, void *);

/* Rocks the container after a hit: sound 0x13C (not when byte 0xD is 1),
   sixteen frames of tilt from a table with a turn of 0x40 a frame, then for
   byte 0xD 1 the message in byte 0xE, and back to waiting once it closes. */
void func_8010E520(FallingPart *obj) {

    switch (obj->xA) {
    case 0:
        if (M2C_FIELD(obj, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)obj + 0x38);
        }
        M2C_FIELD(obj, u8 *, 0xF) = (obj->count + 0x10) & 0x3F;
        obj->xA++;
        /* fall through */
    case 1:
        obj->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(obj, s8 *, 0xF) != obj->count) {
            obj->matrix[0] = 0x1000;
            obj->matrix[1] = 0;
            obj->matrix[2] = 0x1000;
            obj->matrix[3] = 0;
            obj->matrix[4] = 0x1000;
            obj->matrix[5] = 0;
            obj->matrix[6] = 0;
            obj->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)D_80114190)[obj->count & 7] >> 2, obj->matrix);
            RotMatrixY(obj->count << 6, obj->matrix);
            obj->count = (obj->count + 1) & 0x3F;
        } else if (obj->xA == 2) {
            obj->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(obj, s8 *, 0xD) == 1 && M2C_FIELD(obj, s8 *, 0xE) != -1) {
            func_80063BC8((u8 *)obj + 0x38, 2, 0, M2C_FIELD(obj, s8 *, 0xE));
        }
        obj->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            obj->step = 0;
            obj->xA = 0;
            M2C_FIELD(obj, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *Small_obj_alloc(void);

/* The top flies off: makes a second object (variant 2) 0x50 above that points
   back to this one, changes this one to variant 1 and loads both models. */
void func_8010E6C4(void *obj) {
    u8 *self = obj;
    u8 *top = Small_obj_alloc();

    if (top != NULL) {
        top[0] = self[0];
        top[3] = 2;
        top[2] = self[2];
        M2C_FIELD(top, ActorVector *, 0x38) = M2C_FIELD(self, ActorVector *, 0x38);
        M2C_FIELD(top, u16 *, 0x3A) = M2C_FIELD(self, u16 *, 0x3A) - 0x50;
        top[9] = 0;
        top[0xB] = 0;
        M2C_FIELD(top, u8 **, 0x44) = self;
        Obj_model_set((s32)top, (s32)(top + 3));
        self[3] = 1;
        Obj_model_set((s32)self, (s32)(self + 3));
        M2C_FIELD(self, s32 *, 0x18) = 0x1000;
        M2C_FIELD(self, s32 *, 0x1C) = 0;
        M2C_FIELD(self, s32 *, 0x20) = 0x1000;
        M2C_FIELD(self, s32 *, 0x24) = 0;
        M2C_FIELD(self, s32 *, 0x28) = 0x1000;
        M2C_FIELD(self, s32 *, 0x2C) = 0;
        M2C_FIELD(self, s32 *, 0x30) = 0;
        M2C_FIELD(self, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)self)[0xF] << 6, self + 0x18);
        self[9] = 0;
    }
}

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_80109754;

/* Variant 1, the container without its top: rebuilds its matrix from byte
   0xB, a tilt from a table and a turn of 0x40 for each count. The flying top
   advances the count. */
void func_8010E79C(void *obj) {
    Actor_80109754 *self = obj;
    extern s16 D_80114190[];

    self->m[0] = 0x1000;
    self->m[1] = 0;
    self->m[2] = 0x1000;
    self->m[3] = 0;
    self->m[4] = 0x1000;
    self->t[0] = 0;
    self->t[1] = 0;
    self->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(D_80114190[self->facing & 7] >> 2, self->m);
    ((void (*)(s32, void *))RotMatrixY)(self->facing << 6, self->m);
}

extern s16 D_80114190[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010EAA8(FallingPart *);

/* The top in the air: rises, falls back and, at 0x50 above the container,
   turns the container back into variant 0 and frees itself. A container with
   byte 0xD 1 and byte 0xE 0x10 also throws out three actors at the start. */
void func_8010E828(FallingPart *top) {
    FallingPart *box = top->owner;
    s16 landing_y;

    switch (top->step) {
    case 0:
        top->fallSpeed = 0x200000;
        top->step = 1;
        top->height.fixed = top->y << 16;
        /* fallthrough */
    case 1:
        if ((box->xC & 0xFFFF00) == 0x100100) {
            func_8010EAA8(box);
        }
        top->step++;
        /* fallthrough */
    case 2:
        landing_y = box->y - 0x50;
        top->height.fixed -= top->fallSpeed;
        top->fallSpeed -= 0x40000;
        top->y = top->height.part.high;
        if (landing_y < top->y) {
            box->x3 = 0;
            box->routine = 1;
            box->step = 0;
            box->height.fixed = 0;
            box->fallSpeed = 0;
            Obj_model_set(box, &box->x3);
            box->matrix[0] = 0x1000;
            box->matrix[1] = 0;
            box->matrix[2] = 0x1000;
            box->matrix[3] = 0;
            box->matrix[4] = 0x1000;
            box->matrix[5] = 0;
            box->matrix[6] = 0;
            box->matrix[7] = 0;
            func_8007BAC8(0, box->matrix);
            RotMatrixY(box->count << 6, box->matrix);
            func_8007BE08(0, box->matrix);
            Small_obj_free(top);
        } else {
            top->matrix[0] = 0x1000;
            top->matrix[1] = 0;
            top->matrix[2] = 0x1000;
            top->matrix[3] = 0;
            top->matrix[4] = 0x1000;
            top->matrix[5] = 0;
            top->matrix[6] = 0;
            top->matrix[7] = 0;
            func_8007BE08(D_80114190[box->count & 7], top->matrix);
            RotMatrixY(((s8 *)top)[0xF] << 6, top->matrix);
            box->count++;
        }
        break;
    }
}

/* Says whether the container has something to give: not for byte 0xD 1 with
   byte 0xE 0x10, not while the story flag at 0x44 is clear, not once flag
   0x400 plus byte 0xC is set, and not when byte 0xE is -1. */
s32 func_8010EA20(void *obj) {
    u32 contents_key = M2C_FIELD(obj, u32 *, 0xC) & 0xFFFF00;
    s32 need_flag = M2C_FIELD(obj, s32 *, 0x44);

    if (contents_key == 0x100100) {
        goto none;
    }
    if (need_flag != 0) {
        if (Sce_flag_test(need_flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)obj)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)obj)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

u8 *Actor_alloc(void);

/* Makes three actors of kind 0x10 (routine 1) at this object's position,
   facing 0x600 apart. */
void func_8010EAA8(FallingPart *obj) {
    u8 *bytes = (u8 *)obj;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(bytes, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*Small_obj1C_mode_tbl[])();

/* A second kind of container: joins the solid test, runs the mode and adds a
   hit sphere of radius 0x32 0x2D above its position. */
void Small_obj1C_main(UpdateActor *obj) {
    ActorVector center;

    func_80051B68(obj, 7, 0, 0);
    Small_obj1C_mode_tbl[obj->routine](obj);
    center = *(ActorVector *)&obj->prevFixed.y;
    center.y -= 0x2D;
    Hit_sphere_add(&center, 0x32, 0, 0x8000, obj->x1, obj->pad48, 0x04000000, 0, 0x80);
    *(s32 *)obj->pad48 = 0;
}

extern u8 D_801141B0[];
/* Keeps the placement's word at 0x3E at 0x44 as a story flag that the
   contents need, loads the model, turns it in quarter turns by byte 0xF and
   sets at 0x10 the box that Pl_examine_check tests. */
void Small_obj1C_init(u8 *obj) {
    s32 unused[4];
    u8 flags = obj[0];
    s32 need_flag = M2C_FIELD(obj, s16 *, 0x3E);

    M2C_FIELD(obj, s16 *, 0x3E) = 0;
    obj[0] = flags | 6;
    M2C_FIELD(obj, s32 *, 0x44) = need_flag;
    Obj_model_set((s32) obj, (s32) (obj + 3));
    M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x1C) = 0;
    M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x24) = 0;
    M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x2C) = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(obj, s8 *, 0xF) << 10, obj + 0x18);
    M2C_FIELD(obj, s32 *, 0x40) = 0x808080;
    M2C_FIELD(obj, u8 **, 0x10) = D_801141B0;
    M2C_FIELD(obj, s32 *, 0x48) = 0;
    M2C_FIELD(obj, s32 *, 0x4C) = 0;
    obj[8]++;
}

/* Examined: moves to mode 2. A hit with bit 31 of the hit words moves it to
   mode 3, destroyed. */
void Small_obj1C_play(void *obj) {
    if (Player_examine_obj == obj) {
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
    if (M2C_FIELD(obj, s32 *, 0x48) < 0) {
        M2C_FIELD(obj, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010EF7C(TreasureEvent *);

/* Examine: takes hold of the player, shows the message for the contents (or
   that there is none), then releases the player and goes back to mode 1. Only
   zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void Small_obj1C_mode2(TreasureEvent *obj) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (obj->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            obj->step++;
        }
        break;
    case 1:
        if ((u8)func_8010EF7C(obj)) {
            if (obj->contents == 0) {
                func_80063BC8(&obj->pos, 2, 0, obj->amount);
            } else if (obj->contents != 1) {
                if (obj->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((obj->contents & 0x7F) << 8) | (u8)obj->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else if (obj->amount != -1) {
                    func_8005C150(1, 0, (u8)obj->amount, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        obj->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            obj->routine = 1;
            obj->step = 0;
        }
        break;
    }
}

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj1C_mode3(u8 *obj) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(obj, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(obj, u16 *, 0x3A) - 0x28;
        Small_obj_free(obj);
    }
}

/* Says whether this container has something to give: the story flag at 0x44,
   if any, is set, flag 0x400 plus byte 0xC is clear and byte 0xE is not -1. */
s32 func_8010EF7C(TreasureEvent *obj) {

    if (M2C_FIELD(obj, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(obj, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)obj)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)obj)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

/* Entry: runs the mode routine. */
void Small_obj1D_main(u8 *obj) {
    Small_obj1D_mode_tbl[obj[0x8]](obj);
}

/* Controller of a set of cars (shots of kind 4). Picks the set from the stage and the story phase, takes one shot
   for each car and keeps their slot numbers from 0x14 of this record. Frees itself where there is no set, which
   includes every area but area 0. */
void Small_obj1D_init(void *controllerArg) {
    typedef struct { u8 pad0[0x51]; s8 noGroup; } Game_80129ACC;
    typedef struct { s16 count; u8 pad2[6]; } Group_80129ACC;
    typedef struct {
        u8 flags;
        u8 pad1;
        u8 type;
        u8 kind;
        u8 pad4[4];
        u8 routine;
        u8 pad9[3];
        u8 group;
        u8 member;
        u8 padE[6];
        u8 slots[0xF8];
    } Actor_80129ACC;
    extern Group_80129ACC D_801141BC[];
    extern u8 Shot_pool[];
    extern void *D_80118548[];
    Actor_80129ACC *controller = controllerArg;
    Game_80129ACC *game = (Game_80129ACC *)&Game_work;
    Actor_80129ACC *car;
    s16 i;

    switch (*(s8 *)&Game_stage_no) {
    case 5:
        if (*(s8 *)&Game_story_phase == 0) {
            controller->kind = 0;
        } else if (*(s8 *)&Game_story_phase == 1) {
            controller->kind = 1;
        } else if (*(s8 *)&Game_story_phase < 8) {
            controller->kind = 2;
        } else {
            controller->kind = 3;
        }
        break;
    case 6:
        if (*(s8 *)&Game_story_phase == 0) {
            controller->kind = 4;
        } else if (*(s8 *)&Game_story_phase < 6) {
            controller->kind = 5;
        } else if (*(s8 *)&Game_story_phase < 8) {
            controller->kind = 6;
        } else {
            controller->kind = 7;
        }
        break;
    case 8:
        if (*(s8 *)&Game_story_phase < 8) {
            controller->kind = 8;
        } else {
            controller->kind = 9;
        }
        break;
    case 0x19:
        controller->kind = 0xA;
        break;
    default:
        controller->kind = 0xFF;
        break;
    }
    if (game->noGroup) {
        controller->kind = 0xFF;
    }
    if (controller->kind == 0xFF) {
        ((void (*)(void *))Small_obj_free)(controller);
    } else {
        for (i = 0; i < D_801141BC[controller->kind].count; i++) {
            car = ((Actor_80129ACC *(*)(void))Shot_alloc)();
            if (car != 0) {
                car->flags = 5;
                car->type = 4;
                car->group = controller->kind;
                car->member = i;
                ((u8 *)(i + (s32)controller))[0x14] = (u32)((u8 *)car - (u8 *)Shot_pool) / 0x10C;
                D_80118548[i] = car;
            }
        }
        controller->routine++;
    }
}

void func_8010F32C();
void func_8010F3DC(s32 arg0);
void func_8010FCD0(s32 arg0);

/* One frame for the set of cars: unpack the slot numbers, run the distance and right-of-way checks, then set each
   car's speed. */
void Small_obj1D_play(s32 controller) {
    func_8010F32C();
    func_8010F3DC(controller);
    func_8010FCD0(controller);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("D_801141BC");
extern void *D_80118548[];

/* Gives back every car of the set, then the controller. */
void Small_obj1D_free(u8 *controller) {
    s16 i;

    for (i = 0; i < groups80129D1C[controller[3]].count; i++) {
        Shot_free(D_80118548[i]);
    }
    Small_obj_free(controller);
}

/* Does nothing. */
void Small_obj1D_mode3(EVE_WORK *work) {
}

extern u8 D_80118588[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("D_801141BC");

/* Copies the set's slot numbers, packed four to a word from 0x14 of the controller, into the byte list D_80118588. */
void func_8010F32C(u8 *controller)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(controller + 0x14 + (i >> 2) * 4);
            D_80118588[i] = word;
        } else {
            D_80118588[i] = word >> ((i & 3) << 3);
        }
    }
}

#include "stage_group_body_80129e84.h"
#include "stage_w3_group.h"
extern GroupMember Shot_pool[];
void func_8010F6C4(void *arg, void *arg2);
s16 func_8010F900();

/* For each car of the set: compares it with every other one for the distance ahead (which sets 0x2 and 0x4
 * of its flags). A waiting car (bit 0x20) goes on once the way has tested clear for 16 frames; with bit 0x40
 * it first runs down its wait timer and then needs only one clear frame. */
void func_8010F3DC(s32 controllerArg) {
    u8 *controller = (u8 *)controllerArg;
    GroupView80129E84 *member;
    GroupBody80129E84 *body;
    s16 i;
    s16 j;
    s16 clear = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        member = (GroupView80129E84 *)&Shot_pool[D_80118588[i]];
        member->body.flags &= 0xF9;
        body = &member->body;
        for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
            if (i != j) {
                func_8010F6C4(member, &Shot_pool[D_80118588[j]]);
            }
        }
        if (body->flags & 0x20) {
            if ((body->flags & 0x50) == 0x50) {
                if (body->timer > 0) {
                    body->timer--;
                    continue;
                }
                body->flags &= 0xEF;
                body->timer = 0xF;
            }
            for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
                if (i != j) {
                    clear = func_8010F900(member, &Shot_pool[D_80118588[j]]);
                    if (!clear) {
                        break;
                    }
                }
            }
            if (clear) {
                if (++body->timer >= 0x10) {
                    body->timer = 0;
                    if (!(body->flags & 0x40)) {
                        body->flags |= 1;
                    }
                    body->flags &= 0xCF;
                }
            } else {
                body->timer = 0;
            }
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 side;
    u8 facing;
    u8 padE;
    u8 flags;
    s16 height;
    u8 pad12[2];
    s16 gap;
} Contact_8012A16C;

typedef struct {
    u8 pad0[9];
    u8 kind;
    u8 padA[0xA];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[0xCC - 0x46];
    Contact_8012A16C contact;
} Actor_8012A16C;

/* When the other car is in the same lane of the 0x200 grid and ahead within the braking distance: keeps the
   distance, takes the other's speed limit if this car is faster and sets bit 2. Closer than 0x3C0 it sets bit 4
   and the limit 0. */
void func_8010F6C4(void *carArg, void *otherArg) {
    Actor_8012A16C *car = carArg;
    Actor_8012A16C *other = otherArg;
    Contact_8012A16C *mine = &car->contact;
    Contact_8012A16C *theirs = &other->contact;
    s16 n;
    s16 lane;
    s16 otherLane;
    s16 height;
    s32 diff;
    s32 limit;

    n = car->contact.facing | (car->contact.side << 2) | (other->contact.facing << 4) | (other->contact.side << 6);
    if (n & 1) {
        lane = (car->z >> 9) + 0x40;
        otherLane = (other->z >> 9) + 0x40;
        if (car->kind == 2 && (n & 0xC) == 8) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0 || (n & 0xF3) == 0xB3 || (n & 0xF3) == 0x91)) {
            otherLane++;
        }
    } else {
        lane = (car->x >> 9) + 0x40;
        otherLane = (other->x >> 9) + 0x40;
        if (car->kind == 2 && (n & 0xC) == 0xC) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0x10 || (n & 0xF3) == 0xE2 || (n & 0xF3) == 0xC0)) {
            otherLane++;
        }
    }
    if (lane == otherLane) {
        diff = car->speed - other->speed;
        limit = (diff * ((diff >> 4) + 6)) >> 4;
        if (car->speed > 0x100 || car->speed == 0) {
            limit += 0x600;
        } else {
            limit += 0x400;
        }
        if (n & 1) {
            n = ((n & 3) - 2) * (other->x - car->x);
        } else {
            n = ((n & 3) - 1) * (other->z - car->z);
        }
        if (n >= 0 && n < limit && n < mine->gap) {
            do { height = theirs->height; } while (0);
            if (car->speed > height) {
                mine->height = height;
            }
            mine->flags |= 2;
            if (n < 0x3C0) {
                mine->flags |= 4;
                mine->height = 0;
            }
            do { mine->gap = n; } while (0);
        }
    }
}

s32 func_8010FB38(s16 *box, s16 side, s16 gap, s16 slack);

typedef struct {
    u8 pad0[3];
    u8 ways;
    u8 pad4[4];
} Step_8012A3A8;

typedef struct {
    Step_8012A3A8 *steps;
    u8 pad4[9];
    u8 side;
    u8 step;
} Work_8012A3A8;

typedef struct {
    u8 pad0[0x14];
    u16 x, y, z;
    u8 pad1A[0xCC - 0x1A];
    Work_8012A3A8 work;
} Actor_8012A3A8;

#define CLEAR_8012A3A8(side, gap, slack) \
    ((s16 (*)(s16 *, s32, s32, s32))func_8010FB38)(box, side, gap, slack)

/* Returns 1 when the way is clear: none of the squares named by the bits of the current route step holds the other
   car. The squares are placed from this car's square, one on when it heads in direction 3 or 2. */
s16 func_8010F900(u8 *carArg, u8 *otherArg) {
    s16 box[4];
    Actor_8012A3A8 *car = (Actor_8012A3A8 *)carArg;
    Actor_8012A3A8 *other = (Actor_8012A3A8 *)otherArg;
    Work_8012A3A8 *work = &car->work;
    s16 side = work->side;
    u8 ways;
    s16 clear;
    s16 squareX, squareZ;

    squareX = ((s16)car->x >> 9) + 0x40;
    if (side == 3) {
        box[0] = squareX + 1;
    } else {
        box[0] = squareX;
    }
    squareZ = ((s16)car->z >> 9) + 0x40;
    if (side == 2) {
        box[1] = squareZ + 1;
    } else {
        box[1] = squareZ;
    }
    box[2] = ((s16)other->x >> 9) + 0x40;
    box[3] = ((s16)other->z >> 9) + 0x40;
    ways = work->steps[work->step].ways;
    clear = 1;
    if (ways & 1) {
        if (CLEAR_8012A3A8(side, 1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x10) {
        if (CLEAR_8012A3A8((side + 2) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 2) {
        if (CLEAR_8012A3A8(side, 2, 0x10) == 0) goto blocked;
    }
    if (ways & 0x20) {
        if (CLEAR_8012A3A8((side + 2) & 3, -2, 0x10) == 0) goto blocked;
    }
    if (ways & 4) {
        if (CLEAR_8012A3A8(side, 3, 0x10) == 0) goto blocked;
    }
    if (ways & 0x40) {
        if (CLEAR_8012A3A8((side + 2) & 3, -3, 0x10) == 0) goto blocked;
    }
    if (ways & 8) {
        if (CLEAR_8012A3A8((side + 3) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x80) {
        if (CLEAR_8012A3A8((side + 3) & 3, 0, 6) == 0) {
        blocked:
            clear = 0;
        }
    }
    return clear;
}
#undef CLEAR_8012A3A8

/* box is one square and then another, as x and z. Returns 0 when the second lies in the strip `gap` squares from the
   first on the given side (0 -z, 1 -x, 2 +z, 3 +x), reaching `slack` squares to one end and 1 to the other. */
s32 func_8010FB38(s16 *box, s16 side, s16 gap, s16 slack) {
    s16 x = box[0];
    s16 y = box[1];
    s16 px = box[2];
    s16 py = box[3];
    s8 miss = 1;

    switch (side) {
    case 0:
        if (py == y - gap && px >= x - slack && px <= x + 1) {
            miss = 0;
        }
        break;
    case 1:
        if (px == x - gap && py >= y - 1 && py <= y + slack) {
            miss = 0;
        }
        break;
    case 2:
        if (py == y + gap && px >= x - 1 && px <= x + slack) {
            miss = 0;
        }
        break;
    case 3:
        if (px == x + gap && py >= y - slack && py <= y + 1) {
            miss = 0;
        }
        break;
    }
    return miss;
}

#include "stage_w3_group.h"
extern GroupInfo D_801141BC[];
extern GroupMember Shot_pool[];
void func_8010FD94(GroupMember *member);

/* Sets the speed limit of every car of the set. */
void func_8010FCD0(s32 controller) {
    s16 i;

    for (i = 0; i < D_801141BC[((u8 *)controller)[3]].count; i++) {
        func_8010FD94(&Shot_pool[D_80118588[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Sets a car's speed limit (0xDC). Told to stop (bit 0x10) the limit is 0, and once the car stands it becomes a
   waiting car; the top three bits of the route step give a wait of 15, 30 or 240 frames. With no car ahead it takes
   0x140 (bit 1) or the cruise speed of its row. */
void func_8010FD94(GroupMember *member) {
    u8 attr = (*(u8 **)(W4BASE + 0xCC))[W4BASE[0xDA] * 8 + 2];
    u8 flags = W4BASE[0xDB];
    u8 group = attr & 0xE0;

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(s16 *)(W4BASE + 0xDC) = 0;
            if (*(s16 *)(W4BASE + 0x44) == 0) {
                if (attr & 0x80) {
                    W4BASE[0xDB] |= 0x60;
                    if (group == 0x80) {
                        *(s16 *)(W4BASE + 0xE8) = 0xF;
                    } else if (group == 0xA0) {
                        *(s16 *)(W4BASE + 0xE8) = 0x1E;
                    } else {
                        *(s16 *)(W4BASE + 0xE8) = 0xF0;
                    }
                } else {
                    W4BASE[0xDB] |= 0x20;
                }
                *(s16 *)(W4BASE + 0x4C) = 0;
            }
        } else if (!(flags & 2)) {
            if (flags & 1) {
                *(s16 *)(W4BASE + 0xDC) = 0x140;
            } else {
                *(s16 *)(W4BASE + 0xDC) = (*(u8 **)(W4BASE + 0xD0))[*(s8 *)(W4BASE + 0xD) * 8 + 2] << 4;
            }
        }
    }
}

/* Small object 0x1F, variant 0: a model kept at floor height under the object at 0x44, turning with it
   and taller if its byte 3 is set. Freed when the pointer at 0x44 finds that object's byte 0 clear. */
void func_8010FE78(u8 *actor) {
    s32 scale[4];
    ActorVector rot;
    u8 *owner;

    if (**(s8 **)(actor + 0x44) == 0) {
        Small_obj_free(actor);
    } else {
        switch (actor[8]) {
        case 0:
            actor[0] |= 6;
            Obj_model_set((s32)actor, (s32)(actor + 3));
            *(s32 *)(actor + 0x40) = 0x808080;
            actor[8]++;
        case 1:
            owner = *(u8 **)(actor + 0x44);
            rot = *(ActorVector *)(owner + 0x54);
            rot.x = 0;
            rot.z = 0;
            RotMatrixYXZ(&rot, actor + 0x18);
            scale[0] = 0x600;
            if (owner[3]) scale[1] = 0x400; else scale[1] = 0x200;
            scale[2] = 0x600;
            ScaleMatrix(actor + 0x18, scale);
            *(ActorVector *)(actor + 0x38) = *(ActorVector *)(owner + 0x14);
            *(s16 *)(actor + 0x3A) = -1;
            break;
        }
    }
}

#include "stage_vec_10ffb0.h"

/* Small object 0x1F, variant 1: a model set once at x 0, z 0x200 on the floor. Freed while Scene_step
   is 0xB. */
void func_8010FFB0(u8 *actor) {
    s32 scale[4];
    SVec10FFB0 turn;

    if (Scene_step == 0xB) {
        Small_obj_free(actor);
    } else if (actor[8] == 0) {
        actor[0] |= 6;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        *(u32 *)(actor + 0x40) = 0x808080;
        turn.x = 0;
        turn.y = 0;
        turn.z = 0;
        RotMatrixYXZ(&turn, actor + 0x18);
        scale[2] = scale[1] = scale[0] = 0x200;
        ScaleMatrix(actor + 0x18, scale);
        *(s16 *)(actor + 0x3A) = -1;
        *(s16 *)(actor + 0x38) = 0;
        *(s16 *)(actor + 0x3C) = 0x200;
        actor[8]++;
    }
}

/* Runs the routine for the variant byte. */
void Small_obj1F_main(u8 *obj) {
    D_80114224[obj[0x3]](obj);
}

/* Puts the player in scripted mode at the place x y z facing the given heading. */
void func_801100C0(s16 x, s16 y, s16 z, s16 heading) {
    Player_mode = 3;
    Player_action = 1;
    Player_place_x = x;
    Player_place_y = y;
    Player_place_z = z;
    Player_place_x_fixed = x << 0x10;
    Player_place_y_fixed = y << 0x10;
    Player_place_z_fixed = z << 0x10;
    Player_place_rot_x = 0;
    Player_place_heading = heading;
    Player_place_rot_z = 0;
    Player_place_anim = 0;
    Player_status_flag |= 0x10;
}

#include "stage_w5_spawn_80110150.h"
extern Group_80110150 D_80114374[];
extern s32 D_800C1C60;

/* Makes the balloons of the current rank from its spot table: colour and size from the spot, a random
   height and speed, and the caller's id as their owner. */
M2C_UNK func_80110150(void *game) {
    Group_80110150 *group = &D_80114374[D_800C1C60];
    Spot_80110150 *spot = group->spots;
    u8 *balloon;
    s32 angle;
    s32 i;

    for (i = 0; i < group->count; i++, spot++) {
        balloon = Shot_alloc();
        if (balloon != NULL) {
            balloon[0] = 1;
            balloon[2] = 0x26;
            balloon[0xC] = spot->kind;
            balloon[0xD] = spot->variant;
            balloon[0xE] = 0;
            balloon[0xF] = ((u8 *)game)[1];
            *(u16 *)(balloon + 0x14) = spot->x;
            *(u16 *)(balloon + 0x18) = spot->z;
            if (*(s8 *)(balloon + 0xC) != 0) {
                *(s16 *)(balloon + 0x16) = -(((rand() & 0xF) + 1) * 7 + 0x78);
                *(s32 *)(balloon + 0xCC) = (rand() & 3) * 10 + 0x64;
            } else {
                *(s16 *)(balloon + 0x16) = -(((rand() & 0xF) + 1) * 5 + 0x78);
                *(s32 *)(balloon + 0xCC) = (rand() & 3) * 10 + 0x32;
            }
            angle = rand() & 0xF00;
            *(s16 *)(balloon + 0x44) = (u32)(rsin(angle) * *(s32 *)(balloon + 0xCC)) >> 12;
            *(s16 *)(balloon + 0x48) = (u32)(rcos(angle) * *(s32 *)(balloon + 0xCC)) >> 12;
        }
    }
}

#include "stage_w6_rank.h"

/* Puts a time into the table of three best (lower is better), moving names down with it. Returns the
   place 0 to 2, or 3 if it does not get in; the new entry's name is not written here. */
s32 func_80110314(W6Rank110314 *ranks, u32 score) {
    s32 i;
    s32 j;
    s32 letter;

    for (i = 0; i < 3; i++) {
        if (ranks[i].score >= score) {
            for (j = 2; j > i; j--) {
                ranks[j].score = ranks[j - 1].score;
                for (letter = 0; letter < 4; letter++) {
                    ranks[j].name[letter] = ranks[j - 1].name[letter];
                }
            }
            ranks[i].score = score;
            return (u8)i;
        }
    }
    return 3;
}

extern s32 D_8011422C[][2];
extern s32 D_80114244;
extern s32 D_80114248;

/* Sets the zenny the win message pays: by rank from the prize table, and for rank 3 the base prize
   plus the square of the half seconds (15 frames) under the time limit. */
void func_801103A8(u8 *actor)
{
    s32 prize;
    s32 margin;

    if (D_800C1C60 == 3) {
        margin = (u32)(D_80114248 - (*(s32 *)(actor + 0x48) & ~3)) / 15;
        prize = D_80114244;
        prize += margin * margin;
    } else {
        prize = D_8011422C[D_800C1C60][0];
    }
    ((void (*)(s32, u8 *))func_8005C224)(prize, actor);
}

#include "stage_limit_80110434.h"
extern Limit80110434 D_80114230[];

/* Balloon game over test: returns 1 when the time has reached the rank's limit or no live balloon of
   colour not 0 is left. */
s32 func_80110434(u8 *actor) {
    Member80110434 *balloon;
    s32 i;

    if (*(u32 *)(actor + 0x48) >= D_80114230[D_800C1C60].limit) {
        return 1;
    }
    balloon = (Member80110434 *)Shot_pool;
    for (i = 0; i < 0x20; i++, balloon++) {
        if (balloon->used != 0 && balloon->kind == 0x26 && balloon->flag != 0) {
            return 0;
        }
    }
    return 1;
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK func_80110150(void *);
extern u8 Sound_fade_bits;

/* Start of the balloon game: once the player can be taken over, makes the balloons and places the
   player; after the fades, starts the music and the announcer's first message. */
void Small_obj33_init(void *game) {
    u8 step;

    step = M2C_FIELD(game, u8 *, 9);
    switch (step) {                              /* irregular */
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_80110150(game);
            Sound_fade_request(0x10);
            func_801100C0(0, -1, 0x300, 0);
            M2C_FIELD(game, u8 *, 9) = (u8) (M2C_FIELD(game, u8 *, 9) + 1);
            return;
        }
        return;
    case 1:
        if ((Screen_fade_state == 0) && (Sound_fade_bits == 0)) {
            Sound_call(0x21, 1, 0);
            MojiTaskExec2(0, 0xD);
            M2C_FIELD(game, u8 *, 9) = 0U;
            M2C_FIELD(game, u8 *, 8) = (u8) (M2C_FIELD(game, u8 *, 8) + 1);
        }
        break;
    }
}
RODATA_FILE(04);
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0xC - 0xA];
    u8 xC;
    u8 padD[0x48 - 0xD];
    u32 score;
} Game_801105AC;

typedef struct {
    u32 value;
} Rank_801105AC;

typedef struct {
    u8 pad0[0x14];
    s16 pos[4];
} Player_801105AC;

#define TALKING_801105AC (*(s32 *)&Moji_flag & 0x8000000)

/* Runs the balloon-popping game: shows the rank's time limit, counts frames until it ends, then win or
   lose, prize (zenny, or item 0x5C the first time at rank 3), rank up or best times and name entry,
   and asks to play again. */
void Small_obj33_play(void *arg) {
    extern s16 D_800AD146;
    extern u8 D_80118598;
    void Obj_work_flag_change();
    s32 Sound_seq_playing_check();
    M2C_UNK Cd_xa_play();
    M2C_UNK func_80053AA4();
    M2C_UNK func_8005C218();
    M2C_UNK func_8005C230();
    M2C_UNK func_8005C24C();
    Game_801105AC *game = arg;
    s32 slot = 0; /* first message task: its answer is read in case 6 */

    switch (game->step) {
    case 0:
        if (!TALKING_801105AC) {
            Sound_fade_request(0x10);
            MojiTaskExec2(0, D_800C1C60 + 0x16);
            game->step++;
        }
        break;
    case 1:
        if (!TALKING_801105AC && Sound_fade_bits == 0) {
            func_80042314(&Player_work);
            Sound_call2(0x16D, ((Player_801105AC *)&Player_work)->pos);
            D_800AD146 = 0x50;
            Cd_xa_play(0x2001000E);
            game->score = 0;
            game->xC = 0;
            MojiTaskExec2(2, 0x1A);
            MojiTaskExec2(3, D_800C1C60 + 0x28);
            game->step++;
        }
        break;
    case 2:
        if ((func_80110434((u8 *)game) & 0xFF) == 0) {
            game->score++;
        } else {
            game->step++;
        }
        break;
    case 3:
        if (func_80042238(&Player_work) != 0) {
            Sound_call2(0x16D, ((Player_801105AC *)&Player_work)->pos);
            Sound_fade_request(0x40);
            func_80053AA4(2);
            func_80053AA4(3);
            if (game->score >= D_80114230[D_800C1C60].limit) {
                MojiTaskExec2(0, 0x20);
            } else {
                MojiTaskExec2(0, 0x1F);
            }
            game->step++;
        }
        break;
    case 4:
        if (!TALKING_801105AC && Sound_fade_bits == 0) {
            if (game->score >= D_80114230[((Rank_801105AC *)&D_800C1C60)->value].limit) {
                MojiTaskExec2(0, 0x10);
                Sound_call(0x22, 1, 0);
                D_80118598 = 0xFF;
            } else {
                Sce_karma_add(7);
                if (Sce_flag_test(0x315) == 0) {
                    if (((Rank_801105AC *)&D_800C1C60)->value == 3) {
                        func_8005C218(0x5C);
                        MojiTaskExec2(0, 0x12);
                        Sce_flag_on(0x315);
                        Sound_call(0x23, 1, 0);
                    } else {
                        func_801103A8((u8 *)game);
                        MojiTaskExec2(0, 0x11);
                        Sound_call(0x23, 1, 0);
                    }
                    D_80118598 = 0xFF;
                } else {
                    D_80118598 = func_80110314((W6Rank110314 *)((u8 *)&D_800C1C60 - 0xC), game->score);
                    if (D_80118598 == 0) {
                        func_801103A8((u8 *)game);
                        MojiTaskExec2(0, 0x13);
                        Sound_call(0x24, 1, 0);
                        Sound_call2(0x16E, (s16 *)&Player_pos);
                    } else {
                        func_801103A8((u8 *)game);
                        MojiTaskExec2(0, 0x11);
                        Sound_call(0x23, 1, 0);
                    }
                }
                if (((Rank_801105AC *)&D_800C1C60)->value < 3) {
                    ((Rank_801105AC *)&D_800C1C60)->value++;
                }
            }
            game->step++;
        }
        break;
    case 5:
        if (!TALKING_801105AC) {
            if (D_80118598 < 3) {
                func_8005C24C(D_80118598 + 0xC);
                MojiTaskExec2(0, 0x24);
            } else {
                MojiTaskExec2(0, 0x1D);
            }
            game->step++;
        }
        break;
    case 6:
        if (!TALKING_801105AC && Sound_seq_playing_check(0) == 0) {
            if (Moji_flag[slot] != 0) {
                game->step = 0;
                game->routine++;
            } else {
                Screen_fade_start(9);
                game->step++;
            }
        }
        break;
    case 7:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x18, 0x80);
            game->step++;
        }
        break;
    case 8:
        func_80110150(game);
        func_801100C0(0, -1, 0x300, 0);
        Screen_fade_start(1);
        game->step++;
        break;
    case 9:
        if (Screen_fade_state == 0) {
            game->step = 0;
        }
        break;
    }
    func_8005C230(game->score);
}
#undef TALKING_801105AC

extern s16 D_800AD146;

/* Leaving the game: shows the closing message, asks for the change to stage 8 area 2, and when that is
   under way releases the player and frees itself. */
void Small_obj33_mode2(u8 *actor) {
    u8 mode;
    u8 step = actor[9];
    s8 state;

    switch (step) {
    case 0:
        MojiTaskExec2(0, 0x15);
        actor[9]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Area_change_state = 1;
            do {
            Area_change_stage_no = 8;
            mode = 2;
            } while (0);
            Area_change_pos = -0xBE;
            Area_change_pos_y = -0x41;
            Area_change_pos_z = 0x296;
            Area_change_heading = 0x800;
            Area_change_area_no = mode;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xA;
            Area_change_fade_in = 2;
            actor[9]++;
        }
        break;
    case 2:
        do { state = Area_change_state; } while (0);
        if (state == step) {
            Area_change_state++;
            func_80042314(&Player_work);
            D_800AD146 = 0x7F;
            Small_obj_free(actor);
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Small_obj33_main(u8 *obj) {
    Small_obj33_mode_tbl[obj[0x8]](obj);
}

extern s32 (*Small_obj39_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj39_main(void *bomb) {
    Small_obj39_mode_tbl[M2C_FIELD(bomb, u8 *, 8)]();
    M2C_FIELD(bomb, s32 *, 0x48) = 0;
}

extern u8 D_801143A8[];

/* Sets up a fixed object turned by quarter turns (byte 0xF), with its matrix, light and box. */
void Small_obj39_init(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    RotMatrixY(*(s8 *)(actor + 0xF) << 10, actor + 0x18);
    *(s32 *)(actor + 0x40) = 0x808080;
    *(u8 **)(actor + 0x10) = D_801143A8;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x4C) = 0;
    actor[8]++;
}

M2C_UNK Hit_sphere_add(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8 *, s32, s32, s32);

/* Queues the object for the test against solid objects, refuses being the examine target and adds its
   hit sphere for this frame. */
void Small_obj39_play(UpdateActor *object) {
    func_80051B68(object, 7, 0, 0);
    if (Player_examine_obj == object) {
        Player_examine_obj = NULL;
    }
    Hit_sphere_add(&object->prevFixed.y, 0x28, 0, 0x8000, (s32) object->x1, object->pad48, 0x04000000, 0, 0x80);
}

extern void (*D_80118064[])();
extern void (*D_80118054[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80118054[work[3]];
    } else {
        handler = D_80118064[work[3]];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void func_80110DB0(u8 *emitter) {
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

s32 Effect_free(void *);

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void func_80110EA8(u8 *particle) {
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
void func_80110FE4(u8 *emitter) {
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
void func_80111108(void *particle) {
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
void func_80111248(u8 *emitter) {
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
void func_80111370(u8 *particle) {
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
void func_80111420(u8 *emitter) {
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
void func_8011154C(FadingSpark *particle) {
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
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_8011822C[];

/* Starts the palette animation chosen by byte 3, the variant. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011822C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_8011193C(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_8011193C(PaletteAnim *anim);
void func_80111748(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8011193C(work)) {
        Close_EVE_WORK(work);
    }
    func_80111748((PaletteAnim *)work);
}

extern PaletteTarget D_80118298[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_80111748(PaletteAnim *anim) {
    s32 first = D_80118298[anim->kind].first;
    u16 blend = D_80118298[anim->kind].blend;
    s32 count = D_80118298[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 func_8011193C(PaletteAnim *anim) {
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
void Eve_work0F_main(u8 *obj) {
    Eve_work0F_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80118345;
extern u8 D_8011837F[];
extern u8 D_801183B9[];
extern u8 D_801183F3[];
extern u8 D_8011842D[];
s32 Model_find();

/* Finds model 0x40100 (frees itself without it) and starts five texture animations. */
void Eve_work0F_init(u8 *eve) {
    if ((*(s32 *)(eve + 0x20) = Model_find(0x40100)) == 0) {
        Close_EVE_WORK(eve);
        return;
    }
    eve[0x15] = 0;
    eve[0x18] = 0;
    eve[0x17] = 0;
    eve[0x16] = 0;
    eve[0x14] = 0;
    eve[0x19] = D_80118345;
    eve[0x1A] = D_8011837F[eve[0x15] * 2];
    eve[0x1B] = D_801183B9[eve[0x16] * 2];
    eve[0x1C] = D_801183F3[eve[0x17] * 2];
    eve[0x1D] = D_8011842D[eve[0x18] * 2];
    eve[8]++;
}

#include "stage_st03_track.h"
extern St03TrackStep D_80118344[][29];
extern u8 D_80118468[][4];
extern u8 D_80118469[][4];
extern u8 D_8011846A[][4];
extern u8 D_8011846B[][4];
void Model_quads_get(St03TrackWork *, void *, s32, s32);
void Quad_uv_get(u8 *, void *, s32);
void Quad_uv_set(void *, s32, u8 *);

/* Steps the five texture animations: a new frame moves quad i's texture 0x30 texels per frame number in u. */
void Eve_work0F_play(u8 *eve) {
    u8 rect[8];
    St03TrackWork work;
    u8 *track;
    s16 i;

    Model_quads_get(&work, *(void **)(eve + 0x20), 0, 6);
    for (i = 0; i < 5; i++) {
        track = eve + i;
        if (--track[0x19] == 0) {
            if (D_80118344[i][++track[0x14]].frame == 0xFF) {
                track[0x14] = 0;
            }
            track[0x19] = D_80118344[i][track[0x14]].time;
            Quad_uv_get(rect, work.data, i);
            rect[0] = D_80118468[i][0] + D_80118344[i][track[0x14]].frame * 0x30;
            rect[2] = D_80118469[i][0] + D_80118344[i][track[0x14]].frame * 0x30;
            rect[4] = D_8011846A[i][0] + D_80118344[i][track[0x14]].frame * 0x30;
            rect[6] = D_8011846B[i][0] + D_80118344[i][track[0x14]].frame * 0x30;
            Quad_uv_set(work.data, i, rect);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work12_main(u8 *obj) {
    Eve_work12_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80118485;
extern u8 D_801184BF[];
extern u8 D_801184F9[];
extern u8 D_80118533[];
extern u8 D_8011856D[];

/* Finds model 0x30100 (frees itself without it) and starts its texture animations. Only two are stepped:
   the writes to 0x18 to 0x1A look like leftovers of a five-channel copy. */
void Eve_work12_init(u8 *eve) {
    if ((*(s32 *)(eve + 0x1c) = Model_find(0x30100)) == 0) {
        Close_EVE_WORK(eve);
        return;
    }
    eve[0x15] = 0;
    eve[0x18] = 0;
    eve[0x17] = 0;
    eve[0x16] = 0;
    eve[0x14] = 0;
    eve[0x16] = D_80118485;
    eve[0x17] = D_801184BF[eve[0x15] * 2];
    eve[0x18] = D_801184F9[eve[0x16] * 2];
    eve[0x19] = D_80118533[eve[0x17] * 2];
    eve[0x1a] = D_8011856D[eve[0x18] * 2];
    eve[8]++;
}

#include "stage_track_111e3c.h"
extern Step111E3C D_80118484[][29];
extern u8 D_801184F8[];
extern u8 D_801184FA[];
extern u8 D_801184FB[];
extern u8 D_80118500[];
extern u8 D_80118501[];
extern u8 D_80118502[];
extern u8 D_80118503[];

/* Steps two texture animations: the frame picks a cell of 64 by 48 texels, four to a row. */
void Eve_work12_play(u8 *eve) {
    u8 rect[8];
    St03TrackWork work;
    u8 *track;
    u32 frame;
    s16 i;

    for (i = 0; i < 2; i++) {
        track = eve + i;
        if (--track[0x16] == 0) {
            if (D_80118484[i][++track[0x14]].frame == 0xFF) {
                track[0x14] = 0;
            }
            track[0x16] = D_80118484[i][track[0x14]].time;
            Model_quads_get(&work, *(void **)(eve + 0x1C), 0, 5);
            Quad_uv_get(rect, work.data, i);
            frame = D_80118484[i][track[0x14]].frame;
            frame <<= 16;
            rect[0] = D_801184F8[i * 4] + (frame >> 10);
            rect[2] = D_801184F9[i * 4] + (frame >> 10);
            rect[4] = D_801184FA[i * 4] + (frame >> 10);
            rect[6] = D_801184FB[i * 4] + (frame >> 10);
            rect[1] = D_80118500[i * 4] + (frame >> 18) * 48;
            rect[3] = D_80118501[i * 4] + (frame >> 18) * 48;
            rect[5] = D_80118502[i * 4] + (frame >> 18) * 48;
            rect[7] = D_80118503[i * 4] + (frame >> 18) * 48;
            Quad_uv_set(work.data, i, rect);
        }
    }
}

