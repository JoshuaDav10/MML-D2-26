#include "common.h"
#include "memory_map.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_script_state.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Big_actor05_r4_act0_step_tbl[])(u8 *);
extern void (*Big_actor05_r4_act9_step_tbl[])(u8 *);
extern void (*Big_actor06_r4_act3_step_tbl[])(u8 *);
extern void (*Big_actor06_r4_act4_step_tbl[])(u8 *);
extern void (*Big_actor06_r4_act9_step_tbl[])(u8 *);
extern void (*Big_actor06_r4_act_tbl[])(u8 *);
extern void (*Big_actor07_r4_act_tbl[])(u8 *);
extern void (*Effect00_v1_mode_tbl[])(u8 *);
extern void (*Effect07_variant_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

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

#include "stage_screen_setup.h"

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern s32 Stage_area_bg_tbl[];
extern void *Stage_obj_list_tbl[];
extern void *Stage_area_exit_tbl[];
extern StageScreenEntry Stage_area_light_tbl[];
extern StageScreenPart Stage_block_look_tbl[];
extern s32 Stage_area_block_look_index_tbl[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);

/* Sets up the area being entered: its background layers, the map grid record, the objects of its
   placement list and its block looks. Passes 0 to Area_map_set, so no on-screen map is armed. */
void Stage_area_enter(void) {
    s8 *area = &Game_area_no;
    s32 i;
    void *objects;

    Bg_init(Stage_area_bg_tbl[*area]);
    i = *area;
    objects = Stage_obj_list_tbl[i];
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[i].data;
    STAGE_TEX_SLOT->buffer = MEM_STAGE_IDX;
    STAGE_TEX_SLOT->table = Stage_area_exit_tbl[i];
    Obj_list_create(objects, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area]], &Stage_area_light_tbl[*area]);
    Area_map_set(0);
}

void Sce_flag_on(s32);
extern u8 Sce_area_step;
/* Area routine, step 0: sets story flag 0x600 and moves the area step on. In this stage the list that the
   event check reads starts a scene for that flag. */
void St02_area_flag_set(void) {
    u8 *step;

    Sce_flag_on(0x600);
    step = &Sce_area_step;
    (*step)++;
}

typedef struct { u16 flag; u8 id, pad; } Event100238;
extern Event100238 St02_event_flag_tbl[];
extern s32 Sce_flag_test(s32);
extern void Sce_event_start(s32);
extern void St02_area_flag_set(void);

/* The area routine, run each frame outside scenes. On step 0 it first calls the routine that sets flag
   0x600. It then starts the scene of the first list entry whose flag is set (the list ends at flag
   0xFFFF). */
void Stage_event_check(void) {
    Event100238 *entry;

    if (Sce_area_step == 0) {
        St02_area_flag_set();
    }
    for (entry = St02_event_flag_tbl; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test(entry->flag) != 0) {
            Sce_event_start(entry->id);
            break;
        }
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

/* Asks to move in place (mode -1) to area `area` of stage 2: position and heading 0, no screen fades.
   The scene's cue routines use it to change what is behind the actors. */
void St02_area_change_set(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 2;
    Area_change_area_no = area;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

#include "stage_w3_tag.h"
extern u8 *Draw_buf_now;
void SetDrawMode(void *, s32, s32, s32, void *);

/* Draws a half-transparent rectangle over the whole 320x240 screen in the colour
   (r, g, b), mixed by the console's blend mode abr (0 to 3). Lasts one frame. */
void Screen_tint_draw(u8 r, u8 g, u8 b, u16 abr) {
    TILE_PRIM *tile = *(u8 **)0x1F800070;
    u8 *mode;
    u8 *context;

    tile->word_count = 3;
    tile->prim_code = 0x60;
    tile->width = 0x140;
    tile->green = g;
    tile->screen_y = 0;
    tile->screen_x = 0;
    tile->height = 0xF0;
    tile->red = r;
    tile->blue = b;
    tile->prim_code |= 2;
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

extern s8 Bg_layers;
extern s8 Bg_layer1_flags;
extern s8 Bg_layer2_flags;
extern u8 *Scene04_effect_ptr;
extern s8 Scene04_tint_on;
extern s8 Scene04_tint_r;
extern s8 Scene04_tint_g;
extern s8 Scene04_tint_b;
extern s8 Scene04_tint_abr;

/* Cue of shot 0. Frame 0: background layer 2 on and layers 0 and 1 off; a 0x60 added screen tint on.
   Frame 0xBF: places the slot 3 actor at z 0x650, starts its action 2 and shows it. Frame 0x15D: hides
   the effect the cue start made, ends the tint and darkens the actor's colour. */
void Scene04_cue_0_0(SCENE_WORK *scene) {
    OBJ_WORK *target;

    if (scene->cue_time == 0) {
        Bg_layer2_flags = 3;
        Scene04_tint_b = 0x60;
        Scene04_tint_g = 0x60;
        Scene04_tint_r = 0x60;
        Bg_layer1_flags = 0;
        Bg_layers = 0;
        Scene04_tint_on = 1;
        Scene04_tint_abr = 1;
    }
    if (scene->cue_time == 0xBF) {
        target = scene->actors[3];
        target->z_fixed = 0x6500000;
        target->x_fixed = 0;
        target->y_fixed = 0;
        target->act = 2;
        target->step = 0;
        target->flags |= 2;
    }
    if (scene->cue_time == 0x15D) {
        Scene04_effect_ptr[0xD] = 0;
        target = scene->actors[3];
        Scene04_tint_on = 0;
        target->color = 0x1884;
    }
}

extern s32 Bg_layer0_scroll_y;
extern s32 Bg_layer1_scroll_y;
extern s32 Scene04_effect_x_fixed;
extern u32 Scene04_effect_y_fixed;

typedef struct { s32 y; } LayerPos80100524;

/* Cue of shot 1. Frame 0: background layers 0 and 1 on and layer 2 off; the slot 3 actor to action 6 at the
   origin; shows the scene's effect. For 180 frames both layers' vertical scroll falls, the effect moves down
   the screen and an added screen tint rises toward 0x60. */
void Scene04_cue_1_0(SCENE_WORK *scene) {
    OBJ_WORK *target;
    LayerPos80100524 *layer;
    u32 effect_y;

    if (scene->cue_time == 0) {
        Bg_layers = 3;
        Bg_layer1_flags = 3;
        Bg_layer2_flags = 0;
        Bg_layer0_scroll_y = 0xF00000;
        Bg_layer1_scroll_y = 0xF00000;
        target = *(u8 **)((u8 *)&scene->actors[3]);
        Scene04_effect_x_fixed = 0x500000;
        Scene04_effect_y_fixed = 0xFF060000;
        target->act = 6;
        target->x_fixed = 0;
        target->y_fixed = 0;
        target->z_fixed = 0;
        target->step = 0;
        target->color = 0x4210;
        ((EFFECT_WORK *)Scene04_effect_ptr)->xD = 1;
        Scene04_tint_on = 1;
    }
    if (scene->cue_time < 0xB4) {
        layer = (LayerPos80100524 *) &Bg_layer0_scroll_y;
        layer->y -= 0x15555;
        Bg_layer1_scroll_y -= 0x15555;
        effect_y = Scene04_effect_y_fixed + 0x15555;
        *(s16 *)((u8 *)&((EFFECT_WORK *)Scene04_effect_ptr)->y) = effect_y >> 16;
        Scene04_effect_y_fixed = effect_y;
        Scene04_tint_on = 1;
        Scene04_tint_abr = 1;
        Scene04_tint_r = Scene04_tint_g = Scene04_tint_b = scene->cue_time * 0x60 / 180;
    }
}

/* Does nothing. */
void Scene04_cue_empty_unused(void) {
}

/* Cue of shot 2. Frame 0: hides the scene's effect and tint; layers 0 and 1 off and layers 7 and 10 on,
   scrolling vertically; puts a sprite that follows the slot 3 actor (offset 1000, 0, -500). */
void Scene04_cue_2_0(SCENE_WORK *scene) {
    extern s8 Bg_layers;
    extern s8 Bg_layer1_flags;
    extern s8 Bg_layer7_flags;
    extern s8 Bg_layer10_flags;
    extern s16 Bg_layer10_speed_y;
    extern u8 *Scene04_effect_ptr;
    extern s8 Scene04_tint_on;
    extern s16 Bg_layer7_speed_y;
    extern s8 Bg_layer10_blend;
    s32 Effect07_follow_spawn(u8 *, s32, s32, s32);

    s32 on = 3; /* both parts start in the same state */

    if (scene->cue_time == 0) {
        Scene04_tint_on = 0;
        Scene04_effect_ptr[0xD] = 0;
        Bg_layer7_speed_y = 0x80;
        Bg_layer10_speed_y = 0x100;
        Bg_layer1_flags = 0;
        Bg_layers = 0;
        Bg_layer7_flags = on;
        Bg_layer10_flags = on;
        Bg_layer10_blend = 1;
        Effect07_follow_spawn(*(u8 **)((u8 *)&scene->actors[3]), 0x3E8, 0, -0x1F4);
    }
}

s32 Obj_work_flag_change(s32, s32);
extern s8 Bg_layers;
extern s32 Bg_layer0_scroll_y;
extern s16 Bg_layer0_speed_x;
extern s8 Bg_layer1_flags;
extern s32 Bg_layer1_scroll_y;
extern s8 Bg_layer7_flags;
extern s8 Bg_layer10_flags;

/* Cue of shot 3 part 0. Frame 0: area 1; frees the stage's effects; shows the actors of slots 0, 1, 2 and
   4 and hides slot 3; layers 0 and 1 on, 7 and 10 off; layer 0 scrolls sideways at -0x50. */
void Scene04_cue_3_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;
    OBJ_WORK *slot1;
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;
    OBJ_WORK *slot4;

    if (scene->cue_time == 0) {
        St02_area_change_set(1U);
        Obj_work_flag_change(0x40, 0x80);
        slot0 = scene->actors[0];
        slot0->flags |= 2;
        slot1 = scene->actors[1];
        slot1->flags |= 2;
        slot2 = scene->actors[2];
        slot2->flags |= 2;
        slot3 = scene->actors[3];
        slot3->flags &= 0xFD;
        slot4 = scene->actors[4];
        slot4->flags |= 2;
        Bg_layers = 3;
        Bg_layer1_scroll_y = 0;
        Bg_layer0_scroll_y = 0;
        Bg_layer0_speed_x = -0x50;
        Bg_layer1_flags = 3;
        Bg_layer7_flags = 0;
        Bg_layer10_flags = 0;
    }
}

/* Does nothing. */
void Scene04_cue_3_1(void) {
}

/* Cue of shot 3 part 2. Frame 0: places the slot 0 actor and sets its action 0. The z word is written
   twice and x not at all; the first value (-0x900) is the x that the actor was spawned with. */
void Scene04_cue_3_2(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->z_fixed = 0xF7000000;
        actor->y_fixed = 0xFE8D0000;
        actor->z_fixed = 0xFFA80000;
        actor->act = 0;
        actor->step = 0;
    }
}

/* Does nothing. */
void Scene04_cue_3_3(void) {
}

/* Cue of shot 3 part 4. Frame 0: places the slot 0 actor, action 1, heading 0; slot 1 actor to action 3.
   Frame 0x6C: slot 0 actor to action 2. */
void Scene04_cue_3_4(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[0];
    if (scene->cue_time == 0) {
        actor->x_fixed = 0xF6C10000;
        actor->y_fixed = 0xFF9F0000;
        actor->z_fixed = 0xFEA00000;
        actor->act = 1;
        actor->step = 0;
        actor->heading = 0;
        actor = (void *)scene->actors[1];
        actor->act = 3;
        actor->step = 0;
    }
    if (scene->cue_time == 0x6C) {
        actor->act = 2;
        actor->step = 0;
    }
}

/* Cue of shot 3 part 5. Slot 1 actor to action 0 on frame 0; slot 0 actor to action 3 on frame 0x32. */
void Scene04_cue_3_5(SCENE_WORK *scene) {
    OBJ_WORK *actor = scene->actors[0];

    if (scene->cue_time == 0x32) {
        actor->act = 3;
        actor->step = 0;
    }
    actor = scene->actors[1];
    if (scene->cue_time == 0) {
        actor->act = 0;
        actor->step = 0;
    }
}

/* Cue of shot 3 part 6. Slot 1 actor to action 3 on frame 0x1E and to action 4 on frame 0xB4. */
void Scene04_cue_3_6(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[1];
    if (scene->cue_time == 0x1E) {
        actor->act = 3;
        actor->step = 0;
    }
    if (scene->cue_time == 0xB4) {
        actor->act = 4;
        actor->step = 0;
    }
}

/* A cue routine that no entry of this scene's cue list names: slot 0 actor to action 4 on frame 0. */
void Scene04_slot0_act4_unused(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[0];
    if (scene->cue_time == 0) {
        actor->act = 4;
        actor->step = 0;
    }
}

/* Cue of shot 3 part 8. Frame 0: slot 0 actor to action 5 with its byte 0xD set, slot 1 actor to
   action 3, layer 0 stops scrolling sideways. Frame 0x4F: clears that byte 0xD. */
void Scene04_cue_3_8(SCENE_WORK *scene) {
    OBJ_WORK *target;

    if (scene->cue_time == 0) {
        target = scene->actors[0];
        target->act = 5;
        target->step = 0;
        target->xD = 1;
        target = scene->actors[1];
        target->act = 3;
        target->step = 0;
        Bg_layer0_speed_x = 0;
    }
    if (scene->cue_time == 0x4F) {
        target = scene->actors[0];
        target->xD = 0;
    }
}

/* Cue of shot 3 part 9. Frame 0: layer 0 scrolls sideways at -0x50. */
void Scene04_cue_3_9(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layer0_speed_x = -0x50;
    }
}

