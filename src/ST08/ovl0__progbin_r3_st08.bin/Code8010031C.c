#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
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
extern SCE_TBL St08_area5_actor_tbl;
extern SCE_TBL St08_area1_actor_tbl;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene55_step_tbl[])(u8 *);
extern void (*Scene57_step_tbl[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*Npc_stand_step_tbl[])(u8 *);
extern void (*Npc_patrol_step_tbl[])(u8 *);
extern void (*Npc_circuit_step_tbl[])(u8 *);
extern void (*Npc_wander_step_tbl[])(u8 *);
extern void (*Npc_talk_step_tbl[])(u8 *);
extern void (*Npc_talk2_step_tbl[])(u8 *);
extern void (*Npc_talk_side_step_tbl[])(u8 *);
extern void (*Npc_talk_save_step_tbl[])(u8 *);
extern void (*Npc_talk_anim8_step_tbl[])(u8 *);
extern void (*Actor08_mode0_act_tbl[])(u8 *);
extern void (*Actor08_mode1_act_tbl[])(u8 *);
extern void (*Actor08_mode2_act_tbl[])(u8 *);
extern void (*Actor4A_r1_act_tbl[])(u8 *);
extern void (*Shot04_mode_tbl[])(u8 *);
extern void (*Shot11_variant_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Small_obj18_mode2_act_tbl[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_80114178[])(u8 *);
extern void (*Small_obj1D_mode_tbl[])(u8 *);
extern void (*Small_obj1F_variant_tbl[])(u8 *);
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
void St08_exit_locks_set(void);
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern s8 Area_change_pos_from_list;
extern s8 Player_weapon_right_no;
extern s8 Player_weapon_left_no;
extern s8 Player_weapon_mode;
extern s32 St08_area_bg_tbl[];
extern s32 St08_area_obj_list_tbl[];
extern s32 Stage_area_exit_tbl[];
extern u8 St08_area_light_tbl[][0x28];
extern u8 St08_area_block_look_tbl[][8];
extern s32 St08_area_block_look_index_tbl[];
extern u8 St08_phase5_block_pos[];
extern StageAreaPicture Map_area_grids[];

/* Area set-up: starts the background, lays out the area's map picture, applies the settings of areas 0
   and 4, creates the area's objects and loads its looks, then runs this stage's own per-area set-up. */
void Stage_area_enter(void) {
    s8 *area_no = &Game_area_no;
    PLAYER_WORK *player;
    s32 area;
    s32 object_list;
    s32 index;
    s32 from_list;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    Bg_init(St08_area_bg_tbl[*area_no]);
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
            Map_block_model_set(Map_cell_get((M2C_UNK *)St08_phase5_block_pos), 0x93300);
        }
        break;
    case 4:
        Player_weapon_left_no = 1;
        Player_weapon_right_no = 0;
        Player_weapon_mode = -1;
        break;
    default:
        player->weapon_mode = 0;
        goto show;
    }
    area_no = &Game_area_no;
show:
    index = *area_no;
    from_list = Area_change_pos_from_list;
    object_list = St08_area_obj_list_tbl[index];
    *(s32 *)0x1F800050 = Stage_area_exit_tbl[index];
    Obj_list_create(object_list, from_list);
    Area_look_load(St08_area_block_look_tbl[St08_area_block_look_index_tbl[*area_no]], St08_area_light_tbl[*area_no]);
    Area_map_set(0);
    St08_exit_locks_set();
}

