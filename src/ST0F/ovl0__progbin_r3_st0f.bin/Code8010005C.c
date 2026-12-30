#include "common.h"
#include "memory_map.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/scene_work.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_anim_actor.h"
#include "auto_draft.h"

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
extern SCE_TBL St0F_area2_phase0_actor_tbl;
extern SCE_TBL St0F_area2_phase1_actor_tbl;
extern SCE_TBL St0F_area2_phase2_actor_tbl;
extern SCE_TBL St0F_area2_phase4_actor_tbl;
extern SCE_TBL St0F_area2_phase6_actor_tbl;
extern SCE_TBL St0F_area2_phase8_actor_tbl;
extern SCE_TBL St0F_area2_phase9_actor_tbl;
extern SCE_TBL St0F_area2_phase10_actor_tbl;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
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

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];
extern u8 Player_weapon_right_no;

/* Points the six kind tables in the scratchpad at this stage's own and takes the weapon off the
 * right arm. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
    Player_weapon_right_no = 0;
}

#include "stage_st0f_tables.h"

extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern u8 Player_weapon_mode[];
extern RectSt0F Map_area_grids[];
extern s32 Stage_obj_list_tbl[];
extern s32 Stage_area_exit_tbl[];
extern LayoutSt0F Stage_area_light_tbl[];
extern EntrySt0F Stage_block_look_tbl[];
extern s32 Stage_area_block_look_index_tbl[];
void Obj_list_create(s32, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void St0F_exit_locks_set(void);

/* Sets up the area: copies its map grid into the scratchpad, takes the weapons off, creates the
 * objects of its placement list, loads its block looks and then sets the exit locks and restarts the area
 * routine. */
void Stage_area_enter(void) {
    s8 *area = &Game_area_no;
    s32 areaNo = *area;
    s32 objList;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = MEM_STAGE_IDX;

    width = Map_area_grids[areaNo].w;
    scratch->width = width;
    height = Map_area_grids[areaNo].h;
    scratch->height = height;
    u = Map_area_grids[areaNo].u;
    scratch->u0 = u;
    v = Map_area_grids[areaNo].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[areaNo].data;
    Player_weapon_mode[0] = 0;
    objList = Stage_obj_list_tbl[areaNo];
    scratch->address = address;
    scratch->image = image;
    scratch->data = Stage_area_exit_tbl[areaNo];
    Obj_list_create(objList, Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area]], &Stage_area_light_tbl[*area]);
    Area_map_set(0);
    St0F_exit_locks_set();
}

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 St0F_exit_no_tbl[];
extern u8 St0F_exit_state_tbl[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Empties the scene actor slots, sets the exit locks from a common list and the list of the
 * story phase, and clears the area routine's step. */
void St0F_exit_locks_set(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(St0F_exit_no_tbl, St0F_exit_state_tbl + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*Stage_area_prep_tbl[])();
extern s32 *Stage_area_phase_tbl[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;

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

extern SCE_TBL St0F_area0_phase0_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area0_phase0_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase0_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

/* Does nothing. */
void St0F_area1_phase0_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase0_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase0_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase0_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase0_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase0_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase1_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase1_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase1_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Does nothing. */
void St0F_area1_phase1_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase1_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase1_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine that does nothing but set the area step to 0xFF. */
void St0F_area3_phase1_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
    case 1:
        work->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase2_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase2_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase2_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Does nothing. */
void St0F_area1_phase2_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase2_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase2_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase2_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase2_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase2_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase2_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase3_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase2_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Does nothing. */
void St0F_area1_phase3_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase3_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase2_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase2_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase3_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase2_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase2_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase4_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase2_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Does nothing. */
void St0F_area1_phase4_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase4_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase4_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase4_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase4_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase4_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase2_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase5_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase2_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Does nothing. */
void St0F_area1_phase5_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase5_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase4_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase4_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase5_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase4_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase6_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase6_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase6_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase6_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase6_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase6_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase6_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase6_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase6_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase7_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase6_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase6_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase6_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase7_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase6_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase8_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase8_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase8_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase8_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase8_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase8_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase8_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase8_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase9_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase9_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase9_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase9_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase9_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase9_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase9_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

extern SCE_TBL St0F_area0_phase10_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xE1. */
void St0F_area0_phase10_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area0_phase10_actor_tbl);
        event->step = 0xE1;
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0F_area2_phase10_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0F_area2_phase10_actor_tbl);
        evp->step = 0xFF;
    }
}

