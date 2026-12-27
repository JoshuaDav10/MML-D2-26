#include "common.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void Sce_event_start(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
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
extern u8 Player_weapon_mode[];
extern s32 D_80102654[];
extern void *D_801026C0[];
extern void *D_801026E0[];
extern StageScreenEntry D_801026E8[];
extern StageScreenPart D_80102738[];
extern s32 D_80102760[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);
void func_80100200(void);

/* Loads the current room's texture window and screen tables. */
void Stage_area_enter(void) {
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    void *data;

    Bg_init(D_80102654[*room]);
    i = *room;
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    data = Map_area_grids[i].data;
    Player_weapon_mode[0] = 0;
    tex = D_801026C0[i];
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->data = data;
    STAGE_TEX_SLOT->table = D_801026E0[i];
    Obj_list_create(tex, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_80102738[D_80102760[*room]], &D_801026E8[*room]);
    func_8005DC10(0);
    func_80100200();
}

extern s32 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100200(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80102778[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_80102778[Game_story_phase][Game_area_no](&Sce_area_work);
}

void func_80100264(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_event_start(74);
        evp->x4++;
    }
}

/* Does nothing. */
void func_801002B0(EVE_WORK *work) {
}

extern s16 Area_change_pos_z;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Requests sound sequence `index` of bank 21 and resets the playback state. */
void func_801002B8(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 21;
    Area_change_area_no = index;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010031C(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002B8(1U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x34);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_2 |= 2;
        temp_v1_3 = M2C_FIELD(arg0, u8 **, 0x38);
        *temp_v1_3 |= 2;
    }
}

/* Cutscene cue: hides three actors and drops the lead one into place. */
void func_801003A0(u8 *seq) {
    u8 *obj;
    u8 *lead;
    s32 mask = ~2;

    if (*(s32 *)(seq + 0x10) == 0) {
        func_801002B8(0);
        obj = *(u8 **)(seq + 0x34);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x2C);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x38);
        obj[9] = 1;
        obj[0] &= mask;
        lead = *(u8 **)(seq + 0x24);
        *(s32 *)(lead + 0x1C) = 0xFF380000;
        lead[9] = 0;
        lead[0xA] = 0;
        *(s32 *)(lead + 0x24) = 0xFF9C0000;
        lead[0] |= 2;
        lead = *(u8 **)(seq + 0x28);
        lead[0] |= 2;
        obj = *(u8 **)(seq + 0x30);
        obj[0] |= 2;
    }
    if (*(s32 *)(seq + 0x10) == 0x96) {
        lead = *(u8 **)(seq + 0x24);
        lead[9] = 1;
        lead[0xA] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004A0(void *arg0) {
    void *temp_v0;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xD2) {
        temp_v0_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v0_2, s8 *, 9) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0x110) = 9;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004EC(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x29) {
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 3;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100534(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Cutscene cue: swaps which group of actors is visible. */
void func_8010055C(u8 *seq) {
    u8 *obj;
    s32 mask = ~2;

    if (*(s32 *)(seq + 0x10) == 0) {
        func_801002B8(1);
        obj = *(u8 **)(seq + 0x24);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x28);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x30);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x34);
        obj[0] |= 2;
        obj = *(u8 **)(seq + 0x2C);
        obj[0] |= 2;
    }
}

/* Cutscene cue: poses the lead actor at timed points. */
void func_80100610(u8 *seq) {
    u8 *obj;
    s32 mask = ~2;

    if (*(s32 *)(seq + 0x10) == 0) {
        func_801002B8(0);
        obj = *(u8 **)(seq + 0x24);
        obj[9] = 5;
        obj[0xA] = 0;
        *(s16 *)(obj + 0x56) = 0xA28;
        obj[0] |= 2;
        obj = *(u8 **)(seq + 0x28);
        obj[0] |= 2;
        obj = *(u8 **)(seq + 0x30);
        obj[0] |= 2;
        obj = *(u8 **)(seq + 0x34);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x2C);
        obj[0] &= mask;
    }
    if (*(s32 *)(seq + 0x10) == 0x46) {
        obj = *(u8 **)(seq + 0x24);
        obj[9] = 6;
        obj[0xA] = 0;
        obj[0] |= 2;
    }
    if (*(s32 *)(seq + 0x10) == 0x73) {
        obj = *(u8 **)(seq + 0x24);
        obj[9] = 7;
        obj[0xA] = 0;
        obj[0] |= 2;
    }
    if (*(s32 *)(seq + 0x10) == 0xAA) {
        obj = *(u8 **)(seq + 0x24);
        obj[9] = 8;
        obj[0xA] = 0;
        obj[0] |= 2;
    }
}

