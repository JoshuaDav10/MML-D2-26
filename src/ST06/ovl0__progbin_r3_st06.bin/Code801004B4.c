#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene0F_step_tbl[])(u8 *);
extern void (*Scene10_step_tbl[])(u8 *);
extern void (*Scene12_step_tbl[])(u8 *);
extern void (*D_801245F0[])(u8 *);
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
extern void (*Actor05_r5_v0_mode_tbl[])(u8 *);
extern void (*Actor05_r5_v1_mode_tbl[])(u8 *);
extern void (*D_80125164[])(u8 *);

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
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern u8 Area_change_pos_from_list;
extern u8 Player_weapon_mode;
extern s32 D_80121EE4[];
extern s32 D_801220A0[];
extern s32 D_80122208[];
extern s32 D_80122220[][10];
extern u8 D_80122310[][8];
extern s32 D_801224F0[];
extern StageAreaPicture Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(s32, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void St06_exit_locks_set(void);

/* Sets the area up: background, the area grid record in the scratchpad, the
   player's weapon mode (1 only in area 2 at story phase 0), the table at
   0x1F800050, the area's objects and block looks, then the exit locks. */
void Stage_area_enter(void) {
    s8 *areaNo = &Game_area_no;
    s32 area;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 buffer = 0x8015C000;

    Bg_init(D_80121EE4[*areaNo]);
    area = *areaNo;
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
    scratch->address = buffer;
    scratch->image = image;
    if (Game_story_phase == 0 && area == 2) {
        Player_weapon_mode = 1;
    } else {
        Player_weapon_mode = 0;
    }
    areaNo = &Game_area_no;
    *(s32 *)0x1F800050 = D_80122208[*areaNo];
    Obj_list_create(D_801220A0[*areaNo], *(s8 *)&Area_change_pos_from_list);
    Area_look_load(D_80122310[D_801224F0[*areaNo]], D_80122220[*areaNo]);
    Area_map_set(0);
    St06_exit_locks_set();
}

extern u8 D_801226A4[];
extern u8 D_801226AC[][8];
extern s8 Sce_area_step;
s32 Sce_flag_test(M2C_UNK);
void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(u8 *, u8 *);

/* Empties the scene actor slots, sets the exit locks for the story phase (at phase
   0, another list once story flag 1 or else 2 is set) and puts the area routine
   back at step 0. */
void St06_exit_locks_set(void) {
    u8 *exits;
    s8 *phase;

    Sce_actor_tbl_clear();
    exits = D_801226A4;
    phase = &Game_story_phase;
    Sce_exit_lock_set_list(exits, D_801226AC[*phase]);
    if (*phase == 0) {
        if (Sce_flag_test(1) != 0) {
            Sce_exit_lock_set_list(exits, D_801226AC[13]);
        } else if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(exits, D_801226AC[12]);
        }
    }
    *(s32 *)&Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_80122650[])();
