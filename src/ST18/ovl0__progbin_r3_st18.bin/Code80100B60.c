#include "common.h"

/* Keep these stage routines in link order. */
extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];
extern s8 Player_weapon_right_no;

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

#include "stage_screen_setup.h"

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern u8 Player_weapon_mode[];
extern s32 Stage_area_bg_tbl[];
extern void *Stage_obj_list_tbl[];
extern void *D_80101FC0[];
extern StageScreenEntry D_80101FCC[];
extern StageScreenPart D_80102044[];
extern s32 D_801020C4[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void Stage_area_step_reset(void);

/* Sets up the area that is entered: background layers, the map grid's box and cells, the object list,
   the block looks, no on-screen map, and the area routine back at step 0. */
void Stage_area_enter(void) {
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    void *data;

    Bg_init(Stage_area_bg_tbl[*room]);
    i = *room;
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    data = Map_area_grids[i].data;
    Player_weapon_mode[0] = 0;
    tex = Stage_obj_list_tbl[i];
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->data = data;
    STAGE_TEX_SLOT->table = D_80101FC0[i];
    Obj_list_create(tex, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_80102044[D_801020C4[*room]], &D_80101FCC[*room]);
    Area_map_set(0);
    Stage_area_step_reset();
}

extern s32 Sce_area_step;

/* Puts the area routine back at step 0. */
void Stage_area_step_reset(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern u8 Sce_area_work[];
extern void (**D_801020E8[])(void *);

/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_801020E8[Game_story_phase][Game_area_no](&Sce_area_work);
}

void Sce_event_start(s32);

/* Routine of one area, run while no scene runs: starts scene 0x30 once. Byte 4 of
   the area work is its step. */
void St18_area0_scene30_start(u8 *area) {
    if (area[4] == 0) {
        Sce_event_start(0x30);
        area[4]++;
    }
}

/* Does nothing. */
void func_80100288(void) {
}

/* Does nothing. */
void func_80100290(void) {
}

void Effect0E_piece_play(u8 *actor);
s32 rand();

/* Mode 0 of a piece: picks one of four picture cycles at random, sets colour and
   size fields, then runs mode 1 once. */
void Effect0E_piece_init(u8 *actor) {
    s32 roll;

    *(s8 *)(actor + 0xE) = 0;
    *(s8 *)(actor + 0xD) = 0;
    actor[0] |= 0x22;
    roll = rand();
    *(s32 *)(actor + 0x14) = 0x3CC00028;
    *(s8 *)(actor + 0xF) = roll & 3;
    *(s32 *)(actor + 0x18) = 0x2C808080;
    *(s16 *)(actor + 0x24) = 0x20;
    *(s16 *)(actor + 0x26) = 0;
    *(s16 *)(actor + 0x3C) = 0;
    actor[8]++;
    Effect0E_piece_play(actor);
}

/* A piece's action, by the step in byte 0xA. Step 0, 16 frames: grows (0x3C up 128
   a frame), rises 40 units a frame and moves out from the parent along its own heading:
   to the distance at 0x40 it adds up to 500 units on a quarter sine wave. Step 1: rises
   16 frames more, then goes to the next mode. The empty tests of actor are for the
   match. */
void Effect0E_piece_act_rise(u8 *actor) {
    s32 rsin();
    double func_80069630(s32);
    double func_80069870(double, long long);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    void RotMatrixY();
    void ApplyMatrixLV();
    s32 matrix[8];
    s32 offset[4];
    s32 turned[4];
    double value;
    long long amount;
    s32 one;
    s32 sine;

    switch (actor[0xA]) {
    case 0:
        if (++*(s8 *)(actor + 0xD) == 0x10) {
            actor[0xA]++;
        }
        value = func_80069630(*(s16 *)(actor + 0x3C));
        amount = 0x4060000000000000LL;
        if (actor != 0) {
            sine = 0;
        }
        *(s16 *)(actor + 0x3C) = func_80069530(func_80069038(value, amount));
        sine = rsin(*(s8 *)(actor + 0xD) << 6);
        one = 0x1000;
        offset[2] = *(s32 *)(actor + 0x40) + sine * 8000;
        offset[0] = offset[1] = 0;
        matrix[1] = 0;
        matrix[2] = one;
        matrix[3] = 0;
        matrix[4] = one;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        if (actor != 0) {
            amount = 0;
        } else {
            value = 0;
        }
        RotMatrixY(*(s16 *)(actor + 0x3E), (matrix[0] = one, matrix), one);
        ApplyMatrixLV(matrix, offset, turned);
        *(s32 *)(actor + 0x2C) = turned[0] + (*(s16 *)(*(u8 **)(actor + 0x28) + 0x1C) << 16);
        *(s32 *)(actor + 0x34) = turned[2] + (*(s16 *)(*(u8 **)(actor + 0x28) + 0x20) << 16);
        value = func_80069630(*(s32 *)(actor + 0x30));
        amount = 0x4144000000000000LL;
        if (actor != 0) {
            sine = 0;
        }
        *(s32 *)(actor + 0x30) = func_80069530(func_80069870(value, amount));
        break;
    case 1:
        if (++*(s8 *)(actor + 0xD) == 0x20) {
            actor[8]++;
        }
        value = func_80069630(*(s32 *)(actor + 0x30));
        amount = 0x4144000000000000LL;
        if (actor != 0) {
            sine = 0;
        }
        *(s32 *)(actor + 0x30) = func_80069530(func_80069870(value, amount));
        break;
    }
}

extern void (*Effect0E_piece_act_tbl[])(u8 *);
extern u8 *Effect0E_piece_uv_tbl[];
extern u8 Effect0E_piece_uv_count_tbl[];

/* Mode 1 of a piece: runs its action, copies the position and size to the drawn
   fields and steps the picture cycle chosen by byte 0xF. */
void Effect0E_piece_play(u8 *actor) {
    u8 *frames;
    s32 x, y, z;

    Effect0E_piece_act_tbl[actor[9]](actor);
    x = *(s16 *)(actor + 0x2E);
    y = *(s16 *)(actor + 0x32);
    z = *(s16 *)(actor + 0x36);
    *(s16 *)(actor + 0x1C) = x;
    *(s16 *)(actor + 0x1E) = y;
    *(s16 *)(actor + 0x20) = z;
    *(s16 *)(actor + 0x26) = *(s16 *)(actor + 0x3C) >> 8;
    actor[0xE]++;
    if (*(s8 *)(actor + 0xE) >= Effect0E_piece_uv_count_tbl[*(s8 *)(actor + 0xF)]) {
        actor[0xE] = 0;
    }
    frames = Effect0E_piece_uv_tbl[*(s8 *)(actor + 0xF)];
    actor[0x22] = frames[*(s8 *)(actor + 0xE) * 2];
    actor[0x23] = frames[*(s8 *)(actor + 0xE) * 2 + 1];
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_801005B0(void) {
    Effect_free();
}

/* Mode 0 of the sender: first wait 5 frames. */
void Effect0E_emitter_init(u8 *actor) {
    *(s8 *)(actor + 0xD) = 5;
    actor[8]++;
}

/* Mode 1 of the sender: every 5 frames creates a piece (effect 0x0E with byte 0xC =
   1) with a random heading, starting at the sender's height and distance. */
void Effect0E_emitter_play(u8 *actor) {
    u8 *Effect_alloc();
    s32 rand();
    u8 *effect;
    s32 wait = actor[0xD] - 1;

    actor[0xD] = wait;
    if ((wait << 24) == 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 1;
            effect[2] = 0xE;
            effect[3] = actor[3];
            effect[0xC] = 1;
            *(u8 **)(effect + 0x28) = actor;
            effect[6] |= 0x20;
            *(s16 *)(effect + 0x3E) = rand() & 0xFFF;
            *(s32 *)(effect + 0x40) = *(s16 *)(actor + 0x28) << 16;
            *(s32 *)(effect + 0x30) = *(s16 *)(actor + 0x1E) << 16;
        }
        actor[0xD] = 5;
    }
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_801006A0(void) {
    Effect_free();
}

/* Entry. Runs the mode in byte 8 from one of two tables: byte 0xC = 0 is the sender
   of pieces, else a piece. */
void Effect0E_main(u8 *actor) {
    extern void (*Effect0E_emitter_mode_tbl[])();
    extern void (*Effect0E_piece_mode_tbl[])();
    void (*handler)();

    if (*(s8 *)(actor + 0xC) == 0) {
        handler = Effect0E_emitter_mode_tbl[actor[8]];
    } else {
        handler = Effect0E_piece_mode_tbl[actor[8]];
    }
    handler();
}

/* Creates an effect 0x0E with byte 0xC = 0, the kind that sends out pieces, at a
   position; radius (kept at 0x28) is their starting distance and kind goes to byte 3.
   Returns it, or 0 if no slot is free. */
u8 *Effect0E_spawn(u16 *pos, s32 radius, s32 kind) {
    u8 *Effect_alloc();
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 0xE;
        *(u16 *)(effect + 0x1C) = pos[0];
        *(u16 *)(effect + 0x1E) = pos[1];
        *(u16 *)(effect + 0x20) = pos[2];
        effect[0xC] = 0;
        effect[3] = kind;
        effect[6] |= 0x20;
        *(s16 *)(effect + 0x28) = radius;
        return effect;
    }
    return 0;
}
#include "stage_script_state.h"

extern ScriptState Big_actor05_face_a_state;

/* Restarts the current entry of the first texture script: puts its picture on model
   part 0x10. */
void Big_actor05_face_a_set(u8 *actor) {
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor05_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_face_a_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState Big_actor05_face_b_state;

/* Restarts the current entry of the second texture script: puts its picture on model
   part 0x12. */
void Big_actor05_face_b_set(u8 *actor) {
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor05_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_face_b_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_80100878;
#define FRAMES_80100878(track) (((Entry_80100878 *)(track).entry)->frames)

/* One frame of both texture scripts. An entry's second number is how many frames it
   lasts: 0 holds it for good, a negative one jumps back that many entries. */
void Big_actor05_face_step(u8 *actor) {
    void Big_actor05_face_a_set();
    void Big_actor05_face_b_set();

    if (FRAMES_80100878(Big_actor05_face_a_state) != 0) {
        if (FRAMES_80100878(Big_actor05_face_a_state) < 0) {
            Big_actor05_face_a_state.entry += FRAMES_80100878(Big_actor05_face_a_state) * 4;
            Big_actor05_face_a_set(actor);
        } else if (++Big_actor05_face_a_state.frame == FRAMES_80100878(Big_actor05_face_a_state)) {
            Big_actor05_face_a_state.entry += 4;
            Big_actor05_face_a_set(actor);
        }
    }
    if (FRAMES_80100878(Big_actor05_face_b_state) != 0) {
        if (FRAMES_80100878(Big_actor05_face_b_state) < 0) {
            Big_actor05_face_b_state.entry += FRAMES_80100878(Big_actor05_face_b_state) * 4;
            Big_actor05_face_b_set(actor);
        } else if (++Big_actor05_face_b_state.frame == FRAMES_80100878(Big_actor05_face_b_state)) {
            Big_actor05_face_b_state.entry += 4;
            Big_actor05_face_b_set(actor);
        }
    }
}
#undef FRAMES_80100878

#include "stage_face_cue.h"

extern FaceCue *Big_actor05_face_a_cue, *Big_actor05_face_b_cue;

/* When the scene clock (shot, part, frames of the cue) reaches the next cue of
   either list, starts that texture script; then steps both scripts. */
void Big_actor05_face_cue_run(u8 *actor) {
    extern u8 Scene_work[];
    extern u8 *Big_actor05_face_a_tbl[], *Big_actor05_face_b_tbl[];
    void Big_actor05_face_a_set();
    void Big_actor05_face_b_set();
    void Big_actor05_face_step();
    CueScene *scene = (CueScene *)Scene_work;

    if (*(u8 *)&Big_actor05_face_a_cue->scene != 0xFF && Big_actor05_face_a_cue->scene == scene->scene &&
        Big_actor05_face_a_cue->time == scene->time) {
        Big_actor05_face_a_state.entry = Big_actor05_face_a_tbl[Big_actor05_face_a_cue->frames];
        Big_actor05_face_a_set(actor);
        Big_actor05_face_a_cue++;
    }
    if (*(u8 *)&Big_actor05_face_b_cue->scene != 0xFF && Big_actor05_face_b_cue->scene == scene->scene &&
        Big_actor05_face_b_cue->time == scene->time) {
        Big_actor05_face_b_state.entry = Big_actor05_face_b_tbl[Big_actor05_face_b_cue->frames];
        Big_actor05_face_b_set(actor);
        Big_actor05_face_b_cue++;
    }
    Big_actor05_face_step(actor);
}

/* Mode 0: sets up the model and its scale words, points both cue lists at their
   start and sets 24 colour halfwords (every 8 bytes from 0x186) to 0x4210. */
void Big_actor05_init(actor)
    u8 *actor;
{
    extern FaceCue Big_actor05_face_a_cue_tbl[], Big_actor05_face_b_cue_tbl[];
    void Obj_model_set();
    s32 i;
    s32 color;

    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    Big_actor05_face_a_cue = Big_actor05_face_a_cue_tbl;
    Big_actor05_face_b_cue = Big_actor05_face_b_cue_tbl;
    color = 0x4210;
    for (i = 0x17; i >= 0; i--) {
        *(s16 *)(actor + i * 8 + 0x186) = color;
    }
    *(s16 *)(actor + 0xE) = 0;
    actor[8]++;
}

/* Action 0: starts animation 16 once. */
void func_80100B74(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 16, 0);
        actor[0xA]++;
    }
}

/* Action: starts animation 17 once. */
void Big_actor05_act1(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 17, 0);
        actor[0xA]++;
    }
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 18; after that does nothing. */
void func_80100C0C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 18, 0);
        actor[0xA]++;
    }
}

