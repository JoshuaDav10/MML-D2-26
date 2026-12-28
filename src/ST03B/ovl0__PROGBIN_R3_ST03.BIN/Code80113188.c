#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Small_obj38_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work11_mode_tbl[])(u8 *);
extern void (*Eve_work14_mode_tbl[])(u8 *);

#include "stage_sink_effect.h"

extern u8 Small_obj0B_face_v_step_tbl[][4];
void RotMatrixY(s32, void *);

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
void Small_obj0B_mode5(void) {
}

/* Does nothing. */
void Small_obj0B_mode6(void) {
}

/* Entry: runs the mode routine. */
void Small_obj38_main(SMALL_OBJ_WORK *obj) {
    Small_obj38_mode_tbl[obj->mode](obj);
}

void ScaleMatrix(void *, s32 *);
void Obj_model_set(void *, void *);

/* Takes the model of this variant at 1/8 size, turned about Y by byte 0xC in steps of 0x20, then
   mode 1, which does nothing: the model is only drawn. */
void Small_obj38_init(SMALL_OBJ38_WORK *obj) {
    s32 scale[4];

    obj->flags |= 6;
    Obj_model_set(obj, &obj->variant);
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_trans[0] = 0;
    obj->matrix_trans[1] = 0;
    obj->matrix_trans[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(obj->rotation, scale);
    RotMatrixY(obj->y_turn << 5, obj->rotation);
    obj->color = 0x808080;
    obj->unk_48 = 0;
    obj->unk_4C = 0;
    obj->mode++;
}

/* Does nothing. */
void Small_obj38_play(void) {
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

extern void (**Eve_work10_variant_mode_tbl[])(u8 *);

/* Event work 0x10: runs the routine that its variant and mode pick. */
void Eve_work10_main(EVE_OBJ_WORK *work) {
    Eve_work10_variant_mode_tbl[work->variant][work->mode](work);
}

extern s32 Eve_work10_model_id_tbl[];
extern u8 *Eve_work10_anim_tbl[];
u8 *Model_find(s32);

/* Init of event work 0x10: finds the model of its variant (frees itself if not loaded) and starts
 * the variant's texture animation. */
void Eve_work10_init(EVE_WORK10_OBJ_WORK *work) {
    u8 *model = Model_find(Eve_work10_model_id_tbl[work->variant]);

    work->model = model;
    if (model == 0) {
        Close_EVE_WORK(work);
        return;
    }
    if (work->variant == 0) {
        work->anim_script = 0;
    } else if (work->variant == 2) {
        work->anim_script = 3;
    } else {
        work->anim_script = 1;
    }
    work->anim_index = 0;
    work->anim_timer = Eve_work10_anim_tbl[work->anim_script][0];
    work->mode++;
}

s32 Sce_flag_test(s32);

/* Waits for story flag 0x60D, then goes to the next mode (the talk) at step 0. */
void Eve_work10_wait(EVE_OBJ_WORK *work) {
    if (Sce_flag_test(0x60D) != 0) {
        work->act = 0;
        work->mode++;
    }
}

extern s32 Moji_flag;
extern u8 Player_work;
void Sce_flag_off();
s32 Pl_control_take_try();
void Pl_control_return();
void Eve_work10_anim_move(EVE_WORK10_OBJ_WORK *actor);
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
void Eve_work10_anim_move(EVE_WORK10_OBJ_WORK *work) {
    St03PanelRect rect;
    St03Panel panel;
    u8 *step;

    step = Eve_work10_anim_tbl[work->anim_script] + work->anim_index * 2;
    if (step[0] == 0) {
        return;
    }
    Model_quads_get(&panel, (void *)work->model, 0, Eve_work10_quad_group_tbl[work->variant]);
    if (--work->anim_timer == 0) {
        step += 2;
        work->anim_index++;
        if (step[0] == 0xFF) {
            work->anim_index = 0;
            step = Eve_work10_anim_tbl[work->anim_script];
        } else if (step[0] == 0) {
            return;
        }
        work->anim_timer = Eve_work10_anim_tbl[work->anim_script][0];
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

extern u8 Game_exit_item_on;
u8 Eve_work10_ready_check(void);
void Sce_flag_on(s32);
void Talk_start(s32, s32, s32, s32);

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
            Game_exit_item_on = 0;
        } else {
            Talk_start(0, 2, 0, 2);
        }
    } else {
        Talk_start(0, 2, 0, 0x22);
    }
}

extern s8 Game_stage_no;
s32 Map_state_get(s32, s32);

/* True when the stage is not 0x13, flag 0x214 is clear, flags 0x52 and 0x522 are set, and map
 * blocks 0xFC and 0x120 of area 6 are both whole (state 3). */
u8 Eve_work10_ready_check(void) {
    if (Game_stage_no == 0x13) {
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
void Eve_work11_main(EVE_OBJ_WORK *obj) {
    Eve_work11_mode_tbl[obj->mode](obj);
}

extern u8 Eve_work11_track0_time_tbl[];
extern u8 Eve_work11_track1_time_tbl[];
extern u8 Eve_work11_track2_time_tbl[];
extern u8 Eve_work11_track3_time_tbl[];
extern u8 Eve_work11_track4_time_tbl[];

/* Sets up event work 0x11: finds models 0x130000 and 0x130200 (frees itself if either is missing)
 * and starts five texture animations at their first step. */
void Eve_work11_init(EVE_WORK11_OBJ_WORK *work) {
    if ((work->model_1 = Model_find(0x130000)) == 0
        || (work->model_2 = Model_find(0x130200)) == 0) {
        Close_EVE_WORK(work);
        return;
    }
    work->tex_step_2 = 0;
    *(u8 *)&work->examine_box = 0;
    work->tex_step_4 = 0;
    work->tex_step_3 = 0;
    work->tex_step_1 = 0;
    ((EVE_WORK11_TEX_OBJ_WORK *)work)->tex_wait_1 = Eve_work11_track0_time_tbl[0];
    ((EVE_WORK11_TEX_OBJ_WORK *)work)->tex_wait_2 = Eve_work11_track1_time_tbl[work->tex_step_2 * 2];
    ((EVE_WORK11_TEX_OBJ_WORK *)work)->tex_wait_3 = Eve_work11_track2_time_tbl[work->tex_step_3 * 2];
    work->tex_wait_4 = Eve_work11_track3_time_tbl[work->tex_step_4 * 2];
    work->tex_wait_5 = Eve_work11_track4_time_tbl[*(u8 *)&work->examine_box * 2];
    work->mode++;
}

#include "stage_st03_track.h"
extern St03TrackStep Eve_work11_track_tbl[][29];
extern u8 Eve_work11_u0_tbl[][4];
extern u8 Eve_work11_u1_tbl[][4];
extern u8 Eve_work11_u2_tbl[][4];
extern u8 Eve_work11_u3_tbl[][4];
extern u8 Eve_work11_quad_tbl[];
extern u8 Eve_work11_model_tbl[];
void Model_quads_get(St03TrackWork *, void *, s32, s32);
void Quad_uv_get(u8 *, void *, s32);
void Quad_uv_set(void *, s32, u8 *);

/* Steps the five texture animations of event work 0x11. Each has its own step table (0xFF loops)
 * and moves one quad's texture 64 across for each frame number. */
void Eve_work11_play(EVE_WORK11_TEX_OBJ_WORK *eve) {
    u8 rect[8];
    St03TrackWork work;
    EVE11_TEX_TRACK *track;
    s16 i;

    for (i = 0; i < 5; i++) {
        track = (u8 *)eve + i;
        if (--track->wait == 0) {
            if (Eve_work11_track_tbl[i][++track->step].frame == 0xFF) {
                track->step = 0;
            }
            track->wait = Eve_work11_track_tbl[i][track->step].time;
            Model_quads_get(&work, *(void **)((u8 *)eve + Eve_work11_model_tbl[i] * 4 + 0x1C), 0, 2);
            Quad_uv_get(rect, work.data, Eve_work11_quad_tbl[i]);
            rect[0] = Eve_work11_u0_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            rect[2] = Eve_work11_u1_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            rect[4] = Eve_work11_u2_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            rect[6] = Eve_work11_u3_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            Quad_uv_set(work.data, Eve_work11_quad_tbl[i], rect);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work14_main(EVE_OBJ_WORK *obj) {
    Eve_work14_mode_tbl[obj->mode](obj);
}

/* Init of event work 0x14: goes straight to mode 1. */
void Eve_work14_init(EVE_OBJ_WORK *work) {
    work->mode = 1;
}

s32 Sce_flag_test(s32);

/* Waits for story flag 0x60C, then goes to mode 2 (the healing sequence). */
void Eve_work14_play(EVE_OBJ_WORK *work) {
    if (Sce_flag_test(0x60C) != 0) {
        work->mode = 2;
        work->act = 0;
    }
}

s32 MojiTaskExec();
extern s32 Drink_msg_script;
extern s32 Life_restore_done_msg_script;
s32 Sound_call();
s32 Pl_life_add();
s32 Camera_in_move();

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
void Eve_work14_heal(EVE_OBJ_WORK *arg) {
    EVE_OBJ_WORK *actor = arg;
    Player_80114140 *player = (Player_80114140 *)&Player_work;

    switch (actor->act) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->routine = 3;
            player->step = 0;
            player->phase = 0;
            actor->act++;
        }
        break;
    case 1:
        player->pose = 0x30;
        actor->act++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->pose = 0x36;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Drink_msg_script, -1);
            ((void (*)(s32, s32, s32))Sound_call)(0x13F, 0, 0);
            actor->act++;
        }
        break;
    case 3:
        if (player->animEnd < 0) {
            ((void (*)(s32, s32))Pl_life_add)(player->item, 0);
            actor->act++;
        }
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Life_restore_done_msg_script, -1);
            player->pose = 0x35;
            actor->act++;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000) && player->animEnd < 0) {
            actor->act++;
        }
        break;
    case 6:
        if (((s32 (*)())Camera_in_move)() == 0) {
            ((void (*)(void *))Pl_control_return)((void *)&Player_work);
            player->talkTo = 0;
            player->state |= 2;
            actor->mode = 1;
            actor->act = 0;
            ((void (*)(s32))Sce_flag_off)(0x60C);
        }
        break;
    }
}

