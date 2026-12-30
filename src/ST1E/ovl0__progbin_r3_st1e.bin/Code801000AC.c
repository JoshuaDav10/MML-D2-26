#include "common.h"
#include "memory_map.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/player_work.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

void Sce_event_start(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Effect22_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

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

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
void Stage_area_step_reset(void);
void Bg_init();
void Obj_list_create();
void Area_look_load();
void Area_map_set();
extern u8 Player_weapon_mode[];
extern void *Stage_area_bg_tbl[];
extern void *Stage_obj_list_tbl[];
extern void *Stage_area_exit_tbl[];
extern s32 Stage_area_block_look_index_tbl[];

typedef struct { u8 x, y, w, h; void *data; } Picture_8010011C;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    s32 buffer;
    void *table;
} PictureSlot_8010011C;
typedef struct { u8 bytes[0x28]; } Lights_8010011C;
typedef struct { u8 bytes[8]; } Colour_8010011C;
extern Picture_8010011C Map_area_grids[];
extern Lights_8010011C Stage_area_light_tbl[];
extern Colour_8010011C Stage_block_look_tbl[];
#define SLOT_8010011C ((PictureSlot_8010011C *)0x1F800040)

/* Sets up the area: background layers, the map grid record in the scratchpad, the area's placed
 * objects, then its block looks and lights, and sets the area routine's step back to 0. */
void Stage_area_enter(void) {
    s8 *area = &Game_area_no;
    s32 area_no = *area;
    Picture_8010011C *pos = &((Picture_8010011C *)(MEM_STAGE_MDT + 4))[area_no];
    void *data;
    void *map;

    Bg_init(Stage_area_bg_tbl[area_no]);
    SLOT_8010011C->w = Map_area_grids[area_no].w;
    SLOT_8010011C->h = Map_area_grids[area_no].h;
    SLOT_8010011C->x = pos->x;
    SLOT_8010011C->y = Map_area_grids[area_no].y;
    SLOT_8010011C->right = SLOT_8010011C->w + SLOT_8010011C->x;
    SLOT_8010011C->bottom = SLOT_8010011C->h + SLOT_8010011C->y;
    data = Map_area_grids[area_no].data;
    Player_weapon_mode[0] = 0;
    map = Stage_obj_list_tbl[*area];
    SLOT_8010011C->buffer = MEM_STAGE_IDX;
    SLOT_8010011C->data = data;
    SLOT_8010011C->table = Stage_area_exit_tbl[*area];
    Obj_list_create(map, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area]], &Stage_area_light_tbl[*area]);
    Area_map_set(0);
    Stage_area_step_reset();
}
#undef SLOT_8010011C

extern s32 Sce_area_step;

/* Puts the area routine back at step 0. */
void Stage_area_step_reset(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**St07_area_run_tbl[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    St07_area_run_tbl[Game_story_phase][Game_area_no](&Sce_area_work);
}

/* The routine of every area of this stage in story phase 0xB: on its first step starts scene 0x4C. */
void St1E_area_phase11_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_event_start(76);
        work->step++;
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

/* Asks for a seamless area change (state -1, no fade) to area `area` of stage 30, this stage,
 * while the scene goes on running. */
void Scene4C_area_change_set(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 30;
    Area_change_area_no = area;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Cue routine of scene 0x4C (shot 7). On its first frame: loads area 3, puts slot 0's actor at
 * z 0x650 in action 4 and shows it; hides slots 1 and 2. */
void Scene4C_cue_7_0(SCENE_WORK *scene) {
    s32 mask = ~2;
    OBJ_WORK *slot0;
    OBJ_WORK *other;

    if (scene->cue_time == 0) {
        Scene4C_area_change_set(3);
        slot0 = scene->actors[0];
        slot0->x_fixed = 0;
        slot0->y_fixed = 0;
        slot0->z_fixed = 0x6500000;
        slot0->act = 4;
        slot0->step = 0;
        slot0->flags |= 2;
        other = scene->actors[1];
        other->flags &= mask;
        other = scene->actors[2];
        other->flags &= mask;
    }
}

/* Cue routine (shot 8): loads area 1 and shows slots 1, 2 and 3 in actions 0, 0 and 2; at frame
 * 0xBA moves slot 2's action on one step. */
void Scene4C_cue_8_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;
    OBJ_WORK *slot3;
    OBJ_WORK *slot2;

    if (scene->cue_time == 0) {
        Scene4C_area_change_set(1);
        actor = scene->actors[1];
        actor->act = 0;
        actor->step = 0;
        actor->flags |= 2;
        actor = scene->actors[2];
        actor->act = 0;
        actor->step = 0;
        actor->flags |= 2;
        slot3 = scene->actors[3];
        slot3->act = 2;
        slot3->step = 0;
        slot3->flags |= 2;
    }
    if (scene->cue_time == 0xBA) {
        slot2 = scene->actors[2];
        slot2->step++;
    }
}

/* Cue routine (shot 9): slot 2 to action 1 and slot 3 to action 2. */
void Scene4C_cue_9_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        slot2 = (void *)scene->actors[2];
        slot2->act = 1;
        slot2->step = 0;
        slot3 = (void *)scene->actors[3];
        slot3->act = 2;
        slot3->step = 0;
    }
}

/* Cue routine (shot 10): slot 2 to action 2 and slot 3 to action 0. */
void Scene4C_cue_10_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        slot2 = (void *)scene->actors[2];
        slot2->act = 2;
        slot2->step = 0;
        slot3 = (void *)scene->actors[3];
        slot3->act = 0;
        slot3->step = 0;
    }
}

/* Cue routine (shot 11): hides slot 2 and moves slot 1's action on one step. */
void Scene4C_cue_11_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot2 = scene->actors[2];
        slot2->flags &= 0xFD;
        slot1 = (void *)scene->actors[1];
        slot1->step++;
    }
}

/* Cue routine (shot 12): shows slot 2 in action 0 and puts slot 3 in action 2; at frame 0x8C
 * moves slot 2 on one step. */
void Scene4C_cue_12_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[2];
        actor->flags |= 2;
        actor->act = 0;
        actor->step = 0;
        actor = scene->actors[3];
        actor->act = 2;
        actor->step = 0;
    }
    if (scene->cue_time == 0x8C) {
        actor = scene->actors[2];
        actor->step++;
    }
}

/* Cue routine (shot 13): moves slot 1's action on one step and hides slot 2. */
void Scene4C_cue_13_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot1 = (void *)scene->actors[1];
        slot1->step++;
        slot2 = scene->actors[2];
        slot2->flags &= 0xFD;
    }
}

/* Cue routine (shot 14): shows slot 2 in action 1, puts slot 1 in action 1 and slot 3 in
 * action 2; at frame 0xBE moves slot 1 on one step. */
void Scene4C_cue_14_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        actor = scene->actors[2];
        actor->act = 1;
        actor->step = 0;
        actor->flags |= 2;
        actor = scene->actors[1];
        actor->act = 1;
        actor->step = 0;
        slot3 = scene->actors[3];
        slot3->act = 2;
        slot3->step = 0;
    }
    if (scene->cue_time == 0xBE) {
        actor = scene->actors[1];
        actor->step++;
    }
}

