#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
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
void St13_flags_621_clear(void);
extern SCE_TBL D_80117294;
extern SCE_TBL D_8011729C;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Big_actor11_mode_tbl[])(u8 *);
extern void (*Big_actor11_act_hurt_step_tbl[])(u8 *);
extern void (*Shot05_mode_tbl[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Shot13_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*D_80117660[])(u8 *);
extern void (*Effect13_spray_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*D_80117720[])(u8 *);
extern void (*D_80117740[])(u8 *);
extern void (*D_80117764[])(u8 *);
extern void (*D_80117770[])(u8 *);
extern void (*D_80117784[])(u8 *);
extern void (*Small_obj2B_mode_tbl[])(u8 *);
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
extern void (*D_801184E4[])(u8 *);
extern void (*D_80118570[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work11_mode_tbl[])(u8 *);
extern void (*Eve_work14_mode_tbl[])(u8 *);
extern void (*Eve_work18_mode_tbl[])(u8 *);
extern void (*Eve_work18_act_tbl[])(u8 *);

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

#include "stage_area_tex.h"

/* Sets up the entered area: map grid, exit table, object list, block looks, area map and
 * exit locks. Areas below 0xA set the byte that restores the player's weapons; from
 * area 0xA on it is cleared and story flag 0x642 with it. */
void Stage_area_enter(void) {
    typedef struct { u8 pad[0x28]; } AreaRow_80100350;
    typedef struct { u8 pad[8]; } AreaRect_80100350;
    extern AreaTex Map_area_grids[];
    extern u8 Player_weapon_mode[];
    extern s8 Game_area_no;
    extern s8 Area_change_pos_from_list;
    extern s32 D_80115C64[];
    extern s32 D_80116AF0[];
    extern s32 D_80116F78[];
    extern AreaRow_80100350 D_80116FB0[];
    extern AreaRect_80100350 D_801171E0[];
    extern s32 D_80117220[];
    M2C_UNK Sce_flag_off(M2C_UNK);
    void Obj_list_create();
    void Area_look_load();
    void Area_map_set();
    void St13_exit_locks_set(void);
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 clut;
    s32 blocks = 0x8015C000;
    s8 *area_no;

    width = Map_area_grids[Game_area_no].w;
    scratch->width = width;
    height = Map_area_grids[Game_area_no].h;
    scratch->height = height;
    u = Map_area_grids[Game_area_no].u;
    scratch->u0 = u;
    v = Map_area_grids[Game_area_no].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    clut = Map_area_grids[Game_area_no].clut;
    scratch->address = blocks;
    scratch->image = clut;
    if (Game_area_no < 0xA) {
        Player_weapon_mode[0] = 1;
    } else {
        Player_weapon_mode[0] = 0;
        Sce_flag_off(0x642);
    }
    area_no = &Game_area_no;
    *(s32 *)0x1F800050 = D_80116F78[*area_no];
    Obj_list_create(D_80116AF0[*area_no], Area_change_pos_from_list);
    Area_look_load(&D_801171E0[D_80117220[*area_no]], &D_80116FB0[*area_no]);
    Area_map_set(D_80115C64[*area_no]);
    St13_exit_locks_set();
}

extern s8 Game_story_phase;
extern u8 St13_exit_lock_no_tbl[];
extern u8 St13_exit_lock_state_tbl[];
extern s32 Sce_area_step;
extern void Sce_exit_lock_set_list(void *, void *);

/* Applies the stage's exit lock list with the states for the story phase and restarts
 * the area routine at step 0. */
void St13_exit_locks_set(void) {
    Sce_exit_lock_set_list(St13_exit_lock_no_tbl, St13_exit_lock_state_tbl + Game_story_phase * 8);
    Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_80117354[])();
extern s32 *D_80117314[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_80117354[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_80117314[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern s16 D_800C1CA4;
extern s16 D_800C1CA6;
extern s16 D_800C1CA8;
extern s16 D_800C1CAA;

/* Area routine of area 0. Step 0 clears the heights kept at 0x800C1CA6 to 0x800C1CAA
 * (once, marked by story flag 0x642) and the value at 0x800C1CA4; step 1 starts
 * scene 0 while flag 0x7B0 is set. */
void St13_area0_phase0_run(void *area) {
    u8 step;

    step = M2C_FIELD(area, u8 *, 4);
    switch (step) {                              /* irregular */
    case 0:
        D_800C1CA4 = 0;
        if (Sce_flag_test(0x642) == 0) {
            D_800C1CA6 = 0;
            D_800C1CA8 = 0;
            D_800C1CAA = 0;
            Sce_flag_on(0x642);
        }
        M2C_FIELD(area, u8 *, 4) = (u8) (M2C_FIELD(area, u8 *, 4) + 1);
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            Sce_event_start(0);
        }
        return;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK Sce_exit_lock_set(M2C_UNK, M2C_UNK, M2C_UNK);

/* Area routine of area 1: scene 0 while story flag 0x7B0 is set; otherwise, once, locks
 * exit 3 while flag 0x4C is clear. */
void St13_area1_phase0_run(void *area) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
        return;
    }
    if ((M2C_FIELD(area, u8 *, 4) == 0) && (Sce_flag_test(0x4C) == 0)) {
        Sce_exit_lock_set(3, 1, 0);
        M2C_FIELD(area, u8 *, 4) = 0xFFU;
    }
}

/* Area routine of area 2. Unless flag 0x21 is already set: locks exit 2, unlocks it at
 * flag 0x4C, then starts scene 0x38 at flag 0x44. Flag 0x7B0 starts scene 0 instead. */
void St13_area2_phase0_run(u8 *area) {
    if (Sce_flag_test(0x7B0)) {
        Sce_event_start(0);
        return;
    }
    switch (area[4]) {
    case 0:
        if (!Sce_flag_test(0x21)) {
            Sce_exit_lock_set(2, 1, 0);
            area[4]++;
        } else {
            area[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x4C)) {
            Sce_exit_lock_set(2, 0, 0);
            area[4]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x44)) {
            Sce_event_start(0x38);
            area[4]++;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void Sce_exit_scene_try(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

/* Does nothing. */
void func_80100800(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void func_80100808(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80117294);
        evp->x4 = 0xFF;
    }
}

/* Area routine of area 12: at step 0 spawns the area's actor set, clears story flags 0x621
 * to 0x63A and marks the step done. */
void St13_area12_phase0_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8011729C);
        St13_flags_621_clear();
        evp->x4 = 0xFF;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_actor_spawn_unslotted(M2C_UNK *);
void Actor62_group_spawn(void);
extern M2C_UNK St13_actor62_entry_tbl;

/* Routine of area 12 while flag 0x1FF is clear. Once flag 0x238 is set: the first time it
 * sets 0x239 and spawns the first entry of the list; later it spawns the group. Always
 * sets 0x1FF. */
s32 St13_area12_prep_run(void *area) {
    if ((M2C_FIELD(area, u8 *, 4) == 0) && (Sce_flag_test(0x238) != 0)) {
        if (Sce_flag_test(0x239) != 0) {
            Actor62_group_spawn();
        } else {
            Sce_flag_on(0x239);
            Sce_actor_spawn_unslotted(&St13_actor62_entry_tbl);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
void Actor62_group_spawn(void);

/* Routine of area 13 while flag 0x1FF is clear: spawns the group once flag 0x239 is set,
 * then sets 0x1FF. */
s32 St13_area13_prep_run(void *area) {
    if ((M2C_FIELD(area, u8 *, 4) == 0) && (Sce_flag_test(0x239) != 0)) {
        Actor62_group_spawn();
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 func_80100968(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_off(s32);

/* Clears story flags 0x621 to 0x63A. What they record is unknown. */
void St13_flags_621_clear(void) {
    s32 flag;

    flag = 0x621;
    do {
        Sce_flag_off(flag & 0xFFFF);
        flag += 1;
    } while ((u32) (flag & 0xFFFF) < 0x63BU);
}

#include "stage_st03_prop_entry.h"
s32 Sce_flag_test(s32);
M2C_UNK Sce_flag_off(M2C_UNK);
extern u16 D_800C1B72;
extern u8 St13_actor62_count_tbl[];
extern u8 St13_area13_actor62_count_tbl[];

/* Spawns a group of actor 0x62. Flags 0x23A and 0x23B hold a level 0 to 3, raised when the count of stage
 * loads (0x800C1B72) passes 10, 20 or 30 (the count restarts). The group is picked by the level from before
 * the raise: 1, 2, 4 or 8 entries, or 0 to 3 in area 13. */
void Actor62_group_spawn(void) {
    s32 level;
    u8 *count;
    u8 first;
    u8 i;

    level = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch ((u8)level) {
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
    if (Game_area_no == 13) {
        count = &St13_area13_actor62_count_tbl[(u8)level];
        first = 9;
    } else {
        count = &St13_actor62_count_tbl[(u8)level];
        first = 1;
    }
    for (i = 0; i < *count; i++) {
        Sce_actor_spawn_unslotted((M2C_UNK *)&((St03PropEntry *)&St13_actor62_entry_tbl)[first + i]);
    }
}

/* Entry: runs the mode routine. */
void Big_actor11_main(u8 *obj) {
    Big_actor11_mode_tbl[obj[0x8]](obj);
}

/* Mode 0: scale 0x200, shadow, model by variant, sight probe, body box, life (16 times the
 * kind's table byte 8), cleared hit words and animation 3. */
void Big_actor11_init(u8 *actor) {
    extern u8 **Big_actor_param_tbl;
    extern u8 Big_actor11_body_box[];
    void Obj_model_set(s32, s32);
    void Sight_probe_init(u8 *, s32, s32);
    s32 life;

    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    Sight_probe_init(actor + 0x4E0, 7, -0x60);
    *(u8 **)(actor + 0x78) = Big_actor11_body_box;
    life = Big_actor_param_tbl[actor[2]][8];
    *(s16 *)(actor + 0xB2) = 0;
    actor[0x74] = 0;
    *(s32 *)(actor + 0x4F0) = 0;
    *(s32 *)(actor + 0x4F4) = 0;
    *(s32 *)(actor + 0x500) = 0;
    *(s32 *)(actor + 0x504) = 0;
    *(s32 *)(actor + 0x510) = 0;
    life <<= 4;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0x6E) = life;
    Obj_anim_set(actor, 3, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

#include "stage_prev_pose.h"
extern void (*Big_actor11_act_tbl[])(u8 *);
void Big_actor11_damage_take(u8 *actor);
void Big_actor11_hit_sphere_add(u8 *);

/* Mode 1: keeps the last pose, takes damage, looks for the player (byte 0xC set; with it
 * clear the player counts as seen), runs the action, then the map test, the body's hit
 * sphere and the shadow. */
void Big_actor11_play(u8 *actor) {
    u8 *probe = actor + 0x4E0;

    *(PrevSVec *)(actor + 0x2C) = *(PrevSVec *)(actor + 0x14);
    *(PrevVec *)(actor + 0x34) = *(PrevVec *)(actor + 0x1C);
    *(PrevSVec *)(actor + 0x5C) = *(PrevSVec *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    actor[0x75] = actor[0x74];
    *(s16 *)(actor + 0x15E) = 0x4210;
    Big_actor11_damage_take(actor);
    if (*(s8 *)(actor + 0xC) == 0) {
        *(s32 *)(actor + 0x4F0) = 1;
    } else {
        *(s32 *)(actor + 0x4F0) = Sight_probe_check(probe, (UpdateActor *)actor);
    }
    Big_actor11_act_tbl[actor[9]](actor);
    if (actor[8] != 2) {
        Big_actor11_map_move((UpdateActor *)actor);
        Big_actor11_hit_sphere_add(actor);
        if (actor[0] & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x118, 0x200, 0);
        }
    }
}

extern u8 **Big_actor_param_tbl;
extern M2C_UNK Sound_call2(M2C_UNK, void *);
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Hit_side_calc(void *, void *, s32, s32);

/* Takes the life of a hit while byte 0xD is set; action 6 only rings. When life runs out,
 * or the damage piled up (falls 1 every 4 frames) reaches 16 times the kind's table byte 9,
 * it is thrown back into action 6. */
void Big_actor11_damage_take(u8 *actor) {
    u8 *work = actor + 0x4E0;
    s32 damage;
    s32 knocked;
    s32 heading;

    if (*(s8 *)(actor + 0xD) != 0) {
        if (!(*(u16 *)0x1F800002 & 3) && *(s16 *)(actor + 0xB2) != 0) {
            *(s16 *)(actor + 0xB2) -= 1;
        }
        damage = *(s32 *)(work + 0x20) & 0xFFFFFF;
        if (damage != 0) {
            knocked = 0;
            if (actor[9] == 6) {
                Sound_call2(0xA3, actor + 0x14);
            } else {
                *(u16 *)(actor + 0x6E) -= damage;
                *(u16 *)(actor + 0xB2) += damage;
                Sound_call2(0xA0, actor + 0x14);
                *(s16 *)(actor + 0x15E) = 0x7FFF;
                if (*(s16 *)(actor + 0x6E) <= 0) {
                    *(s16 *)(actor + 0x6E) = 0;
                    knocked = 1;
                } else if (*(s16 *)(actor + 0xB2) >= Big_actor_param_tbl[actor[2]][9] * 16) {
                    knocked = 1;
                }
                if (knocked) {
                    Obj_anim_set(actor, 0xB, 0);
                    *(s16 *)(actor + 0xB2) = 0;
                    *(s32 *)(work + 0x30) = 0;
                    heading = Hit_side_calc(actor + 0x14, work + 0x28, *(s16 *)(actor + 0x56), 0);
                    if (heading & 0xFFFF0000) {
                        *(s16 *)(actor + 0x56) = heading;
                    } else {
                        *(s16 *)(actor + 0x56) = (heading + 0x800) & 0xFFF;
                    }
                    *(s16 *)(actor + 0x44) = -0x400;
                    *(s16 *)(actor + 0x46) = -0x100;
                    *(s16 *)(actor + 0x4E) = 0x40;
                    actor[0x74] = 1;
                    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
                    actor[9] = 6;
                    actor[0xA] = 0;
                    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
                }
            }
        }
    }
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* While byte 0xD is set, adds a hit sphere of radius 0x80 just above the actor; its attack
 * word is the one at 0x510 (set by the charge) with 0x4080000. */
void Big_actor11_hit_sphere_add(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_80100FA4;

    if (*(s8 *)(actor + 0xD) != 0) {
        *(s32 *)(actor + 0x500) = 0;
        *(SVec_80100FA4 *)(actor + 0x4F8) = *(SVec_80100FA4 *)(actor + 0x14);
        *(u16 *)(actor + 0x4FA) -= 0x80;
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            actor + 0x4F8, 0x80, 0, 0x8000, actor[1], (s32 *)(actor + 0x500),
            *(s32 *)(actor + 0x510) | 0x4080000, 0x800000, 0);
    }
}

/* Map test of a frame: notes a wall hit, and on the ground puts the actor on the floor. If
 * the floor height changed and it was not in the air last frame, it steps back instead. */
void Big_actor11_map_move(UpdateActor *actor) {
    u8 *state = (u8 *)actor + 0x4E0;
    s32 floor_y;

    M2C_FIELD(actor, s32 *, 0x4F4) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x4F4) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        floor_y = Obj_ground_height_get((u8 *)actor);
        if (floor_y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x4F4) |= 4;
            }
        } else {
            actor->pos.y = floor_y;
            actor->prevFixed.y = floor_y << 16;
        }
        M2C_FIELD(state, s32 *, 0x14) |= 2;
    }
}

void Big_actor11_act_wait_watch(u8 *work);
void Big_actor11_act_wait_end(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor11_act_wait(u8 *work) {
    if (work[0xA] == 0) {
        Big_actor11_act_wait_watch(work);
    } else {
        Big_actor11_act_wait_end(work);
    }
}

/* Wait, step 0: stands until the player is seen (byte 0xD set) or it has lost life, then
 * plays animation 4. */
void Big_actor11_act_wait_watch(u8 *actor) {
    s32 wake;

    wake = 0;
    if (M2C_FIELD(actor, s8 *, 0xD) != 0) {
        wake = M2C_FIELD(actor, s32 *, 0x4F0) != 0;
    }
    if (M2C_FIELD(actor, s16 *, 0x6E) != M2C_FIELD(actor, s16 *, 0xB0)) {
        wake = 1;
    }
    if (wake != 0) {
        Obj_anim_set(actor, 4, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
}

M2C_UNK Big_actor11_chase_start_ready();

/* Plays the animation to its end (byte 0xA7), then starts the chase. */
void Big_actor11_act_wait_end(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor11_chase_start_ready();
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
}

void Big_actor11_act_chase_anim_wait(u8 *work);
void Big_actor11_act_chase_run(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor11_act_chase(u8 *work) {
    if (work[0xA] == 0) {
        Big_actor11_act_chase_anim_wait(work);
    } else {
        Big_actor11_act_chase_run(work);
    }
}

/* Chase, step 0: keeps moving to the end of the animation, then plays animation 2. */
void Big_actor11_act_chase_anim_wait(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
}

void Big_actor11_walk_start(u8 *);
void Big_actor11_charge_start(u8 *);
extern s16 Player_heading;
void Big_actor11_anim_change(UpdateActor *arg0, s32 arg1);

#define W4S32(o) (*(s32 *)(state + (o)))
/* Chase, step 1: turns toward the player and runs. When the wait at 0x516 is over, it has
 * been on screen 30 frames, is within 800 and has the player ahead, it shoots (7 in 16) or
 * charges. Every 60 frames or so, with the player not seen, it slows to a walk. */
void Big_actor11_act_chase_run(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *state = actor + 0x4E0;
    s32 seen;
    u16 heading;
    u16 last_heading;
    s16 delta;
    s16 turned;

    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
    seen = Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800);
    if (actor[6] & 0x80) {
        if (*(u16 *)(actor + 0x518) < 0x1E) {
            (*(u16 *)(actor + 0x518))++;
        }
    } else {
        *(u16 *)(actor + 0x518) = 0;
    }
    if (*(u16 *)(state + 0x36) != 0) {
        (*(u16 *)(state + 0x36))--;
    } else if (*(u16 *)(state + 0x38) >= 0x1E && *(u32 *)(actor + 0x80) <= 0x9C400 && seen) {
        if ((rand() & 0xF) < 7) {
            Big_actor11_shoot_start(actor);
        } else {
            Big_actor11_charge_start(actor);
        }
        return;
    }
    if (--*(u16 *)(state + 0x34) == 0) {
        if (*(s32 *)(state + 0x10) == 0) {
            Big_actor11_walk_start(actor);
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
            return;
        }
        *(u16 *)(state + 0x34) = 0x3C;
    }
    heading = *(u16 *)(actor + 0x56);
    last_heading = *(u16 *)(actor + 0x5E);
    delta = heading - last_heading;
    turned = delta;
    if (delta < 0) {
        turned = -delta;
    }
    if (turned < 0x11) {
        Big_actor11_anim_change((UpdateActor *)actor, 2);
    } else if ((s16)heading > (s16)last_heading) {
        Big_actor11_anim_change((UpdateActor *)actor, 7);
    } else {
        Big_actor11_anim_change((UpdateActor *)actor, 8);
    }
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (actor[0xA4] == 2) {
        Sound_call2(0x1B8, actor + 0x14);
    }
}

void Big_actor11_shoot_start(void *);
extern s32 Player_pos;

/* Action 2: walks, turning toward the player. When the player is seen and it is on screen,
 * it shoots or starts the chase again, half and half. */
void Big_actor11_act_walk(u8 *actor) {
    s32 footfall;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x40)) & 0xFFF;
    if (*(s32 *)(actor + 0x4F0) != 0 && (actor[6] & 0x80)) {
        if (rand() & 1) {
            Big_actor11_shoot_start(actor);
        } else {
            Big_actor11_chase_start_ready(actor);
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        }
    } else {
        Obj_anim_step((UpdateActor *)actor);
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        footfall = actor[0xA4] == 5;
        if (actor[0xA4] == 0x13) {
            footfall = 1;
        }
        if (footfall) {
            Sound_call2(0x1B7, actor + 0x14);
        }
    }
}

/* Does nothing. */
void Big_actor11_act3(EVE_WORK *work) {
}

void Big_actor11_act_shoot_end(u8 *);
extern u8 *Shot_alloc();
void Big_actor11_act_shoot_back();

#include "stage_spawn_pos.h"

/* Action 4: backs off while aiming, then makes shot 0x05 at the point at 0x188 and plays
 * the animation out before chasing. */
void Big_actor11_act_shoot(u8 *actor) {
    u8 *shot;

    switch (actor[0xA]) {
    case 0:
        Big_actor11_act_shoot_back();
        break;
    case 1:
        shot = Shot_alloc();
        if (shot != 0) {
            shot[0] = 1;
            shot[2] = 5;
            shot[3] = 0;
            shot[0xF] = actor[1];
            *(SpawnPos16 *)(shot + 0x14) = *(SpawnPos16 *)(actor + 0x188);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        }
        Sound_call2(0x1BA, actor + 0x14);
        actor[0xA]++;
        break;
    case 2:
    default:
        Big_actor11_act_shoot_end(actor);
        break;
    }
}

/* Shoot, step 0: turns toward the player and moves back from step 3 to step 0xB of the animation, until the
 * animation ends and animation 5 starts. */
void Big_actor11_act_shoot_back(u8 *actor) {
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
    if (*(s8 *)(actor + 0xA7)) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    } else {
        if (actor[0xA4] == 3) {
            *(s16 *)(actor + 0x44) = -0x600;
        }
        if (actor[0xA4] == 9) {
            *(s16 *)(actor + 0x44) = -0x400;
        }
        if (actor[0xA4] == 0xB) {
            *(s16 *)(actor + 0x44) = 0;
        }
        Obj_anim_step((UpdateActor *)actor);
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

M2C_UNK Big_actor11_chase_start_ready();

/* Plays the animation to its end (byte 0xA7), then starts the chase. */
void Big_actor11_act_shoot_end(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor11_chase_start_ready();
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
}

void Big_actor11_act_charge_run(u8 *work);
void Big_actor11_act_charge_turn(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor11_act_charge(u8 *work) {
    if (work[0xA] == 0) {
        Big_actor11_act_charge_run(work);
    } else {
        Big_actor11_act_charge_turn(work);
    }
}

s32 rand(void);

/* Charge, step 0: runs on to the end of the animation, then drops the charge's attack and
 * picks a turn of 0x20 to one side at random. */
void Big_actor11_act_charge_run(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Obj_anim_set(actor, 0xA, 0);
        M2C_FIELD(actor, s32 *, 0x510) = 0;
        if (rand() & 1) {
            M2C_FIELD(actor, s16 *, 0x51A) = 0x20;
        } else {
            M2C_FIELD(actor, s16 *, 0x51A) = -0x20;
        }
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
}

M2C_UNK Big_actor11_chase_start();

/* Charge, step 1: turns by the picked amount until the animation ends, then chases again. */
void Big_actor11_act_charge_turn(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor11_chase_start();
        return;
    }
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + M2C_FIELD(actor, u16 *, 0x51A)) & 0xFFF);
    Obj_anim_step((UpdateActor *) actor);
}

/* Action 6: knocked back by damage, or dying; runs the routine of the step, byte 0xA. */
void Big_actor11_act_hurt(u8 *work) {
    Big_actor11_act_hurt_step_tbl[work[0xa]](work);
}

/* Knocked back, step 0: flies until it is down (byte 0x74 clear). Then, with no life left,
 * it blasts, throws out its pickups and goes to mode 2; else it plays animation 0xC. */
void Big_actor11_act_hurt_fall(u8 *actor) {
    u8 *effect;

    if (*(s8 *)(actor + 0x74) == 0) {
        Sound_call2(0x1BC, actor + 0x14);
        if (*(s16 *)(actor + 0x6E) == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0;
                *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x14);
            }
            Obj_drops_spawn(actor, actor + 0x14);
            actor[8] = 2;
            actor[9] = 0;
            actor[0xA] = 0;
        } else {
            Obj_anim_set(actor, 0xC, 0);
            actor[0xA]++;
        }
    } else {
        *(s8 *)(actor + 0x74) = 1;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Knocked back, step 1: waits for the end of the animation (byte 0xA7), then plays animation 0xD. */
void Big_actor11_act_hurt_down(UpdateActor *actor) {
    if (actor->seqCode != 0) {
        Obj_anim_set(actor, 0xD, 0);
        actor->padA[0] += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Knocked back, step 2: at the end of the animation (byte 0xA7) turns 0x400 and starts the chase. */
void Big_actor11_act_hurt_rise(UpdateActor *actor) {
    if (actor->seqCode != 0) {
        actor->rot.y -= 0x400;
        Big_actor11_chase_start_ready();
        return;
    }
    Obj_anim_step(actor);
}

/* Advances the animation. If last frame's animation is not the one asked for, starts that
 * one at the current frame and adds one to the step. */
void Big_actor11_anim_change(UpdateActor *actor, s32 anim) {
    if (actor->prevAction != anim) {
        Obj_anim_set(actor, anim, (s32) actor->seq0);
        actor->padA[0] += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Starts the chase (action 1): animation 0xF, speed 0x200. */
s32 Big_actor11_chase_start(actor)
    u8 *actor;
{
    Obj_anim_set(actor, 0xF, 0);
    *(s16 *)(actor + 0x514) = 0x3C;
    *(s16 *)(actor + 0x44) = 0x200;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 1;
    actor[0xA] = 0;
}

s32 Big_actor11_chase_start();

/* Clears the wait before the next attack and starts the chase. */
s32 Big_actor11_chase_start_ready(void *actor) {
    M2C_FIELD(actor, s16 *, 0x516) = 0;
    return Big_actor11_chase_start();
}

/* Starts the walk (action 2): animation 1, speed 0x100. */
void Big_actor11_walk_start(u8 *actor) {
    Obj_anim_set(actor, 1, 0);
    *(s16 *)(actor + 0x514) = 0x78;
    *(s16 *)(actor + 0x44) = 0x100;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 2;
    actor[0xA] = 0;
}

/* Starts the shooting action (4): animation 6, standing still. */
void Big_actor11_shoot_start(void *actor) {
    Obj_anim_set(actor, 6, 0);
    M2C_FIELD(actor, s16 *, 0x44) = 0;
    M2C_FIELD(actor, s16 *, 0x46) = 0;
    M2C_FIELD(actor, s16 *, 0x4E) = 0;
    M2C_FIELD(actor, s8 *, 9) = 4;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* Starts the charge (action 5): animation 9, speed 0x400, the attack word from the kind's
 * table byte 0xA, and 60 frames before the next attack. */
void Big_actor11_charge_start(u8 *actor) {
    Obj_anim_set(actor, 9, 0);
    *(s32 *)(actor + 0x510) = ((u8 **)Big_actor_param_tbl)[actor[2]][0xA] | 0x1000000;
    *(s16 *)(actor + 0x516) = 0x3C;
    *(s16 *)(actor + 0x44) = 0x400;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    Sound_call2(0x1B9, actor + 0x14);
    actor[9] = 5;
    actor[0xA] = 0;
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor11_free(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Shot05_main(u8 *obj) {
    Shot05_mode_tbl[obj[0x8]](obj);
}

extern u16 Player_pos_z;
s32 ratan2(s32, s32);

typedef struct { s16 x, y, z, pad; } Pos_80101D78;
typedef struct { s32 x, y, z, pad; } Fixed_80101D78;

/* Mode 0: takes its position, sets 24 pieces to make and the heading toward the player. */
void Shot05_init(void *obj) {
    u8 *shot = obj;
    u16 x = *(u16 *)(shot + 0x1E);
    u16 y = *(u16 *)(shot + 0x22);
    u16 z = *(u16 *)(shot + 0x26);

    shot[8] = 1;
    shot[9] = 0;
    shot[0xA] = 0;
    shot[0xB] = 0;
    shot[0xC] = 0;
    shot[0xD] = 0;
    shot[0xE] = 0x18;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = x;
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = y;
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = z;
    *(Fixed_80101D78 *)(shot + 0x34) = *(Fixed_80101D78 *)(shot + 0x1C);
    *(Pos_80101D78 *)(shot + 0x2C) = *(Pos_80101D78 *)(shot + 0x14);
    *(s32 *)(shot + 0xCC) = ratan2(*(s16 *)&Player_pos - *(s16 *)(shot + 0x14),
                                    *(s16 *)&Player_pos_z - *(s16 *)(shot + 0x18));
}

void *Obj_work_get(s8);
TrailEffect *Effect_alloc();

typedef struct {
    u8 x0, x1;
    u8 pad2[8 - 2];
    u8 routine;
    u8 pad9[0xC - 9];
    u8 made, index;
    s8 left, target;
    u8 pad10[0xCC - 0x10];
    s32 xCC;
} Spawner_80101E4C;
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0xC - 4];
    u8 xC, index;
    u8 padE[0x1C - 0xE];
    s16 x, y, z;
    u8 pad22[0x28 - 0x22];
    s32 x28;
} Effect_80101E4C;
typedef struct { u8 pad0[0x188]; s16 x, y, z; } Target_80101E4C;

/* Makes one effect 0x13 a frame at the owner's point 0x188 until all 24 are made. Byte 0xC
 * counts them; each takes one off as it ends. */
void Shot05_play(void *obj) {
    Spawner_80101E4C *shot = obj;
    Target_80101E4C *owner;
    Effect_80101E4C *piece;

    owner = ((Target_80101E4C *(*)(s32))Obj_work_get)(shot->target);
    piece = ((Effect_80101E4C *(*)(void))Effect_alloc)();
    if (piece != NULL) {
        piece->active = 1;
        piece->kind = 0x13;
        piece->x3 = 0;
        piece->xC = shot->x1;
        piece->index = shot->index;
        piece->x28 = shot->xCC;
        piece->x = owner->x;
        piece->y = owner->y;
        piece->z = owner->z;
        shot->made++;
        if (--shot->left == 0) {
            shot->routine++;
        }
    }
    shot->index++;
}

/* Frees the shot once none of its pieces is left. */
void Shot05_free(void *shot) {
    if (M2C_FIELD(shot, s8 *, 0xC) == 0) {
        Shot_free(shot);
    }
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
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
        Obj_mover_add(shot);
    }
    Shadow_queue_obj(shot, 0x3C, 0x200, 0);
}

extern TextureOffset Shot06_uv_tbl[], Shot06_alt_uv_tbl[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 Shot06_map_step(ThrownObject *);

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
        object->u = Shot06_alt_uv_tbl[object->frame].u;
        object->v = Shot06_alt_uv_tbl[object->frame].v;
    } else {
        object->u = Shot06_uv_tbl[object->frame].u;
        object->v = Shot06_uv_tbl[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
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
void Effect_blast_fill(ThrownObject *object, void *request);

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
            Effect_blast_fill(obj, effect);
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
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (Shot06_map_step(obj)) {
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
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        Effect_blast_fill(obj, work);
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
        Effect_blast_fill(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* Mode 3, lying after the flight. A hit with bit 0x20000000 sends it flying again along the
   player's heading (mode 1); certain other hit bits burst it. It flashes for 30 frames (every
   other frame for the first 15, then every frame) and then bursts. */
void Shot06_lie(ThrownObject *obj) {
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
            obj->u = Shot06_alt_uv_tbl[obj->frame].u;
            obj->v = Shot06_alt_uv_tbl[obj->frame].v;
        } else {
            obj->u = Shot06_uv_tbl[obj->frame].u;
            obj->v = Shot06_uv_tbl[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    Shot06_map_step(obj);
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
        M2C_FIELD(actor, u8 *, 0x96) = Shot06_alt_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = Shot06_alt_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = Shot06_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = Shot06_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Vec_map_reflect(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Moves a thrown object against the map and handles what it touched. On the floor it stops
   if its vertical speed is 0xA00 or less, else bounces at five eighths of it with half the
   sideways speed. A touch makes sound 0xB3 and a puff (effect 0x83) with the object's picture.
   In stage 0x0B, on the floor at height -1, it instead frees the object with Pl_shot_free,
   plays sound 0x102 and spawns effect 0x19. Returns 1 once it has stopped. */
s16 Shot06_map_step(ThrownObject *object) {
    extern s8 Game_stage_no;
    s16 landed = 0;
    s32 touched = Obj_map_collide(object);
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
        Vec_map_reflect(&object->speedX, touched);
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
void Effect_blast_fill(ThrownObject *object, void *request) {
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
void Shot09_main(u8 *obj) {
    Shot09_mode_tbl[obj[0x8]](obj);
}

extern struct PL_WORK2 Player_work;
s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80102E40;
typedef struct { s32 w[4]; } Words4_80102E40;

/* Mode 0: sets up the picture, then by variant: 0 and 3 fly along the given heading and rise or fall toward
 * the player's height (mode 1; 3 is larger and another colour), 1 goes to mode 2 and 2 to mode 3, both
 * level along the heading. Frees itself at once if it starts inside the map's solid parts. */
void Shot09_init(u8 *obj) {
    u8 *player = (u8 *)&Player_work;

    *(s32 *)(obj + 0x88) = 0x3D08000E;
    *(s32 *)(obj + 0x8C) = 0x2C808080;
    *(s32 *)(obj + 0x10) = 0;
    *(s32 *)(obj + 0x78) = 0;
    obj[0] |= 0x22;
    *(s16 *)(obj + 0x90) = *(s16 *)(obj + 0x14) = *(s32 *)(obj + 0x1C) >> 16;
    *(s16 *)(obj + 0x92) = *(s16 *)(obj + 0x16) = *(s32 *)(obj + 0x20) >> 16;
    *(s16 *)(obj + 0x94) = *(s16 *)(obj + 0x18) = *(s32 *)(obj + 0x24) >> 16;
    *(Words4_80102E40 *)(obj + 0x34) = *(Words4_80102E40 *)(obj + 0x1C);
    *(Bytes8_80102E40 *)(obj + 0x2C) = *(Bytes8_80102E40 *)(obj + 0x14);
    obj[0x96] = 0xE0;
    obj[0x97] = 0x20;
    *(s16 *)(obj + 0x98) = 0x20;
    obj[0xD] = 0x14;
    *(s16 *)(obj + 0x9A) = 0;
    switch (obj[3]) {
    case 3:
        *(s16 *)(obj + 0x98) = 0x30;
        *(s32 *)(obj + 0x8C) = 0x2C8080FF;
        obj[0xD] = 0x28;
    case 0:
        obj[8] = 1;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xB] = 0x78;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = (u32)(-rsin(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(obj + 0x16)) / ((Obj_distance(obj, player) + 0x24) / 36);
        *(s16 *)(obj + 0x48) = (u32)(-rcos(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        break;
    case 1:
        obj[8] = 2;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = 0x200;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    case 2:
        obj[8] = 3;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x44) = *(s8 *)(obj + 0xC) << 4;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    }
    if (Obj_map_hit_check(obj)) {
        Shot_free(obj);
    }
    *(s32 *)(obj + 0x9C) = 0;
    Sound_call2(0x1AF, obj + 0x14);
}

extern u8 D_801175A4[];
void Shot_free();
s32 Obj_map_hit_check();
TrailEffect * Effect_alloc();

typedef struct { s16 x, y, z; } Point_8010310C;
typedef struct { s16 x, y, z, pad; } Vec16_8010310C;
typedef struct { s32 x, y, z, pad; } Vec32_8010310C;

typedef struct {
    u8 state, x1, kind, sub;
    u8 pad4[8];
    u8 xC;
    u8 padD[0xF];
    s16 x, y, z;
} Trail_8010310C;

typedef struct {
    u8 flags, slot;
    u8 pad2[6];
    u8 state, x9, stage, life;
    u8 padC;
    s8 team, trailWait;
    u8 padF[5];
    Vec16_8010310C pos;
    Vec32_8010310C fixed;
    Vec16_8010310C prevPos;
    Vec32_8010310C prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX;
    u8 pad4E[2];
    s16 pushZ;
    u8 pad52[0x90 - 0x52];
    Point_8010310C last;
    u8 frameU, frameV;
    u16 size;
    u16 spin;
    s32 hit;
} Shot_8010310C;

/* Mode 1: a shot flying at a fixed velocity, with a second x and z term added.
   Each frame it steps its four-frame picture and moves, and every second frame
   leaves a trail effect where it was a frame before. It is freed when its life
   runs out. On entering the map or touching the player it goes to mode 4;
   otherwise it adds its attack as a hit sphere. */
void Shot09_play(Shot_8010310C *shot) {
    Trail_8010310C *trail;
    s32 stage, next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->life == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        stage = shot->stage;
        if (stage == 6) {
            next = 0;
        } else {
            next = stage + 2;
        }
        shot->stage = next;
        shot->frameU = ((u8 *)&D_801175A4)[shot->stage];
        shot->frameV = ((u8 *)&D_801175A4)[shot->stage + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        shot->fixed.x += (shot->speedX + shot->pushX) << 16;
        shot->fixed.y += shot->speedY << 16;
        shot->fixed.z += (shot->speedZ + shot->pushZ) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&shot->fixed, &shot->pos);
        if (shot->trailWait == 0 || --shot->trailWait == 0) {
            trail = ((Trail_8010310C *(*)(void))Effect_alloc)();
            if (trail != 0) {
                trail->state = 1;
                trail->kind = 0xF;
                trail->sub = 4;
                trail->xC = 0;
                trail->x = shot->last.x;
                trail->y = shot->last.y;
                trail->z = shot->last.z;
                shot->trailWait = 2;
            }
        }
        shot->last.x = shot->pos.x;
        shot->last.y = shot->pos.y;
        shot->last.z = shot->pos.z;
    }
    if (((s32 (*)(void *))Obj_map_hit_check)(shot) != 0 || (shot->hit & 0x2000000)) {
        shot->state = 4;
        shot->frameU = 0;
        shot->frameV = 0x40;
    } else if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &shot->pos, shot->size + 0x10, 0, 0xA000, shot->slot, &shot->hit, shot->team | 0x08000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_801175A4[];
void Shot_free(void *);
void Obj_move_by_heading(void *, s32, s32, s32);
TrailEffect *Effect_alloc(void);
s32 Obj_map_hit_check(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode2(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_801175A4[shot->frame];
        shot->v = D_801175A4[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_801175A4[];

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode3(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_801175A4[shot->frame];
        shot->v = D_801175A4[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

/* Gives the shot slot back. */
void Shot09_mode4(void) {
    ((void (*)())Shot_free)();
}

/* Entry: runs the mode routine. */
void Shot13_main(u8 *obj) {
    Shot13_mode_tbl[obj[0x8]](obj);
}

M2C_UNK Shot13_act_pick(u8 *);
extern u8 Shot13_body_box[];

/* Mode 0: clears pitch, roll, velocity, gravity and hit words, sets the model, sight probe and map
   collision box, enters mode 1 and picks the first action (which also runs one frame). */
void Shot13_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    Sight_probe_init(actor + 0xD8, 9, -0x60);
    *(u8 **)(actor + 0x78) = Shot13_body_box;
    actor[0x74] = 0;
    actor[0xCC] = 0;
    *(s32 *)(actor + 0xE8) = 0;
    *(s32 *)(actor + 0xEC) = 0;
    *(s32 *)(actor + 0xF8) = 0;
    *(s32 *)(actor + 0xFC) = 0;
    *(s16 *)(actor + 0x108) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    Shot13_act_pick(actor);
}

#include "stage_w5_vec.h"
extern void (*Shot13_act_tbl[])(u8 *);
extern u16 Shot13_bob_tbl[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
M2C_UNK Shot13_die_try();
M2C_UNK Shot13_map_step();
M2C_UNK Shot13_hit_add();

/* Mode 1: checks for a hit taken, looks for the player, runs the action, then unless removed builds
   the drawn matrix (at 1/8 scale, with a bobbing height), settles against the map and adds its hit sphere
   (not while dying). */
void Shot13_play(u8 *actor) {
    s32 scale[3];

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[0x75] = actor[0x74];
    Shot13_die_try(actor);
    *(s32 *)(actor + 0xE8) = Sight_probe_check(actor + 0xD8, (UpdateActor *)actor);
    Shot13_act_tbl[actor[9]](actor);
    if (actor[8] != 2) {
        *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
        *(u16 *)(actor + 0xAE) += Shot13_bob_tbl[actor[0xCC]++];
        actor[0xCC] &= 0x1F;
        RotMatrixYXZ(actor + 0x54, actor + 0x8C);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix(actor + 0x8C, scale);
        Shot13_map_step(actor);
        if (actor[9] != 6) {
            Shot13_hit_add(actor);
        }
        if (actor[0] & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
        }
    }
}

extern u16 Shot13_time_tbl[];

/* Picks the next idle action at random and runs a frame: 14 in 16 it walks, turning one way or
   the other, else it waits (action 2). The frame count comes from a table of eight. When an action
   calls this, play runs inside play, so the bob, map and hit sphere steps are done twice that frame. */
M2C_UNK Shot13_act_pick(u8 *actor) {
    if ((rand() & 0xF) < 0xE) {
        actor[0xCD] = rand() & 1;
        *(s16 *)(actor + 0x44) = 0x64;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(u16 *)(actor + 0xCE) = Shot13_time_tbl[rand() & 7];
        actor[9] = 0;
    } else {
        *(u16 *)(actor + 0xD0) = Shot13_time_tbl[rand() & 7];
        actor[9] = 2;
    }
    actor[0xA] = 0;
    Shot13_play(actor);
}

/* If the sight probe found the player, starts the chase (action 4): faster speed, pitch rocking
   and a limit of 90 frames. */
void Shot13_chase_try(void *actor) {
    if (M2C_FIELD(actor, s32 *, 0xE8) != 0) {
        M2C_FIELD(actor, s16 *, 0x54) = 0x40;
        M2C_FIELD(actor, s16 *, 0x44) = 0xC8;
        M2C_FIELD(actor, s16 *, 0x10A) = 0x20;
        M2C_FIELD(actor, s16 *, 0xD2) = 0x5A;
        M2C_FIELD(actor, s16 *, 0x46) = 0;
        M2C_FIELD(actor, s16 *, 0x4E) = 0;
        M2C_FIELD(actor, s8 *, 9) = 4;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Unless already dying: on a hit (bits 0x38000000 of the hit word) knocks the actor up and away
   from the source, turns its attack off and starts action 6, the death, with 8 frames to run. */
M2C_UNK Shot13_die_try(actor)
    u8 *actor;
{
    u8 *state = actor + 0xCC;
    s32 side;

    if (actor[9] != 6 && (*(s32 *)(actor + 0xF8) & 0x38000000)) {
        *(s16 *)(actor + 0x108) = 0;
        side = Hit_side_calc(actor + 0x14, actor + 0x100, *(s16 *)(actor + 0x56), 0);
        if (side & 0xFFFF0000) {
            *(s16 *)(actor + 0x56) = (side + 0x800) & 0xFFF;
        } else {
            *(s16 *)(actor + 0x56) = side;
        }
        *(s16 *)(actor + 0x44) = 0x80;
        *(s16 *)(actor + 0x46) = -0x300;
        *(s16 *)(actor + 0x4E) = 0x80;
        *(s16 *)(state + 8) = 8;
        actor[0x74] = 1;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        actor[9] = 6;
        actor[0xA] = 0;
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

/* Collides with the map with the pitch zeroed. Result bits at 0xEC: 1 a wall was hit; 4 the floor
   height changed while on the ground, so the step is undone; 2 the floor was looked up (not airborne). */
M2C_UNK Shot13_map_step(UpdateActor *actor) {
    u8 *state = (u8 *)actor + 0xCC;
    u16 pitch = M2C_FIELD(actor, u16 *, 0x54);
    s32 floorY;

    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s32 *, 0xEC) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0xEC) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        floorY = Obj_ground_height_get((u8 *)actor);
        if (floorY != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0xEC) |= 4;
            }
        } else {
            actor->pos.y = floorY;
            M2C_FIELD(actor, s32 *, 0x38) = floorY << 16;
        }
        M2C_FIELD(state, s32 *, 0x20) |= 2;
    }
    M2C_FIELD(actor, u16 *, 0x54) = pitch;
}

/* Draws the glow slightly above the actor. */
#include "stage_vec_801162ec.h"

/* Adds this frame's hit sphere 0x28 above the actor, carrying the attack held at 0x108; hits
   taken are written to the word at 0xF8. */
M2C_UNK Shot13_hit_add(u8 *actor) {
    *(s32 *)(actor + 0xF8) = 0;
    *(StageVec801162EC *)(actor + 0xF0) = *(StageVec801162EC *)(actor + 0x14);
    *(s16 *)(actor + 0xF2) -= 0x28;
    Hit_sphere_add(actor + 0xF0, 0x28, 0, 0x8000, actor[1], (s32 *)(actor + 0xF8),
                  *(u16 *)(actor + 0x108) | 0x4080000, 0x800000, 0);
}

void Shot13_act_walk_tilt(u8 *work);
void Shot13_act_walk_go(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_walk(u8 *work) {
    if (work[0xA] == 0) {
        Shot13_act_walk_tilt(work);
    } else {
        Shot13_act_walk_go(work);
    }
}

/* Walk step 0: raises the pitch by 0x20 a frame until it is 0xC0, then goes to the next step. */
void Shot13_act_walk_tilt(u8 *actor) {
    s16 pitch;

    pitch = M2C_FIELD(actor, s16 *, 0x54);
    if (pitch == 0xC0) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(actor, s16 *, 0x54) = (s16) (pitch + 0x20);
}

/* Walk step 1: unless a wall or ledge takes over, moves forward, turning by 0x40 on some frames,
   and starts the chase if the player is seen. Picks a new action when the frame count runs out. */
void Shot13_act_walk_go(u8 *actor) {
    if (Shot13_obstacle_try(actor) == 0) {
        if (--*(u16 *)(actor + 0xCE) == 0) {
            Shot13_act_pick(actor);
            return;
        }
        if ((rand() & 0xF) >= 10) {
            if (*(s8 *)(actor + 0xCD) != 0) {
                *(u16 *)(actor + 0x56) += 0x40;
            } else {
                *(u16 *)(actor + 0x56) -= 0x40;
            }
            *(u16 *)(actor + 0x56) &= 0xFFF;
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        Shot13_chase_try(actor);
    }
}

extern void Shot13_turn_back_set(u8 *);
extern void Shot13_attack_jump_set(u8 *);

/* Acts on the map result: a wall turns the actor back (returns 1), a change of floor height makes
   it leap (returns -1); otherwise returns 0. */
s32 Shot13_obstacle_try(u8 *actor) {
    if (*(s32 *)(actor + 0xEC) & 1) {
        Shot13_turn_back_set(actor);
        return 1;
    }
    if (*(s32 *)(actor + 0xEC) & 4) {
        Shot13_attack_jump_set(actor);
        return -1;
    }
    return 0;
}

#include "stage_back_8011650c.h"

/* Starts action 1, turning to the opposite heading. Also copies back the position from the start of
   the frame, which changes nothing here: the actor has not moved yet when an action calls this. */
void Shot13_turn_back_set(u8 *arg) {
    Actor_8011650C *actor = (Actor_8011650C *)arg;

    actor->pos = actor->prevPos;
    actor->fixed = actor->prevFixed;
    actor->step = 1;
    actor->state = 0;
    actor->heading = (actor->angle + 0x800) & 0xFFF;
}

extern u8 **Shot_param_tbl;

/* Starts the leap attack (action 5): plays sound 0x15C, throws the actor forward and up and
   takes its attack from byte 0xA of the shot kind's parameter row. */
void Shot13_attack_jump_set(u8 *actor) {
    u8 attack;

    *(s16 *)(actor + 0x44) = 0x180;
    *(s16 *)(actor + 0x46) = -0x200;
    *(s16 *)(actor + 0x4E) = 0x50;
    *(s16 *)(actor + 0x54) = 0xE80;
    Sound_call2(0x15C, actor + 0x14);
    actor[0x74] = 1;
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    attack = Shot_param_tbl[actor[2]][0xA];
    actor[9] = 5;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x108) = attack;
}

/* Action 1, turn: brings the pitch back to 0 and turns 0x40 a frame to the heading wanted at 0xD6,
   then picks a new action. */
void Shot13_act_turn(u8 *actor) {
    s16 *state = (s16 *)(actor + 0xCC);

    if (*(s16 *)(actor + 0x56) == *(s16 *)(actor + 0xD6)) {
        Shot13_act_pick(actor);
    } else {
        if (*(s16 *)(actor + 0x54) != 0) {
            if (*(s16 *)(actor + 0x54) < 0x800) {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
            *(u16 *)(actor + 0x54) &= 0xFFF;
        }
        if (state[5] < *(s16 *)(actor + 0x56)) {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) - 0x40;
        } else {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) + 0x40;
        }
        *(u16 *)(actor + 0x56) &= 0xFFF;
    }
}

/* Actions 2 and 3, wait: levels the pitch and counts down, then picks a new action. Only action 2
   starts a chase when the player is seen. */
void Shot13_act_wait(u8 *actor)
{
    u8 *state = actor + 0xCC;

    if (*(s16 *)(actor + 0x54) != 0) {
        if (*(s16 *)(actor + 0x54) < 0x800) {
            *(s16 *)(actor + 0x54) -= 0x20;
        } else {
            *(s16 *)(actor + 0x54) += 0x20;
        }
        *(u16 *)(actor + 0x54) &= 0xFFF;
    }
    if (*(u16 *)(state + 4) == 0) {
        Shot13_act_pick(actor);
    } else {
        (*(u16 *)(state + 4))--;
        if (actor[9] == 2) {
            Shot13_chase_try(actor);
        }
    }
}

void Shot13_act_chase_turn(u8 *work);
void Shot13_act_chase_walk(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_chase(u8 *work) {
    if (work[0xA] == 0) {
        Shot13_act_chase_turn(work);
    } else {
        Shot13_act_chase_walk(work);
    }
}

extern s32 Player_pos;

/* Chase step 0: turns toward the player by 0x80 a frame (the last turn can be nearly twice that);
   goes to the next step once no turn is left. */
void Shot13_act_chase_turn(u8 *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x80);
    if ((turn << 0x10) != 0) {
        M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
        return;
    }
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Chase step 1: swings the pitch between 0x40 and 0x180 and runs straight on; leaps when the player is
   within 200 and it is heading near them. Stops for 30 frames (action 3) when the time is up, or when
   it is not heading near the player and is more than 500 away. */
void Shot13_act_chase_walk(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 Shot13_obstacle_try(u8 *actor);
    void Shot13_attack_jump_set(u8 *actor);

    if (Shot13_obstacle_try(actor) != 0) {
        return;
    }
    *(s16 *)(actor + 0x54) += *(u16 *)(actor + 0x10A);
    if (*(s16 *)(actor + 0x54) == 0x40) {
        *(s16 *)(actor + 0x10A) = 0x20;
    }
    if (*(s16 *)(actor + 0x54) == 0x180) {
        *(s16 *)(actor + 0x10A) = -0x20;
    }
    if (*(u16 *)(actor + 0xD2) != 0) {
        (*(u16 *)(actor + 0xD2))--;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            if (*(u32 *)(actor + 0x80) <= 0x9C40) {
                Shot13_attack_jump_set(actor);
            }
            return;
        }
        if (*(u32 *)(actor + 0x80) <= 0x3D08F) {
            return;
        }
    }
    *(s16 *)(actor + 0xD0) = 0x1E;
    actor[9] = 3;
    actor[0xA] = 0;
}

void Shot13_act_attack_jump_fly(u8 *work);
void Shot13_act_attack_jump_back(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_attack_jump(u8 *work) {
    if (work[0xA] == 0) {
        Shot13_act_attack_jump_fly(work);
    } else {
        Shot13_act_attack_jump_back(work);
    }
}

/* Leap step 0: flies under gravity (stopping forward at a wall). On touching the player (hit bit
   0x2000000, carried by the hit spheres of the player and of the player's shield weapon) it
   reverses heading and turns the attack off; on landing it waits 30 frames (action 3). */
void Shot13_act_attack_jump_fly(u8 *actor) {
    if (*(s32 *)(actor + 0xEC) & 1) {
        *(s16 *)(actor + 0x44) = 0;
    }
    if (*(s8 *)(actor + 0x74) == 0) {
        *(s16 *)(actor + 0xD0) = 0x1E;
        *(s16 *)(actor + 0x108) = 0;
        actor[9] = 3;
        actor[0xA] = 0;
    } else if (*(s32 *)(actor + 0xF8) & 0x2000000) {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        actor[0xA]++;
        *(s16 *)(actor + 0x108) = 0;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

/* Leap step 1: flies on in the reversed heading (stopping forward at a wall) until it lands, then
   waits 30 frames (action 3). */
void Shot13_act_attack_jump_back(u8 *actor) {
    if (M2C_FIELD(actor, s32 *, 0xEC) & 1) {
        M2C_FIELD(actor, s16 *, 0x44) = 0;
    }
    if (M2C_FIELD(actor, s8 *, 0x74) == 0) {
        M2C_FIELD(actor, s16 *, 0xD0) = 0x1E;
        M2C_FIELD(actor, s8 *, 9) = 3;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        return;
    }
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
    M2C_FIELD(actor, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x46) + M2C_FIELD(actor, u16 *, 0x4E));
}

#include "stage_w3_pos8.h"
void Obj_drops_spawn(void *, void *);

/* Action 6, death: tumbles until 8 frames pass, it hits a wall or it lands; then spawns a blast
   (effect kind 0x80), drops its pickups and goes to mode 2. */
void Shot13_act_die(u8 *actor) {
    u16 timer;
    s32 over;
    u8 *effect;

    timer = *(u16 *)(actor + 0xD4) - 1;
    over = timer == 0;
    *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) + 0x200) & 0xFFF;
    *(u16 *)(actor + 0xD4) = timer;
    if (*(s32 *)(actor + 0xEC) & 1) {
        over = 1;
    }
    if (*(s8 *)(actor + 0x74) == 0) {
        over = 1;
    }
    if (over) {
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0;
            *(W3Pos8 *)(effect + 0x38) = *(W3Pos8 *)(actor + 0x14);
        }
        Obj_drops_spawn(actor, actor + 0x14);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

/* Gives the shot slot back. */
void Shot13_free(void) {
    ((void (*)())Shot_free)();
}

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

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
void Effect0F_grow_brighten(ColorFade *fade) {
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
void Effect0F_shrink(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Runs the routine for the variant byte. */
void Effect13_main(u8 *obj) {
    D_80117660[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void Effect13_spray_run(u8 *obj) {
    Effect13_spray_mode_tbl[obj[0x8]](obj);
}

extern u8 Effect13_uv_tbl[];
extern u8 D_80117645[];

/* Variant 0, mode 0: one piece of a spray: a sprite with one of the first four pictures, a
 * life of 36 frames and a first hit sphere. */
void Effect13_spray_init(u8 *actor) {
    s32 grey;

    actor[8] = 1;
    actor[0x40] = 0x80;
    *(s16 *)(actor + 0x2E) = 0x24;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x2C) = 0;
    actor[0] |= 2;
    *(s16 *)(actor + 0x42) = *(s8 *)(actor + 0xD);
    actor[0x41] = rand() & 3;
    *(u16 *)(actor + 0x38) = *(u16 *)(actor + 0x1C);
    *(u16 *)(actor + 0x3A) = *(u16 *)(actor + 0x1E);
    *(u16 *)(actor + 0x3C) = *(u16 *)(actor + 0x20);
    grey = actor[0x40];
    *(s32 *)(actor + 0x18) = 0x2E000000 | (grey << 16) | (grey << 8) | grey;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(s32 *)(actor + 0x14) = 0x3D08002E;
    actor[0x22] = Effect13_uv_tbl[actor[0x41] * 2];
    actor[0x23] = D_80117645[actor[0x41] * 2];
    *(s16 *)(actor + 0x24) = 0x20;
    Hit_sphere_add(actor + 0x1C, 0x20, 0, 0xA000, actor[1], (s32 *)(actor + 0x30), 0x68000010, 0, 0x80);
}

extern u8 Effect13_body_box[];
extern s32 Map_ground_height_box_get(void *, void *, s32, s32);
extern s32 Map_move_check(void *, void *, void *, s32);

/* Mode 1: flies out along its heading, weaving and bobbing, never below the floor, its hit sphere growing.
 * Darkens over its last 5 frames; ends on time, on the map or on hit bit 0x2000000. */
void Effect13_spray_play(u8 *actor) {
    u8 *state = actor + 0x28;
    s16 pos[4];
    s32 angle;
    s32 color;
    s32 life;
    u8 c0;
    u8 c1;
    u8 c2;
    s16 low;
    s32 weave;

    if (Map_move_check(actor + 0x1C, actor + 0x1C, Effect13_body_box, actor[1]) == 0 && !(*(u32 *) (actor + 0x30) & 0x2000000)) {
        life = *(s16 *) (actor + 0x2E);
        if (life < 6) {
            actor[0x40] = life << 4;
        } else {
            actor[0x40] = 0x80;
        }
        c0 = c1 = c2 = state[0x18];
        *(s32 *) (actor + 0x18) = 0x2E000000 | (c2 << 16) | (c1 << 8) | c0;
        if (++state[0x19] >= 7) {
            state[0x19] = 0;
        }
        actor[0x22] = Effect13_uv_tbl[state[0x19] * 2];
        actor[0x23] = D_80117645[state[0x19] * 2];
        *(u16 *) (actor + 0x24) += 2;
        weave = (rsin((++*(u16 *) (state + 0x1A) & 0x3F) << 6) << 8) >> 12;
        angle = *(s32 *) state + weave;
        angle &= 0xFFF;
        *(u16 *) (actor + 0x1C) += (rsin(angle) * 40) >> 12;
        *(u16 *) (actor + 0x20) += (rcos(angle) * 40) >> 12;
        *(u16 *) (state + 4) = (*(u16 *) (state + 4) + 0x20) & 0xFFF;
        *(u16 *) (actor + 0x1E) = *(u16 *) (state + 0x12) + ((rsin(*(u16 *) (state + 4)) * 80) >> 12);
        pos[0] = *(u16 *) (actor + 0x1C);
        pos[1] = *(u16 *) (actor + 0x1E);
        pos[2] = *(u16 *) (actor + 0x20);
        pos[1] = Map_ground_height_box_get(pos, Effect13_body_box, 0, actor[1]);
        if (pos[1] < *(s16 *) (actor + 0x1E)) {
            *(u16 *) (actor + 0x1E) = pos[1];
        }
        Hit_sphere_add(actor + 0x1C, *(u16 *) (actor + 0x24), 0, 0xA000, actor[1], (s32 *) (state + 8), 0x68000010, 0, 0x80);
        *(s32 *) (state + 8) = 0;
        if (--*(s16 *) (state + 6) != 0) {
            return;
        }
    }
    actor[8]++;
}

void *Obj_work_get(s8);

/* Mode 2: takes one off the owner's count of live pieces and frees the effect. */
void Effect13_spray_free(void *effect) {
    void *owner;

    owner = Obj_work_get(M2C_FIELD(effect, s8 *, 0xC));
    M2C_FIELD(owner, u8 *, 0xC) = (u8) (M2C_FIELD(owner, u8 *, 0xC) - 1);
    Effect_free(effect);
}

/* Entry: runs the mode routine. */
void Small_obj00_main(u8 *obj) {
    Small_obj00_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(01);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 D_80118C9D;
s32 Sce_flag_off(s32);

/* Set-up of the object that loads and unloads things by zone of the map: takes this stage and
   area's zone list, empties the watched list, clears one story flag that depends on the stage,
   and runs its first frame. */
void Small_obj00_init(u8 *obj) {
    /* The original reads the area number through its address, as an array element. */
    extern s8 Game_stage_no[];

    obj[0] = 1;
    M2C_FIELD(obj, s8 *, 0x1D) = -1;
    M2C_FIELD(obj, s8 *, 0x1C) = -1;
    M2C_FIELD(obj, s32 *, 0x14) = Small_obj00_zone_tbl[Game_stage_no[0]][Game_area_no];
    M2C_FIELD(obj, s32 *, 0x18) = 0;
    Small_obj00_watch_list = -1;
    D_80118C9D = 0xFF;
    switch (Game_stage_no[0]) {
    case 0:
        Sce_flag_off(0x630);
        break;
    case 9:
        Sce_flag_off(0x610);
        break;
    case 14:
        Sce_flag_off(0x610);
        break;
    case 19:
        Sce_flag_off(0x620);
        break;
    case 20:
        Sce_flag_off(0x609);
        break;
    case 26:
        Sce_flag_off(0x605);
        break;
    case 29:
        Sce_flag_off(0x604);
        break;
    }
    obj[8] = 1;
    Small_obj00_play(obj);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern u16 Player_pos_z;
extern s32 D_80118C8C, D_80118C90, D_80118C94, D_80118C98;

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_801179AC;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_801179AC *events;
} MapArea_801179AC;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_801179AC;

typedef void (*AreaHandler_801179AC)(u8 *);

#define WATCHED_801179AC ((WatchedObject_801179AC *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_801179AC(now, before) \
    found = ((u8 *(*)(u8))Obj_work_get)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_801179AC(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_801179AC() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the zones (rectangles of 512-unit grid squares) of the area's zone list.
   When the player is inside a zone other than the current one: each watched object that has gone since the
   last frame gets its event's story flag set, every other watched object is put in mode 2 and run (which
   removes it; this includes one that went earlier, as the list is not shortened), the zone is noted and this
   object goes to mode 2, which creates the new zone's objects. For the current zone only the flags of the
   gone objects are set. Ends by remembering which pool slots are in use, for the next comparison. */
void Small_obj00_play(u8 *watcher) {
    u8 *work = watcher + 0x14;
    MapArea_801179AC *area;
    WatchedObject_801179AC *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 row;
    u8 *obj;

    for (area = *(MapArea_801179AC **)(watcher + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            row = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)row < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_801179AC(Actor_live_bits, D_80118C90);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_801179AC(Big_actor_live_bits, D_80118C8C);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_801179AC(Shot_live_bits, D_80118C94);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_801179AC(Small_obj_live_bits, D_80118C98);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_801179AC **)(work + 4) = area;
                watcher[8] = 2;
            }
        } else {
            for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_801179AC(Actor_live_bits, D_80118C90);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x40:
                    GONE_801179AC(Big_actor_live_bits, D_80118C8C);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x60:
                    GONE_801179AC(Shot_live_bits, D_80118C94);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0xE0:
                    GONE_801179AC(Small_obj_live_bits, D_80118C98);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                }
            }
        }
    }
    D_80118C90 = Actor_live_bits;
    D_80118C8C = Big_actor_live_bits;
    D_80118C94 = Shot_live_bits;
    D_80118C98 = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 id;
    u8 kind;
    u8 x2, x3, x4, x5, x6;
    u8 turn;
    s32 x8;
    ActorVector pos;
    s32 flag; /* the thing is not created once this scenario flag is set */
} AreaSpawn_80111CD0;

typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaSpawn_80111CD0 *spawns;
} MapArea_80111CD0;

typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111CD0;

#define BYTES_80111CD0 ((u8 *)obj)

/* Puts the new object where its record says, standing still and facing its turn. */
#define PLACE_80111CD0() \
    obj->fixed.x = obj->prevFixed.x = spawn->pos.x << 16; \
    obj->fixed.y = obj->prevFixed.y = spawn->pos.y << 16; \
    obj->fixed.z = obj->prevFixed.z = spawn->pos.z << 16; \
    obj->pos = obj->prevPos = spawn->pos; \
    obj->rot.x = obj->prevRot.x = 0; \
    obj->rot.y = obj->prevRot.y = spawn->turn << 4; \
    obj->rot.z = obj->prevRot.z = 0

/* Adds the new object to the watched list, with the number of its record. */
#define LIST_80111CD0() \
    watch->object = BYTES_80111CD0[1]; \
    watch->event = i; \
    watch++

/* Creates the things on the entered zone's list whose story flag is not set (actors, big
   actors, shots, small objects), notes each on the watched list, and goes back to mode 1. */
void Small_obj00_zone_spawn(u8 *self) {
    u8 *self_bytes = self + 0x14;
    s32 i = 0;
    MapArea_80111CD0 *area = *(MapArea_80111CD0 **)(self + 0x18);
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&Small_obj00_watch_list;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->id != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    *(ActorVector *)(BYTES_80111CD0 + 0x38) = spawn->pos;
                    *(s16 *)(BYTES_80111CD0 + 0x1C) = spawn->pos.x;
                    *(s16 *)(BYTES_80111CD0 + 0x1E) = spawn->pos.y;
                    *(s16 *)(BYTES_80111CD0 + 0x20) = spawn->pos.z;
                    LIST_80111CD0();
                }
                break;
            }
        }
    }
    watch->event = -1;
    watch->object = 0xFF;
    self_bytes[8] = area->id;
    self_bytes[9] = area->start;
    self[8] = 1;
}

/* Runs the routine for the variant byte. */
void Small_obj27_main(u8 *obj) {
    D_80117720[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_80105A20(u8 *obj) {
    D_80117740[obj[0x8]](obj);
}

void Obj_model_set(s32, s32);
s32 Pl_control_take_try(u8 *);
void Small_obj27_lift_play();

extern u16 Game_stage_no;
typedef struct { s16 x, y, z, pad; } Vec16_80105A5C;
typedef struct { s32 x, y, z, pad; } Vec32_80105A5C;
typedef struct { s8 number, part; s16 pad2; } Area_80105A5C;
typedef struct { s16 opened, pad2; } Doors_80105A5C;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_80105A5C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    Vec32_80105A5C nextFixed;
    Vec16_80105A5C nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_80105A5C;

typedef struct {
    s32 height;
    Vec16_80105A5C rot;
    Vec16_80105A5C pos;
} Part_80105A5C;

typedef struct {
    u8 flags;
    u8 pad1[4];
    u8 kind;
    u8 pad6[2];
    u8 step, routine, stage, side;
    u8 padC;
    u8 timer;
    s8 turn, direction;
    void *model;
    u8 pad14[4];
    s32 matrix[5];
    Part_80105A5C part;
    s32 color;
} Actor_80105A5C;

/* First frame of a lift (small object 0x27). In some areas it arrives from above with the
   player on it when the player stands at its position; elsewhere it takes back the height it
   was left at, kept in three words of main-program memory. */
void Small_obj27_lift_init(void *arg) {
    extern u8 D_801176FC[], D_80117708[], D_80117714[];
    Actor_80105A5C *actor = arg;
    Player_80105A5C *player;
    Part_80105A5C *part;

    actor->flags |= 6;
    actor->matrix[0] = 0x1000;
    actor->matrix[1] = 0;
    actor->matrix[2] = 0x1000;
    actor->matrix[3] = 0;
    actor->matrix[4] = 0x1000;
    actor->part.height = 0;
    *(s32 *)&actor->part.rot.x = 0;
    *(s32 *)&actor->part.rot.z = 0;
    actor->part.rot.x = 0;
    actor->part.rot.y = actor->direction << 4;
    actor->part.rot.z = 0;
    ((void (*)(void *, void *))RotMatrixYXZ)(&actor->part.rot, actor->matrix);
    player = (Player_80105A5C *)&Player_work;
    part = &actor->part;
    if (*(s8 *)&Game_stage_no == 0xE) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    } else {
        ((void (*)(void *, s32))Obj_model_set)(actor, (s32)&actor->padC);
    }
    actor->side = actor->timer;
    if (((Area_80105A5C *)&Game_stage_no)->number == 0xE || ((Area_80105A5C *)&Game_stage_no)->number == 0x14
        || (((Area_80105A5C *)&Game_stage_no)->number == 0x13 && ((Area_80105A5C *)&Game_stage_no)->part == 0)) {
        actor->model = D_80117708;
        if ((actor->kind & 0xF) || ((Doors_80105A5C *)&D_800C1CA4)->opened) {
            actor->routine = 0;
            actor->stage = 0;
            if (*(s8 *)&Game_stage_no == 0xE) {
                actor->part.pos.y = -0x181;
            } else if (*(s8 *)&Game_stage_no == 0x14) {
                actor->part.pos.y = -1;
            } else if (*(s8 *)&Game_stage_no == 0x13) {
                actor->part.pos.y = -1;
            }
            actor->turn = 8;
        } else if (actor->part.pos.x == player->pos.x && actor->part.pos.z == player->pos.z) {
            player->nextPos.x = player->pos.x = actor->part.pos.x;
            player->nextPos.y = player->pos.y = actor->part.pos.y;
            player->nextPos.z = player->pos.z = actor->part.pos.z;
            player->nextFixed.x = player->nextPos.x << 16;
            player->nextFixed.y = player->nextPos.y << 16;
            player->nextFixed.z = player->nextPos.z << 16;
            player->nextAngle = player->angle = (part->rot.y + 0x800) & 0xFFF;
            if (((s32 (*)(void *))Pl_control_take_try)(player) != 1) {
                return;
            }
            if (player->routine == 3) {
                return;
            }
            player->routine = 3;
            player->stage = 1;
            player->flags |= 0x10;
            player->nextPos.x = player->pos.x = actor->part.pos.x;
            player->nextPos.y = player->pos.y = actor->part.pos.y;
            player->nextPos.z = player->pos.z = actor->part.pos.z;
            player->nextFixed.x = player->nextPos.x << 16;
            player->nextFixed.y = player->nextPos.y << 16;
            player->nextFixed.z = player->nextPos.z << 16;
            player->nextTilt = 0;
            player->nextRoll = 0;
            player->nextStep = 0;
            player->nextAngle = player->angle = (part->rot.y + 0x800) & 0xFFF;
            actor->turn = 8;
            actor->routine = 2;
            part->height = ((s32 (*)(void *, void *, s32, s32))Map_ground_height_box_get)(&actor->part.pos, D_801176FC, 0, 0xFFFF);
            ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
            ((Doors_80105A5C *)&D_800C1CA4)->opened = 1;
        } else {
            actor->routine = 0;
            actor->stage = 0;
            if (*(s8 *)&Game_stage_no == 0xE) {
                actor->part.pos.y = -0x181;
            } else if (*(s8 *)&Game_stage_no == 0x14) {
                actor->part.pos.y = -1;
            } else if (*(s8 *)&Game_stage_no == 0x13) {
                actor->part.pos.y = -1;
            }
            actor->turn = 8;
            ((Doors_80105A5C *)&D_800C1CA4)->opened = 1;
        }
    } else {
        if (actor->direction == 0) {
            actor->model = D_80117708;
        } else {
            actor->model = D_80117714;
        }
        actor->routine = 0;
        actor->stage = 0;
        if ((actor->kind & 0xF) == 2) {
            if (*(s16 *)&D_800C1CAA != 0) {
                part->height = actor->part.pos.y;
                actor->part.pos.y = *(s16 *)&D_800C1CAA;
                actor->kind = 0x11;
            } else {
                part->height = actor->part.pos.y;
            }
        } else {
            part->height = actor->part.pos.y;
            if (actor->side == 0) {
                if (*(s16 *)&D_800C1CA6 != 0) {
                    actor->part.pos.y = *(s16 *)&D_800C1CA6;
                    actor->kind = (actor->kind & 0xF0) | 2;
                }
            } else {
                if (*(s16 *)&D_800C1CA8 != 0) {
                    actor->part.pos.y = *(s16 *)&D_800C1CA8;
                    actor->kind = (actor->kind & 0xF0) | 2;
                }
            }
        }
    }
    {
        Actor_80105A5C *door = actor;

        door->step = 1;
        door->color = 0x2C808080;
        door->timer = 0x78;
        ((void (*)(void *))Small_obj27_lift_play)(door);
    }
}

extern s32 (*Small_obj27_lift_act_tbl[])();

/* One frame of the lift: runs the action and queues it for the test against solid objects. */
void Small_obj27_lift_play(UpdateActor *actor) {
    Small_obj27_lift_act_tbl[actor->step]();
    Obj_solid_add(actor, 5, -1, 0);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_80105EF4(void) {
    Small_obj_free();
}

extern s32 Moji_word __asm__("Moji_flag");
extern s32 MojiTaskExec2(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_80105F14;
typedef struct { s32 x, y, z, pad; } Vec32_80105F14;
typedef struct { s8 number, part; s16 pad2; } Area_80105F14;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_80105F14 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0xC6];
    void *held;
    u8 pad188[0x428 - 0x188];
    Vec32_80105F14 nextFixed;
    Vec16_80105F14 nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_80105F14;

typedef struct {
    u8 pad0[6];
    s16 angle;
    u8 pad8[4];
    Vec16_80105F14 pos;
} Part_80105F14;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[3];
    u8 routine, stage;
    u8 padB[2];
    s8 timer, turn;
    u8 padF[0x1D];
    Part_80105F14 part;
} Actor_80105F14;

/* Action: waits for the player to examine it from the front, shows the area's message, and
   unless the second answer is picked starts it rising or sinking. A sinking lift takes the
   player with it. */
void Small_obj27_lift_act_wait(void *arg) {
    Actor_80105F14 *actor = arg;
    Player_80105F14 *player = (Player_80105F14 *)&Player_work;
    Part_80105F14 *part = &actor->part;
    s32 message;

    if (*(s8 *)&Game_stage_no == 0x13 && ((s32 (*)(s32))Sce_flag_test)(0x64B)) {
        return;
    }
    if (actor->stage == 1 || !((s32 (*)(s32))Sce_flag_test)(0x49)) {
        message = *(s32 *)&Moji_flag;
    } else {
        message = 0;
    }
    if (actor->stage == 0) {
        if (player->angle > ((part->angle + 0x620) & 0xFFF) && player->angle < ((part->angle + 0x9E0) & 0xFFF)
            && player->held == actor) {
            actor->stage = 1;
            player->held = 0;
            player->flags |= 0x40;
            if (*(s8 *)&Game_stage_no == 0xE || *(s8 *)&Game_stage_no == 0x14) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
            } else if (actor->kind == 0) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 0x17);
            } else if (!((s32 (*)(s32))Sce_flag_test)(0x49)) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 6);
            }
        }
        return;
    }
    if (message < 0) {
        return;
    }
    if ((message & 0xFF) == 0) {
        if (!((s32 (*)(void *))Pl_control_take_try)(player)) {
            return;
        }
        if (((Area_80105F14 *)&Game_stage_no)->number == 0xE || ((Area_80105F14 *)&Game_stage_no)->number == 0x14
            || (((Area_80105F14 *)&Game_stage_no)->number == 0x13 && ((Area_80105F14 *)&Game_stage_no)->part == 0)) {
            actor->routine = 1;
            actor->timer = -0x61;
            actor->turn *= -1;
            ((void (*)(s32, void *))Sound_call2)(0x178, &actor->part.pos);
            return;
        }
        if (((s32 (*)(s32))Sce_flag_test)(0x49)) {
            if ((actor->kind & 0xF) == 2) {
                ((s32 (*)(void *))Pl_control_take_try)(player);
                player->routine = 3;
                player->stage = 1;
                player->flags |= 0x10;
                player->nextPos.x = player->pos.x;
                player->nextPos.y = player->pos.y;
                player->nextPos.z = player->pos.z;
                player->nextFixed.x = player->nextPos.x << 16;
                player->nextFixed.y = player->nextPos.y << 16;
                player->nextFixed.z = player->nextPos.z << 16;
                player->nextTilt = 0;
                player->nextAngle = player->angle;
                player->nextRoll = 0;
                player->nextStep = 0;
                if (actor->kind & 0xF0) {
                    if (((s32 (*)(s32))Sce_flag_test)(0x6B)) {
                        actor->turn = 4;
                        actor->routine = 2;
                        player->nextAngle = 0x7FF;
                        ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
                    } else {
                        actor->turn = 0xC;
                        ((void (*)(s32))Sce_flag_on)(0x6B);
                        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
                        actor->routine = 5;
                        player->nextAngle = 0x7FF;
                    }
                } else {
                    actor->turn = 0xC;
                    actor->routine = 2;
                    ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
                }
            } else {
                actor->turn = -0xC;
                actor->routine = 1;
                ((void (*)(s32, void *))Sound_call2)(0x178, &actor->part.pos);
            }
            return;
        }
    }
    player->flags &= ~0x40;
    actor->stage = 0;
}

extern u16 Game_stage_no;
extern M2C_UNK Sound_call2(M2C_UNK, void *);
extern u8 Player_status_flag;

/* Action: raises the lift by its speed (byte 0xE) until it is at the top, then saves or clears
   the remembered height. Where the lift leaves the area, it rises for a fixed time, then fades out. */
void Small_obj27_lift_act_rise(u8 *actor) {
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        if (*(s8 *)(actor + 0xD) != 0x30) {
            *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
            actor[0xD]--;
        } else {
            Screen_fade_start(0xA);
            actor[9] = 3;
        }
        return;
    }
    *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
    if ((actor[5] & 0xF0) == 0) {
        if (__builtin_abs(*(s16 *)(actor + 0x3A) - *(s32 *)(actor + 0x2C)) >= 0x2E0) {
            *(u16 *)(actor + 0x3A) = *(s32 *)(actor + 0x2C) - 0x2E0;
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            Sound_call2(0x179, actor + 0x38);
            actor[5] = (actor[5] & 0xF0) | 2;
            if (actor[0xB] == 0) {
                D_800C1CA6 = *(u16 *)(actor + 0x3A);
            } else {
                D_800C1CA8 = *(u16 *)(actor + 0x3A);
            }
        }
    } else {
        if (*(s32 *)(actor + 0x2C) >= *(s16 *)(actor + 0x3A)) {
            *(u16 *)(actor + 0x3A) = (u16)(*(u16 *)(actor + 0x3A) + 0x10) + (*(u16 *)(actor + 0x3A) - *(s32 *)(actor + 0x2C));
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            Sound_call2(0x179, actor + 0x38);
            actor[5] = (actor[5] & 0xF0) | 2;
            D_800C1CAA = 0;
        }
    }
}

extern s32 Player_place_y_fixed;
extern u16 Player_place_y;

/* Action: lowers the lift, moving the player's place down with it, until it reaches the
   height at 0x2C. One with a high nibble in byte 5 goes 0x460 below that instead. */
void Small_obj27_lift_act_sink(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 *limit = (s32 *)(actor + 0x2C);
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
        *(u16 *)(player + 0x43A) += *(s8 *)(actor + 0xE);
        *(s32 *)(player + 0x42C) = *(u16 *)(player + 0x43A) << 16;
        if (*(s16 *)(actor + 0x3A) >= *limit) {
            Pl_control_return((M2C_UNK *)player);
            player[0xBD] &= 0xBF;
            *(u16 *)(actor + 0x3A) = *limit;
            actor[9] = 0;
            actor[0xA] = 0;
            Sound_call2(0x177, actor + 0x38);
        }
    } else if ((actor[5] & 0xF0) == 0) {
        *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
        Player_place_y += *(s8 *)(actor + 0xE);
        Player_place_y_fixed = Player_place_y << 16;
        if (*(s16 *)(actor + 0x3A) >= *(s32 *)(actor + 0x2C)) {
            Pl_control_return((M2C_UNK *)player);
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            actor[5] = (actor[5] & 0xF0) | 1;
            Sound_call2(0x177, actor + 0x38);
            if (actor[0xB] == 0) {
                D_800C1CA6 = 0;
            } else {
                D_800C1CA8 = 0;
            }
        }
    } else {
        if (Player_heading == 0x7FF) {
            *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
            Player_place_y += *(s8 *)(actor + 0xE);
            Player_place_y_fixed = Player_place_y << 16;
        }
        if (__builtin_abs(*(s16 *)(actor + 0x3A) - *(s32 *)(actor + 0x2C)) >= 0x460) {
            Pl_control_return((M2C_UNK *)player);
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            D_800C1CAA = *(u16 *)(actor + 0x3A);
            actor[5] = (actor[5] & 0xF0) | 1;
            Sound_call2(0x177, actor + 0x38);
        }
    }
}

extern s8 D_800C1B8B;
extern u8 Area_change_work;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;

/* Action: asks for the change of area the lift leads to, chosen by stage and by the byte
   at 0x800C1B8B. */
void Small_obj27_lift_act_area_change(u8 *actor) {
    u8 *change;

    change = &Area_change_work;
    Area_change_state = 1;
    Sound_call2(0x179, actor + 0x38);
    if (*(s8 *)&Game_stage_no == 0xE) {
        Area_change_stage_no = 0xC;
        Area_change_pos = 0xBEC;
        Area_change_pos_y = -1;
        Area_change_area_no = 0;
        Area_change_pos_z = 0x13FD;
        Area_change_heading = 0;
    } else if (*(s8 *)&Game_stage_no == 0x14) {
        Area_change_stage_no = 0xB;
        Area_change_area_no = 2;
        Area_change_pos = -0x200;
        Area_change_pos_y = -0x101;
        Area_change_pos_z = -0x271;
        Area_change_heading = 0;
    } else if (D_800C1B8B != 0) {
        Area_change_stage_no = 0x13;
        Area_change_area_no = 0xC;
        Area_change_pos_y = -1;
        Area_change_pos_z = -0x1C0;
        Area_change_pos = 0;
        Area_change_heading = 0x800;
    } else {
        Area_change_stage_no = 0xA;
        Area_change_pos = -0x1A00;
        Area_change_pos_y = -0x601;
        Area_change_area_no = 0;
        Area_change_pos_z = 0x17E0;
        Area_change_heading = 0;
    }
    change[0x19] = 0xFF;
    change[0x15] = 0;
    change[0x18] = 2;
    actor[9]++;
}

M2C_UNK Pl_control_return(struct PL_WORK2 *);
extern s16 Screen_fade_state;
extern s8 Area_change_state;

/* Action: waits until the request to change area has reached state 2 and the screen fade is over, then
   sets state 3, which loads the area, and gives the player back. */
void Small_obj27_lift_act_area_wait(void) {
    if ((Area_change_state == 2) && (Screen_fade_state == 0)) {
        Area_change_state += 1;
        Pl_control_return(&Player_work);
    }
}

/* Action 5: once no message is open, starts action 2 with a speed of 4 (the descent), plays
 * sound 0x176 and opens message 0x1B. */
void Small_obj27_lift_act_message_wait(void *obj) {
    u8 *actor = obj;
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        actor[0xE] = 4;
        actor[9] = 2;
        Sound_call2(0x176, actor + 0x38);
        MojiTaskExec2(0, 0x1B);
    }
}

/* Entry: runs the mode routine. */
void func_801068E4(u8 *obj) {
    D_80117764[obj[0x8]](obj);
}

extern void func_801069B8(u8 *);

/* First frame of a floor that gives way (variants 1 and 2 of small object 0x27): sets up the
   matrix and model and runs the action at once. */
void Small_obj27_floor_init(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(s16 *)(actor + 0x30) = 0;
    *(s16 *)(actor + 0x32) = 0;
    *(s16 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    RotMatrixYXZ(actor + 0x30, actor + 0x18);
    Obj_model_set(actor, (s32)(actor + 3));
    actor[8] = 1;
    actor[9] = 0;
    *(s32 *)(actor + 0x40) = 0x2C808080;
    func_801069B8(actor);
}

/* Runs the routine for the action byte. */
void func_801069B8(u8 *obj) {
    D_80117770[obj[0x9]](obj);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_801069F4(void) {
    Small_obj_free();
}

extern s8 D_800B5226;
extern void *D_800B5270;

/* Action: waits until the player stands on it, then changes to variant 2 and starts a delay
   of 30 frames. Stays queued for the test against solid objects. */
void Small_obj27_floor_act_wait(u8 *actor) {
    if (D_800B5226 && D_800B5270 == actor) {
        actor[9] = 1;
        actor[3] = 2;
        Sound_call2(0x113, actor + 0x38);
        Obj_model_set(actor, (s32)(actor + 3));
        actor[0xD] = 0x1E;
    }
    Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
}

#include "stage_gate_pos.h"

extern void Obj_riders_release(u8 *);

/* Action: after the delay, bursts into rings of pieces over a grid of points, sets flag 0x60C
   if byte 5 is set, and goes to mode 2 (free). */
void Small_obj27_floor_act_collapse(u8 *actor) {
    GatePos pos;

    if (*(s8 *)(actor + 0xD) != 0) {
        actor[0xD] = *(s8 *)(actor + 0xD) - 1;
        Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
        return;
    }
    pos = *(GatePos *)(actor + 0x38);
    pos.y -= 0x301;
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    Obj_riders_release(actor);
    if (actor[5] != 0) {
        Sce_flag_on(0x60C);
    }
    actor[8] = 2;
    Sound_call2(0x114, actor + 0x38);
}

/* Entry: runs the mode routine. */
void func_80106DD4(u8 *obj) {
    D_80117764[obj[0x8]](obj);
}

/* Does nothing. */
void func_80106E10(EVE_WORK *work) {
}

/* Runs the state routine, then rebuilds the pose matrix at 0x18 from the rotation at 0x30 with unit scale 0x1000. */
extern s32 (*Small_obj27_swing_mode_tbl[])();
void RotMatrixYXZ(void *, void *);

/* Variant routine of the small object that turns when the player comes near: runs the mode,
   then builds the matrix at 0x18 from the angles at 0x30 with scale 0x1000. */
void Small_obj27_swing_main(void *actor) {
    s32 scale[3];

    Small_obj27_swing_mode_tbl[*((u8 *)actor + 8)](actor);
    RotMatrixYXZ((u8 *)actor + 0x30, (u8 *)actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)actor + 0x18), scale);
}

/* First frame: sets the model and changes the model of one of two map blocks (by byte 0xC). */
void Small_obj27_swing_init(u8 *actor) {
    s16 pos[4];
    s32 value;

    *(s16 *)(actor + 0x30) = 0;
    *(s16 *)(actor + 0x32) = 0;
    *(s16 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    value = 0x2C808080;
    *(s32 *)(actor + 0x40) = value;
    value = *(s8 *)(actor + 0xC);
    actor[8] = 1;
    actor[0xD] = 0x28;
    actor[9] = 0;
    actor[0xE] = 0x78;
    if (value == 0) {
        pos[0] = -0x900;
        pos[1] = -0x12B;
        pos[2] = -0x2300;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x61302);
    } else {
        pos[0] = -0x1700;
        pos[1] = -0x2AB;
        pos[2] = -0x2300;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x61402);
    }
}

/* Runs the routine for the action byte. */
void func_80106F6C(u8 *obj) {
    D_80117784[obj[0x9]](obj);
}

extern s32 Vec_distance(void *, void *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern void Map_block_model_set();
extern s32 Map_area_cell_get();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn, changes the map block's model and plays a sound. */
void Small_obj27_swing_act_wait(u8 *actor) {
    s32 centre[4];
    s16 pos[4];
    u8 *player = (u8 *)&Player_work;

    if (Vec_distance(player + 0x14, actor + 0x38) < 0x384) {
        centre[0] = *(s16 *)(actor + 0x38) << 16;
        centre[1] = *(s16 *)(actor + 0x3A) << 16;
        centre[2] = *(s16 *)(actor + 0x3C) << 16;
        if (Vec_facing_check_fixed(centre, *(s16 *)(actor + 0x32) + 0x400, 0x100, player + 0x1C, Player_heading, 0x800) != 0) {
            actor[9] = 1;
            if (*(s8 *)(actor + 0xC) == 0) {
                pos[0] = -0x900;
                pos[1] = -0x12B;
                pos[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, pos), 0x60302);
            } else {
                pos[0] = -0x1700;
                pos[1] = -0x2AB;
                pos[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, pos), 0x60402);
            }
            Sound_call2(0x175, actor + 0x38);
        }
    }
}

#include "types.h"
/* Action: turns the angle about Z down by 0x50 a frame until it reaches 0xC00 (a quarter
   turn), then goes to action 2. */
void Small_obj27_swing_act_turn(u8 *actor) {
    s32 angle = (*(u16 *)(actor + 0x34) - 0x50) & 0xFFF;

    *(u16 *)(actor + 0x34) = angle;
    if (angle < 0xC01) {
        *(u16 *)(actor + 0x34) = 0xC00;
        actor[9] = 2;
    }
}

/* Does nothing. */
void func_8010710C(EVE_WORK *work) {
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_80107114(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_80107134(EVE_WORK *work) {
}

extern void (*Small_obj27_switch_mode_tbl[])(u8 *);

/* Variant routine of the timed switch: runs the mode, then builds the matrix with its height
   scaled by the word at 0x2C. */
void Small_obj27_switch_main(u8 *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj27_switch_mode_tbl[actor[8]](actor);
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = *(s32 *)(actor + 0x2C);
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor + 0x18), scale);
}

/* First frame of the timed switch: sets the model and full height and goes to mode 1. */
void Small_obj27_switch_init(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    actor[8] = 1;
    actor[9] = 0;
    actor[10] = 0;
    *(u32 *)(actor + 0x40) = 0x2C808080;
    *(s32 *)(actor + 0x2C) = 0x1000;
}

#include "stage_piece_pos.h"

extern void (*Small_obj27_switch_act_tbl[])(u8 *);

/* One frame of the timed switch: adds a hit sphere in front of it; a hit word starts (or
   restarts) action 1. Then runs the action. */
void Small_obj27_switch_play(u8 *actor) {
    PiecePos pos;
    s32 *hit = (s32 *)(actor + 0x48);

    if (*hit != 0) {
        actor[9] = 1;
    }
    pos = *(PiecePos *)(actor + 0x38);
    pos.y -= 0x28;
    pos.z -= 0x80;
    Hit_sphere_add(&pos, 0x3C, 0, 0xC000, actor[1], hit, 0x4000000, 0, 0x80);
    Small_obj27_switch_act_tbl[actor[9]](actor);
    *(s32 *)(actor + 0x48) = 0;
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_80107318(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_80107338(EVE_WORK *work) {
}

/* Action: turns on the story flag byte 5 picks (0x605, 0x606, 0x604), with a sound if it was
   off, flattens the switch and starts a wait of 0x80 frames. */
void Small_obj27_switch_act_on(u8 *actor) {
    s32 *scale_y = (s32 *)(actor + 0x2C);

    if (actor[5] == 0) {
        if (Sce_flag_test(0x605) == 0) {
            Sound_call2(0x11E, actor + 0x38);
        }
        Sce_flag_on(0x605);
    } else if (actor[5] == 1) {
        if (Sce_flag_test(0x606) == 0) {
            Sound_call2(0x11E, actor + 0x38);
        }
        Sce_flag_on(0x606);
    } else if (actor[5] == 2) {
        if (Sce_flag_test(0x604) == 0) {
            Sound_call2(0x11E, actor + 0x38);
        }
        Sce_flag_on(0x604);
    }
    *scale_y = 0x10;
    actor[9] = 2;
    actor[0xB] = 0x80;
}

/* Action: after the wait, restores the height and turns the flag off again. */
void Small_obj27_switch_act_off_wait(u8 *actor) {
    if (actor[0xB] != 0) {
        actor[0xB]--;
        return;
    }
    *(s32 *)(actor + 0x2C) = 0x1000;
    actor[9] = 0;
    if (actor[5] == 0) {
        Sce_flag_off(0x605);
    } else if (actor[5] == 1) {
        Sce_flag_off(0x606);
    } else if (actor[5] == 2) {
        Sce_flag_off(0x604);
    }
}

extern void (*Small_obj27_barrier_mode_tbl[])(u8 *);

/* Variant routine of the barrier: runs the mode, then builds the matrix turned a quarter
   turn, with its height scaled by the word at 0x2C. */
void Small_obj27_barrier_main(u8 *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj27_barrier_mode_tbl[actor[8]](actor);
    rot[0] = 0;
    rot[1] = 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = *(s32 *)(actor + 0x2C);
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor + 0x18), scale);
}

extern u8 *Small_obj_alloc();
extern void Small_obj27_barrier_play(u8 *);

/* First frame of the barrier: sets it up at full height, puts a small object of kind 0x16 at a
   fixed place for this stage and runs the play routine. */
void Small_obj27_barrier_init(u8 *actor) {
    u8 *child;
    s32 *scale_y;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    scale_y = (s32 *)(actor + 0x2C);
    if (*(s8 *)&Game_stage_no == 0xE) {
        Obj_model_set(actor, (s32)(actor + 3));
    } else {
        Obj_model_set(actor, (s32)(actor + 0xC));
    }
    *(s32 *)(actor + 0x40) = 0x2E808080;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    *scale_y = 0x1000;
    child = Small_obj_alloc();
    if (child != 0) {
        child[0] = 1;
        child[2] = 0x16;
        child[3] = 0;
        child[0xC] = 0;
        child[0xD] = 0;
        child[0xE] = 0;
        child[0xF] = 0;
        child[8] = 0;
        child[9] = 0;
        child[0xA] = 0;
        if (*(s8 *)&Game_stage_no == 0xE) {
            *(s16 *)(child + 0x38) = 0x4FE;
            *(s16 *)(child + 0x3A) = -0x256;
            *(s16 *)(child + 0x3C) = 0xB00;
        } else {
            *(s16 *)(child + 0x38) = -0x100;
            *(s16 *)(child + 0x3A) = -0xDC;
            *(s16 *)(child + 0x3C) = 0x300;
        }
        *(u8 **)(actor + 0x48) = child;
    }
    Small_obj27_barrier_play(actor);
}

extern s32 Moji_word __asm__("Moji_flag");
extern void MojiTaskKill();
extern s32 MojiTaskExec2(s32, s32);

/* One frame of the barrier. When its first story flag is set it shows a message and holds the
   player. If the second flag is on and the first answer is picked, it sinks, is freed with its
   kind 0x16 object, sets the area's done flag and fades; otherwise it clears the first flag. */
void Small_obj27_barrier_play(u8 *actor) {
    PiecePos pos;
    u8 *player;
    s32 *scale_y;
    u16 *stage;
    s32 flag;

    pos = *(PiecePos *)(actor + 0x38);
    pos.y -= 0x96;
    Hit_sphere_add(&pos, 0x96, 0, 0x8000, actor[1], (s32 *)(actor + 0x30), 0x4000001, 0, 0x80);
    player = (u8 *)&Player_work;
    scale_y = (s32 *)(actor + 0x2C);
    if (actor[0xA] == 0) {
        if (*(s8 *)&Game_stage_no == 0xE) {
            flag = 0x608;
        } else {
            flag = 0x605;
        }
        if (Sce_flag_test(flag) != 0) {
            MojiTaskKill();
            MojiTaskExec2(0, 9);
            actor[0xA] = 1;
            Player_status_flag |= 0x40;
        }
    }
    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE) {
        flag = 0x60B;
    } else {
        flag = 0x608;
    }
    if (actor[0xA] == 1 && Moji_word >= 0) {
        if (Sce_flag_test(flag) != 0) {
            if (*(u8 *)&Moji_word == 0) {
                if (actor[0xB] == 0) {
                    Sound_call2(0x17A, actor + 0x38);
                    actor[0xB]++;
                }
                if (*scale_y != 0) {
                    *scale_y -= 0x40;
                } else {
                    actor[8] = 2;
                    player[0xBD] &= 0xBF;
                    if (*(s8 *)stage == 0xE) {
                        Sce_flag_on(0x1E);
                    } else {
                        Sce_flag_on(0x27);
                    }
                    (*(u8 **)(actor + 0x48))[8] = 2;
                    Screen_fade_start(8);
                }
            } else {
                player[0xBD] &= 0xBF;
                actor[0xA] = 0;
                if (*(s8 *)stage == 0xE) {
                    Sce_flag_off(0x608);
                } else if (*(s8 *)stage == 0x14) {
                    Sce_flag_off(0x605);
                }
            }
        } else {
            player[0xBD] &= 0xBF;
            actor[0xA] = 0;
                if (*(s8 *)stage == 0xE) {
                    Sce_flag_off(0x608);
                } else if (*(s8 *)stage == 0x14) {
                    Sce_flag_off(0x605);
                }
        }
    }
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_801078B4(void) {
    Small_obj_free();
}

typedef struct {
    u16 x, z, width, depth;
    u8 pad8;
    s8 routine;
} Zone_801078D4;

/* Mode 0: watches the area's list of zones. When the player is inside one, keeps its number
 * and goes to mode 1 with the zone's action. An area with no list frees the object. */
void Small_obj2B_zone_watch(u8 *actor) {
    extern Zone_801078D4 *Small_obj2B_zone_tbl[];
    Zone_801078D4 *zone = Small_obj2B_zone_tbl[Game_area_no];
    u8 *player = (u8 *)&Player_work;
    s32 i;
    s16 dx, dz;

    switch (actor[9]) {
    case 0:
        if (zone == NULL) {
            Small_obj_free(actor);
            break;
        }
        actor[9]++;
    case 1:
        for (i = 0; zone->routine != -1; zone++, i++) {
            dx = *(u16 *)(player + 0x14) - zone->x;
            dz = *(u16 *)(player + 0x18) - zone->z;
            if ((u32)dx < zone->width && (u32)dz < zone->depth) {
                actor[0xC] = i;
                actor[8]++;
                actor[9] = zone->routine;
                return;
            }
        }
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);

/* Zone action 0: opens message 7 once (flag 0x644) while flag 0x4C is clear, then watches
 * the zones again. */
void Small_obj2B_act_message_once(void *actor) {
    if ((Sce_flag_test(0x4C) == 0) && (Sce_flag_test(0x644) == 0)) {
        Sce_flag_on(0x644);
        MojiTaskExec2(4, 7);
    }
    M2C_FIELD(actor, s8 *, 8) = 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern s16 Player_pos_y;
extern s8 D_800B5224;

/* Zone action 1: entered in the air, waits for the landing; if the player lands at height
 * -0x22 or lower, opens message 9 once (flag 0x645). Not done once flag 0x4C is set. */
void Small_obj2B_act_fall_message(void *actor) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xA);
    switch (step) {                              /* irregular */
    case 0:
        if ((Sce_flag_test(0x4C) != 0) || (Sce_flag_test(0x645) != 0) || (D_800B5224 == 0)) {
            M2C_FIELD(actor, s8 *, 8) = 0;
            M2C_FIELD(actor, s8 *, 9) = 0;
            return;
        }
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    case 1:
        if (D_800B5224 == 0) {
            if (Player_pos_y >= -0x22) {
                Sce_flag_on(0x645);
                MojiTaskExec2(4, 9);
            }
            M2C_FIELD(actor, s8 *, 8) = 0;
            M2C_FIELD(actor, s8 *, 9) = 0;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
        return;
    }
}

extern u8 Scene_work;

/* Zone action 2: once no scene runs and the player can be stopped, opens message 0xB once
 * (flag 0x647) and lets the player go when it closes. Not done once flag 0x4C is set. */
void Small_obj2B_act_stop_message(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        if (Sce_flag_test(0x4C) != 0 || Sce_flag_test(0x647) != 0) {
            actor[8] = 0;
            actor[9] = 0;
            break;
        }
        actor[0xA]++;
    case 1:
        if (Scene_work != 0) {
            break;
        }
        actor[0xA]++;
    case 2:
        if (Pl_control_take_try((u8 *)&Player_work) != 0) {
            Sce_flag_on(0x647);
            MojiTaskExec2(0, 0xB);
            actor[0xA]++;
        }
        break;
    case 3:
        if ((*(s32 *)&Moji_flag & 0x8000000) == 0) {
            Pl_control_return(&Player_work);
            actor[8] = 0;
            actor[9] = 0;
        }
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern s32 Big_actor_live_bits;

/* Zone action 3: waits for a big actor to be there and then for none to be left, and opens
 * message 0x10 once (flag 0x64A). Not done once flag 0x53 is set. */
void Small_obj2B_act_clear_message(void *actor) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xA);
    switch (step) {                              /* irregular */
    case 0:
        if ((Sce_flag_test(0x53) != 0) || (Sce_flag_test(0x64A) != 0)) {
            M2C_FIELD(actor, s8 *, 8) = 0;
            M2C_FIELD(actor, s8 *, 9) = 0;
            return;
        }
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    case 1:
        if (Big_actor_live_bits != 0) {
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            return;
        }
        return;
    case 2:
        if (Big_actor_live_bits == 0) {
            Sce_flag_on(0x64A);
            MojiTaskExec2(0, 0x10);
            M2C_FIELD(actor, s8 *, 8) = 0;
            M2C_FIELD(actor, s8 *, 9) = 0;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
        break;
    }
}

#include "stage_step_record_80107d40.h"
/* Mode 1: runs the zone action, passing the zone's record. */
void Small_obj2B_zone_run(u8 *actor) {
    extern Record_80107D40 *Small_obj2B_zone_tbl[];
    extern void (*Small_obj2B_act_tbl[])();

    Small_obj2B_act_tbl[actor[9]](actor, &Small_obj2B_zone_tbl[Game_area_no][*(s8 *)(actor + 0xC)]);
}

/* Entry: runs the mode routine. */
void Small_obj2B_main(u8 *obj) {
    Small_obj2B_mode_tbl[obj[0x8]](obj);
}

void Small_obj2C_list_spawn_by_flags();
void Small_obj2C_list_spawn();

typedef struct {
    u8 pad0[8];
    u8 count, opened;
    u8 padA[0x22];
    s32 flags[3];
} Actor_8010C6B4;

typedef struct {
    s8 number;
} Area_8010C6B4;

/* Small object 0x2C: each stage has three story flags and this counts the ones set, setting one, two or three
   flags of a second group to match. Then stage 0xE spawns the area's list and frees itself, stage 0x14 spawns
   it once and stays, and other stages spawn none; in stage 0x13 the first flag also shows a message once. When
   the stage's closing flag is set it only frees itself. */
void Small_obj2C_main(void *arg) {
    Actor_8010C6B4 *actor = arg;
    void *entry = NULL;
    u8 found = 0;
    s32 *flags = actor->flags;
    s32 done, first, second, third;
    extern void *D_80117944[];
    extern void *D_80117950[];

    if (*(s8 *)&Game_stage_no == 0xE) {
        done = 0x1E;
        first = 0x609;
        second = 0x60A;
        third = 0x60B;
        actor->flags[0] = 0x52E;
        actor->flags[1] = 0x52F;
        actor->flags[2] = 0x530;
    } else if (*(s8 *)&Game_stage_no == 0x14) {
        done = 0x27;
        first = 0x606;
        second = 0x607;
        third = 0x608;
        actor->flags[0] = 0x531;
        actor->flags[1] = 0x532;
        actor->flags[2] = 0x533;
    } else {
        done = 0x44;
        first = 0x63E;
        second = 0x63F;
        third = 0x640;
        actor->flags[0] = 0x534;
        actor->flags[1] = 0x535;
        actor->flags[2] = 0x536;
    }
    if (!((s32 (*)(s32))Sce_flag_test)(done)) {
        if (((s32 (*)(s32))Sce_flag_test)(flags[0])) {
            found++;
        }
        if (((s32 (*)(s32))Sce_flag_test)(flags[1])) {
            found++;
        }
        if (((s32 (*)(s32))Sce_flag_test)(flags[2])) {
            found++;
        }
        if (found == 1) {
            ((void (*)(s32))Sce_flag_on)(first);
            if (*(s8 *)&Game_stage_no == 0x13 && !((s32 (*)(s32))Sce_flag_test)(0x4B) && !(*(s32 *)&Moji_flag & 0x800000)) {
                ((void (*)(s32))Sce_flag_on)(0x4B);
                ((s32 (*)(s32, s32))MojiTaskExec2)(4, 0xE);
                actor->count++;
            }
        } else if (found == 2) {
            ((void (*)(s32))Sce_flag_on)(first);
            ((void (*)(s32))Sce_flag_on)(second);
        } else if (found == 3) {
            ((void (*)(s32))Sce_flag_on)(first);
            ((void (*)(s32))Sce_flag_on)(second);
            ((void (*)(s32))Sce_flag_on)(third);
        }
        if (*(s8 *)&Game_stage_no == 0xE) {
            entry = D_80117944[*(s8 *)&Game_area_no];
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            entry = D_80117950[*(s8 *)&Game_area_no];
        }
        if (*(s8 *)&Game_stage_no == 0xE) {
            ((void (*)(void *, void *))Small_obj2C_list_spawn_by_flags)(actor, entry);
            ((void (*)(void *))Small_obj_free)(actor);
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            if (actor->opened == 0) {
                ((void (*)(void *, void *))Small_obj2C_list_spawn)(actor, entry);
                actor->opened = 1;
            }
        }
    } else {
        ((void (*)(void *))Small_obj_free)(actor);
    }
}

#include "stage_room_spawn.h"

extern u8 *Shot_alloc();

/* Spawns a list of actors, shots and small objects, ended by a first byte of -1. Story flags of the owner leave
   out actor kind 0x35 and some of shot kind 0x2A. A skipped actor also makes every actor right after it be
   skipped, until an entry of another class. */
void Small_obj2C_list_spawn_by_flags(u8 *actor, RoomSpawn *entry) {
    s32 *flags = (s32 *)(actor + 0x2C);
    s8 skip = 0;
    u8 *work;
    u8 *part;

    do {
        if (entry->kind == 0x20) {
            if (entry->type == 0x35 && Sce_flag_test(flags[2]) != 0) {
                skip = 1;
            }
            if (skip == 0) {
                if (Sce_flag_test(0x60C) != 0) {
                    Sce_flag_off(0x60C);
                }
                work = Actor_alloc();
                if (work != 0) {
                    work[0] = entry->flags;
                    work[2] = entry->type;
                    work[3] = entry->variant;
                    work[4] = entry->param4;
                    work[5] = entry->param5;
                    *(u16 *)(work + 0x56) = entry->angle << 4;
                    work[0xC] = entry->value8;
                    work[0xD] = entry->value9;
                    work[0xE] = entry->valueA;
                    work[0xF] = entry->valueB;
                    ((RoomActor *)work)->x = entry->x;
                    ((RoomActor *)work)->y = entry->y;
                    ((RoomActor *)work)->z = entry->z;
                    ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                    ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                    ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
                }
            }
        } else {
            skip = 0;
            if (entry->kind == 0x60) {
                if (entry->type == 0x2A) {
                    if (entry->value8 == 2) {
                        skip = Sce_flag_test(flags[0]) != 0;
                    } else if (entry->value8 == 1 && Sce_flag_test(flags[1]) != 0) {
                        skip = 1;
                    }
                }
                if (skip == 0) {
                    work = Shot_alloc();
                    if (work != 0) {
                        work[0] = entry->flags;
                        work[2] = entry->type;
                        work[3] = entry->variant;
                        work[4] = entry->param4;
                        work[5] = entry->param5;
                        *(u16 *)(work + 0x56) = entry->angle << 4;
                        work[0xC] = entry->value8;
                        work[0xD] = entry->value9;
                        work[0xE] = entry->valueA;
                        work[0xF] = entry->valueB;
                        ((RoomActor *)work)->x = entry->x;
                        ((RoomActor *)work)->y = entry->y;
                        ((RoomActor *)work)->z = entry->z;
                        ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                        ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                        ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
                    }
                }
            } else if (entry->kind == 0xE0) {
                part = Small_obj_alloc();
                if (part != 0) {
                    part[0] = entry->flags;
                    part[2] = entry->type;
                    part[3] = entry->variant;
                    part[4] = entry->param4;
                    part[5] = entry->param5;
                    part[0xC] = entry->value8;
                    part[0xD] = entry->value9;
                    part[0xE] = entry->valueA;
                    part[0xF] = entry->valueB;
                    *(u16 *)(part + 0x38) = entry->x;
                    *(u16 *)(part + 0x3A) = entry->y;
                    *(u16 *)(part + 0x3C) = entry->z;
                }
            }
        }
        entry++;
    } while (entry->flags != -1);
}

/* Spawns a list of actors and small objects, ended by a first byte of -1. Shot entries are passed over and no
   story flag is tested. */
void Small_obj2C_list_spawn(u8 *actor, RoomSpawn *entry) {
    u8 *work;
    u8 *part;

    while (entry->flags != -1) {
        if (entry->kind == 0x20) {
            work = Actor_alloc();
            if (work != 0) {
                work[0] = entry->flags;
                work[2] = entry->type;
                work[3] = entry->variant;
                work[4] = entry->param4;
                work[5] = entry->param5;
                *(u16 *)(work + 0x56) = entry->angle << 4;
                work[0xC] = entry->value8;
                work[0xD] = entry->value9;
                work[0xE] = entry->valueA;
                work[0xF] = entry->valueB;
                ((RoomActor *)work)->x = entry->x;
                ((RoomActor *)work)->y = entry->y;
                ((RoomActor *)work)->z = entry->z;
                ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
            }
        } else if (entry->kind == 0xE0) {
            part = Small_obj_alloc();
            if (part != 0) {
                part[0] = entry->flags;
                part[2] = entry->type;
                part[3] = entry->variant;
                part[4] = entry->param4;
                part[5] = entry->param5;
                part[0xC] = entry->value8;
                part[0xD] = entry->value9;
                part[0xE] = entry->valueA;
                part[0xF] = entry->valueB;
                *(u16 *)(part + 0x38) = entry->x;
                *(u16 *)(part + 0x3A) = entry->y;
                *(u16 *)(part + 0x3C) = entry->z;
            }
        }
        entry++;
    }
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_80108530;
typedef struct { s32 x, y, z, pad; } Vec_80108530;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80108530;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80108530 pos;
    s32 color;
    s32 slot;
} Door_80108530;

/* Entry of one half of a two-part door. Variant 0xFF is not a half: it creates the halves for all
   the doors of the area and frees itself. A half runs the routine for its mode. Then, unless story flag 0x7B0 is set,
   it is drawn dim and see-through while the player is behind it as the camera sees it: farther away than
   the line from the door to a point 0x200 units to one side, and between the two on screen. */
void Small_obj2F_main(void *work) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 offsets[2][4]; void (*routines[6])(); } Small_obj2F_offset_tbl;
    s32 Sce_flag_test();
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    void Small_obj2F_doors_spawn();
    Door_80108530 *door = work;
    SVec_80108530 playerScreen;
    SVec_80108530 besideScreen;
    SVec_80108530 doorScreen;
    SVec_80108530 beside;
    Vec_80108530 offset;
    Vec_80108530 playerView;
    Vec_80108530 besideView;
    Vec_80108530 doorView;
    Matrix_80108530 turn;

    if (door->side == 0xFF) {
        ((void (*)(void))Small_obj2F_doors_spawn)();
        ((void (*)(void *))Small_obj_free)(door);
        return;
    }
    Small_obj2F_offset_tbl.routines[door->routine](door);
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = -0x200;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)((door->facing << 10) + 0x800, &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += door->pos.x;
        beside.y = offset.y += door->pos.y;
        beside.z = offset.z += door->pos.z;
        gte_SetRotMatrix((Matrix_80108530 *)0x1F800008);
        gte_SetTransMatrix((Matrix_80108530 *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&door->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            door->color = 0x2404040;
            return;
        }
    }
    door->color = 0x808080;
}

/* Mode 0: sets the value 2 in the flag byte, which makes the main program draw the object (the mode that
   ends the opening clears it), and goes on to mode 1. */
void Small_obj2F_init(u8 *obj) {
    u8 state = obj[8] + 1;

    obj[0] |= 2;
    obj[8] = state;
}

/* Mode 1, door shut: when story flag 0x7B1 asks for a door to open and the player is on this door's map
   block (number at 0x44), starts mode 2 with a 16-frame count in byte 0xB, sets flag 0x7B2 ("door moving")
   and plays sound 0x105. The unused array is there for the match. */
void Small_obj2F_play(u8 *door) {
    s32 unused[14];

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(door + 0x44) == Map_cell_get((M2C_UNK *)&Player_pos)) {
        door[8] = 2;
        door[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, door + 0x38);
    }
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Opening: narrows the door over 0x10 frames, then hides it, gives the map block the other
   model, plays sound 0x185 and clears flag 0x7B2. */
void Small_obj2F_open(u8 *obj) {
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    *(s16 *)(obj + 0x18) = obj[0xB] << 8;
    RotMatrixY(*(s8 *)(obj + 0xC) << 10, obj + 0x18);
    if (--obj[0xB] == 0) {
        obj[8]++;
        obj[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[*(s32 *)(obj + 0x44)].value = *(s32 *)(obj + 0x30);
    }
}

s32 Map_cell_get(u16 *);

/* Mode 3, door open: starts closing when story flag 0x7B0 is set and 0x7B1 is clear, or, with 0x7B0 clear, when
   the player has left this door's map block (then also clears 0x7B1). Shows the half again at zero width with a
   16-frame count, sets flag 0x7B2 ("door moving"), plays sound 0x106 and goes to mode 4. */
void Small_obj2F_mode3(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != Map_cell_get(&Player_pos)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

/* Door closing, one frame: byte 0xB counts down from 16 and the width grows from 1/16 to full, turned by
   the quarter turns at 0xC. On the last frame goes to the next mode, plays sound 0x186 and clears story
   flag 0x7B2, the "door moving" flag. */
void Small_obj2F_close(u8 *door) {
    if (--door[0xB] == 0) {
        door[8]++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
    *(s32 *)(door + 0x18) = 0x1000;
    *(s32 *)(door + 0x20) = 0x1000;
    *(s32 *)(door + 0x28) = 0x1000;
    *(s32 *)(door + 0x1C) = 0;
    *(s32 *)(door + 0x24) = 0;
    *(s16 *)(door + 0x18) = (0x10 - door[0xB]) << 8;
    RotMatrixY(*(s8 *)(door + 0xC) << 10, door + 0x18);
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj2F_block_restore(u8 *obj) {
    Map_block_models[*(s32 *)(obj + 0x44)].value = *(s32 *)(obj + 0x2C);
    obj[8] = 0;
}

s32 RotMatrixY();
u8 *Model_find(s32);
extern u8 Game_door_count;
extern s16 D_8015C002[][6];
extern s16 D_8015C004[][6];

typedef struct { s16 x, y, z, pad; } Vec16_80108B70;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_80108B70;

typedef struct { u8 area, room; Prop_80108B70 *props; } PropList_80108B70;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_80108B70;

typedef struct {
    u8 kind, x1, routine, stage;
    u8 pad4[8];
    s8 side;
    u8 group;
    u8 padE[0xA];
    s32 matrix[5];
    s32 *model;
    s32 image;
    u8 pad34[4];
    s16 x, y, z, pad3E;
    u8 pad40[4];
    s32 cell;
} Object_80108B70;

typedef struct { u8 value; } Count_80108B70;

typedef struct { s16 x, z; } Offset_80108B70;

#define SCRATCH_80108B70 ((AreaScratch_80108B70 *)0x1F800040)

/* Finds the door list of the loaded stage and area, then looks at every map block of the area: where the
   block's model is on the list, creates two small objects there, the halves of a door, and gives the pair
   the next number from a running count.
   A list entry gives each half a variant (high 4 bits) and a quarter turn (low 4 bits).
   Each half keeps the block's own model and a second one for the mode routines to swap in. */
void Small_obj2F_doors_spawn(void) {
    extern PropList_80108B70 Small_obj2F_door_tbl[];
    extern Offset_80108B70 Small_obj2F_offset_tbl[];
    Vec16_80108B70 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, pairNo, model;
    Prop_80108B70 *props = (Prop_80108B70 *)1;
    s32 found = 0;
    Object_80108B70 *half;

    for (i = 0; Small_obj2F_door_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj2F_door_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj2F_door_tbl[i].room) {
            props = Small_obj2F_door_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        pairNo = *(u8 *)&Game_door_count;
        left = SCRATCH_80108B70->u0;
        right = SCRATCH_80108B70->u1;
        top = SCRATCH_80108B70->v0;
        bottom = SCRATCH_80108B70->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_80108B70->cells + (x - left))[(y - top) * SCRATCH_80108B70->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                half = ((Object_80108B70 *(*)(void))Small_obj_alloc)();
                                if (half != NULL) {
                                    half->kind = 5;
                                    half->routine = 0x2F;
                                    half->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(half, &half->stage);
                                    half->side = props[n].parts[i] & 0xF;
                                    half->group = pairNo;
                                    pos = *(Vec16_80108B70 *)(0x8015C000 + cell * 12);
                                    half->x = (((Vec16_80108B70 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[half->side].x;
                                    half->z = Small_obj2F_offset_tbl[half->side].z + (D_8015C004[cell][0] + props[n].z);
                                    half->y = D_8015C002[cell][0] + props[n].y;
                                    half->matrix[0] = 0x1000;
                                    half->matrix[1] = 0;
                                    half->matrix[2] = 0x1000;
                                    half->matrix[3] = 0;
                                    half->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(half->side << 10, half->matrix);
                                    half->cell = cell;
                                    half->model = ((s32 *)Map_block_models[cell].value);
                                    half->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            pairNo++;
                            ((Count_80108B70 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_80108B70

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
s32 func_8010B87C(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010B87C((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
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
void Npc_act_stand(u8 *work) {
    Npc_stand_step_tbl[work[0xa]](work);
}

extern u8 Npc_stand_wait_tbl[][16];

s32 Npc_idle_anim_get(u8 kind);
s32 rand(void);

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
    } else if (func_8010B87C((void *) actor, 0x40, 0x64) & 0xFF) {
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

s16 Angle_turn_step(s16 target, s16 current, s16 step);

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
        if (func_8010B87C(actor, 0x40, 0x64) & 0xFF) {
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
    } else if ((u8)func_8010B87C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
        if ((u8)func_8010B87C((void *)actor, 0x40, 0x64)) {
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
        if (func_8010B87C(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            M2C_FIELD(actor, s8 *, 0xA) = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}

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

    if ((u8)func_8010B87C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

    if (func_8010B87C(actor, 0x40, 0x64) & 0xFF) {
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
    if ((u8)func_8010B87C((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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

/* Tells whether the player is within `range` in x and in z of the point `ahead` in front
 * of the actor. Both are in whole position units; ahead 0 is the actor's own position. */
s32 func_8010B87C(ACTOR_WORK *actor, s16 ahead, s32 range) {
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

extern void (*D_80118440[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80118440[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_8010B9F0;
Bytes8_8010B9F0 *Actor35_offset_by_heading(Bytes8_8010B9F0 *, s32, s32, s32, s32);
extern u8 **Actor_param_tbl;
extern u8 Actor35_solid_shape[];
extern u8 Actor35_body_box[];

/* Common set-up of both variants: model, scale, colour, floor height, solid shape and body box, the centre
 * of the hit sphere (behind and above the position), its attack word, sight probe and life from the kind's
 * table byte 8. */
void Actor35_init(u8 *actor) {
    Bytes8_8010B9F0 offset;
    s32 life;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
    *(void **)(actor + 0x78) = Actor35_body_box;
    *(void **)(actor + 0x10) = Actor35_solid_shape;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_8010B9F0 *)(actor + 0x310) = *(Bytes8_8010B9F0 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    Sight_probe_init(actor + 0x328, 0, -0x60);
    Actor35_offset_by_heading(&offset, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_8010B9F0 *)(actor + 0x310) = offset;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    life = Actor_param_tbl[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = life;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0xB2) = life;
}

s32 Actor35_full_check(void *arg0);
s32 Actor35_front_check(u8 *actor);
s32 Pl_control_take_try(u8 *);
void Text_found_start(s32, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_8010148C;

/* Variant 0: an object the player examines that hands something over. actor[8] is the step: set up,
   wait to be examined, hold the player, open (skipped once emptied), give, close, let the player go.
   Byte 0xD says what: 0 only shows message byte 0xE; 1 message 0; bit 0x80 money (low 7 bits and byte 0xE);
   else thing number 0xE (-1 is nothing). Byte 0xC + 0x400 is the story flag set when money or a thing is given.
   `kind` and `item` are one-byte variables also tested as whole numbers, which keeps the stack frame. */
void Actor35_give_run(u8 *actor) {
    TalkState_8010148C *state = (TalkState_8010148C *)(actor + 0x308);
    u8 *player = (u8 *)&Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor[8]) {
    case 0:
        Actor35_init(actor);
        actor[8]++;
    case 1:
        if (Actor35_full_check(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor[8]++;
    case 2:
        if (*(u8 **)(player + 0x184) == actor) {
            if (Actor35_front_check(actor) & 0xFF) {
                actor[8]++;
            } else {
                *(u8 **)(player + 0x184) = NULL;
            }
        }
        break;
    case 3:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0x448] = 0x30;
            *(s32 *)(player + 0xC) = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor[0] |= 1;
            actor[6] |= 1;
            actor[8]++;
        }
        break;
    case 4:
        actor[8]++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, actor + 0x14);
        } else {
            actor[8]++;
        }
        actor[8]++;
        break;
    case 7:
        if (Actor35_full_check(actor) & 0xFF) {
            kind = actor[0xD];
            if (kind == 0) {
                Talk_start(actor + 0x14, 2, 0, (s8)actor[0xE]);
            } else if (kind == 1) {
                Talk_start(actor + 0x14, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | actor[0xE]) * 10;
                Text_found_start(2, 1, amount / 10, 0);
                Sce_flag_on((s8)actor[0xC] + 0x400);
            } else {
                item = actor[0xE];
                if (item == -1) {
                    Text_found_start(2, 2, 0, 0);
                } else {
                    if ((s8)actor[0xC] == 0x40 || (s8)actor[0xC] == 0x42) {
                        Talk_start(actor + 0x14, 2, 0, 0xC);
                    } else {
                        Text_found_start(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)actor[0xC] + 0x400);
                    player[0x448] = 0x35;
                }
            }
        } else {
            Text_found_start(2, 2, 0, 0);
        }
        actor[8]++;
        break;
    case 8:
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, actor + 0x14);
            } else {
                actor[8]++;
            }
            actor[8]++;
        }
        break;
    case 6:
    case 9:
        if ((s8)actor[0xA7] < 0) {
            actor[8]++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        ((void (*)(void *))Pl_control_return)(player);
        *(u8 **)(player + 0x184) = NULL;
        player[0] |= 2;
        state->flags &= 0xFFFD;
        actor[8] = 1;
        break;
    }
    Obj_solid_add((void *)actor, 1, 0, 0);
    Hit_sphere_add(actor + 0x14, 0x28, 0, 0x8000, actor[1], &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

s32 Sight_probe_check(void *, UpdateActor *);
extern s32 (*Actor35_trap_mode_tbl[])();

/* Variant 1, the same object as a trap: flies the sight probe (from mode 1 on), runs the mode routine, then
   queues the solid object test while unopened, or adds its hit sphere once opened. */
void Actor35_trap_run(UpdateActor *arg0) {
    u8 *work;
    u16 flags;

    arg0->prevAction = arg0->action;
    work = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (Sight_probe_check((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)work | 1;
        } else {
            flags = *(u16 *)work & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    Actor35_trap_mode_tbl[arg0->routine](arg0);
    if (arg0->routine == 0) {
        Obj_solid_add(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(work + 8, *(s16 *)(work + 0x16), 0, 0x8000, arg0->x1, work + 0x18, *(s32 *)(work + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        Obj_anim_step(arg0);
    }
    *(s32 *)(work + 0x18) = 0;
}

s32 MojiTaskExec();
extern s32 D_8008CE74;

typedef struct {
    s32 unk0;
    s32 item;
} Work_80107060;

typedef struct {
    u8 pad0[8];
    u8 state, step;
    u8 timer;
    u8 padB[0x14 - 0xB];
    s16 pos[4];
    u8 pad1C[0x308 - 0x1C];
    Work_80107060 work;
} Actor_80107060;

typedef struct {
    u8 pad0[0x184];
    void *target;
} Player_80107060;

/* Trap mode 0: sets up, waits to be examined from the front, shows message 4 and opens. Then goes to mode 1
   with a 45 frame pause and arms the hit sphere with a new attack word. */
void Actor35_trap_wait(Actor_80107060 *actor) {
    Player_80107060 *player = (Player_80107060 *)&Player_work;
    Work_80107060 *work = &actor->work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))Actor35_init)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
        actor->step++;
        break;
    case 1:
        if (player->target == actor) {
            if (((u8 (*)(void *))Actor35_front_check)(actor) != 0) {
                actor->step++;
            } else {
                player->target = NULL;
            }
        }
        break;
    case 2:
        actor->step++;
        break;
    case 3:
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&D_8008CE74, -1);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        ((s32 (*)(s32, void *))Sound_call2)(0x103, actor->pos);
        actor->step++;
    case 4:
        player->target = NULL;
        actor->timer = 1;
        actor->step++;
        break;
    case 5:
        actor->timer--;
        if (actor->timer == 0) {
            actor->state = 1;
            actor->step = 0;
            actor->timer = 0x2D;
            work->item = 0x48C0002;
        }
        break;
    }
}

M2C_UNK Actor35_trap_damage_take();

/* Trap mode 1: counts the pause at 0xA down, then goes to the shooting mode. Takes damage. */
void Actor35_trap_pause(void *arg0) {
    s32 step_word;
    u8 step;
    u8 pause;

    step = M2C_FIELD(arg0, u8 *, 9);
    step_word = step & 0xFF;
    switch (step_word) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (step + 1);
        /* fallthrough */
    case 1:
        pause = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = pause;
        if (!(pause & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    Actor35_trap_damage_take();
}

/* Trap mode 3: once the player is seen, fires three shots 4 frames apart (waiting for a free shot slot each
   time), then goes back to the pause for 30 frames. Takes damage. */
void Actor35_trap_shoot(u8 *work) {
    u16 *flags = (u16 *)(work + 0x308);

    switch (work[9]) {
    case 0:
        if (*flags & 1) {
            work[9]++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (Actor35_trap_shot_spawn(work) & 0xFF) {
            work[0xA] = 4;
            work[9]++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work[0xA]--;
        if (work[0xA] == 0) {
            work[9]++;
        }
        break;
    case 7:
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0x1E;
        break;
    }
    Actor35_trap_damage_take(work);
}

void Actor_free(void *);

/* Trap mode 4: leaves a blast at the hit sphere's centre, throws out the pickups and frees the actor. */
void Actor35_trap_die(u8 *actor) {
    u8 *blast = Effect_alloc();

    if (blast != NULL) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0;
        *(ActorVector *)(blast + 0x38) = *(ActorVector *)(actor + 0x310);
        Obj_drops_spawn(actor, actor + 0x14);
        Actor_free(actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor35_trap_free alone has 144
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
void Actor35_trap_free(void) {
    ((void (*)())Actor_free)();
}

/* True while there is still something to hand over: the story flag (0x400 + byte 0xC) is off and byte 0xE
   is not -1. */
s32 Actor35_full_check(void *arg0) {
    if (Sce_flag_test(*(s8 *)((u8 *)arg0 + 0xC) + 0x400) == 0) {
        if (*(s8 *)((u8 *)arg0 + 0xE) != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

extern ActorVector Player_aim_point;
s32 Obj_aim_bearing_flags(void *, void *, s16 *, u8 *);
/* Sets the point aimed at from the actor's point 0x180 and the player's point from the
 * player's position. Returns 0 when that lies behind the actor's heading, else 1. */
s32 Actor35_front_check(u8 *actor) {
    u8 local[16];
    s16 shifts[4];

    *(ActorVector *)(actor + 0xC4) = *(ActorVector *)(actor + 0x180);
    Player_aim_point = *(ActorVector *)&Player_pos;
    shifts[0] = 2;
    shifts[1] = 9;
    shifts[2] = 4;
    if (Obj_aim_bearing_flags(actor, &Player_work, shifts, local) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes a pending damaging hit: lowers life and flashes the model; at zero life goes to mode 4. */
M2C_UNK Actor35_trap_damage_take(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x320);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
        *(u16 *)(actor + 0x6E) -= damage;
        *(s16 *)(actor + 0x30A) = 0xA;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[8] = 4;
            actor[9] = 0;
        }
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat8010C56C;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* Turns a forward, up and side offset by a heading into three s16. A negative forward is
 * mirrored and the heading turned half round, which gives the same point. */
Bytes8_8010B9F0 *Actor35_offset_by_heading(Bytes8_8010B9F0 *out, s32 angle, s32 forward, s32 height, s32 side_off) {
    EffectVecS in;
    EffectVecS rotated;
    Mat8010C56C matrix;
    s16 ahead = forward;
    s16 across = side_off;
    s16 up = height;

    if (ahead < 0) {
        ahead = -ahead;
        across = -across;
        angle += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(angle, &matrix);
    ((s16 *) &in)[0] = across;
    ((s16 *) &in)[1] = up;
    ((s16 *) &in)[2] = -ahead;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_8010B9F0 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Fires one shot (kind 6, variant 0) along the heading from in front of and above the actor, with a sound.
   The actor is moved there to place it and then put back to last frame's position. Returns whether a shot
   slot was free. */
s32 Actor35_trap_shot_spawn(u8 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s8 *shot;

    shot = Shot_alloc();
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 6;
        shot[3] = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        *(u16 *)(work + 0x16) -= 0x3C;
        *(HomeShortVec *)(shot + 0x14) = *(HomeShortVec *)(work + 0x14);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        *(u16 *)(shot + 0x64) = *(u16 *)(work + 0x56);
        *(s32 *)(shot + 0x9C) = 0x20;
        *(s32 *)(shot + 0xA0) = 0x10;
        *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
        *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
        Sound_call2(0xB2, work + 0x14);
    }
    return shot != NULL;
}

extern void (*Actor37_mode_tbl[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010AD14;
typedef struct { s32 x, y, z, pad; } Vec32_8010AD14;

typedef struct {
    s8 red, green, blue, sounding;
} Glow_8010AD14;

typedef struct {
    u8 pad0[8];
    u32 hit;
} Work_8010AD14;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[0xB];
    Vec16_8010AD14 pos;
    Vec32_8010AD14 fixed;
    Vec16_8010AD14 prevPos;
    Vec32_8010AD14 prevFixed;
    u8 pad44[0x10];
    Vec16_8010AD14 angle, prevAngle;
    Glow_8010AD14 glow;
    u8 pad68[0x15E - 0x68];
    s16 color;
    u8 pad160[0x1DA - 0x160];
    s16 noise;
    u8 pad1DC[0x348 - 0x1DC];
    Work_8010AD14 work;
} Actor_8010AD14;

/* One frame: remember the old position and angles, draw a random number for
   the frame and run the current mode. Variant 2 also plays a sound when its red
   colour level leaves or returns to 0, is hidden once it has faded out, and
   flashes when hit. */
void Actor37_main(Actor_8010AD14 *actor) {
    Work_8010AD14 *work = &actor->work;
    Glow_8010AD14 *glow = &actor->glow;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevAngle = actor->angle;
    actor->color = 0x4210;
    actor->noise = ((s32 (*)(void))rand)();
    if (actor->kind == 2 && actor->state != 0) {
        actor->flags |= 2;
    }
    ((void (**)(void *))Actor37_mode_tbl)[actor->state](actor);
    if (actor->kind == 2 && actor->state != 0) {
        if (glow->sounding != 0 && glow->red == 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x190, &actor->pos);
            glow->sounding = 0;
        }
        if (glow->sounding == 0 && glow->red > 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x191, &actor->pos);
            glow->sounding = 1;
        }
        if ((actor->color & 0x8000) && glow->blue == 0) {
            actor->flags &= ~2;
        }
    }
    if (actor->kind == 2 && (work->hit & 0xFFFFFF)) {
        actor->color = 0x7FFF;
    }
    work->hit = 0;
}

extern u8 D_80118474[];
void Obj_part_scale_init(void *);
void Actor37_play(void *);

/* Init: model, life and hit numbers from the parameter table, sight probe.
   Variant 0 goes to mode 1 and walks; other variants go to mode 3 and wait. Either way
   the play routine of mode 1 is run once at the end. */
void Actor37_init(u8 *actor) {
    u8 *state;

    Obj_part_scale_init(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_80118474;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    Sight_probe_init(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    Actor37_play(actor);
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
void Actor37_ground_step(UpdateActor *arg0);
void ApplyMatrix(void *, void *, void *);
extern void (*Actor37_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_801028BC;
typedef struct { s32 x, y, z, pad; } Vec32_801028BC;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_801028BC;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_801028BC;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_801028BC;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_801028BC pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_801028BC;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_801028BC pos;
    Vec32_801028BC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_801028BC turn;
    u8 pad67[0x6E - 0x67];
    s16 hp;
    u8 pad70[3];
    s8 x73;
    u8 pad74[0x80 - 0x74];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    u8 xA6;
    u8 padA7[0xAC - 0xA7];
    u8 action;
    u8 padAD[0xB2 - 0xAD];
    s16 prevHp;
    u8 padB4[0xC4 - 0xB4];
    Body_801028BC body;
    u8 padCC[0x15E - 0xCC];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_801028BC x180;
    u8 pad188[8];
    Vec16_801028BC part1;
    u8 pad198[8];
    Vec16_801028BC part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_801028BC hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_801028BC touch;
} Actor_801028BC;

/* Mode 1. First what happened to it: a hit takes life, and then it dies
   (action 7), is knocked back (a heavy hit, or too much damage in a short time),
   jumps after a second light hit during a chase, or flinches when it and the
   player are not facing each other. Without a hit it picks the next action from whether the sight probe
   reaches the player, the facing and the distance. Then the action runs, and last
   the hit spheres for the next frame are added: the body, and two more that
   follow two moving parts while an attack has them on.
   Where a field is reached through `actor` and where through one of the four
   pointers into it is as the original has it; each choice shows in the base
   register of the instruction. */
void Actor37_play(void *arg) {
    Actor_801028BC *actor = arg;
    Touch_801028BC *touch = &actor->touch;
    Body_801028BC *body = &actor->body;
    Hurt_801028BC *hurt = &actor->hurt;
    Turn_801028BC *turn = &actor->turn;
    u8 *player = (u8 *)&Player_work;
    s32 damage;
    s32 angle;
    Vec16_801028BC in;
    Vec32_801028BC out;

    actor->body.flags &= 0xF7;
    if (((s32 (*)(void *, void *))Sight_probe_check)(actor->touch.x20, actor) != 0) {
        actor->body.flags |= 8;
    }
    if (actor->hurt.cooldown != 0) {
        actor->hurt.cooldown--;
    }
    if (actor->hurt.taken != 0) {
        actor->hurt.taken--;
    }
    damage = actor->touch.hit & 0xFFFFFF;
    if (damage != 0) {
        if (actor->step == 1) {
            actor->hurt.hits++;
        }
        actor->prevHp = actor->hp;
        actor->hp -= damage;
        actor->hurt.taken += damage;
        if (actor->hp <= 0) {
            actor->step = 7;
            actor->body.flags &= 0xFD;
        } else {
            actor->x15E = 0x7FFF;
            if ((!(actor->body.flags & 0x10) && actor->hurt.taken >= Actor_param_tbl[actor->kind][9]) ||
                (actor->touch.hit & 0x20000000)) {
                if (actor->step != 5) {
                    Sound_call2(0xA2, &actor->pos);
                    body->flags = (body->flags | 0x10) & 0xDF;
                    hurt->taken = 0;
                    hurt->hits = 0;
                    hurt->cooldown = 0x1E;
                    actor->step = 6;
                    angle = Hit_side_calc(&actor->pos, touch->x10, actor->angle, 0);
                    actor->speed = 0xC0;
                    actor->rise = -0xC0;
                    body->flags &= 0xFD;
                    actor->angle = (angle + 0x800) & 0xFFF;
                    if (!(angle & 0xFFFF0000)) {
                        actor->stage = 0;
                        actor->action = 8;
                        Obj_anim_set(actor, 8, 0);
                    } else {
                        actor->stage = 1;
                        actor->action = 0xA;
                        Obj_anim_set(actor, 0xA, 0);
                    }
                }
            } else {
                Sound_call2(0xA0, &actor->pos);
                if (actor->hurt.cooldown != 0) {
                    if (actor->hurt.hits == 2 && actor->step != 5) {
                        actor->step = 5;
                        actor->stage = 0;
                        actor->action = 6;
                        Obj_anim_set(actor, 6, 0);
                        actor->body.flags |= 0x40;
                    }
                } else {
                    actor->hurt.cooldown = 0x1E;
                    actor->hurt.hits = 0;
                    if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) == 0 &&
                        actor->step != 8) {
                        actor->step = 6;
                        actor->stage = 4;
                        ((s32 (*)(void *, void *, s16, s32))Vec_turn_step)(&actor->pos, player + 0x14, actor->angle, actor->touch.x3A);
                        actor->action = 0xD;
                        Obj_anim_set(actor, 0xD, 0);
                    }
                }
            }
        }
    } else if (actor->step != 2 && actor->step != 3 && actor->step != 4 && actor->step != 5 &&
               !(actor->body.flags & 0x10) && actor->step != 8) {
        if (actor->touch.x3E != 0) {
            actor->touch.x3E--;
        }
        if (actor->body.flags & 8) {
            if (actor->step != 1) {
                if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) != 0) {
                    if (actor->distance > 0x80000) {
                        actor->step = 1;
                        actor->stage = 0;
                    } else if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        touch->x3A = 0x80;
                    } else {
                        actor->step = 0;
                        actor->stage = 6;
                        if (!(body->flags & 0x80)) {
                            body->x7 = 0;
                            body->flags |= 0x80;
                        }
                        touch->x3A = 0x10;
                        if (actor->variant != 2 && !(body->flags & 1)) {
                            actor->step = 4;
                            actor->action = 5;
                            body->flags = (body->flags | 3) & 0x7F;
                            Obj_anim_set(actor, actor->action, 0);
                        }
                    }
                } else {
                    actor->step = 0;
                    actor->stage = 6;
                    if (!(actor->body.flags & 0x80)) {
                        actor->body.x7 = 0;
                        actor->body.flags |= 0x80;
                    }
                    actor->touch.x3A = 0x10;
                    if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        body->flags &= 0x7F;
                        touch->x3A = 0x80;
                    }
                }
            }
            if (actor->step == 0 && actor->stage == 6 && actor->action != 1) {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
            }
        } else if (actor->step == 0) {
            if (actor->stage == 6) {
                actor->speed = 0x50;
                actor->stage = 0;
                actor->xF = 0;
                actor->touch.x3D = 0x78;
                actor->touch.x3C = 0;
                actor->body.flags &= 0x7E;
            }
        }
    }
    Actor37_act_tbl[actor->step](actor);
    if (actor->xA6 & 4) {
        Sound_call2(0x159, &actor->pos);
    } else if (actor->xA6 & 8) {
        Sound_call2(0x15A, &actor->pos);
    }
    if (actor->step != 5 && actor->step != 6 && actor->step != 7) {
        Actor37_ground_step((void *)actor);
    }
    if (actor->variant == 2) {
        if ((actor->x15E & 0x8000) && turn->x2 == 0) {
            actor->flags &= 0xFD;
        }
        if (!(actor->flags & 2)) {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0x80);
        } else {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
        }
    } else {
        touch->pos = actor->x180;
        Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
    }
    if (body->flags & 2) {
        in.x = 0;
        in.y = 0x4D0;
        in.z = -0x20;
        ApplyMatrix(actor->m228, &in, &out);
        touch->pos.x = actor->part1.x + out.x;
        touch->pos.y = actor->part1.y + out.y;
        touch->pos.z = actor->part1.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
        ApplyMatrix(actor->m268, &in, &out);
        touch->pos.x = actor->part2.x + out.x;
        touch->pos.y = actor->part2.y + out.y;
        touch->pos.z = actor->part2.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
    }
    if (actor->variant != 2 && (actor->flags & 2)) {
        Shadow_queue_obj((void *)actor, 0xA0, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor37_free alone has 144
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
void Actor37_free(void) {
    ((void (*)())Actor_free)();
}

/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 Game_stage_no;

/* Mode 3: waits until the player is near (or the stage number is 0x21D), then
   goes to mode 1 with the jump action. Variant 2 stays faded out meanwhile. */
void Actor37_wait(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || Game_stage_no == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        Obj_anim_set(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        Obj_anim_step(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_801184B4[])(u8 *);
/* Action 0: walking about, with quarter turns to one side, and following the player in step 6. Runs the
   step routine, then for variant 2 fades the colour away. */
void Actor37_act_walk(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_801184B4[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 Actor37_act_walk_turn(void *);

/* Walk step: turns around at a wall. After the walk timer, at an animation
   mark, it may stop for a quarter turn, which starts from the heading stored here. */
void Actor37_act_walk_move(u8 *actor) {
    s32 unused[1];

    if (M2C_FIELD(actor, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(actor, s16 *, 0x380) = (M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF;
        actor[0xA] = 5;
        if (M2C_FIELD(actor, s16 *, 0x56) > M2C_FIELD(actor, s16 *, 0x380)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor37_act_walk_turn(actor);
        return;
    }
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(actor, s8 *, 0x385) == 0) {
        if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(actor, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(actor, s8 *, 0xF) == 0) {
                    actor[0x384]++;
                }
                if (actor[0x384] != 1) {
                    actor[0x385] = 0x78;
                    actor[0xF] = 0;
                    return;
                }
            }
            actor[0xA] = 3;
            M2C_FIELD(actor, s8 *, 0xD) = -0x80;
            actor[0xE] = 0;
            actor[0xF] = 3;
            M2C_FIELD(actor, ActorVector *, 0x378) = M2C_FIELD(actor, ActorVector *, 0x14);
            M2C_FIELD(actor, u16 *, 0x380) = M2C_FIELD(actor, u16 *, 0x56);
            actor[0x385] = 0xA;
            actor[0x384] = 0;
        }
    } else {
        M2C_FIELD(actor, s8 *, 0x385)--;
    }
}

/* Turns by 0x40 a frame until it is a quarter turn from the stored heading, to
   one side or the other (byte 0xE), then sets step 2 and a timer of 5. Actions 0
   and 8 both use it. The end is an exact match, so it is only sure to come when
   the turn began at the stored heading. */
void Actor37_quarter_turn(void *actor) {
    s16 heading;
    s16 heading2;
    s16 turned;

    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        heading = M2C_FIELD(actor, s16 *, 0x56);
        if (heading != ((M2C_FIELD(actor, s16 *, 0x380) - 0x400) & 0xFFF)) {
            turned = heading - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    heading2 = M2C_FIELD(actor, s16 *, 0x56);
    if (heading2 == ((M2C_FIELD(actor, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(actor, s8 *, 0xA) = 2;
        M2C_FIELD(actor, s8 *, 0x385) = 5;
    } else {
        turned = heading2 + 0x40;
block_6:
        M2C_FIELD(actor, s16 *, 0x56) = turned;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x56) & 0xFFF);
}

/* When the wait after the quarter turn ends, walks on in the new heading. */
void Actor37_act_walk_quarter_end(void *actor) {
    u8 timer;

    timer = M2C_FIELD(actor, u8 *, 0x385) - 1;
    M2C_FIELD(actor, u8 *, 0x385) = timer;
    if ((timer << 0x18) == 0) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, u8 *, 0x385) = 0x78U;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFE);
        Obj_anim_set(actor, 1, 0);
    }
}

/* Starts the quarter turn; a random bit of the frame picks the side. */
void Actor37_act_walk_quarter_start(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    Obj_anim_set(actor, actor[0xAC], 0);
}

/* Waits for the timer, then goes to step 1 (the quarter turn). Nothing was found
   that sets this step. */
void Actor37_act_walk_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer == 0) {
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
}

/* Turns toward the stored heading by 0x80 a frame. On arrival it walks again. */
s32 Actor37_act_walk_turn(void *arg) {
    u8 *actor = arg;
    s16 heading = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x380);

    if (heading == target) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *)(actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *)(actor + 0x56) = heading + 0x80;
    }
    *(u16 *)(actor + 0x56) &= 0xFFF;
}

/* Walk step 6: turns toward the player and moves. Variant 2, in action 0, does it for 180
 * frames and then goes to action 1. */
void Actor37_follow(void *obj) {
    u8 *actor = obj;
    u8 *work = actor + 0x348;

    if (actor[3] == 2 && (*(u32 *)(actor + 8) & 0xFFFF00) == 0x60000) {
        if (actor[0xCB] < 0xB4) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(work + 0x3A))) & 0xFFF;
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
            actor[0xCB]++;
        } else {
            actor[0xCB] = 0;
            actor[9] = 1;
            actor[0xA] = 0;
            actor[0xCA] &= 0x7F;
        }
    } else {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(work + 0x3A))) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    }
}

typedef struct {
    u8 pad0[3];
    u8 variant;
    u8 pad4[6];
    u8 step;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0x15E - 0x67];
    s16 color;
    u8 pad160[0x387 - 0x160];
    s8 delay;
} Actor_8010BFE4;

/* Action 1: chasing the player. Runs the step routine; variant 2 then waits out
   its delay and fades its colour in. */
void Actor37_act_chase(void *arg) {
    extern void (*D_801184D0[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    D_801184D0[actor->step]();
    if (actor->variant == 2) {
        delay = actor->delay;
        if (delay == 0) {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
            actor->blue++;
            actor->color |= 0x8000;
            if (actor->blue >= 0x10) {
                s8 red;

                actor->color &= 0x7FFF;
                actor->blue = 0x10;
                red = actor->red;
                if (red != 0x10) {
                    actor->red = red + 4;
                    actor->green += 4;
                }
            }
        } else {
            actor->delay = delay - 1;
            actor->color = -0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        }
    }
}
#undef actor

/* Chase start: standing animation, a short wait, and the time limit of the chase. */
void Actor37_act_chase_start(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 0;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 0x385) = 0xA;
    M2C_FIELD(actor, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(actor, s8 *, 0xA) = 1;
    M2C_FIELD(actor, s8 *, 0x387) = 1;
}

/* Turns toward the player until the wait ends, then starts running. */
void Actor37_act_chase_turn(u8 *actor) {
    s8 two;

    M2C_FIELD(actor, s8 *, 0x387) = 1;
    if (M2C_FIELD(actor, s8 *, 0x385) != 0) {
        M2C_FIELD(actor, s8 *, 0x385)--;
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        two = 2;
        actor[0xAC] = two;
        Obj_anim_set(actor, 2, 0);
        if (actor[3] == 2) {
            actor[0x387] = 7;
            actor[0x64] = 0;
            actor[0x65] = 0;
            actor[0x66] = 0;
        }
        M2C_FIELD(actor, s16 *, 0x44) = 0x1E0;
        actor[0xA] = two;
        M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    }
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
void Actor37_follow(void *);
void Actor37_act_chase_pass(u8 *);
void Actor37_act_run_attack(void *);
extern u8 Player_pos_fixed[];
/* Runs at the player. Close enough, it starts the attack of action 2. When the two
   no longer face each other or time runs out it runs straight on (step 3); variant 2
   out of time jumps (action 5) instead. */
void Actor37_act_chase_run(u8 *actor) {
    if ((Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, Player_pos_fixed, Player_heading, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            Obj_anim_set(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            Actor37_act_chase_pass(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            Obj_anim_set(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = Actor_param_tbl[actor[2]][0xC];
            Actor37_act_run_attack(actor);
        } else {
            Actor37_follow(actor);
        }
    }
}

/* Running straight on: turns around at a wall, else keeps going for the timer and
   then to the next animation mark, and returns to action 0. The step stays 3, which
   in action 0 starts a quarter turn; the heading that turn is measured from is not
   stored here. */
void Actor37_act_chase_pass(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor37_act_walk_turn(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

/* Waits for the timer, then returns to action 0 without changing the step (4).
   Nothing was found that sets this step. */
void Actor37_act_chase_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer != 0) {
        M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
        return;
    }
    M2C_FIELD(actor, s8 *, 9) = 0;
    M2C_FIELD(actor, s16 *, 0x44) = 0x50;
}

typedef struct {
    u8 pad0[0x3A];
    s16 delay;
    u8 pad3C[2];
    u8 count;
} Work_8010C4A4;

typedef struct {
    u8 pad0[6];
    u8 flags, hit;
} Body_8010C4A4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[0x39];
    s16 speedY;
    u8 pad46[0x1E];
    s8 red, green, blue;
    u8 pad67[0x3F];
    s8 frame, ended;
    u8 padA8[0x1C];
    Body_8010C4A4 body;
    u8 padCC[0x15E - 0xCC];
    s16 color;
    u8 pad160[0x348 - 0x160];
    Work_8010C4A4 work;
} Actor_8010C4A4;

/* Action 2: the attack out of a chase, with the two moving hit spheres on. It
   turns and moves while the animation mark is still 0. At the end of the
   animation it goes to action 0 and leaves the step as it was (2, the wait after a
   quarter turn); variant 2 goes to action 8. Variant 2 fades its colour in meanwhile. */
void Actor37_act_run_attack(void *arg) {
    Actor_8010C4A4 *actor = arg;
    Work_8010C4A4 *work = &actor->work;
    Body_8010C4A4 *body = &actor->body;

    if (actor->frame == 0) {
        work->delay = 0x20;
        ((void (*)(void *))Actor37_follow)(actor);
    }
    if (actor->kind == 2) {
        actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->color |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->color &= 0x7FFF;
            actor->blue = 0x10;
            if (actor->red != 0x10) {
                actor->red += 4;
                actor->green += 4;
            }
        }
    }
    if (actor->ended == -1) {
        if (actor->kind != 2) {
            body->flags &= ~2;
            actor->speedY = 0x50;
            actor->routine = 0;
            work->delay = 0x10;
            work->count = 0x3C;
            body->hit = 0;
            body->flags |= 0x80;
        } else {
            actor->routine = 8;
            actor->stage = 0;
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Actor37_act_stand_attack(u8 *work) {
    D_801184E4[work[0xa]](work);
}

/* Action 3 step: turns toward the player; once facing, starts the attack
   animation and switches the two moving hit spheres on. */
void Actor37_act_stand_attack_turn(u8 *actor)
{
    s16 delta;

    delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382));
    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
    if (delta == 0) {
        actor[0xAC] = 3;
        actor[0xCA] |= 2;
        Obj_anim_set(actor, actor[0xAC], 0);
        *(u16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
        actor[0xA] = 1;
    }
}

/* Action 3 step: waits for animation mark 2. */
void Actor37_act_stand_attack_wait(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 2) {
        M2C_FIELD(actor, s8 *, 0xA) = 2;
    }
}

/* Action 3 step: raises the byte at 0x395 by 8 a frame until animation mark 1.
   Nothing was found that reads that byte for anything else. */
void Actor37_act_stand_attack_raise(void *actor) {
    M2C_FIELD(actor, u8 *, 0x395) = (u8) (M2C_FIELD(actor, u8 *, 0x395) + 8);
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s8 *, 0xA) = 3;
    }
}

/* Action 3 step: lowers the byte at 0x395 again; at 0x20 or less the two moving
   hit spheres go off. */
void Actor37_act_stand_attack_lower(void *actor) {
    u8 level;

    level = M2C_FIELD(actor, u8 *, 0x395) - 8;
    M2C_FIELD(actor, u8 *, 0x395) = level;
    if ((u32) (level & 0xFF) < 0x21U) {
        M2C_FIELD(actor, s8 *, 0xA) = 4;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFD);
    }
}

/* Action 3 step: at the end of the animation, back to action 0 at step 6, which
   follows the player; variant 2 goes to action 8 instead. */
void Actor37_act_stand_attack_end(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        Obj_anim_set(actor, 1, 0);
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0xAC - 0x67];
    u8 action;
    u8 padAD[0x15E - 0xAD];
    s16 colour;
} Actor_8010C7F4;

/* Action 3 step, where variant 2 enters: starts animation 5, goes on to step 6 and
   begins to fade the colour in. */
void Actor37_act_stand_attack_appear(Actor_8010C7F4 *actor) {
    s8 red;

    actor->action = 5;
    Obj_anim_set(actor, 5, 0);
    actor->stage = 6;
    actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->colour |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->colour &= 0x7FFF;
        actor->blue = 0x10;
        red = actor->red;
        if (red != 0x10) {
            actor->red = red + 4;
            actor->green += 4;
        }
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[9];
    s16 pos[4];
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xC];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 frame;
    u8 padA8[0x15E - 0xA8];
    s16 color;
    u8 pad160[0x382 - 0x160];
    s16 turnSpeed;
} Actor_8010C8BC;

/* Action 3 step: turns toward the player until the animation ends, fading the
   colour in. */
void Actor37_act_stand_attack_appear_turn(Actor_8010C8BC *actor) {
    actor->angle = (actor->angle
        + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
    if (actor->frame == -1) {
        actor->step = 0;
    }
    actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->color |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->color &= 0x7FFF;
        actor->blue = 0x10;
        if (actor->red != 0x10) {
            actor->red += 4;
            actor->green += 4;
        }
    }
}

/* Action 4: turns toward the player until the animation ends, then chases.
   Variant 2 fades its colour away meanwhile. */
void Actor37_act_turn(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382))) & 0xFFF;
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[9] = 1;
        actor[0xA] = 0;
    }
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        *(u16 *)(actor + 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8)actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            *(u16 *)(actor + 0x15E) |= 0x8000;
        }
        if (*(s16 *)(actor + 0x15E) & 0x8000) {
            if ((s8)--actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

extern void (*D_80118500[])();
s32 Obj_map_collide();

typedef struct { s16 x, y, z, pad; } Vec16_801042EC;
typedef struct { s32 x, y, z, pad; } Vec32_801042EC;

typedef struct {
    s32 hit;
    u8 pad4[2];
    u8 flags;
} Ground_801042EC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, step;
    u8 padB[9];
    Vec16_801042EC pos;
    Vec32_801042EC fixed;
    Vec16_801042EC prevPos;
    u8 pad34[0x64 - 0x34];
    s8 red, green, blue;
    u8 pad67[0x74 - 0x67];
    u8 unk74;
    u8 pad75[0xAC - 0x75];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Ground_801042EC ground;
    u8 padCC[0x15E - 0xCC];
    s16 color;
} Actor_801042EC;

/* Action 5: a jump. Runs the step routine, fades variant 2 away, then moves it
   against the map. Unless bit 0x40 of byte 0xCA is set it also tests the floor: a
   floor 0x10 or more below starts this action if the step routine has just left it,
   and reaching the floor while in it starts the landing step. */
void Actor37_act_jump(Actor_801042EC *actor) {
    Ground_801042EC *ground = &actor->ground;
    s32 y;

    ((void (**)(void *))D_80118500)[actor->step](actor);
    if (actor->kind == 2) {
        s8 blue = actor->blue;

        if (blue == 0) {
            actor->color = 0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        } else {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((blue & 0x1F) << 10);
            actor->red -= 4;
            actor->green -= 4;
            if (actor->red < 0) {
                actor->red = 0;
                actor->green = 0;
                *(u16 *)&actor->color |= 0x8000;
            }
            if (actor->color & 0x8000) {
                actor->blue--;
                if (actor->blue < 0) {
                    actor->blue = 0;
                }
            }
        }
    }
    ((void (*)(void *))Obj_anim_step)(actor);
    ground->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (!(ground->flags & 0x40)) {
        if (y - actor->prevPos.y >= 0x10) {
            if (actor->routine != 5) {
                actor->routine = 5;
                actor->step = 0;
                actor->action = 6;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
            }
        } else {
            if (actor->routine == 5 && actor->step != 2) {
                actor->step = 2;
                actor->action = 7;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 7, 0);
                actor->unk74 = 0;
            }
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Jump start: at animation mark 1, takes off upward with a sound. */
void Actor37_act_jump_start(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s16 *, 0x46) = -0x200;
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        M2C_FIELD(actor, s8 *, 0x74) = 1;
        Sound_call2(0x15F, actor + 0x14);
    }
}

/* In the air: moves and adds gravity. Once falling it stops ignoring the floor,
   and turns toward the player if it jumped because of two light hits. */
void Actor37_act_jump_air(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s16 *)(actor + 0x46) >= 0) {
        if (actor[0x1DC] == 2) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)&Player_pos, *(s16 *)(actor + 0x56), 0x10)) & 0xFFF;
        }
        actor[0xCA] &= 0xBF;
    }
}

/* Landing: when the animation ends, returns to walking. */
void Actor37_act_jump_land(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xF) = 0;
        M2C_FIELD(actor, s8 *, 0x385) = 0x78;
        M2C_FIELD(actor, s8 *, 0x384) = 0;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFC);
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_8010CDEC;
typedef struct { s32 x, y, z, pad; } Vec32_8010CDEC;

typedef struct {
    s32 ground;
    union {
        s32 word;
        struct { u8 b0, b1, flags, b3; } b;
    } touch;
} Body_8010CDEC;

typedef struct {
    u8 pad0[0x3C];
    u8 x3C, x3D;
    u8 pad3E[0x4D - 0x3E];
    u8 x4D;
} State_8010CDEC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[4];
    u8 xF;
    u8 pad10[4];
    Vec16_8010CDEC pos;
    Vec32_8010CDEC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Body_8010CDEC body;
    u8 padCC[0x15E - 0xCC];
    s16 colour;
    u8 pad160[0x348 - 0x160];
    State_8010CDEC state;
} Actor_8010CDEC;

/* Action 6: knocked back or flinching. Variant 2 fades its colour in while it runs. Stage 0
   slides it backwards and stage 1 forwards, both falling; on landing it plays the
   landing animation (stage 2), then gets up (stage 3), and when that ends it goes
   back to action 0, or to action 8 if it is variant 2 and bit 0x10 of byte 0xCA
   is set. Stage 4 is the flinch: it turns toward the player until the end.
   The stage reset is written in both arms because the original keeps it
   ahead of the stores that follow the join; one copy after the join is
   scheduled in among them. The angle sum is its own statement because the
   original loads the angle signed there and unsigned in the next case. */
void Actor37_act_hurt(Actor_8010CDEC *actor) {
    State_8010CDEC *state = &actor->state;
    Body_8010CDEC *body = &actor->body;
    s32 ground;
    s8 red;
    s32 angle;

    if (actor->kind == 2) {
        actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->colour |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->colour &= 0x7FFF;
            actor->blue = 0x10;
            red = actor->red;
            if (red != 0x10) {
                actor->red = red + 4;
                actor->green += 4;
            }
        }
    }
    switch (actor->stage) {
    case 0:
        angle = actor->angle + 0x800;
        Vec_move_by_heading(&actor->pos, &actor->fixed, angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 1:
        Vec_move_by_heading(&actor->pos, &actor->fixed, actor->angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 2:
        if (actor->animEnd == -1) {
            actor->action = 0xC;
            Obj_anim_set(actor, 0xC, 0);
            actor->stage = 3;
        }
        break;
    case 3:
    case 4:
        if (actor->animEnd == -1) {
            if (actor->kind == 2 && (body->touch.b.flags & 0x10)) {
                actor->routine = 8;
                actor->stage = 0;
            } else {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
                actor->routine = 0;
                actor->stage = 0;
            }
            actor->speed = 0x50;
            actor->xF = 0;
            state->x3D = 0x78;
            state->x3C = 0;
            body->touch.b.flags = 0;
            actor->state.x4D = 0x20;
        }
        if (actor->stage == 4) {
            actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &Player_pos, actor->angle, 0x80)) & 0xFFF;
        }
        break;
    }
    Obj_anim_step((UpdateActor *)actor);
    body->ground = Obj_map_collide((UpdateActor *)actor);
    ground = Obj_ground_height_get((u8 *)actor);
    if ((body->touch.word & 0x300000) == 0x100000 && ground == actor->pos.y) {
        if (actor->stage == 0) {
            actor->action = 9;
            Obj_anim_set(actor, 9, 0);
        } else {
            actor->action = 0xB;
            Obj_anim_set(actor, 0xB, 0);
        }
        actor->stage = 2;
        body->touch.b.flags |= 0x20;
    }
}

#include "stage_vec_10d0c0.h"

/* Action 7: death. A blast effect and thrown pickup pieces at the body, then
   mode 2 (free). With no free effect slot the pickup pieces are left out too. */
void Actor37_act_die(u8 *actor) {
    u8 *effect = (u8 *)Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Vec10D0C0 *)(effect + 0x38) = *(Vec10D0C0 *)(actor + 0x180);
        Obj_drops_spawn(actor, actor + 0x180);
    }
    actor[8] = 2;
    actor[0] &= 0xFD;
}

extern s32 (*D_8011850C[])();

/* Action 8 (variant 2): runs the step routine; after a delay it fades the
   colour away. */
void Actor37_act_fade_run(u8 *work) {
    s8 delay;

    D_8011850C[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Action 8 start: a random bit picks a side for a quarter turn. */
void Actor37_act_fade_run_start(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        Obj_anim_set(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        Obj_anim_set(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* The quarter turn (the same routine as in action 0), holding the fade back. */
void Actor37_act_fade_run_quarter(void *actor) {
    Actor37_quarter_turn(actor);
    M2C_FIELD(actor, s8 *, 0x387) = 1;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

/* Starts running off and sets the delay before the fade. */
void Actor37_act_fade_run_go(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 2;
    Obj_anim_set(actor, 2, 0);
    M2C_FIELD(actor, s8 *, 0xA) = 3;
    M2C_FIELD(actor, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    M2C_FIELD(actor, s8 *, 0x387) = 0xF;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[0x39];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x28];
    u32 distance;
    u8 pad84[0x28];
    u8 action;
    u8 padAD[0x17];
    s32 contact;
} Actor_8010D3A4;
typedef struct {
    u8 pad00[0x38];
    s16 goal;
} Work_8010D3A4;

/* Runs on. At a wall or far from the player it starts a turn to the opposite
   heading. */
void Actor37_act_fade_run_move(void *arg) {
    Actor_8010D3A4 *actor = arg;
    Work_8010D3A4 *work = (Work_8010D3A4 *)((u8 *)arg + 0x348);

    if ((actor->contact & 0xF00) || actor->distance > 0x200000) {
        work->goal = (actor->angle + 0x800) & 0xFFF;
        if (work->goal < actor->angle) {
            actor->action = 0xE;
        } else {
            actor->action = 0xD;
        }
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        actor->step = 4;
        work->goal = (actor->angle + 0x800) & 0xFFF;
    } else {
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

/* Turns toward the stored heading; on arrival returns to action 0, walking. */
void Actor37_act_fade_run_turn(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        Obj_anim_set(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 Obj_map_collide(UpdateActor *);

/* The frame's movement outside actions 5 to 7: steps the animation and tests
   the map. A floor 0x10 or more lower starts action 5 from its first step, so it
   takes off upward before it falls; else it stays on the floor. */
void Actor37_ground_step(UpdateActor *actor) {
    s32 floorY;

    Obj_anim_step(actor);
    M2C_FIELD(actor, s32 *, 0xC4) = Obj_map_collide(actor);
    floorY = Obj_ground_height_get(&actor->flags);
    if ((floorY - actor->prevPos.y) >= 0x10) {
        actor->step = 5;
        actor->padA[0] = 0;
        actor->action = 6;
        Obj_anim_set(actor, 6, 0);
        return;
    }
    actor->pos.y = (s16) floorY;
    actor->fixed.y = floorY << 0x10;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010E480;
typedef struct { s32 x, y, z, pad; } Vec32_8010E480;

typedef struct {
    u16 flags;
    s16 seed;
    u8 pad4[0xC];
    u16 bodyHit;
    u8 pad12[2];
    s16 reachHit;
    u8 pad16[2];
    Vec16_8010E480 hitPos;
    s32 bodyWork[4];
    s32 reachWork[4];
    u8 sight[4];
} Work_8010E480;

typedef struct {
    u8 pad0;
    u8 slot, pad2, kind;
    u8 pad4[4];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010E480 pos;
    Vec32_8010E480 fixed;
    Vec16_8010E480 prevPos;
    Vec32_8010E480 prevFixed;
    u8 pad44[0x10];
    Vec16_8010E480 rot, prevRot;
    u8 pad64[0x10];
    s8 airborne, prevAirborne;
    u8 pad76[0xAC - 0x76];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    u16 color;
    u8 pad160[0x20];
    Vec16_8010E480 bodyPos;
    u8 pad188[0x348 - 0x188];
    Work_8010E480 work;
} Actor_8010E480;

#define actor ((Actor_8010E480 *)arg)
#define ABS_8010E480(v) ((v) < 0 ? -(v) : (v))
#define HIT_8010E480 ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)

/* One frame: saves the last pose, draws a random number for the delays, runs the mode, notes whether
   the player is in sight, animates, moves against the map and settles on the floor (a floor step over 0x100
   clears the variant). Places a hit sphere on the body while flag 1 is set, and a second one 100 units
   ahead if flag 2 is set as well. */
void Actor43_main(void *arg) {
    extern void (*Actor43_mode_tbl[])();
    Work_8010E480 *work = &actor->work;
    s32 ground;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAirborne = actor->airborne;
    actor->color = 0x4210;
    work->seed = ((s32 (*)(void))rand)();
    Actor43_mode_tbl[actor->routine](actor);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor)) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (actor->prevAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    ((s32 (*)(void *))Obj_map_collide)(actor);
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (actor->airborne == 0) {
        if (ABS_8010E480(actor->pos.y - (s16)ground) > 0x100) {
            actor->kind = 0;
        }
        if (actor->pos.y < (s16)ground) {
            actor->pos.y += 0x28;
            if (actor->pos.y > (s16)ground) {
                actor->pos.y = ground;
            }
        } else {
            actor->pos.y = ground;
        }
    }
    ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x80, 0x200, 0);
    if (work->flags & 1) {
        work->hitPos = actor->bodyPos;
        HIT_8010E480(&work->hitPos, 0x6E, 0, 0x8000, actor->slot, work->bodyWork, work->bodyHit | 0x04880000, 0x800000, 0);
        if (work->flags & 2) {
            work->hitPos.x += (((s32 (*)(s32))rsin)(actor->rot.y + 0x800) * 100) >> 12;
            work->hitPos.z += (((s32 (*)(s32))rcos)(actor->rot.y + 0x800) * 100) >> 12;
            HIT_8010E480(&work->hitPos, 0x50, 0, 0x8000, actor->slot, work->reachWork, work->reachHit | 0x04880000, 0x800000, 0);
        }
    }
    work->bodyWork[0] = 0;
    work->reachWork[0] = 0;
}
#undef actor
#undef ABS_8010E480
#undef HIT_8010E480

#include "stage_w5_hit.h"

extern u8 Actor43_body_box[];

/* Sets up model, scale, sight probe, life, hit box and hit attacks, puts the actor on the floor and
   remembers that spot as its home. Starts in mode 1 with the body hit sphere on. */
void Actor43_init(u8 *actor) {
    s16 height;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0;
    *(s16 *)(actor + 0x66) = 0;
    actor[0x74] = 0;
    actor[0x75] = 0;
    Obj_model_set(actor, 0);
    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    Sight_probe_init(actor + 0x388, 3, -0xC8);
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    *(u8 **)(actor + 0x78) = Actor43_body_box;
    height = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x15E) = 0x4210;
    Obj_anim_set(actor, 5, 0);
    ((W5Hit *)(actor + 0x348))->timer = 0xB4;
    ((W5Hit *)(actor + 0x348))->x34E = 0;
    ((W5Hit *)(actor + 0x348))->flags |= 1;
    ((W5Hit *)(actor + 0x348))->x358 = Actor_param_tbl[actor[2]][0xB];
    ((W5Hit *)(actor + 0x348))->x35C = Actor_param_tbl[actor[2]][0xC];
    ((W5Hit *)(actor + 0x348))->x35A = 0;
    ((W5Hit *)(actor + 0x348))->x35E = 0;
    *(s32 *)(actor + 0x368) = 0;
    *(s32 *)(actor + 0x36C) = 0;
    *(s32 *)(actor + 0x378) = 0;
    *(s32 *)(actor + 0x37C) = 0;
    ((W5Hit *)(actor + 0x348))->x350 = 0;
    *(W5Vec16 *)(actor + 0x398) = *(W5Vec16 *)(actor + 0x14);
}

s32 Vec_distance(void *, void *);

/* Mode 1, idle. A nonzero variant more than 10 units from home walks back. A body hit goes to the
   hurt or death reaction (mode 5) or to shooting (mode 2). With the player in sight it turns toward the
   player and, when the animation ends, takes the next mode (shooting). */
void Actor43_play(u8 *actor) {
    u8 *work = actor + 0x348;
    s8 hit;

    if (actor[3] != 0 && Vec_distance(actor + 0x14, actor + 0x398) >= 0xB) {
        actor[8] = 6;
        actor[9] = 0;
    } else {
        hit = Actor43_damage_take(actor);
        if (hit != 0) {
            if (hit < 0) {
                actor[8] = 5;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
                actor[0xAC] = 0;
            }
        } else if (*(u16 *)work & 0x20) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x34)) & 0xFFF;
            if (*(s8 *)(actor + 0xA7) < 0) {
                actor[0xAC] = 0;
                actor[8]++;
            }
        }
    }
}

extern void (*Actor43_shoot_act_tbl[])(u8 *);

/* Mode 2, shooting: a body hit that returns -1 goes to mode 5; otherwise runs the shooting step
   and counts down the shooting time and the delay between shots. */
void Actor43_shoot(u8 *actor) {
    if ((s8)Actor43_damage_take(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    Actor43_shoot_act_tbl[actor[9]](actor);
    if (*(s16 *)(actor + 0x34C)) {
        *(s16 *)(actor + 0x34C) -= 1;
    }
    if (*(s16 *)(actor + 0x350)) {
        *(s16 *)(actor + 0x350) -= 1;
    }
}

/* Shooting step 0: when the animation ends, starts animation 1 and sets the shooting time to a
   random 30 to 61 frames. */
void Actor43_act_shoot_ready(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) < 0) {
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x350) = 0;
        *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x1F) + 0x1E;
        actor[9]++;
    }
}

/* Shooting step 1: when the animation ends, moves on; asks for animation 0x10 first if the player
   is more than 0x68 angle units off the heading. */
void Actor43_act_shoot_turn_start(void *actor) {
    s16 turn;

    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x400);
        if (turn >= 0) {
            if (turn < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-turn >= 0x69) {
block_5:
            M2C_FIELD(actor, s8 *, 0xAC) = 0x10;
        }
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

/* Shooting step 2: turns toward the player, with sound 0x1B6 at pose frames 5 and 0x14, and moves on
   once less than 0x34 angle units off. */
void Actor43_act_shoot_turn(u8 *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x34);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (turn >= 0 ? turn < 0x34 : -turn < 0x34) {
        actor[0xAC] = 3;
        actor[9]++;
    }
}

/* Shooting step 3: when the animation has ended and the delay is over, spawns a shot (kind 9,
   variant 3) ahead of the joint at 0x188 and sets a 15 frame delay. */
void Actor43_act_shoot_spawn(u8 *actor) {
    u8 *shot;

    if (*(s8 *)(actor + 0xA7) < 0 && *(s16 *)(actor + 0x350) == 0) {
        shot = (u8 *)Shot_alloc();
        if (shot != NULL) {
            shot[0] = 1;
            shot[2] = 9;
            shot[3] = 3;
            *(ActorVector *)(shot + 0x14) = *(ActorVector *)(actor + 0x188);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0x140, 0);
            *(u16 *)(shot + 0x64) = *(u16 *)(actor + 0x56);
        }
        *(s16 *)(actor + 0x350) = 0xF;
        actor[0xAC] = 4;
        actor[9]++;
    }
}

/* Shooting step 4: when the animation ends, asks for animation 2 and moves on. */
void Actor43_act_shoot_recover(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = 2;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

/* Shooting step 5: when the animation ends, goes back to step 1. If the shooting time is used up
   it changes mode instead: variant 0 walks (mode 6), others raise the guard (mode 3). */
void Actor43_act_shoot_end(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) < 0) {
        actor[0xAC] = 1;
        actor[9] = 1;
        if (*(s16 *)(actor + 0x34C) == 0) {
            if (actor[3] == 0) {
                actor[8] = 6;
            } else {
                actor[8] = 3;
            }
            actor[9] = 0;
        }
    }
}

extern void (*Actor43_guard_act_tbl[])(u8 *);
/* Mode 3, guard. Hits on the front hit sphere cost no life, and in that frame the body hit is not
   looked at. Too much added damage there, or a hit with bit 0x20000000, breaks the guard (mode 4).
   A body hit that returns -1 goes to mode 5. Otherwise runs the guard step. */
void Actor43_guard(u8 *actor) {
    s8 hit = Actor43_guard_hit_take(actor);

    if (hit != 0) {
        if (hit < 0) {
            actor[8] = 4;
            actor[9] = 0;
            actor[0xAC] = 9;
            *(u16 *)(actor + 0x34C) = 0;
            *(u16 *)(actor + 0x348) &= 0xFFFD;
            return;
        }
    } else if ((s8)Actor43_damage_take(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    Actor43_guard_act_tbl[actor[9]](actor);
}

/* Guard step 0: asks for animation 5, turns the front hit sphere on and sets a random delay of
   30 to 61 frames. */
void Actor43_act_guard_start(u8 *actor) {
    actor[0xAC] = 5;
    *(u16 *)(actor + 0x348) |= 2;
    *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x1F) + 0x1E;
    actor[9]++;
}

/* Guard step 1: once the animation has ended, counts the delay down; then asks for animation 0. */
void Actor43_act_guard_wait(void *actor) {
    u16 timer;

    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        timer = M2C_FIELD(actor, u16 *, 0x34C) - 1;
        M2C_FIELD(actor, u16 *, 0x34C) = timer;
        if ((timer << 0x10) == 0) {
            M2C_FIELD(actor, s8 *, 0xAC) = 0;
            M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        }
    }
}

/* Guard step 2: when the animation ends, goes back to mode 1 and turns the front hit sphere off. */
void Actor43_act_guard_end(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 8) = 1;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFD);
    }
}

/* Mode 4, guard broken: pushed back along the hit heading with a speed that changes by frame.
   When the animation ends, variant 0 goes to shooting (mode 2) and others walk (mode 6).
   A body hit that returns -1 goes to mode 5. */
void Actor43_guard_break(u8 *actor) {
    s16 speed;
    s16 frames;

    if ((s8)Actor43_damage_take(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
    } else {
        frames = ++*(u16 *)(actor + 0x34C);
        speed = frames < 0x1B ? 3 : 0;
        if (frames < 0x15) {
            speed = 6;
        }
        if (frames < 0xF) {
            speed = 9;
        }
        if (frames < 9) {
            speed = 7;
        }
        if (frames < 4) {
            speed = 0;
        }
        *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        if (*(s8 *)(actor + 0xA7) < 0) {
            if (actor[3] != 0) {
                actor[8] = 6;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
            }
        }
    }
}

/* Runs the routine for the action byte. */
void Actor43_hurt(u8 *obj) {
    D_80118570[obj[0x9]](obj);
}

/* Hurt step 0 (mode 5): asks for animation 0xD if flag 8 is set (knocked down from the front), else
   0xA (from behind), marks the actor airborne and clears the two frame counters. No routine of this
   actor clears flag 8, so after one knock-down from the front every later one looks the same. */
void Actor43_act_hurt_start(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x348);

    if (work[0] & 8) {
        actor[0xAC] = 0xD;
    } else {
        actor[0xAC] = 0xA;
    }
    actor[0x74] = 1;
    work[2] = 0;
    work[3] = 0;
    actor[9]++;
}

extern s32 rcos(s32);
extern s32 rsin(s32);

/* Hurt step 1: thrown away from where the hit came from, up for 5 frames and down for 4. When the
   animation ends it lands and picks the next animation by flag 8 (hit from the front). */
void Actor43_act_hurt_fly(u8 *actor) {
    s32 rise = 0;
    s16 push_time;
    s16 rise_time;
    s16 speed;

    push_time = *(s16 *)(actor + 0x34C);
    speed = push_time < 9 ? 0x18 : 0;
    if (push_time < 5) {
        speed = 0x38;
    }
    rise_time = *(s16 *)(actor + 0x34E);
    if (rise_time < 9) {
        rise = 0x15;
    }
    if (rise_time < 5) {
        rise = -0x15;
    }
    *(s16 *)(actor + 0x34C) = push_time + 1;
    ((u16 *)actor)[0x34E / 2]++;
    *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
    *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
    *(u16 *)(actor + 0x16) += rise;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(u16 *)(actor + 0x348) & 8) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xB;
        }
        actor[0x74] = 0;
        actor[9]++;
    }
}

extern s32 rsin(s32);
extern s32 rcos(s32);
typedef struct { s16 x[4]; } Pos8010F1B8;

/* Hurt step 2: slides back along the hit heading. When the animation ends, with no life left it
   spawns a blast (effect 0x80, variant 0x41) and goes to mode 7; otherwise it starts getting up. */
void Actor43_act_hurt_slide(u8 *actor)
{
    u8 *work;
    u8 *effect;

    work = actor + 0x348;
    *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(s16 *)(actor + 0x6E) == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x41;
                *(Pos8010F1B8 *)(effect + 0x38) = *(Pos8010F1B8 *)(actor + 0x14);
            }
            actor[8] = 7;
            actor[9] = 0;
        } else {
            if (*(u16 *)work & 8) {
                actor[0xAC] = 0xF;
            } else {
                actor[0xAC] = 0xC;
            }
            *(s16 *)(work + 4) = 0;
            actor[9]++;
        }
    }
}

/* Sways the actor, less as the timer runs, then picks the next state. */
/* Hurt step 3: moves back toward where the hit came from (the earlier steps move away from it) at a
   speed set by frame: frames 5 to 10 fast, 11 to 13 slower, else still. When the animation ends,
   variant 0 shoots (mode 2) and others walk (mode 6). */
void Actor43_act_hurt_end(u8 *work) {
    s16 speed;
    s16 time = *(s16 *)(work + 0x34C);

    speed = time < 0xE ? 0xA : 0;
    if (time < 0xB) {
        speed = 0x15;
    }
    if (time < 5) {
        speed = 0;
    }
    *(s16 *)(work + 0x34C) = time + 1;
    *(u16 *)(work + 0x14) += (rsin(*(s32 *)(work + 0x354)) * speed) >> 12;
    *(u16 *)(work + 0x18) += (rcos(*(s32 *)(work + 0x354)) * speed) >> 12;
    if (*(s8 *)(work + 0xA7) < 0) {
        if (work[3] != 0) {
            work[8] = 6;
        } else {
            work[8] = 2;
        }
        work[9] = 0;
    }
}

/* Mode 6, walking. A nonzero variant only sounds 0xA3 when either sphere is struck and takes no
   damage here. Variant 0 takes guard damage (break: mode 4) and body damage (-1: mode 5).
   Then runs the walking step. */
void Actor43_walk(u8 *actor) {
    extern void (*Actor43_walk_act_tbl[])(u8 *);
    s8 Actor43_damage_take(u8 *actor);
    s8 hit;

    if (actor[3] != 0) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
        if (*(s32 *)(actor + 0x378) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
    } else {
        hit = Actor43_guard_hit_take(actor);
        if (hit != 0) {
            if (hit < 0) {
                actor[8] = 4;
                actor[9] = 0;
                actor[0xAC] = 9;
                *(s16 *)(actor + 0x34C) = 0;
                *(u16 *)(actor + 0x348) &= 0xFFFD;
                return;
            }
        } else if (Actor43_damage_take(actor) < 0) {
            actor[8] = 5;
            actor[9] = 0;
            return;
        }
    }
    Actor43_walk_act_tbl[actor[9]](actor);
}

/* Walk step 0: a nonzero variant turns toward its home; turns the front hit sphere on and asks for
   animation 6. */
void Actor43_act_walk_start(u8 *actor) {
    if (actor[3] != 0) {
        *(u16 *)(actor + 0x56) =
            (*(u16 *)(actor + 0x56) +
             Vec_turn_step(actor + 0x14, (M2C_UNK *)(actor + 0x398), *(s16 *)(actor + 0x56), 0x100)) & 0xFFF;
    }
    *(u16 *)(actor + 0x348) |= 2;
    actor[0xAC] = 6;
    actor[9]++;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010F51C;

typedef struct {
    u16 flags;
    u16 delay;
    s16 timer;
    u8 pad6[0x4A];
    Vec16_8010F51C target;
} Work_8010F51C;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage;
    u8 padA[0xA];
    Vec16_8010F51C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 done;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F51C work;
} Actor_8010F51C;

#define actor ((Actor_8010F51C *)arg)
#define ABS_8010F51C(v) ((v) < 0 ? -(v) : (v))

/* Walk step 1: a nonzero variant turns toward its home. When the animation ends, sets the walk
   time (frames to home along the longer axis, or a random 30 to 61 for variant 0) and asks for
   animation 8. */
void Actor43_act_walk_ready(void *arg) {
    Work_8010F51C *work = &actor->work;

    if (actor->kind != 0) {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->work.target, actor->angle, 0x100)) & 0xFFF;
    }
    if (actor->done < 0) {
        if (actor->kind != 0) {
            s16 framesZ = 0;
            s16 framesX = 0;
            s16 step;

            step = ABS_8010F51C((((s32 (*)(s32))rsin)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesX = ABS_8010F51C(actor->pos.x - work->target.x) / step;
            }
            step = ABS_8010F51C((((s32 (*)(s32))rcos)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesZ = ABS_8010F51C(actor->pos.z - work->target.z) / step;
            }
            if (framesX < framesZ) {
                work->timer = framesZ;
            } else {
                work->timer = framesX;
            }
        } else {
            actor->work.timer = (actor->work.delay & 0x1F) + 0x1E;
        }
        actor->action = 8;
        actor->stage++;
    }
}
#undef actor
#undef ABS_8010F51C

#include "stage_delay_8010f780.h"

/* Walk step 2: walks forward at 6 units a frame (a nonzero variant only while time is left), with
   sound 0x1B6 at pose frames 5 and 0x14. Moves on when the time is up and the animation ends. */
void Actor43_act_walk_move(u8 *actor) {
    Delay_8010F780 *work = (Delay_8010F780 *)(actor + 0x348);

    if (actor[3] == 0) {
        *(u16 *)(actor + 0x14) += (rsin(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
        *(u16 *)(actor + 0x18) += (rcos(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
    } else if (work->delay != 0) {
        *(u16 *)(actor + 0x14) += (rsin(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
        *(u16 *)(actor + 0x18) += (rcos(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
    }
    if (work->delay != 0) {
        work->delay--;
    }
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (*(s8 *)(actor + 0xA7) < 0 && work->delay == 0) {
        actor[0xAC] = 7;
        actor[9]++;
    }
}

/* Walk step 3: when the animation ends, goes to shooting (mode 2) and turns the front hit sphere off. */
void Actor43_act_walk_end(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 8) = 2;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFD);
    }
}

/* Mode 7, death: leaves the drops of its kind at the first joint and frees the actor. */
void Actor43_die(u8 *actor) {
    Obj_drops_spawn(actor, actor + 0x180);
    Actor_free(actor);
}

/* Takes the damage struck on the body off the life and keeps the heading away from where it came
   from. Returns 1 for a hit it stands, -1 when the damage added up passes the kind's limit or life
   reaches 0, else 0. With -1 it sets flag 8 for a hit from the front or 0x10 for one from behind. */
s32 Actor43_damage_take(u8 *actor) {
    s8 hit = 0;
    s32 limit = Actor_param_tbl[actor[2]][9];
    u8 *work = actor + 0x348;
    s32 damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            *(u16 *)(actor + 0x35A) += damage;
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) < 0) {
                *(u16 *)(actor + 0x6E) = 0;
            }
            *(s32 *)(actor + 0x354) = Hit_side_calc(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
            *(u16 *)(actor + 0x15E) = 0x7FFF;
            if (*(u16 *)(actor + 0x35A) > limit || *(s16 *)(actor + 0x6E) == 0) {
                hit = -1;
                *(u16 *)(actor + 0x35A) = 0;
                Sound_call2(0xA2, actor + 0x14);
                if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
                    *(u16 *)(actor + 0x348) |= 0x10;
                } else {
                    *(u16 *)(actor + 0x348) |= 8;
                }
            } else {
                hit = 1;
                Sound_call2(0xA0, actor + 0x14);
            }
            if (*(s32 *)(work + 0xC) & 0xFFFF0000) {
                *(s32 *)(work + 0xC) += 0x800;
            }
            *(s32 *)(work + 0xC) = *(u16 *)(work + 0xC);
        }
    }
    return hit;
}

/* Takes hits on the front hit sphere; life is not reduced. Returns -1 when the added damage passes
   the kind's guard limit or the hit has bit 0x20000000; else pushes the actor back and returns 1.
   Returns 0 with no hit. */
s8 Actor43_guard_hit_take(u8 *actor) {
    u8 limit = Actor_param_tbl[actor[2]][0xA];
    s8 hit = 0;
    s32 damage = *(s32 *)(actor + 0x378) & 0xFFFFFF;

    if (damage != 0 && (*(s32 *)(actor + 0x378) & 0x38000000)) {
        *(u16 *)(actor + 0x35E) += damage;
        *(s32 *)(actor + 0x354) = Hit_side_calc(actor + 0x14, actor + 0x380, *(s16 *)(actor + 0x56), 0);
        if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
            *(s32 *)(actor + 0x354) += 0x800;
        }
        *(s32 *)(actor + 0x354) = *(u16 *)(actor + 0x354);
        if (*(s16 *)(actor + 0x35E) > limit || (*(s32 *)(actor + 0x378) & 0x20000000)) {
            hit = -1;
            *(s16 *)(actor + 0x35E) = 0;
        } else {
            hit = 1;
            *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
            *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
        }
        Sound_call2(0xA3, actor + 0x14);
    }
    return hit;
}

extern s32 (*Actor62_mode_tbl[])();

/* Keeps the last pose, runs the mode, steps the animation (not on the first frame), queues
 * the shadow and, except in mode 7, the solid-object test. In mode 1 keeps a point 0x1E
 * above itself; clears a hit word every frame. */
void Actor62_main(UpdateActor *actor) {
    u8 *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    M2C_FIELD(actor, u8 *, 0xAD) = M2C_FIELD(actor, u8 *, 0xAC);
    Actor62_mode_tbl[actor->routine](actor);
    state = (u8 *)actor + 0x348;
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
        M2C_FIELD(state, ActorVector *, 0x14) = actor->pos;
        M2C_FIELD(state, u16 *, 0x16) -= 0x1E;
    }
    M2C_FIELD(state, s32 *, 0xC) = 0;
}

extern u8 D_801185B0[];
extern u8 D_801185BC[];
extern u16 Actor62_scale_tbl[];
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
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x15C) = Actor62_scale_tbl[*(s8 *)(actor + 0xE)];
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(void **)(actor + 0x78) = D_801185BC;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
    *(Bytes8_8010876C *)(actor + 0x36C) = *(Bytes8_8010876C *)(actor + 0x14);
    *(void **)(actor + 0x10) = D_801185B0;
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

RODATA_FILE(02);
void Sce_karma_add();
s32 Actor62_talk_try();
s32 Actor62_player_block_try();
s32 Obj_map_collide();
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

/* Mode 1: walks about, faster while the player is within 300, and heads home when farther than byte 0xD
   allows. Steps 2 and 3 pause; 10, 11 and 15 go home; 20 turns about. A hit goes to mode 6, being
   examined to mode 4.
   The countdown at the end of steps 3 and 15 is written twice for the match: the compiler folds the two
   copies into the later one. A shared copy or a third one in step 2 changes the bytes. */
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

s32 Camera_in_move();
s32 MojiTaskExec2(s32, s32);
s32 Camera_shot_end();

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
} Actor_8010F060;

typedef struct {
    u8 flags;
    u8 pad1[0xBC];
    u8 hold;
} Player_8010F060;

/* Mode 4, talk: shows the message numbered by byte 0xC, waits for it to close, then ends the
 * camera shot and gives the player control back before going to play. In stage 0x12, message 0,
 * when the low byte of Moji_flag is then 0, it takes steps 20 to 22 instead: the actor is hidden,
 * story flag 0x238 is set and the actor is freed. */
void Actor62_talk(Actor_8010F060 *actor) {
    s16 turn = 0;
    Player_8010F060 *player = (Player_8010F060 *)&Player_work;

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
/* Mode 5: goes straight back to play (mode 1, action 0). What sets mode 5 is unknown. */
void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

void Vec_map_reflect();

typedef struct { s16 x, y, z, pad; } Vec16_8010F248;
typedef struct { s32 x, y, z, pad; } Vec32_8010F248;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    s16 drag, x1E, x20;
    u8 pad22[2];
    Vec16_8010F248 start;
} Work_8010F248;

typedef struct {
    u8 pad0[8];
    u8 state, routine, padA, xB;
    u8 padC[8];
    Vec16_8010F248 pos;
    Vec32_8010F248 fixed;
    Vec16_8010F248 prevPos;
    Vec32_8010F248 prevFixed;
    s16 speed, rise, x48;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F248 work;
} Actor_8010F248;

#define SET_ACTION_8010F248(a, n, f) ((void (*)(void *, s32, s32))Obj_anim_set)(a, n, f)

/* Mode 6, hurt: slides along the player's heading at speed 0x200, slowing by 0x18 each frame and
 * bouncing off walls, until the animation ends; then back to play. It is put back where it was
 * last frame when more than 0x1000 from its start point, and does not move at all while bit 25 of
 * the hit word is set. */
void Actor62_hurt(Actor_8010F248 *actor) {
    Work_8010F248 *work = &actor->work;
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
        SET_ACTION_8010F248(actor, 4, 0);
        actor->xB = 0;
        actor->routine++;
    case 1:
        if (work->flags & 0x2000000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            if (actor->action != 0) {
                SET_ACTION_8010F248(actor, 0, 0);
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
            SET_ACTION_8010F248(actor, 0, 0);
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
#undef SET_ACTION_8010F248

s32 Pl_control_take_try();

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
void Actor62_turn_rate_set(u8 *actor, s32 flags) {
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
extern LookTarget_801093EC D_80118D1C;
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
        D_80118D1C.x = *(s16 *)(target + 0x180);
        D_80118D1C.y = *(s16 *)(target + 0x182) - 0x20;
        D_80118D1C.z = *(s16 *)(target + 0x184);
        Camera_shot_start((void *)&D_80118D1C, 0x100, Vec_heading((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Lets the actor fall: adds 4 to the fall speed and moves it down, stopping at the floor. Map hit
 * bit 0x1000 puts it on the floor at once. */
void Actor62_fall_move(u8 *actor, s32 hit) {
    s32 floor = Obj_ground_height_get(actor);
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

extern void (*Big_actor04_mode_tbl[])(UpdateActor *);
void Obj_anim_set_pose(UpdateActor *, s32, s32);
void Obj_anim_step_pose(void *);

/* Entry, once a frame: keeps the last position and angles, puts a new random number at work+2, runs the mode
   routine, animates and builds the model (work+0x38 is put at 0x1F80013C first). While shown it casts a shadow
   (byte 0 bit 1) and, with work flag 8, adds a hit sphere whose attack is work+8; hits taken arrive in work+0x14. */
void Big_actor04_main(UpdateActor *actor) {
    u8 *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x4E2) = rand();
    Big_actor04_mode_tbl[actor->routine](actor);
    work = (u8 *)actor + 0x4E0;
    if (actor->prevAction != actor->action) {
        Obj_anim_set_pose(actor, actor->action, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *)0x1F80013C = M2C_FIELD(work, u16 *, 0x38);
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(work, u16 *, 0) & 8)) {
        M2C_FIELD(work, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(work + 0xC, 0x50, 0, 0x8000, actor->x1, work + 0x14, M2C_FIELD(work, u16 *, 8) | 0x05880000, 0x800000, 0);
    }
    M2C_FIELD(work, s32 *, 0x14) = 0;
}

typedef struct { u8 b[16]; } Row8010A844;
typedef struct { s32 p[5]; s32 a, b; } Z8010A844;
extern u8 Big_actor04_body_box[];
/* Mode 0: model, scale, sight probe and life (16 times byte 8 of the parameter row of this kind and byte 0xD).
   With variant bits 0-6 clear it starts on the ceiling in action 1, otherwise on the floor in action 0.
   work+0x1A, kept at 0x51C, is the story flag that actions 0 and 1 and the play routine test. */
void Big_actor04_init(u8 *work) {

    work[0] |= 2;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x4E0) = 0x2E;
    *(s32 *)(work + 0x4E4) = 0;
    *(s32 *)(work + 0x4E8) = 0;
    ((Z8010A844 *)(work + 0x4E0))->a = 0;
    ((Z8010A844 *)(work + 0x4E0))->b = 0;
    Sight_probe_init(work + 0x504, ((Row8010A844 **)Big_actor_param_tbl)[work[2]][*(s8 *)(work + 0xD)].b[0xF], -0x60);
    *(s32 *)(work + 0x514) = 0;
    *(s32 *)(work + 0x518) = 0;
    *(u16 *)(work + 0x51C) = *(u16 *)(work + 0x1A);
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) =
        ((Row8010A844 **)Big_actor_param_tbl)[work[2]][*(s8 *)(work + 0xD)].b[8] * 16;
    *(u8 **)(work + 0x78) = Big_actor04_body_box;
    *(s32 *)(work + 0x10) = 0;
    if ((work[3] & 0x7F) == 0) {
        s16 y = Obj_ceiling_get(work);
        *(s16 *)(work + 0x51E) = y;
        *(s16 *)(work + 0x16) = y;
        *(s32 *)(work + 0x20) = y << 16;
        work[8] = 1;
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 1, 0);
    } else {
        s16 y = Obj_ground_height_get(work);
        *(s16 *)(work + 0x51E) = y;
        *(s16 *)(work + 0x16) = y;
        *(s32 *)(work + 0x20) = y << 16;
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
    }
    *(s16 *)(work + 0x15E) = 0x4210;
}

RODATA_FILE(03);
s32 Big_actor04_patrol_pick(u8 *work);
s32 Big_actor04_damage_take(void *arg);
void Obj_drops_row_spawn(void *, void *, s32);

typedef struct {
    s16 x, y, z, w;
} Vec_80111B50;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x24 - 0xC];
    u8 sight[0x10];
    s16 wait;
    s16 total;
    u8 pad38[4];
    u16 hurtFlag;
} Work_80111B50;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[0x34];
    Vec_80111B50 pos;
} Effect_80111B50;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    u8 padC;
    s8 variant;
    u8 padE[6];
    Vec_80111B50 pos;
    u8 pad1C[0x6E - 0x1C];
    s16 life;
    u8 pad70[0x4E0 - 0x70];
    Work_80111B50 work;
} Actor_80111B50;

/* Mode 1: looks for the player, takes damage, runs the action and, when it reports done,
 * picks the next; after actions 6 to 8 with no life left it blasts and leaves pickups. It
 * also turns back an actor that leaves its box, but only when the stage number is 0. */
void Big_actor04_play(Actor_80111B50 *actor) {
    extern void (*Big_actor04_act_tbl[])();
    extern s16 D_80118618, D_8011861A, D_8011861C, D_8011861E;
    Work_80111B50 *work = &actor->work;
    Effect_80111B50 *effect;
    u32 x;
    u32 z;

    if ((work->flags & 0x20) && ((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= ~0x10;
    }
    if ((work->flags & 2) && ((actor->kind & 0x80) || ((s32 (*)(s32))Sce_flag_test)(work->hurtFlag) != 0)) {
        ((s32 (*)(void *))Big_actor04_damage_take)(actor);
    }
    if (*(s8 *)&Game_stage_no == 0) {
        x = actor->pos.x - D_80118618;
        z = actor->pos.z - D_8011861A;
        if (!(work->flags & 0x40) && actor->life > 0 && (x >= D_8011861C || z >= D_8011861E)) {
            actor->routine = 0xB;
            actor->stage = 0;
            work->flags |= 0x40;
        }
    }
    Big_actor04_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 4:
            if (work->flags & 0x10) {
                actor->routine = 5;
            } else {
                actor->routine = 0xA;
            }
            break;
        case 11:
            actor->routine = 1;
            break;
        case 0:
        case 10:
            if (work->flags & 0x10) {
                actor->routine = 5;
            } else {
                actor->routine = 0;
            }
            break;
        case 6:
        case 7:
        case 8:
            if (actor->life > 0) {
                actor->routine = 5;
            } else {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect != 0) {
                    effect->kind = 5;
                    effect->size = 0x80;
                    effect->look = 0x40;
                    effect->pos = actor->pos;
                }
                ((void (*)(void *))Big_actor_free)(actor);
                ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->pos, actor->variant);
                ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->pos);
            }
            break;
        case 5:
            actor->routine = 3;
            break;
        default:
            if (work->flags & 0x10) {
                actor->routine = 3;
            } else {
                ((s32 (*)(void *))Big_actor04_patrol_pick)(actor);
            }
            break;
        }
        actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->total != 0) {
        work->total--;
    }
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor04_free(void) {
    Big_actor_free();
}

#include "stage_work_10ad08.h"

/* Action 0: waits on the floor. Once enabled (variant bit 7 or its story flag), a hit, or the player coming close
   after 15 frames, starts action 10. Seeing the player marks the action done. */
void Big_actor04_act_wait_floor(u8 *actor) {
    Work10AD08 *work = (Work10AD08 *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        work->x8 = 0;
        work->timer = 0xF;
    case 1:
        if ((actor[3] & 0x80) || Sce_flag_test(work->event)) {
            if (work->hit & 0xFFFFFF) {
                goto hit;
            }
            if (work->timer < 0) {
                if (*(u32 *)(actor + 0x80) <= 0x3BD07) {
                hit:
                    actor[9] = 0xA;
                    *(s16 *)(actor + 0xA) = 0;
                    break;
                }
            } else {
                work->timer--;
            }
            if (work->state & 0x10) {
                work->state |= 1;
            }
        }
        break;
    }
}

typedef struct { u8 pad00[8]; s16 phase; } SwingState8010AE00;

/* Action 1: waits on the ceiling, turning the angle at work+0x38 in bursts of 5 or 10 frames with 8 frame pauses;
   direction and speed come from the random number. Once enabled (variant bit 7 or the story flag at 0x51C) it
   reports done after four bursts, and a hit or a near player starts action 4. */
void Big_actor04_act_wait(u8 *actor) {
    u8 *state = actor + 0x4E0;
    s32 spin;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        spin = *(u16 *)(actor + 0x4E2) & 1;
        *(s16 *)(actor + 0x4E4) = *(s16 *)(actor + 0x4E6) = (8 >> spin) + (2 >> spin);
        *(s16 *)(actor + 0x51A) = ((*(u16 *)(actor + 0x4E2) & 2) ? 0x200 : -0x200) << spin;
        ((SwingState8010AE00 *)state)->phase = 0;
    case 1:
        if ((s16)--*(u16 *)(state + 4) <= 0) {
            actor[0xA] = 2;
            actor[0xB]++;
            *(s16 *)(state + 4) = 8;
        }
        *(u16 *)(state + 0x38) = (*(u16 *)(state + 0x38) + *(u16 *)(state + 0x3A)) & 0xFFF;
        break;
    case 2:
        if ((s16)--*(u16 *)(actor + 0x4E4) < 0) {
            if (actor[0xB] >= 4 && ((actor[3] & 0x80) || Sce_flag_test(*(u16 *)(actor + 0x51C)))) {
                *(u16 *)(actor + 0x4E0) |= 1;
            }
            actor[0xA] = 1;
            *(u16 *)(state + 4) = *(u16 *)(state + 6);
        }
        break;
    }
    if (((actor[3] & 0x80) || Sce_flag_test(*(u16 *)(state + 0x3C))) &&
        (*(u32 *)(actor + 0x80) <= 0x1FFFF || (*(s32 *)(state + 0x14) & 0xFFFFFF))) {
        actor[9] = 4;
        *(u16 *)(actor + 0xA) = 0;
        actor[0xAC] = actor[0xAD];
        *(u16 *)state &= 0xFFFE;
    }
}

#define ABS8010AFF8(x) ((x) < 0 ? -(x) : (x))

/* Action 2: patrol walk on the ceiling for up to 90 frames, turning by the rate at 0x66. Turns around at a wall
   and steps back when the height changes by more than 0x20. A hit or a near player starts action 4. */
void Big_actor04_act_walk(u8 *actor) {
    u8 *sub = actor + 0x4E0;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        *(s16 *) (actor + 0x4E4) = 0x5A;
        *(s16 *) (actor + 0x4E8) = 0;
    case 1:
        if (*(u32 *) (actor + 0x80) <= 0x1FFFF || (*(u32 *) (sub + 0x14) & 0xFFFFFF)) {
            actor[9] = 4;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        if ((s16) --*(u16 *) (sub + 4) <= 0) {
            *(u16 *) sub |= 1;
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x70, 0, 0);
        if (Obj_map_collide(actor) & 0xF00) {
            *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x800) & 0xFFF;
        }
        if (ABS8010AFF8(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x800) & 0xFFF;
        }
        if (*(s8 *) (actor + 0xA6)) {
            Sound_call2(0xD5, actor + 0x14);
        }
        break;
    }
}

/* Action 3: chases the player, firing shot 0x06 in bursts. Goes to action 4 when near, to
 * action 9 on a wall, ends when the player is lost, and undoes a step that changes its
 * height by more than 0x20. */
void Big_actor04_act_chase(u8 *actor) {
    extern struct PL_WORK2 Player_work;
    extern u8 **Big_actor_param_tbl;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    u8 *state = actor + 0x4E0;
    u8 *player = (u8 *)&Player_work;
    s8 *shot;
    s16 turn;
    s32 flags;
    s32 y;
    s32 home;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xB] = 0;
        actor[0xAC] = 4;
        *(s16 *)(state + 8) = 0;
    case 1:
        if (!(*(u16 *)state & 0x10)) {
            actor[0xAC] = actor[0xAD];
            *(u16 *)state |= 1;
            break;
        }
        if (*(s16 *)(state + 0x34) == 0 && *(u32 *)(actor + 0x80) <= 0x1FFFFF) {
            shot = Shot_alloc();
            if (shot != NULL) {
                shot[0] = 1;
                shot[2] = 6;
                *(HomeShortVec *)(shot + 0x14) = *(HomeShortVec *)(actor + 0x180);
                *(u16 *)(shot + 0x16) += 0x60;
                *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                *(s16 *)(shot + 0x64) = *(u16 *)(state + 2) & 0xFFF;
                *(s32 *)(shot + 0x9C) = 0;
                *(s32 *)(shot + 0xA0) = 0;
                Sound_call2(0xB2, actor + 0x14);
            }
            if (actor[0xB] < Big_actor_param_tbl[actor[2]][*(s8 *)(actor + 0xD) * 0x10 + 0xB]) {
                actor[0xB]++;
                *(s16 *)(state + 0x34) = 0x1E;
            } else {
                actor[0xB] = 0;
                *(s16 *)(state + 0x34) = 0x78;
            }
        } else if (*(s16 *)(state + 0x36) == 0 && *(u32 *)(actor + 0x80) <= 0x1FFFF) {
            actor[9] = 4;
            *(s16 *)(actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x20);
        *(s16 *)(actor + 0x66) = turn;
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x100, 0, 0);
        flags = Obj_map_collide(actor);
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0xD5, actor + 0x14);
        }
        if (flags & 0xF00) {
            actor[9] = 9;
            *(s16 *)(actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        y = *(s16 *)(actor + 0x16);
        home = *(s16 *)(actor + 0x2E);
        if (y - home >= 0 ? y - home > 0x20 : home - y > 0x20) {
            *(HomeShortVec *)(actor + 0x14) = *(HomeShortVec *)(actor + 0x2C);
            *(HomeLongVec *)(actor + 0x1C) = *(HomeLongVec *)(actor + 0x34);
        }
        break;
    }
}

typedef struct {
    s16 flags;
    s16 pad2;
    s16 timer;
    s16 pad6;
    u16 radius;
    u8 padA[0x36 - 0xA];
    s16 delay;
    u8 pad38[0x3E - 0x38];
    s16 groundY;
} LeapWork_8010B4B0;

/* Action 4: drop attack. After 20 frames lets go of the ceiling and falls to the floor, waits, sets the 120 frame
   drop wait and reports done. The hit sphere gets its attack (work+8, called radius here) from byte 0xA of the
   parameter row. */
void Big_actor04_act_drop(void *arg) {
    u8 *actor = arg;
    LeapWork_8010B4B0 *work = (LeapWork_8010B4B0 *)(actor + 0x4E0);
    s32 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 6;
        *(s16 *)(actor + 0x4E) = *(s16 *)(actor + 0x46) = 0x100;
        work->timer = 0x14;
        work->radius = ((u8 **)Big_actor_param_tbl)[actor[2]][(*(s8 *)(actor + 0xD) << 4) + 0xA];
        work->groundY = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    case 1:
        if (--work->timer < 0) {
            actor[0xA] = 2;
            actor[0xAC] = 7;
            *(u16 *)(actor + 0x16) += 0xC8;
            *(u16 *)(actor + 0x182) += 0xC8;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        }
        break;
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, *(s16 *)(actor + 0x46), 0);
        height = *(s16 *)(actor + 0x16);
        *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x182) + (*(s16 *)(actor + 0x46) >> 4);
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        {
            s32 hit = ((s32 (*)(void *))Obj_map_collide)(actor);

            *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
            if ((hit & 0x1000) || height >= work->groundY) {
                u16 ground = work->groundY;

                actor[0xA] = 3;
                actor[0xAC] = 8;
                *(u16 *)(actor + 0x16) = ground;
                *(s32 *)(actor + 0x20) = ground << 16;
                work->timer = 3;
                ((void (*)(s32, void *))Sound_call2)(0xD3, actor + 0x14);
            } else {
                *(s16 *)(actor + 0x16) = height;
                *(s32 *)(actor + 0x20) = height << 16;
                break;
            }
        }
    case 3:
        if (--work->timer < 0) {
            actor[0xA] = 4;
            work->timer = 0x19;
        } else {
            break;
        }
    case 4:
        if (--work->timer < 0) {
            work->delay = 0x78;
            work->flags |= 1;
        }
        break;
    }
}

s32 Obj_ceiling_get(void *);

/* Action 5: jumps from the floor back up to the ceiling, with the hit sphere's attack set to 0; 45 frames after
   arriving reports done. */
void Big_actor04_act_jump(u8 *work) {
    s32 height;
    u8 *part = work + 0x4E0;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 0xA;
        *(s16 *)(work + 0x4E) = *(s16 *)(work + 0x46) = -0x100;
        *(s16 *)(work + 0x4E4) = 0xA;
        *(s16 *)(work + 0x4E8) = 0;
        *(s16 *)(work + 0x51E) = Obj_ceiling_get(work);
    case 1:
        if (--*(s16 *)(part + 4) <= 0) {
            work[0xA] = 2;
            work[0xAC] = 0xB;
            *(u16 *)(work + 0x16) -= 0x15E;
            *(u16 *)(work + 0x182) -= 0x15E;
            *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
            Sound_call2(0xD1, work + 0x14);
        }
        break;
    case 2:
        Obj_move_by_heading(work, 0, *(s16 *)(work + 0x46), 0);
        height = *(s16 *)(work + 0x16);
        *(u16 *)(work + 0x16) = *(u16 *)(work + 0x182) - (*(s16 *)(work + 0x46) >> 4);
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        {
            s32 flags = Obj_map_collide(work);

            *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
            if ((flags & 0x2000) || *(s16 *)(work + 0x51E) >= height) {
                work[0xA] = 3;
                work[0xAC] = 0xC;
                *(s16 *)(work + 0x4E4) = 0x2D;
                *(u16 *)(work + 0x16) = *(u16 *)(work + 0x51E);
                *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
                Sound_call2(0xD2, work + 0x14);
            } else {
                *(s16 *)(work + 0x16) = height;
                *(s32 *)(work + 0x20) = height << 16;
                break;
            }
        }
    case 3:
        if (*(s8 *)(work + 0xA6)) {
            Sound_call2(0xD4, work + 0x14);
        }
        if (--*(s16 *)(part + 4) < 0) {
            *(u16 *)part |= 1;
        }
        break;
    }
}

#include "stage_w3_timer.h"

/* Action 6: hurt on the floor: animations 0xE, 0x10 and 0x13 in turn. With no life left it stops after 0x10.
   Clears work flag 4 so that it cannot be staggered again until it reports done. */
void Big_actor04_act_hurt(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xE;
        timer->time = 3;
        timer->step = 0;
        timer->flags &= 0xFFFB;
    case 1:
        if (--timer->time >= 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 0x10;
        timer->time = 0x11;
    case 2:
        if (--timer->time >= 0) {
            break;
        }
        if (*(s16 *)(actor + 0x6E) > 0) {
            actor[0xA] = 3;
            actor[0xAC] = 0x13;
            timer->time = 0x13;
        }
    case 3:
        if (--timer->time < 0) {
            timer->flags |= 5;
        }
        break;
    }
}

/* Action 7: hurt on the ceiling: lets go and falls to the floor. With life left it then plays two more
   animations before it reports done, without life it reports done on landing. */
void Big_actor04_act_hurt_fall(void *arg) {
    u8 *work = arg;
    u8 *part = work + 0x4E0;
    s32 height;
    s32 flags;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 0xF;
        *(s16 *)(work + 0x4E) = *(s16 *)(work + 0x46) = 0x100;
        *(s16 *)(part + 4) = 3;
        *(s16 *)(part + 8) = 0;
        *(u16 *)part &= 0xFFFB;
        *(s16 *)(part + 0x3E) = ((s32 (*)(void *))Obj_ground_height_get)(work);
    case 1:
        if (--*(s16 *)(part + 4) < 0) {
            work[0xA] = 2;
            work[0xAC] = 0x11;
            *(u16 *)(work + 0x16) += 0xC8;
            *(u16 *)(work + 0x182) += 0xC8;
            *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        } else {
            break;
        }
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(work, 0, *(s16 *)(work + 0x46), 0);
        height = *(s16 *)(work + 0x16);
        *(u16 *)(work + 0x16) = *(u16 *)(work + 0x182) + (*(s16 *)(work + 0x46) >> 4);
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        flags = ((s32 (*)(void *))Obj_map_collide)(work);
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
        if ((flags & 0x1000) || height >= *(s16 *)(part + 0x3E)) {
            *(u16 *)(work + 0x16) = *(u16 *)(part + 0x3E);
            *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
            if (*(s16 *)(work + 0x6E) <= 0) {
                *(u16 *)part |= 5;
                ((void (*)(s32, void *))Sound_call2)(0xD3, work + 0x14);
                break;
            }
            work[0xA] = 3;
            work[0xAC] = 0x10;
            *(s16 *)(part + 4) = 0x11;
        } else {
            *(s16 *)(work + 0x16) = height;
            *(s32 *)(work + 0x20) = height << 16;
            break;
        }
    case 3:
        if (--*(s16 *)(part + 4) < 0) {
            work[0xA] = 4;
            work[0xAC] = 0x13;
            *(s16 *)(part + 4) = 0x13;
        } else {
            break;
        }
    case 4:
        if (--*(s16 *)(part + 4) < 0) {
            *(u16 *)part |= 5;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    s16 pad2;
    s16 timer;
    s16 pad6;
    s16 count;
    u8 padA[0x3E - 0xA];
    s16 groundY;
} DropWork_8010BBF4;

/* Action 8: hurt, thrown up: goes up and back down for 9 frames (or until the ceiling), falls to the floor, then
   ends like action 7. No code of this object was seen to choose it. */
void Big_actor04_act_hurt_toss(void *arg) {
    u8 *actor = arg;
    DropWork_8010BBF4 *work = (DropWork_8010BBF4 *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x12;
        work->timer = 9;
        work->count = 0;
        work->flags &= 0xFFFB;
        work->groundY = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    case 1:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x46) = 4 - work->timer;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, *(s16 *)(actor + 0x46) << 7, 0);
            if (!(((s32 (*)(void *))Obj_map_collide)(actor) & 0x2000)) {
                break;
            }
        }
        actor[0xA] = 2;
        actor[0xAC] = 0x11;
        *(s16 *)(actor + 0x4E) = *(s16 *)(actor + 0x46) = 0x100;
    case 2: {
        s32 hit;

        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, *(s16 *)(actor + 0x46), 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        if (!(hit & 0x1000) && *(s16 *)(actor + 0x16) < work->groundY) {
            break;
        }
        *(u16 *)(actor + 0x16) = work->groundY;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            *(u16 *)(actor + 0x182) = *(u16 *)(actor + 0x16);
            work->flags |= 5;
            ((void (*)(s32, void *))Sound_call2)(0xD3, actor + 0x14);
            break;
        }
        actor[0xA] = 3;
        actor[0xAC] = 0x10;
        work->timer = 0x11;
    }
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor[0xA] = 4;
        actor[0xAC] = 0x13;
        work->timer = 0x13;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 5;
        }
        break;
    }
}