/* Starts animation 19 once and lets it run. */
void func_80100C58(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 19, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 20; after that does nothing. */
void func_80100CA4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 20, 0);
        actor[0xA]++;
    }
}

/* Action: starts animation 0x1B, and when the pose frame of the current animation
   step reaches 0x35 starts animation 0x15. */
void Big_actor05_act5(u8 *actor) {
    void Obj_anim_set();

    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 0x1B, 0);
        actor[0xA]++;
        break;
    case 1:
        if (**(u8 **)(actor + 0x98) == 0x35) {
            Obj_anim_set(actor, 0x15, 0);
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

/* Action: on its first frame rounds the position and starts animation 0x16. */
void Big_actor05_act6(u8 *actor) {
    void Vec_fixed_to_short();
    void Obj_anim_set();

    if (actor[0xA] == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_set(actor, 0x16, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 23; after that does nothing. */
void func_80100DCC(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 24; after that does nothing. */
void func_80100E18(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 25; after that does nothing. */
void func_80100E64(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 25, 0);
        actor[0xA]++;
    }
}

/* Action: starts animation 26 once. */
void Big_actor05_act10(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 26, 0);
        actor[0xA]++;
    }
}

/* Action: walks forward from a fixed place with animation 0x10, speed 0x50: 20
   frames straight, 28 frames turning +0x14 a frame, then straight. */
void Big_actor05_act_walk_curve(u8 *actor) {
    void Obj_move_by_heading();
    void Obj_anim_set();

    s32 count;

    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 0x10, 0);
        actor[0xC] = 0x14;
        *(s16 *)(actor + 0x56) = 0x5DC;
        *(s32 *)(actor + 0x1C) = 0xFEB60000;
        *(s32 *)(actor + 0x24) = 0xFE520000;
        actor[0xA]++;
        break;
    case 1:
        count = actor[0xC] - 1;
        actor[0xC] = count;
        if ((count << 24) == 0) {
            actor[0xC] = 0x1C;
            actor[0xA]++;
        }
        break;
    case 2:
        count = actor[0xC] - 1;
        actor[0xC] = count;
        if ((count << 24) == 0) {
            actor[0xA]++;
        }
        *(u16 *)(actor + 0x56) += 0x14;
        break;
    }
    Obj_move_by_heading(actor, 0x50, 0, 0);
}