/* Cue routine (shot 15): puts slot 1 in action 2 at a fixed place and heading. */
void Scene4C_cue_15_0(SCENE_WORK *scene) {
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot1 = (void *)scene->actors[1];
        slot1->act = 2;
        slot1->x_fixed = 0xFF8D0000;
        slot1->z_fixed = 0xFEE50000;
        slot1->step = 0;
        slot1->heading = 0xCE4;
    }
}

/* Cue routine (shot 16): slot 2 to action 1 and slot 3 to action 2; at frame 0x23 moves slot 1's
 * action on one step. */
void Scene4C_cue_16_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot2 = (void *)scene->actors[2];
        slot2->act = 1;
        slot2->step = 0;
        slot3 = (void *)scene->actors[3];
        slot3->act = 2;
        slot3->step = 0;
    }
    if (scene->cue_time == 0x23) {
        slot1 = (void *)scene->actors[1];
        slot1->step++;
    }
}

/* Cue routine (shot 17): slot 2 to action 3 and slot 3 to action 1. */
void Scene4C_cue_17_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        slot2 = (void *)scene->actors[2];
        slot2->act = 3;
        slot2->step = 0;
        slot3 = (void *)scene->actors[3];
        slot3->act = 1;
        slot3->step = 0;
    }
}

/* Cue routine (shot 18): loads area 2, places slot 0's actor in action 1, hides slots 1 to 3 and
 * makes eleven small objects of kind 0x2A (variants 0 to 10). At frame 0xBD slot 0 goes to action 0
 * and every small object is freed. */
void Scene4C_cue_18_0(void *arg) {
    void Obj_work_flag_change();
    u8 *Small_obj_alloc();
    SCENE_WORK *scene = arg;
    OBJ_WORK *actor;
    OBJ_WORK *other;
    SMALL_OBJ_WORK *small;
    s32 i;

    if (scene->cue_time == 0) {
        Scene4C_area_change_set(2);
        actor = scene->actors[0];
        actor->act = 1;
        actor->x_fixed = 0xEC780000;
        actor->step = 0;
        actor->y_fixed = 0xF98E0000;
        actor->z_fixed = 0;
        actor->heading = 0;
        actor->flags |= 2;
        actor = scene->actors[3];
        *(s8 *)&actor->flags &= ~2;
        other = (s8 *)scene->actors[1];
        *(s8 *)&other->flags &= ~2;
        other = (s8 *)scene->actors[2];
        *(s8 *)&other->flags &= ~2;
        for (i = 0; i < 0xB; i++) {
            small = Small_obj_alloc();
            if (small != NULL) {
                small->flags = 1;
                small->variant = i;
                small->kind = 0x2A;
                small->enable |= 0x20;
            }
        }
    }
    if (scene->cue_time == 0xBD) {
        actor = scene->actors[0];
        actor->act = 0;
        actor->step = 0;
        Obj_work_flag_change(0x100, 0x80);
    }
}

/* Cue routine (shot 19): shows slots 4, 5, 6, 7, 9 and 10. */
void Scene4C_cue_19_0(SCENE_WORK *scene) {
    OBJ_WORK *slot4;
    OBJ_WORK *slot5;
    OBJ_WORK *slot6;
    OBJ_WORK *slot7;
    OBJ_WORK *slot9;
    OBJ_WORK *slot10;

    if (scene->cue_time == 0) {
        slot4 = scene->actors[4];
        slot4->flags |= 2;
        slot5 = scene->actors[5];
        slot5->flags |= 2;
        slot6 = scene->actors[6];
        slot6->flags |= 2;
        slot7 = scene->actors[7];
        slot7->flags |= 2;
        slot9 = scene->actors[9];
        slot9->flags |= 2;
        slot10 = scene->actors[10];
        slot10->flags |= 2;
    }
}

#include "stage_cue_80100998.h"
// Cue routine (shot 20): shows slots 8 and 11 (slot 8 turned to 0x800 at a set height) and at frame
// 0xD2 puts both in action 1.
void Scene4C_cue_20_0(Scene_80100998 *scene) {
    Model_80100998 *actor;

    if (scene->timer == 0) {
        actor = scene->second;
        actor->flags |= 2;
        actor = scene->first;
        actor->angle = 0x800;
        actor->y = 0xF4480000;
        actor->flags |= 2;
    }
    if (scene->timer == 0xD2) {
        actor = scene->second;
        actor->state = 1;
        actor->step = 0;
        actor = scene->first;
        actor->state = 1;
        actor->step = 0;
    }
}

/* Cue routine (shot 21): places slot 8 and puts slot 0's actor in action 2 at a set place; at
 * frame 0x59 slot 0 goes back to action 0. */
void Scene4C_cue_21_0(SCENE_WORK *scene) {
    OBJ_WORK *obj;

    if (scene->cue_time == 0) {
        obj = scene->actors[8];
        obj->heading = 0x4B0;
        obj->x_fixed = 0xF1DC0000;
        obj = scene->actors[0];
        obj->act = 2;
        obj->x_fixed = 0xFC180000;
        obj->y_fixed = 0xE8900000;
        obj->z_fixed = 0xD5080000;
        obj->step = 0;
        obj->heading = 0xF0A;
    }
    if (scene->cue_time == 0x59) {
        obj = scene->actors[0];
        obj->act = 0;
        obj->step = 0;
    }
}

/* Cue routine (shot 22): loads area 1, hides slot 0 and slots 4 to 11 and shows slots 1, 2 and 3
 * in actions 3, 1 and 2; at frame 0x78 sets slot 1's step to 3. */
void Scene4C_cue_22_0(u8 *scene) {
    u8 *actor;
    u8 *slot3;

    if (((SCENE_WORK *)scene)->cue_time == 0) {
        Scene4C_area_change_set(1);
        **(s8 **)&((SCENE_WORK *)scene)->actors[4] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[5] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[6] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[7] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[9] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[10] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[8] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[11] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[0] &= ~2;
        actor = ((SCENE_WORK *)scene)->actors[1];
        ((OBJ_WORK *)actor)->act = 3;
        ((OBJ_WORK *)actor)->step = 0;
        ((OBJ_WORK *)actor)->x_fixed = -0x5F0000;
        ((OBJ_WORK *)actor)->flags |= 2;
        ((OBJ_WORK *)actor)->y_fixed = -0x5C0000;
        actor = ((SCENE_WORK *)scene)->actors[2];
        ((OBJ_WORK *)actor)->act = 1;
        ((OBJ_WORK *)actor)->step = 0;
        ((OBJ_WORK *)actor)->flags |= 2;
        slot3 = ((SCENE_WORK *)scene)->actors[3];
        ((OBJ_WORK *)slot3)->act = 2;
        ((OBJ_WORK *)slot3)->step = 0;
        ((OBJ_WORK *)slot3)->flags |= 2;
    }
    if (((SCENE_WORK *)scene)->cue_time == 0x78) {
        actor = ((SCENE_WORK *)scene)->actors[1];
        ((OBJ_WORK *)actor)->step = 3;
    }
}