/* Action 9: turns to where the player was at the start, over 16 frames. */
void Big_actor04_act_turn(u8 *actor) {
    u8 *state = actor + 0x4E0;
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *)(actor + 0x66) = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) >> 4;
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        if (--*(s16 *)(state + 4) <= 0) {
            *(u16 *)state |= 1;
        }
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + *(u16 *)(actor + 0x66)) & 0xFFF;
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0xD5, actor + 0x14);
        }
        break;
    }
}

/* Action 10: hops, turning toward where the player was, lands on the floor height noted at
 * take-off and waits 13 frames. */
void Big_actor04_act_hop_turn(u8 *actor) {
    u8 *state = actor + 0x4E0;
    u8 *player = (u8 *)&Player_work;
    u16 floor_y;
    u8 *pos;

    switch (actor[0xA]) {
    case 0:
        pos = actor + 0x14;
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x66) = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, player + 0x14, *(s16 *)(actor + 0x56), 0x800) >> 4;
        *(s16 *)(actor + 0x46) = -0x200;
        *(s16 *)(actor + 0x4E) = 0x40;
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
        Sound_call2(0xD1, pos);
        *(s16 *)(actor + 0x51E) = Obj_ground_height_get(actor);
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + *(u16 *)(actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46), 0);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        if (!(Obj_map_collide((UpdateActor *)actor) & 0x1000) && *(s16 *)(actor + 0x16) < *(s16 *)(state + 0x3E)) {
            break;
        }
        floor_y = *(u16 *)(state + 0x3E);
        actor[0xA] = 2;
        actor[0xAC] = 8;
        *(u16 *)(actor + 0x16) = floor_y;
        *(s32 *)(actor + 0x20) = floor_y << 16;
        *(s16 *)(state + 4) = 0xD;
        Sound_call2(0xD3, actor + 0x14);
    case 2:
        if (--*(s16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

#include "stage_walk_box.h"

extern WalkBox Big_actor04_return_box;
extern WalkPoint Big_actor04_return_point;

/* Action 11: goes back into its area: turns toward the middle of a box for 16 frames, walks until it is inside the
   box or 300 frames pass, then reports done and clears work flag 0x40. */
void Big_actor04_act_return(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u32 dx;
    u32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        Big_actor04_return_point.x = Big_actor04_return_box.x + (Big_actor04_return_box.width >> 1);
        Big_actor04_return_point.y = 0;
        Big_actor04_return_point.z = Big_actor04_return_box.z + (Big_actor04_return_box.depth >> 1);
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
        *(u16 *)(actor + 0x4E0) &= 0xFFFB;
    case 1:
        if ((s16)--*(u16 *)(sub + 4) >= 0) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Big_actor04_return_point, *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 3;
        *(s16 *)(sub + 8) = 0;
        *(s16 *)(sub + 4) = 0x12C;
    case 2:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Big_actor04_return_point, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x70, 0, 0);
        Obj_map_collide(actor);
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0xD5, actor + 0x14);
        }
        dx = *(s16 *)(actor + 0x14) - Big_actor04_return_box.x;
        dz = *(s16 *)(actor + 0x18) - Big_actor04_return_box.z;
        if ((s16)--*(u16 *)(sub + 4) < 0 || (dx < Big_actor04_return_box.width && dz < Big_actor04_return_box.depth)) {
            *(u16 *)sub = (*(u16 *)sub | 5) & 0xFFBF;
        }
        break;
    }
}

