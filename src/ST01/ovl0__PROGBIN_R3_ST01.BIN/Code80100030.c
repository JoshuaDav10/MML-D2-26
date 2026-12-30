#include "common.h"
#include "memory_map.h"
#include "rock_neo/scene.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/game.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Eve_work20_mode_tbl[])(void *);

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
extern s8 Area_change_pos_from_list;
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

/* Sets up the area being entered: background layers from the area's table, the map grid record at
 * 0x1F800040 (cells and block records), the objects of its placement list and its block looks.
 * The last call, with 0, disarms the map display. */
void Stage_area_enter(void) {
    s8 *area_no = &Game_area_no;
    s32 area;
    void *list;

    Bg_init(Stage_area_bg_tbl[*area_no]);
    area = *area_no;
    list = Stage_obj_list_tbl[area];
    STAGE_TEX_SLOT->w = Map_area_grids[area].w;
    STAGE_TEX_SLOT->h = Map_area_grids[area].h;
    STAGE_TEX_SLOT->x = Map_area_grids[area].x;
    STAGE_TEX_SLOT->y = Map_area_grids[area].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[area].data;
    STAGE_TEX_SLOT->buffer = MEM_STAGE_IDX;
    STAGE_TEX_SLOT->table = Stage_area_exit_tbl[area];
    Obj_list_create(list, Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area_no]], &Stage_area_light_tbl[*area_no]);
    Area_map_set(0);
}

extern s32 Sce_area_work;
extern s8 Game_area_no;
extern s32 (*St01_area_tbl[])();

/* Runs the routine of the current area, picked by area number, on the area routine's work. */
void Stage_event_check(void) {
    St01_area_tbl[Game_area_no](&Sce_area_work);
}

s32 Screen_fade_start(s32);
s32 Sce_event_start(s32);
extern s16 Screen_fade_state;
extern s8 Disp_env_hold;

/* Area routine that starts scene 0x47: fades out to black (fade 8), waits for the end of the fade,
 * starts the scene and clears the flag that keeps the main loop from setting the display and
 * draw environments (set once at start-up, by Sys_init). Step 2 does nothing more. */
void St01_area0_run(SCE_AREA_WORK *area_work) {
    switch (area_work->step) {
    case 0:
        Screen_fade_start(8);
        (area_work->step)++;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_event_start(0x47);
            Disp_env_hold = 0;
            (area_work->step)++;
        }
        break;
    case 2:
        break;
    }
}

/* Does nothing. */
void St01_area1_run(void) {
}

/* Does nothing. */
void St01_area2_run(void) {
}

/* Does nothing. */
void St01_area3_run(void) {
}

/* Does nothing. */
void St01_area4_run(void) {
}

/* Does nothing. */
void St01_empty_after_area4(void) {
}

extern u8 Bg_layers[];
extern u16 Bg_layer0_pixel_x[];
extern u16 Bg_layer1_speed_x;
extern u16 Bg_layer2_speed_x;

/* Routine that scene 0x47's cue runs each frame; the frame count is the cue's clock.
 * At 0: sets the x scroll of background layer 0 to 0x82 and stops drawing it, lowers the automatic
 * x speed of layers 1 and 2 (by 0x10 and 0x38) and sets the actor of scene slot 0 to action 1.
 * At 0x898: draws layer 0 again; after that lowers its x scroll by 1 every 3 frames until it is
 * -0xB, which slides the layer to the right on the screen. */
void Scene47_cue_layers_run(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layer0_pixel_x[0] = 0x82;
        Bg_layers[0] &= 0xFD; /* Clear layer 0's draw flag. */
        Bg_layer2_speed_x -= 0x38;
        Bg_layer1_speed_x -= 0x10;
        {
            /* The dereferenced array spelling preserves the original instructions. */
            OBJ_WORK *actor = (OBJ_WORK *)*scene->actors;
            actor->act = 1;
            actor->step = 0;
        }
        scene->timer = 3;
    }
    if (scene->cue_time == 0x898) {
        Bg_layers[0] |= 2; /* Set layer 0's draw flag. */
    }
    if (scene->cue_step == 0 && scene->cue_time >= 0x899) {
        if (--scene->timer == 0) {
            scene->timer = 3;
            if ((s16)--Bg_layer0_pixel_x[0] == -0xB) {
                scene->cue_step++;
            }
        }
    }
}

s32 Sce_camera_start(s32, s32, s32);
s32 Sce_actor_spawn(s32 *);
extern s32 *Sce_camera_script;
extern s32 Scene47_actor_entry;
extern s32 Scene47_camera_script;
extern s32 Scene47_cue_tbl;