/* Cue of shot 3 part 10. Frame 0: slot 1 actor to action 5; layer 0 scrolls sideways at 0x50. */
void Scene04_cue_3_10(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 5;
        actor->step = 0;
        Bg_layer0_speed_x = 0x50;
    }
}

extern s32 Bg_layer10_scroll_x;
extern s32 Bg_layer10_scroll_y;
extern s16 Bg_layer10_speed_x;
extern s16 Bg_layer10_speed_y;
s32 Effect07_spawn(u8 *, s32, s32, s32, s32);
s32 Effect07_follow_spawn(u8 *, s32, s32, s32);

#define W4PART(n) (*(u8 **)(work + (n)))
/* Cue of shot 4. Frame 0: area 0; layers 7 and 10 on and 0 and 1 off; only the slot 3 actor is shown and
   a sprite follows it; frees the stage's effects. Every 8th frame a rising sprite comes off that actor. */
void Scene04_cue_4_0(u8 *work) {
    s32 hide;

    if (((SCENE_WORK *)work)->cue_time == 0) {
        St02_area_change_set(0);
        Bg_layer7_flags = 3;
        Bg_layer10_flags = 3;
        Bg_layer1_flags = 0;
        Bg_layers = 0;
        Bg_layer10_scroll_x = 0;
        Bg_layer10_scroll_y = 0;
        Bg_layer10_speed_x = 0;
        Bg_layer10_speed_y = 0x100;
        hide = ~2;
        W4PART(0x24)[0] &= hide;
        W4PART(0x28)[0] &= hide;
        W4PART(0x2C)[0] &= hide;
        W4PART(0x30)[0] |= 2;
        W4PART(0x34)[0] &= hide;
        Obj_work_flag_change(0x40, 0x80);
        Effect07_follow_spawn(W4PART(0x30), 0x3E8, 0, -0x1F4);
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(W4PART(0x30), 0x190, -0x64, 0x12C, 1);
    }
}

u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);

/* Cue of shot 5. Frame 0: area 1; layer 10 off; slot 2 actor shown, slot 3 hidden; darkens the screen
   (0x20 subtracted) and places two effects of kind 0, each already run for 0x1E frames. */
void Scene04_cue_5_0(SCENE_WORK *scene) {
    s16 pos[4];

    if (scene->cue_time == 0) {
        St02_area_change_set(1);
        Bg_layer10_flags = 0;
        ((OBJ_WORK *)*(void **)&scene->actors[2])->flags |= 2;
        ((s8 *)scene->actors[3])[0] &= ~2;
        Scene04_tint_on = 1;
        Scene04_tint_b = 0x20;
        Scene04_tint_g = 0x20;
        Scene04_tint_r = 0x20;
        Scene04_tint_abr = 2;
        Obj_work_flag_change(0x40, 0x80);
        pos[0] = -0x7DA;
        pos[1] = -0x17;
        pos[2] = 0x82A;
        Effect00_emitter_spawn((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
        pos[0] = -0x7BC;
        pos[1] = -0x64;
        pos[2] = 0x88E;
        Effect00_emitter_spawn((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
    }
}

s32 Obj_work_flag_change(s32, s32);
s32 Effect07_spawn(u8 *, s32, s32, s32, s32);
s32 Effect07_follow_spawn(u8 *, s32, s32, s32);
extern s32 Bg_layer10_scroll_x;
extern s32 Bg_layer10_scroll_y;
extern s16 Bg_layer10_speed_x;
extern s16 Bg_layer10_speed_y;
extern s8 Scene04_tint_on;

/* Cue of shot 6. Frame 0: area 0; ends the screen tint; hides the slot 2 actor and shows slot 3; layer 10
   on, scrolling vertically; a sprite follows the actor. Every 8th frame a rising sprite comes off it. */
void Scene04_cue_6_0(SCENE_WORK *scene) {
    OBJ_WORK *slot2;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        St02_area_change_set(0U);
        slot2 = scene->actors[2];
        Scene04_tint_on = 0;
        slot2->flags &= 0xFD;
        slot3 = scene->actors[3];
        slot3->flags |= 2;
        Obj_work_flag_change(0x40, 0x80);
        Bg_layer10_flags = 3;
        Bg_layer10_scroll_x = 0;
        Bg_layer10_scroll_y = 0;
        Bg_layer10_speed_x = 0;
        Bg_layer10_speed_y = 0x100;
        Effect07_follow_spawn(*(u8 **)((u8 *)&scene->actors[3]), 0x3E8, 0, -0x1F4);
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(scene->actors[3], 0x190, -0x64, 0x12C, 1);
    }
}

/* Cue of shot 7. Frame 0: area 1; layers 0 and 1 on, 7 and 10 off; places the slot 0 actor; slot 1 actor
   to action 6 with script byte 1; shows slots 0, 1 and 4 and hides slot 3. Frame 0xC8: script byte 0. */
void Scene04_cue_7_0(SCENE_WORK *scene) {
    OBJ_WORK *other;
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        St02_area_change_set(1);
        Bg_layer1_flags = 3;
        Bg_layers = 3;
        Bg_layer10_flags = 0;
        Bg_layer7_flags = 0;
        actor = *scene->actors;
        actor->x_fixed = 0xF6500000;
        actor->y_fixed = 0xFF9F0000;
        actor->z_fixed = 0xFF700000;
        actor->flags |= 2;
        actor = scene->actors[1];
        actor->act = 6;
        actor->step = 0;
        actor->xC = 1;
        actor->flags |= 2;
        other = scene->actors[3];
        other->flags &= 0xFD;
        other = scene->actors[4];
        other->flags |= 2;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (scene->cue_time == 0xC8) {
        actor = scene->actors[1];
        actor->xC = 0;
    }
}

/* Cue of shot 8. Frame 0: slot 0 actor to heading 0x400 and action 6. */
void Scene04_cue_8_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->heading = 0x400;
        actor->act = 6;
        actor->step = 0;
    }
}

extern s8 Bg_layer2_flags;
extern s8 Bg_layer3_flags;

/* Cue of shot 9. Frame 0: background layers 0, 1, 2 and 7 off, layer 3 on. */
void Scene04_cue_9_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layer7_flags = 0;
        Bg_layer2_flags = 0;
        Bg_layer1_flags = 0;
        Bg_layers = 0;
        Bg_layer3_flags = 3;
    }
}

/* Cue of shot 10 part 0. Frame 0: hides the slot 0 actor; slot 1 actor to action 2; layer 3 off and
   layers 0 and 1 on. Every 8th frame a rising sprite comes off the slot 3 actor. */
void Scene04_cue_10_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot0 = scene->actors[0];
        slot0->flags &= 0xFD;
        slot1 = (void *)scene->actors[1];
        slot1->act = 2;
        slot1->step = 0;
        Bg_layer3_flags = 0;
        Bg_layer1_flags = 3;
        Bg_layers = 3;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(scene->actors[3], 0x190, -0x64, 0x12C, 1);
    }
}

/* Does nothing. */
void Scene04_cue_10_1(void) {
}

extern s8 Bg_layer6_flags;
extern s16 Bg_layer6_speed_y;
extern s32 Bg_layer6_scroll_x;
extern s32 Bg_layer6_scroll_y;

/* Cue of shot 11. Frame 0: area 0; only the slot 3 actor is shown, at the origin with action 1; layer 6
   on and layers 0 and 1 off. Layer 6 scrolls vertically, faster each frame, and every 8th frame a rising
   sprite comes off the actor. */
void Scene04_cue_11_0(u8 *scene) {
    u8 *actor;
    s16 *speed_y;

    if (((SCENE_WORK *)scene)->cue_time == 0) {
        s32 hide = ~2;

        St02_area_change_set(0);
        actor = *(u8 **)&((SCENE_WORK *)scene)->actors[3];
        *(u8 *)((u8 *)&((OBJ_WORK *)actor)->act) = 1;
        *(s32 *)((u8 *)&((OBJ_WORK *)actor)->x_fixed) = 0;
        *(s32 *)((u8 *)&((OBJ_WORK *)actor)->y_fixed) = 0;
        *(s32 *)((u8 *)&((OBJ_WORK *)actor)->z_fixed) = 0;
        *(u8 *)((u8 *)&((OBJ_WORK *)actor)->step) = 0;
        Bg_layer6_flags = 3;
        Bg_layer1_flags = 0;
        Bg_layers = 0;
        Bg_layer6_scroll_y = 0;
        Bg_layer6_scroll_x = 0;
        Bg_layer6_speed_y = -0x200;
        actor = *(u8 **)&((SCENE_WORK *)scene)->actors[0];
        actor[0] &= hide;
        actor = *(u8 **)&((SCENE_WORK *)scene)->actors[1];
        actor[0] &= hide;
        actor = *(u8 **)&((SCENE_WORK *)scene)->actors[2];
        actor[0] &= hide;
        actor = *(u8 **)&((SCENE_WORK *)scene)->actors[4];
        actor[0] &= hide;
        actor = *(u8 **)&((SCENE_WORK *)scene)->actors[3];
        actor[0] |= 2;
    }
    speed_y = &Bg_layer6_speed_y;
    *(u16 *)speed_y -= 6;
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(*(u8 **)&((SCENE_WORK *)scene)->actors[3], 0x190, -0x64, 0x12C, 1);
    }
}

extern s16 Bg_layer6_speed_y;

/* A cue routine that no entry of this scene's cue list names: slot 3 actor to the origin with action 3,
   layer 6 scrolling vertically at -0x80, a rising sprite off the actor every 8th frame. */
void Scene04_unused_actor3_rise(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[3];
        actor->x_fixed = 0;
        actor->y_fixed = 0;
        actor->z_fixed = 0;
        actor->act = 3;
        actor->step = 0;
        Bg_layer6_speed_y = -0x80;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(scene->actors[3], 0x190, -0x64, 0x12C, 1);
    }
}

extern u16 Bg_layer6_speed_x;
/* Cue of shot 12 part 0. Frame 0: resets layer 6's scroll, speed x -0x400; slot 3 actor to the origin,
   action 0, heading 0; frees the stage's effects. After frame 0x72 both speeds rise each frame. Every 8th
   frame a rising sprite comes off the actor. */
void Scene04_cue_12_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        Bg_layer6_scroll_y = 0;
        Bg_layer6_scroll_x = 0;
        Bg_layer6_speed_y = 0;
        *(s16 *)&Bg_layer6_speed_x = -0x400;
        actor = *(u8 **)((u8 *)&scene->actors[3]);
        actor->x_fixed = 0;
        actor->y_fixed = 0;
        actor->z_fixed = 0;
        actor->act = 0;
        actor->step = 0;
        actor->heading = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (scene->cue_time >= 0x73) {
        u16 *speed_x = &Bg_layer6_speed_x;
        *speed_x += 0xB;
        Bg_layer6_speed_y += 0x21;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(scene->actors[3], 0x190, -0x64, 0x12C, 1);
    }
}

/* Cue of shot 12 part 1. Raises layer 6's sideways speed by 0x16 a frame; every 8th frame a rising
   sprite comes off the slot 3 actor. */
void Scene04_cue_12_1(SCENE_WORK *scene) {
    u16 *speed_x = &Bg_layer6_speed_x;

    *speed_x += 0x16;
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(scene->actors[3], (s32)0x190, (s32)-0x64, (s32)0x12C, 1);
    }
}

/* Cue of shot 12 part 2. Every 8th frame a rising sprite comes off the slot 3 actor. */
void Scene04_cue_12_2(SCENE_WORK *scene) {
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        Effect07_spawn(scene->actors[3], 0x190, -0x64, 0x12C, 1);
    }
}

/* Cue of shot 13. Frame 0: area 1; shows the slot 2 actor, frees the stage's effects and places three
   effects of kind 0, each already run for 0x1E frames. Every frame darkens the screen (0x20 subtracted). */
