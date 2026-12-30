#include "common.h"
#include "memory_map.h"
#include "rock_neo/scene.h"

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
extern void *Stage_area_exit_tbl[];
extern StageScreenEntry Stage_area_light_tbl[];
extern StageScreenPart Stage_block_look_tbl[];
extern s32 Stage_area_block_look_index_tbl[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void Stage_area_step_reset(void);

/* Sets up the area that is entered: background layers, the map grid's box and cells, the object list,
   the block looks, no on-screen map, and the area routine back at step 0. */
void Stage_area_enter(void) {
    s8 *area_no = &Game_area_no;
    s32 area;
    void *placement_list;
    void *data;

    Bg_init(Stage_area_bg_tbl[*area_no]);
    area = *area_no;
    STAGE_TEX_SLOT->w = Map_area_grids[area].w;
    STAGE_TEX_SLOT->h = Map_area_grids[area].h;
    STAGE_TEX_SLOT->x = Map_area_grids[area].x;
    STAGE_TEX_SLOT->y = Map_area_grids[area].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    data = Map_area_grids[area].data;
    Player_weapon_mode[0] = 0; /* Clear the weapon mode. */
    placement_list = Stage_obj_list_tbl[area];
    STAGE_TEX_SLOT->buffer = MEM_STAGE_IDX;
    STAGE_TEX_SLOT->data = data;
    STAGE_TEX_SLOT->table = Stage_area_exit_tbl[area];
    Obj_list_create(placement_list, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area_no]], &Stage_area_light_tbl[*area_no]);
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
extern void (**Stage_area_phase_tbl[])(void *);

/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    Stage_area_phase_tbl[Game_story_phase][Game_area_no](&Sce_area_work);
}

void Sce_event_start(s32);

/* Routine of one area, run while no scene runs: starts scene 0x30 once. */
void St18_area0_scene30_start(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_event_start(0x30);
        area->step++;
    }
}

/* Does nothing. */
void St18_area1_phase0_run(void) {
}

/* Does nothing. */
void St18_area2_phase0_run(void) {
}

typedef union {
    s32 fixed;
    struct { u16 fraction; s16 whole; } part;
} Effect0ECoord;

/* Layout of effect kind 0x0E. The emitter and its pieces interpret the
 * source slot differently, as shown by their respective initializers. */
typedef struct EFFECT0E_WORK {
    u8 flags, id, kind, variant;
    u8 x4, x5, control_flags, x7;
    u8 mode, act, step, xB;
    s8 is_piece, counter;
    u8 uv_frame;
    s8 uv_cycle;
    u8 x10[4];
    s32 sprite_texture, sprite_color;
    s16 sprite_x, sprite_y, sprite_z;
    u8 u, v;
    s16 sprite_size, draw_size;
    union {
        struct EFFECT0E_WORK *parent;
        s16 emitter_radius;
    } source;
    Effect0ECoord fixed_x, fixed_y, fixed_z;
    u8 x38[4];
    s16 size, heading;
    s32 radius;
} EFFECT0E_WORK;

void Effect0E_piece_play(EFFECT0E_WORK *actor);
s32 rand();

/* Mode 0 of a piece: picks one of four picture cycles at random, sets colour and
   size fields, then runs mode 1 once. */
void Effect0E_piece_init(EFFECT0E_WORK *actor) {
    s32 roll;

    actor->uv_frame = 0;
    actor->counter = 0;
    actor->flags |= 0x22;
    roll = rand();
    actor->sprite_texture = 0x3CC00028;
    actor->uv_cycle = roll & 3;
    actor->sprite_color = 0x2C808080;
    actor->sprite_size = 0x20;
    actor->draw_size = 0;
    actor->size = 0;
    actor->mode++;
    Effect0E_piece_play(actor);
}

/* A piece's action, by its step. Step 0, 16 frames: grows (size up 128
   a frame), rises 40 units a frame and moves out from the parent along its own heading:
   to its starting radius it adds up to 500 units on a quarter sine wave. Step 1: rises
   16 frames more, then goes to the next mode. The empty tests of actor are for the
   match. */