extern s32 *D_80122610[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_80122650[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_80122610[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

extern u8 Scene_step;
extern u8 *D_8012BE94;
extern u8 *D_8012BE98;

/* Area routine; byte 4 of the record is its step. Flag 0x47 set: spawns actor set 1. Else flag 2 set:
 * starts scene 0x62 and sets 0x47. Else spawns actor set 0, puts the actors of its slots 3 and 4 back to
 * mode 0 in routine 3 (variants 1 and 0), then starts scene 0xD when flag 0x605 comes on. */
void St06_area0_phase0_run(u8 *work) {
    u8 *listed;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x47) != 0) {
            Sce_actor_set_spawn(1);
            work[4] = 0xFF;
        } else if (Sce_flag_test(2) != 0) {
            Sce_event_start(0x62);
            Sce_flag_on(0x47);
            work[4] = 0xFF;
        } else {
            Sce_actor_set_spawn(0);
            work[4] = 1;
        }
        break;
    case 1:
        listed = D_8012BE94;
        listed[3] = 1;
        listed[4] = 3;
        *(s32 *)(listed + 8) = 0;
        *(s32 *)(listed + 0xC) = 0;
        listed = D_8012BE98;
        listed[4] = 3;
        listed[3] = 0;
        *(s32 *)(listed + 8) = 0;
        *(s32 *)(listed + 0xC) = 0;
        work[4] = 2;
        break;
    case 2:
        if (Sce_flag_test(0x605) != 0) {
            Sce_event_start(0xD);
            Scene_step = 0;
            work[4] = 3;
        }
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK St06_actor_pair_spawn(M2C_UNK *);
extern M2C_UNK D_8012271C;

/* Area routine, run once. Unless flag 0x2C is set: spawns the stage's pair of actors when flag 2 is set,
 * else sets flag 2 and starts scene 0xB. */
void St06_area1_phase0_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        if (Sce_flag_test(0x2C) == 0) {
            if (Sce_flag_test(2) != 0) {
                St06_actor_pair_spawn(&D_8012271C);
            } else {
                Sce_flag_on(2);
                Sce_event_start(0xB);
            }
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

M2C_UNK Sce_exit_lock_set(M2C_UNK, M2C_UNK, M2C_UNK);
u8 *Eve_work_alloc(void);

/* Area routine. While flag 0x641 is clear: locks the exits, sets flag 0x620, starts scene 0xF and takes an
 * event work of kind 8; then starts scene 0x10 on flag 0x621, or on flag 0x640 starts scene 0x11 (if 0x630
 * is clear) and after it scene 0x13. With 0x641 already set it starts scene 0x13 only. */
void St06_area2_phase0_run(u8 *work) {
    u8 *event_work;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x641) == 0) {
            Sce_exit_lock_set(5, 1, 0);
            Sce_exit_lock_set(0, 1, 0);
            Sce_flag_on(0x620);
            Sce_event_start(0xF);
            event_work = Eve_work_alloc();
            if (event_work != NULL) {
                event_work[0] = 1;
                event_work[2] = 8;
            }
            work[4] = 1;
        } else {
            work[4] = 2;
        }
        break;
    case 1:
        if (Sce_flag_test(0x621) != 0) {
            Sce_event_start(0x10);
        } else if (Sce_flag_test(0x640) != 0) {
            if (Sce_flag_test(0x630) == 0) {
                Sce_flag_on(0x641);
                Sce_event_start(0x11);
            }
            work[4] = 2;
        }
        break;
    case 2:
        Sce_event_start(0x13);
        work[4] = 0xFF;
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine, run once: if flag 0x630 is clear, sets it and starts scene 0x12. */
void St06_area5_phase0_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        if (Sce_flag_test(0x630) == 0) {
            Sce_flag_on(0x630);
            Sce_event_start(0x12);
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

extern u8 D_80122668[];
s32 Map_cell_attr_get(void *);
void Sce_actor_set_spawn(s32);
M2C_UNK Sce_actor_set_remove_one(s8);

/* Area routine, run once: spawns actor set 2, then removes one of its entries: entry 3 if the map cell
 * at a fixed point has attribute 0x4B, else entry 2. */
void St06_area0_phase1_run(u8 *work) {
    if (work[4] == 0) {
        Sce_actor_set_spawn(2);
        work[4] = 0xFF;
        if (Map_cell_attr_get(D_80122668) == 0x4B) {
            Sce_actor_set_remove_one(3);
        } else {
            Sce_actor_set_remove_one(2);
        }
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK St06_actor_pair_spawn(M2C_UNK *);
extern M2C_UNK D_80123F4C;

/* Area routine, run once. If flag 0x13 is clear and 0x10 is set: sets 0x13 and starts scene 0x1A.
 * Otherwise spawns a pair of actors: a second pair when 0x13 and 0x10 are clear and 0x2C is set. */
void St06_area1_phase1_run(void *work) {
    M2C_UNK *pair;

    if (M2C_FIELD(work, u8 *, 4) == 0) {
        if (Sce_flag_test(0x13) == 0) {
            if (Sce_flag_test(0x10) != 0) {
                Sce_flag_on(0x13);
                Sce_event_start(0x1A);
            } else {
                if (Sce_flag_test(0x2C) != 0) {
                    pair = &D_80123F4C;
                } else {
                    goto block_6;
                }
                goto block_7;
            }
        } else {
block_6:
            pair = &D_8012271C;
block_7:
            St06_actor_pair_spawn(pair);
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK St06_actor_pair_spawn(M2C_UNK *);

/* Area routine, run once. If flag 0x13 is clear and 0x10 is set: sets 0x13 and starts scene 0x1A.
 * Otherwise spawns a pair of actors: a second pair when 0x13 and 0x10 are clear and 0x2C is set. */
void St06_area4_phase1_run(void *work) {
    M2C_UNK *pair;

    if (M2C_FIELD(work, u8 *, 4) == 0) {
        if (Sce_flag_test(0x13) == 0) {
            if (Sce_flag_test(0x10) != 0) {
                Sce_flag_on(0x13);
                Sce_event_start(0x1A);
            } else {
                if (Sce_flag_test(0x2C) != 0) {
                    pair = &D_80123F4C;
                } else {
                    goto block_6;
                }
                goto block_7;
            }
        } else {
block_6:
            pair = &D_8012271C;
block_7:
            St06_actor_pair_spawn(pair);
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_spawn(s32);
M2C_UNK Sce_actor_set_remove_one(s8);
extern u8 D_80122668[];
extern u8 D_80122678[];
/* Area routine, run once: spawns actor set 3 and keeps entry 2 or 3 by whether the map cell at a point
 * has attribute 0x4B (yes removes 3; no removes 2). Removes entry 5 if a second point's cell has not. */
void St06_area0_phase2_run(u8 *work) {
    if (work[4] == 0) {
        Sce_actor_set_spawn(3);
        if (Map_cell_attr_get(D_80122668) == 0x4B) {
            Sce_actor_set_remove_one(3);
        } else {
            Sce_actor_set_remove_one(2);
        }
        if (Map_cell_attr_get(D_80122678) != 0x4B) {
            Sce_actor_set_remove_one(5);
        }
        work[4] = 0xFF;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void St06_area1_phase2_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

extern u8 D_80122680[];
/* Area routine, run once: spawns actor set 4, then removes entry 5 if the map cell at a point has
 * attribute 0x4B, else entry 1. Removes entry 3 too if a second point's cell has not that attribute. */
void St06_area0_phase6_run(u8 *work) {
    if (work[4] == 0) {
        Sce_actor_set_spawn(4);
        if (Map_cell_attr_get(D_80122668) == 0x4B) {
            Sce_actor_set_remove_one(5);
        } else {
            Sce_actor_set_remove_one(1);
        }
        if (Map_cell_attr_get(D_80122680) != 0x4B) {
            Sce_actor_set_remove_one(3);
        }
        work[4] = 0xFF;
    }
}

/* Area routine, run once: spawns actor set 5, then removes entry 5 if the map cell at a point has
 * attribute 0x4B, else entry 1. Removes entry 3 too if a second point's cell has not that attribute. */
void St06_area0_phase8_run(u8 *work) {
    if (work[4] == 0) {
        Sce_actor_set_spawn(5);
        if (Map_cell_attr_get(D_80122668) == 0x4B) {
            Sce_actor_set_remove_one(5);
        } else {
            Sce_actor_set_remove_one(1);
        }
        if (Map_cell_attr_get(D_80122680) != 0x4B) {
            Sce_actor_set_remove_one(3);
        }
        work[4] = 0xFF;
    }
}

/* Area routine, run once: spawns actor set 6, then removes entry 5 if the map cell at a point has
 * attribute 0x4B, else entry 1. Removes entry 3 too if a second point's cell has not that attribute. */
void St06_area0_phase9_run(u8 *work) {
    if (work[4] == 0) {
        Sce_actor_set_spawn(6);
        if (Map_cell_attr_get(D_80122668) == 0x4B) {
            Sce_actor_set_remove_one(5);
        } else {
            Sce_actor_set_remove_one(1);
        }
        if (Map_cell_attr_get(D_80122680) != 0x4B) {
            Sce_actor_set_remove_one(3);
        }
        work[4] = 0xFF;
    }
}

/* Area routine, run once: spawns actor set 7, then removes entry 5 if the map cell at a point has
 * attribute 0x4B, else entry 1. Removes entry 3 too if a second point's cell has not that attribute. */
void St06_area0_phase10_run(u8 *work) {
    if (work[4] == 0) {
        Sce_actor_set_spawn(7);
        if (Map_cell_attr_get(D_80122668) == 0x4B) {
            Sce_actor_set_remove_one(5);
        } else {
            Sce_actor_set_remove_one(1);
        }
        if (Map_cell_attr_get(D_80122680) != 0x4B) {
            Sce_actor_set_remove_one(3);
        }
        work[4] = 0xFF;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern s8 Game_story_phase;

/* Area routine for the time before flag 0x1FF. At step 0: flag 0x236 sets flags 0x7E1 and 0x7E3 to 0x7E5;
 * any of flags 0x243 to 0x245 before story phase 0xB starts scene 0x59. Always sets 0x1FF. */
s32 St06_area0_prep_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        if (Sce_flag_test(0x236) != 0) {
            Sce_flag_on(0x7E1);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E5);
        }
        if (((Sce_flag_test(0x245) != 0) || (Sce_flag_test(0x243) != 0) || (Sce_flag_test(0x244) != 0)) && (Game_story_phase < 0xB)) {
            Sce_event_start(0x59);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
void Actor_spawn_record(u8 *spawn);
extern M2C_UNK St06_area1_actor_record;

/* Area routine for the time before flag 0x1FF: from story phase 2 on spawns one actor from a fixed
 * record. Sets 0x1FF. */
s32 St06_area1_prep_run(void) {
    if (Game_story_phase >= 2) {
        Actor_spawn_record(&St06_area1_actor_record);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 St06_area2_prep_run(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

u8 *Actor_alloc();
extern void *St06_actor_pair;
#include "stage_spawn_801010e4.h"
/* Spawns the two actors of a two-entry list with variant 1 and keeps their pointers. Uses no scene slot.
 * Called by area routines and at the end of a scene. */
M2C_UNK St06_actor_pair_spawn(M2C_UNK *arg) {
    s32 i;
    void **slot = &St06_actor_pair;
    Spawn_801010E4 *spawn = (Spawn_801010E4 *)arg;

    for (i = 0; i < 2; spawn++, i++) {
        u8 *object = Actor_alloc();

        if (object != NULL) {
            slot[i] = object;
            object[0] = 1;
            object[2] = spawn->kind;
            object[4] = spawn->variant;
            object[3] = 1;
            *(s32 *)(object + 0x14) = *(s32 *)&spawn->x;
            *(s32 *)(object + 0xC) = spawn->param;
            *(u16 *)(object + 0x18) = spawn->z;
            *(u16 *)(object + 0x56) = spawn->angle;
            *(s32 *)(object + 0x1C) = *(s16 *)&spawn->x << 16;
            *(s32 *)(object + 0x20) = spawn->y << 16;
            *(s32 *)(object + 0x24) = spawn->z << 16;
        }
    }
}

/* Takes an actor and fills it from a 0x14-byte record: kind (byte 1), routine (2), variant (4), the
 * word at 8 to offset 0xC, position (0xC to 0x10) and heading (0x12). Keeps no scene slot. */
void Actor_spawn_record(u8 *record) {
    u8 *actor = Actor_alloc();

    if (actor != 0) {
        actor[0] = 1;
        actor[2] = record[1];
        actor[4] = record[2];
        actor[3] = record[4];
        *(s32 *)(actor + 0x14) = *(s32 *)(record + 0xC);
        *(s32 *)(actor + 0xC) = *(s32 *)(record + 8);
        *(u16 *)(actor + 0x18) = *(u16 *)(record + 0x10);
        *(u16 *)(actor + 0x56) = *(u16 *)(record + 0x12);
        *(s32 *)(actor + 0x1C) = *(s16 *)(record + 0xC) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(record + 0xE) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(record + 0x10) << 16;
    }
}

extern void *St06_actor_pair;
extern void *D_8012BECC;

/* Frees the two actors remembered by the pair spawn routine. No call or table entry that reaches this
 * was found. */
void St06_actor_pair_free(void) {
    Actor_free(St06_actor_pair);
    Actor_free(D_8012BECC);
}

void Scene0B_cue_start(u8 *work);
void Scene0B_talk(u8 *work);

/* Scene 0x0B: two actors talk to the player. Byte 4 = 0 runs the first step (set-up), anything else the talk. */
void Scene0B_main(u8 *work) {
    if (work[0x4] == 0) {
        Scene0B_cue_start(work);
    } else {
        Scene0B_talk(work);
    }
}

#include "stage_w5_player_8010130c.h"
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_80122744;
extern s32 D_80122894;
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
s32 Pl_control_take_try(struct PL_WORK2 *);

/* First step of the scene, by byte 5: takes the camera, sets the cue list and spawns two actors (slots 0
   and 1); once control of the player can be taken, puts the player on their mark and goes to the next step. */
void Scene0B_cue_start(u8 *scene) {
    Player_8010130C *player = (Player_8010130C *)&Player_work;

    switch (scene[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_80122894;
        *(M2C_UNK **)(scene + 0xA4) = &D_80122744;
        Sce_actor_spawn(&D_8012271C);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_8012271C + 0x14));
        St06_actor_pair = *(void **)(scene + 0x24);
        D_8012BECC = *(void **)(scene + 0x28);
        scene[0xA] = 0;
        scene[0xB] = 0;
        *(s32 *)(scene + 0xC) = 0;
        scene[5]++;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            player->mode = 3;
            player->step = 1;
            player->x = 0;
            player->y = -1;
            player->z = -0x8C;
            player->aimY = 0x800;
            player->aimX = 0;
            player->aimZ = 0;
            player->x448 = 0x30;
            player->flags |= 0x10;
            player->posX = player->x << 16;
            player->posY = player->y << 16;
            player->posZ = player->z << 16;
            scene[5] = 0;
            scene[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_talk_event_80101470.h"

/* Second step: two actors talk in turn (messages 0xC to 0x12), with camera cues between some of them. The
   skip button fades out and jumps to the end, which frees both actors, spawns the listed two again and
   gives the player back control. */
void Scene0B_talk(u8 *work) {
#define event ((TalkEvent_80101470 *)work)
#define MESSAGE_SHOWN (*(s32 *)Moji_flag & 0x8000000)
#define PLAYER_FLAGS (((UpdateActor *)&Player_work)->flags)
    extern s8 D_800C1B11;
    extern u8 D_80122754[];
    extern s32 D_80122898;
    extern s32 D_8012289C;
    extern s32 D_801228A0;
    extern s16 Screen_fade_state;
    extern s8 Camera_mode;
    extern s8 Player_place_anim;
    M2C_UNK Screen_fade_start(M2C_UNK);
    M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 Sce_skip_check();
    M2C_UNK Sce_cue_reset();
    void Actor_free(void *actor);
    M2C_UNK Draw_scale_1();
    M2C_UNK Camera_reset();
    M2C_UNK Pl_control_return(struct PL_WORK2 *);
    M2C_UNK Moji_task_kill(M2C_UNK);

    switch (event->step) {
    case 0:
        event->script->run(event);
        if (D_800C1B11 == 2 && event->left->routine != 0 && event->right->routine != 0) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_80122894;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 1:
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 2:
        MojiTaskExec2(0, 0xC);
        event->speaker = 1;
        event->step++;
        break;
    case 3:
        if (!MESSAGE_SHOWN) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_80122898;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 4:
        PLAYER_FLAGS &= 0xFD;
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 5:
        MojiTaskExec2(0, 0xD);
        event->speaker = 2;
        event->step++;
        break;
    case 6:
        if (!MESSAGE_SHOWN) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_8012289C;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 7:
        PLAYER_FLAGS |= 2;
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 8:
        MojiTaskExec2(0, 0xE);
        event->speaker = 1;
        event->step++;
        break;
    case 9:
        if (!MESSAGE_SHOWN) {
            event->step++;
        }
        break;
    case 10:
        MojiTaskExec2(0, 0xF);
        event->speaker = 2;
        event->step++;
        break;
    case 11:
        if (!MESSAGE_SHOWN) {
            event->step++;
        }
        break;
    case 12:
        MojiTaskExec2(0, 0x10);
        event->speaker = 1;
        event->step++;
        break;
    case 13:
        if (!MESSAGE_SHOWN) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_801228A0;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 14:
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 15:
        MojiTaskExec2(0, 0x11);
        event->speaker = 2;
        event->step++;
        break;
    case 16:
        if (!MESSAGE_SHOWN) {
            Player_place_anim = 0;
            Sce_cue_reset();
            Sce_camera_script = (void *)D_80122894;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 17:
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 18:
        MojiTaskExec2(0, 0x12);
        event->speaker = 1;
        event->step++;
        break;
    case 19:
        event->flags |= 0x80;
        if (!MESSAGE_SHOWN) {
            event->step = 21;
        }
        break;
    case 20:
        if (Screen_fade_state == 0) {
            Screen_fade_start(1);
            event->step++;
        }
        break;
    case 21:
        if (Screen_fade_state == 0) {
            event->step++;
        }
        break;
    case 22:
        ((void (*)(void *))Pl_control_return)(&Player_work);
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        Actor_free(event->left);
        Actor_free(event->right);
        St06_actor_pair_spawn(&D_8012271C);
        event->active = 0;
        break;
    }
    if (*(s32 *)Moji_flag & 0x200000) {
        if (event->speaker == 1) {
            event->left->action = 8;
            event->left->prevAction = 0xFF;
        } else if (event->speaker == 2) {
            event->right->action = 8;
            event->right->prevAction = 0xFF;
        }
    }
    if (Sce_skip_check() && !(event->flags & 0x80)) {
        Screen_fade_start(9);
        if (MESSAGE_SHOWN) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        event->step = 20;
        event->flags |= 0x81;
    }
#undef event
#undef MESSAGE_SHOWN
#undef PLAYER_FLAGS
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80101A38(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_w6_slot.h"
extern void (*Scene0D_step_tbl[])(void);
extern W6Slot101A60 w6Slots101A60[] asm("Sce_task_slots");

/* Scene 0x0D: runs the step picked by byte 4, then each of the eight task slots whose bit 0 is set. */
void Scene0D_main(u8 *actor) {
    W6Slot101A60 *slot;

    Scene0D_step_tbl[actor[4]]();
    for (slot = w6Slots101A60; slot < w6Slots101A60 + 8; slot++) {
        if (slot->flags & 1) {
            slot->run(slot);
        }
    }
}

extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;
extern M2C_UNK Scene0D_cue_tbl[];
extern M2C_UNK Scene0D_camera_script[];
M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_cue_reset();
M2C_UNK Pl_control_return(struct PL_WORK2 *);
void Sce_actor_set_remove(void);
void Sce_task_start(u8 arg0, u8 arg1);
void Sce_task_stop(s32 arg0);
void Sce_task_clear(void);
void MojiTaskKill(void);
void Sound_effect_off_all(void);
void Talk_reset(void);

typedef struct {
    u8 kind;
    void (*update)(u8 *);
} TalkStep_80101AF4;

/* The scene's one step, by byte 6: starts message 0xA and three tasks (player and two actors), waits for
   flag 0x604 and a fade, then asks for stage 6 area 1. The skip button raises 0x604 and jumps to the fade. */
void Scene0D_talk(u8 *scene) {
    struct PL_WORK2 *player = &Player_work;

    switch (scene[6]) {
    case 0:
        if (Pl_control_take_try(player)) {
            Sce_cue_reset();
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = Scene0D_camera_script;
            *(M2C_UNK **)(scene + 0xA4) = Scene0D_cue_tbl;
            MojiTaskExec2(0, 0xA);
            Sce_flag_off(0x607);
            Sce_flag_off(0x608);
            Sce_flag_off(0x609);
            Sce_flag_off(0x604);
            Sce_task_clear();
            Sce_task_start(0, 0);
            Sce_task_start(1, 1);
            Sce_task_start(2, 2);
            scene[6]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sce_flag_on(0x608);
            scene[6]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x604)) {
            Sce_flag_off(0x604);
            Screen_fade_start(0xA);
            scene[6]++;
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            Sce_task_stop(0);
            Sce_task_stop(1);
            Sce_task_stop(2);
            Sce_actor_set_remove();
            Area_change_state = 2;
            Area_change_stage_no = 6;
            Area_change_area_no = 1;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            Camera_mode = 1;
            Pl_control_return(player);
            scene[0] = 0;
        }
        break;
    }
    if (scene[6] != 0) {
        if ((*(TalkStep_80101AF4 **)(scene + 0xA4))->kind != 0xFF) {
            (*(TalkStep_80101AF4 **)(scene + 0xA4))->update(scene);
        }
        if (scene[6] != 0 && scene[6] < 3U && Sce_skip_check()) {
            MojiTaskKill();
            Talk_reset();
            Cd_xa_control(0, 1, 0);
            Sound_effect_off_all();
            Sce_flag_on(0x604);
            scene[6] = 2;
        }
    }
}

RODATA_FILE(01);
M2C_UNK Vec_fixed_to_short(void *, void *);

/* Task for the player: puts them on their mark; when flag 0x607 is raised waits 0x20 frames, then plays
   animation 0xD for 0x10 frames while the heading falls by 0x30 a frame, goes back to animation 0x30 and
   lowers flag 0x608. Its step is byte 2 of the task slot. */
void Scene0D_player_task(u8 *task) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s8 *)(task + 2)) {
    case 0:
        task[2]++;
    case 1:
        player[8] = 3;
        player[9] = 1;
        *(s32 *)(player + 0x428) = 0x2580000;
        *(s32 *)(player + 0x42C) = 0xFCFF0000;
        *(s32 *)(player + 0x430) = 0x8340000;
        player[0xBD] |= 0x10;
        Vec_fixed_to_short(player + 0x428, player + 0x438);
        *(s16 *)(player + 0x440) = 0;
        *(s16 *)(player + 0x442) = 0x990;
        *(s16 *)(player + 0x444) = 0;
        player[0x448] = 0x30;
        task[2]++;
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            *(s16 *)(task + 8) = 0x20;
            task[2]++;
        }
        break;
    case 3:
        if (--*(s16 *)(task + 8) == 0) {
            player[0x448] = 0xD;
            *(s16 *)(task + 8) = 0x10;
            task[2]++;
        }
        break;
    case 4:
        if (--*(s16 *)(task + 8) == 0) {
            player[0x448] = 0x30;
            Sce_flag_off(0x608);
            task[2]++;
        } else {
            *(s16 *)(player + 0x442) = (*(s16 *)(player + 0x442) - 0x30) & 0xFFF;
        }
        break;
    case 5:
        break;
    }
}

/* Task for the slot 3 scene actor: on each raise of flag 0x608 changes its action or heading; the third
   also starts message 0xB, and flag 0x604 is raised when that text ends. Flag 0x607 signals the player task. */
void Scene0D_actor3_task(u8 *task) {
    u8 *partner = D_8012BE94;

    switch (*(s8 *)(task + 2)) {
    case 0:
        *(s16 *)(partner + 0x56) = 0x200;
        task[2]++;
        break;
    case 1:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            Sce_flag_on(0x607);
            partner[9] = 3;
            *(s16 *)(partner + 0xA) = 0;
            partner[0xD] = 0;
            task[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            Sce_flag_off(0x607);
            partner[9] = 3;
            *(s16 *)(partner + 0xA) = 0;
            partner[0xD] = 1;
            *(s16 *)(partner + 0x56) = 0;
            task[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            MojiTaskExec2(0, 0xB);
            task[2]++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_flag_on(0x604);
            task[2]++;
        }
        break;
    }
}

/* Task for the slot 4 scene actor: after 600 frames gives it action 2, then waits for flag 0x609 and
   lowers it. */
void Scene0D_actor4_task(u8 *task)
{
    u8 *partner = D_8012BE98;

    switch (*(s8 *)(task + 2)) {
    case 0:
        *(u16 *)(task + 8) = 0x258;
        task[2]++;
    case 1:
        if (--*(s16 *)(task + 8) == 0) {
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            task[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            task[2]++;
        }
        break;
    }
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80102124(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_list_8010214c.h"
extern List8010214C Sce_actor_set_tbl[];
extern u8 *Scene_actors[];
extern u8 *Sce_actor_set_slot_tbl[];
extern s32 Sce_actor_set_live_bits;

/* Spawns every entry of actor set N as scene actors and keeps their addresses by scene slot. Clears bit
 * 0x20 of their byte 6, so that an area change frees them, and marks the slots in a mask, so that they
 * can be removed again by slot. */
void Sce_actor_set_spawn(s32 list_no) {
    List8010214C *list = &Sce_actor_set_tbl[(s8)list_no];
    s16 i;
    s32 id;
    u8 *actor;

    for (i = 0; i < list->count; i++) {
        id = list->items[i].id;
        Sce_actor_spawn((M2C_UNK *)&list->items[i]);
        actor = Sce_actor_set_slot_tbl[id] = Scene_actors[id];
        actor[6] &= 0xDF;
        Sce_actor_set_live_bits |= 0x80000000U >> id;
    }
}

M2C_UNK Sce_actor_set_remove_one(s8);
extern s32 Sce_actor_set_live_bits;

/* Calls Sce_actor_set_remove_one for slot 0, 1, 2 ... until no bit is left in the mask of marked scene actors; that
   function removes the actor of a marked slot through the actor's own routine in mode 2. */
void Sce_actor_set_remove(void) {
    s8 slot;

    slot = 0;
    if (Sce_actor_set_live_bits != 0) {
        do {
            Sce_actor_set_remove_one(slot);
            slot += 1;
        } while (Sce_actor_set_live_bits != 0);
    }
}

s32 Obj_class_from_id();

/* Removes the scene actor of slot n if it is still marked: sets its mode (byte 8) to 2, calls its own
   routine once and clears the mark. Only actors and shots are called; other classes just lose it. */
M2C_UNK Sce_actor_set_remove_one(n) s8 n; {
    u8 *entry;

    if (Sce_actor_set_live_bits & (0x80000000U >> n)) {
        entry = Sce_actor_set_slot_tbl[n];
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
        Sce_actor_set_live_bits &= ~(0x80000000U >> n);
    }
}

typedef struct { u8 flags; u8 pad1; u8 b2, b3; void *run; u8 pad8[4]; } Slot80102388;
extern s32 Sce_task_routine_tbl[];
extern Slot80102388 gSlots80102388[] asm("Sce_task_slots");
/* Starts task slot `number` (0 to 7): marks it live, clears its step bytes and gives it routine `task_no`
   of the scene's task table. */
void Sce_task_start(u8 number, u8 task_no) {
    Slot80102388 *slot;

    slot = &gSlots80102388[number];
    slot->flags = 1;
    slot->b2 = 0;
    slot->b3 = 0;
    slot->run = *(void **)&Sce_task_routine_tbl[task_no];
}

typedef struct { u8 flags; u8 pad[0xB]; } Slot1023D0;
extern Slot1023D0 Sce_task_slots[];

/* Stops a scene task slot. */
void Sce_task_stop(s32 slotNo) {
    Sce_task_slots[slotNo & 0xFF].flags = 0;
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
#include "types.h"
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Empties the eight scene task slots and writes each one's number in it. The store after the loop is the
   original's: it clears one byte just past the last slot. The do/while(0) is there for the match. */
void Sce_task_clear(void) {
    s32 i = 0;
    StageTaskSlot *slot = Sce_task_slots;

    for (; i < 8; i++) {
        slot->flags = 0;
        slot->pad01[0] = i;
        slot->pad01[1] = 0;
        slot->pad01[2] = 0;
        slot++;
    }
    do { slot->flags = 0; } while (0);
}

/* Scene 0x0F: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene0F_main(u8 *scene) {
    Scene0F_step_tbl[scene[0x4]](scene);
}

RODATA_FILE(02);
/* Step 0, by byte 5: takes the camera, puts the player on their mark with a scripted pad, spawns one actor,
   sets the disc sound's volume (D_800AD146) to 0x6E of 0x7F, starts an XA clip and, once the disc reports
   reading, sets the cue list and camera script. */
void Scene0F_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    extern u16 Pad_script_held;
    extern s16 D_800AD146;
    extern M2C_UNK Scene0F_actor_entry[];
    extern M2C_UNK Scene0F_camera_script[];
    extern M2C_UNK D_80123240[];
    extern M2C_UNK Scene0F_camera_script2[];
    extern M2C_UNK Scene0F_cue_tbl[];
    M2C_UNK Cd_xa_play();
    s32 Cd_reading_check();
    M2C_UNK Sce_cue_reset();

    switch (scene[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = Scene0F_camera_script;
        *(M2C_UNK **)(scene + 0xA4) = D_80123240;
        *(s32 *)(scene + 0xC) = 0;
        scene[0xA] = 0;
        scene[5]++;
        /* fallthrough */
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            player[8] = 3;
            player[9] = 1;
            *(s16 *)(player + 0x438) = 0;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = -0x2580;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x800;
            *(s16 *)(player + 0x444) = 0;
            player[0x448] = 0x30;
            Pad_script_held = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            Sce_actor_spawn(Scene0F_actor_entry);
            scene[5]++;
        }
        break;
    case 2:
        player[9]++;
        scene[5]++;
        break;
    case 3:
        D_800AD146 = 0x6E;
        player[0xBD] |= 0x20;
        Cd_xa_play(0xB000A);
        scene[5]++;
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = Scene0F_camera_script2;
            *(M2C_UNK **)(scene + 0xA4) = Scene0F_cue_tbl;
            scene[5] = 0;
            scene[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Sce_skip_check();
M2C_UNK Sce_cue_update();

/* Step 1: runs the current cue routine each frame until the cue shot is 0xFF or the skip button is taken
   (which sets byte 0xA), then goes to the next step. */
void Scene0F_cue_run(void *scene) {
    if (M2C_FIELD(scene, u8 *, 8) != 0xFF) {
        if (Sce_skip_check() != 0) {
            M2C_FIELD(scene, s8 *, 0xA) = 1;
            M2C_FIELD(scene, s8 *, 5) = 0;
            M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
        }
        M2C_FIELD(M2C_FIELD(scene, void **, 0xA4), M2C_UNK (**)(void *), 4)(scene);
    } else {
        M2C_FIELD(scene, s8 *, 5) = 1;
        M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
    }
    Sce_cue_update();
}

extern u8 Sound_fade_bits;
extern u8 Player_mode;
extern u8 Player_action;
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
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
void Actor_free(void *actor);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();

/* Step 2, by byte 5: puts the player at the end place, stops the XA clip, frees the slot 0 actor and gives
   back control; then shows message 0xB, plays sound 9 and ends the scene. */
void Scene0F_end(u8 *scene) {
    switch (scene[5]) {
    case 0:
        Draw_scale_1();
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = -0x72D;
        Player_place_y = -0x301;
        Player_place_z = 0x9D;
        Player_place_x_fixed = -0x72D << 16;
        Player_place_y_fixed = -0x301 << 16;
        Player_place_z_fixed = 0x9D << 16;
        Player_place_rot_x = 0;
        Player_place_heading = 0xA08;
        Player_place_rot_z = 0;
        Player_place_anim = 0;
        Player_status_flag |= 0x10;
        scene[5]++;
        break;
    case 1:
        Cd_xa_control(0, 1, 0);
        Actor_free(*(void **)(scene + 0x24));
        Pl_control_return(&Player_work);
        if (scene[0xA] != 0) {
            Camera_mode = 1;
            Camera_reset();
        }
        scene[5]++;
        break;
    case 2:
        if (Sound_fade_bits == 0) {
            MojiTaskExec2(0, 0xB);
            scene[5]++;
        }
        break;
    case 3:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Sound_call(9, 0, 0);
            scene[5]++;
        }
        break;
    case 4:
        scene[0] = 0;
        break;
    }
}

M2C_UNK Sce_camera_move();

/* Cue routine that only moves the scripted camera. */
void Scene0F_cue_0_0(void) {
    Sce_camera_move();
}

M2C_UNK Sce_camera_move();

/* Cue routine that only moves the scripted camera. */
void Scene0F_cue_0_1(void) {
    Sce_camera_move();
}

extern u16 D_800B52D4;
extern u16 Pad_script_held;

/* Cue routine: once the cue clock passes 0x130 holds the player's forward button on the scripted pad,
   so the player walks on. */
void Scene0F_cue_0_2(u8 *scene) {
    u16 *held = &Pad_script_held;

    *held = 0;
    if (*(s32 *)(scene + 0x10) >= 0x131) {
        *held = D_800B52D4;
    }
    Sce_camera_move();
}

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
M2C_UNK Camera_reset();

/* Cue routine: puts the player on their mark in the first frame and resets the camera in the second.
   Holds forward on the scripted pad until frame 0x78, with the turn button too for frames 0x69 to 0x75. */
void Scene0F_cue_1_0(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u16 *pad;

    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_x = -0x804;
        Player_place_y = -1;
        Player_place_z = -0xE20;
        Player_place_x_fixed = 0xF7FC0000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0xF1E00000;
        Player_place_rot_x = 0;
        Player_place_heading = 0x800;
        Player_place_rot_z = 0;
        Player_status_flag |= 0x10;
    } else if (*(s32 *)(scene + 0x10) == 1) {
        Camera_mode = 1;
        Camera_reset();
    }
    pad = &Pad_script_held;
    *pad = 0;
    if (*(s32 *)(scene + 0x10) < 0x78) {
        *pad = *(u16 *)(player + 0x124);
        if ((u32)(*(s32 *)(scene + 0x10) - 0x69) < 0xD) {
            *pad |= *(u16 *)(player + 0x12A);
        }
    }
}

/* Scene 0x10: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene10_main(u8 *scene) {
    Scene10_step_tbl[scene[0x4]](scene);
}

/* Step 0: once control of the player can be taken, picks the variant (byte 0xB) from story flags 0x622 to
   0x626 and goes to step 1; flag 0x626 gives variant 4 and step 4. */
void Scene10_variant_pick(u8 *scene) {
    if (Pl_control_take_try(&Player_work) != 0) {
        if (Sce_flag_test(0x626) != 0) {
            scene[0xB] = 4;
            scene[4] = 4;
            scene[5] = 0;
        } else {
            if (Sce_flag_test(0x622) != 0 && Sce_flag_test(0x62A) == 0) {
                Sce_flag_on(0x62A);
                scene[0xB] = 0;
            } else {
                if (Sce_flag_test(0x623) != 0) {
                    scene[0xB] = 1;
                }
                if (Sce_flag_test(0x624) != 0) {
                    scene[0xB] = 2;
                }
                if (Sce_flag_test(0x625) != 0) {
                    scene[0xB] = 3;
                }
            }
            scene[4] = 1;
            scene[5] = 0;
        }
    }
}

extern u8 Player_mode;
extern u8 Player_action;
extern s32 Scene10_camera_script_tbl[];
extern s32 Scene10_cue_list_tbl[];
extern s32 Scene10_xa_tbl[];
M2C_UNK Cd_xa_play(M2C_UNK);
s32 Cd_reading_check();

/* Step 1, by byte 5: starts the variant's XA clip; once the disc reports reading, sets its camera script and
   cue list, holds and hides the player and goes to the next step. */
void Scene10_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Cd_xa_play(Scene10_xa_tbl[scene[0xB]]);
        scene[5]++;
        break;
    case 1:
        if (Cd_reading_check() != 0) {
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = (M2C_UNK *)Scene10_camera_script_tbl[scene[0xB]];
            *(s32 *)(scene + 0xA4) = Scene10_cue_list_tbl[scene[0xB]];
            *(s32 *)(scene + 0xC) = 0;
            Player_mode = 3;
            Player_action = 0;
            player[0] &= 0xFD;
            scene[0xA] = 0;
            Sce_camera_move();
            Sce_cue_update();
            scene[5] = 0;
            scene[4]++;
        }
        break;
    }
}

s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Step 2: waits for the cue shot 0xFF, or for the skip button (bit 0 of byte 0xA; bit 7 blocks it), then
   goes to the next step. */
void Scene10_cue_wait(void *scene) {
    u8 flags;

    if (Sce_skip_check() != 0) {
        M2C_FIELD(scene, u8 *, 0xA) = (u8) (M2C_FIELD(scene, u8 *, 0xA) | 1);
    }
    if ((M2C_FIELD(scene, u8 *, 8) == 0xFF) || ((flags = M2C_FIELD(scene, u8 *, 0xA), ((flags & 1) != 0)) && !(flags & 0x80))) {
        M2C_FIELD(scene, s8 *, 5) = 0;
        M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK Pl_control_return(struct PL_WORK2 *);
extern s8 Camera_mode;

/* Step 3: ends the scene: stops the XA clip, gives back control and the game camera and clears flag 0x621. */
void Scene10_end(s8 *scene) {
    Cd_xa_control(0, 1, 0);
    Draw_scale_1();
    Pl_control_return(&Player_work);
    Camera_mode = 1;
    Camera_reset();
    Sce_flag_off(0x621);
    *scene = 0;
}

extern s8 Player_place_anim;
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern M2C_UNK Scene10_actor_entry;
M2C_UNK Sce_file_load(M2C_UNK, M2C_UNK, M2C_UNK);

/* Step 4 (variant 4): frees some object pools, takes the camera, sets the variant's scripts, puts the hidden
   player on their mark, spawns the slot 0 big actor, loads file 0x60 and goes to the next step. */
void Scene10_variant4_cue_start(u8 *scene) {
    u8 *player;

    Obj_work_flag_change(0x1A, 0x80);
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = (M2C_UNK *)Scene10_camera_script_tbl[scene[0xB]];
    *(s32 *)(scene + 0xA4) = Scene10_cue_list_tbl[scene[0xB]];
    *(s32 *)(scene + 0xC) = 0;
    player = (u8 *)&Player_work;
    Player_mode = 3;
    Player_action = 1;
    Player_place_x = 0x200;
    Player_place_y = -1;
    Player_place_x_fixed = 0x2000000;
    Player_place_y_fixed = -0x10000;
    Player_place_z = 0;
    Player_place_z_fixed = 0;
    Player_place_rot_x = 0;
    Player_place_heading = 0x800;
    Player_place_rot_z = 0;
    Player_place_anim = 0;
    *player &= 0xFD;
    Player_status_flag |= 0x10;
    Sce_actor_spawn(&Scene10_actor_entry);
    scene[0xA] = 0x80;
    Sce_file_load(0x60, 0, 1);
    scene[5] = 0;
    scene[4]++;
    Sce_camera_move();
    Sce_cue_update();
}

s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Step 5: runs the current cue routine until the cue shot is 0xFF or the skip button is taken (bit 0 of
   byte 0xA; bit 7 blocks it), then goes to the next step. */
void Scene10_variant4_cue_run(void *scene) {
    u8 flags;

    if (Sce_skip_check() != 0) {
        M2C_FIELD(scene, u8 *, 0xA) = (u8) (M2C_FIELD(scene, u8 *, 0xA) | 1);
    }
    if ((M2C_FIELD(scene, u8 *, 8) == 0xFF) || ((M2C_FIELD(M2C_FIELD(scene, void **, 0xA4), M2C_UNK (**)(void *), 4)(scene), flags = M2C_FIELD(scene, u8 *, 0xA), ((flags & 1) != 0)) && !(flags & 0x80))) {
        M2C_FIELD(scene, s8 *, 5) = 0;
        M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_pos_80102f5c.h"
M2C_UNK Big_actor_free(void *);
M2C_UNK Camera_return_from_last();
M2C_UNK Big_actor0D_r1_spawn(void *);

/* Step 6: ends the variant 4 scene. Spawns big actor kind 0x0D where the slot 0 big actor stands and frees
   the latter; if skipped, first moves it to its end place and shows the player, else moves the camera back. */
void Scene10_variant4_end(u8 *scene) {
    Mover80102F5C *mover = *(Mover80102F5C **)(scene + 0x24);

    Cd_xa_control(0, 1, 0);
    Draw_scale_1();
    Camera_mode = 1;
    if (scene[0xA] & 1) {
        *(u8 *)&Player_work |= 2;
        mover->x = 0x200;
        mover->y = -0x4B0;
        mover->z = 0x800;
        mover->angle = 0;
        mover->fx = mover->x << 16;
        mover->fy = mover->y << 16;
        mover->fz = mover->z << 16;
        Camera_reset();
    } else {
        Camera_return_from_last();
    }
    Pl_control_return(&Player_work);
    Sce_flag_off(0x621);
    Big_actor0D_r1_spawn(mover);
    Big_actor_free(mover);
    scene[0] = 0;
}

extern u8 Sound_fade_bits;
s32 Cd_read_sync2();
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_cue_next();
/* Cue routine, by byte 6: plays sound 0xA when no fade is pending, after cue frame 0x64 with an empty disc
   queue starts an XA clip, and moves to the next cue once the disc reports reading. */
void Scene10_cue_0_0(u8 *scene) {
    switch (scene[6]) {
    case 0:
        if (Sound_fade_bits == 0) {
            Sound_call(0xA, 0, 0);
            scene[6]++;
        }
        break;
    case 1:
        if (Cd_read_sync2() == 0 && *(s32 *)(scene + 0x10) >= 0x65) {
            Cd_xa_play(0x20000013);
            scene[6]++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            scene[6] = 0;
            Sce_cue_next();
        }
        break;
    }
}

/* Cue routine: in cue frame 2 clears bit 7 of byte 0xA, so that the skip button can end the step. */
void Scene10_cue_0_1(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 2) {
        M2C_FIELD(scene, u8 *, 0xA) = (u8) (M2C_FIELD(scene, u8 *, 0xA) & 0x7F);
    }
}

/* Cue routine: in the first frame places the slot 0 big actor of the scene and turns it to heading 0xF80. */
void Scene10_cue_0_2(u8 *scene) {
    u8 *target;

    if (*(s32 *)(scene + 0x10) == 0) {
        target = *(u8 **)(scene + 0x24);
        *(s16 *)(target + 0x14) = -0x6E0;
        *(s16 *)(target + 0x16) = -0x640;
        *(s16 *)(target + 0x18) = 0x20D0;
        *(s16 *)(target + 0x56) = 0xF80;
        *(s32 *)(target + 0x1C) = *(s16 *)(target + 0x14) << 16;
        *(s32 *)(target + 0x20) = *(s16 *)(target + 0x16) << 16;
        *(s32 *)(target + 0x24) = *(s16 *)(target + 0x18) << 16;
    }
}

/* Cue routine: in the first frame shows the player and places the slot 0 big actor of the scene. */
void Scene10_cue_0_3(u8 *scene) {
    u8 *object;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
        object = *(u8 **)(scene + 0x24);
        *(s16 *)(object + 0x14) = 0x200;
        *(s16 *)(object + 0x16) = -0x708;
        *(s16 *)(object + 0x18) = 0x800;
        *(s16 *)(object + 0x56) = 0;
        *(s32 *)(object + 0x1C) = *(s16 *)(object + 0x14) << 16;
        *(s32 *)(object + 0x20) = *(s16 *)(object + 0x16) << 16;
        *(s32 *)(object + 0x24) = *(s16 *)(object + 0x18) << 16;
    }
}

/* Does nothing. */
void Scene11_cue_0_0(void) {
}

/* Cue routine: puts the slot 0 actor in mode 2 in frame 0 (it flies, with changing speeds) and in mode 1 in
   frame 0x59 (it only plays its animation). */
void Scene11_cue_0_1(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 8) = 2;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x59) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 8) = 1;
    }
}

/* Cue routine, on the modes (byte 8) of slot 1, an actor, and slot 2, a shot that sits on the slot 0 actor.
   The shot shakes (mode 2) from frame 0xF to 0x3B. The actor gets mode 5 (follows slot 0, shaking) in frame
   0x1E, mode 3 (rises) in frame 0x37 and mode 4 (held below slot 0) in frame 0x3B. */
void Scene11_cue_0_2(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xF) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x2C), s8 *, 8) = 2;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 5;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x37) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 3;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3B) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x2C), s8 *, 8) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 4;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Cue routine: in frame 0 puts the slot 0 actor in mode 4 (it flies backward and carries the slot 1 actor
   below it) and the slot 1 actor in mode 2; starts screen fade 0xA in frame 0x3B and puts the slot 0 actor in
   mode 1 in frame 0x59. */
void Scene11_cue_0_3(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 8) = 4;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 2;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3B) {
        Screen_fade_start(0xA);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x59) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 8) = 1;
    }
}

/* Does nothing. */
void func_80103384(void) {
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK Scene11_camera_script;
extern M2C_UNK Scene11_cue_tbl;

/* Takes the camera, sets the scene's camera script and cue list, clears bytes 0xA and 0xB and the timer and
   frees the objects of the pools picked by 0x56. */
void Scene11_cue_start(void *scene) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &Scene11_camera_script;
    M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene11_cue_tbl;
    M2C_FIELD(scene, s8 *, 0xB) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    M2C_FIELD(scene, s32 *, 0xC) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 0x80);
}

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
void func_801033F8(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(03);
typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[3];
    u8 cue;
    u8 pad09;
    u8 flags;
    u8 pad0B;
    s32 timer;
} Scene_80103438;

/* By byte 4: sets the scripts, spawns the slot 0 and slot 2 objects and later slot 1, runs the cues (skippable),
   then adds karma entry 0x12 unless flag 0x629 is set and asks for stage 6 area 5. */
void Scene11_main(void *arg) {
    extern u8 Scene11_actor_tbl[];
    void Hud_bar_free_all();
    void func_801033F8();
    M2C_UNK Sce_karma_add(s16);
    Scene_80103438 *scene = arg;
    u8 *player = (u8 *)&Player_work;

    switch (scene->step) {
    case 0:
        Scene11_cue_start(scene);
        scene->step++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player)) {
            ((u8 *)&Player_work)[8] = 3;
            ((u8 *)&Player_work)[9] = 0;
            player[0x448] = 0;
            Sce_actor_spawn((M2C_UNK *)Scene11_actor_tbl);
            Sce_actor_spawn((M2C_UNK *)(Scene11_actor_tbl + 0x28));
            Cd_xa_play(0x2000000B);
            scene->step++;
        }
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->flags |= 1;
            Hud_bar_free_all();
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 3:
        if (++scene->timer == 0x20) {
            scene->step++;
            ((u8 *)&Player_work)[0] ^= 2;
            Sce_actor_spawn((M2C_UNK *)(Scene11_actor_tbl + 0x14));
        }
        break;
    case 4:
        if (scene->cue == 0xFF) {
            scene->step++;
        } else if (Sce_skip_check() && scene->flags == 1 && Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Screen_fade_start(10);
            scene->step++;
        } else {
            func_801033F8(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Camera_mode = 1;
            Camera_reset();
            scene->step++;
            if (Sce_flag_test(0x629) == 0) {
                Sce_karma_add(0x12);
            }
        }
        break;
    case 6:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Cd_xa_control(0, 1, 0);
            ((u8 *)&Player_work)[9]++;
            Camera_reset();
            Obj_work_flag_change(0x56, 0x80);
            Area_change_state = -1;
            Area_change_stage_no = 6;
            Area_change_area_no = 5;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            ((u8 *)&Player_work)[0] &= 0xFC;
            ((u8 *)&Player_work)[0x76] = 0;
            scene->active = 0;
        }
        break;
    }
}

/* Scene 0x12: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene12_main(u8 *scene) {
    Scene12_step_tbl[scene[0x4]](scene);
}

M2C_UNK Cd_read_comb(M2C_UNK);
M2C_UNK Sce_cue_reset();
extern s16 Screen_fade_state;
extern s8 Bg_layers;
extern u16 D_800BBAB0;
extern u16 D_800BBAB2;
extern M2C_UNK D_801239F4;
extern M2C_UNK Scene12_camera_script;
extern M2C_UNK Scene12_camera_script2;
extern M2C_UNK D_80123E70;
extern M2C_UNK Scene12_cue_tbl;
extern u8 D_80123EF0;
extern u16 D_80123EF2;
extern u16 D_80123EF4;

/* Step 0, by byte 5: takes the camera, spawns the slot 0 actor, sets background layer 0, fades, loads packed
   file 0x62, starts an XA clip and sets the cues. The skip button sets bit 0 of byte 0xA. */
void Scene12_cue_start(u8 *scene) {
    switch (scene[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        scene[0xA] = 0x80;
        *(s32 *)(scene + 0xC) = 0;
        Sce_camera_script = &Scene12_camera_script;
        *(M2C_UNK **)(scene + 0xA4) = &D_80123E70;
        Sce_actor_spawn(&D_801239F4);
        Bg_layers = D_80123EF0;
        D_800BBAB0 = D_80123EF2;
        D_800BBAB2 = D_80123EF4;
        scene[5]++;
        break;
    case 1:
        Screen_fade_start(3);
        Cd_read_comb(0x62);
        scene[5]++;
        break;
    case 2:
        if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
            Cd_xa_play(0x20000007);
            scene[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &Scene12_camera_script2;
            *(M2C_UNK **)(scene + 0xA4) = &Scene12_cue_tbl;
            scene[5] = 0;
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

/* Runs the current cue routine; when the cue shot is 0xFF, or the skip button is taken or byte 0xA is 1,
   starts a screen fade and goes to the next step. Also moves the camera and the cues. */
void Scene12_cue_run(u8 *scene) {
    if (scene[8] == 0xFF) {
        Screen_fade_start(0x14);
        scene[5] = 0;
        scene[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (Sce_skip_check() != 0 || scene[0xA] == 1) {
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

void Scene12_area_change_set(u8 index);
extern s8 Area_change_state;

/* Last step: when the fade is done, stops the XA clip, frees pools by 0x7E, restores the camera and asks for
   area 2; a frame later turns background layer 0 on and ends the scene. */
void Scene12_end(u8 *scene)
{
    if (Screen_fade_state == 0) {
        switch (scene[5]) {
        case 0:
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Scene12_area_change_set(2);
            Area_change_state = 2;
            scene[5]++;
            break;
        case 1:
            *(u8 *)&Bg_layers |= 3;
            scene[0] = 0;
            break;
        }
    }
    if (scene[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

/* Does nothing. */
void Scene12_cue_0_0(void) {
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern s8 Bg_layers;
extern M2C_UNK D_80123A08;

/* Cue routine: in frame 0 turns layer 0 off, frees the slot 0 actor, spawns the slot 1 big actor and asks
   for area 3; in frame 1 gives the big actor action 1. */
void Scene12_cue_1_0(void *scene) {
    void *target;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        Actor_free(M2C_FIELD(scene, void **, 0x24));
        Sce_actor_spawn(&D_80123A08);
        Scene12_area_change_set(3U);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 1) {
        target = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(target, s8 *, 9) = 1;
        M2C_FIELD(target, s8 *, 0xA) = 0;
    }
}

#include "stage_part_80103b0c.h"

/* Cue routine: gives the slot 1 big actor action 2 in frame 0, action 3 in frame 0x78 and action 4 in frame
   0x1C2 (byte 9, here `anim`). Clears its byte 0xD, which holds the animation still, in frame 0x32 and with
   the last two. */
void Scene12_cue_1_1(Work80103B0C *scene) {
    Part80103B0C *part;

    if (scene->timer == 0) {
        part = scene->part;
        scene->step = 0;
        part->anim = 2;
        part->frame = 0;
    }
    if (scene->timer == 0x32) {
        part = scene->part;
        part->flag = 0;
    }
    if (scene->timer == 0x78) {
        part = scene->part;
        part->anim = 3;
        part->frame = 0;
        part->flag = 0;
    }
    if (scene->timer == 0x1C2) {
        part = scene->part;
        part->anim = 4;
        part->frame = 0;
        part->flag = 0;
    }
}

/* Cue routine: gives the slot 1 big actor action 5 in frame 0 and in frame 0x1E clears its byte 0xD, so that
   its animation runs. */
void Scene12_cue_1_2(u8 *scene) {
    u8 *target;

    if (*(s32 *)(scene + 0x10) == 0) {
        target = *(u8 **)(scene + 0x28);
        target[9] = 5;
        target[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x1E) {
        target = *(u8 **)(scene + 0x28);
        target[0xD] = 0;
    }
}

/* Does nothing. */
void Scene12_cue_1_3(void) {
}

/* Cue routine: gives the slot 1 big actor action 6 in frame 0 and action 7 in frame 0x1E. */
void Scene12_cue_1_4(u8 *scene) {
    u8 *target;

    if (*(s32 *)(scene + 0x10) == 0) {
        target = *(u8 **)(scene + 0x28);
        target[9] = 6;
        target[0xA] = 0;
        target[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x1E) {
        target = *(u8 **)(scene + 0x28);
        target[9] = 7;
        target[0xA] = 0;
        target[0xD] = 0;
    }
}

extern u8 D_80123A1C[];
extern u8 D_80123EF6[];

/* Cue routine, first frame: spawns the slot 2 actor, gives the slot 1 big actor action 8 and sets up
   background layers 1 to 4 from a table. */
void Scene12_cue_1_5(u8 *scene) {
    s32 i;
    s32 off;
    u8 *src;
    u8 *target;

    if (*(s32 *)(scene + 0x10) == 0) {
        Sce_actor_spawn((M2C_UNK *)D_80123A1C);
        target = *(u8 **)(scene + 0x28);
        target[9] = 8;
        target[0xA] = 0;
        i = 1;
        src = D_80123EF6;
        off = 0x38;
        for (; i < 5; i++) {
            *((u8 *)&Bg_layers + off) = src[0];
            *(u16 *)((u8 *)&D_800BBAB0 + off) = *(u16 *)(src + 2);
            *(u16 *)((u8 *)&D_800BBAB2 + off) = *(u16 *)(src + 4);
            off += 0x38;
        }
    }
}

/* Cue routine: frees the slot 2 actor, turns layers 1 to 4 off and moves the slot 1 big actor through
   actions 9, 0xA and 0xB at set cue frames. */
void Scene12_cue_1_6(u8 *scene) {
    u8 *target;
    s32 i;
    s32 offset;

    if (*(s32 *)(scene + 0x10) == 0) {
        Actor_free(*(void **)(scene + 0x2C));
        for (i = 1, offset = 0x38; i < 5; i++, offset += 0x38) {
            (&Bg_layers)[offset] = 0;
        }
        target = *(u8 **)(scene + 0x28);
        target[9] = 9;
        target[0xA] = 0;
        target[0xD]++;
    }
    if (*(s32 *)(scene + 0x10) == 0x6E) {
        target = *(u8 **)(scene + 0x28);
        target[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0xBE) {
        target = *(u8 **)(scene + 0x28);
        target[9] = 0xA;
        target[0xA] = 0;
        target[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0xFA) {
        target = *(u8 **)(scene + 0x28);
        target[9] = 0xB;
        target[0xA] = 0;
        target[0xD] = 0;
    }
}

/* Does nothing. */
void Scene12_cue_1_7(void) {
}

/* Cue routine: gives the slot 1 big actor action 0xC in the first frame. */
void Scene12_cue_1_8(void *scene) {
    void *target;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        target = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(target, s8 *, 9) = 0xC;
        M2C_FIELD(target, s8 *, 0xA) = 0;
        M2C_FIELD(target, s8 *, 0xD) = 0;
    }
}

/* Cue routine: gives the slot 1 big actor action 0xD in the first frame. */
void Scene12_cue_1_9(void *scene) {
    void *target;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        target = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(target, s8 *, 9) = 0xd;
        M2C_FIELD(target, s8 *, 0xA) = 0;
        M2C_FIELD(target, s8 *, 0xD) = 0;
    }
}

/* Cue routine: gives the slot 1 big actor actions 0xE to 0x11 at cue frames 0, 0x168, 0x190 and 0x1E0. */
void Scene12_cue_1_10(u8 *scene) {
    u8 *target;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        target = *(u8 **)(scene + 0x28);
        target[9] = 0xE;
        target[0xA] = 0;
        target[0xD] = 0;
        break;
    case 0x168:
        target = *(u8 **)(scene + 0x28);
        target[9] = 0xF;
        target[0xA] = 0;
        target[0xD] = 0;
        break;
    case 0x190:
        target = *(u8 **)(scene + 0x28);
        target[9] = 0x10;
        target[0xA] = 0;
        target[0xD] = 0;
        break;
    case 0x1E0:
        target = *(u8 **)(scene + 0x28);
        target[9] = 0x11;
        target[0xA] = 0;
        target[0xD] = 0;
        break;
    }
}

/* Cue routine: gives the slot 1 big actor action 0x12 at cue frame 0x50. */
void Scene12_cue_1_11(void *scene) {
    void *target;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0x50) {
        target = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(target, s8 *, 9) = 0x12;
        M2C_FIELD(target, s8 *, 0xA) = 0;
        M2C_FIELD(target, s8 *, 0xD) = 0;
    }
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Asks for a seamless change to area `area` of stage 6, arriving at 0,0,0 with no fade. */
void Scene12_area_change_set(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 6;
    Area_change_area_no = area;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Does nothing. */
void func_80103F34(void) {
}

/* Scene cue: message 1 and player animation 0x35 on frame 1; moves on once no message is up. */
void Scene13_cue_0_1(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        MojiTaskExec2(0, 1);
        Player_place_anim = 0x35;
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

extern s8 Player_place_anim;

/* Scene cue: message 5 at frame 0x1F, player animation 0x2D at 0x29, next cue at frame 0x34
   whether or not the message is still up. */
void Scene13_cue_0_2(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1F) {
        MojiTaskExec2(0, 5);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x29) {
        Player_place_anim = 0x2D;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) >= 0x34) {
        Sce_cue_next();
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();
extern M2C_UNK Scene13_actor_tbl;

/* Scene cue: at frame 0x1E spawns the scene's first actor (model variant 0, animation 0,
   heading 0x800) and moves on. */
void Scene13_cue_0_3(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        Sce_actor_spawn(&Scene13_actor_tbl);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 3) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xD) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s16 *, 0x56) = 0x800;
        Sce_cue_next();
    }
}

#define OBJ (*(u8 **)(work + 0x24))
/* Scene cue: puts the slot 0 actor in mode 2 (driven by the scene) and walks it forward for 90
   frames. Once no message is up it sets the player and that actor to fixed places for the next cue. */
void Scene13_cue_1_0(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        *(s16 *)(OBJ + 0x44) = 0x140;
        OBJ[0xE] = 2;
        OBJ[0xD] = 1;
        OBJ[8] = 2;
    }
    if (*(s32 *)(work + 0x10) == 0x5B) {
        *(s16 *)(OBJ + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) > 0x5A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x329;
        Player_place_y = -0x301;
        Player_place_z = 0x498;
        Player_place_x_fixed = 0x3290000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x4980000;
        Player_place_heading = 0x4F6;
        Player_place_anim = 0x30;
        *(s16 *)(OBJ + 0x14) = 0x2CE;
        *(s16 *)(OBJ + 0x16) = -0x301;
        *(s16 *)(OBJ + 0x18) = 0x4C0;
        *(s32 *)(OBJ + 0x1C) = 0x2CE0000;
        *(s32 *)(OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(OBJ + 0x24) = 0x4C00000;
        *(s16 *)(OBJ + 0x56) = 0xCF6;
        OBJ[0xE] = 0;
        OBJ[0xD] = 1;
        *(s16 *)(OBJ + 0x44) = 0;
        Sce_cue_next();
    }
}
#undef OBJ

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;

#define W4OBJ (*(u8 **)(work + 0x24))
/* Scene cue: at frame 0x1F animation 8 for the slot 0 actor and message 6. After the message it
   sets the player and that actor to fixed places (actor animation 1) and moves on. */
void Scene13_cue_1_1(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        W4OBJ[0xE] = 8;
        W4OBJ[0xD] = 1;
        MojiTaskExec2(0, 6);
    }
    if (*(s32 *)(work + 0x10) > 0x32 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x269;
        Player_place_y = -0x301;
        Player_place_z = 0x382;
        Player_place_x_fixed = 0x2690000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x3820000;
        Player_place_heading = 0x800;
        Player_place_anim = 0xC;
        *(s16 *)(W4OBJ + 0x14) = 0x1A1;
        *(s16 *)(W4OBJ + 0x16) = -0x301;
        *(s16 *)(W4OBJ + 0x18) = 0x385;
        *(s32 *)(W4OBJ + 0x1C) = 0x1A10000;
        *(s32 *)(W4OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(W4OBJ + 0x24) = 0x3850000;
        *(s16 *)(W4OBJ + 0x56) = 0x800;
        W4OBJ[0xE] = 1;
        W4OBJ[0xD] = 1;
        Sce_cue_next();
    }
}

/* Scene cue: the slot 0 actor gets forward speed 0x40 and the player's place advances 5 units of
   Z a frame. At frame 0x96 asks for a change to area 1 of stage 6 and sets scene byte 0xB, which
   ends this part of the scene. */
s32 Scene13_cue_1_2(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x44) = 0x40;
    }
    Player_place_z_fixed += 0x50000;
    Player_place_z = Player_place_z_fixed >> 16;
    if (*(s32 *)(scene + 0x10) == 0x96) {
        Area_change_stage_no = 6;
        Area_change_fade_out = 0xA;
        Area_change_state = 1;
        Area_change_area_no = 1;
        Area_change_pos_from_list = 0;
        Area_change_fade_in = 0xFF;
        scene[0xB] = 1;
        scene[0xA] = 0;
        Sce_cue_next();
    }
}

/* Does nothing. */
void func_801043F4(void) {
}

/* Scene cue, first frame only: places the player, spawns four scene actors and sets their
   heading and speed. It does not move on by itself. */
void Scene13_cue_2_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_x = -0x4E;
        Player_place_y = -1;
        Player_place_z = -0x51;
        Player_place_x_fixed = -0x4E0000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = -0x510000;
        Player_place_heading = 0x800;
        Player_place_anim = 0x30;
        Sce_actor_spawn(&Scene13_actor_tbl);
        (*(u8 **)(scene + 0x24))[3] = 0;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x14) = 0x51;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x16) = -1;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x18) = -0x51;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x1C) = 0x510000;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x20) = -0x10000;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x24) = -0x510000;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x56) = 0x800;
        (*(u8 **)(scene + 0x24))[0xE] = 0;
        (*(u8 **)(scene + 0x24))[0xD] = 1;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x44) = 0;
        Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x14));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x28));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x3C));
        *(s16 *)(*(u8 **)(scene + 0x28) + 0x56) = 0;
        *(s16 *)(*(u8 **)(scene + 0x28) + 0x44) = 0;
        *(s16 *)(*(u8 **)(scene + 0x2C) + 0x56) = 0;
        *(s16 *)(*(u8 **)(scene + 0x2C) + 0x44) = 0;
        *(s16 *)(*(u8 **)(scene + 0x30) + 0x56) = 0x800;
        *(s16 *)(*(u8 **)(scene + 0x30) + 0x44) = 0;
    }
}