void Scene04_cue_13_0(SCENE_WORK *scene) {
    s16 pos[4];

    if (scene->cue_time == 0) {
        St02_area_change_set(1);
        *scene->actors[2] |= 2;
        Obj_work_flag_change(0x40, 0x80);
        pos[0] = -0x7DA;
        pos[1] = -0x17;
        pos[2] = 0x82A;
        Effect00_emitter_spawn((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
        pos[0] = -0x7BC;
        pos[1] = -0x64;
        pos[2] = 0x88E;
        Effect00_emitter_spawn((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
        pos[0] = -0x794;
        pos[1] = -0x14;
        pos[2] = 0x834;
        Effect00_emitter_spawn((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
    }
    Scene04_tint_on = 1;
    Scene04_tint_b = 0x20;
    Scene04_tint_g = 0x20;
    Scene04_tint_r = 0x20;
    Scene04_tint_abr = 2;
}

/* Cue of shot 14 part 0. Frame 0: shows the actors of slots 0, 1 and 4; slot 1 to action 0; layer 6
   scrolls sideways at -0x50; frees the stage's effects. The screen tint is kept off. */
void Scene04_cue_14_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[0];
        actor->flags |= 2;
        actor = scene->actors[1];
        actor->flags |= 2;
        *scene->actors[4] |= 2;
        actor->act = 0;
        actor->step = 0;
        *(s16 *)&Bg_layer6_speed_x = -0x50;
        Bg_layer6_speed_y = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    Scene04_tint_on = 0;
}

/* Cue of shot 14 part 1. Frame 0: places the slot 0 actor, action 7, heading 0. */
void Scene04_cue_14_1(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->act = 7;
        actor->x_fixed = 0xF6C00000;
        actor->y_fixed = 0xFF9F0000;
        actor->step = 0;
        actor->z_fixed = 0xFE620000;
        actor->heading = 0;
    }
}

extern s8 Bg_layer8_flags;
extern s8 Bg_layer9_flags;
extern u8 Scene04_shake_mode;
extern s32 Bg_layer8_scroll_x, Bg_layer8_scroll_y, Bg_layer9_scroll_x, Bg_layer9_scroll_y;
extern s16 Bg_layer8_speed_y, Bg_layer9_speed_y;

/* Cue of shot 15. Frame 0: layer 6 off; layers 8 and 9 on at scroll y 0xAE, moving vertically at 0x18
   and 0x10. Frame 0x28: sideways view shake (mode 2). */
void Scene04_cue_15_0(SCENE_WORK *scene) {
s8 on; s32 scroll_y;
    if (scene->cue_time == 0) {
        on = 3; do { scroll_y = 0xAE0000; } while (0);
        Bg_layer8_speed_y = 0x18; Bg_layer6_flags = 0;Bg_layer8_flags = on; Bg_layer8_scroll_x = 0; Bg_layer8_scroll_y = scroll_y;Bg_layer9_flags = on; Bg_layer9_scroll_x = 0; Bg_layer9_scroll_y = scroll_y;Bg_layer9_speed_y = 0x10;
    }
    if (scene->cue_time == 0x28) {
        Scene04_shake_mode = 2;
    }
}

extern s8 Bg_layer8_flags;
extern s8 Bg_layer9_flags;

/* Cue of shot 16. Turns background layers 8 and 9 off while the scene's countdown at 0xC is 0, which it is
   in every frame of the cues. The other cue routines test the cue clock at 0x10 here. */
void Scene04_cue_16_0(SCENE_WORK *scene) {
    if (scene->timer == 0) {
        Bg_layer9_flags = 0;
        Bg_layer8_flags = 0;
    }
}

/* Cue of shot 17. Frame 0: area 0; layers 4 and 5 on at scroll x 0x140, speed x -0xE8B; only the slot 3
   actor is shown, at the origin with action 4; no shake. The speed y rises for 0x16 frames, then speed x
   turns round; frame 0x2C stops both layers. */
void Scene04_cue_17_0(SCENE_WORK *scene) {
    extern s8 Bg_layer4_flags;
    extern s8 Bg_layer5_flags;
    extern u8 Scene04_shake_mode;
    extern s32 Bg_layer4_scroll_x, Bg_layer4_scroll_y, Bg_layer5_scroll_x, Bg_layer5_scroll_y;
    extern s16 Bg_layer4_speed_x, Bg_layer5_speed_x, Bg_layer5_speed_y;
    extern s16 Bg_layer4_speed_y[];
    OBJ_WORK *actor;
    s8 on; /* 3 first, then the mask that clears bit 1 */

    if (scene->cue_time == 0) {
        St02_area_change_set(0);
        on = 3;
Bg_layer4_scroll_x = 0x1400000;
Bg_layer5_scroll_x = 0x1400000;
Bg_layer4_flags = on;
Bg_layer4_scroll_y = 0;
Bg_layer5_flags = on;
Bg_layer5_scroll_y = 0;
Bg_layer5_speed_x = -0xE8B;
Bg_layer4_speed_x = -0xE8B;
Bg_layer5_speed_y = 0;
Bg_layer4_speed_y[0] = 0;
        actor = *(u8 **)((u8 *)&scene->actors[3]);
        actor->x_fixed = 0;
        actor->y_fixed = 0;
        actor->z_fixed = 0;
        actor->act = 4;
        actor->step = 0;
        actor->flags |= 2;
        on = -3;
        actor = scene->actors[0];
        actor->flags &= on;
        actor = scene->actors[1];
        actor->flags &= on;
        actor = scene->actors[2];
        actor->flags &= on;
        actor = scene->actors[4];
        actor->flags &= on;
        Scene04_shake_mode = 0;
    }
    if (scene->cue_time < 0x16) {
        Bg_layer4_speed_y[0] += 0xFE;
        Bg_layer5_speed_y += 0xFE;
    }
    if (scene->cue_time == 0x16) {
        Bg_layer5_speed_x = 0xE8B;
        Bg_layer4_speed_x = 0xE8B;
    }
    if (scene->cue_time == 0x2C) {
        Bg_layer5_speed_x = 0;
        Bg_layer4_speed_x = 0;
        Bg_layer5_speed_y = 0;
        Bg_layer4_speed_y[0] = 0;
    }
}

s32 Obj_work_flag_change(s32, s32);
extern s8 Bg_layer4_flags;
extern s8 Bg_layer5_flags;
extern s8 Bg_layer6_flags;

/* Cue of shot 18. Frame 0: area 2; layer 6 on and layers 4 and 5 off; places the slot 3 actor, action 5;
   frees the stage's effects. */
void Scene04_cue_18_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        St02_area_change_set(2U);
        Bg_layer6_flags = 3;
        Bg_layer4_flags = 0;
        Bg_layer5_flags = 0;
        Bg_layer6_speed_y = 0;
        actor = *(void **)&scene->actors[3];
        actor->x_fixed = 0x07D00000;
        actor->y_fixed = 0xFA880000;
        actor->z_fixed = 0xE8900000;
        actor->act = 5;
        actor->step = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
}

extern u8 Scene04_shake_mode;

/* Cue of shot 19 part 0. Frame 0: area 1; slot 0 and 1 actors to action 8 and shown, slot 4 shown;
   vertical view shake (mode 1). */
void Scene04_cue_19_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        St02_area_change_set(1);
        actor = scene->actors[0];
        actor->act = 8;
        actor->step = 0;
        actor->flags |= 2;
        actor = scene->actors[1];
        actor->act = 8;
        actor->step = 0;
        actor->flags |= 2;
        *scene->actors[4] |= 2;
        Scene04_shake_mode = 1;
    }
}

/* Cue of shot 19 part 1. Frame 0: slot 0 and 1 actors to action 9; ends the view shake. */
void Scene04_cue_19_1(SCENE_WORK *scene) {
    OBJ_WORK *target;

    if (scene->cue_time == 0) {
        target = scene->actors[0];
        target->act = 9;
        target->step = 0;
        target = scene->actors[1];
        target->act = 9;
        target->step = 0;
        Scene04_shake_mode = 0;
    }
}

/* Cue of shot 20. Frame 0: hides the slot 1 actor (the same line three times), places two effects of
   kind 0 and asks for area 3. Frame 0x3B: frees the stage's effects. */
void Scene04_cue_20_0(SCENE_WORK *scene) {
    s16 position[4];

    if (scene->cue_time == 0) {
        **(s8 **)&scene->actors[1] &= ~2;
        **(s8 **)&scene->actors[1] &= ~2;
        **(s8 **)&scene->actors[1] &= ~2;
        position[0] = 0x12C;
        position[1] = -0x1F4;
        position[2] = 0x1900;
        Effect00_emitter_spawn((u16 *)position, 0x30, 1, 0x1E, -3, 1);
        position[0] = -0x12C;
        position[1] = -0x190;
        position[2] = 0x1900;
        Effect00_emitter_spawn((u16 *)position, 0x30, 1, 0x1E, -2, 1);
        St02_area_change_set(3);
    }
    if (scene->cue_time == 0x3B) {
        Obj_work_flag_change(0x40, 0x80);
    }
}

/* Cue of shot 21. Frame 0: area 1; places the slot 2 actor, action 2, and shows it; places three effects
   of kind 0. Every frame darkens the screen (0x20 subtracted). */
void Scene04_cue_21_0(SCENE_WORK *scene) {
    s16 pos[4];

    if (scene->cue_time == 0) {
        OBJ_WORK *actor;

        St02_area_change_set(1);
        actor = scene->actors[2];
        actor->act = 2;
        actor->x_fixed = 0xF8680000;
        actor->z_fixed = 0x08000000;
        actor->step = 0;
        actor->y_fixed = 0;
        actor->heading = 0x130;
        actor->flags |= 2;
        pos[0] = -0x7EE;
        pos[1] = -0x17;
        pos[2] = 0x802;
        Effect00_emitter_spawn((u16 *)pos, 0x10, 0, 0x1E, -2, 1);
        pos[0] = -0x76C;
        pos[1] = -0xA;
        pos[2] = 0x7EE;
        Effect00_emitter_spawn((u16 *)pos, 0x10, 0, 0x1E, -2, 1);
        pos[0] = -0x7C6;
        pos[1] = 0;
        pos[2] = 0x866;
        Effect00_emitter_spawn((u16 *)pos, 0x10, 0, 0x1E, -2, 1);
    }
    Scene04_tint_on = 1;
    Scene04_tint_b = 0x20;
    Scene04_tint_g = 0x20;
    Scene04_tint_r = 0x20;
    Scene04_tint_abr = 2;
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(u8 *);
void *Effect_alloc();
void *Eve_work_alloc(void);
extern u8 *Sce_camera_script;
extern u8 Scene04_camera_script[];
extern u8 Scene04_actor_tbl[];
extern u8 Scene04_cue_tbl[];

/* Sets the scene's cues going: takes the camera, spawns the five scene actors (slots 0 to 4), one effect
   of kind 1 (kept for the cues to show and hide), one event work of kind 6 and four of kind 4 (variants
   0xA to 0xD), ends any shake and points the scene at its cue list. */
void Scene04_cue_start(SCENE_WORK *scene) {
    EFFECT01_WORK *effect;
    EVE_OBJ_WORK *eve;
    s32 i;
    s32 unused[2];

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene04_camera_script;
    Sce_actor_spawn(Scene04_actor_tbl);
    Sce_actor_spawn(Scene04_actor_tbl + 0x14);
    Sce_actor_spawn(Scene04_actor_tbl + 0x28);
    Sce_actor_spawn(Scene04_actor_tbl + 0x3C);
    Sce_actor_spawn(Scene04_actor_tbl + 0x50);
    effect = Effect_alloc();
    if (effect != 0) {
        Scene04_effect_ptr = effect;
        effect->flags = 1;
        effect->kind = 1;
        effect->xC = 1;
        effect->shown = 1;
        effect->pos_x = 0x50;
        effect->pos_y = 0x40;
    }
    eve = Eve_work_alloc();
    if (eve != 0) {
        eve->flags = 1;
        eve->kind = 6;
        eve->xF = 0;
        eve->enable |= 0x20;
    }
    for (i = 0; i < 4; i++) {
        eve = Eve_work_alloc();
        if (eve != 0) {
            eve->flags = 1;
            eve->kind = 4;
            eve->variant = i + 0xA;
            eve->enable |= 0x20;
        }
    }
    Scene04_shake_mode = 0;
    scene->cue = Scene04_cue_tbl;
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
void Sce_cue_run(ENTITY_WORK *work) {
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
} Scene_80101CC0;

/* Scene 4. Waits for the player, stops and hides the player, starts an XA clip, fades and sets the cues going. Each frame
   runs the cue, the scripted camera, the screen tint and the view shake. When the cues end or the scene
   is skipped it fades and asks for stage 3 area 1, clearing flags 0x600 and 0. */
void Scene04_main(void *work) {
    extern s16 Screen_fade_state;
    extern s32 Sce_camera_origin_x;
    extern s32 Sce_camera_origin_y;
    extern s16 Scene04_shake_y_tbl[];
    extern s16 Scene04_shake_x_tbl[];
    extern u8 Player_work[];
    void Sce_flag_off(s32);
    void Screen_fade_start();
    void Cd_xa_control();
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move();
    void Sce_cue_update();
    s32 Pl_control_take_try();
    void Pl_control_return();
    void Sce_cue_run();
    Scene_80101CC0 *scene = work;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(Player_work)) {
            Player_work[0] &= 0xFC;
            scene->step++;
        }
        break;
    case 1:
        Cd_xa_play(0x20000004);
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->timer = 0x14;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 4:
        Scene04_cue_start((u8 *)scene);
        scene->step++;
    case 5:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 6:
        Sce_cue_run(scene);
        Sce_camera_move();
        if (*(u8 *)&Scene04_tint_on != 0) {
            Screen_tint_draw(*(u8 *)&Scene04_tint_r, *(u8 *)&Scene04_tint_g, *(u8 *)&Scene04_tint_b, *(u8 *)&Scene04_tint_abr);
        }
        switch (Scene04_shake_mode) {
        case 0:
            Sce_camera_origin_y = 0;
            break;
        case 1:
            Sce_camera_origin_y = Scene04_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 16;
            break;
        case 2:
            Sce_camera_origin_x = Scene04_shake_x_tbl[*(u16 *)0x1F800002 & 1] << 16;
            break;
        }
        Sce_cue_update();
        if (scene->step == 6 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 3;
            Area_change_area_no = 1;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            Sce_flag_off(0x600);
            Sce_flag_off(0);
            scene->active = 0;
            Cd_xa_control(0, 1);
            Player_work[0] |= 1;
            Pl_control_return(Player_work);
        }
        break;
    }
}

/* Init of actor kind 0x0A (routine 4): sets the model, scale 1.0 (0x200), a darker grey at 0x15E, clears the
   first word of the body box, starts animation 0 and goes to mode 1. */
void Actor0A_r4_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x21080200;
    actor->body_box = 0;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* Action 0: stays where it is; rounds the position, steps the pose and builds the model. The play routine
   steps the pose and builds the model again after it, so the animation runs at double speed in this action. */
void Actor0A_r4_act0(OBJ_WORK *actor) {
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Action 1, step 0: starts the three angles (16.16 words at 0x44, 0x48, 0x4C) at -100, -3072 and 256 and the
   count at 180 frames (0xC, read down through 256). */
void Actor0A_r4_act1_set(OBJ_WORK *actor) {
    *(s32 *)&actor->speed_x = 0xFF9C0000;
    *(s32 *)&actor->speed_z = 0xF4000000;
    *(s32 *)&actor->accel_x = 0x01000000;
    *(s8 *)&actor->xC = -0x4C;
    actor->step = (u8) (actor->step + 1);
}

/* Action 1, step 1: for 180 frames adds a constant each frame to x (about -3.6) and to the three angles, so
   that x moves 640 units and the angles reach 0, -2304 and 0; then next step.
   The original was probably plain double arithmetic (field += -233016.888918016), which calls these three
   soft-float helpers. Our compiler writes double constants wrongly, so each amount is given as the bits of
   the double. The tests of actor do nothing: left is set again before it is read. They only split the block,
   so that the constant is loaded ahead of the other argument as in the original. */
void Actor0A_r4_act1_move(OBJ_WORK *actor) {
    double func_80069630(s32);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    double value;
    long long amount;
    s8 left;

    value = func_80069630(actor->x_fixed);
    amount = 0xC10C71C71C810C7CLL; /* -233016.888918016 */
    if (actor != NULL) {
        left = 0;
    }
    actor->x_fixed = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s32 *)&actor->speed_x);
    amount = 0x40E1C71C7429F36ELL; /* 36408.88918016 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)&actor->speed_x = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s32 *)&actor->speed_z);
    amount = 0x41111111109E88C2LL; /* 279620.26622976 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)&actor->speed_z = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s32 *)&actor->accel_x);
    amount = 0xC0F6C16C16B226B7LL; /* -93206.755540992 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)&actor->accel_x = func_80069530(func_80069038(value, amount));
    left = (s8)actor->xC - 1;
    actor->xC = left;
    if (left == 0) {
        actor->step++;
    }
}

/* Does nothing. */
void Actor0A_r4_act1_step2_none(void) {
}

extern void (*Actor0A_r4_act1_step_tbl[])(u8 *);
/* Action 1: runs the step, copies the whole parts of the three 16.16 angles at 0x44 to the rotation at 0x54,
   and rounds the position. */
void Actor0A_r4_act1(ACTOR0A_R4_WORK *actor) {
    s32 x, y, z;

    Actor0A_r4_act1_step_tbl[actor->step](actor);
    x = actor->speed_y;
    y = actor->heading_spin;
    z = actor->accel_y;
    actor->pitch = x;
    actor->heading = y;
    actor->roll = z;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

/* Action 2, step 0: only goes on to step 1. */
void Actor0A_r4_act2_start(OBJ_WORK *actor) {
    actor->step++;
}

/* Moves z by about -12.6 a frame; nothing here ends it. */
void Actor0A_r4_act2_move(OBJ_WORK *actor) {
    actor->z_fixed += 0xfff36886;
}

/* Does nothing. */
void Actor0A_r4_act2_step2_none(void) {
}

extern s32 (*Actor0A_r4_act2_step_tbl[])();

/* Action 2: runs the step for byte 0xA, then rounds the 16.16 position into the s16 one. */
void Actor0A_r4_act2(OBJ_WORK *actor) {
    Actor0A_r4_act2_step_tbl[actor->step]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

/* Action 3, step 0: clears the three angles and sets a count of 75 frames. */
void Actor0A_r4_act3_set(OBJ_WORK *actor) {
    actor->xC = 0x4B;
    actor->roll = 0;
    actor->pitch = 0;
    actor->heading = 0;
    actor->step++;
}

/* Action 3, step 1: turns the heading by 5 a frame and goes to the next step when the count runs out. */
void Actor0A_r4_act3_turn(OBJ_WORK *actor) {
    u8 count;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        actor->step++;
    }
    actor->heading += 5;
}

/* Does nothing. */
void Actor0A_r4_act3_step2_none(void) {
}

s32 Obj_move_by_heading(void *, s32, s32, s32);
extern s32 (*Actor0A_r4_act3_step_tbl[])();

/* Action 3: runs the step, then moves forward at speed 0x100, so the path curves while the step turns. */
void Actor0A_r4_act3(OBJ_WORK *actor) {
    Actor0A_r4_act3_step_tbl[actor->step]();
    Obj_move_by_heading(actor, 0x100, 0, 0);
}

/* Action 4, step 0: angles start at pitch 0, yaw 0x400 and roll -0x100 (16.16 words at 0x44, 0x48, 0x4C);
   waits one frame. */
void Actor0A_r4_act4_set(OBJ_WORK *actor) {
    *(s32 *)&actor->speed_z = 0x04000000;
    *(s32 *)&actor->accel_x = 0xFF000000;
    *(s32 *)&actor->speed_x = 0;
    actor->xC = 1;
    actor->step++;
}

/* Action 4, step 1: when the count runs out sets 45 frames and goes to the turn. */
void Actor0A_r4_act4_wait(OBJ_WORK *actor) {
    u8 count;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        actor->xC = 0x2DU;
        actor->step++;
    }
}

/* Action 4, step 2: for 45 frames lowers the yaw word by about 23.9 and raises the roll word by about 17.1. */
void Actor0A_r4_act4_turn(OBJ_WORK *actor) {
    u8 count;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        actor->xC = 0x2DU;
        actor->step++;
    }
    *(s32 *)&actor->speed_z = (s32) (*(s32 *)&actor->speed_z + 0xFFE82223);
    *(s32 *)&actor->accel_x = (s32) (*(s32 *)&actor->accel_x + 0x111111);
}