extern u8 Big_actor04_patrol_weight_tbl[];

/* Picks the next patrol move with the random number and a table of four weights: walk straight, walk turning one
   way or the other (action 2), or wait (action 1). */
s32 Big_actor04_patrol_pick(u8 *work) {
    u8 *chance = Big_actor04_patrol_weight_tbl;
    s16 sum = 0;
    s16 i;
    s32 roll = *(u16 *)(work + 0x4E2) & 0xF;

    for (i = 0; i < 4; i++, chance++) {
        sum += *chance;
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    switch (i) {
    case 0:
        *(s16 *)(work + 0x66) = 0;
        break;
    case 1:
        *(s16 *)(work + 0x66) = 6;
        break;
    case 2:
        *(s16 *)(work + 0x66) = -6;
        break;
    default:
        work[9] = 1;
        break;
    }
    return 1;
}

#define actor ((Actor_801134E4 *)arg)
/* Takes this frame's damage. Only hits with a bit of 0x38000000 take life, others make the deflect sound. While
   work flag 4 is set damage piles up, and at 16 times byte 9 of the parameter row (at once on death) the actor is
   staggered: hurt action 6 on the floor or 7 on the ceiling. Staggered between the two it blows up and drops its
   pickups even with life left. */
s32 Big_actor04_damage_take(void *arg) {
    typedef struct { s16 x, y, z, w; } Vec_801134E4;
    typedef struct { u8 pad0[9]; u8 limit; u8 padA[6]; } Level_801134E4;
    typedef struct { u16 flags; u8 pad2[8]; s16 total; u8 padC[8]; u32 damage; } Work_801134E4;
    typedef struct {
        u8 pad0[2];
        u8 type;
        u8 pad3[6];
        u8 routine;
        u16 step;
        u8 padC;
        s8 level;
        u8 padE[6];
        Vec_801134E4 pos;
        u8 pad1C[0x52];
        s16 life;
        u8 pad70[0x42];
        s16 lastLife;
        u8 padB4[0xAA];
        u16 color;
        u8 pad160[0x380];
        Work_801134E4 work;
    } Actor_801134E4;
    typedef struct { u8 flags; u8 pad1; u8 type; u8 kind; u8 pad4[0x34]; Vec_801134E4 pos; } Effect_801134E4;
    Work_801134E4 *work = &actor->work;
    Effect_801134E4 *effect;
    s32 damage;

    damage = work->damage & 0xFFFFFF;
    if (damage != 0) {
        if (work->damage & 0x38000000) {
            actor->lastLife = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 4;
                damage = (*(Level_801134E4 ***)&Big_actor_param_tbl)[actor->type][actor->level].limit << 4;
            }
            if (work->flags & 4) {
                work->total += damage;
                if (work->total < (*(Level_801134E4 ***)&Big_actor_param_tbl)[actor->type][actor->level].limit << 4) {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else {
                    ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                    switch (actor->routine) {
                    case 4:
                    case 5:
                    case 10:
                        if (actor->pos.y == ((s32 (*)(void *))Obj_ground_height_get)(actor)) {
                    case 0:
                            actor->routine = 6;
                        } else if (actor->pos.y == ((s32 (*)(void *))Obj_ceiling_get)(actor)) {
                    case 1:
                    case 2:
                    case 3:
                    case 9:
                    case 11:
                            actor->routine = 7;
                        } else {
                            effect = ((Effect_801134E4 *(*)(void))Effect_alloc)();
                            if (effect != 0) {
                                effect->flags = 5;
                                effect->type = 0x80;
                                effect->kind = 0x40;
                                effect->pos = actor->pos;
                            }
                            ((void (*)(void *))Big_actor_free)(actor);
                            ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->pos, actor->level);
                            ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->pos);
                        }
                        break;
                    }
                    actor->step = 0;
                    work->total = 0;
                }
            } else {
                if (work->total >= (*(Level_801134E4 ***)&Big_actor_param_tbl)[actor->type][actor->level].limit << 4) {
                    ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                } else {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                }
            }
            actor->color = 0x7FFF;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0xA3, &actor->pos);
        }
    }
    return 1;
}
#undef actor