/* Action: walks forward from a fixed place with animation 2, speed 0x50: 20 frames
   straight, then turns -0x14 a frame for as long as the action lasts. */
void Big_actor05_act_walk_circle(u8 *actor) {
    void Obj_move_by_heading();
    void Obj_anim_set();

    s32 count;

    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 2, 0);
        actor[0xC] = 0x14;
        *(s32 *)(actor + 0x1C) = 0xFE5C0000;
        *(s16 *)(actor + 0x56) = 0;
        *(s32 *)(actor + 0x24) = 0xFF3D0000;
        actor[0xA]++;
        break;
    case 1:
        count = actor[0xC] - 1;
        actor[0xC] = count;
        if ((count << 24) == 0) {
            actor[0xC] = 0x1C;
            actor[0xA]++;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x56) -= 0x14;
        break;
    }
    Obj_move_by_heading(actor, 0x50, 0, 0);
}

#include "types.h"
typedef struct {
    u8 pad0[9];
    u8 action;
    u8 padA[3];
    s8 held;
    s8 glow;
    s8 fading;
    u8 pad10[4];
    s16 pos[4];
    s32 fixed[4];
    u8 pad2C[0x98 - 0x2C];
    u8 *frame;
    u8 pad9C[0xAC - 0x9C];
    u8 motion;
    u8 padAD[0x14B - 0xAD];
    s8 lit;
    u8 pad14C[0x226 - 0x14C];
    s16 tint;
} Actor_801010FC;