/* Does nothing. */
void Actor0A_r4_act4_step3_none(void) {
}

extern void (*Actor0A_r4_act4_step_tbl[])(u8 *);

/* Action 4: runs the step, copies the angles to the rotation, rounds the position, and every fourth frame
   spawns two effects of kind 7 variant 1 (rising, fading sprites) to either side. */
void Actor0A_r4_act4(ACTOR0A_R4_WORK *actor) {
    s32 x, y, z;

    Actor0A_r4_act4_step_tbl[actor->step](actor);
    x = actor->speed_y;
    y = actor->heading_spin;
    z = actor->accel_y;
    actor->pitch = x;
    actor->heading = y;
    actor->roll = z;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    if ((*(u16 *)0x1F800002 & 3) == 3) {
        Effect07_spawn(actor, 0x190, -0x64, 0, 1);
        Effect07_spawn(actor, -0x190, -0x64, 0xC8, 1);
    }
}

/* Action 5, step 0: yaw 0x800, pitch and roll 0, position untouched; clears the counter at 0xC. */
void Actor0A_r4_act5_set(OBJ_WORK *actor) {
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0x08000000;
    *(s32 *)&actor->accel_x = 0;
    actor->xC = 0;
    actor->step++;
}

void Small_obj0D_spawn(OBJ_WORK *work, s32 x, s32 y, s32 z);

/* Action 5, step 1: z moves 160 and y 10 (downward) a frame. From frame 70 spawns three sprites
   (effect kind 7 variant 0)
   on odd frames; at frame 90 spawns the small object of kind 0x0D; at 100 sets the counter to 50 and
   goes to the next step. */
void Actor0A_r4_act5_move(OBJ_WORK *actor) {
    s8 count;

    count = actor->xC + 1;
    actor->xC = (u8) count;
    if ((count >= 0x46) && (count & 1)) {
        Effect07_spawn(actor, 0, 0x1F4, 0x190, 0);
        Effect07_spawn(actor, -0x64, 0x1F4, 0x190, 0);
        Effect07_spawn(actor, 0x64, 0x1F4, 0x190, 0);
    }
    if ((s8) actor->xC == 0x5A) {
        Small_obj0D_spawn(actor, 0, 0x1F4, 0x258);
    }
    if ((s8) actor->xC == 0x64) {
        actor->xC = 0x32U;
        actor->step++;
    }
    actor->z_fixed += 0xA00000;
    actor->y_fixed += 0xA0000;
}

/* Action 5, step 2: for 50 frames keeps moving z by 160 and spawns three sprites
   (effect kind 7 variant 0) on odd frames. */
void Actor0A_r4_act5_move_end(OBJ_WORK *actor) {
    u8 count;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        actor->step++;
    }
    actor->z_fixed += 0xA00000;
    if (actor->xC & 1) {
        Effect07_spawn(actor, 0, 0x1F4, 0x12C, 0);
        Effect07_spawn(actor, -0x64, 0x1F4, 0x12C, 0);
        Effect07_spawn(actor, 0x64, 0x1F4, 0x12C, 0);
    }
}

/* Does nothing. */
void Actor0A_r4_act5_step3_none(void) {
}

extern void (*Actor0A_r4_act5_step_tbl[])(u8 *);
s32 Vec_fixed_to_short(u8 *, u8 *);

/* Action 5: runs the step, every fourth frame spawns two rising sprites to either side, then copies the
   angles to the rotation and rounds the position. */