typedef struct {
    void *data;  /* 0x0 */
    s32 unk4;
    u8 step;     /* 0x8 */
    s8 current;  /* 0x9 */
    u8 wait;     /* 0xA */
} SequenceReader;

extern void *Scene38_face_a_tbl[];
extern SequenceReader D_80118D38;

/* Starts script `index` of the first face picture track. */
void Scene38_face_a_set(s32 index) {
    D_80118D38.wait = 0;
    D_80118D38.step = 0;
    D_80118D38.current = -1;
    D_80118D38.data = Scene38_face_a_tbl[index];
}

#include "stage_sequence_pair.h"

extern void *Scene38_face_b_tbl[];

/* Starts script `index` of the second face picture track of scene 0x38. */
void Scene38_face_b_set(s32 index) {
    SequencePair *pair = (SequencePair *)&D_80118D38;

    pair->cursor[1].wait = 0;
    pair->cursor[1].step = 0;
    pair->cursor[1].current = -1;
    pair->data[1] = Scene38_face_b_tbl[index];
}

#include "stage_face_pair.h"
extern FacePair Scene38_face_work;
/* Steps both face scripts and puts their pictures on the player. A script holds on its last
 * picture at 0x7E and starts over at 0x7F. */
void Scene38_face_step(void) {
    u8 *player = (u8 *) &Player_work;
    FacePair *face = &Scene38_face_work;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
}