/* Cutscene cue: starts an actor animation and clears its flag shortly after. */
void func_80100758(u8 *seq) {
    u8 *obj;

    if (*(s32 *)(seq + 0x10) == 0) {
        obj = *(u8 **)(seq + 0x28);
        obj[9] = 1;
        obj[0xA] = 0;
        obj[0xD] = 1;
        obj = *(u8 **)(seq + 0x30);
        obj[0] &= 0xFD;
    }
    if (*(s32 *)(seq + 0x10) == 0xA) {
        obj = *(u8 **)(seq + 0x28);
        obj[0xD] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801007B8(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

void Screen_fade_start(s32);

/* Cutscene cue: advances two actors and fires a late event. */
void func_801007E0(u8 *seq) {
    u8 *obj;
    s32 mask = ~2;

    if (*(s32 *)(seq + 0x10) == 0) {
        func_801002B8(1);
        obj = *(u8 **)(seq + 0x24);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x28);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x30);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x34);
        obj[0] |= 2;
        obj[0xA]++;
        obj = *(u8 **)(seq + 0x2C);
        obj[0] |= 2;
        obj[0xA]++;
    }
    if (*(s32 *)(seq + 0x10) == 0x352) {
        Screen_fade_start(0xB);
    }
}

/* Runs the timed scene script: swaps two objects' visibility between fades, waits, then ends the message task. */
void func_801008BC(u8 *work) {
    typedef struct { u8 bits; } ObjectFlags;
    s32 Obj_work_flag_change();
    s32 func_80067B7C();
    s32 MojiTaskExec();
    s32 MojiTaskKill();
    extern s16 Screen_fade_state;
    extern s32 D_8008CE90;
    extern u8 Bg_layers;
    extern u8 D_800BBAC8;
    extern u8 D_800BBB00;
    extern u16 Pad_pressed;

    switch (work[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            ((ObjectFlags *)&Bg_layers)->bits &= 0xFC;
            D_800BBAC8 |= 3;
            Obj_work_flag_change(0x56, 0x80);
            Screen_fade_start(2);
            *(s32 *)(work + 0xC) = 0;
            work[5]++;
        }
        break;
    case 1:
        if (*(s32 *)(work + 0xC) == 0x12C) {
            Screen_fade_start(0xA);
            work[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            ((ObjectFlags *)&D_800BBAC8)->bits &= 0xFC;
            D_800BBB00 |= 3;
            Screen_fade_start(2);
            *(s32 *)(work + 0xC) = 0;
            work[5]++;
            func_80067B7C();
            MojiTaskExec(0, D_8008CE90, -1);
        }
        break;
    case 3:
        if (*(s32 *)(work + 0xC) == 0x12C) {
            work[5]++;
        }
        break;
    case 4:
        if (*(s32 *)(work + 0xC) == 0x5DC || (Pad_pressed & 8)) {
            Screen_fade_start(0xB);
            work[5]++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            work[4]++;
            MojiTaskKill();
        }
        break;
    }
    (*(s32 *)(work + 0xC))++;
}

extern u8 D_80102A78[];
extern u8 D_801027B8[];
extern u8 D_80102A00[];
void Sce_camera_start(s32, s32, s32);
void Sce_script_set(void *, void *);
void Sce_actor_spawn(u8 *);

/* Loads the stage's seven extra models. */
void func_80100A84(void) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(D_80102A78, D_801027B8);
    for (i = 0; i < 7; i++) {
        Sce_actor_spawn(&D_80102A00[i * 0x14]);
    }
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

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_80100AF4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad01[3];
    /* 0x04 */ u8 step;
    /* 0x05 */ u8 pad05[7];
    /* 0x0C */ s32 timer;
} Event_80100B34;

typedef struct {
    u8 bits;
} Flags_80100B34;

