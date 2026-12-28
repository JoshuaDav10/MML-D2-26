#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_actor_update.h"
#include "stage_script_state.h"
#include "stage_thrown_object.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Big_actor05_r1_act1_step_tbl[])(u8 *);
extern void (*Big_actor05_r1_act6_step_tbl[])(u8 *);
extern void (*Big_actor05_r1_act7_step_tbl[])(u8 *);
extern void (*Big_actor05_r1_act9_step_tbl[])(u8 *);
extern void (*Big_actor05_r1_act10_step_tbl[])(u8 *);
extern void (*Big_actor05_r1_act12_step_tbl[])(u8 *);
extern void (*Big_actor05_r2_act2_step_tbl[])(u8 *);
extern void (*Big_actor05_r2_act8_step_tbl[])(u8 *);
extern void (*Big_actor05_r3_leave_step_tbl[])(u8 *);
extern void (*Big_actor08_r2_walk_step_tbl[])(u8 *);
extern void (*Big_actor08_r2_act2_step_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*Small_obj03_v0_act_tbl[])(u8 *);
extern void (*Small_obj03_v1_act_tbl[])(u8 *);
extern void (*Small_obj03_v2_lift_step_tbl[])(u8 *);
extern void (*Small_obj03_v2_lower_step_tbl[])(u8 *);
extern void (*Small_obj03_v2_act_tbl[])(u8 *);
extern void (*Small_obj03_v5_slide_step_tbl[])(u8 *);
extern void (*Small_obj03_v5_act_tbl[])(u8 *);
extern void (*Small_obj03_v3_fall_step_tbl[])(u8 *);
extern void (*Small_obj03_v3_act_tbl[])(u8 *);
extern void (*Small_obj03_v4_push_step_tbl[])(u8 *);
extern void (*Small_obj03_v4_act_tbl[])(u8 *);
extern void (*Small_obj03_variant_tbl[])(u8 *);
extern void (*Small_obj06_mode_tbl[])(u8 *);
extern void (*Small_obj07_mode_tbl[])(u8 *);
extern void (*Small_obj08_mode_tbl[])(u8 *);
extern void (*Effect00_v1_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Eve_work01_mode_tbl[])(u8 *);
extern void (*Eve_work03_mode_tbl[])(u8 *);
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

typedef struct { u8 u, v, width, height; s32 address; } Picture_8010038C;
typedef struct { u8 u0, v0, u1, v1; s16 width, height; s32 image, address; } PictureScratch_8010038C;
typedef struct { u8 bytes[8]; } Pair_8010038C;
typedef struct { u8 bytes[0x28]; } Entry_8010038C;
/* Sets up the area that is entered: background, the map grid in the scratchpad, the player's state
   for this area, the area's placement list and block looks, and the on-screen map. Areas 0 and 4
   hide the player and set flag 0x604 or 0x605, which the event check answers with a scene. */
void Stage_area_enter(void) {
    extern s8 Game_area_no;
    extern s8 Area_change_pos_from_list;
    extern s32 Player_live_bits;
    extern u8 Player_work[];
    extern s32 Stage_area_map_tbl[];
    extern s32 Stage_area_bg_tbl[];
    extern s32 Stage_obj_list_tbl[];
    extern s32 Stage_area_exit_tbl[];
    extern Entry_8010038C Stage_area_light_tbl[];
    extern Pair_8010038C Stage_block_look_tbl[];
    extern s32 Stage_area_block_look_index_tbl[];
    extern Picture_8010038C Map_area_grids[];
    extern s32 Sce_flag_on(s32);
    extern s32 Bg_init();
    extern s32 Obj_list_create();
    extern s32 Area_look_load();
    extern s32 Area_map_set();
    s8 *areaPtr;
    PLAYER_WORK *player;
    s8 area;
    PictureScratch_8010038C *scratch = (PictureScratch_8010038C *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    areaPtr = &Game_area_no;
    Bg_init(Stage_area_bg_tbl[*areaPtr]);
    area = *areaPtr;
    width = Map_area_grids[area].width;
    scratch->width = width;
    height = Map_area_grids[area].height;
    scratch->height = height;
    u = Map_area_grids[area].u;
    scratch->u0 = u;
    v = Map_area_grids[area].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[area].address;
    scratch->address = address;
    scratch->image = image;
    player = (u8 *)&Player_work;
    switch (area) {
    case 0:
        Player_live_bits = 0x80000000;
        *(s32 *)&player->mode = 0;
        player->flags &= 0xFC;
        Sce_flag_on(0x604);
        break;
    case 1:
        player->weapon_mode = 1;
        player->flags |= 3;
        break;
    case 2:
    case 3:
        player->weapon_mode = 1;
        break;
    case 4:
        *(s32 *)&player->mode = 0;
        player->flags &= 0xFC;
        Sce_flag_on(0x605);
        break;
    }
    areaPtr = &Game_area_no;
    *(s32 *)0x1F800050 = Stage_area_exit_tbl[*areaPtr];
    Obj_list_create(Stage_obj_list_tbl[*areaPtr], Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*areaPtr]], &Stage_area_light_tbl[*areaPtr]);
    Area_map_set(Stage_area_map_tbl[*areaPtr]);
}

typedef struct { u16 flag; u8 id; u8 pad03; } FlagCue80100598;
extern FlagCue80100598 St00_flag_scene_tbl[];
void Sce_event_start(u8);

/* Starts the scene of the first entry in the flag table whose story flag is set. */
void Stage_event_check(void) {
    FlagCue80100598 *entry;

    for (entry = St00_flag_scene_tbl; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test(entry->flag)) {
            Sce_event_start(entry->id);
            break;
        }
    }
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

extern s8 Scene01_tint_on;
extern s8 Scene01_tint_r;
extern s8 Scene01_tint_g;
extern s8 Scene01_tint_b;
extern s8 Scene01_tint_abr;
typedef struct { u8 pad0[0x10]; s32 time; u8 pad14[0x10]; u8 *first; u8 pad28[8]; u8 *second; } W4Cue;

#define W4C ((W4Cue *)work)
/* Cue routine of scene 0x01 (shot 0, part 0), run each frame with the cue's clock at
   0x10. At 0 turns on the dark screen tile (subtracts grey 0x40) and gives the actors of
   slots 0 and 3 their full colour; at 0x1A9 slot 0 takes action 6; at 0x1D1 slot 3 takes
   action 2. */
void Scene01_cue_0_0(SCENE_WORK *work) {
    if (W4C->time == 0) {
        Scene01_tint_on = 1;
        Scene01_tint_b = 0x40;
        Scene01_tint_g = 0x40;
        Scene01_tint_r = 0x40;
        ((OBJ_WORK *)W4C->first)->color = 0x4210;
        Scene01_tint_abr = 2;
        ((SMALL_OBJ_WORK *)W4C->second)->color = 0x808080;
    }
    if (W4C->time == 0x1A9) {
        W4C->first[9] = 6;
        W4C->first[0xA] = 0;
    }
    if (W4C->time == 0x1D1) {
        W4C->second[9] = 2;
        W4C->second[0xA] = 0;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 1), run each frame with the cue's clock at
   0x10. On the first frame turns the screen tile off and resets the actors
   of slots 0 and 3 (slot 0: x 0, heading 0x800, action 1). */
void Scene01_cue_0_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->x_fixed = Scene01_tint_on = 0;
        ((OBJ_WORK *)scene->actors[0])->heading = 0x800;
        ((OBJ_WORK *)scene->actors[0])->act = 1;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
        ((OBJ_WORK *)scene->actors[3])->act = 0;
        ((OBJ_WORK *)scene->actors[3])->step = 0;
        ((SMALL_OBJ_WORK *)scene->actors[3])->x = 0;
        ((SMALL_OBJ_WORK *)scene->actors[3])->color = 0x808080;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 2), run each frame with the cue's clock at
   0x10. At frame 0x1E the actor of slot 0 takes action 2. */
void Scene01_cue_0_2(SCENE_WORK *scene) {
    if (scene->cue_time == 0x1E) {
        ((OBJ_WORK *)scene->actors[0])->act = 2;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Does nothing. */
void Scene01_cue_0_3(void) {
}

/* Cue routine of a scene: on the cue's first frame the actor of slot 0 goes to action 0. */
void Scene01_cue_0_4(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 0;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 5), run each frame with the cue's clock at
   0x10. On the first frame puts the actor of slot 0 at (0, -272, 3417) with
   action 2; at frame 0x14 returns it to action 0. */
void Scene01_cue_0_5(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[0];
    if (scene->cue_time == 0) {
        actor->act = 2;
        actor->y_fixed = 0xFEF00000;
        actor->step = 0;
        actor->x_fixed = 0;
        actor->z_fixed = 0x0D590000;
    }
    if (scene->cue_time == 0x14) {
        actor->step = 0;
        actor->act = 0;
    }
}

void *Effect_alloc();

/* Cue routine of scene 0x01 (shot 0, part 6), run each frame with the cue's clock at
   0x10. At 0x1E the actor of slot 0 takes action 3; at 0x60 spawns effect
   kind 2 (byte 3 = 1) at a fixed point. */
void Scene01_cue_0_6(SCENE_WORK *scene) {
    EFFECT_WORK *effect;

    if (scene->cue_time == 0x1E) {
        ((OBJ_WORK *)scene->actors[0])->act = 3;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
    if (scene->cue_time == 0x60) {
        effect = Effect_alloc();
        effect->flags = 1;
        effect->kind = 2;
        effect->xC = 2;
        effect->x = 0x10;
        effect->y = -0x194;
        effect->variant = 1;
        ((EFFECT02_WORK *)effect)->is_particle = 0;
        ((EFFECT02_WORK *)effect)->color_no = 0;
        effect->z = 0xDF0;
    }
}

extern s8 Eve_work0_variant;

/* Cue routine of scene 0x01 (shot 0, part 7), run each frame with the cue's clock at
   0x10. Steps the actor of slot 0 through actions 4, 5 and 7 (at 0, 0xD2,
   0x136), writes 1 to byte 3 of the first event work at 0x78 and starts action 1 of slot 2's
   actor at 0x172. */
void Scene01_cue_0_7(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[0];
    if (scene->cue_time == 0) {
        actor->act = 4;
        actor->step = 0;
    }
    if (scene->cue_time == 0x78) {
        Eve_work0_variant = 1;
    }
    if (scene->cue_time == 0xD2) {
        actor->act = 5;
        actor->step = 0;
    }
    if (scene->cue_time == 0x136) {
        actor->act = 7;
        actor->step = 0;
    }
    if (scene->cue_time == 0x172) {
        ((OBJ_WORK *)scene->actors[2])->act = 1;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 8), run each frame with the cue's clock at
   0x10. At 0x32 the actor of slot 0 moves 80 down (+y) and takes action 8. */
void Scene01_cue_0_8(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[0];
    if (scene->cue_time == 0x32) {
        actor->act = 8;
        actor->step = 0;
        actor->y_fixed += 0x500000;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 9), run each frame with the cue's clock at
   0x10. At 0x3C the actor of slot 2 takes action 2. */
void Scene01_cue_0_9(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[2];
    if (scene->cue_time == 0x3C) {
        actor->act = 2;
        actor->step = 0;
    }
}

u8 *Eve_work_alloc();

/* Cue routine of scene 0x01 (shot 0, part 10), run each frame with the cue's clock at
   0x10. On the first frame spawns three event works (kind 3 variants 2 and 3,
   kind 4 variant 0). Then starts action 1 of slots 8, 9 and 7 (at 0x1A, 0x21, 0x28); at 0x31
   slot 0 takes action 9 and the camera shake is switched on. */
void Scene01_cue_0_10(SCENE_WORK *scene) {
    EVE_OBJ_WORK *spawned;

    if (scene->cue_time == 0) {
        spawned = Eve_work_alloc();
        spawned->flags = 1;
        spawned->kind = 3;
        spawned->x4 = 0;
        spawned->variant = 2;
        spawned->x5 = 0;
        spawned = Eve_work_alloc();
        spawned->flags = 1;
        spawned->kind = 3;
        spawned->x4 = 0;
        spawned->variant = 3;
        spawned->x5 = 0;
        spawned = Eve_work_alloc();
        spawned->flags = 1;
        spawned->kind = 4;
        spawned->x4 = 0;
        spawned->variant = 0;
        spawned->x5 = 0;
    }
    if (scene->cue_time == 0x1A) {
        ((OBJ_WORK *)scene->actors[8])->act = 1;
        ((OBJ_WORK *)scene->actors[8])->step = 0;
    }
    if (scene->cue_time == 0x21) {
        ((OBJ_WORK *)scene->actors[9])->act = 1;
        ((OBJ_WORK *)scene->actors[9])->step = 0;
    }
    if (scene->cue_time == 0x28) {
        ((OBJ_WORK *)scene->actors[7])->act = 1;
        ((OBJ_WORK *)scene->actors[7])->step = 0;
    }
    if (scene->cue_time == 0x31) {
        extern u8 Scene01_shake_on;

        ((OBJ_WORK *)scene->actors[0])->act = 9;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
        Scene01_shake_on = 1;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 11), run each frame with the cue's clock at
   0x10. On the first frame hides the actor of slot 2 (clears bit 1 of byte 0)
   and gives slot 0's actor action 0xA. */
void Scene01_cue_0_11(SCENE_WORK *scene) {
    OBJ_WORK *flags;

    if (scene->cue_time == 0) {
        flags = scene->actors[2];
        flags->flags &= 0xFD;
        ((OBJ_WORK *)scene->actors[0])->act = 0xA;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 12), run each frame with the cue's clock at
   0x10. On the first frame slot 0's actor goes to x 0, y 0, heading 0, action
   0xB. Then slots 4, 5 and 6 take action 1 (at 1, 0xD, 0x19) and slot 3 action 3 (at 0x44). */
void Scene01_cue_0_12(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->act = 0xB;
        actor->step = 0;
        actor->x_fixed = 0;
        actor->y_fixed = 0;
        actor->heading = 0;
    }
    if (scene->cue_time == 1) {
        ((OBJ_WORK *)scene->actors[4])->act = 1;
        ((OBJ_WORK *)scene->actors[4])->step = 0;
    }
    if (scene->cue_time == 0xD) {
        ((OBJ_WORK *)scene->actors[5])->act = 1;
        ((OBJ_WORK *)scene->actors[5])->step = 0;
    }
    if (scene->cue_time == 0x19) {
        ((OBJ_WORK *)scene->actors[6])->act = 1;
        ((OBJ_WORK *)scene->actors[6])->step = 0;
    }
    if (scene->cue_time == 0x44) {
        ((OBJ_WORK *)scene->actors[3])->act = 3;
        ((OBJ_WORK *)scene->actors[3])->step = 0;
    }
}

/* Has the shape of a cue routine: on the first frame the actor of slot 3 takes action 3.
   No cue table entry that reaches it was found; probably unused. */
void Scene01_slot3_act3_unused(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[3])->act = 3;
        ((OBJ_WORK *)scene->actors[3])->step = 0;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 16), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 moves 200 along +z and takes
   action 0xC. */
void Scene01_cue_0_16(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->act = 0xC;
        actor->step = 0;
        actor->z_fixed += 0xC80000;
    }
}

extern u8 Scene01_shake_on;
s32 rand(void);

/* Cue routine of scene 0x01 (shot 0, part 17), run each frame with the cue's clock at
   0x10. At frame 6 switches the camera shake off. Up to frame 0x1E spawns two
   puffs (effect 0x83) each frame at random points around the actor of slot 0. */
void Scene01_cue_0_17(SCENE_WORK *scene) {
    OBJ_WORK *actor;
    EFFECT83_WORK *effect;

    if (scene->cue_time == 6) {
        Scene01_shake_on = 0;
    }
    if (scene->cue_time < 0x1F) {
        actor = scene->actors[0];
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 0x83;
            effect->variant = 0;
            effect->pos_x = (u16)actor->x + (rand() & 0x3F) - 0x1F;
            effect->pos_y = (u16)actor->y + (rand() & 0x1F) - 0xF;
            effect->pos_z = (u16)actor->z + (rand() & 0x3F) - 0x1F;
        }
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 0x83;
            effect->variant = 0;
            effect->pos_x = (u16)actor->x + (rand() & 0x3F) - 0x1F;
            effect->pos_y = (u16)actor->y + (rand() & 0x1F) - 0xF;
            effect->pos_z = (u16)actor->z + (rand() & 0x3F) - 0x1F;
        }
    }
}

/* Cue routine of a scene: on the cue's first frame the actor of slot 0 goes to action 0. */
void Scene01_cue_0_18(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 0;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x01 (shot 0, part 19), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 takes action 0xB. */
void Scene01_cue_0_19(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 11;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

extern u8 *Sce_camera_script;
void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(u8 *);
void Obj_model_set(u8 *, s32);
extern u8 Scene01_actor_tbl[];
extern u8 Scene01_camera_script[];
extern u8 Scene01_cue_tbl[];
extern u8 Scene01_variant_tbl[];
/* Sets up scene 0x01's cues: starts the scripted camera and its script, spawns 16 scene
   entries (slot 0 a big actor, slots 1 to 15 small objects, each given its model variant),
   sets their tints, spawns effect kind 2 (kept in slot 16) and points 0xA4 at the cue table. */
void Scene01_cue_start(SCENE_WORK *scene) {
    s32 i;
    SMALL_OBJ_WORK *model;
    EFFECT_WORK *effect;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene01_camera_script;
    for (i = 0; i < 0x10; i++) {
        model = ((u8 *(*)(u8 *))Sce_actor_spawn)(Scene01_actor_tbl + i * 0x14);
        if (i != 0) {
            Obj_model_set(model, (s32)(Scene01_variant_tbl + i));
            model->color = 0x808080;
        }
    }
    ((SMALL_OBJ_WORK *)scene->actors[1])->color = 0x808080;
    ((SMALL_OBJ_WORK *)scene->actors[15])->color = 0x02808080;
    ((SMALL_OBJ_WORK *)scene->actors[3])->color = 0;
    effect = (u8 *)Effect_alloc();
    effect->flags = 1;
    effect->kind = 2;
    effect->variant = 0;
    effect->xC = 2;
    ((EFFECT02_WORK *)effect)->is_particle = 0;
    ((EFFECT02_WORK *)effect)->color_no = 0;
    effect->x = 0;
    effect->y = -0x194;
    effect->z = 0xE00;
    scene->actors[16] = effect;
    Scene01_tint_on = 0;
    scene->cue = Scene01_cue_tbl;
}

extern s32 Sce_camera_target_y[];

/* One frame of scene 0x01's cues: while the shake flag is 1, moves the camera's target
   2 up or down (changing every second frame); then, unless the shot is 0xFF, runs the current
   cue's routine (the word at +4 of the cue). */
void Scene01_cue_run(SCENE_WORK *scene) {
    if (Scene01_shake_on == 1) {
        if (*(u16 *)0x1F800002 & 2) {
            Sce_camera_target_y[0] += 0x20000;
        } else {
            Sce_camera_target_y[0] += -0x20000;
        }
    }
    if (scene->shot != 0xFF) {
        (*(void (***)(u8 *))(&scene->cue))[1](scene);
    }
}

RODATA_FILE(01);
/* Scene 0x01 (Sce_event_tbl entry 0x01). Byte 4 is the step: wait for the fade, hold the
   player and hide them, start the streamed sound, fade, run the cues until the last one (part
   0x13, frame 0x2C) or a skip, fade out, then ask for stage 0 area 1, clear flag 0x604 and
   free the player. */
void Scene01_main(SCENE_WORK *scene) {
    extern s16 Screen_fade_state;
    extern u8 Player_work[];
    s32 Pl_control_take_try();
    void Screen_fade_start();
    s32 Sce_flag_off();
    void Pl_control_return();
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern u8 Area_change_state;
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    void Sound_seq_stop_all();
    void Cd_xa_control();
    void Cd_xa_play();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    void Sce_camera_move();
    void Sce_cue_update();

    switch (scene->step) {
    case 0:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    case 1:
        if (((s32 (*)())Pl_control_take_try)(Player_work)) {
            Player_work[0] &= 0xFC;
            scene->step++;
        }
        break;
    case 2:
        Sound_seq_stop_all();
        Cd_xa_play(0x20000003);
        scene->step++;
        break;
    case 3:
        if (Cd_reading_check()) {
            scene->timer = 0x37;
            scene->step++;
        }
        break;
    case 4:
        if (--scene->timer == 0) {
            scene->step++;
            ((void (*)())Screen_fade_start)(2);
        }
        break;
    case 5:
        Scene01_cue_start(scene);
        scene->step++;
        break;
    case 6:
        Scene01_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (Screen_fade_state == 0) {
            if ((scene->part == 0x13 && scene->cue_time == 0x2C) || Sce_skip_check()) {
                ((void (*)())Screen_fade_start)(0xA);
                scene->step++;
            }
        }
        if (*(u8 *)&Scene01_tint_on != 0) {
            Screen_tint_draw(Scene01_tint_r, Scene01_tint_g, Scene01_tint_b, *(u8 *)&Scene01_tint_abr);
        }
        break;
    case 7:
        Scene01_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_area_no = 1;
            Area_change_pos = 0xB06;
            Area_change_pos_y = -1;
            Area_change_pos_z = -0x12E1;
            Area_change_stage_no = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            ((void (*)())Sce_flag_off)(0x604);
            Player_work[0] |= 1;
            ((void (*)())Pl_control_return)(Player_work);
            scene->active = 0;
            Cd_xa_control(0, 1, 0);
        }
        if (*(u8 *)&Scene01_tint_on != 0) {
            Screen_tint_draw(Scene01_tint_r, Scene01_tint_g, Scene01_tint_b, *(u8 *)&Scene01_tint_abr);
        }
        break;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 0), run each frame with the cue's clock at
   0x10. Darkens the actor of slot 0 on the first frame, then at set frames
   writes byte 0xC of the slot 2 and 3 actors (1, later 2) and moves slot 0's actor to actions
   1 and 2. */
void Scene02_cue_0_0(SCENE_WORK *scene) {
    OBJ_WORK *actor = scene->actors[0];
    s32 unused[2];

    if (scene->cue_time == 0) {
        actor->color = 0x2108;
    }
    if (scene->cue_time == 0x14A) {
        scene->actors[2][0xC] = scene->actors[3][0xC] = 1;
    }
    if (scene->cue_time == 0x1AE) {
        actor->act = 1;
        actor->step = 0;
    }
    if (scene->cue_time == 0x1B8) {
        actor->xB = 1;
    }
    if (scene->cue_time == 0x1EF) {
        scene->actors[2][0xC] = scene->actors[3][0xC] = 2;
    }
    if (scene->cue_time == 0x219) {
        actor->act = 2;
        actor->step = 0;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 1), run each frame with the cue's clock at
   0x10. On the first frame shows the actor of slot 1 and gives slot 0's actor
   action 3; at 0x82 writes 1 to byte 0xC of the slot 2 and 3 actors. */
void Scene02_cue_0_1(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->flags |= 2;
        ((OBJ_WORK *)scene->actors[0])->act = 3;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
    if (scene->cue_time == 0x82) {
        u8 *slot2 = scene->actors[2];
        u8 *slot3 = scene->actors[3];
        slot3[0xC] = 1;
        slot2[0xC] = 1;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 2), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 takes action 4. */
void Scene02_cue_0_2(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 4;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 3), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 takes action 5. */
void Scene02_cue_0_3(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 5;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 4), run each frame with the cue's clock at
   0x10. On the first frame places the actor of slot 1 at (500, -7169, 384)
   with the neutral colour 0x4210. */
void Scene02_cue_0_4(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->x_fixed = 0x01F40000;
        actor->y_fixed = 0xE3FF0000;
        actor->z_fixed = 0x01800000;
        actor->color = 0x4210;
    }
}

void *Effect_alloc();

/* Cue routine of scene 0x02 (shot 0, part 5), run each frame with the cue's clock at
   0x10. On the first frame spawns effect kind 5 at a fixed point. */
void Scene02_cue_0_5(SCENE_WORK *scene) {
    EFFECT_WORK *effect;

    if (scene->cue_time == 0) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 5;
            ((EFFECT05_WORK *)effect)->particle_kind = 5;
            ((EFFECT05_WORK *)effect)->color_type = 2;
            effect->x = 0x1F4;
            effect->y = -0x1D50;
            ((EFFECT05_WORK *)effect)->is_particle = 0;
            effect->z = 0xEC;
        }
    }
}

/* Cue routine of scene 0x02 (shot 0, part 6), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 takes action 6. */
void Scene02_cue_0_6(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 6;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 7), run each frame with the cue's clock at
   0x10. The actor of slot 0 turns to heading 0x800 and takes action 7; at
   0x2D the actor of slot 1 takes action 1. */
void Scene02_cue_0_7(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[0];
        actor->heading = 0x800;
        actor->act = 7;
        actor->step = 0;
    }
    if (scene->cue_time == 0x2D) {
        actor = scene->actors[1];
        actor->act = 1;
        actor->step = 0;
    }
}

/* Does nothing. */
void Scene02_cue_0_8(void) {
}

/* Cue routine of scene 0x02 (shot 0, part 9), run each frame with the cue's clock at
   0x10. On the first frame slot 0's actor takes action 8 with z -992 and
   slot 1's actor action 0. */
void Scene02_cue_0_9(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[0];
        actor->act = 8;
        actor->step = 0;
        actor->z_fixed = 0xFC200000;
        actor = scene->actors[1];
        actor->act = 0;
        actor->step = 0;
    }
}

/* Does nothing. */
void Scene02_cue_0_10(void) {
}

/* Does nothing. */
void Scene02_cue_0_11(void) {
}

/* Does nothing. */
void Scene02_cue_0_12(void) {
}

/* Does nothing. */
void Scene02_cue_0_13(void) {
}

/* Cue routine of scene 0x02 (shot 0, part 14), run each frame with the cue's clock at
   0x10. At 0x1E the actor of slot 0 takes action 9. */
void Scene02_cue_0_14(SCENE_WORK *scene) {
    if (scene->cue_time == 0x1E) {
        ((OBJ_WORK *)scene->actors[0])->act = 9;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 15), run each frame with the cue's clock at
   0x10. The actor of slot 1 takes action 3 at z 0, and action 0 at 0x3C. */
void Scene02_cue_0_15(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[1];
    if (scene->cue_time == 0) {
        actor->act = 3;
        actor->step = 0;
        actor->z_fixed = 0;
    }
    if (scene->cue_time == 0x3C) {
        actor->act = 0;
        actor->step = 0;
    }
}

void Effect09_spawn(s16 *, s32, s32);

/* Cue routine of scene 0x02 (shot 0, part 16), run each frame with the cue's clock at
   0x10. On the first frame spawns two effects of kind 9 at fixed points. */
void Scene02_cue_0_16(SCENE_WORK *scene) {
    s16 pos[4];

    if (scene->cue_time == 0) {
        pos[0] = 0x260;
        pos[1] = -0x1D70;
        pos[2] = -0xF0;
        Effect09_spawn(pos, 0x250, 0x50);
        pos[0] = 0x1D0;
        pos[1] = -0x1D70;
        pos[2] = -0xB0;
        Effect09_spawn(pos, 0x250, 0x8E0);
    }
}

/* Cue routine of scene 0x02 (shot 0, part 17), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 goes to z -968 and takes
   action 0xA. */
void Scene02_cue_0_17(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    actor = (void *)scene->actors[0];
    if (scene->cue_time == 0) {
        actor->z_fixed = 0xFC380000;
        actor->act = 0xA;
        actor->step = 0;
    }
}

/* Does nothing. */
void Scene02_cue_0_18(void) {
}

/* Cue routine of scene 0x02 (shot 0, part 19), run each frame with the cue's clock at
   0x10. At 0x3C slot 0's actor takes action 0xB, and slot 4's actor is shown
   and takes action 1. */
void Scene02_cue_0_19(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0x3C) {
        ((OBJ_WORK *)scene->actors[0])->act = 0xB;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
        actor = (void *)scene->actors[4];
        actor->flags = (u8) (actor->flags | 2);
        ((OBJ_WORK *)scene->actors[4])->act = 1;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 20), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 1 goes to z -448. */
void Scene02_cue_0_20(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[1])->z_fixed = 0xFE400000;
    }
}

/* Cue routine of scene 0x02 (shot 0, part 21), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 1 takes action 2. */
void Scene02_cue_0_21(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[1])->act = 2;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
    }
}

/* Does nothing. */
void Scene02_cue_0_22(void) {
}

/* Cue routine of scene 0x02 (shot 0, part 23), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 1 takes action 0 and slot 4's
   actor goes to step 2. */
void Scene02_cue_0_23(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[1])->act = 0;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
        ((OBJ_WORK *)scene->actors[4])->step = 2;
    }
}

/* Does nothing. */
void Scene02_cue_0_24(void) {
}

extern u8 Scene02_actor_tbl[];
extern u8 Scene02_camera_script[];
extern u8 Scene02_cue_tbl[];

/* Sets up scene 0x02's cues: starts the scripted camera and its script, spawns 14 scene
   entries and points 0xA4 at the cue table. */
void Scene02_cue_start(SCENE_WORK *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene02_camera_script;
    for (i = 0; i < 0xE; i++) {
        Sce_actor_spawn(&Scene02_actor_tbl[i * 0x14]);
    }
    scene->cue = Scene02_cue_tbl;
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene02_cue_run(void *arg) {
    SCENE_WORK *work = arg;
    if (work->shot != 0xFF) {
        (*(void (**)())(work->cue + 4))();
    }
}

typedef struct {
    u8 active;
    u8 pad1[3];
    u8 step;
    u8 pad5[3];
    u8 script;
    u8 pad9[3];
    s32 timer;
} Scene_8010194C;

/* Scene 0x02 (Sce_event_tbl entry 0x02): wait for the fade, hold and hide the player,
   start the streamed sound, fade, run the cues until shot 0xFF or a skip, fade out, then ask
   for stage 2 area 0, clear flag 0x605 and free the player. The C type's `script` is the shot
   number at byte 8. */
void Scene02_main(void *arg) {
    extern s16 Screen_fade_state;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern u8 Area_change_state;
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern u8 Player_work[];
    s32 Sce_flag_off(s32);
    void Screen_fade_start(s32);
    void Sound_seq_stop_all(void);
    void Cd_xa_control(s32, s32, s32);
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move(void);
    void Sce_cue_update(void);
    s32 Pl_control_take_try(u8 *);
    void Pl_control_return(u8 *);
    void Scene02_cue_run(void *);
    Scene_8010194C *scene = arg;

    switch (scene->step) {
    case 0:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    case 1:
        if (Pl_control_take_try(Player_work)) {
            Player_work[0] &= 0xFC;
            scene->step++;
        }
        break;
    case 2:
        Sound_seq_stop_all();
        Cd_xa_play(0x20000002);
        scene->step++;
        break;
    case 3:
        if (Cd_reading_check()) {
            scene->timer = 0x1E;
            scene->step++;
        }
        break;
    case 4:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 5:
        Scene02_cue_start((u8 *)scene);
        scene->step++;
        break;
    case 6:
        if (Screen_fade_state == 0 && (Sce_skip_check() || scene->script == 0xFF)) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 7:
        Scene02_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 7 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 2;
            Area_change_area_no = 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            Sce_flag_off(0x605);
            scene->active = 0;
            Cd_xa_control(0, 1, 0);
            Pl_control_return(Player_work);
        }
        break;
    }
}

/* Cue routine of scene 0x03 (shot 0, part 0), run each frame with the cue's clock at
   0x10. At frame 0xF the actor of slot 1 takes action 1. */
void Scene03_cue_0_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0xf) {
        ((OBJ_WORK *)scene->actors[1])->act = 1;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
    }
}

extern void *Scene03_emitter0;
extern void *Scene03_emitter1;
extern void *Scene03_emitter2;
extern void *Scene03_emitter3;
extern void *Scene03_emitter4;
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);

/* Cue routine of scene 0x03 (shot 0, part 1), run each frame with the cue's clock at
   0x10. Gives the actor of slot 1 action 3, then from frame 0xE6 to 0x104
   starts five emitters (effect kind 0), four placed around that actor, and keeps their
   pointers so a later cue can free them. */
void Scene03_cue_0_1(SCENE_WORK *scene) {
    OBJ_WORK *actor = scene->actors[1];
    u16 x = (u16)actor->x;
    u16 y = (u16)actor->y;
    u16 z = (u16)actor->z;
    s16 pos[4];

    if (scene->cue_time == 0) {
        actor->act = 3;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
    }
    if (scene->cue_time == 0xE6) {
        pos[0] = x - 0x40;
        pos[1] = y - 0x174;
        pos[2] = z + 0x58;
        Scene03_emitter0 = Effect00_emitter_spawn((u16 *)pos, 1, 1, 0, -2, 0);
        pos[0] = -0x15E;
        pos[1] = -0x226;
        pos[2] = -0x384;
        Scene03_emitter4 = Effect00_emitter_spawn((u16 *)pos, 1, 1, 0, -2, 0);
    }
    if (scene->cue_time == 0xF0) {
        pos[0] = x + 0x7E;
        pos[1] = y - 0x180;
        pos[2] = z + 0x28;
        Scene03_emitter1 = Effect00_emitter_spawn((u16 *)pos, 1, 1, 0, -2, 0);
    }
    if (scene->cue_time == 0xF5) {
        pos[0] = x + 0x38;
        pos[1] = y - 0xE8;
        pos[2] = z + 0x78;
        Scene03_emitter2 = Effect00_emitter_spawn((u16 *)pos, 1, 1, 0, -2, 0);
    }
    if (scene->cue_time == 0x104) {
        pos[0] = x - 0x28;
        pos[1] = y - 0x128;
        pos[2] = z + 0xC4;
        Scene03_emitter3 = Effect00_emitter_spawn((u16 *)pos, 1, 1, 0, -2, 0);
    }
}

/* Does nothing. */
void Scene03_cue_0_2(void) {
}

/* Cue routine of scene 0x03 (shot 0, part 3), run each frame with the cue's clock at
   0x10. At frame 0x23 writes 0xC to byte 0x128 of the slot 1 actor (what
   that byte selects is unknown). */
void Scene03_cue_0_3(SCENE_WORK *scene) {
    if (scene->cue_time == 0x23) {
        ((SCENE_ACTOR_PARTS *)scene->actors[1])->part[12].mesh = 0xC;
    }
}

/* Cue routine of scene 0x03 (shot 1, part 0), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 0 takes action 1. */
void Scene03_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 1;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Does nothing. */
void Scene03_cue_1_3(void) {
}

void *Effect_alloc();
extern void *Scene03_emitter0;
extern void *Scene03_emitter1;
extern void *Scene03_emitter2;
extern void *Scene03_emitter3;
extern void *Scene03_emitter4;

/* Cue routine of scene 0x03 (shot 2, part 0), run each frame with the cue's clock at
   0x10. On the first frame returns the actors of slots 0 and 1 to action 0
   and frees the five emitters; at 0x3C spawns effect kind 5 at a fixed point. */
void Scene03_cue_2_0(SCENE_WORK *scene) {
    EFFECT_WORK *effect;

    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[1])->act = 0;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
        ((OBJ_WORK *)scene->actors[0])->act = 0;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
        Effect_free(Scene03_emitter0);
        Effect_free(Scene03_emitter1);
        Effect_free(Scene03_emitter2);
        Effect_free(Scene03_emitter3);
        Effect_free(Scene03_emitter4);
    }
    if (scene->cue_time == 0x3C) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 5;
            ((EFFECT05_WORK *)effect)->particle_kind = 5;
            ((EFFECT05_WORK *)effect)->color_type = 2;
            effect->x = -0x100;
            effect->y = -0x2D8;
            ((EFFECT05_WORK *)effect)->is_particle = 0;
            effect->z = -0x370;
        }
    }
}

s32 Obj_work_flag_change(s32, s32);

/* Cue routine of scene 0x03 (shot 2, part 1), run each frame with the cue's clock at
   0x10. On the first frame the actor of slot 1 takes action 2 (and 0xD in
   byte 0x128), and every effect of a kind below 0x80 is freed. */
void Scene03_cue_2_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[1])->act = 2;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
        ((SCENE_ACTOR_PARTS *)scene->actors[1])->part[12].mesh = 0xD;
        Obj_work_flag_change(0x40, 0x80);
    }
}

/* Cue routine of a scene: on the cue's first frame the actor of slot 0 goes to action 0. */
void Scene03_cue_2_2(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 0;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

/* Does nothing. */
void Scene03_cue_1_2(void) {
}

extern u8 Player_work[];
extern s8 Big_actor_first_mode;
extern u8 Scene03_actor_tbl[];
extern u8 Scene03_camera_script[];
extern u8 Scene03_cue_tbl[];

/* Sets up scene 0x03's cues: holds and hides the player, starts the scripted camera and its
   script, sets mode 2 (free) in the first big actor, spawns two scene entries, points 0xA4 at
   the cue table and zeroes bytes 0xA, 0xB and the timer. */
void Scene03_cue_start(SCENE_WORK *scene) {
    s32 unused[2];

    Player_work[0] &= 0xFC;
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene03_camera_script;
    Big_actor_first_mode = 2;
    Sce_actor_spawn(Scene03_actor_tbl);
    Sce_actor_spawn(Scene03_actor_tbl + 0x14);
    scene->cue = Scene03_cue_tbl;
    scene->xB = 0;
    scene->xA = 0;
    scene->timer = 0;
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

/* Scene 0x03 (Sce_event_tbl entry 0x03). Byte 4 is the step: hold the player, start the
   streamed sound, set up the cues, run them until shot 0xFF or a skip, fade out, then ask for
   stage 0 area 4, clear flag 0x606 and free the player. */
void Scene03_main(void *arg) {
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
    extern s32 Sce_flag_off(s32);
    extern void Screen_fade_start(s32);
    extern s32 Pl_control_take_try(u8 *);
    extern void Pl_control_return(u8 *);
    extern s32 Sound_seq_stop_all();
    extern s32 Cd_xa_control();
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_skip_check();
    extern s32 Sce_camera_move();
    extern s32 Sce_cue_update();
    extern s32 Hud_bar_free_all();
    extern s32 Pl_life_full_set();
    extern s32 Sce_cue_run();
    SCENE_WORK *scene = arg;

    switch (scene->step) {
    case 0:
        Hud_bar_free_all();
        if (Pl_control_take_try(Player_work) != 0) {
            scene->step++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        Cd_xa_play(0x20000001);
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            scene->timer = 0x1E;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 4:
        Scene03_cue_start(scene);
        scene->step++;
    case 5:
        if (Screen_fade_state == 0 && (scene->shot == 0xFF || Sce_skip_check() != 0)) {
            Screen_fade_start(0xA);
            scene->step++;
        }
    case 6:
        Sce_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 6 && Screen_fade_state == 0) {
            Pl_life_full_set();
            Area_change_state = 2;
            Area_change_stage_no = 0;
            Area_change_area_no = 4;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_in = Area_change_fade_out = 0xFF;
            Sce_flag_off(0x606);
            scene->active = 0;
            Cd_xa_control(0, 1, 0);
            Player_work[0] |= 1;
            Pl_control_return(Player_work);
        }
        break;
    }
}

s32 rand(void);
extern s32 (*Actor03_mode_tbl[])();

/* One frame of this actor: keeps last frame's position and angles, rolls a new
   random number for its picks, runs the mode, plays animation byte 0xAC, draws
   the shadow and adds its hit sphere, which both takes hits and carries the
   contact attack of the current action. */
void Actor03_main(ACTOR03_WORK *actor) {
    ACTOR03_STATE *work;

    actor->prev_anim_no = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor03_mode_tbl[actor->mode](actor);
    work = &actor->state.work_flags;
    if (actor->prev_anim_no != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (work->work_flags & 4)) {
        *(ActorVector *)&work->hit_point[0] = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&work->hit_point[0], 0x50, 0, 0x8000, actor->id, &work->hit_word, (u16)work->contact_attack | 0x04880000, 0x800000, 0);
    }
    work->hit_word = 0;
}

extern u8 **Actor_param_tbl;
extern u8 Actor03_body_box[];

/* Mode 0: model, body box, sight probe and life from the kind's parameter row
   (script bit 0x10 takes the second row). Variant 0x20 starts without sight,
   hit sphere or damage; variant 0x40 starts in action 8, the forward tumble,
   and any other starts standing in action 0. */
void Actor03_init(ACTOR03_WORK *actor) {
    ACTOR03_STATE *mine = &actor->state;
    s32 life;
    s32 y;

    actor->flags |= 2;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    if (actor->variant & 0x20) {
        actor->state.work_flags = 0;
    } else {
        actor->state.work_flags = 0xE;
    }
    *(s32 *)&mine->action_timer = 0;
    if (actor->xC & 0x10) {
        mine->param_row = 1;
    }
    *(s32 *)&mine->contact_attack = 0;
    mine->hit_word = 0;
    mine->unk_340 = 0;
    Sight_probe_init(&mine->sight_probe, ((u8 (*)[16])Actor_param_tbl[actor->kind])[mine->param_row][0xF], -0x60);
    mine->shoot_rest = 0;
    mine->near_wait = 0;
    mine->death_fuse = 4;
    mine->wake_flag = actor->placed_wake_flag;
    mine->unk_368 = 0;
    mine->turn_step = 0;
    mine->unk_370 = 0;
    life = ((u8 (*)[16])Actor_param_tbl[actor->kind])[mine->param_row][8] * 16;
    actor->life_before = actor->life_max = actor->life = life * ((actor->xF & 0x7F) + 1);
    actor->body_box = Actor03_body_box;
    actor->examine_box = 0;
    if (actor->variant & 0x40) {
        actor->mode = 1;
        actor->act = 8;
        *(s16 *)&actor->step = 0;
        actor->y += 0x20;
        actor->y_fixed = (u16)actor->y << 16;
        Obj_anim_set(actor, 0xC, 0);
    } else {
        y = Obj_ground_height_get(actor);
        actor->y = y;
        actor->y_fixed = y << 16;
        actor->mode = 1;
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Obj_anim_set(actor, 0, 0);
    }
    actor->color = 0x4210;
}

void Sound_call2();
s32 Sight_probe_check();
void Actor_free();
void Obj_drops_row_spawn(void *, void *, s32);
s32 Actor03_patrol_pick();
s32 Actor03_damage_take();

typedef struct { s16 x, y, z, pad; } Vec16_80102600;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_80102600 pos;
} Effect_80102600;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_80102600 *effect;
} Work_80102600;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80102600 pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_80102600 centre;
    u8 pad188[0x328 - 0x188];
    Work_80102600 work;
} Actor_80102600;

/* Mode 1: looks for the player (flag 0x10), takes a hit while flag 2 allows
   it, runs the action and, when the action says it is done (flag 1), picks the
   next one. A flinch at life 50 or less leads to the self-destruct action.
   Runs the countdowns; flag 0x40 is the death fuse, after which the actor
   blasts, drops its pickups and is removed. */
void Actor03_play(Actor_80102600 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_80102600 *work = &actor->work;

    if (!(actor->kind & 0x20) && ((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= ~0x10;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))Actor03_damage_take)(actor);
    }
    Actor03_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 1:
            actor->routine = actor->blocked;
            break;
        case 6:
            if (actor->life < 0x33) {
                actor->routine = 5;
            } else if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))Actor03_patrol_pick)(actor);
            }
            break;
        default:
            if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))Actor03_patrol_pick)(actor);
            }
            break;
        }
        *(s16 *)&actor->stage = 0;
        actor->kind &= ~0x40;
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
    if ((work->flags & 0x40) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->centre, work->move);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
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
 * These bodies recur across the whole game -- Actor03_free alone has 144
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

/* A 16.16 vector read as halves, as Vec_offset_by_heading writes it. */
typedef struct {
    s16 x_frac, x, y_frac, y, z_frac, z, w_frac, w;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();

/* Mode 2: gives the actor's slot back. */
void Actor03_free(void) {
    Actor_free();
}

/* Action 0: wait. Stands for 30 frames and is done. With variant bit 0x80 it
   lies in wait instead, until the player comes near or it is hit (or, with
   variant bit 0x20, until a story flag is set), then starts action 3. */
void Actor03_act_wait(ACTOR03_WORK *actor) {
    u16 *state = (u16 *)(&actor->state.work_flags);
    s32 ready;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        if (actor->variant & 0x80) {
            actor->step = 2;
        }
        actor->anim_no = 0;
        actor->state.action_timer = 0x1E;
        actor->state.contact_attack = 0;
        actor->variant &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        actor->state.work_flags |= 0x20;
        if (actor->variant & 0x20) {
            ready = Sce_flag_test(actor->state.wake_flag);
        } else {
            if (actor->player_dist <= 0x31FFFF) {
                goto advance;
            }
            ready = (s32)actor->state.hit_word & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor->act = 3;
            *(s16 *)&actor->step = 0;
        }
        break;
    }
}

extern u16 Player_pos;
s32 Vec_turn_step();

/* Action 1: turn. Takes an eighth of the angle to the player as the rate, then
   turns toward the player for 8 frames and is done. */
void Actor03_act_turn(void *arg) {
    typedef struct {
        u16 flags;
        u8 pad2[2];
        s16 timer;
        u8 pad6[2];
        s16 count;
        u8 padA[0x3A];
        s16 turn;
    } Work_801029B4;
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[9];
        s16 pos[4];
        u8 pad1C[0x3A];
        s16 angle;
        u8 pad58[0xE];
        s16 speed;
        u8 pad68[0x44];
        u8 action;
        u8 padAD[0x27B];
        Work_801029B4 work;
    } Actor_801029B4;
    Actor_801029B4 *actor = arg;
    Work_801029B4 *work = &actor->work;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 1;
        actor->speed = (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800) < 0
            ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)
            : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)) >> 3;
        work->timer = 8;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->speed);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        break;
    }
}

#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Action 2: walk. Moves forward, turning by the rate the pick chose. A wall or
   a floor step over 32 sends it to the turn action, followed by shooting if it
   has seen the player and more walking if not. Done once it sees the player. */
void Actor03_act_walk(ACTOR03_WORK *actor) {
    GuardState *state = (GuardState *) (&actor->state.work_flags);
    s16 height;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.contact_attack = 0;
    case 1:
        if (actor->anim_mark == 1) {
            Sound_call2(0xB0, &actor->x);
        }
        actor->heading = ((u16)actor->heading + (u16)actor->turn_speed) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        actor->y = height;
        actor->y_fixed = height << 0x10;
        if (ABS(actor->y - actor->prev_y) > 0x20) {
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
            actor->act = 1;
            *(s16 *)&actor->step = 0;
            if (state->flags & 0x10) {
                actor->next_action = 4;
            } else {
                actor->next_action = 2;
            }
        } else if (state->hit & 0xF00) {
            actor->act = 1;
            *(s16 *)&actor->step = 0;
            if (state->flags & 0x10) {
                actor->next_action = 4;
            } else {
                actor->next_action = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(02);
extern u16 Player_pos;
s32 Vec_turn_step();
void Obj_move_by_heading();
s32 Obj_map_collide();

typedef struct { s16 x, y, z, pad; } Vec16_80102C9C;
typedef struct { s32 x, y, z, pad; } Vec32_80102C9C;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80102C9C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x1C];
    s16 rest;
    u8 pad36[0xE];
    s16 turn;
    u8 pad46[2];
    s32 ground;
} Work_80102C9C;

typedef struct {
    u8 pad0[2];
    u8 moveSet, bits;
    u8 pad4[5];
    u8 routine, stage, sub;
    u8 padC;
    u8 wait;
    u8 padE[6];
    Vec16_80102C9C pos;
    Vec32_80102C9C fixed;
    Vec16_80102C9C prevPos;
    Vec32_80102C9C prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102C9C work;
} Actor_80102C9C;

#define ABS_80102C9C(x) ((x) < 0 ? -(x) : (x))

/* Action 3: rush attack. A short wind-up, then it runs along the floor,
   turning toward the player only in the last 4 frames. The contact attack goes
   off once it connects, which leads to action 6. A floor step over 32 puts it
   back and drops it into action 8; variant bit 0x20 removes it at the end. */
void Actor03_act_attack_rush(Actor_80102C9C *actor) {
    Work_80102C9C *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        actor->turnRate = 0;
        work->timer = 5;
        work->pause = ((Move_80102C9C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        work->timer = 5;
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        ((void (*)(s32, void *))Sound_call2)(0xB4, &actor->pos);
        if (work->flags & 0x20) {
            work->timer = (s8)actor->wait;
            work->flags &= ~0x20;
        } else {
            work->timer = 0x2D;
        }
        break;
    case 3:
        if (work->timer < 4) {
            actor->stage = 4;
            actor->turnRate = 0x100;
        }
    case 4:
        if (--work->timer < 0) {
            actor->stage = 5;
            actor->action++;
            work->timer = 0xA;
            work->pause = 0;
        } else {
            if (work->hit & 0x2000000) {
                actor->routine = 6;
                *(s16 *)&actor->stage = 0;
                break;
            }
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->angle, actor->turnRate);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x300, 0, 0);
            work->ground = ((s32 (*)(void *))Obj_map_collide)(actor);
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->fixed.y = actor->pos.y << 16;
            if (ABS_80102C9C(actor->pos.y - actor->prevPos.y) > 0x20) {
                actor->routine = 8;
                *(s16 *)&actor->stage = 0;
                actor->bits |= 0x40;
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                work->timer = -1;
            }
            if (work->ground & 0xF00) {
                work->timer = -1;
            }
            break;
        }
    case 5:
        if (actor->bits & 0x20) {
            ((void (*)(void *))Actor_free)(actor);
        }
        if (--work->timer < 0) {
            work->rest = 0x1E;
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80102C9C

void Actor03_shot_spawn();

typedef struct { s16 x, y, z, pad; } Vec16_80102FC0;
typedef struct { s32 x, y, z, pad; } Vec32_80102FC0;

typedef struct {
    u8 pad0[0xC];
    u8 rest;
    u8 padD[3];
} Move_80102FC0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x2A];
    s16 rest;
} Work_80102FC0;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_80102FC0 pos;
    Vec32_80102FC0 fixed;
    Vec16_80102FC0 prevPos;
    Vec32_80102FC0 prevFixed;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102FC0 work;
} Actor_80102FC0;

#define ABS_80102FC0(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces, puts it on the ground, and puts
   it back where it was if the ground changed height by more than 32. It is
   written out at each of its three uses, as the original's layout shows. */
#define SLIDE_80102FC0(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))Obj_map_collide)(actor); \
    actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor); \
    actor->fixed.y = actor->pos.y << 16; \
    if (ABS_80102FC0(actor->pos.y - actor->prevPos.y) > 0x20) { \
        actor->pos = actor->prevPos; \
        actor->fixed = actor->prevFixed; \
    }

/* Action 4: shoot. Steps back for 13 frames, waits (not with the second
   parameter row), fires one shot, recoils, steps forward again and sets the
   rest time before it may shoot again. A move over a floor step is undone. */
void Actor03_act_shoot(Actor_80102FC0 *actor) {
    Work_80102FC0 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x15;
        work->timer = 0xD;
        work->pause = 0;
        ((void (*)(s32, void *))Sound_call2)(0xB1, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            if (work->move != 0) {
                work->timer = 0;
            } else {
                work->timer = 0x10;
            }
        } else {
            SLIDE_80102FC0(actor, -0x70);
            break;
        }
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        actor->action++;
        work->timer = 0xB;
        ((void (*)(void *))Actor03_shot_spawn)(actor);
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 6;
        } else {
            SLIDE_80102FC0(actor, -work->timer << 5);
            break;
        }
    case 4:
        if (--work->timer < 0) {
            work->rest = ((Move_80102FC0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].rest;
            work->flags |= 1;
            break;
        }
        SLIDE_80102FC0(actor, 0xE0);
        break;
    }
}
#undef SLIDE_80102FC0
#undef ABS_80102FC0

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);
s32 rcos(s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010324C;
typedef struct { s32 x, y, z, pad; } Vec32_8010324C;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_8010324C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x20];
    s16 x38;
    u8 pad3A[0xE];
    s32 ground;
} Work_8010324C;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_8010324C pos;
    Vec32_8010324C fixed;
    u8 pad2C[0x18];
    s16 speedX, speedY, speedZ;
    u8 pad4A[4];
    s16 gravity;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x16];
    s16 power;
    u8 pad70[0x36];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010324C work;
} Actor_8010324C;

/* Action 5: self-destruct. With its contact attack on it pauses for 15 frames,
   then slides forward the way it faced at the start, bouncing off walls, until
   it connects or 115 frames in all pass; then its life is set to 0 and the death
   fuse starts. The starting speeds are shifted
   as unsigned values: the original uses a logical shift there. */
void Actor03_act_self_destruct(Actor_8010324C *actor) {
    Work_8010324C *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 4;
        actor->speedX = (u32)-((s32 (*)(s32))rsin)(actor->angle) >> 7;
        actor->speedY = 0x20;
        actor->gravity = 0x10;
        actor->speedZ = (u32)-((s32 (*)(s32))rcos)(actor->angle) >> 7;
        actor->work.timer = 0x73;
        actor->work.pause = ((Move_8010324C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[actor->work.move].pause;
        actor->work.flags &= ~8;
    case 1:
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB5, &actor->pos);
        }
        if (--work->timer < 0 || (work->hit & 0x2000000)) {
            work->pause = 0;
            actor->stage = 2;
            work->timer = 2;
        } else {
            if (actor->power <= 0) {
                work->flags |= 1;
                break;
            }
            if (work->timer < 100) {
                actor->fixed.x += actor->speedX << 16;
                if (actor->pos.y != ((s32 (*)(void *))Obj_ground_height_get)(actor)) {
                    actor->fixed.y += actor->speedY << 16;
                    actor->speedY += actor->gravity;
                } else {
                    actor->speedY = 0x20;
                }
                actor->fixed.z += actor->speedZ << 16;
                ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            }
            if ((work->ground = ((s32 (*)(void *))Obj_map_collide)(actor)) != 0) {
                if (work->ground & 0xF00) {
                    ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
                }
                if (work->ground & 0x100) {
                    actor->speedX = -__builtin_abs(actor->speedX);
                } else if (work->ground & 0x200) {
                    actor->speedX = __builtin_abs(actor->speedX);
                }
                if (work->ground & 0x400) {
                    actor->speedZ = -__builtin_abs(actor->speedZ);
                } else if (work->ground & 0x800) {
                    actor->speedZ = __builtin_abs(actor->speedZ);
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->power = 0;
            work->x38 = 0;
            work->flags |= 0x41;
        }
        break;
    }
}

s32 Obj_map_collide(void *);

/* Action 6: flinch. For 10 frames it sinks faster and faster, and it is done
   once that time is over and it is on the floor. Light hits lead here, and so
   does a rush attack that connects. */
void Actor03_act_flinch(ACTOR03_WORK *actor) {
    ACTOR03_STATE *mine = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 6;
        actor->state.action_timer = 0xA;
        actor->state.contact_attack = 0;
        /* fallthrough */
    case 1:
        if (--mine->action_timer < 0) {
            actor->step = 2;
        } else {
            actor->speed_y = 0xA - mine->action_timer;
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(actor, 0, actor->speed_y << 7, 0);
        if ((Obj_map_collide(actor) & 0x1000) && mine->action_timer < 0) {
            mine->work_flags |= 1;
        }
        break;
    }
}

extern u16 Player_pos;
extern u8 Actor03_hurt_back_tbl[];
extern u8 Actor03_hurt_back_time_tbl[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80103654;

/* Action 7: knocked back. Thrown backward in up to five bounces, each timed by
   a table of byte pairs, with no hit sphere if its life is gone. After the last
   landing it is done if dead; if not, it turns toward the player for a while
   first. */
void Actor03_act_hurt_back(ACTOR03_WORK *actor) {
    BounceState_80103654 *state = (BounceState_80103654 *)(&actor->state.work_flags);
    s32 turn;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 7;
        actor->speed_x = -0x10;
        state->timer = Actor03_hurt_back_tbl[0];
        actor->state.contact_attack = 0;
        state->flags &= 0xFFF7;
        if (actor->life <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor->step = 2;
        }
    case 2:
        state->timer--;
        actor->speed_y = (Actor03_hurt_back_time_tbl[actor->bounce_index] - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speed_x << 4, actor->speed_y << 4, 0);
        state->hit = Obj_map_collide(actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                actor->speed_x = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, &actor->x);
                actor->bounce_index += 2;
                if (actor->bounce_index < 0xA) {
                    actor->step = 1;
                    actor->speed_x = -0x10;
                    actor->anim_no++;
                    state->timer = Actor03_hurt_back_tbl[actor->bounce_index];
                    state->flags |= 8;
                } else if (actor->life <= 0) {
                    state->flags |= 1;
                } else {
                    actor->step = 3;
                    actor->anim_no = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--actor->state.action_timer < 0) {
            actor->state.work_flags |= 9;
        } else {
            turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x80);
            actor->state.turn_step = turn;
            actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        }
        break;
    }
}

extern u8 Actor03_hurt_forward_tbl[];
extern u8 Actor03_hurt_forward_slow_tbl[];

typedef struct { s16 x, y, z, pad; } Vec16_8010388C;

typedef struct {
    u8 pad0[0xB];
    u8 pause;
    u8 padC[4];
} Move_8010388C;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x32];
    u8 *steps;
    u8 pad40[4];
    s16 turn;
    u8 pad46[2];
    s32 hit;
} Work_8010388C;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[6];
    u8 stage, step;
    u8 padC[8];
    Vec16_8010388C pos;
    u8 pad1C[0x28];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010388C work;
} Actor_8010388C;

/* Action 8: thrown forward. Bounces like the backward knockdown, then turns
   toward the player unless its life is gone. With variant bit 0x40 (set at the
   start, or by a rush off a floor step) it goes slower, from its own table,
   with its contact attack on. */
void Actor03_act_hurt_forward(Actor_8010388C *actor) {
    Work_8010388C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0xC;
        work->pause = 0;
        work->flags &= ~8;
        if (actor->kind & 0x40) {
            actor->speed = 8;
            work->steps = (u8 *)&Actor03_hurt_forward_slow_tbl;
            work->timer = work->steps[0];
            work->count = 7;
            work->pause = ((Move_8010388C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
        } else {
            actor->speed = 0x10;
            work->steps = (u8 *)&Actor03_hurt_forward_tbl;
            work->timer = work->steps[0];
        }
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
    case 1:
        if (work->timer < 0) {
            actor->stage = 2;
        }
    case 2:
        work->timer--;
        actor->climb = (work->steps[actor->step + 1] - work->timer) << 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed << 4, actor->climb << 4, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit == 0) {
            break;
        }
        if (work->hit & 0xF00) {
            actor->speed = 0;
        }
        if (work->hit & 0x1000) {
            ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
            actor->step += 2;
            if (actor->step < 10) {
                actor->stage = 1;
                actor->action++;
                if (actor->kind & 0x40) {
                    actor->speed = 8;
                } else {
                    actor->speed = 0x10;
                }
                work->timer = work->steps[actor->step];
                work->flags |= 8;
            } else if (actor->life <= 0) {
                work->flags |= 1;
            } else {
                actor->stage = 3;
                actor->action = 0x11;
                work->timer = 0x12;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            work->flags |= 9;
        } else {
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, actor->angle, 0x80);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
        }
        break;
    }
}

extern s16 Player_heading;
s32 Vec_heading(void *, void *);

typedef struct { s16 x, y, z, pad; } Vec16_80103B58;
typedef struct { s32 x, y, z, pad; } Vec32_80103B58;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x2A];
    s16 rest, wait;
    u8 pad38[0xC];
    s16 turn, aim;
    s32 hit;
} Work_80103B58;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80103B58 pos;
    Vec32_80103B58 fixed;
    Vec16_80103B58 prevPos;
    Vec32_80103B58 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x28];
    u32 range;
    u8 pad84[0x22];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103B58 work;
} Actor_80103B58;

#define ABS_80103B58(x) ((x) < 0 ? -(x) : (x))

/* Action 9: chase. Walks toward the player. Starts the rush when far from a
   player it sees, the close attack when very near, and the shot when in range
   with each facing the other; a wall or a floor step leads to a turn and then
   the shot. Done when it has lost sight of the player. */
void Actor03_act_chase(Actor_80103B58 *actor) {
    Work_80103B58 *work = &actor->work;
    Vec16_80103B58 *pos;

    work->aim = ((s32 (*)(void *, void *))Vec_heading)((void *)&Player_pos, &actor->pos) - *(u16 *)&Player_heading;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 1;
        work->timer = 0x5A;
        work->pause = 0;
    case 1:
        pos = &actor->pos;
        if (actor->range > 0x480000 && (work->flags & 0x10)) {
            actor->routine = 3;
            *(s16 *)&actor->stage = 0;
            break;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, (void *)&Player_pos, actor->angle, 0x20);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x34, 0, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB0, pos);
        }
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_80103B58(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->hit & 0xF00) {
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->wait == 0 && actor->range < 0x12000) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            work->flags &= ~1;
            break;
        }
        if (work->rest == 0 && actor->range < 0x120000 && ABS_80103B58(work->turn) < 0x10
            && ((work->aim + 0x400) & 0xFFF) < 0x800) {
            actor->routine = 4;
            *(s16 *)&actor->stage = 0;
            break;
        }
        if (!(work->flags & 0x10)) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80103B58

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s32 Vec_turn_step(void *, void *, s32, s32);
/* Action 10: close attack. Walks at the player for 45 frames, turning a little
   each frame, with the contact attack on. A floor step over 32 puts it back.
   At the end it sets the wait before it can do this again. */
void Actor03_act_attack_near(ACTOR03_WORK *actor) {
    GuardState *state = (GuardState *) (&actor->state.work_flags);
    s16 height;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        actor->state.action_timer = 0x2D;
        actor->state.contact_attack = ((u8 *) (actor->state.param_row * 0x10 + Actor_param_tbl[actor->kind]))[0xA];
    case 1:
        if (actor->anim_mark == 1) {
            Sound_call2(0xB5, &actor->x);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x20);
        state->turn = turn;
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        actor->y = height;
        actor->y_fixed = height << 0x10;
        if (ABS(actor->y - actor->prev_y) > 0x20) {
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
        }
        break;
    }
}

extern u8 Actor03_patrol_weight_tbl[];

/* Picks what to do without a target, from the frame's random number and four
   weights: walk straight, walk curving one way or the other, or wait. */
s32 Actor03_patrol_pick(ACTOR03_WORK *actor) {
    s16 sum = 0;
    s16 i;
    s32 roll = actor->state.random & 0xF;

    for (i = 0; i < 4; i++) {
        sum += Actor03_patrol_weight_tbl[i];
        if (roll < sum) {
            break;
        }
    }
    actor->act = 2;
    *(s16 *)&actor->step = 0;
    switch (i) {
    case 0:
        actor->turn_speed = 0;
        break;
    case 1:
        actor->turn_speed = 0x10;
        break;
    case 2:
        actor->turn_speed = -0x10;
        break;
    default:
        actor->act = 0;
        break;
    }
    return 1;
}

void Vec_move_by_heading(void *, void *, s16, s32, s32, s32);
s8 *Shot_alloc();

/* Fires one shot from above the actor, along its facing: shot kind 6 with a
   sound, or kind 9 variant 3 with the second parameter row. The shot is kept
   at actor + 0x374 and moved ahead before its first frame. */
void Actor03_shot_spawn(ACTOR03_WORK *actor) {
    SHOT_WORK *shot;
    SHOT06_LAUNCH_WORK *placed;
    SHOT06_LAUNCH_WORK *moved;
    ACTOR03_STATE *work;

    shot = Shot_alloc();
    work = &actor->state.work_flags;
    actor->state.spawned_shot = shot;
    if (shot != NULL) {
        shot->flags = 1;
        if (actor->state.param_row == 0) {
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->kind = 6;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->variant = 0;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->y_fixed = (s32) (actor->y_fixed + 0xFFC40000);
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->launch_speed = 0x20;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->launch_lift = 0x10;
            Sound_call2(0xB2, &actor->x);
        } else {
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->kind = 9;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->variant = 3;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->y_fixed = (s32) (actor->y_fixed + 0xFFB00000);
        }
        ((SHOT06_LAUNCH_WORK *)work->spawned_shot)->x_fixed = (s32) actor->x_fixed;
        ((SHOT06_LAUNCH_WORK *)work->spawned_shot)->z_fixed = (s32) actor->z_fixed;
        ((SHOT06_LAUNCH_WORK *)work->spawned_shot)->launch_heading = (u16) (u16)actor->heading;
        placed = (void *)work->spawned_shot;
        Vec_fixed_to_short(&placed->x_fixed, &placed->x);
        moved = (void *)work->spawned_shot;
        Vec_move_by_heading(&moved->x, &moved->x_fixed, (s16) moved->launch_heading, 0x6E0, 0, 0);
    }
}

extern u8 Actor03_zero_vec[];

typedef struct { s16 x, y, z, flag; } Vec16_801041B0;

typedef struct {
    u8 pad0[9];
    u8 limit;
    u8 padA[6];
} Move_801041B0;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[8];
    s32 hit;
    u8 pad18[4];
    Vec16_801041B0 from;
    u8 pad24[0x20];
    s16 turn;
} Work_801041B0;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_801041B0 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x42];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x328 - 0x160];
    Work_801041B0 work;
} Actor_801041B0;

#define LIMIT_801041B0 (((Move_801041B0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].limit)

/* Takes this frame's hit: low 24 bits are damage, and a hit without the bits
   0x38000000 only makes a sound. At life 0 the death fuse starts. While flag 8
   is set, a heavy hit or enough added damage throws the actor back or forward
   by the side it came from, and less makes it flinch (first parameter row
   only). */
s32 Actor03_damage_take(Actor_801041B0 *actor) {
    Work_801041B0 *work = &actor->work;
    Vec16_801041B0 *pos;
    s32 damage;

    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        if (work->hit & 0x38000000) {
            actor->lifeBefore = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 0x48;
                damage = LIMIT_801041B0;
            }
            if (work->flags & 8) {
                work->total += damage;
                if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                    if (work->move == 0) {
                        if (actor->routine != 6) {
                            *(s16 *)&actor->stage = 0;
                        }
                        actor->routine = 6;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else if (actor->routine == 5) {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else {
                    pos = &actor->pos;
                    ((void (*)(s32, void *))Sound_call2)(0xA2, pos);
                    if (work->from.flag & 1) {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)(pos, &work->from);
                        if (((actor->angle - work->turn + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 7;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 8;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    } else {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)((void *)&Actor03_zero_vec, &work->from);
                        if (((work->turn - actor->angle + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 8;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 7;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    }
                    *(s16 *)&actor->stage = 0;
                    work->total = 0;
                }
            } else if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            } else if (actor->routine != 5) {
                ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
            actor->kind &= ~0x40;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0xA3, &actor->pos);
        }
    }
    return 1;
}
#undef LIMIT_801041B0

void Actor0A_r2_init();
void Actor0A_r2_play();

/* Entry: mode 0 sets the actor up, any other mode plays it. */
void Actor0A_r2_main(OBJ_WORK *actor) {
    if (actor->mode != 0) {
        Actor0A_r2_play();
        return;
    }
    Actor0A_r2_init();
}

/* Mode 0: model, scale, colour, animation 0, facing 0xC00; goes to mode 1. */
void Actor0A_r2_init(OBJ_WORK *actor) {
    Obj_model_set(actor, 0);
    actor->scale_z = 0x200;
    actor->scale_y = 0x200;
    actor->scale_x = 0x200;
    actor->color = 0x4210;
    actor->anim_no = 0;
    actor->heading = 0xC00;
    Obj_anim_set(actor, actor->anim_no, 0);
    actor->mode++;
}

/* Does nothing. */
void Actor0A_r2_act_wait(void) {
}

/* Step 0: sets a 500 frame timer and goes on. */
void Actor0A_r2_act_fly_start(OBJ_WORK *actor) {
    *(s16 *)&actor->xC = 0x1F4;
    actor->step++;
}

extern u8 *Actor0A_r2_effect0;
extern u8 *Actor0A_r2_effect1;
void *Effect06_spawn(s32 owner, s16 x, s16 y, s16 z, u8 kind);

/* Step 1: climbs. When the timer runs out, starts a pair of kind 6 effects
   mirrored on both sides of the actor and goes to step 2 for 128 frames. */
void Actor0A_r2_act_fly_climb(OBJ_WORK *actor) {
    if (--*(s16 *)&actor->xC == 0) {
        *(s16 *)&actor->xC = 0x80;
        Actor0A_r2_effect0 = Effect06_spawn((s32)actor, 0x14A, 0xA, 0x244, 0);
        Actor0A_r2_effect1 = Effect06_spawn((s32)actor, -0x14A, 0xA, 0x244, 0);
        actor->step++;
    }
    actor->y_fixed += 0xFFFCF8B0;
}

/* Step 2: climbs more slowly while turning. With 28 frames left the effect pair
   is replaced by variant 1, with 4 left a variant 2 pair is added, and at 0 the
   stored pair is told to end and step 3 starts. */
void Actor0A_r2_act_fly_turn(OBJ_WORK *actor) {
    if ((s16)--*(u16 *)&actor->xC == 0x1C) {
        Actor0A_r2_effect0[8] = 2;
        Actor0A_r2_effect1[8] = 2;
        Actor0A_r2_effect0 = Effect06_spawn((s32)actor, 0x14A, 0xA, 0x244, 1);
        Actor0A_r2_effect1 = Effect06_spawn((s32)actor, -0x14A, 0xA, 0x244, 1);
    }
    if (*(s16 *)&actor->xC == 4) {
        Effect06_spawn((s32)actor, 0x14A, 0xA, 0x208, 2);
        Effect06_spawn((s32)actor, -0x14A, 0xA, 0x208, 2);
    }
    if (*(s16 *)&actor->xC == 0) {
        Actor0A_r2_effect0[8] = 2;
        Actor0A_r2_effect1[8] = 2;
        actor->step++;
    }
    actor->y_fixed += 0xFFFEF8B0;
    actor->heading += 3;
}

/* Step 3: flies forward in a slow turn, still climbing. Nothing here ends it. */
void Actor0A_r2_act_fly_off(OBJ_WORK *actor) {
    actor->heading += 0xC;
    Obj_move_by_heading(actor, 0x900, -0xFA, 0);
}

/* Holds still: only writes the rounded position from the 16.16 one. */
void Actor0A_r2_act_fly_stop(s32 object) {
    Vec_fixed_to_short(object + 0x1C, object + 0x14);
}

extern u8 *Scene_actors;
extern void (*Actor0A_r2_act_fly_step_tbl[])(void *);
void Obj_carry(u8 *, void *);

/* Action 1: keeps last frame's position and angles, runs the flight step, then
   carries the actor in scene slot 0 along with this one. */
void Actor0A_r2_act_fly(OBJ_WORK *actor) {
    actor->prev_x_fixed = actor->x_fixed;
    actor->prev_y_fixed = actor->y_fixed;
    actor->prev_z_fixed = actor->z_fixed;
    *(s32 *)&actor->prev_pitch = *(s32 *)&actor->pitch;
    *(s32 *)&actor->prev_roll = *(s32 *)&actor->roll;
    Actor0A_r2_act_fly_step_tbl[actor->step](actor);
    Obj_carry(Scene_actors, actor);
}

void Vec_fixed_to_short(void *, void *);
extern s32 (*Actor0A_r2_act_tbl[])();

/* Mode 1: runs the action, rounds the position and steps the animation. */
void Actor0A_r2_play(OBJ_WORK *actor) {
    Actor0A_r2_act_tbl[((UpdateActor *)actor)->step](actor);
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
}

extern s32 (*Actor19_mode_tbl[])();

/* Actor kind 0x19, once a frame: keeps the last pose, draws a random word, runs the mode routine, restarts
   or steps the animation, queues the shadow, and while bit 0 of byte 0 and flag 4 of the work flags are set adds its hit
   sphere with the attack power held in the work area. */
void Actor19_main(ACTOR19_WORK *actor) {
    ACTOR19_STATE *work;

    actor->last_anim = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor19_mode_tbl[actor->mode](actor);
    work = &actor->state.work_flags;
    if (actor->last_anim != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (work->work_flags & 4)) {
        *(ActorVector *)&work->hit_sphere_x = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&work->hit_sphere_x, 0x30, 0, 0x8000, actor->id, &work->hit_word, work->attack_power | 0x04880000, 0x800000, 0);
    }
    work->hit_word = 0;
}

extern u8 Actor19_body_box[];
s32 Sce_flag_test(s32);
void Sight_probe_init(u8 *, s32, s32);

/* Sets up the actor: model, scale, colour, sight probe, body box and life from Actor_param_tbl. Keeps the
   flag number from 0x1A at 0x37C. Variant 0 starts in the wait action; variant 1 whose story flag is still off
   waits hidden, with no damage taken and no hit sphere; otherwise it starts walking. */
void Actor19_init(ACTOR19_WORK *work) {
    s32 floor_y;
    s32 life;
    u8 **table;

    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->turn_a = 0;
    work->flags |= 2;
    Obj_model_set(work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    *(u16 *)&work->state.work_flags = 0xE;
    *(s32 *)&work->state.action_timer = 0;
    *(s32 *)&work->state.attack_power = 0;
    table = (u8 **)(work->kind * 4 + (s32)Actor_param_tbl);
    work->state.hit_word = 0;
    work->state.unk_360 = 0;
    Sight_probe_init(&work->state.sight_probe[0], (*table)[0xF], -0x60);
    work->state.story_flag = work->placed_story_flag;
    work->state.unk_37E = 4;
    work->placed_story_flag = 0;
    life = Actor_param_tbl[work->kind][8];
    work->body_box = Actor19_body_box;
    work->examine_box = 0;
    work->life_before = work->life_max = work->life = life;
    switch (work->variant) {
    case 0:
        floor_y = Obj_ground_height_get(work);
        work->y = floor_y;
        work->y_fixed = floor_y << 16;
        work->mode = 1;
        work->act = 0;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        if (!Sce_flag_test(work->state.story_flag)) {
            work->mode = 1;
            work->act = 4;
            work->step = 0xFF;
            work->xB = 0;
            work->flags &= 0xFD;
            Obj_anim_set(work, 0, 0);
            work->state.work_flags = (work->state.work_flags | 0x40) & 0xFFF9;
            break;
        }
    default:
        floor_y = Obj_ground_height_get(work);
        work->y = floor_y;
        work->y_fixed = floor_y << 16;
        work->mode = 1;
        work->act = 1;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        work->turn_rate = 0;
        break;
    }
    work->color = 0x4210;
}

void Obj_drops_spawn(void *, void *);
s32 Actor19_action_pick(ACTOR19_WORK *work);
s32 Actor19_damage_take(ACTOR19_WORK *actor);

typedef struct { s16 x, y, z, pad; } Vec_80104BE4;
typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec_80104BE4 pos;
} Effect_80104BE4;
typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x18];
    u8 sight[0x12];
    s16 fuse;
} Work_80104BE4;
typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[8];
    Vec_80104BE4 pos;
    u8 pad1C[0x164];
    u8 centre[0x1C8];
    Work_80104BE4 work;
} Actor_80104BE4;

/* One frame: flies the sight probe while asked to, takes pending damage, runs the action, and when that
   reports done picks the next (thrown or leaping -> look around; looking -> chase if the player was seen).
   When dying, counts a short fuse down, then leaves a blast, throws out its pickups and is freed. */
void Actor19_play(void *arg) {
    extern void (*Actor19_act_tbl[])();
    Actor_80104BE4 *actor = arg;
    Work_80104BE4 *work = &actor->work;
    Effect_80104BE4 *blast;

    if (work->flags & 0x20) {
        if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
            work->flags |= 0x10;
        } else {
            work->flags &= 0xFFEF;
        }
    }
    if (work->flags & 2) {
        ((void (*)(void *))Actor19_damage_take)(actor);
    }
    Actor19_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 4:
            actor->routine = 3;
            break;
        case 5:
            actor->routine = 3;
            break;
        case 3:
            if (work->flags & 0x10) {
                actor->routine = 2;
            } else {
                ((void (*)(void *))Actor19_action_pick)(actor);
            }
            break;
        default:
            ((void (*)(void *))Actor19_action_pick)(actor);
            break;
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if ((work->flags & 0x80) && --work->fuse < 0) {
        blast = ((void *(*)(void))Effect_alloc)();
        if (blast != 0) {
            blast->kind = 5;
            blast->size = 0x80;
            blast->look = 0x41;
            blast->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *))Obj_drops_spawn)(actor, actor->centre);
        ((void (*)(s32, void *))Sound_call2)(0xA1, actor->centre);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor19_free alone has 144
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
void Actor19_free(void) {
    Actor_free();
}

#include "stage_w3_timer.h"

/* Action 0: waits 60 frames, then reports done. */
void Actor19_act_wait(ACTOR19_WORK *actor) {
    W3Timer *work = (W3Timer *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        work->time = 0x3C;
        work->step = 0;
        work->flags &= 0xFFDF;
    case 1:
        if (--work->time < 0) {
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_step_back.h"
#define W4S ((StepBackActor *)work)
/* Action 1: walks, turning by the rate at 0x66 each frame, the speed starting over every 25 frames. Turns
   round at a wall or a rise of more than 0x20; a drop of more than 0x20 sends it into the tumble action.
   Reports done after 50 frames. */
void Actor19_act_walk(ACTOR19_WORK *work) {
    ACTOR19_STATE *work_area = &work->state;
    s32 map_hit;
    s32 drop;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 1;
        work->speed_x = 0x30;
        work->accel_x = 4;
        work->state.action_timer = 0x32;
        work->state.speed_timer = 0x19;
        work->state.attack_power = 0;
        work->state.work_flags &= 0xFFDF;
    case 1:
        if (--work_area->speed_timer < 0) {
            work_area->speed_timer = 0x19;
            work->speed_x = 0x30;
        }
        work->heading = ((u16)work->heading + (u16)work->turn_rate) & 0xFFF;
        Obj_move_by_heading(work, work->speed_x, 0, 0);
        work->speed_x += (u16)work->accel_x;
        map_hit = Obj_map_collide(work);
        W4S->pos.y = Obj_ground_height_get(work);
        W4S->fpos.y = W4S->pos.y << 16;
        if (map_hit & 0xF00) {
            work->heading = ((u16)work->heading + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        drop = W4S->pos.y - W4S->prevPos.y;
        if (drop > 0x20) {
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
            work->act = 4;
            *(s16 *)&work->step = 0;
            return;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && W4S->prevPos.y - W4S->pos.y > 0x20)) {
            work->heading = ((u16)work->heading + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        if (--work_area->action_timer < 0) {
            work_area->work_flags |= 1;
        }
        break;
    }
}

#include "stage_w5_vec.h"

/* Action 2: chases the player, moving each frame by the distance in the animation frame's event byte. Turns
   round at walls and rises; a drop goes to the tumble action. Close to the player, with each roughly facing
   the other, it starts the leap. Reports done once the player is no longer seen. */
void Actor19_act_chase(ACTOR19_WORK *actor) {
    ACTOR19_STATE *work = &actor->state.work_flags;
    PLAYER_WORK *player = Player_work;
    s32 map_hit;
    s32 floor_y;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 2;
        actor->speed_x = 0x100;
        actor->accel_x = 0x10;
        actor->state.action_timer = 0xC;
        actor->state.attack_power = 0;
    case 1:
        if (--work->action_timer < 0) {
            actor->speed_x = 0x100;
            work->action_timer = 0xC;
        }
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &player->x, actor->heading, 0x30)) & 0xFFF;
        Obj_move_by_heading(actor, actor->anim_event, 0, 0);
        actor->speed_x += (u16)actor->accel_x;
        map_hit = Obj_map_collide(actor);
        floor_y = Obj_ground_height_get(actor);
        actor->y = floor_y;
        actor->y_fixed = floor_y << 16;
        if (map_hit & 0xF00) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
            *(W5Vec16 *)&actor->x = *(W5Vec16 *)&actor->prev_x;
            *(W5Vec32 *)&actor->x_fixed = *(W5Vec32 *)&actor->prev_x_fixed;
        }
        if (actor->y - actor->prev_y > 0x20) {
            *(W5Vec16 *)&actor->x = *(W5Vec16 *)&actor->prev_x;
            *(W5Vec32 *)&actor->x_fixed = *(W5Vec32 *)&actor->prev_x_fixed;
            actor->act = 4;
            *(u16 *)&actor->step = 0;
            actor->anim_no = actor->last_anim;
            break;
        }
        if ((actor->y - actor->prev_y >= 0 && actor->y - actor->prev_y > 0x20) || (actor->y - actor->prev_y < 0 && actor->prev_y - actor->y > 0x20)) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
            *(W5Vec16 *)&actor->x = *(W5Vec16 *)&actor->prev_x;
            *(W5Vec32 *)&actor->x_fixed = *(W5Vec32 *)&actor->prev_x_fixed;
        }
        if (actor->player_dist <= 0x1E847) {
            if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x40, &player->x_fixed, player->heading, 0x400) != 0) {
                actor->act = 5;
                *(u16 *)&actor->step = 0;
                actor->anim_no = actor->last_anim;
                break;
            }
        }
        if (!(work->work_flags & 0x10)) {
            work->work_flags = (work->work_flags | 1) & 0xFFDF;
        }
        break;
    }
}

RODATA_FILE(03);
extern void Sight_probe_reset(u8 *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801053B8;
typedef struct { s32 x, y, z, pad; } Vec32_801053B8;

typedef struct {
    u16 flags, random;
    s16 timer, count, step;
    u8 padA[0x1A];
    u8 effect[8];
} Work_801053B8;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[9];
    Vec16_801053B8 pos;
    Vec32_801053B8 fixed;
    Vec16_801053B8 prevPos;
    Vec32_801053B8 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_801053B8 work;
} Actor_801053B8;

#define ABS_801053B8(x) ((x) < 0 ? -(x) : (x))

/* Action 3: hops back, then looks one way and the other for a random number of turns (fewer when it already
   faces the player), with the sight probe on. Seeing the player cuts the looking short. Ends with a step
   forward and reports done. */
void Actor19_act_search(void *arg) {
    Actor_801053B8 *actor = arg;
    Work_801053B8 *work = &actor->work;
    Actor_801053B8 *player = (Actor_801053B8 *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 7;
        work->timer = 0xC;
        work->step = 0;
        ((void (*)(void *))Sight_probe_reset)(work->effect);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action = (work->random & 1) + 0xC;
            work->timer = 6;
            work->flags |= 0x20;
        } else {
            if (work->timer >= 3) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x50, 0, 0);
                ((s32 (*)(void *))Obj_map_collide)(actor);
                actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
                actor->fixed.y = actor->pos.y << 16;
                if (ABS_801053B8(actor->pos.y - actor->prevPos.y) > 0x20) {
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->action += 2;
            work->timer = (work->random & 7) + 8;
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fixed, actor->angle, 0x400, &player->fixed, player->angle, 0x800)) {
                work->count = (work->random & 3) + 1;
            } else {
                work->count = (work->random & 7) + 3;
            }
        } else {
            break;
        }
    case 3:
        if (--work->timer < 0) {
            if (--work->count < 0) {
                actor->stage = 4;
                actor->action += 2;
                work->timer = 0xD;
            } else {
                actor->action ^= 1;
                work->timer = (work->random & 7) + 7;
                break;
            }
        } else {
            if (work->flags & 0x10) {
                work->count = 0;
            }
            break;
        }
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x33, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_801053B8(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_801053B8

void Obj_move_by_heading(void *, s32, s32, s32);

#include "stage_hop_debris.h"

/* Action 4, tumble: thrown up and along, bounces once with a second hop, and reports done on the second
   landing. Step 0xFF first waits for the story flag kept at 0x37C (the hidden start), with a random throw. */
void Actor19_act_tumble(ACTOR19_WORK *actor) {
    HopDebris *tumble = (HopDebris *)(&actor->state.work_flags);
    s32 map_hit;

    switch (actor->step) {
    case 0xFF:
        if (Sce_flag_test(actor->state.story_flag) == 0) {
            break;
        }
        actor->flags |= 2;
        actor->state.work_flags |= 6;
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        if (tumble->flags & 0x40) {
            actor->speed_x = (tumble->random & 3) << 7;
            actor->speed_y = (-(tumble->random & 0x30) + 1) << 4;
            actor->accel_y = (((tumble->random >> 3) & 6) + 1) << 4;
            tumble->flags &= 0xFFBF;
        } else {
            actor->speed_x = 0x200;
            actor->speed_y = -0x100;
            actor->accel_y = 0x40;
            actor->heading &= 0xFFF;
        }
        tumble->timer = 0x10;
        tumble->bounces = 0;
        tumble->unk08 = 0;
        tumble->flags &= 0xFFD7;
    case 2:
        if ((s16)--tumble->timer < 0) {
            actor->step = 1;
            actor->speed_x = 0x88;
            actor->speed_y = -0xF0;
            actor->accel_y = 0x30;
        }
    case 1:
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, 0);
        actor->speed_y += (u16)actor->accel_y;
        map_hit = Obj_map_collide(actor);
        if (map_hit & 0xF00) {
            actor->speed_x = 0;
        }
        if (map_hit & 0x1000) {
            if ((s16)++tumble->bounces == 1) {
                actor->step = 2;
                actor->anim_no = 5;
                actor->speed_x = 0xF0;
                actor->speed_y = 0;
                actor->accel_y = 0;
                tumble->timer = 2;
            } else {
                tumble->flags |= 9;
            }
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80105974;
typedef struct { s32 x, y, z, pad; } Fine_80105974;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
} Move_80105974;

typedef struct {
    u16 flags, seed;
    s16 timer, pad6, pause;
    u8 padA[0xA];
    s32 hit;
} Work_80105974;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[6];
    u8 stage, step, count;
    u8 padC[8];
    Vec16_80105974 pos;
    Fine_80105974 fine;
    Vec16_80105974 oldPos;
    Fine_80105974 oldFine;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_80105974 work;
} Actor_80105974;

/* Action 5, leap: draws back, jumps, falls along a square-of-time curve until it lands, then slides and
   reports done. Its attack power is the byte at 0xA of its Actor_param_tbl row, dropped on landing or on
   touching the player; touching the player in the air turns it round into the tumble action. */
void Actor19_act_leap(void *arg) {
    Actor_80105974 *actor = arg;
    Work_80105974 *work = &actor->work;
    s32 map_hit;
    s32 floor_y;

    if (work->hit & 0x2000000) {
        work->pause = 0;
    }
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 7;
        work->timer = 9;
        work->pause = (*(Move_80105974 ***)&Actor_param_tbl)[actor->moveSet]->pause;
        work->flags &= ~0x20;
    case 1:
        if (--work->timer < 0) {
            actor->step = 2;
            actor->action = 8;
            work->timer = 0xB;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x50, 0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            floor_y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->pos.y = floor_y;
            actor->fine.y = floor_y << 16;
            if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
                actor->pos = actor->oldPos;
                actor->fine = actor->oldFine;
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->step = 3;
            actor->action = 9;
            work->timer = -3;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x640, -0x5A0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            ((void (*)(s32, void *))Sound_call2)(0xBA, &actor->pos);
        }
        break;
    case 3:
        work->timer++;
        if (work->timer < 0) {
            actor->pos.y -= work->timer * work->timer * 4;
        } else {
            actor->pos.y += work->timer * work->timer * 4;
        }
        actor->fine.y = actor->pos.y << 16;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x370, 0, 0);
        map_hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (map_hit & 0xF00) {
            actor->speed = 0;
        }
        if (map_hit & 0x1000) {
            actor->step = 4;
            actor->action = 0xA;
            work->timer = 0xA;
            work->pause = 0;
        }
        if (work->hit & 0x2000000) {
            actor->stage = 4;
            *(s16 *)&actor->step = 0;
            actor->angle = (actor->angle + 0x800) & 0xFFF;
            work->pause = 0;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xA0, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        floor_y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->pos.y = floor_y;
        actor->fine.y = floor_y << 16;
        if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
            actor->pos = actor->oldPos;
            actor->fine = actor->oldFine;
        }
        if (--work->timer <= 0) {
            work->flags |= 1;
        }
        break;
    }
}

extern u8 Actor19_action_weight_tbl[];

/* Picks the next action from a weighted roll of 16: look around, or walk turning one way or the other.
   The case for a straight walk has no break, in the original's machine code too, so its turn rate of 0 is
   overwritten by the next case's 0x10 and a straight walk is never picked (a fault of the original game). */
s32 Actor19_action_pick(ACTOR19_WORK *work) {
    s16 total = 0;
    s16 i;
    s32 roll = work->state.random & 0xF;

    for (i = 0; i < 4; i++) {
        total += Actor19_action_weight_tbl[i];
        if (roll < total) {
            break;
        }
    }
    work->act = 1;
    switch (i) {
    case 0:
        work->act = 3;
        break;
    case 1:
        work->turn_rate = 0;
    case 2:
        work->turn_rate = 0x10;
        break;
    case 3:
        work->turn_rate = -0x10;
        break;
    }
    return 1;
}

#include "stage_effect_pos.h"
extern EffectPos Actor19_damage_zero_point;
void Sound_call2(s32, void *);
s32 Vec_heading(void *, void *);

/* Takes a pending hit: life goes down and the damage is piled up; a heavy hit or a full pile starts the tumble
   action. It is first turned in line with the hit: to the hit point when that is ahead, straight away from it
   when behind, or along the hit's direction when no point is given. The tumble goes the way it then faces. At
   zero life it stops taking damage and lights the dying fuse. The hit sound differs by case. Always returns 1. */
s32 Actor19_damage_take(ACTOR19_WORK *actor) {
    EffectPos origin = Actor19_damage_zero_point;
    ACTOR19_STATE *work = &actor->state;
    u32 hit = actor->state.hit_word;
    s32 damage;
    s16 angle;
    s16 new_heading;

    damage = hit & 0xFFFFFF;
    if (damage) {
        if (hit & 0x38000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                actor->state.work_flags = (actor->state.work_flags & 0xFFFD) | 0x88;
                damage = Actor_param_tbl[actor->kind][9];
            }
            if (actor->state.work_flags & 8) {
                actor->state.damage_pile += damage;
                if ((actor->state.hit_word & 0x20000000) || actor->state.damage_pile >= Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, &actor->x);
                    if (work->hit_point_is_pos & 1) {
                        angle = Vec_heading(&actor->x, &work->hit_point[0]);
                        new_heading = angle;
                        if (((actor->heading - angle + 0x400) & 0xFFF) < 0x800) {
                            /* The nested loops only weigh this use, which puts new_heading in a0. */
                            do { do { actor->heading = new_heading; } while (0); } while (0);
                        } else {
                            actor->heading = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        actor->heading = Vec_heading(&origin, &work->hit_point[0]);
                    }
                    actor->act = 4;
                    *(u16 *)&actor->step = 0;
                    work->damage_pile = 0;
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            } else {
                if ((actor->state.hit_word & 0x20000000) || actor->state.damage_pile >= Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, &actor->x);
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            }
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

void Actor1D_r2_init();
void Actor1D_r2_play();

/* Entry: mode 0 sets the actor up, any other mode plays it. */
void Actor1D_r2_main(OBJ_WORK *actor) {
    if (actor->mode != 0) {
        Actor1D_r2_play();
        return;
    }
    Actor1D_r2_init();
}

typedef struct { s16 x; s16 y; s16 z; u16 heading; u16 f8; u16 fA; u16 fC; u16 period; } Spawn8010606C;
extern Spawn8010606C Actor1D_r2_path_tbl[];

/* First frame: reads this variant's row of the path table (start point, heading, speed, turn rate, bob
   height and period), sets model, scale and colour, and moves on to mode 1. */
void Actor1D_r2_init(ACTOR1D_R2_WORK *actor) {
    s32 period;
    s16 period_s16;

    actor->flags |= 2;
    Obj_model_set(actor, 0);
    actor->x_fixed = Actor1D_r2_path_tbl[actor->variant].x << 16;
    actor->y_fixed = Actor1D_r2_path_tbl[actor->variant].y << 16;
    actor->z_fixed = Actor1D_r2_path_tbl[actor->variant].z << 16;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    actor->speed_x = Actor1D_r2_path_tbl[actor->variant].f8;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->heading = Actor1D_r2_path_tbl[actor->variant].heading;
    actor->anim_no = 0;
    Obj_anim_set(actor, 0, 0);
    actor->scale_x = actor->scale_y = actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->bob_phase = 0;
    period = Actor1D_r2_path_tbl[actor->variant].period;
    period_s16 = period;
    actor->bob_angle_step = 0x1000 / period_s16;
    actor->bob_period = period;
    actor->bob_height = Actor1D_r2_path_tbl[actor->variant].fC;
    actor->circle_turn = Actor1D_r2_path_tbl[actor->variant].fA;
    actor->base_y = Actor1D_r2_path_tbl[actor->variant].y;
    actor->mode++;
}

/* Mode 1: moves forward while turning at a steady rate, so it circles, and bobs up and down on a sine
   about its starting height with the period set at the start. */
void Actor1D_r2_play(ACTOR1D_R2_WORK *actor) {
    s32 rsin(s32);
    s32 wave;
    s16 phase;
    s16 phase_wrapped;
    s32 unused[2];

    Obj_move_by_heading(actor, actor->speed_x, 0, 0);
    actor->heading = ((u16)actor->heading + actor->circle_turn) & 0xFFF;
    wave = rsin(actor->bob_angle_step * actor->bob_phase);
    phase = (u16)actor->bob_phase + 1;
    phase_wrapped = phase % actor->bob_period;
    actor->bob_phase = phase;
    actor->y = actor->base_y + ((actor->bob_height * wave) >> 12);
    actor->bob_phase = phase_wrapped;
    Obj_anim_step((UpdateActor *)actor);
}

extern void (*Actor1F_mode_tbl[])(UpdateActor *);

/* Actor kind 0x1F, once a frame: keeps the last pose, runs the mode routine, animates, scales the model by
   the work area's vector while flag 0x20 is set, queues the shadow and, with flag 8, adds its hit sphere. */
void Actor1F_main(ACTOR1F_WORK *actor) {
    ACTOR1F_STATE *work;

    actor->prev_anim_no = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random_value = rand();
    Actor1F_mode_tbl[actor->mode](actor);
    work = &actor->state.own_flags;
    if (actor->prev_anim_no != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (work->own_flags & 0x20) {
        ScaleMatrix(&actor->scaled_matrix[0], &work->model_scale_x);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
    if (work->own_flags & 8) {
        *(ActorVector *)&work->hit_x = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&work->hit_x, 0x50, 0, 0x8000, actor->id, &work->hit_word, work->attack_power | 0x04880000, 0x800000, 0x80);
    }
    work->hit_word = 0;
}

extern u8 Actor1F_body_box[];

/* Sets up the actor with its model flattened (depth scale 0), a sight probe, body box and life. The work
   flags start without 2 (take damage) and 0x40 (look for the player). */
void Actor1F_init(ACTOR1F_WORK *actor) {
    s32 life;

    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->state.model_scale_x = 0x1000;
    actor->state.model_scale_y = 0x1000;
    actor->state.model_scale_z = 0;
    actor->state.own_flags = 0x2C;
    *(s32 *)&actor->state.action_timer = 0;
    *(s32 *)&actor->state.attack_power = 0;
    actor->state.hit_word = 0;
    actor->state.unk_360 = 0;
    Sight_probe_init(&actor->state.sight_probe[0], 0, -0x60);
    life = Actor_param_tbl[actor->kind][8];
    actor->body_box = Actor1F_body_box;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    actor->life = life;
    actor->life_max = life;
    actor->life_before = life;
    Obj_anim_set(actor, 0, 0);
    actor->color = 0x4210;
    actor->part1_hidden = -1;
}

s32 Actor1F_damage_take(ACTOR1F_WORK *work);
extern void (*Actor1F_act_tbl[])(u8 *);

/* One frame: sight probe and damage when their flags are set, then the action. When the wait is done the
   next action starts; when that is done the record is turned into actor kind 3, variant 0x40, starting over
   at mode 0. */
void Actor1F_play(ACTOR1F_WORK *actor) {
    ACTOR1F_STATE *work_area = &actor->state;

    if ((actor->state.own_flags & 0x40) && Sight_probe_check(&actor->state.sight_probe[0], (UpdateActor *)actor)) {
        actor->state.own_flags |= 0x10;
    } else {
        work_area->own_flags &= 0xFFEF;
    }
    if (work_area->own_flags & 2) {
        Actor1F_damage_take(actor);
    }
    Actor1F_act_tbl[actor->act](actor);
    if (work_area->second_timer != 0) {
        (work_area->second_timer)--;
    }
    if (work_area->own_flags & 1) {
        switch (actor->act) {
        case 0:
            actor->act = 1;
            *(s16 *)&actor->step = 0;
            break;
        case 1:
            actor->kind = 3;
            actor->variant = 0x40;
            *(s32 *)&actor->mode = 0;
            *(s16 *)&actor->step = 0;
            break;
        default:
            *(s16 *)&actor->step = 0;
            break;
        }
        work_area->own_flags &= 0xFFFE;
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor1F_free alone has 144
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
void Actor1F_free(void) {
    Actor_free();
}

/* Action 0: waits until the player is near, then reports done. */
void Actor1F_act_wait(ACTOR1F_WORK *actor) {
    ACTOR1F_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->state.attack_power = 0;
    case 1:
        if (actor->player_dist <= 0x4E200) {
            work->own_flags |= 1;
        }
        break;
    }
}

/* Action 1: creeps forward for 8 frames while the depth scale grows from flat, then one bigger move to full
   depth and reports done. By the flattened start it seems to be coming out of something. */
void Actor1F_act_emerge(ACTOR1F_WORK *actor) {
    ACTOR1F_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->part1_hidden = 0;
        actor->state.action_timer = 8;
        actor->state.attack_power = 0;
    case 1:
        if ((s16)--work->action_timer < 0) {
            Obj_move_by_heading(actor, 0x200, 0, 0);
            work->model_scale_z += 0x800;
            work->own_flags |= 1;
        } else {
            Obj_move_by_heading(actor, 0x40, 0, 0);
            work->model_scale_z += 0x100;
        }
        break;
    }
}

/* Takes a pending hit: a damaging one lowers life and flashes the model; at zero life it goes to action 1
   and stops taking damage. Always returns 1. */
s32 Actor1F_damage_take(ACTOR1F_WORK *work) {
    s32 damage = work->state.hit_word & 0xFFFFFF;

    if (damage != 0) {
        if (work->state.hit_word & 0x18000000) {
            Sound_call2(0xA3, &work->x);
            work->life_before = (u16)work->life;
            work->life -= damage;
            if (work->life <= 0) {
                work->act = 1;
                *(s16 *)&work->step = 0;
                work->state.own_flags = (work->state.own_flags & 0xFFFD) | 4;
            }
            work->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &work->x);
        }
    }
    return 1;
}

extern void (*Actor35_variant_tbl[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor35_variant_tbl[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 Actor35_examine_box[];
extern u8 Actor35_body_box[];

/* Common set-up of both variants: model, scale, colour, floor height, solid shape and body box, the centre
   of the hit sphere (behind and above the position), its attack word, sight probe and life from
   Actor_param_tbl. */
void Actor35_init(ACTOR35_WORK *actor) {
    Bytes8_80106974 offset;
    s32 life;

    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_a = 0x40;
    actor->flags |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    actor->body_box = Actor35_body_box;
    actor->examine_box = Actor35_examine_box;
    actor->speed_x = 0xA;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->airborne = 0;
    actor->state_flags = 0;
    *(Bytes8_80106974 *)&actor->sphere_x = *(Bytes8_80106974 *)&actor->x;
    actor->sphere_offset_x = -0x30;
    actor->sphere_offset_y = -0x48;
    actor->sphere_radius = 0x48;
    actor->sphere_offset_z = 0;
    actor->attack = 0x08880000;
    actor->unk_30A = 0;
    Sight_probe_init(&actor->sight_probe[0], 0, -0x60);
    Actor35_offset_by_heading(&offset, actor->heading, actor->sphere_offset_x, actor->sphere_offset_y, actor->sphere_offset_z);
    *(Bytes8_80106974 *)&actor->sphere_x = offset;
    actor->sphere_x += (u16)actor->x;
    actor->sphere_y += (u16)actor->y;
    actor->sphere_z += (u16)actor->z;
    life = Actor_param_tbl[actor->kind][8];
    actor->act = 0;
    actor->life = life;
    actor->life_max = life;
    actor->life_before = life;
}

RODATA_FILE(04);
RODATA_WORDS(Actor19_damage_zero_point, "0x00000000, 0x00000000");
extern s32 Moji_flag;
s32 Sce_flag_on(s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
s32 Actor35_full_check(ACTOR35_WORK *arg0);
s32 Actor35_front_check(ACTOR35_WORK *actor);
s32 Pl_control_take_try(u8 *);
void Pl_control_return(u8 *);
void Text_found_start(s32, s32, s32, s32);
void Talk_start(void *, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80106B10;

/* Variant 0: something the player examines that hands over one thing. Modes: set up (already emptied if its
   story flag is on), wait to be examined from the front, hold the player, open, show the message for money or
   an item and set the flag, close, release. Byte 0xD says what is given, 0xE which one, 0xC which flag. */
void Actor35_give_run(ACTOR35_WORK *actor) {
    TalkState_80106B10 *state = (TalkState_80106B10 *)(&actor->state_flags);
    PLAYER_WORK *player = Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor->mode) {
    case 0:
        Actor35_init(actor);
        actor->mode++;
    case 1:
        if (Actor35_full_check(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor->mode++;
    case 2:
        if (player->examine_obj == actor) {
            if (Actor35_front_check(actor) & 0xFF) {
                actor->mode++;
            } else {
                player->examine_obj = NULL;
            }
        }
        break;
    case 3:
        if (Pl_control_take_try(player) != 0) {
            player->mode = 3;
            player->act = 0;
            player->script_anim = 0x30;
            *(s32 *)&player->script_no = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor->flags |= 1;
            actor->enable |= 1;
            actor->mode++;
        }
        break;
    case 4:
        actor->mode++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, &actor->x);
        } else {
            actor->mode++;
        }
        actor->mode++;
        break;
    case 7:
        if (Actor35_full_check(actor) & 0xFF) {
            kind = (u8)actor->contents;
            if (kind == 0) {
                Talk_start(&actor->x, 2, 0, (s8)((u8 *)actor)[0xE]);
            } else if (kind == 1) {
                Talk_start(&actor->x, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | (u8)actor->amount) * 10;
                Text_found_start(2, 1, amount / 10, 0);
                Sce_flag_on((s8)((u8 *)actor)[0xC] + 0x400);
            } else {
                item = (u8)actor->amount;
                if (item == -1) {
                    Text_found_start(2, 2, 0, 0);
                } else {
                    if ((s8)((u8 *)actor)[0xC] == 0x40 || (s8)((u8 *)actor)[0xC] == 0x42) {
                        Talk_start(&actor->x, 2, 0, 0xC);
                    } else {
                        Text_found_start(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)((u8 *)actor)[0xC] + 0x400);
                    player->script_anim = 0x35;
                }
            }
        } else {
            Text_found_start(2, 2, 0, 0);
        }
        actor->mode++;
        break;
    case 8:
        if (!(Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, &actor->x);
            } else {
                actor->mode++;
            }
            actor->mode++;
        }
        break;
    case 6:
    case 9:
        if ((s8)((u8 *)actor)[0xA7] < 0) {
            actor->mode++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        Pl_control_return(player);
        player->examine_obj = NULL;
        player->flags |= 2;
        state->flags &= 0xFFFD;
        actor->mode = 1;
        break;
    }
    Obj_solid_add((void *)actor, 1, 0, 0);
    Hit_sphere_add(&actor->x, 0x28, 0, 0x8000, actor->id, &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

s32 Sight_probe_check(void *, UpdateActor *);
extern s32 (*Actor35_trap_mode_tbl[])();

/* Variant 1, the same object as a trap: flies the sight probe (from mode 1 on), runs the mode routine, then
   queues the solid object test while unopened, or adds its hit sphere once opened. */
void Actor35_trap_run(ACTOR35_WORK *arg0) {
    ACTOR35_FROM_308 *work;
    u16 flags;

    arg0->prev_anim_no = arg0->anim_no;
    work = &arg0->state_flags;
    arg0->color = 0x4210;
    if (arg0->mode != 0) {
        if (Sight_probe_check(&arg0->sight_probe[0], arg0) != 0) {
            flags = work->state_flags | 1;
        } else {
            flags = work->state_flags & 0xFFFE;
        }
        arg0->state_flags = flags;
    }
    Actor35_trap_mode_tbl[arg0->mode](arg0);
    if (arg0->mode == 0) {
        Obj_solid_add(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(&work->sphere_x, work->sphere_radius, 0, 0x8000, arg0->id, &work->hit_word, work->attack, 0, 0);
    }
    if (arg0->prev_anim_no == arg0->anim_no) {
        Obj_anim_step(arg0);
    }
    work->hit_word = 0;
}

s32 MojiTaskExec();
extern s32 Actor35_trap_msg_script;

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
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&Actor35_trap_msg_script, -1);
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

void Actor35_trap_damage_take();

/* Trap mode 1: counts the pause at 0xA down, then goes to the shooting mode. Takes damage. */
void Actor35_trap_pause(OBJ_WORK *arg0) {
    s32 step_word;
    u8 step;
    u8 pause;

    step = arg0->act;
    step_word = step & 0xFF;
    switch (step_word) {                              /* irregular */
    case 0:
        arg0->act = (u8) (step + 1);
        /* fallthrough */
    case 1:
        pause = arg0->step - 1;
        arg0->step = pause;
        if (!(pause & 0xFF)) {
            arg0->mode = 3;
            arg0->act = 0U;
        }
        break;
    }
    Actor35_trap_damage_take();
}

/* Trap mode 3: once the player is seen, fires three shots 4 frames apart (waiting for a free shot slot each
   time), then goes back to the pause for 30 frames. Takes damage. */
void Actor35_trap_shoot(ACTOR35_WORK *work) {
    u16 *flags = (u16 *)(&work->state_flags);

    switch (work->act) {
    case 0:
        if (*flags & 1) {
            work->act++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (Actor35_trap_shot_spawn(work) & 0xFF) {
            work->step = 4;
            work->act++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work->step--;
        if (work->step == 0) {
            work->act++;
        }
        break;
    case 7:
        work->mode = 1;
        work->act = 0;
        work->step = 0x1E;
        break;
    }
    Actor35_trap_damage_take(work);
}

void Obj_drops_spawn(void *, void *);
void Actor_free(void *);

/* Trap mode 4: leaves a blast at the hit sphere's centre, throws out the pickups and frees the actor. */
void Actor35_trap_die(ACTOR35_WORK *actor) {
    EFFECT80_WORK *blast = Effect_alloc();

    if (blast != NULL) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 0;
        *(ActorVector *)&blast->pos_x = *(ActorVector *)&actor->sphere_x;
        Obj_drops_spawn(actor, &actor->x);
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
s32 Actor35_full_check(ACTOR35_WORK *arg0) {
    if (Sce_flag_test(arg0->flag_no + 0x400) == 0) {
        if (arg0->amount != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

extern u8 Player_aim_point[];
extern s32 Obj_aim_bearing_flags(u8 *, u8 *, s16 *, u8 *);

/* Returns 0 when the player is behind the actor's facing, else 1. Also refreshes the two aim points the
   test reads. */
s32 Actor35_front_check(ACTOR35_WORK *actor) {
    u8 local[16];
    s16 shifts[4];

    *(EffectVecS *)&actor->aim_x = *(EffectVecS *)&actor->joint_x;
    *(EffectVecS *)Player_aim_point = *(EffectVecS *)&Player_pos;
    shifts[0] = 2;
    shifts[1] = 9;
    shifts[2] = 4;
    if (Obj_aim_bearing_flags(actor, Player_work, shifts, local) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes a pending damaging hit: lowers life and flashes the model; at zero life goes to mode 4. */
void Actor35_trap_damage_take(ACTOR35_WORK *actor) {
    s32 hit = actor->hit_word;
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        actor->life_before = (u16)actor->life;
        actor->life -= damage;
        actor->unk_30A = 0xA;
        if (actor->life <= 0) {
            actor->mode = 4;
            actor->act = 0;
        }
        actor->color = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat801074F0;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* Turns a forward, up and side offset by a heading into three s16 and returns out. A negative forward is
   first mirrored (both signs flipped, half a turn added), which gives the same point. */
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *out, s32 heading, s32 forward, s32 up, s32 side) {
    EffectVecS in;
    EffectVecS rotated;
    Mat801074F0 matrix;
    s16 x = forward;
    s16 z = side;
    s16 y = up;

    if (x < 0) {
        x = -x;
        z = -z;
        heading += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(heading, &matrix);
    ((s16 *) &in)[0] = z;
    ((s16 *) &in)[1] = y;
    ((s16 *) &in)[2] = -x;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_80106974 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Fires one shot (kind 6, variant 0) along the heading from in front of and above the actor, with a sound.
   The actor is moved there to place it and then put back to last frame's position. Returns whether a shot
   slot was free. */
s32 Actor35_trap_shot_spawn(ACTOR35_WORK *work) {
    void Sound_call2(s32, void *);
    SHOT06_WORK *shot;

    shot = Shot_alloc();
    if (shot != NULL) {
        shot->flags = 3;
        shot->kind = 6;
        shot->variant = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        work->y -= 0x3C;
        *(HomeShortVec *)&shot->x = *(HomeShortVec *)&work->x;
        shot->x_fixed = shot->x << 16;
        shot->y_fixed = shot->y << 16;
        shot->z_fixed = shot->z << 16;
        shot->aim_heading = (u16)work->heading;
        shot->hit_word = 0x20;
        shot->launch_lift = 0x10;
        *(HomeShortVec *)&work->x = *(HomeShortVec *)&work->prev_x;
        *(HomeLongVec *)&work->x_fixed = *(HomeLongVec *)&work->prev_x_fixed;
        Sound_call2(0xB2, &work->x);
    }
    return shot != NULL;
}

extern void (*Big_actor02_mode_tbl[])(UpdateActor *);
void Obj_model_build_yaw(UpdateActor *actor);
void Obj_pose_unpack(UpdateActor *actor);
/* Each frame: keeps the last animation, position and heading, draws a random number, runs the mode,
 * then animates (or only unpacks the pose and builds the model, when own flag 0x10 is clear), draws the
 * shadow and, with own flag 8, adds a hit sphere at joint 0. The hit word is cleared last. */
void Big_actor02_main(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own;

    actor->playing_anim = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random_value = rand();
    Big_actor02_mode_tbl[actor->mode](actor);
    own = &actor->state.own_flags;
    if (own->own_flags & 0x10) {
        if (actor->playing_anim != actor->anim_no) {
            Obj_anim_set(actor, actor->anim_no, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x100, 0x200, 0);
    }
    if ((actor->flags & 1) && (own->own_flags & 8)) {
        *(ActorVector *)&own->hit_x = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&own->hit_x, 0xD0, 0, 0x8000, actor->id, &own->hit_word, (u16)own->attack_power | 0x04880008, 0x800000, 0);
    }
    own->hit_word = 0;
}

#include "stage_work_1078b8.h"
extern u8 **Big_actor_param_tbl;
extern u8 Big_actor02_body_box[];
extern void Hud_bar_color_alloc(u8 *, s32, s32, s32, s32);

/* Takes two shots of kind 0x0A as its arms, at joints 2 and 4, and sets the model, the sight probe and
 * the life (32 times a byte of its parameter row). With a non-zero variant: play mode, action 0, a HUD panel
 * and the second arm marked as gone; with variant 0: mode 4, action 14. If the first arm gets no slot it
 * frees itself and still carries on. */
void Big_actor02_init(BIG_ACTOR02_WORK *actor) {
    Work1078B8 *work;
    SHOT0A_WORK *arm;
    u8 life;

    arm = Shot_alloc();
    work = (Work1078B8 *)(&actor->state.own_flags);
    actor->state.first_arm = arm;
    if (arm != NULL) {
        arm->flags = 0x25;
        ((s8 *)actor->state.first_arm)[2] = 0xA;
        ((s8 *)actor->state.first_arm)[3] = 0;
        ((s8 *)actor->state.first_arm)[0xC] = actor->id;
        ((s8 *)actor->state.first_arm)[0xD] = 2;
        ((s8 *)actor->state.first_arm)[0xE] = 0x40;
        ((s8 *)actor->state.first_arm)[0xF] = 1;
    } else {
        Big_actor_free(actor);
    }
    arm = Shot_alloc();
    work->second = arm;
    if (arm != NULL) {
        arm->flags = 0x25;
        work->second[2] = 0xA;
        work->second[3] = 1;
        work->second[0xC] = actor->id;
        work->second[0xD] = 4;
        if (actor->variant != 0) {
            work->second[0xE] = 1;
        } else {
            work->second[0xE] = 0;
        }
    } else {
        Big_actor_free(actor);
        Shot_free((s32)work->first);
    }
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    work->timer = 0x1E;
    work->x4 = 0;
    work->x8 = 0;
    work->x14 = 0;
    work->x18 = 0;
    Sight_probe_init(work->buf, Big_actor_param_tbl[actor->kind][actor->variant * 16 + 0xF], -0x60);
    life = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 8];
    actor->body_box = Big_actor02_body_box;
    actor->examine_box = 0;
    actor->life_before = actor->life_max = actor->life = life << 5;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    if (actor->variant != 0) {
        actor->part3_hidden = -1;
        actor->mode = 1;
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Obj_anim_set(actor, 0, 0);
        Hud_bar_color_alloc(actor, 0, 0, 0x51, 0x203050);
    } else {
        actor->mode = 4;
        actor->act = 0xE;
        *(s16 *)&actor->step = 0;
        Obj_anim_set(actor, 1, 0);
    }
    actor->color = 0x4210;
}

void Hud_bar_free();
s32 Big_actor02_damage_take(BIG_ACTOR02_WORK *work);

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x18];
    u8 sight[4];
} Work_80107B48;
typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC;
    u8 next;
    u8 padE[0x60];
    s16 life;
    u8 pad70[0x470];
    Work_80107B48 work;
} Actor_80107B48;

/* Mode 1: notes in own flag 0x20 whether it sees the player, takes damage (flag 2), runs the action and,
 * when that is done (flag 1), picks the next one. With no life it goes to action 0; in stage 0 it then
 * also sets story flag 0x606 once and releases its HUD panel. The pile of damage falls by 1 a frame. */
void Big_actor02_play(void *arg) {
    extern void (*Big_actor02_act_tbl[])();
    extern s8 Game_stage_no;
    Actor_80107B48 *actor = arg;
    Work_80107B48 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= 0xFFDF;
    }
    if (work->flags & 2) {
        ((void (*)(void *))Big_actor02_damage_take)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        if (actor->life <= 0) {
            actor->routine = 0;
            if (Game_stage_no == 0 && !(work->flags & 0x40)) {
                work->flags |= 0x40;
                ((void (*)(s32))Sce_flag_on)(0x606);
                ((void (*)(void *))Hud_bar_free)(actor);
            }
        } else {
            switch (actor->routine) {
            case 2:
                actor->routine = 1;
                break;
            case 3:
                actor->routine = actor->next;
                break;
            case 0:
            case 4:
                actor->routine = 3;
                actor->next = 1;
                break;
            default:
                if (work->flags & 0x20) {
                    actor->routine = 1;
                } else {
                    actor->routine = 0;
                }
                break;
            }
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80107D04;

typedef struct {
    u16 flags;
    u8 pad2[6];
    u16 color;
    s16 wait;
    Vec16_80107D04 glow;
    s32 turn;
    u8 pad18[0xC];
    u8 sight[0x18];
    s16 rest;
} Work_80107D04;

typedef struct {
    u8 kind, group;
    u8 pad2[7];
    u8 routine, stage, step;
    u8 padC;
    u8 next;
    u8 padE[0x6E - 0xE];
    s16 life;
    u8 pad70[0x180 - 0x70];
    Vec16_80107D04 centre;
    u8 pad188[0x4E0 - 0x188];
    Work_80107D04 work;
} Actor_80107D04;

/* Mode 4, the one variant 0 is given: sight, damage and the current action, then the next action when it
 * is done (mostly action 8; after the hurt reaction with no life, action 5, which removes it). Counts its
 * two timers down, and draws the shadow and adds the hit sphere itself, although the entry does too. */
void Big_actor02_play_patrol(Actor_80107D04 *actor) {
    extern void (*Big_actor02_act_tbl[])();
    Work_80107D04 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))Big_actor02_damage_take)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 3:
        case 10:
            actor->routine = actor->next;
            break;
        case 4:
            if (actor->life > 0) {
                actor->routine = 8;
            } else {
                actor->routine = 5;
            }
            break;
        default:
            actor->routine = 8;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->kind & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x100, 0x200, 0);
    }
    if ((actor->kind & 1) && (work->flags & 8)) {
        work->glow = actor->centre;
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
            &work->glow, 0xD0, 0, 0x8000, actor->group, &work->turn,
            work->color | 0x4880000, 0x800000, 0);
    }
    work->turn = 0;
}

void Shot_free(s32);

/* Mode 2: frees the big actor and the two arm shots its init routine took. */
void Big_actor02_free(BIG_ACTOR02_WORK *actor) {
    Big_actor_free();
    Shot_free((s32)actor->state.first_arm);
    Shot_free((s32)actor->state.second_arm);
}

#include "stage_bits_state.h"

/* Action 0: waits with animation 0 until it sees the player or damage is in the hit word, then is done. */
void Big_actor02_act_wait(BIG_ACTOR02_WORK *actor) {
    BitsState *state = (BitsState *)(&actor->state.own_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->state.attack_power = 0;
    case 1:
        if ((state->flags & 0x20) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern void Sound_call2(s32, void *);
#define ABS80107FAC(x) ((x) < 0 ? -(x) : (x))

/* Action 1: walks toward the player with animation 1, turning at most 0x20 a frame. Within about 900
 * units it goes to action 6, and after 0x50 frames to action 2 (by way of the turn, action 3, if the
 * player is not straight ahead). A wall or a floor step over 32 also sends it to the turn. */
void Big_actor02_act_chase(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;
    PLAYER_WORK *player = Player_work;
    s32 wall;
    s16 floor;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.action_timer = 0x50;
        actor->state.attack_power = 0;
    case 1:
        if (actor->player_dist <= 0xC7FFF) {
            actor->anim_no = actor->playing_anim;
            if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x80, &player->x_fixed, player->heading, 0x800)) {
                actor->act = 6;
            } else {
                actor->act = 3;
                actor->next_act = 6;
            }
            *(s16 *)&actor->step = 0;
            break;
        }
        if ((s16) --own->action_timer < 0) {
            if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x80, &player->x_fixed, player->heading, 0x800)) {
                actor->act = 2;
            } else {
                actor->act = 3;
                actor->next_act = 2;
            }
            *(s16 *)&actor->step = 0;
            own->run_time = 0x3C;
        }
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &player->x, actor->heading, 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x100, 0, 0);
        wall = Obj_map_collide(actor);
        if ((actor->anim_frame & 3) == 0) {
            Sound_call2(0xC8, &actor->x);
        }
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = floor << 0x10;
        if (ABS80107FAC(actor->y - actor->prev_y) > 0x20) {
            actor->act = 3;
            actor->next_act = 1;
            *(s16 *)&actor->step = 0;
            actor->anim_no = actor->playing_anim;
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
        } else if (wall & 0xF00) {
            actor->act = 3;
            actor->next_act = 1;
            *(s16 *)&actor->step = 0;
            actor->anim_no = actor->playing_anim;
        }
        break;
    }
}

/* Action 8: walks straight ahead with animation 1 and chooses what comes next: the player in the first box,
 * action 10; the player outside the second box, action 0; the player near, action 13; far with the rest
 * timer at 0, action 12. Leaving its own third box puts it back where it was and starts action 11. */
void Big_actor02_act_patrol(u8 *work) {
    extern u16 Player_pos_z;
    extern u8 Player_work[];
    extern s16 Big_actor02_act10_box_x, Big_actor02_act10_box_z, Big_actor02_act10_box_w, Big_actor02_act10_box_d;
    extern s16 Big_actor02_walk_box_x, Big_actor02_walk_box_z, Big_actor02_walk_box_w, Big_actor02_walk_box_d;
    extern s16 Big_actor02_player_box_x, Big_actor02_player_box_z, Big_actor02_player_box_w, Big_actor02_player_box_d;
    void Sound_call2(s32, void *);
    s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
    u8 *own = work + 0x4E0;
    u8 *player = Player_work;
    s32 dx;
    s32 dz;
    s32 floor;

    switch (((BIG_ACTOR02_WORK *)work)->step) {
    case 0:
        ((BIG_ACTOR02_WORK *)work)->step = 1;
        ((BIG_ACTOR02_WORK *)work)->anim_no = 1;
        ((BIG_ACTOR02_STATE *)own)->attack_power = 0;
    case 1:
        dx = ((PLAYER_WORK *)player)->x - Big_actor02_act10_box_x;
        dz = ((PLAYER_WORK *)player)->z - Big_actor02_act10_box_z;
        if ((u32)dx < (u32)Big_actor02_act10_box_w && (u32)dz < (u32)Big_actor02_act10_box_d) {
            ((BIG_ACTOR02_WORK *)work)->act = 0xA;
            ((BIG_ACTOR02_WORK *)work)->next_act = 9;
            *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            break;
        }
        dx = *(s16 *)&Player_pos - Big_actor02_player_box_x;
        dz = *(s16 *)&Player_pos_z - Big_actor02_player_box_z;
        if ((u32)Big_actor02_player_box_w < (u32)dx || (u32)Big_actor02_player_box_d < (u32)dz) {
            ((BIG_ACTOR02_WORK *)work)->act = 0;
            *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            ((BIG_ACTOR02_WORK *)work)->anim_no = ((BIG_ACTOR02_WORK *)work)->playing_anim;
            break;
        }
        if (((BIG_ACTOR02_WORK *)work)->player_dist <= 0xC7FFF) {
            ((BIG_ACTOR02_WORK *)work)->anim_no = ((BIG_ACTOR02_WORK *)work)->playing_anim;
            if (Vec_facing_check_fixed(&((BIG_ACTOR02_WORK *)work)->x_fixed, ((BIG_ACTOR02_WORK *)work)->heading, 0x80, player + 0x1C, ((PLAYER_WORK *)player)->heading, 0x800) == 0) {
                ((BIG_ACTOR02_WORK *)work)->act = 3;
                ((BIG_ACTOR02_WORK *)work)->next_act = 0xD;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            } else {
                ((BIG_ACTOR02_WORK *)work)->act = 0xD;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            }
            break;
        }
        if (((BIG_ACTOR02_STATE *)own)->rest_timer == 0 && ((BIG_ACTOR02_WORK *)work)->player_dist > 0x200000) {
            if (Vec_facing_check_fixed(&((BIG_ACTOR02_WORK *)work)->x_fixed, ((BIG_ACTOR02_WORK *)work)->heading, 0x400, player + 0x1C, ((PLAYER_WORK *)player)->heading, 0x800) == 0) {
                ((BIG_ACTOR02_WORK *)work)->act = 3;
                ((BIG_ACTOR02_WORK *)work)->next_act = 0xC;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            } else {
                ((BIG_ACTOR02_WORK *)work)->act = 0xC;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            }
            break;
        }
        Obj_move_by_heading(work, 0x100, 0, 0);
        Obj_map_collide(work);
        if (!(((BIG_ACTOR02_WORK *)work)->anim_frame & 3)) {
            Sound_call2(0xC8, &((BIG_ACTOR02_WORK *)work)->x);
        }
        floor = Obj_ground_height_get(work);
        *(u16 *)&((BIG_ACTOR02_WORK *)work)->y = floor;
        *(u32 *)&((BIG_ACTOR02_WORK *)work)->y_fixed = floor << 16;
        dx = ((BIG_ACTOR02_WORK *)work)->x - Big_actor02_walk_box_x;
        dz = ((BIG_ACTOR02_WORK *)work)->z - Big_actor02_walk_box_z;
        if ((u32)Big_actor02_walk_box_w < (u32)dx || (u32)Big_actor02_walk_box_d < (u32)dz) {
            *(HomeShortVec *)&((BIG_ACTOR02_WORK *)work)->x = *(HomeShortVec *)&((BIG_ACTOR02_WORK *)work)->prev_x;
            *(HomeLongVec *)&((BIG_ACTOR02_WORK *)work)->x_fixed = *(HomeLongVec *)&((BIG_ACTOR02_WORK *)work)->prev_x_fixed;
            ((BIG_ACTOR02_WORK *)work)->act = 0xB;
            *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
        }
        break;
    }
}

#include "stage_burst_vec.h"
extern s16 Big_actor02_run_blast_dist_tbl[];
void Swing_Camera2(s32, s32, s32, void *);
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);

/* Action 2: runs straight ahead with animation 2. It is done when the time runs out, on hit bit
 * 0x2000000 or near the player. A floor step over 32, a wall or the player ending up behind it starts
 * the turn (action 3). Animation event 1, a footfall, makes three blast effects, jolts the camera and
 * sounds. */
void Big_actor02_act_run(BIG_ACTOR02_WORK *work) {
    BIG_ACTOR02_STATE *own = &work->state;
    PLAYER_WORK *player = Player_work;
    EFFECT80_WORK *effect;
    s32 wall;
    s32 height;
    s32 i;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 2;
        work->state.attack_power = 0;
        work->state.action_timer = work->state.run_time;
    case 1:
        if (--own->action_timer < 0 || (own->hit_word & 0x2000000) || work->player_dist <= 0x47FFF) {
            own->own_flags |= 1;
            break;
        }
        Obj_move_by_heading(work, 0x200, 0, 0);
        wall = Obj_map_collide(work);
        work->y = height = Obj_ground_height_get(work);
        work->y_fixed = height << 16;
        height = work->y - work->prev_y;
        if (height >= 0 ? height > 0x20 : work->prev_y - work->y > 0x20) {
            work->act = 3;
            work->next_act = 2;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            *(BurstSVec *)&work->x = *(BurstSVec *)&work->prev_x;
            *(BurstVec *)&work->x_fixed = *(BurstVec *)&work->prev_x_fixed;
            own->run_time = (u16)own->action_timer;
        } else if (wall & 0xF00) {
            work->act = 3;
            work->next_act = 2;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            own->run_time = (u16)own->action_timer;
        } else if (Vec_facing_away_check_fixed(&player->x_fixed, player->heading, 0x800, &work->x_fixed, work->heading, 0x400)) {
            work->act = 3;
            work->next_act = 1;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            own->run_time = (u16)own->action_timer;
        } else if (work->anim_event == 1) {
            for (i = 0; i < 3; i++) {
                effect = Effect_alloc();
                if (effect != NULL) {
                    effect->flags = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    Obj_move_by_heading(work, Big_actor02_run_blast_dist_tbl[i], 0, 0);
                    *(BurstSVec *)&effect->pos_x = *(BurstSVec *)&work->x;
                    effect->pos_y = Obj_ground_height_get(work);
                    *(BurstSVec *)&work->x = *(BurstSVec *)&work->prev_x;
                    *(BurstVec *)&work->x_fixed = *(BurstVec *)&work->prev_x_fixed;
                }
            }
            Swing_Camera2(0x1E, 0x7D0, 0x1388, &work->x);
            Sound_call2(0xC2, &work->x);
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_801087D0;
typedef struct { s32 x, y, z, pad; } Vec32_801087D0;

/* One leg of the walk: how fast to turn while inside the box, and the box. */
typedef struct { s16 turn, pad, x, z, width, depth; } Leg_801087D0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 pause;
    u8 padA[0x34];
    s16 leg;
    Leg_801087D0 *legs;
} Work_801087D0;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[9];
    Vec16_801087D0 pos;
    Vec32_801087D0 fixed;
    Vec16_801087D0 prevPos;
    Vec32_801087D0 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xA6 - 0x58];
    u8 events;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_801087D0 work;
} Actor_801087D0;

typedef struct {
    u8 active, x1, kind, variant;
    u8 pad4[9];
    u8 group;
    u8 padE[0x2A];
    Vec16_801087D0 pos;
} Dust_801087D0;

#define actor ((Actor_801087D0 *)arg)
#define MOVE_801087D0 ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)
#define HIT_801087D0 ((s32 (*)(void *))Obj_map_collide)
#define GROUND_801087D0 ((s32 (*)(void *))Obj_ground_height_get)
#define DUST_801087D0 ((Dust_801087D0 *(*)(void))Effect_alloc)
#define SHAKE_801087D0 ((void (*)(s32, s32, s32, void *))Swing_Camera2)
#define SOUND_801087D0 ((void (*)(s32, void *))Sound_call2)

/* Action 9: runs a route of four boxes, picked by its heading; inside each it turns for 32 frames, then
 * runs on to the next. After the fourth it runs straight for 32 more frames and reports done, open to
 * the stagger. Animation event 1 makes three blast effects, a camera jolt and a sound. */
void Big_actor02_act_run_route(void *arg) {
    extern Leg_801087D0 Big_actor02_route0_tbl[], Big_actor02_route1_tbl[];
    extern s16 Big_actor02_route_blast_dist_tbl[];
    Work_801087D0 *work = &actor->work;
    Dust_801087D0 *effect;
    u32 x, z;
    s32 i;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        work->timer = 0x20;
        work->pause = 0;
        work->leg = 0;
        work->flags &= ~4;
        if (actor->angle > 0x800) {
            work->legs = Big_actor02_route0_tbl;
        } else {
            work->legs = Big_actor02_route1_tbl;
        }
    case 1:
        x = actor->pos.x - work->legs[work->leg].x;
        z = actor->pos.z - work->legs[work->leg].z;
        if (x < work->legs[work->leg].width && z < work->legs[work->leg].depth) {
            if (--work->timer < 0) {
                work->timer = 0x20;
                if (++work->leg >= 4) {
                    actor->stage = 2;
                    actor->action = 2;
                    work->timer = 0x20;
                    goto leave;
                }
            } else {
                actor->action = 3;
                actor->angle = (actor->angle + work->legs[work->leg].turn) & 0xFFF;
                break;
            }
        } else {
            actor->action = 2;
            MOVE_801087D0(actor, 0x200, 0, 0);
            HIT_801087D0(actor);
            actor->fixed.y = (actor->pos.y = GROUND_801087D0(actor)) << 16;
        }
        if (actor->events & 1) {
            for (i = 0; i < 3; i++) {
                effect = DUST_801087D0();
                if (effect != NULL) {
                    effect->active = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    effect->group = 2;
                    MOVE_801087D0(actor, Big_actor02_route_blast_dist_tbl[i], 0, 0);
                    effect->pos = actor->pos;
                    effect->pos.y = GROUND_801087D0(actor);
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            SHAKE_801087D0(0x1E, 0x7D0, 0x1388, &actor->pos);
            SOUND_801087D0(0xC2, &actor->pos);
        }
        break;
    case 2:
    leave:
        MOVE_801087D0(actor, 0x200, 0, 0);
        HIT_801087D0(actor);
        actor->fixed.y = (actor->pos.y = GROUND_801087D0(actor)) << 16;
        if (actor->events & 1) {
            for (i = 0; i < 3; i++) {
                effect = DUST_801087D0();
                if (effect != NULL) {
                    effect->active = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    effect->group = 2;
                    MOVE_801087D0(actor, Big_actor02_route_blast_dist_tbl[i], 0, 0);
                    effect->pos = actor->pos;
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            SHAKE_801087D0(0x1E, 0x7D0, 0x1388, &actor->pos);
            SOUND_801087D0(0xC2, &actor->pos);
        }
        if (--work->timer < 0) {
            work->flags |= 5;
        }
        break;
    }
}
#undef actor
#undef MOVE_801087D0
#undef HIT_801087D0
#undef GROUND_801087D0
#undef DUST_801087D0
#undef SHAKE_801087D0
#undef SOUND_801087D0

/* Turns toward the player with animation 3. After 12 frames it reports the action
 * done. The turn rate is a twelfth of the gap at the start of the action. */
void Big_actor02_act_turn(BIG_ACTOR02_WORK *actor) {
    W3Timer *timer = (W3Timer *)(&actor->state.own_flags);
    PLAYER_WORK *player = Player_work;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        {
            s16 turn = Vec_turn_step(&actor->x, &player->x, actor->heading, 0x800) / 12;

            timer->time = 0xC;
            timer->step = 0;
            actor->turn_rate = __builtin_abs(turn);
        }
    case 1:
        if (--timer->time <= 0) {
            timer->flags |= 1;
        }
        actor->heading = ((u16)actor->heading +
            Vec_turn_step(&actor->x, &player->x, actor->heading, actor->turn_rate)) & 0xFFF;
        if (actor->anim_frame & 1) {
            Sound_call2(0xC8, &actor->x);
        }
        break;
    }
}

#include "stage_w4_turn_rect.h"
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern TurnRect Big_actor02_turn_rect0;
extern TurnRect Big_actor02_turn_rect1;
extern s16 Player_heading;

/* Picks one of two fixed spots by its heading and whether the player is in front of it
 * (within a quarter turn either side; the player's own heading makes no difference,
 * because that window is a full turn). Turns toward the spot for 12 frames, then snaps
 * to heading 0x400 or 0xC00 and reports the action done. It only turns; it does not move. */
void Big_actor02_act_turn_to_spot(BIG_ACTOR02_WORK *work) {
    BIG_ACTOR02_STATE *own = &work->state;
    PLAYER_WORK *player = Player_work;
    TurnPos spot;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 3;
        if (work->heading > 0x800) {
            if (Vec_facing_check_fixed(&work->x_fixed, work->heading, 0x400, &player->x_fixed, Player_heading, 0x800) == 0) {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect1.x + (Big_actor02_turn_rect1.w >> 1);
                spot.z = Big_actor02_turn_rect1.z + (Big_actor02_turn_rect1.d >> 1);
            } else {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect0.x + (Big_actor02_turn_rect0.w >> 1);
                spot.z = Big_actor02_turn_rect0.z + (Big_actor02_turn_rect0.d >> 1);
            }
        } else {
            if (Vec_facing_check_fixed(&work->x_fixed, work->heading, 0x400, &player->x_fixed, Player_heading, 0x800) != 0) {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect1.x + (Big_actor02_turn_rect1.w >> 1);
                spot.z = Big_actor02_turn_rect1.z + (Big_actor02_turn_rect1.d >> 1);
            } else {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect0.x + (Big_actor02_turn_rect0.w >> 1);
                spot.z = Big_actor02_turn_rect0.z + (Big_actor02_turn_rect0.d >> 1);
            }
        }
        work->turn_rate = Vec_turn_step(&work->x, &spot, work->heading, 0x800) / 12;
        own->action_timer = 0xC;
        own->attack_power = 0;
    case 1:
        work->heading = ((u16)work->heading + (u16)work->turn_rate) & 0xFFF;
        if (work->anim_frame & 1) {
            Sound_call2(0xC8, &work->x);
        }
        if (--own->action_timer <= 0) {
            if (work->heading > 0x800) {
                work->heading = 0xC00;
            } else {
                work->heading = 0x400;
            }
            own->own_flags |= 1;
        }
        break;
    }
}

/* Action 11: turns 0x80 a frame for 16 frames with animation 3, which is half a turn, then is done. */
void Big_actor02_act_turn_around(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        actor->state.action_timer = 0x10;
        actor->state.attack_power = 0;
    case 1:
        actor->heading = ((u16)actor->heading + 0x80) & 0xFFF;
        if (actor->anim_frame & 1) {
            Sound_call2(0xC8, &actor->x);
        }
        if (--own->action_timer <= 0) {
            own->own_flags |= 1;
        }
        break;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);

/* Action 4, the hurt reaction: animation 4 for 28 frames, then done and open to the stagger again. It
 * sets its forward speed to 0 first, so it moves only if something else sets it; a floor step over 32
 * puts it back. */
void Big_actor02_act_hurt(BIG_ACTOR02_WORK *actor) {
    u16 *own = (u16 *)(&actor->state.own_flags);
    s32 floor;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        actor->speed_x = 0;
        own[2] = 0x1C;
        own[4] = 0;
        own[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--own[2] <= 0) {
            own[0] |= 5;
        }
        Obj_move_by_heading(actor, actor->speed_x << 3, 0, 0);
        Obj_map_collide(actor);
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = floor << 16;
        if (((actor->y - actor->prev_y < 0)
                 ? actor->prev_y - actor->y
                 : actor->y - actor->prev_y) > 0x20) {
            *(ActorVector *)&actor->x = *(ActorVector *)&actor->prev_x;
            *(ActorFixed *)&actor->x_fixed = *(ActorFixed *)&actor->prev_x_fixed;
        }
        break;
    }
}

void Big_actor_free();
void Hud_bar_free();

typedef struct { s16 x, y, z, pad; } Vec16_80109180;
typedef struct { s32 x, y, z, pad; } Vec32_80109180;
typedef struct { u8 b0, b1, b2; s8 shown; } Slot_80109180;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[2];
    u8 state;
} Part_80109180;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 life;
    u8 size;
    u8 pad4[0x34];
    Vec16_80109180 pos;
} Effect_80109180;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x34 - 6];
    Part_80109180 *left;
    Part_80109180 *right;
} Work_80109180;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 slot;
    u8 pad4[6];
    u8 stage;
    u8 count;
    u8 padC[8];
    Vec16_80109180 pos;
    Vec32_80109180 fixed;
    u8 pad2C[0x44 - 0x2C];
    Vec16_80109180 speed;
    Vec16_80109180 accel;
    Vec16_80109180 rot;
    u8 pad5C[0xAC - 0x5C];
    u8 action;
    u8 prevAction;
    u8 padAE[0xF8 - 0xAE];
    Slot_80109180 slots[12];
    u8 pad128[0x180 - 0x128];
    Vec16_80109180 joints[12];
    u8 pad1E0[0x4E0 - 0x1E0];
    Work_80109180 work;
} Actor_80109180;

#define actor ((Actor_80109180 *)arg)
/* Action 5, death: blast effects go off at joints for 18 frames, parts 6 to 11 are hidden and it falls to
 * the floor. There it sends each arm still present to the arm's action 1 or 2, sets off six more blasts
 * and hides parts 0 to 5. Once both arms are gone it releases the HUD panel, frees itself and the arms
 * and throws out its pickups. */
void Big_actor02_act_die(void *arg) {
    extern u16 Big_actor02_die_blast_angle_tbl[];
    Work_80109180 *work = &actor->work;
    Actor_80109180 *player = (Actor_80109180 *)&Player_work;
    Effect_80109180 *effect;
    Vec16_80109180 pos;
    Vec32_80109180 fixed;
    s16 i;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->count = 0;
        work->timer = 0x12;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action = 4;
            actor->prevAction = 0xFF;
            work->timer = 4;
        } else {
            if (!(work->timer & 3)) {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect != NULL) {
                    effect->kind = 5;
                    effect->life = 0x80;
                    effect->size = 0x40;
                    pos = actor->pos;
                    fixed = actor->fixed;
                    actor->rot.y = (actor->rot.y + Big_actor02_die_blast_angle_tbl[actor->count]) & 0xFFF;
                    actor->pos = actor->joints[actor->count];
                    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xB40, 0, 0);
                    effect->pos = actor->pos;
                    actor->pos = pos;
                    actor->fixed = fixed;
                    actor->rot.y = (actor->rot.y - Big_actor02_die_blast_angle_tbl[actor->count]) & 0xFFF;
                }
                actor->count++;
            }
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 3;
        actor->speed.y = 0;
        actor->accel.y = 4;
        for (i = 6; i < 12; i++) {
            actor->slots[i].shown = -1;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speed.y * 16, 0);
        actor->speed.y += actor->accel.y;
        actor->pos.y -= 0x46;
        actor->fixed.y = actor->pos.y << 16;
        if (((s32 (*)(void *))Obj_map_collide)(actor) & 0x1000) {
            actor->flags &= 0xFD;
            i = ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_away_check_fixed)(
                &player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400);
            {
                Part_80109180 *part = work->left;

                if (!(part->state & 1)) {
                    if (!(part->state & 0x10) && i == 0) {
                        part->routine = 1;
                    } else {
                        part->routine = 2;
                    }
                }
            }
            {
                Part_80109180 *part = work->right;

                if (!(part->state & 1)) {
                    if (!(part->state & 0x10) && i == 0) {
                        part->routine = 1;
                    } else {
                        part->routine = 2;
                    }
                }
            }
            work->left->stage = 0;
            work->right->stage = 0;
            for (i = 0; i < 6; i++) {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect == NULL) {
                    break;
                }
                effect->kind = 5;
                effect->life = 0x80;
                effect->size = 0x40;
                effect->pos = actor->joints[i];
                actor->slots[i].shown = -1;
            }
            actor->stage = 4;
        }
        actor->pos.y += 0x46;
        actor->fixed.y = actor->pos.y << 16;
        break;
    case 4:
        if ((work->left->state & 1) && (work->right->state & 1)) {
            ((void (*)(void *))Hud_bar_free)(actor);
            ((void (*)(void *))Big_actor_free)(actor);
            ((void (*)(void *))Shot_free)(work->left);
            ((void (*)(void *))Shot_free)(work->right);
            ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, actor->joints, actor->slot);
        }
        break;
    }
}
#undef actor

typedef struct { s16 x, y, z, pad; } Vec_80109638;
typedef struct { s32 x, y, z, pad; } Fixed_80109638;
typedef struct {
    u8 pad00[9];
    u8 routine;
    u8 step;
    u8 pad0B[9];
    Vec_80109638 pos;
    Fixed_80109638 fixed;
    Vec_80109638 prevPos;
    Fixed_80109638 prevFixed;
    u8 pad44[0x68];
    u8 action;
} Actor_80109638;
typedef struct {
    u8 state;
    u8 pad01;
    u8 kind;
    u8 type;
    u8 pad04[0x34];
    Vec_80109638 pos;
} Effect_80109638;
typedef struct {
    u16 flags;
    u8 pad02[2];
    s16 timer;
    u8 pad06[2];
    s16 count;
    u8 pad0A[0x2A];
    u8 *left;
    u8 *right;
} Work_80109638;

/* Action 6, the slam: winds up (animation 0xB), puts both arms into their action 3, strikes (0xC), and
 * near the end of the strike makes three blast effects ahead with a camera jolt and a sound, then
 * recovers (0xD) and is done. */
void Big_actor02_act_slam(BIG_ACTOR02_WORK *arg) {
    extern s16 Big_actor02_slam_blast_dist_tbl[];
    Actor_80109638 *actor = arg;
    Work_80109638 *work = (Work_80109638 *)(&arg->state.own_flags);
    Effect_80109638 *effect;
    s32 i;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 0xB;
        work->timer = 0xD;
        work->count = 0;
        ((void (*)(s32, void *))Sound_call2)(0xBF, &actor->pos);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 0xA;
        work->left[9] = 3;
        work->right[9] = 3;
        (*(s16 *)&((SHOT0A_WORK *)work->left)->step) = 0;
        (*(s16 *)&((SHOT0A_WORK *)work->right)->step) = 0;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->action++;
        work->timer = 0x14;
        ((void (*)(s32, void *))Sound_call2)(0xC0, &actor->pos);
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
            work->timer = 0xA;
        } else {
            if (work->timer == 3) {
                for (i = 0; i < 3; i++) {
                    effect = ((void *(*)())Effect_alloc)();
                    if (effect != NULL) {
                        effect->state = 5;
                        effect->kind = 0x80;
                        effect->type = 0x42;
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, Big_actor02_slam_blast_dist_tbl[i], 0, 0);
                        effect->pos = actor->pos;
                        actor->pos = actor->prevPos;
                        actor->fixed = actor->prevFixed;
                    }
                }
                ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x7D0, 0x1388, &actor->pos);
                ((void (*)(s32, void *))Sound_call2)(0xC1, &actor->pos);
            }
            break;
        }
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 5;
        actor->action++;
        work->timer = 0xF;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, w;
} Vec_801098F0;

typedef struct {
    s32 v[4];
} Quad_801098F0;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    u8 padC;
    u8 variant;
    u8 padE[0x38 - 0xE];
    Vec_801098F0 pos;
} Object_801098F0;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x34 - 0xA];
    Object_801098F0 *left;
    Object_801098F0 *right;
} Work_801098F0;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 step;
    u8 stage;
    u8 padC;
    u8 variant;
    u8 padE[6];
    Vec_801098F0 pos;
    Quad_801098F0 turn;
    Vec_801098F0 homePos;
    Quad_801098F0 homeTurn;
    u8 pad44[0x80 - 0x44];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action;
    u8 nextAction;
    u8 padAE[0x4E0 - 0xAE];
    Work_801098F0 work;
} Actor_801098F0;

/* Action 13: the slam of action 6 as used by mode 4, with effect byte 0xD set to 2 on the blasts. It
 * picks the next action itself: with the player within about 900 units it turns and slams again, else it
 * goes to action 10 and then action 8. */
void Big_actor02_act_slam_patrol(Actor_801098F0 *actor) {
    extern s16 Big_actor02_slam_patrol_blast_dist_tbl[];
    Work_801098F0 *work = &actor->work;
    Object_801098F0 *effect;
    s32 i;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 0xB;
        work->timer = 0xD;
        work->count = 0;
        ((void (*)(s32, void *))Sound_call2)(0xBF, &actor->pos);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 0xA;
        work->left->routine = 3;
        work->right->routine = 3;
        work->left->stage = 0;
        work->right->stage = 0;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->action++;
        work->timer = 0x14;
        ((void (*)(s32, void *))Sound_call2)(0xC0, &actor->pos);
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
            work->timer = 0xA;
        } else {
            if (work->timer == 3) {
                for (i = 0; i < 3; i++) {
                    effect = ((void *(*)(void))Effect_alloc)();
                    if (effect != 0) {
                        effect->kind = 5;
                        effect->size = 0x80;
                        effect->look = 0x42;
                        effect->variant = 2;
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, Big_actor02_slam_patrol_blast_dist_tbl[i], 0, 0);
                        effect->pos = actor->pos;
                        actor->pos = actor->homePos;
                        actor->turn = actor->homeTurn;
                    }
                }
                ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x7D0, 0x1388, &actor->pos);
                ((void (*)(s32, void *))Sound_call2)(0xC1, &actor->pos);
            }
            break;
        }
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 5;
        actor->action++;
        work->timer = 0xF;
    case 5:
        if (--work->timer < 0) {
            if (actor->distance < 0xC8000) {
                actor->routine = 3;
                actor->variant = 0xD;
                *(s16 *)&actor->step = 0;
                actor->action = actor->nextAction;
            } else {
                actor->routine = 0xA;
                actor->variant = 8;
                *(s16 *)&actor->step = 0;
                actor->action = actor->nextAction;
            }
        }
        break;
    }
}

typedef struct {
    u8 pad0[9];
    u8 state;
    s16 step;
    u8 padC[2];
    s8 flags;
} Leg_80109BD8;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    s16 rest;
    s16 count;
    u8 padA[0x34 - 0xA];
    Leg_80109BD8 *left;
    Leg_80109BD8 *right;
} Work_80109BD8;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage;
    u8 step;
    u8 padC;
    u8 kind;
    u8 padE[6];
    s16 pos[4];
    s32 fixed[4];
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_80109BD8 work;
} Actor_80109BD8;

/* Action 7: aims (animation 6) and, if the player stays in front, sends both arms still present into
 * their action 4, which fires them off. It waits for each arm to stop and then to come home (telling
 * them to return), and picks run or turn by whether the player is still in front. */
void Big_actor02_act_shoot(void *arg) {
    Actor_80109BD8 *actor = arg;
    Work_80109BD8 *work = &actor->work;
    Actor_80109BD8 *player = (Actor_80109BD8 *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 6;
        work->timer = 0x32;
        work->count = 0;
        work->flags &= ~4;
        ((void (*)(s32, void *))Sound_call2)(0xC3, actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action++;
            work->timer = 0x14;
        } else {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(actor->fixed, actor->angle, 0x100, player->fixed, player->angle, 0x800) == 0) {
                actor->stage = 4;
                actor->action = 9;
                work->timer = 0xB;
            } else if (work->timer == 8) {
                if ((work->left->flags & 1) == 0) {
                    work->left->state = 4;
                }
                if ((work->right->flags & 1) == 0) {
                    work->right->state = 4;
                }
                work->left->step = 0;
                work->right->step = 0;
                ((void (*)(s32, void *))Sound_call2)(0xC4, actor->pos);
            }
            break;
        }
    case 2:
        if (work->timer == 0 && (work->left->flags & 5) && (work->right->flags & 5)) {
            actor->stage = 3;
            actor->action++;
            work->timer = 0xA;
            work->left->flags &= ~4;
            work->right->flags &= ~4;
        } else {
            if (work->timer != 0) {
                work->timer--;
            }
            break;
        }
    case 3:
        if (work->timer == 0 && (work->left->flags & 3) && (work->right->flags & 3)) {
            actor->stage = 4;
            actor->action++;
            work->timer = 0xB;
            work->left->flags &= ~2;
            work->right->flags &= ~2;
        } else {
            if (work->timer != 0) {
                work->timer--;
            } else {
                work->left->flags |= 8;
                work->right->flags |= 8;
            }
            break;
        }
    case 4:
        if (--work->timer < 0) {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(actor->fixed, actor->angle, 0x80, player->fixed, player->angle, 0x800) != 0) {
                actor->routine = 2;
            } else {
                actor->routine = 3;
                actor->kind = 2;
            }
            *(s16 *)&actor->stage = 0;
            work->rest = 0x3C;
            work->flags |= 4;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80109F6C;
typedef struct { s32 x, y, z, pad; } Vec32_80109F6C;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[2];
    s8 flags;
} Arm_80109F6C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, rest, step;
    u8 padA[0x2A];
    Arm_80109F6C *left, *right;
    s16 delay;
} Work_80109F6C;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC;
    u8 next;
    u8 padE[6];
    Vec16_80109F6C pos;
    Vec32_80109F6C fixed;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_80109F6C work;
} Actor_80109F6C;

/* Action 12: the arm shot of action 7 as used by mode 4. It waits for both arms in the same way, then
 * goes to action 10 with action 8 to follow, and starts the rest timer that holds off the next shot. */
void Big_actor02_act_shoot_patrol(void *arg) {
    Actor_80109F6C *actor = arg;
    Work_80109F6C *work = &actor->work;
    Actor_80109F6C *player = (Actor_80109F6C *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 6;
        work->timer = 0x32;
        work->step = 0;
        work->flags &= ~4;
        ((void (*)(s32, void *))Sound_call2)(0xC3, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action++;
            work->timer = 0x14;
        } else {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fixed, actor->angle, 0x100, &player->fixed, player->angle, 0x800) == 0) {
                actor->stage = 4;
                actor->action = 9;
                work->timer = 0xB;
            } else if (work->timer == 8) {
                if (!(work->left->flags & 1)) {
                    work->left->routine = 4;
                }
                if (!(work->right->flags & 1)) {
                    work->right->routine = 4;
                }
                work->left->stage = 0;
                work->right->stage = 0;
                ((void (*)(s32, void *))Sound_call2)(0xC4, &actor->pos);
            }
            break;
        }
    case 2:
        if (work->timer == 0 && (work->left->flags & 5) && (work->right->flags & 5)) {
            actor->stage = 3;
            actor->action++;
            work->timer = 0xA;
            work->left->flags &= ~4;
            work->right->flags &= ~4;
        } else {
            if (work->timer != 0) {
                work->timer--;
            }
            break;
        }
    case 3:
        if (work->timer == 0 && (work->left->flags & 3) && (work->right->flags & 3)) {
            actor->stage = 4;
            actor->action++;
            work->timer = 0xB;
            work->left->flags &= ~2;
            work->right->flags &= ~2;
        } else {
            if (work->timer != 0) {
                work->timer--;
            } else {
                work->left->flags |= 8;
                work->right->flags |= 8;
            }
            break;
        }
    case 4:
        if (--work->timer < 0) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            actor->next = 8;
            work->rest = 0x3C;
            work->delay = 0x78;
            work->flags |= 4;
        }
        break;
    }
}

#include "stage_trigger_box.h"

extern TriggerBox Big_actor02_wait_box0;
extern TriggerBox Big_actor02_wait_box1;

/* Action 14: stands until the player enters one of two boxes, then joins action 9 at its step 1, part way
 * along the route: leg 3 of the first route facing 0, or (moved 0x200 in z) leg 1 of the second facing
 * 0x800. */
void Big_actor02_act_wait_box(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;
    PLAYER_WORK *player = Player_work;
    u32 dx;
    u32 dz;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->state.attack_power = 0;
    case 1:
        dx = player->x - Big_actor02_wait_box0.x;
        dz = player->z - Big_actor02_wait_box0.z;
        if (dx < Big_actor02_wait_box0.width && dz < Big_actor02_wait_box0.depth) {
            actor->act = 9;
            actor->step = 1;
            actor->anim_no = 2;
            own->action_timer = 0x20;
            own->own_flags &= 0xFFFB;
            actor->heading = 0;
            own->route_leg = 3;
            own->route = (u8 *)&Big_actor02_wait_box0 - 0x70;
        } else {
            dx = player->x - Big_actor02_wait_box1.x;
            dz = player->z - Big_actor02_wait_box1.z;
            if (dx < Big_actor02_wait_box1.width && dz < Big_actor02_wait_box1.depth) {
                actor->act = 9;
                actor->step = 1;
                actor->anim_no = 2;
                actor->z += 0x200;
                actor->z_fixed = actor->z << 16;
                own->action_timer = 0x20;
                own->own_flags &= 0xFFFB;
                actor->heading = 0x800;
                own->route_leg = 1;
                own->route = (u8 *)&Big_actor02_wait_box1 - 0x4C;
            }
        }
        break;
    }
}

s32 Pl_invincible_on();

/* Takes the hit left in the hit word: only hits with bit 0x08000000 or 0x10000000 cost
 * life and flash it, others only sound. At no life outside stage 0 it stops taking
 * damage and goes to action 4. In stage 0 it stops taking damage only if the player is
 * alive, and is otherwise left with 1 life. While its own flag 4 is set, one big hit or
 * enough summed damage sends it to action 4 too. Always returns 1. */
s32 Big_actor02_damage_take(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;
    s32 damage = actor->state.hit_word & 0xFFFFFF;
    s32 stagger_limit;

    if (damage != 0) {
        if (actor->state.hit_word & 0x18000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                extern s8 Game_stage_no[];
                if (Game_stage_no[0] != 0) {
                    actor->life = 0;
                    actor->state.own_flags = (actor->state.own_flags & 0xFFFD) | 4;
                    damage = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 9];
                    actor->act = 4;
                    *(s16 *)&actor->step = 0;
                } else if (Pl_invincible_on()) {
                    actor->life = 0;
                    actor->state.own_flags &= 0xFFFD;
                } else {
                    actor->life = 1;
                }
            }
            if (own->own_flags & 4) {
                own->damage_sum = own->damage_sum + (damage < 10 ? 10 : damage);
                stagger_limit = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 9] * 4;
                if (damage >= stagger_limit || own->damage_sum >= stagger_limit) {
                    Sound_call2(0xA2, &actor->x);
                    actor->act = 4;
                    *(s16 *)&actor->step = 0;
                    own->damage_sum = 0;
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            } else {
                stagger_limit = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 9] * 4;
                if (damage >= stagger_limit || own->damage_sum >= stagger_limit) {
                    Sound_call2(0xA2, &actor->x);
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            }
            actor->color = 0x7FFF;
            (own->first_arm)[0xE] |= 0x20;
            (own->second_arm)[0xE] |= 0x20;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

extern void (*Big_actor04_mode_tbl[])(UpdateActor *);
void Obj_anim_set_pose(UpdateActor *, s32, s32);
void Obj_anim_step_pose(void *);

/* Entry, once a frame: keeps the last position and angles, puts a new random number at work+2, runs the mode
   routine, animates and builds the model (work+0x38 is put at 0x1F80013C first). While shown it casts a shadow
   (byte 0 bit 1) and, with work flag 8, adds a hit sphere whose attack is work+8; hits taken arrive in work+0x14. */
void Big_actor04_main(BIG_ACTOR04_WORK *actor) {
    BIG_ACTOR04_STATE *work;

    actor->playing_anim = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random_value = rand();
    Big_actor04_mode_tbl[actor->mode](actor);
    work = &actor->state.own_flags;
    if (actor->playing_anim != actor->anim_no) {
        Obj_anim_set_pose(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *)0x1F80013C = work->spin_angle;
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 0);
    }
    if ((actor->flags & 1) && (work->own_flags & 8)) {
        *(ActorVector *)&work->hit_x = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&work->hit_x, 0x50, 0, 0x8000, actor->id, &work->hit_word, (u16)work->attack_power | 0x05880000, 0x800000, 0);
    }
    work->hit_word = 0;
}

typedef struct { u8 b[16]; } Row8010A844;
typedef struct { s32 p[5]; s32 a, b; } Z8010A844;
extern u8 Big_actor04_body_box[];
/* Mode 0: model, scale, sight probe and life (16 times byte 8 of the parameter row of this kind and byte 0xD).
   With variant bits 0-6 clear it starts on the ceiling in action 1, otherwise on the floor in action 0.
   work+0x1A, kept at 0x51C, is the story flag that actions 0 and 1 and the play routine test. */
void Big_actor04_init(BIG_ACTOR04_WORK *work) {

    work->flags |= 2;
    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->turn_a = 0;
    Obj_model_set(work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    work->state.own_flags = 0x2E;
    *(s32 *)&work->state.action_timer = 0;
    *(s32 *)&work->state.attack_power = 0;
    ((Z8010A844 *)(&work->state.own_flags))->a = 0;
    ((Z8010A844 *)(&work->state.own_flags))->b = 0;
    Sight_probe_init((u8 *)work + 0x504, ((Row8010A844 **)Big_actor_param_tbl)[work->kind][work->param_row].b[0xF], -0x60);
    *(s32 *)&work->state.shot_timer = 0;
    *(s32 *)&work->state.spin_angle = 0;
    work->state.story_flag = work->placed_story_flag;
    work->life_before = work->life_max = work->life =
        ((Row8010A844 **)Big_actor_param_tbl)[work->kind][work->param_row].b[8] * 16;
    work->body_box = Big_actor04_body_box;
    work->examine_box = 0;
    if ((work->variant & 0x7F) == 0) {
        s16 y = Obj_ceiling_get(work);
        work->state.target_y = y;
        work->y = y;
        work->y_fixed = y << 16;
        work->mode = 1;
        work->act = 1;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 1, 0);
    } else {
        s16 y = Obj_ground_height_get(work);
        work->state.target_y = y;
        work->y = y;
        work->y_fixed = y << 16;
        work->mode = 1;
        work->act = 0;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
    }
    work->color = 0x4210;
}

RODATA_FILE(05);
s32 Big_actor04_patrol_pick(BIG_ACTOR04_WORK *work);
s32 Big_actor04_damage_take(void *arg);

typedef struct {
    s16 x, y, z, w;
} Vec_8010A9C8;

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
} Work_8010A9C8;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[0x34];
    Vec_8010A9C8 pos;
} Effect_8010A9C8;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    u8 padC;
    s8 variant;
    u8 padE[6];
    Vec_8010A9C8 pos;
    u8 pad1C[0x6E - 0x1C];
    s16 life;
    u8 pad70[0x4E0 - 0x70];
    Work_8010A9C8 work;
} Actor_8010A9C8;

/* Mode 1: looks for the player, takes damage once enabled (variant bit 7 or the story flag), in stage 0 sends an
   actor outside its box to action 11, runs the action and, when work flag 1 says it is done, picks the next one.
   After the drop (4), the wait on the floor (0) and the hop (10) it jumps back to the ceiling (5) if it sees the
   player; if not, it hops after a drop and otherwise waits on the floor. A hurt action (6 to 8) ends with a jump up
   or, with no life left, a blast and dropped pickups. Then three frame counts go down: damage pile (+0xA), shot
   wait (+0x34), drop wait (+0x36). */
void Big_actor04_play(Actor_8010A9C8 *actor) {
    extern void (*Big_actor04_act_tbl[])();
    extern s8 Game_stage_no;
    extern s16 Big_actor04_stay_box_x, Big_actor04_stay_box_z, Big_actor04_stay_box_w, Big_actor04_stay_box_d;
    Work_8010A9C8 *work = &actor->work;
    Effect_8010A9C8 *effect;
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
    if (Game_stage_no == 0) {
        x = actor->pos.x - Big_actor04_stay_box_x;
        z = actor->pos.z - Big_actor04_stay_box_z;
        if (!(work->flags & 0x40) && actor->life > 0 && (x >= Big_actor04_stay_box_w || z >= Big_actor04_stay_box_d)) {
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

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor04_free(void) {
    Big_actor_free();
}

#include "stage_work_10ad08.h"

/* Action 0: waits on the floor. Once enabled (variant bit 7 or its story flag), a hit, or the player coming close
   after 15 frames, starts action 10. Seeing the player marks the action done. */
void Big_actor04_act_wait_floor(BIG_ACTOR04_WORK *actor) {
    Work10AD08 *work = (Work10AD08 *)(&actor->state.own_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        work->x8 = 0;
        work->timer = 0xF;
    case 1:
        if ((actor->variant & 0x80) || Sce_flag_test(work->event)) {
            if (work->hit & 0xFFFFFF) {
                goto hit;
            }
            if (work->timer < 0) {
                if (actor->player_dist <= 0x3BD07) {
                hit:
                    actor->act = 0xA;
                    *(s16 *)&actor->step = 0;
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
void Big_actor04_act_wait(BIG_ACTOR04_WORK *actor) {
    BIG_ACTOR04_STATE *state = &actor->state;
    s32 spin;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        spin = actor->state.random_value & 1;
        actor->state.action_timer = actor->state.burst_time = (8 >> spin) + (2 >> spin);
        actor->state.spin_rate = ((actor->state.random_value & 2) ? 0x200 : -0x200) << spin;
        ((SwingState8010AE00 *)state)->phase = 0;
    case 1:
        if ((s16)--state->action_timer <= 0) {
            actor->step = 2;
            actor->burst_count++;
            state->action_timer = 8;
        }
        state->spin_angle = (state->spin_angle + (u16)state->spin_rate) & 0xFFF;
        break;
    case 2:
        if ((s16)--actor->state.action_timer < 0) {
            if (actor->burst_count >= 4 && ((actor->variant & 0x80) || Sce_flag_test(actor->state.story_flag))) {
                actor->state.own_flags |= 1;
            }
            actor->step = 1;
            state->action_timer = (u16)state->burst_time;
        }
        break;
    }
    if (((actor->variant & 0x80) || Sce_flag_test(state->story_flag)) &&
        (actor->player_dist <= 0x1FFFF || (state->hit_word & 0xFFFFFF))) {
        actor->act = 4;
        *(u16 *)&actor->step = 0;
        actor->anim_no = actor->playing_anim;
        state->own_flags &= 0xFFFE;
    }
}

#define ABS8010AFF8(x) ((x) < 0 ? -(x) : (x))

/* Action 2: patrol walk on the ceiling for up to 90 frames, turning by the rate at 0x66. Turns around at a wall
   and steps back when the height changes by more than 0x20. A hit or a near player starts action 4. */
void Big_actor04_act_walk(BIG_ACTOR04_WORK *actor) {
    BIG_ACTOR04_STATE *sub = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        actor->state.action_timer = 0x5A;
        actor->state.attack_power = 0;
    case 1:
        if (actor->player_dist <= 0x1FFFF || ((u32)sub->hit_word & 0xFFFFFF)) {
            actor->act = 4;
            *(s16 *)&actor->step = 0;
            actor->anim_no = actor->playing_anim;
            break;
        }
        if ((s16) --sub->action_timer <= 0) {
            sub->own_flags |= 1;
        }
        actor->heading = ((u16)actor->heading + (u16)actor->turn_rate) & 0xFFF;
        Obj_move_by_heading(actor, 0x70, 0, 0);
        if (Obj_map_collide(actor) & 0xF00) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
        }
        if (ABS8010AFF8(actor->y - actor->prev_y) > 0x20) {
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
        }
        if (actor->anim_event) {
            Sound_call2(0xD5, &actor->x);
        }
        break;
    }
}

/* Action 3: chases the player on the ceiling while it sees them, else reports done. Fires shot kind 6 with a random
   heading in bursts (30 frames apart; 120 after a burst; burst size from byte 0xB of the parameter row). Between
   shots a very near player starts action 4 once the drop wait is over. A wall starts action 9. */
void Big_actor04_act_chase(BIG_ACTOR04_WORK *work) {
    extern u8 Player_work[];
    extern u8 **Big_actor_param_tbl;
    void Sound_call2(s32, void *);
    BIG_ACTOR04_STATE *sub = &work->state;
    PLAYER_WORK *player = Player_work;
    SHOT06_WORK *shot;
    s32 turn;
    s32 flags;
    s32 y;
    s32 home;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->burst_count = 0;
        work->anim_no = 4;
        sub->attack_power = 0;
    case 1:
        if (!(sub->own_flags & 0x10)) {
            work->anim_no = work->playing_anim;
            sub->own_flags |= 1;
            break;
        }
        if (sub->shot_timer == 0 && work->player_dist <= 0x1FFFFF) {
            shot = Shot_alloc();
            if (shot != NULL) {
                shot->flags = 1;
                shot->kind = 6;
                *(HomeShortVec *)&shot->x = *(HomeShortVec *)&work->joint0_x;
                shot->y += 0x60;
                shot->x_fixed = shot->x << 16;
                shot->y_fixed = shot->y << 16;
                shot->z_fixed = shot->z << 16;
                shot->aim_heading = sub->random_value & 0xFFF;
                shot->hit_word = 0;
                shot->launch_lift = 0;
                Sound_call2(0xB2, &work->x);
            }
            if (work->burst_count < Big_actor_param_tbl[work->kind][work->param_row * 0x10 + 0xB]) {
                work->burst_count++;
                sub->shot_timer = 0x1E;
            } else {
                work->burst_count = 0;
                sub->shot_timer = 0x78;
            }
        } else if (sub->drop_timer == 0 && work->player_dist <= 0x1FFFF) {
            work->act = 4;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            break;
        }
        turn = Vec_turn_step(&work->x, &player->x, work->heading, 0x20);
        work->turn_rate = turn;
        work->heading = ((u16)work->heading + turn) & 0xFFF;
        Obj_move_by_heading(work, 0x100, 0, 0);
        flags = Obj_map_collide(work);
        if (work->anim_event != 0) {
            Sound_call2(0xD5, &work->x);
        }
        if (flags & 0xF00) {
            work->act = 9;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            break;
        }
        y = work->y;
        home = work->prev_y;
        if (y - home >= 0 ? y - home > 0x20 : home - y > 0x20) {
            *(HomeShortVec *)&work->x = *(HomeShortVec *)&work->prev_x;
            *(HomeLongVec *)&work->x_fixed = *(HomeLongVec *)&work->prev_x_fixed;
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
void Big_actor04_act_drop(BIG_ACTOR04_WORK *arg) {
    BIG_ACTOR04_WORK *actor = arg;
    LeapWork_8010B4B0 *work = (LeapWork_8010B4B0 *)(&actor->state.own_flags);
    s32 height;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 6;
        actor->accel_y = actor->speed_y = 0x100;
        work->timer = 0x14;
        work->radius = ((u8 **)Big_actor_param_tbl)[actor->kind][(actor->param_row << 4) + 0xA];
        work->groundY = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    case 1:
        if (--work->timer < 0) {
            actor->step = 2;
            actor->anim_no = 7;
            actor->y += 0xC8;
            actor->joint0_y += 0xC8;
            actor->y_fixed = actor->y << 16;
        }
        break;
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speed_y, 0);
        height = actor->y;
        actor->y = (u16)actor->joint0_y + (actor->speed_y >> 4);
        actor->y_fixed = actor->y << 16;
        {
            s32 hit = ((s32 (*)(void *))Obj_map_collide)(actor);

            actor->speed_y += (u16)actor->accel_y;
            if ((hit & 0x1000) || height >= work->groundY) {
                u16 ground = work->groundY;

                actor->step = 3;
                actor->anim_no = 8;
                actor->y = ground;
                actor->y_fixed = ground << 16;
                work->timer = 3;
                ((void (*)(s32, void *))Sound_call2)(0xD3, &actor->x);
            } else {
                actor->y = height;
                actor->y_fixed = height << 16;
                break;
            }
        }
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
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
void Big_actor04_act_jump(BIG_ACTOR04_WORK *work) {
    s32 height;
    BIG_ACTOR04_STATE *part = &work->state;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 0xA;
        work->accel_y = work->speed_y = -0x100;
        work->state.action_timer = 0xA;
        work->state.attack_power = 0;
        work->state.target_y = Obj_ceiling_get(work);
    case 1:
        if (--part->action_timer <= 0) {
            work->step = 2;
            work->anim_no = 0xB;
            work->y -= 0x15E;
            work->joint0_y -= 0x15E;
            work->y_fixed = work->y << 16;
            Sound_call2(0xD1, &work->x);
        }
        break;
    case 2:
        Obj_move_by_heading(work, 0, work->speed_y, 0);
        height = work->y;
        work->y = (u16)work->joint0_y - (work->speed_y >> 4);
        work->y_fixed = work->y << 16;
        {
            s32 flags = Obj_map_collide(work);

            work->speed_y += (u16)work->accel_y;
            if ((flags & 0x2000) || work->state.target_y >= height) {
                work->step = 3;
                work->anim_no = 0xC;
                work->state.action_timer = 0x2D;
                work->y = (u16)work->state.target_y;
                work->y_fixed = work->y << 16;
                Sound_call2(0xD2, &work->x);
            } else {
                work->y = height;
                work->y_fixed = height << 16;
                break;
            }
        }
    case 3:
        if (work->anim_event) {
            Sound_call2(0xD4, &work->x);
        }
        if (--part->action_timer < 0) {
            part->own_flags |= 1;
        }
        break;
    }
}

/* Action 6: hurt on the floor: animations 0xE, 0x10 and 0x13 in turn. With no life left it stops after 0x10.
   Clears work flag 4 so that it cannot be staggered again until it reports done. */
void Big_actor04_act_hurt(BIG_ACTOR04_WORK *actor) {
    W3Timer *timer = (W3Timer *)(&actor->state.own_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0xE;
        timer->time = 3;
        timer->step = 0;
        timer->flags &= 0xFFFB;
    case 1:
        if (--timer->time >= 0) {
            break;
        }
        actor->step = 2;
        actor->anim_no = 0x10;
        timer->time = 0x11;
    case 2:
        if (--timer->time >= 0) {
            break;
        }
        if (actor->life > 0) {
            actor->step = 3;
            actor->anim_no = 0x13;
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
void Big_actor04_act_hurt_fall(BIG_ACTOR04_WORK *arg) {
    BIG_ACTOR04_WORK *work = arg;
    BIG_ACTOR04_STATE *part = &work->state;
    s32 height;
    s32 flags;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 0xF;
        work->accel_y = work->speed_y = 0x100;
        part->action_timer = 3;
        part->attack_power = 0;
        part->own_flags &= 0xFFFB;
        part->target_y = ((s32 (*)(void *))Obj_ground_height_get)(work);
    case 1:
        if (--part->action_timer < 0) {
            work->step = 2;
            work->anim_no = 0x11;
            work->y += 0xC8;
            work->joint0_y += 0xC8;
            work->y_fixed = work->y << 16;
        } else {
            break;
        }
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(work, 0, work->speed_y, 0);
        height = work->y;
        work->y = (u16)work->joint0_y + (work->speed_y >> 4);
        work->y_fixed = work->y << 16;
        flags = ((s32 (*)(void *))Obj_map_collide)(work);
        work->speed_y += (u16)work->accel_y;
        if ((flags & 0x1000) || height >= part->target_y) {
            work->y = (u16)part->target_y;
            work->y_fixed = work->y << 16;
            if (work->life <= 0) {
                part->own_flags |= 5;
                ((void (*)(s32, void *))Sound_call2)(0xD3, &work->x);
                break;
            }
            work->step = 3;
            work->anim_no = 0x10;
            part->action_timer = 0x11;
        } else {
            work->y = height;
            work->y_fixed = height << 16;
            break;
        }
    case 3:
        if (--part->action_timer < 0) {
            work->step = 4;
            work->anim_no = 0x13;
            part->action_timer = 0x13;
        } else {
            break;
        }
    case 4:
        if (--part->action_timer < 0) {
            part->own_flags |= 5;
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
void Big_actor04_act_hurt_toss(BIG_ACTOR04_WORK *arg) {
    BIG_ACTOR04_WORK *actor = arg;
    DropWork_8010BBF4 *work = (DropWork_8010BBF4 *)(&actor->state.own_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0x12;
        work->timer = 9;
        work->count = 0;
        work->flags &= 0xFFFB;
        work->groundY = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    case 1:
        if (--work->timer >= 0) {
            actor->speed_y = 4 - work->timer;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speed_y << 7, 0);
            if (!(((s32 (*)(void *))Obj_map_collide)(actor) & 0x2000)) {
                break;
            }
        }
        actor->step = 2;
        actor->anim_no = 0x11;
        actor->accel_y = actor->speed_y = 0x100;
    case 2: {
        s32 hit;

        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speed_y, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->speed_y += (u16)actor->accel_y;
        if (!(hit & 0x1000) && actor->y < work->groundY) {
            break;
        }
        actor->y = work->groundY;
        actor->y_fixed = actor->y << 16;
        if (actor->life <= 0) {
            actor->joint0_y = (u16)actor->y;
            work->flags |= 5;
            ((void (*)(s32, void *))Sound_call2)(0xD3, &actor->x);
            break;
        }
        actor->step = 3;
        actor->anim_no = 0x10;
        work->timer = 0x11;
    }
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 4;
        actor->anim_no = 0x13;
        work->timer = 0x13;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 5;
        }
        break;
    }
}

/* Action 9: turns to face the player over 16 frames, then reports done. */
void Big_actor04_act_turn(BIG_ACTOR04_WORK *work) {
    BIG_ACTOR04_STATE *state = &work->state;
    u8 *player = Player_work;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 4;
        work->turn_rate = Vec_turn_step(&work->x, player + 0x14, work->heading, 0x800) >> 4;
        work->state.action_timer = 0x10;
        work->state.attack_power = 0;
    case 1:
        if (--state->action_timer <= 0) {
            state->own_flags |= 1;
        }
        work->heading = ((u16)work->heading + (u16)work->turn_rate) & 0xFFF;
        if (work->anim_event != 0) {
            Sound_call2(0xD5, &work->x);
        }
        break;
    }
}

/* Action 10: a hop on the floor that turns toward the player on the way (no forward speed), then 13 frames
   after landing reports done. */
void Big_actor04_act_hop_turn(BIG_ACTOR04_WORK *actor) {
    BIG_ACTOR04_STATE *st = &actor->state;
    u8 *player = Player_work;
    u16 height;
    u8 *pos;

    switch (actor->step) {
    case 0:
        pos = &actor->x;
        actor->step = 1;
        actor->anim_no = 7;
        actor->turn_rate = Vec_turn_step(pos, player + 0x14, actor->heading, 0x800) >> 4;
        actor->speed_y = -0x200;
        actor->accel_y = 0x40;
        actor->state.action_timer = 0x10;
        actor->state.attack_power = 0;
        Sound_call2(0xD1, pos);
        actor->state.target_y = Obj_ground_height_get(actor);
    case 1:
        actor->heading = ((u16)actor->heading + (u16)actor->turn_rate) & 0xFFF;
        Obj_move_by_heading(actor, 0, actor->speed_y, 0);
        actor->speed_y += (u16)actor->accel_y;
        if (!(Obj_map_collide(actor) & 0x1000) && actor->y < st->target_y) {
            break;
        }
        height = (u16)st->target_y;
        actor->step = 2;
        actor->anim_no = 8;
        actor->y = height;
        actor->y_fixed = height << 16;
        st->action_timer = 0xD;
        Sound_call2(0xD3, &actor->x);
    case 2:
        if (--st->action_timer < 0) {
            st->own_flags |= 1;
        }
        break;
    }
}

#include "stage_walk_box.h"

extern WalkBox Big_actor04_return_box;
extern WalkPoint Big_actor04_return_point;

/* Action 11: goes back into its area: turns toward the middle of a box for 16 frames, walks until it is inside the
   box or 300 frames pass, then reports done and clears work flag 0x40. */
void Big_actor04_act_return(BIG_ACTOR04_WORK *actor) {
    BIG_ACTOR04_STATE *sub = &actor->state.own_flags;
    u32 dx;
    u32 dz;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        Big_actor04_return_point.x = Big_actor04_return_box.x + (Big_actor04_return_box.width >> 1);
        Big_actor04_return_point.y = 0;
        Big_actor04_return_point.z = Big_actor04_return_box.z + (Big_actor04_return_box.depth >> 1);
        actor->state.action_timer = 0x10;
        actor->state.attack_power = 0;
        actor->state.own_flags &= 0xFFFB;
    case 1:
        if ((s16)--sub->action_timer >= 0) {
            actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Big_actor04_return_point, actor->heading, 0x80)) & 0xFFF;
            break;
        }
        actor->step = 2;
        actor->anim_no = 3;
        sub->attack_power = 0;
        sub->action_timer = 0x12C;
    case 2:
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Big_actor04_return_point, actor->heading, 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x70, 0, 0);
        Obj_map_collide(actor);
        if (actor->anim_event != 0) {
            Sound_call2(0xD5, &actor->x);
        }
        dx = actor->x - Big_actor04_return_box.x;
        dz = actor->z - Big_actor04_return_box.z;
        if ((s16)--sub->action_timer < 0 || (dx < Big_actor04_return_box.width && dz < Big_actor04_return_box.depth)) {
            sub->own_flags = (sub->own_flags | 5) & 0xFFBF;
        }
        break;
    }
}

extern u8 Big_actor04_patrol_weight_tbl[];

/* Picks the next patrol move with the random number and a table of four weights: walk straight, walk turning one
   way or the other (action 2), or wait (action 1). */
s32 Big_actor04_patrol_pick(BIG_ACTOR04_WORK *work) {
    u8 *chance = Big_actor04_patrol_weight_tbl;
    s16 sum = 0;
    s16 i;
    s32 roll = work->state.random_value & 0xF;

    for (i = 0; i < 4; i++, chance++) {
        sum += *chance;
        if (roll < sum) {
            break;
        }
    }
    work->act = 2;
    switch (i) {
    case 0:
        work->turn_rate = 0;
        break;
    case 1:
        work->turn_rate = 6;
        break;
    case 2:
        work->turn_rate = -6;
        break;
    default:
        work->act = 1;
        break;
    }
    return 1;
}

#define actor ((Actor_8010C35C *)arg)
/* Takes this frame's damage. Only hits with a bit of 0x38000000 take life, others make the deflect sound. While
   work flag 4 is set damage piles up, and at 16 times byte 9 of the parameter row (at once on death) the actor is
   staggered: hurt action 6 on the floor or 7 on the ceiling. Staggered between the two it blows up and drops its
   pickups even with life left. */
s32 Big_actor04_damage_take(void *arg) {
    typedef struct { s16 x, y, z, w; } Vec_8010C35C;
    typedef struct { u8 pad0[9]; u8 limit; u8 padA[6]; } Level_8010C35C;
    typedef struct { u16 flags; u8 pad2[8]; s16 total; u8 padC[8]; u32 damage; } Work_8010C35C;
    typedef struct {
        u8 pad0[2];
        u8 type;
        u8 pad3[6];
        u8 routine;
        u16 step;
        u8 padC;
        s8 level;
        u8 padE[6];
        Vec_8010C35C pos;
        u8 pad1C[0x52];
        s16 life;
        u8 pad70[0x42];
        s16 lastLife;
        u8 padB4[0xAA];
        u16 color;
        u8 pad160[0x380];
        Work_8010C35C work;
    } Actor_8010C35C;
    typedef struct { u8 flags; u8 pad1; u8 type; u8 kind; u8 pad4[0x34]; Vec_8010C35C pos; } Effect_8010C35C;
    Work_8010C35C *work = &actor->work;
    Effect_8010C35C *effect;
    s32 damage;

    damage = work->damage & 0xFFFFFF;
    if (damage != 0) {
        if (work->damage & 0x38000000) {
            actor->lastLife = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 4;
                damage = (*(Level_8010C35C ***)&Big_actor_param_tbl)[actor->type][actor->level].limit << 4;
            }
            if (work->flags & 4) {
                work->total += damage;
                if (work->total < (*(Level_8010C35C ***)&Big_actor_param_tbl)[actor->type][actor->level].limit << 4) {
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
                            effect = ((Effect_8010C35C *(*)(void))Effect_alloc)();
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
                if (work->total >= (*(Level_8010C35C ***)&Big_actor_param_tbl)[actor->type][actor->level].limit << 4) {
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

extern u8 *Big_actor05_r1_face_a_tbl[];

extern ScriptState Big_actor05_r1_face_a_state;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Starts script `index` of the first texture animation (model part 0x10): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r1_face_a_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r1_face_a_state.entry = Big_actor05_r1_face_a_tbl[index];
    Big_actor05_r1_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r1_face_a_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, value);
}

extern u8 *Big_actor05_r1_face_b_tbl[];

extern ScriptState Big_actor05_r1_face_b_state;

/* Starts script `index` of the second texture animation (model part 0x12): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r1_face_b_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r1_face_b_state.entry = Big_actor05_r1_face_b_tbl[index];
    Big_actor05_r1_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r1_face_b_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, value);
}

/* Steps the two texture animations (model parts 0x10 and 0x12). An entry is four bytes: a cell and the frames to
   stay on it. When they are over the next entry's cell is shown. A count of 0 stays for good; a negative count
   goes back that many entries, without showing the cell gone back to.
   It is typed s32 without a return because a caller passes its result on. */
s32 Big_actor05_r1_face_step(OBJ_WORK *actor) {
    s16 *timer;
    u8 *entry;
    s16 frames;

    frames = ((FACE_PICTURE_STEP *)Big_actor05_r1_face_a_state.entry)->frames;
    if (frames <= 0) {
        Big_actor05_r1_face_a_state.entry += frames * 4;
        Big_actor05_r1_face_a_state.frame = 0;
    }
    timer = &Big_actor05_r1_face_a_state.frame;
    (*timer)++;
    entry = Big_actor05_r1_face_a_state.entry;
    if (*timer == ((FACE_PICTURE_STEP *)entry)->frames) {
        Big_actor05_r1_face_a_state.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
    frames = ((FACE_PICTURE_STEP *)Big_actor05_r1_face_b_state.entry)->frames;
    if (frames <= 0) {
        Big_actor05_r1_face_b_state.entry += frames * 4;
        Big_actor05_r1_face_b_state.frame = 0;
    }
    timer = &Big_actor05_r1_face_b_state.frame;
    (*timer)++;
    entry = Big_actor05_r1_face_b_state.entry;
    if (*timer == ((FACE_PICTURE_STEP *)entry)->frames) {
        Big_actor05_r1_face_b_state.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
}

#include "stage_cue_entry.h"
s32 Big_actor05_r1_face_step(OBJ_WORK *);
extern u16 Scene_shot;
extern s32 Scene_part_time;
extern CueEntry *Big_actor05_r1_face_a_cue;
extern CueEntry *Big_actor05_r1_face_b_cue;
extern u8 Scene_work[];
/* Starts the texture animations on cue: each of two cue lists holds (shot and part, frames into the part, script
   number) and ends with shot 0xFF. Then steps both animations. */
void Big_actor05_r1_face_cue_run(BIG_ACTOR05_R1_WORK *arg) {
    u8 *actor = arg;
    SCENE_WORK *scene = Scene_work;

    if (*(u8 *) &Big_actor05_r1_face_a_cue->scene != 0xFF && Big_actor05_r1_face_a_cue->scene == Scene_shot && Big_actor05_r1_face_a_cue->time == Scene_part_time) {
        Big_actor05_r1_face_a_set(actor, Big_actor05_r1_face_a_cue->index);
        Big_actor05_r1_face_a_cue++;
    }
    if (*(u8 *) &Big_actor05_r1_face_b_cue->scene != 0xFF && Big_actor05_r1_face_b_cue->scene == *(u16 *)&scene->shot &&
        Big_actor05_r1_face_b_cue->time == scene->part_time) {
        Big_actor05_r1_face_b_set(actor, Big_actor05_r1_face_b_cue->index);
        Big_actor05_r1_face_b_cue++;
    }
    return Big_actor05_r1_face_step(actor);
}

extern CueEntry Big_actor05_r1_face_a_cue_tbl;
extern CueEntry Big_actor05_r1_face_b_cue_tbl;

/* Init (mode 0): model, scale 0x200, no body box, a fixed heading, animation 0, and the two cue lists of the
   texture animations. Goes on to mode 1. */
void Big_actor05_r1_init(OBJ_WORK *arg) {
    OBJ_WORK *actor = arg;

    actor->flags |= 2;
    Obj_model_set(actor, 0);
    actor->scale_x = actor->scale_y = actor->scale_z = 0x200;
    actor->anim_no = 0;
    actor->body_box = 0;
    actor->heading = 0x8A5;
    Obj_anim_set(actor, actor->anim_no, 0);
    Big_actor05_r1_face_a_cue = &Big_actor05_r1_face_a_cue_tbl;
    Big_actor05_r1_face_b_cue = &Big_actor05_r1_face_b_cue_tbl;
    actor->mode++;
}

/* Action 0: starts animation 0 and stays. */
void Big_actor05_r1_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0;
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

/* Action 1, step 0: starts animation 0x10 and clears byte 0xE. */
void Big_actor05_r1_act1_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x10U;
    actor->xE = 0;
    Obj_anim_set(actor, (s32) actor->anim_no, 0);
    actor->step++;
}

extern void *Scene_actor_slot3;

/* Action 1, step 1: at pose frame 0x32 puts the actor in scene slot 3 into action 1; at pose frame 0x3D goes on. */
void Big_actor05_r1_act1_step1(BIG_ACTOR05_R1_WORK *actor) {
    if (*actor->anim_step == 0x32) {
        ((OBJ_WORK *)Scene_actor_slot3)->act = 1;
        ((OBJ_WORK *)Scene_actor_slot3)->step = 0;
    }
    if (*actor->anim_step == 0x3D) {
        actor->step++;
    }
}

/* Action 1, step 2: waits for pose frame 0x3D. */
void Big_actor05_r1_act1_step2(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x3D) {
        actor->step++;
    }
}

/* Action 1, step 3: starts animation 0x11 and sets byte 0xE to 1. */
void Big_actor05_r1_act1_step3(OBJ_WORK *actor) {
    actor->anim_no = 0x11U;
    actor->xE = 1;
    Obj_anim_set(actor, (s32) actor->anim_no, 0);
    actor->step++;
}

/* Action 1, step 4: at pose frame 0x17 sets byte 0xC to 30; the play routine holds the animation while it is not 0. */
void Big_actor05_r1_act1_step4(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x17) {
        actor->xC = 0x1E;
        actor->step++;
    }
}

/* Counts byte 0xC down and goes to the next step when it reaches 0. */
void Big_actor05_r1_act1_step5(OBJ_WORK *actor) {
    u8 count;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        actor->step++;
    }
}

/* Action 1, step 6: moves along +Z (0x15D17 a frame, 16.16) until pose frame 0x2C. */
void Big_actor05_r1_act1_step6(OBJ_WORK *actor) {
    actor->z_fixed += 0x15D17;
    if (*actor->anim_step == 0x2C) {
        actor->step++;
    }
}

/* Action 1, step 7: at pose frame 0x3D starts animation 0x12 and sets byte 0xE to 2. */
void Big_actor05_r1_act1_step7(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x3D) {
        actor->anim_no = 0x12U;
        actor->xE = 2;
        Obj_anim_set(actor, (s32) actor->anim_no, 0);
        actor->step++;
    }
}

/* Action 1, step 8: at pose frame 0x20 starts a 30 frame count in byte 0xD. */
void Big_actor05_r1_act1_step8(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x20) {
        actor->xD = 0x1E;
        actor->step++;
    }
}

/* Action 1, step 9: when the count in byte 0xD ends, puts the actor in scene slot 3 back into action 0 and starts
   animation 0x13. */
void Big_actor05_r1_act1_step9(BIG_ACTOR05_R1_WORK *actor) {
    u8 count;

    count = actor->xD - 1;
    actor->xD = count;
    if ((count << 0x18) == 0) {
        ((OBJ_WORK *)Scene_actor_slot3)->act = 0;
        ((OBJ_WORK *)Scene_actor_slot3)->step = 0;
        actor->anim_no = 0x13;
        Obj_anim_set(actor, 0x13, 0);
        actor->step++;
    }
}

/* Action 1, step 10: at pose frame 0x2D starts animation 0x14. */
void Big_actor05_r1_act1_step10(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x2D) {
        actor->anim_no = 0x14;
        Obj_anim_set(actor, 0x14, 0);
        actor->step++;
    }
}

/* Action 1, step 11: moves along +Z (3 units a frame) until pose frame 0x3B. */
void Big_actor05_r1_act1_step11(OBJ_WORK *actor) {
    actor->z_fixed += 0x30000;
    if (*actor->anim_step == 0x3B) {
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r1_act1_step12(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r1_act1(OBJ_WORK *work) {
    Big_actor05_r1_act1_step_tbl[work->step](work);
}

/* Action 2, step 0: starts animation 0x15. */
void Big_actor05_r1_act_walk_start(OBJ_WORK *actor) {
    actor->anim_no = 0x15;
    Obj_anim_set(actor, 0x15, 0);
    actor->step++;
}

/* Action 2, step 1: moves along +Z, 5 units a frame. */
void Big_actor05_r1_act_walk_move(OBJ_WORK *actor) {
    actor->z_fixed += 0x50000;
}

void Sound_call(s32, s32, s32);
extern s32 (*Big_actor05_r1_walk_step_tbl[])();

/* Action 2: runs its step, and plays sound 0x90 on each frame that shows pose frame 2 or 0x16. */
void Big_actor05_r1_act_walk(OBJ_WORK *actor) {
    u8 pose;

    Big_actor05_r1_walk_step_tbl[actor->step]();
    pose = *actor->anim_step;
    if ((pose == 2) || (pose == 0x16)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Starts animation 0x16 once and stays. */
void Big_actor05_r1_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x16;
        Obj_anim_set(actor, 0x16, 0);
        actor->step++;
    }
}

/* Action 4, first step: starts animation 0x17 and changes the mesh of parts 4 and 7 to 0x14 and 0x15. */
void Big_actor05_r1_act4_init(BIG_ACTOR05_R1_WORK *actor) {
    actor->anim_no = 0x17;
    Obj_anim_set(actor, 0x17, 0);
    actor->part4_mesh = 0x14;
    actor->part7_mesh = 0x15;
    actor->step++;
}

extern void *Scene_actor_slot1;
extern void *Scene_actor_slot15;
extern void *Scene_actor_slot16;

/* Action 4, later: at pose frame 0x78 puts the actors in scene slots 1 and 15 into action 1 and frees the effect
   in slot 16; at pose frame 0x7F starts animation 0x18. */
void Big_actor05_r1_act4_run(BIG_ACTOR05_R1_WORK *actor) {
    if (*actor->anim_step == 0x78) {
        ((OBJ_WORK *)Scene_actor_slot1)->act = 1;
        ((OBJ_WORK *)Scene_actor_slot15)->act = 1;
        Effect_free(Scene_actor_slot16);
    }
    if (*actor->anim_step == 0x7F) {
        actor->anim_no = 0x18;
        Obj_anim_set(actor, 0x18, 0);
    }
}

void Big_actor05_r1_act4_init(BIG_ACTOR05_R1_WORK *work);
void Big_actor05_r1_act4_run(BIG_ACTOR05_R1_WORK *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor05_r1_act4(OBJ_WORK *work) {
    if (work->step == 0) {
        Big_actor05_r1_act4_init(work);
    } else {
        Big_actor05_r1_act4_run(work);
    }
}

/* Action 5: starts animation 0x19 and puts the actor in scene slot 1 into action 2. */
void Big_actor05_r1_act5(BIG_ACTOR05_R1_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x19;
        Obj_anim_set(actor, 0x19, 0);
        ((OBJ_WORK *)Scene_actor_slot1)->act = 2;
        actor->step++;
    }
}

/* Action 6, step 0: starts animation 0x30. */
void Big_actor05_r1_act6_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x30;
    Obj_anim_set(actor, 0x30, 0);
    actor->step++;
}

/* Action 6, step 1: at pose frame 0x26 starts animation 0x22 and a 47 frame count in byte 0xD. */
void Big_actor05_r1_act6_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x26) {
        actor->anim_no = 0x22;
        Obj_anim_set(actor, 0x22, 0);
        actor->xD = 0x2F;
        actor->step++;
    }
}

/* Action 6, step 2: moves along -X (about 1.7 units a frame) until the count in byte 0xD ends. */
void Big_actor05_r1_act6_step2(OBJ_WORK *actor) {
    u8 count;

    count = actor->xD - 1;
    actor->xD = count;
    if ((count << 0x18) == 0) {
        actor->step++;
    }
    actor->x_fixed += 0xFFFE4C42;
}

/* Does nothing. */
void Big_actor05_r1_act6_step3(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r1_act6(OBJ_WORK *work) {
    Big_actor05_r1_act6_step_tbl[work->step](work);
}

/* Action 7, step 0: starts animation 0x1A. */
void Big_actor05_r1_act7_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x1a;
    Obj_anim_set(actor, 0x1a, 0);
    actor->step++;
}

/* Action 7, step 1: moves along -Z (about 7 units a frame) until pose frame 0x15. */
void Big_actor05_r1_act7_step1(OBJ_WORK *actor) {
    actor->z_fixed += 0xfff8db6e;
    if (*actor->anim_step == 0x15) {
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r1_act7_step2(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r1_act7(OBJ_WORK *work) {
    Big_actor05_r1_act7_step_tbl[work->step](work);
}

/* Action 8: starts animation 0x1B once and stays. */
void Big_actor05_r1_act8(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x1b;
        Obj_anim_set(actor, 0x1b, 0);
        actor->step++;
    }
}

/* Action 9, step 0: starts animation 0x1C. */
void Big_actor05_r1_act9_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x1c;
    Obj_anim_set(actor, 0x1c, 0);
    actor->step++;
}

/* Action 9, step 1: waits for pose frame 9. */
void Big_actor05_r1_act9_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x9) {
        actor->step++;
    }
}

/* Action 9, step 2: moves along -X (2.5 units a frame) until pose frame 0x20; that last frame does not move. */
void Big_actor05_r1_act9_step2(OBJ_WORK *actor) {
    s32 x;

    x = actor->x_fixed;
    actor->x_fixed = (s32) (x + 0xFFFD8000);
    if (*actor->anim_step == 0x20) {
        actor->x_fixed = x;
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r1_act9_step3(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r1_act9(OBJ_WORK *work) {
    Big_actor05_r1_act9_step_tbl[work->step](work);
}

/* Action 10, step 0: starts animation 0x1D. */
void Big_actor05_r1_act10_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x1d;
    Obj_anim_set(actor, 0x1d, 0);
    actor->step++;
}

/* Action 10, step 1: waits for pose frame 8. */
void Big_actor05_r1_act10_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x8) {
        actor->step++;
    }
}

/* Action 10, step 2: moves along -Z (9 units a frame) until pose frame 0xD. */
void Big_actor05_r1_act10_step2(OBJ_WORK *actor) {
    actor->z_fixed += 0xfff70000;
    if (*actor->anim_step == 0xd) {
        actor->step++;
    }
}

/* Action 10, step 3: moves along -Z (9 units a frame) and downward (+Y, 7.2) until pose frame 0x26. */
void Big_actor05_r1_act10_step3(OBJ_WORK *actor) {
    actor->z_fixed += 0xFFF70000;
    actor->y_fixed += 0x73333;
    if (*actor->anim_step == 0x26) {
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r1_act10_step4(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r1_act10(OBJ_WORK *work) {
    Big_actor05_r1_act10_step_tbl[work->step](work);
}

/* Action 11, step 0: starts animation 0x1E and puts the actor in scene slot 1 into action 3. */
void Big_actor05_r1_act11_step0(BIG_ACTOR05_R1_WORK *actor) {
    actor->anim_no = 0x1E;
    Obj_anim_set(actor, 0x1E, 0);
    actor->step++;
    ((OBJ_WORK *)Scene_actor_slot1)->act = 3;
}

/* Action 11, step 1: moves along -Z, 32 units a frame. */
void Big_actor05_r1_act11_step1(OBJ_WORK *actor) {
    actor->z_fixed += 0xffe00000;
}

void Sound_call(s32, s32, s32);
extern s32 (*Big_actor05_r1_act11_step_tbl[])();

/* Action 11: runs its step, and plays sound 0x91 on each frame that shows pose frame 3 or 0xB. */
void Big_actor05_r1_act11(OBJ_WORK *actor) {
    u8 pose;

    Big_actor05_r1_act11_step_tbl[actor->step]();
    pose = *actor->anim_step;
    if ((pose == 3) || (pose == 0xb)) {
        Sound_call(0x91, 0, 0x64);
    }
}

/* Action 12, step 0: starts animation 0x1F. */
void Big_actor05_r1_act12_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x1f;
    Obj_anim_set(actor, 0x1f, 0);
    actor->step++;
}

/* Action 12, step 1: moves along -Z (32.5 units a frame) until pose frame 0x28. */
void Big_actor05_r1_act12_step1(OBJ_WORK *actor) {
    actor->z_fixed += 0xffdf8000;
    if (*actor->anim_step == 0x28) {
        actor->step++;
    }
}

/* Action 12, step 2: moves along -Z (20 units a frame) until pose frame 0x3C. */
void Big_actor05_r1_act12_step2(OBJ_WORK *actor) {
    actor->z_fixed += 0xffec0000;
    if (*actor->anim_step == 0x3c) {
        actor->step++;
    }
}

/* Action 12, step 3: waits for pose frame 0x3F. */
void Big_actor05_r1_act12_step3(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x3f) {
        actor->step++;
    }
}

/* Action 12, step 4: starts animation 0x20. */
void Big_actor05_r1_act12_step4(OBJ_WORK *actor) {
    actor->anim_no = 0x20;
    Obj_anim_set(actor, 0x20, 0);
    actor->step++;
}

/* Does nothing. */
void Big_actor05_r1_act12_step5(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r1_act12(OBJ_WORK *work) {
    Big_actor05_r1_act12_step_tbl[work->step](work);
}

extern void (*Big_actor05_r1_act_tbl[])(void *);

/* Mode 1: runs the action (byte 9), rounds the 16.16 position into 0x14, steps the animation unless byte 0xC holds
   it, and queues the shadow. */
void Big_actor05_r1_play(actor)
    UpdateActor *actor;
{
    Big_actor05_r1_act_tbl[actor->step](actor);
    Vec_fixed_to_short((u8 *)actor + 0x1C, (u8 *)actor + 0x14);
    if (*(s8 *)((u8 *)actor + 0xC) == 0) {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
}

void Big_actor05_r1_face_cue_run(BIG_ACTOR05_R1_WORK *);
void Big_actor05_r1_init(OBJ_WORK *);
void Big_actor05_r1_play();
extern u16 Player_pos;
extern u16 Player_pos_y;
extern u16 Player_pos_z;
extern u16 Player_prev_pos;
extern u16 Player_prev_pos_y;
extern u16 Player_prev_pos_z;

/* Entry, once a frame: in mode 0 runs the init, later the play routine and the texture animation cues. The player
   record follows this actor: its position before the frame goes to player+0x2C, the new one to Player_pos. */
void Big_actor05_r1_main(OBJ_WORK *actor) {
    Player_prev_pos = (u16)actor->x;
    Player_prev_pos_y = *(u16 *)&actor->y;
    Player_prev_pos_z = *(u16 *)&actor->z;
    if (actor->mode != 0) {
        Big_actor05_r1_play();
        Big_actor05_r1_face_cue_run(actor);
    } else {
        Big_actor05_r1_init(actor);
    }
    Player_pos = (u16)actor->x;
    Player_pos_y = *(u16 *)&actor->y;
    Player_pos_z = *(u16 *)&actor->z;
}

extern u8 *Big_actor05_r2_face_a_tbl[];

extern ScriptState Big_actor05_r2_face_a_state;

/* Starts script `index` of the first texture animation (model part 0x10): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r2_face_a_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r2_face_a_state.entry = Big_actor05_r2_face_a_tbl[index];
    Big_actor05_r2_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r2_face_a_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, value);
}

extern u8 *Big_actor05_r2_face_b_tbl[];

extern ScriptState Big_actor05_r2_face_b_state;

/* Starts script `index` of the second texture animation (model part 0x12): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r2_face_b_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r2_face_b_state.entry = Big_actor05_r2_face_b_tbl[index];
    Big_actor05_r2_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r2_face_b_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, value);
}

/* Runs the two texture animations on the model: counts the frames of the current 4-byte step, then takes the
 * next one (a duration of 0 or less loops back) and copies its cell to model part 0x110010 or 0x130012. */
s32 Big_actor05_r2_face_step(OBJ_WORK *arg) {
    OBJ_WORK *actor = arg;

    if (++Big_actor05_r2_face_a_state.frame == ((FACE_PICTURE_STEP *)Big_actor05_r2_face_a_state.entry)->frames) {
        Big_actor05_r2_face_a_state.entry += 4;
        if (((FACE_PICTURE_STEP *)Big_actor05_r2_face_a_state.entry)->frames <= 0) {
            Big_actor05_r2_face_a_state.entry += ((FACE_PICTURE_STEP *)Big_actor05_r2_face_a_state.entry)->frames * 4;
        }
        Big_actor05_r2_face_a_state.frame = 0;
        Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(*Big_actor05_r2_face_a_state.entry, 0x2A, 0x33, 6));
    }
    if (++Big_actor05_r2_face_b_state.frame == ((FACE_PICTURE_STEP *)Big_actor05_r2_face_b_state.entry)->frames) {
        Big_actor05_r2_face_b_state.entry += 4;
        if (((FACE_PICTURE_STEP *)Big_actor05_r2_face_b_state.entry)->frames <= 0) {
            Big_actor05_r2_face_b_state.entry += ((FACE_PICTURE_STEP *)Big_actor05_r2_face_b_state.entry)->frames * 4;
        }
        Big_actor05_r2_face_b_state.frame = 0;
        Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(*Big_actor05_r2_face_b_state.entry, 0x2A, 0x33, 6));
    }
}

s32 Big_actor05_r2_face_step(OBJ_WORK *);
extern CueEntry *Big_actor05_r2_face_a_cue;
extern CueEntry *Big_actor05_r2_face_b_cue;
/* Starts the texture animations on cue: each of two cue lists holds (shot and part, frames into the part, script
   number) and ends with shot 0xFF. Then steps both animations. */
void Big_actor05_r2_face_cue_run(OBJ_WORK *arg) {
    u8 *actor = arg;
    SCENE_WORK *scene = Scene_work;

    if (*(u8 *) &Big_actor05_r2_face_a_cue->scene != 0xFF && Big_actor05_r2_face_a_cue->scene == Scene_shot && Big_actor05_r2_face_a_cue->time == Scene_part_time) {
        Big_actor05_r2_face_a_set(actor, Big_actor05_r2_face_a_cue->index);
        Big_actor05_r2_face_a_cue++;
    }
    if (*(u8 *) &Big_actor05_r2_face_b_cue->scene != 0xFF && Big_actor05_r2_face_b_cue->scene == *(u16 *)&scene->shot &&
        Big_actor05_r2_face_b_cue->time == scene->part_time) {
        Big_actor05_r2_face_b_set(actor, Big_actor05_r2_face_b_cue->index);
        Big_actor05_r2_face_b_cue++;
    }
    return Big_actor05_r2_face_step(actor);
}

extern u8 Big_actor05_r2_face_a_cue_tbl[];
extern u8 Big_actor05_r2_face_b_cue_tbl[];
#define W4ARG ((u8 *)arg)
/* Mode 0 (init): model, animation 0, scale 0x200 on each axis, colour 0x2108 (brightened later), no body box,
 * and the start of the two cue lists that drive the texture animations. Goes to mode 1. */
void Big_actor05_r2_init(void *arg) {
    W4ARG[0] |= 2;
    Obj_model_set(W4ARG, 0);
    W4ARG[0xAC] = 0;
    Obj_anim_set(W4ARG, 0, 0);
    ((OBJ_WORK *)W4ARG)->scale_x = ((OBJ_WORK *)W4ARG)->scale_y = ((OBJ_WORK *)W4ARG)->scale_z = 0x200;
    Big_actor05_r2_face_a_cue = (CueEntry *)Big_actor05_r2_face_a_cue_tbl;
    Big_actor05_r2_face_b_cue = (CueEntry *)Big_actor05_r2_face_b_cue_tbl;
    ((OBJ_WORK *)W4ARG)->color = 0x2108;
    *(s32 *)&((OBJ_WORK *)W4ARG)->body_box = 0;
    W4ARG[8]++;
}

/* Holds still: only writes the rounded position from the 16.16 one. */
void Big_actor05_r2_act0(s32 object) {
    Vec_fixed_to_short(object + 0x1C, object + 0x14);
}

/* Action 1, step 0: starts animation 2 (the walk), rounds the position and goes to step 1. */
void Big_actor05_r2_act_walk_start(OBJ_WORK *actor) {
    actor->anim_no = 2U;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_set(actor, (s32) actor->anim_no, 0);
    actor->step++;
}

/* Action 1, step 1: moves forward by 0x50 each frame. */
void Big_actor05_r2_act_walk_move(void *actor) {
    Obj_move_by_heading(actor, 0x50, 0, 0);
}

void Sound_call(s32, s32, s32);
extern s32 (*Big_actor05_r2_walk_step_tbl[])();

/* Action 1: walks forward (step by byte 0xA) and plays sound 0x90 when the animation shows pose 6 or 0x16. */
void Big_actor05_r2_act_walk(OBJ_WORK *actor) {
    u8 pose;

    Big_actor05_r2_walk_step_tbl[actor->step]();
    pose = *actor->anim_step;
    if ((pose == 6) || (pose == 0x16)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Action 2, step 0: starts animation 0x12, rounds the position and goes to step 1. */
void Big_actor05_r2_act2_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x12U;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_set(actor, (s32) actor->anim_no, 0);
    actor->step++;
}

/* Action 2, step 1: when the animation reaches pose 5, goes back to animation 0 and moves to step 2. */
void Big_actor05_r2_act2_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 5) {
        actor->anim_no = 0;
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

/* Does nothing. */
void Big_actor05_r2_act2_step2(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r2_act2(OBJ_WORK *work) {
    Big_actor05_r2_act2_step_tbl[work->step](work);
}

/* Action 3, step 0: starts animation 0x13 and goes to step 1. */
void Big_actor05_r2_act3_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x13;
    Obj_anim_set(actor, 0x13, 0);
    actor->step++;
}

/* Action 3, step 1: at pose 0x59 starts animation 0x14, writes 9 and 5 to bytes 0xE and 0xF (use not seen
 * here) and goes to step 2. */
void Big_actor05_r2_act3_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x59) {
        actor->anim_no = 0x14;
        Obj_anim_set(actor, 0x14, 0);
        actor->xE = 9;
        actor->xF = 5;
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor05_r2_act3_step2(void) {
}

extern s32 (*Big_actor05_r2_act3_step_tbl[])();

/* Runs the routine for byte 0xA, then rounds the 16.16 position into the s16 one. */
void Big_actor05_r2_act3(OBJ_WORK *actor) {
    Big_actor05_r2_act3_step_tbl[actor->step]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

/* Action 4: starts animation 0x15 once and lets it run. */
void Big_actor05_r2_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x15;
        Obj_anim_set(actor, 0x15, 0);
        actor->step++;
    }
}

/* Starts animation 0x16 once and stays. */
void Big_actor05_r2_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x16;
        Obj_anim_set(actor, 0x16, 0);
        actor->step++;
    }
}

/* Action 6: starts animation 0x17 once and lets it run. */
void Big_actor05_r2_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x17;
        Obj_anim_set(actor, 0x17, 0);
        actor->step++;
    }
}

void Sound_call(s32, s32, s32);
void Obj_move_by_heading(void *, s32, s32, s32);

/* Action 7: starts animation 0x18 once, then moves backward by 0x17 each frame and plays sound 0x90 at
 * pose 2 or 0x25. */
void Big_actor05_r2_act_back_away(OBJ_WORK *actor) {
    u8 pose;

    if (actor->step == 0) {
        actor->anim_no = 0x18;
        Obj_anim_set(actor, 0x18, 0);
        actor->step++;
    }
    Obj_move_by_heading(actor, -0x17, 0, 0);
    pose = *actor->anim_step;
    if ((pose == 2) || (pose == 0x25)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Action 8, step 0: starts animation 0x19, rounds the position and goes to step 1. */
void Big_actor05_r2_act8_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x19;
    Obj_anim_set(actor, 0x19, 0);
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    actor->step++;
}

/* Action 8, step 1: moves backward by 0x17 and goes to step 2 when the animation reaches pose 0x1A. */
void Big_actor05_r2_act8_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x1A) {
        actor->step++;
    }
    Obj_move_by_heading(actor, -0x17, 0, 0);
}

/* Holds still: only writes the rounded position from the 16.16 one. */
void Big_actor05_r2_act8_step2(s32 object) {
    Vec_fixed_to_short(object + 0x1C, object + 0x14);
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r2_act8(OBJ_WORK *work) {
    Big_actor05_r2_act8_step_tbl[work->step](work);
}

/* Action 9: starts animation 0x1C once and lets it run. */
void Big_actor05_r2_act9(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->anim_no = 0x1c;
        Obj_anim_set(actor, 0x1c, 0);
        actor->step++;
    }
}

/* Action 10, step 0: starts animation 0x1A and sets byte 0xC to 0x2C, which holds the pose while the next
 * step counts it down. */
void Big_actor05_r2_act10_step0(OBJ_WORK *actor) {
    actor->anim_no = 0x1A;
    Obj_anim_set(actor, 0x1A, 0);
    actor->xC = 0x2C;
    actor->step++;
}

/* Counts byte 0xC down and goes to the next step when it reaches 0. */
void Big_actor05_r2_act10_step1(OBJ_WORK *actor) {
    u8 count;

    count = actor->xC - 1;
    actor->xC = count;
    if ((count << 0x18) == 0) {
        actor->step++;
    }
}

/* Action 10, step 2: waits for the animation to reach pose 0xF. */
void Big_actor05_r2_act10_step2(OBJ_WORK *actor) {
    if (*actor->anim_step == 0xf) {
        actor->step++;
    }
}

/* Action 10, step 3: moves by -20 a frame in Z; at pose 0x1A adds 48 to Y once (Y grows downward) and goes
 * to step 4. */
void Big_actor05_r2_act10_step3(OBJ_WORK *actor) {
    actor->z_fixed += 0xFFEC0000;
    if (*actor->anim_step == 0x1A) {
        actor->y_fixed += 0x300000;
        actor->step++;
    }
}

/* Action 10, step 4: adds 48 to Y every frame (Y grows downward). */
void Big_actor05_r2_act10_step4(OBJ_WORK *actor) {
    actor->y_fixed += 0x300000;
}

extern s32 (*Big_actor05_r2_act10_step_tbl[])();

/* Runs the routine for byte 0xA, then rounds the 16.16 position into the s16 one. */
void Big_actor05_r2_act10(OBJ_WORK *actor) {
    Big_actor05_r2_act10_step_tbl[actor->step]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

/* Action 11: puts the actor at a fixed point with animation 0x1B on the first frame; then only rounds the
 * position. */
void Big_actor05_r2_act11(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->x_fixed = 0x01F40000;
        actor->y_fixed = 0xE5EA0000;
        actor->z_fixed = 0xFB2C0000;
        actor->anim_no = 0x1B;
        Obj_anim_set(actor, 0x1B, 0);
        actor->step++;
    }
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}

extern void (*Big_actor05_r2_act_tbl[])(u8 *);

/* Mode 1 (play): runs the action for byte 9, then advances the animation, or only redraws the held pose while
 * byte 0xC is not 0, and queues the shadow. */
void Big_actor05_r2_play(actor)
    u8 *actor;
{
    Big_actor05_r2_act_tbl[actor[9]](actor);
    if ((s8)((OBJ_WORK *)actor)->xC == 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_pose_unpack((UpdateActor *)actor);
        Obj_model_build_yaw((UpdateActor *)actor);
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x32, 0x2AB, 0);
}

void Big_actor05_r2_face_cue_run(OBJ_WORK *);
void Big_actor05_r2_init(void *);
void Big_actor05_r2_play();

/* Entry. Mode 0 inits; later it plays, then runs the scene cues of the texture animations. While byte 0xB is 1
 * the colour is raised every 4 frames until it is 0x4210. The player record follows this actor: its position
 * before the frame goes to player+0x2C, the new one to Player_pos. */
void Big_actor05_r2_main(OBJ_WORK *actor) {
    u16 colour;
    u8 timer;
    u8 fading;

    Player_prev_pos = (u16)actor->x;
    Player_prev_pos_y = *(u16 *)&actor->y;
    Player_prev_pos_z = *(u16 *)&actor->z;
    if (actor->mode != 0) {
        Big_actor05_r2_play();
        Big_actor05_r2_face_cue_run(actor);
    } else {
        Big_actor05_r2_init(actor);
    }
    fading = actor->xB;
    if ((fading != 0) && (fading == 1)) {
        timer = actor->xD + 1;
        actor->xD = timer;
        if ((s8) timer == 4) {
            actor->xD = 0U;
            colour = (u16)actor->color + 0x421;
            actor->color = colour;
            if ((s16) colour == 0x4210) {
                actor->xB = 0U;
            }
        }
    }
    Player_pos = (u16)actor->x;
    Player_pos_y = *(u16 *)&actor->y;
    Player_pos_z = *(u16 *)&actor->z;
}

extern u8 *Big_actor05_r3_face_a_tbl[];

extern ScriptState Big_actor05_r3_face_a_state;

/* Starts script `index` of the first texture animation (model part 0x10): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r3_face_a_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r3_face_a_state.entry = Big_actor05_r3_face_a_tbl[index];
    Big_actor05_r3_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r3_face_a_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, value);
}

extern u8 *Big_actor05_r3_face_b_tbl[];

extern ScriptState Big_actor05_r3_face_b_state;

/* Starts script `index` of the second texture animation (model part 0x12): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void Big_actor05_r3_face_b_set(OBJ_WORK *actor, s32 index) {
    s32 value;

    Big_actor05_r3_face_b_state.entry = Big_actor05_r3_face_b_tbl[index];
    Big_actor05_r3_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_r3_face_b_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, value);
}

/* Runs the two texture animations on the model: counts the frames of the current 4-byte step, then takes the
 * next one (a duration of 0 or less loops back) and copies its cell to model part 0x110010 or 0x130012. */
s32 Big_actor05_r3_face_step(OBJ_WORK *arg) {
    OBJ_WORK *actor = arg;

    if (++Big_actor05_r3_face_a_state.frame == ((FACE_PICTURE_STEP *)Big_actor05_r3_face_a_state.entry)->frames) {
        Big_actor05_r3_face_a_state.entry += 4;
        if (((FACE_PICTURE_STEP *)Big_actor05_r3_face_a_state.entry)->frames <= 0) {
            Big_actor05_r3_face_a_state.entry += ((FACE_PICTURE_STEP *)Big_actor05_r3_face_a_state.entry)->frames * 4;
        }
        Big_actor05_r3_face_a_state.frame = 0;
        Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(*Big_actor05_r3_face_a_state.entry, 0x2A, 0x33, 6));
    }
    if (++Big_actor05_r3_face_b_state.frame == ((FACE_PICTURE_STEP *)Big_actor05_r3_face_b_state.entry)->frames) {
        Big_actor05_r3_face_b_state.entry += 4;
        if (((FACE_PICTURE_STEP *)Big_actor05_r3_face_b_state.entry)->frames <= 0) {
            Big_actor05_r3_face_b_state.entry += ((FACE_PICTURE_STEP *)Big_actor05_r3_face_b_state.entry)->frames * 4;
        }
        Big_actor05_r3_face_b_state.frame = 0;
        Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(*Big_actor05_r3_face_b_state.entry, 0x2A, 0x33, 6));
    }
}

s32 Big_actor05_r3_face_step(OBJ_WORK *);
extern CueEntry *Big_actor05_r3_face_a_cue;
extern CueEntry *Big_actor05_r3_face_b_cue;
/* Starts the texture animations on cue: each of two cue lists holds (shot and part, frames into the part, script
   number) and ends with shot 0xFF. Then steps both animations. */
s32 Big_actor05_r3_face_cue_run(OBJ_WORK *arg) {
    u8 *actor = arg;
    SCENE_WORK *scene = Scene_work;

    if (*(u8 *) &Big_actor05_r3_face_a_cue->scene != 0xFF && Big_actor05_r3_face_a_cue->scene == Scene_shot && Big_actor05_r3_face_a_cue->time == Scene_part_time) {
        Big_actor05_r3_face_a_set(actor, Big_actor05_r3_face_a_cue->index);
        Big_actor05_r3_face_a_cue++;
    }
    if (*(u8 *) &Big_actor05_r3_face_b_cue->scene != 0xFF && Big_actor05_r3_face_b_cue->scene == *(u16 *)&scene->shot &&
        Big_actor05_r3_face_b_cue->time == scene->part_time) {
        Big_actor05_r3_face_b_set(actor, Big_actor05_r3_face_b_cue->index);
        Big_actor05_r3_face_b_cue++;
    }
    return Big_actor05_r3_face_step(actor);
}

extern u8 Big_actor05_r3_face_a_cue_tbl[];
extern u8 Big_actor05_r3_face_b_cue_tbl[];

/* Mode 0 (init): model, no body box, scale 0x200 on each axis, colour 0x4210, animation 0 and the start of the
 * two cue lists that drive the texture animations. Goes to mode 1. */
s32 Big_actor05_r3_init(OBJ_WORK *arg) {
    OBJ_WORK *actor = arg;

    actor->flags |= 2;
    Obj_model_set(actor, 0);
    actor->body_box = 0;
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Obj_anim_set(actor, 0, 0);
    Big_actor05_r3_face_a_cue = (CueEntry *)Big_actor05_r3_face_a_cue_tbl;
    Big_actor05_r3_face_b_cue = (CueEntry *)Big_actor05_r3_face_b_cue_tbl;
    actor->mode++;
}

/* Does nothing. */
void Big_actor05_r3_act0(void) {
}

/* Action 1, step 0: starts animation 0x10 and goes to step 1. */
void Big_actor05_r3_act_leave_start(OBJ_WORK *actor) {
    Obj_anim_set(actor, 0x10, 0);
    actor->step++;
}

/* Action 1, step 1: waits for the animation to reach pose 0x18. */
void Big_actor05_r3_act_leave_wait(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x18) {
        actor->step++;
    }
}

/* Action 1, step 2: moves 5 a frame in +Z; at pose 0x36 starts animation 0x11 and turns the heading by half a
 * turn. */
void Big_actor05_r3_act_leave_turn(OBJ_WORK *actor) {
    actor->z_fixed += 0x50000;
    if (*actor->anim_step == 0x36) {
        Obj_anim_set(actor, 0x11, 0);
        actor->heading += 0x800;
        actor->step++;
    }
}

/* Action 1, step 3: moves 5 a frame in +Z until the animation reaches pose 0xE. */
void Big_actor05_r3_act_leave_walk(OBJ_WORK *actor) {
    actor->z_fixed += 0x50000;
    if (*actor->anim_step == 0xe) {
        actor->step++;
    }
}

/* Action 1, step 4: moves 32 a frame in +Z; at pose 0x1C starts animation 1. */
void Big_actor05_r3_act_leave_speed(OBJ_WORK *actor) {
    actor->z_fixed += 0x200000;
    if (*actor->anim_step == 0x1C) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

void Sound_call(s32, s32, s32);

/* Action 1, step 5: keeps moving 32 a frame in +Z and plays sound 0x91 at pose 4 or 0xC. */
void Big_actor05_r3_act_leave_run(OBJ_WORK *actor) {
    u8 pose;

    pose = *actor->anim_step;
    if ((pose == 4) || (pose == 0xC)) {
        Sound_call(0x91, 0, 0x64);
    }
    actor->z_fixed += 0x200000;
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor05_r3_act_leave(OBJ_WORK *work) {
    Big_actor05_r3_leave_step_tbl[work->step](work);
}

extern void (*Big_actor05_r3_act_tbl[])(u8 *);

/* Mode 1 (play): runs the action for byte 9, rounds the position, advances the animation and queues the
 * shadow. */
s32 Big_actor05_r3_play(actor)
    u8 *actor;
{
    Big_actor05_r3_act_tbl[actor[9]](actor);
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step((UpdateActor *)actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x32, 0x2AB, 0);
}

s32 Big_actor05_r3_face_cue_run(OBJ_WORK *);
s32 Big_actor05_r3_init(OBJ_WORK *);
s32 Big_actor05_r3_play();

/* Entry. Inits or plays, then runs the scene cues for the texture animations. The player record follows this
 * actor: its position before the frame goes to player+0x2C, the new one to Player_pos. */
void Big_actor05_r3_main(OBJ_WORK *actor) {
    Player_prev_pos = (u16)actor->x;
    Player_prev_pos_y = *(u16 *)&actor->y;
    Player_prev_pos_z = *(u16 *)&actor->z;
    if (actor->mode != 0) {
        Big_actor05_r3_play();
    } else {
        Big_actor05_r3_init(actor);
    }
    Big_actor05_r3_face_cue_run(actor);
    Player_pos = (u16)actor->x;
    Player_pos_y = *(u16 *)&actor->y;
    Player_pos_z = *(u16 *)&actor->z;
}

/* Mode 0 (init): model, fixed position, animation 0, part 2 shown and parts 3 and 4 hidden, mesh 0xD for part 12,
 * scale 0x200, colour 0x14A5 (5 in each channel), no body box. Goes to mode 1. */
void Big_actor08_r2_init(actor)
    u8 *actor;
{
    Obj_model_set(actor, 0);
    ((OBJ_WORK *)actor)->x_fixed = 0x2000000;
    ((OBJ_WORK *)actor)->y_fixed = 0xE3FF0000;
    ((OBJ_WORK *)actor)->anim_no = 0;
    ((OBJ_WORK *)actor)->z_fixed = 0x3000000;
    Obj_anim_set(actor, ((OBJ_WORK *)actor)->anim_no, 0);
    ((BIG_ACTOR08_PARTS *)actor)->part3_hidden = ((BIG_ACTOR08_PARTS *)actor)->part4_hidden = -1;
    ((BIG_ACTOR08_PARTS *)actor)->part12_mesh = 0xD;
    ((OBJ_WORK *)actor)->scale_x = ((OBJ_WORK *)actor)->scale_y = ((OBJ_WORK *)actor)->scale_z = 0x200;
    *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
    ((BIG_ACTOR08_PARTS *)actor)->part2_hidden = 0;
    ((OBJ_WORK *)actor)->color = 0x14A5;
    actor[8]++;
}

/* Starts animation 0 once and lets it run. */
void Big_actor08_r2_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

/* Action 1, step 0: starts animation 0x10 and goes to step 1. */
void Big_actor08_r2_act_walk_start(OBJ_WORK *actor) {
    Obj_anim_set(actor, 0x10, 0);
    actor->step++;
}

void Obj_move_by_heading(void *, s32, s32, s32);

/* Action 1, step 1: moves forward by 0x17; at pose 0x12 starts animation 0x11 and goes to step 2. */
void Big_actor08_r2_act_walk_begin(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x12) {
        Obj_anim_set(actor, 0x11, 0);
        actor->step++;
    }
    Obj_move_by_heading(actor, 0x17, 0, 0);
}

/* Action 1, step 2: moves forward by 0x17 each frame. */
void Big_actor08_r2_act_walk_move(void *actor) {
    Obj_move_by_heading(actor, 0x17, 0, 0);
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor08_r2_act_walk(OBJ_WORK *work) {
    Big_actor08_r2_walk_step_tbl[work->step](work);
}

/* Action 2, step 0: starts animation 0x12 and goes to step 1. */
void Big_actor08_r2_act2_step0(OBJ_WORK *actor) {
    Obj_anim_set(actor, 0x12, 0);
    actor->step++;
}

/* Action 2, step 1: at pose 0x77 starts animation 0x14 and goes to step 2. */
void Big_actor08_r2_act2_step1(OBJ_WORK *actor) {
    if (*actor->anim_step == 0x77) {
        Obj_anim_set(actor, 0x14, 0);
        actor->step++;
    }
}

/* Does nothing. */
void Big_actor08_r2_act2_step2(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor08_r2_act2(OBJ_WORK *work) {
    Big_actor08_r2_act2_step_tbl[work->step](work);
}

/* Starts animation 19 once and lets it run. */
void Big_actor08_r2_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 19, 0);
        actor->step++;
    }
}

extern void (*Big_actor08_r2_act_tbl[])(void *);

/* Mode 1 (play): runs the action for byte 9, rounds the position, queues the shadow and advances the
 * animation. */
void Big_actor08_r2_play(actor)
    u8 *actor;
{
    Big_actor08_r2_act_tbl[actor[9]](actor);
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Shadow_queue_obj((UpdateActor *) actor, 0x190, 0x200, 0);
    Obj_anim_step((UpdateActor *) actor);
}

void Big_actor08_r2_init();
void Big_actor08_r2_play();

/* Entry: mode 0 sets the actor up, any other mode plays it. */
void Big_actor08_r2_main(OBJ_WORK *actor) {
    if (actor->mode != 0) {
        Big_actor08_r2_play();
        return;
    }
    Big_actor08_r2_init();
}

/* Mode 0 (init): model, no body box, scale 0x200 on each axis, colour 0x4210, part 2 shown and parts 3 and 4
 * hidden, mesh 0xD for part 12, animation 0. Goes to mode 1. */
void Big_actor08_r3_init(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
    *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x2000200;
    *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
    ((BIG_ACTOR08_PARTS *)actor)->part4_hidden = -1;
    ((BIG_ACTOR08_PARTS *)actor)->part3_hidden = -1;
    ((BIG_ACTOR08_PARTS *)actor)->part2_hidden = 0;
    ((BIG_ACTOR08_PARTS *)actor)->part12_mesh = 0xD;
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

void Obj_model_build_rot(void *);

/* Action 0: starts animation 0 on the first frame; after that advances it and builds the model from all three
 * angles. */
void Big_actor08_r3_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    }
}

/* Action 1: starts animation 0x15 on the first frame; after that advances it and builds the model from all
 * three angles. */
void Big_actor08_r3_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0x15, 0);
        actor->step++;
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    }
}

/* Action 2: starts animation 0x16 on the first frame; after that advances it and builds the model from all
 * three angles. */
void Big_actor08_r3_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0x16, 0);
        actor->step++;
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    }
}

/* Starts animation 0 once and lets it run. */
void Big_actor08_r3_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

extern void (*Big_actor08_r3_act_tbl[])(void *);

/* Mode 1 (play): rounds the position, runs the action for byte 9 (which animates) and queues the shadow. */
void Big_actor08_r3_play(actor)
    UpdateActor *actor;
{
    Vec_fixed_to_short((u8 *)actor + 0x1C, (u8 *)actor + 0x14);
    Big_actor08_r3_act_tbl[actor->step](actor);
    Shadow_queue_obj(actor, 0x190, 0x200, 0);
}

void Big_actor08_r3_init();
void Big_actor08_r3_play();

/* Entry: mode 0 sets the actor up, any other mode plays it. */
void Big_actor08_r3_main(OBJ_WORK *actor) {
    if (actor->mode != 0) {
        Big_actor08_r3_play();
        return;
    }
    Big_actor08_r3_init();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
void Obj_mover_add(UpdateActor *);
extern void (*Shot06_mode_tbl[])(UpdateActor *);
/* Shot kind 0x06, a thrown object. Runs the routine of its mode (byte 8). Unless bit 0 of
   byte 3 is set it also steps the six-frame picture (byte 0xF), adds a hit sphere of radius
   0x20 (other flags once thrown back, byte 0xA) and queues it for the test against solid
   objects. Always queues a shadow. */
void Shot06_main(UpdateActor *actor) {
    u16 pos[4];

    Shot06_mode_tbl[actor->routine](actor);
    if (!(actor->pad3[0] & 1)) {
        actor->padE[1]++;
    }
    if ((s8) actor->padE[1] == 6) {
        actor->padE[1] = 0;
    }
    pos[0] = *(u16 *)&((SHOT06_WORK *)actor)->sprite_x;
    pos[1] = *(u16 *)&((SHOT06_WORK *)actor)->sprite_y;
    pos[2] = *(u16 *)&((SHOT06_WORK *)actor)->sprite_z;
    if (!(actor->pad3[0] & 1)) {
        if (actor->padA[0] != 0) {
            Hit_sphere_add(pos, 0x20, 0, 0x4000, actor->x1, (u8 *) actor + 0x9C, 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(pos, 0x20, 0, 0x8000, actor->x1, (u8 *) actor + 0x9C, 0x08000000, 0, 0x80);
        }
        Obj_mover_add(actor);
    }
    Shadow_queue_obj(actor, 0x3C, 0x200, 0);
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
    object->step = 0;
    object->flight_time = 0;
    object->xE = 0;
    object->frame = 0;
    object->solid_touch = 0;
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
    object->body_box = 0;
    if (object->kind & 0x80) {
        object->u = Shot06_alt_uv_tbl[object->frame].u;
        object->v = Shot06_alt_uv_tbl[object->frame].v;
    } else {
        object->u = Shot06_uv_tbl[object->frame].u;
        object->v = Shot06_uv_tbl[object->frame].v;
    }
    object->radius = 0x20;
    object->airborne = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
        object->routine = 3;
        object->rest_time = 0;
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
        obj->step = 1;
        obj->launchSpeed = 0;
    } else if (obj->step != 0) {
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
        if (obj->solid_touch == 0) {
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
    obj->solid_touch = 0;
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
        obj->rest_time = 0;
    }
    if (obj->flight_time >= 0x96) {
        obj->routine = 3;
        obj->rest_time = 0;
    } else {
        obj->flight_time++;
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
        obj->step = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->step != 0) {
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
    timer = obj->rest_time;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->rest_time++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

/* Mode 4: copies the current position over the previous ones and rebuilds the picture, and
   marks it visible. It does not move or change mode here. Shot06_init ends in this mode when
   the object is at rest at once; whether anything else sets it is unknown. */
void Shot06_mode4(SHOT06_WORK *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    actor->sprite_texture = 0x3D48000E;
    actor->sprite_color = 0x2C808080;
    actor->solid_touch = 0;
    actor->unk_76 = 0;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    pos = (EffectVecS *) (&actor->x);
    old = (EffectVecS *) (&actor->sprite_x);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *)&actor->prev_x_fixed = *(EffectVecL *)&actor->x_fixed;
    *(EffectVecS *)&actor->prev_x = *(EffectVecS *)&actor->x;
    if (actor->variant & 0x80) {
        actor->sprite_u = Shot06_alt_uv_tbl[actor->picture_no].u;
        actor->sprite_v = Shot06_alt_uv_tbl[actor->picture_no].v;
    } else {
        actor->sprite_u = Shot06_uv_tbl[actor->picture_no].u;
        actor->sprite_v = Shot06_uv_tbl[actor->picture_no].v;
    }
    actor->sprite_size = 0x20;
    actor->flags |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Vec_map_reflect(void *, s32);
void Effect19_fill(EFFECT19_WORK *, void *);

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
#undef W4S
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
void Effect19_fill(EFFECT19_WORK *object, void *request) {
    EFFECT19_WORK *req = (u8 *)request;

    req->flags = 1;
    req->kind = 0x19;
    req->variant = 0;
    *(DropPos *)&req->spawn_pos[0] = *(DropPos *)&object->sprite_texture;
}

extern s32 (*Shot0A_mode_tbl[])();

/* Runs the shot's mode routine, then clears the hit word at 0xD0 so a hit is seen once. */
void Shot0A_main(SHOT0A_WORK *actor) {
    Shot0A_mode_tbl[actor->mode]();
    actor->state.hit_word = 0;
}

extern u8 Shot0A_body_box[];
extern u8 *Obj_work_get(s32);
extern void Sight_probe_reset(u8 *);
extern void Shot0A_play(u8 *);

/* Set-up of a part that rides on the object whose id is at 0xC (the byte at 0xD picks which
   part): 0x400 life, body box, unless bit 0 of byte 0xE is set it is drawn, and it goes to
   mode 1 and runs its first frame. */
void Shot0A_init(SHOT0A_WORK *actor) {
    actor->state.parent = Obj_work_get(actor->parent_id);
    if (!(actor->part_state & 1)) {
        actor->flags |= 2;
    }
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->model = (s32)((OBJ_WORK *)actor->state.parent)->model;
    actor->model_part = actor->part_no;
    actor->state.part_flags = 0x10;
    *(s32 *)&actor->state.step_timer = 0;
    *(s32 *)&actor->state.attack_value = 0;
    actor->state.hit_word = 0;
    Sight_probe_reset((u8 *)actor + 0xE0);
    actor->state.stretch_x = 0x1000;
    actor->state.stretch_y = 0x1000;
    actor->state.stretch_z = 0x1000;
    actor->life = 0x400;
    actor->body_box = Shot0A_body_box;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    actor->model_color = 0x808080;
    Shot0A_play(actor);
}

void RotMatrix(s16 *, void *);
void ScaleMatrix(void *, void *);
s32 Shot0A_damage_take(SHOT0A_WORK *);
void Hit_capsule_add();

typedef struct { s16 x, y, z, pad; } Vec16_8011032C;
typedef struct { s32 x, y, z, pad; } Vec32_8011032C;
typedef struct { s32 word[8]; } Matrix_8011032C;

typedef struct {
    u8 pad0[0x180];
    Vec16_8011032C spots[0x18];
    Matrix_8011032C matrices[1];
} Parent_8011032C;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u8 tint;
    u8 pad9;
    s16 wait;
    Vec16_8011032C ahead;
    u8 trail[0x20];
    Parent_8011032C *parent;
} Work_8011032C;

typedef struct {
    u8 flags;
    u8 size;
    u8 pad2[7];
    u8 routine;
    u8 stage;
    u8 step;
    u8 padC;
    s8 part;
    u8 status;
    u8 padF[5];
    Vec16_8011032C pos;
    Vec32_8011032C fixed;
    Vec16_8011032C prevPos;
    Vec32_8011032C prevFixed;
    u8 pad44[0x10];
    Vec16_8011032C rot;
    Vec16_8011032C prevRot;
    u8 pad64[0x8C - 0x64];
    Matrix_8011032C matrix;
    Vec16_8011032C place;
    s32 colour;
    u8 padB8[4];
    Work_8011032C work;
} Actor_8011032C;

/* One frame. While attached (flag 0x10 of the work at 0xBC) it copies its owner's part point
   and matrix. It takes damage (flag 2), runs its action, queues a floor shadow (flag 0x40)
   and, with flag 8, adds its attack capsule. It flashes white when bit 0x20 of 0xE is set. */
extern void Shot0A_play(u8 *arg) {
    extern void (*Shot0A_act_tbl[])(void *);
    extern Vec16_8011032C Shot0A_play_temp_svec;
    extern Vec32_8011032C Shot0A_play_temp_lvec;
    Actor_8011032C *actor = arg;
    Work_8011032C *work = &actor->work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->status & 0x20) {
        actor->status &= ~0x20;
        actor->colour = 0xFFFFFF;
    } else {
        actor->colour = 0x808080;
    }
    work->random = ((s32 (*)(void))rand)();
    if ((actor->flags & 2) && (work->flags & 0x10)) {
        actor->pos = work->parent->spots[actor->part];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->place = actor->pos;
        actor->matrix = work->parent->matrices[actor->part];
        actor->place.pad = actor->part;
    }
    if (work->flags & 2) {
        ((void (*)(void *))Shot0A_damage_take)(actor);
    }
    Shot0A_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        actor->routine = 0;
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (!(work->flags & 0x10)) {
        actor->place = actor->pos;
        actor->place.pad = actor->part;
        Shot0A_play_temp_svec.x = actor->rot.z;
        Shot0A_play_temp_svec.y = actor->rot.x;
        Shot0A_play_temp_svec.z = actor->rot.y;
        ((void (*)(void *, void *))RotMatrix)(&Shot0A_play_temp_svec, &actor->matrix);
        Shot0A_play_temp_lvec.x = 0x200;
        Shot0A_play_temp_lvec.y = 0x200;
        Shot0A_play_temp_lvec.z = 0x200;
        ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, &Shot0A_play_temp_lvec);
    }
    if (work->flags & 0x40) {
        Shot0A_play_temp_svec = actor->pos;
        Shot0A_play_temp_lvec = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        actor->pos = Shot0A_play_temp_svec;
        actor->fixed = Shot0A_play_temp_lvec;
    }
    if ((actor->flags & 1) && (work->flags & 8)) {
        Shot0A_play_temp_svec = actor->pos;
        Shot0A_play_temp_lvec = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        work->ahead = actor->pos;
        actor->pos = Shot0A_play_temp_svec;
        actor->fixed = Shot0A_play_temp_lvec;
        ((void (*)(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_capsule_add)(&work->ahead, 0x50, &actor->pos, 0x40, 0x200, 0xA000, actor->size, work->trail, work->tint | 0x9880000, 0x800000, 0);
    }
}

/* Gives the shot slot back. */
void Shot0A_free(void) {
    ((void (*)())Shot_free)();
}

/* Does nothing. */
void Shot0A_act0(void) {
}

#include "stage_grab_vec.h"

extern GrabBlock8011085C Player_pos_fixed;
extern GrabVec8011085C Shot0A_lob_player_pos;
extern GrabBlock8011085C Shot0A_lob_player_pos_fixed;

/* Breaks off and is lobbed to a spot beside the player (bit 0x40 of 0xE picks the side).
   It blasts when it meets the map or its attack lands. The player is moved and turned only
   to work the spot out, then put back. */
void Shot0A_act_lob(SHOT0A_WORK *actor) {
    SHOT0A_STATE *state = &actor->state.part_flags;
    GrabPlayer8011085C *player = (GrabPlayer8011085C *)Player_work;
    u8 *actorPos;
    EFFECT80_WORK *effect;
    s16 heading;
    s32 timer;
    GrabVec8011085C *playerPos;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        Shot0A_lob_player_pos = player->pos;
        Shot0A_lob_player_pos_fixed = Player_pos_fixed;
        do {
            playerPos = &player->pos;
            actorPos = &actor->x;
            heading = Player_heading;
            actor->pitch = 0;
            actor->roll = 0xC00;
            Player_heading = Vec_heading(playerPos, actorPos);
        } while (0);
        if (actor->part_state & 0x40) {
            Obj_move_by_heading(player, 0, 0, 0x800);
        } else {
            Obj_move_by_heading(player, 0, 0, -0x800);
        }
        actor->heading = Vec_heading(actorPos, playerPos);
        actor->speed_x = (player->pos.x - actor->x) / 32;
        actor->speed_z = (player->pos.z - actor->z) / 32;
        player->pos = Shot0A_lob_player_pos;
        player->block = Shot0A_lob_player_pos_fixed;
        player->heading = heading;
        state->step_timer = 0x15;
        state->attack_value = 0;
        state->part_flags = (state->part_flags & 0xFFEF) | 0x40;
    case 1:
        timer = (u16)state->step_timer - 1;
        state->step_timer = timer;
        actor->speed_y = (0x10 - timer) * 2;
        actor->x += (u16)actor->speed_x;
        actor->y += (u16)actor->speed_y;
        actor->z += (u16)actor->speed_z;
        actor->x_fixed = actor->x << 16;
        actor->y_fixed = actor->y << 16;
        actor->z_fixed = actor->z << 16;
        if (!(Obj_map_collide(actor) & 0x3F00) && !(state->hit_word & 0x2000000)) {
            break;
        }
        actor->step = 2;
    case 2:
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 7;
            effect->kind = 0x80;
            effect->variant = 0;
            Obj_move_by_heading(actor, 0x1000, 0, 0);
            *(GrabVec8011085C *)&effect->pos_x = *(GrabVec8011085C *)&actor->x;
        }
        actor->flags &= 0xFD;
        actor->part_state |= 1;
        state->part_flags = (state->part_flags | 1) & 0xFFA1;
        break;
    }
}

typedef struct { s16 x[4]; } Pos80110BA0;

/* Breaks off and drops, faster each frame (positive y is down), and blasts when it meets
   the map, when its attack lands, or after 0x20 frames. */
void Shot0A_act_drop(SHOT0A_WORK *actor) {
    SHOT0A_STATE *state = &actor->state.part_flags;
    EFFECT80_WORK *effect;
    OBJ_WORK *owner;

    switch (actor->step) {
    case 0:
        owner = actor->state.parent;
        actor->step = 1;
        actor->speed_z = 0;
        actor->pitch = 0;
        actor->heading = (u16)owner->heading;
        actor->roll = 0xC00;
        actor->state.step_timer = 0x20;
        actor->state.attack_value = 0;
        actor->state.part_flags = (actor->state.part_flags & 0xFFEF) | 0x40;
    case 1:
        if ((s16) --state->step_timer >= 0) {
            actor->speed_y = (0x20 - (u16)state->step_timer) << 1;
            actor->y += (u16)actor->speed_y;
            actor->y_fixed = actor->y << 0x10;
            if (!(Obj_map_collide(actor) & 0x3F00) && !(state->hit_word & 0x2000000)) {
                break;
            }
        }
        actor->step = 2;
    case 2:
        effect = Effect_alloc();
        if (effect) {
            effect->flags = 7;
            effect->kind = 0x80;
            effect->variant = 0;
            *(Pos80110BA0 *)&effect->pos_x = *(Pos80110BA0 *)&actor->x;
        }
        actor->flags &= 0xFD;
        actor->part_state |= 1;
        state->part_flags = (state->part_flags | 1) & 0xFFA1;
        break;
    }
}

/* Stretches the part to twice its height over 10 frames, holds it 30, lets it shrink back
   over 15, then ends the action. */
void Shot0A_act_stretch(SHOT0A_WORK *actor) {
    void ScaleMatrix(void *, void *);
    SHOT0A_STATE *state = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        state->step_timer = 0xA;
        state->attack_value = 0;
        state->stretch_x = 0x1000;
        state->stretch_y = 0x1000;
        state->stretch_z = 0x1000;
    case 1:
        if (--state->step_timer >= 0) {
            state->stretch_y += 0x199;
            break;
        }
        actor->step = 2;
        state->step_timer = 0x1E;
        state->stretch_y = 0x2000;
    case 2:
        if (--state->step_timer >= 0) {
            break;
        }
        actor->step = 3;
        state->step_timer = 0xF;
    case 3:
        if (--state->step_timer < 0) {
            state->stretch_y = 0x1000;
            state->part_flags |= 1;
        } else {
            state->stretch_y -= 0x111;
        }
        break;
    }
    ScaleMatrix((u8 *)actor + 0x8C, &state->stretch_x);
}

void Camera_swing_set(s32);

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 life;
    u8 size;
    u8 pad4[0x18];
    s16 x, y, z;
} Puff_80110E58;

typedef struct Actor_80110E58 Actor_80110E58;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u16 frame;
    u8 power;
    u8 pad9[0xB];
    s32 hit;
    u8 pad18[0x34 - 0x18];
    Actor_80110E58 *owner;
} Work_80110E58;

struct Actor_80110E58 {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[2];
    s8 slot;
    u8 state;
    u8 padF[5];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    u8 pad2C[0x44 - 0x2C];
    Vec16_80110E58 speed;
    Vec16_80110E58 accel;
    Vec16_80110E58 rot;
    u8 pad5C[0xBC - 0x5C];
    Work_80110E58 work;
    u8 padF4[0x180 - 0xF4];
    Vec16_80110E58 joints[8];
};

#define actor ((Actor_80110E58 *)arg)
/* Fired off from its owner: shakes (steps 0, 1), eases back (2), flies out until it meets
   the map, lands its attack or has passed the player (3, 4), waits for bit 8 of 0xE and turns
   (5), flies home in two legs (6, 7) and settles back (8). Leaves effect 9 every other frame
   on the way out; the impact swings the camera. */
void Shot0A_act_launch(void *arg) {
    Work_80110E58 *work = &actor->work;
    Actor_80110E58 *player = (Actor_80110E58 *)&Player_work;
    Puff_80110E58 *puff;
    Vec16_80110E58 pos;
    Vec16_80110E58 rot;
    Vec32_80110E58 fixed;
    s32 turn;

    if (work->hit & 0x2000000) {
        work->power = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->rot.x = 0;
        actor->rot.y = work->owner->rot.y;
        actor->rot.z = 0xC00;
        actor->state |= 0x10;
        work->timer = 0xA;
        work->frame = 0;
        work->flags = (work->flags & 0xFFEF) | 0x48;
        ((void (*)(s32, void *))Sound_call2)(0xC5, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->speed.x = 0x100;
            work->power = 0x20;
            work->timer = 0x14;
        } else {
            if (work->timer & 1) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x40, 0, 0);
            } else {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x40, 0, 0);
            }
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            actor->speed.x >>= 1;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, (actor->speed.x + 8) << 4, 0xA0, 0);
            break;
        }
        actor->stage = 3;
        actor->speed.y = 0xC;
        actor->accel.y = 4;
        actor->speed.x = 0x30;
        actor->accel.x = 0x10;
        work->timer = 8;
    case 3:
        if (work->timer != 0) {
            actor->speed.x += actor->accel.x;
            work->timer--;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed.x << 4, 0, 0);
        if ((((s32 (*)(void *))Obj_map_collide)(actor) & 0x3F00) || (work->hit & 0x2000000)) {
            if (work->timer == 0) {
                actor->stage = 5;
                actor->state |= 4;
                ((void (*)(s32))Camera_swing_set)(0xA);
                ((void (*)(s32, void *))Sound_call2)(0xC6, &actor->pos);
            }
        }
        if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_away_check_fixed)(
                &player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400) != 0) {
            actor->stage = 4;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, (actor->speed.x + 8) << 4, 0, 0);
        turn = ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->speed.x >>= 1;
        if (turn & 0x3F00) {
            actor->stage = 5;
            actor->state |= 4;
            ((void (*)(s32))Camera_swing_set)(0xA);
            ((void (*)(s32, void *))Sound_call2)(0xC6, &actor->pos);
        }
        if (actor->speed.x == 0) {
            actor->stage = 5;
            actor->state |= 4;
        }
        break;
    case 5:
        if (!(actor->state & 8)) {
            break;
        }
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &work->owner->joints[actor->slot], &actor->pos, actor->rot.y, 0x20);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if ((s16)turn != 0) {
            break;
        }
        actor->stage = 6;
        pos = actor->pos;
        fixed = actor->fixed;
        rot = actor->rot;
        actor->rot = work->owner->rot;
        actor->pos = work->owner->joints[actor->slot];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x400, 0, 0);
        actor->speed.x = (actor->pos.x - pos.x) / 32;
        actor->speed.y = (actor->pos.y - pos.y) / 32;
        actor->speed.z = (actor->pos.z - pos.z) / 32;
        actor->pos = pos;
        actor->fixed = fixed;
        actor->rot = rot;
        work->timer = 0x20;
    case 6:
        if (--work->timer >= 0) {
            actor->pos.x += actor->speed.x;
            actor->pos.y += actor->speed.y;
            actor->pos.z += actor->speed.z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            break;
        }
        actor->stage = 7;
        actor->speed.x = (work->owner->joints[actor->slot].x - actor->pos.x) / 16;
        actor->speed.y = (work->owner->joints[actor->slot].y - actor->pos.y) / 16;
        actor->speed.z = (work->owner->joints[actor->slot].z - actor->pos.z) / 16;
        work->timer = 0x10;
    case 7:
        if (--work->timer >= 0) {
            actor->pos.x += actor->speed.x;
            actor->pos.y += actor->speed.y;
            actor->pos.z += actor->speed.z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            break;
        }
        actor->stage = 8;
        work->timer = 4;
        ((void (*)(s32, void *))Sound_call2)(0xC7, &actor->pos);
    case 8:
        if (--work->timer < 0) {
            work->flags = (work->flags | 0x11) & 0xFFB7;
            actor->state = (actor->state | 2) & 0xE7;
        } else if (work->timer & 1) {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x40, 0, 0);
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x40, 0, 0);
        }
        break;
    }
    if (actor->stage < 5 && !(work->frame++ & 1)) {
        puff = ((void *(*)(void))Effect_alloc)();
        if (puff != NULL) {
            pos = actor->pos;
            fixed = actor->fixed;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x300, 0, 0);
            puff->kind = 9;
            puff->life = 0xF;
            puff->size = 0;
            puff->x = actor->pos.x;
            puff->y = actor->pos.y;
            puff->z = actor->pos.z;
            actor->pos = pos;
            actor->fixed = fixed;
        }
    }
}
#undef actor

/* Takes this frame's hit: hits with a bit of 0x38000000 cost life, others only sound. At no
   life left it switches to action 1 (breaks off and is lobbed). Returns 1. */
s32 Shot0A_damage_take(SHOT0A_WORK *actor) {
    s32 damage = actor->state.hit_word & 0xFFFFFF;

    if (damage) {
        if (actor->state.hit_word & 0x38000000) {
            if ((s16)(actor->life -= damage) <= 0) {
                actor->act = 1;
                *(s16 *)&actor->step = 0;
                Sound_call2(0xA2, &actor->x);
            } else {
                Sound_call2(0xA0, &actor->x);
            }
            actor->model_color = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Small_obj00_main(SMALL_OBJ_WORK *obj) {
    Small_obj00_mode_tbl[obj->mode](obj);
}

RODATA_FILE(06);
extern s8 Game_area_no;
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 Small_obj00_watch_object;
s32 Sce_flag_off(s32);

/* Set-up of the object that loads and unloads things by zone of the map: takes this stage and
   area's zone list, empties the watched list, clears one story flag that depends on the stage,
   and runs its first frame. */
void Small_obj00_init(SMALL_OBJ00_WORK *obj) {
    /* The original reads the area number through its address, as an array element. */
    extern s8 Game_stage_no[];

    obj->flags = 1;
    ((SMALL_OBJ00_WATCHER_WORK *)obj)->unk_1D = -1;
    *(s8 *)&obj->rotation[1] = -1;
    *(s32 *)&obj->zone_list = Small_obj00_zone_tbl[Game_stage_no[0]][Game_area_no];
    obj->rotation[0] = 0;
    Small_obj00_watch_list = -1;
    Small_obj00_watch_object = 0xFF;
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
    obj->mode = 1;
    Small_obj00_play(obj);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern s32 Small_obj00_big_actor_bits_prev, Small_obj00_actor_bits_prev, Small_obj00_shot_bits_prev, Small_obj00_small_obj_bits_prev;
s32 Obj_class_from_id(u8);

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_80111810;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_80111810 *events;
} MapArea_80111810;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111810;

typedef void (*AreaHandler_80111810)(u8 *);

#define WATCHED_80111810 ((WatchedObject_80111810 *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_80111810(now, before) \
    found = Obj_work_get(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_80111810(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_80111810() Sce_flag_on(area->events[watch->event].flag)

/* Watches the zones. When the player steps into another zone, each listed object still there
   is removed (mode 2) and each one that has gone sets its record's story flag; then it goes to
   mode 2 to fill the new zone. In the current zone only the flags of gone objects are set. */
void Small_obj00_play(SMALL_OBJ00_WATCHER_WORK *self) {
    SMALL_OBJ00_WATCHER_FROM_14 *self_bytes = &self->zone_list;
    MapArea_80111810 *area;
    WatchedObject_80111810 *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 z;
    u8 *obj;

    for (area = (MapArea_80111810 *)self->zone_list; area->start != -1; area++) {
        if (area->id != (s8)((u8 *)self_bytes)[8]) {
            n = ((s16)Player_pos >> 9) - area->left;
            z = ((s16)Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)z < area->height) {
                if ((s8)((u8 *)self_bytes)[8] != -1) {
                    for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_80111810(Actor_live_bits, Small_obj00_actor_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_80111810(Big_actor_live_bits, Small_obj00_big_actor_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_80111810(Shot_live_bits, Small_obj00_shot_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_80111810(Small_obj_live_bits, Small_obj00_small_obj_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                self_bytes->current_zone = area;
                self->mode = 2;
            }
        } else {
            for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_80111810(Actor_live_bits, Small_obj00_actor_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x40:
                    GONE_80111810(Big_actor_live_bits, Small_obj00_big_actor_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x60:
                    GONE_80111810(Shot_live_bits, Small_obj00_shot_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0xE0:
                    GONE_80111810(Small_obj_live_bits, Small_obj00_small_obj_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                }
            }
        }
    }
    Small_obj00_actor_bits_prev = Actor_live_bits;
    Small_obj00_big_actor_bits_prev = Big_actor_live_bits;
    Small_obj00_shot_bits_prev = Shot_live_bits;
    Small_obj00_small_obj_bits_prev = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 obj_flags; /* flags byte of the new object; 0xFF ends the list */
    u8 kind;      /* which pool it comes from */
    u8 obj_kind, obj_variant, obj_x4, obj_x5, x6;
    u8 turn;
    s32 obj_word; /* bytes 0xC to 0xF of the new object */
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
void Small_obj00_zone_spawn(SMALL_OBJ00_WORK *self) {
    u8 *self_bytes = &self->zone_list;
    s32 i = 0;
    MapArea_80111CD0 *area = (MapArea_80111CD0 *)self->rotation[0];
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&Small_obj00_watch_list;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->obj_flags != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    ((OBJ_WORK *)obj)->x4 = spawn->obj_x4;
                    ((OBJ_WORK *)obj)->x5 = spawn->obj_x5;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    ((OBJ_WORK *)obj)->x4 = spawn->obj_x4;
                    ((OBJ_WORK *)obj)->x5 = spawn->obj_x5;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    *(ActorVector *)&((SMALL_OBJ_WORK *)obj)->x = spawn->pos;
                    /* 0x1C to 0x20 get the placed position; what they are depends on the kind of small object made. */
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
    self->mode = 1;
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_8011216C;
typedef struct { s32 x, y, z, pad; } Vec_8011216C;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_8011216C;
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
    SVec_8011216C pos;
    s32 color;
    s32 slot;
} Door_8011216C;

/* Door: runs the mode routine, then unless story flag 0x7B0 is set draws the door dim and
   see-through while the player is seen behind it on screen. Doors numbered 0xA and, with flag
   0x606, 0x17 are not drawn. The byte at 0xD is the door's number. */
void Small_obj01_main(void *obj) {
    extern u8 Small_obj01_glow_tbl[];
    extern EventSlot Map_block_models[];
    s32 Sce_flag_test();
    void RotMatrixY();
    void ApplyMatrix();
    Door_8011216C *actor = obj;
    SVec_8011216C playerScreen;
    SVec_8011216C besideScreen;
    SVec_8011216C doorScreen;
    SVec_8011216C beside;
    Vec_8011216C offset;
    Vec_8011216C playerView;
    Vec_8011216C besideView;
    Vec_8011216C doorView;
    Matrix_8011216C turn;

    /* The routine table follows the sixteen glow levels at Small_obj01_glow_tbl. */
    (*(void (**)())&Small_obj01_glow_tbl[0x10 + actor->routine * 4])();
    if (actor->step == 0xA) {
        actor->flags &= 0xFD;
        Map_block_models[actor->slot].value = actor->value;
    }
    if (Sce_flag_test(0x606) != 0 && actor->step == 0x17) {
        actor->flags &= 0xFD;
    }
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = 0x100;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)(((actor->facing << 10) + 0x800) + (actor->side << 11), &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += actor->pos.x;
        beside.y = offset.y += actor->pos.y;
        beside.z = offset.z += actor->pos.z;
        gte_SetRotMatrix((Matrix_8011216C *)0x1F800008);
        gte_SetTransMatrix((Matrix_8011216C *)0x1F800008);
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
        gte_ldv0(&actor->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            actor->color = 0x2404040;
            return;
        }
    }
    actor->color = 0x808080;
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];
s32 Model_find(s32);
s32 Map_cell_get(u16 *);

/* Set-up of a door: model, facing in quarter turns from 0xC, the map block it stands on, and
   that block's model and the model with bit 0x1000 of its id cleared, kept to swap later. */
void Small_obj01_init(SMALL_OBJ01_WORK *obj) {
    void RotMatrixY();

    obj->flags |= 6;
    Obj_model_set(obj, (s32)(&obj->variant));
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    ((void (*)(s32, void *))RotMatrixY)(obj->quarter_turns << 10, obj->rotation);
    obj->map_cell = Map_cell_get((u16 *)(&obj->x));
    obj->mode++;
    obj->shut_model = Map_block_models[obj->map_cell].value;
    obj->open_model = Model_find(*(s32 *)(obj->shut_model & 0xFFFFFF) & ~0x1000);
}

#include "stage_glow_pos.h"
extern s32 Prim_queue_count;
extern void *Prim_queue[];
extern u8 Small_obj01_glow_tbl[];

/* Shut door: with story flag 0x7B1, the player on its map block and its own flag (0x7E0 +
   number) clear, it starts to open. Door 4 of a variant above 0 also draws a pulsing quad
   while flag 0x7E1 is set. */
void Small_obj01_play(SMALL_OBJ01_WORK *obj) {
    GlowPos pos[7];
    s32 *prim;
    s32 word;

    if (Sce_flag_test(0x7B1) != 0 && obj->map_cell == Map_cell_get(&Player_pos) &&
        Sce_flag_test(obj->door_no + 0x7E0) == 0) {
        obj->mode = 2;
        obj->door_timer = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, &obj->x);
    }
    if (obj->door_no == 4 && obj->variant != 0 && Sce_flag_test(0x7E1) != 0) {
        prim = *(s32 **)0x1F800070;
        Prim_queue[Prim_queue_count] = prim;
        *(s32 **)0x1F800070 = prim + 10;
        Prim_queue_count += 1;
        word = Small_obj01_glow_tbl[obj->act];
        obj->act = (obj->act + 1) & 0xF;
        word |= 0x2E000000;
        prim[1] = word;
        pos[0].x = 0x4F80;
        pos[0].y = -0x216;
        word = ((s32 *)pos)[0];
        pos[0].z = 0x2BF0;
        prim[2] = word;
        word = ((s32 *)pos)[1];
        prim[3] = 0x3EC0E0E0;
        prim[5] = 0x25E0FF;
        prim[7] = 0xFFE0;
        prim[9] = 0xFFFF;
        prim[6] = 0x20;
        prim[8] = 0;
        prim[4] = word;
    }
}

/* Opening: narrows the door over 0x10 frames, then hides it, gives the map block the other
   model, plays sound 0x185 and clears flag 0x7B2. */
void Small_obj01_open(SMALL_OBJ01_WORK *obj) {
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    *(s16 *)&obj->rotation[0] = obj->door_timer << 8;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    if (--obj->door_timer == 0) {
        obj->mode++;
        obj->flags &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[obj->map_cell].value = obj->open_model;
    }
}

s32 Map_cell_get(u16 *);

/* Mode 3, door open: starts closing when story flag 0x7B0 is set and 0x7B1 is clear, or, with 0x7B0 clear, when
   the player has left this door's map block (then also clears 0x7B1). Shows the half again at zero width with a
   16-frame count, sets flag 0x7B2 ("door moving"), plays sound 0x106 and goes to mode 4. */
void Small_obj01_open_wait(SMALL_OBJ01_WORK *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work->door_timer = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        }
    } else if (work->map_cell != Map_cell_get(&Player_pos)) {
        work->door_timer = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        Sce_flag_off(0x7B1);
    }
}

void RotMatrixY(s16, void *);
/* Closing: widens the door over 0x10 frames, then plays sound 0x186 and clears flag 0x7B2. */
void Small_obj01_close(SMALL_OBJ01_WORK *obj) {
    obj->rotation[0] = 0x1000;
    obj->rotation[2] = 0x1000;
    obj->rotation[4] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[3] = 0;
    *(s16 *)&obj->rotation[0] = (0x10 - obj->door_timer) << 8;
    ((void (*)(s32, void *))RotMatrixY)(obj->quarter_turns << 10, obj->rotation);
    if (--obj->door_timer == 0) {
        obj->mode++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj01_shut(SMALL_OBJ01_WORK *obj) {
    Map_block_models[obj->map_cell].value = obj->shut_model;
    obj->mode = 0;
}

s32 Small_obj02_init();
s32 Small_obj02_play();

/* Entry: mode 0 sets the actor up, any other mode plays it. */
void Small_obj02_main(SMALL_OBJ_WORK *actor) {
    if (actor->mode != 0) {
        Small_obj02_play();
        return;
    }
    Small_obj02_init();
}

typedef struct { u16 u, v, size; } Frame1129D4;
extern Frame1129D4 Small_obj02_pos_tbl[];

/* Set-up: model by variant, position from a table by variant, scale percentage (0xD) 100,
   identity matrix, then mode 1. */
s32 Small_obj02_init(SMALL_OBJ02_WORK *obj) {
    obj->flags |= 6;
    Obj_model_set(obj, (s32)(&obj->variant));
    obj->x = Small_obj02_pos_tbl[obj->variant].u;
    obj->y = Small_obj02_pos_tbl[obj->variant].v;
    obj->z = Small_obj02_pos_tbl[obj->variant].size;
    obj->color = 0x2C808080;
    obj->scale_percent = 0x64;
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    obj->mode++;
}

/* Action 0, waiting: takes the next action from the order byte at 0xC. */
void Small_obj02_act_wait(SMALL_OBJ02_WORK *obj) {
    obj->act = (u8) obj->next_act;
}

/* Action 1: lowers the percentage at 0xD by one a frame down to 10, then clears the order and
   returns to action 0. */
void Small_obj02_act_shrink(SMALL_OBJ02_WORK *obj) {
    s8 percent;

    percent = (s8)obj->scale_percent;
    if (percent != 0xA) {
        obj->scale_percent = (s8) (percent - 1);
        return;
    }
    obj->act = 0;
    obj->next_act = 0;
}

/* Action 2: raises the percentage at 0xD by one a frame back to 100, then clears the order and
   returns to action 0. */
void Small_obj02_act_grow(SMALL_OBJ02_WORK *obj) {
    s8 percent;

    percent = (s8)obj->scale_percent;
    if (percent == 0x64) {
        obj->act = 0;
        obj->next_act = 0;
        return;
    }
    obj->scale_percent = (s8) (percent + 1);
}

extern void (*Small_obj02_act_tbl[])(void *);

/* One frame: runs the action, then writes the percentage at 0xD into the matrix as the X and Z
   scale. */
s32 Small_obj02_play(SMALL_OBJ02_WORK *obj) {
    Small_obj02_act_tbl[obj->act](obj);
    *(s16 *)&obj->rotation[4] = *(s16 *)&obj->rotation[0] = ((s8)obj->scale_percent << 12) / 100;
}

void Small_obj03_init();

/* Entry: set-up in mode 0, after that the routine of its variant. */
void Small_obj03_main(SMALL_OBJ_WORK *obj) {
    if (obj->mode != 0) {
        Small_obj03_play(obj);
        return;
    }
    Small_obj03_init();
}

/* Set-up: draw flags (variants 0 and 0xA get one more, 8), a model for variant 8, identity
   matrix, then mode 1. */
void Small_obj03_init(SMALL_OBJ03_WORK *obj) {
    s32 flags = obj->flags;
    s32 variant = obj->variant;

    obj->flags = flags | 6;
    if (variant == 0 || variant == 0xA) {
        obj->flags = flags | 0xE;
    }
    if (obj->variant == 8) {
        Obj_model_set(obj, 0);
    }
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    obj->mode++;
}

/* Starts the slow turn: angle 0, next step. */
void Small_obj03_v0_spin_init(SMALL_OBJ03_SPIN_WORK *obj) {
    obj->spin_angle = 0;
    obj->step++;
}

/* Adds about 9 angle units a frame to the 16.16 angle at 0x44. */
void Small_obj03_v0_spin_step(SMALL_OBJ03_SPIN_WORK *obj) {
    obj->spin_angle += 0x91A2B;
}

void RotMatrixY(s16, void *);
extern s32 (*Small_obj03_v0_spin_step_tbl[])();

/* Turns the object slowly about Y: runs the step, then builds the matrix from the angle in the
   upper half of 0x44. */
void Small_obj03_v0_act_spin(SMALL_OBJ03_SPIN_WORK *obj) {
    Small_obj03_v0_spin_step_tbl[obj->step]();
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    RotMatrixY(((s16 *)&obj->spin_angle)[1], obj->rotation);
}

#include "stage_matrix_words.h"

/* Holds the object on part 3 of the actor in scene slot 0: that part's matrix turned a quarter
   about X and scaled 8 times, placed at an offset from the part. A non-zero byte 0xC asks for
   it to be freed (with the effect free call, on a small object). */
void Small_obj03_v0_act_attach(SMALL_OBJ03_WORK *obj) {
    extern u8 *Scene_actors;
    void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);
    void MulMatrix0(void *, void *, void *);
    void RotMatrix(s16 *, void *);
    void ScaleMatrix(void *, void *);
    void Effect_free(void *obj);
    EffectVecL scale;
    EffectVecS offset;
    EffectVecS moved;
    MatrixWords turn;
    MatrixWords world;
    SCENE_LEAD_BODY *owner;

    if ((s8)obj->xC != 0) {
        Effect_free(obj);
    }
    owner = Scene_actors;
    offset.x = 0x400;
    offset.y = 0;
    offset.z = 0;
    RotMatrix((s16 *)&offset, &turn);
    MulMatrix0((u8 *)owner + 0x2A0, &turn, &world);
    obj->rotation[0] = world.w[0];
    obj->rotation[1] = world.w[1];
    obj->rotation[2] = world.w[2];
    obj->rotation[3] = world.w[3];
    obj->rotation[4] = world.w[4];
    obj->matrix_x = world.w[5];
    obj->matrix_y = world.w[6];
    obj->matrix_z = world.w[7];
    scale.x = scale.y = scale.z = 0x8000;
    ScaleMatrix(obj->rotation, &scale);
    offset.x = 0x50;
    offset.y = 0;
    offset.z = -0x140;
    ApplyMatrixSV(&world, &offset, &moved);
    obj->x = moved.x + (u16)owner->joint3_x;
    obj->y = moved.y + (u16)owner->joint3_y;
    obj->z = moved.z + (u16)owner->joint3_z;
    obj->color = 0x2808080;
}

void RotMatrix(s16 *, void *);
void ScaleMatrix(void *, void *);
void MulMatrix0(void *, void *, void *);

/* Keeps the object between two parts of the actor in scene slot 0: matrix of part 3 turned a
   quarter about X and scaled 8 times, position midway between points 4 and 7. */
void Small_obj03_v0_act_between(SMALL_OBJ03_WORK *obj) {
    s32 scale[4];
    s16 rot[8];
    u8 matrix[0x40];
    SCENE_LEAD_BODY *body = Scene_actors;

    rot[0] = 0x400;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrix(rot, matrix);
    MulMatrix0((u8 *)body + 0x2A0, matrix, obj->rotation);
    scale[0] = scale[1] = scale[2] = 0x8000;
    ScaleMatrix(obj->rotation, scale);
    obj->x = (body->joint4_x + body->joint7_x) / 2;
    obj->y = (body->joint4_y + body->joint7_y) / 2;
    obj->z = (body->joint4_z + body->joint7_z) / 2;
    obj->color = 0x2808080;
}

/* Keeps the object at point 0 of the actor in scene slot 0 (20 less in x), turned a quarter
   about X. */
void Small_obj03_v0_act_follow(SMALL_OBJ03_WORK *obj) {
    SCENE_LEAD_BODY *host = Scene_actors;
    s16 work[0x30];
    s16 *rot = &work[8];

    *obj->rotation = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    rot[0] = 0x400;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrix(rot, obj->rotation);
    obj->x = (u16)host->joint0_x - 0x14;
    obj->y = (u16)host->joint0_y;
    obj->z = (u16)host->joint0_z;
    obj->color = 0x2808080;
}

/* Runs the routine for the action byte. */
void Small_obj03_v0_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_v0_act_tbl[obj->act](obj);
}

/* Does nothing. */
void Small_obj03_v1_act0_none(void) {
}

/* Shakes the object: y up 2 or down 2 by the parity of the frame counter. */
void Small_obj03_v1_act_shake(SMALL_OBJ_WORK *obj) {
    u16 height;

    if (*(u16 *)0x1F800002 & 1) {
        height = (u16)obj->y + 2;
    } else {
        height = (u16)obj->y - 2;
    }
    obj->y = height;
}

/* Starts the sinking: keeps the current y as 16.16 at 0x44. */
void Small_obj03_v1_sink_init(SMALL_OBJ03_HEIGHT_WORK *obj) {
    u8 step = obj->step + 1;

    obj->height_fixed = obj->y << 16;
    obj->step = step;
}

/* Moves the kept 16.16 y down the screen by 1.6 a frame. */
void Small_obj03_v1_sink_step(SMALL_OBJ03_HEIGHT_WORK *obj) {
    obj->height_fixed += 0x1999a;
}

extern void (*Small_obj03_v1_sink_step_tbl[])(u8 *);

/* Sinks while shaking: runs the step, then puts y at the upper half of 0x44 plus or minus 2
   by the frame counter. */
void Small_obj03_v1_act_sink(SMALL_OBJ03_HEIGHT_WORK *obj) {
    s32 height;
    u16 frame;

    Small_obj03_v1_sink_step_tbl[obj->step](obj);
    frame = *(u16 *)0x1F800002;
    height = ((s16 *)&obj->height_fixed)[1];
    obj->y = height;
    if (frame & 1) {
        obj->y = height + 2;
    } else {
        obj->y = height - 2;
    }
}

/* Runs the routine for the action byte. */
void Small_obj03_v1_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_v1_act_tbl[obj->act](obj);
}

/* Sets the matrix to identity. */
void Small_obj03_v2_act_reset(SMALL_OBJ03_WORK *obj) {
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
}

/* Starts the lift: identity matrix and the y of point 7 of the actor in scene slot 0, then next
   step. */
void Small_obj03_v2_lift_init(SMALL_OBJ_WORK *obj) {
    *obj->rotation = 0x1000;
    /* rotation[1] to rotation[4], then the translation of the matrix; offsets stay: member stores change the code. */
    M2C_FIELD(obj, s32 *, 0x1C) = 0;
    M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x24) = 0;
    M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x2C) = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    obj->y = *(u16 *)(Scene_actors + 0x1BA);
    obj->step++;
}

extern u8 *Small_obj03_v2_lift_tbl[];
void Small_obj03_line_effect_spawn(SMALL_OBJ_WORK *);

/* Lifted along with the actor in scene slot 0: whenever y is lower on the screen than a height
   above that actor's point 7, it is raised to that height, and it never comes down again. The
   height comes from a table by the actor's byte 0xE and animation frame. On the frames it is
   set it makes an effect one time in six. */
void Small_obj03_v2_lift_step(SMALL_OBJ03_WORK *obj) {
    SCENE_LEAD_BODY *host = Scene_actors;
    s32 index = host->lift_table_row;
    u8 *frame = host->anim_step;
    s16 height = host->joint7_y;
    s32 limit = Small_obj03_v2_lift_tbl[index][*frame];

    if (obj->y >= height - limit) {
        obj->y = height - limit;
        if (rand() % 6 == 0) {
            Small_obj03_line_effect_spawn(obj);
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Small_obj03_v2_act_lift(SMALL_OBJ_WORK *work) {
    Small_obj03_v2_lift_step_tbl[work->step](work);
}

extern void *Scene_actor_slot10;

/* Starts the rise: offset 0, and puts the object in scene slot 10 into action 1. */
void Small_obj03_v2_rise_init(SMALL_OBJ03_WORK *obj) {
    *(s32 *)&obj->xC = 0;
    obj->step++;
    ((SMALL_OBJ_WORK *)Scene_actor_slot10)->act = 1;
    ((SMALL_OBJ_WORK *)Scene_actor_slot10)->step = 0;
}

/* Rises 1.25 a frame (negative y is up); at 50 up it puts the object in scene slot 10 back to
   action 0. */
void Small_obj03_v2_rise_step(SMALL_OBJ_WORK *obj) {
    s32 height = *(s32 *)&obj->xC;

    height += 0xFFFEC000;

    if (height <= -0x320000) {
        obj->step++;
        ((u8 *)Scene_actor_slot10)[9] = 0;
        ((u8 *)Scene_actor_slot10)[0xA] = 0;
    }
    *(s32 *)&obj->xC = height;
    obj->y = height >> 16;
}

/* Does nothing. */
void Small_obj03_v2_rise_step2_none(void) {
}

extern void (*Small_obj03_v2_rise_step_tbl[])(u8 *);

/* Runs the routine for the step byte. */
void Small_obj03_v2_act_rise(SMALL_OBJ_WORK *obj) {
    s32 unused[4];

    Small_obj03_v2_rise_step_tbl[obj->step](obj);
}

/* Starts the way down: 0x12 frame shake timer for later, y kept as 16.16. */
void Small_obj03_v2_lower_init(SMALL_OBJ03_HEIGHT_WORK *obj) {
    obj->shake_timer = 0x12;
    obj->height_fixed = obj->y << 16;
    obj->step++;
}

/* Comes down 1.25 a frame until y passes 0, making an effect one frame in six. */
void Small_obj03_v2_lower_step(SMALL_OBJ03_HEIGHT_WORK *obj) {
    obj->height_fixed += 0x14000;
    obj->y = obj->height_fixed >> 16;
    if (rand() % 6 == 0) {
        Small_obj03_line_effect_spawn(obj);
    }
    if (obj->y > 0) {
        obj->step++;
    }
}

/* Shakes y by 2 about 0 until the timer at 0xC runs out, then rests at 0. */
void Small_obj03_v2_lower_shake(SMALL_OBJ_WORK *obj) {
    if (*(u16 *)0x1F800002 & 1) {
        obj->y = -2;
    } else {
        obj->y = 2;
    }
    if ((--obj->xC << 24) == 0) {
        obj->y = 0;
        obj->step++;
    }
}

/* Does nothing. */
void Small_obj03_v2_lower_step3_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Small_obj03_v2_act_lower(SMALL_OBJ_WORK *work) {
    Small_obj03_v2_lower_step_tbl[work->step](work);
}

/* Runs the routine for the action byte. */
void Small_obj03_v2_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_v2_act_tbl[obj->act](obj);
}

/* Does nothing. */
void Small_obj03_v5_act0_none(void) {
}

/* Starts the slide: keeps the current z as 16.16 at 0x44. */
void Small_obj03_v5_slide_init(SMALL_OBJ03_SLIDE_WORK *obj) {
    u8 step = obj->step + 1;

    obj->slide_z_fixed = obj->z << 16;
    obj->step = step;
}

/* Slides 2.5 a frame toward smaller z; no end of its own. */
void Small_obj03_v5_slide_step(SMALL_OBJ03_SLIDE_WORK *obj) {
    s32 z_fixed;

    z_fixed = obj->slide_z_fixed + 0xFFFD8000;
    obj->slide_z_fixed = z_fixed;
    obj->z = (s16) (z_fixed >> 0x10);
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Small_obj03_v5_act_slide(SMALL_OBJ_WORK *work) {
    Small_obj03_v5_slide_step_tbl[work->step](work);
}

/* Runs the routine for the action byte. */
void Small_obj03_v5_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_v5_act_tbl[obj->act](obj);
}

/* Does nothing. */
void Small_obj03_v3_act0_none(void) {
}

/* Starts a fall from rest: speed 0, 0x12 frame shake timer for later. */
void Small_obj03_v3_fall_init(SMALL_OBJ03_FALL_WORK *obj) {
    obj->shake_timer = 0x12;
    obj->fall_speed_fixed = 0;
    obj->step++;
}

/* Falls under gravity, throwing debris one frame in four. When y passes 0 it makes the landing
   effect and moves the scripted camera's target 16 down. */
void Small_obj03_v3_fall_step(SMALL_OBJ03_FALL_WORK *obj) {
    obj->fall_speed_fixed += 0x14E80;
    obj->y += obj->fall_speed_fixed >> 16;
    if (obj->y > 0) {
        Small_obj03_land_effect_spawn(obj);
        Sce_camera_target_y[0] += 0x100000;
        obj->step++;
    } else if ((rand() & 3) == 0) {
        Small_obj03_fall_effect_spawn(obj);
    }
}

/* Moves the scripted camera's target back by 16, ending the jolt, then next step. */
void Small_obj03_v3_fall_jolt_end(SMALL_OBJ_WORK *obj) {
    extern s32 Sce_camera_target_y[];

    Sce_camera_target_y[0] -= 0x100000;
    obj->step++;
}

/* Shakes y by 2 about 0 until the timer at 0xC runs out, then rests at 0. */
void Small_obj03_v3_fall_shake(SMALL_OBJ03_FALL_WORK *obj) {
    if (*(u16 *)0x1F800002 & 1) {
        obj->y = -2;
    } else {
        obj->y = 2;
    }
    if ((--obj->shake_timer << 24) == 0) {
        obj->y = 0;
        obj->step++;
    }
}

/* Does nothing. */
void Small_obj03_v3_fall_step4_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Small_obj03_v3_act_fall(SMALL_OBJ_WORK *work) {
    Small_obj03_v3_fall_step_tbl[work->step](work);
}

/* Runs the routine for the action byte. */
void Small_obj03_v3_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_v3_act_tbl[obj->act](obj);
}

/* When byte 0xC has been set: identity matrix, full colour, draw flags on; clears the byte. */
void Small_obj03_v8_show_try(SMALL_OBJ03_WORK *obj) {
    if ((s8)obj->xC != 0) {
        obj->rotation[0] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[2] = 0x1000;
        obj->rotation[3] = 0;
        obj->rotation[4] = 0x1000;
        obj->matrix_x = 0;
        obj->matrix_y = 0;
        obj->matrix_z = 0;
        obj->color = 0x808080;
        obj->xC = 0;
        obj->flags = (u8) (obj->flags | 6);
    }
}

/* Does nothing. */
void Small_obj03_v4_act0_none(void) {
}

/* Starts the face animation at cell 0. */
void Small_obj03_v4_face_init(SMALL_OBJ03_WORK *obj) {
    obj->face_cell = 0;
    obj->frame_count = 0;
    obj->step++;
}

typedef struct { u8 value, pad; } Cell8011381C;
extern Cell8011381C Small_obj03_face_cell_tbl[];
extern Cell8011381C Small_obj03_face_cell_v_tbl[];
u8 *Model_face_get(s32, s32);

/* Every third frame moves two faces of the model to the next of six texture cells. */
void Small_obj03_v4_face_step(SMALL_OBJ03_WORK *obj) {
    u8 *uv;

    if ((s8)++obj->frame_count == 3) {
        obj->frame_count = 0;
        uv = Model_face_get(obj->model, 0x10001);
        uv[0] = uv[2] = Small_obj03_face_cell_tbl[(s8)obj->face_cell].value + 1;
        uv[4] = uv[6] = Small_obj03_face_cell_tbl[(s8)obj->face_cell].value + 0x1F;
        uv[1] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 0x2F;
        uv[3] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 0x10;
        uv[5] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 0x3E;
        uv[7] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 1;
        uv = Model_face_get(obj->model, 0x10000);
        uv[0] = uv[2] = Small_obj03_face_cell_tbl[(s8)obj->face_cell].value + 0x1F;
        uv[4] = uv[6] = Small_obj03_face_cell_tbl[(s8)obj->face_cell].value + 0x3E;
        uv[1] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 0x3E;
        uv[3] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 1;
        uv[5] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 0x2F;
        uv[7] = Small_obj03_face_cell_v_tbl[(s8)obj->face_cell].value + 0x10;
        if ((s8)++obj->face_cell == 6) {
            obj->frame_count = 0;
            obj->step++;
        }
    }
}

void Small_obj03_push_effect_spawn(SMALL_OBJ_WORK *);

/* Moves toward smaller z for 7 frames, making an effect one frame in four, then jolts the
   scripted camera. */
void Small_obj03_v4_push_step(SMALL_OBJ03_WORK *obj) {
    if ((s8)++obj->frame_count == 7) {
        obj->frame_count = 0;
        obj->step++;
        Sce_camera_target_y[0] += 0x100000;
    }
    obj->z -= 0x49;
    if (!(rand() & 3)) {
        Small_obj03_push_effect_spawn(obj);
    }
}

/* Moves the scripted camera's target back by 16, ending the jolt, then next step. */
void Small_obj03_v4_push_jolt_end(SMALL_OBJ_WORK *obj) {
    extern s32 Sce_camera_target_y[];

    Sce_camera_target_y[0] -= 0x100000;
    obj->step++;
}

/* Moves back toward larger z for 2 frames. */
void Small_obj03_v4_recoil_step(SMALL_OBJ03_WORK *obj) {
    u8 frames;

    frames = obj->frame_count + 1;
    obj->frame_count = frames;
    if ((s8) frames == 2) {
        obj->step++;
    }
    obj->z += 0x20;
}

/* Does nothing. */
void Small_obj03_v4_push_step5_none(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Small_obj03_v4_act_push(SMALL_OBJ_WORK *work) {
    Small_obj03_v4_push_step_tbl[work->step](work);
}

/* Runs the routine for the action byte. */
void Small_obj03_v4_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_v4_act_tbl[obj->act](obj);
}

extern u8 *Scene_actor_slot7[];

/* Copies the position of the object in scene slot 7 + byte 0xC. */
void Small_obj03_v7_follow(SMALL_OBJ03_WORK *obj) {
    SMALL_OBJ_WORK *leader = Scene_actor_slot7[(s8)((u8 *)obj)[0xC]];

    obj->x = (u16)leader->x;
    obj->y = (u16)leader->y;
    obj->z = (u16)leader->z;
}

/* Makes effect 4 at the object's x and z, at height 0. */
void Small_obj03_land_effect_spawn(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 4;
        effect->variant = 0;
        effect->xC = 4;
        effect->xD = 0;
        effect->x = (u16)obj->x;
        effect->y = 0;
        effect->z = (u16)obj->z;
        effect->mode = 0;
        effect->act = 0;
    }
}

/* Makes effect 3 to one side of the object, at a random height and a little before or behind. */
void Small_obj03_fall_effect_spawn(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();
    s32 base;

    if (effect != 0) {
        rand();
        effect->flags = 1;
        effect->kind = 3;
        effect->variant = 0;
        effect->xC = 3;
        effect->xD = 0;
        effect->xF = 0;
        base = obj->x;
        effect->x = (rand() & 1) ? base - 0x182 : base + 0x182;
        effect->y = (u16)obj->y + (rand() & 0x1FF) - 0xCF;
        base = obj->z;
        effect->z = (rand() & 1) ? base - 0x40 : base + 0x40;
        effect->mode = 0;
        effect->act = 0;
    }
}

/* Makes effect 3 0x80 to one side of the object, 0x20 above it. */
void Small_obj03_push_effect_spawn(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = (u8 *)Effect_alloc();
    s32 x;

    if (effect != 0) {
        rand();
        effect->flags = 1;
        effect->kind = 3;
        effect->variant = 0;
        effect->xC = 3;
        effect->xD = 0;
        effect->xF = 0;
        x = obj->x;
        if (rand() & 1) {
            effect->x = x - 0x80;
        } else {
            effect->x = x + 0x80;
        }
        effect->y = (u16)obj->y - 0x20;
        effect->z = (u16)obj->z;
        effect->mode = 0;
        effect->act = 0;
    }
}

/* Makes effect 3 (byte 0xF set) at the object, spread at random along x. */
void Small_obj03_line_effect_spawn(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 3;
        effect->variant = 0;
        effect->xC = 3;
        effect->xD = 0;
        effect->xF = 1;
        effect->x = (u16)obj->x + (rand() & 0xFF) - 0x7F;
        effect->y = (u16)obj->y;
        effect->z = (u16)obj->z;
        effect->mode = 0;
        effect->act = 0;
    }
}

/* Does nothing. */
void Small_obj03_v6_none(void) {
}

/* Runs the routine for the variant byte. */
void Small_obj03_play(SMALL_OBJ_WORK *obj) {
    Small_obj03_variant_tbl[obj->variant](obj);
}

extern s32 (*Small_obj05_mode_tbl[])();

/* Entry of small object kind 0x05, a container that can be broken open: runs the routine for
   its mode, then clears the hit word at 0x30. */
void Small_obj05_main(SMALL_OBJ05_WORK *obj) {
    Small_obj05_mode_tbl[obj->mode]();
    obj->hit_word = 0;
}

void Small_obj05_play(void *arg);

/* Sets up a breakable container: model 0, life 0x22 when the high bits of the variant are set
   and 0xA0 when not, flags 0xE at 0x2C. The halfword at 0x3E is kept at 0x46 as the story flag that
   breaking it may set. Runs the play routine at once. */
void Small_obj05_init(SMALL_OBJ05_WORK *obj) {
    SMALL_OBJ05_FROM_2C *state = &obj->work_flags;

    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    *(s32 *)&obj->work_flags = 0;
    obj->hit_word = 0;
    obj->matrix_z = 0;
    obj->flags |= 6;
    Obj_model_set(obj, 0);
    obj->color = 0x808080;
    obj->work_flags = 0xE;
    obj->mode = 1;
    obj->act = 0;
    *(s16 *)&obj->step = 0;
    if (obj->variant & 0xF0) {
        obj->box_life = 0x22;
    } else {
        obj->box_life = 0xA0;
    }
    obj->story_flag = (u16)obj->param;
    state->hit_word = 0;
    state->matrix_z = 0;
    Small_obj05_play(obj);
}

s32 Small_obj05_damage_take(SMALL_OBJ05_WORK *work);

typedef struct { u16 x, y, z, pad; } Vec16_80113FEC;

typedef struct {
    u8 kind, group, pad2, look;
    u8 pad4[5];
    u8 routine;
    u8 padA[0x2C - 0xA];
    u16 flags;
    s16 random;
    u8 matrix[8];
    Vec16_80113FEC pos;
    s32 color;
} Actor_80113FEC;

#define actor ((Actor_80113FEC *)arg)

/* One frame of a container: takes a hit, runs its action and, while it is live and unbroken,
   queues it as something solid for others to touch and gives it a hit sphere a little above its
   position. The high bits of the variant pick the sphere's words. */
void Small_obj05_play(void *arg) {
    extern void (*Small_obj05_act_tbl[])();
    extern s32 Small_obj05_sphere_attack_tbl[];
    extern s32 Small_obj05_sphere_group_tbl[];

    if (actor->flags & 8) {
        actor->color = 0x808080;
    }
    actor->random = ((s32 (*)(void))rand)();
    if (actor->flags & 2) {
        ((s32 (*)(void *))Small_obj05_damage_take)(actor);
    }
    Small_obj05_act_tbl[actor->routine](actor);
    if (actor->kind & 1) {
        if (actor->routine != 1) {
            ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 5, -1, 0);
        }
        if ((actor->kind & 1) && (actor->flags & 4)) {
            actor->pos.y -= 0x80;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
                &actor->pos, 0xA0, 0, Small_obj05_sphere_group_tbl[actor->look >> 4], actor->group,
                actor->matrix, Small_obj05_sphere_attack_tbl[actor->look >> 4], 0, 0x80);
            actor->pos.y += 0x80;
        }
    }
}
#undef actor

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj05_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj05_act0(void) {
}

#include "stage_pop_item.h"

void Obj_drops_row_spawn(void *, void *, s32);
void Obj_riders_release(void *);
extern PopScale Small_obj05_swell_scale;

/* Breaking: flashes, makes an effect of kind 0x80, then swells for a few frames, frees itself and
   throws out its pickups. Variants with low digit 1 or 2 also set the story flag held at 0x46
   (low digit 1 takes pickup row 2). The scale it swells by is one shared value that is not set
   back afterwards. */
void Small_obj05_act_break(SMALL_OBJ05_WORK *obj) {
    SMALL_OBJ05_FROM_2C *state = &obj->work_flags;
    EFFECT80_WORK *effect;
    s32 contents;

    switch (obj->step) {
    case 0:
        obj->step = 1;
        obj->swell_timer = 1;
        obj->color = 0x808080;
        obj->work_flags &= 0xFFF7;
        Obj_riders_release(obj);
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0x42;
            *(PopVec *)&effect->pos_x = *(PopVec *)&obj->x;
            effect->pos_y -= 0x80;
        }
    case 1:
        if (--obj->swell_timer != 0) {
            break;
        }
        obj->step = 2;
        obj->swell_timer = 1;
        obj->color = 0x2E808080;
    case 2:
        if (++obj->swell_timer == 5) {
            Small_obj_free(obj);
            contents = obj->variant & 0xF;
            if (contents == 1) {
                Obj_drops_row_spawn(obj, &obj->x, 2);
                Sce_flag_on(obj->story_flag);
            } else {
                if (contents == 2) {
                    Sce_flag_on(obj->story_flag);
                }
                Obj_drops_row_spawn(obj, &obj->x, state->random_bits & 1);
            }
        } else {
            obj->color += 0xFFDFDFE0;
            Small_obj05_swell_scale.x += obj->swell_timer * 0x14;
            Small_obj05_swell_scale.y = Small_obj05_swell_scale.z = Small_obj05_swell_scale.x;
            ScaleMatrix(obj->rotation, &Small_obj05_swell_scale);
        }
        break;
    }
}

/* Reads the hit word at 0x30. A hit with a bit of 0x1C000000 takes its amount off the life at
   0x44 and at 0 starts action 1; any other hit only plays a sound. Always returns 1. */
s32 Small_obj05_damage_take(SMALL_OBJ05_WORK *obj) {
    s32 damage = obj->hit_word & 0xFFFFFF;

    if (damage != 0) {
        if (obj->hit_word & 0x1C000000) {
            obj->box_life -= damage;
            if (obj->box_life <= 0) {
                obj->act = 1;
                *(s16 *)&obj->step = 0;
                obj->work_flags &= 0xFFFD;
                Sound_call2(0xA2, &obj->x);
            } else {
                Sound_call2(0xA0, &obj->x);
            }
            obj->color = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, &obj->x);
        }
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Small_obj06_main(SMALL_OBJ_WORK *obj) {
    Small_obj06_mode_tbl[obj->mode](obj);
}

extern u8 *Small_obj06_spot_list_tbl[];

/* Sets up the object that runs this stage's trigger spots: mode 1, and clears the step word
   (offset 8) of every spot record in every area's list. */
void Small_obj06_init(SMALL_OBJ_WORK *obj) {
    s16 i;
    u8 *spots;
    u8 *spot;

    obj->mode = 1;
    obj->act = 0;
    *(s16 *)&obj->step = 0;
    for (i = 0; Small_obj06_spot_list_tbl[i] != (u8 *)-1; i++) {
        spots = Small_obj06_spot_list_tbl[i];
        if (spots != NULL) {
            spot = spots;
            while (*(s8 *)spot != -1) {
                ((s32 *)spot)[2] = 0;
                spot += 0x10;
            }
        }
    }
}

extern void (*Small_obj06_spot_tbl[])(u8 *, u8 *);
/* Keeps the player's map square (position in units of 512) at 0x38 and 0x3A, then runs the
   routine of every spot record of the loaded area; byte 0 of a record picks the routine and -1 ends
   the list. */
void Small_obj06_play(SMALL_OBJ_WORK *obj) {
    u8 *spot = Small_obj06_spot_list_tbl[Game_area_no];

    /* x; stays an offset: a member store changes the code. */
    M2C_FIELD(obj, s16 *, 0x38) = (s16)Player_pos >> 9;
    obj->y = (s16)Player_pos_z >> 9;
    while (*(s8 *)spot != -1) {
        Small_obj06_spot_tbl[*(s8 *)spot](obj, spot);
        spot += 0x10;
    }
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj06_free(void) {
    Small_obj_free();
}

/* Trigger spot: while flag 0x610 is clear, asks for a seek to XA clip 0 on every frame the player
   is in its box. The spot that shows the Buster instructions sets that flag. */
void Small_obj06_spot_buster_ready(s32 obj, TRIGGER_SPOT *spot) {
    if (Sce_flag_test(0x610) == 0) {
        switch (spot->step) {
        case 0:
        case 1:
            if (Small_obj06_spot_in_check(obj, spot) != 0) {
                spot->step = 1;
                Cd_xa_seek(0);
            }
            break;
        }
    }
}

s32 MojiTaskExec2(s32, s8);
s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Cd_xa_seek(s32);
s32 Small_obj06_spot_in_check(s32, TRIGGER_SPOT *);
extern s32 Moji_flag;
extern u8 Player_status_flag;

/* Trigger spot: in its box, shows its message (instructions for firing the Buster) and stops the
   pad and the other objects until the message closes; then sets flag 0x610. Skipped once flag
   0x622 is set. */
void Small_obj06_spot_buster_help(SMALL_OBJ_WORK *obj, s8 *spot) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x610) == 0) {
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot[8] = 1;
                MojiTaskExec2(0, spot[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Cd_xa_seek(5);
                Sce_flag_on(0x610);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

s32 MojiTaskExec2(s32, s8);
s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Cd_xa_seek(s32);
s32 Small_obj06_spot_in_check(s32, TRIGGER_SPOT *);
extern s32 Moji_flag;

/* Trigger spot: in its box, shows its message (a turn to the right) without stopping the player;
   when it closes, readies XA clip 6 and sets flag 0x612. */
void Small_obj06_spot_turn_right(s32 obj, TRIGGER_SPOT *spot) {
    s8 step;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x612) == 0)) {
        step = spot->step;
        switch (step) {                          /* irregular */
        case 0:
            if (Small_obj06_spot_in_check(obj, spot) != 0) {
                spot->step = 1;
                MojiTaskExec2(0, spot->message_no);
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Cd_xa_seek(6);
                Sce_flag_on(0x612);
            }
            break;
        }
    }
}

s32 MojiTaskExec2(s32, s8);
s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
s32 Small_obj06_spot_in_check(s32, TRIGGER_SPOT *);

/* Trigger spot: in its box, shows its message (asking about a door nearby) without stopping the
   player; sets flag 0x613 when it closes. */
void Small_obj06_spot_door_near(s32 obj, TRIGGER_SPOT *spot) {
    s8 step;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x613) == 0)) {
        step = spot->step;
        switch (step) {                          /* irregular */
        case 0:
            if (Small_obj06_spot_in_check(obj, spot) != 0) {
                spot->step = 1;
                MojiTaskExec2(0, spot->message_no);
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x613);
            }
            break;
        }
    }
}

s32 Small_obj06_spot_in_check(s32 actor, TRIGGER_SPOT *arg1);

/* Trigger spot: in its box, shows its message (a warning that this is the wrong way) and stops the
   player; the message number is one higher when the player's heading is outside 0x200 to 0x5FF.
   Sets flag 0x614 after. */
void Small_obj06_spot_wrong_way(SMALL_OBJ_WORK *obj, s8 *spot) {
    PLAYER_WORK *player;

    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x614) == 0) {
        player = Player_work;
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot[8] = 1;
                if (((Player_heading - 0x200) & 0xFFF) < 0x400) {
                    ((void (*)(s32, s32))MojiTaskExec2)(0, spot[1]);
                } else {
                    ((void (*)(s32, s32))MojiTaskExec2)(0, spot[1] + 1);
                }
                player->control |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x614);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

/* Trigger spot: while flag 0x615 is clear, asks for a seek to XA clip 0xA on every frame the
   player is in its box. The spot that warns of being surrounded sets that flag. */
void Small_obj06_spot_surround_ready(s32 obj, TRIGGER_SPOT *spot) {
    if (Sce_flag_test(0x615) == 0) {
        switch (spot->step) {
        case 0:
        case 1:
            if (Small_obj06_spot_in_check(obj, spot)) {
                spot->step = 1;
                Cd_xa_seek(0xA);
            }
            break;
        }
    }
}

typedef struct {
    u8 active;
    u8 pad1[0x13];
    s16 x;
    s16 pad16;
    s16 z;
    u8 pad1A[0x3A6];
} Object_80114AAC;
typedef struct {
    s8 pad0;
    s8 message;
    s8 left;
    s8 top;
    u16 width;
    u16 depth;
    s8 step;
    u8 pad9[3];
    s16 timer;
} Area_80114AAC;
extern Object_80114AAC Actor_pool[];

/* Trigger spot: with the player in its box and flag 0x607 set, shows its message (surrounded), then
   waits until no live actor stands inside the same box, shows the next message and sets flag 0x61F.
   Ends early once flag 0x60A is set; flag 0x622 skips the messages. */
void Small_obj06_spot_surround(s32 obj, Area_80114AAC *spot) {
    Object_80114AAC *enemy;
    s32 i;
    u32 x;
    u32 z;

    if (!Sce_flag_test(0x60A)) {
        switch (spot->step) {
        case 0:
            if (Small_obj06_spot_in_check(obj, spot) && Sce_flag_test(0x607)) {
                spot->step = 1;
                spot->timer = 0;
                Sce_flag_on(0x615);
                if (!Sce_flag_test(0x622)) {
                    MojiTaskExec2(0, spot->message);
                }
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000) || Sce_flag_test(0x622)) {
                for (i = 0, enemy = Actor_pool; i < 0x10; enemy++, i++) {
                    if (enemy->active & 1) {
                        x = (enemy->x >> 9) - spot->left;
                        z = (enemy->z >> 9) - spot->top;
                        if (x < spot->width && z < spot->depth) {
                            break;
                        }
                    }
                }
                if (i == 0x10) {
                    spot->step = 2;
                    if (!Sce_flag_test(0x622)) {
                        ((void (*)(s32, s32))MojiTaskExec2)(0, spot->message + 1);
                    }
                    Sce_flag_on(0x61F);
                }
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000) || Sce_flag_test(0x622)) {
                spot->step = 3;
            }
            break;
        }
    }
}

/* Trigger spot: in its box, shows its message (the door that is the way out) and stops the pad and
   other objects until it closes; then readies XA clip 14 and sets flag 0x616. */
void Small_obj06_spot_way_out(SMALL_OBJ_WORK *obj, s8 *spot) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x616) == 0) {
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot[8] = 1;
                MojiTaskExec2(0, spot[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Cd_xa_seek(14);
                Sce_flag_on(0x616);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

/* Trigger spot: in its box, shows its message (something right in front) and stops the pad and other
   objects until it closes; then readies XA clip 7 and sets flag 0x617. */
void Small_obj06_spot_watch_out(SMALL_OBJ_WORK *obj, s8 *spot) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x617) == 0) {
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot[8] = 1;
                MojiTaskExec2(0, spot[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Cd_xa_seek(7);
                Sce_flag_on(0x617);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

/* Trigger spot: after the player has stayed in its box at height -0xC1 for 90 frames, shows its
   message (try jumping up onto the platform) and stops the player; sets flag 0x618 when it closes. */
void Small_obj06_spot_platform(SMALL_OBJ_WORK *obj, TRIGGER_SPOT *spot) {
    s16 wait;

    if (Sce_flag_test(0x622) != 0 || Sce_flag_test(0x618) != 0) {
        return;
    }
    switch (spot->step) {
    case 0:
        if (Small_obj06_spot_in_check((s32)obj, spot) != 0 && *(s16 *)&Player_pos_y == -0xC1) {
            wait = spot->wait_frames;
            if (wait >= 0x5A) {
                spot->step = 1;
                MojiTaskExec2(0, spot->message_no);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
            } else {
                spot->wait_frames = wait + 1;
            }
        } else {
            spot->wait_frames = 0;
        }
        break;
    case 1:
        if (!(Moji_flag & 0x8000000)) {
            Cd_xa_seek(0x15);
            Sce_flag_on(0x618);
            Player_status_flag &= 0xBF;
            Obj_work_flag_change(0x27E, 2);
            obj->flags |= 1;
        }
        break;
    }
}

/* Trigger spot: in its box, shows its message (hold still) with the pad off; also sets flags 0x618
   and 0x60B, and flag 0x619 when the message closes. */
void Small_obj06_spot_hold_still(u8 *obj, s8 *spot) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x619) == 0) {
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot[8] = 1;
                MojiTaskExec2(0, spot[1]);
                Sce_flag_on(0x618);
                Sce_flag_on(0x60B);
                Player_status_flag |= 0x40;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x619);
                Player_status_flag &= ~0x40;
            }
            break;
        }
    }
}

/* Trigger spot: in its box, stops the player and the other objects, waits until the player is on the
   floor, then shows its message (a Reaverbot above) and sets flag 0x61A when it closes. */
void Small_obj06_spot_above(SMALL_OBJ_WORK *obj, TRIGGER_SPOT *spot) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x61A) == 0) {
        switch (spot->step) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot->step = 1;
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x256, 1);
                obj->flags |= 1;
            }
            break;
        case 1:
            if (*(s16 *)&Player_pos_y == Obj_ground_height_get(Player_work)) {
                spot->step = 2;
                MojiTaskExec2(0, spot->message_no);
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000)) {
                Sce_flag_on(0x61A);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x256, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

/* Trigger spot: in its box, shows its message (a barrier and a switch to find) unless flags 0x608
   and 0x609 are both set; sets flag 0x61B when it closes. */
void Small_obj06_spot_barrier(SMALL_OBJ_WORK *obj, s8 *spot) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x61B) == 0 &&
        (Sce_flag_test(0x608) == 0 || Sce_flag_test(0x609) == 0)) {
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                spot[8] = 1;
                MojiTaskExec2(0, spot[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x61B);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

/* Trigger spot: as long as flags 0x608 and 0x609 are not both set, shows in its box one of two
   messages about the barrier: its own number when flag 0x61B is set, else the next one. Sets flag
   0x61C after. */
void Small_obj06_spot_barrier_hint(SMALL_OBJ_WORK *obj, s8 *spot) {
    PLAYER_WORK *player;

    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x61C) == 0) {
        player = Player_work;
        switch (spot[8]) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0) {
                if (Sce_flag_test(0x608) == 0 || Sce_flag_test(0x609) == 0) {
                    spot[8] = 1;
                    if (Sce_flag_test(0x61B) != 0) {
                        ((s32 (*)(s32, s32))MojiTaskExec2)(0, spot[1]);
                    } else {
                        ((s32 (*)(s32, s32))MojiTaskExec2)(0, spot[1] + 1);
                    }
                    player->control |= 0x40;
                    Obj_work_flag_change(0x27E, 1);
                    obj->flags |= 1;
                }
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x61C);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

s32 MojiTaskExec2(s32, s8);
s32 Obj_work_flag_change(s32, s32);
s32 Sce_flag_off(s32);
s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
extern u8 Player_status_flag;

/* Trigger spot with no box test: flag 0x60E (a solid prop was examined) shows its message (a faint
   energy trace; try breaking it) and clears that flag. Sets flag 0x61D when it closes. */
void Small_obj06_spot_energy_trace(SMALL_OBJ_WORK *obj, TRIGGER_SPOT *spot) {
    s8 step;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x61D) == 0)) {
        step = spot->step;
        switch (step) {                          /* irregular */
        case 0:
            if (Sce_flag_test(0x60E) != 0) {
                spot->step = 1;
                MojiTaskExec2(0, spot->message_no);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
                Sce_flag_off(0x60E);
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x61D);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

/* Trigger spot: in its box, shows its message (a big blip ahead and the radio breaking up); when it
   closes, sets flags 0x61E and 0x622. Flag 0x622 turns off most of the other spots. */
void Small_obj06_spot_big_blip(SMALL_OBJ_WORK *obj, TRIGGER_SPOT *spot) {
    s8 step;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x61E) == 0)) {
        step = spot->step;
        switch (step) {                          /* irregular */
        case 0:
            if (Small_obj06_spot_in_check((s32) obj, spot) != 0) {
                spot->step = 1;
                MojiTaskExec2(0, spot->message_no);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                obj->flags |= 1;
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x61E);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x27E, 2);
                obj->flags |= 1;
                Sce_flag_on(0x622);
            }
            break;
        }
    }
}

/* Trigger spot: in its box with flag 0x620 set, stops the player, waits 60 frames and shows its
   message (the explanation of refractors). Sets flag 0x621 after. Until it has started, flag 0x620
   is cleared every frame, so the flag counts only in the frame it was set. */
void Small_obj06_spot_refractor_help(SMALL_OBJ_WORK *obj, TRIGGER_SPOT *spot) {
    if (Sce_flag_test(0x621) == 0) {
        switch (spot->step) {
        case 0:
            if (Small_obj06_spot_in_check((s32)obj, spot) != 0 && Sce_flag_test(0x620) != 0) {
                spot->step = 1;
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x256, 1);
                obj->flags |= 1;
                spot->wait_frames = 0x3C;
            }
            Sce_flag_off(0x620);
            break;
        case 1:
            if ((s16)--spot->wait_frames < 0) {
                spot->step = 2;
                Obj_work_flag_change(0x20, 1);
                MojiTaskExec2(0, spot->message_no);
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x621);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x276, 2);
                obj->flags |= 1;
            }
            break;
        }
    }
}

void Cd_read_comb(s32);
void Screen_fade_start(s32);
void Cd_queue_wait();
extern s16 Screen_fade_state;
extern s32 St00_weapon_pick_file_tbl[];
extern u32 Small_obj06_weapon_pick_wait;

/* Spot routine 17, which no spot list of this stage uses: looks like a leftover weapon chooser. After
   a delay and in its box, fades, shows its message, and takes the answer plus 1 as the weapon
   number: loads that weapon's file from the disc and puts the number at player 0x170. Sets flag
   0x608 after. */
void Small_obj06_spot_weapon_pick(s32 obj, s8 *spot) {
    PLAYER_WORK *player;
    s32 weapon;

    if (Sce_flag_test(0x608) == 0) {
        player = Player_work;
        switch (spot[8]) {
        case 0:
            spot[8] = 1;
            player->control |= 0x40;
        case 1:
            if (Small_obj06_weapon_pick_wait > 0x3C) {
                if (Small_obj06_spot_in_check(obj, spot) != 0) {
                    spot[8] = 2;
                    Screen_fade_start(0xA);
                }
            } else {
                Small_obj06_weapon_pick_wait++;
            }
            break;
        case 2:
            if (Screen_fade_state == 0) {
                spot[8] = 3;
                MojiTaskExec2(0, spot[1]);
                Obj_work_flag_change(0x2FF, 5);
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000)) {
                spot[8] = 4;
                weapon = Moji_flag + 1;
                Cd_read_comb(St00_weapon_pick_file_tbl[(s8)weapon]);
                Cd_queue_wait();
                player->weapon_right_no = weapon;
                Obj_work_flag_change(0x2FF, 0xA);
                Screen_fade_start(2);
            }
            break;
        case 4:
            if (Screen_fade_state == 0) {
                player->control &= 0xBF;
                Sce_flag_on(0x608);
            }
            break;
        }
    }
}

/* Returns 1 when the map square at 0x38 and 0x3A of the object lies in the spot's box: left and top
   are the signed bytes 2 and 3 of the record, width and depth the halfwords at 4 and 6. */
s32 Small_obj06_spot_in_check(s32 obj, TRIGGER_SPOT *spot) {
    TRIGGER_SPOT *rec = spot;

    if ((u16)((u16)((SMALL_OBJ_WORK *)obj)->x - (s8)((u8 *)rec)[2]) < rec->width &&
        (u16)((u16)((SMALL_OBJ_WORK *)obj)->y - (s8)((u8 *)rec)[3]) < rec->depth) {
        return 1;
    }
    return 0;
}

/* Entry: runs the mode routine. */
void Small_obj07_main(SMALL_OBJ_WORK *obj) {
    Small_obj07_mode_tbl[obj->mode](obj);
}

/* Sets up a wall that rises from the floor (variant 0) or its floor switch (any other variant),
   and frees itself once flag 0x607 is set. The wall starts flat (mode 1) and keeps the model of the
   map block under it and model 0x40500 to swap in. */
void Small_obj07_init(SMALL_OBJ07_WORK *obj) {
    s32 block;

    if (Sce_flag_test(0x607)) {
        Small_obj_free(obj);
        return;
    }
    obj->flags |= 6;
    Obj_model_set(obj, (s32)(&obj->variant));
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->color = 0x808080;
    if (obj->variant != 0) {
        obj->mode = 5;
    } else {
        obj->mode = 1;
        *(s16 *)&obj->rotation[2] = 0;
        block = Map_cell_get((u16 *)(&obj->x));
        obj->map_cell = block;
        obj->old_block_model = Map_block_models[block].value;
        obj->raised_block_model = Model_find(0x40500);
    }
    Sce_flag_off(0x607);
}

/* Wall waiting flat: when flag 0x607 is set (the switch was stepped on), swaps in the block model
   kept at 0x30 and starts rising. */
void Small_obj07_play(SMALL_OBJ07_WORK *obj) {
    if (Sce_flag_test((s32)0x607) != 0) {
        obj->timer = 8;
        obj->mode++;
        Sound_call2((s32)0x119, &obj->x);
        Map_block_models[obj->map_cell].value = obj->raised_block_model;
    }
}

void Sound_call2(s32, void *);
void Camera_swing_set(s32);

/* The wall rises over 8 frames (the matrix element at 0x20 is its height scale), then shakes the
   camera. */
void Small_obj07_rise(SMALL_OBJ07_WORK *obj) {
    u8 timer;

    timer = obj->timer - 1;
    obj->timer = timer;
    if (!(timer & 0xFF)) {
        obj->mode++;
        Camera_swing_set(0x1E);
        Sound_call2(0x118, &obj->x);
    }
    *(s16 *)&obj->rotation[2] = (s16) ((8 - obj->timer) << 9);
}

s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Sound_call2(s32, void *);

/* The wall stands until flag 0x61F is set; then it sets flag 0x60A and starts sinking. */
void Small_obj07_stand(SMALL_OBJ07_WORK *obj) {
    if (Sce_flag_test(0x61F) != 0) {
        obj->timer = 0x40;
        obj->mode++;
        Sce_flag_on(0x60A);
        Sound_call2(0x119, &obj->x);
    }
}

extern void Sound_voice_off(s32);

/* The wall sinks over 64 frames, puts the old block model back with 16 left and frees itself. */
void Small_obj07_sink(SMALL_OBJ07_WORK *obj) {
    u8 time = --obj->timer;

    if (time == 0) {
        Sound_voice_off(0xF);
        Small_obj_free(obj);
    } else {
        if (time == 0x10) {
            Map_block_models[obj->map_cell].value = obj->old_block_model;
        }
        *(s16 *)&obj->rotation[2] = obj->timer << 6;
    }
}

/* Floor switch: waits until the player is within 0x3C of it on X and Z and near its height, then
   sets flag 0x607. */
void Small_obj07_switch_wait(SMALL_OBJ07_WORK *obj) {
    u32 width = 0x78;
    u32 height;
    u32 diff;

    if (width < (u32)(*(s16 *)&Player_pos - obj->x + 0x3C) || width < (u32)(*(s16 *)&Player_pos_z - obj->z + 0x3C)) {
        return;
    }
    diff = *(s16 *)&Player_pos_y - obj->y + 0xA;
    height = 0xAA;
    if (height < diff) {
        return;
    }
        Sce_flag_on(0x607);
        Sound_call2(0x11E, &obj->x);
        obj->timer = 0x10;
        obj->mode++;
}

/* The switch sinks flat over 16 frames. */
void Small_obj07_switch_sink(SMALL_OBJ07_WORK *obj) {
    u8 timer;

    timer = obj->timer - 1;
    obj->timer = timer;
    if (!(timer & 0xFF)) {
        obj->mode++;
    }
    *(s16 *)&obj->rotation[2] = (s16) (obj->timer << 8);
}

/* Moves the object on to the next mode. */
void Small_obj07_mode7(SMALL_OBJ_WORK *obj) {
    obj->mode++;
}

/* Does nothing. */
void Small_obj07_mode8(void) {
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj07_mode9(void) {
    Small_obj_free();
}

/* Entry: runs the mode routine. */
void Small_obj08_main(SMALL_OBJ_WORK *obj) {
    Small_obj08_mode_tbl[obj->mode](obj);
}

typedef struct { s32 x; s32 y; s32 z; s32 pad; } Slot80115EAC;
typedef struct { u8 b[8]; } Quad80115EAC;
extern Quad80115EAC quads80115EAC[] asm("Small_obj08_barrier_uv_tbl");
extern u16 Small_obj08_barrier_point_y[];
extern u8 Small_obj08_model_id_tbl[];
extern u8 Small_obj08_examine_box[];
extern u8 Small_obj08_target_examine_box[];
extern Slot80115EAC slots80115EAC[] asm("Small_obj08_hit_slot_tbl");

/* Sets up a breakable target (variants below 0x80, life 100 at byte 0xA) or a part of the barrier
   they power (0x80 up). A target whose flag is set (0x608, or 0x609 when the low five bits are not
   0) frees itself; a barrier part only when both are set. */
void Small_obj08_init(SMALL_OBJ08_BARRIER_WORK *obj) {
    u32 n;
    u8 kind;
    s32 flag;
    s32 slot;
    u8 *points;
    MODEL_MESH *mesh;

    obj->flags |= 6;
    kind = obj->variant;
    if (kind >= 0x80) {
        if (Sce_flag_test(0x608) && Sce_flag_test(0x609)) {
            goto remove;
        }
        n = 1;
        Obj_model_set(obj, (s32) &n);
        obj->color = 0x2808080;
        obj->examine_box = Small_obj08_target_examine_box;
    } else {
        flag = 0x608;
        if (kind & 0x1F) {
            flag = 0x609;
        }
        if (Sce_flag_test(flag)) {
        remove:
            Small_obj_free(obj);
            return;
        }
        n = 0;
        obj->act = 0;
        Obj_model_set(obj, (s32) &n);
        obj->color = 0x808080;
        obj->examine_box = Small_obj08_examine_box;
    }
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    if (obj->variant < 0x80) {
        *(s16 *)&obj->rotation[0] = *(s16 *)&obj->rotation[2] = *(s16 *)&obj->rotation[4] = 0x200;
        obj->y -= 0x20;
    }
    RotMatrixY((obj->variant & 0x60) << 5, obj->rotation);
    slots80115EAC[obj->variant & 1].x = 0;
    slots80115EAC[obj->variant & 1].y = 0;
    slots80115EAC[obj->variant & 1].z = 0;
    slots80115EAC[obj->variant & 1].pad = 0;
    if (obj->variant >= 0x80) {
        if (obj->variant == 0x81) {
            for (n = 0; n < 0x10; n++) {
                quads80115EAC[n] = *(Quad80115EAC *) Model_face_get((s32)obj->model, n | 0x10000);
            }
            mesh = ((MODEL_DATA *)obj->model)->parts;
            n = 0;
            points = mesh->points;
            do {
                Small_obj08_barrier_point_y[n] = *(u16 *)&((EffectVecS *)points)[n++].y;
            } while (n < 0x19);
        }
        obj->mode = 5;
        obj->step = 0;
        obj->flags |= 0x40;
        if (obj->variant & 0x4F) {
            slot = Map_cell_get((u16 *) (&obj->x));
            obj->map_cell = slot;
            obj->old_block_model = Map_block_models[slot].value;
            obj->swap_block_model = Model_find(((s32 *)Small_obj08_model_id_tbl)[obj->variant & 0xF]);
        }
    } else {
        obj->mode = 1;
        obj->step = 0x64;
    }
    obj->sound_timer = (rand() & 7) * 3;
}

#include "stage_hit_slot.h"

/* A target: flickers, can be examined (which sets flag 0x60E) and takes hits from its hit sphere.
   When the damage is more than the life left, or the hit has bit 0x20000000, it starts to topple
   and sets flag 0x608 or 0x609 for its variant. */
void Small_obj08_play(SMALL_OBJ08_TARGET_WORK *obj) {
    extern s32 Player_examine_obj[];
    extern HitSlot Small_obj08_hit_slot_tbl[];
    s32 ratan2(s32, s32);
    HitVec vec;
    s32 damage;
    s32 left;

    damage = Small_obj08_hit_slot_tbl[obj->variant & 1].hit & 0xFFFFFF;
    if (damage != 0) {
        obj->color = 0xFFFFFF;
    } else {
        if (--obj->act == 0) {
            obj->act = ((rand() & 8) + 1) << 1;
            obj->color = 0xFFC080;
            Sound_call2(0x11C, &obj->x);
        } else {
            obj->color = 0x808080;
        }
    }
    if (Player_examine_obj[0] == (s32)obj) {
        Sce_flag_on(0x60E);
        Player_examine_obj[0] = 0;
        obj->examine_box = 0;
    }
    if (Sce_flag_test(0x61D) != 0) {
        Player_examine_obj[0] = 0;
        obj->examine_box = 0;
    }
    if (obj->step - damage < 0 || (Small_obj08_hit_slot_tbl[obj->variant & 1].hit & 0x20000000)) {
        vec = Small_obj08_hit_slot_tbl[obj->variant & 1].push;
        if (vec.w == 0) {
            obj->fall_heading = -ratan2(vec.x, -vec.z);
        }
        obj->timer = 0x10;
        obj->color = 0x808080;
        obj->mode++;
        Sound_call2(0xA2, &obj->x);
        if (obj->variant & 0x1F) {
            Sce_flag_on(0x609);
        } else {
            Sce_flag_on(0x608);
        }
    } else {
        obj->step -= damage;
        Small_obj08_hit_slot_tbl[obj->variant & 1].hit = 0;
        if (damage != 0) {
            Sound_call2(0xA0, &obj->x);
        }
    }
    vec = *(HitVec *)&obj->x;
    vec.y -= 0x28;
    Hit_sphere_add(&vec, 0x50, 0, 0x8000, obj->id, &Small_obj08_hit_slot_tbl[obj->variant & 1], 0x4000000, 0x800000, 0);
    Obj_solid_add((UpdateActor *)obj, 5, -1, 0);
}

s32 SquareRoot0(s32);
s32 ratan2(s32, s32);
void func_8007BAC8(s32, void *);

/* The broken target topples away from the hit over 16 frames, then throws three effects of kind
   0x83 in a row. */
void Small_obj08_topple(SMALL_OBJ08_TARGET_WORK *obj) {
    s32 scale[4];
    s32 unused[8];
    u8 *matrix = obj->rotation;
    EFFECT83_WORK *piece;
    s32 gone;
    s32 lean;
    s32 i;

    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    RotMatrixY((obj->variant & 0x60) << 5, matrix);
    ((void (*)(s32, void *))RotMatrixY)(-obj->fall_heading, matrix);
    gone = 0x10 - obj->timer;
    lean = 0x1000 - (gone * 16) * gone;
    func_8007BAC8(ratan2(SquareRoot0(0x1000000 - lean * lean), lean), matrix);
    ((void (*)(s32, void *))RotMatrixY)(obj->fall_heading, matrix);
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(matrix, scale);
    if (--obj->timer == 0) {
        obj->timer = 8;
        obj->mode++;
        for (i = 0; i < 3; i++) {
            piece = Effect_alloc();
            if (piece != NULL) {
                piece->flags = 1;
                piece->kind = 0x83;
                piece->variant = 2;
                piece->pos_x = (u16)obj->x - (((rsin(obj->fall_heading) << 6) * i) >> 12);
                piece->pos_y = (u16)obj->y - 0x10;
                piece->pos_z = (u16)obj->z - (((rcos(obj->fall_heading) << 6) * i) >> 12);
            }
        }
    }
}

/* Waits for the count at byte 0xB, then moves on. */
void Small_obj08_topple_wait(SMALL_OBJ08_WORK *obj) {
    u8 timer;

    timer = obj->timer - 1;
    obj->timer = timer;
    if (!(timer & 0xFF)) {
        obj->mode++;
    }
}

/* Makes a blast (effect kind 0x80) 100 units off the object along its heading, then ends it (mode 9
   frees). */
void Small_obj08_blast_spawn(SMALL_OBJ08_TARGET_WORK *obj) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x82;
        effect->pos_x = (u16)obj->x - ((rsin(obj->fall_heading) * 100) >> 12);
        effect->pos_y = (u16)obj->y;
        effect->pos_z = (u16)obj->z - ((rcos(obj->fall_heading) * 100) >> 12);
    }
    obj->mode = 9;
}

#include "stage_w4_glow_quad.h"
void Model_face_uv_set(s32, s32, GlowQuadUv *);
extern GlowQuadUv Small_obj08_barrier_uv_tbl[];

/* A barrier part while it is up: variant 0xA0 scrolls its texture and shakes its points; all flicker
   and, with variant bit 0x40, repeat a sound. With one of flags 0x608 and 0x609 set it is dimmer;
   with both, variants with a bit of 0x4F swap the block model under them and it starts to fade. */
void Small_obj08_barrier_play(SMALL_OBJ08_BARRIER_WORK *obj) {
    GlowQuadUv uv;
    u32 i;
    u8 phase;
    u8 *points;
    s32 size;
    s32 jitter;
    s32 spare[4];

    if (obj->variant == 0xA0) {
        obj->step += 2;
        if (obj->step >= 0x40) {
            obj->step = 0;
        }
        phase = obj->step;
        for (i = 0; i < 0x10; i++) {
            uv = Small_obj08_barrier_uv_tbl[i];
            uv.u0 = Small_obj08_barrier_uv_tbl[i].u0 + phase;
            uv.u1 = Small_obj08_barrier_uv_tbl[i].u1 + phase;
            uv.u2 = Small_obj08_barrier_uv_tbl[i].u2 + phase;
            uv.u3 = Small_obj08_barrier_uv_tbl[i].u3 + phase;
            Model_face_uv_set((s32)obj->model, i | 0x10000, &uv);
        }
        points = *(u8 **)(((MODEL_DATA *)obj->model)->parts + 0x24);
        for (i = 0; i < 0x19; i++) {
            jitter = (rand() & 7) - 4;
            ((EffectVecS *)points)[i].y = Small_obj08_barrier_point_y[i] - jitter;
        }
    }
    (obj->sound_timer)++;
    if (Sce_flag_test(0x608) != 0 || Sce_flag_test(0x609) != 0) {
        if (Sce_flag_test(0x608) != 0 && Sce_flag_test(0x609) != 0) {
            if (obj->variant & 0x4F) {
                *(s32 *)&Map_block_models[obj->map_cell] = obj->swap_block_model;
            }
            obj->timer = 8;
            obj->mode++;
        }
        size = (rand() & 0x1F) + 0x10;
        obj->color = (size << 16) | ({ s32 t = (size << 8) | 0x2000000; t; }) | size;
        if ((u32)obj->sound_timer >= 0x1F && (obj->variant & 0x40)) {
            Sound_call2(0x11B, &obj->x);
            obj->sound_timer = 0;
        }
    } else {
        size = (rand() & 0x3F) + 0x40;
        obj->color = (size << 16) | ({ s32 t = (size << 8) | 0x2000000; t; }) | size;
        if ((u32)obj->sound_timer >= 0x19 && (obj->variant & 0x40)) {
            Sound_call2(0x11A, &obj->x);
            obj->sound_timer = 0;
        }
    }
}

/* Fades the tint from the count at byte 0xB down to nothing, then ends the object (mode 9 frees). */
void Small_obj08_fade(SMALL_OBJ08_WORK *obj) {
    s32 shade = obj->timer << 3;

    obj->color = ((shade << 16) | 0x2000000) | (shade << 8) | shade;
    if (--obj->timer == 0) {
        obj->mode = 9;
    }
}

/* Moves the object on to the next mode. */
void Small_obj08_mode7(SMALL_OBJ_WORK *obj) {
    obj->mode++;
}

/* Moves the object on to the next mode. */
void Small_obj08_mode8(SMALL_OBJ_WORK *obj) {
    obj->mode++;
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj08_mode9(void) {
    Small_obj_free();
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

extern void (*Effect02_mode_tbl[])();
extern void (*Effect02_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect02_main(EFFECT02_WORK *effect) {
    void (*handler)();

    if (effect->is_particle == 0) {
        handler = Effect02_emit_tbl[effect->variant];
    } else {
        handler = Effect02_mode_tbl[effect->mode];
    }
    handler();
}

/* Emitter, variant 0: every 4th frame spawns one particle (size 3, 24 frames) scattered about the emitter.
 * Does not free itself here. */
void Effect02_emit0(EFFECT02_WORK *emitter) {
    EFFECT02_WORK *particle;
    s32 r;

    if (!(emitter->frame_count & 3)) {
        particle = Effect_alloc();
        particle->flags = 3;
        particle->kind = 2;
        particle->xC = 2;
        particle->variant = 0;
        particle->is_particle = 1;
        particle->color_no = (u8)emitter->color_no;
        particle->x = (u16)emitter->x;
        particle->y = (u16)emitter->y;
        particle->z = (u16)emitter->z;
        particle->x += rand() % 20 - 10;
        particle->y += (rand() >> 8) % 38 - 19;
        particle->z += (rand() >> 4) % 20 - 10;
        if ((s8)particle->color_no == 7) {
            particle->sprite_texture = 0x3D48000E;
        } else {
            particle->sprite_texture = 0x3D48002E;
        }
        particle->sprite_color = 0x2E000000;
        particle->sprite_u = 0xA0;
        particle->sprite_v = 0x60;
        particle->sprite_size = 3;
        particle->frame_count = 0x18;
    }
    emitter->frame_count++;
}

extern s32 Effect02_color_unit_tbl[];

/* Emitter, variant 1: every 8th frame spawns one particle of its variant; frees itself once the counter
 * reaches 0x11. */
void Effect02_emit1(EFFECT02_WORK *emitter) {
    EFFECT02_WORK *particle;

    if (!(emitter->frame_count & 7)) {
        particle = Effect_alloc();
        particle->flags = 3;
        particle->kind = 2;
        particle->variant = 1;
        particle->xC = 2;
        particle->is_particle = 1;
        particle->color_no = (u8)emitter->color_no;
        particle->x = (u16)emitter->x;
        particle->z = (u16)emitter->z;
        particle->y = (u16)emitter->y;
        if (particle->color_no == 7) {
            particle->sprite_texture = 0x3C880006;
        } else {
            particle->sprite_texture = 0x3C880026;
        }
        particle->sprite_color = (Effect02_color_unit_tbl[particle->color_no] << 7) | 0x2E000000;
        particle->sprite_u = 0x80;
        particle->sprite_size = 1;
        particle->frame_count = 0x20;
        particle->size_speed = 0x100;
        particle->sprite_v = 0;
        particle->size_fixed = (u16)particle->sprite_size << 8;
    }
    if (++emitter->frame_count >= 0x11) {
        Effect_free(emitter);
    }
}

/* Does nothing. */
void Effect02_emit2_none(void) {
}

/* A particle's mode 0, run every frame. Variant 0 brightens, then darkens in its last 8 frames; variant 1
 * darkens while its size grows ever more slowly. Byte 0xB counts the life down, then mode 1. */
void Effect02_particle_run(EFFECT02_WORK *particle) {
    switch (particle->variant) {
    case 0:
        if (particle->frame_count >= 9) {
            particle->sprite_color += Effect02_color_unit_tbl[particle->color_no] << 3;
        } else {
            particle->sprite_color -= Effect02_color_unit_tbl[particle->color_no] << 4;
        }
        break;
    case 1:
        particle->sprite_color -= Effect02_color_unit_tbl[particle->color_no] << 2;
        particle->size_fixed += particle->size_speed;
        particle->size_speed -= 8;
        particle->sprite_size = (u32)particle->size_fixed >> 8;
        break;
    case 2:
        break;
    }
    if (--particle->frame_count == 0) {
        particle->mode++;
    }
}

/* Mode 1: frees the effect. */
void Effect02_free(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect03_mode_tbl[])();
extern void (*Effect03_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect03_main(EFFECT03_WORK *effect) {
    void (*handler)();

    if (effect->is_particle == 0) {
        handler = Effect03_emit_tbl[effect->variant];
    } else {
        handler = Effect03_mode_tbl[effect->mode];
    }
    handler();
}

extern u16 Effect03_u_tbl;

/* Emitter, variant 0: spawns one small particle on frames 0 and 4, a little off the emitter (byte 0xF
 * picks its height and size), then goes to mode 1 as a particle and is freed. */
void Effect03_emit0(u8 *emitter) {
    u8 *spark;

    if (!(((EFFECT03_WORK *)emitter)->act & 3)) {
        spark = Effect_alloc();
        if (spark == NULL) {
            return;
        }
        ((EFFECT03_WORK *)spark)->flags = 3;
        ((EFFECT03_WORK *)spark)->kind = 3;
        ((EFFECT03_WORK *)spark)->xC = 3;
        ((EFFECT03_WORK *)spark)->variant = 0;
        ((EFFECT03_WORK *)spark)->is_particle = 1;
        ((EFFECT03_WORK *)spark)->xE = 0;
        *(u16 *)&((EFFECT03_WORK *)spark)->x = ((EFFECT03_WORK *)emitter)->x + (rand() & 7) - 3;
        if (((EFFECT03_WORK *)emitter)->size_class == 0) {
            *(u16 *)&((EFFECT03_WORK *)spark)->y = ((EFFECT03_WORK *)emitter)->y + 0x30;
        } else {
            *(u16 *)&((EFFECT03_WORK *)spark)->y = ((EFFECT03_WORK *)emitter)->y + 0x18;
        }
        *(u16 *)&((EFFECT03_WORK *)spark)->z = ((EFFECT03_WORK *)emitter)->z + (rand() & 7) - 3;
        /* sprite_texture and sprite_color; stays an offset: a member store changes the code. */
        *(s32 *)(spark + 0x14) = 0x3D080026;
        *(s32 *)(spark + 0x18) = 0x2C804040;
        ((EFFECT03_WORK *)spark)->sprite_u = Effect03_u_tbl;
        ((EFFECT03_WORK *)spark)->sprite_v = 0;
        if (((EFFECT03_WORK *)emitter)->size_class == 0) {
            *(u16 *)&((EFFECT03_WORK *)spark)->sprite_size = 0x30;
        } else {
            *(u16 *)&((EFFECT03_WORK *)spark)->sprite_size = 0x18;
        }
        ((EFFECT03_WORK *)spark)->mode = 0;
        ((EFFECT03_WORK *)spark)->step = 1;
    }
    if (((EFFECT03_WORK *)emitter)->act >= 4) {
        ((EFFECT03_WORK *)emitter)->mode++;
        ((EFFECT03_WORK *)emitter)->is_particle++;
    }
    ((EFFECT03_WORK *)emitter)->act++;
}

/* Does nothing. */
void Effect03_emit1_none(void) {
}

/* Does nothing. */
void Effect03_emit2_none(void) {
}

/* A particle's mode 0, run every frame: adds 6 to Y, takes the next texture u from the table and goes to mode 1
 * at the -1 that ends it. */
void Effect03_particle_run(EFFECT_WORK *particle) {
    particle->y += 6;
    particle->sprite_u = (&Effect03_u_tbl)[particle->step];
    particle->step++;
    if (((s16 *)&Effect03_u_tbl)[particle->step] == -1) {
        particle->mode++;
    }
}

/* Mode 1: frees the effect. */
void Effect03_free(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect04_mode_tbl[])();
extern void (*Effect04_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect04_main(EFFECT_WORK *effect) {
    void (*handler)();

    if ((s8)effect->xD == 0) {
        handler = Effect04_emit_tbl[effect->variant];
    } else {
        handler = Effect04_mode_tbl[effect->mode];
    }
    handler();
}

void Effect04_pieces_spawn();

/* Emitter, variant 0: on frames 0 and 4 spawns a set of pieces, then turns into a mode 1 effect and is freed. */
void Effect04_emit0(EFFECT_WORK *emitter) {
    if (!(emitter->act & 3)) {
        Effect04_pieces_spawn();
    }
    if ((u8) emitter->act >= 4U) {
        emitter->mode++;
        emitter->xD++;
    }
    emitter->act++;
}

typedef struct { u8 frame; s8 dy; u8 time; s8 dz; } Step80117640;
extern Step80117640 steps80117640[] asm("Effect04_step_tbl");

/* A piece's mode 0, run every frame: moves it in Z by byte 0xE and in Y by the table row, which also gives the
 * texture u and the growth; a row with time 0 ends it. */
void Effect04_piece_run(EFFECT_WORK *piece) {
    u8 time;
    u8 dx = piece->xE;
    s8 dy = steps80117640[piece->step].dy;
    piece->z += (s8) dx;
    piece->y += dy;
    time = piece->act - 1;
    piece->sprite_u = steps80117640[piece->step].frame;
    piece->sprite_size += steps80117640[piece->step].dz;
    piece->act = time;
    if (piece->act == 0) {
        piece->step++;
        piece->act = steps80117640[piece->step].time;
        if (piece->act == 0) {
            piece->mode++;
        }
    }
}

/* Mode 1: frees the effect. */
void Effect04_free(void) {
    ((void (*)())Effect_free)();
}

/* Spawns 24 pieces about the emitter, 12 to each side in Z, spread along X, with random size, speed and time. */
void Effect04_pieces_spawn(EFFECT_WORK *emitter) {
    extern u8 Effect04_step_tbl[];
    EFFECT_WORK *piece;
    s16 i;
    s32 off;
    s32 sum;
    s32 spread;
    s16 row;

    for (i = 0; i < 0x18; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->flags = 3;
            piece->kind = 4;
            piece->xC = 4;
            piece->xD = 1;
            piece->variant = 0;
            if (i < 0xC) {
                piece->z = (u16)((u16)emitter->z + ((rand() & 0xF) - 0x40)) - 7;
                piece->xE = -(rand() & 0xF) + 7;
            } else {
                piece->z = (u16)((u16)emitter->z + ((rand() & 0xF) + 0x40)) - 7;
                piece->xE = (rand() & 7) + 8;
            }
            spread = (rand() & 0x3F) - 0x180;
            row = i % 12;
            off = row << 6;
            off += 0x40;
            sum = (u16)emitter->x + off;
            piece->x = sum + spread - 0x1F;
            piece->y = (u16)emitter->y;
            piece->sprite_texture = 0x3D48002E;
            piece->sprite_color = 0x2E403028;
            piece->sprite_u = Effect04_step_tbl[0];
            piece->sprite_v = 0;
            piece->sprite_size = (rand() & 7) + 0x1D;
            piece->mode = 0;
            piece->act = Effect04_step_tbl[2] + (rand() & 3);
            piece->step = 0;
        }
    }
}

extern void (*Effect05_mode_tbl[])();
extern void (*Effect05_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect05_main(EFFECT05_WORK *effect) {
    void (*handler)();

    if (effect->is_particle == 0) {
        handler = Effect05_emit_tbl[effect->variant];
    } else {
        handler = Effect05_mode_tbl[effect->mode];
    }
    handler();
}

/* Emitter: spawns one particle of its kind and variant when the counter is 0 and 16, then frees itself. */
void Effect05_emit(EFFECT05_WORK *emitter) {
    EFFECT05_WORK *particle;

    if (!(emitter->frame_count & 0xF)) {
        particle = Effect_alloc();
        particle->flags = 3;
        particle->kind = emitter->particle_kind;
        particle->variant = emitter->variant;
        particle->particle_kind = emitter->particle_kind;
        particle->is_particle = 1;
        particle->color_type = (u8)emitter->color_type;
        particle->x = (u16)emitter->x;
        particle->y = (u16)emitter->y;
        particle->z = (u16)emitter->z;
        if ((s8)particle->color_type == 7) {
            particle->sprite_texture = 0x3D48000E;
        } else {
            particle->sprite_texture = 0x3D48002E;
        }
        particle->sprite_color = 0x2E000000;
        particle->sprite_u = 0xA0;
        particle->sprite_v = 0x60;
        particle->sprite_size = 0x10;
        if (particle->variant == 0) {
            particle->frame_count = 0x4E;
        } else {
            particle->frame_count = 0xF0;
        }
    }
    if (emitter->frame_count >= 0x10) {
        Effect_free(emitter);
    }
    emitter->frame_count++;
}

extern s32 Effect05_color_unit_tbl[];

/* A particle's mode 0, run every frame: fades its colour in over the first 16 frames. Variant 0 also fades out
 * over the last 32. Byte 0xB counts the life down, then mode 1. */
void Effect05_particle_run(EFFECT05_WORK *arg0) {
    EFFECT05_WORK *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a->variant) {
    case 0:
        c = a->frame_count;
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            a->sprite_color = a->sprite_color - (Effect05_color_unit_tbl[(s8)((u8 *)a)[0xE]] << 2);
        }
        break;
    case 1:
        if (a->frame_count < 0xE1) {
            break;
        }
add:
        a->sprite_color = a->sprite_color + (Effect05_color_unit_tbl[(s8)((u8 *)a)[0xE]] << 3);
        break;
    }
    a->frame_count--;
    if (a->frame_count == 0) {
        a->mode++;
    }
}

/* Mode 1: frees the effect. */
void Effect05_free(void) {
    ((void (*)())Effect_free)();
}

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
void Effect06_orbit_run(void *arg) {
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
void Effect06_glow_init(glow)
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

#define work ((u8 *)arg)
/* Each frame the glow sits at its offset from the parent, turned to the parent's heading; it grows up to 0x90
 * and cycles four pictures. Every 4th frame it spawns one circling piece at a random angle and radius. */
void Effect06_glow_run(EFFECT06_WORK *arg) {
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

void Effect06_orbit_run(void *);
void Effect06_glow_init();
void Effect06_glow_run(EFFECT06_WORK *);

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
void Effect06_glow2_init(glow)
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

void Effect06_glow2_init();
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
void Effect06_flash_piece_run(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))Effect06_flash_run)(actor);
}
#undef actor

/* Goes to the next mode. */
void Effect06_mode_next(effect)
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

void Effect06_flash_piece_run(void *);
void Effect06_mode_next();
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

/* Spawns one spark (given variant, 30 frames) at the point, which it first moves by 0 to 3 on each axis; keeps
 * two angles and the emitter's address for the drift. */
void Effect09_spark_spawn(u16 *pos, s16 pitch, s16 yaw, s32 owner, u8 kind) {
    EFFECT09_WORK *spark = Effect_alloc();

    if (spark != NULL) {
        spark->flags = 1;
        spark->kind = 9;
        spark->variant = kind;
        spark->xC = 9;
        spark->xD = 1;
        spark->frame_count = 0x1E;
        spark->sprite_texture = 0x3D48002E;
        spark->sprite_u = (rand() & 3) * 32 + 0x20;
        spark->sprite_v = 0;
        spark->sprite_color = 0x2E202020;
        spark->sprite_size = 6;
        pos[0] += rand() & 3;
        pos[1] += rand() & 3;
        pos[2] += rand() & 3;
        spark->pos_fixed_x = (s16)pos[0] << 16;
        spark->pos_fixed_y = (s16)pos[1] << 16;
        spark->pos_fixed_z = (s16)pos[2] << 16;
        spark->drift_pitch = pitch;
        spark->drift_yaw = yaw;
        spark->emitter = owner;
    }
}

/* Spawns an emitter of effect kind 9 at a point with two angles, which give the direction its sparks drift. */
void Effect09_spawn(s16 *pos, s32 pitch, s32 yaw) {
    EFFECT09_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 9;
        effect->xC = 9;
        effect->xD = 0;
        effect->frame_count = 0;
        effect->pos_fixed_x = pos[0] << 16;
        effect->pos_fixed_y = pos[1] << 16;
        effect->pos_fixed_z = pos[2] << 16;
        effect->drift_pitch = pitch;
        effect->drift_yaw = yaw;
    }
}

void ApplyMatrixLV(void *, void *, void *);

/* A spark: dims and grows each frame and is freed after its life in byte 0xE. Variant 1 also moves at the
 * emitter's speed along the two angles. */
void Effect09_spark_run(EFFECT09_WORK *spark) {
    s32 matrix[8];
    s32 step[4];
    s32 moved[4];
    s32 x;
    s32 angle;
    s32 y;
    s32 z;

    if (spark->mode == 0) {
        spark->flags |= 2;
    }
    if (--*(s8 *)&spark->frame_count == 0) {
        Effect_free(spark);
        return;
    }
    spark->sprite_color += 0xFFFEFEFF;
    ((u16)spark->sprite_size)++;
    if (spark->variant != 0) {
        step[0] = 0;
        step[1] = 0;
        step[2] = ((EFFECT09_WORK *)spark->emitter)->drift_speed;
        matrix[1] = 0;
        matrix[2] = 0x1000;
        matrix[3] = 0;
        matrix[4] = 0x1000;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        angle = spark->drift_pitch;
        matrix[0] = 0x1000;
        func_8007BAC8(angle, matrix);
        RotMatrixY(spark->drift_yaw, matrix);
        ApplyMatrixLV(matrix, step, moved);
        spark->pos_fixed_x += moved[0];
        spark->pos_fixed_y += moved[1];
        spark->pos_fixed_z += moved[2];
    }
    x = ((s16 *)&spark->pos_fixed_x)[1];
    y = ((s16 *)&spark->pos_fixed_y)[1];
    z = ((s16 *)&spark->pos_fixed_z)[1];
    spark->x = x;
    spark->y = y;
    spark->z = z;
}

/* Emitter: one still spark a frame for 15 frames, then two drifting sparks a frame with the speed rising by 1,
 * until byte 0xE reaches 30. */
void Effect09_emit_run(emitter)
    u8 *emitter;
{
    s16 pos[4];
    s32 v;

    if (((EFFECT09_WORK *)emitter)->mode == 0) {
        ((EFFECT09_WORK *)emitter)->drift_speed = 0x10000;
        ((EFFECT09_WORK *)emitter)->mode++;
    }
    v = ((s16 *)&((EFFECT09_WORK *)emitter)->pos_fixed_x)[1];
    pos[0] = v;
    v = ((s16 *)&((EFFECT09_WORK *)emitter)->pos_fixed_y)[1];
    pos[1] = v;
    v = ((s16 *)&((EFFECT09_WORK *)emitter)->pos_fixed_z)[1];
    pos[2] = v;
    switch (((EFFECT09_WORK *)emitter)->act) {
    case 0:
        if ((s8)++((EFFECT09_WORK *)emitter)->frame_count == 0xF) {
            ((EFFECT09_WORK *)emitter)->act++;
        }
        Effect09_spark_spawn(pos, ((EFFECT09_WORK *)emitter)->drift_pitch, ((EFFECT09_WORK *)emitter)->drift_yaw, emitter, 0);
        break;
    case 1:
        Effect09_spark_spawn(pos, ((EFFECT09_WORK *)emitter)->drift_pitch, ((EFFECT09_WORK *)emitter)->drift_yaw, emitter, 1);
        Effect09_spark_spawn(pos, ((EFFECT09_WORK *)emitter)->drift_pitch, ((EFFECT09_WORK *)emitter)->drift_yaw, emitter, 1);
        ((EFFECT09_WORK *)emitter)->frame_count++;
        ((EFFECT09_WORK *)emitter)->drift_speed += 0x10000;
        if ((s8)((EFFECT09_WORK *)emitter)->frame_count == 0x1E) {
            Effect_free(emitter);
        }
        break;
    }
}

void Effect09_emit_run();

/* Runs the emitter's routine while byte 0xD is 0, else the routine of a spawned piece. */
void Effect09_main(EFFECT_WORK *effect) {
    if ((s8)effect->xD == 0) {
        Effect09_emit_run();
        return;
    }
    Effect09_spark_run(effect);
}

/* Entry: runs the mode routine. */
void Effect0F_main(EFFECT_WORK *obj) {
    Effect0F_mode_tbl[obj->mode](obj);
}

RODATA_FILE(07);
#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->phase.bytes.life_timer == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFDFDFE0;
        effect->size += 8;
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
    s16 size = effect->size;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->size = size - 8;
        effect->sprite_color -= effect->color_step;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->act == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFF5F5F6;
        effect->size += effect->xC;
        effect->act--;
    }
}

/* Entry: runs the mode routine. */
void Eve_work01_main(EVE_OBJ_WORK *obj) {
    Eve_work01_mode_tbl[obj->mode](obj);
}

void Close_EVE_WORK(void *work);
extern s32 Eve_work01_model_tbl[];
extern u8 Eve_work01_uv_save[];

#define PART_DATA(slot, field) ((void *)(*(u32 *)(*(u8 **)(*(u8 **)(actor + (slot)) + (field)) + 8) & 0xFFFFFF))

/* Finds three models (closes itself if one is missing) and saves the first texture words of two meshes of each
 * for the scrolling. Goes to mode 1. */
void Eve_work01_init(u8 *actor) {
    u32 i;
    s32 model;
    u8 *self = actor;

    for (i = 0; i < 3; i++) {
        model = Model_find(Eve_work01_model_tbl[i]);
        if (model == 0) {
            Close_EVE_WORK(self);
            return;
        }
        ((EVE_WORK01_OBJ_WORK *)actor)->model_address[i] = model & 0xFFFFFF;
    }
    ((EVE_WORK01_OBJ_WORK *)actor)->mode++;
    ((EVE_WORK01_OBJ_WORK *)actor)->scroll = 0;
    ((EVE_WORK01_OBJ_WORK *)actor)->unk_14 = 0;
    ((EVE_WORK01_OBJ_WORK *)actor)->cycle_frame = 0;
    func_800176DC(PART_DATA(0x18, 0x18), Eve_work01_uv_save, 1);
    func_800176DC(PART_DATA(0x18, 0x1C), Eve_work01_uv_save + 0x20, 1);
    func_800176DC(PART_DATA(0x1C, 0x18), Eve_work01_uv_save + 0x40, 1);
    func_800176DC(PART_DATA(0x1C, 0x1C), Eve_work01_uv_save + 0x60, 1);
    func_800176DC(PART_DATA(0x20, 0x18), Eve_work01_uv_save + 0x80, 1);
    func_800176DC(PART_DATA(0x20, 0x1C), Eve_work01_uv_save + 0xA0, 1);
}

typedef struct {
    s32 file, offset, kind;
    u32 count;
} Picture_8011917C;

typedef struct {
    u8 u, v;
} Corner_8011917C;

typedef struct {
    u8 pad0[0x18];
    struct {
        u8 pad0[8];
        u32 packet;
    } *mesh;
} Model_8011917C;

typedef struct {
    u8 pad0[0xB];
    u8 frame;
    s32 scroll;
    u8 pad10[0x18 - 0x10];
    Model_8011917C *models[3];
} Actor_8011917C;

extern Picture_8011917C Eve_work01_quad_tbl[];
void Model_quads_get(s32 *, s32, s32, s32);
void Quad_uv_get(Corner_8011917C *, s32, s32);
void Quad_uv_set(s32, s32, Corner_8011917C *);

/* Scrolls textures: three models and four sets of quads move one texel in u each frame, wrapping after 64. */
void Eve_work01_play(Actor_8011917C *work) {
    s32 info[4];
    Corner_8011917C corners[4];
    s32 wrapped = 0;
    u32 i, j;
    s32 step;
    u32 *packet;
    u32 *row;
    s32 offset;

    work->scroll += 0x1000;
    if (work->scroll > 0x3FFFF) {
        work->scroll -= 0x40000;
        wrapped = 1;
    }
    j = (work->scroll >> 12) & 0x3F;
    work->frame++;
    if (work->frame << 7 >= 0x800) {
        work->frame = 0;
    }
    step = j | (j << 16);
    for (i = 0; i < 3; i++) {
        packet = (u32 *)(work->models[i]->mesh->packet & 0xFFFFFF);
        for (j = 0, offset = i * 0x40, row = (u32 *)(Eve_work01_uv_save + offset); j < 8; j += 2) {
            packet[0] = row[j] + step;
            packet[1] = *(u32 *)(Eve_work01_uv_save + (j + 1) * 4 + offset) + step;
            packet += 2;
        }
    }
    for (i = 0; i < 4; i++) {
        Model_quads_get(info, Model_find(Eve_work01_quad_tbl[i].file), Eve_work01_quad_tbl[i].offset, Eve_work01_quad_tbl[i].kind);
        for (j = 0; j < Eve_work01_quad_tbl[i].count; j++) {
            Quad_uv_get(corners, info[2], j);
            corners[0].u++;
            corners[1].u++;
            corners[2].u++;
            corners[3].u++;
            if (wrapped) {
                corners[0].u -= 0x40;
                corners[1].u -= 0x40;
                corners[2].u -= 0x40;
                corners[3].u -= 0x40;
            }
            Quad_uv_set(info[2], j, corners);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work03_main(EVE_OBJ_WORK *obj) {
    Eve_work03_mode_tbl[obj->mode](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *Eve_work03_palette_tbl[];

/* Starts the palette animation for this variant and goes to mode 1. */
void Eve_work03_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = Eve_work03_palette_tbl[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (Palette_anim_next(anim) != 0) {
        Effect_free(anim);
    }
    anim->pad4[4] = 1;
}

extern s32 Eve_work03_v1_steps_ptr;

/* Takes the next palette step when the current one is over and writes the colours. Variant 1 goes back to the start
 * of its own step list, and to mode 2, once the step with colour index low byte 0x70 has begun. The Effect_free on
 * a -1 is not reached: the count is past the step's length whenever the next step is asked for. */
void Eve_work03_play(EVE_WORK03_OBJ_WORK *work) {
    PALETTE_STEP *step = work->current_step;
    s32 Palette_anim_next();
    void Eve_work03_palette_write();

    if (work->step_duration < (s8)++work->step_timer && Palette_anim_next()) {
        Effect_free(work);
    }
    if (work->variant == 1 && step->colour_index_low == 0x70) {
        s32 next = Eve_work03_v1_steps_ptr;

        work->mode = 2;
        work->first_step = work->current_step = next;
    }
    Eve_work03_palette_write(work);
}

s32 Palette_anim_next(PaletteAnim *anim);
void Eve_work03_palette_write(SequenceWork *work);

/* Mode 2: takes the next palette step when the current one is over and writes the colours. The last step repeats;
 * the Effect_free on a -1 is not reached. */
void Eve_work03_mode2(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && Palette_anim_next(work)) {
        Effect_free(work);
    }
    Eve_work03_palette_write(work);
}

#include "stage_palette_range.h"
extern PaletteRange Eve_work03_range_tbl[];

/* Same as writePalette, with the smaller stack frame of this caller. */
static inline void writePaletteShort(PaletteAnim *anim, s32 first, u16 blend, s32 count) {
    s32 i;
    s32 unused[2]; /* Never used, but the original stack frame has room for it. */

    if (blend) {
        for (i = 0; i < count; i++) {
            s32 from = anim->from[i];
            s32 to = anim->to[i];
            s32 red = from & 0x1F;
            s32 green = (from & 0x3E0) >> 5;
            s32 blue = (from & 0x7C00) >> 10;
            s32 redStep = ((to & 0x1F) - red) * anim->timer / anim->duration;
            s32 greenStep = (((to & 0x3E0) >> 5) - green) * anim->timer / anim->duration;
            s32 blueStep = (((to & 0x7C00) >> 10) - blue) * anim->timer / anim->duration;

            red += redStep;
            green += greenStep;
            blue += blueStep;
            Palette_buf[first + i] = red | (green << 5 | 0x8000) | (blue << 10);
        }
    } else if (anim->timer == 0) {
        func_800176DC(anim->from, &Palette_buf[first], count / 16);
    }
}

/* Writes the animation's 16 colours to the palette range that the variant's table row names, blended between
 * two steps if the row says so. */
void Eve_work03_palette_write(SequenceWork *work) {
    PaletteAnim *anim = (PaletteAnim *)work;
    s32 first = Eve_work03_range_tbl[anim->kind].first;
    u16 blend = Eve_work03_range_tbl[anim->kind].blend;

    writePaletteShort(anim, first, blend, 16);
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
void Eve_work04_main(EVE_OBJ_WORK *obj) {
    Eve_work04_mode_tbl[obj->mode](obj);
}

extern PaletteStep *Eve_work04_palette_tbl[];

/* Starts the palette animation chosen by byte 3, the variant. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = Eve_work04_palette_tbl[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (Palette_anim_next2(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 Palette_anim_next2(PaletteAnim *anim);
void Eve_work04_palette_write(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && Palette_anim_next2(work)) {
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
s32 Palette_anim_next2(PaletteAnim *anim) {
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

void *Small_obj_alloc_at(s32);
/* Spawns a small object of kind 0 in the highest free slot, then closes itself. */
void Eve_work21_main(EVE_OBJ_WORK *work) {
    s32 i;
    SMALL_OBJ_WORK *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot->flags = 1;
            slot->kind = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