void Effect0E_piece_act_rise(EFFECT0E_WORK *actor) {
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

    switch (actor->step) {
    case 0:
        if (++actor->counter == 0x10) {
            actor->step++;
        }
        value = func_80069630(actor->size);
        amount = 0x4060000000000000LL;
        if (actor != 0) {
            sine = 0;
        }
        actor->size = func_80069530(func_80069038(value, amount));
        sine = rsin(actor->counter << 6);
        one = 0x1000;
        offset[2] = actor->radius + sine * 8000;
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
        RotMatrixY(actor->heading, (matrix[0] = one, matrix), one);
        ApplyMatrixLV(matrix, offset, turned);
        actor->fixed_x.fixed = turned[0] + (actor->source.parent->sprite_x << 16);
        actor->fixed_z.fixed = turned[2] + (actor->source.parent->sprite_z << 16);
        value = func_80069630(actor->fixed_y.fixed);
        amount = 0x4144000000000000LL;
        if (actor != 0) {
            sine = 0;
        }
        actor->fixed_y.fixed = func_80069530(func_80069870(value, amount));
        break;
    case 1:
        if (++actor->counter == 0x20) {
            actor->mode++;
        }
        value = func_80069630(actor->fixed_y.fixed);
        amount = 0x4144000000000000LL;
        if (actor != 0) {
            sine = 0;
        }
        actor->fixed_y.fixed = func_80069530(func_80069870(value, amount));
        break;
    }
}

extern void (*Effect0E_piece_act_tbl[])(EFFECT0E_WORK *);
extern u8 *Effect0E_piece_uv_tbl[];
extern u8 Effect0E_piece_uv_count_tbl[];

/* Mode 1 of a piece: runs its action, copies the position and size to the drawn
   fields and steps the chosen picture cycle. */
void Effect0E_piece_play(EFFECT0E_WORK *actor) {
    u8 *frames;
    s32 x, y, z;

    Effect0E_piece_act_tbl[actor->act](actor);
    x = actor->fixed_x.part.whole;
    y = actor->fixed_y.part.whole;
    z = actor->fixed_z.part.whole;
    actor->sprite_x = x;
    actor->sprite_y = y;
    actor->sprite_z = z;
    actor->draw_size = actor->size >> 8;
    actor->uv_frame++;
    if ((s8)actor->uv_frame >= Effect0E_piece_uv_count_tbl[actor->uv_cycle]) {
        actor->uv_frame = 0;
    }
    frames = Effect0E_piece_uv_tbl[actor->uv_cycle];
    actor->u = frames[(s8)actor->uv_frame * 2];
    actor->v = frames[(s8)actor->uv_frame * 2 + 1];
}

/* Frees a piece. The argument is passed through to Effect_free untouched. */
void Effect0E_piece_free(void) {
    Effect_free();
}

/* Mode 0 of the sender: first wait 5 frames. */
void Effect0E_emitter_init(EFFECT0E_WORK *actor) {
    actor->counter = 5;
    actor->mode++;
}

/* Mode 1 of the sender: every 5 frames creates a piece (effect 0x0E with is_piece = 1) with a random heading, starting at the sender's height and distance. */
void Effect0E_emitter_play(EFFECT0E_WORK *actor) {
    u8 *Effect_alloc();
    s32 rand();
    EFFECT0E_WORK *effect;
    s32 wait = (u8)actor->counter - 1;

    actor->counter = wait;
    if ((wait << 24) == 0) {
        effect = (EFFECT0E_WORK *)Effect_alloc();
        if (effect != 0) {
            effect->flags = 1;
            effect->kind = 0xE;
            effect->variant = actor->variant;
            effect->is_piece = 1;
            effect->source.parent = actor;
            effect->control_flags |= 0x20;
            effect->heading = rand() & 0xFFF;
            effect->radius = actor->source.emitter_radius << 16;
            effect->fixed_y.fixed = actor->sprite_y << 16;
        }
        actor->counter = 5;
    }
}

/* Frees an emitter. The argument is passed through to Effect_free untouched. */
void Effect0E_emitter_free(void) {
    Effect_free();
}

/* Entry. Runs the mode from the emitter or piece table, as selected by is_piece. */
void Effect0E_main(EFFECT0E_WORK *actor) {
    extern void (*Effect0E_emitter_mode_tbl[])();
    extern void (*Effect0E_piece_mode_tbl[])();
    void (*handler)();

    if (actor->is_piece == 0) {
        handler = Effect0E_emitter_mode_tbl[actor->mode];
    } else {
        handler = Effect0E_piece_mode_tbl[actor->mode];
    }
    handler();
}