M2C_UNK Sce_flag_off(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
void Sce_exit_lock_set(s32, s32, s32);
extern s32 Sce_area_step;
extern u8 St08_exit_lock_no_tbl[];
extern u8 St08_exit_lock_state_tbl[][8];
void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(u8 *, u8 *);

/* Per-area set-up of the scene state: empties the scene actor slots, clears story flags 0x604 and
   0x605, sets the exit locks from the list for the story phase (and unlocks exit 4 once flag 0x37 is
   set) and restarts the area routine's step. */
void St08_exit_locks_set(void) {
    Sce_actor_tbl_clear();
    Sce_flag_off(0x604);
    Sce_flag_off(0x605);
    Sce_exit_lock_set_list(St08_exit_lock_no_tbl, St08_exit_lock_state_tbl[Game_story_phase]);
    if (Sce_flag_test(0x37) != 0) {
        Sce_exit_lock_set(4, 0, 0);
    }
    Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*Stage_area_prep_tbl[])();
extern s32 *Stage_area_phase_tbl[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        Stage_area_prep_tbl[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = Stage_area_phase_tbl[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

/* Area routine: once story flag 0x225 or 0x37 is set, unlocks exit 4 and stops. The step is byte 4. */
void St08_area0_phase1_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void St08_area1_phase1_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        work->step = 0xFFU;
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
void St08_area_change_set(s8 stage, s8 area, s16 x, s16 y, u16 z) {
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

extern u8 Game_exit_item_on;
extern SCE_TBL St08_area2_actor_tbl[];
void Sce_flag_on();
/* Area routine: spawns the area's actors, then whenever no message shows goes to stage 8 area 3 or 4 or to
   stage 5 by story flags 0x604 to 0x606. Flag 0x607 follows the dash bit of the player's options. */
void St08_area2_run(SCE_AREA_WORK *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(St08_area2_actor_tbl);
        work->step++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            if (Sce_flag_test(0x604)) {
                St08_area_change_set(8, 3, 0, 0, 0);
            } else if (Sce_flag_test(0x605)) {
                St08_area_change_set(8, 4, 0, 0, 0);
            } else if (Sce_flag_test(0x606)) {
                Game_exit_item_on = 0;
                Sce_flag_on(0x200);
                St08_area_change_set(5, 0, 0x426, -1, 0x239F);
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
extern Music1008D8 St08_flag_scene_tbl[];
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine: starts the scene listed for the first set story flag in the area's table; with none set,
   starts scene 0x51 once. */
void St08_area3_run(SCE_AREA_WORK *work) {
    Music1008D8 *entry;

    for (entry = St08_flag_scene_tbl; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test(entry->flag)) {
            Sce_event_start(entry->track);
            return;
        }
    }
    if (work->step == 0) {
        Sce_event_start(0x51);
        work->step = 0xFF;
    }
}

u8 *Small_obj_alloc(void);

/* Area routine: starts the scene listed for the first set story flag in the area's table; with none set,
   makes small object kind 0x33 once. */
void St08_area4_run(SCE_AREA_WORK *work) {
    Music1008D8 *entry;
    SMALL_OBJ_WORK *obj;

    for (entry = St08_flag_scene_tbl; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test((M2C_UNK)entry->flag) != 0) {
            Sce_event_start((M2C_UNK)entry->track);
            return;
        }
    }
    if (work->step == 0) {
        obj = Small_obj_alloc();
        if (obj != NULL) {
            obj->flags = 1;
            obj->kind = 0x33;
        }
        work->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St08_area5_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St08_area5_actor_tbl);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL St08_area0_phase2_actor_tbl;
void Sce_actor_remove(s32);
void Sce_exit_lock_set(s32, s32, s32);

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase2_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase2_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St08_area1_phase2_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St08_area1_actor_tbl);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase3_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase2_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St08_area1_phase3_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St08_area1_actor_tbl);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase4_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase2_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St08_area1_phase4_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St08_area1_actor_tbl);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 2 and 3 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase5_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase2_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(2);
            Sce_actor_remove(3);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St08_area1_phase5_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St08_area1_actor_tbl);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL St08_area0_phase6_actor_tbl;

/* Area routine: spawns the area's actors (without the ones in slots 5 and 6 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase6_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase6_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

/* Area routine: spawns the area's actors (without the ones in slots 5 and 6 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase7_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase6_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

extern SCE_TBL St08_area0_phase8_actor_tbl;

/* Area routine: spawns the area's actors (without the ones in slots 5 and 6 when story flag 0x37 is set),
   then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase8_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St08_area0_phase8_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

void Map_spot_block_model_set(void);
extern SCE_TBL St08_area0_phase9_actor_tbl;

/* Area routine: swaps a map block's model, spawns the area's actors (without slots 5 and 6 when story
   flag 0x37 is set), then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase9_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Map_spot_block_model_set();
        Sce_actor_spawn_table(&St08_area0_phase9_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

extern SCE_TBL St08_area0_phase10_actor_tbl;

/* Area routine: swaps a map block's model, spawns the area's actors (without slots 5 and 6 when story
   flag 0x37 is set), then unlocks exit 4 once flag 0x225 or 0x37 is set. */
void St08_area0_phase10_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Map_spot_block_model_set();
        Sce_actor_spawn_table(&St08_area0_phase10_actor_tbl);
        if (Sce_flag_test(0x37) != 0) {
            Sce_actor_remove(5);
            Sce_actor_remove(6);
        }
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            Sce_exit_lock_set(4, 0, 0);
            work->step = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Area set-up routine: sets story flag 0x22F when 0x22E is set and 0x22F is not, then sets flag 0x1FF. */
s32 St08_area0_prep_run(SCE_AREA_WORK *work) {
    if ((work->step == 0) && (Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) == 0)) {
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
extern M2C_UNK St08_area1_flag22E_actor_place;
extern M2C_UNK St08_area1_flag55_actor_place;

/* Area set-up routine: before story phase 8 clears flag 0x22D; by flags it starts scene 0x55 or spawns
   actors. It locks exit 6 (flag 0x7E6) and sets flag 0x1FF. */
s32 St08_area1_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Game_story_phase < 8) {
            Sce_flag_off(0x22D);
        }
        if ((Sce_flag_test(0x22D) != 0) && (Sce_flag_test(0x22E) == 0)) {
            Sce_event_start(0x55);
        }
        if ((Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) != 0)) {
            Sce_actor_spawn_unslotted(&St08_area1_flag22E_actor_place);
        }
        if ((Sce_flag_test(0x55) != 0) && (Sce_flag_test(0x233) == 0)) {
            Sce_actor_spawn_unslotted(&St08_area1_flag55_actor_place);
        }
        Sce_flag_on(0x7E6);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

#include "stage_w6_scene.h"
extern W6Scene101360 St08_area5_first_actor_place[];
extern W6Scene101360 St08_area5_flag234_actor_place[];
extern W6Scene101360 St08_area5_prep_actor_tbl[];

/* Area set-up routine: once story flag 0x233 is set it spawns the area's actors; the first of them
   depends on flag 0x234, and while that is clear the deeds meter is changed too. Sets flag 0x1FF. */
s32 St08_area5_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0 && Sce_flag_test(0x233) != 0) {
        if (Sce_flag_test(0x234) == 0) {
            Sce_actor_spawn_unslotted((M2C_UNK *)St08_area5_first_actor_place);
            Sce_karma_add(0xB);
        } else {
            Sce_actor_spawn_unslotted((M2C_UNK *)St08_area5_flag234_actor_place);
        }
        Sce_actor_spawn_unslotted((M2C_UNK *)&St08_area5_prep_actor_tbl[0]);
        Sce_actor_spawn_unslotted((M2C_UNK *)&St08_area5_prep_actor_tbl[1]);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 St08_area2_prep_run(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

#include "stage_home_vec.h"

/* Changes the model of the map block that lies under one fixed position. */
void Map_spot_block_model_set(void) {
    extern HomeShortVec Map_spot_block_pos;
    void Map_block_model_set(s32, s32);
    HomeShortVec pos = Map_spot_block_pos;

    Map_block_model_set(Map_cell_get((M2C_UNK *)&pos), 0x80100000);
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
void Scene51_player_place(s16 x, s16 y, s16 z, s16 heading) {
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
u8 Scene51_rank_insert(Rank80101508 *table, u32 score)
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
void Scene51_area_change_set(s16 x, s16 y, u16 z, s16 heading) {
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
extern s32 Scene51_play_time;
extern M2C_UNK Player_pos;
u8 *Actor_alloc();

typedef struct { s32 value; } Counter80101604;
typedef struct { u16 value; } Mask80101604;

/* One frame of play in scene 0x51: ends it after 900 frames, spawns a crossing actor 8 every 300, lets
   only some pad buttons through and stops the player leaving x -200 to 200. */
void Scene51_play_run(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    OBJ_WORK *crossing;
    s32 count;
    s32 x;

    count = ++((Counter80101604 *)&Scene51_play_time)->value;
    if (count >= 0x384) {
        scene->step = 6;
        return;
    }
    if (count % 300 == 0) {
        crossing = Actor_alloc();
        if (crossing != NULL) {
            crossing->flags = 1;
            crossing->kind = 8;
            crossing->mode = 2;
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
void Scene51_objects_spawn(void) {
    OBJ_WORK *target;
    SHOT_WORK *shot;
    SMALL_OBJ_WORK *obj;
    s32 i;

    for (i = 0; i < 2; i++) {
        target = Actor_alloc();
        if (target != NULL) {
            target->flags = 1;
            target->kind = 8;
            target->variant = i;
        }
    }
    shot = Shot_alloc();
    if (shot != NULL) {
        shot->flags = 1;
        shot->kind = 0x21;
    }
    obj = Small_obj_alloc();
    if (obj != NULL) {
        obj->flags = 1;
        obj->kind = 0x1F;
        obj->variant = 1;
    }
    Scene51_player_place(0, -1, -0xE0, 0x800);
}

extern s32 Scene51_level;
extern u8 Scene51_score;
extern s32 Scene51_level_tbl[][2];
extern s32 Scene51_prize_base;
extern u8 Scene51_par_hit_count;
void Text_arg_money_set(s32);

/* Sets the money the win message pays for the level; at level 3 it grows with the square of the hits
   over the level's par. */
void Scene51_prize_set(void) {
    s32 margin;

    if (Scene51_level == 3) {
        margin = Scene51_score - Scene51_par_hit_count;
        Text_arg_money_set(Scene51_prize_base + margin * margin * 2);
    } else {
        Text_arg_money_set(Scene51_level_tbl[Scene51_level][0]);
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
M2C_UNK Scene51_run(work)
    u8 *work;
{
    extern u8 Sce_camera_work[];
    extern s16 Screen_fade_state;
    extern u8 Sound_fade_bits;
    extern s8 Camera_mode;
    extern s16 Sound_cd_volume;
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
    s32 Pl_control_take_try();
    void Pl_control_return();
    M2C_UNK Pl_pad_layout_set();
    M2C_UNK Moji_task_kill();
    M2C_UNK Text_arg_item_set();
    M2C_UNK Text_arg_time_set();
    M2C_UNK Text_arg_count_set();
    M2C_UNK Text_arg_index_set();
    Camera_801018CC *camera = (Camera_801018CC *)Sce_camera_work;

    s32 slot = 0; /* first message task: its answer is read in case 9 */

    switch (work[4]) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Sound_fade_request(0x10);
            Scene51_objects_spawn();
            D_800C1B93 = 2;
            Pl_pad_layout_set(&Player_work, 0);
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
            MojiTaskExec2(0, Scene51_level + 9);
            work[4] = 4;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000) && Sound_fade_bits == 0) {
            Sound_call2(0x163, (s16 *)&Player_pos);
            Sound_cd_volume = 0x1E;
            Cd_xa_play(0x2001000F);
            Scene51_score = 0;
            Scene_cue_time[0] = 0;
            Scene51_play_time = 0;
            Pl_control_return((u8 *)&Player_pos - 0x14);
            MojiTaskExec2(2, 0x1A);
            MojiTaskExec2(1, 0x23);
            MojiTaskExec2(3, Scene51_level + 0x2D);
            work[4] = 5;
        }
        break;
    case 5:
        Scene51_play_run(work);
        break;
    case 6:
        if (Pl_control_take_try(&Player_work) != 0) {
            Sound_call2(0x163, (s16 *)((u8 *)&Player_work + 0x14));
            Sound_fade_request(0x40);
            Moji_task_kill(2);
            Moji_task_kill(3);
            Moji_task_kill(1);
            MojiTaskExec2(0, 0x1F);
            work[4] = 7;
        }
        break;
    case 7:
        if (!(*(s32 *)Moji_flag & 0x8000000) && Sound_fade_bits == 0) {
            if (Scene51_score < D_8011320C[((Course_801018CC *)&Scene51_level)->level].needed) {
                Sound_call(0x1A, 1, 0);
                MojiTaskExec2(0, 3);
                D_80118510 = 0xFF;
            } else {
                D_80118510 = Scene51_rank_insert((Rank80101508 *)((u8 *)&Scene51_level - 0xC), Scene51_score);
                Sce_karma_add(7);
                if (Sce_flag_test(0x314) == 0) {
                    if (D_80118510 == 0) {
                        if (((Course_801018CC *)&Scene51_level)->level == 3) {
                            Text_arg_item_set(0x64);
                            MojiTaskExec2(0, 7);
                            Sce_flag_on(0x314);
                            Sound_call(0x1C, 1, 0);
                            Sound_call2(0x164, (s16 *)&Player_pos);
                        } else {
                            ((void (*)(void *))Scene51_prize_set)(work);
                            MojiTaskExec2(0, 6);
                            Sound_call(0x1C, 1, 0);
                            Sound_call2(0x164, (s16 *)&Player_pos);
                        }
                    } else {
                        if (((Course_801018CC *)&Scene51_level)->level == 3) {
                            Text_arg_item_set(0x64);
                            Sce_flag_on(0x314);
                            MojiTaskExec2(0, 5);
                            Sound_call(0x1B, 1, 0);
                        } else {
                            ((void (*)(void *))Scene51_prize_set)(work);
                            MojiTaskExec2(0, 4);
                            Sound_call(0x1B, 1, 0);
                        }
                    }
                } else {
                    if (D_80118510 == 0) {
                        ((void (*)(void *))Scene51_prize_set)(work);
                        MojiTaskExec2(0, 6);
                        Sound_call(0x1C, 1, 0);
                        Sound_call2(0x164, (s16 *)&Player_pos);
                    } else {
                        ((void (*)(void *))Scene51_prize_set)(work);
                        MojiTaskExec2(0, 4);
                        Sound_call(0x1B, 1, 0);
                    }
                }
                if (((Course_801018CC *)&Scene51_level)->level < 3) {
                    ((Course_801018CC *)&Scene51_level)->level++;
                }
            }
            work[4] = 8;
        }
        break;
    case 8:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            if (D_80118510 < 3) {
                Text_arg_index_set(D_80118510 + 9);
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
        Scene51_objects_spawn();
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
            Scene51_area_change_set(-0xBE, -0x41, 0x296, 0x800);
            work[4] = 0xE;
        }
        break;
    case 14:
        if (((Fade_801018CC *)&Area_change_state)->mode == 2) {
            Sound_fade_request(0xA0);
            D_800C1B93 = 0;
            ((Fade_801018CC *)&Area_change_state)->mode++;
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            D_800B55FB = 0;
            Camera_reset();
            Sound_cd_volume = 0x7F;
            Pl_pad_layout_set(&Player_work, D_800C1B64);
            work[0] = 0;
        }
        break;
    }
    Text_arg_time_set(Scene51_play_time);
    Text_arg_count_set(Scene51_score);
}

M2C_UNK Scene51_run();

/* Has no code of its own: only calls Scene51_run. */
void Scene51_main(void) {
    Scene51_run();
}

/* Scene 0x55: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene55_main(SCENE_WORK *scene) {
    Scene55_step_tbl[scene->step](scene);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
u8 *Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();
s32 Pl_control_take_try(void *);
extern M2C_UNK *Sce_camera_script;
extern u8 Scene55_actor_entry[];
extern u8 Scene55_camera_script[];
extern u8 Scene55_cue_tbl[];

/* Scene 0x55, step 0: spawns the scene's actor, starts the scripted camera and the cue list, then once
   the player can be taken over puts them in scripted mode with flag 0x02 of byte 0 cleared and moves
   to the first cue. */
void Scene55_cue_start(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *spawned;

    switch (scene->substep) {
    case 0:
        spawned = Sce_actor_spawn((M2C_UNK *)Scene55_actor_entry);
        spawned[6] &= 0xDF;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)Scene55_camera_script;
        scene->cue = Scene55_cue_tbl;
        scene->substep++;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0] &= 0xFD;
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->step++;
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
void Scene55_cue_run(SCENE_WORK *scene) {
    u8 next_step;

    if (scene->shot != 0xFF) {
        M2C_FIELD((void *)scene->cue, M2C_UNK (**)(), 4)();
        if (Sce_skip_check() != 0) {
            Screen_fade_start(0xA);
            scene->substep = 0;
            next_step = scene->step + 1;
            goto block_4;
        }
    } else {
        scene->substep = 0;
        next_step = scene->step + 2;
block_4:
        scene->step = next_step;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
extern s16 Screen_fade_state;

/* Scene 0x55, step 2 (reached by skipping): keeps the cue running until the screen fade is over. */
void Scene55_skip_wait(SCENE_WORK *scene) {
    if (scene->shot != 0xFF) {
        M2C_FIELD((void *)scene->cue, M2C_UNK (**)(), 4)();
    }
    if (Screen_fade_state == 0) {
        scene->step++;
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s8 Camera_mode;
/* Scene 0x55, step 3: after the fade, gives the player and the game camera back, asks for the change
   to stage 8 area 1, sets story flag 0x22E and ends the scene. */
void Scene55_end(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 sub_step;

    sub_step = scene->substep;
    switch (sub_step) {
    case 0:
        scene->substep = sub_step + 1;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Draw_scale_1();
            Pl_control_return(player);
            Camera_mode = 1;
            Camera_reset();
            scene->substep++;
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
        scene->active = 0;
        break;
    }
}

/* Does nothing. */
void Scene55_cue_0_0(EVE_WORK *work) {
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_cue_next();

/* Routine of the third cue of scene 0x55: starts a screen fade and moves to the next cue when the fade
   is over. */
void Scene55_cue_fade(SCENE_WORK *scene) {
    u8 sub_step;

    sub_step = scene->cue_step;
    switch (sub_step) {                              /* irregular */
    case 0:
        Screen_fade_start(0xA);
        scene->cue_step++;
        return;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_cue_next();
        }
        return;
    }
}

extern s16 Player_heading;
extern u8 Player_action_step;
extern u8 Scene57_skipped;
extern u16 Player_pos_y;
extern u16 Player_pos_z;

/* Scene 0x57, step 0: once the player can be taken over, makes their current position and heading the
   scene's place, clears the skip mark and goes on. */
void Scene57_setup(SCENE_WORK *scene) {
    if (Pl_control_take_try(&Player_work)) {
        Player_action = 0x10;
        Player_status_flag |= 0x10;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Player_action_step = 0;
        Scene57_skipped = 0;
        Player_place_x = *(u16 *)&Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = Player_place_x << 16;
        Player_place_y_fixed = Player_place_y << 16;
        Player_place_z_fixed = Player_place_z << 16;
        Player_place_heading = Player_heading;
        scene->substep = 0;
        scene->cue_step = 0;
        scene->x7 = 0;
        scene->step++;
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
void Scene57_talk(void *work) {
    extern Camera_80102498 Sce_camera_work;
    void Camera_return();
    void Camera_move_to();
    M2C_UNK Moji_task_kill();
    s32 Vec_heading(void *, void *);
    void Actor_free();
    Scene_80102498 *scene = work;
    Player_80102498 *player = (Player_80102498 *)&Player_work;
    Camera_80102498 *camera = &Sce_camera_work;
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
        Moji_task_kill(0);
        Scene57_skipped = 1;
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
extern u8 Player_action_step;
extern u8 Scene57_skipped;

/* Scene 0x57, step 2: if skipped, places the player and frees both actors; then stops the streamed
   sound, sets story flag 0x37 (clears 0x549), adds deeds entry 0x18, picks flag 0x2E8, releases the
   player and ends the scene. */
void Scene57_end(SCENE_WORK *scene) {
    u8 sub_step;

    sub_step = scene->substep;
    switch (sub_step) {                              /* irregular */
    case 0:
        Player_status_flag |= 0x10;
        if (Scene57_skipped != 0) {
            Player_place_x = -0x514;
            Player_place_z = 0x692;
            Player_place_x_fixed = 0xFAEC0000;
            Player_place_z_fixed = 0x06920000;
            Actor_free(*(void **)&scene->actors[0]);
            Actor_free((void *)scene->actors[1]);
        }
        Player_place_heading = 0x400;
        scene->substep = (u8) (scene->substep + 1);
        return;
    case 1:
        Cd_xa_control(0, 1, 0);
        Sce_flag_off(0x549);
        Sce_flag_on(0x37);
        Sce_karma_add(0x18);
        Sce_flag_pick_2E0(0x2E8);
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        Player_action_step += 1;
        Camera_reset();
        scene->active = 0;
        return;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene57_main(SCENE_WORK *scene) {
    Scene57_step_tbl[scene->step](scene);
}

/* Entry: runs the mode routine. */
void Npc_main(NPC_WORK *obj) {
    Npc_mode_tbl[obj->mode](obj);
}

extern u8 Npc_examine_box[];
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
    actor->table = Npc_examine_box;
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

extern ActorParams Npc_shadow_tbl[];
s32 Npc_player_near_ahead_check(NPC_WORK *, s16, s32);
void Npc_talk_try(NPC_WORK *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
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
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Npc_free(void) {
    Actor_free();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(NPC_WORK *work) {
    Npc_stand_step_tbl[work->step](work);
}

extern u8 Npc_stand_wait_tbl[][16];

s32 Npc_idle_anim_get(u8 kind);

/* Standing, step 0: plays the idle animation and picks a random wait from the row
 * that the placement byte at 0xE selects. */
void Npc_act_stand_start(StageNpc *npc) {
    u8 *waits = Npc_stand_wait_tbl[npc->param0 & 3];

    npc->action = Npc_idle_anim_get(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 Npc_gesture_anim_get(u8 kind);

/* Standing, step 1: when the wait ends, plays a gesture animation. Kind 0x49 then
 * waits 120 frames in the next step and every other kind 1. */
void Npc_act_stand_wait(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = Npc_gesture_anim_get(npc->kind);
        npc->step++;
    }
}

/* Standing, step 2: waits for the timer and the end of the animation. Kind 0x49 plays
 * animation 9 and goes to step 3; other kinds start again at step 0. */
void Npc_act_stand_gesture(NPC_WORK *actor) {
    s16 timer;
    s16 left;

    timer = actor->timer;
    if (((timer == 0) || (left = timer - 1, actor->timer = left, ((left << 0x10) == 0))) && (actor->anim_end < 0)) {
        if (actor->kind == 0x49) {
            actor->anim_no = 9;
            actor->step++;
            return;
        }
        actor->step = 0U;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void Npc_act_stand_after(NPC_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->step = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_patrol(NPC_WORK *work) {
    Npc_patrol_step_tbl[work->step](work);
}

s32 Npc_speed_get(void *, s32);

/* Patrol, step 0: the path is a straight line of (byte 0xE) * 8 frames of walking.
 * Sets the walking speed and the frames left to the far end. */
void Npc_act_patrol_start(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 Npc_patrol_choice_tbl[], Npc_patrol_time_tbl[], Npc_patrol_back_time_tbl[];
s32 Npc_walk_anim_get(u8 kind);

/* Patrol, step 1: picks at random to walk on, stand, or turn back (not when at the
 * start of the line) and how long. Options bits 4 and 5 choose the row of choices. */
void Npc_act_patrol_pick(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = Npc_patrol_time_tbl;
    u8 *choices = Npc_patrol_choice_tbl + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = Npc_walk_anim_get(actor->kind);
        actor->speed = Npc_speed_get(actor, 1);
        break;
    case 1:
        waits += 0x10;
        actor->action = Npc_idle_anim_get(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = Npc_walk_anim_get(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            waits = Npc_patrol_back_time_tbl;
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
void Npc_act_patrol_walk(NpcActor *actor) {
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
    } else if (Npc_player_near_ahead_check((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = Npc_idle_anim_get(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_patrol_wait(NPC_WORK *actor) {
    if (--actor->timer == 0) {
        actor->step = 1;
    }
}

/* Patrol, step 4: turns round on the spot, then walks the other way. The frames left
 * become the frames already walked. */
void Npc_act_patrol_turn_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = 1;
        actor->x35C = 1 - actor->x35C;
        actor->x35E = actor->x366 - actor->x35E;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Patrol, step 5: turns at the end of the line, then stands for 20 frames. */
void Npc_act_patrol_end_turn(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = Npc_idle_anim_get(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* Patrol, step 6: after the wait, plays a gesture animation for 70 frames. */
void Npc_act_patrol_end_wait(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = Npc_gesture_anim_get(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Patrol, step 7: when the 70 frames end, sets the facing to go back along the line.
 * Kind 0x49 first plays animation 9 (step 10); other kinds turn at once (step 8). */
void Npc_act_patrol_end_gesture(NPC_WORK *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = &actor->talk_flags;
    if (actor->anim_end < 0) {
        kind = actor->kind;
        if (kind != 0x49) {
            actor->anim_no = Npc_idle_anim_get(kind);
        }
    }
    timer = M2C_FIELD(state, u16 *, 8) - 1;
    M2C_FIELD(state, u16 *, 8) = timer;
    if ((timer << 0x10) == 0) {
        kind_now = actor->kind;
        if (kind_now == 0x49) {
            actor->anim_no = 9;
            actor->step = 0xAU;
        } else {
            actor->anim_no = Npc_walk_anim_get(kind_now);
            actor->step++;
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
void Npc_act_patrol_end_back(WORK *actor) {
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
void Npc_act_patrol_blocked(NPC_WORK *actor) {
    u16 time_left;

    time_left = (u16)actor->timer - 1;
    actor->timer = time_left;
    if ((time_left << 0x10) == 0) {
        if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
            if (actor->u.path.left >= (actor->u.path.length - 5)) {
                actor->timer = 0x3CU;
                return;
            }
            actor->anim_no = Npc_walk_anim_get(actor->kind);
            actor->step = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) (((u16)actor->heading + 0x800) & 0xFFF);
            return;
        }
        actor->step = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void Npc_act_patrol_end_anim(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = Npc_walk_anim_get(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_circuit(NPC_WORK *work) {
    Npc_circuit_step_tbl[work->step](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void Npc_act_circuit_start(NPC_WORK *actor) {
    actor->u.path.back = 0;
    actor->u.path.left = 0;
    actor->u.path.reversed = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->u.path.length = actor->xE * 8;
    actor->u.path.side_left = actor->u.path.length;
    actor->step++;
}

extern u8 Npc_circuit_choice_tbl[], Npc_circuit_time_tbl[];

/* Circuit, step 1: picks at random to go on (straight or round the bend), stand, or
 * turn back the other way, and how long. Options bit 3 makes it run. */
void Npc_act_circuit_pick(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = Npc_circuit_time_tbl;

    switch (Npc_circuit_choice_tbl[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = Npc_speed_get(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = Npc_speed_get(actor, 1);
            actor->action = Npc_walk_anim_get(actor->kind);
        }
        waits = Npc_circuit_time_tbl;
        break;
    case 1:
        actor->action = Npc_idle_anim_get(actor->kind);
        waits += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = Npc_walk_anim_get(actor->kind);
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
void Npc_act_circuit_side(NpcActor *actor) {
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
    } else if ((u8)Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void Npc_act_circuit_bend(NPC_WORK *actor) {
    u8 *state = &actor->talk_flags;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x64), actor->heading, (s8)actor->xF);
    if ((actor->u.path.reversed == 0 && turn < 0) || (actor->u.path.reversed != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(state, s16 *, 0x14) = 1 - M2C_FIELD(state, u16 *, 0x14);
        M2C_FIELD(state, s16 *, 0x18) = M2C_FIELD(state, u16 *, 0x1E);
        M2C_FIELD(state, s16 *, 0x16) = 1 - M2C_FIELD(state, u16 *, 0x16);
        actor->step = 1;
    } else if (--M2C_FIELD(state, s16 *, 8) != 0) {
        if ((u8)Npc_player_near_ahead_check((void *)actor, 0x40, 0x64)) {
            actor->anim_no = Npc_idle_anim_get(actor->kind);
            M2C_FIELD(state, s16 *, 8) = 0x3C;
            actor->step = 6;
            return;
        }
    } else {
        actor->step = 1;
    }
    actor->heading = ((u16)actor->heading + turn) & 0xFFF;
    Obj_move_by_heading((void *)actor, actor->speed_x, 0, 0);
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_circuit_wait(NPC_WORK *actor) {
    if (--actor->timer == 0) {
        actor->step = 1;
    }
}

/* Circuit, step 5: turns round on the spot to go round the course the other way, at the
 * rate in the word at 0x350. */
void Npc_act_circuit_turn_back(WORK *actor) {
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
void Npc_act_circuit_blocked(NPC_WORK *actor) {
    u16 time_left;

    time_left = (u16)actor->timer - 1;
    actor->timer = time_left;
    if ((time_left << 0x10) == 0) {
        if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
            actor->anim_no = Npc_walk_anim_get(actor->kind);
            actor->timer = 0x64U;
            actor->step = 5;
            actor->u.path.turn_target = (s16) (((u16)actor->heading + 0x800) & 0xFFF);
            return;
        }
        actor->step = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine of the current step (byte 0xA) from this action's table. */
void Npc_act_wander(NPC_WORK *work) {
    Npc_wander_step_tbl[work->step](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void Npc_act_wander_start(StageNpc *npc) {
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 Npc_wander_choice_tbl[], Npc_wander_2A_choice_tbl[], Npc_wander_run_tbl[], Npc_wander_2A_run_tbl[], Npc_wander_time_tbl[];

/* Wander, step 1: picks at random to walk or run, stand, or turn to a random angle, and
 * how long. Kind 0x2A can also run in a circle, when it is near its home point. */
void Npc_act_wander_pick(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *waits;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = Npc_wander_2A_choice_tbl;
        runChances = Npc_wander_2A_run_tbl;
        waits = Npc_wander_time_tbl;
    } else {
        choices = Npc_wander_choice_tbl;
        runChances = Npc_wander_run_tbl;
        waits = Npc_wander_time_tbl;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = Npc_speed_get(actor, 2);
        } else {
            actor->action = Npc_walk_anim_get(actor->kind);
            actor->speed = Npc_speed_get(actor, 1);
        }
        break;
    case 1:
        actor->action = Npc_idle_anim_get(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = Npc_speed_get(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = Npc_walk_anim_get(actor->kind);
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
void Npc_act_wander_walk(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
void Npc_act_wander_wait(NPC_WORK *actor) {
    if (--actor->timer == 0) {
        actor->step = 1;
    }
}

/* Townsperson wander step 4: walks in a tight circle until the time is up (then step 1). With the player
   just ahead it saves the step and animation, stops and goes to step 6. */
void Npc_act_wander_circle(NPC_WORK *actor) {
    u16 timer;
    u8 step;

    if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
        step = actor->step;
        actor->step = 6U;
        actor->u.wander.saved_step = (s16) step;
        actor->u.wander.saved_anim = (s16) actor->anim_no;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        return;
    }
    timer = (u16)actor->timer - 1;
    actor->timer = timer;
    if ((timer << 0x10) == 0) {
        actor->step = 1U;
    }
    Obj_move_by_heading(actor, actor->speed_x, 0, 0);
    actor->heading = (u16) (((u16)actor->heading + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void Npc_act_wander_turn(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = actor->x366;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void Npc_act_wander_half_turn(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = Npc_walk_anim_get(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk(NPC_WORK *actor) {
    Npc_talk_step_tbl[actor->talk_step](actor);
}

s32 Talk_start(void *, s32, s32, s32);

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void Npc_act_talk_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void Npc_act_talk_listen(NPC_WORK *actor) {
    u8 *state = &actor->talk_flags;
    u8 *player = (u8 *)&Player_work;

    if (!(actor->xD & 0x40)) {
        ((struct { s16 v; } *)(&actor->heading))->v = ((u16)actor->heading + Vec_turn_step(&actor->x, player + 0x14, actor->heading, actor->talk_turn_rate)) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor->anim_no = Npc_gesture_anim_get(actor->kind);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void Npc_act_talk_gesture(NPC_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->talk_turn_rate)) & 0xFFF);
    if (actor->anim_end < 0) {
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        actor->talk_step--;
    }
    if (*Talk_work == 0) {
        actor->talk_step = 3U;
        actor->talk_flags = (u16) (actor->talk_flags & 0xFFFB);
        actor->anim_no = Npc_idle_anim_get(actor->kind);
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
u8 Npc_talk_return_skip_check(NpcActor *arg) {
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

u8 Npc_talk_return_skip_check(NpcActor *actor);

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void Npc_act_talk_return(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || Npc_talk_return_skip_check(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk2(NPC_WORK *actor) {
    Npc_talk2_step_tbl[actor->talk_step](actor);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void Npc_act_talk2_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void Npc_act_talk2_listen(NPC_WORK *actor) {
    u8 *state = &actor->talk_flags;
    u8 *player = (u8 *)&Player_work;

    if (!(actor->xD & 0x40)) {
        ((struct { s16 v; } *)(&actor->heading))->v = ((u16)actor->heading + Vec_turn_step(&actor->x, player + 0x14, actor->heading, actor->talk_turn_rate)) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor->anim_no = Npc_gesture_anim_get(actor->kind);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
    }
}

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void Npc_act_talk2_return(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || Npc_talk_return_skip_check(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_side(NPC_WORK *actor) {
    Npc_talk_side_step_tbl[actor->talk_step](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = Npc_idle_anim_get(actor->kind);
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
    Talk_start(&actor->pos, 0, 0, voice);
}

extern s8 Talk_work[];

/* Talk from the side, step 4: when the message has ended, plays animation 5 or 6, to
 * match the side chosen at the start. */
void Npc_act_talk_side_end(StageNpc *npc) {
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
void Npc_act_talk_side_return(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = Npc_idle_anim_get(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_save(NPC_WORK *actor) {
    Npc_talk_save_step_tbl[actor->talk_step](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(void *, void *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Talk with a camera shot, first step: puts the player in action 0x10, aims the camera at
 * the speaker and works out the turn rate toward the player. */
void Npc_act_talk_save_start(NpcActor *actor) {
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
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

/* Talk with a camera shot, step 1: faces the player and starts the message once the
 * camera has stopped moving. */
void Npc_act_talk_save_open(NPC_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        Talk_start(&work->x, 0xD, 0, work->xC);
        work->talk_step++;
    }
    work->heading = (work->heading + Vec_turn_step(&work->x, &player->x14, work->heading, work->talk_turn_rate)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Talk with the camera on the speaker, while the message shows: keeps turning
   to the player. When the message closes it ends the camera shot and skips to
   the turn back. If the game goes to its save routine (6) it moves on one
   step to wait for the return. */
void Npc_act_talk_save_listen(NPC_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->talk_turn_rate)) & 0xFFF);
    if (*Talk_work == 0) {
        actor->talk_flags = (u16) (actor->talk_flags & 0xFFFB);
        actor->talk_step += 2;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        actor->talk_step++;
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void Npc_act_talk_save_after(void *actor_ptr) {
    NPC_WORK *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor->talk_step--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void Npc_act_talk_save_return(NPC_WORK *actor) {
    PL_WORK2 *player = &Player_work;
    s16 turn = Angle_turn_step(actor->talk_saved_heading, actor->heading, actor->talk_turn_rate);

    if ((turn == 0) || (actor->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            player->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            actor->anim_no = actor->talk_saved_anim;
            actor->talk_flags |= 2;
            actor->act = actor->xD & 7;
        }
    }
    actor->heading = (actor->heading + turn) & 0xFFF;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_anim8(NPC_WORK *actor) {
    Npc_talk_anim8_step_tbl[actor->talk_step](actor);
}

/* Talk with animation 8, first step: starts the animation and the message and keeps the
 * facing and animation to return to. */
void Npc_act_talk_anim8_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk with animation 8, step 1: faces the player until the message ends, then plays
 * animation 9. */
void Npc_act_talk_anim8_listen(NPC_WORK *actor) {
    actor->heading = (actor->heading + Vec_turn_step(&actor->x, &Player_work.x14, actor->heading, actor->talk_turn_rate)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->anim_no = 9;
        actor->talk_flags &= ~4;
        actor->talk_step++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void Npc_act_talk_anim8_return(NPC_WORK *actor) {
    s16 turn;

    turn = Angle_turn_step(actor->talk_saved_heading, actor->heading, actor->talk_turn_rate);
    if ((actor->anim_end < 0) && ((turn << 0x10) == 0)) {
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        actor->anim_no = (u8) actor->talk_saved_anim;
        actor->talk_flags = (u16) (actor->talk_flags | 2);
        actor->act = (s8) (actor->xD & 7);
    }
    actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void Npc_talk_try(NPC_WORK *actor) {
    NPC_WORK *work = (u8 *)actor;
    u8 *examined = (u8 *)Player_examine_obj;
    u8 *talk_state = &work->talk_flags;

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
s32 Npc_gesture_anim_get(u8 kind) {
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
s32 Npc_idle_anim_get(u8 kind) {
    return kind == 0x11;
}

/* Returns the number of the walk animation: 0 for kinds 0x39, 0x4C and 0x4D and 1 for others. */
s32 Npc_walk_anim_get(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 Npc_walk_speed_tbl[];
/* Returns a speed for the actor's kind: mode 1 is the walking speed from a table, any
 * other mode a faster (running) speed. */
s32 Npc_speed_get(void *obj, s32 mode) {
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
    return Npc_walk_speed_tbl[actor->kind];
}

/* Tells whether the player is within `range` in x and in z of the point `ahead` in front
 * of the actor. Both are in whole position units; ahead 0 is the actor's own position. */
s32 Npc_player_near_ahead_check(NPC_WORK *actor, s16 ahead, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, actor->heading, ahead << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + ((u16)actor->x + ox - Player_work.x14);
    dz = range + ((u16)actor->z + oz - Player_work.x18);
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
void Actor08_target_init(OBJ_WORK *actor) {
    Extra801055A4 *extra = (Extra801055A4 *)((u8 *)actor + 0x348);
    SMALL_OBJ_WORK *obj;

    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    actor->z = 0x328;
    actor->x = (actor->variant ^ 1) << 8;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->xF = 0;
    extra->x = 0;
    actor->heading = 0x400;
    extra->y = 0x400;
    extra->z = 0;
    if (actor->variant == 0) {
        *(s32 *)&actor->scale_x = 0x05000500;
        *(s32 *)&actor->scale_z = 0x500;
        actor->y = -0x64;
    } else {
        *(s32 *)&actor->scale_x = 0x03000300;
        *(s32 *)&actor->scale_z = 0x300;
        actor->y = -0x96;
    }
    *(Vec801055A4 *)&actor->prev_x = *(Vec801055A4 *)&actor->x;
    actor->color = 0x4210;
    actor->x_fixed = actor->prev_x_fixed = actor->x << 16;
    actor->z_fixed = actor->prev_z_fixed = actor->z << 16;
    actor->y_fixed = actor->prev_y_fixed = actor->y << 16;
    Obj_anim_set(actor, 0, 0);
    obj = Small_obj_alloc();
    if (obj != 0) {
        obj->flags = 1;
        obj->kind = 0x1F;
        M2C_FIELD(obj, u8 **, 0x44) = actor;
    }
    extra->count = 0;
    actor->act++;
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
void Actor08_target_run(void *arg) {
    extern u8 Scene_step;
    extern u8 Scene51_bonus;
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
                u8 *count = &Scene51_score;
                s32 next = *count + 1;

                *count = Scene51_bonus + next;
            } else {
                u8 *count = &Scene51_score;

                if (*count < 2) {
                    *count = 0;
                } else {
                    s32 next = *count - 1;

                    *count = next - Scene51_bonus;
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
void Actor08_mode0(OBJ_WORK *obj) {
    Actor08_mode0_act_tbl[obj->act](obj);
}

/* Adds the bonus ball's hit sphere and clears the hit bits read since the last frame. */
void Actor08_bonus_ball_hit_add(OBJ_WORK *actor, OBJ_WORK *work) {
    ActorVector pos;

    pos = *(ActorVector *)&actor->x;
    pos.y -= 0x1E;
    Hit_sphere_add(&pos, 0x1E, 0, 0x8000, actor->id, &work->mode, 0x0C800000, 0x800000, 0x80);
    *(s32 *)&work->mode = 0;
}

#include "stage_vec_105c2c.h"
void Obj_anim_set();

/* Actor 8 mode 1 action 0: sets up the bonus ball, which comes in place of every fifth ball. */
void Actor08_bonus_ball_init(OBJ_WORK *actor) {
    actor->x = 0x1F4;
    actor->y = -1;
    actor->z = -0xA0;
    *(s32 *)&actor->pitch = 0;
    actor->heading = 0x400;
    actor->variant = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 2;
    actor->x_fixed = actor->prev_x_fixed = actor->x << 16;
    actor->z_fixed = actor->prev_z_fixed = actor->z << 16;
    actor->y_fixed = actor->prev_y_fixed = actor->y << 16;
    *(SVec105C2C *)&actor->prev_x = *(SVec105C2C *)&actor->x;
    *(SVec105C2C *)&actor->prev_pitch = *(SVec105C2C *)&actor->pitch;
    *(s32 *)&actor->scale_z = 0x200;
    *(s32 *)&actor->scale_x = 0x2000200;
    actor->color = 0x4210;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    actor->act++;
}

#include "stage_w5_copy_80105d54.h"
u8 *Shot_alloc();
s32 rcos(s32);
s32 rsin(s32);
extern u8 Scene51_bonus;
void Actor08_bonus_ball_hit_add(OBJ_WORK *, OBJ_WORK *);
extern s32 Scene_cue_time[];

/* The bonus ball rolls along x to 0 and waits. When hit bit 0x20000000 comes (the kick) it flies off on the
   line between it and the player, the bonus byte is set to 1 (each hit then counts one more) and a shot
   0x21, the next ordinary ball, is made. */
void Actor08_bonus_ball_wait(OBJ_WORK *actor) {
    u8 *work;
    SHOT_WORK *shot;
    s32 angle;

    work = (u8 *)actor + 0x348;
    *(Pair_80105D54 *)&actor->prev_x = *(Pair_80105D54 *)&actor->x;
    *(Rect_80105D54 *)&actor->prev_x_fixed = *(Rect_80105D54 *)&actor->x_fixed;
    *(Pair_80105D54 *)&actor->prev_pitch = *(Pair_80105D54 *)&actor->pitch;
    if (M2C_FIELD(actor, s32 *, 0x350) & 0x20000000) {
        Sound_call2(0x160, (s16 *)(&actor->x));
        Scene_cue_time[0]++;
        shot = Shot_alloc();
        if (shot != NULL) {
            shot->flags = 1;
            shot->kind = 0x21;
        }
        angle = Vec_heading((s16 *)(&actor->x), &Player_pos);
        Scene51_bonus = 1;
        actor->speed_x = (u32)(rsin(angle) * 0x19) >> 11;
        actor->speed_y = -0x10;
        actor->speed_z = (u32)(rcos(angle) * 0xF) >> 9;
        actor->act++;
    } else if (actor->x > 0) {
        actor->x -= 0x14;
    } else {
        actor->x = 0;
    }
    ((Actor_80105D54 *)actor)->fx = ((Actor_80105D54 *)actor)->x << 16;
    ((Actor_80105D54 *)actor)->fz = ((Actor_80105D54 *)actor)->z << 16;
    ((Actor_80105D54 *)actor)->fy = ((Actor_80105D54 *)actor)->y << 16;
    Actor08_bonus_ball_hit_add(actor, work);
    Obj_anim_step((UpdateActor *)actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
}

#include "stage_w6_move.h"
void Obj_anim_step_pose(u8 *);
void Obj_model_build_yaw(u8 *);
void Obj_pose_unpack(u8 *);

/* The bonus ball in flight. At z 0x400 or on hit bit 0x04000000 (guess: a target was hit) it gets a new speed
   that sends it sideways and up. */
void Actor08_bonus_ball_fly(OBJ_WORK *actor) {
    u8 *work = (u8 *)actor + 0x348;
    s16 *pos = (s16 *)(&actor->x);

    *(W6SVec *)&actor->prev_x = *(W6SVec *)&actor->x;
    *(W6LVec *)&actor->prev_x_fixed = *(W6LVec *)&actor->x_fixed;
    *(W6SVec *)&actor->prev_pitch = *(W6SVec *)&actor->pitch;
    pos[0] += (u16)actor->speed_x;
    pos[1] += (u16)actor->speed_y;
    pos[2] += (u16)actor->speed_z;
    actor->x_fixed = pos[0] << 16;
    actor->y_fixed = pos[1] << 16;
    actor->z_fixed = pos[2] << 16;
    if (actor->z >= 0x400 || (M2C_FIELD(actor, s32 *, 0x350) & 0x04000000)) {
        if (M2C_FIELD(actor, s32 *, 0x350) & 0x04000000) {
            Sound_call2(0x162, pos);
        } else {
            Sound_call2(0x161, pos);
        }
        if (actor->speed_x < 0) {
            actor->speed_x = -0x50;
        } else {
            actor->speed_x = 0x50;
        }
        actor->speed_z = 0;
        actor->speed_y = -0x3C;
        actor->act++;
    } else {
        Actor08_bonus_ball_hit_add(actor, work);
    }
    actor->roll += 0x400;
    Obj_anim_step_pose(actor);
    Obj_pose_unpack(actor);
    *(u16 *)0x1F80012C = (u16)actor->roll;
    Obj_model_build_yaw(actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
}

void Actor_free(void *actor);

#define actor ((UpdateActor *)arg0)
/* The bonus ball after bouncing off: flies on, spinning, and is freed once above y -600 (up is negative). */
void Actor08_bonus_ball_leave(OBJ_WORK *arg0)
{

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->pos.x += actor->forward;
    actor->pos.y += actor->rise;
    actor->pos.z += arg0->speed_z;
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
void Actor08_mode1(OBJ_WORK *obj) {
    Actor08_mode1_act_tbl[obj->act](obj);
}

#include "stage_vec_80106254.h"
/* Actor 8 mode 2 action 0: sets up a crossing target at a random side, moving toward the other. */
void Actor08_crossing_init(OBJ_WORK *actor) {
    u8 *work;
    SMALL_OBJ_WORK *obj;

    actor->flags |= 2;
    actor->variant = 0;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    work = (u8 *)actor + 0x348;
    if (rand() & 1) {
        actor->x = 0x2BC;
        actor->speed_x = -0x1E;
        actor->heading = 0x400;
    } else {
        actor->x = -0x2BC;
        actor->speed_x = 0x1E;
        actor->heading = 0xC00;
    }
    actor->y = -1;
    actor->z = 0x258;
    actor->x_fixed = actor->prev_x_fixed = actor->x << 16;
    actor->z_fixed = actor->prev_z_fixed = actor->z << 16;
    actor->y_fixed = actor->prev_y_fixed = actor->y << 16;
    *(s16 *)(work + 0) = 0;
    *(s16 *)(work + 2) = (u16)actor->heading;
    *(s16 *)(work + 4) = 0;
    *(s32 *)&actor->scale_z = 0x500;
    *(s32 *)&actor->scale_x = 0x5000500;
    actor->y = -0x64;
    actor->x_fixed = actor->prev_x_fixed = actor->x << 16;
    actor->z_fixed = actor->prev_z_fixed = actor->z << 16;
    actor->y_fixed = actor->prev_y_fixed = actor->y << 16;
    *(StageVec80106254 *)&actor->prev_x = *(StageVec80106254 *)&actor->x;
    *(StageVec80106254 *)&actor->prev_pitch = *(StageVec80106254 *)&actor->pitch;
    actor->color = 0x4210;
    Obj_anim_set(actor, 0, 0);
    obj = Small_obj_alloc();
    if (obj != NULL) {
        obj->flags = 1;
        obj->kind = 0x1F;
        M2C_FIELD(obj, u8 **, 0x44) = actor;
        obj->variant = 0;
    }
    *(s32 *)(work + 8) = 0;
    actor->act++;
}

#include "stage_bolt_80106428.h"

extern u8 Scene_step;

/* The crossing target: in scene step 5 it flashes and moves along x until it is off the far side. A hit
   adds 2 plus the bonus byte to the score and shakes it. */
void Actor08_crossing_run(UpdateActor *actor) {
    Body_80106428 *body;
    ActorVector pos;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    body = &((Actor_80106428 *)actor)->body;
    if (Scene_step == 5) {
        if (Scene51_play_time & 4) {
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
            u8 *count = &Scene51_score;

            s32 next = *count + 2;

            *count = Scene51_bonus + next;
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
void Actor08_mode2(OBJ_WORK *obj) {
    Actor08_mode2_act_tbl[obj->act](obj);
}

extern u8 Scene_step;
extern s32 (*Actor08_mode_tbl[])();

/* Entry of actor 8: runs the mode, and frees the actor in scene step 0xB. */
void Actor08_main(OBJ_WORK *actor) {
    if (Scene_step == 0xB) {
        Actor_free(actor);
        return;
    }
    Actor08_mode_tbl[actor->mode]();
}

extern void (*Actor10_variant_tbl[])(UpdateActor *);

/* Actor kind 0x10, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor10_variant_tbl[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 Actor10_body_box[];
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void Actor10_setup(UpdateActor *actor) {
    s16 floorY;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = Actor10_body_box;
    floorY = Obj_ground_height_get(&actor->flags);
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

void Actor10_setup(UpdateActor *);
void Actor10_parts12_show_set(ACTOR10_WORK *, s32);
void Actor10_part3_show_set(ACTOR10_WORK *, s32);
u8 Actor10_flyer_move(FlyingActor *actor, u32 *height);
void Actor10_flyer_spin_pick(ACTOR10_WORK *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void Actor10_flyer_wall_turn(UpdateActor *, u32);

/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         Actor10_flyer_wall_turn);
}

s32 Actor10_talk_try(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void Actor10_talker_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor10_setup, Actor10_talk_try, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void Actor10_flyer_spin_pick(ACTOR10_WORK *actor, u32 contactBits) {
    ACTOR10_WORK *bytes = (u8 *)actor;
    s32 contact = contactBits;
    ACTOR10_STATE *state = &bytes->state;
    s32 rate = (u16)bytes->state.spin_y;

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
    state->spin_x = 0;
    state->spin_y = rate;
    state->spin_z = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Picks the mode by the distance to the player: under 400 mode 4; under 600 mode 3 (animation 2, parts 1
 * and 2 hidden); farther, back to mode 1 if in neither 1 nor 2. */
void Actor10_flyer_player_watch(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            Actor10_parts12_show_set(actor, 0);
            Actor10_part3_show_set(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        Actor10_parts12_show_set(actor, 0);
        Actor10_part3_show_set(actor, 1);
    }
}

/* Shows (flag nonzero) or hides model part 3: writes its shown byte at 0x107. */
void Actor10_part3_show_set(ACTOR10_WORK *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        actor->part3_hidden = 0;
        return;
    }
    hidden = -1;
    actor->part3_hidden = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void Actor10_parts12_show_set(ACTOR10_WORK *actor, s32 shown) {
    if (shown & 0xFF) {
        actor->part1_hidden = 0;
        actor->part2_hidden = 0;
    } else {
        actor->part1_hidden = -1;
        actor->part2_hidden = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Actor10_talk_look_pos;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor10_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Actor10_talk_look_pos.x = actor->head.x;
        Actor10_talk_look_pos.y = actor->head.y - 0x20;
        Actor10_talk_look_pos.z = actor->head.z;
        Camera_shot_start(&Actor10_talk_look_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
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

extern void *Obj_map_hit_check(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void Actor10_flyer_wall_turn(UpdateActor * actor, u32 contact) {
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
s32 Map_outside_check(s16 *position);
s32 Obj_map_collide(FlyingActor *actor);

/* One frame of motion: moves by the forward and vertical speeds. Outside the map grid the actor is freed
 * and 1 is returned; else the map test runs, its contact bits go to the argument and 0 is returned. */
u8 Actor10_flyer_move(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (Map_outside_check(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *contact = Obj_map_collide(actor);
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
extern void (*Actor10_r1_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Actor10_r1_main(OBJ_WORK *actor) {
    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Actor10_r1_mode_tbl[actor->mode](actor);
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
void Actor10_r1_init(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))Actor10_setup)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))Actor10_parts12_show_set)(actor, 1);
    ((void (*)(void *, s32))Actor10_part3_show_set)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Climbs away: the upward speed grows by 0x10 each frame, and the actor is freed once it is more than
 * 2000 above the floor. The comparison is unsigned, so a y of 0 or more may also pass it. */
void Actor10_r1_play(FlyingActor *actor) {
    u32 height = (s16)Obj_ground_height_get((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!Actor10_flyer_move(actor, &height)) {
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

M2C_UNK Actor13_r2_setup(ACTOR13_R2_WORK *);

/* Sets the actor up, waits for the screen fade to end, shows message 3 and walks forward. The walk
   starts on the frame the wait begins and nothing here stops it. */
void Actor13_r2_mode0(OBJ_WORK *actor) {
    u8 action;

    action = actor->act;
    switch (action) {                              /* irregular */
    case 0:
        Actor13_r2_setup(actor);
        actor->act++;
        return;
    case 1:
        if (Screen_fade_state == 0) {
            MojiTaskExec2(0, 3);
            actor->act++;
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(actor, 0x90, 0, 0);
        return;
    }
}

/* Sets up the actor: model, size, the height of the floor under it and animation 2. */
M2C_UNK Actor13_r2_setup(ACTOR13_R2_WORK *arg) {
    ACTOR13_R2_WORK *actor = arg;
    s16 y;

    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_rate = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    y = Obj_ground_height_get(actor);
    actor->y = y;
    actor->y_fixed = y << 16;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    Obj_anim_set(actor, 2, 0);
    actor->step = 0;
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
    extern u8 Sce_camera_work[];
    void Pl_control_return();
    void Actor1B_r1_setup();
    Actor_801077AC *actor = arg;
    Camera_801077AC *camera = (Camera_801077AC *)Sce_camera_work;
    Player_801077AC *player = (Player_801077AC *)&Player_work;
    u16 turn, playerTurn;

    switch (actor->step) {
    case 0:
        Actor1B_r1_setup((void *)actor);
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
        if (Pl_control_take_try(player) != 0) {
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
            Pl_control_return((void *)player);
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
void Actor1B_r1_setup(OBJ_WORK *actor) {
    s16 floor;

    actor->pitch = 0;
    actor->roll = 0;
    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    floor = Obj_ground_height_get(actor);
    actor->y = floor;
    actor->y_fixed = (s32) (floor << 0x10);
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    Obj_anim_set(actor, 0, 0);
    actor->step = 0;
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
void Actor4E_init(ACTOR4E_WORK *actor) {
    s32 startY;

    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    actor->turn_limit = 0x80;
    actor->flags |= 2;
    actor->turn_rate = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x01800180;
    *(s32 *)&actor->scale_z = 0x180;
    actor->color = 0x4210;
    actor->body_box = 0;
    startY = Obj_ground_height_get(actor) - 0x64;
    actor->y = startY;
    actor->y_fixed = startY << 16;
    *(VecSt03 *)&actor->state.home_x = *(VecSt03 *)&actor->x;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->speed_x = 0x10;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->action_timer = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->first_frame_done = 0;
}

void Actor4E_hover_move(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    Actor4E_hover_move(actor);
}

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_return(ACTOR4E_WORK *work) {
    u8 *pos = &work->x;
    u8 *home = &work->state.home_x;

    work->home_dist = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work->act) {
    case 0:
        if (work->home_dist < work->roam_range || work->roam_range == 0) {
            goto arrive;
        }
        work->act++;
        break;
    case 1:
        work->heading = ((u16)work->heading + Vec_turn_step(pos, home, work->heading, work->turn_limit)) & 0xFFF;
        if (work->home_dist < 2) {
arrive:
            Actor4E_wander_set((void *)work);
            work->mode = 1;
            work->act = 0;
        }
        break;
    }
    Actor4E_hover_move((void *)work);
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
void Actor4E_hover_move(SpinningActor *obj) {
    extern u16 Actor4E_bob_tbl[];
#define actor ((Actor_8010E820 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))Map_outside_check)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    bob = Actor4E_bob_tbl[*(u16 *)0x1F800002 & 7];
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
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

extern u8 Actor_pool[];

/* Returns the first live actor of kind 0x50. With none it returns the address past the last record. */
u8 *Actor50_find(void) {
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
extern BlinkStep80108180 Actor4A_r1_anim_tbl[];
extern u8 Actor4A_r1_examine_box[];

/* Sets up the actor and starts the first entry of its table of animations and times. */
void Actor4A_r1_init(UpdateActor *actor) {
    ACTOR4A_R1_WORK *bytes = (u8 *)actor;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    M2C_FIELD(bytes, s32 *, 0x64) = 0;
    bytes->prev_pitch = 0;
    actor->rot.x = 0;
    *(s32 *)&bytes->roll = 0;
    *(s32 *)&bytes->prev_roll = 0;
    *(s32 *)&bytes->speed_x = 0;
    *(s32 *)&bytes->speed_z = 0;
    M2C_FIELD(bytes, s32 *, 0x64) = 0;
    M2C_FIELD(bytes, s32 *, 0x70) = 0;
    *(s32 *)&bytes->airborne = 0;
    *(s32 *)&bytes->scale_x = 0x02000200;
    *(s32 *)&bytes->scale_z = 0x42100200;
    actor->prevRot = actor->rot;
    actor->prevPos = actor->pos;
    bytes->anim_index = 0;
    actor->fixed.x = actor->prevFixed.x = actor->pos.x << 16;
    actor->fixed.z = actor->prevFixed.z = actor->pos.z << 16;
    actor->fixed.y = actor->prevFixed.y = actor->pos.y << 16;
    bytes->table_anim = Actor4A_r1_anim_tbl[0].frame;
    bytes->anim_timer = Actor4A_r1_anim_tbl[bytes->anim_index].time;
    Obj_anim_set(actor, bytes->table_anim, 0);
    bytes->body_box = 0;
    bytes->examine_box = Actor4A_r1_examine_box;
    M2C_FIELD(bytes, s32 *, 0x348) = 0;
    actor->routine++;
}

extern u8 *Scene_actors;
extern u8 *Scene_actor_slot1;

/* Plays through the animation table. When the player examines the actor: a message with flag 0x36,
   else scene 0x57 with flag 0x549, else the talk action. */
void Actor4A_r1_act_wait(ACTOR4A_R1_WORK *work) {
    if (*(u8 **)&Player_examine_obj == work) {
        if (Sce_flag_test(0x36) != 0) {
            Talk_start(&work->x, 0, 0, 0x1A);
        } else if (Sce_flag_test(0x549) != 0) {
            Sce_event_start(0x57);
            Scene_actors = work;
            Scene_actor_slot1 = Actor50_find();
            work->act = 2;
        } else {
            Player_status_flag |= 0x40;
            work->act++;
        }
    } else {
        if (work->anim_timer == 0) {
            work->anim_index++;
            if (Actor4A_r1_anim_tbl[work->anim_index].frame == 0xFF) {
                work->anim_index = 0;
            }
            work->table_anim = Actor4A_r1_anim_tbl[work->anim_index].frame;
            work->anim_timer = Actor4A_r1_anim_tbl[work->anim_index].time;
            Obj_anim_set(work, work->table_anim, 0);
        } else {
            work->anim_timer--;
            Obj_anim_step((UpdateActor *)work);
        }
        Obj_solid_add((UpdateActor *)work, 1, -1, 0);
    }
}

/* Talk: aims a camera shot beside the actor of kind 0x50, hides the player and this actor, shows message
   0x14, then puts them back and returns to action 0. */
void Actor4A_r1_act_talk(ACTOR4A_R1_WORK *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 shotPos[3];
    s32 mask;

    switch (actor->step) {
    case 0: {
        u8 *other = Actor50_find();

        shotPos[0] = *(s16 *)(other + 0x14) + 0x20;
        shotPos[1] = *(s16 *)(other + 0x16) - 0x79;
        shotPos[2] = *(s16 *)(other + 0x18) + 0x18;
        Camera_shot_start((ActorFixed *)shotPos, 0x107, *(s16 *)(other + 0x56) - 0x800, 0x12);
        mask = ~2;
        player[0] &= mask;
        actor->flags &= mask;
        actor->step++;
        break;
    }
    case 1:
        if (Camera_in_move() == 0) {
            Talk_start(&actor->x, 1, 0, 0x14);
            actor->step++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            player[0] |= 2;
            actor->flags |= 2;
            actor->step++;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_status_flag &= 0xBF;
            actor->anim_index = 0;
            actor->table_anim = Actor4A_r1_anim_tbl[0].frame;
            actor->anim_timer = Actor4A_r1_anim_tbl[actor->anim_index].time;
            Obj_anim_set(actor, actor->table_anim, 0);
            actor->step = 0;
            actor->act--;
        }
        break;
    }
}

/* Action driven by scene 0x57, which writes these fields: moves at the speed at 0x44 on the floor,
   and changes to the animation in byte 0xD when byte 0xE is set. */
void Actor4A_r1_act_scripted(ACTOR4A_R1_WORK *actor) {
    s16 speed;
    s16 floor;

    speed = actor->speed_x;
    if (speed != 0) {
        Obj_move_by_heading(actor, speed, 0, 0);
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = (s32) (floor << 0x10);
    }
    if (actor->anim_request == 0) {
        Obj_anim_step((UpdateActor *) actor);
        return;
    }
    Obj_anim_set(actor, (s32) actor->next_anim, 0);
    actor->anim_request = 0;
}

/* Runs the routine for the action byte. */
void Actor4A_r1_play(OBJ_WORK *obj) {
    Actor4A_r1_act_tbl[obj->act](obj);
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
        Obj_solid_add((void *)actor, 2, -1, 0);
    }
    if (actor->routine == 1) {
        M2C_FIELD(st, AnimVector *, 0x14) = actor->pos;
        M2C_FIELD(st, u16 *, 0x16) -= 0x1E;
    }
    M2C_FIELD(st, s32 *, 0xC) = 0;
}

extern u8 Actor62_examine_box[];
extern u8 Actor62_body_box[];
extern u16 Actor62_scale_tbl[];
typedef struct { u8 b[8]; } Bytes8_8010876C;

/* Sets up the actor with the size picked by byte 0xE. Variant 0 starts in mode 1 (walk about), 1 in
   mode 3 (wait for the player to come near), 2 in mode 7 (run off) and hidden. */
void Actor62_init(ACTOR62_WORK *actor) {
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    actor->turn_rate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->scale_x = actor->scale_y = actor->scale_z = Actor62_scale_tbl[actor->scale_no];
    actor->color = 0x4210;
    actor->body_box = Actor62_body_box;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    *(Bytes8_8010876C *)&actor->home_pos[0] = *(Bytes8_8010876C *)&actor->x;
    actor->examine_box = Actor62_examine_box;
    actor->player_range = 0x7FFFFFFF;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->speed_x = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->airborne = 0;
    actor->scale_no = 0;
    actor->xF = 0;
    actor->mode = 0;
    actor->act = 0;
    actor->step = 0;
    actor->anim_wait = 0;
    M2C_FIELD(actor, s16 *, 0x348) = 0;
    actor->hit_word = 0;
    M2C_FIELD(actor, s32 *, 0x358) = 0;
    switch (actor->variant) {
    case 0:
    default:
        Obj_anim_set(actor, 1, 0);
        actor->mode = 1;
        break;
    case 1:
        Obj_anim_set(actor, 3, 0);
        actor->mode = 3;
        break;
    case 2:
        Obj_anim_set(actor, 2, 0);
        actor->mode = 7;
        actor->flags &= 0xFD;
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

s32 Actor62_talk_try();
s32 Actor62_player_block_try();
void Actor62_fall_move();
s32 Vec_distance();
void Actor62_turn_rate_set();
void Actor62_wall_turn_try();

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
    if (((s32 (*)(void *))Actor62_talk_try)(actor) != 0) {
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
        if ((u8)((s32 (*)(void *))Actor62_player_block_try)(actor) == 0) {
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
        floor = ((s32 (*)(void *))Obj_map_collide)(actor);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, floor);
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
        ((void (*)(void *, s32))Actor62_turn_rate_set)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))Actor62_wall_turn_try)(actor, floor);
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
        if ((u8)((s32 (*)(void *))Actor62_player_block_try)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, ((s32 (*)(void *))Obj_map_collide)(actor));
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
void Actor62_wait_near(UpdateActor *actor) {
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
void Actor62_talk(Actor_80108D18 *actor) {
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

M2C_UNK Vec_map_reflect();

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
void Actor62_hurt(Actor_80108F00 *actor) {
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
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))Vec_map_reflect)(&actor->speed, hit);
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
        ((void (*)(void *, s32))Actor62_fall_move)(actor, hit);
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

s32 Pl_control_take_try();
void Pl_control_return();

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
void Actor62_run_off(Actor_8010912C *actor) {
    State_8010912C *work = &actor->work;
    Player_8010912C *player = (Player_8010912C *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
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
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 5);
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
        ((void (*)(void *, s32))Actor62_fall_move)(actor, ((s32 (*)(void *))Obj_map_collide)(actor));
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(void *))Pl_control_return)(player);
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
void Actor62_turn_rate_set(ACTOR62_WORK *actor, s32 flags) {
    s32 rate = (u16)actor->walk_turn;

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
    actor->walk_turn = rate;
}

typedef struct { s32 x, y, z; } LookTarget_801093EC;
extern LookTarget_801093EC Actor62_talk_camera_target;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_801093EC;

/* When the player examines this actor: takes control, hides the player and aims a camera shot at the
   point at 0x180. Returns 1 then. */
s32 Actor62_talk_try(u8 *actor) {
    u8 *target = (u8 *)Player_examine_obj;
    PlayerHead_801093EC *player = (PlayerHead_801093EC *)&Player_work;

    if (target == actor) {
        ((struct { NpcActor *p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_801093EC *)&Player_work)->state |= 0x40;
        Actor62_talk_camera_target.x = *(s16 *)(target + 0x180);
        Actor62_talk_camera_target.y = *(s16 *)(target + 0x182) - 0x20;
        Actor62_talk_camera_target.z = *(s16 *)(target + 0x184);
        Camera_shot_start((void *)&Actor62_talk_camera_target, 0x100, Vec_heading((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Lets the actor fall: adds 4 to the fall speed and moves it down, stopping at the floor. Map hit
 * bit 0x1000 puts it on the floor at once. */
void Actor62_fall_move(OBJ_WORK *actor, s32 hit) {
    s32 floor = Obj_ground_height_get(actor);
    s32 speed, y;

    if (!(hit & 0x1000)) {
        speed = (u16)actor->speed_y + 4;
        y = (u16)actor->y + speed;
        actor->y = y;
        actor->speed_y = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    actor->y = floor;
    actor->speed_y = 0;
done:
    actor->y_fixed = actor->y << 16;
}

/* While the walk keeps hitting the map, counts those frames; past 60 it sets the target heading to
 * about the opposite one and sends the actor to step 20 to turn there. The count is not cleared by
 * frames without a hit. */
void Actor62_wall_turn_try(BOSS_WORK *actor, s32 hit) {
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
s32 Actor62_player_block_try(NpcActor *actor) {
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
void Shot04_main(SHOT_WORK *obj) {
    Shot04_mode_tbl[obj->mode](obj);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK Shot04_pitch_set(void *, s32);
extern s32 Shot04_node_tbl[];
extern HoverSpawn *Shot04_start_tbl[];
extern s32 Shot04_loop_tbl[];

/* Mode 0 of shot kind 0x04. Picks its route tables by byte 0xC, stands at the grid cell and quarter-
 * turn heading of its record (byte 0xD; a cell is 0x200) with the record's top speed, snaps to the
 * floor and pitches to the slope, scales its matrix to 1/8 and sets the model. */
void Shot04_init(HoverActor *shot) {
    s32 scale[4];

    shot->unkCC = Shot04_node_tbl[shot->type];
    shot->spawns = Shot04_start_tbl[shot->type];
    shot->unkD4 = Shot04_loop_tbl[shot->type];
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
    shot->pos.y = Map_ground_height_get(&shot->pos);
    Shot04_pitch_set(shot, 0x100);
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
s32 Map_ground_height_get();
M2C_UNK Shot04_pitch_set();

/* Mode 1: keeps the last place and angles, runs the action (byte 9), puts the shot on the floor,
 * pitches it to the slope, builds the matrix and adds it to the frame's solid objects. */
void Shot04_play(SHOT04_WORK *shot) {
    s32 scale[3];

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    shot->roll = 0;
    shot->pitch = 0;
    Shot04_act_tbl[shot->act](shot);
    shot->y = Map_ground_height_get(&shot->x);
    Shot04_pitch_set(shot, 0x100);
    shot->y_fixed = shot->y << 16;
    *(ActorVec16 *)&shot->model_pos[0] = *(ActorVec16 *)&shot->x;
    RotMatrixYXZ(&shot->pitch, &shot->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&shot->matrix[0], scale);
    Obj_solid_add((UpdateActor *)shot, 1, -1, 0x01000008);
}

/* Mode 2: gives the shot's slot back. */
void Shot04_free(void) {
    Shot_free();
}

/* Does nothing. */
void Shot04_mode3(EVE_WORK *work) {
}

M2C_UNK Shot04_node_pick();

/* Action 0: picks the first node of the route and goes to action 1. The picker is called with no
 * argument: the shot is still in the register. */
void Shot04_act_start(SHOT_WORK *shot) {
    Shot04_node_pick();
    shot->act++;
}

s32 Shot04_turn_try(SHOT04_WORK *);
M2C_UNK Shot04_turn_move(void *);
M2C_UNK Shot04_speed_set();

/* Action 1, driving: sets the speed for the node ahead and moves along the heading. Where a turn
 * starts it goes to action 2 and makes the first piece of the arc (speed * 3 / 32 added to the arc
 * angle). */
void Shot04_act_drive(SHOT04_WORK *shot) {
    Shot04_speed_set();
    if ((Shot04_turn_try(shot) << 0x10) == 0) {
        Obj_move_by_heading(shot, (s32) shot->speed_x, 0, 0);
        return;
    }
    shot->act = 2;
    shot->arc_angle = (u16) (shot->arc_angle + ((s32) (shot->speed_x * 3) >> 5));
    Shot04_turn_move(shot);
}

#include "stage_grid_step.h"

/* Action 2, turning: runs round a quarter circle. When the arc angle passes 0x400 it takes the new
 * quarter heading, stands at the arc's end, picks the next node and returns to action 1. The distance
 * to the node is held at 0x7FFF meanwhile. */
void Shot04_act_turn(SHOT04_WORK *shot) {
    GridStep *step = (GridStep *)(&shot->route_nodes);
    s32 angle;
    s8 dir;

    Shot04_speed_set(shot);
    step->limit = 0x7FFF;
    step->distance += (shot->speed_x * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        shot->heading = angle & 0xFFF;
        shot->x = step->x;
        shot->z = step->z;
        if (step->heading == 0) {
            shot->x -= dir * step->distance;
            shot->z -= 0x200;
        } else if (step->heading == 1) {
            shot->x -= 0x200;
            shot->z += dir * step->distance;
        } else if (step->heading == 2) {
            shot->x += dir * step->distance;
            shot->z += 0x200;
        } else {
            shot->x += 0x200;
            shot->z -= dir * step->distance;
        }
        shot->x_fixed = shot->x << 16;
        shot->z_fixed = shot->z << 16;
        Shot04_node_pick(shot);
        step->distance = 0;
        step->flags &= 0xFE;
        shot->act = 1;
    } else {
        Shot04_turn_move(shot);
    }
}

#include "stage_tile_step.h"

/* Returns 1 and sets up the arc (centre, start angle, new heading) when the shot has just passed the node it
 * is driving to. Bit 0x10 of the node's flags gives the turn side; the start angle is the distance it is past
 * the node. After a timed wait at a node (bit 0x40 of the route flags left on) it first picks the next node
 * and returns 0. */
s32 Shot04_turn_try(SHOT04_WORK *shot) {
    SHOT04_WORK *work = shot;
    TileStepPart *part = (TileStepPart *)(&work->route_nodes);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work->route_flags & 0xE0) == 0x40) {
        Shot04_node_pick(work);
        work->route_flags &= 0xBF;
        return 0;
    }
    result = 0;
    dir = work->heading >> 10;
    tileX = work->x >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (work->z >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = ((u16)work->x & 0x1FF) + ((u16)work->z & 0x1FF);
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
M2C_UNK Shot04_turn_move(void *arg)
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
M2C_UNK Shot04_speed_set(void *arg) {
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
M2C_UNK Shot04_pitch_set(void *arg0, s32 reach) {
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
            front = Map_ground_height_get(pos);
            pos[0] += reach;
            back = Map_ground_height_get(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = Map_ground_height_get(pos);
            pos[2] += reach;
            back = Map_ground_height_get(pos);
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
extern Len1218A4 Shot04_loop_len_tbl[];

/* Picks the route node to drive to next (byte 0xDA). A record of kind 6 walks a fixed list in a loop.
 * Else up to three or four neighbours are tried, each taken by the chance (in
 * sixteenths) in its low four flag bits, and always if that is 0 or it is the last one;
 * the neighbours come from the record while in action 0 and from the current node after. */
M2C_UNK Shot04_node_pick(SHOT04_WORK *actor) {
    Set1218A4 *set = (Set1218A4 *)(&actor->route_nodes);
    Step1218A4 *step = (Step1218A4 *)(actor->start_node * 8 + (s32)actor->start_records);
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor->act == 0) {
            actor->loop_index = step->b5;
        }
        actor->route_node = (actor->loop_nodes)[actor->loop_index];
        actor->loop_index = (actor->loop_index + 1) % Shot04_loop_len_tbl[actor->loop_no].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor->act == 0) {
                move = ((Seq1218A4 *)set->steps)[actor->start_node].next[i];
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
void Shot2F_main(SHOT_WORK *actor) {
    s32 scale[4];

    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    Shot2F_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix((u8 *)actor + 0x8C, scale);
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0x1000008);
}

#include "stage_vec_10a7e4.h"
extern u8 Shot2F_body_box[];

/* Sets the object up with the model of shot kind 4 (the cars' kind), facing one of 8 directions from
   byte 0xC, at scale 0x200. */
void Shot2F_init(SHOT_WORK *actor) {
    s32 scale[4];

    M2C_FIELD(actor, SVec10A7E4 *, 0xAC) = *(SVec10A7E4 *)&actor->x;
    actor->kind = 4;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 6;
    actor->heading = (actor->xC << 9) & 0xE00;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    actor->kind = 0x2F;
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix((u8 *)actor + 0x8C, scale);
    actor->life = 0x400;
    actor->body_box = Shot2F_body_box;
    actor->examine_box = 0;
    M2C_FIELD(actor, u32 *, 0xB4) = 0x808080;
    actor->mode++;
}

/* Does nothing. */
void Shot2F_play(EVE_WORK *work) {
}

/* Mode 2: gives the shot's slot back. */
void Shot2F_free(void) {
    Shot_free();
}

/* Runs the routine for the variant byte. */
void Shot11_main(SHOT_WORK *obj) {
    Shot11_variant_tbl[obj->variant](obj);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*Shot11_path_mode_tbl[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 0 of shot kind 0x11 (the one that drives a path): keeps the last place and angles, runs the
 * mode, builds the matrix at 1/8 size, then by bits 0 and 1 of byte 0 adds it to the solid objects and
 * draws a shadow. */
void Shot11_path_main(SHOT11_WORK *shot) {
    s32 scale[3];

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    Shot11_path_mode_tbl[shot->mode](shot);
    RotMatrixYXZ(&shot->pitch, &shot->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&shot->matrix[0], scale);
    *(ActorVec16 *)&shot->model_pos[0] = *(ActorVec16 *)&shot->x;
    if (shot->flags & 1) {
        Obj_solid_add(shot, 1, -1, 0x01000008);
    }
    if (shot->flags & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 Shot11_examine_box[];
void Shot11_path_play(SHOT11_WORK *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = Shot11_body_box;
    *(void **)(p + 0x10) = Shot11_examine_box;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    Shot11_path_play(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void Shot11_path_init(SHOT11_WORK *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)&actor->model_pos[0] = *(Bytes8_80110D70 *)&actor->x;
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->accel_x = 2;
    Obj_model_set((s32)actor, 0);
    actor->state.path_point = 1;
    actor->state.speed_top = 0x140;
    RotMatrixYXZ(&actor->pitch, &actor->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->matrix[0], scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 Player_life;
extern u16 Player_life_max;
extern void (*Shot11_path_act_tbl[])();
extern u8 Shot11_hint_tbl[];

/* Mode 1 of the path variant, only while byte 0xC is 0: runs the action, then speaks. Message 0x15
 * once when the player's life is under half; a list of three hints, one each time player byte 0x71
 * turns negative; and when the player examines it, message 0x13 with input off, then mode 3. */
void Shot11_path_play(SHOT11_WORK *arg) {
    SHOT11_WORK *shot = arg;
    SHOT11_STATE *work = &shot->state;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if ((s8)shot->xC != 0) {
        return;
    }
    Shot11_blocked_update(shot);
    Shot11_path_act_tbl[shot->act](shot);
    if (shot->state.low_life_warned == 0 && Player_life < (s16)Player_life_max / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        shot->state.low_life_warned = 1;
    }
    if (work->hint_shown != 0 && player->flags71 >= 0) {
        work->hint_shown = 0;
    }
    if (player->flags71 < 0 && work->hint_shown == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, Shot11_hint_tbl[work->hint_no]);
        hint = work->hint_no;
        work->hint_shown = 1;
        if (hint != 2) {
            work->hint_no = hint + 1;
        }
    }
    if (player->held == shot) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            Pl_control_take_try(player);
            MojiTaskExec2(0, 0x13);
            shot->mode = 3;
            shot->act = 0;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_path_free(void) {
    Shot_free();
}

extern u8 Game_exit_stage_no, Game_exit_area_no;
s32 Screen_fade_start();

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_80111070;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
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
        ((void (*)(void *))Pl_control_return)(&Player_work);
    }
}
#undef actor

extern PathPoint Shot11_path_tbl[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Path action: turns at once to face the next path point, stores the length of that stretch and
   starts driving (action 1). */
void Shot11_path_act_aim(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &Shot11_path_tbl[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&Shot11_path_tbl[actor->pathIndex - 1], &Shot11_path_tbl[actor->pathIndex]);
}

void Shot11_block_break_try(BOSS_WORK *work);
/* Action 1 of the path variant: speeds up to the value at 0xEA, moves and breaks what block it hits.
 * When the distance to the path point grows again the point is passed: take the next one and go to
 * action 2 to turn to it, or to action 3 at point 0xD. */
void Shot11_path_act_drive(SHOT11_WORK *shot) {
    s16 speed;
    s32 distance;
    s32 angle;
    s32 turnGap;

    speed = shot->speed_x;
    if (speed != shot->state.speed_top) {
        shot->speed_x = speed + (u16)shot->accel_x;
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(shot, shot->speed_x, 0, 0);
    ((void (*)(void *)) Shot11_block_break_try)(shot);
    shot->state.prev_point_distance = shot->state.point_distance;
    distance = ((s32 (*)(void *, void *)) Vec_distance)((void *) (&shot->x), ((u8 *) Shot11_path_tbl + shot->state.path_point * 8));
    shot->state.point_distance = distance;
    if (shot->state.prev_point_distance < distance) {
        if (++shot->state.path_point == 0xD) {
            shot->act = 3;
            shot->accel_x = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (&shot->x));
        } else {
            shot->act = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (&shot->x), ((u8 *) Shot11_path_tbl + shot->state.path_point * 8)) & 0xFFF;
            shot->state.goal_heading = angle;
            turnGap = __builtin_abs(shot->heading - angle) & 0xFFF;
            shot->state.heading_gap = turnGap;
            if (turnGap >= 0x800) {
                shot->state.heading_gap = 0x1000 - turnGap;
            }
            shot->state.half_heading_gap = shot->state.heading_gap / 2;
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
    Shot11_path_act_point(actor)

/* Path action: turns toward the new heading 0x14 a frame, the short way round, while driving on;
   on arrival it runs action 3. It compares the whole turn with half of it and neither changes here,
   so it slows down through any turn above 0 (possibly a fault of the original).
   The arrival is written out in all four arms and the frame has 40 unused bytes: both for the match. */
void Shot11_path_act_turn(Actor_80109974 *actor) {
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
    Shot11_block_break_try(actor);
    patrol->heading = Vec_heading(actor->pos, &Shot11_path_tbl[patrol->point]) & 0xFFF;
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
        Shot11_path_act_aim((void *)actor); \
        actor->stage = 0

/* Path action at a path point: points 5 7 and 10 wait while that place is blocked, 2 shows messages
   around a wait, 12 talks, backs up and then charges at top speed 0x400, and after point 13 it brakes to a
   stop, becomes variant 1 and sets the game-exit stage and area. Others just drive on.
   The three waits are written out three times for the match. */
void Shot11_path_act_point(ScriptedActor_80123A20 *actor) {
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
                Shot11_path_act_aim((void *)actor);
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
        Shot11_path_act_aim((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 Shot11_path_point_tbl[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(SHOT11_WORK *work) {
    SHOT11_STATE *st = &work->state;
    u8 *pos;

    if (work->speed_x != 0x140) {
        work->speed_x += (u16)work->accel_x;
    }
    if (work->heading != 0x800) {
        work->heading -= 0xA;
        if (work->heading < 0x800) {
            work->heading = 0x800;
        }
    }
    pos = &work->x;
    Vec_move_by_heading(pos, &work->x_fixed, work->heading + 0x800, work->speed_x, 0, 0);
    Shot11_block_break_try((void *)work);
    st->point_distance = Vec_distance((void *)pos, (void *)Shot11_path_point_tbl[st->path_point]);
    if (st->point_distance < 0x25D) {
        st->prev_point_distance = st->point_distance = Vec_distance((void *)pos, (void *)Shot11_path_point_tbl[st->path_point - 1]);
        work->act = 3;
        st->wait_timer = 0x3C;
        st->speed_top = 0x400;
        work->speed_x = 0;
    }
}

/* Breaks a map block the object runs into (power 0x8000) and then sets story flags 0x30 and 0x31C
   with a sound. */
void Shot11_block_break_try(BOSS_WORK *work) {
    void *hit = Obj_map_hit_check();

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
void Shot11_blocked_update(SHOT11_WORK *shot) {
    if (M2C_FIELD((void *)shot->state.blocker_0, u8 *, 2) != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFE);
    }
    if (M2C_FIELD((void *)shot->state.blocker_1, u8 *, 2) != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFD);
    }
    if (M2C_FIELD((void *)shot->state.blocker_2, u8 *, 2) != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFB);
    }
    if (M2C_FIELD((void *)shot->state.blocker_3, u8 *, 2) != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*Shot11_examine_mode_tbl[])();

/* Variant 1 of shot kind 0x11 (stands to be examined): like the path variant's entry with its own mode
 * table, and another value when it is added to the solid objects. */
void Shot11_examine_main(SHOT11_WORK *shot) {
    s32 scale[3];

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    Shot11_examine_mode_tbl[shot->mode](shot);
    RotMatrixYXZ(&shot->pitch, &shot->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&shot->matrix[0], scale);
    *(ActorVec16 *)&shot->model_pos[0] = *(ActorVec16 *)&shot->x;
    if (shot->flags & 1) {
        Obj_solid_add(shot, 1, -1, 0x20000008);
    }
    if (shot->flags & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(SHOT11_WORK *actor) {
    *(Bytes8_80111CAC *)&actor->model_pos[0] = *(Bytes8_80111CAC *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set((s32)actor, 0);
    actor->body_box = Shot11_body_box;
    actor->examine_box = Shot11_examine_box;
    if (actor->examinable != 0) {
        actor->mode = 3;
    } else {
        actor->mode = 1;
    }
    actor->step = 0;
    actor->model_color = 0x808080;
}

extern s16 Player_heading;
extern u16 Game_stage_no;
extern u8 Game_support_menu_request;

/* Mode 1 of the examined variant. When the player examines it while heading the same way as it does (within
 * 0x180, so from behind), sets the byte at Game_support_menu_request. In stage 0x1B it first shows message 0xD2 and sets the
 * byte only if the answer is 0. */
void Shot11_examine_play(NpcActor *shot) {
    s32 textFlags;
    s32 facingGap;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (shot->phase == 0) {
            if (Player_examine_obj == shot) {
                Player_examine_obj = NULL;
                facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (facingGap < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    Talk_start(&Player_work, 0, 0, 0xD2);
                    shot->phase = 1;
                }
            }
        } else {
            textFlags = *(u32 *)&Moji_flag;
            if (!(textFlags & 0x08000000)) {
                if ((textFlags & 0xFF) == 0) {
                    Game_support_menu_request = 1;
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
                Game_support_menu_request = 1;
            }
        }
    }
}

/* Mode 3 of the examined variant: when the player examines it, shows the message numbered by byte 0xC,
 * then waits for the talk to end before it can be asked again. */
void Shot11_examine_talk(SHOT_WORK *shot) {
    u8 *player = (u8 *) &Player_work;

    switch (shot->step) {
    case 0:
        shot->step++;
        *(s32 *)&shot->speed_x = 0;
        *(s32 *)&shot->speed_z = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == shot) {
            Talk_start(&shot->x, 0, 0, (s8)shot->xC);
            shot->step++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            shot->step = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_examine_free(void) {
    Shot_free();
}

/* Builds the actor's matrix from its angles and a uniform scale. */
#include "stage_vec_80120a2c.h"
/* Copies the position to the drawn position and builds the matrix from the angles
   with the same scale `size` on all three axes. */
void Shot_matrix_set(SHOT_WORK *actor, s16 size) {
    s32 scale[4];
    u8 *matrix = (u8 *)actor + 0x8C;

    M2C_FIELD(actor, StageVec80120A2C *, 0xAC) = *(StageVec80120A2C *)&actor->x;
    RotMatrixYXZ(&actor->pitch, matrix);
    scale[2] = scale[1] = scale[0] = size;
    ScaleMatrix(matrix, scale);
}

#include "stage_w5_pos_8010bd3c.h"
M2C_UNK Hit_sphere_add(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8 *, s32, s32, s32);

/* Adds this frame's hit sphere (radius 0x1E, attack word 0x0C800000) at the ball and clears its hit words, so the
   next frame shows what touched it. */
void Shot21_hit_add(SHOT_WORK *actor) {
    Pos_8010BD3C pos;

    pos = *(Pos_8010BD3C *)&actor->x;
    Hit_sphere_add((s32 *)&pos, (M2C_UNK)0x1E, (M2C_UNK)0, (M2C_UNK)0x8000, actor->id, (u8 *)actor + 0xBC,
                  0x0C800000, 0x800000, 0x80);
    M2C_FIELD(actor, s32 *, 0xBC) = 0;
}

#include "stage_w6_pose.h"
void Shot_matrix_set(SHOT_WORK *actor, s16 size);

/* The ball of the kicking game (going by the area's rules text): puts it at its start point with no
   motion, sets its model and matrix and clears its hit words. */
void Shot21_init(SHOT_WORK *actor) {
    W6Posed10BDC0 *posed = (W6Posed10BDC0 *)actor;

    posed->pos.x = 0x1F4;
    posed->pos.y = -0x10;
    posed->pos.z = -0xA0;
    actor->variant = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    posed->fixed.x = posed->prevFixed.x = posed->pos.x << 16;
    posed->fixed.z = posed->prevFixed.z = posed->pos.z << 16;
    posed->fixed.y = posed->prevFixed.y = posed->pos.y << 16;
    posed->prevPos = posed->pos;
    posed->prevRot = posed->rot;
    M2C_FIELD(actor, s32 *, 0xB4) = 0x808080;
    Shot_matrix_set(actor, 0x200);
    Obj_model_set((s32)actor, 0);
    M2C_FIELD(actor, s32 *, 0xBC) = 0;
    actor->mode++;
}

u8 *Actor_alloc(void);
void Shot21_hit_add(SHOT_WORK *);

#define actor ((UpdateActor *)arg0)
/* Rolls the ball to the kick spot at x 0. On hit bit 0x20000000 (taken to be a kick) counts it, makes
   the next ball (every fifth one is actor kind 8 instead) and sends this one off away from the player. */
void Shot21_play(SHOT_WORK *arg0)
{
    OBJ_WORK *next_actor;
    SHOT_WORK *next_ball;
    s32 angle;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (M2C_FIELD(arg0, s32 *, 0xBC) & 0x20000000) {
        Sound_call2(0x160, (s16 *)(&arg0->x));
        Scene_cue_time[0]++;
        if (Scene_cue_time[0] % 5 == 0) {
            next_actor = Actor_alloc();
            if (next_actor != 0) {
                next_actor->flags = 1;
                next_actor->kind = 8;
                next_actor->mode = 1;
            }
        } else {
            next_ball = Shot_alloc();
            if (next_ball != 0) {
                next_ball->flags = 1;
                next_ball->kind = 0x21;
            }
        }
        Scene51_bonus = 0;
        angle = Vec_heading(&arg0->x, &Player_pos);
        actor->forward = (u32)(rsin(angle) * 25) >> 11;
        actor->rise = -0x10;
        arg0->speed_z = (u32)(rcos(angle) * 15) >> 9;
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
    Shot_matrix_set(arg0, 0x200);
    Shot21_hit_add(arg0);
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}
#undef actor

#include "stage_vec_8010c0e4.h"

/* The kicked ball in flight. When it reaches z 0x400 or gets hit bit 0x04000000 it plays a sound and
   rebounds sideways and up; until then it carries its hit sphere. */
void Shot21_fly(SHOT_WORK *actor) {
    *(Short8010C0E4 *)&actor->prev_x = *(Short8010C0E4 *)&actor->x;
    *(Long8010C0E4 *)&actor->prev_x_fixed = *(Long8010C0E4 *)&actor->x_fixed;
    *(Short8010C0E4 *)&actor->prev_pitch = *(Short8010C0E4 *)&actor->pitch;
    actor->x += (u16)actor->speed_x;
    actor->y += (u16)actor->speed_y;
    actor->z += (u16)actor->speed_z;
    actor->pitch -= 0x100;
    actor->x_fixed = actor->x << 16;
    actor->y_fixed = actor->y << 16;
    actor->z_fixed = actor->z << 16;
    if (actor->z >= 0x400 || (M2C_FIELD(actor, s32 *, 0xBC) & 0x4000000)) {
        Sound_call2((M2C_FIELD(actor, s32 *, 0xBC) & 0x4000000) ? 0x162 : 0x161, (s16 *)(&actor->x));
        if (actor->speed_x >= 0) {
            actor->speed_x = 0x50;
        } else {
            actor->speed_x = -0x50;
        }
        actor->speed_z = 0;
        actor->speed_y = -0x3C;
        actor->mode++;
    } else {
        Shot21_hit_add(actor);
    }
    Shot_matrix_set(actor, 0x200);
    Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
}

/* The rebound: flies on at the same velocity and is freed once it is higher than 0x257 (y is negative
   upward). */
void Shot21_leave(UpdateActor *self) {
    SHOT_WORK *actor = (u8 *)self;

    self->prevPos = self->pos;
    self->prevFixed = self->fixed;
    self->prevRot = self->rot;
    self->pos.x += (u16)actor->speed_x;
    self->pos.y += (u16)actor->speed_y;
    self->pos.z += (u16)actor->speed_z;
    self->fixed.x = self->pos.x << 16;
    self->fixed.y = self->pos.y << 16;
    self->fixed.z = self->pos.z << 16;
    if (self->pos.y < -0x257) {
        Shot_free(actor);
    } else {
        Shot_matrix_set(actor, 0x200);
        Shadow_queue_obj(self, 0x28, 0x200, 0);
    }
}

extern s32 (*Shot21_mode_tbl[])();

/* Entry of the kicking game's ball: freed while Scene_step is 0xB, otherwise runs the routine for its
   mode. */
void Shot21_main(SHOT_WORK *actor) {
    if (Scene_step == 0xB) {
        Shot_free(actor);
        return;
    }
    Shot21_mode_tbl[actor->mode]();
}

typedef struct { s16 v[3]; } Sizes_8010C3D8;
typedef struct { s16 x, y, z, pad; } Vec_8010C3D8;
extern Sizes_8010C3D8 Shot26_scale_tbl;

/* Builds the balloon's matrix at the scale for its size (byte 0xD: 0x300, 0x240, 0x180). */
void Shot26_matrix_set(SHOT26_WORK *actor) {
    Sizes_8010C3D8 scales = Shot26_scale_tbl;
    s32 scale[4];
    u8 *matrix;

    *(Vec_8010C3D8 *)&actor->draw_x = *(Vec_8010C3D8 *)&actor->x;
    matrix = &actor->draw_matrix[0];
    RotMatrixYXZ(&actor->pitch, matrix);
    scale[0] = scales.v[actor->size];
    scale[1] = scales.v[actor->size];
    scale[2] = scales.v[actor->size];
    ScaleMatrix(matrix, scale);
}

#include "stage_w11_vec10c4.h"

/* Adds the balloon's hit sphere for this frame (radius 0x78, 0x5A or 0x3C by size) and clears its hit
   words. */
void Shot26_hit_add(SHOT26_WORK *actor) {
    Vec16_8010C4AC pos;

    pos = *(Vec16_8010C4AC *)&actor->x;
    Hit_sphere_add((s32 *)&pos, 0x78 - actor->size * 0x1E, 0, 0x8000, actor->id, &actor->hit_word, 0x04880000, 0x800000, 0x80);
    actor->hit_word = 0;
}

#include "stage_pos_10c544.h"
/* Makes the second balloon when one splits: same colour, size and owner, at a random speed, sent at a
   right angle to the given heading. */
void Shot26_split_spawn(SHOT26_WORK *actor, s32 heading) {
    SHOT_WORK *balloon = Shot_alloc();

    if (balloon != NULL) {
        balloon->flags = 1;
        balloon->kind = 0x26;
        balloon->xC = (u8)actor->colour;
        balloon->xD = (u8)actor->size;
        balloon->xE = 1;
        balloon->xF = actor->game_id;
        *(Pos10C544 *)&balloon->x = *(Pos10C544 *)&actor->x;
        if ((s8)balloon->xC != 0) {
            M2C_FIELD(balloon, s32 *, 0xCC) = (rand() & 3) * 10 + 0x64;
        } else {
            M2C_FIELD(balloon, s32 *, 0xCC) = (rand() & 3) * 10 + 0x32;
        }
        balloon->speed_x = (u32)(rsin(heading - 0x400) * M2C_FIELD(balloon, s32 *, 0xCC)) >> 12;
        balloon->speed_z = (u32)(rcos(heading - 0x400) * M2C_FIELD(balloon, s32 *, 0xCC)) >> 12;
    }
}

extern u8 Shot26_body_box_tbl[][12];
void Shot26_matrix_set(SHOT26_WORK *);

/* A balloon of the balloon-popping game (going by the area's rules text): sets its body box and scale
   by size (byte 0xD), its model by colour (byte 0xC) and its hit sphere. */
void Shot26_init(SHOT26_WORK *work) {
    typedef struct { s16 x, y, z, pad; } SVec8010C670;

    work->flags |= 6;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    *(s32 *)&work->pitch = 0;
    *(s32 *)&work->roll = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x70) = 0;
    *(s32 *)&work->airborne = 0;
    work->heading = 0x400;
    *(SVec8010C670 *)&work->prev_x = *(SVec8010C670 *)&work->x;
    work->accel_y = 0x10;
    work->speed_y = 0;
    work->accel_x = 0;
    work->accel_z = 0;
    work->draw_color = 0x808080;
    work->x_fixed = work->prev_x_fixed = work->x << 16;
    work->z_fixed = work->prev_z_fixed = work->z << 16;
    work->y_fixed = work->prev_y_fixed = work->y << 16;
    work->body_box = Shot26_body_box_tbl[work->size];
    Shot26_matrix_set(work);
    {
        s32 colour = work->colour;

        work->variant = colour << 2;
    }
    Obj_model_set((s32)work, (s32)(&work->variant));
    Shot26_hit_add(work);
    work->mode++;
}

#include "stage_vec_8010c784.h"
M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Shot_free(u8 *);
M2C_UNK Vec_map_reflect(u8 *, s32);

/* Drifts, falls and bounces off the map. Hits push it; hit bit 0x08000000 splits it in two smaller
   ones, and the smallest pops: colour not 0 counts one for the game object, colour 0 adds 30 frames to
   its time. */
void Shot26_play(SHOT26_WORK *actor, u8 *game) {
    s32 hits;
    s32 heading;
    s32 side;
    s32 hit;

    *(Vec8010C784 *)&actor->prev_x = *(Vec8010C784 *)&actor->x;
    *(Fixed8010C784 *)&actor->prev_x_fixed = *(Fixed8010C784 *)&actor->x_fixed;
    *(Vec8010C784 *)&actor->prev_pitch = *(Vec8010C784 *)&actor->pitch;
    if ((s8)actor->wobbling != 0 && !(*(u16 *)0x1F800002 & 3)) {
        if (++actor->variant > actor->colour * 4 + 3) {
            actor->variant = actor->colour * 4;
            actor->wobbling = 0;
        }
        Obj_model_set((s32)actor, (s32)(&actor->variant));
    }
    hits = actor->hit_word;
    if (hits & 0x20000000) {
        actor->ground_speed = (rand() & 3) * 10 + 0x12C;
        heading = Vec_heading(&actor->x, &Player_pos);
        actor->speed_x = (u32)(rsin(heading) * actor->ground_speed) >> 12;
        actor->speed_z = (u32)(rcos(heading) * actor->ground_speed) >> 12;
        actor->wobbling = 1;
    } else if (hits & 0x02000000) {
        heading = Vec_heading(&actor->x, &Player_pos);
        actor->speed_x = (u32)(rsin(heading) * actor->ground_speed) >> 12;
        actor->speed_z = (u32)(rcos(heading) * actor->ground_speed) >> 12;
        actor->wobbling = 1;
    } else if (hits & 0x08000000) {
        if (actor->colour != 0) {
            Sound_call2(0x16B, (s16 *)(&actor->x));
        } else {
            Sound_call2(0x16C, (s16 *)(&actor->x));
        }
        if (actor->size == 2) {
            if (actor->colour != 0) {
                game[0xC]++;
            } else {
                *(s32 *)(game + 0x48) += 0x1E;
                MojiTaskExec2(4, 0x2C);
            }
            Shot_free(actor);
            return;
        }
        actor->size++;
        actor->wobbling = 1;
        actor->body_box = Shot26_body_box_tbl[actor->size];
        heading = Vec_heading(&actor->x, &Player_pos);
        side = heading + 0x400;
        actor->speed_x = (u32)(rsin(side) * actor->ground_speed) >> 12;
        actor->speed_z = (u32)(rcos(side) * actor->ground_speed) >> 12;
        Shot26_split_spawn(actor, heading);
    } else if (hits & 0x04000000) {
        heading = Vec_heading(&actor->x, (u8 *)actor + 0xC4);
        actor->speed_x = (u32)(rsin(heading) * actor->ground_speed) >> 12;
        actor->speed_z = (u32)(rcos(heading) * actor->ground_speed) >> 12;
        actor->wobbling = 1;
    }
    actor->heading = ((u16)actor->heading + 8) & 0xFFF;
    actor->speed_y += (u16)actor->accel_y;
    actor->x_fixed += actor->speed_x << 12;
    actor->z_fixed += actor->speed_z << 12;
    actor->y_fixed += actor->speed_y << 12;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    hit = Obj_map_collide((FlyingActor *)actor);
    if (hit != 0) {
        actor->wobbling = 1;
        Vec_map_reflect(&actor->speed_x, hit);
    }
    Shot26_matrix_set(actor);
    Shot26_hit_add(actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x64 - actor->size * 20, 0x200, 0);
}

s32 Obj_work_get(u8);
extern s32 (*Shot26_mode_tbl[])();

/* Entry of the balloon: runs the routine for its mode, handing it the object whose id is in byte 0xF
   (the game that made it). */
void Shot26_main(SHOT26_WORK *actor) {
    Shot26_mode_tbl[actor->mode](actor, Obj_work_get(actor->game_id));
}

/* Entry: runs the mode routine. */
void Small_obj0B_main(SMALL_OBJ_WORK *obj) {
    Small_obj0B_mode_tbl[obj->mode](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(SMALL_OBJ0B_WORK *actor) {
    s32 *face;

    actor->flags |= 6;
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    RotMatrixY(actor->quarter_turns << 0xA, actor->rotation);
    actor->color = 0x808080;
    actor->mode++;
    face = Model_face_get((s32)actor->model_data, 0x10000);
    PRIM = face;
    switch (actor->variant) {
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
s32 Map_cell_get(M2C_UNK *);

/* Waits until the map grid holds the same number under the player as under
   this object while story flag 0x7B1 is set, then starts a 24-frame countdown
   in byte 0xB and moves to mode 2, which shrinks it. */
void Small_obj0B_play(SMALL_OBJ0B_WORK *obj) {
    s32 own_cell;

    own_cell = Map_cell_get(&obj->x);
    if ((own_cell == Map_cell_get(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        obj->shrink_timer = 0x18;
        obj->mode++;
    }
}

extern u8 Small_obj0B_face_v_step_tbl[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(SMALL_OBJ0B_WORK *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj->shrink_timer != 0) {
        obj->shrink_timer--;
        obj->rotation[0] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[2] = 0x1000;
        obj->rotation[3] = 0;
        obj->rotation[4] = 0x1000;
        *(s16 *)&obj->rotation[2] = (obj->shrink_timer << 0xC) / 24;
        RotMatrixY(obj->quarter_turns << 0xA, obj->rotation);
        for (i = 0; i < 4; i++) {
            face = obj->first_face + i * 0xC;
            face[1] += Small_obj0B_face_v_step_tbl[i][0];
            face[3] += Small_obj0B_face_v_step_tbl[i][1];
            face[5] += Small_obj0B_face_v_step_tbl[i][2];
            face[7] += Small_obj0B_face_v_step_tbl[i][3];
        }
    } else {
        obj->mode++;
    }
}

/* Shrunk, waiting: when the map grid holds the same number under the player as
   under this object and story flag 0x7B1 is clear, moves to mode 4, which
   grows it back. */
void Small_obj0B_hidden(SMALL_OBJ0B_WORK *obj) {
    SMALL_OBJ0B_WORK *bytes = obj;
    if (Map_cell_get((void *)(&bytes->x)) == Map_cell_get((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            bytes->mode++;
            bytes->shrink_timer = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 Small_obj0B_face_v_step_tbl[][4];

/* Growing back: takes the Y scale from 0 up to 1 over 24 frames, moving the V texture coordinates
   back, then returns to mode 1. */
void Small_obj0B_grow(SinkEffect *obj) {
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

            face->u0 -= Small_obj0B_face_v_step_tbl[i][0];
            face->v0 -= Small_obj0B_face_v_step_tbl[i][1];
            face->u1 -= Small_obj0B_face_v_step_tbl[i][2];
            face->v1 -= Small_obj0B_face_v_step_tbl[i][3];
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

    Obj_solid_add(machine, 7, 0, 0);
    Small_obj18_mode_tbl[machine->routine](machine);
    spherePos = *(ActorVector *)&machine->prevFixed.y;
    spherePos.y -= 0x50;
    Hit_sphere_add(&spherePos, 0x64, 0, 0x8000, machine->x1, machine->pad48, 0x04000000, 0, 0x80);
    *(s32 *)machine->pad48 = 0;
}

extern u16 Game_stage_no;
extern u8 Small_obj18_examine_box[];
/* Sets up the vending machine, turned by the low two bits of byte 3. In stage 5 area 1 it applies the three story
   flags of this machine (byte 0xD): 0x681 gone, 0x682 broken (model variant + 4, bit 2 of byte 0xC),
   0x683 sold out (bit 1 of byte 0xC). */
void Small_obj18_init(SMALL_OBJ18_WORK *machine) {
    s32 unused[4];
    s8 slot;

    machine->flags |= 6;
    Obj_model_set((s32) machine, (s32) (&machine->variant));
    machine->rotation[0] = 0x1000;
    machine->rotation[1] = 0;
    machine->rotation[2] = 0x1000;
    machine->rotation[3] = 0;
    machine->rotation[4] = 0x1000;
    M2C_FIELD(machine, s32 *, 0x2C) = 0;
    M2C_FIELD(machine, s32 *, 0x30) = 0;
    M2C_FIELD(machine, s32 *, 0x34) = 0;
    RotMatrixY((machine->variant & 3) << 0xA, machine->rotation);
    machine->color = 0x808080;
    machine->examine_box = Small_obj18_examine_box;
    machine->hit_word = 0;
    M2C_FIELD(machine, s32 *, 0x4C) = 0;
    machine->act = 0;
    machine->step = 0;
    machine->state_bits = 0;
    machine->xF = 0x28;
    machine->mode++;
    if (Game_stage_no == 0x105) {
        slot = machine->machine_no;
        if (Sce_flag_test(slot * 4 + 0x681) != 0) {
            Small_obj_free(machine);
        } else if (Sce_flag_test(slot * 4 + 0x682) != 0) {
            machine->state_bits |= 2;
            machine->variant += 4;
            Obj_model_set((s32) machine, (s32) (&machine->variant));
        } else if (Sce_flag_test(slot * 4 + 0x683) != 0) {
            machine->state_bits |= 1;
        }
    }
}

s32 Small_obj18_examine_try(void *);

/* While the player and the machine face each other: being examined starts the action for its state, and a hit with
   bit 0x20000000 starts action 3 (struck). A hit with the sign bit set blows it up at once, from any side. */
void Small_obj18_play(SMALL_OBJ18_WORK *machine) {
    if (Small_obj18_facing_check(machine, &Player_work) & 0xFF) {
        if (Small_obj18_examine_try(machine) != 0) {
            machine->mode++;
        }
        if (machine->hit_word & 0x20000000) {
            machine->mode++;
            machine->act = 3;
            machine->step = 0;
        }
    }
    if (machine->hit_word < 0) {
        machine->state_bits |= 8;
        machine->act = 3;
        machine->step = 0x1E;
        machine->mode++;
    }
}

/* Runs the routine for the action byte. */
void Small_obj18_mode2(SMALL_OBJ_WORK *obj) {
    Small_obj18_mode2_act_tbl[obj->act](obj);
}

extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Actions 0 and 1: the player examines a machine that cannot be used. Shows the message in byte 0xB and lets the
   player go when the camera is still. A player in action 0xB or 0xC (flinch or knockdown) closes the text. */
void Small_obj18_act_message(SMALL_OBJ18_WORK *machine) {
    u8 *player = (u8 *)&Player_work;
    u8 step = machine->step;

    switch (step) {
    case 0:
        Player_action = 0x10;
        Player_action_step = 0;
        machine->step++;
        break;
    case 1:
        MojiTaskExec(0, Moji_script_tbl[machine->message_no], -1);
        machine->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            machine->step = step + 1;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_examine_obj = 0;
            Player_action = 0;
            Player_action_step = 0;
            machine->mode = 1;
            machine->act = 0;
            machine->step = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        machine->mode = 1;
        machine->act = 0;
        machine->step = 0;
    }
}

RODATA_WORDS(Shot26_scale_tbl, "0x02400300, 0x673A0180");
extern s32 D_8008CE00, Life_restore_msg_script, Vending_broken_script, D_8008CE3C;
extern s32 Vending_no_money_script;
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);
s32 Game_money_short_check();
s32 Game_money_add();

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
void Small_obj18_act_buy(void *machineArg) {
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
        if (((s32 (*)(s32))Game_money_short_check)(-0xA) < 0) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Vending_no_money_script, -1);
            machine->step = 0x14;
        } else {
            ((void (*)(s32, s32, s32))Game_money_add)(-0xA, 0, 0);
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
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Life_restore_msg_script, -1);
            ((void (*)(s32, void *))Sound_call2)(0x13F, machine->pos);
            ((void (*)(s32, s32))Pl_life_add)(player->room, 0);
            machine->flags |= 1;
            ((void (*)(s32, s32))Small_obj18_flag_set)(machine->slot, 2);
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
void Small_obj18_break_count(void);
extern s32 D_8008CE00, Life_restore_msg_script, Vending_broken_script, D_8008CE3C;
s32 Pl_arm_busy_check(void *);
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 Small_obj18_blast_offset_tbl[];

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
void Small_obj18_act_struck(Actor_801283B0 *machine) {
    Player_801283B0 *player = (Player_801283B0 *)&Player_work;
    Effect_801283B0 *effect;

    switch (machine->stage) {
    case 0:
        player->hold |= 0x40;
        if (Pl_arm_busy_check(player) == 0) {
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
            Small_obj18_flag_set(machine->who, 1);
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
            MojiTaskExec(0, Life_restore_msg_script, -1);
            Sound_call2(0x13F, (s16 *)&machine->pos);
            Pl_life_add(player->xB0, 0);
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
        effect->x = machine->pos.x + Small_obj18_blast_offset_tbl[machine->facing & 3].x;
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
        MojiTaskExec(0, Vending_broken_script, -1);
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
            Small_obj18_break_count();
        }
        Sce_karma_add(1);
        machine->flags |= 4;
        Small_obj18_flag_set(machine->who, 0);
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
s32 Small_obj18_facing_check(SMALL_OBJ18_WORK *machine, PLAYER_WORK *player) {
    return Vec_facing_check(&machine->x, ((machine->variant << 0xA) - 0x400) & 0xC00, 0x1FF, &player->x, (s32) player->heading, 0x1FF) & 0xFF;
}

/* Sets the step and the talk state from the talk flags when this actor is the one spoken to. Returns 1 when it is. */
#define actor ((u8 *)arg)
/* When the player examines this machine: picks the action and message by byte 0xC (broken, sold out, or for sale)
   and returns 1. */
s32 Small_obj18_examine_try(void *arg) {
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
void Small_obj18_break_count(void) {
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
void Small_obj18_flag_set(s32 machineNo, s32 which) {
    s32 bit;

    if (Game_stage_no == 0x105) {
        bit = (u8)machineNo * 4;
        bit += 0x681;
        Sce_flag_on(bit + (u8)which);
    }
}

/* Entry: runs the mode routine. */
void Small_obj19_main(SMALL_OBJ_WORK *obj) {
    Small_obj19_mode_tbl[obj->mode](obj);
}

extern u8 Small_obj19_examine_box[];
/* Sets up a container that can be examined or hit. For variant 0 the
   placement's word at 0x3E is kept at 0x44 as a story flag that its contents
   need. Loads the model, turns it by byte 0xF and sets at 0x10 the box that
   Pl_examine_check tests. */
void Small_obj19_init(SMALL_OBJ19_WORK *actor) {
    s32 unused[4];

    actor->flags |= 6;
    if (actor->variant == 0) {
        s32 param = actor->param;

        actor->param = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(actor->yaw_steps << 6, actor->rotation);
    actor->color = 0x808080;
    actor->examine_box = Small_obj19_examine_box;
    actor->hit_word = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor->mode++;
}

extern s32 (*Small_obj19_variant_tbl[])();

/* Runs the routine for the variant (container, container without its top, top
   in the air). All but the top also join the solid test and add a hit sphere
   0x2D above the position. */
void Small_obj19_play(SMALL_OBJ19_WORK *obj) {
    ActorVector pos;

    Small_obj19_variant_tbl[obj->variant]();
    if (obj->variant != 2) {
        Obj_solid_add((void *)obj, 7, 0, 0);
        pos = *(ActorVector *)&obj->x;
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj->id, &obj->hit_word, 0x04000000, 0, 0x80);
        obj->hit_word = 0;
    }
}

u8 *Effect_alloc(void);
void Small_obj_free(void *);

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj19_break(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = *(ActorVector *)&obj->x;
        M2C_FIELD(effect, u16 *, 0x3A) = (u16)obj->y - 0x28;
        Small_obj_free(obj);
    }
}

/* Runs the routine for the action byte. */
void Small_obj19_v0_run(SMALL_OBJ19_WORK *obj) {
    D_80114178[obj->act](obj);
}

void Small_obj19_top_spawn(SMALL_OBJ_WORK *arg0);
s32 Small_obj19_contents_check(SMALL_OBJ19_WORK *);

/* Waiting container. Examined: goes to action 1. Hit with bit 0x20000000:
   rocks (action 2) if it has contents, else its top flies off with sound
   0x13D. A hit with bit 31 of the hit words moves it to mode 2, destroyed. */
void Small_obj19_act_wait(SMALL_OBJ19_WORK *obj) {
    s32 hits;

    if (Player_examine_obj == obj) {
        obj->act = 1;
        obj->step = 0;
        return;
    }
    hits = obj->hit_word;
    if (hits & 0x20000000) {
        if (Small_obj19_contents_check(obj) & 0xFF) {
            obj->act = 2;
            return;
        }
        Small_obj19_top_spawn(obj);
        Sound_call2(0x13D, &obj->x);
        return;
    }
    if (hits < 0) {
        obj->act = 0;
        obj->mode++;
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
void Small_obj19_act_examine(SMALL_OBJ19_WORK *obj) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (obj->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            obj->step++;
        }
        break;
    case 1:
        if ((u8)Small_obj19_contents_check(obj)) {
            if (obj->contents == 0) {
                Talk_start(&obj->x, 2, 0, obj->contents_no);
            } else if (obj->contents != 1) {
                if (obj->contents & 0x80) {
                    zenny = (((obj->contents & 0x7F) << 8) | (u8)obj->contents_no) * 10;
                    Text_found_start(0, 1, zenny / 10, 0);
                    Sce_flag_on(obj->taken_flag_no + 0x400);
                } else if (obj->contents_no != -1) {
                    Text_found_start(0, 0, (u8)obj->contents_no, 0);
                    Sce_flag_on(obj->taken_flag_no + 0x400);
                } else {
                    Text_found_start(0, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(0, 2, 0, 0);
        }
        obj->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            obj->act = 0;
            obj->step = 0;
        }
        break;
    }
}

extern s16 Small_obj19_tilt_tbl[];
void func_8007BE08(s32, void *);

/* Rocks the container after a hit: sound 0x13C (not when byte 0xD is 1),
   sixteen frames of tilt from a table with a turn of 0x40 a frame, then for
   byte 0xD 1 the message in byte 0xE, and back to waiting once it closes. */
void Small_obj19_act_rock(FallingPart *obj) {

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
            func_8007BE08((s16)((u16 *)Small_obj19_tilt_tbl)[obj->count & 7] >> 2, obj->matrix);
            RotMatrixY(obj->count << 6, obj->matrix);
            obj->count = (obj->count + 1) & 0x3F;
        } else if (obj->xA == 2) {
            obj->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(obj, s8 *, 0xD) == 1 && M2C_FIELD(obj, s8 *, 0xE) != -1) {
            Talk_start((u8 *)obj + 0x38, 2, 0, M2C_FIELD(obj, s8 *, 0xE));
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
void Small_obj19_top_spawn(SMALL_OBJ_WORK *obj) {
    SMALL_OBJ_WORK *self = obj;
    SMALL_OBJ_WORK *top = Small_obj_alloc();

    if (top != NULL) {
        top->flags = self->flags;
        top->variant = 2;
        top->kind = self->kind;
        *(ActorVector *)&top->x = *(ActorVector *)&self->x;
        top->y = (u16)self->y - 0x50;
        top->act = 0;
        top->xB = 0;
        M2C_FIELD(top, u8 **, 0x44) = self;
        Obj_model_set((s32)top, (s32)(&top->variant));
        self->variant = 1;
        Obj_model_set((s32)self, (s32)(&self->variant));
        self->rotation[0] = 0x1000;
        self->rotation[1] = 0;
        self->rotation[2] = 0x1000;
        self->rotation[3] = 0;
        self->rotation[4] = 0x1000;
        M2C_FIELD(self, s32 *, 0x2C) = 0;
        M2C_FIELD(self, s32 *, 0x30) = 0;
        M2C_FIELD(self, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)self)[0xF] << 6, self->rotation);
        self->act = 0;
    }
}

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_80109754;

/* Variant 1, the container without its top: rebuilds its matrix from byte
   0xB, a tilt from a table and a turn of 0x40 for each count. The flying top
   advances the count. */
void Small_obj19_open_move(void *obj) {
    Actor_80109754 *self = obj;
    extern s16 Small_obj19_tilt_tbl[];

    self->m[0] = 0x1000;
    self->m[1] = 0;
    self->m[2] = 0x1000;
    self->m[3] = 0;
    self->m[4] = 0x1000;
    self->t[0] = 0;
    self->t[1] = 0;
    self->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(Small_obj19_tilt_tbl[self->facing & 7] >> 2, self->m);
    ((void (*)(s32, void *))RotMatrixY)(self->facing << 6, self->m);
}

extern s16 Small_obj19_tilt_tbl[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void Small_obj19_actor_spawn(SMALL_OBJ_WORK *);

/* The top in the air: rises, falls back and, at 0x50 above the container,
   turns the container back into variant 0 and frees itself. A container with
   byte 0xD 1 and byte 0xE 0x10 also throws out three actors at the start. */
void Small_obj19_top_move(FallingPart *top) {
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
            Small_obj19_actor_spawn(box);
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
            func_8007BE08(Small_obj19_tilt_tbl[box->count & 7], top->matrix);
            RotMatrixY(((s8 *)top)[0xF] << 6, top->matrix);
            box->count++;
        }
        break;
    }
}

/* Says whether the container has something to give: not for byte 0xD 1 with
   byte 0xE 0x10, not while the story flag at 0x44 is clear, not once flag
   0x400 plus byte 0xC is set, and not when byte 0xE is -1. */
s32 Small_obj19_contents_check(SMALL_OBJ19_WORK *obj) {
    u32 contents_key = *(u32 *)&obj->taken_flag_no & 0xFFFF00;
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
void Small_obj19_actor_spawn(SMALL_OBJ_WORK *obj) {
    SMALL_OBJ_WORK *bytes = (u8 *)obj;
    OBJ_WORK *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece->flags = 1;
            piece->kind = 0x10;
            piece->x4 = 1;
            *(ActorVector *)&piece->x = *(ActorVector *)&bytes->x;
            piece->heading = i * 0x600;
            piece->x_fixed = piece->x << 16;
            piece->y_fixed = piece->y << 16;
            piece->z_fixed = piece->z << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*Small_obj1C_mode_tbl[])();

/* A second kind of container: joins the solid test, runs the mode and adds a
   hit sphere of radius 0x32 0x2D above its position. */
void Small_obj1C_main(UpdateActor *obj) {
    ActorVector center;

    Obj_solid_add(obj, 7, 0, 0);
    Small_obj1C_mode_tbl[obj->routine](obj);
    center = *(ActorVector *)&obj->prevFixed.y;
    center.y -= 0x2D;
    Hit_sphere_add(&center, 0x32, 0, 0x8000, obj->x1, obj->pad48, 0x04000000, 0, 0x80);
    *(s32 *)obj->pad48 = 0;
}

extern u8 Small_obj1C_examine_box[];
/* Keeps the placement's word at 0x3E at 0x44 as a story flag that the
   contents need, loads the model, turns it in quarter turns by byte 0xF and
   sets at 0x10 the box that Pl_examine_check tests. */
void Small_obj1C_init(SMALL_OBJ1C_WORK *obj) {
    s32 unused[4];
    u8 flags = obj->flags;
    s32 need_flag = obj->param;

    obj->param = 0;
    obj->flags = flags | 6;
    obj->need_flag = need_flag;
    Obj_model_set((s32) obj, (s32) (&obj->variant));
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    M2C_FIELD(obj, s32 *, 0x2C) = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    obj->color = 0x808080;
    obj->examine_box = Small_obj1C_examine_box;
    obj->hit_word = 0;
    M2C_FIELD(obj, s32 *, 0x4C) = 0;
    obj->mode++;
}

/* Examined: moves to mode 2. A hit with bit 31 of the hit words moves it to
   mode 3, destroyed. */
void Small_obj1C_play(SMALL_OBJ1C_WORK *obj) {
    if (Player_examine_obj == obj) {
        obj->mode++;
    }
    if (obj->hit_word < 0) {
        obj->mode = 3U;
    }
}

s32 Pl_control_take_try(void *);
void Pl_control_return(void *);
void Text_found_start(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 Small_obj1C_contents_check(SMALL_OBJ1C_WORK *);

/* Examine: takes hold of the player, shows the message for the contents (or
   that there is none), then releases the player and goes back to mode 1. Only
   zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void Small_obj1C_examine(TreasureEvent *obj) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (obj->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            obj->step++;
        }
        break;
    case 1:
        if ((u8)Small_obj1C_contents_check(obj)) {
            if (obj->contents == 0) {
                Talk_start(&obj->pos, 2, 0, obj->amount);
            } else if (obj->contents != 1) {
                if (obj->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((obj->contents & 0x7F) << 8) | (u8)obj->amount) * 10;
                    Text_found_start(1, 1, zenny / 10, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else if (obj->amount != -1) {
                    Text_found_start(1, 0, (u8)obj->amount, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else {
                    Text_found_start(1, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(1, 2, 0, 0);
        }
        obj->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            player->x184 = 0;
            player->flags |= 2;
            obj->routine = 1;
            obj->step = 0;
        }
        break;
    }
}

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj1C_break(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = *(ActorVector *)&obj->x;
        M2C_FIELD(effect, u16 *, 0x3A) = (u16)obj->y - 0x28;
        Small_obj_free(obj);
    }
}

/* Says whether this container has something to give: the story flag at 0x44,
   if any, is set, flag 0x400 plus byte 0xC is clear and byte 0xE is not -1. */
s32 Small_obj1C_contents_check(SMALL_OBJ1C_WORK *obj) {

    if (obj->need_flag != 0) {
        if (Sce_flag_test(obj->need_flag) == 0) {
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
void Small_obj1D_main(SMALL_OBJ_WORK *obj) {
    Small_obj1D_mode_tbl[obj->mode](obj);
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
    extern Group_80129ACC Small_obj1D_set_tbl[];
    extern u8 Shot_pool[];
    extern void *Small_obj1D_car_tbl[];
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
        for (i = 0; i < Small_obj1D_set_tbl[controller->kind].count; i++) {
            car = ((Actor_80129ACC *(*)(void))Shot_alloc)();
            if (car != 0) {
                car->flags = 5;
                car->type = 4;
                car->group = controller->kind;
                car->member = i;
                ((u8 *)(i + (s32)controller))[0x14] = (u32)((u8 *)car - (u8 *)Shot_pool) / 0x10C;
                Small_obj1D_car_tbl[i] = car;
            }
        }
        controller->routine++;
    }
}

void Small_obj1D_slots_unpack();
void Small_obj1D_cars_wait_update(s32 arg0);
void Small_obj1D_cars_speed_limit_set(s32 arg0);

/* One frame for the set of cars: unpack the slot numbers, run the distance and right-of-way checks, then set each
   car's speed. */
void Small_obj1D_play(s32 controller) {
    Small_obj1D_slots_unpack();
    Small_obj1D_cars_wait_update(controller);
    Small_obj1D_cars_speed_limit_set(controller);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("Small_obj1D_set_tbl");
extern void *Small_obj1D_car_tbl[];

/* Gives back every car of the set, then the controller. */
void Small_obj1D_free(u8 *controller) {
    s16 i;

    for (i = 0; i < groups80129D1C[controller[3]].count; i++) {
        Shot_free(Small_obj1D_car_tbl[i]);
    }
    Small_obj_free(controller);
}

/* Does nothing. */
void Small_obj1D_mode3(EVE_WORK *work) {
}

extern u8 Small_obj1D_slot_list[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("Small_obj1D_set_tbl");

/* Copies the set's slot numbers, packed four to a word from 0x14 of the controller, into the byte list Small_obj1D_slot_list. */
void Small_obj1D_slots_unpack(u8 *controller)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(controller + 0x14 + (i >> 2) * 4);
            Small_obj1D_slot_list[i] = word;
        } else {
            Small_obj1D_slot_list[i] = word >> ((i & 3) << 3);
        }
    }
}

#include "stage_group_body_80129e84.h"
#include "stage_w3_group.h"
extern GroupMember Shot_pool[];
void Small_obj1D_car_gap_set(void *arg, void *arg2);
s16 Small_obj1D_way_clear_check();

/* For each car of the set: compares it with every other one for the distance ahead (which sets 0x2 and 0x4
 * of its flags). A waiting car (bit 0x20) goes on once the way has tested clear for 16 frames; with bit 0x40
 * it first runs down its wait timer and then needs only one clear frame. */
void Small_obj1D_cars_wait_update(s32 controllerArg) {
    u8 *controller = (u8 *)controllerArg;
    GroupView80129E84 *member;
    GroupBody80129E84 *body;
    s16 i;
    s16 j;
    s16 clear = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        member = (GroupView80129E84 *)&Shot_pool[Small_obj1D_slot_list[i]];
        member->body.flags &= 0xF9;
        body = &member->body;
        for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
            if (i != j) {
                Small_obj1D_car_gap_set(member, &Shot_pool[Small_obj1D_slot_list[j]]);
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
                    clear = Small_obj1D_way_clear_check(member, &Shot_pool[Small_obj1D_slot_list[j]]);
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
void Small_obj1D_car_gap_set(void *carArg, void *otherArg) {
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

s32 Small_obj1D_strip_miss_check(s16 *box, s16 side, s16 gap, s16 slack);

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
    ((s16 (*)(s16 *, s32, s32, s32))Small_obj1D_strip_miss_check)(box, side, gap, slack)

/* Returns 1 when the way is clear: none of the squares named by the bits of the current route step holds the other
   car. The squares are placed from this car's square, one on when it heads in direction 3 or 2. */
s16 Small_obj1D_way_clear_check(u8 *carArg, u8 *otherArg) {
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
s32 Small_obj1D_strip_miss_check(s16 *box, s16 side, s16 gap, s16 slack) {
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
extern GroupInfo Small_obj1D_set_tbl[];
extern GroupMember Shot_pool[];
void Small_obj1D_car_speed_limit_set(GroupMember *member);

/* Sets the speed limit of every car of the set. */
void Small_obj1D_cars_speed_limit_set(s32 controller) {
    s16 i;

    for (i = 0; i < Small_obj1D_set_tbl[((u8 *)controller)[3]].count; i++) {
        Small_obj1D_car_speed_limit_set(&Shot_pool[Small_obj1D_slot_list[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Sets a car's speed limit (0xDC). Told to stop (bit 0x10) the limit is 0, and once the car stands it becomes a
   waiting car; the top three bits of the route step give a wait of 15, 30 or 240 frames. With no car ahead it takes
   0x140 (bit 1) or the cruise speed of its row. */
void Small_obj1D_car_speed_limit_set(GroupMember *member) {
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
void Small_obj1F_under_owner_run(SMALL_OBJ_WORK *actor) {
    s32 scale[4];
    ActorVector rot;
    u8 *owner;

    if (*M2C_FIELD(actor, s8 **, 0x44) == 0) {
        Small_obj_free(actor);
    } else {
        switch (actor->mode) {
        case 0:
            actor->flags |= 6;
            Obj_model_set((s32)actor, (s32)(&actor->variant));
            actor->color = 0x808080;
            actor->mode++;
        case 1:
            owner = M2C_FIELD(actor, u8 **, 0x44);
            rot = *(ActorVector *)(owner + 0x54);
            rot.x = 0;
            rot.z = 0;
            RotMatrixYXZ(&rot, actor->rotation);
            scale[0] = 0x600;
            if (owner[3]) scale[1] = 0x400; else scale[1] = 0x200;
            scale[2] = 0x600;
            ScaleMatrix(&actor->rotation[0], scale);
            *(ActorVector *)&actor->x = *(ActorVector *)(owner + 0x14);
            actor->y = -1;
            break;
        }
    }
}

#include "stage_vec_10ffb0.h"

/* Small object 0x1F, variant 1: a model set once at x 0, z 0x200 on the floor. Freed while Scene_step
   is 0xB. */
void Small_obj1F_fixed_run(SMALL_OBJ_WORK *actor) {
    s32 scale[4];
    SVec10FFB0 turn;

    if (Scene_step == 0xB) {
        Small_obj_free(actor);
    } else if (actor->mode == 0) {
        actor->flags |= 6;
        Obj_model_set((s32)actor, (s32)(&actor->variant));
        actor->color = 0x808080;
        turn.x = 0;
        turn.y = 0;
        turn.z = 0;
        RotMatrixYXZ(&turn, actor->rotation);
        scale[2] = scale[1] = scale[0] = 0x200;
        ScaleMatrix(&actor->rotation[0], scale);
        actor->y = -1;
        actor->x = 0;
        actor->z = 0x200;
        actor->mode++;
    }
}

/* Runs the routine for the variant byte. */
void Small_obj1F_main(SMALL_OBJ_WORK *obj) {
    Small_obj1F_variant_tbl[obj->variant](obj);
}

/* Puts the player in scripted mode at the place x y z facing the given heading. */
void Small_obj33_player_place(s16 x, s16 y, s16 z, s16 heading) {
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
extern Group_80110150 Small_obj33_balloon_tbl[];
extern s32 Small_obj33_rank;

/* Makes the balloons of the current rank from its spot table: colour and size from the spot, a random
   height and speed, and the caller's id as their owner. */
M2C_UNK Small_obj33_balloon_spawn(void *game) {
    Group_80110150 *group = &Small_obj33_balloon_tbl[Small_obj33_rank];
    Spot_80110150 *spot = group->spots;
    SHOT_WORK *balloon;
    s32 angle;
    s32 i;

    for (i = 0; i < group->count; i++, spot++) {
        balloon = Shot_alloc();
        if (balloon != NULL) {
            balloon->flags = 1;
            balloon->kind = 0x26;
            balloon->xC = spot->kind;
            balloon->xD = spot->variant;
            balloon->xE = 0;
            balloon->xF = ((u8 *)game)[1];
            balloon->x = spot->x;
            balloon->z = spot->z;
            if ((s8)balloon->xC != 0) {
                balloon->y = -(((rand() & 0xF) + 1) * 7 + 0x78);
                M2C_FIELD(balloon, s32 *, 0xCC) = (rand() & 3) * 10 + 0x64;
            } else {
                balloon->y = -(((rand() & 0xF) + 1) * 5 + 0x78);
                M2C_FIELD(balloon, s32 *, 0xCC) = (rand() & 3) * 10 + 0x32;
            }
            angle = rand() & 0xF00;
            balloon->speed_x = (u32)(rsin(angle) * M2C_FIELD(balloon, s32 *, 0xCC)) >> 12;
            balloon->speed_z = (u32)(rcos(angle) * M2C_FIELD(balloon, s32 *, 0xCC)) >> 12;
        }
    }
}

#include "stage_w6_rank.h"

/* Puts a time into the table of three best (lower is better), moving names down with it. Returns the
   place 0 to 2, or 3 if it does not get in; the new entry's name is not written here. */
s32 Small_obj33_best_time_insert(W6Rank110314 *ranks, u32 score) {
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

extern s32 Small_obj33_prize_tbl[][2];
extern s32 Small_obj33_prize_base;
extern s32 Small_obj33_bonus_time_limit;

/* Sets the zenny the win message pays: by rank from the prize table, and for rank 3 the base prize
   plus the square of the half seconds (15 frames) under the time limit. */
void Small_obj33_prize_set(u8 *actor)
{
    s32 prize;
    s32 margin;

    if (Small_obj33_rank == 3) {
        margin = (u32)(Small_obj33_bonus_time_limit - (*(s32 *)(actor + 0x48) & ~3)) / 15;
        prize = Small_obj33_prize_base;
        prize += margin * margin;
    } else {
        prize = Small_obj33_prize_tbl[Small_obj33_rank][0];
    }
    ((void (*)(s32, u8 *))Text_arg_money_set)(prize, actor);
}

#include "stage_limit_80110434.h"
extern Limit80110434 Small_obj33_time_limit_tbl[];

/* Balloon game over test: returns 1 when the time has reached the rank's limit or no live balloon of
   colour not 0 is left. */
s32 Small_obj33_end_check(u8 *actor) {
    Member80110434 *balloon;
    s32 i;

    if (*(u32 *)(actor + 0x48) >= Small_obj33_time_limit_tbl[Small_obj33_rank].limit) {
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
M2C_UNK Small_obj33_balloon_spawn(void *);
extern u8 Sound_fade_bits;

/* Start of the balloon game: once the player can be taken over, makes the balloons and places the
   player; after the fades, starts the music and the announcer's first message. */
void Small_obj33_init(SMALL_OBJ_WORK *game) {
    u8 step;

    step = game->act;
    switch (step) {                              /* irregular */
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Small_obj33_balloon_spawn(game);
            Sound_fade_request(0x10);
            Small_obj33_player_place(0, -1, 0x300, 0);
            game->act++;
            return;
        }
        return;
    case 1:
        if ((Screen_fade_state == 0) && (Sound_fade_bits == 0)) {
            Sound_call(0x21, 1, 0);
            MojiTaskExec2(0, 0xD);
            game->act = 0U;
            game->mode++;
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
    extern s16 Sound_cd_volume;
    extern u8 Small_obj33_place;
    void Obj_work_flag_change();
    s32 Sound_seq_playing_check();
    M2C_UNK Cd_xa_play();
    M2C_UNK Moji_task_kill();
    M2C_UNK Text_arg_item_set();
    M2C_UNK Text_arg_time_set();
    M2C_UNK Text_arg_index_set();
    Game_801105AC *game = arg;
    s32 slot = 0; /* first message task: its answer is read in case 6 */

    switch (game->step) {
    case 0:
        if (!TALKING_801105AC) {
            Sound_fade_request(0x10);
            MojiTaskExec2(0, Small_obj33_rank + 0x16);
            game->step++;
        }
        break;
    case 1:
        if (!TALKING_801105AC && Sound_fade_bits == 0) {
            Pl_control_return(&Player_work);
            Sound_call2(0x16D, ((Player_801105AC *)&Player_work)->pos);
            Sound_cd_volume = 0x50;
            Cd_xa_play(0x2001000E);
            game->score = 0;
            game->xC = 0;
            MojiTaskExec2(2, 0x1A);
            MojiTaskExec2(3, Small_obj33_rank + 0x28);
            game->step++;
        }
        break;
    case 2:
        if ((Small_obj33_end_check((u8 *)game) & 0xFF) == 0) {
            game->score++;
        } else {
            game->step++;
        }
        break;
    case 3:
        if (Pl_control_take_try(&Player_work) != 0) {
            Sound_call2(0x16D, ((Player_801105AC *)&Player_work)->pos);
            Sound_fade_request(0x40);
            Moji_task_kill(2);
            Moji_task_kill(3);
            if (game->score >= Small_obj33_time_limit_tbl[Small_obj33_rank].limit) {
                MojiTaskExec2(0, 0x20);
            } else {
                MojiTaskExec2(0, 0x1F);
            }
            game->step++;
        }
        break;
    case 4:
        if (!TALKING_801105AC && Sound_fade_bits == 0) {
            if (game->score >= Small_obj33_time_limit_tbl[((Rank_801105AC *)&Small_obj33_rank)->value].limit) {
                MojiTaskExec2(0, 0x10);
                Sound_call(0x22, 1, 0);
                Small_obj33_place = 0xFF;
            } else {
                Sce_karma_add(7);
                if (Sce_flag_test(0x315) == 0) {
                    if (((Rank_801105AC *)&Small_obj33_rank)->value == 3) {
                        Text_arg_item_set(0x5C);
                        MojiTaskExec2(0, 0x12);
                        Sce_flag_on(0x315);
                        Sound_call(0x23, 1, 0);
                    } else {
                        Small_obj33_prize_set((u8 *)game);
                        MojiTaskExec2(0, 0x11);
                        Sound_call(0x23, 1, 0);
                    }
                    Small_obj33_place = 0xFF;
                } else {
                    Small_obj33_place = Small_obj33_best_time_insert((W6Rank110314 *)((u8 *)&Small_obj33_rank - 0xC), game->score);
                    if (Small_obj33_place == 0) {
                        Small_obj33_prize_set((u8 *)game);
                        MojiTaskExec2(0, 0x13);
                        Sound_call(0x24, 1, 0);
                        Sound_call2(0x16E, (s16 *)&Player_pos);
                    } else {
                        Small_obj33_prize_set((u8 *)game);
                        MojiTaskExec2(0, 0x11);
                        Sound_call(0x23, 1, 0);
                    }
                }
                if (((Rank_801105AC *)&Small_obj33_rank)->value < 3) {
                    ((Rank_801105AC *)&Small_obj33_rank)->value++;
                }
            }
            game->step++;
        }
        break;
    case 5:
        if (!TALKING_801105AC) {
            if (Small_obj33_place < 3) {
                Text_arg_index_set(Small_obj33_place + 0xC);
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
        Small_obj33_balloon_spawn(game);
        Small_obj33_player_place(0, -1, 0x300, 0);
        Screen_fade_start(1);
        game->step++;
        break;
    case 9:
        if (Screen_fade_state == 0) {
            game->step = 0;
        }
        break;
    }
    Text_arg_time_set(game->score);
}
#undef TALKING_801105AC

extern s16 Sound_cd_volume;

/* Leaving the game: shows the closing message, asks for the change to stage 8 area 2, and when that is
   under way releases the player and frees itself. */
void Small_obj33_leave(SMALL_OBJ_WORK *actor) {
    u8 mode;
    u8 step = actor->act;
    s8 state;

    switch (step) {
    case 0:
        MojiTaskExec2(0, 0x15);
        actor->act++;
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
            actor->act++;
        }
        break;
    case 2:
        do { state = Area_change_state; } while (0);
        if (state == step) {
            Area_change_state++;
            Pl_control_return(&Player_work);
            Sound_cd_volume = 0x7F;
            Small_obj_free(actor);
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Small_obj33_main(SMALL_OBJ_WORK *obj) {
    Small_obj33_mode_tbl[obj->mode](obj);
}

extern s32 (*Small_obj39_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj39_main(SMALL_OBJ_WORK *bomb) {
    Small_obj39_mode_tbl[bomb->mode]();
    M2C_FIELD(bomb, s32 *, 0x48) = 0;
}

extern u8 Small_obj39_examine_box[];

/* Sets up a fixed object turned by quarter turns (byte 0xF), with its matrix, light and box. */
void Small_obj39_init(SMALL_OBJ_WORK *actor) {
    s32 unused[4];

    actor->flags |= 6;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY((s8)actor->xF << 10, actor->rotation);
    actor->color = 0x808080;
    actor->examine_box = Small_obj39_examine_box;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor->mode++;
}

M2C_UNK Hit_sphere_add(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8 *, s32, s32, s32);

/* Queues the object for the test against solid objects, refuses being the examine target and adds its
   hit sphere for this frame. */
void Small_obj39_play(UpdateActor *object) {
    Obj_solid_add(object, 7, 0, 0);
    if (Player_examine_obj == object) {
        Player_examine_obj = NULL;
    }
    Hit_sphere_add(&object->prevFixed.y, 0x28, 0, 0x8000, (s32) object->x1, object->pad48, 0x04000000, 0, 0x80);
}

extern void (*Effect0B_particle_tbl[])();
extern void (*Effect0B_emitter_tbl[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(EFFECT0B_WORK *work) {
    void (*handler)();

    if (work->is_particle == 0) {
        handler = Effect0B_emitter_tbl[work->variant];
    } else {
        handler = Effect0B_particle_tbl[work->variant];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void Effect0B_var0_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *particle;

    if (emitter->act < 7) {
        if (!(emitter->act & 3)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = 8;
                particle->z = (u16)emitter->z;
                particle->x = (u16)emitter->x;
                particle->y = (u16)emitter->y;
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 1) + 1;
            }
        }
        emitter->act += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

s32 Effect_free(void *);

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void Effect0B_var0_move(EFFECT0B_WORK *particle) {
    if ((s8)((u8 *)particle)[0xE] > 0) {
        if ((s8)((u8 *)particle)[0xE] % 3 == 0) {
            if (particle->sprite_u < 0x80) {
                particle->sprite_u += 0x20;
            }
        }
        particle->x += rand() & 1;
        particle->z += rand() & 1;
        if (!((u8)particle->life_left & 1)) {
            *(u16 *)&particle->y = (u16)((u16)particle->y - 2) - (rand() & 1);
        } else {
            *(u16 *)&particle->y = (u16)((u16)particle->y - 1) - (rand() & 1);
        }
        if (!((u8)particle->life_left & 1)) {
            particle->sprite_size += 1;
        }
        particle->sprite_color += 0xFFFDFDFE;
        particle->life_left--;
    } else {
        Effect_free(particle);
    }
}

/* Variant 1 emitter: while its counter (byte 9) is a multiple of 16 it adds a particle a few
 * units off its position each frame; the counter rises by 0 to 3 and it frees itself at 0x30. */
void Effect0B_var1_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *particle;

    if (emitter->act < 0x30) {
        if (!(emitter->act & 0xF)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = 0x10;
                particle->z = (u16)emitter->z + (rand() & 3);
                particle->x = (u16)emitter->x + (rand() & 3);
                particle->y = (u16)emitter->y + (rand() & 3);
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 1) + 2;
            }
        }
        emitter->act += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 1 particle: as the variant 0 one (rise, drift, grow, darken, free at the end of its
 * life) but it moves to the next picture (u in byte 0x22) only every sixth frame. */
void Effect0B_var1_move(void *particle) {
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
void Effect0B_var2_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *particle;

    if ((s8)emitter->xF == 1) {
        if (!(emitter->act & 7)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = 0x40 - (rand() & 0xF);
                particle->xF = emitter->xF;
                particle->x = (u16)emitter->x - (rand() & 0x7F);
                particle->z = (u16)emitter->z - (rand() & 0x7F);
                particle->y = (u16)emitter->y;
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 0x3F) + 0xDC;
            }
        }
        emitter->act += rand() & 3;
    }
}

/* Variant 2 particle: rises 10 to 17 units a frame, drifts down x and z, grows and darkens;
 * frees itself when its life (byte 0xE) runs out. */
void Effect0B_var2_move(EFFECT0B_WORK *particle) {
    s32 r;
    u16 y;

    if (particle->life_left > 0) {
        particle->x -= rand() & 7;
        particle->z -= rand() & 7;
        r = rand() & 7;
        y = (u16)particle->y - 0xA;
        particle->y = y - r;
        particle->life_left--;
        particle->sprite_size += 2;
        particle->sprite_color += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Variant 3 emitter: like the variant 0 one, but its particles are large, spread up to 0x3F
 * units and take their life and rising speed from the emitter's bytes 0xE and 0xF. */
void Effect0B_var3_emit(EFFECT0B_WORK *emitter) {
    EFFECT_WORK *particle;

    if (emitter->act < 7) {
        if (!(emitter->act & 3)) {
            particle = (u8 *)Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = (u8)emitter->life_left - (rand() & 0xF);
                particle->xF = emitter->xF;
                particle->x = (u16)emitter->x - (rand() & 0x3F);
                particle->z = (u16)emitter->z - (rand() & 0x3F);
                particle->y = (u16)emitter->y;
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 0x1F) + 0xA0;
            }
        }
        emitter->act += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

#include "stage_fading_spark.h"

/* Variant 3 particle: rises by its speed plus 0 to 3, drifts down x and z, grows and darkens;
 * frees itself when its life runs out. */
void Effect0B_var3_move(FadingSpark *particle) {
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
void Eve_work04_main(EVE_OBJ_WORK *obj) {
    Eve_work04_mode_tbl[obj->mode](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *Eve_work04_palette_tbl[];

/* Starts the palette animation chosen by byte 3, the variant. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = Eve_work04_palette_tbl[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (Palette_anim_next(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 Palette_anim_next(PaletteAnim *anim);
void Eve_work04_palette_write(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && Palette_anim_next(work)) {
        Close_EVE_WORK(work);
    }
    Eve_work04_palette_write((PaletteAnim *)work);
}

extern PaletteTarget Eve_work04_range_tbl[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void Eve_work04_palette_write(PaletteAnim *anim) {
    s32 first = Eve_work04_range_tbl[anim->kind].first;
    u16 blend = Eve_work04_range_tbl[anim->kind].blend;
    s32 count = Eve_work04_range_tbl[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 Palette_anim_next(PaletteAnim *anim) {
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
void Eve_work0F_main(EVE_OBJ_WORK *obj) {
    Eve_work0F_mode_tbl[obj->mode](obj);
}

extern u8 Eve_work0F_anim0_frame_tbl;
extern u8 Eve_work0F_anim1_frame_tbl[];
extern u8 Eve_work0F_anim2_frame_tbl[];
extern u8 Eve_work0F_anim3_frame_tbl[];
extern u8 Eve_work0F_anim4_frame_tbl[];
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
    eve[0x19] = Eve_work0F_anim0_frame_tbl;
    eve[0x1A] = Eve_work0F_anim1_frame_tbl[eve[0x15] * 2];
    eve[0x1B] = Eve_work0F_anim2_frame_tbl[eve[0x16] * 2];
    eve[0x1C] = Eve_work0F_anim3_frame_tbl[eve[0x17] * 2];
    eve[0x1D] = Eve_work0F_anim4_frame_tbl[eve[0x18] * 2];
    eve[8]++;
}

#include "stage_st03_track.h"
extern St03TrackStep Eve_work0F_anim_tbl[][29];
extern u8 Eve_work0F_u_tbl[][4];
extern u8 Eve_work0F_u1_tbl[][4];
extern u8 Eve_work0F_u2_tbl[][4];
extern u8 Eve_work0F_u3_tbl[][4];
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
            if (Eve_work0F_anim_tbl[i][++track[0x14]].frame == 0xFF) {
                track[0x14] = 0;
            }
            track[0x19] = Eve_work0F_anim_tbl[i][track[0x14]].time;
            Quad_uv_get(rect, work.data, i);
            rect[0] = Eve_work0F_u_tbl[i][0] + Eve_work0F_anim_tbl[i][track[0x14]].frame * 0x30;
            rect[2] = Eve_work0F_u1_tbl[i][0] + Eve_work0F_anim_tbl[i][track[0x14]].frame * 0x30;
            rect[4] = Eve_work0F_u2_tbl[i][0] + Eve_work0F_anim_tbl[i][track[0x14]].frame * 0x30;
            rect[6] = Eve_work0F_u3_tbl[i][0] + Eve_work0F_anim_tbl[i][track[0x14]].frame * 0x30;
            Quad_uv_set(work.data, i, rect);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work12_main(EVE_OBJ_WORK *obj) {
    Eve_work12_mode_tbl[obj->mode](obj);
}

extern u8 Eve_work12_anim0_frame_tbl;
extern u8 Eve_work12_anim1_frame_tbl[];
extern u8 Eve_work12_u1_tbl[];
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
    eve[0x16] = Eve_work12_anim0_frame_tbl;
    eve[0x17] = Eve_work12_anim1_frame_tbl[eve[0x15] * 2];
    eve[0x18] = Eve_work12_u1_tbl[eve[0x16] * 2];
    eve[0x19] = D_80118533[eve[0x17] * 2];
    eve[0x1a] = D_8011856D[eve[0x18] * 2];
    eve[8]++;
}

#include "stage_track_111e3c.h"
extern Step111E3C Eve_work12_anim_tbl[][29];
extern u8 Eve_work12_u0_tbl[];
extern u8 Eve_work12_u2_tbl[];
extern u8 Eve_work12_u3_tbl[];
extern u8 Eve_work12_v0_tbl[];
extern u8 Eve_work12_v1_tbl[];
extern u8 Eve_work12_v2_tbl[];
extern u8 Eve_work12_v3_tbl[];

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
            if (Eve_work12_anim_tbl[i][++track[0x14]].frame == 0xFF) {
                track[0x14] = 0;
            }
            track[0x16] = Eve_work12_anim_tbl[i][track[0x14]].time;
            Model_quads_get(&work, *(void **)(eve + 0x1C), 0, 5);
            Quad_uv_get(rect, work.data, i);
            frame = Eve_work12_anim_tbl[i][track[0x14]].frame;
            frame <<= 16;
            rect[0] = Eve_work12_u0_tbl[i * 4] + (frame >> 10);
            rect[2] = Eve_work12_u1_tbl[i * 4] + (frame >> 10);
            rect[4] = Eve_work12_u2_tbl[i * 4] + (frame >> 10);
            rect[6] = Eve_work12_u3_tbl[i * 4] + (frame >> 10);
            rect[1] = Eve_work12_v0_tbl[i * 4] + (frame >> 18) * 48;
            rect[3] = Eve_work12_v1_tbl[i * 4] + (frame >> 18) * 48;
            rect[5] = Eve_work12_v2_tbl[i * 4] + (frame >> 18) * 48;
            rect[7] = Eve_work12_v3_tbl[i * 4] + (frame >> 18) * 48;
            Quad_uv_set(work.data, i, rect);
        }
    }
}