/* Does nothing. */
void func_801045AC(void) {
}

/* Scene cue: once the slot 1 actor is in mode 1, puts slots 1 to 3 in mode 2 (driven by the
   scene). At frame 0x3D hides the player and the slot 0 actor and moves on. */
void Scene13_cue_2_2(u8 *scene) {
    u8 *first = *(u8 **)(scene + 0x28);

    if (first[8] == 1) {
        first[8] = 2;
        (*(u8 **)(scene + 0x2C))[8] = 2;
        (*(u8 **)(scene + 0x30))[8] = 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x3D) {
        s8 mask = ~2;

        Sce_cue_next();
        *(u8 *)&Player_work &= mask;
        **(u8 **)(scene + 0x24) &= mask;
    }
}

/* Scene cue: at frame 0x1F animation 8 for the slot 1 actor and message 0x37; moves on from
   frame 0x33 once no message is up. */
void Scene13_cue_2_3(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x37);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: shows the slot 0 actor; at frame 0x10 gives it animation 8 and opens message 0x38;
   moves on from frame 0x20 once no message is up. */
void Scene13_cue_2_4(u8 *work)
{
    if (*(s32 *)(work + 0x10) == 1) {
        (*(u8 **)(work + 0x24))[0] |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x24))[0xE] = 8;
        (*(u8 **)(work + 0x24))[0xD] = 1;
        MojiTaskExec2(0, 0x38);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