void Actor0A_r4_act5(ACTOR0A_R4_WORK *actor) {
    s32 x;
    s32 y;
    s32 z;

    Actor0A_r4_act5_step_tbl[actor->step](actor);
    if ((*(u16 *)0x1F800002 & 3) == 3) {
        Effect07_spawn(actor, 0x190, -0x64, 0, 1);
        Effect07_spawn(actor, -0x190, -0x64, 0xC8, 1);
    }
    x = actor->speed_y;
    y = actor->heading_spin;
    z = actor->accel_y;
    actor->pitch = x;
    actor->heading = y;
    actor->roll = z;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

s32 rsin(s32);

/* Action 6: bobs y about 0 on a sine wave (50 units either way, one wave in 64 frames). */
void Actor0A_r4_act_bob(OBJ_WORK *actor) {
    u8 phase;

    if (actor->step == 0) {
        actor->xC = 0U;
        actor->step++;
    } else {
        phase = actor->xC + 1;
        actor->xC = phase;
        actor->y_fixed = (s32) (rsin((s32) (phase << 0x18) >> 0x12) * 0x320);
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

extern s32 (*Actor0A_r4_act_tbl[])();

/* Mode 1 of actor kind 0x0A (routine 4): runs the action of byte 9, steps the pose and builds the model
   with all three angles. */
void Actor0A_r4_play(OBJ_WORK *actor) {
    Actor0A_r4_act_tbl[actor->act]();
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

void Actor0A_r4_init(OBJ_WORK *work);
void Actor0A_r4_play(OBJ_WORK *work);

/* Entry: runs the init routine while byte 8 is 0, otherwise the play routine. */
void Actor0A_r4_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Actor0A_r4_init(actor);
    } else {
        Actor0A_r4_play(actor);
    }
}

extern void Actor27_r4_play(OBJ_WORK *work);

/* Mode 0 of actor kind 0x27 (routine 4): clears the three angles, sets scale 1.0 and grey colour, goes to
   mode 1 and runs it at once. */
void Actor27_r4_init(OBJ_WORK *actor) {
    actor->roll = 0;
    actor->pitch = 0;
    actor->heading = 0;
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->mode++;
    Actor27_r4_play(actor);
}

/* Loads the model again, with animation 0, when the wanted variant (byte 0xC) differs from the one last
   loaded (byte 0xD). Something else writes byte 0xC. */
void Actor27_r4_play(OBJ_WORK *actor) {
    void Obj_model_set(s32, s32);
    void Obj_anim_set(void *, s32, s32);

    if ((s8)actor->xC != (s8)actor->xD) {
        Obj_model_set((s32)actor, (s32)(&actor->xC));
        Obj_anim_set(actor, 0, 0);
    }
    actor->xD = actor->xC;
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
 * These bodies recur across the whole game -- Actor27_r4_free alone has 144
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
void Actor27_r4_free(void) {
    Actor_free();
}

s32 Obj_anim_step_pose(void *);
s32 Obj_model_build_rot(void *);
extern s32 (*Actor27_r4_mode_tbl[])();

/* Entry: runs the mode routine of byte 8, rounds the position, steps the pose and builds the model. */
void Actor27_r4_main(OBJ_WORK *actor) {
    Actor27_r4_mode_tbl[actor->mode]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

extern u8 *Big_actor05_r4_face_a_tbl[];

extern ScriptState Big_actor05_r4_face_a_state;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Starts script `index` of the first texture animation (model part 0x10): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r4_face_a_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r4_face_a_state.entry = Big_actor05_r4_face_a_tbl[index];
    Big_actor05_r4_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r4_face_a_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, value);
}

extern u8 *Big_actor05_r4_face_b_tbl[];

extern ScriptState Big_actor05_r4_face_b_state;

/* Starts script `index` of the second texture animation (model part 0x12): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r4_face_b_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r4_face_b_state.entry = Big_actor05_r4_face_b_tbl[index];
    Big_actor05_r4_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r4_face_b_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, value);
}

/* Steps the two texture animations (model parts 0x10 and 0x12). An entry is four bytes: a cell and the frames to
   stay on it. When they are over the next entry's cell is shown. A count of 0 stays for good; a negative count
   goes back that many entries, without showing the cell gone back to.
   It is typed s32 without a return because a caller passes its result on. */
s32 Big_actor05_r4_face_step(OBJ_WORK *actor) {
    s16 *timer;
    u8 *entry;
    s16 frames;

    frames = ((FACE_PICTURE_STEP *)Big_actor05_r4_face_a_state.entry)->frames;
    if (frames <= 0) {
        Big_actor05_r4_face_a_state.entry += frames * 4;
        Big_actor05_r4_face_a_state.frame = 0;
    }
    timer = &Big_actor05_r4_face_a_state.frame;
    (*timer)++;
    entry = Big_actor05_r4_face_a_state.entry;
    if (*timer == ((FACE_PICTURE_STEP *)entry)->frames) {
        Big_actor05_r4_face_a_state.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
    frames = ((FACE_PICTURE_STEP *)Big_actor05_r4_face_b_state.entry)->frames;
    if (frames <= 0) {
        Big_actor05_r4_face_b_state.entry += frames * 4;
        Big_actor05_r4_face_b_state.frame = 0;
    }
    timer = &Big_actor05_r4_face_b_state.frame;
    (*timer)++;
    entry = Big_actor05_r4_face_b_state.entry;
    if (*timer == ((FACE_PICTURE_STEP *)entry)->frames) {
        Big_actor05_r4_face_b_state.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
}

#include "stage_cue_entry.h"
s32 Big_actor05_r4_face_step(OBJ_WORK *);
extern u16 Scene_shot;
extern s32 Scene_part_time;
extern CueEntry *Big_actor05_r4_face_a_cue_ptr;
extern CueEntry *Big_actor05_r4_face_b_cue_ptr;
extern u8 Scene_work[];
/* Every frame: takes the next entry of each of two cue lists when the scene reaches its shot and part
   (u16 at Scene_work+8) and part time, sets that face script and then steps both scripts. 0xFF ends a list. */
s32 Big_actor05_r4_face_cue_run(OBJ_WORK *actor) {
    SCENE_WORK *scene = Scene_work;

    if (*(u8 *) &Big_actor05_r4_face_a_cue_ptr->scene != 0xFF && Big_actor05_r4_face_a_cue_ptr->scene == Scene_shot && Big_actor05_r4_face_a_cue_ptr->time == Scene_part_time) {
        Big_actor05_r4_face_a_set(actor, Big_actor05_r4_face_a_cue_ptr->index);
        Big_actor05_r4_face_a_cue_ptr++;
    }
    if (*(u8 *) &Big_actor05_r4_face_b_cue_ptr->scene != 0xFF && Big_actor05_r4_face_b_cue_ptr->scene == *(u16 *)&scene->shot &&
        Big_actor05_r4_face_b_cue_ptr->time == scene->part_time) {
        Big_actor05_r4_face_b_set(actor, Big_actor05_r4_face_b_cue_ptr->index);
        Big_actor05_r4_face_b_cue_ptr++;
    }
    return Big_actor05_r4_face_step(actor);
}

void Obj_model_set(s32, s32);
extern CueEntry Big_actor05_r4_face_a_cue_tbl;
extern CueEntry Big_actor05_r4_face_b_cue_tbl;

/* Init: sets the model, animation 16, scale 1.0 and grey colour, points the two face cue lists at their
   start, sets heading 0x800 and goes to mode 1. */
void Big_actor05_r4_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    Obj_anim_set(actor, 0x10, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Big_actor05_r4_face_a_cue_ptr = &Big_actor05_r4_face_a_cue_tbl;
    Big_actor05_r4_face_b_cue_ptr = &Big_actor05_r4_face_b_cue_tbl;
    actor->heading = 0x800;
    actor->mode++;
}

/* Action 0, step 0: starts animation 16 and clears the counter at 0xB. */
void Big_actor05_r4_act0_set(OBJ_WORK *actor) {
    Obj_anim_set(actor, 0x10, 0);
    actor->xB = 0;
    actor->step++;
}

/* Action 0, step 1: moves y down by 2.2 a frame and counts the frames that show pose 0x1B; at 4 starts
   animation 17 and goes on. */
void Big_actor05_r4_act0_step1(OBJ_WORK *actor) {
    actor->y_fixed += 0x23333;
    if (*actor->anim_step == 0x1B) {
        actor->xB++;
    }
    if (actor->xB == 4) {
        Obj_anim_set(actor, 0x11, 0);
        actor->step++;
    }
}

/* Action 0, step 2: waits for pose 7. */
void Big_actor05_r4_act0_wait(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x7) {
        actor->step++;
    }
}

/* Action 0, step 3: moves y down by 3 a frame until pose 0x11 shows. */
void Big_actor05_r4_act0_move(OBJ_WORK *actor) {
    actor->y_fixed += 0x30000;
    if (*actor->anim_step == 0x11) {
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r4_act0_step4_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r4_act0(OBJ_WORK *work) {
    Big_actor05_r4_act0_step_tbl[work->step](work);
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 18; after that does nothing. */
void Big_actor05_r4_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 18, 0);
        actor->step++;
    }
}

/* Starts animation 19 once and lets it run. */
void Big_actor05_r4_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 19, 0);
        actor->step++;
    }
}

/* On the first step starts animation 20; after that does nothing. */
void Big_actor05_r4_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 20, 0);
        actor->step++;
    }
}

/* On the first step starts animation 21; after that does nothing. */
void Big_actor05_r4_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 21, 0);
        actor->step++;
    }
}

/* On the first step starts animation 22; after that does nothing. */
void Big_actor05_r4_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 22, 0);
        actor->step++;
    }
}

/* On the first step starts animation 23; after that does nothing. */
void Big_actor05_r4_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 23, 0);
        actor->step++;
    }
}

/* On the first step starts animation 24; after that does nothing. */
void Big_actor05_r4_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 24, 0);
        actor->step++;
    }
}

/* On the first step starts animation 25; after that does nothing. */
void Big_actor05_r4_act8(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 25, 0);
        actor->step++;
    }
}

/* Action 9, step 0: starts animation 26 and clears the counter at 0xC. */
void Big_actor05_r4_act9_set(OBJ_WORK *actor) {
    Obj_anim_set(actor, 0x1a, 0);
    actor->xC = 0;
    actor->step++;
}

/* Action 9, step 1: counts frames until pose 0x10 shows. */
void Big_actor05_r4_act9_wait(OBJ_WORK *actor) {
    actor->xC++;
    if (*actor->anim_step == 0x10) {
        actor->step++;
    }
}

/* Action 9, step 2: moves z by 38.5 a frame until pose 0x18 shows. */
void Big_actor05_r4_act9_move(OBJ_WORK *actor) {
    actor->z_fixed += 0x268000;
    if (*actor->anim_step == 0x18) {
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r4_act9_step3_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r4_act9(OBJ_WORK *work) {
    Big_actor05_r4_act9_step_tbl[work->step](work);
}

s32 Vec_fixed_to_short(u8 *, u8 *);
s32 Obj_anim_step(u8 *);
extern s32 (*Big_actor05_r4_act_tbl[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void Big_actor05_r4_play(OBJ_WORK *actor) {
    Big_actor05_r4_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
}

void Big_actor05_r4_init(OBJ_WORK *work);
void Big_actor05_r4_play(OBJ_WORK *work);

/* Entry: runs the init routine while byte 8 is 0, otherwise the play routine. */
void Big_actor05_r4_run(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor05_r4_init(actor);
    } else {
        Big_actor05_r4_play(actor);
    }
}

s32 Big_actor05_r4_face_cue_run(OBJ_WORK *);

/* Entry of big actor kind 0x05 (routine 4): for variant 0 only, runs init or play and then the face cues. */
void Big_actor05_r4_main(OBJ_WORK *actor) {
    if (actor->variant == 0) {
        Big_actor05_r4_run(actor);
        Big_actor05_r4_face_cue_run(actor);
    }
}

extern u8 *Big_actor06_r4_face_a_tbl[];

extern ScriptState Big_actor06_r4_face_a_script;

/* Starts face script `index` of the first track (model part pair 0x110010) and shows its first cell. */
void Big_actor06_r4_face_a_set(OBJ_WORK *actor, s32 index) {
    s32 cell;

    Big_actor06_r4_face_a_script.entry = Big_actor06_r4_face_a_tbl[index];
    Big_actor06_r4_face_a_script.frame = 0;
    cell = Uv_cell_offset(*Big_actor06_r4_face_a_script.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x110010, cell);
}

extern u8 *Big_actor06_r4_face_b_tbl[];

extern ScriptState Big_actor06_r4_face_b_script;

/* Starts face script `index` of the second track (model part pair 0x130012) and shows its first cell. */
void Big_actor06_r4_face_b_set(OBJ_WORK *actor, s32 index) {
    s32 cell;

    Big_actor06_r4_face_b_script.entry = Big_actor06_r4_face_b_tbl[index];
    Big_actor06_r4_face_b_script.frame = 0;
    cell = Uv_cell_offset(*Big_actor06_r4_face_b_script.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x130012, cell);
}

/* Steps the actor's two looping face scripts. An entry is four bytes: a cell number and the number of
   frames to hold it. A hold of zero or less means "go back that many entries". When the hold runs out the
   script moves to the next entry and copies its cell to the model (one part pair per script).
   It is typed s32 without a return because the file's callers pass its result on. */
s32 Big_actor06_r4_face_step(OBJ_WORK *actor) {
    s16 *timer;
    u8 *entry;
    s16 frames;

    frames = ((FACE_PICTURE_STEP *)Big_actor06_r4_face_a_script.entry)->frames;
    if (frames <= 0) {
        Big_actor06_r4_face_a_script.entry += frames * 4;
        Big_actor06_r4_face_a_script.frame = 0;
    }
    timer = &Big_actor06_r4_face_a_script.frame;
    (*timer)++;
    entry = Big_actor06_r4_face_a_script.entry;
    if (*timer == ((FACE_PICTURE_STEP *)entry)->frames) {
        Big_actor06_r4_face_a_script.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(entry[4], 0x33, 0x37, 5));
    }
    frames = ((FACE_PICTURE_STEP *)Big_actor06_r4_face_b_script.entry)->frames;
    if (frames <= 0) {
        Big_actor06_r4_face_b_script.entry += frames * 4;
        Big_actor06_r4_face_b_script.frame = 0;
    }
    timer = &Big_actor06_r4_face_b_script.frame;
    (*timer)++;
    entry = Big_actor06_r4_face_b_script.entry;
    if (*timer == ((FACE_PICTURE_STEP *)entry)->frames) {
        Big_actor06_r4_face_b_script.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(entry[4], 0x33, 0x37, 5));
    }
}

s32 Big_actor06_r4_face_step(OBJ_WORK *);
extern CueEntry *Big_actor06_r4_face_a_cue_ptr;
extern CueEntry *Big_actor06_r4_face_b_cue_ptr;
/* Every frame: takes the next entry of each of two cue lists when the scene reaches its shot and part
   (u16 at Scene_work+8) and part time, sets that face script and then steps both scripts. 0xFF ends a list. */
s32 Big_actor06_r4_face_cue_run(OBJ_WORK *actor) {
    SCENE_WORK *scene = Scene_work;

    if (*(u8 *) &Big_actor06_r4_face_a_cue_ptr->scene != 0xFF && Big_actor06_r4_face_a_cue_ptr->scene == Scene_shot && Big_actor06_r4_face_a_cue_ptr->time == Scene_part_time) {
        Big_actor06_r4_face_a_set(actor, Big_actor06_r4_face_a_cue_ptr->index);
        Big_actor06_r4_face_a_cue_ptr++;
    }
    if (*(u8 *) &Big_actor06_r4_face_b_cue_ptr->scene != 0xFF && Big_actor06_r4_face_b_cue_ptr->scene == *(u16 *)&scene->shot &&
        Big_actor06_r4_face_b_cue_ptr->time == scene->part_time) {
        Big_actor06_r4_face_b_set(actor, Big_actor06_r4_face_b_cue_ptr->index);
        Big_actor06_r4_face_b_cue_ptr++;
    }
    return Big_actor06_r4_face_step(actor);
}

extern CueEntry Big_actor06_r4_face_a_cue_tbl;
extern CueEntry Big_actor06_r4_face_b_cue_tbl;

/* Init: sets the model, scale 1.0 and grey colour, writes -1 to bytes 0x143 and 0x147 (unknown, perhaps
   hides two model parts), points the two face cue lists at their start and goes to mode 1. */
s32 Big_actor06_r4_init(actor)
    u8 *actor;
{
    ((void (*)(s32, s32, s32))Obj_model_set)((s32)actor, 0, 0);
    *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
    *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
    ((BIG_ACTOR06_R4_PARTS *)actor)->part18_hidden = ((BIG_ACTOR06_R4_PARTS *)actor)->part19_hidden = -1;
    Big_actor06_r4_face_a_cue_ptr = &Big_actor06_r4_face_a_cue_tbl;
    Big_actor06_r4_face_b_cue_ptr = &Big_actor06_r4_face_b_cue_tbl;
    actor[8]++;
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor06_r4_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* Starts animation 7 with a count of 90. No code was found that reads the step table holding this and the
   two routines after it, so they seem never to run. */
void Big_actor06_r4_unused_anim7(OBJ_WORK *actor) {
    Obj_anim_set(actor, 7, 0);
    actor->xC = 0x5A;
    actor->step++;
}

/* Counts 0xC down until pose 0x1C shows. In the same step table as the routine before; seems unused. */
void Big_actor06_r4_unused_pose_wait(OBJ_WORK *actor) {
    actor->xC--;
    if (*actor->anim_step == 0x1C) {
        actor->step++;
    }
}

/* Counts 0xC down and at zero adds 1 to the mode of the object whose address is at 0x44. In the same step
   table; seems unused, and 0x44 is not set up as a pointer here. */
void Big_actor06_r4_unused_count_end(OBJ_WORK *actor) {
    u8 count;
    OBJ_WORK *other;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        other = *(void **)&actor->speed_x;
        other->mode++;
    }
}

/* Does nothing. */
void Big_actor06_r4_unused_step3_none(void) {
}

/* On the first step starts animation 7; after that does nothing. */
void Big_actor06_r4_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        actor->step++;
    }
}