/* Does nothing. */
void func_801138B8(EVE_WORK *work) {
}

/* Cue routine: on frame 1 of the cue (the first is 0) notes the player's two weapon numbers, clears them
 * and sets the placed animation 0x81. */
void Scene38_weapons_stow_cue(u8 *scene) {
    extern u8 Player_weapon_right_no, D_800B5321, Player_place_anim, Scene38_weapon_right_save, Scene38_weapon_left_save;
    u8 right, left;

    if (*(s32 *)(scene + 0x10) == 1) {
        right = Player_weapon_right_no;
        left = D_800B5321;
        Player_place_anim = 0x81;
        D_800B5321 = 0;
        Player_weapon_right_no = 0;
        Scene38_weapon_right_save = right;
        Scene38_weapon_left_save = left;
    }
}

extern s8 Player_place_anim;

/* Cue routine: on frame 1 of the cue sets the placed animation 0x82 and starts both face scripts; steps
 * them every frame, on frame 0 too, before they are started. */
void Scene38_face_cue(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        *(u8 *)&Player_place_anim = 0x82;
        Scene38_face_a_set(0);
        Scene38_face_b_set(0);
    }
    Scene38_face_step();
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK Scene38_camera_script;
extern M2C_UNK Scene38_cue_tbl;

/* Starts scene 0x38's camera script and cue list. */
void Scene38_cue_start(void *scene) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &Scene38_camera_script;
    M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene38_cue_tbl;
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

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void func_801139A8(ENTITY_WORK *work) {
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
} Scene_801139E8;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0xB3];
    u8 modes;
    u8 padBE[0xB2];
    u8 weapon;
    u8 ammo;
    u8 pad172[0x2B6];
    s32 fixed[4];
    s16 pos[4];
    s16 turn[4];
} Player_801139E8;