#include "stage_w5_flagbyte.h"

/* Scene cue: shows the player; at frame 0x10 animation 8 for the slot 2 actor and message 0x39;
   moves on from frame 0x20 once no message is up. */
void Scene13_cue_2_5(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        ((W5FlagByte *)&Player_work)->flags |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x2C))[0xE] = 8;
        (*(u8 **)(work + 0x2C))[0xD] = 1;
        MojiTaskExec2(0, 0x39);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 1 actor and message 0x3A; moves on from
   frame 0x20 once no message is up. */
void Scene13_cue_2_6(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x3a);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 2 actor and message 0x3B; moves on from
   frame 0x20 once no message is up. */
void Scene13_cue_2_7(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3b);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

#include "stage_event_8010494c.h"

/* Scene cue: two sounds; at frame 0x1F message 0x3C and animations for the slot 2 and slot 0
   actors. For 31 frames then the player turns by 0x40 a frame and the slot 0 actor the other way.
   Moves on from frame 0x4A once no message is up. The struct's field names are not the meaning. */
void Scene13_cue_2_8(Work8010494C *scene) {
    if (scene->timer == 0x10) {
        Sound_call(0x18C, 0, 0);
    }
    if (scene->timer == 0x1F) {
        Sound_call(0x18D, 0, 0);
        scene->lamp->kind = 8;
        scene->lamp->request = 1;
        MojiTaskExec2(0, 0x3C);
        scene->door->kind = 1;
        scene->door->request = 1;
        Player_place_anim = 0xC;
    }
    if ((u32)(scene->timer - 0x20) < 0x1F) {
        ((Short8010494C *)&Player_place_heading)->value += 0x40;
        scene->door->height -= 0x40;
    }
    if (scene->timer == 0x3F) {
        scene->door->kind = 0;
        scene->door->request = 1;
        Player_place_anim = 0x30;
    }
    if (scene->timer >= 0x4A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: from frame 0x10 the slot 3 actor moves forward (animation 1, speed 0x3C) with
   message 0x3D; it stops at frame 0x56. Moves on once no message is up. */
void Scene13_cue_2_9(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x30))[0xE] = 1;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0x3C;
        MojiTaskExec2(0, 0x3D);
    }
    if (*(s32 *)(work + 0x10) >= 0x56) {
        (*(u8 **)(work + 0x30))[0xE] = 0;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) >= 0x57 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 2 actor and message 0x3E; moves on from
   frame 0x20 once no message is up. */
void Scene13_cue_2_10(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3e);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 1 actor and message 0x3F. Once it is over
   (frame 0x20 or later) hides the player and moves on. */
void Scene13_cue_2_11(u8 *scene) {
    u8 *player;

    if (*(s32 *)(scene + 0x10) == 0x10) {
        (*(u8 **)(scene + 0x28))[0xE] = 8;
        (*(u8 **)(scene + 0x28))[0xD] = 1;
        MojiTaskExec2(0, 0x3F);
    }
    if (*(s32 *)(scene + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        player = (u8 *)&Player_work;
        *player &= 0xFD;
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 2 actor and message 0x40; moves on from
   frame 0x20 once no message is up. */
void Scene13_cue_2_12(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x40);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Does nothing. */
void func_80104D20(void) {
}

/* Scene cue: player animation 0x82 and message 2 on frame 1; moves on once no message is up. */
void Scene13_cue_10_1(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        *(u8 *)&Player_place_anim = 0x82;
        MojiTaskExec2(0, 2);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: message 7 at frame 0x1F, player animation 0x2D at 0x29, next cue at frame 0x34
   whether or not the message is still up. */
void Scene13_cue_10_2(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1F) {
        MojiTaskExec2(0, 7);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x29) {
        Player_place_anim = 0x2D;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) >= 0x34) {
        Sce_cue_next();
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();

/* Scene cue: at frame 0x1E spawns the scene's first actor (model variant 0, animation 0,
   heading 0x800) and moves on. */
void Scene13_cue_10_3(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        Sce_actor_spawn(&Scene13_actor_tbl);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 3) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xD) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s16 *, 0x56) = 0x800;
        Sce_cue_next();
    }
}