M2C_UNK Task_chain(void *);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Cd_xa_play(M2C_UNK);
s32 Cd_reading_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Camera_reset();
s32 func_80042238(void *);
M2C_UNK func_80042314(void *);
void func_80100AF4(ENTITY_WORK *work);
extern s32 Code800133D8_work;
extern u8 Title_task[];
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern u8 D_800C1B92;
extern u8 Player_work[];

/* Runs the stage's closing event: holds the player, fades, plays the scene, then starts the next task. */
void Scene4A_main(Event_80100B34 *event) {
    switch (event->step) {
    case 0:
        if (func_80042238(Player_work) != 0) {
            ((Flags_80100B34 *)Player_work)->bits &= 0xFC;
            Cd_xa_play(0x2001000A);
            event->step++;
        }
        break;
    case 1:
        if (Cd_reading_check() != 0) {
            event->timer = 1;
            event->step++;
        }
        break;
    case 2:
        if (--event->timer == 0) {
            Screen_fade_start(2);
            event->step++;
        }
        break;
    case 3:
        ((void (*)(void *))func_80100A84)(event);
        event->step++;
    case 4:
    case 5:
        func_80100AF4(event);
        Sce_camera_move();
        Sce_cue_update();
        if (event->step == 5 && Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            event->active = 0;
            ((Flags_80100B34 *)Player_work)->bits |= 1;
            func_80042314(Player_work);
            Camera_mode = 1;
            Camera_reset();
            Code800133D8_work = 0;
            ((Flags_80100B34 *)&D_800C1B92)->bits &= 0x7F;
            Task_chain(Title_task);
        }
        break;
    }
}

extern ScriptState D_801084F4;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80100CC8(u8 *actor) {
    s32 value;

    D_801084F4.frame = 0;
    value = Uv_cell_offset(*D_801084F4.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F, value);
}

extern ScriptState D_801084FC;