/* Action 3, step 0: when the animation is at pose 0 starts animation 2. */
void Big_actor06_r4_act3_step0(OBJ_WORK *actor) {
    if (*actor->anim_step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* Action 3, step 1: at pose 0x22 starts animation 4. */
void Big_actor06_r4_act3_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x22) {
        Obj_anim_set(actor, 0x4, 0);
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor06_r4_act3_step2_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor06_r4_act3(OBJ_WORK *work) {
    Big_actor06_r4_act3_step_tbl[work->step](work);
}

/* Action 4, step 0: when the animation is at pose 0 starts animation 3. */
void Big_actor06_r4_act4_step0(OBJ_WORK *actor) {
    if (*actor->anim_step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* Action 4, step 1: when the animation is at pose 0 starts animation 1. */
void Big_actor06_r4_act4_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor06_r4_act4_step2_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor06_r4_act4(OBJ_WORK *work) {
    Big_actor06_r4_act4_step_tbl[work->step](work);
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor06_r4_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor06_r4_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void Big_actor06_r4_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        actor->step++;
    }
}

/* On the first step starts animation 8; after that does nothing. */
void Big_actor06_r4_act8(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 8, 0);
        actor->step++;
    }
}

/* Action 9, step 0: starts animation 9. */
void Big_actor06_r4_act9_set(OBJ_WORK *actor) {
    Obj_anim_set(actor, 0x9, 0);
    actor->step++;
}

/* Action 9, step 1: waits for pose 0x12. */
void Big_actor06_r4_act9_wait(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x12) {
        actor->step++;
    }
}

/* Action 9, step 2: moves z by 44 a frame until pose 0x17 shows. */
void Big_actor06_r4_act9_move(OBJ_WORK *actor) {
    actor->z_fixed += 0x2c0000;
    if (*actor->anim_step == 0x17) {
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor06_r4_act9_step3_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor06_r4_act9(OBJ_WORK *work) {
    Big_actor06_r4_act9_step_tbl[work->step](work);
}

/* Runs the routine for the action byte. */
void Big_actor06_r4_act_run(OBJ_WORK *obj) {
    Big_actor06_r4_act_tbl[obj->act](obj);
}

s32 Vec_fixed_to_short(u8 *, u8 *);
s32 Obj_anim_step(u8 *);
s32 Big_actor06_r4_face_cue_run(OBJ_WORK *);
s32 Big_actor06_r4_init();
s32 Big_actor06_r4_slot4_angle_set(u8 *);

/* Entry of big actor kind 0x06 (routine 4): init on the first call, then every call the action of byte 9,
   position and animation unless byte 0xC is set, the face cues, and the angle of the scene's slot 4 actor. */
void Big_actor06_r4_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor06_r4_init();
    }
    Big_actor06_r4_act_run(actor);
    if ((s8)actor->xC == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor06_r4_face_cue_run(actor);
    Big_actor06_r4_slot4_angle_set(actor);
}

RODATA_FILE(01);
typedef struct {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ u8 shown;
    /* 0x0D */ u8 pad0D[0x4B];
    /* 0x58 */ s16 angle;
} Part_80103D8C;

typedef struct {
    /* 0x00 */ u8 pad00[0x98];
    /* 0x98 */ u8 *animFrame;
    /* 0x9C */ u8 pad9C[0x10];
    /* 0xAC */ u8 anim;
} Actor_80103D8C;

extern Part_80103D8C *Scene_actor_slot4;
extern s16 Big_actor06_r4_slot4_angle_tbl[];
extern s16 Big_actor06_r4_slot4_act4_angle_tbl[];
extern s16 Big_actor06_r4_slot4_act7_angle_tbl[];

/* Writes to the actor in scene slot 4: its z angle from this actor's animation number and pose frame, and
   its wanted variant (byte 0xC): 1, or 0 late in animations 7 and 9. */
s32 Big_actor06_r4_slot4_angle_set(u8 *work) {
    Actor_80103D8C *actor = (Actor_80103D8C *)work;
    Part_80103D8C *held = Scene_actor_slot4;
    s16 *table;
    s32 angle;
    u8 frame;

    held->shown = 1;
    switch (actor->anim) {
    case 0:
        break;
    case 1:
        table = Big_actor06_r4_slot4_angle_tbl;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 2:
        table = Big_actor06_r4_slot4_angle_tbl;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 3:
        table = Big_actor06_r4_slot4_angle_tbl;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 4:
        table = Big_actor06_r4_slot4_act4_angle_tbl;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 5:
        held->angle = 0x13E;
        break;
    case 6:
        held->angle = -0x3F;
        break;
    case 7:
        frame = *actor->animFrame;
        table = Big_actor06_r4_slot4_act7_angle_tbl;
        if (frame < 0x1F) {
            angle = table[frame];
            held->angle = -angle;
        } else {
            held->angle -= 0x11C;
            held->shown = 0;
        }
        break;
    case 8:
        held->angle = -0x13E;
        break;
    case 9:
        held->angle = -0x13E;
        if (*actor->animFrame >= 0x12) {
            held->shown = 0;
        }
        break;
    }
}

/* Init: sets the model, scale 1.0 and grey colour, and goes to mode 1. */
void Big_actor07_r4_init(OBJ_WORK *actor) {
    ((void (*)(s32, s32, s32))Obj_model_set)((s32)actor, 0, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->mode++;
}

/* Action 0: plays animation 1 for 30 frames, then goes to action 1. */
void Big_actor07_r4_act0(OBJ_WORK *actor) {
    u8 count;

    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->xC = 0U;
        actor->step++;
    } else {
        count = actor->xC + 1;
        actor->xC = count;
        if ((s8) count == 0x1E) {
            actor->act = 1;
            actor->step = 0U;
        }
        Obj_anim_step(actor);
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

/* Action 1: plays animation 2 until pose 0x47 shows, then goes back to action 0. */
void Big_actor07_r4_act1(OBJ_WORK *actor) {
    u8 *pos;

    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
        goto block_4;
    }
    Obj_anim_step(actor);
    pos = &actor->x_fixed;
    if (*actor->anim_step == 0x47) {
        actor->act = 0;
        actor->step = 0U;
block_4:
        pos = &actor->x_fixed;
    }
    Vec_fixed_to_short(pos, &actor->x);
}

/* Action 2: starts animation 3 and keeps playing it. */
void Big_actor07_r4_act2(OBJ_WORK *actor) {
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->xC = 0;
        actor->step++;
        return;
    }
    Obj_anim_step(actor);
}

/* Runs the routine for the action byte. */
void Big_actor07_r4_act_run(OBJ_WORK *obj) {
    Big_actor07_r4_act_tbl[obj->act](obj);
}

void Big_actor07_r4_init(OBJ_WORK *work);

/* Entry: runs the init routine while byte 8 is 0, otherwise the play routine. */
void Big_actor07_r4_run(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor07_r4_init(actor);
    } else {
        Big_actor07_r4_act_run(actor);
    }
}

/* Entry of big actor kind 0x07 (routine 4): runs init or play, for variant 0 only. */
void Big_actor07_r4_main(OBJ_WORK *actor) {
    if (actor->variant == 0) {
        Big_actor07_r4_run(actor);
    }
}

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void Effect00_piece_play(EFFECT00_WORK *actor) {
    u8 *parent = actor->emitter;
    s8 step;
    s32 level;

    if (--actor->brightness == 0 || parent[8] == 2) {
        actor->brightness = 0;
        actor->mode++;
    }
    step = actor->size_growth;
    level = actor->brightness;
    actor->sprite_color = level + (level << 8) + (level << 16) + 0x2E000000;
    actor->sprite_size += step;
    actor->y += actor->rise_speed;
}