#define OBJ (*(u8 **)(work + 0x24))
/* Scene cue: puts the slot 0 actor in mode 2 (driven by the scene) and walks it forward for 90
   frames. Once no message is up it sets the player and that actor to fixed places for the next cue. */
void Scene13_cue_11_0(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        *(s16 *)(OBJ + 0x44) = 0x140;
        OBJ[0xE] = 2;
        OBJ[0xD] = 1;
        OBJ[8] = 2;
    }
    if (*(s32 *)(work + 0x10) == 0x5B) {
        *(s16 *)(OBJ + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) > 0x5A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x329;
        Player_place_y = -0x301;
        Player_place_z = 0x498;
        Player_place_x_fixed = 0x3290000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x4980000;
        Player_place_heading = 0x4F6;
        Player_place_anim = 0x30;
        *(s16 *)(OBJ + 0x14) = 0x2CE;
        *(s16 *)(OBJ + 0x16) = -0x301;
        *(s16 *)(OBJ + 0x18) = 0x4C0;
        *(s32 *)(OBJ + 0x1C) = 0x2CE0000;
        *(s32 *)(OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(OBJ + 0x24) = 0x4C00000;
        *(s16 *)(OBJ + 0x56) = 0xCF6;
        OBJ[0xE] = 0;
        OBJ[0xD] = 1;
        *(s16 *)(OBJ + 0x44) = 0;
        Sce_cue_next();
    }
}
#undef OBJ

/* Scene cue: at frame 0x1F animation 8 for the slot 0 actor and message 8; moves on from frame
   0x33 once no message is up. */
void Scene13_cue_11_1(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x24)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x24)[0xD] = 1;
        MojiTaskExec2(0, 0x8);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x1F player animation 0x32 and message 9; moves on from frame 0x33 once no
   message is up. */
void Scene13_cue_11_2(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        Player_place_anim = 0x32;
        MojiTaskExec2(0, 9);
    }
    if (*(s32 *)(work + 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

#undef W4OBJ
#define W4OBJ (*(u8 **)(work + 0x24))
/* Scene cue: at frame 0x1F animation 0x12 for the slot 0 actor and message 0xA. After the
   message it sets the player and that actor to fixed places (actor animation 1) and moves on. */
void Scene13_cue_11_3(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        W4OBJ[0xE] = 18;
        W4OBJ[0xD] = 1;
        MojiTaskExec2(0, 10);
    }
    if (*(s32 *)(work + 0x10) > 0x32 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x269;
        Player_place_y = -0x301;
        Player_place_z = 0x382;
        Player_place_x_fixed = 0x2690000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x3820000;
        Player_place_heading = 0x800;
        Player_place_anim = 0xC;
        *(s16 *)(W4OBJ + 0x14) = 0x1A1;
        *(s16 *)(W4OBJ + 0x16) = -0x301;
        *(s16 *)(W4OBJ + 0x18) = 0x385;
        *(s32 *)(W4OBJ + 0x1C) = 0x1A10000;
        *(s32 *)(W4OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(W4OBJ + 0x24) = 0x3850000;
        *(s16 *)(W4OBJ + 0x56) = 0x800;
        W4OBJ[0xE] = 1;
        W4OBJ[0xD] = 1;
        Sce_cue_next();
    }
}

/* Scene cue: the slot 0 actor gets forward speed 0x40 and the player's place advances 5 units of
   Z a frame. At frame 0x96 asks for a change to area 4 of stage 6 and sets scene byte 0xB, which
   ends this part of the scene. */
void Scene13_cue_11_4(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x44) = 0x40;
    }
    Player_place_z_fixed += 0x50000;
    Player_place_z = Player_place_z_fixed >> 16;
    if (*(s32 *)(scene + 0x10) == 0x96) {
        Area_change_state = 1;
        Area_change_pos_from_list = 0;
        Area_change_stage_no = 6;
        Area_change_area_no = 4;
        Area_change_fade_out = 0xA;
        Area_change_fade_in = 0xFF;
        scene[0xB] = 1;
        scene[0xA] = 0;
        Sce_cue_next();
    }
}

/* Does nothing. */
void func_801052E8(void) {
}

/* Scene cue, first frame only: places the player, spawns four scene actors and sets their
   heading and speed. It does not move on by itself. */
void Scene13_cue_12_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_x = -0x4E;
        Player_place_y = -1;
        Player_place_z = -0x51;
        Player_place_x_fixed = -0x4E0000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = -0x510000;
        Player_place_heading = 0x800;
        Player_place_anim = 0x30;
        Sce_actor_spawn(&Scene13_actor_tbl);
        (*(u8 **)(scene + 0x24))[3] = 0;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x14) = 0x51;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x16) = -1;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x18) = -0x51;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x1C) = 0x510000;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x20) = -0x10000;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x24) = -0x510000;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x56) = 0x800;
        (*(u8 **)(scene + 0x24))[0xE] = 0;
        (*(u8 **)(scene + 0x24))[0xD] = 1;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x44) = 0;
        Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x14));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x28));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x3C));
        *(s16 *)(*(u8 **)(scene + 0x28) + 0x56) = 0;
        *(s16 *)(*(u8 **)(scene + 0x28) + 0x44) = 0;
        *(s16 *)(*(u8 **)(scene + 0x2C) + 0x56) = 0;
        *(s16 *)(*(u8 **)(scene + 0x2C) + 0x44) = 0;
        *(s16 *)(*(u8 **)(scene + 0x30) + 0x56) = 0x800;
        *(s16 *)(*(u8 **)(scene + 0x30) + 0x44) = 0;
    }
}

/* Does nothing. */
void func_801054A0(void) {
}

/* Scene cue: once the slot 1 actor is in mode 1, puts slots 1 to 3 in mode 2 (driven by the
   scene). At frame 0x3D hides the player and the slot 0 actor and moves on. */
void func_801054A8(u8 *scene) {
    u8 *first = *(u8 **)(scene + 0x28);

    if (first[8] == 1) {
        first[8] = 2;
        (*(u8 **)(scene + 0x2C))[8] = 2;
        (*(u8 **)(scene + 0x30))[8] = 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x3D) {
        s8 mask = ~2;

        Sce_cue_next();
        *(u8 *)&Player_work &= mask;
        **(u8 **)(scene + 0x24) &= mask;
    }
}

/* Scene cue: at frame 0x1F animation 8 for the slot 1 actor and message 0x37; moves on from
   frame 0x33 once no message is up. */
void func_80105548(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x37);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: shows the slot 0 actor; at frame 0x10 gives it animation 8 and opens message 0x38;
   moves on from frame 0x20 once no message is up. */
void func_801055D0(u8 *work)
{
    if (*(s32 *)(work + 0x10) == 1) {
        (*(u8 **)(work + 0x24))[0] |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x24))[0xE] = 8;
        (*(u8 **)(work + 0x24))[0xD] = 1;
        MojiTaskExec2(0, 0x38);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue that no cue list found reaches: shows the player; at frame 0x10 animation 8 for the
   slot 2 actor and message 0x41; moves on from frame 0x20 once no message is up. */
void func_80105680(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        ((W5FlagByte *)&Player_work)->flags |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x2C))[0xE] = 8;
        (*(u8 **)(work + 0x2C))[0xD] = 1;
        MojiTaskExec2(0, 0x41);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue that no cue list found reaches: at frame 0x10 animation 8 for the slot 1 actor and
   message 0x42; moves on from frame 0x20 once no message is up. */
void func_80105730(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x42);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue that no cue list found reaches: at frame 0x10 animation 8 for the slot 2 actor and
   message 0x43; moves on from frame 0x20 once no message is up. */
void func_801057B8(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x43);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Runs the timed door-opening events. */

/* Scene cue: two sounds; at frame 0x1F message 0x3C and animations for the slot 2 and slot 0
   actors. For 31 frames then the player turns by 0x40 a frame and the slot 0 actor the other way.
   Moves on from frame 0x4A once no message is up. The struct's field names are not the meaning. */
void func_80105840(Work8010494C *scene) {
    if (scene->timer == 0x10) {
        Sound_call(0x18C, 0, 0);
    }
    if (scene->timer == 0x1F) {
        Sound_call(0x18D, 0, 0);
        scene->lamp->kind = 8;
        scene->lamp->request = 1;
        MojiTaskExec2(0, 0x3C);
        scene->door->kind = 1;
        scene->door->request = 1;
        Player_place_anim = 0xC;
    }
    if ((u32)(scene->timer - 0x20) < 0x1F) {
        ((Short8010494C *)&Player_place_heading)->value += 0x40;
        scene->door->height -= 0x40;
    }
    if (scene->timer == 0x3F) {
        scene->door->kind = 0;
        scene->door->request = 1;
        Player_place_anim = 0x30;
    }
    if (scene->timer >= 0x4A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: from frame 0x10 the slot 3 actor moves forward (animation 1, speed 0x3C) with
   message 0x3D; it stops at frame 0x56. Moves on once no message is up. */
void func_801059A0(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x30))[0xE] = 1;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0x3C;
        MojiTaskExec2(0, 0x3D);
    }
    if (*(s32 *)(work + 0x10) >= 0x56) {
        (*(u8 **)(work + 0x30))[0xE] = 0;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) >= 0x57 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 2 actor and message 0x3E; moves on from
   frame 0x20 once no message is up. */
void func_80105A68(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3e);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 1 actor and message 0x3F. Once it is over
   (frame 0x20 or later) hides the player and moves on. */
void func_80105AF0(u8 *scene) {
    u8 *player;

    if (*(s32 *)(scene + 0x10) == 0x10) {
        (*(u8 **)(scene + 0x28))[0xE] = 8;
        (*(u8 **)(scene + 0x28))[0xD] = 1;
        MojiTaskExec2(0, 0x3F);
    }
    if (*(s32 *)(scene + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        player = (u8 *)&Player_work;
        *player &= 0xFD;
        Sce_cue_next();
    }
}

/* Scene cue: at frame 0x10 animation 8 for the slot 2 actor and message 0x40; moves on from
   frame 0x20 once no message is up. */
void func_80105B8C(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x40);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Moves on to the next scene cue at once. No cue list or call that reaches it was found. */
void func_80105C14(void) {
    Sce_cue_next();
}

/* Does nothing. */
void func_80105C34(void) {
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_flag_pick_2E0(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK Scene13_camera_script;
extern M2C_UNK Scene13_camera_629_script;
extern M2C_UNK Scene13_cue_tbl;
extern M2C_UNK Scene13_cue_629_tbl;

/* Takes the camera for the scene and picks its camera script and cue list by story flag 0x629
   (when set it also keeps only flag 0x2E1 of the 0x2E0 group). Clears scene bytes 0xA and 0xB and
   the word at 0xC and sets flag 0x52C. */
void Scene13_cue_start(void *scene) {
    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x629) != 0) {
        Sce_camera_script = &Scene13_camera_629_script;
        M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene13_cue_629_tbl;
        Sce_flag_pick_2E0(0x2E1);
    } else {
        Sce_camera_script = &Scene13_camera_script;
        M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene13_cue_tbl;
    }
    M2C_FIELD(scene, s8 *, 0xB) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    M2C_FIELD(scene, s32 *, 0xC) = 0;
    M2C_FIELD(scene, s8 *, 0xB) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    Sce_flag_on(0x52C);
}


/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void func_80105CE0(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(04);
#include "stage_scene_80105d20.h"

/* Scene 0x13. Takes control and runs the cues in two parts with an area change between them
   (area 1, or area 4 with flag 0x629). Each part can be skipped; a skip jumps to steps that place
   the player and actors as the part would have left them. At the end it sets flag 0x2C, clears
   flag 0x7E0, advances the story phase and spawns two actors. */
void Scene13_main(void *arg) {
    extern u8 Area_change_work[];
    extern void func_80105CE0();
    extern M2C_UNK Sce_phase_advance();
    extern M2C_UNK Moji_task_kill(M2C_UNK);
    Scene_80105D20 *scene = arg;
    Player_80105D20 *player = (Player_80105D20 *)&Player_work;
    s32 unused[4];

    switch (scene->phase) {
    case 0:
        Screen_fade_start(2);
        Scene13_cue_start(scene);
        scene->phase++;
        player->actor.flags |= 3;
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player)) {
            player->actor.routine = 3;
            player->actor.step = 1;
            player->zoom = 0x30;
            player->eye.x = 0x200;
            player->eye.y = -0x301;
            player->eye.z = 0x2E8;
            player->eyeFixed.x = 0x2000000;
            player->eyeFixed.y = -0x3010000;
            player->eyeFixed.z = 0x2E80000;
            player->eyeRot.x = 0;
            player->eyeRot.y = 0x800;
            player->eyeRot.z = 0;
            player->control |= 0x10;
            scene->phase++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 2:
        if (Screen_fade_state == 0) {
            scene->phase++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 3:
        Pad_script_held = 0;
        player->control |= 0x20;
        scene->ready = 1;
        Sce_cue_next();
        scene->phase++;
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 4:
        if (scene->skip != 0) {
            scene->phase++;
            break;
        }
        if (Sce_skip_check() != 0 && scene->ready == 1) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
            scene->phase = 12;
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 5:
        if (((Fade_80105D20 *)&Area_change_state)->mode == 2) {
            Actor_free(scene->partner);
            scene->phase++;
            ((Fade_80105D20 *)&Area_change_state)->mode++;
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 6:
        if (Area_change_state == 0) {
            Screen_fade_start(2);
            Sce_camera_start(0, 0, 0);
            scene->phase++;
            Sce_cue_next();
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 7:
        scene->phase++;
        Sce_cue_next();
        break;
    case 8:
        if (Screen_fade_state == 0) {
            scene->ready = 1;
            scene->phase++;
            Sce_cue_next();
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 9:
        if (scene->done == 0xFF) {
            scene->phase++;
            break;
        }
        if (Sce_skip_check() != 0 && scene->ready == 1) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
            scene->phase = 16;
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 10:
        if (Screen_fade_state == 0) {
            scene->phase++;
        }
        break;
    case 11:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            ((Actor_80105D20 *)&Player_work)->flags |= 2;
            Pl_control_return(&Player_work);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            scene->partner->kind = scene->parts[2]->kind = 1;
            scene->partner->routine = scene->parts[2]->routine = 0;
            scene->partner->script = 0x46;
            scene->parts[2]->script = 0x47;
            scene->partner->pos.x = 0x6F;
            scene->partner->pos.z -= 0x14;
            scene->parts[2]->pos.x += 0xA;
            scene->parts[2]->pos.z = -0x13D;
            Actor_free(scene->parts[0]);
            Actor_free(scene->parts[1]);
            Actor_free(scene->parts[2]);
            Sce_actor_spawn(&D_80123F4C);
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123F4C + 0x14));
            Sce_flag_on(0x2C);
            Sce_flag_off(0x7E0);
            Sce_phase_advance();
            scene->active = 0;
        }
        break;
    case 12: {
        u8 *fade = Area_change_work;

        Area_change_state = 1;
        Area_change_stage_no = 6;
        if (Sce_flag_test(0x629) != 0) {
            Area_change_area_no = 4;
        } else {
            Area_change_area_no = 1;
        }
        fade[0x19] = 9;
        fade[0x15] = 0;
        fade[0x18] = 0xFF;
        scene->phase++;
        break;
    }
    case 13:
        if (((Fade_80105D20 *)&Area_change_state)->mode == 2) {
            Actor_free(scene->partner);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            scene->phase++;
            ((Fade_80105D20 *)&Area_change_state)->mode++;
        }
        break;
    case 14:
        if (Area_change_state == 0) {
            player->actor.pos.x = player->eye.x = -0x4E;
            player->actor.pos.y = player->eye.y = -1;
            player->actor.pos.z = player->eye.z = -0x51;
            player->actor.fixed.x = player->eyeFixed.x = -0x4E0000;
            player->actor.fixed.y = player->eyeFixed.y = -0x10000;
            player->actor.fixed.z = player->eyeFixed.z = -0x510000;
            player->actor.rot.y = player->eyeRot.y = 0x800;
            player->zoom = 0x30;
            ((Actor_80105D20 *)&Player_work)->flags |= 2;
            Sce_actor_spawn(&Scene13_actor_tbl);
            scene->partner->pos.x = 0x6F;
            scene->partner->pos.y = -1;
            scene->partner->pos.z = -0x65;
            scene->partner->fixed.x = 0x6F0000;
            scene->partner->fixed.y = -0x10000;
            scene->partner->fixed.z = -0x650000;
            scene->partner->rot.y = 0;
            scene->partner->motion = 0;
            scene->partner->request = 1;
            scene->partner->speed = 0;
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x50));
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x64));
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene13_actor_tbl + 0x3C));
            scene->partner->kind = scene->parts[2]->kind = 1;
            scene->parts[2]->pos.x += 0xA;
            scene->parts[2]->pos.z = -0x13D;
            scene->partner->routine = scene->parts[2]->routine = 0;
            scene->partner->script = 0x46;
            scene->parts[2]->script = 0x47;
            scene->parts[0]->rot.y = 0;
            scene->parts[0]->speed = 0;
            scene->parts[1]->rot.y = 0;
            scene->parts[1]->speed = 0;
            scene->parts[2]->rot.y = 0x800;
            scene->parts[2]->speed = 0;
            Screen_fade_start(1);
            scene->phase++;
        }
        break;
    case 15:
        if (Screen_fade_state == 0) {
            Sce_flag_on(0x2C);
            Pl_control_return(&Player_work);
            Actor_free(scene->parts[3]);
            Actor_free(scene->parts[4]);
            Actor_free(scene->parts[2]);
            Sce_actor_spawn(&D_80123F4C);
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123F4C + 0x14));
            Sce_flag_off(0x7E0);
            Sce_phase_advance();
            scene->active = 0;
        }
        break;
    case 16:
        ((Actor_80105D20 *)&Player_work)->flags |= 2;
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        scene->partner->pos.x = 0x6F;
        scene->partner->pos.y = -1;
        scene->partner->pos.z = -0x65;
        scene->partner->fixed.x = 0x6F0000;
        scene->partner->fixed.y = -0x10000;
        scene->partner->fixed.z = -0x650000;
        scene->partner->rot.y = 0;
        scene->partner->motion = 0;
        scene->partner->request = 1;
        scene->partner->speed = 0;
        scene->partner->kind = scene->parts[2]->kind = 1;
        scene->parts[2]->pos.x += 0xA;
        scene->parts[2]->pos.z = -0x13D;
        Actor_free(scene->parts[0]);
        Actor_free(scene->parts[1]);
        Actor_free(scene->parts[2]);
        Sce_actor_spawn(&D_80123F4C);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123F4C + 0x14));
        scene->partner->routine = scene->parts[2]->routine = 0;
        scene->partner->script = 0x46;
        scene->parts[2]->script = 0x47;
        scene->parts[2]->rot.y = 0x800;
        scene->parts[2]->speed = 0;
        Sce_flag_on(0x2C);
        Pl_control_return(&Player_work);
        Actor_free(scene->parts[0]);
        Actor_free(scene->parts[1]);
        Actor_free(scene->parts[2]);
        Sce_flag_off(0x7E0);
        Sce_phase_advance();
        scene->active = 0;
        break;
    }
}