typedef struct {
    u8 pad0[0xC];
    u16 height;
} Shown_801010FC;

/* The big actor's frame: runs the action, moves and animates unless byte 0xD is set,
   and runs the texture cues. In actions 1, 2 and 5 writes the halfword at 0xC of the
   scene's slot 3 object from a table by pose frame; in scene 0x30 that is small object
   0x1B, which turns by it about z. Unless byte 0x14B is -1, pulses the colour of model
   part 20 (0x226) up and down in 15 steps. */
void Big_actor05_play(void *arg) {
    extern void (*Big_actor05_act_tbl[])();
    extern Shown_801010FC *D_800C4C78;
    extern u16 Big_actor05_act1_angle_tbl[];
    extern u16 Big_actor05_act2_angle_tbl[];
    extern u16 Big_actor05_act5_angle_tbl[];
    void Vec_fixed_to_short();
    void Obj_anim_step();
    void Big_actor05_face_cue_run();
    Actor_801010FC *actor = arg;
    Shown_801010FC *other;

    Big_actor05_act_tbl[actor->action]();
    if (actor->held == 0) {
        Vec_fixed_to_short(actor->fixed, actor->pos);
        Obj_anim_step(actor);
    }
    Big_actor05_face_cue_run(actor);
    other = D_800C4C78;
    switch (actor->action) {
    case 1:
        if (*actor->frame >= 0x22) {
            other->height = Big_actor05_act1_angle_tbl[*actor->frame];
        }
        break;
    case 2:
        if (*actor->frame < 5) {
            other->height = Big_actor05_act2_angle_tbl[*actor->frame];
        }
        break;
    case 5:
        if (actor->motion == 0x15 && *actor->frame >= 0x1B) {
            other->height = Big_actor05_act5_angle_tbl[*actor->frame];
        }
        break;
    }
    if (actor->lit != -1) {
        if (actor->fading == 0) {
            if (++actor->glow == 0xF) {
                actor->fading = 1;
            }
        } else {
            if (--actor->glow == 0) {
                actor->fading = 0;
            }
        }
        actor->tint = (u8)actor->glow * 0x421 + 0x4210;
    }
}