/* Scene 0x38: places the player, starts an XA sound and the cues. At their end or on a skip
 * it sets flag 0x21 and changes to stage 0x12 area 0, giving back the weapons the first cue
 * put away. */
void Scene38_main(void *work) {
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern u8 Scene38_weapon_right_save;
    extern u8 Scene38_weapon_left_save;
    void Screen_fade_start();
    void Cd_xa_control();
    void Cd_xa_play();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    void Sce_camera_move();
    void Sce_cue_update();
    void func_801139A8();
    Scene_801139E8 *scene = work;
    Player_801139E8 *player = (Player_801139E8 *)&Player_work;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(&Player_work)) {
            player->state = 3;
            player->step = 1;
            player->fixed[0] = 0x104 << 16;
            player->fixed[1] = -0x61 << 16;
            player->fixed[2] = 0xF0 << 16;
            player->modes |= 0x10;
            Vec_fixed_to_short(player->fixed, player->pos);
            player->turn[0] = 0;
            player->turn[2] = 0;
            player->turn[1] = -0x800;
            scene->step++;
        }
        break;
    case 1:
        scene->step++;
        Cd_xa_play(0x20010020);
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->timer = 5;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 4:
        Screen_fade_start(3);
        Scene38_cue_start(scene);
        scene->step++;
    case 5:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            Sce_flag_on(0x21);
            scene->step = 10;
        }
    case 10:
        func_801139A8(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 10 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x12;
            Area_change_area_no = 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            scene->active = 0;
            player->weapon = Scene38_weapon_right_save;
            player->ammo = Scene38_weapon_left_save;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            Cd_xa_control(0, 1, 0);
            ((void (*)(void *))Pl_control_return)(&Player_work);
            scene->step = 0;
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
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

extern void (**D_80118ABC[])(u8 *);

/* Event work 0x10: runs the routine that its variant and mode pick. */
void Eve_work10_main(u8 *work) {
    D_80118ABC[work[3]][work[8]](work);
}

extern s32 Eve_work10_model_id_tbl[];
extern u8 *Eve_work10_anim_tbl[];
u8 *Model_find(s32);

/* Init of event work 0x10: finds the model of its variant (frees itself if not loaded) and starts
 * the variant's texture animation. */
void Eve_work10_init(u8 *work) {
    u8 *model = Model_find(Eve_work10_model_id_tbl[work[3]]);

    *(u8 **)(work + 0x20) = model;
    if (model == 0) {
        Close_EVE_WORK(work);
        return;
    }
    if (work[3] == 0) {
        work[0xC] = 0;
    } else if (work[3] == 2) {
        work[0xC] = 3;
    } else {
        work[0xC] = 1;
    }
    work[0xD] = 0;
    work[0xE] = Eve_work10_anim_tbl[*(s8 *)(work + 0xC)][0];
    work[8]++;
}

s32 Sce_flag_test(M2C_UNK);

/* Waits for story flag 0x60D, then goes to the next mode (the talk) at step 0. */
void Eve_work10_wait(void *work) {
    if (Sce_flag_test(0x60D) != 0) {
        M2C_FIELD(work, s8 *, 9) = 0;
        M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
    }
}

RODATA_FILE(04);
void Eve_work10_anim_move(u8 *actor);
void Eve_work10_message_show(void);

/* Talk of event work 0x10: takes the player into mode 3, plays texture animation 1, shows a
 * message, plays animation 2, then releases the player, clears flag 0x60D and goes back to
 * waiting. Each animation is followed until its four steps are done. */
void Eve_work10_talk(void *arg) {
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
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->mode = 3;
            player->step = 0;
            player->timer = 0x30;
            player->action = 0;
            work->step++;
        }
        break;
    case 2:
        ((void (*)(void))Eve_work10_message_show)();
        work->step++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->sequence = 2;
            work->frame = 0;
            work->timer = Eve_work10_anim_tbl[work->sequence][0];
            work->step++;
        }
        break;
    case 1:
    case 4:
        ((void (*)(void *))Eve_work10_anim_move)(work);
        if (work->frame == 4) {
            work->step++;
        }
        break;
    case 5:
        ((void (*)(void *))Pl_control_return)(player);
        player->flags |= 2;
        ((void (*)(s32))Sce_flag_off)(0x60D);
        work->sequence = 1;
        work->frame = 0;
        work->timer = Eve_work10_anim_tbl[work->sequence][0];
        work->mode = 1;
        break;
    }
}

