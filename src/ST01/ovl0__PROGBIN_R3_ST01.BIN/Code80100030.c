#include "common.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Eve_work20_mode_tbl[])(u8 *);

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
extern s32 D_80100D5C[];
extern void *D_80100D88[];
extern void *D_80100DA4[];
extern StageScreenEntry D_80100DA8[];
extern StageScreenPart D_80100E20[];
extern s32 D_80100EF8[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);

/* Sets up the area being entered: background layers from the area's table, the map grid record at
 * 0x1F800040 (cells and block records), the objects of its placement list and its block looks.
 * The last call, with 0, disarms the map display. */
void Stage_area_enter(void) {
    s8 *area_no = &Game_area_no;
    s32 area;
    void *list;
    StageTexRect *rect;

    Bg_init(D_80100D5C[*area_no]);
    area = *area_no;
    list = D_80100D88[area];
    STAGE_TEX_SLOT->w = Map_area_grids[area].w;
    STAGE_TEX_SLOT->h = Map_area_grids[area].h;
    STAGE_TEX_SLOT->x = Map_area_grids[area].x;
    STAGE_TEX_SLOT->y = Map_area_grids[area].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[area].data;
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->table = D_80100DA4[area];
    Obj_list_create(list, Area_change_pos_from_list);
    Area_look_load(&D_80100E20[D_80100EF8[*area_no]], &D_80100DA8[*area_no]);
    func_8005DC10(0);
}

extern M2C_UNK Sce_area_work;
extern s8 Game_area_no;
extern s32 (*St01_area_tbl[])();