/* Entry. In mode 0 runs the set-up first; every frame runs the big actor's frame
   routine. */
void Big_actor05_main(u8 *actor) {
    void Big_actor05_init();
    void Big_actor05_play();

    if (actor[8] == 0) {
        Big_actor05_init();
    }
    Big_actor05_play(actor);
}

#include "stage_script_state.h"

/* Restarts the current entry of the first texture script: puts its picture on model
   part 0x10. */
void Big_actor06_face_a_set(u8 *actor) {
    extern ScriptState Big_actor06_face_a_state;
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor06_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor06_face_a_state.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

/* Restarts the current entry of the second texture script: puts its picture on model
   part 0x12. */
void Big_actor06_face_b_set(u8 *actor) {
    extern ScriptState Big_actor06_face_b_state;
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor06_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor06_face_b_state.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_801013D4;

#define FRAMES_801013D4(track) (((Entry_801013D4 *)(track).entry)->frames)

/* One frame of both texture scripts. An entry's second number is how many frames it
   lasts: 0 holds it for good, a negative one jumps back that many entries. */
void Big_actor06_face_step(u8 *actor) {
    extern ScriptState Big_actor06_face_a_state;
    extern ScriptState Big_actor06_face_b_state;
    void Big_actor06_face_a_set();
    void Big_actor06_face_b_set();

    if (FRAMES_801013D4(Big_actor06_face_a_state) != 0) {
        if (FRAMES_801013D4(Big_actor06_face_a_state) < 0) {
            Big_actor06_face_a_state.entry += FRAMES_801013D4(Big_actor06_face_a_state) * 4;
            Big_actor06_face_a_set(actor);
        } else if (++Big_actor06_face_a_state.frame == FRAMES_801013D4(Big_actor06_face_a_state)) {
            Big_actor06_face_a_state.entry += 4;
            Big_actor06_face_a_set(actor);
        }
    }
    if (FRAMES_801013D4(Big_actor06_face_b_state) != 0) {
        if (FRAMES_801013D4(Big_actor06_face_b_state) < 0) {
            Big_actor06_face_b_state.entry += FRAMES_801013D4(Big_actor06_face_b_state) * 4;
            Big_actor06_face_b_set(actor);
        } else if (++Big_actor06_face_b_state.frame == FRAMES_801013D4(Big_actor06_face_b_state)) {
            Big_actor06_face_b_state.entry += 4;
            Big_actor06_face_b_set(actor);
        }
    }
}
#undef FRAMES_801013D4

#include "stage_face_cue.h"

/* When the scene clock (shot, part, frames of the cue) reaches the next cue of
   either list, starts that texture script; then steps both scripts. */
void Big_actor06_face_cue_run(u8 *actor) {
    extern FaceCue *Big_actor06_face_a_cue, *Big_actor06_face_b_cue;
    extern u8 *Big_actor06_face_a_tbl[], *Big_actor06_face_b_tbl[];
    extern ScriptState Big_actor06_face_a_state;
    extern ScriptState Big_actor06_face_b_state;
    void Big_actor06_face_a_set();
    void Big_actor06_face_b_set();
    void Big_actor06_face_step();
    extern u8 Scene_work[];
    CueScene *scene = (CueScene *)Scene_work;

    if (*(u8 *)&Big_actor06_face_a_cue->scene != 0xFF && Big_actor06_face_a_cue->scene == scene->scene &&
        Big_actor06_face_a_cue->time == scene->time) {
        Big_actor06_face_a_state.entry = Big_actor06_face_a_tbl[Big_actor06_face_a_cue->frames];
        Big_actor06_face_a_set(actor);
        Big_actor06_face_a_cue++;
    }
    if (*(u8 *)&Big_actor06_face_b_cue->scene != 0xFF && Big_actor06_face_b_cue->scene == scene->scene &&
        Big_actor06_face_b_cue->time == scene->time) {
        Big_actor06_face_b_state.entry = Big_actor06_face_b_tbl[Big_actor06_face_b_cue->frames];
        Big_actor06_face_b_set(actor);
        Big_actor06_face_b_cue++;
    }
    Big_actor06_face_step(actor);
}

/* Mode 0: sets up the model and its scale words and points both cue lists at their
   start. */
void Big_actor06_init(actor)
    u8 *actor;
{
    extern FaceCue *Big_actor06_face_a_cue, *Big_actor06_face_b_cue;
    extern FaceCue Big_actor06_face_a_cue_tbl[], Big_actor06_face_b_cue_tbl[];
    void Obj_model_set();

    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    Big_actor06_face_a_cue = Big_actor06_face_a_cue_tbl;
    Big_actor06_face_b_cue = Big_actor06_face_b_cue_tbl;
    actor[8]++;
}

/* On the first step starts animation 1; after that does nothing. */
void func_801016B8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80101704(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_80101750(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_8010179C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void func_801017E8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void func_80101834(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void func_80101880(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 8; after that does nothing. */
void func_801018CC(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        actor[0xA]++;
    }
}

/* The big actor's frame: runs the action in byte 9, rounds the position and steps
   the animation unless byte 0xD is set, then runs the texture cues. */
void Big_actor06_play(u8 *actor) {
    extern void (*Big_actor06_act_tbl[])();
    void Vec_fixed_to_short();
    void Obj_anim_step();
    void Big_actor06_face_cue_run();

    Big_actor06_act_tbl[actor[9]]();
    if (*(s8 *)(actor + 0xD) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
    Big_actor06_face_cue_run(actor);
}

/* Entry. In mode 0 runs the set-up first; every frame runs the big actor's frame
   routine. */
void Big_actor06_main(u8 *actor) {
    void Big_actor06_init();
    void Big_actor06_play();

    if (actor[8] == 0) {
        Big_actor06_init();
    }
    Big_actor06_play(actor);
}

/* Mode 0: sets up the model and the scale words, puts the actor at height -400 and
   starts animation 0. */
void Actor0A_init(actor)
    u8 *actor;
{
    void Obj_model_set();
    void Obj_anim_set();

    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x20) = 0xFE700000;
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

/* Does nothing. */
void func_80101A38(void) {
}

/* Action 1, by the step in byte 0xA: step 0 creates an effect 0x0E (piece sender,
   distance 500) at the actor's x and z, height 0; steps 1 and 2 move the actor up 1
   or 2 units a frame. */
void Actor0A_act_rise(u8 *actor) {
    u8 *Effect0E_spawn();
    struct { s16 x, y, z, pad; } pos;
    s32 x, z;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        x = *(s16 *)(actor + 0x1E);
        pos.y = 0;
        pos.x = x;
        z = *(s16 *)(actor + 0x26);
        pos.z = z;
        Effect0E_spawn(&pos, 0x1F4, 0);
        break;
    case 1:
        *(s32 *)(actor + 0x20) += 0xFFFF0000;
        break;
    case 2:
        *(s32 *)(actor + 0x20) += 0xFFFE0000;
        break;
    }
}

/* Action 2: bobs the actor 20 units either way about height -1000 on a sine, a full
   wave every 64 frames. */
void Actor0A_act_bob(u8 *actor) {
    s32 rsin();

    if (actor[0xA] == 0) {
        actor[0xC] = 0;
        actor[0xA]++;
    } else {
        s32 phase = actor[0xC] + 1;

        actor[0xC] = phase;
        *(s32 *)(actor + 0x20) = rsin((s8)phase << 6) * 0x140 + 0xFC180000;
    }
}

/* The actor's frame: runs the action in byte 9, rounds the position, steps the
   animation and builds the model. */
void Actor0A_play(u8 *actor) {
    extern void (*Actor0A_act_tbl[])();
    void Vec_fixed_to_short();
    void Obj_anim_step_pose();
    void Obj_model_build_rot();

    Actor0A_act_tbl[actor[9]]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Entry. In mode 0 runs the set-up first; every frame runs the big actor's frame
   routine. */
void Actor0A_main(u8 *actor) {
    void Actor0A_init();
    void Actor0A_play();

    if (actor[8] == 0) {
        Actor0A_init();
    }
    Actor0A_play(actor);
}

/* Sets up the model on the first frame. Every frame: grey colour from byte 0xE, and
   the model matrix turned half round in y and by the angle at 0xC in z (a big actor
   of this stage writes that angle). */
void Small_obj1B_main(u8 *actor) {
    typedef struct { s32 m[8]; } Matrix_80101C08;
    typedef struct { s16 x, y, z, pad; } Angle_80101C08;
    void Obj_model_set();
    void RotMatrix();
    void MulMatrix();
    Matrix_80101C08 matrix;
    Angle_80101C08 angle;

    if (actor[8] == 0) {
        actor[0] |= 4;
        Obj_model_set(actor, 0);
        *(s16 *)(actor + 0xC) = 0;
        actor[8]++;
    }
    *(s32 *)(actor + 0x40) = actor[0xE] * 0x10101;
    angle.x = 0;
    angle.y = 0x800;
    angle.z = *(u16 *)(actor + 0xC);
    ((Matrix_80101C08 *)(actor + 0x18))->m[0] = 0x1000;
    ((Matrix_80101C08 *)(actor + 0x18))->m[1] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[2] = 0x1000;
    ((Matrix_80101C08 *)(actor + 0x18))->m[3] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[4] = 0x1000;
    ((Matrix_80101C08 *)(actor + 0x18))->m[5] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[6] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[7] = 0;
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrix(&angle, &matrix);
    MulMatrix(actor + 0x18, &matrix);
}

/* Animates the texture of a quad of its model: writes one of four sets of texture
   coordinates, the next every 4 frames, and closes the work after the fourth. */
void Eve_work0B_main(u8 *actor) {
    typedef struct { u8 pad0[8]; s32 image; u8 padC[0xC]; } Sprite_80101CE8;
    extern u8 Eve_work0B_uv_tbl[][8];
    void Close_EVE_WORK(actor);
    void Model_quads_get();
    void Quad_uv_set();
    Sprite_80101CE8 sprite;

    if ((s8)++actor[0xC] == 4) {
        actor[0xC] = 0;
        if ((s8)++actor[0xD] == 4) {
            Close_EVE_WORK(actor);
            return;
        }
    }
    Model_quads_get(&sprite, *(s32 *)(actor + 0x1C), 0, 5);
    Quad_uv_set(sprite.image, 0, Eve_work0B_uv_tbl[*(s8 *)(actor + 0xD)]);
}

/* Creates an event work of kind 0x0B and gives it the model 0xC0000. No caller found
   in the C source. */
void Eve_work0B_spawn(void) {
    u8 *Eve_work_alloc();
    s32 Model_find();
    u8 *work = Eve_work_alloc();

    if (work != 0) {
        work[0] = 1;
        work[2] = 0xB;
        work[0xD] = 0;
        work[0xC] = 0;
        *(s32 *)(work + 0x1C) = Model_find(0xC0000);
    }
}

