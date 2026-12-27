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

/* Sets up the area being entered: its background layers, the map grid record, the objects of its
   placement list and its block looks. Passes 0 to func_8005DC10, so no on-screen map is armed. */
void Stage_area_enter(void) {
    s8 *area = &Game_area_no;
    s32 i;
    void *objects;

    Bg_init(D_801068E0[*area]);
    i = *area;
    objects = D_80106940[i];
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[i].data;
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->table = D_80106968[i];
    Obj_list_create(objects, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_80106A18[D_80106C18[*area]], &D_80106978[*area]);
    func_8005DC10(0);
}

void Sce_flag_on(s32);
extern u8 Sce_area_step;
/* Area routine, step 0: sets story flag 0x600 and moves the area step on. In this stage the list that the
   event check reads starts a scene for that flag. */
void func_80100204(void) {
    u8 *step;

    Sce_flag_on(0x600);
    step = &Sce_area_step;
    (*step)++;
}

typedef struct { u16 flag; u8 id, pad; } Event100238;
extern Event100238 D_80106C28[];
extern s32 Sce_flag_test(s32);
extern void Sce_event_start(s32);
extern void func_80100204(void);

/* The area routine, run each frame outside scenes. On step 0 it first calls the routine that sets flag
   0x600. It then starts the scene of the first list entry whose flag is set (the list ends at flag
   0xFFFF). */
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

/* Asks to move in place (mode -1) to area `area` of stage 2: position and heading 0, no screen fades.
   The scene's cue routines use it to change what is behind the actors. */
void func_801002C8(u8 area) {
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

/* Cue of shot 0. Frame 0: background layer 2 on and layers 0 and 1 off; a 0x60 added screen tint on.
   Frame 0xBF: places the slot 3 actor at z 0x650, starts its action 2 and shows it. Frame 0x15D: hides
   the effect the cue start made, ends the tint and darkens the actor's colour. */
void func_80100450(u8 *scene) {
    u8 *target;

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
        target = *(u8 **)(scene + 0x30);
        *(s32 *)(target + 0x24) = 0x6500000;
        *(s32 *)(target + 0x1C) = 0;
        *(s32 *)(target + 0x20) = 0;
        target[9] = 2;
        target[0xA] = 0;
        target[0] |= 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x15D) {
        D_8010A5D4[0xD] = 0;
        target = *(u8 **)(scene + 0x30);
        D_8010A5E4 = 0;
        *(s16 *)(target + 0x15E) = 0x1884;
    }
}

extern s32 D_800BBA98;
extern s32 D_800BBAD0;
extern s32 D_8010A5D8;
extern u32 D_8010A5DC;

typedef struct { s32 y; } LayerPos80100524;

/* Cue of shot 1. Frame 0: background layers 0 and 1 on; the slot 3 actor to action 6 at the origin;
   shows the scene's effect. For 180 frames both layers' vertical scroll falls, the effect moves down the
   screen and an added screen tint rises toward 0x60. */