/* Creates an effect 0x0E emitter at a position; radius sets the starting
 * distance of its pieces, and variant sets the emitter variant. Returns the
 * effect, or 0 if no slot is free. */
u8 *Effect0E_spawn(u16 *pos, s32 radius, s32 variant) {
    u8 *Effect_alloc();
    EFFECT0E_WORK *effect = (EFFECT0E_WORK *)Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 0xE;
        effect->sprite_x = pos[0];
        effect->sprite_y = pos[1];
        effect->sprite_z = pos[2];
        effect->is_piece = 0;
        effect->variant = variant;
        effect->control_flags |= 0x20;
        effect->source.emitter_radius = radius;
        return (u8 *)effect;
    }
    return 0;
}
#include "rock_neo/obj_work.h"
#include "stage_script_state.h"

typedef struct {
    u8 x0[6];
    s16 color;
} BigActor05Part;

/* The walk and colour-pulse counters are specific to this kind of actor. */
typedef union {
    OBJ_WORK common;
    struct {
        u8 x0[0xC];
        u8 walk_count;
        s8 anim_hold, glow, fading;
        u8 x10[0x14B - 0x10];
        s8 glow_disabled;
        u8 x14C[0x180 - 0x14C];
        BigActor05Part parts[24];
    } specific;
} BigActor05Work;

extern ScriptState Big_actor05_face_a_state;

/* Restarts the current entry of the first texture script: puts its picture on model
   part 0x10. */
void Big_actor05_face_a_set(OBJ_WORK *actor) {
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor05_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_face_a_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, value);
}

extern ScriptState Big_actor05_face_b_state;

/* Restarts the current entry of the second texture script: puts its picture on model
   part 0x12. */
void Big_actor05_face_b_set(OBJ_WORK *actor) {
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor05_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor05_face_b_state.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_80100878;
#define FRAMES_80100878(track) (((Entry_80100878 *)(track).entry)->frames)

/* One frame of both texture scripts. An entry's second number is how many frames it
   lasts: 0 holds it for good, a negative one jumps back that many entries. */
void Big_actor05_face_step(OBJ_WORK *actor) {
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
   either list, starts that texture script; then steps both scripts. The
   16-bit comparison reads the adjacent shot and part bytes together. */
void Big_actor05_face_cue_run(OBJ_WORK *actor) {
    extern u8 *Big_actor05_face_a_tbl[], *Big_actor05_face_b_tbl[];
    void Big_actor05_face_a_set();
    void Big_actor05_face_b_set();
    void Big_actor05_face_step();
    SCENE_WORK *scene = &Scene_work;

    if (*(u8 *)&Big_actor05_face_a_cue->scene != 0xFF && Big_actor05_face_a_cue->scene == *(u16 *)&scene->shot &&
        Big_actor05_face_a_cue->time == scene->part_time) {
        Big_actor05_face_a_state.entry = Big_actor05_face_a_tbl[Big_actor05_face_a_cue->frames];
        Big_actor05_face_a_set(actor);
        Big_actor05_face_a_cue++;
    }
    if (*(u8 *)&Big_actor05_face_b_cue->scene != 0xFF && Big_actor05_face_b_cue->scene == *(u16 *)&scene->shot &&
        Big_actor05_face_b_cue->time == scene->part_time) {
        Big_actor05_face_b_state.entry = Big_actor05_face_b_tbl[Big_actor05_face_b_cue->frames];
        Big_actor05_face_b_set(actor);
        Big_actor05_face_b_cue++;
    }
    Big_actor05_face_step(actor);
}

/* Mode 0: sets up the model and its scale words, points both cue lists at their
   start, sets the 24 model-part colours to 0x4210, and starts the glow. */
void Big_actor05_init(actor)
    BigActor05Work *actor;
{
    extern FaceCue Big_actor05_face_a_cue_tbl[], Big_actor05_face_b_cue_tbl[];
    void Obj_model_set();
    s32 i;
    s32 color;

    Obj_model_set(actor, 0);
    *(s32 *)&actor->common.scale_x = 0x02000200;
    *(s32 *)&actor->common.scale_z = 0x200;
    Big_actor05_face_a_cue = Big_actor05_face_a_cue_tbl;
    Big_actor05_face_b_cue = Big_actor05_face_b_cue_tbl;
    color = 0x4210;
    for (i = 0x17; i >= 0; i--) {
        actor->specific.parts[i].color = color;
    }
    *(s16 *)&actor->specific.glow = 0;
    actor->common.mode++;
}

/* Action 0: starts animation 16 once. */
void Big_actor05_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 16, 0);
        actor->step++;
    }
}