extern SCE_TBL St0F_area3_phase10_actor_tbl;

/* Area routine: spawns its actor table once, then sets the area step to 0xFF. */
void St0F_area3_phase10_run(EVE_WORK *event) {
    switch (event->step) {
    case 0:
    case 1:
        Sce_actor_spawn_table(&St0F_area3_phase10_actor_tbl);
        event->step = 0xFF;
        break;
    }
}

void Sce_flag_on(s32);
s32 Sce_flag_test(s32);
s32 Sce_actor_spawn_unslotted(void *);
extern u8 Sce_area_step;
extern s32 St0F_area0_prep_actor;

/* Area routine run while story flag 0x1FF is clear: on step 0, with flags 0x27 and 0x207 set and
 * 0x545 clear, spawns one actor; then sets 0x1FF. */
s32 St0F_area0_prep_run(void) {
    if ((Sce_area_step == 0) && (Sce_flag_test(0x27) != 0) && (Sce_flag_test(0x207) != 0) && (Sce_flag_test(0x545) == 0)) {
        Sce_actor_spawn_unslotted(&St0F_area0_prep_actor);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

extern u8 Player_status_flag;
extern s32 St0F_area1_prep_extra_actor;
extern s32 St0F_area1_prep_talk_actor;

/* Area routine run while story flag 0x1FF is clear. From story phase 2 it spawns a talking actor,
 * as the reward variant with the pad off when flag 0x212 is set and 0x214 is not (else a second actor may be
 * spawned too), and stays at step 1 without setting 0x1FF. Before phase 2 it only sets 0x1FF. */
s32 St0F_area1_prep_run(SCE_AREA_WORK *work) {
    u8 *spawned;

    switch (work->step) {
    case 0:
        if (Game_story_phase < 2) {
            goto reset;
        }
        spawned = (u8 *)Sce_actor_spawn_unslotted(&St0F_area1_prep_talk_actor);
        work->step++;
        if (Sce_flag_test(0x212) && !Sce_flag_test(0x214)) {
            u8 *flags = &Player_status_flag;

            *flags |= 0x40;
            spawned[3] = 2;
            return 1;
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211) && Sce_flag_test(0x545)) {
            Sce_actor_spawn_unslotted(&St0F_area1_prep_extra_actor);
        }
    case 1:
        return 1;
    case 2:
    default:
    reset:
        work->step = 0;
        Sce_flag_on(0x1FF);
        return 0;
    }
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 St0F_area2_prep_run(void) {
    Sce_flag_on(0x1FF);
    return 0;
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
    if (actor->variant) {
        Obj_model_set((s32)actor, (s32)&actor->variant);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->scale_xy = 0x01D701D7;
        actor->scale_z_color.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->scale_xy = 0x021A021A;
        actor->scale_z_color.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->scale_xy = 0x020001C0;
        actor->scale_z_color.word = 0x180;
    } else {
        actor->scale_xy = 0x02000200;
        actor->scale_z_color.word = 0x200;
    }
    actor->scale_z_color.halves.color = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->heading;
    actor->examine_box = Npc_examine_box;
    actor->pitch = 0;
    actor->roll = 0;
    actor->speed_x = 0;
    actor->speed_z = 0;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->body_box = 0;
    actor->mode = 1;
    actor->step = 0;
    actor->xB = 0;
    actor->act = actor->options & 7;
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
    u8      step;                  /* 0x00A */
    u8      padB[0xE - 0xB];
    u8      param0;                  /* 0x00E placement number that sizes the path, in units of 8 */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     speed_y;                 /* 0x046 */
    s16     speed_z;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      anim_end;                 /* 0x0A7 signed state flag */
    u8      padA8[0x350 - 0xA8];
    s16     turn_rate;                /* 0x350 timer of NPC_WORK; the circuit turns by it */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     back;                /* 0x35C on the way back */
    s16     left;                /* 0x35E frames of the line left */
    s16     side_left;                /* 0x360 */
    s16     reversed;                /* 0x362 */
    s16     turn_target;                /* 0x364 */
    s16     length;                /* 0x366 frames of one side after a turn */
} WORK;

void Actor_free(void);
s16  Angle_turn_step(s16 target, s16 current, s16 step);

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */
typedef struct ACTOR_WORK {
    u8      pad0[0x9];
    u8      act;                  /* 0x009 routine */
    u8      padA[0xC - 0xA];
    u8      voice;                  /* 0x00C */
    u8      options;                  /* 0x00D next-routine; bit 7 = force */
    u8      padE[0x14 - 0xE];
    u16     x;                 /* 0x014 world X */
    u16     y;                 /* 0x016 */
    u16     z;                 /* 0x018 world Z */
    u8      pad1A[0x56 - 0x1A];
    u16     heading;                 /* 0x056 facing angle (12-bit) */
    u8      pad58[0xAC - 0x58];
    u8      anim_no;                 /* 0x0AC requested action id */
    u8      padAD[0x348 - 0xAD];
    u16     talk_flags;                /* 0x348 flag bits */
    u8      talk_saved_anim;                /* 0x34A action id to run on arrival */
    u8      talk_step;                /* 0x34B subtask refcount */
    s16     talk_saved_heading;                /* 0x34C target angle */
    s16     talk_turn_rate;                /* 0x34E turn rate */
} ACTOR_WORK;

typedef struct PL_WORK2 {
    u8      flags;                  /* 0x000 status flag bits */
    u8      pad1[0x9 - 0x1];
    u8      act;                  /* 0x009 routine */
    u8      step;                  /* 0x00A sub-routine */
    u8      padB[0x14 - 0xB];
    u16     x;                 /* 0x014 world X */
    u16     y;
    u16     z;                 /* 0x018 world Z */
} PL_WORK2;
extern PL_WORK2 Player_work;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;

/* A 16.16 vector read as halves, as Vec_offset_by_heading writes it. */
typedef struct {
    s16 x_frac, x, y_frac, y, z_frac, z, w_frac, w;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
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
    npc->u.path.back = 0;
    npc->u.path.length = npc->param0 * 8;
    npc->u.path.left = npc->u.path.length;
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
        actor->step = 1;
        actor->back = 1 - actor->back;
        actor->left = actor->length - actor->left;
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
void Npc_act_patrol_end_gesture(NPC_WORK *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    NPC_STATE *state;

    state = &actor->talk_flags;
    if (actor->anim_end < 0) {
        kind = actor->kind;
        if (kind != 0x49) {
            actor->anim_no = Npc_idle_anim_get(kind);
        }
    }
    timer = (u16)state->timer - 1;
    state->timer = timer;
    if ((timer << 0x10) == 0) {
        kind_now = actor->kind;
        if (kind_now == 0x49) {
            actor->anim_no = 9;
            actor->step = 0xAU;
        } else {
            actor->anim_no = Npc_walk_anim_get(kind_now);
            actor->step++;
        }
        if (state->back != 0) {
            actor->turn_a = (u16) (u16)state->home_heading;
        } else {
            actor->turn_a = (u16) (((u16)state->home_heading + 0x800) & 0xFFF);
        }
        state->left = (u16) (u16)state->length;
    }
}

/* Patrol, step 8: turns to the new direction. After a walk back it is also put at its
 * home point and facing again, so that errors do not build up. */
void Npc_act_patrol_end_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    actor->angle = (actor->angle + turn) & 0xFFF;
    if (turn == 0) {
        actor->step = 1;
        if (actor->back != 0) {
            actor->pos = actor->homePos;
            actor->posFxX = actor->pos.x << 16;
            actor->posFxY = actor->pos.y << 16;
            actor->posFxZ = actor->pos.z << 16;
            actor->angle = actor->homeAngle;
        }
        actor->back = 1 - actor->back;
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
            actor->turn_a = (s16) (((u16)actor->heading + 0x800) & 0xFFF);
            return;
        }
        actor->step = 1;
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
    actor->u.path.length = actor->param0 * 8;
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

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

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
    NPC_STATE *state = &actor->talk_flags;
    s16 turn;

    turn = Angle_turn_step(actor->turn_a, actor->heading, (s8)actor->param1);
    if ((actor->u.path.reversed == 0 && turn < 0) || (actor->u.path.reversed != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        state->back = 1 - (u16)state->back;
        state->side_left = (u16)state->length;
        state->left = 1 - (u16)state->left;
        actor->step = 1;
    } else if (--state->timer != 0) {
        if ((u8)Npc_player_near_ahead_check((void *)actor, 0x40, 0x64)) {
            actor->anim_no = Npc_idle_anim_get(actor->kind);
            state->timer = 0x3C;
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
    s16 turn = Angle_turn_step(actor->turn_target, actor->angle, actor->turn_rate);

    if (turn == 0) {
        if (actor->left != 0) {
            actor->back = 1 - actor->back;
        }
        actor->step = 1;
        actor->reversed = 1 - actor->reversed;
        actor->side_left = actor->length - actor->side_left + 1;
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

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_wander(NPC_WORK *work) {
    Npc_wander_step_tbl[work->step](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void Npc_act_wander_start(StageNpc *npc) {
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    ((NPC_WORK *)npc)->u.wander.reach_x = npc->param0 * 16;
    ((NPC_WORK *)npc)->u.wander.reach_z = npc->param1 * 16;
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

/* Wandering townsperson, running in a circle: moves forward while turning
   0x80 a frame, until the time is up (step 1). With the player just ahead it
   goes to step 6, the half turn; it first stores the step and animation, but
   no step of the wander action reads them back. */
void Npc_act_wander_circle(NPC_WORK *actor) {
    u16 time_left;
    u8 step;

    if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
        step = actor->step;
        actor->step = 6U;
        actor->u.wander.saved_step = (s16) step;
        actor->u.wander.saved_anim = (s16) actor->anim_no;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        return;
    }
    time_left = (u16)actor->timer - 1;
    actor->timer = time_left;
    if ((time_left << 0x10) == 0) {
        actor->step = 1U;
    }
    Obj_move_by_heading((NpcActor *) actor, actor->speed_x, 0, 0);
    actor->heading = (u16) (((u16)actor->heading + 0x80) & 0xFFF);
}

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void Npc_act_wander_turn(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->step = ((NPC_WORK *)actor)->u.wander.next_step;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void Npc_act_wander_half_turn(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = Npc_walk_anim_get(npc->kind);
    ((NPC_WORK *)npc)->u.wander.next_step = 1;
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

    if (!(actor->options & 0x40)) {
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

extern s32 Player_pos;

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

    if (!(actor->options & 0x40)) {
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
void Npc_act_talk_save_open(NPC_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        Talk_start(&work->x, 0xD, 0, work->voice);
        work->talk_step++;
    }
    work->heading = (work->heading + Vec_turn_step(&work->x, &player->x, work->heading, work->talk_turn_rate)) & 0xFFF;
}

extern s32 Player_pos;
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

    if ((turn == 0) || (actor->options & 0x80)) {
        if (Camera_in_move() == 0) {
            player->flags |= 2;
            Player_work.act = 0;
            Player_work.step = 0;
            actor->anim_no = actor->talk_saved_anim;
            actor->talk_flags |= 2;
            actor->act = actor->options & 7;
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
    actor->heading = (actor->heading + Vec_turn_step(&actor->x, &Player_work.x, actor->heading, actor->talk_turn_rate)) & 0xFFF;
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
        actor->act = (s8) (actor->options & 7);
    }
    actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void Npc_talk_try(NPC_WORK *actor) {
    NPC_WORK *work = (u8 *)actor;
    NPC_WORK *examined = (u8 *)Player_examine_obj;
    NPC_STATE *talk_state = &work->talk_flags;

    if (examined == work) {
        if (examined->kind == 0x34) {
            examined->act = 6;
        } else if (examined->kind == 0x11) {
            examined->act = 7;
        } else if (examined->kind == 0x49) {
            examined->act = 8;
        } else {
            examined->act = 4;
        }
        talk_state->talk_step = 0;
        talk_state->talk_flags = (talk_state->talk_flags | 4) & 0xFFFD;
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
    ox = ofs.x;
    oz = ofs.z;
    dx = range + ((u16)actor->x + ox - Player_work.x);
    dz = range + ((u16)actor->z + oz - Player_work.z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

extern void (*Actor13_r3_mode_tbl[])(AnimActor *);

/* Entry, once a frame: keeps the last position and angles, runs the mode (byte 8), queues the
   shadow and steps the animation (not on the first frame). */
void Actor13_r3_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor13_r3_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

void Actor13_r3_talk_init(ACTOR13_R3_WORK *arg0);
s32 Actor13_r3_examine_start(UpdateActor *update);
s32 Actor13_r3_line_pick(void);

/* An actor the player can talk to (mode 0 does everything, by byte 9): sets itself up, waits
 * to be examined, turns to the player and shows a line picked by story flags, then turns back to its own
 * heading, gives control back and waits again. */
void Actor13_r3_talk(UpdateActor *actor) {
    s16 *homeHeading = (s16 *)&actor->state;
    TalkPlayer *player = (TalkPlayer *)&Player_work;
    s16 turn;

    switch (actor->step) {
    case 0:
        Actor13_r3_talk_init((u8 *)actor);
        actor->step++;
        break;
    case 1:
        if (Actor13_r3_examine_start(actor)) {
            actor->step++;
        }
        break;
    case 2:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && !Camera_in_move()) {
            Talk_start(&actor->pos, 3, 0, Actor13_r3_line_pick());
            Obj_anim_set(actor, 8, 0);
            actor->padA[0] = 0;
            actor->step++;
        }
        break;
    case 3:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            actor->step++;
        }
        break;
    case 4:
        turn = Angle_turn_step(*homeHeading, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && !Camera_in_move()) {
            player->xBD &= ~0x40;
            player->flags |= 2;
            actor->step = 1;
        }
        break;
    }
    Obj_solid_add(actor, 1, -1, 0);
}

extern s32 Actor13_r3_talk_examine_box;

/* Sets up the talking actor: turn rate, model, size and colour, height from the floor, animation 0.
 * Keeps the starting heading at 0x348 to turn back to after a talk. */
void Actor13_r3_talk_init(ACTOR13_R3_WORK *actor) {
    s16 floorY;

    actor->turn_rate = 0x80;
    actor->roll = 0;
    actor->pitch = 0;
    actor->flags |= 2;
    actor->home_heading = (u16) (u16)actor->heading;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = (s32) (floorY << 0x10);
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = &Actor13_r3_talk_examine_box;
    Obj_anim_set(actor, 0, 0);
    actor->step = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Stage_examine_camera_pos;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor13_r3_examine_start(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Stage_examine_camera_pos.x = actor->head.x;
        Stage_examine_camera_pos.y = actor->head.y - 0x20;
        Stage_examine_camera_pos.z = actor->head.z;
        Camera_shot_start(&Stage_examine_camera_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Picks the message number from story flags: 0x211 gives 0xA, else 0x545 gives 8, else 0x209
 * gives 7 (and sets 0x20A), else 5. */
s32 Actor13_r3_line_pick(void) {
    s32 message;

    if (Sce_flag_test(0x211)) {
        message = 0xA;
    } else if (Sce_flag_test(0x545)) {
        message = 8;
    } else if (Sce_flag_test(0x209)) {
        message = 7;
        Sce_flag_on(0x20A);
    } else {
        message = 5;
    }
    return message;
}

extern void (*Actor26_r2_type_tbl[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
void Actor26_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor26_r2_type_tbl[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

RODATA_FILE(01);
void Obj_anim_set(void *, s32, s32);

typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 step;
    u8 pad0A[0xA];
    s16 pos[4];
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xC];

    s16 turn;
} Actor_8010506C;
typedef struct {
    u8 state;
    u8 pad01[0x13];
    s16 pos[4];
    u8 pad1C[0xA1];
    u8 flags;
} Player_8010506C;

void Actor26_r2_talk_init();
s32 Actor26_r2_examine_start();
s32 Actor26_r2_line_pick();

/* Person to talk to, step in byte 8: when examined, turns to the player, shows the
 * message picked by the story state, ends the camera shot when the text is over, hands
 * control back and waits to be examined again. */
void Actor_talk_run(void *arg) {
    Actor_8010506C *actor = arg;
    Player_8010506C *player = (Player_8010506C *)&Player_work;

    s16 turn;

    switch (actor->routine) {
    case 0:
        ((void (*)(void *))Actor26_r2_talk_init)(actor);
        actor->routine++;
        break;
    case 1:
        if (((s32 (*)(void *))Actor26_r2_examine_start)(actor)) {
            actor->routine++;
        }
        break;
    case 2:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, player->pos, actor->angle, actor->turn);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            ((s32 (*)(void *, s32, s32, s32))Talk_start)(actor->pos, 3, 0, Actor26_r2_line_pick());
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (*(s8 *)&Talk_work == 0) {
            Camera_shot_end();
            actor->routine++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            player->flags &= ~0x40;
            player->state |= 2;
            actor->routine = 1;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
}

/* Actor variant: waits to be examined, turns to the player and shows message 1; then
 * gives control back, sets byte 3 (the variant) to 0 and sets story flag 0x204. */
void Actor26_r2_greet(void *arg) {
    typedef struct {
        u8 pad0[0x3];
        u8 variant;
        u8 pad4[0x8 - 0x4];
        u8 routine, step;
        u8 padA[0x14 - 0xA];
        s16 pos[4];
        u8 pad1C[0x56 - 0x1C];
        s16 angle;
        u8 pad58[0x64 - 0x58];
        s16 turnRate;
    } Actor_801040E0;
    typedef struct {
        u8 flags;
        u8 pad1[0x14 - 0x1];
        s16 pos[4];
        u8 pad1C[0xBD - 0x1C];
        u8 hold;
    } Player_801040E0;
    Actor_801040E0 *actor = arg;
    Player_801040E0 *player = (Player_801040E0 *)&Player_work;
    s16 turn;

    switch (actor->routine) {
    case 0:
        Actor26_r2_talk_init(actor);
        actor->routine++;
        break;
    case 1:
        if (Actor26_r2_examine_start(actor)) {
            actor->routine++;
        }
        break;
    case 2:
        turn = Vec_turn_step(actor->pos, player->pos, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            Talk_start(actor->pos, 3, 0, 1);
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Camera_shot_end();
            actor->routine++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            player->hold &= 0xBF;
            player->flags |= 2;
            actor->routine = 1;
            actor->variant = 0;
            Sce_flag_on(0x204);
        }
        break;
    }
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
}

typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad01[0xBC];
    /* 0xBD */ u8 hold;
} Player_80104264;

extern s8 Game_exit_item_on;
extern s16 Screen_fade_state;
void Sce_flag_pick_2E0(s32);
void Sce_karma_add(s32);
void Text_arg_money_set(s32);

/* Actor variant that hands out a reward: once no screen fade runs, puts 2000 in the message's
 * money value and shows message 0x21. After it closes: sets flags 0x223, 0x214, 0x24C and 0x2E3, lets the exit
 * item be used, adds karma entry 0xA and turns back into variant 0. */
void Actor26_r2_reward(UpdateActor *actor) {
    Player_80104264 *player = (Player_80104264 *)&Player_work;

    switch (actor->routine) {
    case 0:
        Actor26_r2_talk_init((u8 *)actor);
        actor->routine++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            actor->routine++;
        }
        break;
    case 2:
        Text_arg_money_set(0x7D0);
        Talk_start(&actor->pos, 2, 0, 0x21);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Camera_shot_end();
            actor->routine++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            player->hold &= 0xBF;
            player->flags |= 2;
            Sce_flag_on(0x223);
            Sce_flag_on(0x214);
            Sce_flag_on(0x24C);
            Sce_flag_pick_2E0(0x2E3);
            Game_exit_item_on = 1;
            Sce_karma_add(0xA);
            actor->routine = 1;
            ((u8 *)actor)[3] = 0;
        }
        break;
    }
    Obj_solid_add(actor, 1, -1, 0);
}

void Sce_flag_off(s32);
extern s32 Actor26_r2_talk_examine_box;

/* Sets up the talking actor facing 0xC00: turn rate, model, size and colour, height from the
 * floor, animation 0; clears story flag 0x223 and the action. */
void Actor26_r2_talk_init(ACTOR26_R2_WORK *actor) {
    s16 floorY;

    actor->heading = 0xC00;
    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_rate = 0x80;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x01D701D7;
    *(s32 *)&actor->scale_z = 0x1D7;
    actor->color = 0x4210;
    actor->body_box = 0;
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = (s32) (floorY << 0x10);
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = &Actor26_r2_talk_examine_box;
    Sce_flag_off(0x223);
    Obj_anim_set(actor, 0, 0);
    actor->act = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Stage_examine2_camera_pos;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor26_r2_examine_start(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Stage_examine2_camera_pos.x = actor->head.x;
        Stage_examine2_camera_pos.y = actor->head.y - 0x20;
        Stage_examine2_camera_pos.z = actor->head.z;
        Camera_shot_start(&Stage_examine2_camera_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern s8 Game_exit_item_on;
void Sce_flag_pick_2E0(s32);
void Sce_karma_add(s32);

/* Picks the message number for a talk from the story flags and moves the story on: it can set and
 * clear flags, add to the karma meter and forbid the exit item. Flag 0x223 (cleared by this actor's
 * set-up) marks that a step was already given. */
s32 Actor26_r2_line_pick(void) {
    s32 message = 0x23;

    if (!Sce_flag_test(0x222)) {
        Sce_flag_on(0x222);
        return 0x22;
    }
    if (!(u8)Actor26_r2_area6_block_check()) {
        return message;
    }
    if (Sce_flag_test(0x207)) {
        if (Sce_flag_test(0x223)) {
            return 0x24;
        }
    } else {
        if (Sce_flag_test(0x206)) {
            if (Sce_flag_test(0x205)) {
                message = 4;
            } else {
                message = 3;
                Sce_flag_on(0x24B);
            }
            Sce_flag_on(0x207);
            Sce_flag_on(0x223);
            return message;
        }
        if (!Sce_flag_test(0x204)) {
            Sce_flag_on(0x204);
            Sce_flag_on(0x236);
            Game_exit_item_on = 0;
            return 1;
        }
        return 2;
    }
    if (!(u8)Actor26_r2_area5_block_check()) {
        return message;
    }
    if (Sce_flag_test(0x211)) {
        if (Sce_flag_test(0x223)) {
            return 0xB;
        }
    } else {
        if (Sce_flag_test(0x545)) {
            Sce_flag_off(0x20A);
            Sce_flag_off(0x20B);
            Sce_flag_off(0x20C);
            Sce_flag_off(0x20D);
            Sce_flag_off(0x20E);
            Sce_flag_off(0x545);
            Sce_flag_pick_2E0(0x2E7);
            Sce_karma_add(9);
            Sce_flag_on(0x211);
            Sce_flag_on(0x223);
            Sce_flag_on(0x568);
            return 9;
        }
        Sce_flag_on(0x209);
        return 6;
    }
    if (Sce_flag_test(0x214) && Sce_flag_test(0x223)) {
        message = 0xB;
    }
    return message;
}

s32 Map_state_get(s32, s32);

/* True when story flag 0x1E is set and map block 0x120 of area 6 is saved as whole. */
s32 Actor26_r2_area6_block_check(void) {
    if (Sce_flag_test(0x1E)) {
        return Map_state_get(6, 0x120) == 3;
    }
    return 0;
}

/* True when story flag 0x27 is set and map block 0x26 of area 5 is saved as whole. */
s32 Actor26_r2_area5_block_check(void) {
    if (Sce_flag_test(0x27)) {
        return Map_state_get(5, 0x26) == 3;
    }
    return 0;
}