/* Mode 0 of an emitter's piece: makes it visible, moves to mode 1 and runs mode 1 once. */
void Effect00_piece_init(void *record) {
    EFFECT_WORK *piece = record;

    piece->flags |= 2;
    piece->mode++;
    ((void (*)(void *))Effect00_piece_play)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect00_free(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void Effect00_v1_mode_run(EFFECT_WORK *obj) {
    Effect00_v1_mode_tbl[obj->mode](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void Effect00_emitter_run(EFFECT00_WORK *work) {
    s32 unused[1];
    s32 i;
    EFFECT00_WORK *part;

    if (++work->spawn_count == 8) {
        part = Effect_alloc();
        if (part != NULL) {
            part->flags = 1;
            part->variant = 1;
            part->enable = work->enable;
            part->xC = 0;
            part->brightness = (rand() & 7) * 2 + 0x40;
            part->x = (u16)work->x + (rand() & 0xF);
            part->y = (u16)work->y;
            part->z = (u16)work->z + (rand() & 0xF);
            part->sprite_texture = 0x3D48004E;
            part->sprite_u = ((rand() & 3) << 5) + 0x20;
            part->sprite_v = 0;
            part->sprite_size = (s8)((u8 *)work)[0xE];
            part->size_growth = (u8)work->size_growth;
            part->rise_speed = work->rise_speed;
            part->emitter = work;
            for (i = 0; i < work->pending_runs; i++) {
                Effect00_v1_mode_run(part);
            }
            work->pending_runs = 0;
            work->spawn_count = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void Effect00_emitter_run(EFFECT00_WORK *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(EFFECT_WORK *effect) {
    if (effect->variant == 1) {
        Effect00_v1_mode_run(effect);
    } else if (effect->mode != 2) {
        Effect00_emitter_run(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
    s32 pad[1];
    s32 i;
    EFFECT00_WORK *work = Effect_alloc();

    if (work != NULL) {
        work->flags = 1;
        work->kind = 0;
        work->variant = 0;
        work->xC = 0;
        work->piece_size = type;
        work->size_growth = variant;
        work->x = position[0];
        work->y = position[1];
        work->z = position[2];
        work->pending_runs = frames;
        if (flag != 0) {
            work->enable |= 0x20;
        } else {
            work->enable &= 0xDF;
        }
        work->rise_speed = param;
        for (i = 0; i < frames; i++) {
            Effect00_emitter_run(work);
        }
    }
    return work;
}

#include "stage_w5_star.h"

extern W5Star Effect01_star_work[];

#define W4ST(i, a, b) (((s32 *)Effect01_star_work)[(i) * 2] = (a), ((s32 *)Effect01_star_work)[(i) * 2 + 1] = (b))
/* Init of effect kind 0x01: sets up 8 of the 10 sprite slots (each on, a cell 1 or 2, a depth from 80 to
   -150, a half size and a colour) and goes to mode 1. */
s32 Effect01_init(actor)
    u8 *actor;
{
    s32 i;

    for (i = 9; i >= 0; i--) {
        Effect01_star_work[i].active = 0;
    }
    W4ST(0, 0x500201, 0x20204028);
    W4ST(1, 0x1E0101, 0x28283808);
    W4ST(2, 0xFFEC0101, 0x10101004);
    W4ST(3, 0xFFE20201, 0x38383808);
    W4ST(4, 0xFFCE0101, 0x4040400A);
    W4ST(5, 0xFF9C0201, 0x20203012);
    W4ST(6, 0xFF7E0101, 0x1010101A);
    W4ST(7, 0xFF6A0201, 0x28282824);
    actor[8]++;
}

/* While byte 0xD is set, draws the sprites in use as semi-transparent squares. Each lies on the line from
   the screen centre through the point at 0x1C, at depth/100 of the distance (negative is the far side). */
s32 Effect01_draw(actor)
    u8 *actor;
{
    W5Star *star;
    W5Quad *quad;
    u32 *ot;
    s32 i;
    s32 x;
    s32 y;
    s32 u;

    if (((EFFECT01_WORK *)actor)->shown != 0) {
        for (i = 0, star = Effect01_star_work; i < 10; star++, i++) {
            if (star->active != 0) {
                x = (((EFFECT01_WORK *)actor)->pos_x - 0xA0) * star->depth / 100 + 0xA0;
                y = (((EFFECT01_WORK *)actor)->pos_y - 0x78) * star->depth / 100 + 0x78;
                quad = *(W5Quad **)0x1F800070;
                *(W5Quad **)0x1F800070 = quad + 1;
                *((u8 *)&quad->tag + 3) = 9;
                quad->code = 0x2E;
                quad->r0 = star->r;
                quad->g0 = star->g;
                quad->b0 = star->b;
                x -= star->size;
                quad->x0 = quad->x2 = x;
                quad->x1 = quad->x3 = x + star->size * 2;
                y -= star->size;
                quad->y0 = quad->y1 = y;
                quad->y2 = quad->y3 = y + star->size * 2;
                u = star->kind << 6;
                quad->v0 = quad->v1 = 0xC0;
                quad->u0 = quad->u2 = u + 0x40;
                quad->u1 = quad->u3 = u + 0x7F;
                quad->v2 = quad->v3 = 0xFF;
                quad->clut = 0x7F48;
                quad->tpage = 0x3B;
                ot = (u32 *)(Draw_buf_now + 0x78);
                ((W5Tag *)quad)->addr = ((W5Tag *)ot)->addr;
                ((W5Tag *)ot)->addr = (u32)quad;
            }
        }
    }
}

s32 Effect01_init();
s32 Effect01_draw();

/* Entry of effect kind 0x01: a row of sprites around a screen point, like a lens flare. Does nothing
   while byte 0xD is 0. */
void Effect01_main(EFFECT01_WORK *effect) {
    if (effect->shown != 0) {
        if (effect->mode == 0) {
            Effect01_init();
            return;
        }
        Effect01_draw();
    }
}

#include "stage_effect_vec.h"
s32 rcos(s32);
s32 RotMatrixY(s16, void *);
void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* A piece that circles its parent effect: angle and radius are stepped each frame (the radius speed keeps
 * falling), and it is freed when the radius goes below 0. The circle is turned to the stored heading. */
void Effect06_orbit_move(EFFECT06_ORBIT_WORK *piece) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    s32 angle;
    s32 turn;
    s32 heading;

    piece->turn_speed_fixed += 0x8000;
    piece->radius_speed_fixed -= 0x147A;
    piece->orbit_radius += piece->radius_speed_fixed >> 16;
    turn = ((s16 *)&piece->turn_speed_fixed)[1];
    angle = ((u16)piece->orbit_angle + turn) & 0xFFF;
    piece->orbit_angle = angle;
    if (piece->orbit_radius < 0) {
        Effect_free(piece);
        return;
    }
    offset.x = (rcos(angle) * piece->orbit_radius) >> 12;
    offset.y = (rsin(piece->orbit_angle) * piece->orbit_radius) >> 12;
    offset.z = 0;
    matrix[1] = 0;
    matrix[3] = 0;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[2] = 0x1000;
    matrix[4] = 0x1000;
    heading = piece->orbit_heading;
    matrix[0] = 0x1000;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, &offset, &turned);
    piece->x = ((EFFECT_WORK *)piece->owner)->x + turned.x;
    piece->y = ((EFFECT_WORK *)piece->owner)->y + turned.y;
    piece->z = ((EFFECT_WORK *)piece->owner)->z + turned.z;
}

typedef struct { u8 flags, pad1[7], step; } Actor_80117CCC;
#define actor ((Actor_80117CCC *)arg)
/* A spawned piece: sets bit 1 of byte 0 on its first frame, then runs its routine for this frame. */
s32 Effect06_orbit_run(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))Effect06_orbit_move)(actor);
}
#undef actor

extern s8 Game_stage_no;

/* First frame of the variant 0 glow: drawn, texture page by stage, grey, start values for the pieces it will
 * throw; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
s32 Effect06_glow_init(glow)
    u8 *glow;
{
    ((EFFECT06_GLOW_WORK *)glow)->piece_timer = 0;
    ((EFFECT06_GLOW_WORK *)glow)->flags |= 2;
    if (Game_stage_no == 0x16) {
        ((EFFECT06_GLOW_WORK *)glow)->sprite_word = 0x3CC80027;
    } else {
        ((EFFECT06_GLOW_WORK *)glow)->sprite_word = 0x3C880026;
    }
    ((EFFECT06_GLOW_WORK *)glow)->sprite_color = 0x2E808080;
    ((EFFECT06_GLOW_WORK *)glow)->piece_turn_speed = 0xA0000;
    ((EFFECT06_GLOW_WORK *)glow)->anim_frame = 0;
    ((EFFECT06_GLOW_WORK *)glow)->size_fixed = 0;
    ((EFFECT06_GLOW_WORK *)glow)->piece_radius_speed = 0xFFFF0000;
    ((EFFECT06_GLOW_WORK *)glow)->mode++;
}

#include "stage_spin_frame.h"
extern SpinFrame Effect06_glow_uv_tbl[];
void *Effect_alloc();
s32 rand(void);

#define work ((u8 *)arg)
/* Each frame the glow sits at its offset from the parent, turned to the parent's heading; it grows up to 0x90
 * and cycles four pictures. Every 4th frame it spawns one circling piece at a random angle and radius. */
s32 Effect06_glow_run(EFFECT06_WORK *arg) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    OBJ_WORK *parent;
    EFFECT06_ORBIT_WORK *piece;
    s16 heading;
    s16 angle;
    s16 radius;
    s32 spin;

    parent = ((EFFECT06_GLOW_WORK *)work)->owner;
    heading = parent->heading;
    offset.x = ((EFFECT06_GLOW_WORK *)work)->offset_x;
    offset.y = ((EFFECT06_GLOW_WORK *)work)->offset_y;
    matrix[0] = 0x1000;
    offset.z = ((EFFECT06_GLOW_WORK *)work)->offset_z;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    ((EFFECT06_GLOW_WORK *)work)->x = turned.x + (parent->x_fixed >> 16);
    ((EFFECT06_GLOW_WORK *)work)->y = turned.y + (parent->y_fixed >> 16);
    ((EFFECT06_GLOW_WORK *)work)->z = turned.z + (parent->z_fixed >> 16);
    if (((EFFECT06_GLOW_WORK *)work)->size_fixed < 0x900000) {
        ((EFFECT06_GLOW_WORK *)work)->size_fixed += 0x170A3;
        ((EFFECT06_GLOW_WORK *)work)->piece_turn_speed += 0x8000;
        ((EFFECT06_GLOW_WORK *)work)->piece_radius_speed -= 0x147A;
    }
    ((EFFECT06_GLOW_WORK *)work)->anim_frame = (((EFFECT06_GLOW_WORK *)work)->anim_frame + 1) & 3;
    spin = ((s16 *)&((EFFECT06_GLOW_WORK *)work)->size_fixed)[1];
    ((EFFECT06_GLOW_WORK *)work)->size = spin;
    work[0x22] = Effect06_glow_uv_tbl[((EFFECT06_GLOW_WORK *)work)->anim_frame].u;
    work[0x23] = Effect06_glow_uv_tbl[((EFFECT06_GLOW_WORK *)work)->anim_frame].v;
    work[0xE]++;
    if ((s8)work[0xE] == 4) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->flags = 1;
            piece->kind = 6;
            piece->variant = 0;
            piece->xC = 6;
            piece->is_piece = 1;
            angle = rand() & 0xFFF;
            radius = (rand() & 0x1F) + 0x64;
            piece->sprite_word = 0x3C48002E;
            piece->size = 0x12;
            piece->tex_u = 0x80;
            piece->sprite_color = 0x2E202020;
            piece->tex_v = 0xA0;
            piece->owner = work;
            piece->orbit_angle = angle;
            piece->orbit_radius = radius;
            piece->orbit_heading = heading;
            piece->turn_speed_fixed = ((EFFECT06_GLOW_WORK *)work)->piece_turn_speed;
            piece->radius_speed_fixed = ((EFFECT06_GLOW_WORK *)work)->piece_radius_speed;
        }
        work[0xE] = 0;
    }
}
#undef work

s32 Effect06_orbit_run(void *);
s32 Effect06_glow_init();
s32 Effect06_glow_run(EFFECT06_WORK *);

/* One variant of the effect. The emitter (byte 0xD is 0) is set up in mode 0 and run in the same frame; a spawned
 * piece (byte 0xD set) runs its own routine. */
void Effect06_variant0_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        if (effect->mode == 0) {
            Effect06_glow_init();
        }
        Effect06_glow_run(effect);
        return;
    }
    Effect06_orbit_run(effect);
}

/* First frame of the variant 1 glow: drawn, texture page by stage, grey; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
s32 Effect06_glow2_init(glow)
    u8 *glow;
{
    ((EFFECT06_WORK *)glow)->flags |= 2;
    if (Game_stage_no == 0x16) {
        ((EFFECT06_WORK *)glow)->sprite_word = 0x3CC80027;
    } else {
        ((EFFECT06_WORK *)glow)->sprite_word = 0x3C880026;
    }
    ((EFFECT06_WORK *)glow)->sprite_color = 0x2E808080;
    ((EFFECT06_WORK *)glow)->anim_frame = 0;
    ((EFFECT06_WORK *)glow)->mode++;
}

#include "stage_glow_frame.h"
extern GlowFrame Effect06_glow2_frame_tbl[];

/* A glow that rides on its parent at a fixed offset turned to the parent's heading; its picture (texture
 * corner and size) cycles through four frames of a table. */
void Effect06_glow2_run(EFFECT06_WORK *glow) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    OBJ_WORK *parent;
    s16 heading;

    parent = glow->owner;
    heading = parent->heading;
    offset.x = glow->offset_x;
    offset.y = glow->offset_y;
    matrix[0] = 0x1000;
    offset.z = glow->offset_z;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    glow->x = turned.x + (parent->x_fixed >> 16);
    glow->y = turned.y + (parent->y_fixed >> 16);
    glow->z = turned.z + (parent->z_fixed >> 16);
    (glow->anim_frame)++;
    if (glow->anim_frame == 4) {
        glow->anim_frame = 0;
    }
    glow->tex_u = Effect06_glow2_frame_tbl[glow->anim_frame].u;
    glow->tex_v = Effect06_glow2_frame_tbl[glow->anim_frame].v;
    glow->size = Effect06_glow2_frame_tbl[glow->anim_frame].size;
}

s32 Effect06_glow2_init();
void Effect06_glow2_run(EFFECT06_WORK *work);

/* Variant 1: sets the glow up in mode 0 and runs it each frame; does nothing when byte 0xD is set. */
void Effect06_variant1_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        if (effect->mode == 0) {
            Effect06_glow2_init();
        }
        Effect06_glow2_run(effect);
    }
}

extern s32 Effect06_flash_color_tbl[];

/* Each frame takes the next colour from the table and grows by 16, up to 288; frees itself on the 8th. */
void Effect06_flash_run(EFFECT06_WORK *flash) {
    flash->flash_frame++;
    if (flash->flash_frame == 8) {
        Effect_free(flash);
    } else {
        flash->sprite_color = Effect06_flash_color_tbl[flash->flash_frame];
        flash->size += 0x10;
        if ((u16)flash->size > 0x120) {
            flash->size = 0x120;
        }
    }
}

typedef struct { u8 flags, pad1[7], step; } Actor_80118264;
#define actor ((Actor_80118264 *)arg)
/* A spawned piece: sets bit 1 of byte 0 on its first frame, then runs its routine for this frame. */
s32 Effect06_flash_piece_run(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))Effect06_flash_run)(actor);
}
#undef actor

/* Goes to the next mode. */
s32 Effect06_mode_next(effect)
u8 *effect;
{
    effect[8]++;
}

/* Spawns two variant 2 pieces (sizes 0x90 and 0x24) at the stored offset from the parent, turned to the
 * parent's heading, in the stage's texture page. Does not free the emitter here. */
void Effect06_flash_spawn(EFFECT06_WORK *emitter) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    OBJ_WORK *parent;
    EFFECT06_WORK *piece;
    s16 heading;

    parent = emitter->owner;
    heading = parent->heading;
    offset.x = emitter->offset_x;
    offset.y = emitter->offset_y;
    matrix[0] = 0x1000;
    offset.z = emitter->offset_z;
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
        piece->flags = 1;
        piece->kind = 6;
        piece->variant = 2;
        piece->xC = 6;
        piece->is_piece = 1;
        piece->xE = 0;
        piece->flash_frame = 0;
        if (Game_stage_no == 0x16) {
            piece->sprite_word = 0x3CC80027;
        } else {
            piece->sprite_word = 0x3C880026;
        }
        piece->size = 0x90;
        piece->tex_u = 0xA0;
        piece->tex_v = 0x20;
        piece->x = turned.x + (parent->x_fixed >> 16);
        piece->y = turned.y + (parent->y_fixed >> 16);
        piece->z = turned.z + (parent->z_fixed >> 16);
        piece->sprite_color = 0x2E808080;
    }
    piece = Effect_alloc();
    if (piece != NULL) {
        piece->flags = 1;
        piece->kind = 6;
        piece->variant = 2;
        piece->xC = 6;
        piece->is_piece = 1;
        piece->xE = 1;
        piece->flash_frame = 0;
        if (Game_stage_no == 0x16) {
            piece->sprite_word = 0x3CC80027;
        } else {
            piece->sprite_word = 0x3C880026;
        }
        piece->size = 0x24;
        piece->tex_u = 0xA0;
        piece->tex_v = 0x20;
        piece->x = turned.x + (parent->x_fixed >> 16);
        piece->y = turned.y + (parent->y_fixed >> 16);
        piece->z = turned.z + (parent->z_fixed >> 16);
        piece->sprite_color = 0x2E808080;
    }
}

s32 Effect06_flash_piece_run(void *);
s32 Effect06_mode_next();
void Effect06_flash_spawn(EFFECT06_WORK *work);

/* One variant of the effect. The emitter (byte 0xD is 0) is set up in mode 0 and run in the same frame; a spawned
 * piece (byte 0xD set) runs its own routine. */
void Effect06_variant2_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        if (effect->mode == 0) {
            Effect06_mode_next();
        }
        Effect06_flash_spawn(effect);
        return;
    }
    Effect06_flash_piece_run(effect);
}

/* Does nothing. */
void Effect06_variant3_root_none(void) {
}

void Effect06_variant3_root_none(void);

/* Runs the emitter's routine while byte 0xD is 0, else the routine of a spawned piece. */
void Effect06_variant3_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        Effect06_variant3_root_none();
        return;
    }
    Effect06_flash_piece_run(effect);
}