/* Action: starts animation 17 once. */
void Big_actor05_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 17, 0);
        actor->step++;
    }
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 18; after that does nothing. */
void Big_actor05_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 18, 0);
        actor->step++;
    }
}

/* Starts animation 19 once and lets it run. */
void Big_actor05_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 19, 0);
        actor->step++;
    }
}

/* On the first step starts animation 20; after that does nothing. */
void Big_actor05_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 20, 0);
        actor->step++;
    }
}

/* Action: starts animation 0x1B, and when the pose frame of the current animation
   step reaches 0x35 starts animation 0x15. */
void Big_actor05_act5(OBJ_WORK *actor) {
    void Obj_anim_set();

    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x1B, 0);
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step == 0x35) {
            Obj_anim_set(actor, 0x15, 0);
            actor->step++;
        }
        break;
    case 2:
        break;
    }
}

/* Action: on its first frame rounds the position and starts animation 0x16. */
void Big_actor05_act6(OBJ_WORK *actor) {
    void Vec_fixed_to_short();
    void Obj_anim_set();

    if (actor->step == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_set(actor, 0x16, 0);
        actor->step++;
    }
}

/* On the first step starts animation 23; after that does nothing. */
void Big_actor05_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 23, 0);
        actor->step++;
    }
}

/* On the first step starts animation 24; after that does nothing. */
void Big_actor05_act8(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 24, 0);
        actor->step++;
    }
}

/* On the first step starts animation 25; after that does nothing. */
void Big_actor05_act9(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 25, 0);
        actor->step++;
    }
}

/* Action: starts animation 26 once. */
void Big_actor05_act10(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 26, 0);
        actor->step++;
    }
}

/* Action: walks forward from a fixed place with animation 0x10, speed 0x50: 20
   frames straight, 28 frames turning +0x14 a frame, then straight. */
void Big_actor05_act_walk_curve(BigActor05Work *actor) {
    void Obj_move_by_heading();
    void Obj_anim_set();

    s32 count;

    switch (actor->common.step) {
    case 0:
        Obj_anim_set(actor, 0x10, 0);
        actor->specific.walk_count = 0x14;
        actor->common.heading = 0x5DC;
        actor->common.x_fixed = 0xFEB60000;
        actor->common.z_fixed = 0xFE520000;
        actor->common.step++;
        break;
    case 1:
        count = actor->specific.walk_count - 1;
        actor->specific.walk_count = count;
        if ((count << 24) == 0) {
            actor->specific.walk_count = 0x1C;
            actor->common.step++;
        }
        break;
    case 2:
        count = actor->specific.walk_count - 1;
        actor->specific.walk_count = count;
        if ((count << 24) == 0) {
            actor->common.step++;
        }
        *(u16 *)&actor->common.heading += 0x14;
        break;
    }
    Obj_move_by_heading(actor, 0x50, 0, 0);
}

/* Action: walks forward from a fixed place with animation 2, speed 0x50: 20 frames
   straight, then turns -0x14 a frame for as long as the action lasts. */
void Big_actor05_act_walk_circle(BigActor05Work *actor) {
    void Obj_move_by_heading();
    void Obj_anim_set();

    s32 count;

    switch (actor->common.step) {
    case 0:
        Obj_anim_set(actor, 2, 0);
        actor->specific.walk_count = 0x14;
        actor->common.x_fixed = 0xFE5C0000;
        actor->common.heading = 0;
        actor->common.z_fixed = 0xFF3D0000;
        actor->common.step++;
        break;
    case 1:
        count = actor->specific.walk_count - 1;
        actor->specific.walk_count = count;
        if ((count << 24) == 0) {
            actor->specific.walk_count = 0x1C;
            actor->common.step++;
        }
        break;
    case 2:
        *(u16 *)&actor->common.heading -= 0x14;
        break;
    }
    Obj_move_by_heading(actor, 0x50, 0, 0);
}