#include "stage_st03_panel.h"
extern u8 Eve_work10_quad_group_tbl[];
extern St03PanelRect Eve_work10_uv_tbl[];

/* One frame of the texture animation of event work 0x10: counts down and, at the end of a step,
 * writes the next frame's coordinates into the first quad of its model. A step time of 0 holds,
 * 0xFF loops. Every step is given the time of the script's first step. */
void Eve_work10_anim_move(u8 *work) {
    St03PanelRect rect;
    St03Panel panel;
    u8 *step;

    step = Eve_work10_anim_tbl[*(s8 *)(work + 0xC)] + *(s8 *)(work + 0xD) * 2;
    if (step[0] == 0) {
        return;
    }
    Model_quads_get(&panel, *(void **)(work + 0x20), 0, Eve_work10_quad_group_tbl[work[3]]);
    if (--*(s8 *)(work + 0xE) == 0) {
        step += 2;
        work[0xD]++;
        if (step[0] == 0xFF) {
            work[0xD] = 0;
            step = Eve_work10_anim_tbl[*(s8 *)(work + 0xC)];
        } else if (step[0] == 0) {
            return;
        }
        work[0xE] = Eve_work10_anim_tbl[*(s8 *)(work + 0xC)][0];
    }
    Quad_uv_get(&rect, panel.data, 0);
    rect.b0 = Eve_work10_uv_tbl[((s8 *)step)[1]].b0;
    rect.b1 = Eve_work10_uv_tbl[((s8 *)step)[1]].b1;
    rect.b2 = Eve_work10_uv_tbl[((s8 *)step)[1]].b2;
    rect.b3 = Eve_work10_uv_tbl[((s8 *)step)[1]].b3;
    rect.b4 = Eve_work10_uv_tbl[((s8 *)step)[1]].b4;
    rect.b5 = Eve_work10_uv_tbl[((s8 *)step)[1]].b5;
    rect.b6 = Eve_work10_uv_tbl[((s8 *)step)[1]].b6;
    rect.b7 = Eve_work10_uv_tbl[((s8 *)step)[1]].b7;
    Quad_uv_set(panel.data, 0, &rect);
}