/* Cue routine (shot 23): slot 2 to action 4 and slot 3 to action 2. */
void Scene4C_cue_23_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        slot2 = (void *)scene->actors[2];
        slot2->act = 4;
        slot2->step = 0;
        slot3 = (void *)scene->actors[3];
        slot3->act = 2;
        slot3->step = 0;
    }
}

/* Cue routine (shot 24): puts slot 1 in action 4 at a set x and y. */
void Scene4C_cue_24_0(SCENE_WORK *scene) {
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot1 = (void *)scene->actors[1];
        slot1->act = 4;
        slot1->x_fixed = 0xffb90000;
        slot1->step = 0;
        slot1->y_fixed = 0xff9f0000;
    }
}

/* Cue routine (shot 25): slot 2 to action 5 and slot 3 to action 3, then holds and frees their
 * animations in turn (byte 0xD set stops an actor's animation step). At frame 0x71 slot 3 takes
 * model variant 0 (byte 0xE) and action 4. */
void Scene4C_cue_25_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[2];
        actor->act = 5;
        actor->step = 0;
        actor->xD = 1;
        actor = scene->actors[3];
        actor->act = 3;
        actor->step = 0;
        actor->xD = 1;
    }
    if (scene->cue_time == 0x3C) {
        actor = scene->actors[2];
        actor->xD = 0;
        actor = scene->actors[3];
        actor->xD = 0;
    }
    if (scene->cue_time == 0x55) {
        actor = scene->actors[2];
        actor->xD = 1;
        actor = scene->actors[3];
        actor->xD = 1;
    }
    if (scene->cue_time == 0x67) {
        actor = scene->actors[3];
        actor->xD = 0;
    }
    if (scene->cue_time == 0x69) {
        actor = scene->actors[2];
        actor->xD = 0;
    }
    if (scene->cue_time == 0x71) {
        actor = scene->actors[3];
        actor->xE = 0;
        actor->act = 4;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80100D84;

/* Cue routine (shot 26): loads area 5, hides slots 1 to 3 and shows slot 0's actor in action 3 at
 * scale 0x20. `offset` is filled and never used. */
void Scene4C_cue_26_0(SCENE_WORK *scene) {
    s32 mask = ~2;
    Vec_80100D84 offset;
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        Scene4C_area_change_set(5);
        actor = scene->actors[2];
        actor->flags &= mask;
        actor = scene->actors[1];
        actor->flags &= mask;
        actor = scene->actors[3];
        actor->flags &= mask;
        actor = scene->actors[0];
        actor->act = 3;
        actor->step = 0;
        actor->scale_x = actor->scale_y = actor->scale_z = 0x20;
        actor->x_fixed = -0x12C0000;
        actor->y_fixed = -0x1900000;
        actor->z_fixed = 0;
        actor->heading = 0xDAC;
        actor->flags |= 2;
        offset.x = offset.z = 0;
        offset.y = -0xC8;
    }
}

/* Cue routine (shot 27): loads area 3 and places slot 0's actor in action 2 at scale 0x200. */
void Scene4C_cue_27_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;

    if (scene->cue_time == 0) {
        Scene4C_area_change_set(3U);
        slot0 = (void *)scene->actors[0];
        slot0->act = 2;
        slot0->scale_z = 0x200;
        slot0->scale_y = 0x200;
        slot0->scale_x = 0x200;
        slot0->y_fixed = 0xFEA20000;
        slot0->step = 0;
        slot0->x_fixed = 0;
        slot0->z_fixed = 0x0FA00000;
        slot0->heading = 0;
    }
}

void Cd_read_comb(s32);
s32 Cd_read_sync2();
void Screen_fade_start(s32);
void Cd_xa_play(s32);
void Sound_fade_request(s32);
s32 Cd_reading_check();
u8 *Effect_alloc();
extern u8 Sound_fade_bits;
extern s8 Sound_fade_speed;
extern s16 Screen_fade_state;
extern s16 Sound_cd_volume;
extern u8 Bg_layers[];

/* Last cue routine (shot 28), stepped by Scene_work byte 5: fades out, hides slot 0 and background
 * layer 0, reads disc file 0xCB (ST1E_06_BIN) and starts an XA clip; once it plays, makes the text roll
 * (effect 0x22) and fades in. When that effect ends (it adds 1 to byte 5) fades the sound out, then the
 * screen, and moves the scene on a step. */
void Scene4C_cue_28_0(SCENE_WORK *scene) {
    EFFECT_WORK *effect;

    switch (scene->substep) {
    case 0:
        Screen_fade_start(0xB);
        scene->substep++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            *scene->actors[0] &= 0xFD;
            Bg_layers[0] &= 0xFC;
            Cd_read_comb(0xCB);
            scene->substep++;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010000);
            Sound_cd_volume = 0x64;
            scene->substep++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect->flags = 1;
                effect->kind = 0x22;
                effect->variant = 0;
                effect->enable |= 0x20;
            }
            Screen_fade_start(2);
            scene->substep++;
        }
        break;
    case 4:
        break;
    case 5:
        Sound_fade_speed = 1;
        Sound_fade_request(0x40);
        scene->substep++;
        break;
    case 6:
        if (Sound_fade_bits == 0) {
            Sound_fade_speed = 4;
            Sound_cd_volume = 0x7F;
            Screen_fade_start(0xB);
            scene->substep++;
        }
        break;
    case 7:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    }
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(void *);
void Sce_script_set(void *, void *);
void *Eve_work_alloc(void);
extern u8 Scene4C_camera_script[];
extern u8 Scene4C_actor_tbl[][0x14];
extern u8 Scene4C_cue_tbl[];

/* Starts the scene's camera script and cue list, spawns its twelve actors (slots 0 to 11) and
 * makes an event work of kind 6. */