typedef struct { s32 m[8]; } SmallObj1BMatrix;

typedef struct {
    u8 flags, id, kind, variant;
    u8 x4[4];
    u8 mode;
    u8 x9[3];
    u16 angle_z;
    u8 shade, xF;
    u8 x10[8];
    SmallObj1BMatrix matrix;
    u8 x38[8];
    s32 rgb;
} SmallObj1BWork;

/* The big actor's frame: runs the action, moves and animates unless anim_hold is set,
   and runs the texture cues. In actions 1, 2 and 5 sets the Z angle of the
   scene's slot 3 small object from a table by pose frame. Unless glow_disabled
   is -1, pulses the colour of model part 20 up and down in 15 steps. */
void Big_actor05_play(void *arg) {
    extern void (*Big_actor05_act_tbl[])();
    extern SmallObj1BWork *Scene_actor_slot3;
    extern u16 Big_actor05_act1_angle_tbl[];
    extern u16 Big_actor05_act2_angle_tbl[];
    extern u16 Big_actor05_act5_angle_tbl[];
    void Vec_fixed_to_short();
    void Obj_anim_step();
    void Big_actor05_face_cue_run();
    BigActor05Work *actor = arg;
    SmallObj1BWork *other;

    Big_actor05_act_tbl[actor->common.act]();
    if (actor->specific.anim_hold == 0) {
        Vec_fixed_to_short(&actor->common.x_fixed, &actor->common.x);
        Obj_anim_step(actor);
    }
    Big_actor05_face_cue_run(&actor->common);
    other = Scene_actor_slot3;
    switch (actor->common.act) {
    case 1:
        if (*actor->common.anim_step >= 0x22) {
            other->angle_z = Big_actor05_act1_angle_tbl[*actor->common.anim_step];
        }
        break;
    case 2:
        if (*actor->common.anim_step < 5) {
            other->angle_z = Big_actor05_act2_angle_tbl[*actor->common.anim_step];
        }
        break;
    case 5:
        if (actor->common.anim_no == 0x15 && *actor->common.anim_step >= 0x1B) {
            other->angle_z = Big_actor05_act5_angle_tbl[*actor->common.anim_step];
        }
        break;
    }
    if (actor->specific.glow_disabled != -1) {
        if (actor->specific.fading == 0) {
            if (++actor->specific.glow == 0xF) {
                actor->specific.fading = 1;
            }
        } else {
            if (--actor->specific.glow == 0) {
                actor->specific.fading = 0;
            }
        }
        actor->specific.parts[20].color = (u8)actor->specific.glow * 0x421 + 0x4210;
    }
}

/* Entry. In mode 0 runs the set-up first; every frame runs the big actor's frame
   routine. */
void Big_actor05_main(OBJ_WORK *actor) {
    void Big_actor05_init();
    void Big_actor05_play();

    if (actor->mode == 0) {
        Big_actor05_init();
    }
    Big_actor05_play(actor);
}

#include "stage_script_state.h"

/* Restarts the current entry of the first texture script: puts its picture on model
   part 0x10. */
void Big_actor06_face_a_set(OBJ_WORK *actor) {
    extern ScriptState Big_actor06_face_a_state;
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor06_face_a_state.frame = 0;
    value = Uv_cell_offset(*Big_actor06_face_a_state.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x110010, value);
}

/* Restarts the current entry of the second texture script: puts its picture on model
   part 0x12. */