/* Starts what scene 0x47 shows: the scripted camera and its script, the cue list (its first cue
 * carries the routine run each frame) and the scene's actor from a spawn entry. */
void Scene47_cue_start(SCENE_WORK *scene) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &Scene47_camera_script;
    scene->cue = (u8 *)&Scene47_cue_tbl;
    Sce_actor_spawn(&Scene47_actor_entry);
}

/* Calls the routine of the current cue with the scene work until the shot number
 * is 0xFF, the end of the cue list. The original already has the scene pointer
 * in the first argument register, so the call needs no explicit move. */
s32 Sce_cue_run(SCENE_WORK *scene) {
    if (scene->shot != 0xFF) {
        ((SCENE_CUE *)scene->cue)->run(scene);
    }
}

/* Scene 0x47. Takes hold of the player, stops the music, plays a streamed XA clip, then starts the
 * camera, cues and actor. It runs until the cue list reaches shot 0xFF or the scene is skipped,
 * fades out, frees actors, big actors, shots and stage effects (not event works), stops the clip,
 * clears the title demonstration bit (0x80 of Game_work + 0x82) and ends in the title task, one
 * title state further on. */
void Scene47_main(SCENE_WORK *scene) {
    extern u8 Player_work[];
    extern u8 Game_start_flags[];
    extern u8 Code800133D8_work[];
    extern u8 Title_task[];
    extern s8 Title_step;
    extern s8 Camera_mode;
    s32 Pl_control_take_try();
    s32 Pl_control_return();
    s32 Sound_seq_stop_all();
    s32 Cd_xa_control();
    s32 Cd_xa_play();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    s32 Sce_camera_move();
    s32 Sce_cue_update();
    s32 Camera_reset();
    s32 Task_chain();
    s32 Sce_cue_run();
    s32 Obj_work_flag_change();

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(Player_work) != 0) {
            Sce_camera_start(0, 0, 0);
            scene->step++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        Cd_xa_play(0x2000001E);
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check() != 0) {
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
        Screen_fade_start(2);
        Scene47_cue_start(scene);
        scene->step++;
        /* fallthrough */
    case 5:
        if (Screen_fade_state == 0 && (*scene->cue == 0xFF || Sce_skip_check() != 0)) {
            Screen_fade_start(0xA);
            scene->step = 0xA;
        }
        /* fallthrough */
    case 10:
        Sce_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 0xA && Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            Pl_control_return(Player_work);
            Camera_mode = 1;
            Camera_reset();
            Game_start_flags[0] &= 0x7F;
            scene->active = 0;
            Title_step = 0;
            Code800133D8_work[0]++; /* Advance the title state. */
            Task_chain(Title_task);
        }
        break;
    }
}

/* Does nothing. */
void Actor0A_r71_act0_none(void) {
}

#include "stage_st01_scroller.h"

s32 Actor_free();

/* Action 1 of this actor: moves its position in steps. x is lowered by 1 every 4 frames and y
 * raised by 1 every 5 (y grows downwards, so the actor sinks) until y reaches 0xDC; then x alone
 * goes on until it is below -0x121; 30 frames later the actor is freed. From the scene's spawn
 * point (x 0x35C) that takes some 4600 frames, and the scene's cue lasts 3100. */
void Actor0A_r71_act_drift(ScrollerSt01 *actor) {
    switch (actor->state) {
    case 0:
        actor->timerA = 4;
        actor->timerB = 5;
        actor->state++;
        break;
    case 1:
        if (--actor->timerA <= 0) {
            actor->timerA = 4;
            actor->x--;
        }
        if (--actor->timerB <= 0) {
            actor->y++;
            actor->timerB = 5;
            if (actor->y >= 0xDC) {
                actor->state++;
            }
        }
        break;
    case 2:
        if (--actor->timerA <= 0) {
            actor->x--;
            actor->timerA = 4;
            if (actor->x < -0x121) {
                actor->timerA = 0x1E;
                actor->state++;
            }
        }
        break;
    case 3:
        if (--actor->timerA <= 0) {
            Actor_free();
        }
        break;
    }
}

s32 Obj_model_set(void *, s32);
s32 Obj_anim_set(void *, s32, s32);
extern void (*Actor0A_r71_act_tbl[])(void *);

/* Actor kind 0x0A, routine 71. First frame: model by kind (any variant), scale 0x20 on each
 * axis, colour 0x4210, heading a quarter turn, draw bit set. Each frame: runs the action picked
 * by the action field, then sets animation 0 at step 0 again, so the pose never advances. */
