#include "common.h"
#include "stage_script_state.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801076FC[])(u8 *);
extern void (*D_80107710[])(u8 *);
extern void (*D_80107994[])(u8 *);
extern void (*D_801079A0[])(u8 *);
extern void (*D_801079AC[])(u8 *);
extern void (*D_801079BC[])(u8 *);
extern void (*D_80107AAC[])(u8 *);
extern void (*D_80107AB8[])(u8 *);
extern void (*D_80107B44[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];

/* Points the scene system's scratchpad slots at this stage's tables. */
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
extern s32 D_801068E0[];
extern void *D_80106940[];
extern void *D_80106968[];
extern StageScreenEntry D_80106978[];
extern StageScreenPart D_80106A18[];
extern s32 D_80106C18[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);

void Stage_area_enter(void) {
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;

    Bg_init(D_801068E0[*room]);
    i = *room;
    tex = D_80106940[i];
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[i].data;
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->table = D_80106968[i];
    Obj_list_create(tex, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_80106A18[D_80106C18[*room]], &D_80106978[*room]);
    func_8005DC10(0);
}

void Sce_flag_on(s32);
extern u8 Sce_area_step;
/* Sets event flag 0x600 and counts it. */
void func_80100204(void) {
    u8 *count;

    Sce_flag_on(0x600);
    count = &Sce_area_step;
    (*count)++;
}

typedef struct { u16 flag; u8 id, pad; } Event100238;
extern Event100238 D_80106C28[];
extern s32 Sce_flag_test(s32);
extern void Sce_event_start(s32);
extern void func_80100204(void);

/* Runs the handler of the first listed event whose flag is set. */
void Stage_event_check(void) {
    Event100238 *entry;

    if (Sce_area_step == 0) {
        func_80100204();
    }
    for (entry = D_80106C28; entry->flag != 0xFFFF; entry++) {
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

/* Requests sound sequence `index` of bank 2 and resets the playback state. */
void func_801002C8(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 2;
    Area_change_area_no = index;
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

/* Draws a half-transparent tile over the whole screen. */
void func_8010032C(u8 r, u8 g, u8 b, u16 abr) {
    u8 *tile = *(u8 **)0x1F800070;
    u8 *mode;
    u8 *context;

    tile[3] = 3;
    tile[7] = 0x60;
    *(s16 *)(tile + 0xC) = 0x140;
    tile[5] = g;
    *(s16 *)(tile + 0xA) = 0;
    *(s16 *)(tile + 8) = 0;
    *(s16 *)(tile + 0xE) = 0xF0;
    tile[4] = r;
    tile[6] = b;
    tile[7] |= 2;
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
extern s8 D_800BBAC8;
extern s8 D_800BBB00;
extern u8 *D_8010A5D4;
extern s8 D_8010A5E4;
extern s8 D_8010A5E8;
extern s8 D_8010A5EC;
extern s8 D_8010A5F0;
extern s8 D_8010A5F4;

/* Sets the screen colours and fires the cues of the scene. */
void func_80100450(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        D_800BBB00 = 3;
        D_8010A5F0 = 0x60;
        D_8010A5EC = 0x60;
        D_8010A5E8 = 0x60;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_8010A5E4 = 1;
        D_8010A5F4 = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0xBF) {
        part = *(u8 **)(scene + 0x30);
        *(s32 *)(part + 0x24) = 0x6500000;
        *(s32 *)(part + 0x1C) = 0;
        *(s32 *)(part + 0x20) = 0;
        part[9] = 2;
        part[0xA] = 0;
        part[0] |= 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x15D) {
        D_8010A5D4[0xD] = 0;
        part = *(u8 **)(scene + 0x30);
        D_8010A5E4 = 0;
        *(s16 *)(part + 0x15E) = 0x1884;
    }
}

extern s32 D_800BBA98;
extern s32 D_800BBAD0;
extern s32 D_8010A5D8;
extern u32 D_8010A5DC;

typedef struct { s32 y; } LayerPos80100524;

/* Run the lift-off: set up on the first frame, then scroll and fade in. */
void func_80100524(u8 *actor) {
    u8 *other;
    LayerPos80100524 *layer;
    u32 height;

    if (*(s32 *) (actor + 0x10) == 0) {
        Bg_layers = 3;
        D_800BBAC8 = 3;
        D_800BBB00 = 0;
        D_800BBA98 = 0xF00000;
        D_800BBAD0 = 0xF00000;
        other = *(u8 **) (actor + 0x30);
        D_8010A5D8 = 0x500000;
        D_8010A5DC = 0xFF060000;
        other[9] = 6;
        *(s32 *) (other + 0x1C) = 0;
        *(s32 *) (other + 0x20) = 0;
        *(s32 *) (other + 0x24) = 0;
        other[0xA] = 0;
        *(s16 *) (other + 0x15E) = 0x4210;
        D_8010A5D4[0xD] = 1;
        D_8010A5E4 = 1;
    }
    if (*(s32 *) (actor + 0x10) < 0xB4) {
        layer = (LayerPos80100524 *) &D_800BBA98;
        layer->y -= 0x15555;
        D_800BBAD0 -= 0x15555;
        height = D_8010A5DC + 0x15555;
        *(s16 *) (D_8010A5D4 + 0x1E) = height >> 16;
        D_8010A5DC = height;
        D_8010A5E4 = 1;
        D_8010A5F4 = 1;
        D_8010A5E8 = D_8010A5EC = D_8010A5F0 = ((s32 *) actor)[4] * 0x60 / 180;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010068C(void) {
}

/* Resets the screen setup and sends the linked actor walking. */
void func_80100694(u8 *script) {
    extern s8 Bg_layers;
    extern s8 D_800BBAC8;
    extern s8 D_800BBC18;
    extern s8 D_800BBCC0;
    extern s16 D_800BBCE2;
    extern u8 *D_8010A5D4;
    extern s8 D_8010A5E4;
    extern s16 D_800BBC3A;
    extern s8 D_800BBCF0;
    M2C_UNK func_80105884(u8 *, M2C_UNK, M2C_UNK, M2C_UNK);

    s32 kind = 3; /* both parts start in the same state */

    if (*(s32 *)(script + 0x10) == 0) {
        D_8010A5E4 = 0;
        D_8010A5D4[0xD] = 0;
        D_800BBC3A = 0x80;
        D_800BBCE2 = 0x100;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBC18 = kind;
        D_800BBCC0 = kind;
        D_800BBCF0 = 1;
        func_80105884(*(u8 **)(script + 0x30), 0x3E8, 0, -0x1F4);
    }
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern s8 Bg_layers;
extern s32 D_800BBA98;
extern s16 D_800BBAB0;
extern s8 D_800BBAC8;
extern s32 D_800BBAD0;
extern s8 D_800BBC18;
extern s8 D_800BBCC0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100728(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002C8(1U);
        Obj_work_flag_change(0x40, 0x80);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1_2 |= 2;
        temp_v1_3 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_3 |= 2;
        temp_v1_4 = M2C_FIELD(arg0, u8 **, 0x30);
        *temp_v1_4 &= 0xFD;
        temp_v1_5 = M2C_FIELD(arg0, u8 **, 0x34);
        *temp_v1_5 |= 2;
        Bg_layers = 3;
        D_800BBAD0 = 0;
        D_800BBA98 = 0;
        D_800BBAB0 = -0x50;
        D_800BBAC8 = 3;
        D_800BBC18 = 0;
        D_800BBCC0 = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80100828(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100830(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xF7000000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFE8D0000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFFA80000;
        M2C_FIELD(temp_v1, s8 *, 9) = 0;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010086C(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100874(void *arg0) {
    void *var_a1;

    var_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(var_a1, s32 *, 0x1C) = 0xF6C10000;
        M2C_FIELD(var_a1, s32 *, 0x20) = 0xFF9F0000;
        M2C_FIELD(var_a1, s32 *, 0x24) = 0xFEA00000;
        M2C_FIELD(var_a1, s8 *, 9) = 1;
        M2C_FIELD(var_a1, s8 *, 0xA) = 0;
        M2C_FIELD(var_a1, s16 *, 0x56) = 0;
        var_a1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(var_a1, s8 *, 9) = 3;
        M2C_FIELD(var_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x6C) {
        M2C_FIELD(var_a1, s8 *, 9) = 2;
        M2C_FIELD(var_a1, s8 *, 0xA) = 0;
    }
}

/* Sends the linked actors to their next steps at the right times. */
void func_801008D8(u8 *work) {
    u8 *child = *(u8 **)(work + 0x24);

    if (*(s32 *)(work + 0x10) == 0x32) {
        child[9] = 3;
        child[0xA] = 0;
    }
    child = *(u8 **)(work + 0x28);
    if (*(s32 *)(work + 0x10) == 0) {
        child[9] = 0;
        child[0xA] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100914(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x28);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(temp_a1, s8 *, 9) = 3;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xB4) {
        M2C_FIELD(temp_a1, s8 *, 9) = 4;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100950(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Switches the two linked parts to their next step. */
void func_80100970(u8 *actor) {
    u8 *part;

    if (*(s32 *)(actor + 0x10) == 0) {
        part = *(u8 **)(actor + 0x24);
        part[9] = 5;
        part[0xA] = 0;
        part[0xD] = 1;
        part = *(u8 **)(actor + 0x28);
        part[9] = 3;
        part[0xA] = 0;
        D_800BBAB0 = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x4F) {
        part = *(u8 **)(actor + 0x24);
        part[0xD] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009D4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBAB0 = -0x50;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009F4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 5;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        D_800BBAB0 = 0x50;
    }
}

extern s32 D_800BBCC4;
extern s32 D_800BBCC8;
extern s16 D_800BBCE0;
extern s16 D_800BBCE2;
M2C_UNK func_80105724(u8 *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK func_80105884(u8 *, M2C_UNK, M2C_UNK, M2C_UNK);

#define W4PART(n) (*(u8 **)(work + (n)))
/* Sets up the shot's screen and parts, then sends a puff every eighth frame. */
void func_80100A28(u8 *work) {
    s32 hide;

    if (*(s32 *)(work + 0x10) == 0) {
        func_801002C8(0);
        D_800BBC18 = 3;
        D_800BBCC0 = 3;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBCC4 = 0;
        D_800BBCC8 = 0;
        D_800BBCE0 = 0;
        D_800BBCE2 = 0x100;
        hide = ~2;
        W4PART(0x24)[0] &= hide;
        W4PART(0x28)[0] &= hide;
        W4PART(0x2C)[0] &= hide;
        W4PART(0x30)[0] |= 2;
        W4PART(0x34)[0] &= hide;
        Obj_work_flag_change(0x40, 0x80);
        func_80105884(W4PART(0x30), 0x3E8, 0, -0x1F4);
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(W4PART(0x30), 0x190, -0x64, 0x12C, 1);
    }
}

u8 *func_80104448(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);

/* Sets up the scene's colours and spawns two effects when it starts. */
void func_80100B6C(u8 *work) {
    s16 pos[4];

    if (*(s32 *)(work + 0x10) == 0) {
        func_801002C8(1);
        D_800BBCC0 = 0;
        (*(u8 **)(work + 0x2C))[0] |= 2;
        (*(s8 **)(work + 0x30))[0] &= ~2;
        D_8010A5E4 = 1;
        D_8010A5F0 = 0x20;
        D_8010A5EC = 0x20;
        D_8010A5E8 = 0x20;
        D_8010A5F4 = 2;
        Obj_work_flag_change(0x40, 0x80);
        pos[0] = -0x7DA;
        pos[1] = -0x17;
        pos[2] = 0x82A;
        func_80104448((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
        pos[0] = -0x7BC;
        pos[1] = -0x64;
        pos[2] = 0x88E;
        func_80104448((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
    }
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK func_80105724(u8 *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK func_80105884(u8 *, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 D_800BBCC4;
extern s32 D_800BBCC8;
extern s16 D_800BBCE0;
extern s16 D_800BBCE2;
extern s8 D_8010A5E4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C90(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002C8(0U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
        D_8010A5E4 = 0;
        *temp_v1 &= 0xFD;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x30);
        *temp_v1_2 |= 2;
        Obj_work_flag_change(0x40, 0x80);
        D_800BBCC0 = 3;
        D_800BBCC4 = 0;
        D_800BBCC8 = 0;
        D_800BBCE0 = 0;
        D_800BBCE2 = 0x100;
        func_80105884(M2C_FIELD(arg0, u8 **, 0x30), 0x3E8, 0, -0x1F4);
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Sets the stage pieces at the start of the event. */
void func_80100D78(u8 *seq) {
    u8 *obj;
    u8 *lead;

    if (*(s32 *)(seq + 0x10) == 0) {
        func_801002C8(1);
        D_800BBAC8 = 3;
        Bg_layers = 3;
        D_800BBCC0 = 0;
        D_800BBC18 = 0;
        lead = *(u8 **)(seq + 0x24);
        *(s32 *)(lead + 0x1C) = 0xF6500000;
        *(s32 *)(lead + 0x20) = 0xFF9F0000;
        *(s32 *)(lead + 0x24) = 0xFF700000;
        lead[0] |= 2;
        lead = *(u8 **)(seq + 0x28);
        lead[9] = 6;
        lead[0xA] = 0;
        lead[0xC] = 1;
        lead[0] |= 2;
        obj = *(u8 **)(seq + 0x30);
        obj[0] &= 0xFD;
        obj = *(u8 **)(seq + 0x34);
        obj[0] |= 2;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (*(s32 *)(seq + 0x10) == 0xC8) {
        lead = *(u8 **)(seq + 0x28);
        lead[0xC] = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E74(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0x400;
        M2C_FIELD(temp_v0, s8 *, 9) = 6;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
    }
}

extern s8 D_800BBB00;
extern s8 D_800BBB38;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100EA4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBC18 = 0;
        D_800BBB00 = 0;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBB38 = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100EE4(void *arg0) {
    u8 *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 &= 0xFD;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
        D_800BBB38 = 0;
        D_800BBAC8 = 3;
        Bg_layers = 3;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80100F80(void) {
}

extern s8 D_800BBBE0;
extern s16 D_800BBC02;
extern s32 D_800BBBE4;
extern s32 D_800BBBE8;

/* Clears the scene for the event, then scrolls and throws debris. */
void func_80100F88(u8 *seq) {
    u8 *obj;
    s16 *scroll;

    if (*(s32 *)(seq + 0x10) == 0) {
        s32 mask = ~2;

        func_801002C8(0);
        obj = *(u8 **)(seq + 0x30);
        obj[9] = 1;
        *(s32 *)(obj + 0x1C) = 0;
        *(s32 *)(obj + 0x20) = 0;
        *(s32 *)(obj + 0x24) = 0;
        obj[0xA] = 0;
        D_800BBBE0 = 3;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBBE8 = 0;
        D_800BBBE4 = 0;
        D_800BBC02 = -0x200;
        obj = *(u8 **)(seq + 0x24);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x28);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x2C);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x34);
        obj[0] &= mask;
        obj = *(u8 **)(seq + 0x30);
        obj[0] |= 2;
    }
    scroll = &D_800BBC02;
    *(u16 *)scroll -= 6;
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(*(u8 **)(seq + 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

extern s16 D_800BBC02;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801010D4(void *arg0) {
    u8 *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, u8 **, 0x30);
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
        M2C_FIELD(temp_v0, s8 *, 9) = 3;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        D_800BBC02 = -0x80;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

extern u16 D_800BBC00;
/* Sets the view up on the first tick, scrolls it later and spawns effects. */
void func_80101154(u8 *work) {
    u8 *view;

    if (*(s32 *)(work + 0x10) == 0) {
        D_800BBBE8 = 0;
        D_800BBBE4 = 0;
        D_800BBC02 = 0;
        *(s16 *)&D_800BBC00 = -0x400;
        view = *(u8 **)(work + 0x30);
        *(s32 *)(view + 0x1C) = 0;
        *(s32 *)(view + 0x20) = 0;
        *(s32 *)(view + 0x24) = 0;
        view[9] = 0;
        view[0xA] = 0;
        *(s16 *)(view + 0x56) = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (*(s32 *)(work + 0x10) >= 0x73) {
        u16 *x = &D_800BBC00;
        *x += 0xB;
        D_800BBC02 += 0x21;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(*(u8 **)(work + 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Turns the sky and now and then launches a spark. */
void func_80101240(u8 *actor) {
    u16 *angle = &D_800BBC00;

    *angle += 0x16;
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(*(u8 **)(actor + 0x30), (M2C_UNK)0x190, (M2C_UNK)-0x64, (M2C_UNK)0x12C, 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801012A0(void *arg0) {
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Starts the scene's effects once, then sets its screen values. */
void func_801012E8(u8 *actor) {
    s16 pos[4];

    if (*(s32 *)(actor + 0x10) == 0) {
        func_801002C8(1);
        **(u8 **)(actor + 0x2C) |= 2;
        Obj_work_flag_change(0x40, 0x80);
        pos[0] = -0x7DA;
        pos[1] = -0x17;
        pos[2] = 0x82A;
        func_80104448((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
        pos[0] = -0x7BC;
        pos[1] = -0x64;
        pos[2] = 0x88E;
        func_80104448((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
        pos[0] = -0x794;
        pos[1] = -0x14;
        pos[2] = 0x834;
        func_80104448((u16 *)pos, 0x18, 0, 0x1E, -3, 1);
    }
    D_8010A5E4 = 1;
    D_8010A5F0 = 0x20;
    D_8010A5EC = 0x20;
    D_8010A5E8 = 0x20;
    D_8010A5F4 = 2;
}

/* Shows the parts at the start of the scene. */
void func_80101420(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        part = *(u8 **)(scene + 0x24);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x28);
        part[0] |= 2;
        **(u8 **)(scene + 0x34) |= 2;
        part[9] = 0;
        part[0xA] = 0;
        *(s16 *)&D_800BBC00 = -0x50;
        D_800BBC02 = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    D_8010A5E4 = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014BC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 7;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xF6C00000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFF9F0000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFE620000;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0;
    }
}

extern s8 D_800BBC50;
extern s8 D_800BBC88;
extern u8 D_8010A5E0;
extern s32 D_800BBC54, D_800BBC58, D_800BBC8C, D_800BBC90;
extern s16 D_800BBC72, D_800BBCAA;

/* Set up the two layers on the first frame and change mode later. */
void func_80101500(u8 *actor) {
s8 m; s32 y;
    if (*(s32 *)(actor + 0x10) == 0) {
        m = 3; do { y = 0xAE0000; } while (0);
        D_800BBC72 = 0x18; D_800BBBE0 = 0;D_800BBC50 = m; D_800BBC54 = 0; D_800BBC58 = y;D_800BBC88 = m; D_800BBC8C = 0; D_800BBC90 = y;D_800BBCAA = 0x10;
    }
    if (*(s32 *)(actor + 0x10) == 0x28) {
        D_8010A5E0 = 2;
    }
}

extern s8 D_800BBC50;
extern s8 D_800BBC88;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101588(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {
        D_800BBC88 = 0;
        D_800BBC50 = 0;
    }
}

/* Sets up the close-up and pans it until the cue ends. */
void func_801015B0(u8 *script) {
    extern s8 D_800BBB70;
    extern s8 D_800BBBA8;
    extern u8 D_8010A5E0;
    extern s32 D_800BBB74, D_800BBB78, D_800BBBAC, D_800BBBB0;
    extern s16 D_800BBB90, D_800BBBC8, D_800BBBCA;
    extern s16 D_800BBB92[];
    u8 *actor;
    s8 mode; /* 3 first, then the mask that clears bit 1 */

    if (*(s32 *)(script + 0x10) == 0) {
        func_801002C8(0);
        mode = 3;
D_800BBB74 = 0x1400000;
D_800BBBAC = 0x1400000;
D_800BBB70 = mode;
D_800BBB78 = 0;
D_800BBBA8 = mode;
D_800BBBB0 = 0;
D_800BBBC8 = -0xE8B;
D_800BBB90 = -0xE8B;
D_800BBBCA = 0;
D_800BBB92[0] = 0;
        actor = *(u8 **)(script + 0x30);
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x20) = 0;
        *(s32 *)(actor + 0x24) = 0;
        actor[9] = 4;
        actor[0xA] = 0;
        actor[0] |= 2;
        mode = -3;
        actor = *(u8 **)(script + 0x24);
        actor[0] &= mode;
        actor = *(u8 **)(script + 0x28);
        actor[0] &= mode;
        actor = *(u8 **)(script + 0x2C);
        actor[0] &= mode;
        actor = *(u8 **)(script + 0x34);
        actor[0] &= mode;
        D_8010A5E0 = 0;
    }
    if (*(s32 *)(script + 0x10) < 0x16) {
        D_800BBB92[0] += 0xFE;
        D_800BBBCA += 0xFE;
    }
    if (*(s32 *)(script + 0x10) == 0x16) {
        D_800BBBC8 = 0xE8B;
        D_800BBB90 = 0xE8B;
    }
    if (*(s32 *)(script + 0x10) == 0x2C) {
        D_800BBBC8 = 0;
        D_800BBB90 = 0;
        D_800BBBCA = 0;
        D_800BBB92[0] = 0;
    }
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern s8 D_800BBB70;
extern s8 D_800BBBA8;
extern s8 D_800BBBE0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010176C(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002C8(2U);
        D_800BBBE0 = 3;
        D_800BBB70 = 0;
        D_800BBBA8 = 0;
        D_800BBC02 = 0;
        temp_v1 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0x07D00000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFA880000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xE8900000;
        M2C_FIELD(temp_v1, s8 *, 9) = 5;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
}

extern u8 D_8010A5E0;

/* Once idle, shows the linked actors and raises the scene flag. */
void func_80101800(u8 *work) {
    u8 *child;

    if (*(s32 *)(work + 0x10) == 0) {
        func_801002C8(1);
        child = *(u8 **)(work + 0x24);
        child[9] = 8;
        child[0xA] = 0;
        child[0] |= 2;
        child = *(u8 **)(work + 0x28);
        child[9] = 8;
        child[0xA] = 0;
        child[0] |= 2;
        **(u8 **)(work + 0x34) |= 2;
        D_8010A5E0 = 1;
    }
}

/* Switches the two linked parts to their next step. */
void func_8010189C(u8 *actor) {
    u8 *part;

    if (*(s32 *)(actor + 0x10) == 0) {
        part = *(u8 **)(actor + 0x24);
        part[9] = 9;
        part[0xA] = 0;
        part = *(u8 **)(actor + 0x28);
        part[9] = 9;
        part[0xA] = 0;
        D_8010A5E0 = 0;
    }
}

/* Hides the model, throws two bursts and later clears a work flag. */
void func_801018DC(u8 *work) {
    s16 position[4];

    if (*(s32 *)(work + 0x10) == 0) {
        **(s8 **)(work + 0x28) &= ~2;
        **(s8 **)(work + 0x28) &= ~2;
        **(s8 **)(work + 0x28) &= ~2;
        position[0] = 0x12C;
        position[1] = -0x1F4;
        position[2] = 0x1900;
        func_80104448((u16 *)position, 0x30, 1, 0x1E, -3, 1);
        position[0] = -0x12C;
        position[1] = -0x190;
        position[2] = 0x1900;
        func_80104448((u16 *)position, 0x30, 1, 0x1E, -2, 1);
        func_801002C8(3);
    }
    if (*(s32 *)(work + 0x10) == 0x3B) {
        Obj_work_flag_change(0x40, 0x80);
    }
}

/* Places the actor and its effects when the scene starts, and holds its colours. */
void func_801019DC(u8 *work) {
    s16 pos[4];

    if (*(s32 *)(work + 0x10) == 0) {
        u8 *target;

        func_801002C8(1);
        target = *(u8 **)(work + 0x2C);
        target[9] = 2;
        *(s32 *)(target + 0x1C) = 0xF8680000;
        *(s32 *)(target + 0x24) = 0x08000000;
        target[0xA] = 0;
        *(s32 *)(target + 0x20) = 0;
        *(s16 *)(target + 0x56) = 0x130;
        target[0] |= 2;
        pos[0] = -0x7EE;
        pos[1] = -0x17;
        pos[2] = 0x802;
        func_80104448((u16 *)pos, 0x10, 0, 0x1E, -2, 1);
        pos[0] = -0x76C;
        pos[1] = -0xA;
        pos[2] = 0x7EE;
        func_80104448((u16 *)pos, 0x10, 0, 0x1E, -2, 1);
        pos[0] = -0x7C6;
        pos[1] = 0;
        pos[2] = 0x866;
        func_80104448((u16 *)pos, 0x10, 0, 0x1E, -2, 1);
    }
    D_8010A5E4 = 1;
    D_8010A5F0 = 0x20;
    D_8010A5EC = 0x20;
    D_8010A5E8 = 0x20;
    D_8010A5F4 = 2;
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(u8 *);
void *Effect_alloc();
void *Eve_work_alloc(void);
extern u8 *Sce_camera_script;
extern u8 D_80106C30[];
extern u8 D_80107328[];
extern u8 D_8010738C[];

/* Loads the scene and spawns its effects. */
void func_80101B2C(u8 *actor) {
    u8 *effect;
    u8 *spark;
    s32 i;
    s32 unused[2];

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_80106C30;
    Sce_actor_spawn(D_80107328);
    Sce_actor_spawn(D_80107328 + 0x14);
    Sce_actor_spawn(D_80107328 + 0x28);
    Sce_actor_spawn(D_80107328 + 0x3C);
    Sce_actor_spawn(D_80107328 + 0x50);
    effect = Effect_alloc();
    if (effect != 0) {
        D_8010A5D4 = effect;
        effect[0] = 1;
        effect[2] = 1;
        effect[0xC] = 1;
        effect[0xD] = 1;
        *(s16 *)(effect + 0x1C) = 0x50;
        *(s16 *)(effect + 0x1E) = 0x40;
    }
    spark = Eve_work_alloc();
    if (spark != 0) {
        spark[0] = 1;
        spark[2] = 6;
        spark[0xF] = 0;
        spark[6] |= 0x20;
    }
    for (i = 0; i < 4; i++) {
        spark = Eve_work_alloc();
        if (spark != 0) {
            spark[0] = 1;
            spark[2] = 4;
            spark[3] = i + 0xA;
            spark[6] |= 0x20;
        }
    }
    D_8010A5E0 = 0;
    *(u8 **)(actor + 0xA4) = D_8010738C;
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

void func_80101C80(ENTITY_WORK *work) {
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

/* Runs a talk scene with a screen tint and a view shake, then sends the player to another area. */
void func_80101CC0(void *arg) {
    extern s16 Screen_fade_state;
    extern s32 D_800BC7D0;
    extern s32 D_800BC7D4;
    extern s16 D_801074B4[];
    extern s16 D_801074BC[];
    extern u8 Player_work[];
    void Sce_flag_off(s32);
    void Screen_fade_start();
    void Cd_xa_control();
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move();
    void Sce_cue_update();
    s32 func_80042238();
    void func_80042314();
    void func_80101C80();
    Scene_80101CC0 *scene = arg;

    switch (scene->step) {
    case 0:
        if (func_80042238(Player_work)) {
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
        func_80101B2C((u8 *)scene);
        scene->step++;
    case 5:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 6:
        func_80101C80(scene);
        Sce_camera_move();
        if (*(u8 *)&D_8010A5E4 != 0) {
            func_8010032C(*(u8 *)&D_8010A5E8, *(u8 *)&D_8010A5EC, *(u8 *)&D_8010A5F0, *(u8 *)&D_8010A5F4);
        }
        switch (D_8010A5E0) {
        case 0:
            D_800BC7D4 = 0;
            break;
        case 1:
            D_800BC7D4 = D_801074B4[*(u16 *)0x1F800002 & 3] << 16;
            break;
        case 2:
            D_800BC7D0 = D_801074BC[*(u16 *)0x1F800002 & 1] << 16;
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
            func_80042314(Player_work);
        }
        break;
    }
}

/* Sets up the model and colours, then advances the state. */
void func_80101FD8(u8 *work) {
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x21080200;
    *(s32 *)(work + 0x78) = 0;
    Obj_anim_set(work, 0, 0);
    work[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102040(void *arg0) {
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    Obj_anim_step_pose(arg0);
    Obj_model_build_rot(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102080(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0xFF9C0000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0xF4000000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x01000000;
    M2C_FIELD(arg0, s8 *, 0xC) = -0x4C;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Scales four 16.16 fixed-point fields by constants and counts down to the next step.
 * The original was probably plain double arithmetic (field += -233016.888918016), which calls
 * these three soft-float helpers. Our compiler writes double constants wrongly, so each
 * amount is given as the bits of the double. The tests of actor do nothing: left is set
 * again before it is read. They only split the block, so that the constant is loaded ahead of the other
 * argument as in the original. */
void func_801020B0(u8 *actor) {
    double func_80069630(s32);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    double value;
    long long amount;
    s8 left;

    value = func_80069630(*(s32 *)(actor + 0x1C));
    amount = 0xC10C71C71C810C7CLL; /* -233016.888918016 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)(actor + 0x1C) = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s32 *)(actor + 0x44));
    amount = 0x40E1C71C7429F36ELL; /* 36408.88918016 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)(actor + 0x44) = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s32 *)(actor + 0x48));
    amount = 0x41111111109E88C2LL; /* 279620.26622976 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)(actor + 0x48) = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s32 *)(actor + 0x4C));
    amount = 0xC0F6C16C16B226B7LL; /* -93206.755540992 */
    if (actor != NULL) {
        left = 0;
    }
    *(s32 *)(actor + 0x4C) = func_80069530(func_80069038(value, amount));
    left = *(s8 *)(actor + 0xC) - 1;
    *(s8 *)(actor + 0xC) = left;
    if (left == 0) {
        actor[0xA]++;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801021D0(void) {
}

extern void (*D_801074C0[])(u8 *);
/* Runs the current step and places the model. */
void func_801021D8(u8 *actor) {
    s32 x, y, z;

    D_801074C0[actor[0xA]](actor);
    x = *(s16 *)(actor + 0x46);
    y = *(s16 *)(actor + 0x4A);
    z = *(s16 *)(actor + 0x4E);
    *(s16 *)(actor + 0x54) = x;
    *(s16 *)(actor + 0x56) = y;
    *(s16 *)(actor + 0x58) = z;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102244(void *arg0) {
    M2C_FIELD(arg0, u8 *, 10) = (u8) (M2C_FIELD(arg0, u8 *, 10) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102258(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff36886);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102270(void) {
}

extern s32 (*D_801074CC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102278(void *arg0) {
    D_801074CC[M2C_FIELD(arg0, u8 *, 0xA)]();
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801022CC(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0x4B;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x56) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801022F0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) (M2C_FIELD(arg0, u16 *, 0x56) + 5);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102330(void) {
}

M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_801074D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102338(void *arg0) {
    D_801074D8[M2C_FIELD(arg0, u8 *, 0xA)]();
    Obj_move_by_heading(arg0, 0x100, 0, 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102394(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x48) = 0x04000000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0xFF000000;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801023C0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0x2DU;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801023F4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0x2DU;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) (M2C_FIELD(arg0, s32 *, 0x48) + 0xFFE82223);
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 0x111111);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102450(void) {
}

extern void (*D_801074E4[])(u8 *);

/* Runs the current step, then moves the actor and sometimes throws effects. */
void func_80102458(u8 *actor) {
    s32 x, y, z;

    D_801074E4[actor[0xA]](actor);
    x = *(s16 *)(actor + 0x46);
    y = *(s16 *)(actor + 0x4A);
    z = *(s16 *)(actor + 0x4E);
    *(s16 *)(actor + 0x54) = x;
    *(s16 *)(actor + 0x56) = y;
    *(s16 *)(actor + 0x58) = z;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    if ((*(u16 *)0x1F800002 & 3) == 3) {
        func_80105724(actor, 0x190, -0x64, 0, 1);
        func_80105724(actor, -0x190, -0x64, 0xC8, 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102514(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x08000000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

void func_80105C28(u8 *work, M2C_UNK x, M2C_UNK y, M2C_UNK z);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102538(u8 *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = (u8) temp_v1;
    if ((temp_v1 >= 0x46) && (temp_v1 & 1)) {
        func_80105724(arg0, 0, 0x1F4, 0x190, 0);
        func_80105724(arg0, -0x64, 0x1F4, 0x190, 0);
        func_80105724(arg0, 0x64, 0x1F4, 0x190, 0);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC) == 0x5A) {
        func_80105C28(arg0, 0, 0x1F4, 0x258);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC) == 0x64) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0x32U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xA00000);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xA0000);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010262C(u8 *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xA00000);
    if (M2C_FIELD(arg0, u8 *, 0xC) & 1) {
        func_80105724(arg0, 0, 0x1F4, 0x12C, 0);
        func_80105724(arg0, -0x64, 0x1F4, 0x12C, 0);
        func_80105724(arg0, 0x64, 0x1F4, 0x12C, 0);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801026E0(void) {
}

extern void (*D_801074F4[])(u8 *);
M2C_UNK Vec_fixed_to_short(u8 *, u8 *);

/* Runs the current step, spawns sparks now and then and builds the matrix. */
void func_801026E8(u8 *actor) {
    s32 x;
    s32 y;
    s32 z;

    D_801074F4[actor[0xA]](actor);
    if ((*(u16 *)0x1F800002 & 3) == 3) {
        func_80105724(actor, 0x190, -0x64, 0, 1);
        func_80105724(actor, -0x190, -0x64, 0xC8, 1);
    }
    x = *(s16 *)(actor + 0x46);
    y = *(s16 *)(actor + 0x4A);
    z = *(s16 *)(actor + 0x4E);
    *(s16 *)(actor + 0x54) = x;
    *(s16 *)(actor + 0x56) = y;
    *(s16 *)(actor + 0x58) = z;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801027A8(void *arg0) {
    u8 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    } else {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
        M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) (rsin((s32) (temp_v0 << 0x18) >> 0x12) * 0x320);
    }
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

extern s32 (*D_80107504[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102830(u8 *work) {
    D_80107504[M2C_FIELD(work, u8 *, 9)]();
    Obj_anim_step_pose(work);
    Obj_model_build_rot(work);
}

void func_80101FD8(u8 *work);
void func_80102830(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void Actor0A_r4_main(u8 *work) {
    if (work[0x8] == 0) {
        func_80101FD8(work);
    } else {
        func_80102830(work);
    }
}

extern void Actor27_r4_play(u8 *work);

// Reset the rotation and scale words and start the next step.
void Actor27_r4_init(u8 *work) {
    *(s16 *) (work + 0x58) = 0;
    *(s16 *) (work + 0x54) = 0;
    *(s16 *) (work + 0x56) = 0;
    *(s32 *) (work + 0x158) = 0x02000200;
    *(s32 *) (work + 0x15C) = 0x42100200;
    work[8]++;
    Actor27_r4_play(work);
}

/* Reloads the model when the wanted variant changes. */
void Actor27_r4_play(u8 *work) {
    void Obj_model_set(s32, s32);
    void Obj_anim_set(void *, s32, s32);

    if (*(s8 *)(work + 0xC) != *(s8 *)(work + 0xD)) {
        Obj_model_set((s32)work, (s32)(work + 0xC));
        Obj_anim_set(work, 0, 0);
    }
    work[0xD] = work[0xC];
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
    u8      xA;                  /* 0x00A routine/step byte */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E swing amplitude (units of 8) */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     x46;                 /* 0x046 */
    s16     x48;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x350 - 0xA8];
    s16     x350;                /* 0x350 countdown timer / turn rate */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     x35C;                /* 0x35C direction flag */
    s16     x35E;                /* 0x35E swing counter */
    s16     x360;                /* 0x360 */
    s16     x362;                /* 0x362 second direction flag */
    s16     x364;                /* 0x364 */
    s16     x366;                /* 0x366 swing limit / target step */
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

typedef struct OFS {
    s16 x0;
    s16 x2;                      /* X offset */
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;                      /* Z offset */
    s16 xC;
    s16 xE;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s32  func_80063BC8(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

void Actor27_r4_free(void) {
    Actor_free();
}

M2C_UNK Obj_anim_step_pose(void *);
M2C_UNK Obj_model_build_rot(void *);
extern s32 (*Actor27_r4_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor27_r4_main(void *arg0) {
    Actor27_r4_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    Obj_anim_step_pose(arg0);
    Obj_model_build_rot(arg0);
}

extern u8 *D_801075F0[];

extern ScriptState D_8010A5F8;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Selects an animation script by index and applies its first entry. */
void func_801029F4(u8 *actor, s32 index) {
    s32 value;

    D_8010A5F8.entry = D_801075F0[index];
    D_8010A5F8.frame = 0;
    value = Uv_cell_offset(*D_8010A5F8.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107614[];

extern ScriptState D_8010A600;

/* Selects an animation script by index and applies its first entry. */
void func_80102A68(u8 *actor, s32 index) {
    s32 value;

    D_8010A600.entry = D_80107614[index];
    D_8010A600.frame = 0;
    value = Uv_cell_offset(*D_8010A600.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

/* Steps the actor's two looping scripts. An entry is four bytes: a value and
 * the number of frames to hold it. A hold of zero or less means "go back that
 * many entries". When the hold runs out the script moves to the next entry
 * and sends its value to the actor's model (one target per script).
 * It is typed s32 without a return because the file's callers pass its
 * result on. */
s32 func_80102ADC(void *actor) {
    s16 *timer;
    u8 *entry;
    s16 frames;

    frames = *(s16 *)(D_8010A5F8.entry + 2);
    if (frames <= 0) {
        D_8010A5F8.entry += frames * 4;
        D_8010A5F8.frame = 0;
    }
    timer = &D_8010A5F8.frame;
    (*timer)++;
    entry = D_8010A5F8.entry;
    if (*timer == *(s16 *)(entry + 2)) {
        D_8010A5F8.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(*(void **)((u8 *)actor + 0x88), 0x110010, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
    frames = *(s16 *)(D_8010A600.entry + 2);
    if (frames <= 0) {
        D_8010A600.entry += frames * 4;
        D_8010A600.frame = 0;
    }
    timer = &D_8010A600.frame;
    (*timer)++;
    entry = D_8010A600.entry;
    if (*timer == *(s16 *)(entry + 2)) {
        D_8010A600.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(*(void **)((u8 *)actor + 0x88), 0x130012, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
}

#include "stage_cue_entry.h"
s32 func_80102ADC(void *);
extern u16 Scene_shot;
extern s32 D_800C4C64;
extern CueEntry *D_8010A608;
extern CueEntry *D_8010A60C;
extern u8 Scene_work[];
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_80102C44(u8 *actor) {
    u8 *scene = Scene_work;

    if (*(u8 *) &D_8010A608->scene != 0xFF && D_8010A608->scene == Scene_shot && D_8010A608->time == D_800C4C64) {
        func_801029F4(actor, D_8010A608->index);
        D_8010A608++;
    }
    if (*(u8 *) &D_8010A60C->scene != 0xFF && D_8010A60C->scene == *(u16 *) (scene + 8) &&
        D_8010A60C->time == *(s32 *) (scene + 0x1C)) {
        func_80102A68(actor, D_8010A60C->index);
        D_8010A60C++;
    }
    return func_80102ADC(actor);
}

void Obj_model_set(s32, s32);
extern CueEntry D_80107644;
extern CueEntry D_80107688;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D54(u8 *work) {
    Obj_model_set((s32)work, 0);
    Obj_anim_set(work, 0x10, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_8010A608 = &D_80107644;
    D_8010A60C = &D_80107688;
    M2C_FIELD(work, s16 *, 0x56) = 0x800;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102DDC(void *arg0) {
    Obj_anim_set(arg0, 0x10, 0);
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102E1C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x23333);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x1B) {
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
    }
    if (M2C_FIELD(arg0, u8 *, 0xB) == 4) {
        Obj_anim_set(arg0, 0x11, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102EA4(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x7) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102ED4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x30000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x11) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102F14(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80102F1C(u8 *work) {
    D_801076FC[work[0xa]](work);
}

void Obj_anim_set(void *, s32, s32);

/* On the first step, starts animation 18 and advances. */
void func_80102F58(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 18, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 19 and advances. */
void func_80102FA4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 19, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 20 and advances. */
void func_80102FF0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 20, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 21 and advances. */
void func_8010303C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_80103088(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_801030D4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 24 and advances. */
void func_80103120(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_8010316C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 25, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801031B8(void *arg0) {
    Obj_anim_set(arg0, 0x1a, 0);
    M2C_FIELD(arg0, s8 *, 0xc) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801031F8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) + 1);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x10) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103230(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x268000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x18) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103274(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010327C(u8 *work) {
    D_80107710[work[0xa]](work);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
extern s32 (*D_80107720[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801032B8(u8 *work) {
    D_80107720[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
}

void func_80102D54(u8 *work);
void func_801032B8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80103320(u8 *work) {
    if (work[0x8] == 0) {
        func_80102D54(work);
    } else {
        func_801032B8(work);
    }
}

M2C_UNK func_80102C44(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor05_r4_main(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        func_80103320(arg0);
        func_80102C44(arg0);
    }
}

extern u8 *D_8010781C[];

extern ScriptState D_8010A610;

/* Selects an animation script by index and applies its first entry. */
void func_801033A4(u8 *actor, s32 index) {
    s32 value;

    D_8010A610.entry = D_8010781C[index];
    D_8010A610.frame = 0;
    value = Uv_cell_offset(*D_8010A610.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107844[];

extern ScriptState D_8010A618;

/* Selects an animation script by index and applies its first entry. */
void func_80103418(u8 *actor, s32 index) {
    s32 value;

    D_8010A618.entry = D_80107844[index];
    D_8010A618.frame = 0;
    value = Uv_cell_offset(*D_8010A618.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

/* Steps the actor's two looping scripts. An entry is four bytes: a value and
 * the number of frames to hold it. A hold of zero or less means "go back that
 * many entries". When the hold runs out the script moves to the next entry
 * and sends its value to the actor's model (one target per script).
 * It is typed s32 without a return because the file's callers pass its
 * result on. */
s32 func_8010348C(void *actor) {
    s16 *timer;
    u8 *entry;
    s16 frames;

    frames = *(s16 *)(D_8010A610.entry + 2);
    if (frames <= 0) {
        D_8010A610.entry += frames * 4;
        D_8010A610.frame = 0;
    }
    timer = &D_8010A610.frame;
    (*timer)++;
    entry = D_8010A610.entry;
    if (*timer == *(s16 *)(entry + 2)) {
        D_8010A610.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(*(void **)((u8 *)actor + 0x88), 0x110010, Uv_cell_offset(entry[4], 0x33, 0x37, 5));
    }
    frames = *(s16 *)(D_8010A618.entry + 2);
    if (frames <= 0) {
        D_8010A618.entry += frames * 4;
        D_8010A618.frame = 0;
    }
    timer = &D_8010A618.frame;
    (*timer)++;
    entry = D_8010A618.entry;
    if (*timer == *(s16 *)(entry + 2)) {
        D_8010A618.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(*(void **)((u8 *)actor + 0x88), 0x130012, Uv_cell_offset(entry[4], 0x33, 0x37, 5));
    }
}

s32 func_8010348C(void *);
extern CueEntry *D_8010A620;
extern CueEntry *D_8010A624;
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_801035F4(u8 *actor) {
    u8 *scene = Scene_work;

    if (*(u8 *) &D_8010A620->scene != 0xFF && D_8010A620->scene == Scene_shot && D_8010A620->time == D_800C4C64) {
        func_801033A4(actor, D_8010A620->index);
        D_8010A620++;
    }
    if (*(u8 *) &D_8010A624->scene != 0xFF && D_8010A624->scene == *(u16 *) (scene + 8) &&
        D_8010A624->time == *(s32 *) (scene + 0x1C)) {
        func_80103418(actor, D_8010A624->index);
        D_8010A624++;
    }
    return func_8010348C(actor);
}

extern CueEntry D_80107868;
extern CueEntry D_801078D0;

/* Sets up the actor and its two cue tables. */
M2C_UNK func_80103704(work)
    u8 *work;
{
    ((void (*)(s32, s32, s32))Obj_model_set)((s32)work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    *(s8 *)(work + 0x143) = *(s8 *)(work + 0x147) = -1;
    D_8010A620 = &D_80107868;
    D_8010A624 = &D_801078D0;
    work[8]++;
}

/* On the first step, starts animation 1 and advances. */
void func_80103788(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801037D4(void *arg0) {
    Obj_anim_set(arg0, 7, 0);
    M2C_FIELD(arg0, s8 *, 0xC) = 0x5A;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103818(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) - 1);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x1C) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103850(void *arg0) {
    u8 temp_v0;
    void *temp_v1;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x44);
        M2C_FIELD(temp_v1, u8 *, 8) = (u8) (M2C_FIELD(temp_v1, u8 *, 8) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010388C(void) {
}

/* On the first step, starts animation 7 and advances. */
void func_80103894(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801038E0(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0) {
        Obj_anim_set(arg0, 2, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103934(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x22) {
        Obj_anim_set(arg0, 0x4, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103988(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80103990(u8 *work) {
    D_80107994[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801039CC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0) {
        Obj_anim_set(arg0, 3, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A20(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0) {
        Obj_anim_set(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103A74(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80103A7C(u8 *work) {
    D_801079A0[work[0xa]](work);
}

/* On the first step, starts animation 5 and advances. */
void func_80103AB8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80103B04(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_80103B50(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 8 and advances. */
void func_80103B9C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103BE8(void *arg0) {
    Obj_anim_set(arg0, 0x9, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103C28(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x12) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103C58(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x2c0000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x17) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103C98(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80103CA0(u8 *work) {
    D_801079AC[work[0xa]](work);
}

void func_80103CDC(u8 *work) {
    D_801079BC[work[0x9]](work);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
M2C_UNK func_801035F4(u8 *);
M2C_UNK func_80103704();
M2C_UNK func_80103D8C(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor06_r4_main(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        func_80103704();
    }
    func_80103CDC(arg0);
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
        Obj_anim_step(arg0);
    }
    func_801035F4(arg0);
    func_80103D8C(arg0);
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

extern Part_80103D8C *D_800C4C7C;
extern s16 D_801079E4[];
extern s16 D_80107A26[];
extern s16 D_80107A6C[];

/* Turns the part an actor carries to the angle for its animation frame, and hides it when the animation is over. */
M2C_UNK func_80103D8C(u8 *arg0) {
    Actor_80103D8C *actor = (Actor_80103D8C *)arg0;
    Part_80103D8C *part = D_800C4C7C;
    s16 *angles;
    s32 angle;
    u8 frame;

    part->shown = 1;
    switch (actor->anim) {
    case 0:
        break;
    case 1:
        angles = D_801079E4;
        angle = angles[*actor->animFrame];
        part->angle = -angle;
        break;
    case 2:
        angles = D_801079E4;
        angle = angles[*actor->animFrame];
        part->angle = -angle;
        break;
    case 3:
        angles = D_801079E4;
        angle = angles[*actor->animFrame];
        part->angle = -angle;
        break;
    case 4:
        angles = D_80107A26;
        angle = angles[*actor->animFrame];
        part->angle = -angle;
        break;
    case 5:
        part->angle = 0x13E;
        break;
    case 6:
        part->angle = -0x3F;
        break;
    case 7:
        frame = *actor->animFrame;
        angles = D_80107A6C;
        if (frame < 0x1F) {
            angle = angles[frame];
            part->angle = -angle;
        } else {
            part->angle -= 0x11C;
            part->shown = 0;
        }
        break;
    case 8:
        part->angle = -0x13E;
        break;
    case 9:
        part->angle = -0x13E;
        if (*actor->animFrame >= 0x12) {
            part->shown = 0;
        }
        break;
    }
}

/* Sets up the sprite colours and moves to the next routine. */
void func_80103F08(u8 *work) {
    ((void (*)(s32, s32, s32))Obj_model_set)((s32)work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F5C(u8 *arg0) {
    u8 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    } else {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
        M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
        if ((s8) temp_v0 == 0x1E) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
        Obj_anim_step(arg0);
    }
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FEC(u8 *arg0) {
    u8 *var_a0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 2, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        goto block_4;
    }
    Obj_anim_step(arg0);
    var_a0 = arg0 + 0x1C;
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x47) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = 0U;
block_4:
        var_a0 = arg0 + 0x1C;
    }
    Vec_fixed_to_short(var_a0, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104070(u8 *arg0) {
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 3, 0);
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step(arg0);
}

void func_801040D8(u8 *work) {
    D_80107AAC[work[0x9]](work);
}

void func_80103F08(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80104114(u8 *work) {
    if (work[0x8] == 0) {
        func_80103F08(work);
    } else {
        func_801040D8(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor07_r4_main(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        func_80104114(arg0);
    }
}

/* Fades the flash down and moves it. */
void func_80104184(u8 *actor) {
    u8 *parent = *(u8 **)(actor + 0x2C);
    s8 step;
    s32 level;

    if (--*(s8 *)(actor + 0xD) == 0 || parent[8] == 2) {
        actor[0xD] = 0;
        actor[8]++;
    }
    step = *(s8 *)(actor + 0xF);
    level = *(s8 *)(actor + 0xD);
    *(s32 *)(actor + 0x18) = level + (level << 8) + (level << 16) + 0x2E000000;
    *(u16 *)(actor + 0x24) += step;
    *(u16 *)(actor + 0x1E) += *(s32 *)(actor + 0x28);
}

/* Marks the actor as shown, advances to the next step and runs that step's first update. */
void func_80104210(void *arg) {
    u8 *actor = arg;

    actor[0] |= 2;
    actor[8]++;
    ((void (*)(void *))func_80104184)(actor);
}

void func_80104244(void) {
    Effect_free();
}

void func_80104264(u8 *work) {
    D_80107AB8[work[0x8]](work);
}

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_801042A0(u8 *work) {
    s32 unused[1];
    s32 i;
    u8 *part;

    if (++work[0xB] == 8) {
        part = Effect_alloc();
        if (part != NULL) {
            part[0] = 1;
            part[3] = 1;
            part[6] = work[6];
            part[0xC] = 0;
            part[0xD] = (rand() & 7) * 2 + 0x40;
            M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) + (rand() & 0xF);
            M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
            M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) + (rand() & 0xF);
            M2C_FIELD(part, s32 *, 0x14) = 0x3D48004E;
            part[0x22] = ((rand() & 3) << 5) + 0x20;
            part[0x23] = 0;
            M2C_FIELD(part, s16 *, 0x24) = (s8)work[0xE];
            part[0xF] = work[0xF];
            M2C_FIELD(part, s32 *, 0x28) = M2C_FIELD(work, s32 *, 0x28);
            M2C_FIELD(part, u8 **, 0x2C) = work;
            for (i = 0; i < M2C_FIELD(work, u16 *, 0x26); i++) {
                func_80104264(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void func_801042A0(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void Effect00_main(u8 *work) {
    if (work[0x3] == 1) {
        func_80104264(work);
    } else if (work[0x8] != 2) {
        func_801042A0(work);
    } else {
        Effect_free(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
u8 *func_80104448(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
    s32 pad[1];
    s32 i;
    u8 *work = Effect_alloc();

    if (work != NULL) {
        work[0] = 1;
        work[2] = 0;
        work[3] = 0;
        work[0xC] = 0;
        work[0xE] = type;
        work[0xF] = variant;
        *(u16 *)(work + 0x1C) = position[0];
        *(u16 *)(work + 0x1E) = position[1];
        *(u16 *)(work + 0x20) = position[2];
        *(s16 *)(work + 0x26) = frames;
        if (flag != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < frames; i++) {
            func_801042A0(work);
        }
    }
    return work;
}

#include "stage_w5_star.h"

extern W5Star D_8010A628[];

#define W4ST(i, a, b) (((s32 *)D_8010A628)[(i) * 2] = (a), ((s32 *)D_8010A628)[(i) * 2 + 1] = (b))
/* Clears the star slots, fills the first eight and advances. */
M2C_UNK func_80104550(actor)
    u8 *actor;
{
    s32 i;

    for (i = 9; i >= 0; i--) {
        D_8010A628[i].active = 0;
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

/* Draws the ten star sprites, scaled around the actor's screen position. */
M2C_UNK func_8010469C(actor)
    u8 *actor;
{
    W5Star *star;
    W5Quad *quad;
    u32 *ot;
    s32 i;
    s32 x;
    s32 y;
    s32 u;

    if (*(s8 *)(actor + 0xD) != 0) {
        for (i = 0, star = D_8010A628; i < 10; star++, i++) {
            if (star->active != 0) {
                x = (*(s16 *)(actor + 0x1C) - 0xA0) * star->depth / 100 + 0xA0;
                y = (*(s16 *)(actor + 0x1E) - 0x78) * star->depth / 100 + 0x78;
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

M2C_UNK func_80104550();
M2C_UNK func_8010469C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect01_main(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) != 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104550();
            return;
        }
        func_8010469C();
    }
}

#include "stage_effect_vec.h"
s32 rcos(s32);
M2C_UNK RotMatrixY(s16, void *);
void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* A piece thrown out from its parent. Each frame its distance shrinks by a
 * falling speed and its angle advances; it removes itself once the distance
 * goes below zero. Otherwise the offset is turned to the parent's heading
 * and added to the parent's position. */
void func_801048C0(u8 *work) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    s32 angle;
    s32 turn;
    s32 heading;

    *(s32 *)(work + 0x34) += 0x8000;
    *(s32 *)(work + 0x38) -= 0x147A;
    *(s16 *)(work + 0x2E) += *(s32 *)(work + 0x38) >> 16;
    turn = *(s16 *)(work + 0x36);
    angle = (*(u16 *)(work + 0x2C) + turn) & 0xFFF;
    *(s16 *)(work + 0x2C) = angle;
    if (*(s16 *)(work + 0x2E) < 0) {
        Effect_free(work);
        return;
    }
    offset.x = (rcos(angle) * *(s16 *)(work + 0x2E)) >> 12;
    offset.y = (rsin(*(s16 *)(work + 0x2C)) * *(s16 *)(work + 0x2E)) >> 12;
    offset.z = 0;
    matrix[1] = 0;
    matrix[3] = 0;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[2] = 0x1000;
    matrix[4] = 0x1000;
    heading = *(s16 *)(work + 0x30);
    matrix[0] = 0x1000;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, &offset, &turned);
    *(s16 *)(work + 0x1C) = *(s16 *)(*(u8 **)(work + 0x28) + 0x1C) + turned.x;
    *(s16 *)(work + 0x1E) = *(s16 *)(*(u8 **)(work + 0x28) + 0x1E) + turned.y;
    *(s16 *)(work + 0x20) = *(s16 *)(*(u8 **)(work + 0x28) + 0x20) + turned.z;
}

typedef struct { u8 flags, pad1[7], step; } Actor_80117CCC;
#define actor ((Actor_80117CCC *)arg)
/* Marks the actor as shown on its first call, then runs its common update. */
M2C_UNK func_80104A04(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_801048C0)(actor);
}
#undef actor

extern s8 Game_stage_no;

/* Screen overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and the start size, then moves to the next step. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80104A4C(work)
    u8 *work;
{
    work[0xE] = 0;
    work[0] |= 2;
    if (Game_stage_no == 0x16) {
        *(s32 *)(work + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(work + 0x14) = 0x3C880026;
    }
    *(s32 *)(work + 0x18) = 0x2E808080;
    *(s32 *)(work + 0x38) = 0xA0000;
    *(s16 *)(work + 0x26) = 0;
    *(s32 *)(work + 0x34) = 0;
    *(s32 *)(work + 0x3C) = 0xFFFF0000;
    work[8]++;
}

#include "stage_spin_frame.h"
extern SpinFrame D_80107AC4[];
void *Effect_alloc();
s32 rand(void);

/* The thing that throws the pieces. It sits at a fixed offset from its
 * parent, turned to the parent's heading, and speeds up until it reaches
 * full speed. Its picture cycles through four frames, and every fourth
 * frame it throws one new piece at a random angle and distance. */
#define work ((u8 *)arg)
M2C_UNK func_80104AB8(void *arg) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;
    s16 angle;
    s16 radius;
    s32 spin;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(work + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(work + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(work + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    if (*(s32 *)(work + 0x34) < 0x900000) {
        *(s32 *)(work + 0x34) += 0x170A3;
        *(s32 *)(work + 0x38) += 0x8000;
        *(s32 *)(work + 0x3C) -= 0x147A;
    }
    *(u16 *)(work + 0x26) = (*(u16 *)(work + 0x26) + 1) & 3;
    spin = *(s16 *)(work + 0x36);
    *(s16 *)(work + 0x24) = spin;
    work[0x22] = D_80107AC4[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_80107AC4[*(u16 *)(work + 0x26)].v;
    work[0xE]++;
    if ((s8)work[0xE] == 4) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = 0;
            piece[0xC] = 6;
            piece[0xD] = 1;
            angle = rand() & 0xFFF;
            radius = (rand() & 0x1F) + 0x64;
            *(s32 *)(piece + 0x14) = 0x3C48002E;
            *(s16 *)(piece + 0x24) = 0x12;
            piece[0x22] = 0x80;
            *(s32 *)(piece + 0x18) = 0x2E202020;
            piece[0x23] = 0xA0;
            *(u8 **)(piece + 0x28) = work;
            *(s16 *)(piece + 0x2C) = angle;
            *(s16 *)(piece + 0x2E) = radius;
            *(s16 *)(piece + 0x30) = heading;
            *(s32 *)(piece + 0x34) = *(s32 *)(work + 0x38);
            *(s32 *)(piece + 0x38) = *(s32 *)(work + 0x3C);
        }
        work[0xE] = 0;
    }
}
#undef work

M2C_UNK func_80104A04(void *);
M2C_UNK func_80104A4C();
M2C_UNK func_80104AB8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104CCC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104A4C();
        }
        func_80104AB8(arg0);
        return;
    }
    func_80104A04(arg0);
}

/* Second overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and moves to the next step. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80104D30(work)
    u8 *work;
{
    work[0] |= 2;
    if (Game_stage_no == 0x16) {
        *(s32 *)(work + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(work + 0x14) = 0x3C880026;
    }
    *(s32 *)(work + 0x18) = 0x2E808080;
    *(s16 *)(work + 0x26) = 0;
    work[8]++;
}

#include "stage_glow_frame.h"
extern GlowFrame D_80107AD4[];

/* A glow that rides on its parent. It sits at a fixed offset turned to the
 * parent's heading, and its picture steps through four frames, taking its
 * texture corner and size from a table. */
void func_80104D88(u8 *work) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    s16 heading;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(work + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(work + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(work + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    (*(u16 *)(work + 0x26))++;
    if (*(u16 *)(work + 0x26) == 4) {
        *(u16 *)(work + 0x26) = 0;
    }
    work[0x22] = D_80107AD4[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_80107AD4[*(u16 *)(work + 0x26)].v;
    *(s16 *)(work + 0x24) = D_80107AD4[*(u16 *)(work + 0x26)].size;
}

M2C_UNK func_80104D30();
void func_80104D88(u8 *work);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104EC8(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104D30();
        }
        func_80104D88(arg0);
    }
}

extern s32 D_80107AE4[];

/* Overlay opening. Each frame takes the next colour from the table and
 * widens by 16, up to 288. On the eighth frame it is released. */
void func_80104F1C(s8 *work) {
    work[0xF]++;
    if (work[0xF] == 8) {
        Effect_free(work);
    } else {
        *(s32 *)(work + 0x18) = D_80107AE4[work[0xF]];
        *(u16 *)(work + 0x24) += 0x10;
        if (*(u16 *)(work + 0x24) > 0x120) {
            *(u16 *)(work + 0x24) = 0x120;
        }
    }
}

typedef struct { u8 flags, pad1[7], step; } Actor_80118264;
#define actor ((Actor_80118264 *)arg)
/* Marks the actor as shown on its first call, then runs its common update. */
M2C_UNK func_80104F9C(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_80104F1C)(actor);
}
#undef actor

/* Advances the object's routine. */
M2C_UNK func_80104FE4(work)
u8 *work;
{
    work[8]++;
}

/* Puts two overlay pieces at a fixed offset from the parent, turned to the
 * parent's heading. Both get the stage's texture page and grey colour; they
 * differ in their kind (0 and 1) and size. */
void func_80104FF8(u8 *work) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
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
        piece[0] = 1;
        piece[2] = 6;
        piece[3] = 2;
        piece[0xC] = 6;
        piece[0xD] = 1;
        piece[0xE] = 0;
        piece[0xF] = 0;
        if (Game_stage_no == 0x16) {
            *(s32 *)(piece + 0x14) = 0x3CC80027;
        } else {
            *(s32 *)(piece + 0x14) = 0x3C880026;
        }
        *(s16 *)(piece + 0x24) = 0x90;
        piece[0x22] = 0xA0;
        piece[0x23] = 0x20;
        *(s16 *)(piece + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
        *(s16 *)(piece + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
        *(s16 *)(piece + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
        *(s32 *)(piece + 0x18) = 0x2E808080;
    }
    piece = Effect_alloc();
    if (piece != NULL) {
        piece[0] = 1;
        piece[2] = 6;
        piece[3] = 2;
        piece[0xC] = 6;
        piece[0xD] = 1;
        piece[0xE] = 1;
        piece[0xF] = 0;
        if (Game_stage_no == 0x16) {
            *(s32 *)(piece + 0x14) = 0x3CC80027;
        } else {
            *(s32 *)(piece + 0x14) = 0x3C880026;
        }
        *(s16 *)(piece + 0x24) = 0x24;
        piece[0x22] = 0xA0;
        piece[0x23] = 0x20;
        *(s16 *)(piece + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
        *(s16 *)(piece + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
        *(s16 *)(piece + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
        *(s32 *)(piece + 0x18) = 0x2E808080;
    }
}

M2C_UNK func_80104F9C(void *);
M2C_UNK func_80104FE4();
void func_80104FF8(u8 *work);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801051EC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104FE4();
        }
        func_80104FF8(arg0);
        return;
    }
    func_80104F9C(arg0);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80105250(void) {
}

void func_80105250(void);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105258(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80105250();
        return;
    }
    func_80104F9C(arg0);
}

extern s32 (*D_80107B04[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect06_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 2) {
        Effect_free(arg0);
        return;
    }
    D_80107B04[M2C_FIELD(arg0, u8 *, 3)]();
}

/* Starts effect type 6 of the given kind, tied to `owner` at an offset.
 * Returns the effect, or NULL when none is free. */
void *func_801052F4(s32 owner, s16 x, s16 y, s16 z, u8 kind) {
    u8 *effect = Effect_alloc();
    if (effect != NULL) {
    effect[0] = 1;
    effect[2] = 6;
    effect[3] = kind;
    effect[0xD] = 0;
    *(s32 *)(effect + 0x28) = owner;
    *(s16 *)(effect + 0x2C) = x;
    *(s16 *)(effect + 0x2E) = y;
    *(s16 *)(effect + 0x30) = z;
        return effect;
    }
    return NULL;
}

/* Sets up a falling spark, then fades it out. */
void func_80105380(u8 *actor) {
    s16 life;
    s32 level;

    if (actor[8] == 0) {
        *(s32 *)(actor + 0x14) = 0x3D08002E;
        actor[0x22] = 0x40;
        actor[0x23] = 0;
        *(s16 *)(actor + 0x24) = 0x40;
        actor[0] |= 2;
        *(s16 *)(actor + 0x26) = ((rand() & 0xF) + 0x30) << 8;
        *(s16 *)(actor + 0x1E) = 0;
        actor[8]++;
    }
    life = *(u16 *)(actor + 0x26);
    life -= 0x80;
    if ((s16)life == 0) {
        Effect_free(actor);
    } else {
        level = (s16)life >> 8;
        *(s32 *)(actor + 0x18) = (((level << 8) + level) << 8) + level | 0x2E000000;
        *(u16 *)(actor + 0x1E) -= 1;
        *(u16 *)(actor + 0x24) += 6;
        *(u16 *)(actor + 0x26) = life;
    }
}

/* Rises while fading out, then removes itself. */
void func_80105464(u8 *actor) {
    s16 level;
    s32 shade;

    if (actor[8] == 0) {
        *(s32 *)(actor + 0x14) = 0x3D48004E;
        actor[0] |= 2;
        actor[0x22] = ((rand() & 3) << 5) + 0x20;
        actor[0x23] = 0;
        *(s16 *)(actor + 0x24) = 0x10;
        *(u16 *)(actor + 0x26) = ((rand() & 0xF) + 0x20) << 8;
        actor[8]++;
    }
    level = *(u16 *)(actor + 0x26);
    level -= 0x80;
    *(u16 *)(actor + 0x24) += 8;
    *(u16 *)(actor + 0x1E) -= 8;
    if (level == 0) {
        Effect_free(actor);
    } else {
        *(u16 *)(actor + 0x26) = level;
        shade = level >> 8;
        *(s32 *)(actor + 0x18) = (shade * 0x10101) | 0x2E000000;
    }
}

/* Sets up the particle on its first frame, then follows its source or ends. */
void func_8010554C(u8 *actor) {
    u8 *source;

    if (actor[8] == 0) {
        *(s16 *)(actor + 0x24) = 0x64;
        *(s32 *)(actor + 0x14) = 0x3C80000F;
        actor[0x23] = 0xA0;
        actor[0x22] = 0;
        *(s32 *)(actor + 0x18) = 0x2E808080;
        actor[0] |= 2;
        actor[8]++;
    }
    if (actor[8] == 2) {
        Effect_free(actor);
    } else {
        source = *(u8 **)(actor + 0x28);
        *(s16 *)(actor + 0x1C) = (*(s32 *)(source + 0x1C) >> 16) + *(s32 *)(actor + 0x2C);
        *(s16 *)(actor + 0x1E) = (*(s32 *)(source + 0x20) >> 16) + *(s32 *)(actor + 0x30);
        *(s16 *)(actor + 0x20) = (*(s32 *)(source + 0x24) >> 16) + *(s32 *)(actor + 0x34);
    }
}

typedef struct { u8 kind; u8 pad1[3]; u16 x, y, width, height; } Burst80105618;
extern Burst80105618 D_80107B14[];
void func_8010592C(Burst80105618 *burst);
/* Waits out a timer, then ends; meanwhile spawns four bursts around itself. */
void func_80105618(u8 *actor) {
    Burst80105618 burst;
    s32 i;
    Burst80105618 *rec;

    if ((s16)--*(u16 *)(actor + 0x1E) <= 0) {
        Effect_free(actor);
    } else {
        rec = D_80107B14;
        for (i = 0; i < 4; rec++, i++) {
            burst.kind = rec->kind;
            burst.x = *(u16 *)(actor + 0x1C) + rec->x;
            burst.y = *(u16 *)(actor + 0x1E) + rec->y;
            burst.width = rec->width;
            burst.height = rec->height;
            func_8010592C(&burst);
        }
    }
}

void Effect07_main(u8 *work) {
    D_80107B44[work[0x3]](work);
}

/* Creates one spark, turned to the owner's heading when there is an owner. */
M2C_UNK func_80105724(owner, x, y, z, kind)
    u8 *owner;
    s16 x;
    s16 y;
    s16 z;
    u8 kind;
{
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *spark;
    s32 heading;
    s32 base;

    spark = Effect_alloc();
    if (spark != NULL) {
        spark[0] = 1;
        spark[2] = 7;
        spark[3] = kind;
        spark[0xC] = 7;
        spark[0xD] = 0;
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
            heading = *(s16 *)(owner + 0x56);
            matrix[0] = 0x1000;
            RotMatrixY(heading, matrix);
            ApplyMatrixSV(matrix, &offset, &turned);
            base = *(s16 *)(owner + 0x1E);
            *(s16 *)(spark + 0x1C) = turned.x + base;
            base = *(s16 *)(owner + 0x22);
            *(s16 *)(spark + 0x1E) = turned.y + base;
            base = *(s16 *)(owner + 0x26);
            *(s16 *)(spark + 0x20) = turned.z + base;
        } else {
            *(s16 *)(spark + 0x1C) = x;
            *(s16 *)(spark + 0x1E) = y;
            *(s16 *)(spark + 0x20) = z;
        }
        return (M2C_UNK)spark;
    }
    return 0;
}

/* Spawns a spark attached to the owner. */
M2C_UNK func_80105884(u8 *owner, M2C_UNK x, M2C_UNK y, M2C_UNK z) {
    u8 *work = Effect_alloc();

    if (work != 0) {
        work[0] = 1;
        work[2] = 7;
        work[3] = 2;
        work[0xC] = 7;
        *(u8 **)(work + 0x28) = owner;
        *(s32 *)(work + 0x2C) = (s16)x;
        *(s32 *)(work + 0x30) = (s16)y;
        *(s32 *)(work + 0x34) = (s16)z;
        work[6] |= 0x20;
    }
    return (M2C_UNK)work;
}

/* Queue the textured quad of one burst frame. */
void func_8010592C(Burst80105618 *burst) {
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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105A48(s16 arg0, s16 arg1, s16 arg2) {
    void *temp_v0;

    temp_v0 = Effect_alloc();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 7;
        M2C_FIELD(temp_v0, s8 *, 3) = 3;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 7;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = arg0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg1;
        M2C_FIELD(temp_v0, s16 *, 0x26) = arg2;
    }
}

#include "stage_matrix_words.h"

/* Spins the flying piece along its arc and leaves a trail. */
void Small_obj0D_main(u8 *work) {
    void ScaleMatrix(void *, void *);
    void Shadow_queue_pos(u8 *, s32, s32, s32);
    void func_8007BE08(s32, void *);
    EffectVecL scale;
    EffectVecS unused;
    MatrixWords matrix;
    MatrixWords spare[2];
    u8 variant[8];
    s32 velocity;

    if (work[8] == 0) {
        work[0] |= 6;
        variant[0] = 0;
        Obj_model_set((s32)work, (s32)variant);
        *(s16 *)(work + 0xE) = 0x800;
        *(s16 *)(work + 0x10) = 0;
        *(s32 *)(work + 0x44) = 0xFFF00000;
        work[8]++;
    }
    matrix.w[0] = 0x1000;
    matrix.w[1] = 0;
    matrix.w[2] = 0x1000;
    matrix.w[3] = 0;
    matrix.w[4] = 0x1000;
    matrix.w[5] = 0;
    matrix.w[6] = 0;
    matrix.w[7] = 0;
    func_8007BE08(*(s16 *)(work + 0x10), &matrix);
    RotMatrixY(*(s16 *)(work + 0xE), &matrix);
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(&matrix, &scale);
    *(MatrixWords *)(work + 0x18) = matrix;
    velocity = *(s32 *)(work + 0x44) + 0x53A0;
    *(s32 *)(work + 0x44) = velocity;
    *(u16 *)(work + 0x38) -= 0x17;
    *(u16 *)(work + 0x3A) += velocity >> 16;
    *(u16 *)(work + 0x3C) -= 0x34;
    *(u16 *)(work + 0xE) += 0x40;
    *(u16 *)(work + 0x10) -= 0x28;
    Shadow_queue_pos(work + 0x38, 0x1F4, 0x200, 0);
}

u8 *Small_obj_alloc(void);

/* Spawns an effect offset from the actor along its facing. */
void func_80105C28(u8 *work, M2C_UNK x, M2C_UNK y, M2C_UNK z) {
    s32 matrix[8];
    s32 heading;
    s32 delta0;
    s32 delta1;
    s32 delta2;
    EffectVecS offset;
    u8 *effect = Small_obj_alloc();

    if (effect != NULL) {
        effect[0] = 1;
        effect[2] = 0xD;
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
        heading = *(s16 *)(work + 0x56);
        matrix[0] = 0x1000;
        RotMatrixY(heading, matrix);
        ApplyMatrixSV(matrix, &offset, (EffectVecS *)(effect + 0x38));
        delta0 = *(s16 *)(work + 0x1E);
        *(u16 *)(effect + 0x38) += delta0;
        delta1 = *(s16 *)(work + 0x22);
        *(u16 *)(effect + 0x3A) += delta1;
        delta2 = *(s16 *)(work + 0x26);
        *(u16 *)(effect + 0x3C) += delta2;
        *(s32 *)(effect + 0x40) = 0x808080;
    }
}

void Eve_work04_main(u8 *work) {
    Eve_work04_mode_tbl[work[0x8]](work);
}

extern u16 Palette_buf[];
extern PaletteStep *D_80107D0C[];

/* Starts the palette animation chosen by the actor kind. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80107D0C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80106054(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80106054(PaletteAnim *anim);
void func_80105E60(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80106054 reports the
 * end, closes the work. The per-frame update runs either way. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80106054(work)) {
        Close_EVE_WORK(work);
    }
    func_80105E60((PaletteAnim *)work);
}

extern PaletteTarget D_80107D78[];

void func_80105E60(PaletteAnim *anim) {
    s32 first = D_80107D78[anim->kind].first;
    u16 blend = D_80107D78[anim->kind].blend;
    s32 count = D_80107D78[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80106054(PaletteAnim *anim) {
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

extern s32 D_80107E24[];
void *Eve_work_alloc(void);
s32 Model_find(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80106108(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (Game_stage_no != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = Eve_work_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = i;
            piece[0xD] = 0;
            piece[0xC] = 0;
            piece[0xF] = 1;
            *(s32 *)(piece + 0x1C) = Model_find(D_80107E24[i + first]);
            if (work[6] & 0x20) {
                piece[6] |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Animates the texture coordinates of the model. */
void func_80106200(u8 *actor) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    Model_quads_get(model, *(s32 *)(actor + 0x1C), 0, 4);
    Quad_uv_get(corner, model[2], 0);
    offset = (++actor[0xC] & 0x18) << 3;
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

extern StripStep D_80107E4C[];

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Animates a 14-step texture strip. Counts frames on the current step, moves
 * to the next when its hold runs out, and rewrites the left and right
 * texture edges of the first quad for the cell now showing. */
void func_8010628C(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80107E4C[work[0xD]].hold) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 0xE) {
            work[0xD] = 0;
        }
    }
    left = D_80107E4C[work[0xD]].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 D_80107E69[];

/* Animates the second, 5-step texture strip. Counts frames on the current
 * step, moves on when its hold runs out, and rewrites the texture edges of
 * the first quad (mirrored) for the cell now showing. */
void func_8010636C(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 5);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80107E69[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 5) {
            work[0xD] = 0;
        }
    }
    left = D_80107E4C[work[0xD]].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Advances the strip animation and draws the current 48-pixel frame. */
void func_8010644C(s8 *work) {
    extern u8 D_80107E75[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 6);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80107E75[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 9) {
            work[0xD] = 0;
        }
    }
    uv[0] = left = D_80107E4C[work[0xD]].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

extern u8 D_80107E88[];
extern u8 D_80107E89[];

/* Advances the palette-like animation frame and rewrites the two quads' texture coordinates. */
void func_8010652C(u8 *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work[0xC] == D_80107E89[*(s8 *)&work[0xD] * 2]) {
        work[0xD] = *(s8 *)&work[0xD] + 1;
        work[0xC] = 0;
        if (*(s8 *)&work[0xD] == 0xC) {
            work[0xD] = 0;
        }
    }
    cell = D_80107E88[*(s8 *)&work[0xD] * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    Model_quads_get(out, *(s32 *)(work + 0x1C), 0, 7);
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

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801066DC(void) {
}

M2C_UNK func_80106108();
extern s32 (*D_80107EA0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work06_main(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        func_80106108();
        return;
    }
    D_80107EA0[M2C_FIELD(arg0, u8 *, 3)]();
}