void Big_actor06_face_b_set(OBJ_WORK *actor) {
    extern ScriptState Big_actor06_face_b_state;
    s32 Uv_cell_offset();
    void Model_part_uv_copy();
    s32 value;

    Big_actor06_face_b_state.frame = 0;
    value = Uv_cell_offset(*Big_actor06_face_b_state.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_801013D4;

#define FRAMES_801013D4(track) (((Entry_801013D4 *)(track).entry)->frames)

/* One frame of both texture scripts. An entry's second number is how many frames it
   lasts: 0 holds it for good, a negative one jumps back that many entries. */
void Big_actor06_face_step(OBJ_WORK *actor) {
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

/* When the scene clock (shot, part, frames in the part) reaches the next cue of
   either list, starts that texture script; then steps both scripts. */
void Big_actor06_face_cue_run(OBJ_WORK *actor) {
    extern FaceCue *Big_actor06_face_a_cue, *Big_actor06_face_b_cue;
    extern u8 *Big_actor06_face_a_tbl[], *Big_actor06_face_b_tbl[];
    extern ScriptState Big_actor06_face_a_state;
    extern ScriptState Big_actor06_face_b_state;
    void Big_actor06_face_a_set();
    void Big_actor06_face_b_set();
    void Big_actor06_face_step();
    SCENE_WORK *scene = &Scene_work;

    if (*(u8 *)&Big_actor06_face_a_cue->scene != 0xFF && Big_actor06_face_a_cue->scene == *(u16 *)&scene->shot &&
        Big_actor06_face_a_cue->time == scene->part_time) {
        Big_actor06_face_a_state.entry = Big_actor06_face_a_tbl[Big_actor06_face_a_cue->frames];
        Big_actor06_face_a_set(actor);
        Big_actor06_face_a_cue++;
    }
    if (*(u8 *)&Big_actor06_face_b_cue->scene != 0xFF && Big_actor06_face_b_cue->scene == *(u16 *)&scene->shot &&
        Big_actor06_face_b_cue->time == scene->part_time) {
        Big_actor06_face_b_state.entry = Big_actor06_face_b_tbl[Big_actor06_face_b_cue->frames];
        Big_actor06_face_b_set(actor);
        Big_actor06_face_b_cue++;
    }
    Big_actor06_face_step(actor);
}

/* Mode 0: sets up the model and its scale words and points both cue lists at their
   start. */
void Big_actor06_init(actor)
    OBJ_WORK *actor;
{
    extern FaceCue *Big_actor06_face_a_cue, *Big_actor06_face_b_cue;
    extern FaceCue Big_actor06_face_a_cue_tbl[], Big_actor06_face_b_cue_tbl[];
    void Obj_model_set();

    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Big_actor06_face_a_cue = Big_actor06_face_a_cue_tbl;
    Big_actor06_face_b_cue = Big_actor06_face_b_cue_tbl;
    actor->mode++;
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor06_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor06_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor06_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor06_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor06_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor06_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void Big_actor06_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        actor->step++;
    }
}

/* On the first step starts animation 8; after that does nothing. */
void Big_actor06_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 8, 0);
        actor->step++;
    }
}

/* Animation hold is specific to this scripted big actor. */
typedef struct {
    u8 x0[0xD];
    s8 anim_hold;
} BigActor06Control;

/* Runs the action, rounds the position and steps the animation unless it is
   held, then runs the texture cues. */