void Scene4C_cue_start(void) {
    s32 i;
    EVE_OBJ_WORK *event;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(Scene4C_cue_tbl, Scene4C_camera_script);
    for (i = 0; i < 12; i++) {
        Sce_actor_spawn(Scene4C_actor_tbl[i]);
    }
    event = Eve_work_alloc();
    if (event != NULL) {
        event->flags = 1;
        event->kind = 6;
        event->xF = 0;
        event->enable |= 0x20;
    }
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

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
s32 Sce_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Scene 0x4C, the one that ends in a roll of text (a staff roll by the look of the data): waits to switch
 * the player off, starts an XA clip, fades in, runs the cue list each frame, and when it is over fades out
 * and asks for stage 0x15 area 0. */
void Scene4C_main(SCENE_WORK *scene) {
    extern u8 Player_work[];
    extern s16 Screen_fade_state;
    void Scene4C_cue_start();
    s32 Pl_control_take_try();
    void Pl_control_return();
    void Cd_xa_control();
    s32 Sce_camera_move();
    s32 Sce_cue_update();
    s32 Sce_cue_run();

    switch (scene->step) {
    case 0: {
        u8 *player = Player_work;

        if (Pl_control_take_try(player) != 0) {
            ((PLAYER_WORK *)player)->flags &= 0xFC;
            Cd_xa_play(0x2000001D);
            scene->step++;
        }
        break;
    }
    case 1:
        if (Cd_reading_check() != 0) {
            scene->timer = 0x1E;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 3:
        ((void (*)(u8 *))Scene4C_cue_start)(scene);
        scene->step++;
        /* fallthrough */
    case 4:
        if (Screen_fade_state == 0 && *scene->cue == 0xFF) {
            Screen_fade_start(0xB);
            scene->step++;
        }
        /* fallthrough */
    case 5:
        Sce_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 5 && Screen_fade_state == 0) {
            u8 *player;

            Area_change_state = 2;
            Area_change_stage_no = 0x15;
            Area_change_area_no = 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            scene->active = 0;
            Cd_xa_control(0, 1, 0);
            player = Player_work;
            ((PLAYER_WORK *)player)->flags |= 1;
            Pl_control_return(player);
        }
        break;
    }
}

/* A standing actor. First frame: model, scale 0x200 and animation 1. Every frame: steps the
 * animation and, while the actor is drawn (bit 2 of byte 0), queues its floor shadow. */
void Actor09_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor->mode++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* A standing actor. First frame: model, scale 0x200 and animation 1. Every frame: steps the
 * animation and, while the actor is drawn (bit 2 of byte 0), queues its floor shadow. */
void Actor13_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor->mode++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* A standing actor. First frame: model, scale 0x200 and animation 1. Every frame: steps the
 * animation and, while the actor is drawn (bit 2 of byte 0), queues its floor shadow. */
void Actor17_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor->mode++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* A standing actor. First frame: model, scale 0x200 and animation 1. Every frame: steps the
 * animation and, while the actor is drawn (bit 2 of byte 0), queues its floor shadow. */
void Actor26_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor->mode++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* An actor with two animations, 0 while the action (byte 9) is 0 and 1 otherwise; the step byte
 * makes each start once, so a new action needs the step set back to 0. Draws a floor shadow while drawn. */
void Actor2D_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        actor->mode++;
    }
    if (actor->act == 0) {
        if (actor->step == 0) {
            Obj_anim_set(actor, 0, 0);
            actor->step++;
        }
    } else {
        if (actor->step == 0) {
            Obj_anim_set(actor, 1, 0);
            actor->step++;
        }
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* A standing actor. First frame: model, scale 0x200 and animation 1. Every frame: steps the
 * animation and, while the actor is drawn (bit 2 of byte 0), queues its floor shadow. */
void Actor34_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor->mode++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* A standing actor. First frame: model, scale 0x200 and animation 1. Every frame: steps the
 * animation and, while the actor is drawn (bit 2 of byte 0), queues its floor shadow. */
void Actor38_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor->mode++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* An actor with two animations, 0 while the action (byte 9) is 0 and 1 otherwise; the step byte
 * makes each start once, so a new action needs the step set back to 0. Draws a floor shadow while drawn. */
void Actor5C_main(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    void Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        actor->mode++;
    }
    if (actor->act == 0) {
        if (actor->step == 0) {
            Obj_anim_set(actor, 0, 0);
            actor->step++;
        }
    } else {
        if (actor->step == 0) {
            Obj_anim_set(actor, 1, 0);
            actor->step++;
        }
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Takes a shot slot and makes a shot of kind 0x38 of the given variant: it starts at x = position[0],
 * z = position[1] and moves out along `angle` at `speed` a frame. The start y (0xD0) is not set.
 * Nothing calls it. */
u8 *Shot38_spawn(s32 *position, s16 angle, s16 speed, u8 variant) {
    u8 *Shot_alloc();
    SHOT38_WORK *shot = Shot_alloc();

    if (shot != NULL) {
        shot->flags |= 1;
        shot->kind = 0x38;
        shot->variant = variant;
        shot->origin_x = position[0];
        shot->origin_z = position[1];
        shot->radius = 0;
        shot->angle = angle;
        shot->radius_speed = speed;
    }
    return shot;
}

#define actor ((u8 *)arg0)
/* Shot kind 0x38: the distance from its start point grows by the speed each frame, along a fixed
 * angle; writes the position, its rounded copies and an identity matrix at scale 0x1000.
 * It steps byte 9 where byte 8 is tested, so the first-frame part runs every frame. */
void Shot38_main(SHOT38_WORK *arg0) {
    void Obj_model_set(s32, s32);
    void ScaleMatrix();
    s32 rcos();
    s32 rsin();
    s32 scale[4];

    if (actor[8] == 0) {
        actor[0] |= 6;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        ((SHOT38_WORK *)actor)->model_color = 0x808080;
        actor[9]++;
    }
    ((SHOT38_WORK *)actor)->radius += (u16)((SHOT38_WORK *)actor)->radius_speed;
    ((SHOT38_WORK *)actor)->x_fixed = (((SHOT38_WORK *)actor)->origin_x << 16) + ((SHOT38_WORK *)actor)->radius * rsin(((SHOT38_WORK *)actor)->angle) * 16;
    ((SHOT38_WORK *)actor)->z_fixed = (((SHOT38_WORK *)actor)->origin_z << 16) + ((SHOT38_WORK *)actor)->radius * rcos(((SHOT38_WORK *)actor)->angle) * 16;
    ((SHOT38_WORK *)actor)->y_fixed = ((SHOT38_WORK *)actor)->origin_y << 16;
    ((SHOT38_WORK *)actor)->model_pos[0] = ((SHOT38_WORK *)actor)->x = ((u16 *)&((SHOT38_WORK *)actor)->x_fixed)[1];
    ((SHOT38_WORK *)actor)->model_pos[1] = ((SHOT38_WORK *)actor)->y = ((u16 *)&((SHOT38_WORK *)actor)->y_fixed)[1];
    ((SHOT38_WORK *)actor)->model_pos[2] = ((SHOT38_WORK *)actor)->z = ((u16 *)&((SHOT38_WORK *)actor)->z_fixed)[1];
    ((SHOT38_WORK *)actor)->matrix[0] = 0x1000;
    ((SHOT38_WORK *)actor)->matrix[1] = 0;
    ((SHOT38_WORK *)actor)->matrix[2] = 0x1000;
    ((SHOT38_WORK *)actor)->matrix[3] = 0;
    ((SHOT38_WORK *)actor)->matrix[4] = 0x1000;
    ((SHOT38_WORK *)actor)->matrix[5] = 0;
    ((SHOT38_WORK *)actor)->matrix[6] = 0;
    ((SHOT38_WORK *)actor)->matrix[7] = 0;
    scale[0] = scale[1] = scale[2] = 0x1000;
    ScaleMatrix(actor + 0x8C, scale);
}
#undef actor

/* First frame of actor 0x0A: model, scale 0x200, animation 0, then mode 1. */
void Actor0A_init(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Obj_anim_set(void *, s32, s32);

    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* Does nothing. */
void Actor0A_act0(EVE_WORK *work) {
}

/* Actor 0x0A action 1: moves forward at 0x80 a frame. */
void Actor0A_act_forward(void *actor) {
    Obj_move_by_heading(actor, 0x80, 0, 0);
}

/* Action 0: moves forward at 0x100 every frame. */
void Actor0A_act_forward_fast(void *actor) {
    Obj_move_by_heading(actor, 0x100, 0, 0);
}

/* Actor 0x0A action 3: moves forward at 0x80 while it rises about 2.8 a frame (negative y is up) and
 * the heading turns by 0xA. */
void Actor0A_act_rise_turn(OBJ_WORK *actor) {
    void Obj_move_by_heading();

    actor->y_fixed += 0xFFFD38E4;
    actor->heading += 0xA;
    Obj_move_by_heading(actor, 0x80, 0, 0);
}

/* Moves z by about -12.6 a frame; nothing here ends it. */
void Actor0A_act_move_z(OBJ_WORK *actor) {
    actor->z_fixed += 0xfff36886;
}

void Vec_fixed_to_short(u8 *, u8 *);
void Obj_anim_step(u8 *);
extern s32 (*Actor0A_act_tbl[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void Actor0A_play(OBJ_WORK *actor) {
    Actor0A_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
}

void Actor0A_init(OBJ_WORK *work);
void Actor0A_play(OBJ_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Actor0A_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Actor0A_init(actor);
    }
    Actor0A_play(actor);
}

void Actor27_play(OBJ_WORK *);

/* Sets the actor's scale to 0x200, goes to mode 1 and runs it at once. */
void Actor27_init(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->mode++;
    Actor27_play(actor);
}

/* Action 0: starts animation 2 at its step 0x3B, once. */
void Actor27_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0x3B);
        actor->step++;
    }
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 1; after that does nothing. */
void Actor27_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Actor27_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Actor27_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* Action 4: turns the angle at 0x58 by 0x11C a frame; the entry uses the full model rotation for
 * this action. */
void Actor27_act_spin(OBJ_WORK *actor) {
    actor->roll += 0x11C;
}

void Obj_model_set(s32, s32);
extern void (*Actor27_act_tbl[])();

/* Sets the model again when the wanted variant (byte 0xE) differs from the last one (byte 0xF),
 * then runs the action (byte 9). */
void Actor27_play(OBJ_WORK *actor) {
    if ((s8)actor->xE != (s8)actor->xF) {
        Obj_model_set((s32)actor, (s32)(&actor->xE));
    }
    actor->xF = actor->xE;
    Actor27_act_tbl[actor->act](actor);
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
 * These bodies recur across the whole game -- Actor27_free alone has 144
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
    u8      xE;                  /* 0x00E placement number that sizes the path, in units of 8 */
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
    s8      xA7;                 /* 0x0A7 signed state flag */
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
extern GAME_WORK2 Game_work;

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
void Actor27_free(void) {
    Actor_free();
}

void Obj_anim_step_pose(u8 *);
void Obj_model_build_rot(u8 *);
extern s32 (*Actor27_mode_tbl[])();

/* Entry: runs the mode (byte 8). Unless byte 0xD holds the animation, rounds the position and
 * animates; action 4 steps the pose only and builds the model with all three angles. */
void Actor27_main(OBJ_WORK *actor) {
    Actor27_mode_tbl[actor->mode]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        if (actor->act == 4) {
            Obj_anim_step_pose(actor);
            Obj_model_build_rot(actor);
            return;
        }
        Obj_anim_step(actor);
    }
}

extern ScriptState Big_actor05_face_a_script;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the first face-changing script: copies the UV of its first cell onto model part pair
   0x110010. */
void Big_actor05_face_a_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor05_face_a_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor05_face_a_script.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, uv);
}