RODATA_FILE(05);
/* The player's scripted routine in this scene (picked by byte 0xC): waits for cue part 1, moves 300 units
 * along Z in 60 frames, turns to heading 0x700 and at cue part 5 to 0x800. The 0x64 added to X is in 16.16
 * units, too small to be seen. */
void Scene1A_player_walk(void *player_obj) {
    extern u8 Scene_work[];
    typedef struct {
        u8 pad0[0xD];
        s8 step, timer;
        u8 padF[0x428 - 0xF];
        s32 x, y, z;
        u8 pad434[0x442 - 0x434];
        s16 angle;
        u8 pad444[0x448 - 0x444];
        u8 action;
    } Actor_80106618;
    Actor_80106618 *player = player_obj;
    u8 *scene = Scene_work;

    switch (player->step) {
    case 0:
        player->action = 0x30;
        player->step++;
        break;
    case 1:
        if (scene[9] == 1) {
            player->step++;
        }
        break;
    case 2:
        player->action = 0xC;
        player->timer = 0;
        player->step++;
        break;
    case 3:
        player->timer++;
        player->z += 0x50000;
        if (player->timer == 0x3C) {
            player->step++;
        }
        break;
    case 4:
        player->angle = 0x700;
        player->action = 0x30;
        player->x += 0x64;
        player->step++;
        break;
    case 5:
        if (scene[9] == 5) {
            player->angle = 0x800;
            player->step++;
        }
        break;
    case 6:
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_801245AC[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80106720(void *player) {
    D_801245AC[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_heading;

/* Scene cue, first frame only: puts the player at (0, 0, -450) with heading 0x800. */
void Scene1A_cue_0_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_z_fixed = 0xFE3E0000;
        Player_place_x_fixed = 0;
        Player_place_y_fixed = 0;
        Player_place_heading = 0x800;
    }
}

/* Does nothing. */
void func_801067BC(void) {
}

/* Does nothing. */
void func_801067C4(void) {
}

extern s32 D_800B51BC;
extern u8 Scene1A_actor_tbl[];
extern u8 Scene1A_camera_script[];
extern u8 Scene1A_cue_tbl[];

/* Takes the camera, sets the scene's camera script and cue list, spawns its two actors (bit 0x20 of byte 6
 * cleared, so that an area change frees them) and puts the player in the scripted mode. */
void Scene1A_cue_start(u8 *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = (M2C_UNK *)Scene1A_camera_script;
    *(u8 **)(scene + 0xA4) = Scene1A_cue_tbl;
    for (i = 0; i < 2; i++) {
        u8 *entry = (u8 *)Sce_actor_spawn((M2C_UNK *)&Scene1A_actor_tbl[i * 0x14]);
        entry[6] &= 0xDF;
    }
    Player_mode = 3;
    Player_action = 1;
    D_800B51BC = 0;
}


/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void func_8010687C(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad01[3];
    /* 0x04 */ u8 step;
    /* 0x05 */ u8 pad05[0x9F];
    /* 0xA4 */ u8 *script;
} Event_801068BC;

extern s8 D_800989FD;
M2C_UNK Sce_phase_advance();
M2C_UNK Sce_karma_add(s16);
M2C_UNK Moji_task_kill(M2C_UNK);
void func_8010687C(ENTITY_WORK *work);

/* Scene 0x1A: takes control and runs the cues and the player's scripted routine until the shot
   is 0xFF. A skip closes the message, resets the camera and sets flag 0x52B. Both ways end by
   returning control, adding karma entry 0x16 and advancing the story phase. */
void Scene1A_main(Event_801068BC *event) {
    switch (event->step) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Scene1A_cue_start((u8 *)event);
            Sce_camera_move();
            event->step++;
        }
        break;
    case 1:
    case 2:
        event->step++;
        break;
    case 3:
        if (*event->script == 0xFF) {
            event->step++;
        }
        if (Sce_skip_check() != 0) {
            event->step = 0xA;
        }
    case 4:
        func_8010687C((u8 *)event);
        func_80106720(&Player_work);
        Sce_camera_move();
        Sce_cue_update();
        if (event->step == 4) {
            event->step = 0xB;
        }
        break;
    case 10:
        Moji_task_kill(0);
        Cd_xa_control(0, 1, 0);
        Camera_mode = 1;
        Camera_reset();
        Sce_flag_on(0x52B);
        event->step++;
        break;
    case 11:
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        Camera_return_from_last();
        D_800989FD = 1;
        event->active = 0;
        Sce_karma_add(0x16);
        Sce_phase_advance();
        break;
    }
}

/* Asks for a change to area 0 of stage 6 with the player put at the given position and heading. */
void Scene1B_area_change_set(s16 x, s16 y, s16 z, s16 heading) {
    Area_change_state = 1;
    Area_change_stage_no = 6;
    Area_change_fade_out = 0xA;
    Area_change_area_no = 0;
    Area_change_pos = x;
    Area_change_pos_y = y;
    Area_change_pos_z = z;
    Area_change_heading = heading;
    Area_change_pos_from_list = 0;
    Area_change_fade_in = 2;
}

extern s8 Actor_pool[];
extern s8 D_800C1B88;
extern s8 Game_exit_stage_no;
extern s8 Game_exit_area_no;
extern u8 D_8012BA00;
/* First step of the scene: once control is taken, finds the live actor of kind 5, sets area 0
   of stage 6 as the game exit, makes the player take a scripted pad and sets flags 0x318 to 0x31A. */
void Scene1B_step0(u8 *work) {
    s32 i;
    u8 *partner;

    if (Pl_control_take_try(&Player_work) != 0) {
        partner = (u8 *)Actor_pool;
        for (i = 0; i < 0x10; i++, partner += 0x3C0) {
            if (*(s8 *)partner != 0 && partner[2] == 5) {
                break;
            }
        }
        *(u8 **)(work + 0x24) = partner;
        D_800C1B88 = 1;
        Game_exit_stage_no = 6;
        Game_exit_area_no = 0;
        Player_status_flag = (Player_status_flag | 0x20) & 0xBF;
        Sce_flag_on(0x318);
        Sce_flag_on(0x319);
        Sce_flag_on(0x31A);
        D_8012BA00 = 0;
        work[5] = 0;
        work[6] = 0;
        work[7] = 0;
        work[4]++;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_80106B98;

typedef struct {
    s32 x, y, z, pad;
} Fixed_80106B98;

/* An actor posed by the scene. */
typedef struct {
    u8 active, pad1, kind, variant, param;
    u8 pad5[0xD - 5];
    u8 request, motion;
    u8 padF[0x14 - 0xF];
    Vec_80106B98 pos;
    Fixed_80106B98 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed;
    u8 pad46[0x54 - 0x46];
    Vec_80106B98 rot;
} Actor_80106B98;

/* The scene task. */
typedef struct {
    u8 pad0[4];
    u8 phase, step;
    u8 pad6[0x10 - 6];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    Actor_80106B98 *partner;
    Actor_80106B98 *parts[2];
} Scene_80106B98;

/* The player, with the camera's place behind the common actor part. */
typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0x14 - 0xA];
    Vec_80106B98 pos;
    u8 pad1C[0xBD - 0x1C];
    u8 control;
    u8 padBE[0x428 - 0xBE];
    Fixed_80106B98 eyeFixed;
    Vec_80106B98 eye;
    Vec_80106B98 eyeRot;
    u8 zoom;
} Player_80106B98;

typedef struct {
    u8 pad0[0x10];
    Fixed_80106B98 pos;
    u8 pad20[0x40 - 0x20];
    Fixed_80106B98 look;
} Camera_80106B98;

typedef struct {
    s8 mode;
} Fade_80106B98;

/* Second step of the scene: messages, camera moves and turns with the actor, and two shots of
   kind 0x29 that fly past; ends with the player turning and walking off. A skip goes to the next
   step. The struct names eye and zoom are the player's place record and place animation. */
void Scene1B_step1(Scene_80106B98 *work) {
    extern u8 D_800BC730[];
    void Camera_move_to();
    s32 Vec_heading();
    u8 *Shot_alloc();
    double func_80069630(s32);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    Player_80106B98 *player = (Player_80106B98 *)&Player_work;
    Camera_80106B98 *camera = (Camera_80106B98 *)D_800BC730;
    Actor_80106B98 *actor = work->partner;
    Fixed_80106B98 target;
    s32 i;

    switch (work->step) {
    case 0:
        MojiTaskExec2(0, 0x15);
        work->step++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            target.x = actor->pos.x;
            target.y = actor->pos.y - 0x80;
            target.z = actor->pos.z - 0x102;
            Camera_move_to(&target, 0, 0, 0);
            D_8012BA00 = 1;
            work->step++;
        }
        break;
    case 2:
        if (Camera_in_move() == 0) {
            actor->motion = 8;
            actor->request = 1;
            MojiTaskExec2(0, 0x16);
            work->step++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Scene1B_area_change_set(0x200, -0x300, 0x9E1, 0);
            work->step++;
        }
        break;
    case 4:
        if (((Fade_80106B98 *)&Area_change_state)->mode == 2) {
            ((Fade_80106B98 *)&Area_change_state)->mode++;
            Camera_return();
            D_8012BA00 = 0;
            work->step++;
        }
        break;
    case 5:
        if (Area_change_state == 0) {
            actor = (Actor_80106B98 *)Actor_alloc();
            if (actor != NULL) {
                actor->active = 1;
                actor->kind = 5;
                actor->variant = 0;
                actor->param = 5;
                actor->motion = 0;
                actor->pos.x = 0x2C2;
                actor->pos.y = -0x301;
                actor->pos.z = 0x7D0;
                actor->rot.y = 0x800;
                actor->fixed.x = actor->pos.x << 16;
                actor->fixed.y = actor->pos.y << 16;
                actor->fixed.z = actor->pos.z << 16;
                work->partner = actor;
            }
            Sce_camera_start(0, 0, 0);
            camera->pos.x = actor->pos.x << 16;
            camera->pos.y = (actor->pos.y - 0x84) << 16;
            camera->pos.z = (actor->pos.z + 0x120) << 16;
            camera->look.x = 0x8000000;
            camera->look.y = 0;
            camera->look.z = 0xFFE00000;
            work->step++;
        }
        break;
    case 6:
        if (Screen_fade_state == 0) {
            actor->motion = 8;
            actor->request = 1;
            MojiTaskExec2(0, 0x6C);
            work->step++;
        }
        break;
    case 7:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            camera->pos.x = 0x9300000;
            camera->pos.y = 0xF8EB0000;
            camera->pos.z = 0x6DB0000;
            camera->look.x = 0x6100000;
            camera->look.y = 0x1540000;
            camera->look.z = 0xFFE00000;
            for (i = 0; i < 2; i++) {
                Actor_80106B98 *part = (Actor_80106B98 *)Shot_alloc();
                if (part != NULL) {
                    part->active = 1;
                    part->kind = 0x29;
                    part->pos.x = i * 0x35C + 0x1DDF;
                    part->pos.y = -0x301;
                    part->pos.z = -0x3E8;
                    part->rot.y = 0x400;
                    part->speed = 0x500;
                    part->fixed.x = part->pos.x << 16;
                    part->fixed.y = part->pos.y << 16;
                    part->fixed.z = part->pos.z << 16;
                    work->parts[i] = part;
                }
            }
            actor->motion = 0;
            actor->request = 1;
            Sound_call(0x18E, 1, 0);
            work->step++;
        }
        break;
    case 8:
        if (work->parts[0]->pos.x < 0xBB8) {
            camera->pos.x = 0x2FA0000;
            camera->pos.y = 0xFC720000;
            camera->pos.z = 0x8C60000;
            camera->look.x = 0x8D00000;
            camera->look.y = 0x340000;
            camera->look.z = 0xFFE00000;
            player->routine = 3;
            player->step = 1;
            player->control |= 0x10;
            player->eye.x = actor->pos.x - 0x64;
            player->eye.y = player->pos.y;
            player->eye.z = actor->pos.z + 0x64;
            player->eyeFixed.x = player->eye.x << 16;
            player->eyeFixed.y = player->eye.y << 16;
            player->eyeFixed.z = player->eye.z << 16;
            player->eyeRot.x = 0;
            player->eyeRot.y = Vec_heading(&player->eye, &actor->pos);
            player->eyeRot.z = 0;
            player->zoom = 0x30;
            Sound_call(0x18F, 1, 0);
            work->partner->rot.y = 0;
            work->step++;
        }
        break;
    case 9: {
        Vec_80106B98 *from = &actor->pos;
        Vec_80106B98 *to = &work->parts[0]->pos;
        s16 turn;

        Vec_turn_step(from, to, actor->rot.y, 0x40);
        if (actor->rot.y < 0x200) {
            turn = Vec_turn_step(from, to, actor->rot.y, 0x40);
            if (turn > 0) {
                actor->rot.y += turn;
            }
        } else {
            MojiTaskExec2(0, 0x6D);
            work->step++;
        }
        break;
    }
    case 10:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            work->timer = 0x10;
            work->step++;
        }
        break;
    case 11: {
        s16 turn;
        double value;
        long long factor;

        if (work->timer != 0) {
            work->timer--;
            /* The camera moves 13.4375, -12.25 and 49.1875 units a frame (16.16 fixed point).
             * The original was probably plain double arithmetic, which calls these three
             * soft-float helpers. Our compiler writes double constants wrongly, so each
             * amount is given as the bits of the double. The tests of actor do nothing:
             * i is not read again. They only split the block, so that the constant is
             * loaded ahead of the other argument as in the original. */
            value = func_80069630(camera->pos.x);
            factor = 0x412AE00000000000LL;
            if (actor != NULL) {
                i = 0;
            }
            camera->pos.x = func_80069530(func_80069038(value, factor));
            value = func_80069630(camera->pos.z);
            factor = 0xC128800000000000LL;
            if (actor != NULL) {
                i = 0;
            }
            camera->pos.z = func_80069530(func_80069038(value, factor));
            value = func_80069630(camera->look.x);
            factor = 0x4148980000000000LL;
            if (actor != NULL) {
                i = 0;
            }
            camera->look.x = func_80069530(func_80069038(value, factor));
            camera->look.y += 0x20000;
        }
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x40);
        actor->rot.y += turn;
        if (work->timer == 0 && turn == 0) {
            MojiTaskExec2(0, 0x6E);
            player->zoom = 0x32;
            work->step++;
        }
        break;
    }
    case 12:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x6F);
            actor->motion = 8;
            actor->request = 1;
            work->step++;
        }
        break;
    case 13:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x70);
            player->zoom = 0x32;
            work->step++;
        }
        break;
    case 14:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x71);
            actor->motion = 8;
            actor->request = 1;
            work->step++;
        }
        break;
    case 15:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x72);
            player->zoom = 0x32;
            work->step++;
        }
        break;
    case 16:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            player->zoom = 0xD;
            work->timer = 0x10;
            work->step++;
        }
        break;
    case 17:
        if (work->timer != 0) {
            work->timer--;
            player->eyeRot.y += 0x80;
        } else {
            player->zoom = 1;
            work->timer = 0x1E;
            work->step++;
        }
        break;
    case 18:
        if (work->timer != 0) {
            work->timer--;
            player->control |= 0x10;
            player->eye.x -= 0x14;
            player->eye.z += 0x14;
            player->eyeFixed.x = player->eye.x << 16;
            player->eyeFixed.z = player->eye.z << 16;
        } else {
            work->step = 0;
            work->phase++;
        }
        break;
    }
    if (Sce_skip_check() != 0 && Area_change_state == 0 && Screen_fade_state == 0 && work->phase == 1) {
        Moji_task_kill(0);
        Cd_xa_control(0, 1, 0);
        work->step = 0;
        work->phase++;
    }
}

#include "stage_state_107418.h"
M2C_UNK Camera_return();

/* Last step of the scene: asks for an area change; when the screen is out, returns the camera and
   control to the player and ends the scene. */
