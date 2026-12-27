#include "common.h"
#include "stage_actor_update.h"
#include "stage_script_state.h"
#include "stage_thrown_object.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011C440[])(u8 *);
extern void (*D_8011C47C[])(u8 *);
extern void (*D_8011C48C[])(u8 *);
extern void (*D_8011C498[])(u8 *);
extern void (*D_8011C4A8[])(u8 *);
extern void (*D_8011C4C4[])(u8 *);
extern void (*D_8011C6F4[])(u8 *);
extern void (*D_8011C70C[])(u8 *);
extern void (*D_8011C7C4[])(u8 *);
extern void (*D_8011C7E4[])(u8 *);
extern void (*D_8011C7F0[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*D_8011CA10[])(u8 *);
extern void (*D_8011CA28[])(u8 *);
extern void (*D_8011CA34[])(u8 *);
extern void (*D_8011CA48[])(u8 *);
extern void (*D_8011CA58[])(u8 *);
extern void (*D_8011CA68[])(u8 *);
extern void (*D_8011CA70[])(u8 *);
extern void (*D_8011CA78[])(u8 *);
extern void (*D_8011CA8C[])(u8 *);
extern void (*D_8011CAA0[])(u8 *);
extern void (*D_8011CAB8[])(u8 *);
extern void (*D_8011CAC0[])(u8 *);
extern void (*Small_obj06_mode_tbl[])(u8 *);
extern void (*Small_obj07_mode_tbl[])(u8 *);
extern void (*Small_obj08_mode_tbl[])(u8 *);
extern void (*D_8011CD54[])(u8 *);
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

/* Points the scene system's scratchpad slots at this stage's tables. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
}

/* Sets up the current area: loads its picture and palette tables and starts its opening scene. */
typedef struct { u8 u, v, width, height; s32 address; } Picture_8010038C;
typedef struct { u8 u0, v0, u1, v1; s16 width, height; s32 image, address; } PictureScratch_8010038C;
typedef struct { u8 bytes[8]; } Pair_8010038C;
typedef struct { u8 bytes[0x28]; } Entry_8010038C;
void Stage_area_enter(void) {
    extern s8 Game_area_no;
    extern s8 Area_change_pos_from_list;
    extern s32 D_8009888C;
    extern u8 Player_work[];
    extern s32 D_8011A0FC[];
    extern s32 D_8011A6F0[];
    extern s32 D_8011AB3C[];
    extern s32 D_8011AC40[];
    extern Entry_8010038C D_8011AC54[];
    extern Pair_8010038C D_8011AD1C[];
    extern s32 D_8011ADE4[];
    extern Picture_8010038C Map_area_grids[];
    extern M2C_UNK Sce_flag_on(M2C_UNK);
    extern s32 Bg_init();
    extern s32 Obj_list_create();
    extern s32 Area_look_load();
    extern s32 func_8005DC10();
    s8 *areaPtr;
    u8 *player;
    s8 area;
    PictureScratch_8010038C *scratch = (PictureScratch_8010038C *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    areaPtr = &Game_area_no;
    Bg_init(D_8011A6F0[*areaPtr]);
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
        D_8009888C = 0x80000000;
        *(s32 *)(player + 8) = 0;
        player[0] &= 0xFC;
        Sce_flag_on(0x604);
        break;
    case 1:
        *(s8 *)(player + 0x44E) = 1;
        player[0] |= 3;
        break;
    case 2:
    case 3:
        *(s8 *)(player + 0x44E) = 1;
        break;
    case 4:
        *(s32 *)(player + 8) = 0;
        player[0] &= 0xFC;
        Sce_flag_on(0x605);
        break;
    }
    areaPtr = &Game_area_no;
    *(s32 *)0x1F800050 = D_8011AC40[*areaPtr];
    Obj_list_create(D_8011AB3C[*areaPtr], Area_change_pos_from_list);
    Area_look_load(&D_8011AD1C[D_8011ADE4[*areaPtr]], &D_8011AC54[*areaPtr]);
    func_8005DC10(D_8011A0FC[*areaPtr]);
}

typedef struct { u16 flag; u8 id; u8 pad03; } FlagCue80100598;
extern FlagCue80100598 D_8011ADF8[];
void Sce_event_start(u8);

/* Plays the cue of the first table entry whose event flag is set. */
void Stage_event_check(void) {
    FlagCue80100598 *entry;

    for (entry = D_8011ADF8; entry->flag != 0xFFFF; entry++) {
        if (Sce_flag_test(entry->flag)) {
            Sce_event_start(entry->id);
            break;
        }
    }
}

#include "stage_w3_tag.h"
extern u8 *Draw_buf_now;
void SetDrawMode(void *, s32, s32, s32, void *);

/* Draws a half-transparent tile over the whole screen. */
void func_80100614(u8 r, u8 g, u8 b, u16 abr) {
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

extern s8 D_80122428;
extern s8 D_8012242C;
extern s8 D_80122430;
extern s8 D_80122434;
extern s8 D_80122438;
typedef struct { u8 pad0[0x10]; s32 time; u8 pad14[0x10]; u8 *first; u8 pad28[8]; u8 *second; } W4Cue;

#define W4C ((W4Cue *)work)
/* Drives the two script objects on their cue frames. */
void func_80100738(u8 *work) {
    if (W4C->time == 0) {
        D_80122428 = 1;
        D_80122434 = 0x40;
        D_80122430 = 0x40;
        D_8012242C = 0x40;
        *(s16 *)(W4C->first + 0x15E) = 0x4210;
        D_80122438 = 2;
        *(s32 *)(W4C->second + 0x40) = 0x808080;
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

/* Resets the two actors held by the event when it starts. */
void func_801007F0(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0) {
        *(s32 *)(*(u8 **)(work + 0x24) + 0x1C) = D_80122428 = 0;
        *(s16 *)(*(u8 **)(work + 0x24) + 0x56) = 0x800;
        (*(u8 **)(work + 0x24))[9] = 1;
        (*(u8 **)(work + 0x24))[0xA] = 0;
        (*(u8 **)(work + 0x30))[9] = 0;
        (*(u8 **)(work + 0x30))[0xA] = 0;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x38) = 0;
        *(s32 *)(*(u8 **)(work + 0x30) + 0x40) = 0x808080;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010086C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010089C(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008A4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008D4(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 9) = 2;
        M2C_FIELD(temp_a1, s32 *, 0x20) = 0xFEF00000;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_a1, s32 *, 0x24) = 0x0D590000;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x14) {
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s8 *, 9) = 0;
    }
}

void *Effect_alloc();

/* Fires the sequence's timed cues. */
void func_80100920(u8 *actor) {
    u8 *effect;

    if (*(s32 *)(actor + 0x10) == 0x1E) {
        (*(u8 **)(actor + 0x24))[9] = 3;
        (*(u8 **)(actor + 0x24))[0xA] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x60) {
        effect = Effect_alloc();
        effect[0] = 1;
        effect[2] = 2;
        effect[0xC] = 2;
        *(s16 *)(effect + 0x1C) = 0x10;
        *(s16 *)(effect + 0x1E) = -0x194;
        effect[3] = 1;
        effect[0xD] = 0;
        effect[0xE] = 0;
        *(s16 *)(effect + 0x20) = 0xDF0;
    }
}

extern s8 D_800A2D0B;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009B0(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 9) = 4;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x78) {
        D_800A2D0B = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xD2) {
        M2C_FIELD(temp_a1, s8 *, 9) = 5;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x136) {
        M2C_FIELD(temp_a1, s8 *, 9) = 7;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x172) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 9) = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100A3C(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x32) {
        M2C_FIELD(temp_a0, s8 *, 9) = 8;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x20) = (s32) (M2C_FIELD(temp_a0, s32 *, 0x20) + 0x500000);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100A70(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(temp_a0, s8 *, 9) = 2;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
    }
}

u8 *Eve_work_alloc();

/* Spawns the three scripted effects, then wakes each actor on its cue. */
void func_80100A94(u8 *actor) {
    u8 *effect;

    if (*(s32 *)(actor + 0x10) == 0) {
        effect = Eve_work_alloc();
        effect[0] = 1;
        effect[2] = 3;
        effect[4] = 0;
        effect[3] = 2;
        effect[5] = 0;
        effect = Eve_work_alloc();
        effect[0] = 1;
        effect[2] = 3;
        effect[4] = 0;
        effect[3] = 3;
        effect[5] = 0;
        effect = Eve_work_alloc();
        effect[0] = 1;
        effect[2] = 4;
        effect[4] = 0;
        effect[3] = 0;
        effect[5] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x1A) {
        (*(u8 **)(actor + 0x44))[9] = 1;
        (*(u8 **)(actor + 0x44))[0xA] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x21) {
        (*(u8 **)(actor + 0x48))[9] = 1;
        (*(u8 **)(actor + 0x48))[0xA] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x28) {
        (*(u8 **)(actor + 0x40))[9] = 1;
        (*(u8 **)(actor + 0x40))[0xA] = 0;
    }
    if (*(s32 *)(actor + 0x10) == 0x31) {
        extern u8 D_80122424;

        (*(u8 **)(actor + 0x24))[9] = 9;
        (*(u8 **)(actor + 0x24))[0xA] = 0;
        D_80122424 = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100BE8(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1 &= 0xFD;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0xA;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C30(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 0xB;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xD) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x19) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x44) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 9) = 3;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D04(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 9) = 3;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D34(void *arg0) {
    void *temp_a0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_a0, s8 *, 9) = 0xC;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_a0, s32 *, 0x24) + 0xC80000);
    }
}

extern u8 D_80122424;
s32 rand(void);

/* Scatters two particles around the source object while the timer is low. */
void func_80100D6C(u8 *actor) {
    u8 *source;
    u8 *effect;

    if (*(s32 *)(actor + 0x10) == 6) {
        D_80122424 = 0;
    }
    if (*(s32 *)(actor + 0x10) < 0x1F) {
        source = *(u8 **)(actor + 0x24);
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x83;
            effect[3] = 0;
            *(s16 *)(effect + 0x1C) = *(u16 *)(source + 0x14) + (rand() & 0x3F) - 0x1F;
            *(s16 *)(effect + 0x1E) = *(u16 *)(source + 0x16) + (rand() & 0x1F) - 0xF;
            *(s16 *)(effect + 0x20) = *(u16 *)(source + 0x18) + (rand() & 0x3F) - 0x1F;
        }
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x83;
            effect[3] = 0;
            *(s16 *)(effect + 0x1C) = *(u16 *)(source + 0x14) + (rand() & 0x3F) - 0x1F;
            *(s16 *)(effect + 0x1E) = *(u16 *)(source + 0x16) + (rand() & 0x1F) - 0xF;
            *(s16 *)(effect + 0x20) = *(u16 *)(source + 0x18) + (rand() & 0x3F) - 0x1F;
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E9C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100ECC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 11;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

extern u8 *Sce_camera_script;
void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(u8 *);
void Obj_model_set(u8 *, s32);
extern u8 D_8011AE0C[];
extern u8 D_8011AF4C[];
extern u8 D_8011B2E8[];
extern u8 D_8011B377[];
/* Loads the scene's models, tints them and starts the backdrop effect. */
void func_80100EFC(u8 *actor) {
    s32 i;
    u8 *model;
    u8 *effect;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_8011AF4C;
    for (i = 0; i < 0x10; i++) {
        model = ((u8 *(*)(u8 *))Sce_actor_spawn)(D_8011AE0C + i * 0x14);
        if (i != 0) {
            Obj_model_set(model, (s32)(D_8011B377 + i));
            *(s32 *)(model + 0x40) = 0x808080;
        }
    }
    *(s32 *)(*(u8 **)(actor + 0x28) + 0x40) = 0x808080;
    *(s32 *)(*(u8 **)(actor + 0x60) + 0x40) = 0x02808080;
    *(s32 *)(*(u8 **)(actor + 0x30) + 0x40) = 0;
    effect = (u8 *)Effect_alloc();
    effect[0] = 1;
    effect[2] = 2;
    effect[3] = 0;
    effect[0xC] = 2;
    effect[0xD] = 0;
    effect[0xE] = 0;
    *(s16 *)(effect + 0x1C) = 0;
    *(s16 *)(effect + 0x1E) = -0x194;
    *(s16 *)(effect + 0x20) = 0xE00;
    *(u8 **)(actor + 0x64) = effect;
    D_80122428 = 0;
    *(u8 **)(actor + 0xA4) = D_8011B2E8;
}

extern s32 D_800BC744[];

/* Scrolls the shared position and runs the actor's update. */
void func_8010102C(u8 *actor) {
    if (D_80122424 == 1) {
        if (*(u16 *)0x1F800002 & 2) {
            D_800BC744[0] += 0x20000;
        } else {
            D_800BC744[0] += -0x20000;
        }
    }
    if (actor[8] != 0xFF) {
        (*(void (***)(u8 *))(actor + 0xA4))[1](actor);
    }
}

RODATA_FILE(01);
/* Runs the opening movie scene: fades out, starts the movie, waits for its end or a skip, then loads the next area. */
void func_801010C4(u8 *actor) {
    extern s16 Screen_fade_state;
    extern u8 Player_work[];
    s32 func_80042238();
    M2C_UNK Screen_fade_start();
    M2C_UNK Sce_flag_off();
    void func_80042314();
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

    switch (actor[4]) {
    case 0:
        if (Screen_fade_state == 0) {
            actor[4]++;
        }
        break;
    case 1:
        if (((s32 (*)())func_80042238)(Player_work)) {
            Player_work[0] &= 0xFC;
            actor[4]++;
        }
        break;
    case 2:
        Sound_seq_stop_all();
        Cd_xa_play(0x20000003);
        actor[4]++;
        break;
    case 3:
        if (Cd_reading_check()) {
            *(s32 *)(actor + 0xC) = 0x37;
            actor[4]++;
        }
        break;
    case 4:
        if (--*(s32 *)(actor + 0xC) == 0) {
            actor[4]++;
            ((void (*)())Screen_fade_start)(2);
        }
        break;
    case 5:
        func_80100EFC(actor);
        actor[4]++;
        break;
    case 6:
        func_8010102C(actor);
        Sce_camera_move();
        Sce_cue_update();
        if (Screen_fade_state == 0) {
            if ((actor[9] == 0x13 && *(s32 *)(actor + 0x10) == 0x2C) || Sce_skip_check()) {
                ((void (*)())Screen_fade_start)(0xA);
                actor[4]++;
            }
        }
        if (*(u8 *)&D_80122428 != 0) {
            func_80100614(D_8012242C, D_80122430, D_80122434, *(u8 *)&D_80122438);
        }
        break;
    case 7:
        func_8010102C(actor);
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
            ((void (*)())func_80042314)(Player_work);
            actor[0] = 0;
            Cd_xa_control(0, 1, 0);
        }
        if (*(u8 *)&D_80122428 != 0) {
            func_80100614(D_8012242C, D_80122430, D_80122434, *(u8 *)&D_80122438);
        }
        break;
    }
}

/* Fires the cues of the scene at fixed times. */
void func_80101364(u8 *scene) {
    u8 *target = *(u8 **)(scene + 0x24);
    s32 unused[2];

    if (*(s32 *)(scene + 0x10) == 0) {
        *(s16 *)(target + 0x15E) = 0x2108;
    }
    if (*(s32 *)(scene + 0x10) == 0x14A) {
        (*(u8 **)(scene + 0x2C))[0xC] = (*(u8 **)(scene + 0x30))[0xC] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x1AE) {
        target[9] = 1;
        target[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x1B8) {
        target[0xB] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x1EF) {
        (*(u8 **)(scene + 0x2C))[0xC] = (*(u8 **)(scene + 0x30))[0xC] = 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x219) {
        target[9] = 2;
        target[0xA] = 0;
    }
}

// Cue the linked actors at fixed points of the sequence.
void func_8010141C(u8 *work) {
    u8 *first;

    if (*(s32 *) (work + 0x10) == 0) {
        first = *(u8 **) (work + 0x28);
        first[0] |= 2;
        (*(u8 **) (work + 0x24))[9] = 3;
        (*(u8 **) (work + 0x24))[0xA] = 0;
    }
    if (*(s32 *) (work + 0x10) == 0x82) {
        u8 *eye = *(u8 **) (work + 0x2C);
        u8 *mouth = *(u8 **) (work + 0x30);
        mouth[0xC] = 1;
        eye[0xC] = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010148C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014BC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014EC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0x01F40000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xE3FF0000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0x01800000;
        M2C_FIELD(temp_v1, s16 *, 0x15E) = 0x4210;
    }
}

void *Effect_alloc();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101528(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = Effect_alloc();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s8 *, 0) = 1;
            M2C_FIELD(temp_v0, s8 *, 2) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = 0x1F4;
            M2C_FIELD(temp_v0, s16 *, 0x1E) = -0x1D50;
            M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0, s16 *, 0x20) = 0xEC;
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101598(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Cues the two linked actors at set points of the script timer. */
void func_801015C8(u8 *script) {
    u8 *actor;

    if (*(s32 *)(script + 0x10) == 0) {
        actor = *(u8 **)(script + 0x24);
        *(s16 *)(actor + 0x56) = 0x800;
        actor[9] = 7;
        actor[0xA] = 0;
    }
    if (*(s32 *)(script + 0x10) == 0x2D) {
        actor = *(u8 **)(script + 0x28);
        actor[9] = 1;
        actor[0xA] = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101618(void) {
}

/* Once idle, puts the two linked actors into their next steps. */
void func_80101620(u8 *work) {
    u8 *child;

    if (*(s32 *)(work + 0x10) == 0) {
        child = *(u8 **)(work + 0x24);
        child[9] = 8;
        child[0xA] = 0;
        *(s32 *)(child + 0x24) = 0xFC200000;
        child = *(u8 **)(work + 0x28);
        child[9] = 0;
        child[0xA] = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101660(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101668(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101670(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101678(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101680(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 9;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801016B0(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x28);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 9) = 3;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s32 *, 0x24) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(temp_a1, s8 *, 9) = 0;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
}

void func_8011877C(s16 *, s32, s32);

/* Creates the two fixed objects. */
void func_801016EC(u8 *actor) {
    s16 pos[4];

    if (*(s32 *)(actor + 0x10) == 0) {
        pos[0] = 0x260;
        pos[1] = -0x1D70;
        pos[2] = -0xF0;
        func_8011877C(pos, 0x250, 0x50);
        pos[0] = 0x1D0;
        pos[1] = -0x1D70;
        pos[2] = -0xB0;
        func_8011877C(pos, 0x250, 0x8E0);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101764(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFC380000;
        M2C_FIELD(temp_v1, s8 *, 9) = 0xA;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010178C(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101794(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0xB;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
        temp_v1 = M2C_FIELD(arg0, void **, 0x34);
        M2C_FIELD(temp_v1, u8 *, 0) = (u8) (M2C_FIELD(temp_v1, u8 *, 0) | 2);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 9) = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017E8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s32 *, 0x24) = 0xFE400000;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010180C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010183C(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101844(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 0xA) = 2;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101880(void) {
}

extern u8 D_8011B388[];
extern u8 D_8011B4B4[];
extern u8 D_8011BA4C[];

/* Loads the script messages and points the actor at its table. */
void func_80101888(u8 *actor) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_8011B4B4;
    for (i = 0; i < 0xE; i++) {
        Sce_actor_spawn(&D_8011B388[i * 0x14]);
    }
    *(u8 **)(actor + 0xA4) = D_8011BA4C;
}

/* Runs the object's act handler unless the object is dead. */
void func_8010190C(void *arg) {
    u8 *work = arg;
    if (work[8] != 0xFF) {
        (*(void (**)())(*(u8 **)(work + 0xA4) + 4))();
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

/* Runs a short scene: freeze the player, fade, play the script, then request a room change. */
void func_8010194C(void *arg) {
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
    M2C_UNK Screen_fade_start(M2C_UNK);
    void Sound_seq_stop_all(void);
    void Cd_xa_control(s32, s32, s32);
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move(void);
    void Sce_cue_update(void);
    s32 func_80042238(u8 *);
    void func_80042314(u8 *);
    void func_8010190C(void *);
    Scene_8010194C *scene = arg;

    switch (scene->step) {
    case 0:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    case 1:
        if (func_80042238(Player_work)) {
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
        func_80101888((u8 *)scene);
        scene->step++;
        break;
    case 6:
        if (Screen_fade_state == 0 && (Sce_skip_check() || scene->script == 0xFF)) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 7:
        func_8010190C(scene);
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
            func_80042314(Player_work);
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101B6C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xf) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
    }
}

extern void *D_8012243C;
extern void *D_80122440;
extern void *D_80122444;
extern void *D_80122448;
extern void *D_8012244C;
u8 *func_80116D60(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);

/* Spawns the event's effects around the second actor at set frames. */
void func_80101B9C(u8 *work) {
    u8 *target = *(u8 **)(work + 0x28);
    u16 x = *(u16 *)(target + 0x14);
    u16 y = *(u16 *)(target + 0x16);
    u16 z = *(u16 *)(target + 0x18);
    s16 pos[4];

    if (*(s32 *)(work + 0x10) == 0) {
        target[9] = 3;
        (*(u8 **)(work + 0x28))[0xA] = 0;
    }
    if (*(s32 *)(work + 0x10) == 0xE6) {
        pos[0] = x - 0x40;
        pos[1] = y - 0x174;
        pos[2] = z + 0x58;
        D_8012243C = func_80116D60((u16 *)pos, 1, 1, 0, -2, 0);
        pos[0] = -0x15E;
        pos[1] = -0x226;
        pos[2] = -0x384;
        D_8012244C = func_80116D60((u16 *)pos, 1, 1, 0, -2, 0);
    }
    if (*(s32 *)(work + 0x10) == 0xF0) {
        pos[0] = x + 0x7E;
        pos[1] = y - 0x180;
        pos[2] = z + 0x28;
        D_80122440 = func_80116D60((u16 *)pos, 1, 1, 0, -2, 0);
    }
    if (*(s32 *)(work + 0x10) == 0xF5) {
        pos[0] = x + 0x38;
        pos[1] = y - 0xE8;
        pos[2] = z + 0x78;
        D_80122444 = func_80116D60((u16 *)pos, 1, 1, 0, -2, 0);
    }
    if (*(s32 *)(work + 0x10) == 0x104) {
        pos[0] = x - 0x28;
        pos[1] = y - 0x128;
        pos[2] = z + 0xC4;
        D_80122448 = func_80116D60((u16 *)pos, 1, 1, 0, -2, 0);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101D80(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D88(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x23) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0x128) = 0xC;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101DAC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101DDC(void) {
}

void *Effect_alloc();
extern void *D_8012243C;
extern void *D_80122440;
extern void *D_80122444;
extern void *D_80122448;
extern void *D_8012244C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101DE4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
        Effect_free(D_8012243C);
        Effect_free(D_80122440);
        Effect_free(D_80122444);
        Effect_free(D_80122448);
        Effect_free(D_8012244C);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        temp_v0 = Effect_alloc();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s8 *, 0) = 1;
            M2C_FIELD(temp_v0, s8 *, 2) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = -0x100;
            M2C_FIELD(temp_v0, s16 *, 0x1E) = -0x2D8;
            M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0, s16 *, 0x20) = -0x370;
        }
    }
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101EF0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0x128) = 0xD;
        Obj_work_flag_change(0x40, 0x80);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F44(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80101F74(void) {
}

extern u8 Player_work[];
extern s8 D_800C3588;
extern u8 D_8011BB14[];
extern u8 D_8011BB3C[];
extern u8 D_8011BE44[];

/* Loads the scene's graphics and script. */
void func_80101F7C(u8 *actor) {
    s32 unused[2];

    Player_work[0] &= 0xFC;
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_8011BB3C;
    D_800C3588 = 2;
    Sce_actor_spawn(D_8011BB14);
    Sce_actor_spawn(D_8011BB14 + 0x14);
    *(u8 **)(actor + 0xA4) = D_8011BE44;
    actor[0xB] = 0;
    actor[0xA] = 0;
    *(s32 *)(actor + 0xC) = 0;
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

s32 func_80102018(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Runs a talk scene from its load to its end, then asks for the next area and frees the player. */
void func_80102058(void *arg) {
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
    extern M2C_UNK Screen_fade_start(M2C_UNK);
    extern s32 func_80042238(u8 *);
    extern void func_80042314(u8 *);
    extern s32 Sound_seq_stop_all();
    extern s32 Cd_xa_control();
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_skip_check();
    extern s32 Sce_camera_move();
    extern s32 Sce_cue_update();
    extern s32 func_8005D7C0();
    extern s32 func_8005D9EC();
    extern s32 func_80102018();
    u8 *scene = arg;

    switch (scene[4]) {
    case 0:
        func_8005D7C0();
        if (func_80042238(Player_work) != 0) {
            scene[4]++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        Cd_xa_play(0x20000001);
        scene[4]++;
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            *(s32 *)(scene + 0xC) = 0x1E;
            scene[4]++;
        }
        break;
    case 3:
        if (--*(s32 *)(scene + 0xC) == 0) {
            scene[4]++;
        }
        break;
    case 4:
        func_80101F7C(scene);
        scene[4]++;
    case 5:
        if (Screen_fade_state == 0 && (scene[8] == 0xFF || Sce_skip_check() != 0)) {
            Screen_fade_start(0xA);
            scene[4]++;
        }
    case 6:
        func_80102018(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene[4] == 6 && Screen_fade_state == 0) {
            func_8005D9EC();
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
            scene[0] = 0;
            Cd_xa_control(0, 1, 0);
            Player_work[0] |= 1;
            func_80042314(Player_work);
        }
        break;
    }
}

s32 rand(void);
extern s32 (*Actor03_mode_tbl[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void Actor03_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    Actor03_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x328;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 4)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x50, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_8011BED4[];

/* Set up the actor: clear its motion, load its health, pick a first state. */
void Actor03_init(u8 *work) {
    u8 *st = work + 0x328;
    s32 health;
    s32 y;

    work[0] |= 2;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    Obj_model_set(work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    if (work[3] & 0x20) {
        M2C_FIELD(work, s16 *, 0x328) = 0;
    } else {
        M2C_FIELD(work, s16 *, 0x328) = 0xE;
    }
    M2C_FIELD(st, s32 *, 4) = 0;
    if (work[0xC] & 0x10) {
        M2C_FIELD(st, s16 *, 6) = 1;
    }
    M2C_FIELD(st, s32 *, 8) = 0;
    M2C_FIELD(st, s32 *, 0x14) = 0;
    M2C_FIELD(st, s32 *, 0x18) = 0;
    Sight_probe_init(st + 0x24, ((u8 (*)[16])Actor_param_tbl[work[2]])[M2C_FIELD(st, s16 *, 6)][0xF], -0x60);
    M2C_FIELD(st, s16 *, 0x34) = 0;
    M2C_FIELD(st, s16 *, 0x36) = 0;
    M2C_FIELD(st, s16 *, 0x38) = 4;
    M2C_FIELD(st, u16 *, 0x3A) = M2C_FIELD(work, u16 *, 0x1A);
    M2C_FIELD(st, s32 *, 0x40) = 0;
    M2C_FIELD(st, s16 *, 0x44) = 0;
    M2C_FIELD(st, s32 *, 0x48) = 0;
    health = ((u8 (*)[16])Actor_param_tbl[work[2]])[M2C_FIELD(st, s16 *, 6)][8] * 16;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = health * ((work[0xF] & 0x7F) + 1);
    M2C_FIELD(work, u8 **, 0x78) = D_8011BED4;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    if (work[3] & 0x40) {
        work[8] = 1;
        work[9] = 8;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        M2C_FIELD(work, u16 *, 0x16) += 0x20;
        M2C_FIELD(work, s32 *, 0x20) = M2C_FIELD(work, u16 *, 0x16) << 16;
        Obj_anim_set(work, 0xC, 0);
    } else {
        y = func_80048E6C(work);
        M2C_FIELD(work, s16 *, 0x16) = y;
        M2C_FIELD(work, s32 *, 0x20) = y << 16;
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
    }
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
}

M2C_UNK Sound_call2();
s32 Sight_probe_check();
void Actor_free();
void func_80047228(void *, void *, s32);
s32 func_80103FAC();
s32 func_801041B0();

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

/* The enemy's update. It notes whether it can see the player (flag 0x10),
   takes a pending hit (flag 2), runs the current routine from the table,
   and when the routine reports that it is done (flag 1) picks the next
   one. Three countdowns run every frame. When flag 0x40 is set and its
   fuse runs out, the enemy bursts and is removed. */
void Actor03_play(Actor_80102600 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_80102600 *work = &actor->work;

    if (!(actor->kind & 0x20) && ((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= ~0x10;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))func_801041B0)(actor);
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
                ((s32 (*)(void *))func_80103FAC)(actor);
            }
            break;
        default:
            if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))func_80103FAC)(actor);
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
        ((void (*)(void *, void *, s32))func_80047228)(actor, &actor->centre, work->move);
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
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();

void Actor03_free(void) {
    Actor_free();
}

/* Waits out a delay or a story flag, then moves to the next routine. */
void Actor03_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);
    s32 ready;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (actor[3] & 0x80) {
            actor[0xA] = 2;
        }
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32C) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
        actor[3] &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x328) |= 0x20;
        if (actor[3] & 0x20) {
            ready = Sce_flag_test(*(u16 *)(actor + 0x362));
        } else {
            if (*(u32 *)(actor + 0x80) <= 0x31FFFF) {
                goto advance;
            }
            ready = *(s32 *)(actor + 0x33C) & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

extern u16 Player_pos;
s32 Vec_turn_step();

/* Turning state: on the first call works out a turn speed from the angle to the target, then counts a timer down and turns the actor each call. */
void Actor03_act1(void *arg) {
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
/* Walk forward; return to the start when the floor height changes too much. */
void Actor03_act2(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x330) = 0;
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB0, actor + 0x14);
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->hit & 0xF00) {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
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
M2C_UNK Obj_move_by_heading();
s32 func_8004B414();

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

/* A jumping attack. Stages 0 to 2 are the wind-up, 3 and 4 the leap toward
   the player, turning at a rate that starts when four frames are left, and
   5 the landing. The leap is called off if the actor is hit, and it is put
   back where it was if the ground under it changes height by more than 32
   in one frame. */
void Actor03_act3(Actor_80102C9C *actor) {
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
            work->ground = ((s32 (*)(void *))func_8004B414)(actor);
            actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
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

void func_80104078();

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
    ((s32 (*)(void *))func_8004B414)(actor); \
    actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor); \
    actor->fixed.y = actor->pos.y << 16; \
    if (ABS_80102FC0(actor->pos.y - actor->prevPos.y) > 0x20) { \
        actor->pos = actor->prevPos; \
        actor->fixed = actor->prevFixed; \
    }

/* A short charge: step back for 14 frames, wait, attack (stage 2 starts the
   hit), slow down over 12 frames, then run on for 7 and rest. */
void Actor03_act4(Actor_80102FC0 *actor) {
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
        ((void (*)(void *))func_80104078)(actor);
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

/* Knocked back. Stage 0 throws the actor away from the way it faces; stage
   1 slides it for up to 115 frames, falling while there is no floor under
   it and bouncing its speed off any wall it touches; stage 2 ends the move.
   It also ends early when the actor is hit, or at once if it has no power
   left. The two starting speeds are shifted as unsigned values: the original
   uses a logical shift there. */
void Actor03_act5(Actor_8010324C *actor) {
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
                if (actor->pos.y != ((s32 (*)(void *))func_80048E6C)(actor)) {
                    actor->fixed.y += actor->speedY << 16;
                    actor->speedY += actor->gravity;
                } else {
                    actor->speedY = 0x20;
                }
                actor->fixed.z += actor->speedZ << 16;
                ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            }
            if ((work->ground = ((s32 (*)(void *))func_8004B414)(actor)) != 0) {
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

s32 func_8004B414(void *);

/* Leap: rise for ten ticks, drift, and flag the landing. */
void Actor03_act6(u8 *work) {
    u8 *st = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 6;
        M2C_FIELD(work, s16 *, 0x32C) = 0xA;
        M2C_FIELD(work, s16 *, 0x330) = 0;
        /* fallthrough */
    case 1:
        if (--M2C_FIELD(st, s16 *, 4) < 0) {
            work[0xA] = 2;
        } else {
            M2C_FIELD(work, s16 *, 0x46) = 0xA - M2C_FIELD(st, s16 *, 4);
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(work, 0, M2C_FIELD(work, s16 *, 0x46) << 7, 0);
        if ((func_8004B414(work) & 0x1000) && M2C_FIELD(st, s16 *, 4) < 0) {
            M2C_FIELD(st, u16 *, 0) |= 1;
        }
        break;
    }
}

extern u16 Player_pos;
extern u8 D_8011BEE0[];
extern u8 D_8011BEE1[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80103654;

/* Bounces the thrown actor a few times, then tracks the player. */
void Actor03_act7(u8 *actor) {
    BounceState_80103654 *state = (BounceState_80103654 *)(actor + 0x328);
    s32 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = D_8011BEE0[0];
        *(s16 *)(actor + 0x330) = 0;
        state->flags &= 0xFFF7;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor[0xA] = 2;
        }
    case 2:
        state->timer--;
        *(s16 *)(actor + 0x46) = (D_8011BEE1[actor[0xB]] - state->timer) << 3;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = func_8004B414(actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                *(s16 *)(actor + 0x44) = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, actor + 0x14);
                actor[0xB] += 2;
                if (actor[0xB] < 0xA) {
                    actor[0xA] = 1;
                    *(s16 *)(actor + 0x44) = -0x10;
                    actor[0xAC]++;
                    state->timer = D_8011BEE0[actor[0xB]];
                    state->flags |= 8;
                } else if (*(s16 *)(actor + 0x6E) <= 0) {
                    state->flags |= 1;
                } else {
                    actor[0xA] = 3;
                    actor[0xAC] = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--*(u16 *)(actor + 0x32C) < 0) {
            *(u16 *)(actor + 0x328) |= 9;
        } else {
            turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80);
            *(s16 *)(actor + 0x36C) = turn;
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        break;
    }
}

extern u8 D_8011BEEC[];
extern u8 D_8011BEF8[];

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

/* A run of hops. Each hop reads its length and its height from a table of
   byte pairs; landing starts the next hop until the table's fifth pair,
   after which the actor turns toward the player for a while (or simply
   ends the move when it has no life left). Kind bit 0x40 uses the slower,
   shorter table. */
void Actor03_act8(Actor_8010388C *actor) {
    Work_8010388C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0xC;
        work->pause = 0;
        work->flags &= ~8;
        if (actor->kind & 0x40) {
            actor->speed = 8;
            work->steps = (u8 *)&D_8011BEF8;
            work->timer = work->steps[0];
            work->count = 7;
            work->pause = ((Move_8010388C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
        } else {
            actor->speed = 0x10;
            work->steps = (u8 *)&D_8011BEEC;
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
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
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

/* Walks toward the player, turning a little each frame. It hands over to
   another routine when the player is far away (3), when a wall or a step
   in the ground stops it (1), when the player is very close (10), or when
   the player is close and nearly straight ahead (4). Otherwise it marks
   the move as finished unless flag 0x10 holds it. */
void Actor03_act9(Actor_80103B58 *actor) {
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
        work->hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB0, pos);
        }
        actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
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
/* Chase the player for a while, staying on level ground. */
void Actor03_act10(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *) (actor + 0x32C) = 0x2D;
        *(s16 *) (actor + 0x330) = ((u8 *) (*(s16 *) (actor + 0x32E) * 0x10 + Actor_param_tbl[actor[2]]))[0xA];
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB5, actor + 0x14);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *) (actor + 0x56), 0x20);
        state->turn = turn;
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        }
        break;
    }
}

extern u8 D_8011BF04[];

/* Choose the next move from a weighted table: straight, left, right or stop. */
s32 func_80103FAC(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(work, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011BF04[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    M2C_FIELD(work, s16 *, 0xA) = 0;
    switch (i) {
    case 0:
        M2C_FIELD(work, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x66) = 0x10;
        break;
    case 2:
        M2C_FIELD(work, s16 *, 0x66) = -0x10;
        break;
    default:
        work[9] = 0;
        break;
    }
    return 1;
}

M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
s8 *Shot_alloc();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104078(void *arg0) {
    s8 *temp_v0;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_s1;

    temp_v0 = Shot_alloc();
    temp_s1 = arg0 + 0x328;
    M2C_FIELD(arg0, s8 **, 0x374) = temp_v0;
    if (temp_v0 != NULL) {
        *temp_v0 = 1;
        if (M2C_FIELD(arg0, s16 *, 0x32E) == 0) {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 6;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 0;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFC40000);
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x9C) = 0x20;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0xA0) = 0x10;
            Sound_call2(0xB2, arg0 + 0x14);
        } else {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 9;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 3;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFB00000);
        }
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x24);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), u16 *, 0x64) = (u16) M2C_FIELD(arg0, u16 *, 0x56);
        temp_a1 = M2C_FIELD(temp_s1, void **, 0x4C);
        Vec_fixed_to_short(temp_a1 + 0x1C, temp_a1 + 0x14);
        temp_a1_2 = M2C_FIELD(temp_s1, void **, 0x4C);
        Vec_move_by_heading(temp_a1_2 + 0x14, temp_a1_2 + 0x1C, (s16) M2C_FIELD(temp_a1_2, u16 *, 0x64), 0x6E0, 0, 0);
    }
}

extern u8 D_8011BF08[];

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

/* Takes a hit. The low 24 bits of the hit word are the damage. A hit that
   cannot hurt only makes a sound. Otherwise life goes down, and while the
   actor is open to being knocked back (flag 8) the damage adds up: a heavy
   hit, or enough small ones, throws it backward or forward depending on
   which side the hit came from; smaller ones make it flinch. */
s32 func_801041B0(Actor_801041B0 *actor) {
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
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)((void *)&D_8011BF08, &work->from);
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

M2C_UNK func_801044B4();
M2C_UNK func_80104808();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0A_r2_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80104808();
        return;
    }
    func_801044B4();
}