extern ScriptState Big_actor05_face_b_script;

/* Restarts the second face-changing script: copies the UV of its first cell onto model part pair
   0x130012. */
void Big_actor05_face_b_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor05_face_b_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor05_face_b_script.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, uv);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor05_face_anim_step(void *actor) {
    if (FRAMES_801031F0(Big_actor05_face_a_script) != 0) {
        if (FRAMES_801031F0(Big_actor05_face_a_script) < 0) {
            Big_actor05_face_a_script.entry += FRAMES_801031F0(Big_actor05_face_a_script) * 4;
            ((void (*)(void *))Big_actor05_face_a_set)(actor);
        } else if (++Big_actor05_face_a_script.frame == FRAMES_801031F0(Big_actor05_face_a_script)) {
            Big_actor05_face_a_script.entry += 4;
            ((void (*)(void *))Big_actor05_face_a_set)(actor);
        }
    }
    if (FRAMES_801031F0(Big_actor05_face_b_script) != 0) {
        if (FRAMES_801031F0(Big_actor05_face_b_script) < 0) {
            Big_actor05_face_b_script.entry += FRAMES_801031F0(Big_actor05_face_b_script) * 4;
            ((void (*)(void *))Big_actor05_face_b_set)(actor);
        } else if (++Big_actor05_face_b_script.frame == FRAMES_801031F0(Big_actor05_face_b_script)) {
            Big_actor05_face_b_script.entry += 4;
            ((void (*)(void *))Big_actor05_face_b_set)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor05_face_a_cue, *Big_actor05_face_b_cue;
extern u8 *Big_actor05_face_a_tbl[], *Big_actor05_face_b_tbl[];
extern ScriptState Big_actor05_face_a_script, Big_actor05_face_b_script;
void Big_actor05_face_anim_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor05_face_cue_step(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor05_face_a_cue->scene != 0xFF && Big_actor05_face_a_cue->scene == scene->scene &&
        Big_actor05_face_a_cue->time == scene->time) {
        Big_actor05_face_a_script.entry = Big_actor05_face_a_tbl[Big_actor05_face_a_cue->frames];
        Big_actor05_face_a_set(actor);
        Big_actor05_face_a_cue++;
    }
    if (*(u8 *)&Big_actor05_face_b_cue->scene != 0xFF && Big_actor05_face_b_cue->scene == scene->scene &&
        Big_actor05_face_b_cue->time == scene->time) {
        Big_actor05_face_b_script.entry = Big_actor05_face_b_tbl[Big_actor05_face_b_cue->frames];
        Big_actor05_face_b_set(actor);
        Big_actor05_face_b_cue++;
    }
    Big_actor05_face_anim_step(actor);
}

void Obj_model_set(s32, s32);
extern FaceCue Big_actor05_face_a_cue_tbl;
extern FaceCue Big_actor05_face_b_cue_tbl;

/* Init: sets the model, scale 0x200 and colour 0x4210, points the two face tracks at their cue lists
   and goes to mode 1. */
void Big_actor05_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Big_actor05_face_a_cue = &Big_actor05_face_a_cue_tbl;
    Big_actor05_face_b_cue = &Big_actor05_face_b_cue_tbl;
    actor->mode++;
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[2];
    u8 active;
    u8 padE[0x98 - 0xE];
    u8 *command;
} StageSequenceStep;

/* Big actor 0x05 action 0: holds animation 0x10 until a cue routine moves the step on, then plays it
 * up to pose 9 and holds again until the next push, after which it runs on. */
void Big_actor05_act0(StageSequenceStep *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x10, 0);
        actor->active = 1;
        actor->step++;
        break;
    case 2:
        actor->active = 0;
        if (*actor->command == 9) {
            actor->active = 1;
            actor->step++;
        }
        break;
    case 1:
    case 3:
        break;
    case 4:
        actor->active = 0;
        break;
    }
}