void Big_actor06_play(OBJ_WORK *actor) {
    extern void (*Big_actor06_act_tbl[])();
    void Vec_fixed_to_short();
    void Obj_anim_step();
    void Big_actor06_face_cue_run();

    Big_actor06_act_tbl[actor->act]();
    if (((BigActor06Control *)actor)->anim_hold == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor06_face_cue_run(actor);
}

/* Entry. In mode 0 runs the set-up first; every frame runs the big actor's frame
   routine. */
void Big_actor06_main(OBJ_WORK *actor) {
    void Big_actor06_init();
    void Big_actor06_play();

    if (actor->mode == 0) {
        Big_actor06_init();
    }
    Big_actor06_play(actor);
}

/* Mode 0: sets up the model and the scale words, puts the actor at height -400 and
   starts animation 0. */
void Actor0A_init(actor)
    OBJ_WORK *actor;
{
    void Obj_model_set();
    void Obj_anim_set();

    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->y_fixed = 0xFE700000;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* Does nothing. */
void Actor0A_act0(void) {
}

/* Action 1, by the step: step 0 creates an effect 0x0E (piece sender,
   distance 500) at the actor's x and z, height 0; steps 1 and 2 move the actor up 1
   or 2 units a frame. */
void Actor0A_act_rise(OBJ_WORK *actor) {
    u8 *Effect0E_spawn();
    struct { s16 x, y, z, pad; } pos;
    s32 x, z;

    switch (actor->step) {
    case 0:
        actor->step++;
        /* Load the signed integer half of each fixed-point coordinate directly. */
        x = ((s16 *)&actor->x_fixed)[1];
        pos.y = 0;
        pos.x = x;
        z = ((s16 *)&actor->z_fixed)[1];
        pos.z = z;
        Effect0E_spawn(&pos, 0x1F4, 0);
        break;
    case 1:
        actor->y_fixed += 0xFFFF0000;
        break;
    case 2:
        actor->y_fixed += 0xFFFE0000;
        break;
    }
}

typedef struct {
    u8 x0[0xC];
    u8 bob_phase;
} Actor0AControl;

/* Action 2: bobs the actor 20 units either way about height -1000 on a sine, a full
   wave every 64 frames. */
void Actor0A_act_bob(OBJ_WORK *actor) {
    s32 rsin();

    if (actor->step == 0) {
        ((Actor0AControl *)actor)->bob_phase = 0;
        actor->step++;
    } else {
        s32 phase = ((Actor0AControl *)actor)->bob_phase + 1;

        ((Actor0AControl *)actor)->bob_phase = phase;
        actor->y_fixed = rsin((s8)phase << 6) * 0x140 + 0xFC180000;
    }
}

/* The actor's frame: runs the action, rounds the position, steps the
   animation and builds the model. */
void Actor0A_play(OBJ_WORK *actor) {
    extern void (*Actor0A_act_tbl[])();
    void Vec_fixed_to_short();
    void Obj_anim_step_pose();
    void Obj_model_build_rot();

    Actor0A_act_tbl[actor->act]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Entry. In mode 0 runs the set-up first; every frame runs the actor. */
void Actor0A_main(OBJ_WORK *actor) {
    void Actor0A_init();
    void Actor0A_play();

    if (actor->mode == 0) {
        Actor0A_init();
    }
    Actor0A_play(actor);
}

/* Sets up the model on the first frame. Every frame: grey colour from the shade, and
   the model matrix turned half round in y and by the z angle (a big actor
   of this stage writes that angle). */
void Small_obj1B_main(SmallObj1BWork *actor) {
    typedef struct { s16 x, y, z, pad; } RotationAngles;
    void Obj_model_set();
    void RotMatrix();
    void MulMatrix();
    SmallObj1BMatrix matrix;
    RotationAngles angle;

    if (actor->mode == 0) {
        actor->flags |= 4;
        Obj_model_set(actor, 0);
        actor->angle_z = 0;
        actor->mode++;
    }
    actor->rgb = actor->shade * 0x10101;
    angle.x = 0;
    angle.y = 0x800;
    angle.z = actor->angle_z;
    actor->matrix.m[0] = 0x1000;
    actor->matrix.m[1] = 0;
    actor->matrix.m[2] = 0x1000;
    actor->matrix.m[3] = 0;
    actor->matrix.m[4] = 0x1000;
    actor->matrix.m[5] = 0;
    actor->matrix.m[6] = 0;
    actor->matrix.m[7] = 0;
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrix(&angle, &matrix);
    MulMatrix(&actor->matrix, &matrix);
}

/* Kind 0x0B uses its own event-work layout. */
typedef struct {
    u8 flags, id, kind, variant;
    u8 x4[8];
    u8 frame_time, frame;
    u8 xE[0x1C - 0xE];
    s32 model;
} EveWork0B;

/* Animates the texture of a quad of its model: writes one of four sets of texture
   coordinates, the next every 4 frames, and closes the work after the fourth. */
void Eve_work0B_main(EveWork0B *work) {
    typedef struct { u8 x0[8]; s32 image; u8 xC[0xC]; } QuadImage;
    extern u8 Eve_work0B_uv_tbl[][8];
    void Close_EVE_WORK();
    void Model_quads_get();
    void Quad_uv_set();
    QuadImage sprite;

    if ((s8)++work->frame_time == 4) {
        work->frame_time = 0;
        if ((s8)++work->frame == 4) {
            Close_EVE_WORK(work);
            return;
        }
    }
    Model_quads_get(&sprite, work->model, 0, 5);
    Quad_uv_set(sprite.image, 0, Eve_work0B_uv_tbl[(s8)work->frame]);
}

/* Creates an event work of kind 0x0B and gives it the model 0xC0000. No caller found
   in the C source. */
void Eve_work0B_spawn(void) {
    u8 *Eve_work_alloc();
    s32 Model_find();
    EveWork0B *work = (EveWork0B *)Eve_work_alloc();

    if (work != 0) {
        work->flags = 1;
        work->kind = 0xB;
        work->frame = 0;
        work->frame_time = 0;
        work->model = Model_find(0xC0000);
    }
}