/* Sets up the actor's size, colour and facing, then advances its state. */
M2C_UNK func_801044B4(work)
    u8 *work;
{
    Obj_model_set(work, 0);
    *(s16 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15A) = 0x200;
    *(s16 *)(work + 0x158) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    work[0xAC] = 0;
    *(s16 *)(work + 0x56) = 0xC00;
    Obj_anim_set(work, work[0xAC], 0);
    work[8]++;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80104524(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010452C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0xC) = 0x1F4;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

extern u8 *D_80122450;
extern u8 *D_80122454;
void *func_801185BC(s32 owner, s16 x, s16 y, s16 z, u8 kind);

/* When the timer runs out spawns a mirrored pair, and keeps sinking. */
void func_80104544(u8 *actor) {
    if (--*(s16 *)(actor + 0xC) == 0) {
        *(s16 *)(actor + 0xC) = 0x80;
        D_80122450 = func_801185BC((s32)actor, 0x14A, 0xA, 0x244, 0);
        D_80122454 = func_801185BC((s32)actor, -0x14A, 0xA, 0x244, 0);
        actor[0xA]++;
    }
    *(s32 *)(actor + 0x20) += 0xFFFCF8B0;
}

/* Counts down, opening and closing the pair of side pieces on the way. */
void func_801045EC(u8 *actor) {
    if ((s16)--*(u16 *)(actor + 0xC) == 0x1C) {
        D_80122450[8] = 2;
        D_80122454[8] = 2;
        D_80122450 = func_801185BC((s32)actor, 0x14A, 0xA, 0x244, 1);
        D_80122454 = func_801185BC((s32)actor, -0x14A, 0xA, 0x244, 1);
    }
    if (*(s16 *)(actor + 0xC) == 4) {
        func_801185BC((s32)actor, 0x14A, 0xA, 0x208, 2);
        func_801185BC((s32)actor, -0x14A, 0xA, 0x208, 2);
    }
    if (*(s16 *)(actor + 0xC) == 0) {
        D_80122450[8] = 2;
        D_80122454[8] = 2;
        actor[0xA]++;
    }
    *(s32 *)(actor + 0x20) += 0xFFFEF8B0;
    *(u16 *)(actor + 0x56) += 3;
}

/* Turns the actor and moves it forward. */
void func_80104730(u8 *actor) {
    *(u16 *)(actor + 0x56) += 0xC;
    Obj_move_by_heading(actor, 0x900, -0xFA, 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104764(s32 arg0) {
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

extern u8 *Scene_actors;
extern void (*D_8011BF10[])(void *);
void func_80053158(u8 *, void *);

/* Remembers the pose, runs the current step and draws the actor. */
void func_8010478C(u8 *actor) {
    *(s32 *)(actor + 0x34) = *(s32 *)(actor + 0x1C);
    *(s32 *)(actor + 0x38) = *(s32 *)(actor + 0x20);
    *(s32 *)(actor + 0x3C) = *(s32 *)(actor + 0x24);
    *(s32 *)(actor + 0x5C) = *(s32 *)(actor + 0x54);
    *(s32 *)(actor + 0x60) = *(s32 *)(actor + 0x58);
    D_8011BF10[actor[0xA]](actor);
    func_80053158(Scene_actors, actor);
}

void Vec_fixed_to_short(void *, void *);
extern s32 (*D_8011BF24[])();

M2C_UNK func_80104808(void *arg0) {
    D_8011BF24[((UpdateActor *)arg0)->step](arg0);
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    Obj_anim_step(arg0);
}

extern s32 (*Actor19_mode_tbl[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void Actor19_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x34a) = rand();
    Actor19_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 4)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x30, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 D_8011BF50[];
s32 Sce_flag_test(M2C_UNK);
void Sight_probe_init(u8 *, s32, s32);

/* Sets up the actor; it starts differently depending on its kind and event flag. */
void Actor19_init(u8 *work) {
    s32 height;
    s32 hp;
    u8 **table;

    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(u16 *)(work + 0x348) = 0xE;
    *(s32 *)(work + 0x34C) = 0;
    *(s32 *)(work + 0x350) = 0;
    table = (u8 **)(work[2] * 4 + (s32)Actor_param_tbl);
    *(s32 *)(work + 0x35C) = 0;
    *(s32 *)(work + 0x360) = 0;
    Sight_probe_init(work + 0x36C, (*table)[0xF], -0x60);
    *(u16 *)(work + 0x37C) = *(u16 *)(work + 0x1A);
    *(s16 *)(work + 0x37E) = 4;
    *(s16 *)(work + 0x1A) = 0;
    hp = Actor_param_tbl[work[2]][8];
    *(u8 **)(work + 0x78) = D_8011BF50;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = hp;
    switch (work[3]) {
    case 0:
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        if (!Sce_flag_test(*(u16 *)(work + 0x37C))) {
            work[8] = 1;
            work[9] = 4;
            work[0xA] = 0xFF;
            work[0xB] = 0;
            work[0] &= 0xFD;
            Obj_anim_set(work, 0, 0);
            *(u16 *)(work + 0x348) = (*(u16 *)(work + 0x348) | 0x40) & 0xFFF9;
            break;
        }
    default:
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        work[8] = 1;
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        *(s16 *)(work + 0x66) = 0;
        break;
    }
    *(s16 *)(work + 0x15E) = 0x4210;
}

void func_80047148(void *, void *);
s32 func_80105D10(u8 *work);
s32 func_80105DEC(u8 *actor);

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

/* Runs one frame of the enemy: looks for the player, runs its routine, picks the next one and burns its fuse. */
void Actor19_play(void *arg) {
    extern void (*Actor19_act_tbl[])();
    Actor_80104BE4 *actor = arg;
    Work_80104BE4 *work = &actor->work;
    Effect_80104BE4 *effect;

    if (work->flags & 0x20) {
        if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
            work->flags |= 0x10;
        } else {
            work->flags &= 0xFFEF;
        }
    }
    if (work->flags & 2) {
        ((void (*)(void *))func_80105DEC)(actor);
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
                ((void (*)(void *))func_80105D10)(actor);
            }
            break;
        default:
            ((void (*)(void *))func_80105D10)(actor);
            break;
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if ((work->flags & 0x80) && --work->fuse < 0) {
        effect = ((void *(*)(void))Effect_alloc)();
        if (effect != 0) {
            effect->kind = 5;
            effect->size = 0x80;
            effect->look = 0x41;
            effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *))func_80047148)(actor, actor->centre);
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

void Actor19_free(void) {
    Actor_free();
}

#include "stage_w3_timer.h"

/* Runs a short timed state and raises the done flag. */
void Actor19_act0(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        timer->time = 0x3C;
        timer->step = 0;
        timer->flags &= 0xFFDF;
    case 1:
        if (--timer->time < 0) {
            timer->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_step_back.h"
#define W4S ((StepBackActor *)work)
/* Walks the actor forward, turning back at walls and ledges. */
void Actor19_act1(u8 *work) {
    u8 *state = work + 0x348;
    s32 hit;
    s32 drop;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(work + 0x44) = 0x30;
        *(s16 *)(work + 0x4C) = 4;
        *(s16 *)(work + 0x34C) = 0x32;
        *(s16 *)(work + 0x34E) = 0x19;
        *(s16 *)(work + 0x350) = 0;
        *(u16 *)(work + 0x348) &= 0xFFDF;
    case 1:
        if (--*(s16 *)(state + 6) < 0) {
            *(s16 *)(state + 6) = 0x19;
            *(s16 *)(work + 0x44) = 0x30;
        }
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), 0, 0);
        *(s16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        hit = func_8004B414(work);
        W4S->pos.y = func_80048E6C(work);
        W4S->fpos.y = W4S->pos.y << 16;
        if (hit & 0xF00) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        drop = W4S->pos.y - W4S->prevPos.y;
        if (drop > 0x20) {
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
            work[9] = 4;
            *(s16 *)(work + 0xA) = 0;
            return;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && W4S->prevPos.y - W4S->pos.y > 0x20)) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        if (--*(s16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

#include "stage_w5_vec.h"

/* Walks toward the player, turning back at walls and ledges. */
void Actor19_act2(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *player = Player_work;
    s32 hit;
    s32 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        *(u16 *)(actor + 0x44) = 0x100;
        *(u16 *)(actor + 0x4C) = 0x10;
        *(s16 *)(actor + 0x34C) = 0xC;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)(actor + 0x44) = 0x100;
            *(s16 *)(st + 4) = 0xC;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x30)) & 0xFFF;
        Obj_move_by_heading(actor, actor[0xA6], 0, 0);
        *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        if (hit & 0xF00) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
        }
        if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20) {
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
            actor[9] = 4;
            *(u16 *)(actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        if ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0 && *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20) || (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0 && *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20)) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
            *(W5Vec16 *)(actor + 0x14) = *(W5Vec16 *)(actor + 0x2C);
            *(W5Vec32 *)(actor + 0x1C) = *(W5Vec32 *)(actor + 0x34);
        }
        if (*(u32 *)(actor + 0x80) <= 0x1E847) {
            if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x40, player + 0x1C, *(s16 *)(player + 0x56), 0x400) != 0) {
                actor[9] = 5;
                *(u16 *)(actor + 0xA) = 0;
                actor[0xAC] = actor[0xAD];
                break;
            }
        }
        if (!(*(u16 *)st & 0x10)) {
            *(u16 *)st = (*(u16 *)st | 1) & 0xFFDF;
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

/* A jump back, a few poses of random length and a step forward again. The
   actor poses fewer times when it faces the player. A move that would climb
   or drop more than 0x20 is undone. */
void Actor19_act3(void *arg) {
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
                ((s32 (*)(void *))func_8004B414)(actor);
                actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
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
        ((s32 (*)(void *))func_8004B414)(actor);
        actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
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

M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);

#include "stage_hop_debris.h"

/* Debris that waits for its flag, then hops and settles. */
void Actor19_act4(u8 *actor) {
    HopDebris *debris = (HopDebris *)(actor + 0x348);
    s32 hit;

    switch (actor[0xA]) {
    case 0xFF:
        if (Sce_flag_test(*(u16 *)(actor + 0x37C)) == 0) {
            break;
        }
        actor[0] |= 2;
        *(u16 *)(actor + 0x348) |= 6;
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        if (debris->flags & 0x40) {
            *(s16 *)(actor + 0x44) = (debris->random & 3) << 7;
            *(s16 *)(actor + 0x46) = (-(debris->random & 0x30) + 1) << 4;
            *(s16 *)(actor + 0x4E) = (((debris->random >> 3) & 6) + 1) << 4;
            debris->flags &= 0xFFBF;
        } else {
            *(s16 *)(actor + 0x44) = 0x200;
            *(s16 *)(actor + 0x46) = -0x100;
            *(s16 *)(actor + 0x4E) = 0x40;
            *(u16 *)(actor + 0x56) &= 0xFFF;
        }
        debris->timer = 0x10;
        debris->bounces = 0;
        debris->unk08 = 0;
        debris->flags &= 0xFFD7;
    case 2:
        if ((s16)--debris->timer < 0) {
            actor[0xA] = 1;
            *(s16 *)(actor + 0x44) = 0x88;
            *(s16 *)(actor + 0x46) = -0xF0;
            *(s16 *)(actor + 0x4E) = 0x30;
        }
    case 1:
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        hit = func_8004B414(actor);
        if (hit & 0xF00) {
            *(s16 *)(actor + 0x44) = 0;
        }
        if (hit & 0x1000) {
            if ((s16)++debris->bounces == 1) {
                actor[0xA] = 2;
                actor[0xAC] = 5;
                *(s16 *)(actor + 0x44) = 0xF0;
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x4E) = 0;
                debris->timer = 2;
            } else {
                debris->flags |= 9;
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

/* A leap: crouches back, jumps, falls along a curve until it lands, then
   slides to a stop. A step that would change the ground height by more than
   0x20 is taken back; hitting something in the air turns the actor round. */
void Actor19_act5(void *arg) {
    Actor_80105974 *actor = arg;
    Work_80105974 *work = &actor->work;
    s32 hit;
    s32 y;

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
            ((s32 (*)(void *))func_8004B414)(actor);
            y = ((s32 (*)(void *))func_80048E6C)(actor);
            actor->pos.y = y;
            actor->fine.y = y << 16;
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
            ((s32 (*)(void *))func_8004B414)(actor);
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
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit & 0xF00) {
            actor->speed = 0;
        }
        if (hit & 0x1000) {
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
        ((s32 (*)(void *))func_8004B414)(actor);
        y = ((s32 (*)(void *))func_80048E6C)(actor);
        actor->pos.y = y;
        actor->fine.y = y << 16;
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

extern u8 D_8011BF5C[];

/* Picks the actor's next move from a random roll. */
s32 func_80105D10(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = *(u16 *)(work + 0x34A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_8011BF5C[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 1;
    switch (i) {
    case 0:
        work[9] = 3;
        break;
    case 1:
        *(s16 *)(work + 0x66) = 0;
    case 2:
        *(s16 *)(work + 0x66) = 0x10;
        break;
    case 3:
        *(s16 *)(work + 0x66) = -0x10;
        break;
    }
    return 1;
}

#include "stage_effect_pos.h"
extern EffectPos D_801000CC;
M2C_UNK Sound_call2(M2C_UNK, void *);
s32 Vec_heading(void *, void *);

/* Applies a pending hit: takes damage, builds up stagger and turns the actor to react. */
s32 func_80105DEC(u8 *actor) {
    EffectPos spot = D_801000CC;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;
    s16 turn;

    damage = hit & 0xFFFFFF;
    if (damage) {
        if (hit & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFD) | 0x88;
                damage = Actor_param_tbl[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x348) & 8) {
                *(u16 *)(actor + 0x352) += damage;
                if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                    if (*(u16 *)(state + 0x22) & 1) {
                        angle = Vec_heading(actor + 0x14, state + 0x1C);
                        turn = angle;
                        if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                            /* The nested loops only weigh this use, which puts turn in a0. */
                            do { do { *(s16 *)(actor + 0x56) = turn; } while (0); } while (0);
                        } else {
                            *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        *(u16 *)(actor + 0x56) = Vec_heading(&spot, state + 0x1C);
                    }
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    *(u16 *)(state + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            } else {
                if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            }
            *(u16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

M2C_UNK func_8010606C();
M2C_UNK func_80106218();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor1D_r2_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80106218();
        return;
    }
    func_8010606C();
}

typedef struct { s16 x; s16 y; s16 z; u16 heading; u16 f8; u16 fA; u16 fC; u16 period; } Spawn8010606C;
extern Spawn8010606C D_8011BF60[];

// Place the actor from its table entry and set up its cycle.
M2C_UNK func_8010606C(actor)
    u8 *actor;
{
    s32 period;
    s16 d;

    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *) (actor + 0x1C) = D_8011BF60[actor[3]].x << 16;
    *(s32 *) (actor + 0x20) = D_8011BF60[actor[3]].y << 16;
    *(s32 *) (actor + 0x24) = D_8011BF60[actor[3]].z << 16;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    *(u16 *) (actor + 0x44) = D_8011BF60[actor[3]].f8;
    *(s16 *) (actor + 0x46) = 0;
    *(s16 *) (actor + 0x48) = 0;
    *(u16 *) (actor + 0x56) = D_8011BF60[actor[3]].heading;
    actor[0xAC] = 0;
    Obj_anim_set(actor, 0, 0);
    *(s16 *) (actor + 0x158) = *(s16 *) (actor + 0x15A) = *(s16 *) (actor + 0x15C) = 0x200;
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(s16 *) (actor + 0x1E0) = 0;
    period = D_8011BF60[actor[3]].period;
    d = period;
    *(s16 *) (actor + 0x1E4) = 0x1000 / d;
    *(u16 *) (actor + 0x1E2) = period;
    *(u16 *) (actor + 0x1E6) = D_8011BF60[actor[3]].fC;
    *(u16 *) (actor + 0x1D8) = D_8011BF60[actor[3]].fA;
    *(u16 *) (actor + 0x1DA) = D_8011BF60[actor[3]].y;
    actor[8]++;
}

/* Moves forward while turning and bobbing on a sine wave. */
M2C_UNK func_80106218(u8 *actor) {
    s32 rsin(s32);
    s32 wave;
    s16 next;
    s16 rest;
    s32 unused[2];

    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + *(u16 *)(actor + 0x1D8)) & 0xFFF;
    wave = rsin(*(s16 *)(actor + 0x1E4) * *(s16 *)(actor + 0x1E0));
    next = *(u16 *)(actor + 0x1E0) + 1;
    rest = next % *(s16 *)(actor + 0x1E2);
    *(s16 *)(actor + 0x1E0) = next;
    *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x1DA) + ((*(s16 *)(actor + 0x1E6) * wave) >> 12);
    *(s16 *)(actor + 0x1E0) = rest;
    Obj_anim_step((UpdateActor *)actor);
}

extern void (*Actor1F_mode_tbl[])(UpdateActor *);

/* Per-frame update: keeps the previous pose, runs the routine and draws its trail. */
void Actor1F_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x34A) = rand();
    Actor1F_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (M2C_FIELD(st, u16 *, 0) & 0x20) {
        ScaleMatrix((u8 *)actor + 0x208, st + 0x34);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
    if (M2C_FIELD(st, u16 *, 0) & 8) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x50, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0x80);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 D_8011C014[];

/* Sets up the actor on its first frame. */
void Actor1F_init(u8 *actor) {
    s32 health;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x37C) = 0x1000;
    *(s32 *)(actor + 0x380) = 0x1000;
    *(s32 *)(actor + 0x384) = 0;
    *(s16 *)(actor + 0x348) = 0x2C;
    *(s32 *)(actor + 0x34C) = 0;
    *(s32 *)(actor + 0x350) = 0;
    *(s32 *)(actor + 0x35C) = 0;
    *(s32 *)(actor + 0x360) = 0;
    Sight_probe_init(actor + 0x36C, 0, -0x60);
    health = Actor_param_tbl[actor[2]][8];
    *(u8 **)(actor + 0x78) = D_8011C014;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s16 *)(actor + 0x6E) = health;
    *(s16 *)(actor + 0xB0) = health;
    *(s16 *)(actor + 0xB2) = health;
    Obj_anim_set(actor, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s8 *)(actor + 0xFF) = -1;
}

s32 func_80106800(u8 *work);
extern void (*Actor1F_act_tbl[])(u8 *);

/* Runs the current action and picks the next one when it reports done. */
void Actor1F_play(u8 *actor) {
    u8 *state = actor + 0x348;

    if ((*(u16 *)(actor + 0x348) & 0x40) && Sight_probe_check(actor + 0x36C, (UpdateActor *)actor)) {
        *(u16 *)(actor + 0x348) |= 0x10;
    } else {
        *(u16 *)state &= 0xFFEF;
    }
    if (*(u16 *)state & 2) {
        func_80106800(actor);
    }
    Actor1F_act_tbl[actor[9]](actor);
    if (*(s16 *)(state + 0xA) != 0) {
        (*(s16 *)(state + 0xA))--;
    }
    if (*(u16 *)state & 1) {
        switch (actor[9]) {
        case 0:
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
            break;
        case 1:
            actor[2] = 3;
            actor[3] = 0x40;
            *(s32 *)(actor + 8) = 0;
            *(s16 *)(actor + 0xA) = 0;
            break;
        default:
            *(s16 *)(actor + 0xA) = 0;
            break;
        }
        *(u16 *)state &= 0xFFFE;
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

void Actor1F_free(void) {
    Actor_free();
}

/* Waits, then flags the actor once it is close enough. */
void Actor1F_act0(u8 *actor) {
    u8 *st = actor + 0x348;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (*(u32 *)(actor + 0x80) <= 0x4E200) {
            *(u16 *)st |= 1;
        }
        break;
    }
}

/* Waits, then lurches forward and speeds up. */
void Actor1F_act1(u8 *actor) {
    u8 *sub = actor + 0x348;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        actor[0xFF] = 0;
        *(s16 *)(actor + 0x34C) = 8;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if ((s16)--*(u16 *)(sub + 4) < 0) {
            Obj_move_by_heading(actor, 0x200, 0, 0);
            *(s32 *)(sub + 0x3C) += 0x800;
            *(u16 *)sub |= 1;
        } else {
            Obj_move_by_heading(actor, 0x40, 0, 0);
            *(s32 *)(sub + 0x3C) += 0x100;
        }
        break;
    }
}

/* Takes pending damage and knocks the actor out at zero health. */
s32 func_80106800(u8 *work) {
    s32 damage = *(s32 *)(work + 0x35C) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(work + 0x35C) & 0x18000000) {
            Sound_call2(0xA3, work + 0x14);
            *(u16 *)(work + 0xB2) = *(u16 *)(work + 0x6E);
            *(u16 *)(work + 0x6E) -= damage;
            if (*(s16 *)(work + 0x6E) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                *(u16 *)(work + 0x348) = (*(u16 *)(work + 0x348) & 0xFFFD) | 4;
            }
            *(s16 *)(work + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

extern void (*D_8011C020[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8011C020[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *func_801074F0(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 D_8011C03C[];
extern u8 D_8011C048[];

/* Initialises the actor, its trail point offset and its health-like value. */
void func_80106974(u8 *actor) {
    Bytes8_80106974 out;
    s32 value;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(void **)(actor + 0x78) = D_8011C048;
    *(void **)(actor + 0x10) = D_8011C03C;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    Sight_probe_init(actor + 0x328, 0, -0x60);
    func_801074F0(&out, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = out;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    value = Actor_param_tbl[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = value;
    *(s16 *)(actor + 0xB0) = value;
    *(s16 *)(actor + 0xB2) = value;
}

RODATA_FILE(04);
RODATA_WORDS(D_801000CC, "0x00000000, 0x00000000");
extern s32 Moji_flag;
M2C_UNK Sce_flag_on(M2C_UNK);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
s32 func_801073A4(void *arg0);
s32 func_801073F0(u8 *actor);
s32 func_80042238(u8 *);
void func_80042314(u8 *);
void func_8005C150(s32, s32, s32, s32);
void func_80063BC8(void *, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80106B10;

/* A character who gives the player something when spoken to. Each value of
   actor[8] is one step: get ready, wait until the player talks to it, freeze
   the player, play the hand-over, give the thing, talk again, let go.
   What is given comes from three bytes of the actor: 0xD says what kind (none,
   a plain thing, or with bit 0x80 an amount of money whose low byte is 0xE),
   0xE which one, and 0xC the scenario flag that is set afterwards.
   `kind` and `item` are one-byte variables that are also tested as whole
   numbers; the compiler keeps a second copy of each (the `move` after the
   `lb`) and sets aside eight bytes of stack for each. A draft that needs a
   spare array to reach the frame size is missing a variable like these. */
void func_80106B10(u8 *actor) {
    TalkState_80106B10 *state = (TalkState_80106B10 *)(actor + 0x308);
    u8 *player = Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor[8]) {
    case 0:
        func_80106974(actor);
        actor[8]++;
    case 1:
        if (func_801073A4(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor[8]++;
    case 2:
        if (*(u8 **)(player + 0x184) == actor) {
            if (func_801073F0(actor) & 0xFF) {
                actor[8]++;
            } else {
                *(u8 **)(player + 0x184) = NULL;
            }
        }
        break;
    case 3:
        if (func_80042238(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0x448] = 0x30;
            *(s32 *)(player + 0xC) = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor[0] |= 1;
            actor[6] |= 1;
            actor[8]++;
        }
        break;
    case 4:
        actor[8]++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, actor + 0x14);
        } else {
            actor[8]++;
        }
        actor[8]++;
        break;
    case 7:
        if (func_801073A4(actor) & 0xFF) {
            kind = actor[0xD];
            if (kind == 0) {
                func_80063BC8(actor + 0x14, 2, 0, (s8)actor[0xE]);
            } else if (kind == 1) {
                func_80063BC8(actor + 0x14, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | actor[0xE]) * 10;
                func_8005C150(2, 1, amount / 10, 0);
                Sce_flag_on((s8)actor[0xC] + 0x400);
            } else {
                item = actor[0xE];
                if (item == -1) {
                    func_8005C150(2, 2, 0, 0);
                } else {
                    if ((s8)actor[0xC] == 0x40 || (s8)actor[0xC] == 0x42) {
                        func_80063BC8(actor + 0x14, 2, 0, 0xC);
                    } else {
                        func_8005C150(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)actor[0xC] + 0x400);
                    player[0x448] = 0x35;
                }
            }
        } else {
            func_8005C150(2, 2, 0, 0);
        }
        actor[8]++;
        break;
    case 8:
        if (!(Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, actor + 0x14);
            } else {
                actor[8]++;
            }
            actor[8]++;
        }
        break;
    case 6:
    case 9:
        if ((s8)actor[0xA7] < 0) {
            actor[8]++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        func_80042314(player);
        *(u8 **)(player + 0x184) = NULL;
        player[0] |= 2;
        state->flags &= 0xFFFD;
        actor[8] = 1;
        break;
    }
    func_80051B68((void *)actor, 1, 0, 0);
    Hit_sphere_add(actor + 0x14, 0x28, 0, 0x8000, actor[1], &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

/* Actor update: records the previous action, runs the state routine, then sends the sprite and clears a timer. */
s32 Sight_probe_check(void *, UpdateActor *);
extern s32 (*D_8011C028[])();

void func_80106F48(UpdateActor *arg0) {
    u8 *s1;
    u16 flags;

    arg0->prevAction = arg0->action;
    s1 = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (Sight_probe_check((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)s1 | 1;
        } else {
            flags = *(u16 *)s1 & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    D_8011C028[arg0->routine](arg0);
    if (arg0->routine == 0) {
        func_80051B68(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(s1 + 8, *(s16 *)(s1 + 0x16), 0, 0x8000, arg0->x1, s1 + 0x18, *(s32 *)(s1 + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        Obj_anim_step(arg0);
    }
    *(s32 *)(s1 + 0x18) = 0;
}

s32 MojiTaskExec();
extern s32 D_8008CE74;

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

/* Picking up an item the player is standing at: wait until the player acts
   on it, show message 4 and play the pickup sound, then hand over to the
   item-taken state with a delay of 0x2D frames. */
void func_80107060(Actor_80107060 *actor) {
    Player_80107060 *player = (Player_80107060 *)&Player_work;
    Work_80107060 *work = &actor->work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))func_80106974)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
        actor->step++;
        break;
    case 1:
        if (player->target == actor) {
            if (((u8 (*)(void *))func_801073F0)(actor) != 0) {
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
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&D_8008CE74, -1);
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

M2C_UNK func_80107488();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071C0(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, u8 *, 9);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (temp_v0 + 1);
        /* fallthrough */
    case 1:
        temp_v0_2 = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = temp_v0_2;
        if (!(temp_v0_2 & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    func_80107488();
}

// Three rounds of: wait for the check to pass, then count four frames down. Then back to routine 1.
void func_80107230(u8 *work) {
    u16 *state = (u16 *)(work + 0x308);

    switch (work[9]) {
    case 0:
        if (*state & 1) {
            work[9]++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (func_801075D0(work) & 0xFF) {
            work[0xA] = 4;
            work[9]++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work[0xA]--;
        if (work[0xA] == 0) {
            work[9]++;
        }
        break;
    case 7:
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0x1E;
        break;
    }
    func_80107488(work);
}

void func_80047148(void *, void *);
void Actor_free(void *);

/* Leaves an effect at the actor's anchor and removes the actor. */
void func_8010730C(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0;
        *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x310);
        func_80047148(actor, actor + 0x14);
        Actor_free(actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_80107384 alone has 144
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

void func_80107384(void) {
    ((void (*)())Actor_free)();
}

/* True while the flag is clear and the slot is used. */
s32 func_801073A4(void *arg0) {
    if (Sce_flag_test(*(s8 *)((u8 *)arg0 + 0xC) + 0x400) == 0) {
        if (*(s8 *)((u8 *)arg0 + 0xE) != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

extern u8 Player_aim_point[];
extern s32 Obj_aim_bearing_flags(u8 *, u8 *, s16 *, u8 *);

/* Records the positions and reports whether the probe around the player is clear. */
s32 func_801073F0(u8 *actor) {
    u8 out[16];
    s16 size[4];

    *(EffectVecS *)(actor + 0xC4) = *(EffectVecS *)(actor + 0x180);
    *(EffectVecS *)Player_aim_point = *(EffectVecS *)&Player_pos;
    size[0] = 2;
    size[1] = 9;
    size[2] = 4;
    if (Obj_aim_bearing_flags(actor, Player_work, size, out) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes the damage of a hit and starts the death step when empty. */
M2C_UNK func_80107488(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x320);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
        *(u16 *)(actor + 0x6E) -= damage;
        *(s16 *)(actor + 0x30A) = 0xA;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[8] = 4;
            actor[9] = 0;
        }
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat801074F0;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

// Rotate a local offset by a heading, mirroring it when the side is negative.
Bytes8_80106974 *func_801074F0(Bytes8_80106974 *out, s32 angle, s32 side, s32 height, s32 depth) {
    EffectVecS in;
    EffectVecS rotated;
    Mat801074F0 matrix;
    s16 x = side;
    s16 z = depth;
    s16 y = height;

    if (x < 0) {
        x = -x;
        z = -z;
        angle += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(angle, &matrix);
    ((s16 *) &in)[0] = z;
    ((s16 *) &in)[1] = y;
    ((s16 *) &in)[2] = -x;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_80106974 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Drops a pickup where the actor stood and sends the actor home. */
s32 func_801075D0(u8 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s8 *item;

    item = Shot_alloc();
    if (item != NULL) {
        item[0] = 3;
        item[2] = 6;
        item[3] = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        *(u16 *)(work + 0x16) -= 0x3C;
        *(HomeShortVec *)(item + 0x14) = *(HomeShortVec *)(work + 0x14);
        *(s32 *)(item + 0x1C) = *(s16 *)(item + 0x14) << 16;
        *(s32 *)(item + 0x20) = *(s16 *)(item + 0x16) << 16;
        *(s32 *)(item + 0x24) = *(s16 *)(item + 0x18) << 16;
        *(u16 *)(item + 0x64) = *(u16 *)(work + 0x56);
        *(s32 *)(item + 0x9C) = 0x20;
        *(s32 *)(item + 0xA0) = 0x10;
        *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
        *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
        Sound_call2(0xB2, work + 0x14);
    }
    return item != NULL;
}

extern void (*Big_actor02_mode_tbl[])(UpdateActor *);
void Obj_model_build_yaw(UpdateActor *actor);
void Obj_pose_unpack(UpdateActor *actor);
/* Updates an actor with an effect: pose, routine, animation and a glow sprite. */
void Big_actor02_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x4E2) = rand();
    Big_actor02_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x4E0;
    if (*(u16 *)st & 0x10) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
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
    if ((actor->flags & 1) && (*(u16 *)st & 8)) {
        *(ActorVector *)(st + 0xC) = *(ActorVector *)((u8 *)actor + 0x180);
        Hit_sphere_add(st + 0xC, 0xD0, 0, 0x8000, actor->x1, st + 0x14, *(u16 *)(st + 8) | 0x04880008, 0x800000, 0);
    }
    *(s32 *)(st + 0x14) = 0;
}

#include "stage_work_1078b8.h"
extern u8 **Big_actor_param_tbl;
extern u8 D_8011C0A4[];
extern void func_8005D620(u8 *, s32, s32, s32, s32);

/* Sets up the actor and the two effects attached to it. */
void Big_actor02_init(u8 *actor) {
    Work1078B8 *work;
    s8 *effect;
    u8 hp;

    effect = Shot_alloc();
    work = (Work1078B8 *)(actor + 0x4E0);
    *(s8 **)(actor + 0x514) = effect;
    if (effect != NULL) {
        effect[0] = 0x25;
        (*(s8 **)(actor + 0x514))[2] = 0xA;
        (*(s8 **)(actor + 0x514))[3] = 0;
        (*(s8 **)(actor + 0x514))[0xC] = actor[1];
        (*(s8 **)(actor + 0x514))[0xD] = 2;
        (*(s8 **)(actor + 0x514))[0xE] = 0x40;
        (*(s8 **)(actor + 0x514))[0xF] = 1;
    } else {
        Big_actor_free(actor);
    }
    effect = Shot_alloc();
    work->second = effect;
    if (effect != NULL) {
        effect[0] = 0x25;
        work->second[2] = 0xA;
        work->second[3] = 1;
        work->second[0xC] = actor[1];
        work->second[0xD] = 4;
        if (actor[3] != 0) {
            work->second[0xE] = 1;
        } else {
            work->second[0xE] = 0;
        }
    } else {
        Big_actor_free(actor);
        Shot_free((s32)work->first);
    }
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    work->timer = 0x1E;
    work->x4 = 0;
    work->x8 = 0;
    work->x14 = 0;
    work->x18 = 0;
    Sight_probe_init(work->buf, Big_actor_param_tbl[actor[2]][actor[3] * 16 + 0xF], -0x60);
    hp = Big_actor_param_tbl[actor[2]][actor[3] * 16 + 8];
    *(u8 **)(actor + 0x78) = D_8011C0A4;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = hp << 5;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    if (actor[3] != 0) {
        *(s8 *)(actor + 0x107) = -1;
        actor[8] = 1;
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        func_8005D620(actor, 0, 0, 0x51, 0x203050);
    } else {
        actor[8] = 4;
        actor[9] = 0xE;
        *(s16 *)(actor + 0xA) = 0;
        Obj_anim_set(actor, 1, 0);
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
}

void func_8005D6E8();
s32 func_8010A448(u8 *work);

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

/* Runs one frame of the boss: looks for the player, runs its routine and picks the next one. */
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
        ((void (*)(void *))func_8010A448)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        if (actor->life <= 0) {
            actor->routine = 0;
            if (Game_stage_no == 0 && !(work->flags & 0x40)) {
                work->flags |= 0x40;
                ((void (*)(s32))Sce_flag_on)(0x606);
                ((void (*)(void *))func_8005D6E8)(actor);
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

/* Runs the actor's current routine, picks the next one when it ends, counts
   its timers down and draws its shadow and glow. */
void Big_actor02_mode4(Actor_80107D04 *actor) {
    extern void (*Big_actor02_act_tbl[])();
    Work_80107D04 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))func_8010A448)(actor);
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

M2C_UNK Shot_free(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor02_free(void *arg0) {
    Big_actor_free();
    Shot_free(M2C_FIELD(arg0, s32 *, 0x514));
    Shot_free(M2C_FIELD(arg0, s32 *, 0x518));
}

#include "stage_bits_state.h"

/* Starts the state, then raises its done bit. */
void Big_actor02_act0(u8 *actor) {
    BitsState *state = (BitsState *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        if ((state->flags & 0x20) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern M2C_UNK Sound_call2(M2C_UNK, void *);
#define ABS80107FAC(x) ((x) < 0 ? -(x) : (x))

// Stand off from the player, then turn toward them and walk.
void Big_actor02_act1(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u8 *player = Player_work;
    s32 hit;
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x4E4) = 0x50;
        *(s16 *) (actor + 0x4E8) = 0;
    case 1:
        if (*(u32 *) (actor + 0x80) <= 0xC7FFF) {
            actor[0xAC] = actor[0xAD];
            if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x80, player + 0x1C, *(s16 *) (player + 0x56), 0x800)) {
                actor[9] = 6;
            } else {
                actor[9] = 3;
                actor[0xD] = 6;
            }
            *(s16 *) (actor + 0xA) = 0;
            break;
        }
        if ((s16) --*(u16 *) (sub + 4) < 0) {
            if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x80, player + 0x1C, *(s16 *) (player + 0x56), 0x800)) {
                actor[9] = 2;
            } else {
                actor[9] = 3;
                actor[0xD] = 2;
            }
            *(s16 *) (actor + 0xA) = 0;
            *(s16 *) (sub + 6) = 0x3C;
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *) (actor + 0x56), 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x100, 0, 0);
        hit = func_8004B414(actor);
        if ((actor[0xA4] & 3) == 0) {
            Sound_call2(0xC8, actor + 0x14);
        }
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS80107FAC(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            actor[9] = 3;
            actor[0xD] = 1;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        } else if (hit & 0xF00) {
            actor[9] = 3;
            actor[0xD] = 1;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
        }
        break;
    }
}

/* Chooses the next attack from where the player stands, or returns home. */
void Big_actor02_act8(u8 *work) {
    extern u16 Player_pos_z;
    extern u8 Player_work[];
    extern s16 D_8011C0B4, D_8011C0B6, D_8011C0B8, D_8011C0BA;
    extern s16 D_8011C0C0, D_8011C0C2, D_8011C0C4, D_8011C0C6;
    extern s16 D_8011C12C, D_8011C12E, D_8011C130, D_8011C132;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
    u8 *sub = work + 0x4E0;
    u8 *player = Player_work;
    s32 dx;
    s32 dz;
    s32 height;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(sub + 8) = 0;
    case 1:
        dx = *(s16 *)(player + 0x14) - D_8011C0B4;
        dz = *(s16 *)(player + 0x18) - D_8011C0B6;
        if ((u32)dx < (u32)D_8011C0B8 && (u32)dz < (u32)D_8011C0BA) {
            work[9] = 0xA;
            work[0xD] = 9;
            *(s16 *)(work + 0xA) = 0;
            break;
        }
        dx = *(s16 *)&Player_pos - D_8011C12C;
        dz = *(s16 *)&Player_pos_z - D_8011C12E;
        if ((u32)D_8011C130 < (u32)dx || (u32)D_8011C132 < (u32)dz) {
            work[9] = 0;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            break;
        }
        if (*(u32 *)(work + 0x80) <= 0xC7FFF) {
            work[0xAC] = work[0xAD];
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x80, player + 0x1C, *(s16 *)(player + 0x56), 0x800) == 0) {
                work[9] = 3;
                work[0xD] = 0xD;
                *(s16 *)(work + 0xA) = 0;
            } else {
                work[9] = 0xD;
                *(s16 *)(work + 0xA) = 0;
            }
            break;
        }
        if (*(s16 *)(sub + 0x3C) == 0 && *(u32 *)(work + 0x80) > 0x200000) {
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, *(s16 *)(player + 0x56), 0x800) == 0) {
                work[9] = 3;
                work[0xD] = 0xC;
                *(s16 *)(work + 0xA) = 0;
            } else {
                work[9] = 0xC;
                *(s16 *)(work + 0xA) = 0;
            }
            break;
        }
        Obj_move_by_heading(work, 0x100, 0, 0);
        func_8004B414(work);
        if (!(work[0xA4] & 3)) {
            Sound_call2(0xC8, work + 0x14);
        }
        height = func_80048E6C(work);
        *(s16 *)(work + 0x16) = height;
        *(s32 *)(work + 0x20) = height << 16;
        dx = *(s16 *)(work + 0x14) - D_8011C0C0;
        dz = *(s16 *)(work + 0x18) - D_8011C0C2;
        if ((u32)D_8011C0C4 < (u32)dx || (u32)D_8011C0C6 < (u32)dz) {
            *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
            *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
            work[9] = 0xB;
            *(s16 *)(work + 0xA) = 0;
        }
        break;
    }
}

#include "stage_burst_vec.h"
extern s16 D_8011C14C[];
void Swing_Camera2(s32, s32, s32, void *);
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);

/* Homes in on the player and, on impact, scatters three pieces. */
void Big_actor02_act2(u8 *work) {
    u8 *part = work + 0x4E0;
    u8 *player = Player_work;
    u8 *piece;
    s32 flags;
    s32 diff;
    s32 i;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 2;
        *(s16 *)(work + 0x4E8) = 0;
        *(u16 *)(work + 0x4E4) = *(u16 *)(work + 0x4E6);
    case 1:
        if (--*(s16 *)(part + 4) < 0 || (*(s32 *)(part + 0x14) & 0x2000000) || *(u32 *)(work + 0x80) <= 0x47FFF) {
            *(u16 *)part |= 1;
            break;
        }
        Obj_move_by_heading(work, 0x200, 0, 0);
        flags = func_8004B414(work);
        *(s16 *)(work + 0x16) = diff = func_80048E6C(work);
        *(s32 *)(work + 0x20) = diff << 16;
        diff = *(s16 *)(work + 0x16) - *(s16 *)(work + 0x2E);
        if (diff >= 0 ? diff > 0x20 : *(s16 *)(work + 0x2E) - *(s16 *)(work + 0x16) > 0x20) {
            work[9] = 3;
            work[0xD] = 2;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(BurstSVec *)(work + 0x14) = *(BurstSVec *)(work + 0x2C);
            *(BurstVec *)(work + 0x1C) = *(BurstVec *)(work + 0x34);
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (flags & 0xF00) {
            work[9] = 3;
            work[0xD] = 2;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (Vec_facing_away_check_fixed(player + 0x1C, *(s16 *)(player + 0x56), 0x800, work + 0x1C, *(s16 *)(work + 0x56), 0x400)) {
            work[9] = 3;
            work[0xD] = 1;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            *(u16 *)(part + 6) = *(u16 *)(part + 4);
        } else if (*(s8 *)(work + 0xA6) == 1) {
            for (i = 0; i < 3; i++) {
                piece = Effect_alloc();
                if (piece != NULL) {
                    piece[0] = 5;
                    piece[2] = 0x80;
                    piece[3] = 0x42;
                    Obj_move_by_heading(work, D_8011C14C[i], 0, 0);
                    *(BurstSVec *)(piece + 0x38) = *(BurstSVec *)(work + 0x14);
                    *(s16 *)(piece + 0x3A) = func_80048E6C(work);
                    *(BurstSVec *)(work + 0x14) = *(BurstSVec *)(work + 0x2C);
                    *(BurstVec *)(work + 0x1C) = *(BurstVec *)(work + 0x34);
                }
            }
            Swing_Camera2(0x1E, 0x7D0, 0x1388, work + 0x14);
            Sound_call2(0xC2, work + 0x14);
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
#define HIT_801087D0 ((s32 (*)(void *))func_8004B414)
#define GROUND_801087D0 ((s32 (*)(void *))func_80048E6C)
#define DUST_801087D0 ((Dust_801087D0 *(*)(void))Effect_alloc)
#define SHAKE_801087D0 ((void (*)(s32, s32, s32, void *))Swing_Camera2)
#define SOUND_801087D0 ((void (*)(s32, void *))Sound_call2)

/* A heavy actor walks a four-leg path, turning inside each leg's box, then
   walks straight on until its timer runs out. Every footfall throws up three
   puffs of dust, shakes the camera and makes a sound. */
void Big_actor02_act9(void *arg) {
    extern Leg_801087D0 D_8011C0C8[], D_8011C0F8[];
    extern s16 D_8011C154[];
    Work_801087D0 *work = &actor->work;
    Dust_801087D0 *dust;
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
            work->legs = D_8011C0C8;
        } else {
            work->legs = D_8011C0F8;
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
                dust = DUST_801087D0();
                if (dust != NULL) {
                    dust->active = 5;
                    dust->kind = 0x80;
                    dust->variant = 0x42;
                    dust->group = 2;
                    MOVE_801087D0(actor, D_8011C154[i], 0, 0);
                    dust->pos = actor->pos;
                    dust->pos.y = GROUND_801087D0(actor);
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
                dust = DUST_801087D0();
                if (dust != NULL) {
                    dust->active = 5;
                    dust->kind = 0x80;
                    dust->variant = 0x42;
                    dust->group = 2;
                    MOVE_801087D0(actor, D_8011C154[i], 0, 0);
                    dust->pos = actor->pos;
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

/* Turns toward the player for a while, then sets the done flag. */
void Big_actor02_act3(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x4E0);
    u8 *player = Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        {
            s16 turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) / 12;

            timer->time = 0xC;
            timer->step = 0;
            *(s16 *)(actor + 0x66) = __builtin_abs(turn);
        }
    case 1:
        if (--timer->time <= 0) {
            timer->flags |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
            Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66))) & 0xFFF;
        if (actor[0xA4] & 1) {
            Sound_call2(0xC8, actor + 0x14);
        }
        break;
    }
}

#include "stage_w4_turn_rect.h"
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern TurnRect D_8011C0CC;
extern TurnRect D_8011C0F0;
extern s16 Player_heading;

/* Turns toward one of two areas, then walks its arc until the timer ends. */
void Big_actor02_act10(u8 *work) {
    u8 *state = work + 0x4E0;
    u8 *player = Player_work;
    TurnPos target;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 3;
        if (*(s16 *)(work + 0x56) > 0x800) {
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) == 0) {
                target.y = 0;
                target.x = D_8011C0F0.x + (D_8011C0F0.w >> 1);
                target.z = D_8011C0F0.z + (D_8011C0F0.d >> 1);
            } else {
                target.y = 0;
                target.x = D_8011C0CC.x + (D_8011C0CC.w >> 1);
                target.z = D_8011C0CC.z + (D_8011C0CC.d >> 1);
            }
        } else {
            if (Vec_facing_check_fixed(work + 0x1C, *(s16 *)(work + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
                target.y = 0;
                target.x = D_8011C0F0.x + (D_8011C0F0.w >> 1);
                target.z = D_8011C0F0.z + (D_8011C0F0.d >> 1);
            } else {
                target.y = 0;
                target.x = D_8011C0CC.x + (D_8011C0CC.w >> 1);
                target.z = D_8011C0CC.z + (D_8011C0CC.d >> 1);
            }
        }
        *(s16 *)(work + 0x66) = Vec_turn_step(work + 0x14, &target, *(s16 *)(work + 0x56), 0x800) / 12;
        *(s16 *)(state + 4) = 0xC;
        *(s16 *)(state + 8) = 0;
    case 1:
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        if (work[0xA4] & 1) {
            Sound_call2(0xC8, work + 0x14);
        }
        if (--*(s16 *)(state + 4) <= 0) {
            if (*(s16 *)(work + 0x56) > 0x800) {
                *(s16 *)(work + 0x56) = 0xC00;
            } else {
                *(s16 *)(work + 0x56) = 0x400;
            }
            *(u16 *)state |= 1;
        }
        break;
    }
}

/* Spins in place while the timer runs, then flags that it has finished. */
void Big_actor02_act11(u8 *actor) {
    u8 *st = actor + 0x4E0;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x80) & 0xFFF;
        if (actor[0xA4] & 1) {
            Sound_call2(0xC8, actor + 0x14);
        }
        if (--*(s16 *)(st + 4) <= 0) {
            *(u16 *)st |= 1;
        }
        break;
    }
}

M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Walker settling onto the ground. Step 0 sets a 28-frame wait. Step 1 counts
 * it down, moves forward, snaps to the floor height, and goes back to its
 * last good position if the floor is more than 32 units above or below it. */
void Big_actor02_act4(u8 *actor) {
    u16 *wait = (u16 *)(actor + 0x4E0);
    s32 floor;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *)(actor + 0x44) = 0;
        wait[2] = 0x1C;
        wait[4] = 0;
        wait[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--wait[2] <= 0) {
            wait[0] |= 5;
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 3, 0, 0);
        func_8004B414(actor);
        floor = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = floor;
        *(s32 *)(actor + 0x20) = floor << 16;
        if (((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0)
                 ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                 : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
        }
        break;
    }
}

M2C_UNK Big_actor_free();
void func_8005D6E8();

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
/* Break-up of a large actor: throws off six pieces one after another (1),
   hides its limbs (2), falls until it lands and knocks its two attached parts
   loose (3), then waits for both and removes everything (4). */
void Big_actor02_act5(void *arg) {
    extern u16 D_8011C15C[];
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
                    actor->rot.y = (actor->rot.y + D_8011C15C[actor->count]) & 0xFFF;
                    actor->pos = actor->joints[actor->count];
                    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xB40, 0, 0);
                    effect->pos = actor->pos;
                    actor->pos = pos;
                    actor->fixed = fixed;
                    actor->rot.y = (actor->rot.y - D_8011C15C[actor->count]) & 0xFFF;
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
        if (((s32 (*)(void *))func_8004B414)(actor) & 0x1000) {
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
            ((void (*)(void *))func_8005D6E8)(actor);
            ((void (*)(void *))Big_actor_free)(actor);
            ((void (*)(void *))Shot_free)(work->left);
            ((void (*)(void *))Shot_free)(work->right);
            ((void (*)(void *, void *, s32))func_80047228)(actor, actor->joints, actor->slot);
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

/* Slam attack: raises both arms, strikes, throws three dust clouds with a camera shake, then sets the finished flag. */
void Big_actor02_act6(void *arg) {
    extern s16 D_8011C168[];
    Actor_80109638 *actor = arg;
    Work_80109638 *work = (Work_80109638 *)((u8 *)arg + 0x4E0);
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
        *(s16 *)(work->left + 0xA) = 0;
        *(s16 *)(work->right + 0xA) = 0;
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
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, D_8011C168[i], 0, 0);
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

/* Slam attack: wind up, start both arms, strike with three effects and a camera shake, then recover. */
void Big_actor02_act13(Actor_801098F0 *actor) {
    extern s16 D_8011C170[];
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
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, D_8011C170[i], 0, 0);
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

/* Stomp attack: raises the body, drops both legs when the player is in
   range, waits until both have landed and been pulled back, and then picks
   the next routine by whether the player is still in front. */
void Big_actor02_act7(void *arg) {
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

/* Swings both arms at the player. The arms are started when the player is in
   front, and each stage waits until both arms report that they are ready.
   When the player is not in front, or the arms are done, the actor rests. */
void Big_actor02_act12(void *arg) {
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

extern TriggerBox D_8011C138;
extern TriggerBox D_8011C144;

/* Waits for the player to enter one of the two doorway boxes. */
void Big_actor02_act14(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u8 *player = Player_work;
    u32 dx;
    u32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4E8) = 0;
    case 1:
        dx = *(s16 *)(player + 0x14) - D_8011C138.x;
        dz = *(s16 *)(player + 0x18) - D_8011C138.z;
        if (dx < D_8011C138.width && dz < D_8011C138.depth) {
            actor[9] = 9;
            actor[0xA] = 1;
            actor[0xAC] = 2;
            *(s16 *)(sub + 4) = 0x20;
            *(u16 *)sub &= 0xFFFB;
            *(s16 *)(actor + 0x56) = 0;
            *(s16 *)(sub + 0x3E) = 3;
            *(u8 **)(sub + 0x40) = (u8 *)&D_8011C138 - 0x70;
        } else {
            dx = *(s16 *)(player + 0x14) - D_8011C144.x;
            dz = *(s16 *)(player + 0x18) - D_8011C144.z;
            if (dx < D_8011C144.width && dz < D_8011C144.depth) {
                actor[9] = 9;
                actor[0xA] = 1;
                actor[0xAC] = 2;
                *(s16 *)(actor + 0x18) += 0x200;
                *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
                *(s16 *)(sub + 4) = 0x20;
                *(u16 *)sub &= 0xFFFB;
                *(s16 *)(actor + 0x56) = 0x800;
                *(s16 *)(sub + 0x3E) = 1;
                *(u8 **)(sub + 0x40) = (u8 *)&D_8011C144 - 0x4C;
            }
        }
        break;
    }
}

s32 Pl_invincible_on();

/* Takes the pending damage and plays the matching hit sound. */
s32 func_8010A448(u8 *work) {
    u8 *extra = work + 0x4E0;
    s32 damage = *(s32 *)(work + 0x4F4) & 0xFFFFFF;
    s32 limit;

    if (damage != 0) {
        if (*(s32 *)(work + 0x4F4) & 0x18000000) {
            *(u16 *)(work + 0xB2) = *(u16 *)(work + 0x6E);
            *(u16 *)(work + 0x6E) -= damage;
            if (*(s16 *)(work + 0x6E) <= 0) {
                extern s8 Game_stage_no[];
                if (Game_stage_no[0] != 0) {
                    *(u16 *)(work + 0x6E) = 0;
                    *(u16 *)(work + 0x4E0) = (*(u16 *)(work + 0x4E0) & 0xFFFD) | 4;
                    damage = Big_actor_param_tbl[work[2]][work[3] * 16 + 9];
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                } else if (Pl_invincible_on()) {
                    *(u16 *)(work + 0x6E) = 0;
                    *(u16 *)(work + 0x4E0) &= 0xFFFD;
                } else {
                    *(u16 *)(work + 0x6E) = 1;
                }
            }
            if (*(u16 *)extra & 4) {
                *(s16 *)(extra + 0xA) = *(s16 *)(extra + 0xA) + (damage < 10 ? 10 : damage);
                limit = Big_actor_param_tbl[work[2]][work[3] * 16 + 9] * 4;
                if (damage >= limit || *(s16 *)(extra + 0xA) >= limit) {
                    Sound_call2(0xA2, work + 0x14);
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                    *(s16 *)(extra + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, work + 0x14);
                }
            } else {
                limit = Big_actor_param_tbl[work[2]][work[3] * 16 + 9] * 4;
                if (damage >= limit || *(s16 *)(extra + 0xA) >= limit) {
                    Sound_call2(0xA2, work + 0x14);
                } else {
                    Sound_call2(0xA0, work + 0x14);
                }
            }
            *(s16 *)(work + 0x15E) = 0x7FFF;
            (*(u8 **)(extra + 0x34))[0xE] |= 0x20;
            (*(u8 **)(extra + 0x38))[0xE] |= 0x20;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

extern void (*Big_actor04_mode_tbl[])(UpdateActor *);
void Obj_anim_set_pose(UpdateActor *, s32, s32);
void Obj_anim_step_pose(void *);

/* Runs one frame of the actor's routine, animation, collision and effect. */
void Big_actor04_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x4E2) = rand();
    Big_actor04_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x4E0;
    if (actor->prevAction != actor->action) {
        Obj_anim_set_pose(actor, actor->action, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *)0x1F80013C = M2C_FIELD(st, u16 *, 0x38);
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 8)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x50, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x05880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

typedef struct { u8 b[16]; } Row8010A844;
typedef struct { s32 p[5]; s32 a, b; } Z8010A844;
extern u8 D_8011C1B4[];
/* Sets up a new actor from its kind's table row. */
void Big_actor04_init(u8 *work) {

    work[0] |= 2;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x4E0) = 0x2E;
    *(s32 *)(work + 0x4E4) = 0;
    *(s32 *)(work + 0x4E8) = 0;
    ((Z8010A844 *)(work + 0x4E0))->a = 0;
    ((Z8010A844 *)(work + 0x4E0))->b = 0;
    Sight_probe_init(work + 0x504, ((Row8010A844 **)Big_actor_param_tbl)[work[2]][*(s8 *)(work + 0xD)].b[0xF], -0x60);
    *(s32 *)(work + 0x514) = 0;
    *(s32 *)(work + 0x518) = 0;
    *(u16 *)(work + 0x51C) = *(u16 *)(work + 0x1A);
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) =
        ((Row8010A844 **)Big_actor_param_tbl)[work[2]][*(s8 *)(work + 0xD)].b[8] * 16;
    *(u8 **)(work + 0x78) = D_8011C1B4;
    *(s32 *)(work + 0x10) = 0;
    if ((work[3] & 0x7F) == 0) {
        s16 y = func_80049448(work);
        *(s16 *)(work + 0x51E) = y;
        *(s16 *)(work + 0x16) = y;
        *(s32 *)(work + 0x20) = y << 16;
        work[8] = 1;
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 1, 0);
    } else {
        s16 y = func_80048E6C(work);
        *(s16 *)(work + 0x51E) = y;
        *(s16 *)(work + 0x16) = y;
        *(s32 *)(work + 0x20) = y << 16;
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
    }
    *(s16 *)(work + 0x15E) = 0x4210;
}

RODATA_FILE(05);
s32 func_8010C294(u8 *work);
s32 func_8010C35C(void *arg);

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

/* Update a guard: look for the player, react to a hit or to leaving its area, run its routine and choose the next one. */
void Big_actor04_play(Actor_8010A9C8 *actor) {
    extern void (*Big_actor04_act_tbl[])();
    extern s8 Game_stage_no;
    extern s16 D_8011C1C0, D_8011C1C2, D_8011C1C4, D_8011C1C6;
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
        ((s32 (*)(void *))func_8010C35C)(actor);
    }
    if (Game_stage_no == 0) {
        x = actor->pos.x - D_8011C1C0;
        z = actor->pos.z - D_8011C1C2;
        if (!(work->flags & 0x40) && actor->life > 0 && (x >= D_8011C1C4 || z >= D_8011C1C6)) {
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
                ((void (*)(void *, void *, s32))func_80047228)(actor, &actor->pos, actor->variant);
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
                ((s32 (*)(void *))func_8010C294)(actor);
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

M2C_UNK Big_actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor04_free(void) {
    Big_actor_free();
}

#include "stage_work_10ad08.h"

/* Waits out the delay once the event is set, unless the actor is hit first. */
void Big_actor04_act0(u8 *actor) {
    Work10AD08 *work = (Work10AD08 *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        work->x8 = 0;
        work->timer = 0xF;
    case 1:
        if ((actor[3] & 0x80) || Sce_flag_test(work->event)) {
            if (work->hit & 0xFFFFFF) {
                goto hit;
            }
            if (work->timer < 0) {
                if (*(u32 *)(actor + 0x80) <= 0x3BD07) {
                hit:
                    actor[9] = 0xA;
                    *(s16 *)(actor + 0xA) = 0;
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

/* Counts down the two timers of the hazard and retires it when done. */
void Big_actor04_act1(u8 *actor) {
    u8 *state = actor + 0x4E0;
    s32 side;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        side = *(u16 *)(actor + 0x4E2) & 1;
        *(s16 *)(actor + 0x4E4) = *(s16 *)(actor + 0x4E6) = (8 >> side) + (2 >> side);
        *(s16 *)(actor + 0x51A) = ((*(u16 *)(actor + 0x4E2) & 2) ? 0x200 : -0x200) << side;
        ((SwingState8010AE00 *)state)->phase = 0;
    case 1:
        if ((s16)--*(u16 *)(state + 4) <= 0) {
            actor[0xA] = 2;
            actor[0xB]++;
            *(s16 *)(state + 4) = 8;
        }
        *(u16 *)(state + 0x38) = (*(u16 *)(state + 0x38) + *(u16 *)(state + 0x3A)) & 0xFFF;
        break;
    case 2:
        if ((s16)--*(u16 *)(actor + 0x4E4) < 0) {
            if (actor[0xB] >= 4 && ((actor[3] & 0x80) || Sce_flag_test(*(u16 *)(actor + 0x51C)))) {
                *(u16 *)(actor + 0x4E0) |= 1;
            }
            actor[0xA] = 1;
            *(u16 *)(state + 4) = *(u16 *)(state + 6);
        }
        break;
    }
    if (((actor[3] & 0x80) || Sce_flag_test(*(u16 *)(state + 0x3C))) &&
        (*(u32 *)(actor + 0x80) <= 0x1FFFF || (*(s32 *)(state + 0x14) & 0xFFFFFF))) {
        actor[9] = 4;
        *(u16 *)(actor + 0xA) = 0;
        actor[0xAC] = actor[0xAD];
        *(u16 *)state &= 0xFFFE;
    }
}

#define ABS8010AFF8(x) ((x) < 0 ? -(x) : (x))

// Charge ahead until a timer or the room says stop.
void Big_actor04_act2(u8 *actor) {
    u8 *sub = actor + 0x4E0;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        *(s16 *) (actor + 0x4E4) = 0x5A;
        *(s16 *) (actor + 0x4E8) = 0;
    case 1:
        if (*(u32 *) (actor + 0x80) <= 0x1FFFF || (*(u32 *) (sub + 0x14) & 0xFFFFFF)) {
            actor[9] = 4;
            *(s16 *) (actor + 0xA) = 0;
            actor[0xAC] = actor[0xAD];
            break;
        }
        if ((s16) --*(u16 *) (sub + 4) <= 0) {
            *(u16 *) sub |= 1;
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x70, 0, 0);
        if (func_8004B414(actor) & 0xF00) {
            *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x800) & 0xFFF;
        }
        if (ABS8010AFF8(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x800) & 0xFFF;
        }
        if (*(s8 *) (actor + 0xA6)) {
            Sound_call2(0xD5, actor + 0x14);
        }
        break;
    }
}

/* Chases the player, firing on a timer, and returns home when too far off its height. */
void Big_actor04_act3(u8 *work) {
    extern u8 Player_work[];
    extern u8 **Big_actor_param_tbl;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    u8 *sub = work + 0x4E0;
    u8 *player = Player_work;
    s8 *shot;
    s32 turn;
    s32 flags;
    s32 y;
    s32 home;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xB] = 0;
        work[0xAC] = 4;
        *(s16 *)(sub + 8) = 0;
    case 1:
        if (!(*(u16 *)sub & 0x10)) {
            work[0xAC] = work[0xAD];
            *(u16 *)sub |= 1;
            break;
        }
        if (*(s16 *)(sub + 0x34) == 0 && *(u32 *)(work + 0x80) <= 0x1FFFFF) {
            shot = Shot_alloc();
            if (shot != NULL) {
                shot[0] = 1;
                shot[2] = 6;
                *(HomeShortVec *)(shot + 0x14) = *(HomeShortVec *)(work + 0x180);
                *(u16 *)(shot + 0x16) += 0x60;
                *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                *(s16 *)(shot + 0x64) = *(u16 *)(sub + 2) & 0xFFF;
                *(s32 *)(shot + 0x9C) = 0;
                *(s32 *)(shot + 0xA0) = 0;
                Sound_call2(0xB2, work + 0x14);
            }
            if (work[0xB] < Big_actor_param_tbl[work[2]][*(s8 *)(work + 0xD) * 0x10 + 0xB]) {
                work[0xB]++;
                *(s16 *)(sub + 0x34) = 0x1E;
            } else {
                work[0xB] = 0;
                *(s16 *)(sub + 0x34) = 0x78;
            }
        } else if (*(s16 *)(sub + 0x36) == 0 && *(u32 *)(work + 0x80) <= 0x1FFFF) {
            work[9] = 4;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            break;
        }
        turn = Vec_turn_step(work + 0x14, player + 0x14, *(s16 *)(work + 0x56), 0x20);
        *(s16 *)(work + 0x66) = turn;
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(work, 0x100, 0, 0);
        flags = func_8004B414(work);
        if (*(s8 *)(work + 0xA6) != 0) {
            Sound_call2(0xD5, work + 0x14);
        }
        if (flags & 0xF00) {
            work[9] = 9;
            *(s16 *)(work + 0xA) = 0;
            work[0xAC] = work[0xAD];
            break;
        }
        y = *(s16 *)(work + 0x16);
        home = *(s16 *)(work + 0x2E);
        if (y - home >= 0 ? y - home > 0x20 : home - y > 0x20) {
            *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
            *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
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

/* Jump attack of the large enemy: crouch, rise, fall to the ground with a landing sound, then wait. */
void Big_actor04_act4(void *arg) {
    u8 *actor = arg;
    LeapWork_8010B4B0 *work = (LeapWork_8010B4B0 *)(actor + 0x4E0);
    s32 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 6;
        *(s16 *)(actor + 0x4E) = *(s16 *)(actor + 0x46) = 0x100;
        work->timer = 0x14;
        work->radius = ((u8 **)Big_actor_param_tbl)[actor[2]][(*(s8 *)(actor + 0xD) << 4) + 0xA];
        work->groundY = ((s32 (*)(void *))func_80048E6C)(actor);
    case 1:
        if (--work->timer < 0) {
            actor[0xA] = 2;
            actor[0xAC] = 7;
            *(u16 *)(actor + 0x16) += 0xC8;
            *(u16 *)(actor + 0x182) += 0xC8;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        }
        break;
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, *(s16 *)(actor + 0x46), 0);
        height = *(s16 *)(actor + 0x16);
        *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x182) + (*(s16 *)(actor + 0x46) >> 4);
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        {
            s32 hit = ((s32 (*)(void *))func_8004B414)(actor);

            *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
            if ((hit & 0x1000) || height >= work->groundY) {
                u16 ground = work->groundY;

                actor[0xA] = 3;
                actor[0xAC] = 8;
                *(u16 *)(actor + 0x16) = ground;
                *(s32 *)(actor + 0x20) = ground << 16;
                work->timer = 3;
                ((void (*)(s32, void *))Sound_call2)(0xD3, actor + 0x14);
            } else {
                *(s16 *)(actor + 0x16) = height;
                *(s32 *)(actor + 0x20) = height << 16;
                break;
            }
        }
    case 3:
        if (--work->timer < 0) {
            actor[0xA] = 4;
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

s32 func_80049448(void *);

/* Jumps up, falls back to the ground and then waits out a timer. */
void Big_actor04_act5(u8 *work) {
    s32 height;
    u8 *part = work + 0x4E0;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 0xA;
        *(s16 *)(work + 0x4E) = *(s16 *)(work + 0x46) = -0x100;
        *(s16 *)(work + 0x4E4) = 0xA;
        *(s16 *)(work + 0x4E8) = 0;
        *(s16 *)(work + 0x51E) = func_80049448(work);
    case 1:
        if (--*(s16 *)(part + 4) <= 0) {
            work[0xA] = 2;
            work[0xAC] = 0xB;
            *(u16 *)(work + 0x16) -= 0x15E;
            *(u16 *)(work + 0x182) -= 0x15E;
            *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
            Sound_call2(0xD1, work + 0x14);
        }
        break;
    case 2:
        Obj_move_by_heading(work, 0, *(s16 *)(work + 0x46), 0);
        height = *(s16 *)(work + 0x16);
        *(u16 *)(work + 0x16) = *(u16 *)(work + 0x182) - (*(s16 *)(work + 0x46) >> 4);
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        {
            s32 flags = func_8004B414(work);

            *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
            if ((flags & 0x2000) || *(s16 *)(work + 0x51E) >= height) {
                work[0xA] = 3;
                work[0xAC] = 0xC;
                *(s16 *)(work + 0x4E4) = 0x2D;
                *(u16 *)(work + 0x16) = *(u16 *)(work + 0x51E);
                *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
                Sound_call2(0xD2, work + 0x14);
            } else {
                *(s16 *)(work + 0x16) = height;
                *(s32 *)(work + 0x20) = height << 16;
                break;
            }
        }
    case 3:
        if (*(s8 *)(work + 0xA6)) {
            Sound_call2(0xD4, work + 0x14);
        }
        if (--*(s16 *)(part + 4) < 0) {
            *(u16 *)part |= 1;
        }
        break;
    }
}

/* Plays a three-part attack animation, one timed step after another. */
void Big_actor04_act6(u8 *actor) {
    W3Timer *timer = (W3Timer *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xE;
        timer->time = 3;
        timer->step = 0;
        timer->flags &= 0xFFFB;
    case 1:
        if (--timer->time >= 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 0x10;
        timer->time = 0x11;
    case 2:
        if (--timer->time >= 0) {
            break;
        }
        if (*(s16 *)(actor + 0x6E) > 0) {
            actor[0xA] = 3;
            actor[0xAC] = 0x13;
            timer->time = 0x13;
        }
    case 3:
        if (--timer->time < 0) {
            timer->flags |= 5;
        }
        break;
    }
}

/* Heavy boss leap: wind up, rise, fall back to the ground height, then either die or recover. */
void Big_actor04_act7(void *arg) {
    u8 *work = arg;
    u8 *part = work + 0x4E0;
    s32 height;
    s32 flags;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 0xF;
        *(s16 *)(work + 0x4E) = *(s16 *)(work + 0x46) = 0x100;
        *(s16 *)(part + 4) = 3;
        *(s16 *)(part + 8) = 0;
        *(u16 *)part &= 0xFFFB;
        *(s16 *)(part + 0x3E) = ((s32 (*)(void *))func_80048E6C)(work);
    case 1:
        if (--*(s16 *)(part + 4) < 0) {
            work[0xA] = 2;
            work[0xAC] = 0x11;
            *(u16 *)(work + 0x16) += 0xC8;
            *(u16 *)(work + 0x182) += 0xC8;
            *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        } else {
            break;
        }
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(work, 0, *(s16 *)(work + 0x46), 0);
        height = *(s16 *)(work + 0x16);
        *(u16 *)(work + 0x16) = *(u16 *)(work + 0x182) + (*(s16 *)(work + 0x46) >> 4);
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        flags = ((s32 (*)(void *))func_8004B414)(work);
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
        if ((flags & 0x1000) || height >= *(s16 *)(part + 0x3E)) {
            *(u16 *)(work + 0x16) = *(u16 *)(part + 0x3E);
            *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
            if (*(s16 *)(work + 0x6E) <= 0) {
                *(u16 *)part |= 5;
                ((void (*)(s32, void *))Sound_call2)(0xD3, work + 0x14);
                break;
            }
            work[0xA] = 3;
            work[0xAC] = 0x10;
            *(s16 *)(part + 4) = 0x11;
        } else {
            *(s16 *)(work + 0x16) = height;
            *(s32 *)(work + 0x20) = height << 16;
            break;
        }
    case 3:
        if (--*(s16 *)(part + 4) < 0) {
            work[0xA] = 4;
            work[0xAC] = 0x13;
            *(s16 *)(part + 4) = 0x13;
        } else {
            break;
        }
    case 4:
        if (--*(s16 *)(part + 4) < 0) {
            *(u16 *)part |= 5;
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

/* Knock-down of the large enemy: slide back, fall to the ground, then die or get up again. */
void Big_actor04_act8(void *arg) {
    u8 *actor = arg;
    DropWork_8010BBF4 *work = (DropWork_8010BBF4 *)(actor + 0x4E0);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x12;
        work->timer = 9;
        work->count = 0;
        work->flags &= 0xFFFB;
        work->groundY = ((s32 (*)(void *))func_80048E6C)(actor);
    case 1:
        if (--work->timer >= 0) {
            *(s16 *)(actor + 0x46) = 4 - work->timer;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, *(s16 *)(actor + 0x46) << 7, 0);
            if (!(((s32 (*)(void *))func_8004B414)(actor) & 0x2000)) {
                break;
            }
        }
        actor[0xA] = 2;
        actor[0xAC] = 0x11;
        *(s16 *)(actor + 0x4E) = *(s16 *)(actor + 0x46) = 0x100;
    case 2: {
        s32 hit;

        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, *(s16 *)(actor + 0x46), 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        if (!(hit & 0x1000) && *(s16 *)(actor + 0x16) < work->groundY) {
            break;
        }
        *(u16 *)(actor + 0x16) = work->groundY;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            *(u16 *)(actor + 0x182) = *(u16 *)(actor + 0x16);
            work->flags |= 5;
            ((void (*)(s32, void *))Sound_call2)(0xD3, actor + 0x14);
            break;
        }
        actor[0xA] = 3;
        actor[0xAC] = 0x10;
        work->timer = 0x11;
    }
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor[0xA] = 4;
        actor[0xAC] = 0x13;
        work->timer = 0x13;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 5;
        }
        break;
    }
}

/* Turns toward the player for a short time, sounding when it lands a step. */
void Big_actor04_act9(u8 *work) {
    u8 *state = work + 0x4E0;
    u8 *player = Player_work;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 4;
        *(s16 *)(work + 0x66) = Vec_turn_step(work + 0x14, player + 0x14, *(s16 *)(work + 0x56), 0x800) >> 4;
        *(s16 *)(work + 0x4E4) = 0x10;
        *(s16 *)(work + 0x4E8) = 0;
    case 1:
        if (--*(s16 *)(state + 4) <= 0) {
            *(u16 *)state |= 1;
        }
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        if (*(s8 *)(work + 0xA6) != 0) {
            Sound_call2(0xD5, work + 0x14);
        }
        break;
    }
}

/* Leaps toward the player, lands on the target height and waits. */
void Big_actor04_act10(u8 *actor) {
    u8 *st = actor + 0x4E0;
    u8 *player = Player_work;
    u16 height;
    u8 *pos;

    switch (actor[0xA]) {
    case 0:
        pos = actor + 0x14;
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x66) = Vec_turn_step(pos, player + 0x14, *(s16 *)(actor + 0x56), 0x800) >> 4;
        *(s16 *)(actor + 0x46) = -0x200;
        *(s16 *)(actor + 0x4E) = 0x40;
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
        Sound_call2(0xD1, pos);
        *(s16 *)(actor + 0x51E) = func_80048E6C(actor);
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + *(u16 *)(actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46), 0);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        if (!(func_8004B414(actor) & 0x1000) && *(s16 *)(actor + 0x16) < *(s16 *)(st + 0x3E)) {
            break;
        }
        height = *(u16 *)(st + 0x3E);
        actor[0xA] = 2;
        actor[0xAC] = 8;
        *(u16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        *(s16 *)(st + 4) = 0xD;
        Sound_call2(0xD3, actor + 0x14);
    case 2:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)st |= 1;
        }
        break;
    }
}

#include "stage_walk_box.h"

extern WalkBox D_8011C1C8;
extern WalkPoint D_80122458;

/* Walks to the middle of the doorway, then on until it leaves the box. */
void Big_actor04_act11(u8 *actor) {
    u8 *sub = actor + 0x4E0;
    u32 dx;
    u32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        D_80122458.x = D_8011C1C8.x + (D_8011C1C8.width >> 1);
        D_80122458.y = 0;
        D_80122458.z = D_8011C1C8.z + (D_8011C1C8.depth >> 1);
        *(s16 *)(actor + 0x4E4) = 0x10;
        *(s16 *)(actor + 0x4E8) = 0;
        *(u16 *)(actor + 0x4E0) &= 0xFFFB;
    case 1:
        if ((s16)--*(u16 *)(sub + 4) >= 0) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &D_80122458, *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 3;
        *(s16 *)(sub + 8) = 0;
        *(s16 *)(sub + 4) = 0x12C;
    case 2:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &D_80122458, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x70, 0, 0);
        func_8004B414(actor);
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0xD5, actor + 0x14);
        }
        dx = *(s16 *)(actor + 0x14) - D_8011C1C8.x;
        dz = *(s16 *)(actor + 0x18) - D_8011C1C8.z;
        if ((s16)--*(u16 *)(sub + 4) < 0 || (dx < D_8011C1C8.width && dz < D_8011C1C8.depth)) {
            *(u16 *)sub = (*(u16 *)sub | 5) & 0xFFBF;
        }
        break;
    }
}

extern u8 D_8011C1D0[];

/* Picks the actor's next turn from a random roll. */
s32 func_8010C294(u8 *work) {
    u8 *chance = D_8011C1D0;
    s16 sum = 0;
    s16 i;
    s32 roll = *(u16 *)(work + 0x4E2) & 0xF;

    for (i = 0; i < 4; i++, chance++) {
        sum += *chance;
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    switch (i) {
    case 0:
        *(s16 *)(work + 0x66) = 0;
        break;
    case 1:
        *(s16 *)(work + 0x66) = 6;
        break;
    case 2:
        *(s16 *)(work + 0x66) = -6;
        break;
    default:
        work[9] = 1;
        break;
    }
    return 1;
}

#define actor ((Actor_8010C35C *)arg)
/* Applies the damage collected this frame: takes it off the actor's life, plays the hit sound and, when the actor is beaten, starts its fall or blows it up. */
s32 func_8010C35C(void *arg) {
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
                        if (actor->pos.y == ((s32 (*)(void *))func_80048E6C)(actor)) {
                    case 0:
                            actor->routine = 6;
                        } else if (actor->pos.y == ((s32 (*)(void *))func_80049448)(actor)) {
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
                            ((void (*)(void *, void *, s32))func_80047228)(actor, &actor->pos, actor->level);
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

extern u8 *D_8011C2A8[];

extern ScriptState D_80122460;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Selects an animation script by index and applies its first entry. */
void func_8010C5D0(u8 *actor, s32 index) {
    s32 value;

    D_80122460.entry = D_8011C2A8[index];
    D_80122460.frame = 0;
    value = Uv_cell_offset(*D_80122460.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_8011C2E0[];

extern ScriptState D_80122468;

/* Selects an animation script by index and applies its first entry. */
void func_8010C644(u8 *actor, s32 index) {
    s32 value;

    D_80122468.entry = D_8011C2E0[index];
    D_80122468.frame = 0;
    value = Uv_cell_offset(*D_80122468.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

/* Steps the actor's two looping scripts. An entry is four bytes: a value and
 * the number of frames to hold it. A hold of zero or less means "go back that
 * many entries". When the hold runs out the script moves to the next entry
 * and sends its value to the actor's model (one target per script).
 * It is typed s32 without a return because the file's callers pass its
 * result on. */
s32 func_8010C6B8(void *actor) {
    s16 *timer;
    u8 *entry;
    s16 frames;

    frames = *(s16 *)(D_80122460.entry + 2);
    if (frames <= 0) {
        D_80122460.entry += frames * 4;
        D_80122460.frame = 0;
    }
    timer = &D_80122460.frame;
    (*timer)++;
    entry = D_80122460.entry;
    if (*timer == *(s16 *)(entry + 2)) {
        D_80122460.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(*(void **)((u8 *)actor + 0x88), 0x110010, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
    frames = *(s16 *)(D_80122468.entry + 2);
    if (frames <= 0) {
        D_80122468.entry += frames * 4;
        D_80122468.frame = 0;
    }
    timer = &D_80122468.frame;
    (*timer)++;
    entry = D_80122468.entry;
    if (*timer == *(s16 *)(entry + 2)) {
        D_80122468.entry = entry + 4;
        *timer = 0;
        Model_part_uv_copy(*(void **)((u8 *)actor + 0x88), 0x130012, Uv_cell_offset(entry[4], 0x2A, 0x33, 6));
    }
}

#include "stage_cue_entry.h"
s32 func_8010C6B8(void *);
extern u16 Scene_shot;
extern s32 D_800C4C64;
extern CueEntry *D_80122470;
extern CueEntry *D_80122474;
extern u8 Scene_work[];
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_8010C820(void *arg) {
    u8 *actor = arg;
    u8 *scene = Scene_work;

    if (*(u8 *) &D_80122470->scene != 0xFF && D_80122470->scene == Scene_shot && D_80122470->time == D_800C4C64) {
        func_8010C5D0(actor, D_80122470->index);
        D_80122470++;
    }
    if (*(u8 *) &D_80122474->scene != 0xFF && D_80122474->scene == *(u16 *) (scene + 8) &&
        D_80122474->time == *(s32 *) (scene + 0x1C)) {
        func_8010C644(actor, D_80122474->index);
        D_80122474++;
    }
    return func_8010C6B8(actor);
}

extern CueEntry D_8011C338;
extern CueEntry D_8011C3A4;

/* Sets up the actor and its two cue tables. */
M2C_UNK func_8010C930(void *arg) {
    u8 *work = arg;

    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s16 *)(work + 0x158) = *(s16 *)(work + 0x15A) = *(s16 *)(work + 0x15C) = 0x200;
    work[0xAC] = 0;
    *(s32 *)(work + 0x78) = 0;
    *(s16 *)(work + 0x56) = 0x8A5;
    Obj_anim_set(work, work[0xAC], 0);
    D_80122470 = &D_8011C338;
    D_80122474 = &D_8011C3A4;
    work[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C9C8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        Obj_anim_set(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CA18(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 0x10U;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    Obj_anim_set(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

extern void *D_800C4C78;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CA64(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x32) {
        M2C_FIELD(D_800C4C78, s8 *, 9) = 1;
        M2C_FIELD(D_800C4C78, s8 *, 0xA) = 0;
    }
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3D) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CACC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3D) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CAFC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 0x11U;
    M2C_FIELD(arg0, s8 *, 0xE) = 1;
    Obj_anim_set(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CB4C(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x17) {
        M2C_FIELD(arg0, s8 *, 0xC) = 0x1E;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CB7C(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CBB0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x15D17);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x2C) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CBF4(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3D) {
        M2C_FIELD(arg0, u8 *, 0xAC) = 0x12U;
        M2C_FIELD(arg0, s8 *, 0xE) = 2;
        Obj_anim_set(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC58(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x20) {
        M2C_FIELD(arg0, s8 *, 0xd) = 0x1E;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC88(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) - 1;
    M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(D_800C4C78, s8 *, 9) = 0;
        M2C_FIELD(D_800C4C78, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x13;
        Obj_anim_set(arg0, 0x13, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD04(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x2D) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x14;
        Obj_anim_set(arg0, 0x14, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD60(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x30000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3B) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010CDA0(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010CDA8(u8 *work) {
    D_8011C440[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CDE4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
    Obj_anim_set(arg0, 0x15, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE2C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x50000);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_8011C474[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE40(void *arg0) {
    u8 temp_v1;

    D_8011C474[M2C_FIELD(arg0, u8 *, 0xA)]();
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 2) || (temp_v1 == 0x16)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CEB8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x16;
        Obj_anim_set(arg0, 0x16, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CF0C(u8 *work) {
    M2C_FIELD(work, s8 *, 0xAC) = 0x17;
    Obj_anim_set(work, 0x17, 0);
    M2C_FIELD(work, s8 *, 0x108) = 0x14;
    M2C_FIELD(work, s8 *, 0x114) = 0x15;
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

extern void *D_800C4C70;
extern void *D_800C4CA8;
extern void *D_800C4CAC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CF60(u8 *work) {
    if (*M2C_FIELD(work, u8 **, 0x98) == 0x78) {
        M2C_FIELD(D_800C4C70, s8 *, 9) = 1;
        M2C_FIELD(D_800C4CA8, s8 *, 9) = 1;
        Effect_free(D_800C4CAC);
    }
    if (*M2C_FIELD(work, u8 **, 0x98) == 0x7F) {
        M2C_FIELD(work, s8 *, 0xAC) = 0x18;
        Obj_anim_set(work, 0x18, 0);
    }
}

void func_8010CF0C(u8 *work);
void func_8010CF60(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010CFF8(u8 *work) {
    if (work[0xA] == 0) {
        func_8010CF0C(work);
    } else {
        func_8010CF60(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D038(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x19;
        Obj_anim_set(arg0, 0x19, 0);
        M2C_FIELD(D_800C4C70, s8 *, 9) = 2;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D09C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x30;
    Obj_anim_set(arg0, 0x30, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D0E4(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x26) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x22;
        Obj_anim_set(arg0, 0x22, 0);
        M2C_FIELD(arg0, s8 *, 0xD) = 0x2F;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D144(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) - 1;
    M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + 0xFFFE4C42);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010D184(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010D18C(u8 *work) {
    D_8011C47C[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D1C8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1a;
    Obj_anim_set(arg0, 0x1a, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D210(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff8db6e);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x15) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010D254(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010D25C(u8 *work) {
    D_8011C48C[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D298(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x1b;
        Obj_anim_set(arg0, 0x1b, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D2EC(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1c;
    Obj_anim_set(arg0, 0x1c, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D334(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x9) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D364(void *arg0) {
    s32 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (temp_a1 + 0xFFFD8000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x20) {
        M2C_FIELD(arg0, s32 *, 0x1C) = temp_a1;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010D3A4(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010D3AC(u8 *work) {
    D_8011C498[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D3E8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1d;
    Obj_anim_set(arg0, 0x1d, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D430(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x8) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D460(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff70000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0xd) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D4A0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFF70000);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x73333);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x26) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010D4F4(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010D4FC(u8 *work) {
    D_8011C4A8[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D538(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1E;
    Obj_anim_set(arg0, 0x1E, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    M2C_FIELD(D_800C4C70, s8 *, 9) = 3;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D590(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xffe00000);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_8011C4BC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D5A4(void *arg0) {
    u8 temp_v1;

    D_8011C4BC[M2C_FIELD(arg0, u8 *, 0xA)]();
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 3) || (temp_v1 == 0xb)) {
        Sound_call(0x91, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D61C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1f;
    Obj_anim_set(arg0, 0x1f, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D664(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xffdf8000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x28) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D6A8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xffec0000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3c) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D6E8(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3f) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D718(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x20;
    Obj_anim_set(arg0, 0x20, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010D760(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010D768(u8 *work) {
    D_8011C4C4[work[0xa]](work);
}

extern void (*D_8011C4DC[])(void *);

/* Runs the current step routine, moves and animates. */
M2C_UNK func_8010D7A4(actor)
    UpdateActor *actor;
{
    D_8011C4DC[actor->step](actor);
    Vec_fixed_to_short((u8 *)actor + 0x1C, (u8 *)actor + 0x14);
    if (*(s8 *)((u8 *)actor + 0xC) == 0) {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
}

M2C_UNK func_8010C820(void *);
M2C_UNK func_8010C930(void *);
M2C_UNK func_8010D7A4();
extern u16 Player_pos;
extern u16 Player_pos_y;
extern u16 Player_pos_z;
extern u16 D_800B51DC;
extern u16 D_800B51DE;
extern u16 D_800B51E0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor05_r1_main(void *arg0) {
    D_800B51DC = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51DE = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51E0 = M2C_FIELD(arg0, u16 *, 0x18);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010D7A4();
        func_8010C820(arg0);
    } else {
        func_8010C930(arg0);
    }
    Player_pos = M2C_FIELD(arg0, u16 *, 0x14);
    Player_pos_y = M2C_FIELD(arg0, u16 *, 0x16);
    Player_pos_z = M2C_FIELD(arg0, u16 *, 0x18);
}

extern u8 *D_8011C5CC[];

extern ScriptState D_80122478;

/* Selects an animation script by index and applies its first entry. */
void func_8010D8C0(u8 *actor, s32 index) {
    s32 value;

    D_80122478.entry = D_8011C5CC[index];
    D_80122478.frame = 0;
    value = Uv_cell_offset(*D_80122478.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_8011C5F4[];

extern ScriptState D_80122480;

/* Selects an animation script by index and applies its first entry. */
void func_8010D934(u8 *actor, s32 index) {
    s32 value;

    D_80122480.entry = D_8011C5F4[index];
    D_80122480.frame = 0;
    value = Uv_cell_offset(*D_80122480.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

/* Advances both animation scripts and loads the new frame's picture when a step ends. */
s32 func_8010D9A8(void *arg) {
    u8 *actor = arg;

    if (++D_80122478.frame == *(s16 *)(D_80122478.entry + 2)) {
        D_80122478.entry += 4;
        if (*(s16 *)(D_80122478.entry + 2) <= 0) {
            D_80122478.entry += *(s16 *)(D_80122478.entry + 2) * 4;
        }
        D_80122478.frame = 0;
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, Uv_cell_offset(*D_80122478.entry, 0x2A, 0x33, 6));
    }
    if (++D_80122480.frame == *(s16 *)(D_80122480.entry + 2)) {
        D_80122480.entry += 4;
        if (*(s16 *)(D_80122480.entry + 2) <= 0) {
            D_80122480.entry += *(s16 *)(D_80122480.entry + 2) * 4;
        }
        D_80122480.frame = 0;
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, Uv_cell_offset(*D_80122480.entry, 0x2A, 0x33, 6));
    }
}

s32 func_8010D9A8(void *);
extern CueEntry *D_80122488;
extern CueEntry *D_8012248C;
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_8010DAE0(void *arg) {
    u8 *actor = arg;
    u8 *scene = Scene_work;

    if (*(u8 *) &D_80122488->scene != 0xFF && D_80122488->scene == Scene_shot && D_80122488->time == D_800C4C64) {
        func_8010D8C0(actor, D_80122488->index);
        D_80122488++;
    }
    if (*(u8 *) &D_8012248C->scene != 0xFF && D_8012248C->scene == *(u16 *) (scene + 8) &&
        D_8012248C->time == *(s32 *) (scene + 0x1C)) {
        func_8010D934(actor, D_8012248C->index);
        D_8012248C++;
    }
    return func_8010D9A8(actor);
}

extern u8 D_8011C630[];
extern u8 D_8011C684[];
#define W4ARG ((u8 *)arg)
/* Sets up the model and its two cue tables, then advances. */
M2C_UNK func_8010DBF0(void *arg) {
    W4ARG[0] |= 2;
    Obj_model_set(W4ARG, 0);
    W4ARG[0xAC] = 0;
    Obj_anim_set(W4ARG, 0, 0);
    *(s16 *)(W4ARG + 0x158) = *(s16 *)(W4ARG + 0x15A) = *(s16 *)(W4ARG + 0x15C) = 0x200;
    D_80122488 = (CueEntry *)D_8011C630;
    D_8012248C = (CueEntry *)D_8011C684;
    *(s16 *)(W4ARG + 0x15E) = 0x2108;
    *(s32 *)(W4ARG + 0x78) = 0;
    W4ARG[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DC84(s32 arg0) {
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DCAC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    Obj_anim_set(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Move the actor forward at a fixed speed. */
void func_8010DD04(void *work) {
    Obj_move_by_heading(work, 0x50, 0, 0);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_8011C6EC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DD2C(void *arg0) {
    u8 temp_v1;

    D_8011C6EC[M2C_FIELD(arg0, u8 *, 0xA)]();
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 6) || (temp_v1 == 0x16)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DDA4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 0x12U;
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    Obj_anim_set(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DDFC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 5) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        Obj_anim_set(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010DE60(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010DE68(u8 *work) {
    D_8011C6F4[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DEA4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x13;
    Obj_anim_set(arg0, 0x13, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DEEC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x59) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x14;
        Obj_anim_set(arg0, 0x14, 0);
        M2C_FIELD(arg0, s8 *, 0xE) = 9;
        M2C_FIELD(arg0, s8 *, 0xF) = 5;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010DF54(void) {
}

extern s32 (*D_8011C700[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DF5C(void *arg0) {
    D_8011C700[M2C_FIELD(arg0, u8 *, 0xA)]();
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DFB0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
        Obj_anim_set(arg0, 0x15, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E004(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x16;
        Obj_anim_set(arg0, 0x16, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E058(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x17;
        Obj_anim_set(arg0, 0x17, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E0AC(void *arg0) {
    u8 temp_v1;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x18;
        Obj_anim_set(arg0, 0x18, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Obj_move_by_heading(arg0, -0x17, 0, 0);
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 2) || (temp_v1 == 0x25)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E144(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x19;
    Obj_anim_set(arg0, 0x19, 0);
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Moves on once the animation reaches its marker, while pushing forward. */
void func_8010E198(u8 *actor) {
    if (**(u8 **)(actor + 0x98) == 0x1A) {
        actor[0xA]++;
    }
    Obj_move_by_heading(actor, -0x17, 0, 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E1E4(s32 arg0) {
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010E20C(u8 *work) {
    D_8011C70C[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E248(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x1c;
        Obj_anim_set(arg0, 0x1c, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E29C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1A;
    Obj_anim_set(arg0, 0x1A, 0);
    M2C_FIELD(arg0, s8 *, 0xC) = 0x2C;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E2E8(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E31C(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0xf) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Rises, and advances once the script reaches its mark. */
void func_8010E34C(u8 *actor) {
    *(s32 *)(actor + 0x24) += 0xFFEC0000;
    if (**(u8 **)(actor + 0x98) == 0x1A) {
        *(s32 *)(actor + 0x20) += 0x300000;
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E394(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x300000);
}

extern s32 (*D_8011C718[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E3A8(void *arg0) {
    D_8011C718[M2C_FIELD(arg0, u8 *, 0xA)]();
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E3FC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s32 *, 0x1C) = 0x01F40000;
        M2C_FIELD(arg0, s32 *, 0x20) = 0xE5EA0000;
        M2C_FIELD(arg0, s32 *, 0x24) = 0xFB2C0000;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x1B;
        Obj_anim_set(arg0, 0x1B, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Vec_fixed_to_short(arg0 + 0x1C, arg0 + 0x14);
}

extern void (*D_8011C72C[])(u8 *);

/* Runs the current step, moves the actor and draws its shadow. */
M2C_UNK func_8010E474(work)
    u8 *work;
{
    D_8011C72C[work[9]](work);
    if (*(s8 *)(work + 0xC) == 0) {
        Obj_anim_step((UpdateActor *)work);
    } else {
        Obj_pose_unpack((UpdateActor *)work);
        Obj_model_build_yaw((UpdateActor *)work);
    }
    Shadow_queue_obj((UpdateActor *)work, 0x32, 0x2AB, 0);
}

M2C_UNK func_8010DAE0(void *);
M2C_UNK func_8010DBF0(void *);
M2C_UNK func_8010E474();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor05_r2_main(void *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;
    u8 temp_v1;

    D_800B51DC = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51DE = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51E0 = M2C_FIELD(arg0, u16 *, 0x18);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010E474();
        func_8010DAE0(arg0);
    } else {
        func_8010DBF0(arg0);
    }
    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    if ((temp_v1 != 0) && (temp_v1 == 1)) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) + 1;
        M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
        if ((s8) temp_v0 == 4) {
            M2C_FIELD(arg0, u8 *, 0xD) = 0U;
            temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x15E) + 0x421;
            M2C_FIELD(arg0, u16 *, 0x15E) = temp_v0_2;
            if ((s16) temp_v0_2 == 0x4210) {
                M2C_FIELD(arg0, u8 *, 0xB) = 0U;
            }
        }
    }
    Player_pos = M2C_FIELD(arg0, u16 *, 0x14);
    Player_pos_y = M2C_FIELD(arg0, u16 *, 0x16);
    Player_pos_z = M2C_FIELD(arg0, u16 *, 0x18);
}

extern u8 *D_8011C784[];

extern ScriptState D_80122490;

/* Selects an animation script by index and applies its first entry. */
void func_8010E5F8(u8 *actor, s32 index) {
    s32 value;

    D_80122490.entry = D_8011C784[index];
    D_80122490.frame = 0;
    value = Uv_cell_offset(*D_80122490.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_8011C790[];

extern ScriptState D_80122498;

/* Selects an animation script by index and applies its first entry. */
void func_8010E66C(u8 *actor, s32 index) {
    s32 value;

    D_80122498.entry = D_8011C790[index];
    D_80122498.frame = 0;
    value = Uv_cell_offset(*D_80122498.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, value);
}

/* Advances both animation scripts and loads the new frame's picture when a step ends. */
s32 func_8010E6E0(void *arg) {
    u8 *actor = arg;

    if (++D_80122490.frame == *(s16 *)(D_80122490.entry + 2)) {
        D_80122490.entry += 4;
        if (*(s16 *)(D_80122490.entry + 2) <= 0) {
            D_80122490.entry += *(s16 *)(D_80122490.entry + 2) * 4;
        }
        D_80122490.frame = 0;
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, Uv_cell_offset(*D_80122490.entry, 0x2A, 0x33, 6));
    }
    if (++D_80122498.frame == *(s16 *)(D_80122498.entry + 2)) {
        D_80122498.entry += 4;
        if (*(s16 *)(D_80122498.entry + 2) <= 0) {
            D_80122498.entry += *(s16 *)(D_80122498.entry + 2) * 4;
        }
        D_80122498.frame = 0;
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, Uv_cell_offset(*D_80122498.entry, 0x2A, 0x33, 6));
    }
}

s32 func_8010E6E0(void *);
extern CueEntry *D_801224A0;
extern CueEntry *D_801224A4;
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_8010E818(void *arg) {
    u8 *actor = arg;
    u8 *scene = Scene_work;

    if (*(u8 *) &D_801224A0->scene != 0xFF && D_801224A0->scene == Scene_shot && D_801224A0->time == D_800C4C64) {
        func_8010E5F8(actor, D_801224A0->index);
        D_801224A0++;
    }
    if (*(u8 *) &D_801224A4->scene != 0xFF && D_801224A4->scene == *(u16 *) (scene + 8) &&
        D_801224A4->time == *(s32 *) (scene + 0x1C)) {
        func_8010E66C(actor, D_801224A4->index);
        D_801224A4++;
    }
    return func_8010E6E0(actor);
}

extern u8 D_8011C798[];
extern u8 D_8011C7B0[];

/* Sets the actor up and points the two cue tables. */
M2C_UNK func_8010E928(void *arg) {
    u8 *work = arg;

    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x78) = 0;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    Obj_anim_set(work, 0, 0);
    D_801224A0 = (CueEntry *)D_8011C798;
    D_801224A4 = (CueEntry *)D_8011C7B0;
    work[8]++;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010E9BC(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E9C4(void *arg0) {
    Obj_anim_set(arg0, 0x10, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EA04(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x18) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Falls, and turns round once the animation reaches its mark. */
void func_8010EA34(u8 *actor) {
    *(s32 *)(actor + 0x24) += 0x50000;
    if (**(u8 **)(actor + 0x98) == 0x36) {
        Obj_anim_set(actor, 0x11, 0);
        *(u16 *)(actor + 0x56) += 0x800;
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EAA0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x50000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0xe) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EAE0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x200000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x1C) {
        Obj_anim_set(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB44(void *arg0) {
    u8 temp_v1;

    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 4) || (temp_v1 == 0xC)) {
        Sound_call(0x91, 0, 0x64);
    }
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x200000);
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010EBA8(u8 *work) {
    D_8011C7C4[work[0xa]](work);
}

extern void (*D_8011C7DC[])(u8 *);

/* Runs the current step, then updates and draws the actor. */
s32 func_8010EBE4(actor)
    u8 *actor;
{
    D_8011C7DC[actor[9]](actor);
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step((UpdateActor *)actor);
    Shadow_queue_obj((UpdateActor *)actor, 0x32, 0x2AB, 0);
}

M2C_UNK func_8010E818(void *);
M2C_UNK func_8010E928(void *);
M2C_UNK func_8010EBE4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor05_r3_main(void *arg0) {
    D_800B51DC = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51DE = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51E0 = M2C_FIELD(arg0, u16 *, 0x18);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010EBE4();
    } else {
        func_8010E928(arg0);
    }
    func_8010E818(arg0);
    Player_pos = M2C_FIELD(arg0, u16 *, 0x14);
    Player_pos_y = M2C_FIELD(arg0, u16 *, 0x16);
    Player_pos_z = M2C_FIELD(arg0, u16 *, 0x18);
}

/* Sets up the actor's starting position, sprite and colour. */
M2C_UNK func_8010ECF0(actor)
    u8 *actor;
{
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x1C) = 0x2000000;
    *(s32 *)(actor + 0x20) = 0xE3FF0000;
    actor[0xAC] = 0;
    *(s32 *)(actor + 0x24) = 0x3000000;
    Obj_anim_set(actor, actor[0xAC], 0);
    ((s8 *)actor)[0x107] = ((s8 *)actor)[0x10B] = -1;
    actor[0x128] = 0xD;
    *(s16 *)(actor + 0x158) = *(s16 *)(actor + 0x15A) = *(s16 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x78) = 0;
    actor[0x103] = 0;
    *(s16 *)(actor + 0x15E) = 0x14A5;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED88(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EDD4(void *arg0) {
    Obj_anim_set(arg0, 0x10, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

M2C_UNK Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EE14(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x12) {
        Obj_anim_set(arg0, 0x11, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Obj_move_by_heading(arg0, 0x17, 0, 0);
}

/* Move the actor forward at a fixed speed. */
void func_8010EE7C(void *work) {
    Obj_move_by_heading(work, 0x17, 0, 0);
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010EEA4(u8 *work) {
    D_8011C7E4[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEE0(void *arg0) {
    Obj_anim_set(arg0, 0x12, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EF20(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x77) {
        Obj_anim_set(arg0, 0x14, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8010EF74(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8010EF7C(u8 *work) {
    D_8011C7F0[work[0xa]](work);
}

/* On the first step, starts animation 19 and advances. */
void func_8010EFB8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 19, 0);
        actor[0xA]++;
    }
}

extern void (*D_8011C7FC[])(void *);

// Run the current step handler, then animate and move the actor.
M2C_UNK func_8010F004(actor)
    u8 *actor;
{
    D_8011C7FC[actor[9]](actor);
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Shadow_queue_obj((UpdateActor *) actor, 0x190, 0x200, 0);
    Obj_anim_step((UpdateActor *) actor);
}

M2C_UNK func_8010ECF0();
M2C_UNK func_8010F004();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor08_r2_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010F004();
        return;
    }
    func_8010ECF0();
}

/* Sets the sprite up and starts its first animation. */
M2C_UNK func_8010F0B4(work)
    u8 *work;
{
    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x78) = 0;
    *(s32 *)(work + 0x158) = 0x2000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    *(s8 *)(work + 0x10B) = -1;
    *(s8 *)(work + 0x107) = -1;
    work[0x103] = 0;
    work[0x128] = 0xD;
    Obj_anim_set(work, 0, 0);
    work[8]++;
}

void Obj_model_build_rot(void *);

/* Starts the first animation once, then keeps it running. */
void func_8010F140(u8 *work) {
    if (work[0xA] == 0) {
        Obj_anim_set(work, 0, 0);
        work[0xA]++;
    } else {
        Obj_anim_step_pose(work);
        Obj_model_build_rot(work);
    }
}

/* Starts animation 0x15 once, then plays it. */
void func_8010F1A0(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0x15, 0);
        actor[0xA]++;
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    }
}

/* Starts animation 0x16 once, then plays it. */
void func_8010F200(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0x16, 0);
        actor[0xA]++;
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F260(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Obj_anim_set(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

extern void (*D_8011C80C[])(void *);

/* Moves the actor and runs the current step routine. */
M2C_UNK func_8010F2AC(actor)
    UpdateActor *actor;
{
    Vec_fixed_to_short((u8 *)actor + 0x1C, (u8 *)actor + 0x14);
    D_8011C80C[actor->step](actor);
    Shadow_queue_obj(actor, 0x190, 0x200, 0);
}

M2C_UNK func_8010F0B4();
M2C_UNK func_8010F2AC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor08_r3_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010F2AC();
        return;
    }
    func_8010F0B4();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
void func_80051BAC(UpdateActor *);
extern void (*Shot06_mode_tbl[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void Shot06_main(UpdateActor *actor) {
    u16 pos[4];

    Shot06_mode_tbl[actor->routine](actor);
    if (!(actor->pad3[0] & 1)) {
        actor->padE[1]++;
    }
    if ((s8) actor->padE[1] == 6) {
        actor->padE[1] = 0;
    }
    pos[0] = M2C_FIELD(actor, u16 *, 0x90);
    pos[1] = M2C_FIELD(actor, u16 *, 0x92);
    pos[2] = M2C_FIELD(actor, u16 *, 0x94);
    if (!(actor->pad3[0] & 1)) {
        if (actor->padA[0] != 0) {
            Hit_sphere_add(pos, 0x20, 0, 0x4000, actor->x1, (u8 *) actor + 0x9C, 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(pos, 0x20, 0, 0x8000, actor->x1, (u8 *) actor + 0x9C, 0x08000000, 0, 0x80);
        }
        func_80051BAC(actor);
    }
    Shadow_queue_obj(actor, 0x3C, 0x200, 0);
}

extern TextureOffset D_8011C81C[], D_8011C834[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 func_8010FDD4(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void Shot06_init(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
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
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = D_8011C834[object->frame].u;
        object->v = D_8011C834[object->frame].v;
    } else {
        object->u = D_8011C81C[object->frame].u;
        object->v = D_8011C81C[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_8010FDD4(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 Player_heading;
s32 Obj_move_accel_limited(ThrownObject *);
void func_80110164(ThrownObject *object, void *request);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void Shot06_play(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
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
        if (obj->x7C == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = Effect_alloc();
        if (effect != NULL) {
            func_80110164(obj, effect);
        }
        obj->flags = 0;
        Shot_free((s32)obj);
        return;
    }
    obj->x7C = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = D_8011C834[obj->frame].u;
        obj->v = D_8011C834[obj->frame].v;
    } else {
        obj->u = D_8011C81C[obj->frame].u;
        obj->v = D_8011C81C[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (func_8010FDD4(obj)) {
        obj->routine = 3;
        obj->xD = 0;
    }
    if (obj->xC >= 0x96) {
        obj->routine = 3;
        obj->xD = 0;
    } else {
        obj->xC++;
    }
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    obj->pad75[1] = 0;
}

/* Turns the object into a sprite at its position, spawns the follow-up and removes it. */
void Shot06_free(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_8011C834[obj->frame].u;
        obj->v = D_8011C834[obj->frame].v;
    } else {
        obj->u = D_8011C81C[obj->frame].u;
        obj->v = D_8011C81C[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        func_80110164(obj, work);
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
        func_80110164(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* A thrown object lying on the ground. A hit sends it flying away from the
   player again; a destroying hit, or the end of its time, bursts it. Near the
   end of its time it flashes, faster in the last half. */
void Shot06_mode3(ThrownObject *obj) {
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
        obj->xA = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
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
            obj->u = D_8011C834[obj->frame].u;
            obj->v = D_8011C834[obj->frame].v;
        } else {
            obj->u = D_8011C81C[obj->frame].u;
            obj->v = D_8011C81C[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    func_8010FDD4(obj);
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    timer = obj->xD;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->xD++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

/* Start the effect sprite: colour, position history and texture frame. */
void Shot06_mode4(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = D_8011C834[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011C834[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_8011C81C[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011C81C[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void func_8004AC8C(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Handles what a thrown object touched this frame. On the floor it bounces at
   five eighths of its speed, or stops when it is slow. It makes its sound and
   a puff of dust with its own sprite. Returns 1 once it has come to rest. */
s16 func_8010FDD4(ThrownObject *object) {
    extern s8 Game_stage_no;
    s16 landed = 0;
    s32 touched = func_8004B414(object);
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
        func_8004AC8C(&object->speedX, touched);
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

/* Fills an effect request at the object's position. */
void func_80110164(ThrownObject *object, void *request) {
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

/* Fills an effect request at the object's position. */
void Effect19_fill(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

extern s32 (*Shot0A_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot0A_main(void *arg0) {
    Shot0A_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
}

extern u8 D_8011C880[];
extern u8 *Obj_work_get(s32);
extern void Sight_probe_reset(u8 *);
extern void Shot0A_play(u8 *);

/* Sets up the actor and runs its first update. */
void Shot0A_init(u8 *actor) {
    *(u8 **)(actor + 0xF0) = Obj_work_get(*(s8 *)(actor + 0xC));
    if (!(actor[0xE] & 1)) {
        actor[0] |= 2;
    }
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s32 *)(actor + 0x88) = *(s32 *)(*(u8 **)(actor + 0xF0) + 0x88);
    *(s16 *)(actor + 0xB2) = *(s8 *)(actor + 0xD);
    *(s16 *)(actor + 0xBC) = 0x10;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xD0) = 0;
    Sight_probe_reset(actor + 0xE0);
    *(s32 *)(actor + 0xF4) = 0x1000;
    *(s32 *)(actor + 0xF8) = 0x1000;
    *(s32 *)(actor + 0xFC) = 0x1000;
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_8011C880;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
    Shot0A_play(actor);
}

void RotMatrix(s16 *, void *);
void ScaleMatrix(void *, void *);
s32 func_80111634(u8 *);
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

/* Per-frame update: keeps the previous place, flashes when hit, follows the
   parent's part while attached, runs the current routine, rebuilds the
   matrix, and probes the ground and the way ahead. */
extern void Shot0A_play(u8 *arg) {
    extern void (*Shot0A_act_tbl[])(void *);
    extern Vec16_8011032C D_801224AC;
    extern Vec32_8011032C D_801224B4;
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
        ((void (*)(void *))func_80111634)(actor);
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
        D_801224AC.x = actor->rot.z;
        D_801224AC.y = actor->rot.x;
        D_801224AC.z = actor->rot.y;
        ((void (*)(void *, void *))RotMatrix)(&D_801224AC, &actor->matrix);
        D_801224B4.x = 0x200;
        D_801224B4.y = 0x200;
        D_801224B4.z = 0x200;
        ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, &D_801224B4);
    }
    if (work->flags & 0x40) {
        D_801224AC = actor->pos;
        D_801224B4 = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        actor->pos = D_801224AC;
        actor->fixed = D_801224B4;
    }
    if ((actor->flags & 1) && (work->flags & 8)) {
        D_801224AC = actor->pos;
        D_801224B4 = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        work->ahead = actor->pos;
        actor->pos = D_801224AC;
        actor->fixed = D_801224B4;
        ((void (*)(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_capsule_add)(&work->ahead, 0x50, &actor->pos, 0x40, 0x200, 0xA000, actor->size, work->trail, work->tint | 0x9880000, 0x800000, 0);
    }
}

void Shot0A_free(void) {
    ((void (*)())Shot_free)();
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void Shot0A_act0(void) {
}

#include "stage_grab_vec.h"

extern GrabBlock8011085C Player_pos_fixed;
extern GrabVec8011085C D_801224C4;
extern GrabBlock8011085C D_801224CC;

/* Pulls the player toward the actor, then releases an effect. */
void Shot0A_act1(u8 *actor) {
    u8 *state = actor + 0xBC;
    GrabPlayer8011085C *player = (GrabPlayer8011085C *)Player_work;
    u8 *actorPos;
    u8 *effect;
    s16 heading;
    s32 timer;
    GrabVec8011085C *playerPos;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        D_801224C4 = player->pos;
        D_801224CC = Player_pos_fixed;
        do {
            playerPos = &player->pos;
            actorPos = actor + 0x14;
            heading = Player_heading;
            *(s16 *)(actor + 0x54) = 0;
            *(s16 *)(actor + 0x58) = 0xC00;
            Player_heading = Vec_heading(playerPos, actorPos);
        } while (0);
        if (actor[0xE] & 0x40) {
            Obj_move_by_heading(player, 0, 0, 0x800);
        } else {
            Obj_move_by_heading(player, 0, 0, -0x800);
        }
        *(s16 *)(actor + 0x56) = Vec_heading(actorPos, playerPos);
        *(s16 *)(actor + 0x44) = (player->pos.x - *(s16 *)(actor + 0x14)) / 32;
        *(s16 *)(actor + 0x48) = (player->pos.z - *(s16 *)(actor + 0x18)) / 32;
        player->pos = D_801224C4;
        player->block = D_801224CC;
        player->heading = heading;
        *(s16 *)(state + 4) = 0x15;
        state[8] = 0;
        *(u16 *)state = (*(u16 *)state & 0xFFEF) | 0x40;
    case 1:
        timer = *(u16 *)(state + 4) - 1;
        *(s16 *)(state + 4) = timer;
        *(s16 *)(actor + 0x46) = (0x10 - timer) * 2;
        *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
        *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
        *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        if (!(func_8004B414(actor) & 0x3F00) && !(*(s32 *)(state + 0x14) & 0x2000000)) {
            break;
        }
        actor[0xA] = 2;
    case 2:
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0;
            Obj_move_by_heading(actor, 0x1000, 0, 0);
            *(GrabVec8011085C *)(effect + 0x38) = *(GrabVec8011085C *)(actor + 0x14);
        }
        actor[0] &= 0xFD;
        actor[0xE] |= 1;
        *(u16 *)state = (*(u16 *)state | 1) & 0xFFA1;
        break;
    }
}

typedef struct { s16 x[4]; } Pos80110BA0;

// Rise while a timer runs, then burst and hide.
void Shot0A_act2(u8 *actor) {
    u8 *sub = actor + 0xBC;
    u8 *effect;
    u8 *other;

    switch (actor[0xA]) {
    case 0:
        other = *(u8 **) (actor + 0xF0);
        actor[0xA] = 1;
        *(s16 *) (actor + 0x48) = 0;
        *(s16 *) (actor + 0x54) = 0;
        *(u16 *) (actor + 0x56) = *(u16 *) (other + 0x56);
        *(s16 *) (actor + 0x58) = 0xC00;
        *(s16 *) (actor + 0xC0) = 0x20;
        actor[0xC4] = 0;
        *(u16 *) (actor + 0xBC) = (*(u16 *) (actor + 0xBC) & 0xFFEF) | 0x40;
    case 1:
        if ((s16) --*(u16 *) (sub + 4) >= 0) {
            *(s16 *) (actor + 0x46) = (0x20 - *(u16 *) (sub + 4)) << 1;
            *(u16 *) (actor + 0x16) += *(u16 *) (actor + 0x46);
            *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x16) << 0x10;
            if (!(func_8004B414(actor) & 0x3F00) && !(*(s32 *) (sub + 0x14) & 0x2000000)) {
                break;
            }
        }
        actor[0xA] = 2;
    case 2:
        effect = Effect_alloc();
        if (effect) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0;
            *(Pos80110BA0 *) (effect + 0x38) = *(Pos80110BA0 *) (actor + 0x14);
        }
        actor[0] &= 0xFD;
        actor[0xE] |= 1;
        *(u16 *) sub = (*(u16 *) sub | 1) & 0xFFA1;
        break;
    }
}

/* Swells the part up and lets it shrink back, then applies the scale. */
void Shot0A_act3(u8 *work) {
    void ScaleMatrix(void *, void *);
    u8 *sub = work + 0xBC;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(sub + 4) = 0xA;
        sub[8] = 0;
        *(s32 *)(sub + 0x38) = 0x1000;
        *(s32 *)(sub + 0x3C) = 0x1000;
        *(s32 *)(sub + 0x40) = 0x1000;
    case 1:
        if (--*(s16 *)(sub + 4) >= 0) {
            *(s32 *)(sub + 0x3C) += 0x199;
            break;
        }
        work[0xA] = 2;
        *(s16 *)(sub + 4) = 0x1E;
        *(s32 *)(sub + 0x3C) = 0x2000;
    case 2:
        if (--*(s16 *)(sub + 4) >= 0) {
            break;
        }
        work[0xA] = 3;
        *(s16 *)(sub + 4) = 0xF;
    case 3:
        if (--*(s16 *)(sub + 4) < 0) {
            *(s32 *)(sub + 0x3C) = 0x1000;
            *(u16 *)sub |= 1;
        } else {
            *(s32 *)(sub + 0x3C) -= 0x111;
        }
        break;
    }
    ScaleMatrix(work + 0x8C, sub + 0x38);
}

M2C_UNK Camera_swing_set(M2C_UNK);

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
/* A fist that its owner fires off: it shakes (0, 1), pulls back (2), flies
   until it hits something or passes the player (3, 4), then turns to its
   owner (5), flies home in two legs (6, 7) and settles (8). It leaves a puff
   of smoke every other frame on the way out. */
void Shot0A_act4(void *arg) {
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
        if ((((s32 (*)(void *))func_8004B414)(actor) & 0x3F00) || (work->hit & 0x2000000)) {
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
        turn = ((s32 (*)(void *))func_8004B414)(actor);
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

/* Takes a hit: subtracts the damage and plays the matching sound. */
s32 func_80111634(u8 *work) {
    s32 damage = *(s32 *)(work + 0xD0) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(work + 0xD0) & 0x38000000) {
            if ((s16)(*(u16 *)(work + 0x6E) -= damage) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                Sound_call2(0xA2, work + 0x14);
            } else {
                Sound_call2(0xA0, work + 0x14);
            }
            *(s32 *)(work + 0xB4) = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

void Small_obj00_main(u8 *work) {
    Small_obj00_mode_tbl[work[0x8]](work);
}

RODATA_FILE(06);
extern s8 Game_area_no;
extern s32 *D_8011C898[];
extern s8 Small_obj00_watch_list;
extern u8 D_801224ED;
s32 Sce_flag_off(s32);

// Set-up: take this area's table entry, then clear the scenario flag that belongs to the stage.
void Small_obj00_init(u8 *work) {
    /* The original reads the area number through its address, as an array element. */
    extern s8 Game_stage_no[];

    work[0] = 1;
    M2C_FIELD(work, s8 *, 0x1D) = -1;
    M2C_FIELD(work, s8 *, 0x1C) = -1;
    M2C_FIELD(work, s32 *, 0x14) = D_8011C898[Game_stage_no[0]][Game_area_no];
    M2C_FIELD(work, s32 *, 0x18) = 0;
    Small_obj00_watch_list = -1;
    D_801224ED = 0xFF;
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
    work[8] = 1;
    Small_obj00_play(work);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern s32 D_801224DC, D_801224E0, D_801224E4, D_801224E8;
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

/* Follows the player across the areas of the map.
   Entering a new area: every watched object that is still there is restarted
   through its handler, and for every one that has gone the area's event flag
   is set. Staying in the current area: only the flags are set. At the end the
   four sets of "still there" bits are remembered for the next look. */
void Small_obj00_play(u8 *actor) {
    u8 *work = actor + 0x14;
    MapArea_80111810 *area;
    WatchedObject_80111810 *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 z;
    u8 *obj;

    for (area = *(MapArea_80111810 **)(actor + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)Player_pos >> 9) - area->left;
            z = ((s16)Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)z < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_80111810(Actor_live_bits, D_801224E0);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_80111810(Big_actor_live_bits, D_801224DC);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_80111810(Shot_live_bits, D_801224E4);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_80111810(Small_obj_live_bits, D_801224E8);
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
                *(MapArea_80111810 **)(work + 4) = area;
                actor[8] = 2;
            }
        } else {
            for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_80111810(Actor_live_bits, D_801224E0);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x40:
                    GONE_80111810(Big_actor_live_bits, D_801224DC);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x60:
                    GONE_80111810(Shot_live_bits, D_801224E4);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0xE0:
                    GONE_80111810(Small_obj_live_bits, D_801224E8);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                }
            }
        }
    }
    D_801224E0 = Actor_live_bits;
    D_801224DC = Big_actor_live_bits;
    D_801224E4 = Shot_live_bits;
    D_801224E8 = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 id;
    u8 kind;
    u8 x2, x3, x4, x5, x6;
    u8 turn;
    s32 x8;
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

/* Creates everything that belongs to the area the player has just entered,
   and lists what was created so that Small_obj00_play can watch it. */
void Small_obj00_mode2(u8 *actor) {
    u8 *work = actor + 0x14;
    s32 i = 0;
    MapArea_80111CD0 *area = *(MapArea_80111CD0 **)(actor + 0x18);
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&Small_obj00_watch_list;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->id != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    *(ActorVector *)(BYTES_80111CD0 + 0x38) = spawn->pos;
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
    work[8] = area->id;
    work[9] = area->start;
    actor[8] = 1;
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

/* Runs the door's routine, then draws the door dim and see-through while the player stands behind it. */
void Small_obj01_main(void *arg) {
    extern u8 D_8011C918[];
    extern EventSlot Map_block_models[];
    s32 Sce_flag_test();
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    Door_8011216C *actor = arg;
    SVec_8011216C playerScreen;
    SVec_8011216C besideScreen;
    SVec_8011216C doorScreen;
    SVec_8011216C beside;
    Vec_8011216C offset;
    Vec_8011216C playerView;
    Vec_8011216C besideView;
    Vec_8011216C doorView;
    Matrix_8011216C turn;

    /* The routine table follows the sixteen glow levels at D_8011C918. */
    (*(void (**)())&D_8011C918[0x10 + actor->routine * 4])();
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
s32 func_80048C60(u16 *);

/* Sets up a piece of scenery with its matrix and event handle. */
void Small_obj01_init(u8 *obj) {
    M2C_UNK RotMatrixY();

    obj[0] |= 6;
    Obj_model_set(obj, (s32)(obj + 3));
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    ((void (*)(s32, void *))RotMatrixY)(*(s8 *)(obj + 0xC) << 10, obj + 0x18);
    *(s32 *)(obj + 0x44) = func_80048C60((u16 *)(obj + 0x38));
    obj[8]++;
    *(s32 *)(obj + 0x2C) = Map_block_models[*(s32 *)(obj + 0x44)].value;
    *(s32 *)(obj + 0x30) = Model_find(*(s32 *)(*(s32 *)(obj + 0x2C) & 0xFFFFFF) & ~0x1000);
}

#include "stage_glow_pos.h"
extern s32 Prim_queue_count;
extern void *Prim_queue[];
extern u8 D_8011C918[];

/* Opens the way once the flags allow it, and draws the glow sprite. */
void Small_obj01_play(u8 *actor) {
    GlowPos pos[7];
    s32 *prim;
    s32 word;

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(actor + 0x44) == func_80048C60(&Player_pos) &&
        Sce_flag_test(*(s8 *)(actor + 0xD) + 0x7E0) == 0) {
        actor[8] = 2;
        actor[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, actor + 0x38);
    }
    if (*(s8 *)(actor + 0xD) == 4 && actor[3] != 0 && Sce_flag_test(0x7E1) != 0) {
        prim = *(s32 **)0x1F800070;
        Prim_queue[Prim_queue_count] = prim;
        *(s32 **)0x1F800070 = prim + 10;
        Prim_queue_count += 1;
        word = D_8011C918[actor[9]];
        actor[9] = (actor[9] + 1) & 0xF;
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

/* Spins the object and retires it when its timer ends. */
void Small_obj01_mode2(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

s32 func_80048C60(u16 *);

/* Start opening once the event flag is set or the carried object changes. */
void Small_obj01_mode3(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&Player_pos)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

M2C_UNK RotMatrixY(s16, void *);
/* Shrinks a turning part, then finishes with a sound. */
void Small_obj01_close(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x24) = 0;
    *(s16 *)(actor + 0x18) = (0x10 - actor[0xB]) << 8;
    ((void (*)(s32, void *))RotMatrixY)(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        actor[8]++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Writes this event's value into its slot of the table, then marks the event finished. */
void Small_obj01_mode5(u8 *work) {
    Map_block_models[*(s32 *)(work + 0x44)].value = *(s32 *)(work + 0x2C);
    work[8] = 0;
}

M2C_UNK func_801129D4();
M2C_UNK func_80112B28();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj02_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80112B28();
        return;
    }
    func_801129D4();
}

typedef struct { u16 u, v, size; } Frame1129D4;
extern Frame1129D4 D_8011C940[];

/* Sets up the sprite for this kind of effect. */
s32 func_801129D4(u8 *actor) {
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    *(u16 *)(actor + 0x38) = D_8011C940[actor[3]].u;
    *(u16 *)(actor + 0x3A) = D_8011C940[actor[3]].v;
    *(u16 *)(actor + 0x3C) = D_8011C940[actor[3]].size;
    *(s32 *)(actor + 0x40) = 0x2C808080;
    actor[0xD] = 0x64;
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112AB4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112AC0(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    if (temp_v1 != 0xA) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (temp_v1 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112AF4(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    if (temp_v1 == 0x64) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (temp_v1 + 1);
}

extern void (*D_8011C94C[])(void *);

/* Runs the current step and derives the scale from the actor's level. */
M2C_UNK func_80112B28(u8 *actor) {
    D_8011C94C[actor[9]](actor);
    *(s16 *)(actor + 0x28) = *(s16 *)(actor + 0x18) = (*(s8 *)(actor + 0xD) << 12) / 100;
}

M2C_UNK func_80112BDC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj03_main(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80113EA4(arg0);
        return;
    }
    func_80112BDC();
}

// Set the draw flags and an identity matrix for this prop.
M2C_UNK func_80112BDC(actor)
    u8 *actor;
{
    s32 flags = actor[0];
    s32 kind = actor[3];

    actor[0] = flags | 6;
    if (kind == 0 || kind == 0xA) {
        actor[0] = flags | 0xE;
    }
    if (actor[3] == 8) {
        Obj_model_set(actor, 0);
    }
    *(s32 *) (actor + 0x18) = 0x1000;
    *(s32 *) (actor + 0x1C) = 0;
    *(s32 *) (actor + 0x20) = 0x1000;
    *(s32 *) (actor + 0x24) = 0;
    *(s32 *) (actor + 0x28) = 0x1000;
    *(s32 *) (actor + 0x2C) = 0;
    *(s32 *) (actor + 0x30) = 0;
    *(s32 *) (actor + 0x34) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C70(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C84(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + 0x91A2B);
}

M2C_UNK RotMatrixY(s16, void *);
extern s32 (*D_8011CA08[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C9C(void *arg0) {
    D_8011CA08[M2C_FIELD(arg0, u8 *, 0xA)]();
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(arg0, s16 *, 0x46), arg0 + 0x18);
}

#include "stage_matrix_words.h"

/* Places the attached effect in front of its owner's joint. */
void func_80112D14(u8 *work) {
    extern u8 *Scene_actors;
    void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);
    void MulMatrix0(void *, void *, void *);
    void RotMatrix(s16 *, void *);
    void ScaleMatrix(void *, void *);
    void Effect_free(void *work);
    EffectVecL scale;
    EffectVecS offset;
    EffectVecS moved;
    MatrixWords turn;
    MatrixWords world;
    u8 *owner;

    if (*(s8 *)(work + 0xC) != 0) {
        Effect_free(work);
    }
    owner = Scene_actors;
    offset.x = 0x400;
    offset.y = 0;
    offset.z = 0;
    RotMatrix((s16 *)&offset, &turn);
    MulMatrix0(owner + 0x2A0, &turn, &world);
    *(s32 *)(work + 0x18) = world.w[0];
    *(s32 *)(work + 0x1C) = world.w[1];
    *(s32 *)(work + 0x20) = world.w[2];
    *(s32 *)(work + 0x24) = world.w[3];
    *(s32 *)(work + 0x28) = world.w[4];
    *(s32 *)(work + 0x2C) = world.w[5];
    *(s32 *)(work + 0x30) = world.w[6];
    *(s32 *)(work + 0x34) = world.w[7];
    scale.x = scale.y = scale.z = 0x8000;
    ScaleMatrix(work + 0x18, &scale);
    offset.x = 0x50;
    offset.y = 0;
    offset.z = -0x140;
    ApplyMatrixSV(&world, &offset, &moved);
    *(s16 *)(work + 0x38) = moved.x + *(u16 *)(owner + 0x198);
    *(s16 *)(work + 0x3A) = moved.y + *(u16 *)(owner + 0x19A);
    *(s16 *)(work + 0x3C) = moved.z + *(u16 *)(owner + 0x19C);
    *(s32 *)(work + 0x40) = 0x2808080;
}

void RotMatrix(s16 *, void *);
void ScaleMatrix(void *, void *);
void MulMatrix0(void *, void *, void *);

/* Orients the part from a bone matrix and places it between two of the bone points. */
void func_80112E80(u8 *work) {
    s32 scale[4];
    s16 rot[8];
    u8 matrix[0x40];
    u8 *body = Scene_actors;

    rot[0] = 0x400;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrix(rot, matrix);
    MulMatrix0(body + 0x2A0, matrix, work + 0x18);
    scale[0] = scale[1] = scale[2] = 0x8000;
    ScaleMatrix(work + 0x18, scale);
    *(s16 *)(work + 0x38) = (*(s16 *)(body + 0x1A0) + *(s16 *)(body + 0x1B8)) / 2;
    *(s16 *)(work + 0x3A) = (*(s16 *)(body + 0x1A2) + *(s16 *)(body + 0x1BA)) / 2;
    *(s16 *)(work + 0x3C) = (*(s16 *)(body + 0x1A4) + *(s16 *)(body + 0x1BC)) / 2;
    *(s32 *)(work + 0x40) = 0x2808080;
}

/* Resets the object's matrix and places it under the camera point. */
void func_80112F70(u8 *object) {
    u8 *view = Scene_actors;
    s16 work[0x30];
    s16 *rot = &work[8];

    *(s32 *)(object + 0x18) = 0x1000;
    *(s32 *)(object + 0x1C) = 0;
    *(s32 *)(object + 0x20) = 0x1000;
    *(s32 *)(object + 0x24) = 0;
    *(s32 *)(object + 0x28) = 0x1000;
    *(s32 *)(object + 0x2C) = 0;
    *(s32 *)(object + 0x30) = 0;
    *(s32 *)(object + 0x34) = 0;
    rot[0] = 0x400;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrix(rot, object + 0x18);
    *(u16 *)(object + 0x38) = *(u16 *)(view + 0x180) - 0x14;
    *(u16 *)(object + 0x3A) = *(u16 *)(view + 0x182);
    *(u16 *)(object + 0x3C) = *(u16 *)(view + 0x184);
    *(s32 *)(object + 0x40) = 0x2808080;
}

void func_80113010(u8 *work) {
    D_8011CA10[work[0x9]](work);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8011304C(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113054(void *arg0) {
    u16 var_v0;

    if (*(u16 *)0x1F800002 & 1) {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x3A) + 2;
    } else {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x3A) - 2;
    }
    M2C_FIELD(arg0, u16 *, 0x3A) = var_v0;
}

/* Stores the launch speed and advances the step. */
void func_8011308C(u8 *work) {
    u8 step = work[0xA] + 1;

    *(s32 *)(work + 0x44) = *(s16 *)(work + 0x3A) << 16;
    work[0xA] = step;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801130A8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + 0x1999a);
}

extern void (*D_8011CA20[])(u8 *);

/* Runs the current step and shakes the height every other frame. */
void func_801130C0(u8 *actor) {
    s32 height;
    u16 flag;

    D_8011CA20[actor[0xA]](actor);
    flag = *(u16 *)0x1F800002;
    height = *(s16 *)(actor + 0x46);
    *(s16 *)(actor + 0x3A) = height;
    if (flag & 1) {
        *(s16 *)(actor + 0x3A) = height + 2;
    } else {
        *(s16 *)(actor + 0x3A) = height - 2;
    }
}

void func_80113130(u8 *work) {
    D_8011CA28[work[0x9]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011316C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
}

/* Resets the matrix, takes the height from the area work and moves on. */
void func_80113194(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(u16 *)(actor + 0x3A) = *(u16 *)(Scene_actors + 0x1BA);
    actor[0xA]++;
}

extern u8 *D_8011C9FC[];
void func_80113E10(u8 *);

/* Holds the actor at its height limit and now and then fires. */
void func_801131D8(u8 *actor) {
    u8 *boss = Scene_actors;
    s32 index = *(s8 *)(boss + 0xE);
    u8 *state = *(u8 **)(boss + 0x98);
    s16 height = *(s16 *)(boss + 0x1BA);
    s32 limit = D_8011C9FC[index][*state];

    if (*(s16 *)(actor + 0x3A) >= height - limit) {
        *(s16 *)(actor + 0x3A) = height - limit;
        if (rand() % 6 == 0) {
            func_80113E10(actor);
        }
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80113280(u8 *work) {
    D_8011CA34[work[0xa]](work);
}

extern void *D_800C4C94;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801132BC(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    M2C_FIELD(D_800C4C94, s8 *, 9) = 1;
    M2C_FIELD(D_800C4C94, s8 *, 0xA) = 0;
}

/* Sinks the object and notifies the owner once it is far enough down. */
void func_801132EC(u8 *obj) {
    s32 depth = *(s32 *)(obj + 0xC);

    depth += 0xFFFEC000;

    if (depth <= -0x320000) {
        obj[0xA]++;
        ((u8 *)D_800C4C94)[9] = 0;
        ((u8 *)D_800C4C94)[0xA] = 0;
    }
    *(s32 *)(obj + 0xC) = depth;
    *(u16 *)(obj + 0x3A) = depth >> 16;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_8011334C(void) {
}

extern void (*D_8011CA3C[])(u8 *);

/* Dispatches on the actor's step. */
void func_80113354(u8 *actor) {
    s32 unused[4];

    D_8011CA3C[actor[0xA]](actor);
}

/* Starts the fall from the actor's current height. */
void func_80113390(u8 *actor) {
    actor[0xC] = 0x12;
    *(s32 *)(actor + 0x44) = *(s16 *)(actor + 0x3A) << 16;
    actor[0xA]++;
}

/* Rises a little each frame, sometimes spawning, until above zero. */
void func_801133B4(u8 *actor) {
    *(s32 *)(actor + 0x44) += 0x14000;
    *(s16 *)(actor + 0x3A) = *(s32 *)(actor + 0x44) >> 16;
    if (rand() % 6 == 0) {
        func_80113E10(actor);
    }
    if (*(s16 *)(actor + 0x3A) > 0) {
        actor[0xA]++;
    }
}

/* Shakes the actor until its timer runs out. */
void func_8011344C(u8 *actor) {
    if (*(u16 *)0x1F800002 & 1) {
        *(s16 *)(actor + 0x3A) = -2;
    } else {
        *(s16 *)(actor + 0x3A) = 2;
    }
    if ((--actor[0xC] << 24) == 0) {
        *(s16 *)(actor + 0x3A) = 0;
        actor[0xA]++;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801134A0(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_801134A8(u8 *work) {
    D_8011CA48[work[0xa]](work);
}

void func_801134E4(u8 *work) {
    D_8011CA58[work[0x9]](work);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80113520(void) {
}

/* Stores the launch speed and advances the step. */
void func_80113528(u8 *work) {
    u8 step = work[0xA] + 1;

    *(s32 *)(work + 0x44) = *(s16 *)(work + 0x3c) << 16;
    work[0xA] = step;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113544(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x44) + 0xFFFD8000;
    M2C_FIELD(arg0, s32 *, 0x44) = temp_v0;
    M2C_FIELD(arg0, s16 *, 0x3C) = (s16) (temp_v0 >> 0x10);
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80113564(u8 *work) {
    D_8011CA68[work[0xa]](work);
}

void func_801135A0(u8 *work) {
    D_8011CA70[work[0x9]](work);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801135DC(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801135E4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0x12;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

// Advance the fall; at the floor shake the screen, otherwise sometimes spawn.
void func_80113600(u8 *actor) {
    *(s32 *) (actor + 0x44) += 0x14E80;
    *(u16 *) (actor + 0x3A) += *(s32 *) (actor + 0x44) >> 16;
    if (*(s16 *) (actor + 0x3A) > 0) {
        func_80113C30(actor);
        D_800BC744[0] += 0x100000;
        actor[0xA]++;
    } else if ((rand() & 3) == 0) {
        func_80113C98(actor);
    }
}

/* Lowers the shared height by one step and advances the script. */
void func_801136A4(u8 *work) {
    extern s32 D_800BC744[];

    D_800BC744[0] -= 0x100000;
    work[0xA]++;
}

/* Shakes the actor until its timer runs out. */
void func_801136D0(u8 *actor) {
    if (*(u16 *)0x1F800002 & 1) {
        *(s16 *)(actor + 0x3A) = -2;
    } else {
        *(s16 *)(actor + 0x3A) = 2;
    }
    if ((--actor[0xC] << 24) == 0) {
        *(s16 *)(actor + 0x3A) = 0;
        actor[0xA]++;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80113724(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_8011372C(u8 *work) {
    D_8011CA78[work[0xa]](work);
}

void func_80113768(u8 *work) {
    D_8011CA8C[work[0x9]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801137A4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
        M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        M2C_FIELD(arg0, s32 *, 0x40) = 0x808080;
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 6);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801137FC(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113804(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

typedef struct { u8 value, pad; } Cell8011381C;
extern Cell8011381C D_8011CA94[];
extern Cell8011381C D_8011CA95[];
u8 *Model_face_get(s32, s32);

/* Every third frame moves both quads to the next cell of the animation. */
void func_8011381C(u8 *work) {
    u8 *p;

    if ((s8)++work[0xD] == 3) {
        work[0xD] = 0;
        p = Model_face_get(*(s32 *)(work + 0x14), 0x10001);
        p[0] = p[2] = D_8011CA94[*(s8 *)(work + 0xE)].value + 1;
        p[4] = p[6] = D_8011CA94[*(s8 *)(work + 0xE)].value + 0x1F;
        p[1] = D_8011CA95[*(s8 *)(work + 0xE)].value + 0x2F;
        p[3] = D_8011CA95[*(s8 *)(work + 0xE)].value + 0x10;
        p[5] = D_8011CA95[*(s8 *)(work + 0xE)].value + 0x3E;
        p[7] = D_8011CA95[*(s8 *)(work + 0xE)].value + 1;
        p = Model_face_get(*(s32 *)(work + 0x14), 0x10000);
        p[0] = p[2] = D_8011CA94[*(s8 *)(work + 0xE)].value + 0x1F;
        p[4] = p[6] = D_8011CA94[*(s8 *)(work + 0xE)].value + 0x3E;
        p[1] = D_8011CA95[*(s8 *)(work + 0xE)].value + 0x3E;
        p[3] = D_8011CA95[*(s8 *)(work + 0xE)].value + 1;
        p[5] = D_8011CA95[*(s8 *)(work + 0xE)].value + 0x2F;
        p[7] = D_8011CA95[*(s8 *)(work + 0xE)].value + 0x10;
        if ((s8)++work[0xE] == 6) {
            work[0xD] = 0;
            work[0xA]++;
        }
    }
}

void func_80113D64(u8 *);

/* Counts frames, sinks the object and sometimes spawns a particle. */
void func_80113A6C(u8 *actor) {
    if ((s8)++actor[0xD] == 7) {
        actor[0xD] = 0;
        actor[0xA]++;
        D_800BC744[0] += 0x100000;
    }
    *(u16 *)(actor + 0x3C) -= 0x49;
    if (!(rand() & 3)) {
        func_80113D64(actor);
    }
}

/* Lowers the shared height by one step and advances the script. */
void func_80113B00(u8 *work) {
    extern s32 D_800BC744[];

    D_800BC744[0] -= 0x100000;
    work[0xA]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113B2C(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) + 1;
    M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
    if ((s8) temp_v0 == 2) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x3C) = (u16) (M2C_FIELD(arg0, u16 *, 0x3C) + 0x20);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80113B70(void) {
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void func_80113B78(u8 *work) {
    D_8011CAA0[work[0xa]](work);
}

void func_80113BB4(u8 *work) {
    D_8011CAB8[work[0x9]](work);
}

extern u8 *D_800C4C88[];

/* Copies the three 16-bit values at 0x38 from the object this one is linked to. */
void func_80113BF0(u8 *work) {
    u8 *other = D_800C4C88[(s8)work[0xC]];

    *(u16 *)(work + 0x38) = *(u16 *)(other + 0x38);
    *(u16 *)(work + 0x3A) = *(u16 *)(other + 0x3A);
    *(u16 *)(work + 0x3C) = *(u16 *)(other + 0x3C);
}

/* Spawns a marker effect at the actor's position. */
void func_80113C30(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 4;
        effect[3] = 0;
        effect[0xC] = 4;
        effect[0xD] = 0;
        *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x38);
        *(u16 *)(effect + 0x1E) = 0;
        *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x3C);
        effect[8] = 0;
        effect[9] = 0;
    }
}

/* Drops a piece of debris near the actor, scattered at random. */
void func_80113C98(u8 *actor) {
    u8 *piece = Effect_alloc();
    s32 base;

    if (piece != 0) {
        rand();
        piece[0] = 1;
        piece[2] = 3;
        piece[3] = 0;
        piece[0xC] = 3;
        piece[0xD] = 0;
        piece[0xF] = 0;
        base = *(s16 *)(actor + 0x38);
        *(s16 *)(piece + 0x1C) = (rand() & 1) ? base - 0x182 : base + 0x182;
        *(s16 *)(piece + 0x1E) = *(u16 *)(actor + 0x3A) + (rand() & 0x1FF) - 0xCF;
        base = *(s16 *)(actor + 0x3C);
        *(s16 *)(piece + 0x20) = (rand() & 1) ? base - 0x40 : base + 0x40;
        piece[8] = 0;
        piece[9] = 0;
    }
}

/* Throws a spark to one side of the actor. */
void func_80113D64(u8 *actor) {
    u8 *effect = (u8 *)Effect_alloc();
    s32 x;

    if (effect != 0) {
        rand();
        effect[0] = 1;
        effect[2] = 3;
        effect[3] = 0;
        effect[0xC] = 3;
        effect[0xD] = 0;
        effect[0xF] = 0;
        x = *(s16 *)(actor + 0x38);
        if (rand() & 1) {
            *(s16 *)(effect + 0x1C) = x - 0x80;
        } else {
            *(s16 *)(effect + 0x1C) = x + 0x80;
        }
        *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x3A) - 0x20;
        *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x3C);
        effect[8] = 0;
        effect[9] = 0;
    }
}

/* Spawns a falling fragment just beside the actor. */
void func_80113E10(u8 *actor) {
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 1;
        child[2] = 3;
        child[3] = 0;
        child[0xC] = 3;
        child[0xD] = 0;
        child[0xF] = 1;
        *(u16 *)(child + 0x1C) = *(u16 *)(actor + 0x38) + (rand() & 0xFF) - 0x7F;
        *(u16 *)(child + 0x1E) = *(u16 *)(actor + 0x3A);
        *(u16 *)(child + 0x20) = *(u16 *)(actor + 0x3C);
        child[8] = 0;
        child[9] = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80113E9C(void) {
}

void func_80113EA4(u8 *work) {
    D_8011CAC0[work[0x3]](work);
}

extern s32 (*Small_obj05_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj05_main(void *arg0) {
    Small_obj05_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

void Small_obj05_play(void *arg);

/* Sets up the effect's matrix, colour and size, then draws it. */
void Small_obj05_init(u8 *actor) {
    u8 *st = actor + 0x2C;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(u32 *)(actor + 0x40) = 0x808080;
    *(s16 *)(actor + 0x2C) = 0xE;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    if (actor[3] & 0xF0) {
        *(s16 *)(actor + 0x44) = 0x22;
    } else {
        *(s16 *)(actor + 0x44) = 0xA0;
    }
    *(u16 *)(actor + 0x46) = *(u16 *)(actor + 0x3E);
    *(s32 *)(st + 4) = 0;
    *(s32 *)(st + 8) = 0;
    Small_obj05_play(actor);
}

s32 func_80114370(u8 *work);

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

/* Updates a small object: rolls its random number, runs its routine, and
   draws its glow a little above it while it is visible. */
void Small_obj05_play(void *arg) {
    extern void (*Small_obj05_act_tbl[])();
    extern s32 D_8011CAF8[];
    extern s32 D_8011CB00[];

    if (actor->flags & 8) {
        actor->color = 0x808080;
    }
    actor->random = ((s32 (*)(void))rand)();
    if (actor->flags & 2) {
        ((s32 (*)(void *))func_80114370)(actor);
    }
    Small_obj05_act_tbl[actor->routine](actor);
    if (actor->kind & 1) {
        if (actor->routine != 1) {
            ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 5, -1, 0);
        }
        if ((actor->kind & 1) && (actor->flags & 4)) {
            actor->pos.y -= 0x80;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
                &actor->pos, 0xA0, 0, D_8011CB00[actor->look >> 4], actor->group,
                actor->matrix, D_8011CAF8[actor->look >> 4], 0, 0x80);
            actor->pos.y += 0x80;
        }
    }
}
#undef actor

M2C_UNK Small_obj_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj05_free(void) {
    Small_obj_free();
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void Small_obj05_act0(void) {
}

#include "stage_pop_item.h"

void func_80047228(void *, void *, s32);
void func_80052528(void *);
extern PopScale D_8011CB08;

/* Container that flashes, swells and breaks open. */
void Small_obj05_act1(u8 *actor) {
    u8 *sub = actor + 0x2C;
    u8 *effect;
    s32 type;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xC] = 1;
        *(s32 *)(actor + 0x40) = 0x808080;
        *(u16 *)(actor + 0x2C) &= 0xFFF7;
        func_80052528(actor);
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x42;
            *(PopVec *)(effect + 0x38) = *(PopVec *)(actor + 0x38);
            *(u16 *)(effect + 0x3A) -= 0x80;
        }
    case 1:
        if (--*(s8 *)(actor + 0xC) != 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xC] = 1;
        *(s32 *)(actor + 0x40) = 0x2E808080;
    case 2:
        if (++*(s8 *)(actor + 0xC) == 5) {
            Small_obj_free(actor);
            type = actor[3] & 0xF;
            if (type == 1) {
                func_80047228(actor, actor + 0x38, 2);
                Sce_flag_on(*(s16 *)(actor + 0x46));
            } else {
                if (type == 2) {
                    Sce_flag_on(*(s16 *)(actor + 0x46));
                }
                func_80047228(actor, actor + 0x38, *(u16 *)(sub + 2) & 1);
            }
        } else {
            *(s32 *)(actor + 0x40) += 0xFFDFDFE0;
            D_8011CB08.x += *(s8 *)(actor + 0xC) * 0x14;
            D_8011CB08.y = D_8011CB08.z = D_8011CB08.x;
            ScaleMatrix(actor + 0x18, &D_8011CB08);
        }
        break;
    }
}

/* Takes pending damage and plays the matching hit sound. */
s32 func_80114370(u8 *work) {
    s32 damage = *(s32 *)(work + 0x30) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(work + 0x30) & 0x1C000000) {
            *(u16 *)(work + 0x44) -= damage;
            if (*(s16 *)(work + 0x44) <= 0) {
                work[9] = 1;
                *(s16 *)(work + 0xA) = 0;
                *(u16 *)(work + 0x2C) &= 0xFFFD;
                Sound_call2(0xA2, work + 0x38);
            } else {
                Sound_call2(0xA0, work + 0x38);
            }
            *(s32 *)(work + 0x40) = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, work + 0x38);
        }
    }
    return 1;
}

void Small_obj06_main(u8 *work) {
    Small_obj06_mode_tbl[work[0x8]](work);
}

extern u8 *D_8011CC9C[];

/* Advances the actor and clears the state word of every listed entry. */
void Small_obj06_init(u8 *actor) {
    s16 i;
    u8 *list;
    u8 *entry;

    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    for (i = 0; D_8011CC9C[i] != (u8 *)-1; i++) {
        list = D_8011CC9C[i];
        if (list != NULL) {
            entry = list;
            while (*(s8 *)entry != -1) {
                *(s32 *)(entry + 8) = 0;
                entry += 0x10;
            }
        }
    }
}

extern void (*D_8011CB24[])(u8 *, u8 *);
/* Runs the placement script of the current room. */
void Small_obj06_play(u8 *actor) {
    u8 *record = D_8011CC9C[Game_area_no];

    *(s16 *)(actor + 0x38) = (s16)Player_pos >> 9;
    *(s16 *)(actor + 0x3A) = (s16)Player_pos_z >> 9;
    while (*(s8 *)record != -1) {
        D_8011CB24[*(s8 *)record](actor, record);
        record += 0x10;
    }
}

M2C_UNK Small_obj_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj06_free(void) {
    Small_obj_free();
}

/* Starts the event once, when the object is still in an early state. */
void func_801145F4(s32 arg0, u8 *obj) {
    if (Sce_flag_test(0x610) == 0) {
        switch (*(s8 *)(obj + 8)) {
        case 0:
        case 1:
            if (func_801159F8(arg0, obj) != 0) {
                obj[8] = 1;
                Cd_xa_seek(0);
            }
            break;
        }
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Cd_xa_seek(M2C_UNK);
s32 func_801159F8(s32, void *);
extern s32 Moji_flag;
extern u8 Player_status_flag;

/* Talk spot that can be used once. Step 0 waits for the player to talk and
 * opens the message. Step 1 waits for the message to close, then gives the
 * reward and marks the spot as used. */
void func_8011466C(u8 *actor, s8 *task) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x610) == 0) {
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                task[8] = 1;
                MojiTaskExec2(0, task[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                actor[0] |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Cd_xa_seek(5);
                Sce_flag_on(0x610);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Cd_xa_seek(M2C_UNK);
s32 func_801159F8(s32, void *);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114774(s32 arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x612) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (func_801159F8(arg0, arg1) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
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

M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
s32 func_801159F8(s32, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114838(s32 arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x613) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (func_801159F8(arg0, arg1) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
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

s32 func_801159F8(s32 actor, void *arg1);

/* Shows the examine message once, then sets the flag. */
void func_801148F4(u8 *actor, s8 *task) {
    u8 *player;

    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x614) == 0) {
        player = Player_work;
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                task[8] = 1;
                if (((Player_heading - 0x200) & 0xFFF) < 0x400) {
                    ((void (*)(s32, s32))MojiTaskExec2)(0, task[1]);
                } else {
                    ((void (*)(s32, s32))MojiTaskExec2)(0, task[1] + 1);
                }
                player[0xBD] |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                actor[0] |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x614);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

// Try the event once while flag 0x615 is clear.
void func_80114A34(s32 actor, u8 *state) {
    if (Sce_flag_test(0x615) == 0) {
        switch (*(s8 *) (state + 8)) {
        case 0:
        case 1:
            if (func_801159F8(actor, state)) {
                state[8] = 1;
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

/* Opens a message when the area is entered and closes the event once no object is left inside it. */
void func_80114AAC(s32 actor, Area_80114AAC *area) {
    Object_80114AAC *object;
    s32 i;
    u32 x;
    u32 z;

    if (!Sce_flag_test(0x60A)) {
        switch (area->step) {
        case 0:
            if (func_801159F8(actor, area) && Sce_flag_test(0x607)) {
                area->step = 1;
                area->timer = 0;
                Sce_flag_on(0x615);
                if (!Sce_flag_test(0x622)) {
                    MojiTaskExec2(0, area->message);
                }
            }
            break;
        case 1:
            if (!(Moji_flag & 0x8000000) || Sce_flag_test(0x622)) {
                for (i = 0, object = Actor_pool; i < 0x10; object++, i++) {
                    if (object->active & 1) {
                        x = (object->x >> 9) - area->left;
                        z = (object->z >> 9) - area->top;
                        if (x < area->width && z < area->depth) {
                            break;
                        }
                    }
                }
                if (i == 0x10) {
                    area->step = 2;
                    if (!Sce_flag_test(0x622)) {
                        ((void (*)(s32, s32))MojiTaskExec2)(0, area->message + 1);
                    }
                    Sce_flag_on(0x61F);
                }
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000) || Sce_flag_test(0x622)) {
                area->step = 3;
            }
            break;
        }
    }
}

/* Talk spot that can be used once. Step 0 waits for the player to talk and
 * opens the message. Step 1 waits for the message to close, then gives the
 * reward and marks the spot as used. */
void func_80114C88(u8 *actor, s8 *task) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x616) == 0) {
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                task[8] = 1;
                MojiTaskExec2(0, task[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                actor[0] |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Cd_xa_seek(14);
                Sce_flag_on(0x616);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

/* Talk spot that can be used once. Step 0 waits for the player to talk and
 * opens the message. Step 1 waits for the message to close, then gives the
 * reward and marks the spot as used. */
void func_80114D90(u8 *actor, s8 *task) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x617) == 0) {
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                task[8] = 1;
                MojiTaskExec2(0, task[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                actor[0] |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Cd_xa_seek(7);
                Sce_flag_on(0x617);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

/* Starts the message once the player has waited long enough in the spot. */
void func_80114E98(u8 *work, u8 *event) {
    s16 wait;

    if (Sce_flag_test(0x622) != 0 || Sce_flag_test(0x618) != 0) {
        return;
    }
    switch (*(s8 *)(event + 8)) {
    case 0:
        if (func_801159F8((s32)work, event) != 0 && *(s16 *)&Player_pos_y == -0xC1) {
            wait = *(s16 *)(event + 0xC);
            if (wait >= 0x5A) {
                event[8] = 1;
                MojiTaskExec2(0, *(s8 *)(event + 1));
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                work[0] |= 1;
            } else {
                *(s16 *)(event + 0xC) = wait + 1;
            }
        } else {
            *(s16 *)(event + 0xC) = 0;
        }
        break;
    case 1:
        if (!(Moji_flag & 0x8000000)) {
            Cd_xa_seek(0x15);
            Sce_flag_on(0x618);
            Player_status_flag &= 0xBF;
            Obj_work_flag_change(0x27E, 2);
            work[0] |= 1;
        }
        break;
    }
}

/* Shows the message once the actor is reached, then sets the event flag. */
void func_80114FE0(u8 *actor, s8 *task) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x619) == 0) {
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                task[8] = 1;
                MojiTaskExec2(0, task[1]);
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

/* Runs the message sequence of this event object. */
void func_801150CC(u8 *object, u8 *state) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x61A) == 0) {
        switch (*(s8 *)(state + 8)) {
        case 0:
            if (func_801159F8((s32)object, state) != 0) {
                state[8] = 1;
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x256, 1);
                object[0] |= 1;
            }
            break;
        case 1:
            if (*(s16 *)&Player_pos_y == func_80048E6C(Player_work)) {
                state[8] = 2;
                MojiTaskExec2(0, *(s8 *)(state + 1));
            }
            break;
        case 2:
            if (!(Moji_flag & 0x8000000)) {
                Sce_flag_on(0x61A);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x256, 2);
                object[0] |= 1;
            }
            break;
        }
    }
}

/* Offers the message once, then clears it after the text closes. */
void func_80115210(u8 *actor, s8 *task) {
    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x61B) == 0 &&
        (Sce_flag_test(0x608) == 0 || Sce_flag_test(0x609) == 0)) {
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                task[8] = 1;
                MojiTaskExec2(0, task[1]);
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                actor[0] |= 1;
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x61B);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

/* Shows the object's message once the player reaches it, then closes it. */
void func_80115330(u8 *actor, s8 *task) {
    u8 *player;

    if (Sce_flag_test(0x622) == 0 && Sce_flag_test(0x61C) == 0) {
        player = Player_work;
        switch (task[8]) {
        case 0:
            if (func_801159F8((s32)actor, task) != 0) {
                if (Sce_flag_test(0x608) == 0 || Sce_flag_test(0x609) == 0) {
                    task[8] = 1;
                    if (Sce_flag_test(0x61B) != 0) {
                        ((M2C_UNK (*)(s32, s32))MojiTaskExec2)(0, task[1]);
                    } else {
                        ((M2C_UNK (*)(s32, s32))MojiTaskExec2)(0, task[1] + 1);
                    }
                    player[0xBD] |= 0x40;
                    Obj_work_flag_change(0x27E, 1);
                    actor[0] |= 1;
                }
            }
            break;
        case 1:
            if ((Moji_flag & 0x08000000) == 0) {
                Sce_flag_on(0x61C);
                Player_status_flag &= ~0x40;
                Obj_work_flag_change(0x27E, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern u8 Player_status_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115480(u8 *arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x61D) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (Sce_flag_test(0x60E) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                *arg0 |= 1;
                Sce_flag_off(0x60E);
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x61D);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x27E, 2);
                *arg0 |= 1;
            }
            break;
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801155A4(u8 *arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x61E) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (func_801159F8((s32) arg0, arg1) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                *arg0 |= 1;
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x61E);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x27E, 2);
                *arg0 |= 1;
                Sce_flag_on(0x622);
            }
            break;
        }
    }
}

/* Story trigger: starts the message, waits, then clears the flag. */
void func_801156C8(u8 *actor, u8 *event) {
    if (Sce_flag_test(0x621) == 0) {
        switch (*(s8 *)(event + 8)) {
        case 0:
            if (func_801159F8((s32)actor, event) != 0 && Sce_flag_test(0x620) != 0) {
                event[8] = 1;
                Player_status_flag |= 0x40;
                Obj_work_flag_change(0x256, 1);
                actor[0] |= 1;
                *(s16 *)(event + 0xC) = 0x3C;
            }
            Sce_flag_off(0x620);
            break;
        case 1:
            if ((s16)--*(u16 *)(event + 0xC) < 0) {
                event[8] = 2;
                Obj_work_flag_change(0x20, 1);
                MojiTaskExec2(0, *(s8 *)(event + 1));
            }
            break;
        case 2:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x621);
                Player_status_flag &= 0xBF;
                Obj_work_flag_change(0x276, 2);
                actor[0] |= 1;
            }
            break;
        }
    }
}

M2C_UNK Cd_read_comb(M2C_UNK);
M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Cd_queue_wait();
extern s16 Screen_fade_state;
extern s32 D_8011CCC0[];
extern u32 D_8011CCE0;

/* Runs the one-time event behind flag 0x608: waits, shows its message and loads the chosen data from CD. */
void func_80115848(s32 actor, s8 *event) {
    u8 *player;
    s32 choice;

    if (Sce_flag_test(0x608) == 0) {
        player = Player_work;
        switch (event[8]) {
        case 0:
            event[8] = 1;
            player[0xBD] |= 0x40;
        case 1:
            if (D_8011CCE0 > 0x3C) {
                if (func_801159F8(actor, event) != 0) {
                    event[8] = 2;
                    Screen_fade_start(0xA);
                }
            } else {
                D_8011CCE0++;
            }
            break;
        case 2:
            if (Screen_fade_state == 0) {
                event[8] = 3;
                MojiTaskExec2(0, event[1]);
                Obj_work_flag_change(0x2FF, 5);
            }
            break;
        case 3:
            if (!(Moji_flag & 0x8000000)) {
                event[8] = 4;
                choice = Moji_flag + 1;
                Cd_read_comb(D_8011CCC0[(s8)choice]);
                Cd_queue_wait();
                player[0x170] = choice;
                Obj_work_flag_change(0x2FF, 0xA);
                Screen_fade_start(2);
            }
            break;
        case 4:
            if (Screen_fade_state == 0) {
                player[0xBD] &= 0xBF;
                Sce_flag_on(0x608);
            }
            break;
        }
    }
}

/* Tests whether the actor stands inside a box. */
s32 func_801159F8(s32 actor, void *arg1) {
    u8 *box = arg1;

    if ((u16)(*(u16 *)(actor + 0x38) - (s8)box[2]) < *(u16 *)(box + 4) &&
        (u16)(*(u16 *)(actor + 0x3A) - (s8)box[3]) < *(u16 *)(box + 6)) {
        return 1;
    }
    return 0;
}

void Small_obj07_main(u8 *work) {
    Small_obj07_mode_tbl[work[0x8]](work);
}

/* Removes the actor if its flag is set, otherwise sets it up and links its event slot. */
void Small_obj07_init(u8 *actor) {
    s32 slot;

    if (Sce_flag_test(0x607)) {
        Small_obj_free(actor);
        return;
    }
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x40) = 0x808080;
    if (actor[3] != 0) {
        actor[8] = 5;
    } else {
        actor[8] = 1;
        *(s16 *)(actor + 0x20) = 0;
        slot = func_80048C60((u16 *)(actor + 0x38));
        *(s32 *)(actor + 0x44) = slot;
        *(s32 *)(actor + 0x2C) = Map_block_models[slot].value;
        *(s32 *)(actor + 0x30) = Model_find(0x40500);
    }
    Sce_flag_off(0x607);
}

/* Starts the sequence once its event flag is set. */
void Small_obj07_play(u8 *actor) {
    if (Sce_flag_test((M2C_UNK)0x607) != 0) {
        actor[0xB] = 8;
        actor[8]++;
        Sound_call2((M2C_UNK)0x119, actor + 0x38);
        Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Camera_swing_set(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj07_mode2(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        Camera_swing_set(0x1E);
        Sound_call2(0x118, arg0 + 0x38);
    }
    M2C_FIELD(arg0, s16 *, 0x20) = (s16) ((8 - M2C_FIELD(arg0, u8 *, 0xB)) << 9);
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj07_mode3(void *arg0) {
    if (Sce_flag_test(0x61F) != 0) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x40;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        Sce_flag_on(0x60A);
        Sound_call2(0x119, arg0 + 0x38);
    }
}

extern void Sound_voice_off(s32);

/* Counts the effect down, shrinking it, and removes it at zero. */
void Small_obj07_mode4(u8 *actor) {
    u8 time = --actor[0xB];

    if (time == 0) {
        Sound_voice_off(0xF);
        Small_obj_free(actor);
    } else {
        if (time == 0x10) {
            Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x2C);
        }
        *(s16 *)(actor + 0x20) = actor[0xB] << 6;
    }
}

/* Opens the passage when the player stands inside the box. */
void Small_obj07_mode5(u8 *actor) {
    u32 width = 0x78;
    u32 height;
    u32 diff;

    if (width < (u32)(*(s16 *)&Player_pos - *(s16 *)(actor + 0x38) + 0x3C) || width < (u32)(*(s16 *)&Player_pos_z - *(s16 *)(actor + 0x3C) + 0x3C)) {
        return;
    }
    diff = *(s16 *)&Player_pos_y - *(s16 *)(actor + 0x3A) + 0xA;
    height = 0xAA;
    if (height < diff) {
        return;
    }
        Sce_flag_on(0x607);
        Sound_call2(0x11E, actor + 0x38);
        actor[0xB] = 0x10;
        actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj07_mode6(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    M2C_FIELD(arg0, s16 *, 0x20) = (s16) (M2C_FIELD(arg0, u8 *, 0xB) << 8);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj07_mode7(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void Small_obj07_mode8(void) {
}

M2C_UNK Small_obj_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj07_mode9(void) {
    Small_obj_free();
}

void Small_obj08_main(u8 *work) {
    Small_obj08_mode_tbl[work[0x8]](work);
}

typedef struct { s32 x; s32 y; s32 z; s32 pad; } Slot80115EAC;
typedef struct { u8 b[8]; } Quad80115EAC;
extern Quad80115EAC quads80115EAC[] asm("D_8012256C");
extern u16 D_801225EC[];
extern u8 D_8011CD0C[];
extern u8 D_8011CD14[];
extern u8 D_8011CD20[];
extern Slot80115EAC slots80115EAC[] asm("D_80122620");

// Set up this prop, or remove it when its flags say it is gone.
void Small_obj08_init(u8 *actor) {
    u32 n;
    u8 kind;
    s32 flag;
    s32 slot;
    u8 *model;
    u8 *source;

    actor[0] |= 6;
    kind = actor[3];
    if (kind >= 0x80) {
        if (Sce_flag_test(0x608) && Sce_flag_test(0x609)) {
            goto remove;
        }
        n = 1;
        Obj_model_set(actor, (s32) &n);
        *(s32 *) (actor + 0x40) = 0x2808080;
        *(u8 **) (actor + 0x10) = D_8011CD20;
    } else {
        flag = 0x608;
        if (kind & 0x1F) {
            flag = 0x609;
        }
        if (Sce_flag_test(flag)) {
        remove:
            Small_obj_free(actor);
            return;
        }
        n = 0;
        actor[9] = 0;
        Obj_model_set(actor, (s32) &n);
        *(s32 *) (actor + 0x40) = 0x808080;
        *(u8 **) (actor + 0x10) = D_8011CD14;
    }
    *(s32 *) (actor + 0x18) = 0x1000;
    *(s32 *) (actor + 0x1C) = 0;
    *(s32 *) (actor + 0x20) = 0x1000;
    *(s32 *) (actor + 0x24) = 0;
    *(s32 *) (actor + 0x28) = 0x1000;
    if (actor[3] < 0x80) {
        *(s16 *) (actor + 0x18) = *(s16 *) (actor + 0x20) = *(s16 *) (actor + 0x28) = 0x200;
        *(u16 *) (actor + 0x3A) -= 0x20;
    }
    RotMatrixY((actor[3] & 0x60) << 5, actor + 0x18);
    slots80115EAC[actor[3] & 1].x = 0;
    slots80115EAC[actor[3] & 1].y = 0;
    slots80115EAC[actor[3] & 1].z = 0;
    slots80115EAC[actor[3] & 1].pad = 0;
    if (actor[3] >= 0x80) {
        if (actor[3] == 0x81) {
            for (n = 0; n < 0x10; n++) {
                quads80115EAC[n] = *(Quad80115EAC *) Model_face_get(*(s32 *) (actor + 0x14), n | 0x10000);
            }
            source = *(u8 **) (*(u8 **) (actor + 0x14) + 0x70);
            n = 0;
            model = *(u8 **) (source + 0x24);
            do {
                D_801225EC[n] = *(u16 *) (model + 8 * n++ + 2);
            } while (n < 0x19);
        }
        actor[8] = 5;
        actor[0xA] = 0;
        actor[0] |= 0x40;
        if (actor[3] & 0x4F) {
            slot = func_80048C60((u16 *) (actor + 0x38));
            *(s32 *) (actor + 0x44) = slot;
            *(s32 *) (actor + 0xC) = Map_block_models[slot].value;
            *(s32 *) (actor + 0x2C) = Model_find(*(s32 *) (D_8011CD0C + (actor[3] & 0xF) * 4));
        }
    } else {
        actor[8] = 1;
        actor[0xA] = 0x64;
    }
    *(s32 *) (actor + 0x48) = (rand() & 7) * 3;
}

#include "stage_hit_slot.h"

/* Flashes and takes hits, breaking apart once its strength runs out. */
void Small_obj08_play(u8 *work) {
    extern s32 Player_examine_obj[];
    extern HitSlot D_80122620[];
    s32 ratan2(s32, s32);
    HitVec vec;
    s32 damage;
    s32 left;

    damage = D_80122620[work[3] & 1].hit & 0xFFFFFF;
    if (damage != 0) {
        *(s32 *)(work + 0x40) = 0xFFFFFF;
    } else {
        if (--work[9] == 0) {
            work[9] = ((rand() & 8) + 1) << 1;
            *(s32 *)(work + 0x40) = 0xFFC080;
            Sound_call2(0x11C, work + 0x38);
        } else {
            *(s32 *)(work + 0x40) = 0x808080;
        }
    }
    if (Player_examine_obj[0] == (s32)work) {
        Sce_flag_on(0x60E);
        Player_examine_obj[0] = 0;
        *(s32 *)(work + 0x10) = 0;
    }
    if (Sce_flag_test(0x61D) != 0) {
        Player_examine_obj[0] = 0;
        *(s32 *)(work + 0x10) = 0;
    }
    if (work[0xA] - damage < 0 || (D_80122620[work[3] & 1].hit & 0x20000000)) {
        vec = D_80122620[work[3] & 1].push;
        if (vec.w == 0) {
            *(s32 *)(work + 0x30) = -ratan2(vec.x, -vec.z);
        }
        work[0xB] = 0x10;
        *(s32 *)(work + 0x40) = 0x808080;
        work[8]++;
        Sound_call2(0xA2, work + 0x38);
        if (work[3] & 0x1F) {
            Sce_flag_on(0x609);
        } else {
            Sce_flag_on(0x608);
        }
    } else {
        work[0xA] -= damage;
        D_80122620[work[3] & 1].hit = 0;
        if (damage != 0) {
            Sound_call2(0xA0, work + 0x38);
        }
    }
    vec = *(HitVec *)(work + 0x38);
    vec.y -= 0x28;
    Hit_sphere_add(&vec, 0x50, 0, 0x8000, work[1], &D_80122620[work[3] & 1], 0x4000000, 0x800000, 0);
    func_80051B68((UpdateActor *)work, 5, -1, 0);
}

s32 SquareRoot0(s32);
s32 ratan2(s32, s32);
void func_8007BAC8(s32, void *);

/* Tilts the emitter as it winds down, then throws three pieces. */
void Small_obj08_mode2(u8 *work) {
    s32 scale[4];
    s32 unused[8];
    u8 *matrix = work + 0x18;
    u8 *piece;
    s32 t;
    s32 c;
    s32 i;

    *(s32 *)(work + 0x18) = 0x1000;
    *(s32 *)(work + 0x1C) = 0;
    *(s32 *)(work + 0x20) = 0x1000;
    *(s32 *)(work + 0x24) = 0;
    *(s32 *)(work + 0x28) = 0x1000;
    RotMatrixY((work[3] & 0x60) << 5, matrix);
    ((void (*)(s32, void *))RotMatrixY)(-*(s32 *)(work + 0x30), matrix);
    t = 0x10 - work[0xB];
    c = 0x1000 - (t * 16) * t;
    func_8007BAC8(ratan2(SquareRoot0(0x1000000 - c * c), c), matrix);
    ((void (*)(s32, void *))RotMatrixY)(*(s32 *)(work + 0x30), matrix);
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(matrix, scale);
    if (--work[0xB] == 0) {
        work[0xB] = 8;
        work[8]++;
        for (i = 0; i < 3; i++) {
            piece = Effect_alloc();
            if (piece != NULL) {
                piece[0] = 1;
                piece[2] = 0x83;
                piece[3] = 2;
                *(u16 *)(piece + 0x1C) = *(u16 *)(work + 0x38) - (((rsin(*(s32 *)(work + 0x30)) << 6) * i) >> 12);
                *(u16 *)(piece + 0x1E) = *(u16 *)(work + 0x3A) - 0x10;
                *(u16 *)(piece + 0x20) = *(u16 *)(work + 0x3C) - (((rcos(*(s32 *)(work + 0x30)) << 6) * i) >> 12);
            }
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj08_mode3(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

/* Drops an effect behind the actor and ends its routine. */
void Small_obj08_mode4(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x82;
        *(u16 *)(effect + 0x38) = *(u16 *)(actor + 0x38) - ((rsin(*(s32 *)(actor + 0x30)) * 100) >> 12);
        *(u16 *)(effect + 0x3A) = *(u16 *)(actor + 0x3A);
        *(u16 *)(effect + 0x3C) = *(u16 *)(actor + 0x3C) - ((rcos(*(s32 *)(actor + 0x30)) * 100) >> 12);
    }
    actor[8] = 9;
}

#include "stage_w4_glow_quad.h"
void Model_face_uv_set(s32, s32, GlowQuadUv *);
extern GlowQuadUv D_8012256C[];

/* Scrolls the model texture, jitters its points and flickers the light. */
void Small_obj08_mode5(u8 *work) {
    GlowQuadUv uv;
    u32 i;
    u8 phase;
    u8 *points;
    s32 size;
    s32 jitter;
    s32 spare[4];

    if (work[3] == 0xA0) {
        work[0xA] += 2;
        if (work[0xA] >= 0x40) {
            work[0xA] = 0;
        }
        phase = work[0xA];
        for (i = 0; i < 0x10; i++) {
            uv = D_8012256C[i];
            uv.u0 = D_8012256C[i].u0 + phase;
            uv.u1 = D_8012256C[i].u1 + phase;
            uv.u2 = D_8012256C[i].u2 + phase;
            uv.u3 = D_8012256C[i].u3 + phase;
            Model_face_uv_set(*(s32 *)(work + 0x14), i | 0x10000, &uv);
        }
        points = *(u8 **)(*(u8 **)(*(u8 **)(work + 0x14) + 0x70) + 0x24);
        for (i = 0; i < 0x19; i++) {
            jitter = (rand() & 7) - 4;
            *(s16 *)(points + i * 8 + 2) = D_801225EC[i] - jitter;
        }
    }
    (*(s32 *)(work + 0x48))++;
    if (Sce_flag_test(0x608) != 0 || Sce_flag_test(0x609) != 0) {
        if (Sce_flag_test(0x608) != 0 && Sce_flag_test(0x609) != 0) {
            if (work[3] & 0x4F) {
                *(s32 *)&Map_block_models[*(s32 *)(work + 0x44)] = *(s32 *)(work + 0x2C);
            }
            work[0xB] = 8;
            work[8]++;
        }
        size = (rand() & 0x1F) + 0x10;
        *(s32 *)(work + 0x40) = (size << 16) | ({ s32 t = (size << 8) | 0x2000000; t; }) | size;
        if (*(u32 *)(work + 0x48) >= 0x1F && (work[3] & 0x40)) {
            Sound_call2(0x11B, work + 0x38);
            *(s32 *)(work + 0x48) = 0;
        }
    } else {
        size = (rand() & 0x3F) + 0x40;
        *(s32 *)(work + 0x40) = (size << 16) | ({ s32 t = (size << 8) | 0x2000000; t; }) | size;
        if (*(u32 *)(work + 0x48) >= 0x19 && (work[3] & 0x40)) {
            Sound_call2(0x11A, work + 0x38);
            *(s32 *)(work + 0x48) = 0;
        }
    }
}

/* Fades the effect out and marks it finished when the count runs out. */
void Small_obj08_mode6(u8 *actor) {
    s32 shade = actor[0xB] << 3;

    *(s32 *)(actor + 0x40) = ((shade << 16) | 0x2000000) | (shade << 8) | shade;
    if (--actor[0xB] == 0) {
        actor[8] = 9;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj08_mode7(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj08_mode8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

M2C_UNK Small_obj_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj08_mode9(void) {
    Small_obj_free();
}

/* Fades the flash down and moves it. */
void func_80116A9C(u8 *actor) {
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
void func_80116B28(void *arg) {
    u8 *actor = arg;

    actor[0] |= 2;
    actor[8]++;
    ((void (*)(void *))func_80116A9C)(actor);
}

void func_80116B5C(void) {
    Effect_free();
}

void func_80116B7C(u8 *work) {
    D_8011CD54[work[0x8]](work);
}

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_80116BB8(u8 *work) {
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
                func_80116B7C(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void func_80116BB8(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void Effect00_main(u8 *work) {
    if (work[0x3] == 1) {
        func_80116B7C(work);
    } else if (work[0x8] != 2) {
        func_80116BB8(work);
    } else {
        Effect_free(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
u8 *func_80116D60(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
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
            func_80116BB8(work);
        }
    }
    return work;
}

extern void (*Effect02_mode_tbl[])();
extern void (*D_8011CD68[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void Effect02_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011CD68[work[3]];
    } else {
        handler = Effect02_mode_tbl[work[8]];
    }
    handler();
}

/* Drops a randomly offset spark every fourth frame. */
void func_80116ED4(u8 *actor) {
    u8 *spark;
    s32 r;

    if (!(actor[0xB] & 3)) {
        spark = Effect_alloc();
        spark[0] = 3;
        spark[2] = 2;
        spark[0xC] = 2;
        spark[3] = 0;
        spark[0xD] = 1;
        spark[0xE] = actor[0xE];
        *(u16 *)(spark + 0x1C) = *(u16 *)(actor + 0x1C);
        *(u16 *)(spark + 0x1E) = *(u16 *)(actor + 0x1E);
        *(u16 *)(spark + 0x20) = *(u16 *)(actor + 0x20);
        *(s16 *)(spark + 0x1C) += rand() % 20 - 10;
        *(s16 *)(spark + 0x1E) += (rand() >> 8) % 38 - 19;
        *(s16 *)(spark + 0x20) += (rand() >> 4) % 20 - 10;
        if (*(s8 *)(spark + 0xE) == 7) {
            *(s32 *)(spark + 0x14) = 0x3D48000E;
        } else {
            *(s32 *)(spark + 0x14) = 0x3D48002E;
        }
        *(s32 *)(spark + 0x18) = 0x2E000000;
        spark[0x22] = 0xA0;
        spark[0x23] = 0x60;
        *(s16 *)(spark + 0x24) = 3;
        spark[0xB] = 0x18;
    }
    actor[0xB]++;
}

extern s32 D_8011CD74[];

/* Emits a particle every eighth frame and ends the emitter. */
void func_80117094(u8 *emitter) {
    u8 *particle;

    if (!(emitter[0xB] & 7)) {
        particle = Effect_alloc();
        particle[0] = 3;
        particle[2] = 2;
        particle[3] = 1;
        particle[0xC] = 2;
        particle[0xD] = 1;
        particle[0xE] = emitter[0xE];
        *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C);
        *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20);
        *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
        if (*(s8 *)(particle + 0xE) == 7) {
            *(s32 *)(particle + 0x14) = 0x3C880006;
        } else {
            *(s32 *)(particle + 0x14) = 0x3C880026;
        }
        *(s32 *)(particle + 0x18) = (D_8011CD74[*(s8 *)(particle + 0xE)] << 7) | 0x2E000000;
        particle[0x22] = 0x80;
        *(s16 *)(particle + 0x24) = 1;
        particle[0xB] = 0x20;
        *(s32 *)(particle + 0x28) = 0x100;
        particle[0x23] = 0;
        *(s32 *)(particle + 0x2C) = *(u16 *)(particle + 0x24) << 8;
    }
    if (++emitter[0xB] >= 0x11) {
        Effect_free(emitter);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801171C4(void) {
}

/* Moves a part according to its kind and phase timer. */
void Effect02_init(u8 *part) {
    switch (part[3]) {
    case 0:
        if (part[0xB] >= 9) {
            *(s32 *)(part + 0x18) += D_8011CD74[*(s8 *)(part + 0xE)] << 3;
        } else {
            *(s32 *)(part + 0x18) -= D_8011CD74[*(s8 *)(part + 0xE)] << 4;
        }
        break;
    case 1:
        *(s32 *)(part + 0x18) -= D_8011CD74[*(s8 *)(part + 0xE)] << 2;
        *(s32 *)(part + 0x2C) += *(s32 *)(part + 0x28);
        *(s32 *)(part + 0x28) -= 8;
        *(s16 *)(part + 0x24) = *(u32 *)(part + 0x2C) >> 8;
        break;
    case 2:
        break;
    }
    if (--part[0xB] == 0) {
        part[8]++;
    }
}

void Effect02_mode1(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect03_mode_tbl[])();
extern void (*D_8011CD9C[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void Effect03_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011CD9C[work[3]];
    } else {
        handler = Effect03_mode_tbl[work[8]];
    }
    handler();
}

extern u16 D_8011CDA8;

/* Every fourth frame, throws off one spark near the actor. */
void func_80117368(u8 *actor) {
    u8 *spark;

    if (!(actor[9] & 3)) {
        spark = Effect_alloc();
        if (spark == NULL) {
            return;
        }
        spark[0] = 3;
        spark[2] = 3;
        spark[0xC] = 3;
        spark[3] = 0;
        spark[0xD] = 1;
        spark[0xE] = 0;
        *(u16 *)(spark + 0x1C) = *(u16 *)(actor + 0x1C) + (rand() & 7) - 3;
        if (*(s8 *)(actor + 0xF) == 0) {
            *(u16 *)(spark + 0x1E) = *(u16 *)(actor + 0x1E) + 0x30;
        } else {
            *(u16 *)(spark + 0x1E) = *(u16 *)(actor + 0x1E) + 0x18;
        }
        *(u16 *)(spark + 0x20) = *(u16 *)(actor + 0x20) + (rand() & 7) - 3;
        *(s32 *)(spark + 0x14) = 0x3D080026;
        *(s32 *)(spark + 0x18) = 0x2C804040;
        spark[0x22] = D_8011CDA8;
        spark[0x23] = 0;
        if (*(s8 *)(actor + 0xF) == 0) {
            *(u16 *)(spark + 0x24) = 0x30;
        } else {
            *(u16 *)(spark + 0x24) = 0x18;
        }
        spark[8] = 0;
        spark[0xA] = 1;
    }
    if (actor[9] >= 4) {
        actor[8]++;
        actor[0xD]++;
    }
    actor[9]++;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801174BC(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801174C4(void) {
}

/* Scrolls the sprite and steps through its frame table. */
void Effect03_init(u8 *actor) {
    *(u16 *)(actor + 0x1E) += 6;
    actor[0x22] = (&D_8011CDA8)[actor[0xA]];
    actor[0xA]++;
    if (((s16 *)&D_8011CDA8)[actor[0xA]] == -1) {
        actor[8]++;
    }
}

void Effect03_mode1(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect04_mode_tbl[])();
extern void (*D_8011CDC0[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void Effect04_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011CDC0[work[3]];
    } else {
        handler = Effect04_mode_tbl[work[8]];
    }
    handler();
}

M2C_UNK func_80117740();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801175C4(void *arg0) {
    if (!(M2C_FIELD(arg0, u8 *, 9) & 3)) {
        func_80117740();
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 9) >= 4U) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    }
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

typedef struct { u8 frame; s8 dy; u8 time; s8 dz; } Step80117640;
extern Step80117640 steps80117640[] asm("D_8011CDCC");

// Step the drifting sprite through its animation table.
void Effect04_init(u8 *actor) {
    u8 time;
    u8 dx = actor[0xE];
    s8 dy = steps80117640[actor[0xA]].dy;
    *(u16 *) (actor + 0x20) += (s8) dx;
    *(u16 *) (actor + 0x1E) += dy;
    time = actor[9] - 1;
    actor[0x22] = steps80117640[actor[0xA]].frame;
    *(u16 *) (actor + 0x24) += steps80117640[actor[0xA]].dz;
    actor[9] = time;
    if (actor[9] == 0) {
        actor[0xA]++;
        actor[9] = steps80117640[actor[0xA]].time;
        if (actor[9] == 0) {
            actor[8]++;
        }
    }
}

void Effect04_mode1(void) {
    ((void (*)())Effect_free)();
}

/* Throws up two dozen debris pieces around the actor. */
M2C_UNK func_80117740(u8 *actor) {
    extern u8 D_8011CDCC[];
    u8 *bit;
    s16 i;
    s32 off;
    s32 sum;
    s32 spread;
    s16 row;

    for (i = 0; i < 0x18; i++) {
        bit = Effect_alloc();
        if (bit != NULL) {
            bit[0] = 3;
            bit[2] = 4;
            bit[0xC] = 4;
            bit[0xD] = 1;
            bit[3] = 0;
            if (i < 0xC) {
                *(u16 *)(bit + 0x20) = (u16)(*(u16 *)(actor + 0x20) + ((rand() & 0xF) - 0x40)) - 7;
                bit[0xE] = -(rand() & 0xF) + 7;
            } else {
                *(u16 *)(bit + 0x20) = (u16)(*(u16 *)(actor + 0x20) + ((rand() & 0xF) + 0x40)) - 7;
                bit[0xE] = (rand() & 7) + 8;
            }
            spread = (rand() & 0x3F) - 0x180;
            row = i % 12;
            off = row << 6;
            off += 0x40;
            sum = *(u16 *)(actor + 0x1C) + off;
            *(u16 *)(bit + 0x1C) = sum + spread - 0x1F;
            *(u16 *)(bit + 0x1E) = *(u16 *)(actor + 0x1E);
            *(s32 *)(bit + 0x14) = 0x3D48002E;
            *(s32 *)(bit + 0x18) = 0x2E403028;
            bit[0x22] = D_8011CDCC[0];
            bit[0x23] = 0;
            *(s16 *)(bit + 0x24) = (rand() & 7) + 0x1D;
            bit[8] = 0;
            bit[9] = D_8011CDCC[2] + (rand() & 3);
            bit[0xA] = 0;
        }
    }
}

extern void (*Effect05_mode_tbl[])();
extern void (*D_8011CDE8[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void Effect05_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011CDE8[work[3]];
    } else {
        handler = Effect05_mode_tbl[work[8]];
    }
    handler();
}

/* Sheds a particle every sixteenth frame and frees the emitter after one round. */
void func_80117970(u8 *emitter) {
    u8 *particle;

    if (!(emitter[0xB] & 0xF)) {
        particle = Effect_alloc();
        particle[0] = 3;
        particle[2] = emitter[0xC];
        particle[3] = emitter[3];
        particle[0xC] = emitter[0xC];
        particle[0xD] = 1;
        particle[0xE] = emitter[0xE];
        *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C);
        *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
        *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20);
        if (*(s8 *)(particle + 0xE) == 7) {
            *(s32 *)(particle + 0x14) = 0x3D48000E;
        } else {
            *(s32 *)(particle + 0x14) = 0x3D48002E;
        }
        *(s32 *)(particle + 0x18) = 0x2E000000;
        particle[0x22] = 0xA0;
        particle[0x23] = 0x60;
        *(s16 *)(particle + 0x24) = 0x10;
        if (particle[3] == 0) {
            particle[0xB] = 0x4E;
        } else {
            particle[0xB] = 0xF0;
        }
    }
    if (emitter[0xB] >= 0x10) {
        Effect_free(emitter);
    }
    emitter[0xB]++;
}

/* Moves the actor's position by a table step while its timer byte is in range, then counts the timer down and advances the state byte at zero. */
extern s32 D_8011CDF0[];

void Effect05_init(void *arg0) {
    u8 *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a[3]) {
    case 0:
        c = a[0xB];
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - (D_8011CDF0[(s8)a[0xE]] << 2);
        }
        break;
    case 1:
        if (a[0xB] < 0xE1) {
            break;
        }
add:
        *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + (D_8011CDF0[(s8)a[0xE]] << 3);
        break;
    }
    a[0xB] = a[0xB] - 1;
    if (a[0xB] == 0) {
        a[8] = a[8] + 1;
    }
}

void Effect05_mode1(void) {
    ((void (*)())Effect_free)();
}

void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* A piece thrown out from its parent. Each frame its distance shrinks by a
 * falling speed and its angle advances; it removes itself once the distance
 * goes below zero. Otherwise the offset is turned to the parent's heading
 * and added to the parent's position. */
void func_80117B88(u8 *work) {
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
M2C_UNK func_80117CCC(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_80117B88)(actor);
}
#undef actor

extern s8 Game_stage_no;

/* Screen overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and the start size, then moves to the next step. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80117D14(work)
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
extern SpinFrame D_8011CE10[];

/* The thing that throws the pieces. It sits at a fixed offset from its
 * parent, turned to the parent's heading, and speeds up until it reaches
 * full speed. Its picture cycles through four frames, and every fourth
 * frame it throws one new piece at a random angle and distance. */
#define work ((u8 *)arg)
M2C_UNK func_80117D80(void *arg) {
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
    work[0x22] = D_8011CE10[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_8011CE10[*(u16 *)(work + 0x26)].v;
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

M2C_UNK func_80117CCC(void *);
M2C_UNK func_80117D14();
M2C_UNK func_80117D80(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117F94(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80117D14();
        }
        func_80117D80(arg0);
        return;
    }
    func_80117CCC(arg0);
}

/* Second overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and moves to the next step. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80117FF8(work)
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
extern GlowFrame D_8011CE20[];

/* A glow that rides on its parent. It sits at a fixed offset turned to the
 * parent's heading, and its picture steps through four frames, taking its
 * texture corner and size from a table. */
void func_80118050(u8 *work) {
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
    work[0x22] = D_8011CE20[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_8011CE20[*(u16 *)(work + 0x26)].v;
    *(s16 *)(work + 0x24) = D_8011CE20[*(u16 *)(work + 0x26)].size;
}

M2C_UNK func_80117FF8();
void func_80118050(u8 *work);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118190(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80117FF8();
        }
        func_80118050(arg0);
    }
}

extern s32 D_8011CE30[];

/* Overlay opening. Each frame takes the next colour from the table and
 * widens by 16, up to 288. On the eighth frame it is released. */
void func_801181E4(s8 *work) {
    work[0xF]++;
    if (work[0xF] == 8) {
        Effect_free(work);
    } else {
        *(s32 *)(work + 0x18) = D_8011CE30[work[0xF]];
        *(u16 *)(work + 0x24) += 0x10;
        if (*(u16 *)(work + 0x24) > 0x120) {
            *(u16 *)(work + 0x24) = 0x120;
        }
    }
}

typedef struct { u8 flags, pad1[7], step; } Actor_80118264;
#define actor ((Actor_80118264 *)arg)
/* Marks the actor as shown on its first call, then runs its common update. */
M2C_UNK func_80118264(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))func_801181E4)(actor);
}
#undef actor

/* Advances the object's routine. */
M2C_UNK func_801182AC(work)
u8 *work;
{
    work[8]++;
}

/* Puts two overlay pieces at a fixed offset from the parent, turned to the
 * parent's heading. Both get the stage's texture page and grey colour; they
 * differ in their kind (0 and 1) and size. */
void func_801182C0(u8 *work) {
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

M2C_UNK func_80118264(void *);
M2C_UNK func_801182AC();
void func_801182C0(u8 *work);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801184B4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_801182AC();
        }
        func_801182C0(arg0);
        return;
    }
    func_80118264(arg0);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80118518(void) {
}

void func_80118518(void);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118520(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80118518();
        return;
    }
    func_80118264(arg0);
}

extern s32 (*D_8011CE50[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect06_main(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 2) {
        Effect_free(arg0);
        return;
    }
    D_8011CE50[M2C_FIELD(arg0, u8 *, 3)]();
}

/* Starts effect type 6 of the given kind, tied to `owner` at an offset.
 * Returns the effect, or NULL when none is free. */
void *func_801185BC(s32 owner, s16 x, s16 y, s16 z, u8 kind) {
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

/* Spawns a spark at a jittered position with the given velocity. */
void func_80118648(u16 *pos, s16 vx, s16 vy, s32 vz, u8 kind) {
    u8 *spark = Effect_alloc();

    if (spark != NULL) {
        spark[0] = 1;
        spark[2] = 9;
        spark[3] = kind;
        spark[0xC] = 9;
        spark[0xD] = 1;
        spark[0xE] = 0x1E;
        *(s32 *)(spark + 0x14) = 0x3D48002E;
        spark[0x22] = (rand() & 3) * 32 + 0x20;
        spark[0x23] = 0;
        *(s32 *)(spark + 0x18) = 0x2E202020;
        *(s16 *)(spark + 0x24) = 6;
        pos[0] += rand() & 3;
        pos[1] += rand() & 3;
        pos[2] += rand() & 3;
        *(s32 *)(spark + 0x28) = (s16)pos[0] << 16;
        *(s32 *)(spark + 0x2C) = (s16)pos[1] << 16;
        *(s32 *)(spark + 0x30) = (s16)pos[2] << 16;
        *(s16 *)(spark + 0x38) = vx;
        *(s16 *)(spark + 0x3A) = vy;
        *(s32 *)(spark + 0x3C) = vz;
    }
}

/* Spawns an effect at the given point. */
void func_8011877C(s16 *pos, s32 width, s32 height) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 9;
        effect[0xC] = 9;
        effect[0xD] = 0;
        effect[0xE] = 0;
        *(s32 *)(effect + 0x28) = pos[0] << 16;
        *(s32 *)(effect + 0x2C) = pos[1] << 16;
        *(s32 *)(effect + 0x30) = pos[2] << 16;
        *(s16 *)(effect + 0x38) = width;
        *(s16 *)(effect + 0x3A) = height;
    }
}

void ApplyMatrixLV(void *, void *, void *);

/* Ages a particle, turning its drift by its angles, until its life ends. */
void func_80118814(u8 *work) {
    s32 matrix[8];
    s32 step[4];
    s32 moved[4];
    s32 x;
    s32 angle;
    s32 y;
    s32 z;

    if (work[8] == 0) {
        work[0] |= 2;
    }
    if (--*(s8 *)(work + 0xE) == 0) {
        Effect_free(work);
        return;
    }
    *(s32 *)(work + 0x18) += 0xFFFEFEFF;
    (*(u16 *)(work + 0x24))++;
    if (work[3] != 0) {
        step[0] = 0;
        step[1] = 0;
        step[2] = *(s32 *)(*(u8 **)(work + 0x3C) + 0x34);
        matrix[1] = 0;
        matrix[2] = 0x1000;
        matrix[3] = 0;
        matrix[4] = 0x1000;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        angle = *(s16 *)(work + 0x38);
        matrix[0] = 0x1000;
        func_8007BAC8(angle, matrix);
        RotMatrixY(*(s16 *)(work + 0x3A), matrix);
        ApplyMatrixLV(matrix, step, moved);
        *(s32 *)(work + 0x28) += moved[0];
        *(s32 *)(work + 0x2C) += moved[1];
        *(s32 *)(work + 0x30) += moved[2];
    }
    x = *(s16 *)(work + 0x2A);
    y = *(s16 *)(work + 0x2E);
    z = *(s16 *)(work + 0x32);
    *(s16 *)(work + 0x1C) = x;
    *(s16 *)(work + 0x1E) = y;
    *(s16 *)(work + 0x20) = z;
}

/* Draws the growing flash, twice per frame in its second stage. */
M2C_UNK func_80118960(actor)
    u8 *actor;
{
    s16 pos[4];
    s32 v;

    if (actor[8] == 0) {
        *(s32 *)(actor + 0x34) = 0x10000;
        actor[8]++;
    }
    v = *(s16 *)(actor + 0x2A);
    pos[0] = v;
    v = *(s16 *)(actor + 0x2E);
    pos[1] = v;
    v = *(s16 *)(actor + 0x32);
    pos[2] = v;
    switch (actor[9]) {
    case 0:
        if ((s8)++actor[0xE] == 0xF) {
            actor[9]++;
        }
        func_80118648(pos, *(s16 *)(actor + 0x38), *(s16 *)(actor + 0x3A), actor, 0);
        break;
    case 1:
        func_80118648(pos, *(s16 *)(actor + 0x38), *(s16 *)(actor + 0x3A), actor, 1);
        func_80118648(pos, *(s16 *)(actor + 0x38), *(s16 *)(actor + 0x3A), actor, 1);
        actor[0xE]++;
        *(s32 *)(actor + 0x34) += 0x10000;
        if ((s8)actor[0xE] == 0x1E) {
            Effect_free(actor);
        }
        break;
    }
}

M2C_UNK func_80118960();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Effect09_main(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80118960();
        return;
    }
    func_80118814(arg0);
}

void Effect0F_main(u8 *work) {
    Effect0F_mode_tbl[work[0x8]](work);
}

RODATA_FILE(07);
#include "stage_effect_init.h"
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void Effect0F_mode2(ColorFade *fade) {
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

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void Effect0F_mode3(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void Effect0F_mode4(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void Eve_work01_main(u8 *work) {
    Eve_work01_mode_tbl[work[0x8]](work);
}

void Close_EVE_WORK(void *work);
extern s32 D_8011CE7C[];
extern u8 D_80122640[];

#define PART_DATA(slot, field) ((void *)(*(u32 *)(*(u8 **)(*(u8 **)(actor + (slot)) + (field)) + 8) & 0xFFFFFF))

/* Looks up three models and uploads their six parts. */
void Eve_work01_init(u8 *actor) {
    u32 i;
    s32 model;
    u8 *self = actor;

    for (i = 0; i < 3; i++) {
        model = Model_find(D_8011CE7C[i]);
        if (model == 0) {
            Close_EVE_WORK(self);
            return;
        }
        *(s32 *)(actor + i * 4 + 0x18) = model & 0xFFFFFF;
    }
    actor[8]++;
    *(s32 *)(actor + 0xC) = 0;
    *(s32 *)(actor + 0x14) = 0;
    actor[0xB] = 0;
    func_800176DC(PART_DATA(0x18, 0x18), D_80122640, 1);
    func_800176DC(PART_DATA(0x18, 0x1C), D_80122640 + 0x20, 1);
    func_800176DC(PART_DATA(0x1C, 0x18), D_80122640 + 0x40, 1);
    func_800176DC(PART_DATA(0x1C, 0x1C), D_80122640 + 0x60, 1);
    func_800176DC(PART_DATA(0x20, 0x18), D_80122640 + 0x80, 1);
    func_800176DC(PART_DATA(0x20, 0x1C), D_80122640 + 0xA0, 1);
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

extern Picture_8011917C D_8011CE88[];
void Model_quads_get(s32 *, s32, s32, s32);
void Quad_uv_get(Corner_8011917C *, s32, s32);
void Quad_uv_set(s32, s32, Corner_8011917C *);

/* Scrolls the flowing surface: moves the texture corners of three models and of four sets of faces. */
void Eve_work01_play(Actor_8011917C *actor) {
    s32 info[4];
    Corner_8011917C corners[4];
    s32 wrapped = 0;
    u32 i, j;
    s32 step;
    u32 *packet;
    u32 *row;
    s32 offset;

    actor->scroll += 0x1000;
    if (actor->scroll > 0x3FFFF) {
        actor->scroll -= 0x40000;
        wrapped = 1;
    }
    j = (actor->scroll >> 12) & 0x3F;
    actor->frame++;
    if (actor->frame << 7 >= 0x800) {
        actor->frame = 0;
    }
    step = j | (j << 16);
    for (i = 0; i < 3; i++) {
        packet = (u32 *)(actor->models[i]->mesh->packet & 0xFFFFFF);
        for (j = 0, offset = i * 0x40, row = (u32 *)(D_80122640 + offset); j < 8; j += 2) {
            packet[0] = row[j] + step;
            packet[1] = *(u32 *)(D_80122640 + (j + 1) * 4 + offset) + step;
            packet += 2;
        }
    }
    for (i = 0; i < 4; i++) {
        Model_quads_get(info, Model_find(D_8011CE88[i].file), D_8011CE88[i].offset, D_8011CE88[i].kind);
        for (j = 0; j < D_8011CE88[i].count; j++) {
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

void Eve_work03_main(u8 *work) {
    Eve_work03_mode_tbl[work[0x8]](work);
}

extern u16 Palette_buf[];
extern PaletteStep *D_8011CF28[];

/* Starts the palette animation chosen by the actor kind. */
void Eve_work03_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011CF28[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_8011974C(anim) != 0) {
        Effect_free(anim);
    }
    anim->pad4[4] = 1;
}

extern s32 D_8011CF2C;

/* Advances the frame delay and switches the sequence when it reaches its marker. */
void Eve_work03_play(u8 *actor) {
    u8 *script = *(u8 **)(actor + 0x20);
    s32 func_8011974C();
    void func_80119580();

    if (*(s8 *)(actor + 0xC) < (s8)++actor[0xD] && func_8011974C()) {
        Effect_free(actor);
    }
    if (actor[3] == 1 && script[0] == 0x70) {
        s32 next = D_8011CF2C;

        actor[8] = 2;
        *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x20) = next;
    }
    func_80119580(actor);
}

s32 func_8011974C(PaletteAnim *anim);
void func_80119580(SequenceWork *work);

/* Advances the timer. When the delay has passed and func_8011974C reports the
 * end, closes the work. The per-frame update runs either way. */
void Eve_work03_mode2(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8011974C(work)) {
        Effect_free(work);
    }
    func_80119580(work);
}

#include "stage_palette_range.h"
extern PaletteRange D_8011CF38[];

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

/* Animates a 16-color palette range chosen by the object's kind. */
void func_80119580(SequenceWork *work) {
    PaletteAnim *anim = (PaletteAnim *)work;
    s32 first = D_8011CF38[anim->kind].first;
    u16 blend = D_8011CF38[anim->kind].blend;

    writePaletteShort(anim, first, blend, 16);
}

extern u16 Palette_buf[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8011974C(PaletteAnim *anim) {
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

void Eve_work04_main(u8 *work) {
    Eve_work04_mode_tbl[work[0x8]](work);
}

extern PaletteStep *D_8011D10C[];

/* Starts the palette animation chosen by the actor kind. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011D10C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80119B34(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80119B34(PaletteAnim *anim);
void func_80119940(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80119B34 reports the
 * end, closes the work. The per-frame update runs either way. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80119B34(work)) {
        Close_EVE_WORK(work);
    }
    func_80119940((PaletteAnim *)work);
}

extern PaletteTarget D_8011D178[];

void func_80119940(PaletteAnim *anim) {
    s32 first = D_8011D178[anim->kind].first;
    u16 blend = D_8011D178[anim->kind].blend;
    s32 count = D_8011D178[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80119B34(PaletteAnim *anim) {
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
/* Spawn a follow-up effect in a free slot, then close this one. */
void Eve_work21_main(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