// Big actor 0x05 action 1: animation 0x11, held and released at set poses and by cue routines (byte
// 0xD holds); in step 4 it also moves along x.
void Big_actor05_act1(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x11, 0);
        actor->xD = 0;
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step == 9) {
            actor->xD = 1;
            actor->step++;
        }
        break;
    case 3:
        actor->xD = 0;
        if (*actor->anim_step == 0x14) {
            actor->step++;
        }
        break;
    case 4:
        actor->x_fixed += 0x28000;
        if (*actor->anim_step == 0x3D) {
            actor->step++;
        }
        break;
    case 2:
    case 5:
        break;
    }
}

/* Big actor 0x05 action 2: animation 0x12, moving along x and z in two speeds until poses 0x13 and
 * 0x1D, then holds from pose 0x31. */
void Big_actor05_act_move(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x12, 0);
        actor->xD = 0;
        actor->step++;
        break;
    case 1:
        actor->x_fixed += 0x1B102;
        actor->z_fixed += -0x9D9A;
        if (*actor->anim_step == 0x13) {
            actor->step++;
        }
        break;
    case 2:
        actor->x_fixed += 0x12CB3;
        actor->z_fixed += -0x6D72;
        if (*actor->anim_step == 0x1D) {
            actor->step++;
        }
        break;
    case 3:
        if (*actor->anim_step == 0x31) {
            actor->xD = 1;
            actor->step++;
        }
        break;
    case 4:
        break;
    case 5:
        actor->xD = 0;
        break;
    }
}

// Big actor 0x05 action 3: animations 0x13, 0x14 and 0x15, the second at pose 0x18; a cue routine
// must move the step on before the third can start at pose 0xB.
void Big_actor05_act3(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x13, 0);
        actor->xD = 0;
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step == 0x18) {
            Obj_anim_set(actor, 0x14, 0);
            actor->step++;
        }
        break;
    case 3:
        if (*actor->anim_step == 0xB) {
            Obj_anim_set(actor, 0x15, 0);
            actor->step++;
        }
        break;
    case 2:
    case 4:
        break;
    }
}

/* On the first step starts animation 22; after that does nothing. */
void Big_actor05_act_anim22(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 22, 0);
        actor->step++;
    }
}

extern s32 (*Big_actor05_act_tbl[])();

/* One frame: runs the action of byte 9, rounds the position and steps the animation unless byte 0xD
   is set, then updates the two face tracks. */
void Big_actor05_play(OBJ_WORK *actor) {
    Big_actor05_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor05_face_cue_step(actor);
}

extern void Shadow_queue_obj(u8 *, s32, s32, s32);

/* Entry: runs the init on the first frame, then each frame the action with the face cues, and a
 * floor shadow. */
void Big_actor05_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor05_init(actor);
    }
    Big_actor05_play(actor);
    Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
}

extern ScriptState Big_actor06_face_a_script;

/* Restarts the first face-changing script: copies the UV of its first cell onto model part pair
   0x110010. */
void Big_actor06_face_a_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor06_face_a_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor06_face_a_script.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x110010, uv);
}

extern ScriptState Big_actor06_face_b_script;

/* Restarts the second face-changing script: copies the UV of its first cell onto model part pair
   0x130012. */
void Big_actor06_face_b_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor06_face_b_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor06_face_b_script.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x130012, uv);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor06_face_anim_step(void *actor) {
    if (FRAMES_80103C6C(Big_actor06_face_a_script) != 0) {
        if (FRAMES_80103C6C(Big_actor06_face_a_script) < 0) {
            Big_actor06_face_a_script.entry += FRAMES_80103C6C(Big_actor06_face_a_script) * 4;
            ((void (*)(void *))Big_actor06_face_a_set)(actor);
        } else if (++Big_actor06_face_a_script.frame == FRAMES_80103C6C(Big_actor06_face_a_script)) {
            Big_actor06_face_a_script.entry += 4;
            ((void (*)(void *))Big_actor06_face_a_set)(actor);
        }
    }
    if (FRAMES_80103C6C(Big_actor06_face_b_script) != 0) {
        if (FRAMES_80103C6C(Big_actor06_face_b_script) < 0) {
            Big_actor06_face_b_script.entry += FRAMES_80103C6C(Big_actor06_face_b_script) * 4;
            ((void (*)(void *))Big_actor06_face_b_set)(actor);
        } else if (++Big_actor06_face_b_script.frame == FRAMES_80103C6C(Big_actor06_face_b_script)) {
            Big_actor06_face_b_script.entry += 4;
            ((void (*)(void *))Big_actor06_face_b_set)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor06_face_a_cue, *Big_actor06_face_b_cue;
extern u8 *Big_actor06_face_a_tbl[], *Big_actor06_face_b_tbl[];
extern ScriptState Big_actor06_face_a_script, Big_actor06_face_b_script;
void Big_actor06_face_anim_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor06_face_cue_step(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor06_face_a_cue->scene != 0xFF && Big_actor06_face_a_cue->scene == scene->scene &&
        Big_actor06_face_a_cue->time == scene->time) {
        Big_actor06_face_a_script.entry = Big_actor06_face_a_tbl[Big_actor06_face_a_cue->frames];
        Big_actor06_face_a_set(actor);
        Big_actor06_face_a_cue++;
    }
    if (*(u8 *)&Big_actor06_face_b_cue->scene != 0xFF && Big_actor06_face_b_cue->scene == scene->scene &&
        Big_actor06_face_b_cue->time == scene->time) {
        Big_actor06_face_b_script.entry = Big_actor06_face_b_tbl[Big_actor06_face_b_cue->frames];
        Big_actor06_face_b_set(actor);
        Big_actor06_face_b_cue++;
    }
    Big_actor06_face_anim_step(actor);
}

extern FaceCue Big_actor06_face_a_cue_tbl;
extern FaceCue Big_actor06_face_b_cue_tbl;

/* Init: sets the model, scale 0x200 and colour 0x4210, points the two face tracks at their cue lists
   and goes to mode 1. */
void Big_actor06_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Big_actor06_face_a_cue = &Big_actor06_face_a_cue_tbl;
    Big_actor06_face_b_cue = &Big_actor06_face_b_cue_tbl;
    actor->mode++;
}

RODATA_FILE(01);
// Big actor 0x06 action 0: animation 1; after a cue routine moves the step on, animation 2 at pose 0
// and animation 3 (from its step 0x23) at pose 0x22.
void Big_actor06_act0(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 1, 0);
        actor->step++;
        break;
    case 2:
        if (*actor->anim_step == 0) {
            Obj_anim_set(actor, 2, 0);
            actor->step++;
        }
        break;
    case 3:
        if (*actor->anim_step == 0x22) {
            Obj_anim_set(actor, 3, 0x23);
            actor->step++;
        }
        break;
    case 1:
    case 4:
        break;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor06_act_anim1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

s32 Obj_anim_set_pose();

/* Big actor 0x06 action 2: animation 4, then at pose 0x2C animation 3 from its step 0x23. */
void Big_actor06_act2(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 4, 0);
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step == 0x2C) {
            Obj_anim_set_pose(actor, 3, 0x23);
            actor->step++;
        }
        break;
    case 2:
        break;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor06_act_anim5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor06_act_anim6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void Big_actor06_act_anim7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        actor->step++;
    }
}