void func_80100524(u8 *scene) {
    u8 *target;
    LayerPos80100524 *layer;
    u32 effect_y;

    if (*(s32 *) (scene + 0x10) == 0) {
        Bg_layers = 3;
        D_800BBAC8 = 3;
        D_800BBB00 = 0;
        D_800BBA98 = 0xF00000;
        D_800BBAD0 = 0xF00000;
        target = *(u8 **) (scene + 0x30);
        D_8010A5D8 = 0x500000;
        D_8010A5DC = 0xFF060000;
        target[9] = 6;
        *(s32 *) (target + 0x1C) = 0;
        *(s32 *) (target + 0x20) = 0;
        *(s32 *) (target + 0x24) = 0;
        target[0xA] = 0;
        *(s16 *) (target + 0x15E) = 0x4210;
        D_8010A5D4[0xD] = 1;
        D_8010A5E4 = 1;
    }
    if (*(s32 *) (scene + 0x10) < 0xB4) {
        layer = (LayerPos80100524 *) &D_800BBA98;
        layer->y -= 0x15555;
        D_800BBAD0 -= 0x15555;
        effect_y = D_8010A5DC + 0x15555;
        *(s16 *) (D_8010A5D4 + 0x1E) = effect_y >> 16;
        D_8010A5DC = effect_y;
        D_8010A5E4 = 1;
        D_8010A5F4 = 1;
        D_8010A5E8 = D_8010A5EC = D_8010A5F0 = ((s32 *) scene)[4] * 0x60 / 180;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010068C(void) {
}

/* Cue of shot 2. Frame 0: hides the scene's effect and tint; layers 0 and 1 off and layers 7 and 10 on,
   scrolling vertically; puts a sprite that follows the slot 3 actor (offset 1000, 0, -500). */
void func_80100694(u8 *scene) {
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

    s32 on = 3; /* both parts start in the same state */

    if (*(s32 *)(scene + 0x10) == 0) {
        D_8010A5E4 = 0;
        D_8010A5D4[0xD] = 0;
        D_800BBC3A = 0x80;
        D_800BBCE2 = 0x100;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBC18 = on;
        D_800BBCC0 = on;
        D_800BBCF0 = 1;
        func_80105884(*(u8 **)(scene + 0x30), 0x3E8, 0, -0x1F4);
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

/* Cue of shot 3 part 0. Frame 0: area 1; frees the stage's effects; shows the actors of slots 0, 1, 2 and
   4 and hides slot 3; layers 0 and 1 on, 7 and 10 off; layer 0 scrolls sideways at -0x50. */
void func_80100728(void *scene) {
    u8 *slot0;
    u8 *slot1;
    u8 *slot2;
    u8 *slot3;
    u8 *slot4;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        func_801002C8(1U);
        Obj_work_flag_change(0x40, 0x80);
        slot0 = M2C_FIELD(scene, u8 **, 0x24);
        *slot0 |= 2;
        slot1 = M2C_FIELD(scene, u8 **, 0x28);
        *slot1 |= 2;
        slot2 = M2C_FIELD(scene, u8 **, 0x2C);
        *slot2 |= 2;
        slot3 = M2C_FIELD(scene, u8 **, 0x30);
        *slot3 &= 0xFD;
        slot4 = M2C_FIELD(scene, u8 **, 0x34);
        *slot4 |= 2;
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

/* Cue of shot 3 part 2. Frame 0: places the slot 0 actor and sets its action 0. The z word is written
   twice and x not at all; the first write may have been meant for x. */
void func_80100830(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, s32 *, 0x24) = 0xF7000000;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFE8D0000;
        M2C_FIELD(actor, s32 *, 0x24) = 0xFFA80000;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010086C(void) {
}

/* Cue of shot 3 part 4. Frame 0: places the slot 0 actor, action 1, heading 0; slot 1 actor to action 3.
   Frame 0x6C: slot 0 actor to action 2. */
void func_80100874(void *scene) {
    void *actor;

    actor = M2C_FIELD(scene, void **, 0x24);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(actor, s32 *, 0x1C) = 0xF6C10000;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFF9F0000;
        M2C_FIELD(actor, s32 *, 0x24) = 0xFEA00000;
        M2C_FIELD(actor, s8 *, 9) = 1;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s16 *, 0x56) = 0;
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 3;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x6C) {
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 3 part 5. Slot 1 actor to action 0 on frame 0; slot 0 actor to action 3 on frame 0x32. */
void func_801008D8(u8 *scene) {
    u8 *actor = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0x32) {
        actor[9] = 3;
        actor[0xA] = 0;
    }
    actor = *(u8 **)(scene + 0x28);
    if (*(s32 *)(scene + 0x10) == 0) {
        actor[9] = 0;
        actor[0xA] = 0;
    }
}

/* Cue of shot 3 part 6. Slot 1 actor to action 3 on frame 0x1E and to action 4 on frame 0xB4. */
void func_80100914(void *scene) {
    void *actor;

    actor = M2C_FIELD(scene, void **, 0x28);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(actor, s8 *, 9) = 3;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xB4) {
        M2C_FIELD(actor, s8 *, 9) = 4;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* A cue routine that no entry of this scene's cue list names: slot 0 actor to action 4 on frame 0. */
void func_80100950(void *scene) {
    void *actor;

    actor = M2C_FIELD(scene, void **, 0x24);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(actor, s8 *, 9) = 4;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 3 part 8. Frame 0: slot 0 actor to action 5 with its byte 0xD set, slot 1 actor to
   action 3, layer 0 stops scrolling sideways. Frame 0x4F: clears that byte 0xD. */
void func_80100970(u8 *scene) {
    u8 *target;

    if (*(s32 *)(scene + 0x10) == 0) {
        target = *(u8 **)(scene + 0x24);
        target[9] = 5;
        target[0xA] = 0;
        target[0xD] = 1;
        target = *(u8 **)(scene + 0x28);
        target[9] = 3;
        target[0xA] = 0;
        D_800BBAB0 = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x4F) {
        target = *(u8 **)(scene + 0x24);
        target[0xD] = 0;
    }
}

/* Cue of shot 3 part 9. Frame 0: layer 0 scrolls sideways at -0x50. */
void func_801009D4(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        D_800BBAB0 = -0x50;
    }
}

/* Cue of shot 3 part 10. Frame 0: slot 1 actor to action 5; layer 0 scrolls sideways at 0x50. */
void func_801009F4(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 5;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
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
/* Cue of shot 4. Frame 0: area 0; layers 7 and 10 on and 0 and 1 off; only the slot 3 actor is shown and
   a sprite follows it; frees the stage's effects. Every 8th frame a rising sprite comes off that actor. */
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

/* Cue of shot 5. Frame 0: area 1; layer 10 off; slot 2 actor shown, slot 3 hidden; darkens the screen
   (0x20 subtracted) and places two effects of kind 0, each already run for 0x1E frames. */
void func_80100B6C(u8 *scene) {
    s16 pos[4];

    if (*(s32 *)(scene + 0x10) == 0) {
        func_801002C8(1);
        D_800BBCC0 = 0;
        (*(u8 **)(scene + 0x2C))[0] |= 2;
        (*(s8 **)(scene + 0x30))[0] &= ~2;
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

/* Cue of shot 6. Frame 0: area 0; ends the screen tint; hides the slot 2 actor and shows slot 3; layer 10
   on, scrolling vertically; a sprite follows the actor. Every 8th frame a rising sprite comes off it. */
void func_80100C90(void *scene) {
    u8 *slot2;
    u8 *slot3;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        func_801002C8(0U);
        slot2 = M2C_FIELD(scene, u8 **, 0x2C);
        D_8010A5E4 = 0;
        *slot2 &= 0xFD;
        slot3 = M2C_FIELD(scene, u8 **, 0x30);
        *slot3 |= 2;
        Obj_work_flag_change(0x40, 0x80);
        D_800BBCC0 = 3;
        D_800BBCC4 = 0;
        D_800BBCC8 = 0;
        D_800BBCE0 = 0;
        D_800BBCE2 = 0x100;
        func_80105884(M2C_FIELD(scene, u8 **, 0x30), 0x3E8, 0, -0x1F4);
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(scene, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Cue of shot 7. Frame 0: area 1; layers 0 and 1 on, 7 and 10 off; places the slot 0 actor; slot 1 actor
   to action 6 with script byte 1; shows slots 0, 1 and 4 and hides slot 3. Frame 0xC8: script byte 0. */
void func_80100D78(u8 *scene) {
    u8 *other;
    u8 *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        func_801002C8(1);
        D_800BBAC8 = 3;
        Bg_layers = 3;
        D_800BBCC0 = 0;
        D_800BBC18 = 0;
        actor = *(u8 **)(scene + 0x24);
        *(s32 *)(actor + 0x1C) = 0xF6500000;
        *(s32 *)(actor + 0x20) = 0xFF9F0000;
        *(s32 *)(actor + 0x24) = 0xFF700000;
        actor[0] |= 2;
        actor = *(u8 **)(scene + 0x28);
        actor[9] = 6;
        actor[0xA] = 0;
        actor[0xC] = 1;
        actor[0] |= 2;
        other = *(u8 **)(scene + 0x30);
        other[0] &= 0xFD;
        other = *(u8 **)(scene + 0x34);
        other[0] |= 2;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (*(s32 *)(scene + 0x10) == 0xC8) {
        actor = *(u8 **)(scene + 0x28);
        actor[0xC] = 0;
    }
}

/* Cue of shot 8. Frame 0: slot 0 actor to heading 0x400 and action 6. */
void func_80100E74(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, s16 *, 0x56) = 0x400;
        M2C_FIELD(actor, s8 *, 9) = 6;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

extern s8 D_800BBB00;
extern s8 D_800BBB38;

/* Cue of shot 9. Frame 0: background layers 0, 1, 2 and 7 off, layer 3 on. */
void func_80100EA4(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        D_800BBC18 = 0;
        D_800BBB00 = 0;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBB38 = 3;
    }
}

/* Cue of shot 10 part 0. Frame 0: hides the slot 0 actor; slot 1 actor to action 2; layer 3 off and
   layers 0 and 1 on. Every 8th frame a rising sprite comes off the slot 3 actor. */
void func_80100EE4(void *scene) {
    u8 *slot0;
    void *slot1;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot0 = M2C_FIELD(scene, u8 **, 0x24);
        *slot0 &= 0xFD;
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 2;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
        D_800BBB38 = 0;
        D_800BBAC8 = 3;
        Bg_layers = 3;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(scene, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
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

/* Cue of shot 11. Frame 0: area 0; only the slot 3 actor is shown, at the origin with action 1; layer 6
   on and layers 0 and 1 off. Layer 6 scrolls vertically, faster each frame, and every 8th frame a rising
   sprite comes off the actor. */
void func_80100F88(u8 *scene) {
    u8 *actor;
    s16 *speed_y;

    if (*(s32 *)(scene + 0x10) == 0) {
        s32 hide = ~2;

        func_801002C8(0);
        actor = *(u8 **)(scene + 0x30);
        actor[9] = 1;
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x20) = 0;
        *(s32 *)(actor + 0x24) = 0;
        actor[0xA] = 0;
        D_800BBBE0 = 3;
        D_800BBAC8 = 0;
        Bg_layers = 0;
        D_800BBBE8 = 0;
        D_800BBBE4 = 0;
        D_800BBC02 = -0x200;
        actor = *(u8 **)(scene + 0x24);
        actor[0] &= hide;
        actor = *(u8 **)(scene + 0x28);
        actor[0] &= hide;
        actor = *(u8 **)(scene + 0x2C);
        actor[0] &= hide;
        actor = *(u8 **)(scene + 0x34);
        actor[0] &= hide;
        actor = *(u8 **)(scene + 0x30);
        actor[0] |= 2;
    }
    speed_y = &D_800BBC02;
    *(u16 *)speed_y -= 6;
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(*(u8 **)(scene + 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

extern s16 D_800BBC02;

/* A cue routine that no entry of this scene's cue list names: slot 3 actor to the origin with action 3,
   layer 6 scrolling vertically at -0x80, a rising sprite off the actor every 8th frame. */
void func_801010D4(void *scene) {
    u8 *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, u8 **, 0x30);
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s32 *, 0x20) = 0;
        M2C_FIELD(actor, s32 *, 0x24) = 0;
        M2C_FIELD(actor, s8 *, 9) = 3;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        D_800BBC02 = -0x80;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(scene, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

extern u16 D_800BBC00;
/* Cue of shot 12 part 0. Frame 0: resets layer 6's scroll, speed x -0x400; slot 3 actor to the origin,
   action 0, heading 0; frees the stage's effects. After frame 0x72 both speeds rise each frame. Every 8th
   frame a rising sprite comes off the actor. */
void func_80101154(u8 *scene) {
    u8 *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        D_800BBBE8 = 0;
        D_800BBBE4 = 0;
        D_800BBC02 = 0;
        *(s16 *)&D_800BBC00 = -0x400;
        actor = *(u8 **)(scene + 0x30);
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x20) = 0;
        *(s32 *)(actor + 0x24) = 0;
        actor[9] = 0;
        actor[0xA] = 0;
        *(s16 *)(actor + 0x56) = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    if (*(s32 *)(scene + 0x10) >= 0x73) {
        u16 *speed_x = &D_800BBC00;
        *speed_x += 0xB;
        D_800BBC02 += 0x21;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(*(u8 **)(scene + 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Cue of shot 12 part 1. Raises layer 6's sideways speed by 0x16 a frame; every 8th frame a rising
   sprite comes off the slot 3 actor. */
void func_80101240(u8 *scene) {
    u16 *speed_x = &D_800BBC00;

    *speed_x += 0x16;
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(*(u8 **)(scene + 0x30), (M2C_UNK)0x190, (M2C_UNK)-0x64, (M2C_UNK)0x12C, 1);
    }
}

/* Cue of shot 12 part 2. Every 8th frame a rising sprite comes off the slot 3 actor. */
void func_801012A0(void *scene) {
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(scene, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

/* Cue of shot 13. Frame 0: area 1; shows the slot 2 actor, frees the stage's effects and places three
   effects of kind 0, each already run for 0x1E frames. Every frame darkens the screen (0x20 subtracted). */
void func_801012E8(u8 *scene) {
    s16 pos[4];

    if (*(s32 *)(scene + 0x10) == 0) {
        func_801002C8(1);
        **(u8 **)(scene + 0x2C) |= 2;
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

/* Cue of shot 14 part 0. Frame 0: shows the actors of slots 0, 1 and 4; slot 1 to action 0; layer 6
   scrolls sideways at -0x50; frees the stage's effects. The screen tint is kept off. */
void func_80101420(u8 *scene) {
    u8 *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        actor = *(u8 **)(scene + 0x24);
        actor[0] |= 2;
        actor = *(u8 **)(scene + 0x28);
        actor[0] |= 2;
        **(u8 **)(scene + 0x34) |= 2;
        actor[9] = 0;
        actor[0xA] = 0;
        *(s16 *)&D_800BBC00 = -0x50;
        D_800BBC02 = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
    D_8010A5E4 = 0;
}

/* Cue of shot 14 part 1. Frame 0: places the slot 0 actor, action 7, heading 0. */
void func_801014BC(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, s8 *, 9) = 7;
        M2C_FIELD(actor, s32 *, 0x1C) = 0xF6C00000;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFF9F0000;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s32 *, 0x24) = 0xFE620000;
        M2C_FIELD(actor, s16 *, 0x56) = 0;
    }
}

extern s8 D_800BBC50;
extern s8 D_800BBC88;
extern u8 D_8010A5E0;
extern s32 D_800BBC54, D_800BBC58, D_800BBC8C, D_800BBC90;
extern s16 D_800BBC72, D_800BBCAA;

/* Cue of shot 15. Frame 0: layer 6 off; layers 8 and 9 on at scroll y 0xAE, moving vertically at 0x18
   and 0x10. Frame 0x28: sideways view shake (mode 2). */
void func_80101500(u8 *scene) {
s8 on; s32 scroll_y;
    if (*(s32 *)(scene + 0x10) == 0) {
        on = 3; do { scroll_y = 0xAE0000; } while (0);
        D_800BBC72 = 0x18; D_800BBBE0 = 0;D_800BBC50 = on; D_800BBC54 = 0; D_800BBC58 = scroll_y;D_800BBC88 = on; D_800BBC8C = 0; D_800BBC90 = scroll_y;D_800BBCAA = 0x10;
    }
    if (*(s32 *)(scene + 0x10) == 0x28) {
        D_8010A5E0 = 2;
    }
}

extern s8 D_800BBC50;
extern s8 D_800BBC88;

/* Cue of shot 16. Turns background layers 8 and 9 off while the scene work's word at 0xC is 0. */
void func_80101588(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0xC) == 0) {
        D_800BBC88 = 0;
        D_800BBC50 = 0;
    }
}

/* Cue of shot 17. Frame 0: area 0; layers 4 and 5 on at scroll x 0x140, speed x -0xE8B; only the slot 3
   actor is shown, at the origin with action 4; no shake. The speed y rises for 0x16 frames, then speed x
   turns round; frame 0x2C stops both layers. */
void func_801015B0(u8 *scene) {
    extern s8 D_800BBB70;
    extern s8 D_800BBBA8;
    extern u8 D_8010A5E0;
    extern s32 D_800BBB74, D_800BBB78, D_800BBBAC, D_800BBBB0;
    extern s16 D_800BBB90, D_800BBBC8, D_800BBBCA;
    extern s16 D_800BBB92[];
    u8 *actor;
    s8 on; /* 3 first, then the mask that clears bit 1 */

    if (*(s32 *)(scene + 0x10) == 0) {
        func_801002C8(0);
        on = 3;
D_800BBB74 = 0x1400000;
D_800BBBAC = 0x1400000;
D_800BBB70 = on;
D_800BBB78 = 0;
D_800BBBA8 = on;
D_800BBBB0 = 0;
D_800BBBC8 = -0xE8B;
D_800BBB90 = -0xE8B;
D_800BBBCA = 0;
D_800BBB92[0] = 0;
        actor = *(u8 **)(scene + 0x30);
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x20) = 0;
        *(s32 *)(actor + 0x24) = 0;
        actor[9] = 4;
        actor[0xA] = 0;
        actor[0] |= 2;
        on = -3;
        actor = *(u8 **)(scene + 0x24);
        actor[0] &= on;
        actor = *(u8 **)(scene + 0x28);
        actor[0] &= on;
        actor = *(u8 **)(scene + 0x2C);
        actor[0] &= on;
        actor = *(u8 **)(scene + 0x34);
        actor[0] &= on;
        D_8010A5E0 = 0;
    }
    if (*(s32 *)(scene + 0x10) < 0x16) {
        D_800BBB92[0] += 0xFE;
        D_800BBBCA += 0xFE;
    }
    if (*(s32 *)(scene + 0x10) == 0x16) {
        D_800BBBC8 = 0xE8B;
        D_800BBB90 = 0xE8B;
    }
    if (*(s32 *)(scene + 0x10) == 0x2C) {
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

/* Cue of shot 18. Frame 0: area 2; layer 6 on and layers 4 and 5 off; places the slot 3 actor, action 5;
   frees the stage's effects. */
void func_8010176C(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        func_801002C8(2U);
        D_800BBBE0 = 3;
        D_800BBB70 = 0;
        D_800BBBA8 = 0;
        D_800BBC02 = 0;
        actor = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(actor, s32 *, 0x1C) = 0x07D00000;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFA880000;
        M2C_FIELD(actor, s32 *, 0x24) = 0xE8900000;
        M2C_FIELD(actor, s8 *, 9) = 5;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
}

extern u8 D_8010A5E0;

/* Cue of shot 19 part 0. Frame 0: area 1; slot 0 and 1 actors to action 8 and shown, slot 4 shown;
   vertical view shake (mode 1). */
void func_80101800(u8 *scene) {
    u8 *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        func_801002C8(1);
        actor = *(u8 **)(scene + 0x24);
        actor[9] = 8;
        actor[0xA] = 0;
        actor[0] |= 2;
        actor = *(u8 **)(scene + 0x28);
        actor[9] = 8;
        actor[0xA] = 0;
        actor[0] |= 2;
        **(u8 **)(scene + 0x34) |= 2;
        D_8010A5E0 = 1;
    }
}

/* Cue of shot 19 part 1. Frame 0: slot 0 and 1 actors to action 9; ends the view shake. */
void func_8010189C(u8 *scene) {
    u8 *target;

    if (*(s32 *)(scene + 0x10) == 0) {
        target = *(u8 **)(scene + 0x24);
        target[9] = 9;
        target[0xA] = 0;
        target = *(u8 **)(scene + 0x28);
        target[9] = 9;
        target[0xA] = 0;
        D_8010A5E0 = 0;
    }
}

/* Cue of shot 20. Frame 0: hides the slot 1 actor (the same line three times), places two effects of
   kind 0 and asks for area 3. Frame 0x3B: frees the stage's effects. */
void func_801018DC(u8 *scene) {
    s16 position[4];

    if (*(s32 *)(scene + 0x10) == 0) {
        **(s8 **)(scene + 0x28) &= ~2;
        **(s8 **)(scene + 0x28) &= ~2;
        **(s8 **)(scene + 0x28) &= ~2;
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
    if (*(s32 *)(scene + 0x10) == 0x3B) {
        Obj_work_flag_change(0x40, 0x80);
    }
}

/* Cue of shot 21. Frame 0: area 1; places the slot 2 actor, action 2, and shows it; places three effects
   of kind 0. Every frame darkens the screen (0x20 subtracted). */
void func_801019DC(u8 *scene) {
    s16 pos[4];

    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *actor;

        func_801002C8(1);
        actor = *(u8 **)(scene + 0x2C);
        actor[9] = 2;
        *(s32 *)(actor + 0x1C) = 0xF8680000;
        *(s32 *)(actor + 0x24) = 0x08000000;
        actor[0xA] = 0;
        *(s32 *)(actor + 0x20) = 0;
        *(s16 *)(actor + 0x56) = 0x130;
        actor[0] |= 2;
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

/* Sets the scene's cues going: takes the camera, spawns the five scene actors (slots 0 to 4), one effect
   of kind 1 (kept for the cues to show and hide), one event work of kind 6 and four of kind 4 (variants
   0xA to 0xD), ends any shake and points the scene at its cue list. */
void func_80101B2C(u8 *scene) {
    u8 *effect;
    u8 *eve;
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
    eve = Eve_work_alloc();
    if (eve != 0) {
        eve[0] = 1;
        eve[2] = 6;
        eve[0xF] = 0;
        eve[6] |= 0x20;
    }
    for (i = 0; i < 4; i++) {
        eve = Eve_work_alloc();
        if (eve != 0) {
            eve[0] = 1;
            eve[2] = 4;
            eve[3] = i + 0xA;
            eve[6] |= 0x20;
        }
    }
    D_8010A5E0 = 0;
    *(u8 **)(scene + 0xA4) = D_8010738C;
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

/* Scene 4. Waits for the player, stops and hides the player, starts an XA clip, fades and sets the cues going. Each frame
   runs the cue, the scripted camera, the screen tint and the view shake. When the cues end or the scene
   is skipped it fades and asks for stage 3 area 1, clearing flags 0x600 and 0. */
void func_80101CC0(void *work) {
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
    Scene_80101CC0 *scene = work;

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

/* Init of actor kind 0x0A (routine 4): sets the model, scale 1.0 (0x200), a darker grey at 0x15E, clears the
   first word of the body box, starts animation 0 and goes to mode 1. */
void func_80101FD8(u8 *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x21080200;
    *(s32 *)(actor + 0x78) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

/* Action 0: stays where it is; only rounds the position, steps the pose and builds the model. */
void func_80102040(void *actor) {
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Action 1, step 0: starts the three angles (16.16 words at 0x44, 0x48, 0x4C) at -100, -3072 and 256 and the
   count at 180 frames (0xC, read down through 256). */
void func_80102080(void *actor) {
    M2C_FIELD(actor, s32 *, 0x44) = 0xFF9C0000;
    M2C_FIELD(actor, s32 *, 0x48) = 0xF4000000;
    M2C_FIELD(actor, s32 *, 0x4C) = 0x01000000;
    M2C_FIELD(actor, s8 *, 0xC) = -0x4C;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Action 1, step 1: for 180 frames adds a constant each frame to x (about -3.6) and to the three angles, so
   that x moves 640 units and the angles reach 0, -2304 and 0; then next step.
   The original was probably plain double arithmetic (field += -233016.888918016), which calls these three
   soft-float helpers. Our compiler writes double constants wrongly, so each amount is given as the bits of
   the double. The tests of actor do nothing: left is set again before it is read. They only split the block,
   so that the constant is loaded ahead of the other argument as in the original. */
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
/* Action 1: runs the step, copies the whole parts of the three 16.16 angles at 0x44 to the rotation at 0x54,
   and rounds the position. */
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

/* Action 2, step 0: only goes on to step 1. */
void func_80102244(void *actor) {
    M2C_FIELD(actor, u8 *, 10) = (u8) (M2C_FIELD(actor, u8 *, 10) + 1);
}

/* Moves z by about -12.6 a frame; nothing here ends it. */
void func_80102258(void *actor) {
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xfff36886);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102270(void) {
}

extern s32 (*D_801074CC[])();

/* Action 3: runs the step for byte 0xA, then rounds the 16.16 position into the s16 one. */
void func_80102278(void *actor) {
    D_801074CC[M2C_FIELD(actor, u8 *, 0xA)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

/* Action 3, step 0: clears the three angles and sets a count of 75 frames. */
void func_801022CC(void *actor) {
    M2C_FIELD(actor, s8 *, 0xC) = 0x4B;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x56) = 0;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Action 3, step 1: turns the heading by 5 a frame and goes to the next step when the count runs out. */
void func_801022F0(void *actor) {
    u8 count;

    count = M2C_FIELD(actor, u8 *, 0xC) - 1;
    M2C_FIELD(actor, u8 *, 0xC) = count;
    if ((count << 0x18) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    M2C_FIELD(actor, u16 *, 0x56) = (u16) (M2C_FIELD(actor, u16 *, 0x56) + 5);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102330(void) {
}

M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_801074D8[])();

/* Action 3: runs the step, then moves forward at speed 0x100, so the path curves while the step turns. */
void func_80102338(void *actor) {
    D_801074D8[M2C_FIELD(actor, u8 *, 0xA)]();
    Obj_move_by_heading(actor, 0x100, 0, 0);
}

/* Action 4, step 0: angles start at pitch 0, yaw 0x400 and roll -0x100 (16.16 words at 0x44, 0x48, 0x4C);
   waits one frame. */
void func_80102394(void *actor) {
    M2C_FIELD(actor, s32 *, 0x48) = 0x04000000;
    M2C_FIELD(actor, s32 *, 0x4C) = 0xFF000000;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s8 *, 0xC) = 1;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Action 4, step 1: when the count runs out sets 45 frames and goes to the turn. */
void func_801023C0(void *actor) {
    u8 count;

    count = M2C_FIELD(actor, u8 *, 0xC) - 1;
    M2C_FIELD(actor, u8 *, 0xC) = count;
    if ((count << 0x18) == 0) {
        M2C_FIELD(actor, u8 *, 0xC) = 0x2DU;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 4, step 2: for 45 frames lowers the yaw word by about 23.9 and raises the roll word by about 17.1. */
void func_801023F4(void *actor) {
    u8 count;

    count = M2C_FIELD(actor, u8 *, 0xC) - 1;
    M2C_FIELD(actor, u8 *, 0xC) = count;
    if ((count << 0x18) == 0) {
        M2C_FIELD(actor, u8 *, 0xC) = 0x2DU;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    M2C_FIELD(actor, s32 *, 0x48) = (s32) (M2C_FIELD(actor, s32 *, 0x48) + 0xFFE82223);
    M2C_FIELD(actor, s32 *, 0x4C) = (s32) (M2C_FIELD(actor, s32 *, 0x4C) + 0x111111);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102450(void) {
}

extern void (*D_801074E4[])(u8 *);

/* Action 4: runs the step, copies the angles to the rotation, rounds the position, and every fourth frame
   spawns two sparks of variant 1 (rising, fading) to either side. */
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

/* Action 5, step 0: yaw 0x800, pitch and roll 0, position untouched; clears the counter at 0xC. */
void func_80102514(void *actor) {
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0x08000000;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    M2C_FIELD(actor, s8 *, 0xC) = 0;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

void func_80105C28(u8 *work, M2C_UNK x, M2C_UNK y, M2C_UNK z);

/* Action 5, step 1: z moves 160 and y 10 (downward) a frame. From frame 70 spawns three sparks of variant 0
   on odd frames; at frame 90 spawns the small object of kind 0x0D; at 100 sets the counter to 50 and
   goes to the next step. */
void func_80102538(u8 *actor) {
    s8 count;

    count = M2C_FIELD(actor, u8 *, 0xC) + 1;
    M2C_FIELD(actor, u8 *, 0xC) = (u8) count;
    if ((count >= 0x46) && (count & 1)) {
        func_80105724(actor, 0, 0x1F4, 0x190, 0);
        func_80105724(actor, -0x64, 0x1F4, 0x190, 0);
        func_80105724(actor, 0x64, 0x1F4, 0x190, 0);
    }
    if ((s8) M2C_FIELD(actor, u8 *, 0xC) == 0x5A) {
        func_80105C28(actor, 0, 0x1F4, 0x258);
    }
    if ((s8) M2C_FIELD(actor, u8 *, 0xC) == 0x64) {
        M2C_FIELD(actor, u8 *, 0xC) = 0x32U;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xA00000);
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0xA0000);
}

/* Action 5, step 2: for 50 frames keeps moving z by 160 and spawns three sparks of variant 0 on odd frames. */
void func_8010262C(u8 *actor) {
    u8 count;

    count = M2C_FIELD(actor, u8 *, 0xC) - 1;
    M2C_FIELD(actor, u8 *, 0xC) = count;
    if ((count << 0x18) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xA00000);
    if (M2C_FIELD(actor, u8 *, 0xC) & 1) {
        func_80105724(actor, 0, 0x1F4, 0x12C, 0);
        func_80105724(actor, -0x64, 0x1F4, 0x12C, 0);
        func_80105724(actor, 0x64, 0x1F4, 0x12C, 0);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801026E0(void) {
}

extern void (*D_801074F4[])(u8 *);
M2C_UNK Vec_fixed_to_short(u8 *, u8 *);

/* Action 5: runs the step, every fourth frame spawns two rising sparks to either side, then copies the
   angles to the rotation and rounds the position. */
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

/* Action 6: bobs y about 0 on a sine wave (50 units either way, one wave in 64 frames). */
void func_801027A8(void *actor) {
    u8 phase;

    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, u8 *, 0xC) = 0U;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    } else {
        phase = M2C_FIELD(actor, u8 *, 0xC) + 1;
        M2C_FIELD(actor, u8 *, 0xC) = phase;
        M2C_FIELD(actor, s32 *, 0x20) = (s32) (rsin((s32) (phase << 0x18) >> 0x12) * 0x320);
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

extern s32 (*D_80107504[])();

/* Mode 1 of actor kind 0x0A (routine 4): runs the action of byte 9, steps the pose and builds the model
   with all three angles. */
void func_80102830(u8 *actor) {
    D_80107504[M2C_FIELD(actor, u8 *, 9)]();
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

void func_80101FD8(u8 *work);
void func_80102830(u8 *work);

/* Entry of actor kind 0x0A (routine 4): init while byte 8 is 0, otherwise the play routine. */
void Actor0A_r4_main(u8 *actor) {
    if (actor[0x8] == 0) {
        func_80101FD8(actor);
    } else {
        func_80102830(actor);
    }
}

extern void Actor27_r4_play(u8 *work);

/* Mode 0 of actor kind 0x27 (routine 4): clears the three angles, sets scale 1.0 and grey colour, goes to
   mode 1 and runs it at once. */
void Actor27_r4_init(u8 *actor) {
    *(s16 *) (actor + 0x58) = 0;
    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x56) = 0;
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x42100200;
    actor[8]++;
    Actor27_r4_play(actor);
}

/* Loads the model again, with animation 0, when the wanted variant (byte 0xC) differs from the one last
   loaded (byte 0xD). Something else writes byte 0xC. */
void Actor27_r4_play(u8 *actor) {
    void Obj_model_set(s32, s32);
    void Obj_anim_set(void *, s32, s32);

    if (*(s8 *)(actor + 0xC) != *(s8 *)(actor + 0xD)) {
        Obj_model_set((s32)actor, (s32)(actor + 0xC));
        Obj_anim_set(actor, 0, 0);
    }
    actor[0xD] = actor[0xC];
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

/* Mode 2: gives the actor's slot back. */
void Actor27_r4_free(void) {
    Actor_free();
}

M2C_UNK Obj_anim_step_pose(void *);
M2C_UNK Obj_model_build_rot(void *);
extern s32 (*Actor27_r4_mode_tbl[])();

/* Entry of actor kind 0x27 (routine 4): runs the mode routine, rounds the position, steps the pose and
   builds the model. */
void Actor27_r4_main(void *actor) {
    Actor27_r4_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

extern u8 *D_801075F0[];

extern ScriptState D_8010A5F8;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Starts script `index` of the first texture animation (model part 0x10): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void func_801029F4(u8 *actor, s32 index) {
    s32 value;

    D_8010A5F8.entry = D_801075F0[index];
    D_8010A5F8.frame = 0;
    value = Uv_cell_offset(*D_8010A5F8.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107614[];

extern ScriptState D_8010A600;

/* Starts script `index` of the second texture animation (model part 0x12): each entry is a cell number and a frame
   count. Shows the first cell at once. */
void func_80102A68(u8 *actor, s32 index) {
    s32 value;

    D_8010A600.entry = D_80107614[index];
    D_8010A600.frame = 0;
    value = Uv_cell_offset(*D_8010A600.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

/* Steps the two texture animations (model parts 0x10 and 0x12). An entry is four bytes: a cell and the frames to
   stay on it. When they are over the next entry's cell is shown. A count of 0 stays for good; a negative count
   goes back that many entries, without showing the cell gone back to.
   It is typed s32 without a return because a caller passes its result on. */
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
/* Every frame: takes the next entry of each of two cue lists when the scene reaches its shot and part
   (u16 at Scene_work+8) and part time, sets that face script and then steps both scripts. 0xFF ends a list. */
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

/* Init: sets the model, animation 16, scale 1.0 and grey colour, points the two face cue lists at their
   start, sets heading 0x800 and goes to mode 1. */
void func_80102D54(u8 *actor) {
    Obj_model_set((s32)actor, 0);
    Obj_anim_set(actor, 0x10, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x42100200;
    D_8010A608 = &D_80107644;
    D_8010A60C = &D_80107688;
    M2C_FIELD(actor, s16 *, 0x56) = 0x800;
    M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
}

/* Action 0, step 0: starts animation 16 and clears the counter at 0xB. */
void func_80102DDC(void *actor) {
    Obj_anim_set(actor, 0x10, 0);
    M2C_FIELD(actor, s8 *, 0xB) = 0;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Action 0, step 1: moves y down by 2.2 a frame and counts the frames that show pose 0x1B; at 4 starts
   animation 17 and goes on. */
void func_80102E1C(void *actor) {
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0x23333);
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x1B) {
        M2C_FIELD(actor, u8 *, 0xB) = (u8) (M2C_FIELD(actor, u8 *, 0xB) + 1);
    }
    if (M2C_FIELD(actor, u8 *, 0xB) == 4) {
        Obj_anim_set(actor, 0x11, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 0, step 2: waits for pose 7. */
void func_80102EA4(void *actor) {
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x7) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 0, step 3: moves y down by 3 a frame until pose 0x11 shows. */
void func_80102ED4(void *actor) {
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0x30000);
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x11) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80102F14(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void func_80102F1C(u8 *work) {
    D_801076FC[work[0xa]](work);
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 18; after that does nothing. */
void func_80102F58(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 18, 0);
        actor[0xA]++;
    }
}

/* Starts animation 19 once and lets it run. */
void func_80102FA4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 19, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 20; after that does nothing. */
void func_80102FF0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 20, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 21; after that does nothing. */
void func_8010303C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 22; after that does nothing. */
void func_80103088(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 23; after that does nothing. */
void func_801030D4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 24; after that does nothing. */
void func_80103120(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 25; after that does nothing. */
void func_8010316C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 25, 0);
        actor[0xA]++;
    }
}

/* Action 9, step 0: starts animation 26 and clears the counter at 0xC. */
void func_801031B8(void *actor) {
    Obj_anim_set(actor, 0x1a, 0);
    M2C_FIELD(actor, s8 *, 0xc) = 0;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Action 9, step 1: counts frames until pose 0x10 shows. */
void func_801031F8(void *actor) {
    M2C_FIELD(actor, u8 *, 0xC) = (u8) (M2C_FIELD(actor, u8 *, 0xC) + 1);
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x10) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 9, step 2: moves z by 38.5 a frame until pose 0x18 shows. */
void func_80103230(void *actor) {
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0x268000);
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x18) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103274(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void func_8010327C(u8 *work) {
    D_80107710[work[0xa]](work);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
extern s32 (*D_80107720[])();

/* Play: runs the action of byte 9. Unless byte 0xD is set, then rounds the position and steps the
   animation. */
void func_801032B8(u8 *actor) {
    D_80107720[M2C_FIELD(actor, u8 *, 9)]();
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
}

void func_80102D54(u8 *work);
void func_801032B8(u8 *work);

/* Entry of actor kind 0x0A (routine 4): init while byte 8 is 0, otherwise the play routine. */
void func_80103320(u8 *actor) {
    if (actor[0x8] == 0) {
        func_80102D54(actor);
    } else {
        func_801032B8(actor);
    }
}

M2C_UNK func_80102C44(u8 *);

/* Entry of big actor kind 0x05 (routine 4): for variant 0 only, runs init or play and then the face cues. */
void Big_actor05_r4_main(u8 *actor) {
    if (M2C_FIELD(actor, u8 *, 3) == 0) {
        func_80103320(actor);
        func_80102C44(actor);
    }
}

extern u8 *D_8010781C[];

extern ScriptState D_8010A610;

/* Starts face script `index` of the first track (model part pair 0x110010) and shows its first cell. */
void func_801033A4(u8 *actor, s32 index) {
    s32 cell;

    D_8010A610.entry = D_8010781C[index];
    D_8010A610.frame = 0;
    cell = Uv_cell_offset(*D_8010A610.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, cell);
}

extern u8 *D_80107844[];

extern ScriptState D_8010A618;

/* Starts face script `index` of the second track (model part pair 0x130012) and shows its first cell. */
void func_80103418(u8 *actor, s32 index) {
    s32 cell;

    D_8010A618.entry = D_80107844[index];
    D_8010A618.frame = 0;
    cell = Uv_cell_offset(*D_8010A618.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, cell);
}

/* Steps the actor's two looping face scripts. An entry is four bytes: a cell number and the number of
   frames to hold it. A hold of zero or less means "go back that many entries". When the hold runs out the
   script moves to the next entry and copies its cell to the model (one part pair per script).
   It is typed s32 without a return because the file's callers pass its result on. */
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
/* Every frame: takes the next entry of each of two cue lists when the scene reaches its shot and part
   (u16 at Scene_work+8) and part time, sets that face script and then steps both scripts. 0xFF ends a list. */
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

/* Init: sets the model, scale 1.0 and grey colour, writes -1 to bytes 0x143 and 0x147 (unknown, perhaps
   hides two model parts), points the two face cue lists at their start and goes to mode 1. */
M2C_UNK func_80103704(actor)
    u8 *actor;
{
    ((void (*)(s32, s32, s32))Obj_model_set)((s32)actor, 0, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s8 *)(actor + 0x143) = *(s8 *)(actor + 0x147) = -1;
    D_8010A620 = &D_80107868;
    D_8010A624 = &D_801078D0;
    actor[8]++;
}

/* On the first step starts animation 1; after that does nothing. */
void func_80103788(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Starts animation 7 with a count of 90. No code was found that reads the step table holding this and the
   two routines after it, so they seem never to run. */
void func_801037D4(void *actor) {
    Obj_anim_set(actor, 7, 0);
    M2C_FIELD(actor, s8 *, 0xC) = 0x5A;
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Counts 0xC down until pose 0x1C shows. In the same step table as the routine before; seems unused. */
void func_80103818(void *actor) {
    M2C_FIELD(actor, u8 *, 0xC) = (u8) (M2C_FIELD(actor, u8 *, 0xC) - 1);
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x1C) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Counts 0xC down and at zero adds 1 to the mode of the object whose address is at 0x44. In the same step
   table; seems unused, and 0x44 is not set up as a pointer here. */
void func_80103850(void *actor) {
    u8 count;
    void *other;

    count = M2C_FIELD(actor, u8 *, 0xC) - 1;
    M2C_FIELD(actor, u8 *, 0xC) = count;
    if ((count << 0x18) == 0) {
        other = M2C_FIELD(actor, void **, 0x44);
        M2C_FIELD(other, u8 *, 8) = (u8) (M2C_FIELD(other, u8 *, 8) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010388C(void) {
}

/* On the first step starts animation 7; after that does nothing. */
void func_80103894(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

/* Action 3, step 0: when the animation is at pose 0 starts animation 2. */
void func_801038E0(void *actor) {
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0) {
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 3, step 1: at pose 0x22 starts animation 4. */
void func_80103934(void *actor) {
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x22) {
        Obj_anim_set(actor, 0x4, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103988(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void func_80103990(u8 *work) {
    D_80107994[work[0xa]](work);
}

/* Action 4, step 0: when the animation is at pose 0 starts animation 3. */
void func_801039CC(void *actor) {
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0) {
        Obj_anim_set(actor, 3, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 4, step 1: when the animation is at pose 0 starts animation 1. */
void func_80103A20(void *actor) {
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0) {
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103A74(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void func_80103A7C(u8 *work) {
    D_801079A0[work[0xa]](work);
}

/* On the first step starts animation 5; after that does nothing. */
void func_80103AB8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void func_80103B04(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void func_80103B50(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 8; after that does nothing. */
void func_80103B9C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        actor[0xA]++;
    }
}

/* Action 9, step 0: starts animation 9. */
void func_80103BE8(void *actor) {
    Obj_anim_set(actor, 0x9, 0);
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Action 9, step 1: waits for pose 0x12. */
void func_80103C28(void *actor) {
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x12) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 9, step 2: moves z by 44 a frame until pose 0x17 shows. */
void func_80103C58(void *actor) {
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0x2c0000);
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x17) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103C98(void) {
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void func_80103CA0(u8 *work) {
    D_801079AC[work[0xa]](work);
}

/* Runs the routine for the action byte. */
void func_80103CDC(u8 *obj) {
    D_801079BC[obj[0x9]](obj);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
M2C_UNK func_801035F4(u8 *);
M2C_UNK func_80103704();
M2C_UNK func_80103D8C(u8 *);

/* Entry of big actor kind 0x06 (routine 4): init on the first call, then every call the action of byte 9,
   position and animation unless byte 0xC is set, the face cues, and the angle of the scene's slot 4 actor. */
void Big_actor06_r4_main(u8 *actor) {
    if (M2C_FIELD(actor, u8 *, 8) == 0) {
        func_80103704();
    }
    func_80103CDC(actor);
    if (M2C_FIELD(actor, s8 *, 0xC) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
    func_801035F4(actor);
    func_80103D8C(actor);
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

/* Writes to the actor in scene slot 4: its z angle from this actor's animation number and pose frame, and
   its wanted variant (byte 0xC): 1, or 0 late in animations 7 and 9. */
M2C_UNK func_80103D8C(u8 *work) {
    Actor_80103D8C *actor = (Actor_80103D8C *)work;
    Part_80103D8C *held = D_800C4C7C;
    s16 *table;
    s32 angle;
    u8 frame;

    held->shown = 1;
    switch (actor->anim) {
    case 0:
        break;
    case 1:
        table = D_801079E4;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 2:
        table = D_801079E4;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 3:
        table = D_801079E4;
        angle = table[*actor->animFrame];
        held->angle = -angle;
        break;
    case 4:
        table = D_80107A26;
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
        table = D_80107A6C;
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
void func_80103F08(u8 *actor) {
    ((void (*)(s32, s32, s32))Obj_model_set)((s32)actor, 0, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[8]++;
}

/* Action 0: plays animation 1 for 30 frames, then goes to action 1. */
void func_80103F5C(u8 *actor) {
    u8 count;

    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, u8 *, 0xC) = 0U;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    } else {
        count = M2C_FIELD(actor, u8 *, 0xC) + 1;
        M2C_FIELD(actor, u8 *, 0xC) = count;
        if ((s8) count == 0x1E) {
            M2C_FIELD(actor, s8 *, 9) = 1;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
        Obj_anim_step(actor);
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

/* Action 1: plays animation 2 until pose 0x47 shows, then goes back to action 0. */
void func_80103FEC(u8 *actor) {
    u8 *pos;

    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        goto block_4;
    }
    Obj_anim_step(actor);
    pos = actor + 0x1C;
    if (*M2C_FIELD(actor, u8 **, 0x98) == 0x47) {
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = 0U;
block_4:
        pos = actor + 0x1C;
    }
    Vec_fixed_to_short(pos, actor + 0x14);
}

/* Action 2: starts animation 3 and keeps playing it. */
void func_80104070(u8 *actor) {
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 3, 0);
        M2C_FIELD(actor, s8 *, 0xC) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step(actor);
}

/* Runs the routine for the action byte. */
void func_801040D8(u8 *obj) {
    D_80107AAC[obj[0x9]](obj);
}

void func_80103F08(u8 *work);

/* Entry of actor kind 0x0A (routine 4): init while byte 8 is 0, otherwise the play routine. */
void func_80104114(u8 *actor) {
    if (actor[0x8] == 0) {
        func_80103F08(actor);
    } else {
        func_801040D8(actor);
    }
}

/* Entry of big actor kind 0x07 (routine 4): runs init or play, for variant 0 only. */
void Big_actor07_r4_main(u8 *actor) {
    if (M2C_FIELD(actor, u8 *, 3) == 0) {
        func_80104114(actor);
    }
}

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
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

/* Mode 0 of an emitter's piece: makes it visible, moves to mode 1 and runs mode 1 once. */
void func_80104210(void *record) {
    u8 *piece = record;

    piece[0] |= 2;
    piece[8]++;
    ((void (*)(void *))func_80104184)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_80104244(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void func_80104264(u8 *obj) {
    D_80107AB8[obj[0x8]](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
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

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(u8 *effect) {
    if (effect[0x3] == 1) {
        func_80104264(effect);
    } else if (effect[0x8] != 2) {
        func_801042A0(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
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
/* Init of effect kind 0x01: sets up 8 of the 10 sprite slots (each on, a cell 1 or 2, a depth from 80 to
   -150, a half size and a colour) and goes to mode 1. */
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

/* While byte 0xD is set, draws the sprites in use as semi-transparent squares. Each lies on the line from
   the screen centre through the point at 0x1C, at depth/100 of the distance (negative is the far side). */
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

/* Entry of effect kind 0x01: a row of sprites around a screen point, like a lens flare. Does nothing
   while byte 0xD is 0. */
void Effect01_main(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) != 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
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

/* A piece that circles its parent effect: angle and radius are stepped each frame (the radius speed keeps
 * falling), and it is freed when the radius goes below 0. The circle is turned to the stored heading. */
void func_801048C0(u8 *piece) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    s32 angle;
    s32 turn;
    s32 heading;

    *(s32 *)(piece + 0x34) += 0x8000;
    *(s32 *)(piece + 0x38) -= 0x147A;
    *(s16 *)(piece + 0x2E) += *(s32 *)(piece + 0x38) >> 16;
    turn = *(s16 *)(piece + 0x36);
    angle = (*(u16 *)(piece + 0x2C) + turn) & 0xFFF;
    *(s16 *)(piece + 0x2C) = angle;
    if (*(s16 *)(piece + 0x2E) < 0) {
        Effect_free(piece);
        return;
    }
    offset.x = (rcos(angle) * *(s16 *)(piece + 0x2E)) >> 12;
    offset.y = (rsin(*(s16 *)(piece + 0x2C)) * *(s16 *)(piece + 0x2E)) >> 12;
    offset.z = 0;
    matrix[1] = 0;
    matrix[3] = 0;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[2] = 0x1000;
    matrix[4] = 0x1000;
    heading = *(s16 *)(piece + 0x30);
    matrix[0] = 0x1000;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, &offset, &turned);
    *(s16 *)(piece + 0x1C) = *(s16 *)(*(u8 **)(piece + 0x28) + 0x1C) + turned.x;
    *(s16 *)(piece + 0x1E) = *(s16 *)(*(u8 **)(piece + 0x28) + 0x1E) + turned.y;
    *(s16 *)(piece + 0x20) = *(s16 *)(*(u8 **)(piece + 0x28) + 0x20) + turned.z;
}

typedef struct { u8 flags, pad1[7], step; } Actor_80117CCC;
#define actor ((Actor_80117CCC *)arg)
/* A spawned piece: marks it drawn on its first frame, then moves it around its parent. */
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
/* First frame of the variant 0 glow: drawn, texture page by stage, grey, start values for the pieces it will
 * throw; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
M2C_UNK func_80104A4C(glow)
    u8 *glow;
{
    glow[0xE] = 0;
    glow[0] |= 2;
    if (Game_stage_no == 0x16) {
        *(s32 *)(glow + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(glow + 0x14) = 0x3C880026;
    }
    *(s32 *)(glow + 0x18) = 0x2E808080;
    *(s32 *)(glow + 0x38) = 0xA0000;
    *(s16 *)(glow + 0x26) = 0;
    *(s32 *)(glow + 0x34) = 0;
    *(s32 *)(glow + 0x3C) = 0xFFFF0000;
    glow[8]++;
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
/* Each frame the glow sits at its offset from the parent, turned to the parent's heading; it grows up to 0x90
 * and cycles four pictures. Every 4th frame it spawns one circling piece at a random angle and radius. */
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

/* Variant 0. The glow (byte 0xD is 0) is set up in mode 0 and run at once; a piece it spawned is moved. */
void func_80104CCC(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
            func_80104A4C();
        }
        func_80104AB8(effect);
        return;
    }
    func_80104A04(effect);
}

/* Second overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and moves to the next step. */
/* First frame of the variant 1 glow: drawn, texture page by stage, grey; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
M2C_UNK func_80104D30(glow)
    u8 *glow;
{
    glow[0] |= 2;
    if (Game_stage_no == 0x16) {
        *(s32 *)(glow + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(glow + 0x14) = 0x3C880026;
    }
    *(s32 *)(glow + 0x18) = 0x2E808080;
    *(s16 *)(glow + 0x26) = 0;
    glow[8]++;
}

#include "stage_glow_frame.h"
extern GlowFrame D_80107AD4[];

/* A glow that rides on its parent at a fixed offset turned to the parent's heading; its picture (texture
 * corner and size) cycles through four frames of a table. */
void func_80104D88(u8 *glow) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    s16 heading;

    parent = *(u8 **)(glow + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(glow + 0x2C);
    offset.y = *(s16 *)(glow + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(glow + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(glow + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(glow + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(glow + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    (*(u16 *)(glow + 0x26))++;
    if (*(u16 *)(glow + 0x26) == 4) {
        *(u16 *)(glow + 0x26) = 0;
    }
    glow[0x22] = D_80107AD4[*(u16 *)(glow + 0x26)].u;
    glow[0x23] = D_80107AD4[*(u16 *)(glow + 0x26)].v;
    *(s16 *)(glow + 0x24) = D_80107AD4[*(u16 *)(glow + 0x26)].size;
}

M2C_UNK func_80104D30();
void func_80104D88(u8 *work);

/* Variant 1: sets the glow up in mode 0 and runs it each frame; does nothing when byte 0xD is set. */
void func_80104EC8(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
            func_80104D30();
        }
        func_80104D88(effect);
    }
}

extern s32 D_80107AE4[];

/* Each frame takes the next colour from the table and grows by 16, up to 288; frees itself on the 8th. */
void func_80104F1C(s8 *flash) {
    flash[0xF]++;
    if (flash[0xF] == 8) {
        Effect_free(flash);
    } else {
        *(s32 *)(flash + 0x18) = D_80107AE4[flash[0xF]];
        *(u16 *)(flash + 0x24) += 0x10;
        if (*(u16 *)(flash + 0x24) > 0x120) {
            *(u16 *)(flash + 0x24) = 0x120;
        }
    }
}

typedef struct { u8 flags, pad1[7], step; } Actor_80118264;
#define actor ((Actor_80118264 *)arg)
/* A spawned piece: marks it drawn on its first frame, then moves it around its parent. */
M2C_UNK func_80104F9C(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_80104F1C)(actor);
}
#undef actor

/* Goes to the next mode. */
M2C_UNK func_80104FE4(effect)
u8 *effect;
{
    effect[8]++;
}

/* Spawns two variant 2 pieces (sizes 0x90 and 0x24) at the stored offset from the parent, turned to the
 * parent's heading, in the stage's texture page. Does not free the emitter here. */
void func_80104FF8(u8 *emitter) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;

    parent = *(u8 **)(emitter + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(emitter + 0x2C);
    offset.y = *(s16 *)(emitter + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(emitter + 0x30);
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

/* Variant 0. The glow (byte 0xD is 0) is set up in mode 0 and run at once; a piece it spawned is moved. */
void func_801051EC(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        if (M2C_FIELD(effect, u8 *, 8) == 0) {
            func_80104FE4();
        }
        func_80104FF8(effect);
        return;
    }
    func_80104F9C(effect);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80105250(void) {
}

void func_80105250(void);

/* Variant 3: a spawned piece (byte 0xD set) runs the same flash routine as variant 2; the emitter does nothing. */
void func_80105258(void *effect) {
    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        func_80105250();
        return;
    }
    func_80104F9C(effect);
}

extern s32 (*D_80107B04[])();

/* Entry: frees the effect in mode 2, else runs the routine for its variant. */
void Effect06_main(void *effect) {
    if (M2C_FIELD(effect, u8 *, 8) == 2) {
        Effect_free(effect);
        return;
    }
    D_80107B04[M2C_FIELD(effect, u8 *, 3)]();
}

/* Starts an effect of kind 6 and the given variant, tied to `owner` at an
   offset from it. Returns the effect, or NULL when none is free. */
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

/* Effect 0x07, variant 0: a sprite set at height 0 that rises 1 and grows 6 a frame while its grey fades;
   it lasts 96 to 126 frames. */
void func_80105380(u8 *effect) {
    s16 left;
    s32 level;

    if (effect[8] == 0) {
        *(s32 *)(effect + 0x14) = 0x3D08002E;
        effect[0x22] = 0x40;
        effect[0x23] = 0;
        *(s16 *)(effect + 0x24) = 0x40;
        effect[0] |= 2;
        *(s16 *)(effect + 0x26) = ((rand() & 0xF) + 0x30) << 8;
        *(s16 *)(effect + 0x1E) = 0;
        effect[8]++;
    }
    left = *(u16 *)(effect + 0x26);
    left -= 0x80;
    if ((s16)left == 0) {
        Effect_free(effect);
    } else {
        level = (s16)left >> 8;
        *(s32 *)(effect + 0x18) = (((level << 8) + level) << 8) + level | 0x2E000000;
        *(u16 *)(effect + 0x1E) -= 1;
        *(u16 *)(effect + 0x24) += 6;
        *(u16 *)(effect + 0x26) = left;
    }
}

/* Effect 0x07, variant 1: a sprite that rises 8 and grows 8 a frame while its grey fades; it lasts 64 to
   94 frames. */
void func_80105464(u8 *effect) {
    s16 level;
    s32 shade;

    if (effect[8] == 0) {
        *(s32 *)(effect + 0x14) = 0x3D48004E;
        effect[0] |= 2;
        effect[0x22] = ((rand() & 3) << 5) + 0x20;
        effect[0x23] = 0;
        *(s16 *)(effect + 0x24) = 0x10;
        *(u16 *)(effect + 0x26) = ((rand() & 0xF) + 0x20) << 8;
        effect[8]++;
    }
    level = *(u16 *)(effect + 0x26);
    level -= 0x80;
    *(u16 *)(effect + 0x24) += 8;
    *(u16 *)(effect + 0x1E) -= 8;
    if (level == 0) {
        Effect_free(effect);
    } else {
        *(u16 *)(effect + 0x26) = level;
        shade = level >> 8;
        *(s32 *)(effect + 0x18) = (shade * 0x10101) | 0x2E000000;
    }
}

/* Effect 0x07, variant 2: stays at an offset (0x2C to 0x34) from the object at 0x28, until something sets
   its mode to 2. */
void func_8010554C(u8 *effect) {
    u8 *owner;

    if (effect[8] == 0) {
        *(s16 *)(effect + 0x24) = 0x64;
        *(s32 *)(effect + 0x14) = 0x3C80000F;
        effect[0x23] = 0xA0;
        effect[0x22] = 0;
        *(s32 *)(effect + 0x18) = 0x2E808080;
        effect[0] |= 2;
        effect[8]++;
    }
    if (effect[8] == 2) {
        Effect_free(effect);
    } else {
        owner = *(u8 **)(effect + 0x28);
        *(s16 *)(effect + 0x1C) = (*(s32 *)(owner + 0x1C) >> 16) + *(s32 *)(effect + 0x2C);
        *(s16 *)(effect + 0x1E) = (*(s32 *)(owner + 0x20) >> 16) + *(s32 *)(effect + 0x30);
        *(s16 *)(effect + 0x20) = (*(s32 *)(owner + 0x24) >> 16) + *(s32 *)(effect + 0x34);
    }
}

typedef struct { u8 kind; u8 pad1[3]; u16 x, y, width, height; } Burst80105618;
extern Burst80105618 D_80107B14[];
void func_8010592C(Burst80105618 *burst);
/* Effect 0x07, variant 3: 0x1E is both its screen y and the frames left, so it rises 1 a frame. Draws four
   layers (four texture cells, same offset) as screen quads. */
void func_80105618(u8 *effect) {
    Burst80105618 burst;
    s32 i;
    Burst80105618 *rec;

    if ((s16)--*(u16 *)(effect + 0x1E) <= 0) {
        Effect_free(effect);
    } else {
        rec = D_80107B14;
        for (i = 0; i < 4; rec++, i++) {
            burst.kind = rec->kind;
            burst.x = *(u16 *)(effect + 0x1C) + rec->x;
            burst.y = *(u16 *)(effect + 0x1E) + rec->y;
            burst.width = rec->width;
            burst.height = rec->height;
            func_8010592C(&burst);
        }
    }
}

/* Runs the routine for the variant byte. */
void Effect07_main(u8 *obj) {
    D_80107B44[obj[0x3]](obj);
}

/* Spawns an effect of kind 0x07, variant `variant`, at (x, y, z) turned by the owner's heading and added
   to its position, with x and z jittered by 0 to 0x7F. With no owner, (x, y, z) is the position.
   Returns the effect or 0. */
M2C_UNK func_80105724(owner, x, y, z, variant)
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
        effect[0] = 1;
        effect[2] = 7;
        effect[3] = variant;
        effect[0xC] = 7;
        effect[0xD] = 0;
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
            *(s16 *)(effect + 0x1C) = turned.x + base;
            base = *(s16 *)(owner + 0x22);
            *(s16 *)(effect + 0x1E) = turned.y + base;
            base = *(s16 *)(owner + 0x26);
            *(s16 *)(effect + 0x20) = turned.z + base;
        } else {
            *(s16 *)(effect + 0x1C) = x;
            *(s16 *)(effect + 0x1E) = y;
            *(s16 *)(effect + 0x20) = z;
        }
        return (M2C_UNK)effect;
    }
    return 0;
}

/* Spawns an effect of kind 0x07, variant 2: a sprite that stays at the owner's position plus
   (x, y, z). Returns the effect or 0. */
M2C_UNK func_80105884(u8 *owner, M2C_UNK x, M2C_UNK y, M2C_UNK z) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 7;
        effect[3] = 2;
        effect[0xC] = 7;
        *(u8 **)(effect + 0x28) = owner;
        *(s32 *)(effect + 0x2C) = (s16)x;
        *(s32 *)(effect + 0x30) = (s16)y;
        *(s32 *)(effect + 0x34) = (s16)z;
        effect[6] |= 0x20;
    }
    return (M2C_UNK)effect;
}

/* Queues one semi-transparent screen quad centred at the record's x, y, using texture cell `kind`.
   The record's height field is used across and its width field down. */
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

/* Takes an effect slot of kind 0x07, variant 3, at screen x, y; also stores a third value at 0x26, which
   variant 3 does not read. No caller or table reaches this. */
void func_80105A48(s16 x, s16 y, s16 value) {
    void *effect;

    effect = Effect_alloc();
    if (effect != NULL) {
        M2C_FIELD(effect, s8 *, 0) = 1;
        M2C_FIELD(effect, s8 *, 2) = 7;
        M2C_FIELD(effect, s8 *, 3) = 3;
        M2C_FIELD(effect, s8 *, 0xC) = 7;
        M2C_FIELD(effect, s16 *, 0x1C) = x;
        M2C_FIELD(effect, s16 *, 0x1E) = y;
        M2C_FIELD(effect, s16 *, 0x26) = value;
    }
}

#include "stage_matrix_words.h"

/* A model at 1/8 scale thrown up and away: mode 0 sets model, angles and up speed. Each frame it turns,
   moves by -0x17 in x and -0x34 in z, falls under gravity and queues a floor shadow. Nothing here frees
   it. */
void Small_obj0D_main(u8 *work) {
    void ScaleMatrix(void *, void *);
    void Shadow_queue_pos(u8 *, s32, s32, s32);
    void func_8007BE08(s32, void *);
    EffectVecL scale;
    EffectVecS unused;
    MatrixWords matrix;
    MatrixWords spare[2];
    u8 variant[8];
    s32 speed_y;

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
    speed_y = *(s32 *)(work + 0x44) + 0x53A0;
    *(s32 *)(work + 0x44) = speed_y;
    *(u16 *)(work + 0x38) -= 0x17;
    *(u16 *)(work + 0x3A) += speed_y >> 16;
    *(u16 *)(work + 0x3C) -= 0x34;
    *(u16 *)(work + 0xE) += 0x40;
    *(u16 *)(work + 0x10) -= 0x28;
    Shadow_queue_pos(work + 0x38, 0x1F4, 0x200, 0);
}

u8 *Small_obj_alloc(void);

/* Spawns a small object of kind 0x0D at an offset (x, y, z) from the owner, turned by the owner's heading,
   with colour word 0x808080. */
void func_80105C28(u8 *owner, M2C_UNK x, M2C_UNK y, M2C_UNK z) {
    s32 matrix[8];
    s32 heading;
    s32 delta0;
    s32 delta1;
    s32 delta2;
    EffectVecS offset;
    u8 *object = Small_obj_alloc();

    if (object != NULL) {
        object[0] = 1;
        object[2] = 0xD;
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
        heading = *(s16 *)(owner + 0x56);
        matrix[0] = 0x1000;
        RotMatrixY(heading, matrix);
        ApplyMatrixSV(matrix, &offset, (EffectVecS *)(object + 0x38));
        delta0 = *(s16 *)(owner + 0x1E);
        *(u16 *)(object + 0x38) += delta0;
        delta1 = *(s16 *)(owner + 0x22);
        *(u16 *)(object + 0x3A) += delta1;
        delta2 = *(s16 *)(owner + 0x26);
        *(u16 *)(object + 0x3C) += delta2;
        *(s32 *)(object + 0x40) = 0x808080;
    }
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_80107D0C[];

/* Starts the palette animation for this variant and goes to mode 1. */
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

/* Advances the palette animation after its delay, closes itself at the end, and writes the colours. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80106054(work)) {
        Close_EVE_WORK(work);
    }
    func_80105E60((PaletteAnim *)work);
}

extern PaletteTarget D_80107D78[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_80105E60(PaletteAnim *anim) {
    s32 first = D_80107D78[anim->kind].first;
    u16 blend = D_80107D78[anim->kind].blend;
    s32 count = D_80107D78[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. Returns -1 when
 * the last step (next = -1) has run its full time. */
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
/* Spawns five event works of kind 6, variants 0 to 4, each with a model looked up from a list of ten ids
   (the second five when the stage number is not 2) and with this work's 0x20 flag, then closes itself.
   Old-style definition: the caller in this file passes its own argument straight through and is recorded
   as calling this with none. */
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

/* Variant 0: moves the texture u of quad list entry 4 through four 64-wide columns, 8 frames each. */
void func_80106200(u8 *work) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    Model_quads_get(model, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(corner, model[2], 0);
    offset = (++work[0xC] & 0x18) << 3;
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

/* Variant 1: runs a 14-step strip of {cell, hold} and sets the left and right u of the first quad of list
   entry 4 to the 48-wide cell. */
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

/* Variant 2: a 5-step strip on list entry 5, drawn mirrored. It takes the hold from its own table but the
   cell from the 14-step table of variant 1, which looks like a slip in the original game. */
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

/* Variant 3: a 9-step strip on list entry 6. Like variant 2 it takes the hold from its own table but the
   cell from the 14-step table of variant 1. */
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

/* Variant 4: a 12-step animation. The cell picks a 40x40 square in a sheet 6 wide; rewrites the texture
   corners of the first two quads of list entry 7. */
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

/* Entry of event work kind 0x06: while byte 0xF is 0 it spawns five copies of itself and closes; a copy
   (0xF is 1) animates a texture by its variant (byte 3). */
void Eve_work06_main(void *work) {
    if (M2C_FIELD(work, s8 *, 0xF) == 0) {
        func_80106108();
        return;
    }
    D_80107EA0[M2C_FIELD(work, u8 *, 3)]();
}

