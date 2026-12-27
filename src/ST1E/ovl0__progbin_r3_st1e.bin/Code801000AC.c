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
extern void (*Effect22_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];
extern u8 Player_weapon_right_no;

/* Points the scene system's scratchpad slots at this stage's tables. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
    Player_weapon_right_no = 0;
}

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
void func_8010028C(void);
void Bg_init();
void Obj_list_create();
void Area_look_load();
void func_8005DC10();
extern u8 Player_weapon_mode[];
extern void *D_80104190[];
extern void *D_80104238[];
extern void *D_8010426C[];
extern s32 D_801043B8[];

typedef struct { u8 x, y, w, h; void *data; } Picture_8010011C;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    s32 buffer;
    void *table;
} PictureSlot_8010011C;
typedef struct { u8 bytes[0x28]; } Lights_8010011C;
typedef struct { u8 bytes[8]; } Colour_8010011C;
extern Picture_8010011C Map_area_grids[];
extern Lights_8010011C D_80104288[];
extern Colour_8010011C D_801043A0[];
#define SLOT_8010011C ((PictureSlot_8010011C *)0x1F800040)

/* Sets the room up: its picture block, its map data and its lights. */
void Stage_area_enter(void) {
    s8 *room = &Game_area_no;
    s32 i = *room;
    Picture_8010011C *picture = &((Picture_8010011C *)0x80164004)[i];
    void *data;
    void *map;

    Bg_init(D_80104190[i]);
    SLOT_8010011C->w = Map_area_grids[i].w;
    SLOT_8010011C->h = Map_area_grids[i].h;
    SLOT_8010011C->x = picture->x;
    SLOT_8010011C->y = Map_area_grids[i].y;
    SLOT_8010011C->right = SLOT_8010011C->w + SLOT_8010011C->x;
    SLOT_8010011C->bottom = SLOT_8010011C->h + SLOT_8010011C->y;
    data = Map_area_grids[i].data;
    Player_weapon_mode[0] = 0;
    map = D_80104238[*room];
    SLOT_8010011C->buffer = 0x8015C000;
    SLOT_8010011C->data = data;
    SLOT_8010011C->table = D_8010426C[*room];
    Obj_list_create(map, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_801043A0[D_801043B8[*room]], &D_80104288[*room]);
    func_8005DC10(0);
    func_8010028C();
}
#undef SLOT_8010011C

extern s32 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010028C(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_8010440C[])(void *);
/* Run the current script step. */
void Stage_event_check(void) {
    D_8010440C[Game_story_phase][Game_area_no](&Sce_area_work);
}

void func_801002F0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_event_start(76);
        evp->x4++;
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

/* Requests sound sequence `index` of bank 30 and resets the playback state. */
void func_8010033C(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 30;
    Area_change_area_no = index;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Shows the scene's first actor at its start place and hides the other two. */
void func_801003A0(u8 *scene) {
    s32 mask = ~2;
    u8 *shown;
    u8 *hidden;

    if (*(s32 *)(scene + 0x10) == 0) {
        func_8010033C(3);
        shown = *(u8 **)(scene + 0x24);
        *(s32 *)(shown + 0x1C) = 0;
        *(s32 *)(shown + 0x20) = 0;
        *(s32 *)(shown + 0x24) = 0x6500000;
        shown[9] = 4;
        shown[0xA] = 0;
        shown[0] |= 2;
        hidden = *(u8 **)(scene + 0x28);
        hidden[0] &= mask;
        hidden = *(u8 **)(scene + 0x2C);
        hidden[0] &= mask;
    }
}

/* Scene timeline: shows the three actors with their first routines, then steps the second at frame 0xBA. */
void func_8010043C(u8 *work) {
    u8 *child;
    u8 *third;
    u8 *second;

    if (*(s32 *)(work + 0x10) == 0) {
        func_8010033C(1);
        child = *(u8 **)(work + 0x28);
        child[9] = 0;
        child[0xA] = 0;
        child[0] |= 2;
        child = *(u8 **)(work + 0x2C);
        child[9] = 0;
        child[0xA] = 0;
        child[0] |= 2;
        third = *(u8 **)(work + 0x30);
        third[9] = 2;
        third[0xA] = 0;
        third[0] |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0xBA) {
        second = *(u8 **)(work + 0x2C);
        second[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004F8(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2c);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100530(void *arg0) {
    void *temp_v0;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v0, s8 *, 9) = 2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        temp_v0_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v0_2, s8 *, 9) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100568(void *arg0) {
    u8 *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1 &= 0xFD;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_2, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 0xA) + 1);
    }
}

/* Shows one actor and starts another at step 0, then moves the first one on at
 * frame 140. */
void func_801005B0(u8 *event) {
    u8 *actor;

    if (*(s32 *)(event + 0x10) == 0) {
        actor = *(u8 **)(event + 0x2C);
        actor[0] |= 2;
        actor[9] = 0;
        actor[0xA] = 0;
        actor = *(u8 **)(event + 0x30);
        actor[9] = 2;
        actor[0xA] = 0;
    }
    if (*(s32 *)(event + 0x10) == 0x8C) {
        actor = *(u8 **)(event + 0x2C);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010061C(void *arg0) {
    u8 *temp_v1_2;
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xA) + 1);
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_2 &= 0xFD;
    }
}