/* Runs the routine of the current area, picked by area number, on the area routine's work. */
void Stage_event_check(void) {
    St01_area_tbl[Game_area_no](&Sce_area_work);
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern s16 Screen_fade_state;
extern s8 Disp_env_hold;

/* Area routine that starts scene 0x47: fades out to black (fade 8), waits for the end of the fade,
 * starts the scene and clears the flag that keeps the main loop from setting the display and
 * draw environments (set once at start-up, by Sys_init). Step 2 does nothing more. */
void St01_area0_run(void *area_work) {
    switch (*((u8 *)area_work + 4)) {
    case 0:
        Screen_fade_start(8);
        (*((u8 *)area_work + 4))++;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_event_start(0x47);
            Disp_env_hold = 0;
            (*((u8 *)area_work + 4))++;
        }
        break;
    case 2:
        break;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801002BC(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801002C4(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801002CC(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801002D4(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801002DC(void) {
}

extern u8 Bg_layers[];
extern u16 D_800BBA9C[];
extern u16 D_800BBAE8;
extern u16 D_800BBB20;

/* Routine that scene 0x47's cue runs each frame; the frame count is the cue's clock.
 * At 0: sets the x scroll of background layer 0 to 0x82 and stops drawing it, lowers the automatic
 * x speed of layers 1 and 2 (by 0x10 and 0x38) and sets the actor of scene slot 0 to action 1.
 * At 0x898: draws layer 0 again; after that lowers its x scroll by 1 every 3 frames until it is
 * -0xB, which slides the layer to the right on the screen. */
void Scene47_cue_layers_run(u8 *scene) {

    if (*(s32 *)(scene + 0x10) == 0) {
        D_800BBA9C[0] = 0x82;
        Bg_layers[0] &= 0xFD;
        D_800BBB20 -= 0x38;
        D_800BBAE8 -= 0x10;
        {
            u8 *actor = *(u8 **)(scene + 0x24);
            actor[9] = 1;
            actor[0xA] = 0;
        }
        *(s32 *)(scene + 0xC) = 3;
    }
    if (*(s32 *)(scene + 0x10) == 0x898) {
        Bg_layers[0] |= 2;
    }
    if (scene[6] == 0 && *(s32 *)(scene + 0x10) >= 0x899) {
        if (--*(s32 *)(scene + 0xC) == 0) {
            *(s32 *)(scene + 0xC) = 3;
            if ((s16)--D_800BBA9C[0] == -0xB) {
                scene[6]++;
            }
        }
    }
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK Scene47_actor_entry;
extern M2C_UNK Scene47_camera_script;
extern M2C_UNK Scene47_cue_tbl;

/* Starts what scene 0x47 shows: the scripted camera and its script, the cue list (its first cue
 * carries the routine run each frame) and the scene's actor from a spawn entry. */
void Scene47_cue_start(void *scene) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &Scene47_camera_script;
    M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene47_cue_tbl;
    Sce_actor_spawn(&Scene47_actor_entry);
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

/* Runs the current cue's routine (the word at +4 of the cue at 0xA4) with the scene record,
   unless the byte at 8 (the cue's shot number) is 0xFF. Declared s32 but returns nothing. */
s32 func_8010045C(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Scene 0x47. Takes hold of the player, stops the music, plays a streamed XA clip, then starts the
 * camera, cues and actor. It runs until the cue list reaches shot 0xFF or the scene is skipped,
 * fades out, frees actors, big actors, shots and stage effects (not event works), stops the clip,
 * clears the title demonstration bit (0x80 of Game_work + 0x82) and ends in the title task, one
 * title state further on. */
void Scene47_main(u8 *scene) {
    extern u8 Player_work[];
    extern u8 D_800C1B92[];
    extern u8 Code800133D8_work[];
    extern u8 Title_task[];
    extern s8 D_80098AA9;
    extern s8 Camera_mode;
    s32 func_80042238();
    M2C_UNK func_80042314();
    M2C_UNK Sound_seq_stop_all();
    M2C_UNK Cd_xa_control();
    M2C_UNK Cd_xa_play();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    M2C_UNK Camera_reset();
    M2C_UNK Task_chain();
    M2C_UNK func_8010045C();
    M2C_UNK Obj_work_flag_change();

    switch (scene[4]) {
    case 0:
        if (func_80042238(Player_work) != 0) {
            Sce_camera_start(0, 0, 0);
            scene[4]++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        Cd_xa_play(0x2000001E);
        scene[4]++;
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            *(s32 *)(scene + 0xC) = 5;
            scene[4]++;
        }
        break;
    case 3:
        if (--*(s32 *)(scene + 0xC) == 0) {
            scene[4]++;
        }
        break;
    case 4:
        Screen_fade_start(2);
        Scene47_cue_start(scene);
        scene[4]++;
        /* fallthrough */
    case 5:
        if (Screen_fade_state == 0 && (**(u8 **)(scene + 0xA4) == 0xFF || Sce_skip_check() != 0)) {
            Screen_fade_start(0xA);
            scene[4] = 0xA;
        }
        /* fallthrough */
    case 10:
        func_8010045C(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene[4] == 0xA && Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            func_80042314(Player_work);
            Camera_mode = 1;
            Camera_reset();
            D_800C1B92[0] &= 0x7F;
            scene[0] = 0;
            D_80098AA9 = 0;
            Code800133D8_work[0]++;
            Task_chain(Title_task);
        }
        break;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801006A0(void) {
}

#include "stage_st01_scroller.h"

M2C_UNK Actor_free();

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

M2C_UNK Obj_model_set(void *, M2C_UNK);
M2C_UNK Obj_anim_set(void *, M2C_UNK, M2C_UNK);
extern void (*Actor0A_r71_act_tbl[])(void *);

/* Actor kind 0x0A, routine 71. First frame: model by kind (any variant), scale 0x20 on each
 * axis, colour 0x4210, heading a quarter turn, draw bit set. Each frame: runs the action picked
 * by byte 9, then sets animation 0 at step 0 again, so the pose never advances. */
void Actor0A_r71_main(u8 *actor) {
    if (actor[8] == 0) {
        Obj_model_set(actor, 0);
        *(s32 *)(actor + 0x158) = 0x200020;
        *(s32 *)(actor + 0x15C) = 0x20;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s16 *)(actor + 0x56) = 0x400;
        *(s32 *)(actor + 0x78) = 0;
        *(s32 *)(actor + 0x10) = 0;
        actor[0] |= 2;
        actor[8]++;
    }
    Actor0A_r71_act_tbl[actor[9]](actor);
    Obj_anim_set(actor, 0, 0);
}

/* Entry: runs the mode routine. */
void Eve_work20_main(u8 *obj) {
    Eve_work20_mode_tbl[obj[0x8]](obj);
}

/* Mode 0: clears bytes 9 to 0xB, starts the picture row at -0xBE (above the picture) and goes
 * to mode 1. */
void Eve_work20_init(void *work) {
    M2C_FIELD(work, s8 *, 9) = 0;
    M2C_FIELD(work, s8 *, 0xA) = 0;
    M2C_FIELD(work, s8 *, 0xB) = 0;
    M2C_FIELD(work, s16 *, 0x1A) = -0xBE;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

M2C_UNK Close_EVE_WORK(void *);
void Eve_work20_line_draw(void *, s32, s32, s32);

/* Draws a 176-line window on a picture 0x400 rows high, one quad for each screen line: 16 lines
 * fading in, 0x90 at full brightness, 16 fading out. The picture moves up 1 row every 3 frames
 * (byte 0xB counts them); the event work is closed when the top row reaches 0x400. */
void Eve_work20_play(u8 *work) {
    s32 line;
    s32 level;
    s32 top_row = *(s16 *)(work + 0x1A);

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
    if (++work[0xB] >= 3) {
        work[0xB] = 0;
        (*(s16 *)(work + 0x1A))++;
    }
    if (*(s16 *)(work + 0x1A) >= 0x400) {
        Close_EVE_WORK(work);
    }
}

#include "stage_st01_linequad.h"

extern u8 *Draw_buf_now;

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
        ((PrimTagSt01 *)p)->addr = ((PrimTagSt01 *)(Draw_buf_now + 0x78))->addr;
        ((PrimTagSt01 *)(Draw_buf_now + 0x78))->addr = (u32)p;
    }
}