void Actor0A_r71_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Obj_model_set(actor, 0);
        /* The original writes the scale halfwords in pairs with word stores. */
        *(s32 *)&actor->scale_x = 0x200020;
        *(s32 *)&actor->scale_z = 0x20;
        actor->color = 0x4210;
        actor->heading = 0x400;
        actor->body_box = 0;
        actor->examine_box = 0;
        actor->flags |= 2;
        actor->mode++;
    }
    Actor0A_r71_act_tbl[actor->act](actor);
    Obj_anim_set(actor, 0, 0);
}

/* These fields belong to event kind 0x20. Its frame count and picture row
 * occupy bytes that other object kinds use for different purposes. */
typedef struct {
    u8 x0[8];
    u8 mode;
    s8 x9, xA;
    u8 frame_count;
    u8 xC[0x1A - 0xC];
    s16 top_row;
} EVE_WORK20;

/* Entry: runs the mode routine. */
void Eve_work20_main(EVE_WORK20 *obj) {
    Eve_work20_mode_tbl[obj->mode](obj);
}

/* Mode 0: clears bytes 9 to 0xB, starts the picture row at -0xBE (above the picture) and goes
 * to mode 1. */
void Eve_work20_init(EVE_WORK20 *work) {
    work->x9 = 0;
    work->xA = 0;
    work->frame_count = 0;
    work->top_row = -0xBE;
    work->mode = (u8) (work->mode + 1);
}

s32 Close_EVE_WORK(void *);
void Eve_work20_line_draw(void *, s32, s32, s32);

/* Draws a 176-line window on a picture 0x400 rows high, one quad for each screen line: 16 lines
 * fading in, 0x90 at full brightness, 16 fading out. The picture moves up 1 row every 3 frames
 * (frame_count counts them); the event work is closed when the top row reaches 0x400. */
void Eve_work20_play(EVE_WORK20 *work) {
    s32 line;
    s32 level;
    s32 top_row = work->top_row;

    for (line = 0; line < 0x10; line++) {
        s32 semi_trans;
        level = line << 3;
        semi_trans = 0x02000000;
        Eve_work20_line_draw(work, line + 0x20, top_row + line, (line << 19) | ((line << 11) | semi_trans) | level);
    }
    for (line = 0; line < 0x90; line++) {
        s32 offset = line + 0x10;
        Eve_work20_line_draw(work, line + 0x30, top_row + offset, 0x02808080);
    }
    for (line = 0; line < 0x10; line++) {
        s32 fade = 0x10 - line;
        s32 offset = line + 0xA0;
        s32 semi_trans;
        level = fade << 3;
        semi_trans = 0x02000000;
        Eve_work20_line_draw(work, line + 0xC0, top_row + offset, (fade << 19) | ((fade << 11) | semi_trans) | level);
    }
    if (++work->frame_count >= 3) {
        work->frame_count = 0;
        (work->top_row)++;
    }
    if (work->top_row >= 0x400) {
        Close_EVE_WORK(work);
    }
}

#include "stage_st01_linequad.h"

/* Queues a textured quad one line high and 0xFF wide at screen line `screen_y`, showing row
 * `tex_row` (0 to 0x3FF, else nothing) of a picture that spans four texture pages of 256 rows.
 * `color` carries the brightness and the semi-transparency bit. `work` is not used. */
void Eve_work20_line_draw(void *work, s32 screen_y, s32 tex_row, s32 color) {
    LineQuadSt01 *p;

    if (tex_row >= 0) if (tex_row < 0x400) {
        p = *(LineQuadSt01 **)0x1F800070;
        *(LineQuadSt01 **)0x1F800070 = p + 1;
        p->tag = 0x09000000;
        p->rgbc = color | 0x2C000000;
        p->clut = 0x7C00;
        p->tpage = ((tex_row >> 8) + 0x15) | 0x20;
        p->u1 = p->u3 = 0xFF;
        p->u0 = p->u2 = 0;
        p->v0 = p->v1 = tex_row;
        p->v2 = p->v3 = tex_row;
        p->x0 = p->x2 = 0x20;
        p->x1 = p->x3 = 0x11F;
        p->y2 = p->y3 = screen_y + 1;
        p->y0 = p->y1 = screen_y;
        /* Insert this quad at ordering-table head 2. */
        ((PrimTagSt01 *)p)->addr = ((PrimTagSt01 *)&Draw_buf_now->x70[2])->addr;
        ((PrimTagSt01 *)&Draw_buf_now->x70[2])->addr = (u32)p;
    }
}