void Scene1B_step2(u8 *scene) {
    State107418 *fade;

    switch (scene[5]) {
    case 0:
        Scene1B_area_change_set(0x1A9, -0x301, 0x1940, 0x800);
        scene[5]++;
        break;
    case 1:
        fade = (State107418 *)&Area_change_state;
        if (fade->number == 2) {
            if (D_8012BA00) {
                Camera_return();
            }
            fade->number++;
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            scene[0] = 0;
        }
        break;
    }
}

/* Scene 0x1B: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void func_801074F0(u8 *scene) {
    D_801245F0[scene[0x4]](scene);
}

/* Scene cue: on frame 0 clears the flag of the chosen place (0x243 + scene byte 6) and opens
   message 0x49. Once no message is up it fades out, forbids the skip and moves on. */
void Scene59_cue_0_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Sce_flag_off((M2C_UNK)(scene[6] + 0x243));
        MojiTaskExec2(0, 0x49);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start((M2C_UNK)9);
        scene[0xA] = 0;
        Sce_cue_next();
    }
}

#include "stage_w6_warp.h"
extern W6Start1075A0 Scene59_place_tbl[];
extern W6Scene1075A0 Scene59_actor_tbl[];
extern s32 Scene59_camera_script_tbl[];

/* Scene cue: when the fade is over, spawns the actor of the chosen place, puts the player there
   with its camera script and fades back in. */
void Scene59_cue_0_1(u8 *scene) {
    if (Screen_fade_state == 0) {
        Sce_actor_spawn((M2C_UNK *)&Scene59_actor_tbl[scene[6]]);
        Player_place_x = Scene59_place_tbl[scene[6]].x;
        Player_place_y = Scene59_place_tbl[scene[6]].y;
        Player_place_z = Scene59_place_tbl[scene[6]].z;
        Player_place_x_fixed = Scene59_place_tbl[scene[6]].x << 16;
        Player_place_y_fixed = Scene59_place_tbl[scene[6]].y << 16;
        Player_place_z_fixed = Scene59_place_tbl[scene[6]].z << 16;
        Player_place_heading = Scene59_place_tbl[scene[6]].angle;
        scene[7] = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)Scene59_camera_script_tbl[scene[6]];
        Screen_fade_start(1);
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();
extern s16 Screen_fade_state;

/* Cue routine. When the fade is done, allows the scene to be skipped and goes to the next cue. */
void Scene59_cue_1_0(void *scene) {
    if (Screen_fade_state == 0) {
        M2C_FIELD(scene, s8 *, 0xA) = 1;
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Scene cue: message 0x4A and animation 8 for the chosen place's actor on frame 1; next cue at
   frame 0x3D. */
void Scene59_cue_1_1(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 1) {
        MojiTaskExec2(0, 0x4A);
        M2C_FIELD(M2C_FIELD(((M2C_FIELD(scene, u8 *, 6) * 4) + scene), void **, 0x24), s8 *, 0xE) = 8;
        M2C_FIELD(M2C_FIELD(((M2C_FIELD(scene, u8 *, 6) * 4) + scene), void **, 0x24), s8 *, 0xD) = 1;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3D) {
        Sce_cue_next();
    }
}

/* Scene cue: moves on from frame 0xB6 once no message is up. */
void Scene59_cue_2_0(u8 *work)
{
    if (!(*(s32 *)Moji_flag & 0x08000000) && *(s32 *)(work + 0x10) >= 0xB6) {
        Sce_cue_next();
    }
}

s8 Scene59_place_find();

/* Scene cue: if another place still has its flag on, opens message 0x4B; otherwise fades out and
   sends the scene to its end. Once the message is over it fades out and moves on. */
void Scene59_cue_3_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        if (Scene59_place_find() != -1) {
            MojiTaskExec2(0, 0x4B);
            ((u8 **)(scene + 0x24))[scene[6]][0xE] = 8;
            ((u8 **)(scene + 0x24))[scene[6]][0xD] = 1;
        } else {
            Screen_fade_start(9);
            scene[0xA] = 0;
            scene[4] = 4;
        }
    } else if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start(9);
        scene[0xA] = 0;
        Sce_cue_next();
    }
}

extern u8 D_801247F4[];

/* Scene cue: when the fade is over, frees the last place's actor, takes the next place whose flag
   is on (spawn, player, camera script) and restarts the cues from shot 1. */
void Scene59_cue_3_1(u8 *scene) {
    u8 place;

    if (Screen_fade_state == 0) {
        Actor_free(*(void **)(scene + scene[6] * 4 + 0x24));
        place = Scene59_place_find();
        scene[6] = place;
        Sce_actor_spawn((M2C_UNK *)&Scene59_actor_tbl[place]);
        Player_place_x = Scene59_place_tbl[scene[6]].x;
        Player_place_y = Scene59_place_tbl[scene[6]].y;
        Player_place_z = Scene59_place_tbl[scene[6]].z;
        Player_place_x_fixed = Scene59_place_tbl[scene[6]].x << 16;
        Player_place_y_fixed = Scene59_place_tbl[scene[6]].y << 16;
        Player_place_z_fixed = Scene59_place_tbl[scene[6]].z << 16;
        Player_place_heading = Scene59_place_tbl[scene[6]].angle;
        Sce_cue_reset();
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)Scene59_camera_script_tbl[scene[6]];
        Screen_fade_start(1);
        scene[4] = 3;
        scene[8] = 1;
        *(s32 *)(scene + 0x10) = 0;
        scene[9] = 0;
        *(u8 **)(scene + 0xA4) = D_801247F4;
        Sce_flag_off((M2C_UNK)(scene[6] + 0x243));
    }
}

/* Does nothing. */
void func_80107AE8(void) {
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
s8 Scene59_place_find();
M2C_UNK Scene59_places_save(void *);
extern M2C_UNK Scene59_cue_tbl;

/* Sets the scene's cue list, toggles off update and draw for actors, big actors, shots and stage effects,
   picks the first place whose flag is on (scene byte 6) and records all the flags that are on. */
void Scene59_cue_start(void *scene) {
    M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene59_cue_tbl;
    M2C_FIELD(scene, s8 *, 0xB) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    M2C_FIELD(scene, s32 *, 0xC) = 0;
    M2C_FIELD(scene, s8 *, 7) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 5);
    M2C_FIELD(scene, s8 *, 6) = Scene59_place_find();
    Scene59_places_save(scene);
}


/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
s32 func_80107B54(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(06);
/* Scene 0x59: shows each place whose flag (0x243 to 0x245) is on. Can be skipped only while scene byte
 * 0xA is 1. At the end it clears the three flags, turns update and draw of the hidden objects on again,
 * adds the karma for the places and returns control. */
void Scene59_main(void *arg) {
    extern void Scene59_karma_add(void *arg0);
    extern s32 func_80107B54();
    u8 *scene = arg;
    u8 *player = (u8 *)&Player_work;

    switch (scene[4]) {
    case 0:
        Scene59_cue_start(scene);
        scene[4]++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            player[0x448] = 0x30;
            scene[4]++;
            Screen_fade_start(1);
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            scene[4]++;
        }
        break;
    case 3:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else if (Sce_skip_check() != 0 && scene[0xA] == 1 && Screen_fade_state == 0) {
            Moji_task_kill(0);
            Screen_fade_start(9);
            scene[4]++;
        } else {
            func_80107B54(scene);
            if (scene[7] != 0) {
                Sce_camera_move();
            }
            Sce_cue_update();
        }
        break;
    case 4:
        if (Screen_fade_state == 0) {
            Sce_flag_off(0x243);
            Sce_flag_off(0x244);
            Sce_flag_off(0x245);
            Screen_fade_start(1);
            Camera_mode = 1;
            Camera_reset();
            scene[4]++;
            Actor_free(*(void **)(scene + scene[6] * 4 + 0x24));
            Obj_work_flag_change(0x56, 0xA);
            Scene59_karma_add(scene);
            Camera_reset();
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            Pl_control_return(&Player_work);
            scene[0] = 0;
        }
        break;
    }
}

/* Returns 0, 1 or 2 for the first of story flags 0x243, 0x244 and 0x245 that is on, else -1. */
s8 Scene59_place_find(void) {
    if (Sce_flag_test(0x243)) {
        return 0;
    }
    if (Sce_flag_test(0x244)) {
        return 1;
    }
    if (Sce_flag_test(0x245)) {
        return 2;
    }
    return -1;
}

/* Sets bit 0, 1 or 2 of scene byte 5 for each of flags 0x243, 0x244 and 0x245 that is on. The
   return value is left over from the last flag. */
s32 Scene59_places_save(void *scene) {
    s32 result;

    if (Sce_flag_test(0x243) != 0) {
        M2C_FIELD(scene, u8 *, 5) = (u8) (M2C_FIELD(scene, u8 *, 5) | 1);
    }
    if (Sce_flag_test(0x244) != 0) {
        M2C_FIELD(scene, u8 *, 5) = (u8) (M2C_FIELD(scene, u8 *, 5) | 2);
    }
    result = Sce_flag_test(0x245);
    if (result != 0) {
        result = M2C_FIELD(scene, u8 *, 5) | 4;
        M2C_FIELD(scene, u8 *, 5) = (u8) result;
    }
    return result;
}

M2C_UNK Sce_karma_add(s16);
extern s16 D_8012462C;
extern s16 D_8012462E;
extern s16 D_80124630;

/* Adds one karma entry for each of the three bits of scene byte 5. */
void Scene59_karma_add(void *scene) {
    if (M2C_FIELD(scene, u8 *, 5) & 1) {
        Sce_karma_add(D_8012462C);
    }
    if (M2C_FIELD(scene, u8 *, 5) & 2) {
        Sce_karma_add(D_8012462E);
    }
    if (M2C_FIELD(scene, u8 *, 5) & 4) {
        Sce_karma_add(D_80124630);
    }
}

/* Does nothing. */
void func_80107F1C(void) {
}

typedef struct {
    /* 0x000 */ u8 pad00[0xD];
    /* 0x00D */ s8 step;
    /* 0x00E */ s8 timer;
    /* 0x00F */ u8 pad0F[0x175];
    /* 0x184 */ s32 speed;
    /* 0x188 */ u8 pad188[0x2A0];
    /* 0x428 */ s32 fixedX;
    /* 0x42C */ s32 fixedY;
    /* 0x430 */ s32 fixedZ;
    /* 0x434 */ u8 pad434[4];
    /* 0x438 */ s16 x;
    /* 0x43A */ s16 y;
    /* 0x43C */ s16 z;
    /* 0x43E */ u8 pad43E[2];
    /* 0x440 */ s16 rotX;
    /* 0x442 */ s16 rotY;
    /* 0x444 */ s16 rotZ;
    /* 0x446 */ u8 pad446[2];
    /* 0x448 */ u8 kind;
} Actor_80107F24;

typedef struct {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 step;
} Scene_80107F24;

M2C_UNK Cd_xa_seek(M2C_UNK);
extern u8 Scene_work[];

/* The player's scripted routine in this scene: places the player, waits for cue part 1, opens message 0x13
 * and, once it is over, queues a seek to XA clip 0x70003; 10 frames later it moves the scene on. */
void Scene62_player_talk(Actor_80107F24 *player) {
    Scene_80107F24 *scene = (Scene_80107F24 *)Scene_work;

    switch (player->step) {
    case 0:
        player->x = 0x206;
        player->y = -0x301;
        player->z = 0x90F;
        player->kind = 0x30;
        player->rotX = 0;
        player->rotY = 0;
        player->rotZ = 0;
        player->speed = 0;
        player->fixedX = player->x << 16;
        player->fixedY = player->y << 16;
        player->fixedZ = player->z << 16;
        player->step++;
        break;
    case 1:
        if (scene->step == 1) {
            player->step++;
        }
        break;
    case 2:
        MojiTaskExec2(0, 0x13);
        player->kind = 0x32;
        player->step++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Cd_xa_seek(0x70003);
            player->timer = 0xA;
            player->step++;
        }
        break;
    case 4:
        if (--player->timer == 0) {
            Sce_cue_next();
            player->step++;
        }
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_80124954[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80108074(void *player) {
    D_80124954[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

extern u8 Scene62_camera_script[];
extern u8 Scene62_actor_tbl[];
extern u8 Scene62_cue_tbl[];

/* Takes the camera, sets the scene's camera script and cue list, spawns its four actors and puts
   the player in the scripted mode. */
M2C_UNK Scene62_cue_start(void *arg) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = (M2C_UNK *)Scene62_camera_script;
    *(u8 **)((u8 *)arg + 0xA4) = Scene62_cue_tbl;
    Sce_actor_spawn((M2C_UNK *)Scene62_actor_tbl);
    Sce_actor_spawn((M2C_UNK *)(Scene62_actor_tbl + 0x14));
    Sce_actor_spawn((M2C_UNK *)(Scene62_actor_tbl + 0x28));
    Sce_actor_spawn((M2C_UNK *)(Scene62_actor_tbl + 0x3C));
    Player_mode = 3;
    Player_action = 0;
    D_800B51BC = 0;
}


/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void func_80108170(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

s32 Pl_control_take_try(struct PL_WORK2 *);
M2C_UNK Moji_task_kill(M2C_UNK);
M2C_UNK Scene62_cue_start(void *);
void func_80108170(ENTITY_WORK *work);
extern s8 Sce_area_step;

/* Scene 0x62: takes control and runs the cues until the shot is 0xFF or a skip, then frees its actors and
 * returns control. The skip also closes the message and frees slots 0 and 1; without a skip those two
 * actors have gone to their remove mode by themselves. */
void Scene62_main(void *scene) {
    u8 step;

    step = M2C_FIELD(scene, u8 *, 4);
    switch (step) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Scene62_cue_start(scene);
            Sce_camera_move();
            M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
            return;
        }
    default:
        return;
    case 1:
        if (*M2C_FIELD(scene, u8 **, 0xA4) == 0xFF) {
            M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
        }
        if (Sce_skip_check() != 0) {
            M2C_FIELD(scene, u8 *, 4) = 0xAU;
        }
        /* fallthrough */
    case 2:
        func_80108170(scene);
        func_80108074(&Player_work);
        Sce_camera_move();
        Sce_cue_update();
        if (M2C_FIELD(scene, u8 *, 4) == 2) {
            M2C_FIELD(scene, u8 *, 4) = 0xBU;
            return;
        }
        break;
    case 10:
        Moji_task_kill(0);
        Cd_xa_control(0, 1, 0);
        Draw_scale_1();
        M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
        Actor_free(M2C_FIELD(scene, void **, 0x24));
        Actor_free(M2C_FIELD(scene, void **, 0x28));
        return;
    case 11:
        Actor_free(M2C_FIELD(scene, void **, 0x2C));
        Actor_free(M2C_FIELD(scene, void **, 0x30));
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        M2C_FIELD(scene, s8 *, 0) = 0;
        Sce_area_step = 0;
        break;
    }
}

extern s32 (*Actor00_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r1_main(void *actor) {
    Actor00_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x35c) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_80124978[];
s32 Sight_probe_init(void *, s32, s32);
s32 Actor00_r1_play(void *);

/* Mode 0: loads the model, life (from the kind's parameter row), body box and sight probe. The
   variant picks the first action: 0 waits, 1 jumps back (with flag 0x100, which lets hits count,
   cleared until that ends), 2 starts in action 3, the one used when life is gone. */
void Actor00_r1_init(u8 *work) {
    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    M2C_FIELD(work, u16 *, 0x348) = 0x10E;
    M2C_FIELD(work, s32 *, 0x34C) = 0;
    M2C_FIELD(work, s32 *, 0x350) = 0;
    M2C_FIELD(work, s32 *, 0x35C) = 0;
    M2C_FIELD(work, s32 *, 0x360) = 0;
    M2C_FIELD(work, s16 *, 0x37C) = 0;
    Sight_probe_init(work + 0x36C, 0, -0x60);
    M2C_FIELD(work, s16 *, 0x37E) = 0x12C;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = Actor_param_tbl[work[2]][0x18];
    M2C_FIELD(work, u8 **, 0x78) = D_80124978;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        M2C_FIELD(work, u16 *, 0x348) &= 0xFEFF;
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    }
    Actor00_r1_play(work);
}

s32 Actor00_r1_damage_take(u8 *work);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*Actor00_r1_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010A9EC;
typedef struct { s32 x, y, z, pad; } Vec32_8010A9EC;

typedef struct {
    u16 flags;
    s16 chance;
    s16 tick;
    u8 pad6[4];
    s16 wait;
    Vec16_8010A9EC mark;
    s32 markWork;
    u8 pad18[0x36 - 0x18];
    u16 rest;
} State_8010A9EC;

typedef struct {
    u8 state, slot;
    u8 pad2[4];
    u8 x6;
    u8 pad7[2];
    u8 routine, stage, sub;
    u8 padC[8];
    Vec16_8010A9EC pos;
    Vec32_8010A9EC fixed;
    Vec16_8010A9EC prevPos;
    Vec32_8010A9EC prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec16_8010A9EC turn;
    Vec16_8010A9EC prevTurn;
    u8 pad64[0x80 - 0x64];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 x15E;
    u8 pad160[0x348 - 0x160];
    State_8010A9EC work;
} Actor_8010A9EC;

/* Mode 1: saves the last pose, takes damage while flags 4 and 0x100 are both set, and runs the action.
   Flag 1 means the action is done: actions 0, 1, 2 and 4 are followed by action 4. After the count at
   work + 0x36 runs out the actor is freed once it is far away and not marked as on screen. Then it
   animates, draws the shadow and, with flag 2, adds a hit sphere 0x28 above itself.
   The height is worked out before a `do { } while (0)` around the store and the call: only that form
   gives the original instruction order. */
s32 Actor00_r1_play(void *arg) {
    Actor_8010A9EC *actor = arg;
    State_8010A9EC *work;
    s32 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevTurn = actor->turn;
    actor->x15E = 0x4210;
    actor->work.chance = rand();
    work = &actor->work;
    if ((actor->work.flags & 0x104) == 0x104) {
        Actor00_r1_damage_take((u8 *)actor);
    }
    Actor00_r1_act_tbl[actor->routine](actor);
    if (actor->work.flags & 1) {
        switch (actor->routine) {
        case 0:
        case 1:
        case 2:
        case 4:
            actor->routine = 4;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest == 0 && actor->distance > 0x800000 && !(actor->x6 & 0x80)) {
        Actor_free(actor);
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (actor->state & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->state & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            y = (u16)work->mark.y - 0x28;
            do {
                work->mark.y = y;
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, actor->slot, &work->markWork, 0x04000000, 0x800000, 0x80);
            } while (0);
        }
    }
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
 * These bodies recur across the whole game -- Actor00_r1_free alone has 144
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

s32  Camera_in_move(void);
s16  Vec_turn_step(void *, void *, s16, s16);
s32  MojiTaskExec2(s32, s32);

/* Mode 2: frees the actor. */
void Actor00_r1_free(void) {
    ((M2C_UNK (*)())Actor_free)();
}

#include "stage_bits_state.h"
/* Waits, holding animation 0, until flag 0x10 is set or the hit word shows damage; then marks the
   action done. */
void Actor00_r1_act_wait(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide(void *);

/* Leaps forward: crouches, rises and falls along an arc (a wall stops the forward speed), lands,
   recovers, then marks the action done and sets flags 8 and 0x100. */
void Actor00_r1_act_leap(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = Obj_map_collide(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 0x109;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
} State_8010AECC;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x44 - 0xB];
    s16 speed, rise;
    u8 pad48[0xAC - 0x48];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x348 - 0x111];
    State_8010AECC state;
} Actor_8010AECC;

/* Leaps back: crouches for four frames, leaps away from where it faces (the rise grows by 8 a frame
   from a negative start), lands, waits and gets up; then the action is done.
   In stage 2 the new count stays in a whole-number local, read without its sign: reading the field
   back after `tick--` would extend the sign first, two instructions more. */
void Actor00_r1_act_leap_back(Actor_8010AECC *actor) {
    State_8010AECC *state = &actor->state;
    s32 hit;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->action = 0x25;
        actor->speed = -0xB;
        actor->rise = -0x18;
        actor->x110 = 7;
        actor->stage++;
        state->tick = 4;
        state->x8 = 0;
        state->flags &= 0xFFF7;
    case 1:
        state->tick--;
        if (state->tick >= 0) {
            if (state->tick < 2) {
                Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->tick = 0xB;
        actor->action = 0x26;
        actor->stage++;
    case 2:
        n = (u16)state->tick - 1;
        state->tick = n;
        actor->rise = (8 - n) * 8;
        Obj_move_by_heading(actor, actor->speed << 4, actor->rise << 4, 0);
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speed = 0;
            }
            if (hit & 0x1000) {
                if (state->tick <= 0) {
                    state->tick = 0x26;
                    actor->action = 0x27;
                    actor->stage++;
                }
            }
        }
        break;
    case 3:
        state->tick--;
        if (state->tick >= 0) {
            break;
        }
        state->tick = 0x11;
        actor->action = 0x28;
        actor->stage++;
    case 4:
        state->tick--;
        if (state->tick < 0) {
            state->flags |= 0x109;
            actor->x110 = 6;
        }
        break;
    }
}

s32 Hit_side_calc(void *, void *, s16, s32);
extern u8 D_80124984[];
extern u8 D_80124988[][4];
void Obj_drops_row_spawn(void *, void *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010B0C4;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
    u8 padA[0x14 - 0xA];
    s32 hit;
    u8 pad18[4];
    u8 from[0x18];
    s16 dropped;
} State_8010B0C4;

typedef struct {
    u8 pad0[0xA];
    u8 stage, sub;
    u8 padC[8];
    Vec16_8010B0C4 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0xA4 - 0x58];
    u8 xA4;
    u8 padA5[7];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x15E - 0x111];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B0C4 parts[57];
    State_8010B0C4 state;
} Actor_8010B0C4;