extern s32 (*Big_actor06_act_tbl[])();

/* One frame: runs the action of byte 9, rounds the position and steps the animation unless byte 0xD
   is set, then updates the two face tracks. */
void Big_actor06_play(OBJ_WORK *actor) {
    Big_actor06_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor06_face_cue_step(actor);
}

/* Entry: runs the init on the first frame, then each frame the action with the face cues; floor
 * shadow except in actions 0 and 5. */
void Big_actor06_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor06_init(actor);
    }
    Big_actor06_play(actor);
    if (actor->act != 0 && actor->act != 5) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

typedef struct { s16 x, y, z; } Place_80102E4C;
extern Place_80102E4C Small_obj2A_pos_tbl[];

/* Init of small object 0x2A: sets bits 0x6 of byte 0, the model of its variant, a neutral colour
 * and the variant's place from a table, then mode 1. */
void Small_obj2A_init(SMALL_OBJ_WORK *obj) {
    Place_80102E4C *place;

    obj->flags |= 6;
    Obj_model_set((s32)obj, (s32)(&obj->variant));
    obj->color = 0x808080;
    place = &Small_obj2A_pos_tbl[obj->variant];
    obj->x = place->x;
    obj->y = place->y;
    obj->z = place->z;
    obj->mode++;
}

/* Small object 0x2A: keeps an identity matrix at scale 0x200 and queues a floor shadow under its
 * position. */
void Small_obj2A_main(SMALL_OBJ_WORK *obj) {
    typedef struct { s32 m[8]; } Matrix_80102ED8;
    typedef struct { s32 x, y, z, pad; } Vec_80102ED8;
    void ScaleMatrix();
    void Shadow_queue_pos();
    Vec_80102ED8 scale;
    Matrix_80102ED8 *matrix;

    if (obj->mode == 0) {
        Small_obj2A_init(obj);
    }
    matrix = (Matrix_80102ED8 *)(&obj->rotation[0]);
    matrix->m[0] = 0x1000;
    matrix->m[1] = 0;
    matrix->m[2] = 0x1000;
    matrix->m[3] = 0;
    matrix->m[4] = 0x1000;
    matrix->m[5] = 0;
    matrix->m[6] = 0;
    matrix->m[7] = 0;
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(matrix, &scale);
    Shadow_queue_pos(&obj->x, 0x32, 0x2AB, 0);
}

/* Entry: runs the mode routine. */
void Effect22_main(EFFECT_WORK *obj) {
    Effect22_mode_tbl[obj->mode](obj);
}

/* Mode 1 and every counter 0, the text roll's clock, line and blank count among them. */
void Effect22_init(EFFECT22_WORK *work) {
    work->mode = 1;
    work->act = 0;
    work->step = 0;
    work->xB = 0;
    work->xC = 0;
    work->xD = 0;
    work->xE = 0;
    work->xF = 0;
    work->scroll_time = 0;
    work->line_no = 0;
    work->blank_count = 0;
}

/* The text roll: moves the lines up one pixel a frame, 18 to a row. A line is three cells (left,
 * middle, right) and a count of blank rows after it. After line 0xA4 goes to mode 2. */
void Effect22_play(EFFECT22_WORK *work) {
    typedef struct { u8 left, middle, right, hold; } Line_80102FD8;
    typedef struct { s32 time; s16 line, wait; } Scroll_80102FD8;
    extern Line_80102FD8 Effect22_line_tbl[];
    void Effect22_cell_queue();
    Scroll_80102FD8 *scroll = (Scroll_80102FD8 *)(&work->scroll_time);
    s16 y = 0x102 - scroll->time % 18;
    s16 line = scroll->line;
    s16 gap = scroll->wait;

    while (line >= 0) {
        if (y < -0x11) {
            break;
        }
        y -= gap * 0x12;
        Effect22_cell_queue(0, Effect22_line_tbl[line].left, y);
        Effect22_cell_queue(1, Effect22_line_tbl[line].middle, y);
        Effect22_cell_queue(2, Effect22_line_tbl[line].right, y);
        gap = Effect22_line_tbl[line - 1].hold;
        line--;
        y -= 0x12;
    }
    if (++scroll->time % 18 == 0) {
        if (Effect22_line_tbl[scroll->line].hold == 0) {
            scroll->line++;
            scroll->wait = 0;
        } else if (++scroll->wait == Effect22_line_tbl[scroll->line].hold + 1) {
            scroll->line++;
            scroll->wait = 0;
        }
    }
    if (scroll->line >= 0xA5) {
        work->mode = 2;
    }
}

/* Adds 1 to Scene_work byte 5, which the scene's last cue routine waits for, and frees itself. */
void Effect22_free(u8 *work) {
    extern u8 Scene_substep;
    void Effect_free();
    u8 *substep = &Scene_substep;

    (*substep)++;
    Effect_free(work);
}

/* Queues one 16-high picture cell of the text roll at height y. Column 0 ends at x 0x90 at the
 * picture's own width, 1 spans 0x20 to 0x11F, 2 spans 0xB0 to 0x12F. Cell 0 draws nothing. */