extern s32 (*Effect06_variant_tbl[])();

/* Entry: frees the effect in mode 2, else runs the routine for its variant. */
void Effect06_main(EFFECT_WORK *effect) {
    if (effect->mode == 2) {
        Effect_free(effect);
        return;
    }
    Effect06_variant_tbl[effect->variant]();
}

/* Starts an effect of kind 6 and the given variant, tied to `owner` at an
   offset from it. Returns the effect, or NULL when none is free. */
void *Effect06_spawn(s32 owner, s16 x, s16 y, s16 z, u8 kind) {
    EFFECT06_WORK *effect = Effect_alloc();
    if (effect != NULL) {
    effect->flags = 1;
    effect->kind = 6;
    effect->variant = kind;
    effect->is_piece = 0;
    effect->owner = owner;
    effect->offset_x = x;
    effect->offset_y = y;
    effect->offset_z = z;
        return effect;
    }
    return NULL;
}

/* Effect 0x07, variant 0: a sprite set at height 0 that rises 1 and grows 6 a frame while its grey fades;
   it lasts 96 to 126 frames. */
void Effect07_floor_play(EFFECT07_WORK *effect) {
    s16 left;
    s32 level;

    if (effect->mode == 0) {
        effect->sprite_word = 0x3D08002E;
        effect->tex_u = 0x40;
        effect->tex_v = 0;
        effect->size = 0x40;
        effect->flags |= 2;
        effect->fade_level = ((rand() & 0xF) + 0x30) << 8;
        effect->y = 0;
        effect->mode++;
    }
    left = effect->fade_level;
    left -= 0x80;
    if ((s16)left == 0) {
        Effect_free(effect);
    } else {
        level = (s16)left >> 8;
        effect->sprite_color = (((level << 8) + level) << 8) + level | 0x2E000000;
        effect->y -= 1;
        effect->size += 6;
        effect->fade_level = left;
    }
}

/* Effect 0x07, variant 1: a sprite that rises 8 and grows 8 a frame while its grey fades; it lasts 64 to
   94 frames. */
void Effect07_rise_play(EFFECT07_WORK *effect) {
    s16 level;
    s32 shade;

    if (effect->mode == 0) {
        effect->sprite_word = 0x3D48004E;
        effect->flags |= 2;
        effect->tex_u = ((rand() & 3) << 5) + 0x20;
        effect->tex_v = 0;
        effect->size = 0x10;
        effect->fade_level = ((rand() & 0xF) + 0x20) << 8;
        effect->mode++;
    }
    level = effect->fade_level;
    level -= 0x80;
    effect->size += 8;
    effect->y -= 8;
    if (level == 0) {
        Effect_free(effect);
    } else {
        effect->fade_level = level;
        shade = level >> 8;
        effect->sprite_color = (shade * 0x10101) | 0x2E000000;
    }
}

/* Effect 0x07, variant 2: stays at an offset (0x2C to 0x34) from the object at 0x28, until something sets
   its mode to 2. */
void Effect07_follow_play(EFFECT07_WORK *effect) {
    OBJ_WORK *owner;

    if (effect->mode == 0) {
        effect->size = 0x64;
        effect->sprite_word = 0x3C80000F;
        effect->tex_v = 0xA0;
        effect->tex_u = 0;
        effect->sprite_color = 0x2E808080;
        effect->flags |= 2;
        effect->mode++;
    }
    if (effect->mode == 2) {
        Effect_free(effect);
    } else {
        owner = effect->owner;
        effect->x = (owner->x_fixed >> 16) + effect->offset_x;
        effect->y = (owner->y_fixed >> 16) + effect->offset_y;
        effect->z = (owner->z_fixed >> 16) + effect->offset_z;
    }
}

typedef struct { u8 kind; u8 pad1[3]; u16 x, y, width, height; } Burst80105618;
extern Burst80105618 Effect07_screen_layer_tbl[];
void Effect07_quad_draw(Burst80105618 *burst);
/* Effect 0x07, variant 3: 0x1E is both its screen y and the frames left, so it rises 1 a frame. Draws four
   layers (four texture cells, same offset) as screen quads. */
void Effect07_screen_play(u8 *effect) {
    Burst80105618 burst;
    s32 i;
    Burst80105618 *rec;

    if ((s16)--((EFFECT07_WORK *)effect)->y <= 0) {
        Effect_free(effect);
    } else {
        rec = Effect07_screen_layer_tbl;
        for (i = 0; i < 4; rec++, i++) {
            burst.kind = rec->kind;
            burst.x = ((EFFECT07_WORK *)effect)->x + rec->x;
            burst.y = ((EFFECT07_WORK *)effect)->y + rec->y;
            burst.width = rec->width;
            burst.height = rec->height;
            Effect07_quad_draw(&burst);
        }
    }
}

/* Runs the routine for the variant byte. */
void Effect07_main(EFFECT_WORK *obj) {
    Effect07_variant_tbl[obj->variant](obj);
}

/* Spawns an effect of kind 0x07, variant `variant`, at (x, y, z) turned by the owner's heading and added
   to its position, with x and z jittered by 0 to 0x7F. With no owner, (x, y, z) is the position.
   Returns the effect or 0. */
s32 Effect07_spawn(owner, x, y, z, variant)
    u8 *owner;
    s16 x;
    s16 y;
    s16 z;
    u8 variant;
{
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *effect;
    s32 heading;
    s32 base;

    effect = Effect_alloc();
    if (effect != NULL) {
        ((EFFECT07_WORK *)effect)->flags = 1;
        ((EFFECT07_WORK *)effect)->kind = 7;
        ((EFFECT07_WORK *)effect)->variant = variant;
        ((EFFECT07_WORK *)effect)->xC = 7;
        ((EFFECT07_WORK *)effect)->xD = 0;
        if (owner != NULL) {
            offset.x = x + (rand() & 0x7F);
            offset.y = y;
            offset.z = z + (rand() & 0x7F);
            matrix[1] = 0;
            matrix[2] = 0x1000;
            matrix[3] = 0;
            matrix[4] = 0x1000;
            matrix[5] = 0;
            matrix[6] = 0;
            matrix[7] = 0;
            heading = ((OBJ_WORK *)owner)->heading;
            matrix[0] = 0x1000;
            RotMatrixY(heading, matrix);
            ApplyMatrixSV(matrix, &offset, &turned);
            base = ((s16 *)&((OBJ_WORK *)owner)->x_fixed)[1];
            ((EFFECT07_WORK *)effect)->x = turned.x + base;
            base = ((s16 *)&((OBJ_WORK *)owner)->y_fixed)[1];
            ((EFFECT07_WORK *)effect)->y = turned.y + base;
            base = ((s16 *)&((OBJ_WORK *)owner)->z_fixed)[1];
            ((EFFECT07_WORK *)effect)->z = turned.z + base;
        } else {
            ((EFFECT07_WORK *)effect)->x = x;
            ((EFFECT07_WORK *)effect)->y = y;
            ((EFFECT07_WORK *)effect)->z = z;
        }
        return (s32)effect;
    }
    return 0;
}

/* Spawns an effect of kind 0x07, variant 2: a sprite that stays at the owner's position plus
   (x, y, z). Returns the effect or 0. */
s32 Effect07_follow_spawn(u8 *owner, s32 x, s32 y, s32 z) {
    EFFECT07_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 7;
        effect->variant = 2;
        effect->xC = 7;
        effect->owner = owner;
        effect->offset_x = (s16)x;
        effect->offset_y = (s16)y;
        effect->offset_z = (s16)z;
        effect->enable |= 0x20;
    }
    return (s32)effect;
}

/* Queues one semi-transparent screen quad centred at the record's x, y, using texture cell `kind`.
   The record's height field is used across and its width field down. */
void Effect07_quad_draw(Burst80105618 *burst) {
    W5Quad *quad;
    u32 *ot;
    s32 x;
    s32 y;
    s32 u;

    quad = *(W5Quad **)0x1F800070;
    *(W5Quad **)0x1F800070 = quad + 1;
    *((u8 *)&quad->tag + 3) = 9;
    quad->code = 0x2E;
    quad->r0 = quad->g0 = quad->b0 = 0x20;
    x = burst->x - ((s16)burst->height >> 1);
    quad->x0 = quad->x2 = x;
    quad->x1 = quad->x3 = x + burst->height;
    y = burst->y - ((s16)burst->width >> 1);
    quad->y0 = quad->y1 = y;
    quad->y2 = quad->y3 = y + burst->width;
    u = burst->kind << 5;
    quad->v2 = quad->v3 = 0x1F;
    quad->clut = 0x3C48;
    quad->v0 = quad->v1 = 0;
    quad->tpage = 0x2E;
    quad->u0 = quad->u2 = u + 0x20;
    quad->u1 = quad->u3 = u + 0x3F;
    ot = (u32 *)(Draw_buf_now + 0x78);
    ((W5Tag *)quad)->addr = ((W5Tag *)ot)->addr;
    ((W5Tag *)ot)->addr = (u32)quad;
}

void *Effect_alloc();

/* Takes an effect slot of kind 0x07, variant 3, at screen x, y; also stores a third value at 0x26, which
   variant 3 does not read. No caller or table reaches this. */
void Effect07_screen_spawn(s16 x, s16 y, s16 value) {
    EFFECT07_WORK *effect;

    effect = Effect_alloc();
    if (effect != NULL) {
        effect->flags = 1;
        effect->kind = 7;
        effect->variant = 3;
        effect->xC = 7;
        effect->x = x;
        effect->y = y;
        effect->fade_level = value;
    }
}

#include "stage_matrix_words.h"

/* A model at 1/8 scale thrown up and away: mode 0 sets model, angles and up speed. Each frame it turns,
   moves by -0x17 in x and -0x34 in z, falls under gravity and queues a floor shadow. Nothing here frees
   it. */
void Small_obj0D_main(SMALL_OBJ_WORK *work) {
    void ScaleMatrix(void *, void *);
    void Shadow_queue_pos(u8 *, s32, s32, s32);
    void func_8007BE08(s32, void *);
    EffectVecL scale;
    EffectVecS unused;
    MatrixWords matrix;
    MatrixWords spare[2];
    u8 variant[8];
    s32 speed_y;

    if (work->mode == 0) {
        work->flags |= 6;
        variant[0] = 0;
        Obj_model_set((s32)work, (s32)variant);
        *(s16 *)&work->xE = 0x800;
        *(s16 *)&work->examine_box = 0;
        ((SMALL_OBJ0D_DEBRIS_WORK *)work)->speed_y_fixed = 0xFFF00000;
        work->mode++;
    }
    matrix.w[0] = 0x1000;
    matrix.w[1] = 0;
    matrix.w[2] = 0x1000;
    matrix.w[3] = 0;
    matrix.w[4] = 0x1000;
    matrix.w[5] = 0;
    matrix.w[6] = 0;
    matrix.w[7] = 0;
    func_8007BE08(*(s16 *)&work->examine_box, &matrix);
    RotMatrixY(*(s16 *)&work->xE, &matrix);
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(&matrix, &scale);
    *(MatrixWords *)&work->rotation[0] = matrix;
    speed_y = ((SMALL_OBJ0D_DEBRIS_WORK *)work)->speed_y_fixed + 0x53A0;
    ((SMALL_OBJ0D_DEBRIS_WORK *)work)->speed_y_fixed = speed_y;
    work->x -= 0x17;
    work->y += speed_y >> 16;
    work->z -= 0x34;
    *(u16 *)&work->xE += 0x40;
    *(u16 *)&work->examine_box -= 0x28;
    Shadow_queue_pos(&work->x, 0x1F4, 0x200, 0);
}

u8 *Small_obj_alloc(void);

/* Spawns a small object of kind 0x0D at an offset (x, y, z) from the owner, turned by the owner's heading,
   with colour word 0x808080. */
void Small_obj0D_spawn(OBJ_WORK *owner, s32 x, s32 y, s32 z) {
    s32 matrix[8];
    s32 heading;
    s32 delta0;
    s32 delta1;
    s32 delta2;
    EffectVecS offset;
    SMALL_OBJ_WORK *object = Small_obj_alloc();

    if (object != NULL) {
        object->flags = 1;
        object->kind = 0xD;
        offset.x = x;
        offset.y = y;
        offset.z = z;
        matrix[1] = 0;
        matrix[2] = 0x1000;
        matrix[3] = 0;
        matrix[4] = 0x1000;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        heading = owner->heading;
        matrix[0] = 0x1000;
        RotMatrixY(heading, matrix);
        ApplyMatrixSV(matrix, &offset, (EffectVecS *)(&object->x));
        delta0 = ((s16 *)&owner->x_fixed)[1];
        object->x += delta0;
        delta1 = ((s16 *)&owner->y_fixed)[1];
        object->y += delta1;
        delta2 = ((s16 *)&owner->z_fixed)[1];
        object->z += delta2;
        object->color = 0x808080;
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

extern s32 Eve_work06_model_id_tbl[];
void *Eve_work_alloc(void);
s32 Model_find(s32 id);

/* Spawns five event works of kind 6, variants 0 to 4, each with a model looked up from a list of ten ids
   (the second five when the stage number is not 2) and with this work's 0x20 flag, then closes itself.
   Old-style definition: the caller in this file passes its own argument straight through and is recorded
   as calling this with none. */
s32 Eve_work06_pieces_spawn(work)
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
void Eve_work06_empty(void) {
}

s32 Eve_work06_pieces_spawn();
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