/* The action the damage routine sets when life is gone. It hops (turning first by the side of the hit,
   if one started the hop), and on landing it can throw out pickups, at most three times and never on
   the first landing. It then lies in step 4, starting puffs at four joints four times in every 64
   frames (no more after the third drop), until a hit with bit 0x20000000 starts another hop.
   Step 0 writes the speed twice, as the original does. */
void Actor00_r1_act_die(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80124984[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80124988[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80124988[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80124988[actor->sub][i]].z;
                }
                actor->sub = (actor->sub + 1) & 3;
            }
            state->tick = (state->tick + 1) & 0x3F;
            break;
        }
        hit = Hit_side_calc(&actor->pos, state->from, actor->angle, 0);
        if (hit & 0xFFFF0000) {
            actor->angle = (hit + 0x800) & 0xFFF;
        } else {
            actor->angle = hit;
        }
        *(s16 *)&actor->stage = 0;
    case 0:
        actor->action = 4;
        actor->speed = -0x100;
        actor->rise = 0x300;
        actor->sub = 0;
        actor->x110 = 7;
        actor->stage++;
        state->x8 = 0;
        state->tick = 0;
        state->flags = (state->flags | 0x20) & 0xFFB3;
        actor->speed = 0x100;
        actor->rise = -0x300;
        actor->fall = 0x80;
        Sound_call2(0xA2, (s16 *)&actor->pos);
    case 1:
    case 2:
        Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        Obj_drops_row_spawn(actor, &actor->pos, 1);
                    }
                    state->flags |= 0x80;
                }
                Sound_call2(0xDA, (s16 *)&actor->pos);
                actor->speed = 0x60;
                actor->rise = -0x200;
                actor->stage++;
            }
        }
        break;
    case 3:
        if (actor->xA4 == 0) {
            actor->sub = 0;
            actor->action = 5;
            actor->stage++;
        }
        break;
    }
    actor->x15E = 0x190C;
}

typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Runs away from the player: turns its heading to point away from them and moves forward. On a wall or a change
   of floor height over 0x10 it goes back to its last position and turns round. On a frame where the random
   halfword is a multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r1_act_back_away(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x44) = 0xC0;
        *(s16 *)(actor + 0x66) = 0x18;
        actor[0xAC] = 9;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(player + 0x14, actor + 0x14, *(s16 *)(actor + 0x56), 0x18)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        hit = Obj_map_collide(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
        if ((hit & 0xF00) || ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) >= 0 ? (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) : -(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E))) > 0x10) {
            *(Bytes8_8010B438 *)(actor + 0x14) = *(Bytes8_8010B438 *)(actor + 0x2C);
            *(Words4_8010B438 *)(actor + 0x1C) = *(Words4_8010B438 *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

extern u8 D_80124998[];
s32 Hit_side_calc(void *, void *, s16, s32);

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 Actor00_r1_damage_take(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = Actor_param_tbl[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)Effect_alloc();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= Actor_param_tbl[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = Hit_side_calc(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Npc_main(u8 *obj) {
    Npc_mode_tbl[obj[0x8]](obj);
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
s32 func_8010BCB0(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010BCB0((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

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

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: frees the actor. */
void Npc_free(void) {
    ((M2C_UNK (*)())Actor_free)();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(u8 *work) {
    Npc_stand_step_tbl[work[0xa]](work);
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
void Npc_act_stand_gesture(void *actor) {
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
void Npc_act_stand_after(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_patrol(u8 *work) {
    Npc_patrol_step_tbl[work[0xa]](work);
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
    } else if (func_8010BCB0((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = Npc_idle_anim_get(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_patrol_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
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
void Npc_act_patrol_end_gesture(void *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = actor + 0x348;
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        kind = M2C_FIELD(actor, u8 *, 2);
        if (kind != 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(kind);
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
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(kind_now);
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
void Npc_act_patrol_blocked(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_8010BCB0(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, s8 *, 0xA) = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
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
void Npc_act_circuit(u8 *work) {
    Npc_circuit_step_tbl[work[0xa]](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void Npc_act_circuit_start(WORK *actor) {
    actor->x35C = 0;
    actor->x35E = 0;
    actor->x362 = 0;
    actor->x46 = 0;
    actor->x48 = 0;
    actor->x366 = actor->xE * 8;
    actor->x360 = actor->x366;
    actor->xA++;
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
    } else if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void Npc_act_circuit_bend(u8 *actor) {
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
        if ((u8)func_8010BCB0((void *)actor, 0x40, 0x64)) {
            actor[0xAC] = Npc_idle_anim_get(actor[2]);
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
void Npc_act_circuit_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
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
void Npc_act_circuit_blocked(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_8010BCB0(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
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
void Npc_act_wander(u8 *work) {
    Npc_wander_step_tbl[work[0xa]](work);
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

    if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
void Npc_act_wander_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Wander step 4: moves the townsperson while turning them by 0x80 a frame, so in a circle, until the timer ends and
   step 1 picks again. If the player is just ahead, saves step and animation and goes to step 6. */
void Npc_act_wander_circle(struct ACTOR_WORK *actor) {
    u16 timer;
    u8 savedStep;

    if (func_8010BCB0(actor, 0x40, 0x64) & 0xFF) {
        savedStep = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) savedStep;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x80) & 0xFFF);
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
void Npc_act_talk(u8 *actor) {
    Npc_talk_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk_listen(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = Npc_gesture_anim_get(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = Npc_idle_anim_get(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void Npc_act_talk_gesture(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u8 *, 0x34B) = 3U;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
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
void Npc_act_talk2(u8 *actor) {
    Npc_talk2_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk2_listen(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = Npc_gesture_anim_get(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = Npc_idle_anim_get(actor[2]);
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
void Npc_act_talk_side(u8 *actor) {
    Npc_talk_side_step_tbl[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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
void Npc_act_talk_save(u8 *actor) {
    Npc_talk_save_step_tbl[actor[0x34b]](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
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
void Npc_act_talk_save_open(ACTOR_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        Talk_start(&work->x14, 0xD, 0, work->xC);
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
void Npc_act_talk_save_listen(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void Npc_act_talk_save_after(void *actor_ptr) {
    u8 *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor[0x34B]--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void Npc_act_talk_save_return(ACTOR_WORK *actor) {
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
void Npc_act_talk_anim8(u8 *actor) {
    Npc_talk_anim8_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk_anim8_listen(ACTOR_WORK *actor) {
    actor->x56 = (actor->x56 + Vec_turn_step(&actor->x14, &Player_work.x14, actor->x56, actor->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->xAC = 9;
        actor->x348 &= ~4;
        actor->x34B++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void Npc_act_talk_anim8_return(void *actor) {
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x34C), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E));
    if ((M2C_FIELD(actor, s8 *, 0xA7) < 0) && ((turn << 0x10) == 0)) {
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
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
void Npc_talk_try(UpdateActor *actor) {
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

/* Tests whether the point `ahead` world units in front of the object is within `range` of the player on both X and Z.
   Height is not looked at. */
s32 func_8010BCB0(struct ACTOR_WORK *obj, s16 ahead, s32 range) {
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

extern void (*Actor05_r5_variant_tbl[])(UpdateActor *);
/* Entry of an actor routine: sets the colour, draws the shadow if flag 2 is set, runs the variant
 * (byte 3) and queues the actor as solid, with shape kind 3 while byte 9 is set and 1 otherwise. */
void Actor05_r5_main(UpdateActor *actor) {
    actor->x15E = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor05_r5_variant_tbl[actor->pad3[0]](actor);
    if (actor->step != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Entry: runs the mode routine. */
void Actor05_r5_v0_run(u8 *obj) {
    Actor05_r5_v0_mode_tbl[obj[0x8]](obj);
}

/* Entry: runs the mode routine. */
void Actor05_r5_v1_run(u8 *obj) {
    Actor05_r5_v1_mode_tbl[obj[0x8]](obj);
}

#include "stage_spawn_10be64.h"

/* Mode 0: sets the model, colour and scale, stops the actor, keeps its starting position and angles
 * as home, starts the animation numbered in byte 0xE and goes to mode 1. */
void Actor05_r5_v0_init(u8 *work) {
    Spawned10BE64 *actor = (Spawned10BE64 *)work;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    actor->rx = 0;
    actor->rz = 0;
    actor->x78 = 0;
    actor->speed = 0;
    actor->x44 = 0;
    actor->x46 = 0;
    actor->fx = actor->x << 16;
    actor->fy = actor->y << 16;
    actor->fz = actor->z << 16;
    actor->homeFx = actor->fx;
    actor->homeFy = actor->fy;
    actor->homeZ = actor->z;
    actor->homeX = actor->x;
    actor->homeY = actor->y;
    actor->homeZ = actor->z;
    actor->homeRx = actor->rx; actor->homeRy = actor->ry; actor->homeRz = actor->rz;
    actor->x48 = 0;
    actor->x4C = 0;
    actor->x4E = 0;
    actor->x50 = 0;
    actor->pad9 = 0;
    actor->radius = 0x80;
    Obj_anim_set(actor, actor->kind, 0);
    actor->done = 0;
    actor->routine++;
}

extern u8 Player_status_flag;
extern s16 D_8012BA08;

/* Mode 1: waits to be examined. Then hides the player, suspends the player's routine, points the
 * camera at this actor's head, keeps the heading to the player and goes to mode 2. Until then it
 * animates, or starts the animation in byte 0xE when byte 0xD asks for it. */
void Actor05_r5_play(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)Player_examine_obj == (u8 *)actor) {
        Player_examine_obj = 0;
        player[0] &= 0xFD;
        Player_status_flag |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        Camera_shot_start(&target, 0x100, Vec_heading((ActorVector *)(player + 0x14), &actor->pos) + 0x800, Camera_pitch);
        Obj_anim_set(actor, 1, 0);
        D_8012BA08 = Vec_heading(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Mode 2: moves forward at the actor's speed and animates, or starts the animation in byte 0xE when
   byte 0xD asks for it. */
void Actor05_r5_v0_move(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

extern u8 D_80125158[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010C0F4;

/* Mode 0: as the plain set-up (model, colour, scale, home position and angles, animation from
 * byte 0xE), and also gives the actor its pointer at 0x10. Goes to mode 1. */
void Actor05_r5_v1_init(u8 *work) {
    Spawned_8010C0F4 *actor = (Spawned_8010C0F4 *)work;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->table = D_80125158;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    actor->rx = 0;
    actor->rz = 0;
    actor->x78 = 0;
    actor->speed = 0;
    actor->sink = 0;
    actor->fx = actor->x << 16;
    actor->fy = actor->y << 16;
    actor->fz = actor->z << 16;
    *(s16 *)(work + 0x15E) = 0x4210;
    actor->homeFz = actor->fz;
    actor->homeX = actor->x;
    actor->homeY = actor->y;
    actor->homeZ = actor->z;
    actor->homeRx = actor->rx;
    actor->homeRy = actor->ry;
    actor->homeRz = actor->rz;
    actor->homeFx = actor->fx;
    actor->homeFy = actor->fy;
    actor->x48 = 0;
    actor->x4C = 0;
    actor->x4E = 0;
    actor->x50 = 0;
    actor->radius = 0x80;
    Obj_anim_set(actor, actor->kind, 0);
    actor->done = 0;
    actor->routine++;
}

/* Turns to the heading kept when the actor was examined. Once there and the camera has arrived,
 * starts the message numbered by byte 0xC, plays animation 8 and goes to the next mode. */
void Actor05_r5_v1_talk_turn(UpdateActor *actor) {
    s16 turn = Angle_turn_step(D_8012BA08, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Talk_start(&actor->pos, 3, 0, (s8)actor->padA[2]);
        Obj_anim_set(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

/* Waits for the message to end, then ends the camera shot, returns to animation 1 and goes to the
 * next mode. */
void Actor05_r5_v1_talk_wait(UpdateActor *actor) {
    if (*Talk_work == 0) {
        Camera_shot_end();
        Obj_anim_set(actor, 1, 0);
        actor->routine += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Turns back to the home angle. Once there and the camera has arrived, returns to animation 0,
 * lets the player move and be drawn again and goes back to mode 1. */
void Actor05_r5_v1_talk_turn_back(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = Angle_turn_step(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step = 0;
        Player_status_flag &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        Obj_anim_step(actor);
    }
}

/* Runs the routine for the variant byte. */
void Actor0B_main(u8 *obj) {
    D_80125164[obj[0x3]](obj);
}

void Obj_model_set_extra(UpdateActor *, s32);

/* Mode 0 sets the model, colour and scale and starts animation 0; after that the actor only keeps
 * its last position and angles and animates. */
void Actor0B_v0_run(UpdateActor *actor) {
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(u16 *)((u8 *)actor + 0x15E) = 0x4210;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        Obj_anim_step(actor);
    }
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

extern u8 D_80125178[];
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
    M2C_FIELD(actor, u8 **, 0x78) = D_80125178;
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
void Actor10_parts12_show_set(UpdateActor *, s32);
void Actor10_part3_show_set(UpdateActor *, s32);
u8 Actor10_flyer_move(FlyingActor *actor, u32 *height);
void Actor10_flyer_spin_pick(UpdateActor *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void func_8010CF08(UpdateActor *, u32);

RODATA_FILE(07);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         func_8010CF08);
}

s32 Actor10_talk_try(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void Actor10_talker_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor10_setup, Actor10_talk_try, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void Actor10_flyer_spin_pick(UpdateActor *actor, u32 contactBits) {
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
void Actor10_part3_show_set(UpdateActor *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    hidden = -1;
    *(s8 *)((u8 *)actor + 0x107) = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void Actor10_parts12_show_set(UpdateActor *actor, s32 shown) {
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
extern ActorFixed D_8012BA10;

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
        D_8012BA10.x = actor->head.x;
        D_8012BA10.y = actor->head.y - 0x20;
        D_8012BA10.z = actor->head.z;
        Camera_shot_start(&D_8012BA10, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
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
extern s32  Map_cell_get(void *);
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
extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void func_8010CF08(UpdateActor * actor, u32 contact) {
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
void func_8010CFEC(ENEMY_WORK *actor) {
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
extern void (*D_80125170[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Actor10_r1_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80125170[actor[8]](actor);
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

extern void (*D_80125184[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
void Actor14_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125184[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