extern u8 D_800C1B88;
u8 Eve_work10_ready_check(void);

/* Shows message 0x22 until the ready test passes. The first time it passes: message 1, sets flags
 * 0x212, 0x235 and 0x7E5 to 0x7E7 and clears the byte at 0x800C1B88. After that: message 2. */
void Eve_work10_message_show(void) {
    if (Eve_work10_ready_check()) {
        if (!Sce_flag_test(0x235)) {
            Talk_start(0, 2, 0, 1);
            Sce_flag_on(0x7E5);
            Sce_flag_on(0x7E6);
            Sce_flag_on(0x7E7);
            Sce_flag_on(0x235);
            Sce_flag_on(0x212);
            D_800C1B88 = 0;
        } else {
            Talk_start(0, 2, 0, 2);
        }
    } else {
        Talk_start(0, 2, 0, 0x22);
    }
}

s32 Map_state_get(s32, s32);

/* True outside stage 0x13 when flags 0x52 and 0x522 are set, 0x214 is clear and blocks 0xFC
 * and 0x120 of area 6 are whole. */
u8 Eve_work10_ready_check(void) {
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

/* Entry: runs the mode routine. */
void Eve_work11_main(u8 *obj) {
    Eve_work11_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80118AED[];
extern u8 D_80118B27[];
extern u8 D_80118B61[];
extern u8 D_80118B9B[];
extern u8 D_80118BD5[];

/* Sets up event work 0x11: finds models 0x130000 and 0x130200 (frees itself if either is missing)
 * and starts five texture animations at their first step. */
void Eve_work11_init(u8 *work) {
    if ((*(u8 **)(work + 0x1C) = Model_find(0x130000)) == 0
        || (*(u8 **)(work + 0x20) = Model_find(0x130200)) == 0) {
        Close_EVE_WORK(work);
        return;
    }
    work[0xD] = 0;
    work[0x10] = 0;
    work[0xF] = 0;
    work[0xE] = 0;
    work[0xC] = 0;
    work[0x11] = D_80118AED[0];
    work[0x12] = D_80118B27[work[0xD] * 2];
    work[0x13] = D_80118B61[work[0xE] * 2];
    work[0x14] = D_80118B9B[work[0xF] * 2];
    work[0x15] = D_80118BD5[work[0x10] * 2];
    work[8]++;
}

#include "stage_st03_track.h"
extern St03TrackStep D_80118AEC[][29];
extern u8 D_80118C10[][4];
extern u8 D_80118C11[][4];
extern u8 D_80118C12[][4];
extern u8 D_80118C13[][4];
extern u8 D_80118C24[];
extern u8 D_80118C2C[];
void Model_quads_get(St03TrackWork *, void *, s32, s32);
void Quad_uv_get(u8 *, void *, s32);
void Quad_uv_set(void *, s32, u8 *);

/* Steps the five texture animations of event work 0x11. Each has its own step table (0xFF loops)
 * and moves one quad's texture 64 across for each frame number. */
void Eve_work11_play(u8 *eve) {
    u8 rect[8];
    St03TrackWork work;
    u8 *track;
    s16 i;

    for (i = 0; i < 5; i++) {
        track = eve + i;
        if (--track[0x11] == 0) {
            if (D_80118AEC[i][++track[0xC]].frame == 0xFF) {
                track[0xC] = 0;
            }
            track[0x11] = D_80118AEC[i][track[0xC]].time;
            Model_quads_get(&work, *(void **)(eve + D_80118C2C[i] * 4 + 0x1C), 0, 2);
            Quad_uv_get(rect, work.data, D_80118C24[i]);
            rect[0] = D_80118C10[i][0] + (D_80118AEC[i][track[0xC]].frame << 6);
            rect[2] = D_80118C11[i][0] + (D_80118AEC[i][track[0xC]].frame << 6);
            rect[4] = D_80118C12[i][0] + (D_80118AEC[i][track[0xC]].frame << 6);
            rect[6] = D_80118C13[i][0] + (D_80118AEC[i][track[0xC]].frame << 6);
            Quad_uv_set(work.data, D_80118C24[i], rect);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work14_main(u8 *obj) {
    Eve_work14_mode_tbl[obj[0x8]](obj);
}

/* Init of event work 0x14: goes straight to mode 1. */
void Eve_work14_init(void *work) {
    *(s8 *)((u8 *)work + 8) = 1;
}

s32 Sce_flag_test(M2C_UNK);

/* Waits for story flag 0x60C, then goes to mode 2 (the healing sequence). */
void Eve_work14_play(void *work) {
    if (Sce_flag_test(0x60C) != 0) {
        M2C_FIELD(work, s8 *, 8) = 2;
        M2C_FIELD(work, s8 *, 9) = 0;
    }
}

extern s32 D_8008CE04;
extern s32 D_8008CE3C;
s32 Sound_call();
s32 Pl_life_add();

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

/* Healing sequence: takes the player into mode 3, shows a message with sound 0x13F, adds the
 * player's maximum life to the life (so it is full), shows a second message, then releases the
 * player, clears flag 0x60C and returns to waiting. */
void Eve_work14_heal(void *arg) {
    u8 *actor = arg;
    Player_80114140 *player = (Player_80114140 *)&Player_work;

    switch (actor[9]) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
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
            ((void (*)(s32, s32))Pl_life_add)(player->item, 0);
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
            ((void (*)(void *))Pl_control_return)((void *)&Player_work);
            player->talkTo = 0;
            player->state |= 2;
            actor[8] = 1;
            actor[9] = 0;
            ((void (*)(s32))Sce_flag_off)(0x60C);
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Eve_work18_main(u8 *obj) {
    Eve_work18_mode_tbl[obj[0x8]](obj);
}

typedef struct { u16 x, z; } Place_80114BC8;
extern Place_80114BC8 Eve_work18_place_tbl[];
extern u8 *Eve_work18_enemy_ptr_tbl[];

/* Mode 0: makes the three big actors of kind 0x11, still inactive, and locks exit 0xC. With
 * flag 0x53 set it goes to mode 2 instead. */
void Eve_work18_init(u8 *work) {
    u32 i;
    u8 *enemy;

    if (Sce_flag_test(0x53) != 0) {
        work[8] = 2;
        return;
    }
    Eve_work18_enemy_ptr_tbl[0] = 0;
    Eve_work18_enemy_ptr_tbl[1] = 0;
    Eve_work18_enemy_ptr_tbl[2] = 0;
    for (i = 0; i < 3; i++) {
        enemy = Big_actor_alloc();
        if (enemy != NULL) {
            enemy[0] = 1;
            enemy[2] = 0x11;
            enemy[3] = i;
            enemy[0xC] = 0;
            enemy[0xD] = 0;
            *(s16 *)(enemy + 0x14) = Eve_work18_place_tbl[i].x;
            *(s16 *)(enemy + 0x16) = -1;
            *(s16 *)(enemy + 0x18) = Eve_work18_place_tbl[i].z;
            *(s32 *)(enemy + 0x1C) = *(s16 *)(enemy + 0x14) << 16;
            *(s32 *)(enemy + 0x20) = *(s16 *)(enemy + 0x16) << 16;
            *(s32 *)(enemy + 0x24) = *(s16 *)(enemy + 0x18) << 16;
            *(s16 *)(enemy + 0x54) = 0;
            *(s16 *)(enemy + 0x56) = 0;
            *(s16 *)(enemy + 0x58) = 0;
            Eve_work18_enemy_ptr_tbl[i] = enemy;
        }
    }
    Sce_exit_lock_set(0xC, 1, 3);
    work[8] = 1;
    work[9] = 0;
}

/* Runs the routine for the action byte. */
void Eve_work18_play(u8 *obj) {
    Eve_work18_act_tbl[obj[0x9]](obj);
}

extern u8 Sound_fade_bits;
extern u8 D_800B51B6;
extern u8 Player_mode;
extern u8 Player_action;
extern u16 D_800B5204;
extern u16 D_800B5208;
extern s32 Player_place_x_fixed;
extern s32 Player_place_z_fixed;
extern u16 Player_place_x;
extern u16 Player_place_z;
extern u16 Player_place_rot_x;
extern u16 Player_place_heading;
extern u16 Player_place_rot_z;
s32 Hud_alert_mark_hold();

/* Action 0: when the player is down near the floor and can be stopped, sets flag 0x64B,
 * holds them where they stand and opens message 0x14. */
void Eve_work18_act_player_wait(u8 *work) {
    if ((u16)Player_pos_y > 0xFFD7 && !(D_800B51B6 & 0x40) && Sound_fade_bits == 0
        && ((s32 (*)(void *))Pl_control_take_try)(&Player_work) != 0) {
        Sound_call(0x32, 0, 0);
        Sce_flag_on(0x64B);
        ((void (*)(void))Hud_alert_mark_hold)();
        Player_mode = 3;
        Player_action = 1;
        Player_status_flag |= 0x10;
        Player_place_x = *(u16 *)&Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = *(u16 *)&Player_pos << 16;
        Player_place_y_fixed = Player_pos_y << 16;
        Player_place_z_fixed = Player_pos_z << 16;
        Player_place_rot_x = D_800B5204;
        Player_place_heading = Player_heading;
        Player_place_rot_z = D_800B5208;
        Player_place_anim = 0;
        MojiTaskExec2(0, 0x14);
        work[9]++;
    }
}

extern s32 D_80118C74;
extern s32 D_80118C78;
extern s32 D_80118C7C;
M2C_UNK Hud_bar_color_alloc();

/* Action 1: once the message closes, frees the player, activates the three actors and gives
 * each a panel on the screen, 20 apart. */
void Eve_work18_act_fight_start(u8 *work) {
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Pl_control_return(&Player_work);
        Player_status_flag &= 0xBF;
        Eve_work18_enemy_ptr_tbl[0][0xD] = 1;
        Eve_work18_enemy_ptr_tbl[1][0xD] = 1;
        Eve_work18_enemy_ptr_tbl[2][0xD] = 1;
        Hud_bar_color_alloc(Eve_work18_enemy_ptr_tbl[0], 0, 0, 0x51, D_80118C74);
        Hud_bar_color_alloc(Eve_work18_enemy_ptr_tbl[1], 0, 0x14, 0x51, D_80118C78);
        Hud_bar_color_alloc(Eve_work18_enemy_ptr_tbl[2], 0, 0x28, 0x51, D_80118C7C);
        work[9]++;
    }
}

void Sound_fade_request(s32);
void Hud_alert_mark_off(void);
void Hud_bar_free_all(void);

/* Action 2: once all three have no life left, fades the sound, sets flag 0x53, opens message
 * 0x15, unlocks exit 0xC and empties the panels. */
void Eve_work18_act_clear_wait(u8 *work) {
    s16 life = 0;
    u32 i;

    for (i = 0; i < 3; i++) {
        life |= *(u16 *)(Eve_work18_enemy_ptr_tbl[i] + 0x6E);
    }
    if (life == 0 && Sound_fade_bits == 0) {
        Sound_fade_request(0x10);
        Sce_flag_off(0x64B);
        Sce_flag_on(0x53);
        Hud_alert_mark_off();
        MojiTaskExec2(0, 0x15);
        Sce_exit_lock_set(0xC, 0, 3);
        Hud_bar_free_all();
        work[9]++;
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 Sound_fade_bits;

/* Action 3: once the sound fade is over, calls sound 0x31. Which sound that is is unknown. */
void Eve_work18_act_fade_wait(void *work) {
    if (Sound_fade_bits == 0) {
        Sound_call(0x31, 0, 0);
        M2C_FIELD(work, u8 *, 9) = (u8) (M2C_FIELD(work, u8 *, 9) + 1);
    }
}

/* Action 4: once no message is open, goes to mode 2. */
void Eve_work18_act_talk_wait(u8 *work) {
    if (!(*(s32 *)&Moji_flag & 0x8000000)) {
        work[8] = 2;
    }
}

/* Closes the event work. */
void Eve_work18_free(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

/* Waits for the story flag picked by byte 3, holds the player until no message is open, fades
 * out and changes to stage 0x16: area 2 for variant 0, else area 0. */
void Eve_work1C_main(u8 *work) {
    extern s32 Eve_work1C_flag_tbl[];
    extern s8 Area_change_pos_from_list;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    void Screen_fade_start(s32);
    void Sound_fade_request(s32);
    u8 *status;
    u8 first_variant; /* whether this is the first kind of trigger */

    switch (work[8]) {
    case 0:
        if (Sce_flag_test(Eve_work1C_flag_tbl[work[3]]) != 0) {
            status = &Player_status_flag;
            *status |= 0x40;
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
            first_variant = work[3] == 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            Area_change_area_no = first_variant * 2;
            Close_EVE_WORK(work);
        }
        break;
    }
}

void *Small_obj_alloc_at(s32);
/* Spawns a small object of kind 0 in the highest free slot, then closes itself. */
void Eve_work21_main(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