/* Sets the three objects' states at the start and steps one of them later. */
void func_80100664(u8 *cue) {
    u8 *obj;
    u8 *last;

    if (*(s32 *)(cue + 0x10) == 0) {
        obj = *(u8 **)(cue + 0x2C);
        obj[9] = 1;
        obj[0xA] = 0;
        obj[0] |= 2;
        obj = *(u8 **)(cue + 0x28);
        obj[9] = 1;
        obj[0xA] = 0;
        last = *(u8 **)(cue + 0x30);
        last[9] = 2;
        last[0xA] = 0;
    }
    if (*(s32 *)(cue + 0x10) == 0xBE) {
        obj = *(u8 **)(cue + 0x28);
        obj[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801006E0(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xFF8D0000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFEE50000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0xCE4;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100720(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x23) {
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_3, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1_3, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100780(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2c);
        M2C_FIELD(temp_v1, s8 *, 9) = 3;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 1;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* On the first frame shows the cast and scatters eleven effects; later hides one. */
void func_801007B8(void *arg0) {
    void Obj_work_flag_change();
    u8 *Small_obj_alloc();
    u8 *actor = arg0;
    u8 *obj;
    s8 *other;
    u8 *effect;
    s32 i;

    if (*(s32 *)(actor + 0x10) == 0) {
        func_8010033C(2);
        obj = *(u8 **)(actor + 0x24);
        obj[9] = 1;
        *(s32 *)(obj + 0x1C) = 0xEC780000;
        obj[0xA] = 0;
        *(s32 *)(obj + 0x20) = 0xF98E0000;
        *(s32 *)(obj + 0x24) = 0;
        *(s16 *)(obj + 0x56) = 0;
        *(s8 *)obj |= 2;
        obj = *(u8 **)(actor + 0x30);
        *(s8 *)obj &= ~2;
        other = *(s8 **)(actor + 0x28);
        *other &= ~2;
        other = *(s8 **)(actor + 0x2C);
        *other &= ~2;
        for (i = 0; i < 0xB; i++) {
            effect = Small_obj_alloc();
            if (effect != NULL) {
                effect[0] = 1;
                effect[3] = i;
                effect[2] = 0x2A;
                effect[6] |= 0x20;
            }
        }
    }
    if (*(s32 *)(actor + 0x10) == 0xBD) {
        obj = *(u8 **)(actor + 0x24);
        obj[9] = 0;
        obj[0xA] = 0;
        Obj_work_flag_change(0x100, 0x80);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008F0(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;
    u8 *temp_v1_6;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x34);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x38);
        *temp_v1_2 |= 2;
        temp_v1_3 = M2C_FIELD(arg0, u8 **, 0x3C);
        *temp_v1_3 |= 2;
        temp_v1_4 = M2C_FIELD(arg0, u8 **, 0x40);
        *temp_v1_4 |= 2;
        temp_v1_5 = M2C_FIELD(arg0, u8 **, 0x48);
        *temp_v1_5 |= 2;
        temp_v1_6 = M2C_FIELD(arg0, u8 **, 0x4C);
        *temp_v1_6 |= 2;
    }
}

#include "stage_cue_80100998.h"
// Places the two cutscene models on the first frame and poses them at frame 0xD2.
void func_80100998(Scene_80100998 *scene) {
    Model_80100998 *model;

    if (scene->timer == 0) {
        model = scene->second;
        model->flags |= 2;
        model = scene->first;
        model->angle = 0x800;
        model->y = 0xF4480000;
        model->flags |= 2;
    }
    if (scene->timer == 0xD2) {
        model = scene->second;
        model->state = 1;
        model->step = 0;
        model = scene->first;
        model->state = 1;
        model->step = 0;
    }
}

/* Places the two parts when the scene starts and resets the first at tick 0x59. */
void func_80100A14(u8 *actor) {
    u8 *part;

    if (*(s32 *)(actor + 0x10) == 0) {
        part = *(u8 **)(actor + 0x44);
        *(s16 *)(part + 0x56) = 0x4B0;
        *(s32 *)(part + 0x1C) = 0xF1DC0000;
        part = *(u8 **)(actor + 0x24);
        part[9] = 2;
        *(s32 *)(part + 0x1C) = 0xFC180000;
        *(s32 *)(part + 0x20) = 0xE8900000;
        *(s32 *)(part + 0x24) = 0xD5080000;
        part[0xA] = 0;
        *(s16 *)(part + 0x56) = 0xF0A;
    }
    if (*(s32 *)(actor + 0x10) == 0x59) {
        part = *(u8 **)(actor + 0x24);
        part[9] = 0;
        part[0xA] = 0;
    }
}

/* First frame: hide the nine others and start the three speakers. */
void func_80100A90(u8 *scene) {
    u8 *person;
    u8 *last;

    if (*(s32 *)(scene + 0x10) == 0) {
        func_8010033C(1);
        **(s8 **)(scene + 0x34) &= ~2;
        **(s8 **)(scene + 0x38) &= ~2;
        **(s8 **)(scene + 0x3C) &= ~2;
        **(s8 **)(scene + 0x40) &= ~2;
        **(s8 **)(scene + 0x48) &= ~2;
        **(s8 **)(scene + 0x4C) &= ~2;
        **(s8 **)(scene + 0x44) &= ~2;
        **(s8 **)(scene + 0x50) &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        person = *(u8 **)(scene + 0x28);
        person[9] = 3;
        person[0xA] = 0;
        *(s32 *)(person + 0x1C) = -0x5F0000;
        person[0] |= 2;
        *(s32 *)(person + 0x20) = -0x5C0000;
        person = *(u8 **)(scene + 0x2C);
        person[9] = 1;
        person[0xA] = 0;
        person[0] |= 2;
        last = *(u8 **)(scene + 0x30);
        last[9] = 2;
        last[0xA] = 0;
        last[0] |= 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x78) {
        person = *(u8 **)(scene + 0x28);
        person[0xA] = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C2C(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2c);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C64(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xffb90000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xff9f0000;
    }
}

/* Scene script: starts two actors on frame 0 and turns their mouths on and off as they talk. */
void func_80100C9C(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        part = *(u8 **)(scene + 0x2C);
        part[9] = 5;
        part[0xA] = 0;
        part[0xD] = 1;
        part = *(u8 **)(scene + 0x30);
        part[9] = 3;
        part[0xA] = 0;
        part[0xD] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x3C) {
        part = *(u8 **)(scene + 0x2C);
        part[0xD] = 0;
        part = *(u8 **)(scene + 0x30);
        part[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x55) {
        part = *(u8 **)(scene + 0x2C);
        part[0xD] = 1;
        part = *(u8 **)(scene + 0x30);
        part[0xD] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x67) {
        part = *(u8 **)(scene + 0x30);
        part[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x69) {
        part = *(u8 **)(scene + 0x2C);
        part[0xD] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x71) {
        part = *(u8 **)(scene + 0x30);
        part[0xE] = 0;
        part[9] = 4;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80100D84;

/* Hides three of the scene's actors and shows the first one, small, at its
   start place. */
void func_80100D84(u8 *scene) {
    s32 mask = ~2;
    Vec_80100D84 offset;
    u8 *obj;

    if (*(s32 *)(scene + 0x10) == 0) {
        func_8010033C(5);
        obj = *(u8 **)(scene + 0x2C);
        obj[0] &= mask;
        obj = *(u8 **)(scene + 0x28);
        obj[0] &= mask;
        obj = *(u8 **)(scene + 0x30);
        obj[0] &= mask;
        obj = *(u8 **)(scene + 0x24);
        obj[9] = 3;
        obj[0xA] = 0;
        *(s16 *)(obj + 0x158) = *(s16 *)(obj + 0x15A) = *(s16 *)(obj + 0x15C) = 0x20;
        *(s32 *)(obj + 0x1C) = -0x12C0000;
        *(s32 *)(obj + 0x20) = -0x1900000;
        *(s32 *)(obj + 0x24) = 0;
        *(s16 *)(obj + 0x56) = 0xDAC;
        obj[0] |= 2;
        offset.x = offset.z = 0;
        offset.y = -0xC8;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E60(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8010033C(3U);
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s16 *, 0x15C) = 0x200;
        M2C_FIELD(temp_v1, s16 *, 0x15A) = 0x200;
        M2C_FIELD(temp_v1, s16 *, 0x158) = 0x200;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFEA20000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0x0FA00000;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0;
    }
}

M2C_UNK Cd_read_comb(M2C_UNK);
s32 Cd_read_sync2();
M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Cd_xa_play(M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
s32 Cd_reading_check();
u8 *Effect_alloc();
extern u8 Sound_fade_bits;
extern s8 Sound_fade_speed;
extern s16 Screen_fade_state;
extern s16 D_800AD146;
extern u8 Bg_layers[];

/* Scene step: fades out, loads the next data from CD, then starts the follow-up object and fades in. */
void func_80100ED4(u8 *scene) {
    u8 *object;

    switch (scene[5]) {
    case 0:
        Screen_fade_start(0xB);
        scene[5]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            **(u8 **)(scene + 0x24) &= 0xFD;
            Bg_layers[0] &= 0xFC;
            Cd_read_comb(0xCB);
            scene[5]++;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010000);
            D_800AD146 = 0x64;
            scene[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            object = Effect_alloc();
            if (object != NULL) {
                object[0] = 1;
                object[2] = 0x22;
                object[3] = 0;
                object[6] |= 0x20;
            }
            Screen_fade_start(2);
            scene[5]++;
        }
        break;
    case 4:
        break;
    case 5:
        Sound_fade_speed = 1;
        Sound_fade_request(0x40);
        scene[5]++;
        break;
    case 6:
        if (Sound_fade_bits == 0) {
            Sound_fade_speed = 4;
            D_800AD146 = 0x7F;
            Screen_fade_start(0xB);
            scene[5]++;
        }
        break;
    case 7:
        if (Screen_fade_state == 0) {
            scene[4]++;
        }
        break;
    }
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(void *);
M2C_UNK Sce_script_set(void *, void *);
void *Eve_work_alloc(void);
extern u8 D_8010444C[];
extern u8 D_8010487C[][0x14];
extern u8 D_8010496C[];

/* Loads the room's tables and its twelve message entries, then creates the scene's controller. */
void func_80101078(void) {
    s32 i;
    u8 *controller;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(D_8010496C, D_8010444C);
    for (i = 0; i < 12; i++) {
        Sce_actor_spawn(D_8010487C[i]);
    }
    controller = Eve_work_alloc();
    if (controller != NULL) {
        controller[0] = 1;
        controller[2] = 6;
        controller[0xF] = 0;
        controller[6] |= 0x20;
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

/* Runs the current cue's routine (the word at +4 of the cue at 0xA4) with the scene record,
   unless the byte at 8 (the cue's shot number) is 0xFF. Declared s32 but returns nothing. */
s32 func_80101118(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Runs the picture scene: hides the player, loads, shows it until its script ends, then requests the next area. */
void Scene4C_main(u8 *work) {
    extern u8 Player_work[];
    extern s16 Screen_fade_state;
    void func_80101078();
    s32 func_80042238();
    M2C_UNK func_80042314();
    M2C_UNK Cd_xa_control();
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    M2C_UNK func_80101118();

    switch (work[4]) {
    case 0: {
        u8 *player = Player_work;

        if (func_80042238(player) != 0) {
            player[0] &= 0xFC;
            Cd_xa_play(0x2000001D);
            work[4]++;
        }
        break;
    }
    case 1:
        if (Cd_reading_check() != 0) {
            *(s32 *)(work + 0xC) = 0x1E;
            work[4]++;
        }
        break;
    case 2:
        if (--*(s32 *)(work + 0xC) == 0) {
            Screen_fade_start(2);
            work[4]++;
        }
        break;
    case 3:
        ((void (*)(u8 *))func_80101078)(work);
        work[4]++;
        /* fallthrough */
    case 4:
        if (Screen_fade_state == 0 && **(u8 **)(work + 0xA4) == 0xFF) {
            Screen_fade_start(0xB);
            work[4]++;
        }
        /* fallthrough */
    case 5:
        func_80101118(work);
        Sce_camera_move();
        Sce_cue_update();
        if (work[4] == 5 && Screen_fade_state == 0) {
            u8 *player;

            Area_change_state = 2;
            Area_change_stage_no = 0x15;
            Area_change_area_no = 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            work[0] = 0;
            Cd_xa_control(0, 1, 0);
            player = Player_work;
            player[0] |= 1;
            func_80042314(player);
        }
        break;
    }
}

/* Sets up the actor's light and pose once, then animates it and draws its
 * shadow while it is visible. */
void Actor09_main(u8 *actor) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor[8] == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor[8]++;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Sets up the actor's light and pose once, then animates it and draws its
 * shadow while it is visible. */
void Actor13_main(u8 *actor) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor[8] == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor[8]++;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Sets up the actor's light and pose once, then animates it and draws its
 * shadow while it is visible. */
void Actor17_main(u8 *actor) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor[8] == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor[8]++;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Sets up the actor's light and pose once, then animates it and draws its
 * shadow while it is visible. */
void Actor26_main(u8 *actor) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor[8] == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor[8]++;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Sets the sprite up, plays its animation once and keeps it drawn. */
void Actor2D_main(u8 *work) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (work[8] == 0) {
        Obj_model_set((s32)work, 0);
        *(s32 *)(work + 0x158) = 0x2000200;
        *(s32 *)(work + 0x15C) = 0x42100200;
        work[8]++;
    }
    if (work[9] == 0) {
        if (work[0xA] == 0) {
            Obj_anim_set(work, 0, 0);
            work[0xA]++;
        }
    } else {
        if (work[0xA] == 0) {
            Obj_anim_set(work, 1, 0);
            work[0xA]++;
        }
    }
    Vec_fixed_to_short(work + 0x1C, work + 0x14);
    Obj_anim_step(work);
    if (work[0] & 2) {
        Shadow_queue_obj(work, 0x32, 0x2AB, 0);
    }
}

/* Sets up the actor's light and pose once, then animates it and draws its
 * shadow while it is visible. */
void Actor34_main(u8 *actor) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor[8] == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor[8]++;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Sets up the actor's light and pose once, then animates it and draws its
 * shadow while it is visible. */
void Actor38_main(u8 *actor) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (actor[8] == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_anim_set(actor, 1, 0);
        actor[8]++;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

/* Sets the sprite up, plays its animation once and keeps it drawn. */
void Actor5C_main(u8 *work) {
    void Obj_model_set(s32, s32);
    M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
    void Obj_anim_set(void *, s32, s32);
    M2C_UNK Obj_anim_step(u8 *);
    void Shadow_queue_obj(u8 *, s32, s32, s32);

    if (work[8] == 0) {
        Obj_model_set((s32)work, 0);
        *(s32 *)(work + 0x158) = 0x2000200;
        *(s32 *)(work + 0x15C) = 0x42100200;
        work[8]++;
    }
    if (work[9] == 0) {
        if (work[0xA] == 0) {
            Obj_anim_set(work, 0, 0);
            work[0xA]++;
        }
    } else {
        if (work[0xA] == 0) {
            Obj_anim_set(work, 1, 0);
            work[0xA]++;
        }
    }
    Vec_fixed_to_short(work + 0x1C, work + 0x14);
    Obj_anim_step(work);
    if (work[0] & 2) {
        Shadow_queue_obj(work, 0x32, 0x2AB, 0);
    }
}

/* Spawns an effect of type 0x38 at the given place with two size values. */
u8 *func_80101930(s32 *position, s16 first, s16 second, u8 kind) {
    u8 *Shot_alloc();
    u8 *effect = Shot_alloc();

    if (effect != NULL) {
        effect[0] |= 1;
        effect[2] = 0x38;
        effect[3] = kind;
        *(s32 *)(effect + 0xCC) = position[0];
        *(s32 *)(effect + 0xD4) = position[1];
        *(s16 *)(effect + 0xDC) = 0;
        *(s16 *)(effect + 0xDE) = first;
        *(s16 *)(effect + 0xE0) = second;
    }
    return effect;
}

#define actor ((u8 *)arg0)
/* Sways the object round its home point and rebuilds its matrix each frame. */
void Shot38_main(void *arg0) {
    void Obj_model_set(s32, s32);
    void ScaleMatrix();
    s32 rcos();
    s32 rsin();
    s32 scale[4];

    if (actor[8] == 0) {
        actor[0] |= 6;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        *(s32 *)(actor + 0xB4) = 0x808080;
        actor[9]++;
    }
    *(u16 *)(actor + 0xDC) += *(u16 *)(actor + 0xE0);
    *(s32 *)(actor + 0x1C) = (*(s32 *)(actor + 0xCC) << 16) + *(s16 *)(actor + 0xDC) * rsin(*(s16 *)(actor + 0xDE)) * 16;
    *(s32 *)(actor + 0x24) = (*(s32 *)(actor + 0xD4) << 16) + *(s16 *)(actor + 0xDC) * rcos(*(s16 *)(actor + 0xDE)) * 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0xD0) << 16;
    *(u16 *)(actor + 0xAC) = *(u16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
    *(u16 *)(actor + 0xAE) = *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
    *(u16 *)(actor + 0xB0) = *(u16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
    *(s32 *)(actor + 0x8C) = 0x1000;
    *(s32 *)(actor + 0x90) = 0;
    *(s32 *)(actor + 0x94) = 0x1000;
    *(s32 *)(actor + 0x98) = 0;
    *(s32 *)(actor + 0x9C) = 0x1000;
    *(s32 *)(actor + 0xA0) = 0;
    *(s32 *)(actor + 0xA4) = 0;
    *(s32 *)(actor + 0xA8) = 0;
    scale[0] = scale[1] = scale[2] = 0x1000;
    ScaleMatrix(actor + 0x8C, scale);
}
#undef actor

// First-frame setup: scale, colour and starting animation, then advances the routine.
void func_80101AF0(u8 *work) {
    void Obj_model_set(s32, s32);
    void Obj_anim_set(void *, s32, s32);

    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    Obj_anim_set(work, 0, 0);
    work[8]++;
}

/* Does nothing. */
void func_80101B54(EVE_WORK *work) {
}

/* Move the actor forward at a fixed speed. */
void func_80101B5C(void *work) {
    Obj_move_by_heading(work, 0x80, 0, 0);
}

/* Move the actor forward at a fixed speed. */
void func_80101B84(void *work) {
    Obj_move_by_heading(work, 0x100, 0, 0);
}

/* Sinks and spins the object while it keeps moving. */
void func_80101BAC(u8 *actor) {
    void Obj_move_by_heading();

    *(s32 *)(actor + 0x20) += 0xFFFD38E4;
    *(u16 *)(actor + 0x56) += 0xA;
    Obj_move_by_heading(actor, 0x80, 0, 0);
}

/* Moves z by about -12.6 a frame; nothing here ends it. */
void func_80101BF4(void *actor) {
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xfff36886);
}

M2C_UNK Vec_fixed_to_short(u8 *, u8 *);
M2C_UNK Obj_anim_step(u8 *);
extern s32 (*D_80104A24[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void func_80101C0C(u8 *actor) {
    D_80104A24[M2C_FIELD(actor, u8 *, 9)]();
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step(actor);
    }
}

void func_80101AF0(u8 *work);
void func_80101C0C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void Actor0A_main(u8 *work) {
    if (work[0x8] == 0) {
        func_80101AF0(work);
    }
    func_80101C0C(work);
}

void Actor27_play(u8 *);

/* Set the actor's size and colour, go to the next routine and run it. */
void Actor27_init(u8 *actor) {
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[8]++;
    Actor27_play(actor);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor27_act0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 2, 0x3B);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 1; after that does nothing. */
void Actor27_act1(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Actor27_act2(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Actor27_act3(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor27_act4(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 0x11C);
}

void Obj_model_set(s32, s32);
extern void (*Actor27_act_tbl[])();

/* Reloads the model when the wanted face changed, then runs the actor's current step. */
void Actor27_play(u8 *actor) {
    if (*(s8 *)(actor + 0xE) != *(s8 *)(actor + 0xF)) {
        Obj_model_set((s32)actor, (s32)(actor + 0xE));
    }
    actor[0xF] = actor[0xE];
    Actor27_act_tbl[actor[9]](actor);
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
 * These bodies recur across the whole game -- Actor27_free alone has 144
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
void Actor27_free(void) {
    Actor_free();
}

M2C_UNK Obj_anim_step_pose(u8 *);
M2C_UNK Obj_model_build_rot(u8 *);
extern s32 (*Actor27_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor27_main(u8 *arg0) {
    Actor27_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
        if (M2C_FIELD(arg0, u8 *, 9) == 4) {
            Obj_anim_step_pose(arg0);
            Obj_model_build_rot(arg0);
            return;
        }
        Obj_anim_step(arg0);
    }
}

extern ScriptState D_801098E8;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80101F54(u8 *actor) {
    s32 value;

    D_801098E8.frame = 0;
    value = Uv_cell_offset(*D_801098E8.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_801098F0;

/* Restarts the current animation script and applies its first entry. */
void func_80101FB0(u8 *actor) {
    s32 value;

    D_801098F0.frame = 0;
    value = Uv_cell_offset(*D_801098F0.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_8010200C(void *actor) {
    if (FRAMES_801031F0(D_801098E8) != 0) {
        if (FRAMES_801031F0(D_801098E8) < 0) {
            D_801098E8.entry += FRAMES_801031F0(D_801098E8) * 4;
            ((void (*)(void *))func_80101F54)(actor);
        } else if (++D_801098E8.frame == FRAMES_801031F0(D_801098E8)) {
            D_801098E8.entry += 4;
            ((void (*)(void *))func_80101F54)(actor);
        }
    }
    if (FRAMES_801031F0(D_801098F0) != 0) {
        if (FRAMES_801031F0(D_801098F0) < 0) {
            D_801098F0.entry += FRAMES_801031F0(D_801098F0) * 4;
            ((void (*)(void *))func_80101FB0)(actor);
        } else if (++D_801098F0.frame == FRAMES_801031F0(D_801098F0)) {
            D_801098F0.entry += 4;
            ((void (*)(void *))func_80101FB0)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_801098F8, *D_801098FC;
extern u8 *D_80104C54[], *D_80104CA8[];
extern ScriptState D_801098E8, D_801098F0;
void func_8010200C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80102134(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_801098F8->scene != 0xFF && D_801098F8->scene == scene->scene &&
        D_801098F8->time == scene->time) {
        D_801098E8.entry = D_80104C54[D_801098F8->frames];
        func_80101F54(actor);
        D_801098F8++;
    }
    if (*(u8 *)&D_801098FC->scene != 0xFF && D_801098FC->scene == scene->scene &&
        D_801098FC->time == scene->time) {
        D_801098F0.entry = D_80104CA8[D_801098FC->frames];
        func_80101FB0(actor);
        D_801098FC++;
    }
    func_8010200C(actor);
}

void Obj_model_set(s32, s32);
extern FaceCue D_80104CFC;
extern FaceCue D_80104D8C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010227C(u8 *work) {
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_801098F8 = &D_80104CFC;
    D_801098FC = &D_80104D8C;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[2];
    u8 active;
    u8 padE[0x98 - 0xE];
    u8 *command;
} StageSequenceStep;

/* Start a sequence, then wait for command 9 before advancing again. */
void func_801022F0(StageSequenceStep *work) {
    switch (work->step) {
    case 0:
        Obj_anim_set(work, 0x10, 0);
        work->active = 1;
        work->step++;
        break;
    case 2:
        work->active = 0;
        if (*work->command == 9) {
            work->active = 1;
            work->step++;
        }
        break;
    case 1:
    case 3:
        break;
    case 4:
        work->active = 0;
        break;
    }
}

// Plays an animation and follows its commands, moving forward during the last part.
void func_8010238C(u8 *work) {
    switch (work[0xA]) {
    case 0:
        Obj_anim_set(work, 0x11, 0);
        work[0xD] = 0;
        work[0xA]++;
        break;
    case 1:
        if (*M2C_FIELD(work, u8 **, 0x98) == 9) {
            work[0xD] = 1;
            work[0xA]++;
        }
        break;
    case 3:
        work[0xD] = 0;
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x14) {
            work[0xA]++;
        }
        break;
    case 4:
        M2C_FIELD(work, s32 *, 0x1C) += 0x28000;
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x3D) {
            work[0xA]++;
        }
        break;
    case 2:
    case 5:
        break;
    }
}

/* Plays animation 0x12 and moves the actor along x and z until the set animation frames are reached. */
void func_80102468(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 0x12, 0);
        actor[0xD] = 0;
        actor[0xA]++;
        break;
    case 1:
        *(s32 *)(actor + 0x1C) += 0x1B102;
        *(s32 *)(actor + 0x24) += -0x9D9A;
        if (**(u8 **)(actor + 0x98) == 0x13) {
            actor[0xA]++;
        }
        break;
    case 2:
        *(s32 *)(actor + 0x1C) += 0x12CB3;
        *(s32 *)(actor + 0x24) += -0x6D72;
        if (**(u8 **)(actor + 0x98) == 0x1D) {
            actor[0xA]++;
        }
        break;
    case 3:
        if (**(u8 **)(actor + 0x98) == 0x31) {
            actor[0xD] = 1;
            actor[0xA]++;
        }
        break;
    case 4:
        break;
    case 5:
        actor[0xD] = 0;
        break;
    }
}

// Plays three animations in turn. The second and third wait for the animation command to reach a value.
void func_8010258C(u8 *work) {
    switch (work[0xA]) {
    case 0:
        Obj_anim_set(work, 0x13, 0);
        work[0xD] = 0;
        work[0xA]++;
        break;
    case 1:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x18) {
            Obj_anim_set(work, 0x14, 0);
            work[0xA]++;
        }
        break;
    case 3:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0xB) {
            Obj_anim_set(work, 0x15, 0);
            work[0xA]++;
        }
        break;
    case 2:
    case 4:
        break;
    }
}

/* On the first step starts animation 22; after that does nothing. */
void func_8010264C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 22, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_80104E1C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102698(u8 *work) {
    D_80104E1C[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
    func_80102134(work);
}

extern void Shadow_queue_obj(u8 *, s32, s32, s32);

// Run the state-entry hook on the first tick, draw and animate.
void Big_actor05_main(u8 *actor) {
    if (actor[8] == 0) {
        func_8010227C(actor);
    }
    func_80102698(actor);
    Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
}

extern ScriptState D_80109900;

/* Restarts the current animation script and applies its first entry. */
void func_80102760(u8 *actor) {
    s32 value;

    D_80109900.frame = 0;
    value = Uv_cell_offset(*D_80109900.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80109908;

/* Restarts the current animation script and applies its first entry. */
void func_801027BC(u8 *actor) {
    s32 value;

    D_80109908.frame = 0;
    value = Uv_cell_offset(*D_80109908.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_80102818(void *actor) {
    if (FRAMES_80103C6C(D_80109900) != 0) {
        if (FRAMES_80103C6C(D_80109900) < 0) {
            D_80109900.entry += FRAMES_80103C6C(D_80109900) * 4;
            ((void (*)(void *))func_80102760)(actor);
        } else if (++D_80109900.frame == FRAMES_80103C6C(D_80109900)) {
            D_80109900.entry += 4;
            ((void (*)(void *))func_80102760)(actor);
        }
    }
    if (FRAMES_80103C6C(D_80109908) != 0) {
        if (FRAMES_80103C6C(D_80109908) < 0) {
            D_80109908.entry += FRAMES_80103C6C(D_80109908) * 4;
            ((void (*)(void *))func_801027BC)(actor);
        } else if (++D_80109908.frame == FRAMES_80103C6C(D_80109908)) {
            D_80109908.entry += 4;
            ((void (*)(void *))func_801027BC)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80109910, *D_80109914;
extern u8 *D_80105098[], *D_801050EC[];
extern ScriptState D_80109900, D_80109908;
void func_80102818(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80102940(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80109910->scene != 0xFF && D_80109910->scene == scene->scene &&
        D_80109910->time == scene->time) {
        D_80109900.entry = D_80105098[D_80109910->frames];
        func_80102760(actor);
        D_80109910++;
    }
    if (*(u8 *)&D_80109914->scene != 0xFF && D_80109914->scene == scene->scene &&
        D_80109914->time == scene->time) {
        D_80109908.entry = D_801050EC[D_80109914->frames];
        func_801027BC(actor);
        D_80109914++;
    }
    func_80102818(actor);
}

extern FaceCue D_80105164;
extern FaceCue D_801051E8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102A88(u8 *work) {
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_80109910 = &D_80105164;
    D_80109914 = &D_801051E8;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

RODATA_FILE(01);
// Plays three animations in turn. The second and third wait for the animation command to reach a value.
void func_80102AFC(u8 *work) {
    switch (work[0xA]) {
    case 0:
        Obj_anim_set(work, 1, 0);
        work[0xA]++;
        break;
    case 2:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0) {
            Obj_anim_set(work, 2, 0);
            work[0xA]++;
        }
        break;
    case 3:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x22) {
            Obj_anim_set(work, 3, 0x23);
            work[0xA]++;
        }
        break;
    case 1:
    case 4:
        break;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void func_80102BB8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

s32 Obj_anim_set_pose();

/* Starts action 4, then changes to action 3 when frame 0x2C is reached. */
void func_80102C04(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
        break;
    case 1:
        if (**(u8 **)(actor + 0x98) == 0x2C) {
            Obj_anim_set_pose(actor, 3, 0x23);
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void func_80102C8C(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void func_80102CD8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void func_80102D24(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_801052D4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D70(u8 *work) {
    D_801052D4[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        Obj_anim_step(work);
    }
    func_80102940(work);
}

/* Sets the actor up on its first frame, then moves it and draws its shadow, except in routines 0 and 5. */
void Big_actor06_main(u8 *actor) {
    if (actor[8] == 0) {
        func_80102A88(actor);
    }
    func_80102D70(actor);
    if (actor[9] != 0 && actor[9] != 5) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
}

typedef struct { s16 x, y, z; } Place_80102E4C;
extern Place_80102E4C D_801052EC[];

/* Sets up the effect with a neutral colour at its own place in the table. */
void func_80102E4C(u8 *effect) {
    Place_80102E4C *place;

    effect[0] |= 6;
    Obj_model_set((s32)effect, (s32)(effect + 3));
    *(s32 *)(effect + 0x40) = 0x808080;
    place = &D_801052EC[effect[3]];
    *(s16 *)(effect + 0x38) = place->x;
    *(s16 *)(effect + 0x3A) = place->y;
    *(s16 *)(effect + 0x3C) = place->z;
    effect[8]++;
}

/* Sets the effect's matrix to a small uniform scale and draws it. */
void Small_obj2A_main(u8 *effect) {
    typedef struct { s32 m[8]; } Matrix_80102ED8;
    typedef struct { s32 x, y, z, pad; } Vec_80102ED8;
    void ScaleMatrix();
    void Shadow_queue_pos();
    Vec_80102ED8 scale;
    Matrix_80102ED8 *matrix;

    if (effect[8] == 0) {
        func_80102E4C(effect);
    }
    matrix = (Matrix_80102ED8 *)(effect + 0x18);
    matrix->m[0] = 0x1000;
    matrix->m[1] = 0;
    matrix->m[2] = 0x1000;
    matrix->m[3] = 0;
    matrix->m[4] = 0x1000;
    matrix->m[5] = 0;
    matrix->m[6] = 0;
    matrix->m[7] = 0;
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(matrix, &scale);
    Shadow_queue_pos(effect + 0x38, 0x32, 0x2AB, 0);
}

/* Entry: runs the mode routine. */
void Effect22_main(u8 *obj) {
    Effect22_mode_tbl[obj[0x8]](obj);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect22_init(void *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2C) = 0;
    M2C_FIELD(arg0, s16 *, 0x2E) = 0;
}

/* Scrolls the text lines up one step and advances to the next line every 18 steps. */
void Effect22_play(u8 *work) {
    typedef struct { u8 left, middle, right, hold; } Line_80102FD8;
    typedef struct { s32 time; s16 line, wait; } Scroll_80102FD8;
    extern Line_80102FD8 D_8010563C[];
    void func_8010320C();
    Scroll_80102FD8 *scroll = (Scroll_80102FD8 *)(work + 0x28);
    s16 y = 0x102 - scroll->time % 18;
    s16 line = scroll->line;
    s16 gap = scroll->wait;

    while (line >= 0) {
        if (y < -0x11) {
            break;
        }
        y -= gap * 0x12;
        func_8010320C(0, D_8010563C[line].left, y);
        func_8010320C(1, D_8010563C[line].middle, y);
        func_8010320C(2, D_8010563C[line].right, y);
        gap = D_8010563C[line - 1].hold;
        line--;
        y -= 0x12;
    }
    if (++scroll->time % 18 == 0) {
        if (D_8010563C[scroll->line].hold == 0) {
            scroll->line++;
            scroll->wait = 0;
        } else if (++scroll->wait == D_8010563C[scroll->line].hold + 1) {
            scroll->line++;
            scroll->wait = 0;
        }
    }
    if (scroll->line >= 0xA5) {
        work[8] = 2;
    }
}

/* Counts one more in the scene counter and removes this work. */
void Effect22_free(u8 *work) {
    extern u8 D_800C4C4D;
    void Effect_free();
    u8 *count = &D_800C4C4D;

    (*count)++;
    Effect_free(work);
}

/* Queues one textured quad of the scrolling text in the given column at height y. */
void func_8010320C(u8 column, u8 glyph, s16 y) {
    typedef struct { u8 u, v, u2, tpage; } Glyph_8010320C;
    typedef struct { unsigned addr : 24; unsigned len : 8; } Tag_8010320C;
    typedef struct {
        u32 tag, color;
        s16 x0, y0;
        u8 u0, v0;
        u16 clut;
        s16 x1, y1;
        u8 u1, v1;
        u16 tpage;
        s16 x2, y2;
        u8 u2, v2;
        u16 pad1;
        s16 x3, y3;
        u8 u3, v3;
        u16 pad2;
    } Quad_8010320C;
    extern Glyph_8010320C D_80105330[];
    extern u8 *Draw_buf_now;
    Quad_8010320C *quad;
    Tag_8010320C *head;
    u8 u, v, u2;

    if (glyph != 0) {
        u = D_80105330[glyph].u;
        v = D_80105330[glyph].v;
        u2 = D_80105330[glyph].u2;
        quad = (*(Quad_8010320C **)0x1F800070)++;
        quad->tag = 0x09000000;
        quad->color = 0x2C808080;
        quad->clut = 0x7C00;
        quad->tpage = D_80105330[glyph].tpage;
        quad->v0 = v;
        quad->v1 = v;
        quad->u0 = u;
        quad->u1 = u2;
        quad->u2 = u;
        quad->v2 = v + 0xF;
        quad->u3 = u2;
        quad->v3 = v + 0xF;
        switch (column) {
        case 0:
            quad->x0 = 0x90 - (u2 - u);
            quad->y0 = y;
            quad->x1 = 0x90;
            quad->y1 = y;
            quad->x2 = 0x90 - (u2 - u);
            quad->y2 = y + 0x10;
            quad->x3 = 0x90;
            quad->y3 = y + 0x10;
            break;
        case 1:
            quad->x0 = 0x20;
            quad->y0 = y;
            quad->x1 = 0x11F;
            quad->y1 = y;
            quad->x2 = 0x20;
            quad->y2 = y + 0x10;
            quad->x3 = 0x11F;
            quad->y3 = y + 0x10;
            break;
        case 2:
        default:
            quad->x0 = 0xB0;
            quad->y0 = y;
            quad->x1 = 0x12F;
            quad->y1 = y;
            quad->x2 = 0xB0;
            quad->y2 = y + 0x10;
            quad->x3 = 0x12F;
            quad->y3 = y + 0x10;
            break;
        }
        head = (Tag_8010320C *)(Draw_buf_now + 0x78);
        ((Tag_8010320C *)quad)->addr = head->addr;
        head->addr = (u32)quad;
    }
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *D_80105AA0[];

/* Starts the palette animation for this variant and goes to mode 1. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80105AA0[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801036AC(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801036AC(PaletteAnim *anim);
void func_801034B8(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801036AC(work)) {
        Close_EVE_WORK(work);
    }
    func_801034B8((PaletteAnim *)work);
}

extern PaletteTarget D_80105B0C[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void func_801034B8(PaletteAnim *anim) {
    s32 first = D_80105B0C[anim->kind].first;
    u16 blend = D_80105B0C[anim->kind].blend;
    s32 count = D_80105B0C[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 func_801036AC(PaletteAnim *anim) {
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

extern s8 Game_stage_no;
extern s32 D_80105BB8[];
void *Eve_work_alloc(void);
s32 Model_find(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Spawns five event works of kind 6, variants 0 to 4, each with a model looked up from a list of ten ids
   (the second five when the stage number is not 2) and with this work's 0x20 flag, then closes itself.
   Old-style definition: the caller in this file passes its own argument straight through and is recorded
   as calling this with none. */
M2C_UNK func_80103760(work)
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
            *(s32 *)(piece + 0x1C) = Model_find(D_80105BB8[i + first]);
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
void func_80103858(u8 *work) {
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

extern StripStep D_80105BE0[];

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 1: runs a 14-step strip of {cell, hold} and sets the left and right u of the first quad of list
   entry 4 to the 48-wide cell. */
void func_801038E4(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80105BE0[work[0xD]].hold) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 0xE) {
            work[0xD] = 0;
        }
    }
    left = D_80105BE0[work[0xD]].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 D_80105BFD[];

/* Variant 2: a 5-step strip on list entry 5, drawn mirrored. It takes the hold from its own table but the
   cell from the 14-step table of variant 1, which looks like a slip in the original game. */
void func_801039C4(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 5);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80105BFD[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 5) {
            work[0xD] = 0;
        }
    }
    left = D_80105BE0[work[0xD]].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Variant 3: a 9-step strip on list entry 6. Like variant 2 it takes the hold from its own table but the
   cell from the 14-step table of variant 1. */
void func_80103AA4(s8 *work) {
    extern u8 D_80105C09[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 6);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80105C09[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 9) {
            work[0xD] = 0;
        }
    }
    uv[0] = left = D_80105BE0[work[0xD]].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

extern u8 D_80105C1C[];
extern u8 D_80105C1D[];

/* Variant 4: a 12-step animation. The cell picks a 40x40 square in a sheet 6 wide; rewrites the texture
   corners of the first two quads of list entry 7. */
void func_80103B84(u8 *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work[0xC] == D_80105C1D[*(s8 *)&work[0xD] * 2]) {
        work[0xD] = *(s8 *)&work[0xD] + 1;
        work[0xC] = 0;
        if (*(s8 *)&work[0xD] == 0xC) {
            work[0xD] = 0;
        }
    }
    cell = D_80105C1C[*(s8 *)&work[0xD] * 2];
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

/* Does nothing. */
void func_80103D34(EVE_WORK *work) {
}

M2C_UNK func_80103760();
extern s32 (*D_80105C34[])();

/* Entry of event work kind 0x06: while byte 0xF is 0 it spawns five copies of itself and closes; a copy
   (0xF is 1) animates a texture by its variant (byte 3). */
void Eve_work06_main(void *work) {
    if (M2C_FIELD(work, s8 *, 0xF) == 0) {
        func_80103760();
        return;
    }
    D_80105C34[M2C_FIELD(work, u8 *, 3)]();
}