void Effect22_cell_queue(u8 column, u8 glyph, s16 y) {
    typedef struct { u8 u, v, u2, tpage; } Glyph_8010320C;
    typedef struct { unsigned addr : 24; unsigned len : 8; } Tag_8010320C;
    typedef struct {
        u32 tag, color;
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
    } Quad_8010320C;
    extern Glyph_8010320C Effect22_cell_tbl[];
    extern u8 *Draw_buf_now;
    Quad_8010320C *quad;
    Tag_8010320C *head;
    u8 u, v, u2;

    if (glyph != 0) {
        u = Effect22_cell_tbl[glyph].u;
        v = Effect22_cell_tbl[glyph].v;
        u2 = Effect22_cell_tbl[glyph].u2;
        quad = (*(Quad_8010320C **)0x1F800070)++;
        quad->tag = 0x09000000;
        quad->color = 0x2C808080;
        quad->clut = 0x7C00;
        quad->tpage = Effect22_cell_tbl[glyph].tpage;
        quad->v0 = v;
        quad->v1 = v;
        quad->u0 = u;
        quad->u1 = u2;
        quad->u2 = u;
        quad->v2 = v + 0xF;
        quad->u3 = u2;
        quad->v3 = v + 0xF;
        switch (column) {
        case 0:
            quad->x0 = 0x90 - (u2 - u);
            quad->y0 = y;
            quad->x1 = 0x90;
            quad->y1 = y;
            quad->x2 = 0x90 - (u2 - u);
            quad->y2 = y + 0x10;
            quad->x3 = 0x90;
            quad->y3 = y + 0x10;
            break;
        case 1:
            quad->x0 = 0x20;
            quad->y0 = y;
            quad->x1 = 0x11F;
            quad->y1 = y;
            quad->x2 = 0x20;
            quad->y2 = y + 0x10;
            quad->x3 = 0x11F;
            quad->y3 = y + 0x10;
            break;
        case 2:
        default:
            quad->x0 = 0xB0;
            quad->y0 = y;
            quad->x1 = 0x12F;
            quad->y1 = y;
            quad->x2 = 0xB0;
            quad->y2 = y + 0x10;
            quad->x3 = 0x12F;
            quad->y3 = y + 0x10;
            break;
        }
        head = (Tag_8010320C *)(Draw_buf_now + 0x78);
        ((Tag_8010320C *)quad)->addr = head->addr;
        head->addr = (u32)quad;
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

extern s8 Game_stage_no;
extern s32 Eve_work06_model_id_tbl[];
void *Eve_work_alloc(void);
s32 Model_find(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Spawns five event works of kind 6, variants 0 to 4, each with a model looked up from a list of ten ids
   (the second five when the stage number is not 2) and with this work's 0x20 flag, then closes itself.
   Old-style definition: the caller in this file passes its own argument straight through and is recorded
   as calling this with none. */
void Eve_work06_pieces_spawn(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (Game_stage_no != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = Eve_work_alloc();
        if (piece != NULL) {
            ((EVE_WORK06_OBJ_WORK *)piece)->flags = 1;
            ((EVE_WORK06_OBJ_WORK *)piece)->kind = 6;
            ((EVE_WORK06_OBJ_WORK *)piece)->variant = i;
            ((EVE_WORK06_OBJ_WORK *)piece)->strip_step = 0;
            ((EVE_WORK06_OBJ_WORK *)piece)->frame_count = 0;
            ((EVE_WORK06_OBJ_WORK *)piece)->is_copy = 1;
            ((EVE_WORK06_OBJ_WORK *)piece)->model = Model_find(Eve_work06_model_id_tbl[i + first]);
            if (((EVE_WORK06_OBJ_WORK *)work)->enable & 0x20) {
                ((EVE_WORK06_OBJ_WORK *)piece)->enable |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 0: moves the texture u of quad list entry 4 through four 64-wide columns, 8 frames each. */
void Eve_work06_uv0_play(EVE_WORK06_OBJ_WORK *work) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    Model_quads_get(model, work->model, 0, 4);
    Quad_uv_get(corner, model[2], 0);
    offset = (++work->frame_count & 0x18) << 3;
    corner[0] = offset + 6;
    corner[2] = offset + 1;
    corner[4] = offset + 0x3D;
    corner[6] = offset + 0x3F;
    Quad_uv_set(model[2], 0, (s32 *)corner);
}

typedef struct {
    u8 frame; /* which 48-wide cell of the texture strip to show */
    u8 hold;  /* frames to stay on it */
} StripStep;

extern StripStep Eve_work06_uv1_strip_tbl[];

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 1: runs a 14-step strip of {cell, hold} and sets the left and right u of the first quad of list
   entry 4 to the 48-wide cell. */
void Eve_work06_uv1_play(EVE_WORK06_OBJ_WORK *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, work->model, 0, 4);
    Quad_uv_get(uv, info[2], 0);
    work->frame_count++;
    if (work->frame_count == Eve_work06_uv1_strip_tbl[work->strip_step].hold) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 0xE) {
            work->strip_step = 0;
        }
    }
    left = Eve_work06_uv1_strip_tbl[work->strip_step].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 Eve_work06_uv2_hold_tbl[];

/* Variant 2: a 5-step strip on list entry 5, drawn mirrored. It takes the hold from its own table but the
   cell from the 14-step table of variant 1, which looks like a slip in the original game. */
void Eve_work06_uv2_play(EVE_WORK06_OBJ_WORK *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, work->model, 0, 5);
    Quad_uv_get(uv, info[2], 0);
    work->frame_count++;
    if (work->frame_count == Eve_work06_uv2_hold_tbl[work->strip_step * 2]) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 5) {
            work->strip_step = 0;
        }
    }
    left = Eve_work06_uv1_strip_tbl[work->strip_step].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Variant 3: a 9-step strip on list entry 6. Like variant 2 it takes the hold from its own table but the
   cell from the 14-step table of variant 1. */
void Eve_work06_uv3_play(EVE_WORK06_OBJ_WORK *work) {
    extern u8 Eve_work06_uv3_hold_tbl[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    Model_quads_get(info, work->model, 0, 6);
    Quad_uv_get(uv, info[2], 0);
    work->frame_count++;
    if (work->frame_count == Eve_work06_uv3_hold_tbl[work->strip_step * 2]) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 9) {
            work->strip_step = 0;
        }
    }
    uv[0] = left = Eve_work06_uv1_strip_tbl[work->strip_step].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

extern u8 Eve_work06_uv4_cell_tbl[];
extern u8 Eve_work06_uv4_hold_tbl[];

/* Variant 4: a 12-step animation. The cell picks a 40x40 square in a sheet 6 wide; rewrites the texture
   corners of the first two quads of list entry 7. */
void Eve_work06_uv4_play(EVE_WORK06_OBJ_WORK *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work->frame_count == Eve_work06_uv4_hold_tbl[work->strip_step * 2]) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 0xC) {
            work->strip_step = 0;
        }
    }
    cell = Eve_work06_uv4_cell_tbl[work->strip_step * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    Model_quads_get(out, work->model, 0, 7);
    Quad_uv_get(uv, out[2], 0);
    uv[0] = x + 0x23;
    uv[2] = x + 0x26;
    uv[4] = x + 4;
    uv[6] = x + 1;
    uv[1] = y + 0x54;
    uv[3] = y + 0x67;
    uv[5] = y + 0x54;
    uv[7] = y + 0x67;
    Quad_uv_set(out[2], 0, (s32 *)uv);
    Quad_uv_get(uv, out[2], 1);
    uv[0] = x + 0x20;
    uv[2] = x + 0x23;
    uv[4] = x + 7;
    uv[6] = x + 4;
    uv[1] = y + 0x41;
    uv[3] = y + 0x54;
    uv[5] = y + 0x41;
    uv[7] = y + 0x54;
    Quad_uv_set(out[2], 1, (s32 *)uv);
}

/* Does nothing. */
void Eve_work06_empty(EVE_WORK *work) {
}

void Eve_work06_pieces_spawn();
extern s32 (*Eve_work06_variant_tbl[])();

/* Entry of event work kind 0x06: while byte 0xF is 0 it spawns five copies of itself and closes; a copy
   (0xF is 1) animates a texture by its variant (byte 3). */
void Eve_work06_main(EVE_WORK06_OBJ_WORK *work) {
    if (work->is_copy == 0) {
        Eve_work06_pieces_spawn();
        return;
    }
    Eve_work06_variant_tbl[work->variant]();
}