/* Restarts the current animation script and applies its first entry. */
void func_80100D24(u8 *actor) {
    s32 value;

    D_801084FC.frame = 0;
    value = Uv_cell_offset(*D_801084FC.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011, value);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_80100D80(void *actor) {
    if (FRAMES_801031F0(D_801084F4) != 0) {
        if (FRAMES_801031F0(D_801084F4) < 0) {
            D_801084F4.entry += FRAMES_801031F0(D_801084F4) * 4;
            ((void (*)(void *))func_80100CC8)(actor);
        } else if (++D_801084F4.frame == FRAMES_801031F0(D_801084F4)) {
            D_801084F4.entry += 4;
            ((void (*)(void *))func_80100CC8)(actor);
        }
    }
    if (FRAMES_801031F0(D_801084FC) != 0) {
        if (FRAMES_801031F0(D_801084FC) < 0) {
            D_801084FC.entry += FRAMES_801031F0(D_801084FC) * 4;
            ((void (*)(void *))func_80100D24)(actor);
        } else if (++D_801084FC.frame == FRAMES_801031F0(D_801084FC)) {
            D_801084FC.entry += 4;
            ((void (*)(void *))func_80100D24)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108504, *D_80108508;
extern u8 *D_80102BFC[], *D_80102C20[];
extern ScriptState D_801084F4, D_801084FC;
void func_80100D80(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80100EA8(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108504->scene != 0xFF && D_80108504->scene == scene->scene &&
        D_80108504->time == scene->time) {
        D_801084F4.entry = D_80102BFC[D_80108504->frames];
        func_80100CC8(actor);
        D_80108504++;
    }
    if (*(u8 *)&D_80108508->scene != 0xFF && D_80108508->scene == scene->scene &&
        D_80108508->time == scene->time) {
        D_801084FC.entry = D_80102C20[D_80108508->frames];
        func_80100D24(actor);
        D_80108508++;
    }
    func_80100D80(actor);
}

void Obj_model_set(s32, s32);
extern FaceCue D_80102C54;
extern FaceCue D_80102C8C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100FF0(u8 *work) {
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_80108504 = &D_80102C54;
    D_80108508 = &D_80102C8C;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 1; after that does nothing. */
void func_80101064(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_801010B0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_801010FC(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_80102CE8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101148(u8 *work) {
    D_80102CE8[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
    func_80100EA8(work);
}

void func_80100FF0(u8 *work);
void func_80101148(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Big_actor09_main(u8 *work) {
    if (work[0x8] == 0) {
        func_80100FF0(work);
    }
    func_80101148(work);
}

extern ScriptState D_8010850C;

/* Restarts the current animation script and applies its first entry. */
void func_801011FC(u8 *actor) {
    s32 value;

    D_8010850C.frame = 0;
    value = Uv_cell_offset(*D_8010850C.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80108514;

/* Restarts the current animation script and applies its first entry. */
void func_80101258(u8 *actor) {
    s32 value;

    D_80108514.frame = 0;
    value = Uv_cell_offset(*D_80108514.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_801012B4(void *actor) {
    if (FRAMES_80103C6C(D_8010850C) != 0) {
        if (FRAMES_80103C6C(D_8010850C) < 0) {
            D_8010850C.entry += FRAMES_80103C6C(D_8010850C) * 4;
            ((void (*)(void *))func_801011FC)(actor);
        } else if (++D_8010850C.frame == FRAMES_80103C6C(D_8010850C)) {
            D_8010850C.entry += 4;
            ((void (*)(void *))func_801011FC)(actor);
        }
    }
    if (FRAMES_80103C6C(D_80108514) != 0) {
        if (FRAMES_80103C6C(D_80108514) < 0) {
            D_80108514.entry += FRAMES_80103C6C(D_80108514) * 4;
            ((void (*)(void *))func_80101258)(actor);
        } else if (++D_80108514.frame == FRAMES_80103C6C(D_80108514)) {
            D_80108514.entry += 4;
            ((void (*)(void *))func_80101258)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_8010851C, *D_80108520;
extern u8 *D_80102DD0[], *D_80102DD0[];
extern ScriptState D_8010850C, D_80108514;
void func_801012B4(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_801013DC(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_8010851C->scene != 0xFF && D_8010851C->scene == scene->scene &&
        D_8010851C->time == scene->time) {
        D_8010850C.entry = D_80102DD0[D_8010851C->frames];
        func_801011FC(actor);
        D_8010851C++;
    }
    if (*(u8 *)&D_80108520->scene != 0xFF && D_80108520->scene == scene->scene &&
        D_80108520->time == scene->time) {
        D_80108514.entry = D_80102DD0[D_80108520->frames];
        func_80101258(actor);
        D_80108520++;
    }
    func_801012B4(actor);
}

extern FaceCue D_80102E04;

/* Sets up the speaking face: scale, colour and both cue pointers. */
void func_80101524(u8 *work) {
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    D_8010851C = &D_80102E04;
    D_80108520 = &D_80102E04;
    Obj_anim_set(work, 0, 0);
    work[8]++;
}

/* On the first step starts animation 1; after that does nothing. */
void func_801015A0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_801015EC(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101638(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        Obj_anim_set(arg0, 3, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    case 1:
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
        M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
        if ((s8) temp_v0 == 0x18) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        Obj_move_by_heading(arg0, 0x1A, 0, 0);
        return;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801016E4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void func_80101730(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void func_8010177C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void func_801017C8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

// Plays animation 8, then animation 9 once the linked object reaches state 4.
void func_80101814(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 8, 0);
        actor[0xA]++;
        break;
    case 1:
        if (**(u8 **)(actor + 0x98) == 4) {
            Obj_anim_set(actor, 9, 0);
            actor[0xA]++;
        }
        break;
    }
}

// Plays animation 10, then animation 11 once the linked object reaches state 4.
void func_80101898(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 10, 0);
        actor[0xA]++;
        break;
    case 1:
        if (**(u8 **)(actor + 0x98) == 31) {
            Obj_anim_set(actor, 11, 0);
            actor[0xA]++;
        }
        break;
    }
}

extern s32 (*D_80102E88[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010191C(u8 *work) {
    D_80102E88[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
    func_801013DC(work);
}

void func_80101524(u8 *work);
void func_8010191C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Big_actor0B_main(u8 *work) {
    if (work[0x8] == 0) {
        func_80101524(work);
    }
    func_8010191C(work);
}

/* Sets up the face's scale and colour. */
void func_801019D0(u8 *work) {
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
}

/* On the first step, starts animation 16 and advances. */
void func_80101A20(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 16, 0);
        actor[0xA]++;
    }
}

/* Starts animation 0 once and lets it run. */
void func_80101A6C(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
extern s32 (*D_80102EAC[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void func_80101AB8(u8 *actor) {
    D_80102EAC[M2C_FIELD(actor, u8 *, 9)]();
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
}

void func_801019D0(u8 *work);
void func_80101AB8(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Actor00_main(u8 *work) {
    if (work[0x8] == 0) {
        func_801019D0(work);
    }
    func_80101AB8(work);
}

/* Move the actor forward at a fixed speed. */
void func_80101B64(void *work) {
    Obj_move_by_heading(work, 0x100, 0, 0);
}

/* Does nothing. */
void func_80101B8C(EVE_WORK *work) {
}

extern s32 (*D_80102EB4[])(u8 *);

/* Updates the small speaking face: one-time setup, then its state handler and drawing. */
void Actor0A_main(u8 *work) {
    if (work[8] == 0) {
        Obj_model_set((s32)work, 0);
        *(s32 *)(work + 0x158) = 0xC800C8;
        *(s32 *)(work + 0x15C) = 0x421000C8;
        Obj_anim_set(work, 0, 0);
        work[8]++;
    }
    D_80102EB4[work[9]](work);
    Vec_fixed_to_short(work + 0x1C, work + 0x14);
    Obj_anim_step(work);
}

/* Sets up the face's scale and colour. */
void func_80101C40(u8 *work) {
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
}

s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C90(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 1:
        break;
    case 0:
        Obj_anim_set(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFF0000);
        break;
    }
    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (rsin((s32) (temp_v0 << 0x18) >> 0x13) * 0xA0);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
extern s32 (*D_80102EBC[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void func_80101D4C(u8 *actor) {
    D_80102EBC[M2C_FIELD(actor, u8 *, 9)]();
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
}

void func_80101C40(u8 *work);
void func_80101D4C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Actor5F_main(u8 *work) {
    if (work[0x8] == 0) {
        func_80101C40(work);
    }
    func_80101D4C(work);
}

/* Sets up the spinning prop and gives all six of its parts the neutral colour. */
void func_80101DF8(u8 *work) {
    s32 i;
    u16 color;

    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    Obj_anim_set(work, 0, 0);
    color = 0x4210;
    for (i = 5; i >= 0; i--) {
        *(u16 *)(work + i * 8 + 0x186) = color;
    }
    *(u16 *)(work + 0xE) = 0;
    *(u16 *)(work + 0x19E) |= 0x8000;
    work[8]++;
}

s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E80(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 1:
        break;
    case 0:
        Obj_anim_set(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFF0000);
        break;
    }
    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (rsin((s32) (temp_v0 << 0x18) >> 0x13) * 0xA0);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
extern s32 (*D_80102EC0[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void func_80101F3C(u8 *actor) {
    D_80102EC0[M2C_FIELD(actor, u8 *, 9)]();
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
}

typedef struct { s32 m[8]; } PropMatrix;
void MulMatrix(void *, void *);
void RotMatrixY(s32, void *);
void func_80101DF8(u8 *);

/* Turns the prop: builds a yaw matrix and applies it to two of its part matrices. */
void Actor60_main(u8 *work) {
    PropMatrix yaw;
    PropMatrix copy;

    if (work[8] == 0) {
        func_80101DF8(work);
    }
    func_80101F3C(work);
    *(u16 *)(work + 0xE) += 4;
    yaw.m[0] = 0x1000;
    yaw.m[1] = 0;
    yaw.m[2] = 0x1000;
    yaw.m[3] = 0;
    yaw.m[4] = 0x1000;
    yaw.m[5] = 0;
    yaw.m[6] = 0;
    yaw.m[7] = 0;
    RotMatrixY(*(s16 *)(work + 0xE), &yaw);
    copy = yaw;
    MulMatrix(work + 0x248, &copy);
    MulMatrix(work + 0x288, &yaw);
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_8010307C[];

/* Starts the palette animation for this variant and goes to mode 1. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8010307C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801023B4(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801023B4(PaletteAnim *anim);
void func_801021C0(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801023B4(work)) {
        Close_EVE_WORK(work);
    }
    func_801021C0((PaletteAnim *)work);
}

extern PaletteTarget D_801030E8[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_801021C0(PaletteAnim *anim) {
    s32 first = D_801030E8[anim->kind].first;
    u16 blend = D_801030E8[anim->kind].blend;
    s32 count = D_801030E8[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 func_801023B4(PaletteAnim *anim) {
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

