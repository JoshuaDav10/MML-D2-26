#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_hazard.h"
#include "stage_thrown_object.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_80105C18(s8);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene07_step_tbl[])(u8 *);
extern void (*Actor00_r5_mode_tbl[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_80131118[])(u8 *);
extern void (*D_80131168[])(u8 *);
extern void (*D_80131204[])(u8 *);
extern void (*D_80131260[])(u8 *);
extern void (*D_801312CC[])(u8 *);
extern void (*D_801312DC[])(u8 *);
extern void (*D_801312E8[])(u8 *);
extern void (*D_80131300[])(u8 *);
extern void (*D_80131314[])(u8 *);
extern void (*D_80131320[])(u8 *);
extern void (*Actor24_r2_mode_tbl[])(u8 *);
extern void (*Actor28_r1_mode_tbl[])(u8 *);
extern void (*Shot04_mode_tbl[])(u8 *);
extern void (*D_801321B4[])(u8 *);
extern void (*D_801322A0[])(u8 *);
extern void (*D_801322A8[])(u8 *);
extern void (*D_801322B8[])(u8 *);
extern void (*D_801323CC[])(u8 *);
extern void (*Eve_work00_mode_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Small_obj0E_mode_tbl[])(u8 *);
extern void (*Small_obj0F_mode_tbl[])(u8 *);
extern void (*D_80137664[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_801376A8[])(u8 *);
extern void (*Small_obj1D_mode_tbl[])(u8 *);
extern void (*Small_obj23_mode_tbl[])(u8 *);
extern void (*D_80137A80[])(u8 *);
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

#include "stage_area_picture.h"
void Bg_init(s32);
void Obj_list_create(s32, s8);
void Area_look_load(void *, void *);
void Map_block_model_set(s32, s32);
void func_8005DC10(s32);
void func_80106B28(void);
extern s8 Player_weapon_right_no;
extern s8 Player_weapon_mode;
extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern s32 D_8012DCFC[];
extern s32 D_8012DFB8[];
extern s32 D_8012E1F4[];
extern u8 D_8012E208[][0x28];
extern u8 D_8012E2D0[][8];
extern s32 D_8012E438[];
extern u8 D_8012E44C[];
extern StageAreaPicture Map_area_grids[];
extern s8 D_800B5321;

/* Loads the resources of the current area and sets up its picture in the scratchpad. */
void Stage_area_enter(void) {
    s8 *current = &Game_area_no;
    s32 area;
    s32 handle;
    s32 mode;
    s32 index;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;
    u8 *entry;

    Bg_init(D_8012DCFC[*current]);
    area = *current;
    width = Map_area_grids[area].w;
    scratch->width = width;
    height = Map_area_grids[area].h;
    scratch->height = height;
    u = Map_area_grids[area].x;
    scratch->u0 = u;
    v = Map_area_grids[area].y;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[area].image;
    scratch->address = address;
    scratch->image = image;
    switch (area) {
    case 0:
        if (Sce_flag_test(0x208) != 0) {
            Player_weapon_right_no = 4;
            D_800B5321 = 0;
            Player_weapon_mode = -1;
        } else if (Sce_flag_test(0x235) != 0) {
            D_800B5321 = 1;
            Player_weapon_right_no = 0;
            Player_weapon_mode = -1;
        } else {
            Player_weapon_mode = 0;
        }
        if (Sce_flag_test(0x214) != 0 && Sce_flag_test(0x24A) == 0) {
            entry = D_8012E44C;
            Map_block_model_set(func_80048C60(entry), 0xF0000);
            Map_block_model_set(func_80048C60(entry + 8), 0xF0100);
        }
        break;
    case 1:
        if (Sce_flag_test(9) == 0) {
            Player_weapon_mode = 1;
        }
        break;
    }
    current = &Game_area_no;
    mode = Area_change_pos_from_list;
    index = *current;
    handle = D_8012DFB8[index];
    *(s32 *)0x1F800050 = D_8012E1F4[index];
    Obj_list_create(handle, mode);
    Area_look_load(D_8012E2D0[D_8012E438[*current]], D_8012E208[*current]);
    func_8005DC10(0);
    func_80106B28();
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100B5C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 9;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x5A) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
    }
}

extern void *D_80137DA0;
void Actor_free(void *actor);

/* Frees the held actor and sets up the camera for the event. */
void func_80100BDC(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0) {
        Actor_free(*(void **)(work + 0x28));
        work[0xA] |= 0x20;
        *(s32 *)((u8 *)D_80137DA0 + 0x428) = 0x072C0000;
        *(s32 *)((u8 *)D_80137DA0 + 0x42C) = 0xFFFF0000;
        *(s32 *)((u8 *)D_80137DA0 + 0x430) = 0x137B0000;
        *(s16 *)((u8 *)D_80137DA0 + 0x438) = 0x72C;
        *(s16 *)((u8 *)D_80137DA0 + 0x43A) = -1;
        *(s16 *)((u8 *)D_80137DA0 + 0x43C) = 0x137B;
        *(s16 *)((u8 *)D_80137DA0 + 0x442) = 0xC00;
        ((u8 *)D_80137DA0)[0x448] = 0x30;
    }
    if (*(s32 *)(work + 0x10) == 0xF) {
        ((u8 *)D_80137DA0)[0x448] = 0x80;
        MojiTaskExec2(0, 7);
    }
}

M2C_UNK Model_part_uv_copy(s32, M2C_UNK, s32);
s32 Uv_cell_offset(s8, M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_8012E45E;
extern s8 D_8012E45F;
extern void *D_80137DA0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C9C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(D_80137DA0, s16 *, 0x442) = 0x800;
        M2C_FIELD(D_80137DA0, u8 *, 0) = (u8) (M2C_FIELD(D_80137DA0, u8 *, 0) ^ 2);
        M2C_FIELD(D_80137DA0, s8 *, 0x448) = 0x30;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 9;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 0xF;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xAC) {
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x10000F, Uv_cell_offset(D_8012E45E, 0x33, 0x37, 5));
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x120011, Uv_cell_offset(D_8012E45F, 0x33, 0x37, 5));
    }
}

#include "stage_sink_piece.h"

void Sound_call2(s32, s16 *);

/* Lowers the lead piece and plays its landing sound. */
void func_80100D90(u8 *seq) {
    u8 *lead;

    if (*(s32 *)(seq + 0x10) == 0) {
        (*(SinkPiece **)(seq + 0x24))->z -= 0x40;
        *(u8 *)D_80137DA0 |= 2;
    }
    lead = *(u8 **)(seq + 0x24);
    if (*(s8 *)(lead + 0xA6) == 1) {
        Sound_call2(0x111, (s16 *)(lead + 0x14));
    }
}

extern s8 D_8012E45C;
extern s8 D_8012E45D;
extern s8 D_8012E466;
extern s8 D_8012E467;
extern s16 D_8012E468[];

/* Updates the portrait pictures at set times of the scene. */
void func_80100E08(u8 *actor) {
    s32 time;

    if (*(s32 *)(actor + 0x10) == 0) {
        *(u8 *)D_80137DA0 ^= 2;
        actor[0xA] = 0;
    }
    time = *(s32 *)(actor + 0x10);
    if (time >= 3 && time <= 5) {
        Model_part_uv_copy(*(s32 *)(*(u8 **)(actor + 0x24) + 0x88), 0x10000F,
                      Uv_cell_offset(*(s8 *)((u8 *)&D_8012E45C + ((*(s32 *)(actor + 0x10) - 1) << 1)), 0x33, 0x37, 5));
        Model_part_uv_copy(*(s32 *)(*(u8 **)(actor + 0x24) + 0x88), 0x120011,
                      Uv_cell_offset(*(s8 *)((u8 *)&D_8012E45D + ((*(s32 *)(actor + 0x10) - 1) << 1)), 0x33, 0x37, 5));
    }
    if (*(s32 *)(actor + 0x10) == 0xF) {
        Model_part_uv_copy(*(s32 *)(*(u8 **)(actor + 0x24) + 0x88), 0x10000F, Uv_cell_offset(D_8012E466, 0x33, 0x37, 5));
        Model_part_uv_copy(*(s32 *)(*(u8 **)(actor + 0x24) + 0x88), 0x120011, Uv_cell_offset(D_8012E467, 0x33, 0x37, 5));
    }
    if (*(s32 *)(actor + 0x10) == 0x1E) {
        MojiTaskExec2(0, 9);
    }
    if (*(s32 *)(actor + 0x10) >= 0x2D && *(s32 *)(actor + 0x10) <= 0x88) {
        if (D_8012E468[actor[0xA]] == -1) {
            actor[0xA] = 0;
        } else if (D_8012E468[actor[0xA]] == 0) {
            actor[0xA] -= *(u8 *)&D_8012E468[actor[0xA] + 1];
        }
        Model_part_uv_copy(*(s32 *)(*(u8 **)(actor + 0x24) + 0x88), 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(D_8012E468[actor[0xA]], 0x33, 0x37, 5));
        actor[0xA]++;
    }
    if (*(s32 *)(actor + 0x10) == 0x89) {
        Model_part_uv_copy(*(s32 *)(*(u8 **)(actor + 0x24) + 0x88), 0x120011, Uv_cell_offset(D_8012E467, 0x33, 0x37, 5));
    }
}

s32 Vec_heading(void *, void *);

/* Plays the opening move of the other actor and keeps the player turned to it. */
void func_8010105C(u8 *actor) {
    u8 *other;

    if (*(s32 *)(actor + 0x10) == 0) {
        *(u8 *)D_80137DA0 |= 2;
        ((u8 *)D_80137DA0)[0x448] = 0x30;
        *(u16 *)(*(u8 **)(actor + 0x24) + 0x14) -= 0x80;
        other = *(u8 **)(actor + 0x24);
        *(s32 *)(other + 0x1C) = *(s16 *)(other + 0x14) << 16;
        other = *(u8 **)(actor + 0x24);
        *(s32 *)(other + 0x20) = *(s16 *)(other + 0x16) << 16;
        other = *(u8 **)(actor + 0x24);
        *(s32 *)(other + 0x24) = *(s16 *)(other + 0x18) << 16;
    }
    if (*(s32 *)(actor + 0x10) < 0xA) {
        *(u16 *)(*(u8 **)(actor + 0x24) + 0x56) += 0xB4;
    }
    if (*(s32 *)(actor + 0x10) == 0xA) {
        *(u16 *)(*(u8 **)(actor + 0x24) + 0x56) = 0x708;
        (*(u8 **)(actor + 0x24))[8] = 3;
        (*(u8 **)(actor + 0x24))[0xD] = 0;
        (*(u8 **)(actor + 0x24))[0xF] = 0;
    }
    *(u16 *)((u8 *)D_80137DA0 + 0x442) = Vec_heading((u8 *)D_80137DA0 + 0x14, *(u8 **)(actor + 0x24) + 0x14);
}

M2C_UNK Big_actor_free();
/* On entry shows a message and closes the panel once it is open. */
void func_801011A0(u8 *actor) {
    u8 *panel;

    if (*(s32 *)(actor + 0x10) == 0) {
        *((u8 *)D_80137DA0 + 0x448) = 0x81;
        MojiTaskExec2(0, 5);
        panel = *(u8 **)(actor + 0x24);

        if (*panel & 1) {
            Big_actor_free(panel);
            actor[0xA] |= 0x10;
        }
    }
}

void func_80101220(EVE_WORK *evp) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101228(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        MojiTaskExec2(0, 0xE);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 8;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xF) = 0;
    }
}

M2C_UNK Model_part_uv_copy(s32, M2C_UNK, s32);
s32 Uv_cell_offset(s8, M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_8012E45C;
extern s8 D_8012E45D;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010127C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x10000F, Uv_cell_offset(D_8012E45C, 0x33, 0x37, 5));
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x120011, Uv_cell_offset(D_8012E45D, 0x33, 0x37, 5));
        MojiTaskExec2(0, 8);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xF) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 4;
    }
}

extern M2C_UNK *Sce_camera_script;
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 D_8012E4DC[], D_8012E60C[], D_8012E740[], D_8012E790[];
extern s32 D_80138088, D_8013808C;

/* Picks the scene's two tables by the story flag and starts it. */
void func_80101330(u8 *actor) {
    s32 unused[2];

    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x641) != 0) {
        Sce_camera_script = (M2C_UNK *)D_8012E4DC;
        *(u8 **)(actor + 0xA4) = D_8012E740;
    } else {
        Sce_camera_script = (M2C_UNK *)D_8012E60C;
        *(u8 **)(actor + 0xA4) = D_8012E790;
    }
    *(s32 *)(actor + 0x24) = D_80138088;
    *(s32 *)(actor + 0x28) = D_8013808C;
    actor[0xB] = 0;
    actor[0xA] = 0;
    *(s32 *)(actor + 0xC) = 0;
    actor[0xA] = 1;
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

void func_801013E0(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 routine;
    u8 step;
    u8 pad0A[0x12];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[0x2E];
    s16 angle;
    u8 pad58[0x3D0];
    s32 nextX;
    s32 nextY;
    s32 nextZ;
    u8 pad434[0xE];
    s16 nextAngle;
    u8 pad444[4];
    u8 pose;
} Player_80101420;

/* Runs the opening talk scene: waits for the player, plays the script, then puts the player and camera in place. */
void func_80101420(void *arg0) {
    extern s8 Camera_mode;
    extern u8 Sound_fade_bits;
    extern s16 D_800AD146;
    extern M2C_UNK Player_pos;
    extern s16 Player_pos_y;
    extern s16 Player_pos_z;
    extern s16 Player_heading;
    extern M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK Sound_fade_request(M2C_UNK);
    extern M2C_UNK Sce_camera_move();
    extern M2C_UNK Sce_cue_update();
    extern void Vec_fixed_to_short(void *, void *);
    extern void func_80042314(void *);
    extern s32 func_80042238();
    extern s32 Sce_skip_check();
    extern void Camera_view_from_set();
    extern s32 func_80053AA4();
    extern void func_801013E0();
    u8 *scene = arg0;
    s32 target[4];

    D_80137DA0 = &Player_work;
    switch (scene[4]) {
    case 0:
        func_80101330(scene);
        scene[4]++;
        break;
    case 1:
        if (func_80042238(D_80137DA0) != 0) {
            ((Player_80101420 *)D_80137DA0)->routine = 3;
            ((Player_80101420 *)D_80137DA0)->step = 0;
            ((Player_80101420 *)D_80137DA0)->pose = 0x30;
            scene[4]++;
        }
        break;
    case 2:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else if (Sce_skip_check() != 0 && (scene[0xA] & 1)) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
            scene[4]++;
        } else {
            func_801013E0(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_fade_request(0x10);
            scene[4]++;
        }
        break;
    case 4:
        if (Sound_fade_bits == 0) {
            Sound_call(7, 0, 0);
            scene[4]++;
        }
        break;
    case 5: {
        Player_80101420 *player = D_80137DA0;

        Camera_mode = 1;
        player->nextX = 0x07380000;
        player->nextY = 0xFFFF0000;
        player->nextZ = 0x12E30000;
        player->nextAngle = 0x64;
        player->x = 0x07380000;
        player->y = 0xFFFF0000;
        player->z = 0x12E30000;
        player->angle = 0x64;
        Vec_fixed_to_short((u8 *)player + 0x428, (u8 *)player + 0x438);
        Vec_fixed_to_short((u8 *)D_80137DA0 + 0x1C, (u8 *)D_80137DA0 + 0x14);
        ((u8 *)&Player_work)[9]++;
        ((Player_80101420 *)D_80137DA0)->flags |= 2;
        target[0] = *(s16 *)&Player_pos;
        target[1] = Player_pos_y - 0x96;
        target[2] = Player_pos_z;
        Camera_shot_end();
        Camera_view_from_set(target, 0x258, (Player_heading - 0x824) & 0xFFF, 0);
        scene[0] = 0;
        if (!(scene[0xA] & 0x10)) {
            Big_actor_free(*(void **)(scene + 0x24));
        }
        if (!(scene[0xA] & 0x20)) {
            Actor_free(*(void **)(scene + 0x28));
        }
        D_800AD146 = 0x7F;
        func_80042314(&Player_work);
        break;
    }
    }
}

void func_801016E8(EVE_WORK *evp) {
}

void *Actor_alloc();
void *Big_actor_alloc();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801016F0(void) {
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = Big_actor_alloc();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 9;
        M2C_FIELD(temp_v0, s8 *, 4) = 5;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0x072C0000;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(temp_v0, s8 *, 3) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xE) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xF) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0x145F0000;
        Vec_fixed_to_short(temp_v0 + 0x1C, temp_v0 + 0x14);
    }
    temp_v0_2 = Actor_alloc();
    if (temp_v0_2 != NULL) {
        M2C_FIELD(temp_v0_2, s8 *, 0) = 1;
        M2C_FIELD(temp_v0_2, s8 *, 2) = 0x2A;
        M2C_FIELD(temp_v0_2, s32 *, 0x1C) = 0x07EC0000;
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(temp_v0_2, s8 *, 4) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 3) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xC) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xD) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xE) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xF) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x24) = 0x145F0000;
        Vec_fixed_to_short(temp_v0_2 + 0x1C, temp_v0_2 + 0x14);
    }
}

/* Runs a talk scene: opens it, plays it until the script ends or is skipped, and shakes the view. */
void Scene06_main(void *arg) {
    extern s32 Cd_read_sync2();
    extern s8 D_80137DBC;
    extern s8 D_80137DF8;
    extern s32 D_800BC7D4;
    extern s16 D_8012EF00[];
    extern M2C_UNK Sce_camera_move();
    extern M2C_UNK Sce_cue_update();
    extern void func_801019DC(void *arg0);
    extern void func_80101A70(u8 *actor);
    extern void func_80101C24(u8 *actor);
    extern void func_80102944(void);
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_skip_check();
    extern s32 func_80101BE4();
    u8 *scene = arg;

    switch (scene[4]) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_801019DC(scene);
            scene[4]++;
        }
        break;
    case 1:
        if (scene[8] == 0xFF) {
            scene[4]++;
            scene[5]++;
        } else {
            if (Sce_skip_check() != 0) {
                scene[4] = 6;
                scene[5] = 0;
                *(s16 *)(scene + 6) = 0;
            }
            func_80101BE4(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene[4]++;
        }
        break;
    case 3:
        Cd_xa_play(0x20000000);
        scene[4]++;
        break;
    case 4:
        if (Cd_reading_check() == 0) {
            break;
        }
        Big_actor_free(*(void **)(scene + 0x28));
        func_80101A70(scene);
        scene[4]++;
    case 5:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else {
            if (Sce_skip_check() != 0) {
                scene[4] = 6;
                *(s16 *)(scene + 6) = 0;
            }
            func_80101BE4(scene);
            Sce_camera_move();
            if (*(u8 *)&D_80137DBC != 0) {
                func_80102944();
            }
            switch (*(u8 *)&D_80137DF8) {
            case 0:
                D_800BC7D4 = 0;
                break;
            case 1:
                D_800BC7D4 = D_8012EF00[*(u16 *)0x1F800002 & 3] << 16;
                break;
            }
            Sce_cue_update();
        }
        break;
    case 6:
        func_80101C24(scene);
        break;
    }
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern u8 D_800A395A;
extern u8 D_800A395B;
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_8012E7FC;
extern M2C_UNK D_8012E874;
extern M2C_UNK D_8012EE28;
extern s8 D_80137DBC;
extern s8 D_80137DF8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801019DC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xB) = (u8) D_800A395A;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) D_800A395B;
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &D_8012E874;
    Sce_actor_spawn(&D_8012E7FC);
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_8012EE28;
    M2C_FIELD(arg0, u8 *, 0xB) = 0U;
    M2C_FIELD(arg0, u8 *, 0xA) = 0U;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    D_80137DF8 = 0;
    D_80137DBC = 0;
}

extern u8 D_80137DC0[];
extern s8 D_80137DC4;
extern s8 D_80137DC5;
extern s8 D_80137DC6;
extern s8 D_80137DD4;
extern s8 D_80137DD5;
extern s8 D_80137DD6;
extern u8 D_8012E7E8[];
extern u8 D_8012E8E8[];
extern u8 D_8012EE38[];
extern u8 D_80137DC7;
extern u8 D_80137DD7;
extern s16 D_80137DC8;
extern s16 D_80137DCA;
extern s16 D_80137DCC;
extern s16 D_80137DCE;
extern s16 D_80137DD8;
extern s16 D_80137DDA;
extern s16 D_80137DDC;
extern s16 D_80137DDE;
M2C_UNK func_8007C7C0(u8 *);

/* Loads the scene's pictures and sets up both screen buffers. */
void func_80101A70(u8 *actor) {
    u8 *images;
    u8 *buffers;

    *(s32 *)(actor + 0x14) = 0;
    Sce_camera_start(0, 0, 0);
    images = D_8012E7E8;
    Sce_camera_script = (M2C_UNK *)D_8012E8E8;
    Sce_actor_spawn((M2C_UNK *)images);
    Sce_actor_spawn((M2C_UNK *)(images + 0x28));
    Sce_actor_spawn((M2C_UNK *)(images + 0x3C));
    Sce_actor_spawn((M2C_UNK *)(images + 0x50));
    Sce_actor_spawn((M2C_UNK *)(images + 0x64));
    Sce_actor_spawn((M2C_UNK *)(images + 0x78));
    buffers = D_80137DC0;
    func_8007C7C0(buffers);
    func_8007C7C0(buffers + 0x10);
    D_80137DC4 = D_80137DD4 = 8;
    D_80137DC5 = D_80137DD5 = 8;
    D_80137DC6 = D_80137DD6 = 8;
    D_80137DCC = D_80137DDC = 0x140;
    D_80137DCE = D_80137DDE = 0xF0;
    D_80137DC8 = D_80137DD8 = 0;
    D_80137DCA = D_80137DDA = 0;
    D_80137DC7 |= 2;
    D_80137DD7 |= 2;
    *(u8 **)(actor + 0xA4) = D_8012EE38;
    actor[0xB] = 0;
    actor[0xA] = 0;
    *(s32 *)(actor + 0xC) = 0;
    actor[8] = 1;
    D_80137DF8 = 0;
    D_80137DBC = 0;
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

void func_80101BE4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK Screen_fade_start(M2C_UNK);
extern M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK Sound_fade_request(M2C_UNK);
extern M2C_UNK Sce_camera_move();
extern M2C_UNK Sce_cue_update();
extern M2C_UNK Camera_reset();
extern void func_80042314(void *);
extern void func_8005D620(u8 *actor, s32 a, s32 b, s32 c, s32 d);
extern M2C_UNK func_801028D0(M2C_UNK);
extern s32 Cd_read_sync2();
extern u8 D_8012EDE0[];

// Run the area hand-over: load, place the player, then spawn the exit object.
void func_80101C24(u8 *actor) {
    u8 *player = (u8 *) &Player_work;
    u8 *obj;

    switch (actor[6]) {
    case 0:
        if (actor[5] == 0) {
            if (actor[7] == 0) {
                actor[7] = 1;
                Screen_fade_start(0xA);
                Sound_fade_request(0x40);
            }
            if (Screen_fade_state != 0 || Sound_fade_bits != 0 || Cd_read_sync2() != 0) {
                break;
            }
            func_801028D0(1);
            Screen_fade_start(2);
        } else {
            func_801028D0(1);
            Cd_xa_control(0, 1, 0);
        }
        actor[6]++;
    case 1:
        Obj_work_flag_change(0x156, 0x80);
        Sce_camera_script = (M2C_UNK *) D_8012EDE0;
        Sce_camera_move();
        Sce_cue_update();
        *(s16 *) (player + 0x438) = 0x400;
        *(s16 *) (player + 0x43A) = -1;
        *(s16 *) (player + 0x43C) = 0x1BE0;
        *(s16 *) (player + 0x442) = 0x800;
        *(s16 *) (player + 0x440) = 0;
        *(s16 *) (player + 0x444) = 0;
        player[0] |= 2;
        *(s32 *) (player + 0x428) = *(s16 *) (player + 0x438) << 16;
        *(s32 *) (player + 0x42C) = *(s16 *) (player + 0x43A) << 16;
        *(s32 *) (player + 0x430) = *(s16 *) (player + 0x43C) << 16;
        player[0xBD] |= 0x10;
        player[9]++;
        actor[6]++;
        break;
    case 2:
        obj = Big_actor_alloc();
        if (obj) {
            obj[0] = 1;
            *(s32 *) (obj + 0xC) = 0;
            obj[0xF] = 1;
            *(s16 *) (obj + 0x14) = 0x400;
            *(s16 *) (obj + 0x16) = -1;
            *(s16 *) (obj + 0x18) = 0x2100;
            obj[2] = 0;
            obj[4] = 0;
            obj[3] = 0;
            *(s32 *) (obj + 8) = 0;
            *(s32 *) (obj + 0x44) = 0;
            *(s32 *) (obj + 0x48) = 0;
            *(s32 *) (obj + 0x1C) = *(s16 *) (obj + 0x14) << 16;
            *(s32 *) (obj + 0x20) = *(s16 *) (obj + 0x16) << 16;
            *(s32 *) (obj + 0x24) = *(s16 *) (obj + 0x18) << 16;
        }
        *(s16 *) (obj + 0xB0) = 0;
        *(s16 *) (obj + 0x6E) = 0;
        func_8005D620(obj, 0, 0, 0x60, 0x2C203080);
        func_80042314(player);
        Camera_mode = 1;
        Camera_reset();
        D_800A395A = actor[0xB];
        D_800A395B = actor[0xA];
        actor[0] = 0;
        Sound_call(6, 0, 0);
        break;
    }
}

/* Releases the player and queues the next disc read. */
void func_80101ED0(u8 *script) {
    extern s8 Player_mode;
    void func_8002FBF4(u8 *);
    void Cd_read_comb(s32);
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(script + 0x10) == 0) {
        *(s16 *)&Player_mode = 3;
        player[0] &= 0xFD;
        func_8002FBF4(player);
        Cd_read_comb(0x55);
    }
}

extern s8 D_80137DC4;
extern s8 D_80137DC5;
extern s8 D_80137DC6;
extern s8 D_80137DD4;
extern s8 D_80137DD5;
extern s8 D_80137DD6;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F1C(void *arg0) {
    void *temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a3 = M2C_FIELD(arg0, void **, 0x34);
    temp_a1 = M2C_FIELD(arg0, void **, 0x38);
    temp_a2 = M2C_FIELD(arg0, void **, 0x3C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a3, s16 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s16 *, 0xA) = 0;
        M2C_FIELD(temp_a2, s16 *, 0xA) = 0;
        D_80137DBC = 1;
        D_80137DC4 = 0x40;
        D_80137DC5 = 0x40;
        D_80137DC6 = 0x10;
        D_80137DD4 = 0x48;
        D_80137DD5 = 0x48;
        D_80137DD6 = 0x12;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x64) {
        M2C_FIELD(temp_a1, s16 *, 0xA) = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x6C) {
        M2C_FIELD(temp_a3, s16 *, 0xA) = 1;
        M2C_FIELD(temp_a2, s16 *, 0xA) = 1;
    }
}

M2C_UNK func_801028D0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101FC0(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801028D0(3);
        M2C_FIELD(temp_s0, s8 *, 9) = 0;
        M2C_FIELD(temp_s0, s16 *, 0xA) = 0;
        D_80137DBC = 0;
    }
}

M2C_UNK func_801028D0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102008(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(arg0, void **, 0x34);
    temp_s2 = M2C_FIELD(arg0, void **, 0x38);
    temp_s0 = M2C_FIELD(arg0, void **, 0x3C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801028D0(1);
        M2C_FIELD(temp_s1, s16 *, 0xA) = 2;
        M2C_FIELD(temp_s2, s16 *, 0xA) = 2;
        M2C_FIELD(temp_s0, s16 *, 0xA) = 2;
        D_80137DBC = 1;
        D_80137DC4 = 0x40;
        D_80137DC5 = 0x40;
        D_80137DC6 = 0x10;
        D_80137DD4 = 0x48;
        D_80137DD5 = 0x48;
        D_80137DD6 = 0x12;
    }
}

M2C_UNK func_801028D0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801020B4(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;

    temp_s0 = M2C_FIELD(arg0, void **, 0x34);
    temp_s1 = M2C_FIELD(arg0, void **, 0x38);
    temp_s2 = M2C_FIELD(arg0, void **, 0x3C);
    temp_s3 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801028D0(3);
        M2C_FIELD(temp_s0, s8 *, 8) = 2;
        M2C_FIELD(temp_s1, s8 *, 8) = 2;
        M2C_FIELD(temp_s2, s8 *, 8) = 2;
        M2C_FIELD(temp_s3, s16 *, 0xA) = 1;
        D_80137DBC = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102130(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_v1, s8 *, 9) = 0;
        M2C_FIELD(temp_v1, s16 *, 0xA) = 2;
    }
}

void func_80102150(u8 *actor) {
    u8 *part = *(u8 **)(actor + 0x2C);

    if (*(s32 *)(actor + 0x10) == 0) {
        *(s16 *)(part + 0xA) = 3;
    }
}

void func_8010216C(u8 *actor) {
    u8 *part = *(u8 **)(actor + 0x2C);

    if (*(s32 *)(actor + 0x10) == 0) {
        *(s16 *)(part + 0xA) = 4;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102188(void *arg0) {
    u8 *temp_v1;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        *temp_v1 &= 0xFD;
        M2C_FIELD(temp_a1, s8 *, 9) = 1;
        M2C_FIELD(temp_a1, s16 *, 0xA) = 0;
        func_801028D0(1);
    }
}

/* Moves the linked actor to step 4 at the right time. */
void func_801021D4(u8 *work) {
    u8 *child = *(u8 **)(work + 0x24);

    if (*(s32 *)(work + 0x10) == 0x19) {
        child[9] = 4;
    }
}

extern s8 D_800B5318;
extern s8 D_800B5319;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;
extern s8 Player_place_anim;
extern s16 Player_place_rot_x;
extern s16 Player_place_rot_z;

/* Fades the backdrop in while the sequence starts. */
void func_801021F4(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *part = *(u8 **)(actor + 0x24);

    if (*(s32 *)(actor + 0x10) == 0) {
        part[9] = 0;
        Player_place_x = 0x400;
        Player_place_y = -1;
        Player_place_z = 0x1F00;
        Player_place_x_fixed = 0x04000000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x1F000000;
        Player_place_heading = 0xC00;
        *(u8 *)&Player_place_anim = 0x80;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        D_80137DBC = 1;
        D_80137DC4 = D_80137DD4 = 8;
        D_80137DC5 = D_80137DD5 = 8;
        D_80137DC6 = D_80137DD6 = 8;
        *player |= 2;
    } else if (*(s32 *)(actor + 0x10) < 0x1A) {
        D_80137DC4 = D_80137DD4 += 3;
        D_80137DC5 = D_80137DD5 += 3;
        D_80137DC6 = D_80137DD6 += 3;
    }
    if (*(s32 *)(actor + 0x10) < 0x41) {
        D_800B5318 = 0;
        D_800B5319 = 0;
    } else {
        D_800B5318 = 0xC;
        D_800B5319 = 0xC;
    }
}

/* Starts the next step, or clears the two script bytes. */
void func_80102374(u8 *work) {
    u8 *obj = *(u8 **)(work + 0x24);

    if (*(s32 *)(work + 0x10) == 0) {
        D_80137DBC = 0;
        obj[9] = 5;
    } else {
        D_800B5318 = 0;
        D_800B5319 = 0;
    }
}

extern s8 D_800B5224;
extern s16 D_80137DA8;

/* Waits for the actor to reach the top, then lifts the player's camera. */
void func_801023AC(u8 *work) {
    u8 *player = (u8 *)&Player_work;
    u8 *target = *(u8 **)(work + 0x24);
    s32 unused[1];

    if (*(s32 *)(work + 0x10) == 0) {
        target[9] = 6;
        target[0xA] = 0;
        Player_place_heading = 0x800;
        work[7] = 0;
    }
    if (work[7] == 0) {
        if (*(s16 *)(target + 0x16) == -1) {
            work[7] = 1;
            D_80137DA8 = -0x160;
            Player_place_anim = 0x22;
            D_800B5224 = 1;
            D_80137DF8 = 1;
            work[6] = 4;
        }
    } else {
        if (work[6] != 0) {
            work[6]--;
        } else {
            D_80137DF8 = 0;
        }
        *(s32 *)(player + 0x42C) += D_80137DA8 << 12;
        *(s16 *)(player + 0x43A) = *(s32 *)(player + 0x42C) >> 16;
        D_80137DA8 += 0x30;
        *(u16 *)(player + 0x43C) -= 0x14;
    }
}

/* Resets the player's view at the start of the event. */
void func_8010249C(u8 *seq) {
    u8 *player = (u8 *)&Player_work;
    u8 *lead = *(u8 **)(seq + 0x24);

    if (*(s32 *)(seq + 0x10) == 0) {
        Player_place_anim = 0;
        *player &= 0xFD;
        Player_place_z_fixed = Player_place_z << 16;
        *(s16 *)(seq + 6) = 0;
    }
    if (*(s32 *)(seq + 0x10) == 0x46) {
        lead[9] = 7;
    }
}

#include "stage_scene_prop.h"

/* Places the linked object at the start of the scene. */
void func_801024FC(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    SceneProp *object = *(SceneProp **)(actor + 0x2C);
    s32 time = *(s32 *)(actor + 0x10);
    u8 *other = *(u8 **)(actor + 0x30);

    s32 x;
    if (time == 0) {
        object->x = 0x400;
        object->y = -0x400;
        object->z = 0x2108;
        object->unk8 = 0;
        object->unkC = 0;
        ((u8 *)object)[9] = 1;
        object->unkF = 1;
        object->unk44 = 0;
        object->unk48 = 0;
        x = object->x;
        x <<= 16;
        object->fx = x;
        object->fy = object->y << 16;
        object->fz = object->z << 16;
        other[0xF] = 1;
        player[0] |= 2;
    }
}

typedef struct {
    u8 pad00[9];
    u8 stage;
    u8 pad0A[6];
    s32 time;
    u8 pad14[0x18];
    u8 *partner;
} Scene_80102588;

/* Picks the player's mouth and eye frames for each stage of a talk scene and steps the talking cycle. */
void func_80102588(void *arg0) {
    extern s16 D_80137DAC;
    extern u8 D_80137DB0;
    extern s16 D_80137DB4;
    extern s16 D_80137DB8;
    Scene_80102588 *scene = arg0;
    u8 *partner = scene->partner;
    u8 *player = (u8 *)&Player_work;

    if (scene->time == 0) {
        partner[0xD] = 1;
        partner[0xE]++;
    } else if (scene->time == 1) {
        D_80137DAC = 0;
        D_80137DB0 = 0;
        D_80137DB4 = 0;
        D_80137DB8 = 0;
    }
    if (scene->stage == 2) {
        if (scene->time == 0) {
            player[0x448] = 0x81;
        }
        D_80137DB4 = 6;
        if (scene->time == 0xF || scene->time == 0x2D) {
            D_80137DB0 = 1;
        } else if (scene->time == 0x19) {
            D_80137DB0 = 0;
            D_80137DAC = 0;
            D_80137DB8 = 0;
        } else if (scene->time == 0x7D) {
            D_80137DB0 = 0;
            D_80137DAC = 0;
            D_80137DB8 = 6;
        }
        if (D_80137DB0 != 0) {
            switch ((D_80137DAC / 3) & 7) {
            case 0:
            case 4:
            case 6:
                D_80137DB8 = 0xA;
                break;
            case 2:
            case 5:
                D_80137DB8 = 6;
                break;
            case 1:
            case 3:
            case 7:
                D_80137DB8 = 0;
                break;
            }
            D_80137DAC++;
        }
    } else if (scene->stage == 4) {
        D_80137DB4 = 6;
        D_80137DB8 = 6;
    } else if (scene->stage == 7) {
        if (scene->time == 0) {
            player[0x448] = 0x82;
        }
        D_80137DB4 = 4;
        if (scene->time == 0xA) {
            D_80137DB0 = 1;
        }
        if (scene->time == 0x3C) {
            D_80137DB0 = 0;
            D_80137DAC = 0;
            D_80137DB8 = 0;
        }
        if (D_80137DB0 != 0) {
            switch ((D_80137DAC / 3) & 7) {
            case 0:
            case 4:
            case 6:
                D_80137DB8 = 0x16;
                break;
            case 2:
            case 5:
                D_80137DB8 = 0xA;
                break;
            case 1:
            case 3:
            case 7:
                D_80137DB8 = 0;
                break;
            }
            D_80137DAC++;
        }
    }
    D_800B5318 = D_80137DB4;
    D_800B5319 = D_80137DB8;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102854(void *arg0) {
    void *temp_a1;
    void *temp_s0;

    temp_a1 = M2C_FIELD(arg0, void **, 0x2C);
    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 0xD) = 1;
        M2C_FIELD(temp_a1, u8 *, 0xE) = (u8) (M2C_FIELD(temp_a1, u8 *, 0xE) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x122) {
        Big_actor_free(temp_a1, temp_a1);
        M2C_FIELD(temp_s0, s8 *, 0xF) = 1;
    }
}

extern s8 D_800B5318;
extern s8 D_800B5319;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801028B8(void) {
    D_800B5318 = 0;
    D_800B5319 = 0;
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Loads the screen fade settings. */
M2C_UNK func_801028D0(M2C_UNK index) {
    Area_change_state = -1;
    Area_change_stage_no = 5;
    Area_change_pos = 0x400;
    Area_change_pos_y = -1;
    Area_change_pos_z = 0x1BE0;
    Area_change_heading = 0x800;
    Area_change_area_no = index;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

#include "stage_prim_tag_80102944.h"
extern u8 *Draw_buf_now;
extern u8 D_80137DE0[];
s32 GetTPage(s32, s32, s32, s32);
void SetDrawMode(void *, s32, s32, s32, s32);
/* Queues the backdrop quad with its draw mode. */
void func_80102944(void) {
    u8 *prim = *(u8 **)0x1F800070;
    u8 *mode;

    *(u8 **)0x1F800070 = prim + 0x50;
    func_800176DC(D_80137DC0 + *(u8 *)0x1F800000 * 0x10, prim, 4);
    mode = prim + 0x28;
    func_800176DC(D_80137DE0 + *(u8 *)0x1F800000 * 0xC, mode, 3);
    SetDrawMode(mode, 0, 0, GetTPage(2, 2, 0, 0) & 0xFFFF, 0);
    ((Tag80102944 *)prim)->addr = ((Tag80102944 *)(Draw_buf_now + 0x74))->addr;
    ((Tag80102944 *)(Draw_buf_now + 0x74))->addr = (u32)prim;
    ((Tag80102944 *)mode)->addr = ((Tag80102944 *)(Draw_buf_now + 0x74))->addr;
    ((Tag80102944 *)(Draw_buf_now + 0x74))->addr = (u32)mode;
}

void Scene07_main(u8 *work) {
    Scene07_step_tbl[work[0x4]](work);
}

extern u8 D_8012EF50[], D_8012F144[];

#include "stage_pose_102aa8.h"

/* Waits for the player to be ready, then places the player for the scene. */
void func_80102AA8(u8 *actor) {
    Pose102AA8 *player = (Pose102AA8 *)&Player_work;

    switch (actor[5]) {
    case 0:
        Obj_work_flag_change(8, 0x80);
        actor[5]++;
    case 1:
        if (func_80042238(player) != 0) {
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = (M2C_UNK *)D_8012EF50;
            *(u8 **)(actor + 0xA4) = D_8012F144;
            *(s32 *)(actor + 0xC) = 0;
            player->mode = 3;
            player->step = 1;
            player->x = 0x400;
            player->y = -1;
            player->z = 0x1900;
            player->aimY = 0x800;
            player->aimX = 0;
            player->aimZ = 0;
            player->x448 = 0;
            player->flags |= 0x10;
            player->posX = player->x << 16;
            player->posY = player->y << 16;
            player->posZ = player->z << 16;
            actor[5] = 0;
            actor[7] = 0;
            actor[4]++;
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec_80102BDC;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_80102BDC;

typedef struct {
    u8 pad00[0x14];
    Vec_80102BDC pos;
    Fixed_80102BDC fixed;
    u8 pad2C[0x28];
    Vec_80102BDC turn;
} Part_80102BDC;

typedef struct {
    void *text;
    void (*update)(void *);
} Script_80102BDC;

typedef struct {
    u8 pad00[4];
    u8 stage;
    u8 step;
    u8 skip;
    u8 line;
    u8 status;
    u8 pad09;
    u8 page;
    u8 count;
    u8 pad0C[0x18];
    Part_80102BDC *part;
    u8 pad28[0x7C];
    Script_80102BDC *script;
} Scene_80102BDC;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0xB3];
    u8 modes;
    u8 padBE[0x36A];
    Fixed_80102BDC fixed;
    Vec_80102BDC pos;
    Vec_80102BDC turn;
    u8 speed;
} Player_80102BDC;

/* Runs the talk part of the scene: script, then both speakers placed, then the second script. */
void func_80102BDC(void *arg) {
    extern s32 D_8012F154;
    extern Script_80102BDC D_8012F3B8;
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    M2C_UNK Sce_cue_reset();
    M2C_UNK func_8005D7C0();
    void func_8010301C();
    void func_801032A0();
    Scene_80102BDC *scene = arg;
    Player_80102BDC *player = (Player_80102BDC *)&Player_work;
    Part_80102BDC *part;

    if (Sce_skip_check()) {
        scene->skip = 1;
    }
    switch (scene->step) {
    case 0:
        player->step++;
        scene->step++;
        Sce_camera_move();
        break;
    case 1:
        func_8005D7C0();
        player->modes |= 0x20;
        scene->skip = 0;
        scene->page = 0;
        scene->count = 0;
        scene->step++;
        Sce_camera_move();
        break;
    case 2:
        func_8010301C(scene);
        func_801032A0(scene);
        if (scene->skip == 1) {
            scene->step = 0;
            scene->stage++;
        }
        Sce_camera_move();
        break;
    case 3:
        if (Cd_reading_check()) {
            Sce_cue_reset();
            *(void **)&Sce_camera_script = &D_8012F154;
            scene->script = &D_8012F3B8;
            player->state = 3;
            player->step = 1;
            player->pos.x = -0x200;
            player->pos.y = -1;
            player->pos.z = 0x1900;
            player->turn.x = 0;
            player->turn.y = 0x940;
            player->turn.z = 0;
            player->speed = 0x30;
            player->flags &= 0xFD;
            player->modes |= 0x10;
            player->fixed.x = player->pos.x << 16;
            player->fixed.y = player->pos.y << 16;
            player->fixed.z = player->pos.z << 16;
            part = scene->part;
            part->pos.x = -0x1C0;
            part->pos.y = -1;
            part->pos.z = 0x1978;
            part->fixed.x = part->pos.x << 16;
            part->fixed.y = part->pos.y << 16;
            part->fixed.z = part->pos.z << 16;
            part->turn.x = 0;
            part->turn.y = 0x140;
            part->turn.z = 0;
            scene->line = 0;
            scene->step++;
        }
        Sce_camera_move();
        break;
    case 4:
        if (scene->status != 0xFF) {
            scene->script->update(scene);
            if (scene->skip == 1) {
                scene->skip = 2;
                scene->step = 0;
                scene->stage++;
            }
        } else {
            scene->step = 0;
            scene->stage++;
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

extern struct PL_WORK2 Player_work;
extern s8 Player_mode;
extern s8 Player_action;
extern u8 Player_status_flag;
void func_80042314(void *);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
void func_80103768(s32 index);
void func_801037CC(u8 *actor);

/* Plays one of the two camera cues and then returns control to the player. */
void func_80102E3C(u8 *actor) {
    switch (actor[6]) {
    case 0:
        Actor_free(*(void **)(actor + 0x28));
        func_80042314(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        actor[0] = 0;
        break;
    case 1:
        switch (actor[5]) {
        case 0:
            Draw_scale_1();
            Obj_work_flag_change(0x76, 0x80);
            Cd_xa_control(0, 1, 0);
            Player_mode = 3;
            Player_action = 1;
            Player_place_x = -0x200;
            Player_place_y = -1;
            Player_place_z = 0x1900;
            Player_place_x_fixed = 0xFE000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x19000000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x940;
            Player_place_rot_z = 0;
            Player_place_anim = 0;
            Player_status_flag |= 0x10;
            actor[5]++;
            break;
        case 1:
            func_80042314(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            actor[0] = 0;
            break;
        }
        break;
    case 2:
        switch (actor[5]) {
        case 0:
            Draw_scale_1();
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            func_80103768(0);
            func_801037CC((u8 *)&Player_work);
            actor[5]++;
            break;
        case 1:
            func_80042314(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            actor[0] = 0;
            break;
        }
        break;
    }
}

/* Walks the player through a scripted entrance: three marks, then hands over to the event scene. */
void func_8010301C(u8 *actor) {
    extern u16 Pad_script_held;
    void Cd_xa_play();
    u8 *player = (u8 *)&Player_work;

    Pad_script_held = 0;
    switch (actor[0xA]) {
    case 0:
        if (*(s32 *)(actor + 0x10) == 0x3C) {
            actor[0xA]++;
        }
        break;
    case 1:
        if ((*(s16 *)(player + 0x56) & 0xFFF) < 0x400) {
            *(s16 *)(player + 0x438) = 0x400;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x1900;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x400;
            *(s16 *)(player + 0x444) = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            actor[0xA]++;
        } else {
            Pad_script_held = *(u16 *)(player + 0x128);
        }
        break;
    case 2:
        Pad_script_held = 0;
        if (*(s32 *)(actor + 0x10) == 0x82) {
            actor[0xA]++;
        }
        break;
    case 3:
        if (*(s16 *)(player + 0x14) < -0x1C0) {
            *(s16 *)(player + 0x438) = -0x1C0;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x1900;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x400;
            *(s16 *)(player + 0x444) = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            actor[0xA]++;
        } else {
            Pad_script_held = *(u16 *)(player + 0x124);
        }
        break;
    case 4:
        if ((*(s16 *)(player + 0x56) & 0xFFF) > 0x800) {
            *(s16 *)(player + 0x438) = -0x1C0;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x1900;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x800;
            *(s16 *)(player + 0x444) = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            actor[0xA]++;
        } else {
            Pad_script_held = *(u16 *)(player + 0x12A);
        }
        break;
    case 5:
        player[9]++;
        actor[0xA]++;
        break;
    case 6:
        if (player[9] == 0 && actor[0xB] == 5) {
            player[0xBD] = (player[0xBD] & 0xDF) | 0x40;
            Cd_xa_play(0x20000006);
            actor[5]++;
        }
        break;
    }
}

typedef struct {
    u8 pad00[9];
    u8 state;
    u8 step;
    u8 pad0B[9];
    s16 x;
    s16 y;
    s16 z;
    s16 pad1A;
    s32 fixedX;
    s32 fixedY;
    s32 fixedZ;
} Rider_801032A0;

typedef struct {
    u8 pad00[0xB];
    u8 step;
    u8 pad0C[4];
    s32 time;
    u8 pad14[0x10];
    Rider_801032A0 *rider;
} Scene_801032A0;

/* Moves an actor along the timed path of a scene: a jump arc, a slide, then waits for two later cues. */
void func_801032A0(void *arg0) {
    extern s32 D_8012EF14[];
    extern s16 Sin64_tbl[];
    Scene_801032A0 *scene = arg0;
    Rider_801032A0 *rider = scene->rider;
    s32 t;

    switch (scene->step) {
    case 0:
        if (scene->time == 0x3C) {
            ((void (*)(void *))Sce_actor_spawn)(D_8012EF14);
            scene->step++;
        }
        break;
    case 1:
        t = scene->time - 0x3C;
        rider->x = (t * 0x8C + (0x20 - t) * 0x400) / 32;
        rider->z = (t * 0x1C7B + (0x20 - t) * 0x2100) / 32;
        rider->y = ((s32 (*)(void *))func_80048E6C)(rider) + (-(Sin64_tbl[t] * 0x200) >> 12);
        rider->fixedX = rider->x << 16;
        rider->fixedZ = rider->z << 16;
        rider->fixedY = rider->y << 16;
        if (scene->time == 0x5C) {
            rider->state++;
            rider->step = 0;
            scene->step++;
        }
        break;
    case 2:
        t = scene->time - 0x5C;
        rider->x = (t * -0x1C0 + (0x14 - t) * 0x8C) / 20;
        rider->z = (t * 0x1978 + (0x14 - t) * 0x1C7B) / 20;
        rider->y = ((s32 (*)(void *))func_80048E6C)(rider);
        rider->fixedX = rider->x << 16;
        rider->fixedZ = rider->z << 16;
        rider->fixedY = rider->y << 16;
        if (scene->time == 0x70) {
            rider->state++;
            rider->step = 0;
            scene->step++;
        }
        break;
    case 3:
        if (scene->time == 0xE6) {
            rider->state++;
            rider->step = 0;
            scene->step++;
        }
        break;
    case 4:
        if (scene->time == 0x104) {
            scene->step++;
        }
        break;
    case 5:
        break;
    }
}

void func_80103558(EVE_WORK *evp) {
}

// Start the cue and play its two kinds of tick at fixed frames.
void func_80103560(u8 *actor) {
    u8 *player = (u8 *) &Player_work;
    s32 time;

    if (*(s32 *) (actor + 0x10) == 0) {
        *(u8 *) &Player_place_anim = 0x88;
        player[0] |= 2;
        func_80103768(1);
    }
    time = *(s32 *) (actor + 0x10);
    if (time == 0x14 || time == 0x32 || time == 0x50) {
        func_80103768(2);
    } else if (time == 0x28 || time == 0x46 || time == 0x64) {
        func_80103768(1);
    }
    func_801037CC(player);
}

/* Releases the player and starts the next scripted step. */
void func_80103610(u8 *script) {
    u8 *player;

    if (*(s32 *)(script + 0x10) == 0) {
        player = (u8 *)&Player_work;
        D_800B5318 = 0;
        D_800B5319 = 0;
        player[0] &= 0xFD;
        func_80103744(script);
    }
}

extern u8 D_800A3B40[];
extern M2C_UNK D_8012EF28;

/* Releases all 64 pool entries once the actor is idle. */
void func_80103660(u8 *work) {
    s32 i;

    if (*(s32 *)(work + 0x10) == 0) {
        for (i = 0; i < 0x40; i++) {
            Effect_free(&D_800A3B40[i * 0x48]);
        }
        Sce_actor_spawn(&D_8012EF28);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK func_80103744();
extern M2C_UNK D_8012EF3C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801036C8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80103744();
    }
    if (M2C_FIELD(arg0, u8 *, 7) == 1) {
        Sce_actor_spawn(&D_8012EF3C);
        M2C_FIELD(arg0, u8 *, 7) = (u8) (M2C_FIELD(arg0, u8 *, 7) + 1);
    }
}

void func_80103734(EVE_WORK *evp) {
}

void func_8010373C(EVE_WORK *evp) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80103744(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    M2C_FIELD(temp_v1, u8 *, 8) = (u8) (M2C_FIELD(temp_v1, u8 *, 8) + 1);
    temp_v0 = M2C_FIELD(arg0, void **, 0x24);
    M2C_FIELD(temp_v0, s8 *, 9) = 0;
    return (s32) temp_v0;
}

#include "stage_w3_offsets.h"
extern s32 D_8012F43C[];
extern s32 D_8012F448[];
extern W3OffsetPair D_80137E00;

/* Clears the offsets and selects the pair of tables. */
void func_80103768(s32 index) {
    D_80137E00.from.x = D_80137E00.from.y = D_80137E00.from.z = 0;
    D_80137E00.to.x = D_80137E00.to.y = D_80137E00.to.z = 0;
    D_80137E00.first = D_8012F43C[index];
    D_80137E00.second = D_8012F448[index];
}

#define W4FIRST ((s16 *)face->first)
#define W4SECOND ((s16 *)face->second)
/* Steps both frame lists and hands the two frames to the actor. */
void func_801037CC(u8 *actor) {
    s16 next;
    s32 unused[1];
    W3OffsetPair *face = &D_80137E00;

    face->from.y = face->from.x;
    next = W4FIRST[face->from.z + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->from.z = 0;
        } else {
            face->from.z++;
        }
    }
    face->from.x = W4FIRST[face->from.z];
    face->to.y = face->to.x;
    next = W4SECOND[face->to.z + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->to.z = 0;
        } else {
            face->to.z++;
        }
    }
    face->to.x = W4SECOND[face->to.z];
    actor[0x168] = face->from.x;
    actor[0x169] = face->to.x;
}

#include "stage_w5_vec.h"
M2C_UNK Sce_cue_reset();
M2C_UNK func_8005D7C0();

/* Takes control of the player for the event, then returns it. */
void func_801038C4(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[6]) {
    case 0:
        if (func_80042238(player) == 0) {
            break;
        }
        Sce_cue_reset();
        work[6]++;
    case 1:
        player[8] = 3;
        player[9] = 1;
        player[0xBD] |= 0x10;
        *(W5Vec16 *)(player + 0x438) = *(W5Vec16 *)(player + 0x14);
        *(W5Vec32 *)(player + 0x428) = *(W5Vec32 *)(player + 0x1C);
        *(W5Vec16 *)(player + 0x440) = *(W5Vec16 *)(player + 0x54);
        player[0x448] = 0x35;
        Sce_flag_off(0x60A);
        *(s32 *)(work + 0xC) = 0x2D;
        work[6]++;
        func_8005D7C0();
        MojiTaskExec2(0, 0x28);
        break;
    case 2:
        if (*(s32 *)Moji_flag >= 0) {
            work[6]++;
        }
        break;
    case 3:
        func_80042314(player);
        work[0] = 0;
        Sce_flag_on(0x620);
        Sce_flag_on(0x52D);
        break;
    }
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
#include "types.h"
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

extern void (*D_8012F458[])(void);
extern StageTaskSlot D_80137E18[];

/* Runs the room's routine and its task slots, then clears the flags. */
void Scene0E_main(u8 *actor) {
    StageTaskSlot *slot;

    D_8012F458[actor[4]]();
    for (slot = D_80137E18; slot < D_80137E18 + 8; slot++) {
        if (slot->flags & 1) {
            slot->run(slot);
        }
    }
    Sce_flag_off(0x619);
    Sce_flag_off(0x61A);
    Sce_flag_off(0x61B);
    Sce_flag_off(0x61C);
}

typedef struct {
    u8 kind;
    u8 cue;
    u8 pad02[2];
    void (*update)(void *);
} Step_80103B10;

typedef struct {
    u8 active;
    u8 pad01[5];
    u8 step;
    u8 pad07[5];
    s32 timer;
    u8 pad10[0x94];
    Step_80103B10 *script;
} Scene_80103B10;

typedef struct {
    u8 pad00[0x428];
    s32 fixed[4];
    s16 pos[4];
    s16 turn[3];
    s16 pad446;
    u8 walkSpeed;
} Player_80103B10;

/* Runs a talk scene: sets up its actors, waits for the event flags, plays the script, and ends early when the player skips it. */
void func_80103B10(void *arg) {
    extern s8 D_800C1B11;
    extern Step_80103B10 D_80130224[];
    extern M2C_UNK D_801302AC[];
    void MojiTaskKill();
    M2C_UNK Sce_flag_off(M2C_UNK);
    void Sce_flag_on(s32);
    void Sound_effect_off_all();
    s32 Sce_skip_check();
    M2C_UNK Sce_cue_next();
    void Vec_fixed_to_short(void *, void *);
    s32 func_80042238();
    void func_80063BA8();
    void func_80105D08(void);
    void func_80105F2C();
    void func_8010602C(u8, u8);
    void func_80106074(s32);
    void func_80106098(void);
    Scene_80103B10 *scene = arg;
    Player_80103B10 *player = (Player_80103B10 *)&Player_work;

    switch (scene->step) {
    case 0:
        if (func_80042238(player) != 0) {
            Sce_cue_reset();
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = D_801302AC;
            scene->script = D_80130224;
            func_80105C18(3);
            func_80106098();
            func_8010602C(0, 4);
            func_8010602C(1, 5);
            func_8010602C(2, 6);
            func_8010602C(3, 7);
            scene->step++;
        }
        break;
    case 1:
        if (D_800C1B11 == 2) {
            scene->step++;
            Sce_flag_on(0x60C);
        }
        break;
    case 2:
        if (Sce_flag_test(0x60F) != 0) {
            Sound_call(3, 0, 0);
            func_80106074(0);
            func_80106074(1);
            func_80106074(2);
            func_80106074(3);
            func_8010602C(0, 8);
            Sce_flag_off(0x60F);
            func_80105D08();
            func_80105C18(4);
            scene->step++;
            Sce_cue_next();
        }
        break;
    case 3:
        if (scene->script->cue == 9) {
            Sce_flag_on(0x607);
            scene->step++;
        }
        break;
    case 4:
        if (Sce_flag_test(0x60F) != 0) {
            Sce_flag_off(0x60F);
            scene->timer = 0x1E;
            scene->step++;
        }
        break;
    case 5:
        if (--scene->timer == 0) {
            scene->step++;
            Camera_mode = 1;
            func_80105F2C(3);
            func_80105F2C(4);
            func_80105F2C(5);
            func_80105D08();
            player->fixed[0] = 0x3F8 << 16;
            player->fixed[1] = -1 << 16;
            player->fixed[2] = 0x1DA3 << 16;
            Vec_fixed_to_short(player->fixed, player->pos);
            player->turn[0] = 0;
            player->turn[1] = 0x800;
            player->turn[2] = 0;
            player->walkSpeed = 0;
            func_80106098();
        }
        break;
    case 6:
        func_80105C18(5);
        scene->step++;
        break;
    case 7:
        MojiTaskExec2(0, 4);
        scene->active = 0;
        func_80042314(player);
        Sce_flag_on(9);
        break;
    }
    if (scene->step != 0 && scene->step < 5) {
        if (scene->script->kind != 0xFF) {
            scene->script->update(scene);
        }
    }
    if (scene->step >= 2 && scene->step < 5 && Sce_skip_check() != 0) {
        Sce_flag_off(0x60F);
        MojiTaskKill();
        func_80063BA8();
        Cd_xa_control(0, 1, 0);
        Sound_effect_off_all();
        scene->step = 5;
        scene->timer = 1;
    }
}

/* Walks the player in from the area's edge on a timer, then stops the player and starts scene 1-9. */
void func_80103E68(void *arg) {
    typedef struct {
        u8 pad0[0x2];
        s8 step;
        u8 pad3[0x8 - 0x3];
        s16 timer;
    } Work_80103E68;
    typedef struct {
        u8 pad0[0x428];
        s32 fixed[4];
        s16 pos[4];
        s16 tilt, angle;
        u8 pad444[0x448 - 0x444];
        u8 action;
    } Player_80103E68;
    void Vec_fixed_to_short(void *, void *);
    void func_8010602C(u8, u8);
    void Pl_place_move_by_heading();
    Work_80103E68 *work = arg;
    Player_80103E68 *player = (Player_80103E68 *)&Player_work;

    switch (work->step) {
    case 0:
        player->fixed[0] = 0x3F80000;
        player->fixed[1] = 0xFFFF0000;
        player->fixed[2] = 0x17EA0000;
        Vec_fixed_to_short(player->fixed, player->pos);
        player->angle = 0x800;
        player->action = 1;
        work->timer = 0xA0;
        work->step++;
        break;
    case 1:
        if (--work->timer == 0) {
            work->timer = 0xA0;
            work->step++;
        }
        break;
    case 2:
        if (--work->timer != 0x7C) {
            Pl_place_move_by_heading(player, 0x200, 0, 0);
            break;
        }
        work->step++;
        player->action = 0x30;
        /* fall through */
    case 3:
        if (--work->timer != 0x64) {
            break;
        }
        work->step++;
        player->action = 0xC;
        /* fall through */
    case 4:
        if (--work->timer == 0x1E) {
            work->step++;
            player->action = 0x30;
            func_8010602C(1, 9);
        } else {
            Pl_place_move_by_heading(player, 0x50, 0, 0);
        }
        break;
    case 5:
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Pos_80104000;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_80104000;

typedef struct {
    u8 pad00[0xA];
    u8 phase;
    u8 pad0B[4];
    u8 flags;
    u8 pad10[4];
    Pos_80104000 pos;
    Fixed_80104000 fixed;
    u8 pad2C[0x2A];
    s16 angle;
} Actor_80104000;

typedef struct {
    u8 pad00[2];
    s8 step;
    u8 pad03[5];
    s16 timer;
} Scene_80104000;

/* Runs the scene in which one actor takes the place of another and turns to the player. */
void func_80104000(void *arg) {
    extern u8 *D_80138038[];
    extern Actor_80104000 *D_8013804C;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    M2C_UNK Sce_cue_next();
    void func_8010602C(u8, u8);
    void func_80106074(s32);
    Scene_80104000 *scene = arg;
    Actor_80104000 *player = (Actor_80104000 *)&Player_work;

    switch (scene->step) {
    case 0:
        D_8013804C->flags |= 8;
        scene->timer = 0x23;
        scene->step++;
        break;
    case 1:
        if (--scene->timer == 0) {
            Sce_cue_next();
            func_8010602C(2, 10);
            scene->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            D_8013804C->flags |= 0x10;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            Actor_80104000 *actor = (Actor_80104000 *)D_80138038[0];
            Actor_80104000 *other = D_8013804C;

            actor->phase = 1;
            actor->pos = other->pos;
            actor->fixed = other->fixed;
            actor->pos.y -= 0x18C;
            actor->fixed.y = actor->pos.y << 16;
            actor->angle = Vec_heading(&actor->pos, &player->pos);
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 4:
        if (--scene->timer == 0) {
            MojiTaskExec2(0, 0);
            scene->step++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            Sce_flag_on(0x608);
            scene->step++;
        }
        break;
    case 6:
        if (Sce_flag_test(0x607)) {
            ((Actor_80104000 *)D_80138038[0])->phase = 4;
            D_8013804C->flags |= 0x10;
            func_80106074(1);
        }
        break;
    }
}

/* Steps the lift scene: opens the door, moves the rider onto the lift, talks and closes it again. */
void func_80104250(u8 *work) {
    typedef struct { s16 x, y, z, w; } Pos_80104250;
    typedef struct { s32 x, y, z, w; } Fixed_80104250;
    extern u8 *D_8013803C;
    extern u8 *D_80138044;
    void Sce_cue_next();
    void func_8010602C();
    void func_80106074();
    void Sce_flag_off();
    void Sce_flag_on();
    u8 *player = (u8 *)&Player_work;

    switch (*(s8 *)(work + 2)) {
    case 0:
        *(s16 *)(work + 8) = 0xF;
        work[2]++;
    case 1:
        if (--*(s16 *)(work + 8) == 0) {
            D_80138044[0xF] |= 8;
            *(s16 *)(work + 8) = 0x14;
            work[2]++;
        }
        break;
    case 2:
        if (--*(s16 *)(work + 8) == 0) {
            Sce_cue_next();
            func_8010602C(3, 0xB);
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            D_80138044[0xF] |= 0x10;
            *(s16 *)(work + 8) = 0x10;
            work[2]++;
        }
        break;
    case 4:
        if (--*(s16 *)(work + 8) == 0) {
            u8 *rider = D_8013803C;
            u8 *lift = D_80138044;

            rider[0xA] = 1;
            *(Pos_80104250 *)(rider + 0x14) = *(Pos_80104250 *)(lift + 0x14);
            *(Fixed_80104250 *)(rider + 0x1C) = *(Fixed_80104250 *)(lift + 0x1C);
            *(s16 *)(rider + 0x16) -= 0x18C;
            *(s32 *)(rider + 0x20) = *(s16 *)(rider + 0x16) << 16;
            *(s16 *)(rider + 0x56) = Vec_heading(rider + 0x14, player + 0x14);
            *(s16 *)(work + 8) = 0x10;
            work[2]++;
        }
        break;
    case 5:
        if (--*(s16 *)(work + 8) == 0) {
            MojiTaskExec2(0, 1);
            work[2]++;
        }
        break;
    case 6:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            Sce_flag_on(0x609);
            work[2]++;
        }
        break;
    case 7:
        if (Sce_flag_test(0x608)) {
            *(s16 *)(work + 8) = 0xA;
            work[2]++;
        }
        break;
    case 8:
        if (--*(s16 *)(work + 8) == 0) {
            D_8013803C[0xA] = 4;
            D_80138044[0xF] |= 0x10;
            func_80106074(2);
        }
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Pos_801044F4;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_801044F4;

typedef struct {
    u8 pad00[0xA];
    u8 phase;
    u8 pad0B[4];
    u8 flags;
    u8 pad10[4];
    Pos_801044F4 pos;
    Fixed_801044F4 fixed;
    u8 pad2C[0x2A];
    s16 angle;
} Actor_801044F4;

typedef struct {
    u8 pad00[2];
    s8 step;
    u8 pad03[5];
    s16 timer;
} Scene_801044F4;

/* Runs the scene in which a second actor takes the place of the first, talks and leaves. */
void func_801044F4(void *arg) {
    extern u8 *D_80138040;
    extern Actor_801044F4 *D_80138048;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    M2C_UNK Sce_cue_next();
    void func_80106074(s32);
    Scene_801044F4 *scene = arg;
    Actor_801044F4 *player = (Actor_801044F4 *)&Player_work;

    switch (scene->step) {
    case 0:
        D_80138048->flags |= 8;
        scene->step++;
        break;
    case 1:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            D_80138048->flags |= 0x10;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            Actor_801044F4 *actor = (Actor_801044F4 *)D_80138040;
            Actor_801044F4 *other = D_80138048;

            actor->phase = 1;
            actor->pos = other->pos;
            actor->fixed = other->fixed;
            actor->pos.y -= 0x18C;
            actor->fixed.y = actor->pos.y << 16;
            actor->angle = Vec_heading(&actor->pos, &player->pos);
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            MojiTaskExec2(0, 2);
            scene->step++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            MojiTaskExec2(0, 3);
            scene->step++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_flag_on(0x607);
            Sce_flag_on(0x608);
            Sce_flag_on(0x609);
            scene->step++;
        }
        break;
    case 6:
        if (Sce_flag_test(0x609)) {
            scene->timer = 0xF;
            scene->step++;
        }
        break;
    case 7:
        if (--scene->timer == 0) {
            ((Actor_801044F4 *)D_80138040)->phase = 4;
            D_80138048->flags |= 0x10;
            func_80106074(3);
            Sce_flag_on(0x60F);
        }
        break;
    }
}

typedef struct { s8 kind, pad1; u8 state; u8 pad3[5]; s16 timer; } Event_80104774;
typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0x9D];
    s8 animEnd;
    u8 padA8[0x15];
    u8 bits;
    u8 padBE[0x36A];
    s32 fixed[4];
    s16 pos[4];
    s16 rot[4];
    u8 action;
} Player_80104774;
/* The equal arms of `if (event != NULL)` below leave no code. They stand in for a plain
 * `extern s32 Moji_flag;`, which this file's u8[8] declaration of it rules out. */
/* Steps the scene with the player: places and turns them, waits for each script flag, and opens the next message. */
void func_80104774(void *arg) {
#define event ((Event_80104774 *)arg)
#define TEXT_FLAGS_80104774 (*(s32 *)Moji_flag)
    void Sce_cue_next();
    void Pl_place_move_by_heading();
    void Vec_fixed_to_short();
    s32 Sce_flag_off();
    void Sce_flag_on();
    Player_80104774 *player = (Player_80104774 *)&Player_work;

    switch (*(s8 *)&event->state) {
    case 0:
        event->state++;
    case 1:
        player->routine = 3;
        player->step = 1;
        player->fixed[0] = 0x16020000;
        player->fixed[1] = 0xFFFF0000;
        player->fixed[2] = 0xF9C10000;
        player->bits |= 0x10;
        Vec_fixed_to_short(player->fixed, player->pos);
        player->rot[1] = 0x800;
        player->rot[0] = 0;
        player->rot[2] = 0;
        player->action = 0x30;
        event->state++;
        break;
    case 2:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            player->action = 0xC;
            event->timer = 0xC;
            event->state++;
        }
        break;
    case 3:
        if (--event->timer == 0) {
            player->action = 0x30;
            MojiTaskExec2(0, 8);
            event->state++;
        }
        Pl_place_move_by_heading(player, 0x50, 0, 0);
        break;
    case 4:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000) && player->animEnd < 0) {
            Sce_cue_next();
            event->state++;
        }
        break;
    case 5:
        player->fixed[0] = 0x16020000;
        player->fixed[1] = 0xFFFF0000;
        player->fixed[2] = 0xFA610000;
        Vec_fixed_to_short(player->fixed, player->pos);
        player->rot[1] = 0x6D0;
        Sce_flag_on(0x60B);
        Sce_flag_on(0x60D);
        event->state++;
        break;
    case 6:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            MojiTaskExec2(0, 0xB);
            event->state++;
        }
        break;
    case 7:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000)) {
            Sce_flag_on(0x60C);
            event->state++;
        }
        break;
    case 8:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            MojiTaskExec2(0, 0xD);
            event->state++;
        }
        break;
    case 9:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000)) {
            Sce_flag_on(0x60B);
            event->state++;
        }
        break;
    case 10:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            MojiTaskExec2(0, 0x17);
            event->state++;
        }
        break;
    case 11:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000)) {
            Sce_flag_on(0x60B);
            event->state++;
        }
        break;
    case 12:
        if (Sce_flag_test(0x60A)) {
            player->action = 0xD;
            event->timer = 0xC;
            Sce_flag_off(0x60A);
            event->state++;
        }
        break;
    case 13:
        if (--event->timer != 0) {
            player->rot[1] = (player->rot[1] - 0x30) & 0xFFF;
            break;
        }
        Sce_flag_on(0x60B);
        player->action = 1;
        event->timer = 0x6C;
        event->state++;
        Sce_flag_on(0x60C);
        Sce_flag_on(0x60D);
    case 14:
        if (--event->timer != 0) {
            Pl_place_move_by_heading(player, 0x200, 0, 0);
            break;
        }
        event->timer = 0x5A;
        event->state++;
    case 15:
        if (--event->timer == 0) {
            event->state++;
        } else {
            player->rot[1] = (player->rot[1] + 0xA) & 0xFFF;
            Pl_place_move_by_heading(player, 0x200, 0, 0);
        }
        break;
    case 16:
        break;
    }
#undef event
#undef TEXT_FLAGS_80104774
}

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 timer;
    u8 padC[0x56 - 0xC];
    s16 angle;
} Person_80104BD0;
typedef struct { u8 pad0[2]; s8 step; } Script_80104BD0;

/* Steps the first person of a talk scene through its poses and messages, one event flag at a time. */
void func_80104BD0(void *arg) {
#define TALKING (*(s32 *)Moji_flag & 0x8000000)
    extern u8 *D_80138038[];
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    M2C_UNK Sce_cue_next();
    Script_80104BD0 *script = arg;
    Person_80104BD0 *person = (Person_80104BD0 *)D_80138038[0];

    switch (script->step) {
    case 0:
        if (Sce_flag_test(0x60B)) {
            person->step = 1;
            person->timer = 0;
            Sce_flag_off(0x60B);
            MojiTaskExec2(0, 6);
            script->step++;
        }
        break;
    case 1:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_cue_next();
            Sce_flag_on(0x60C);
            Sce_flag_on(0x60D);
            script->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x60B)) {
            person->angle = 0xE08;
            Sce_flag_off(0x60B);
            script->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x60B)) {
            person->step = 4;
            person->timer = 0;
            Sce_flag_off(0x60B);
            MojiTaskExec2(0, 0x16);
            script->step++;
        }
        break;
    case 4:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60A);
            script->step++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x60B)) {
            person->step = 2;
            person->timer = 0;
            Sce_flag_off(0x60B);
            Sce_flag_off(0x619);
            Sce_flag_off(0x61F);
            MojiTaskExec2(0, 0x18);
            script->step++;
        }
        break;
    case 6:
        if (!TALKING && Sce_flag_test(0x61F)) {
            person->step = 3;
            person->timer = 0;
            MojiTaskExec2(0, 0x19);
            Sce_flag_off(0x61F);
            script->step++;
        }
        break;
    case 7:
        if (!TALKING) {
            Sce_flag_on(0x60A);
            Sce_flag_on(0x60C);
            script->step++;
        }
        break;
    case 8:
        if (Sce_flag_test(0x60B)) {
            person->step = 5;
            person->timer = 0;
            script->step++;
        }
        break;
    case 9:
        break;
    }
#undef TALKING
}

/* Steps the talk event: waits for its flag or for the message to close, and gives the other actor its next routine. */
void func_80104E08(u8 *event) {
    extern u8 *D_8013803C;
    s32 Sce_flag_off();
    void Sce_flag_on();
    u8 *actor = D_8013803C;

    switch (*(s8 *)(event + 2)) {
    case 0:
        break;
    case 1:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 1;
        *(s16 *)(actor + 0xA) = 0;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 7);
        break;
    case 2:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Sce_flag_on(0x60B);
        break;
    case 3:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x20;
        actor[0xF] &= 0xFD;
        Sce_flag_off(0x60C);
        break;
    case 4:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x800;
        actor[0xF] |= 2;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 0xC);
        break;
    case 5:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Sce_flag_on(0x60A);
        break;
    case 6:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x20;
        actor[0xF] |= 2;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 0xE);
        break;
    case 7:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x20;
        actor[0xF] &= 0xFD;
        Sce_flag_on(0x61D);
        break;
    case 8:
    default:
        return;
    }
    event[2]++;
}

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 timer;
    s16 turnRate;
    u8 padE;
    u8 flags;
} Person_80104FFC;
typedef struct { u8 pad0[2]; s8 step; } Script_80104FFC;

/* Steps the second person of a talk scene through its turns and messages, one event flag at a time. */
void func_80104FFC(void *arg) {
#define TALKING (*(s32 *)Moji_flag & 0x8000000)
    extern u8 *D_80138040;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    Script_80104FFC *script = arg;
    Person_80104FFC *person = (Person_80104FFC *)D_80138040;

    switch (script->step) {
    case 0:
        if (Sce_flag_test(0x60D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x20;
            person->flags |= 2;
            Sce_flag_off(0x60D);
            Sce_flag_off(0x619);
            script->step++;
        }
        break;
    case 1:
        MojiTaskExec2(0, 9);
        script->step++;
    case 2:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60A);
            script->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x60D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x800;
            person->flags |= 2;
            Sce_flag_off(0x60D);
            MojiTaskExec2(0, 0xA);
            script->step++;
        }
        break;
    case 4:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60A);
            script->step++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x60D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x20;
            person->flags &= 0xFD;
            Sce_flag_off(0x60C);
            script->step++;
        }
        break;
    case 6:
        if (!TALKING && Sce_flag_test(0x61D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x20;
            person->flags |= 2;
            Sce_flag_off(0x61D);
            MojiTaskExec2(0, 0xF);
            script->step++;
        }
        break;
    case 7:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60F);
        }
        break;
    }
#undef TALKING
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Runs the room's routine and its task slots, then clears the flags. */
void func_80105220(u8 *actor) {
    StageTaskSlot *slot;

    D_8012F458[actor[4]]();
    for (slot = D_80137E18; slot < D_80137E18 + 8; slot++) {
        if (slot->flags & 1) {
            slot->run(slot);
        }
    }
    Sce_flag_off(0x619);
    Sce_flag_off(0x61A);
    Sce_flag_off(0x61B);
    Sce_flag_off(0x61C);
}

#include "stage_scene_event_801052d8.h"

/* Event scene: places the player and the cast, runs four messages on a timer, can be skipped, then hands control back. */
void func_801052D8(void *arg) {
#define event ((SceneEvent_801052D8 *)arg)
#define MESSAGE_SHOWN (*(s32 *)Moji_flag & 0x8000000)
    extern s8 D_800C1B11;
    extern s16 D_800AD146;
    extern u8 D_80130184[];
    extern u8 D_80130194[];
    void MojiTaskKill();
    void Sound_effect_off_all();
    s32 Sce_skip_check();
    void func_80063BA8();
    s32 func_80042238();
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    void Vec_fixed_to_short(void *, void *);
    void func_80105C18(s8 set);
    void func_80105D08(void);
    void func_8010602C(u8 arg0, u8 arg1);
    void func_80106074(s32 arg0);
    void func_80106098(void);
    ScenePlayer_801052D8 *player = (ScenePlayer_801052D8 *)&Player_work;

    switch (event->step) {
    case 0:
        if (!func_80042238(player)) {
            break;
        }
        Sound_fade_request(0x10);
        Sce_cue_reset();
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (void *)D_80130194;
        event->script = (SceneStep_801052D8 *)D_80130184;
        event->step++;
        D_800AD146 = 0x64;
    case 1:
        player->routine = 3;
        player->step = 1;
        player->spotX = 0x16160000;
        player->spotY = 0xFFFF0000;
        player->spotZ = 0xFA800000;
        player->xBD |= 0x10;
        Vec_fixed_to_short(&player->spotX, player->x438);
        player->rotX = 0;
        player->rotY = 0x494;
        player->rotZ = 0;
        player->x448 = 0x30;
        func_80105C18(0);
        func_80106098();
        func_8010602C(0, 0);
        func_8010602C(1, 1);
        func_8010602C(2, 2);
        func_8010602C(3, 3);
        Sce_flag_off(0x606);
        Sce_flag_off(0x607);
        Sce_flag_off(0x608);
        Sce_flag_off(0x609);
        event->timer = 0x1E;
        event->step++;
        break;
    case 2:
        if (D_800C1B11 != 2) {
            break;
        }
        event->step++;
    case 3:
        if (--event->timer < 0) {
            event->step++;
            Sce_flag_on(0x606);
            MojiTaskExec2(0, 0xF);
        }
        break;
    case 4:
        if (!MESSAGE_SHOWN) {
            event->timer = 7;
            event->step++;
            MojiTaskExec2(0, 0x10);
            Sce_flag_on(0x606);
            Sce_flag_on(0x607);
            Sce_flag_on(0x608);
            Sce_flag_on(0x609);
        }
        break;
    case 5:
        if (--event->timer < 0) {
            event->step++;
        }
        break;
    case 6:
        if (!MESSAGE_SHOWN) {
            event->timer = 0x46;
            event->step++;
            Sce_flag_on(0x607);
            Sce_flag_on(0x608);
            Sce_flag_on(0x609);
        }
        break;
    case 7:
        if (--event->timer == 0) {
            event->step++;
            MojiTaskExec2(0, 0x11);
        }
        break;
    case 8:
        if (!MESSAGE_SHOWN) {
            event->step++;
            MojiTaskExec2(0, 0x12);
            Sce_flag_on(0x606);
            Sce_flag_on(0x60E);
        }
        break;
    case 9:
        if (!MESSAGE_SHOWN) {
            event->timer = 0x88;
            event->step++;
        }
        break;
    case 10:
        if (Sound_fade_bits == 0) {
            if (--event->timer < 0) {
                func_80106074(0);
                func_80106074(1);
                func_80106074(2);
                func_80106074(3);
                func_80042314(player);
                event->active = 0;
                Camera_mode = 1;
                func_80105D08();
                func_80105C18(1);
                Sce_flag_on(5);
                Sound_fade_request(0x20);
                D_800AD146 = 0x7F;
            }
        }
        break;
    }
    if (event->step != 0 && event->step < 10) {
        if (event->script->opcode != 0xFF) {
            event->script->run(event);
        }
    }
    if (event->step >= 3 && Sce_skip_check()) {
        MojiTaskKill();
        func_80063BA8();
        Cd_xa_control(0, 1, 0);
        Sound_effect_off_all();
        event->step = 10;
        event->timer = 0;
        func_80106098();
    }
#undef event
#undef MESSAGE_SHOWN
}

extern u8 *D_80138038[];
s32 Sce_flag_off(s32);
s32 Sce_flag_test(s32);

// Each time scenario flag 0x606 is raised, clear it and send the other object to its next step.
void func_8010573C(u8 *work) {
    u8 *other = D_80138038[0];

    switch (M2C_FIELD(work, s8 *, 2)) {
    case 0:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 1;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 0;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 2;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 3;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 4:
        break;
    }
}

extern u8 *D_8013803C;

/* Waits for the script flags and moves the partner through its steps. */
void func_8010582C(u8 *work) {
    u8 *partner = D_8013803C;
    void func_80105E2C();
    void func_80106074();
    void Sce_flag_on();

    switch (*(s8 *)(work + 2)) {
    case 0:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x61A)) {
            func_80105E2C(1);
            func_80106074(1);
            Sce_flag_on(0x61D);
        }
        break;
    }
}

extern u8 *D_80138040;

/* Directs the second partner of the scene by flag 0x608 and two waits, until flag 0x61B sends it back to rest. */
void func_80105944(u8 *work) {
    u8 *partner = D_80138040;

    switch (*(s8 *)(work + 2)) {
    case 0:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            *(s16 *)(work + 8) = 0x3C;
            work[2]++;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 8) == 0) {
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            *(s16 *)(work + 8) = 0xF0;
            work[2]++;
        }
        break;
    case 4:
        if (--*(s16 *)(work + 8) == 0) {
            partner[9] = 3;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        } else if (Sce_flag_test(0x60E)) {
            work[2]++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x61B)) {
            partner[9] = 0;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 6:
        break;
    }
}

extern u8 *D_80138044;

/* Directs the third partner of the scene by flag 0x609, then ends its part when flag 0x61C is raised. */
void func_80105AA8(u8 *work) {
    u8 *partner = D_80138044;
    void func_80105E2C();
    void func_80106074();
    void Sce_flag_on();

    switch (*(s8 *)(work + 2)) {
    case 0:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            *(s16 *)(work + 8) = 0x1E;
            work[2]++;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 8) == 0) {
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
    case 4:
        if (Sce_flag_test(0x61C)) {
            func_80105E2C(3);
            func_80106074(3);
            Sce_flag_on(0x61E);
        }
        break;
    }
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105BF0(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_st03_model_set.h"
extern u8 *Scene_actors[];
extern u32 D_8012F454;
extern St03ModelSet D_80130668[];
extern u8 *D_80138038[];

/* Loads every model of a set, records its pointer and marks its slot bit. */
void func_80105C18(s8 set) {
    St03ModelSet *models;
    s16 i;
    s32 id;
    u8 *model;

    models = &D_80130668[set];
    D_8012F454 = 0;
    for (i = 0; i < models->count; i++) {
        id = models->entries[i].id;
        Sce_actor_spawn(&models->entries[i]);
        model = D_80138038[id] = Scene_actors[id];
        model[6] &= 0xDF;
        D_8012F454 |= 0x80000000 >> id;
    }
}

extern u32 D_8012F454;
extern u8 *D_80138038[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80105D08(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8012F454 != 0; i++) {
        if (D_8012F454 & (0x80000000 >> i)) {
            obj = D_80138038[i];
            kind = Obj_class_from_id(obj[1]);
            switch (kind) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            D_8012F454 &= ~(0x80000000 >> i);
        }
    }
}

/* Runs the start routine of slot n when its bit is set in the waiting mask, then clears that bit. */
extern M2C_UNK func_80105E2C(n) s8 n; {
    u8 *entry;

    if (D_8012F454 & (0x80000000U >> n)) {
        entry = D_80138038[n];
        switch (((s32 (*)(u8))Obj_class_from_id)(entry[1])) {
        case 0x20:
            entry[8] = 2;
            (*(void (****)())0x1F800058)[entry[2]][entry[4]](entry);
            break;
        case 0x60:
            entry[8] = 2;
            (*(void (***)())0x1F800060)[entry[2]](entry);
            break;
        }
        D_8012F454 &= ~(0x80000000U >> n);
    }
}

/* Runs the start routine of slot n when its bit is set in the waiting mask, then clears that bit. */
void func_80105F2C(n) s8 n; {
    u8 *entry;

    if (D_8012F454 & (0x80000000U >> n)) {
        entry = D_80138038[n];
        switch (((s32 (*)(u8))Obj_class_from_id)(entry[1])) {
        case 0x20:
            entry[8] = 2;
            (*(void (****)())0x1F800058)[entry[2]][entry[4]](entry);
            break;
        case 0x60:
            entry[8] = 2;
            (*(void (***)())0x1F800060)[entry[2]](entry);
            break;
        }
        D_8012F454 &= ~(0x80000000U >> n);
    }
}

extern s32 D_80130638[];
/* Starts task slot arg0 on routine arg1. */
void func_8010602C(u8 arg0, u8 arg1) {
    StageTaskSlot *slot = &D_80137E18[arg0];

    slot->flags = 1;
    slot->pad01[1] = 0;
    slot->pad01[2] = 0;
    slot->run = *(void **)&D_80130638[arg1];
}

void func_80106074(s32 arg0) {
    D_80137E18[arg0 & 0xFF].flags = 0;
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Clears the task slots and numbers them. */
void func_80106098(void) {
    s32 i = 0;
    StageTaskSlot *slot = D_80137E18;

    for (; i < 8; i++) {
        slot->flags = 0;
        slot->pad01[0] = i;
        slot->pad01[1] = 0;
        slot->pad01[2] = 0;
        slot++;
    }
    do { slot->flags = 0; } while (0);
}

RODATA_FILE(01);
#include "stage_scene_camera_801060d4.h"

/* Event: moves the player to a fixed spot, sets the camera behind it, runs three messages and asks for the next area. */
void func_801060D4(u8 *event) {
#define MESSAGE_SHOWN (*(s32 *)Moji_flag & 0x8000000)
    extern u8 D_800BC730[];
    extern s16 Player_heading;
    extern s32 Player_pos_fixed;
    extern s32 D_800B51D0;
    extern s32 D_800B51D4;
    extern s8 D_80137E78;
    s32 func_80042238();
    void Sce_flag_on(s32);
    s32 rsin(s32);
    s32 rcos(s32);
    SceneCamera_801060D4 *camera = (SceneCamera_801060D4 *)D_800BC730;
    u16 angle;

    switch (event[4]) {
    case 0:
        Sce_flag_on(0x7E0);
        event[4]++;
        break;
    case 1:
        if (func_80042238(&Player_work)) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_x = 0x400;
            Player_place_y = -1;
            Player_place_z = 0x1D1F;
            Player_place_x_fixed = 0x4000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x1D1F0000;
            Player_place_rot_x = 0;
            Player_place_heading = 0;
            Player_place_rot_z = 0;
            Player_place_anim = 0;
            Player_status_flag |= 0x10;
            Sce_camera_start(0, 0, 0);
            angle = Player_heading;
            angle += 0x800;
            angle &= 0xFFF;
            camera->turn = (Player_heading + 0x800) << 16;
            camera->x = Player_place_x_fixed - rsin(angle) * 0x3840;
            camera->z = Player_place_z_fixed - rcos(angle) * 0x3840;
            camera->y = Player_place_y_fixed - 0x2BC0000;
            camera->tilt = 0x800000;
            camera->distance = 0x2000000;
            event[4]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            event[4]++;
        }
        break;
    case 3:
        MojiTaskExec2(0, 0x2F);
        event[4]++;
        break;
    case 4:
        if (!MESSAGE_SHOWN) {
            MojiTaskExec2(0, 0x31);
            event[4]++;
        }
        break;
    case 5:
        if (!MESSAGE_SHOWN) {
            func_80042314(&Player_work);
            D_80137E78 = rand() % 24;
            event[4]++;
        }
        break;
    case 6:
        angle = ((Facing_801060D4 *)&Player_heading)->angle;
        angle += 0x800;
        angle &= 0xFFF;
        camera->turn = (((Facing_801060D4 *)&Player_heading)->angle + 0x800) << 16;
        camera->x = Player_pos_fixed - rsin(angle) * 0x3840;
        camera->z = D_800B51D4 - rcos(angle) * 0x3840;
        camera->y = D_800B51D0 - 0x2BC0000;
        break;
    case 7:
        if (func_80042238(&Player_work)) {
            MojiTaskExec2(0, 0x35);
            event[4]++;
        }
        break;
    case 8:
        if (!MESSAGE_SHOWN) {
            Area_change_state = 1;
            Area_change_stage_no = 8;
            Area_change_area_no = 2;
            Area_change_pos = -0x21;
            Area_change_pos_y = -0x41;
            Area_change_pos_z = 0x20F;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xA;
            Area_change_fade_in = 2;
            event[4]++;
        }
        break;
    case 9:
        if (((Request_801060D4 *)&Area_change_state)->mode == 2) {
            ((Request_801060D4 *)&Area_change_state)->mode++;
            Sce_flag_off(0x7E0);
            Sce_flag_off(0x208);
            func_80042314(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            event[0] = 0;
        }
        break;
    }
#undef MESSAGE_SHOWN
}

void func_80106514(EVE_WORK *evp) {
}

void func_8010651C(EVE_WORK *evp) {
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

void func_80106524(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Fades out, waits, loads the next fade settings and ends. */
void Scene52_main(u8 *actor) {
    switch (actor[4]) {
    case 0:
        Screen_fade_start(0xA);
        actor[4]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            actor[4]++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 0xF;
        Area_change_area_no = 1;
        Area_change_pos = -0x40;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0xD0;
        Area_change_heading = 0x400;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        actor[0] = 0;
        break;
    }
}

M2C_UNK Sce_cue_next();
/* Waits for the message to close, then moves on. */
void func_80106670(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 0) {
        MojiTaskExec2(0, 0x78);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start((M2C_UNK)9);
        actor[0xA] = 0;
        Sce_cue_next();
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();
extern s16 Screen_fade_state;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;
extern M2C_UNK D_80130774;
extern M2C_UNK D_80130788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801066D4(void *arg0) {
    if (Screen_fade_state == 0) {
        Sce_actor_spawn(&D_80130774);
        Player_place_x = -0x100;
        Player_place_y = -1;
        Player_place_z = 0xB00;
        Player_place_x_fixed = 0xFF000000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x0B000000;
        Player_place_heading = 0x200;
        M2C_FIELD(arg0, s8 *, 7) = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_80130788;
        Screen_fade_start(1);
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801067A0(void *arg0) {
    if (Screen_fade_state == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801067D0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        MojiTaskExec2(0, 0x79);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 8;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3D) {
        Sce_cue_next();
    }
}

/* Ends the scene after a delay, once no message is up. */
void func_80106840(u8 *actor) {
    if (!(*(s32 *)Moji_flag & 0x08000000) && *(s32 *)(actor + 0x10) >= 0xB6) {
        Screen_fade_start(9);
        actor[0xA] = 0;
        Sce_cue_next();
    }
}

void func_8010689C(EVE_WORK *evp) {
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_off(M2C_UNK);
extern M2C_UNK D_801307FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801068A4(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801307FC;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 5);
    Sce_flag_off(0x246);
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

s32 func_801068F4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Runs the close-up scene: holds the player still, fades in, shows it until a button or its end, then fades back to play. */
void Scene58_main(u8 *work) {
    u8 *player = (u8 *)&Player_work;
    s32 Sce_skip_check();
    s32 func_801068F4();
    void Sce_karma_add();
    s32 func_80053AA4();

    switch (work[4]) {
    case 0:
        func_801068A4(work);
        work[4]++;
        break;
    case 1:
        if (func_80042238((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            player[0x448] = 0x30;
            work[4]++;
            Screen_fade_start(1);
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            work[4]++;
        }
        break;
    case 3:
        if (work[8] == 0xFF) {
            work[4]++;
        } else if (Sce_skip_check() != 0 && work[0xA] == 1 && Screen_fade_state == 0) {
            func_80053AA4(0);
            Screen_fade_start(9);
            work[4]++;
        } else {
            func_801068F4(work);
            if (work[7] != 0) {
                Sce_camera_move();
            }
            Sce_cue_update();
        }
        break;
    case 4:
        if (Screen_fade_state == 0) {
            Screen_fade_start(1);
            Camera_mode = 1;
            Camera_reset();
            work[4]++;
            Actor_free(*(void **)(work + 0x24));
            Obj_work_flag_change(0x56, 0xA);
            Sce_karma_add(0xF);
            Camera_reset();
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            func_80042314(&Player_work);
            work[0] = 0;
        }
        break;
    }
}

extern u8 D_801309B4[];
extern u8 D_801309BC[];
extern s8 Game_story_phase;
extern s32 Sce_area_step;
void Sce_exit_lock_set_list(u8 *, u8 *);
void func_80107DB4(void);

/* Draws the room's picture and the extra one its flags ask for. */
void func_80106B28(void) {
    u8 *script = D_801309B4;
    s8 *room = &Game_story_phase;

    Sce_exit_lock_set_list(script, D_801309BC + *room * 8);
    if (*room == 0) {
        if (Sce_flag_test(1) != 0) {
            Sce_exit_lock_set_list(script, D_801309BC + 0x68);
        } else if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(script, D_801309BC + 0x60);
        }
    }
    if ((u8)(*(u8 *)&Game_story_phase - 9) < 2 && Game_area_no == 0) {
        func_80107DB4();
    }
    Sce_area_step = 0;
}

extern u8 Sce_area_work[];
extern s32 *D_80130930[];
extern void (*D_80130970[])(void *);
extern void Sce_flag_on(s32);

// Run the room's entry handler, then the per-area handler once flag 0x1FF is set.
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        if (Game_story_phase != 0xB) {
            D_80130970[Game_area_no](Sce_area_work);
        } else {
            Sce_flag_on(0x1FF);
        }
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_80130930[Game_story_phase];
        ((void (*)(void *)) row[Game_area_no])(Sce_area_work);
    }
}

extern u8 flag80106CCC[] asm("Scene_step");
extern M2C_UNK sound80106CCC(M2C_UNK) asm("Sce_event_start");
extern M2C_UNK func_80105E2C(M2C_UNK);
extern s32 func_80107D68(void);
extern u8 D_80130A24[];

// Pick the room's opening state from the event flags.
void func_80106CCC(u8 *actor) {
    switch (actor[4]) {
    case 0:
        if (!(func_80107D68() & 0xFF)) {
            if (Sce_flag_test(0x208)) {
                sound80106CCC(0x50);
            } else if (Sce_flag_test(2)) {
                func_80105C18(2);
                if (Sce_flag_test(1)) {
                    func_80105E2C(1);
                    func_80105E2C(2);
                } else {
                    func_801016F0();
                    actor[4] = 1;
                    break;
                }
            } else {
                if (!Sce_flag_test(5)) {
                    goto clear;
                }
                func_80105C18(1);
            }
        }
        actor[4] = 0xFF;
        break;
    clear:
        sound80106CCC(0xC);
        flag80106CCC[0] = 0;
        actor[4] = 0xFF;
        break;
    case 1:
        if (Sce_flag_test(0x641) || Sce_flag_test(0x642)) {
            sound80106CCC(5);
            Sce_flag_on(1);
            Sce_exit_lock_set_list(D_801309B4, D_80130A24);
            actor[4] = 0xFF;
            func_80105E2C(1);
            func_80105E2C(2);
        }
        break;
    case 2:
        break;
    }
}

/* Runs the area's story event from its arrival to its end. */
void func_80106E38(u8 *work) {
    extern u8 Scene_step;
    extern u8 D_801309B4[];
    extern u8 D_80130A2C[];
    extern u8 D_80130A34[];
    extern M2C_UNK D_80130A3C;
    s32 func_80048C60(M2C_UNK *);
    void Sce_event_start(s32);
    void Sce_exit_lock_set_list(u8 *, u8 *);
    void func_80107CEC(void);
    void Sce_flag_on(s32);

    switch (work[4]) {
    case 0:
        Map_block_model_set(func_80048C60(&D_80130A3C), 0xB0E00);
        if (Sce_flag_test(0x59) != 0) {
            work[4] = 5;
        } else if (Sce_flag_test(9) != 0) {
            work[4] = 3;
        } else {
            Sce_event_start(0xE);
            Sce_exit_lock_set_list(D_801309B4, D_80130A2C);
            Scene_step = 1;
            func_80107CEC();
            work[4]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x611) != 0) {
            Sce_event_start(0xE);
            Scene_step = 2;
            work[4]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x620) != 0) {
            Sce_flag_on(0x621);
            Sce_event_start(6);
            work[4]++;
        }
        break;
    case 3:
        Sce_exit_lock_set_list(D_801309B4, D_80130A2C);
        work[4]++;
        break;
    case 4:
        if (Sce_flag_test(0x660) != 0) {
            Sce_flag_on(0x59);
            Sce_event_start(7);
            work[4]++;
        }
        break;
    case 5:
        func_80105C18(6);
        Sce_exit_lock_set_list(D_801309B4, D_80130A34);
        work[4] = 0xFF;
        break;
    case 0xFF:
        break;
    }
}

void func_80107010(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(7);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();
extern M2C_UNK D_80130984;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107054(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(8);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(3);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801070D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(7);
        func_80105C18(24);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010711C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(9);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(7);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107198(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(11);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(9);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(7);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107258(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(11);
        evp->x4 = 0xFF;
    }
}

void func_8010729C(EVE_WORK *evp) {
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801072A4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(10);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(8);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107320(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(12);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107364(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(10);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(8);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801073E0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(12);
        func_80105C18(25);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010742C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0xD);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801074A8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(14);
        func_80105C18(25);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801074F4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0xD);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107570(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(14);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801075B4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0xF);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            func_80105E2C(5);
            func_80105E2C(6);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107660(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(16);
        evp->x4 = 0xFF;
    }
}

void func_801076A4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(26);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801076E8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0x11);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            func_80105E2C(5);
            func_80105E2C(6);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107794(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(18);
        evp->x4 = 0xFF;
    }
}

void func_801077D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(26);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010781C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0x13);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            func_80105E2C(5);
            func_80105E2C(6);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801078C8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(20);
        evp->x4 = 0xFF;
    }
}

void func_8010790C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(27);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_80105E2C(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107950(void *arg0) {
    M2C_UNK var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_80105C18(0x15);
        if (Sce_flag_test(0x234) != 0) {
            func_80105E2C(5);
            var_a0 = 7;
        } else {
            func_80105E2C(4);
            var_a0 = 6;
        }
        func_80105E2C(var_a0);
        Sce_flag_on(0x6F);
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

typedef struct {
    u8 bytes[0x14];
} Placement_801079D0;

/* Stage event that decides, from the story flags, which visitors to place in the area
 * and then waits for their scene to end. Returns 0 when the event is over. */
s32 func_801079D0(void *arg) {
    extern Placement_801079D0 D_8013776C[], D_80137780[], D_801377D0[];
    extern Placement_801079D0 D_8013232C[], D_8013098C[];
    extern u8 D_800C1B88;
    u8 *Sce_actor_spawn_unslotted(void *);
    void Sce_flag_pick_2E0(s32);
    void Sce_karma_add(s32);
    M2C_UNK Sce_event_start();
    u8 *event = arg;
    u8 *first;

    switch (event[4]) {
    case 0:
        if (Sce_flag_test(0x200)) {
            break;
        }
        if (Sce_flag_test(0x204) && !Sce_flag_test(0x206)) {
            Sce_actor_spawn_unslotted(D_8013776C);
            Sce_actor_spawn_unslotted(&D_80137780[*(u16 *)0x1F800002 & 3]);
            Sce_actor_spawn_unslotted(&D_801377D0[(*(u16 *)0x1F800002 & 0x30) >> 4]);
            func_80105C18(0x16);
            Sce_flag_on(0x7E0);
            event[4] = 0xFE;
            return 1;
        }
        if (Sce_flag_test(0x212) && !Sce_flag_test(0x213)) {
            first = Sce_actor_spawn_unslotted(&D_8013232C[0]);
            *(u8 **)(first + 0xB8) = Sce_actor_spawn_unslotted(&D_8013232C[1]);
            func_80105C18(0x17);
            Sce_flag_on(0x235);
            Sce_flag_on(0x7E0);
            event[4] = 0xA;
            return 1;
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211)) {
            Sce_actor_spawn_unslotted(&D_8013098C[0]);
            if (Sce_flag_test(0x20D)) {
                Sce_actor_spawn_unslotted(&D_8013098C[1]);
            }
            event[4] = 0xFF;
            break;
        }
        if (Sce_flag_test(0x246) && !Sce_flag_test(0x200) && Game_story_phase < 11) {
            Sce_event_start(0x58);
            return 1;
        }
        break;
    case 0xFE:
        return 1;
    case 0xA:
        if (Sce_flag_test(0x679)) {
            if (*(s32 *)Moji_flag & 0x8000000) {
                return 1;
            }
            if ((*(s32 *)Moji_flag & 0xFF) == 0) {
                Sce_flag_off(0x7E0);
                Sce_flag_off(0x235);
                Sce_flag_on(0x24A);
                Sce_flag_on(0x213);
                Sce_flag_on(0x214);
                Sce_flag_pick_2E0(0x2E4);
                Sce_karma_add(6);
                D_800C1B88 = 1;
            } else {
                Sce_flag_off(0x679);
                return 1;
            }
        } else {
            if (!Sce_flag_test(0x213)) {
                return 1;
            }
            Sce_event_start(0x52);
        }
        event[4] = 0xFE;
        return 1;
    case 0xFF:
        Sce_flag_on(0x1FF);
        break;
    }
    event[4] = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80107CC8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

void *Actor_alloc();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107CEC(void) {
    s8 temp_v0;
    s8 var_s0;
    void *temp_v0_2;

    var_s0 = 0;
    do {
        temp_v0_2 = Actor_alloc();
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, s8 *, 0) = 1;
            M2C_FIELD(temp_v0_2, s8 *, 2) = 0x32;
            M2C_FIELD(temp_v0_2, s8 *, 4) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 3) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 0xC) = var_s0;
        }
        temp_v0 = var_s0 + 1;
        var_s0 = temp_v0;
    } while (temp_v0 < 2);
}

/* Once the event flag is set, spawns the follow-up effect. */
s32 func_80107D68(void) {
    u8 *effect;

    if (Sce_flag_test(0x200)) {
        effect = Small_obj_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x32;
        }
        return 1;
    }
    return 0;
}

#include "stage_home_vec.h"

/* Looks up the model for a stored vector and hands it on. */
void func_80107DB4(void) {
    extern HomeShortVec D_801002E0;
    void Map_block_model_set(s32, s32);
    HomeShortVec v = D_801002E0;

    Map_block_model_set(func_80048C60((M2C_UNK *)&v), 0x80100000);
}

void Npc_main(u8 *work);
s32 rand(void);
void Obj_anim_set(void *, s32, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec_80107E08;
typedef struct { s32 x, y, z, pad; } Fixed_80107E08;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad04[4];
    u16 color;
    u8 pad0A[2];
    Vec_80107E08 shadowPos;
    s32 shadow;
} Work_80107E08;
typedef struct {
    u8 flags;
    u8 layer;
    u8 pad02[6];
    u8 routine;
    u8 pad09[0xB];
    Vec_80107E08 pos;
    Fixed_80107E08 fixed;
    Vec_80107E08 prevPos;
    Fixed_80107E08 prevFixed;
    u8 pad44[0x10];
    Vec_80107E08 rot;
    Vec_80107E08 prevRot;
    u8 pad64[0x48];
    u8 action;
    u8 prevAction;
    u8 padAE[0xB0];
    s16 tint;
    u8 pad160[0x1E8];
    Work_80107E08 work;
} Actor_80107E08;

/* Frame update: keeps last frame's position, runs the routine, starts or advances the action, then draws the model and its shadow. */
void Actor00_main(void *arg) {
    extern s8 Game_stage_no;
    extern void (*Actor00_mode_tbl[])();
    Actor_80107E08 *actor = arg;
    Work_80107E08 *work;

    if (*(u16 *)&Game_stage_no == 5) {
        ((void (*)())Npc_main)(arg);
    } else {
        actor->prevAction = actor->action;
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        actor->tint = 0x4210;
        actor->work.random = rand();
        Actor00_mode_tbl[actor->routine](actor);
        work = &actor->work;
        if (actor->prevAction != actor->action) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        } else {
            ((void (*)(void *))Obj_anim_step)(actor);
        }
        if ((actor->flags & 2) && !(work->flags & 0x20)) {
            ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        }
        if ((actor->flags & 1) && (work->flags & 2)) {
            work->shadowPos = actor->pos;
            work->shadowPos.y -= 0x28;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&work->shadowPos, 0x28, 0, 0x8000, actor->layer, &work->shadow, work->color | 0x4000000, 0x800000, 0x80);
        }
        work->shadow = 0;
    }
}

#include "stage_st03_carry.h"

extern u8 **Actor_param_tbl;
void Obj_model_set(s32, s32);
void Obj_anim_set(void *, s32, s32);
UpdateActor *Shot_alloc(void);
s32 func_80048E6C(u8 *);

/* Sets up the enemy according to its spawn variant, with its carried object. */
void Actor00_init(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);
    s32 y;
    s32 health;

    actor->flags |= 2;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        actor->rot.x = 0;
        actor->rot.z = 0;
        actor->rot.y = (((u8 *)actor)[0xC] << 9) & 0xE00;
    }
    ((u8 *)actor)[0xC] &= 0xF0;
    *(s32 *)(((u8 *)actor) + 0x64) = 0;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(((u8 *)actor) + 0x158) = 0x2000200;
    *(s32 *)(((u8 *)actor) + 0x15C) = 0x200;
    state->flags = 0xE;
    *(s32 *)(((u8 *)actor) + 0x34C) = 0;
    *(s32 *)(((u8 *)actor) + 0x350) = 0;
    *(s32 *)(((u8 *)actor) + 0x35C) = 0;
    *(s32 *)(((u8 *)actor) + 0x360) = 0;
    Sight_probe_init(((u8 *)actor) + 0x36C, 0, -0x60);
    *(s32 *)(((u8 *)actor) + 0x37C) = 0x7FFFFFFF;
    health = Actor_param_tbl[((u8 *)actor)[2]][8];
    *(s32 *)(((u8 *)actor) + 0x78) = 0;
    *(s16 *)(((u8 *)actor) + 0x6E) = health;
    *(s16 *)(((u8 *)actor) + 0xB0) = health;
    *(s16 *)(((u8 *)actor) + 0xB2) = health;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        y = func_80048E6C(((u8 *)actor));
        actor->pos.y = y;
        actor->fixed.y = y << 16;
    }
    actor->routine = 1;
    switch (((u8 *)actor)[3] & 0xF0) {
    case 0:
        actor->step = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 0x10:
        actor->step = 0xE;
        Obj_anim_set(actor, 1, 0);
        break;
    case 0x20:
        actor->step = 0xD;
        Obj_anim_set(actor, 0xC, 0);
        break;
    case 0x30:
        actor->step = 0x10;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        Obj_anim_set(actor, 0xA, 0);
        break;
    case 0x40:
        actor->step = 0xF;
        ((u8 *)actor)[0xD] = 0;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        Obj_anim_set(actor, 0, 0);
        break;
    case 0x50:
        actor->step = 0xB;
        Obj_anim_set(actor, 0x25, 0);
        break;
    }
    ((u8 *)actor)[3] &= 0xF;
    *(u16 *)(((u8 *)actor) + 0xA) = 0;
    if (*(s8 *)(((u8 *)actor) + 0xC) != 0) {
        state->child = Shot_alloc();
        if (state->child != 0) {
            state->child->flags = 1;
            state->child->kind = 6;
            ((u8 *)state->child)[3] = 0x80;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            state->child->routine = 4;
            *(s32 *)((u8 *)state->child + 0x9C) = 0x20;
            *(s32 *)((u8 *)state->child + 0xA0) = 0x10;
        }
    }
    actor->x15E = 0x4210;
}

RODATA_WORDS(D_801002E0, "0x0000FF00, 0x00001B00");
s32 func_8010A608();
s32 func_8010A508();

typedef struct { s16 x, y, z, pad; } Vec16_80105694;
typedef struct { s32 x, y, z, pad; } Vec32_80105694;

typedef struct {
    u8 pad0[0x14];
    Vec16_80105694 pos;
    Vec32_80105694 fixed;
} Carried_80105694;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 wait;
    u8 padC[0x2C];
    Carried_80105694 *carried;
} Work_80105694;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    s8 holding, repeat;
    u8 padE[6];
    Vec16_80105694 pos;
    u8 pad1C[0x4A];
    s16 stun;
    u8 pad68[6];
    s16 life;
    u8 pad70[0x348 - 0x70];
    Work_80105694 work;
} Actor_80105694;

/* Runs the actor's current routine and picks the next one when it is
   finished. A carried object is kept just above the actor. */
void Actor00_play(void *arg) {
    extern void (*Actor00_act_tbl[])();
    Actor_80105694 *actor = arg;
    Work_80105694 *work = &actor->work;

    if (work->flags & 4) {
        ((void (*)(void *))func_8010A608)(actor);
    }
    Actor00_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 8:
            ((void (*)(void *))Actor_free)(actor);
            break;
        case 5:
        case 6:
        case 7:
            if (actor->kind < 2 && actor->holding == 0) {
                actor->routine = 3;
            } else {
                actor->routine = 2;
            }
            break;
        case 9:
        case 10:
        case 11:
            if (actor->life > 0) {
                actor->stun = 0x80;
                actor->routine = 5;
            } else {
                work->flags &= ~4;
                actor->routine = 8;
            }
            break;
        case 13:
        case 14:
            if (actor->repeat != 0) {
                actor->repeat--;
                break;
            }
        default:
            if (work->flags & 0x10) {
                if (actor->kind < 2 && actor->holding == 0) {
                    actor->routine = 3;
                } else {
                    actor->routine = 2;
                }
            } else if (actor->kind & 1) {
                actor->routine = 0;
            } else {
                actor->routine = 1;
                ((void (*)(void *))func_8010A508)(actor);
            }
            break;
        }
        actor->stage = 0;
        work->flags &= ~1;
    }
    if (actor->holding != 0) {
        work->carried->pos.x = actor->pos.x;
        work->carried->pos.y = actor->pos.y - 0x64;
        work->carried->pos.z = actor->pos.z;
        work->carried->fixed.x = work->carried->pos.x << 16;
        work->carried->fixed.y = work->carried->pos.y << 16;
        work->carried->fixed.z = work->carried->pos.z << 16;
    }
    if (work->wait != 0) {
        work->wait--;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor00_free(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x380), s8 *, 8) = 0;
    }
    Actor_free(arg0);
}

void Obj_move_by_heading(void *, s32, s32, s32);
u8 *Effect_alloc(void);
void func_80047148(void *, void *);
s32 func_8004B414(void *);

/* Bursts into pieces, then bounces and flickers until gone. */
void Actor00_act8(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *piece;
    s16 i;
    u16 *src;
    s32 t;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x34C) = 0x40;
        *(s16 *)(actor + 0x4E) = 0x40;
        *(u16 *)(actor + 0x348) &= 0xFFFD;
        *(s16 *)(actor + 0x34E) = 0;
        actor[0xC] = 0;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4C) = 0x30;
        for (i = 0; i < 6; i++) {
            piece = Effect_alloc();
            if (piece == 0) {
                break;
            }
            piece[0] = 3;
            piece[2] = 0x83;
            src = (u16 *)(actor + i * 8 + 0x180);
            *(u16 *)(piece + 0x1C) = src[0];
            *(u16 *)(piece + 0x1E) = src[1];
            *(u16 *)(piece + 0x20) = src[2];
        }
        ((s8 *)actor)[0xFB] = -1;
        ((s8 *)actor)[0x103] = -1;
        ((s8 *)actor)[0x107] = -1;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        func_80047148(actor, actor + 0x180);
    case 1:
        t = *(u16 *)(state + 4) - 1;
        *(u16 *)(state + 4) = t;
        if ((s16)t <= 0) {
            actor[0xA] = 2;
        } else {
            *(s16 *)(actor + 0x46) = (*(u16 *)(actor + 0x4C) - t) * 2;
        }
    case 2:
        actor[0] |= 2;
        *(u16 *)(state + 6) = (*(u16 *)(state + 6) + 1) & 3;
        if (*(s16 *)(actor + 0x6E) <= 0 && *(u16 *)(state + 6) == 0) {
            actor[0] &= 0xFD;
        }
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46) << 4, 0);
        *(u16 *)(actor + 0x16) -= 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (func_8004B414(actor) & 0x1000) {
            if (++actor[0xB] == 3) {
                *(s16 *)(state + 4) = 0x16;
                actor[0xA] = 3;
            } else {
                actor[0xA] = 1;
                actor[0] |= 2;
                *(s16 *)(actor + 0x4C) >>= 1;
                *(s16 *)(actor + 0x4E) >>= 1;
                *(s16 *)(state + 4) = *(s16 *)(actor + 0x4E);
            }
        }
        *(u16 *)(actor + 0x16) += 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        break;
    case 3:
        actor[0] ^= 2;
        if (--*(s16 *)(actor + 0x34C) < 0) {
            *(u16 *)(actor + 0x348) |= 1;
        }
        break;
    }
}

#include "stage_st03_part_actor.h"

/* Waits two seconds, then raises the done flag. */
void Actor00_act0(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0x78;
        actor->phase = 1;
        actor->action = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_walker.h"

/* Walks along a turning path until the timer runs out. */
void Actor00_act1(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.timer = 0x5A;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
            Obj_move_by_heading(actor, 0x30, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

/* Walks straight ahead until the timer runs out. */
void Actor00_act14(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 0xA;
        actor->state.timer = 0xF;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            Obj_move_by_heading(actor, 0x80, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

extern struct PL_WORK2 Player_work;
s16 Vec_turn_step(void *, void *, s16, s16);
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);

/* Prowls while turning toward the player and starts an attack when lined up. */
void Actor00_act2(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 8;
        actor->turn = 0x10;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
            actor->action = 9;
        } else {
            actor->state.range = 0x8000;
            actor->action = 2;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
        } else if (Vec_facing_away_check_fixed(&player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400)) {
            actor->turn = 0x80;
            actor->step = 5;
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
        } else {
            delta = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
            if ((delta >= 0 ? delta < 0x10 : -delta < 0x10) && actor->x80 < state->range) {
                if (actor->xC != 0) {
                    actor->step = 6;
                } else {
                    actor->step = 7;
                }
                *(u16 *)&actor->phase = 0;
                actor->action = actor->prevAction;
            } else {
                actor->rot.y = (actor->rot.y + delta) & 0xFFF;
                Obj_move_by_heading(actor, actor->forward << 4, 0, 0);
                st03WalkGround(actor);
            }
        }
        break;
    }
}

/* Runs toward the player, attacking when lined up and in range. */
void Actor00_act3(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;
    s32 hit;
    s32 y;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 0xC;
        actor->turn = 0x18;
        actor->action = 9;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
        } else {
            actor->state.range = 0x8000;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
            break;
        }
        delta = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
        if ((s16)__builtin_abs(delta) < 0x10 && actor->x80 < state->range) {
            if (actor->xC != 0) {
                actor->step = 6;
            } else {
                actor->step = 7;
            }
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
            break;
        }
        actor->rot.y = (actor->rot.y + Vec_turn_step(&player->pos, &actor->pos, actor->rot.y, (s16)actor->turn)) & 0xFFF;
        Obj_move_by_heading(actor, actor->forward << 4, 0, 0);
        hit = func_8004B414(actor);
        y = func_80048E6C((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = y << 16;
        if (actor->pos.y - actor->prevPos.y > 0x10) {
            actor->step = 0xC;
            *(u16 *)&actor->phase = 0;
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        } else if (hit & 0xF00) {
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
        } else if (!(state->pad2 & 0x1FF)) {
            actor->step = 0xA;
            *(u16 *)&actor->phase = 0;
        }
        break;
    }
}

/* Keeps turning until the part timer runs out, then raises the done flag. */
void Actor00_act4(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->angle = (actor->angle + actor->turn) & 0xFFF;
        }
        break;
    }
}

extern M2C_UNK Player_pos;

/* Turns toward or away from a fixed point until aligned. */
void Actor00_act5(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x348);
    s16 delta;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (actor[3] < 2 && *(s8 *)(actor + 0xC) == 0) {
            delta = Vec_turn_step(&Player_pos, actor + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        } else {
            delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        }
        if (delta == 0) {
            *state |= 1;
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
        }
        break;
    }
}

/* Winds up, launches the child part, then raises the done flag. */
void Actor00_act6(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xF;
        actor->action = 0x30;
        actor->phase = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->child->routine = 0;
            state->child->angle = actor->angle;
            state->child->x9C = 0x20;
            state->child->xA0 = 0x10;
            actor->xC = 0;
            state->timer = 8;
            actor->phase = 2;
    case 2:
            if (--state->timer < 0) {
                state->flags |= 1;
            }
        }
        break;
    }
}

typedef struct { s16 x, y, z, w; } Vec16_801065F8;
typedef struct { s32 x, y, z, w; } Vec32_801065F8;
typedef struct { u8 pad0[0xA]; u8 count; } Move_801065F8;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0xA];
    s32 hit;
} Work_801065F8;
typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_801065F8 pos;
    Vec32_801065F8 pos32;
    Vec16_801065F8 oldPos;
    Vec32_801065F8 oldPos32;
    s16 speedX, speedY;
    u8 pad48[0x64];
    u8 anim;
    u8 padAD[0x348 - 0xAD];
    Work_801065F8 work;
} Actor_801065F8;

/* A leap: crouches, jumps, lands and slides to a stop. A slide that would
   drop the actor over an edge is undone. */
void Actor00_act7(void *arg) {
    Actor_801065F8 *actor = arg;
    Work_801065F8 *work = &actor->work;
    s32 touched;

    if (work->hit & 0x2000000) {
        work->count = 0;
    }
    switch (actor->stage) {
    case 0:
        work->timer = 0xF;
        actor->anim = 0x15;
        actor->stage = 1;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        actor->anim = 0x18;
        actor->speedX = 0xF;
        work->timer = 0xF;
        work->count = (*(Move_801065F8 ***)&Actor_param_tbl)[actor->moveSet]->count;
    case 2:
        work->timer--;
        if (work->hit & 0x2000000) {
            actor->speedX = 0;
        }
        actor->speedY = (8 - work->timer) << 2;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, actor->speedY * 0x10, 0);
        touched = ((s32 (*)(void *))func_8004B414)(actor);
        if (touched) {
            if (touched & 0xF00) {
                actor->speedX = 0;
            }
            if (touched & 0x1000) {
                work->timer = 0xF;
                work->count = 0;
                actor->anim = 0x17;
                actor->stage = 3;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 0x12;
            actor->anim = 0x23;
        } else if (actor->speedX != 0) {
            actor->speedX--;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, 0, 0);
        ((s32 (*)(void *))func_8004B414)(actor);
        actor->pos.y = ((s32 (*)(void *))func_80048E6C)(actor);
        actor->pos32.y = actor->pos.y << 16;
        if (actor->pos.y - actor->oldPos.y > 0x10) {
            actor->pos = actor->oldPos;
            actor->pos32 = actor->oldPos32;
        }
        break;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_leaper.h"

/* Two timed poses before raising the done flags. */
void Actor00_act9(St03Leaper *actor) {
    St03LeapState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xA;
        actor->phase = 1;
        actor->action = 0x20;
        actor->state.x8 = 0;
        actor->x110 = 7;
        actor->state.flags &= 0xFFF7;
    case 1:
        if (--state->timer < 0) {
            state->timer = 0xA;
            actor->action = 8;
            actor->x110 = 6;
        }
    case 2:
        if (--state->timer < 0) {
            state->flags |= 9;
        }
        break;
    }
}

/* Leaps forward in an arc, lands and recovers, blinking while airborne. */
void Actor00_act10(St03Leaper *actor) {
    St03LeapState *state = &actor->state;
    s32 hit;
    s32 t;
    s32 r;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 4;
        actor->phase = 1;
        actor->action = 0x21;
        actor->forward = 0xD;
        actor->rise = -0x18;
        actor->state.flags &= 0xFFF7;
        actor->rot.y &= 0xFFF;
        actor->state.x8 = 0;
        actor->x110 = 7;
        if (actor->xC != 0) {
            actor->state.child->routine = 0;
            actor->state.child->angle = actor->rot.y;
            actor->state.child->x9C = 0x20;
            actor->state.child->xA0 = 0x10;
            actor->xC = 0;
        }
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->phase = 2;
        actor->action = 0x22;
    case 2:
        t = (u16)state->timer - 1;
        r = 4 - t;
        state->timer = t;
        actor->rise = r * 8;
        Obj_move_by_heading(actor, actor->forward << 4, (s16)(r * 8) << 4, 0);
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && state->timer <= 0) {
                state->timer = 0x12;
                actor->phase = 3;
                actor->action = 0x23;
            }
        }
        break;
    case 3:
        if (--actor->state.timer < 0) {
            actor->state.flags |= 1;
            actor->x110 = 6;
            actor->state.flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    state->blink = (state->blink + 1) & 3;
    if (actor->x6E <= 0 && state->blink == 0) {
        actor->flags &= 0xFD;
    }
}

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 reach;
    s32 height;
} Child_80106BBC;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u16 blink;
    u16 count;
    u8 padA[0x38 - 0xA];
    Child_80106BBC *child;
} Leap_80106BBC;

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 phase;
    u8 padB;
    s8 carrying;
    u8 padD[0x44 - 0xD];
    s16 forward;
    s16 rise;
    u8 pad48[0x56 - 0x48];
    u16 angle;
    u8 pad58[0x6E - 0x58];
    s16 grace;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 mode;
    u8 pad111[0x348 - 0x111];
    Leap_80106BBC leap;
} Actor_80106BBC;

#define actor ((Actor_80106BBC *)arg)
/* Leap of an actor that may carry another one: crouch and let go of what it
   carries (0, 1), fly in an arc until it lands (2), then land and get up
   (3, 4). It blinks while its grace timer has run out. */
void Actor00_act11(void *arg) {
    Leap_80106BBC *leap = &actor->leap;
    s32 hit;
    s32 t;
    s32 r;

    switch (actor->phase) {
    case 0:
        leap->timer = 4;
        leap->blink = 0;
        leap->count = 0;
        leap->flags &= 0xFFF7;
        actor->phase = 1;
        actor->action = 0x25;
        actor->forward = -0xB;
        actor->rise = -0x18;
        actor->mode = 7;
        actor->angle &= 0xFFF;
        if (actor->carrying != 0) {
            leap->child->routine = 0;
            leap->child->angle = (actor->angle + 0x800) & 0xFFF;
            leap->child->reach = 0x20;
            leap->child->height = 0x10;
            actor->carrying = 0;
        }
    case 1:
        if (--leap->timer >= 0) {
            if (leap->timer < 2) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward, actor->rise, 0);
                ((s32 (*)(void *))func_8004B414)(actor);
            }
            break;
        }
        leap->timer = 0xB;
        actor->phase = 2;
        actor->action = 0x26;
    case 2:
        t = (u16)leap->timer - 1;
        r = 8 - t;
        leap->timer = t;
        actor->rise = r * 8;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward << 4, (s16)(r * 8) << 4, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && leap->timer <= 0) {
                leap->timer = 0x26;
                actor->phase = 3;
                actor->action = 0x27;
            }
        }
        break;
    case 3:
        if (--leap->timer >= 0) {
            break;
        }
        leap->timer = 0x11;
        actor->phase = 4;
        actor->action = 0x28;
    case 4:
        if (--leap->timer < 0) {
            leap->flags |= 1;
            actor->mode = 6;
            leap->flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    leap->blink = (leap->blink + 1) & 3;
    if (actor->grace <= 0 && leap->blink == 0) {
        actor->flags &= 0xFD;
    }
}
#undef actor

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 speedX;
    s32 speedZ;
} Cargo_80106E54;

typedef struct {
    u16 flags;
    u16 kind;
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x38 - 0xA];
    Cargo_80106E54 *cargo;
} Work_80106E54;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB;
    s8 carrying;
    u8 padD[0x44 - 0xD];
    s16 speedX;
    s16 speedY;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 voice;
    u8 pad111[0x348 - 0x111];
    Work_80106E54 work;
} Actor_80106E54;

/* Jump: crouch, rise, fall until the ground is hit, then land. A carried
   object is thrown behind on a heavy landing. Sets flag 1 when done. */
void Actor00_act12(void *arg) {
    Actor_80106E54 *actor = arg;
    Work_80106E54 *work = &actor->work;
    s32 hit;

    switch (actor->step) {
    case 0:
        work->timer = 5;
        work->count = 0;
        actor->step = 1;
        actor->action = 0x10;
        actor->speedX = 8;
        actor->speedY = -0xE;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        work->timer = 0xE;
        actor->step = 2;
        actor->action = 0x11;
    case 2:
        if (--work->timer < 0) {
            actor->step = 3;
            actor->speedX = 0;
        } else {
            actor->speedY = (7 - work->timer) << 1;
        }
    case 3:
        if (actor->step == 3) {
            work->timer--;
            actor->speedY = (7 - work->timer) << 1;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, actor->speedY * 0x10, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speedX = 0;
            }
            if (hit & 0x1000) {
                if ((work->kind & 0xF) == 0) {
                    work->timer = 0xE;
                    actor->step = 4;
                    actor->action += 3;
                    if (actor->carrying != 0) {
                        work->cargo->state = 0;
                        work->cargo->angle = (actor->angle + 0x800) & 0xFFF;
                        work->cargo->speedX = 0x20;
                        work->cargo->speedZ = 0x10;
                        actor->carrying = 0;
                    }
                    actor->voice = 7;
                } else {
                    work->timer = 7;
                    actor->step = 5;
                    actor->action += 2;
                }
            }
        }
        break;
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->voice = 6;
        work->timer = 0x26;
        actor->step = 5;
        actor->action = 0x28;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

/* Steps through three timed poses, finishing early when interrupted. */
void Actor00_act13(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0x348);
    s16 *timer;

    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x34C) = 0xE;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
        actor[0xAC] = 0xC;
    case 1:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = (flags[1] & 0x1F) + 8;
        actor[0xA] = 2;
        actor[0xAC] = 0xD;
    case 2:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = 7;
        actor[0xA] = 3;
        actor[0xAC] = 0xE;
    case 3:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
    if (flags[0] & 0x10) {
        actor[0xD] = 0;
        flags[0] |= 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor00_act15(u8 *arg0) {
    *arg0 &= 0xFD;
}

// Sinks for eight frames, waits, then rises for eight frames and stops being drawn as solid.
void Actor00_act16(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    switch (actor->padA[0]) {
    case 1:
        actor->padA[0] = 2;
        actor->action = 0x11;
        actor->flags |= 2;
        M2C_FIELD(state, s16 *, 4) = 8;
        M2C_FIELD(state, s16 *, 8) = 0;
        M2C_FIELD(actor, s8 *, 0x10B) = -1;
        M2C_FIELD(actor, s8 *, 0x10F) = -1;
        /* fall through */
    case 2:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 3;
            actor->action = 10;
        } else {
            actor->pos.y -= 4;
        }
        break;
    case 4:
        actor->padA[0] = 5;
        actor->action = 0x11;
        M2C_FIELD(state, s16 *, 4) = 8;
        /* fall through */
    case 5:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 6;
            actor->flags &= ~2;
        } else {
            actor->pos.y += 8;
        }
        break;
    case 0:
    case 3:
        break;
    }
}

/* Spawns a carried object, turns toward the target with it, then throws it. */
void Actor00_act17(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xD] = 0;
        state->child = Shot_alloc();
        if (state->child == 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            break;
        }
        state->child->flags = 1;
        state->child->routine = 4;
        state->child->kind = 6;
        ((u8 *)state->child)[3] = 0x80;
        actor->action = 0x30;
        state->timer = 0xF;
        ((u8 *)actor)[0xA] = 1;
        state->x8 = 0;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        actor->flags |= 2;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            break;
        }
        state->child->routine = 0;
        state->child->turnRate = actor->rot.y;
        *(s32 *)((u8 *)state->child + 0x9C) = 0x18;
        *(s32 *)((u8 *)state->child + 0xA0) = 8;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        ((u8 *)actor)[0xA] = 2;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

#include "stage_st03_part_pose.h"
extern UpdateActor *D_80138094;
extern UpdateActor *D_801380A0[];
extern void Obj_throw_at(void *, void *, s32, s32);

/* Carries the helper actor over to a part, then tears that part off. */
void Actor00_act18(UpdateActor *actor) {
    UpdateActor *helper = D_80138094;
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA] = 1;
        actor->action = 0x30;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        state->timer = 0xF;
        ((u8 *)actor)[0xD] = 0;
        state->x8 = 0;
        actor->flags |= 2;
        helper->step = 5;
        *(u16 *)((u8 *)helper + 0xA) = 0;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &D_801380A0[((s8 *)actor)[0xE]]->pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            helper->pos.x = actor->pos.x;
            helper->pos.y = actor->pos.y - 0x50;
            helper->pos.z = actor->pos.z;
            helper->fixed.x = helper->pos.x << 16;
            helper->fixed.y = helper->pos.y << 16;
            helper->fixed.z = helper->pos.z << 16;
            helper->rot.y = actor->rot.y;
            break;
        }
        ((u8 *)actor)[0xA] = 2;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        helper->step = 2;
        *(u16 *)((u8 *)helper + 0xA) = 0;
        {
            St03PartPose *part = (St03PartPose *)D_801380A0[((s8 *)actor)[0xE]];
            part->saved = part->pose;
        }
        ((St03PartPose *)D_801380A0[((s8 *)actor)[0xE]])->saved.y -= 0x140;
        Obj_throw_at(helper, D_801380A0[((s8 *)actor)[0xE]], 0x18, 0);
        *(u8 *)((u8 *)D_801380A0[((s8 *)D_801380A0[((s8 *)actor)[0xE]])[0xD]] + 0xF) &= 0xBF;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

/* Picks the actor's next turn by chance, from one of two tables of weights that add up to 16. */
s32 func_8010A508(void *arg) {
    extern u8 D_80130A9C[];
    extern u8 D_80130AA4[];
    u8 *actor = arg;
    s16 *work = (s16 *)(actor + 0x348);
    u8 *chance = D_80130AA4;
    s16 sum;
    s16 i;
    s32 roll;

    if (actor[3] & 1) {
        chance = D_80130A9C;
    }
    sum = 0;
    roll = *(u16 *)(actor + 0x34A) & 0xF;
    for (i = 0; i < 6; i++, chance++) {
        sum += *chance;
        if (roll < sum) {
            break;
        }
    }
    switch (i) {
    case 0:
        *(s16 *)(actor + 0x66) = 0;
        break;
    case 1:
        *(s16 *)(actor + 0x66) = 6;
        break;
    case 2:
        *(s16 *)(actor + 0x66) = -6;
        break;
    case 3:
        actor[9] = 4;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0x66) = 0x10;
        work[2] = 0x40;
        break;
    case 4:
        actor[9] = 4;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0x66) = -0x10;
        work[2] = 0x40;
        break;
    default:
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        break;
    }
    return 1;
}

extern ActorVector D_80100384;
s32 Vec_heading(void *, void *);

/* Accumulates hit damage and picks the knockdown or stagger reaction. */
s32 func_8010A608(u8 *actor) {
    ActorVector spot = D_80100384;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;

    damage = hit & 0xFFFFFF;
    if (damage && (hit & 0x38000000)) {
        if (*(s16 *)(actor + 0x6E) <= 0) {
            *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFB) | 8;
            damage = Actor_param_tbl[actor[2]][9];
        }
        if (*(u16 *)(actor + 0x348) & 8) {
            *(u16 *)(actor + 0x352) += damage;
            if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]
                || *(s16 *)(actor + 0x16) != func_80048E6C(actor)) {
            if (*(u16 *)(state + 0x22) & 1) {
                angle = Vec_heading(actor + 0x14, state + 0x1C);
                if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            } else {
                angle = Vec_heading(&spot, state + 0x1C);
                if (((angle - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            }
            *(u16 *)(state + 0xA) = 0;
            } else {
                actor[9] = 9;
            }
            *(u16 *)(actor + 0xA) = 0;
        }
        *(u16 *)(actor + 0x15E) = 0x7FFF;
    }
    return 1;
}

extern s32 (*Actor00_r1_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor00_r1_main(void *arg0) {
    Actor00_r1_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_80130ACC[];
s32 Sight_probe_init(void *, s32, s32);
s32 Actor00_r1_play(void *);

/* Set up the actor: clear its motion, load its health, pick a first state. */
void Actor00_r1_init(u8 *work) {
    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    M2C_FIELD(work, u16 *, 0x348) = 0x10E;
    M2C_FIELD(work, s32 *, 0x34C) = 0;
    M2C_FIELD(work, s32 *, 0x350) = 0;
    M2C_FIELD(work, s32 *, 0x35C) = 0;
    M2C_FIELD(work, s32 *, 0x360) = 0;
    M2C_FIELD(work, s16 *, 0x37C) = 0;
    Sight_probe_init(work + 0x36C, 0, -0x60);
    M2C_FIELD(work, s16 *, 0x37E) = 0x12C;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = Actor_param_tbl[work[2]][0x18];
    M2C_FIELD(work, u8 **, 0x78) = D_80130ACC;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        M2C_FIELD(work, u16 *, 0x348) &= 0xFEFF;
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    }
    Actor00_r1_play(work);
}

s32 func_8010B5BC(u8 *work);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*Actor00_r1_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010A9EC;
typedef struct { s32 x, y, z, pad; } Vec32_8010A9EC;

typedef struct {
    u16 flags;
    s16 chance;
    s16 tick;
    u8 pad6[4];
    s16 wait;
    Vec16_8010A9EC mark;
    s32 markWork;
    u8 pad18[0x36 - 0x18];
    u16 rest;
} State_8010A9EC;

typedef struct {
    u8 state, slot;
    u8 pad2[4];
    u8 x6;
    u8 pad7[2];
    u8 routine, stage, sub;
    u8 padC[8];
    Vec16_8010A9EC pos;
    Vec32_8010A9EC fixed;
    Vec16_8010A9EC prevPos;
    Vec32_8010A9EC prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec16_8010A9EC turn;
    Vec16_8010A9EC prevTurn;
    u8 pad64[0x80 - 0x64];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 x15E;
    u8 pad160[0x348 - 0x160];
    State_8010A9EC work;
} Actor_8010A9EC;

/* The per-frame routine of the large enemy. It keeps last frame's position,
   heading and action, runs the routine for its current state from the table,
   and handles what is common to all states: being knocked out of a state
   (bit 1 of the flags), the two countdowns, the change of animation, drawing,
   and the marker shown 40 above it while bit 2 is set.
   The marker's height is worked out before a `do { } while (0)` that holds
   the store and the call. That is not how the original read, but it is the
   only form found that gives its order: nothing from the call's arguments is
   moved above the store, which leaves the empty slot after the load. A loop
   start makes the next instruction a barrier for this compiler's scheduler.
   The original probably had a macro here that ended in such a loop. */
s32 Actor00_r1_play(void *arg) {
    Actor_8010A9EC *actor = arg;
    State_8010A9EC *work;
    s32 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevTurn = actor->turn;
    actor->x15E = 0x4210;
    actor->work.chance = rand();
    work = &actor->work;
    if ((actor->work.flags & 0x104) == 0x104) {
        func_8010B5BC((u8 *)actor);
    }
    Actor00_r1_act_tbl[actor->routine](actor);
    if (actor->work.flags & 1) {
        switch (actor->routine) {
        case 0:
        case 1:
        case 2:
        case 4:
            actor->routine = 4;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest == 0 && actor->distance > 0x800000 && !(actor->x6 & 0x80)) {
        Actor_free(actor);
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (actor->state & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->state & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            y = (u16)work->mark.y - 0x28;
            do {
                work->mark.y = y;
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, actor->slot, &work->markWork, 0x04000000, 0x800000, 0x80);
            } while (0);
        }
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
 * These bodies recur across the whole game -- Actor00_r1_free alone has 144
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

void Actor00_r1_free(void) {
    ((void (*)())Actor_free)();
}

#include "stage_bits_state.h"
/* Latch the request bit while the counter is non-zero. */
void Actor00_r1_act0(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
s32 func_8004B414(void *);

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void Actor00_r1_act1(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 0x109;
        }
        break;
    }
}

RODATA_FILE(02);
RODATA_WORDS(D_80100384, "0x00000000, 0x00000000");
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
} State_8010AECC;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x44 - 0xB];
    s16 speed, rise;
    u8 pad48[0xAC - 0x48];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x348 - 0x111];
    State_8010AECC state;
} Actor_8010AECC;

/* A jump back: the actor crouches for four frames, leaps (the rise grows by
   8 a frame from a negative start), lands, waits, and then gets up.
   In stage 2 the new count is kept in a whole-number local, read without its
   sign: the original subtracts it from 8 as it stands. Reading the field back
   after `tick--` extends the sign first, two instructions more. */
void Actor00_r1_act2(Actor_8010AECC *actor) {
    State_8010AECC *state = &actor->state;
    s32 hit;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->action = 0x25;
        actor->speed = -0xB;
        actor->rise = -0x18;
        actor->x110 = 7;
        actor->stage++;
        state->tick = 4;
        state->x8 = 0;
        state->flags &= 0xFFF7;
    case 1:
        state->tick--;
        if (state->tick >= 0) {
            if (state->tick < 2) {
                Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->tick = 0xB;
        actor->action = 0x26;
        actor->stage++;
    case 2:
        n = (u16)state->tick - 1;
        state->tick = n;
        actor->rise = (8 - n) * 8;
        Obj_move_by_heading(actor, actor->speed << 4, actor->rise << 4, 0);
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speed = 0;
            }
            if (hit & 0x1000) {
                if (state->tick <= 0) {
                    state->tick = 0x26;
                    actor->action = 0x27;
                    actor->stage++;
                }
            }
        }
        break;
    case 3:
        state->tick--;
        if (state->tick >= 0) {
            break;
        }
        state->tick = 0x11;
        actor->action = 0x28;
        actor->stage++;
    case 4:
        state->tick--;
        if (state->tick < 0) {
            state->flags |= 0x109;
            actor->x110 = 6;
        }
        break;
    }
}

s32 Hit_side_calc(void *, void *, s16, s32);
extern u8 D_80130AD8[];
extern u8 D_80130ADC[][4];
void func_80047228(void *, void *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010B0C4;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
    u8 padA[0x14 - 0xA];
    s32 hit;
    u8 pad18[4];
    u8 from[0x18];
    s16 dropped;
} State_8010B0C4;

typedef struct {
    u8 pad0[0xA];
    u8 stage, sub;
    u8 padC[8];
    Vec16_8010B0C4 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0xA4 - 0x58];
    u8 xA4;
    u8 padA5[7];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x15E - 0x111];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B0C4 parts[57];
    State_8010B0C4 state;
} Actor_8010B0C4;

/* One of the routines of a large enemy: it drops things from four of its
   parts (stage 4), then hops away (stages 0 to 2) and waits for the animation
   to end (stage 3).
   Stage 4: every 64 ticks, at the tick listed for the current set, an effect
   is started at each of the set's four parts, each 12 lower than the one
   before. A hit with bit 0x20000000 turns it to face away from where the hit
   came from and starts the hop.
   Stage 0 writes the speed twice, as the original does: the first two stores
   are dead and the old compiler leaves them in. */
void Actor00_r1_act3(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80130AD8[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80130ADC[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80130ADC[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80130ADC[actor->sub][i]].z;
                }
                actor->sub = (actor->sub + 1) & 3;
            }
            state->tick = (state->tick + 1) & 0x3F;
            break;
        }
        hit = Hit_side_calc(&actor->pos, state->from, actor->angle, 0);
        if (hit & 0xFFFF0000) {
            actor->angle = (hit + 0x800) & 0xFFF;
        } else {
            actor->angle = hit;
        }
        *(s16 *)&actor->stage = 0;
    case 0:
        actor->action = 4;
        actor->speed = -0x100;
        actor->rise = 0x300;
        actor->sub = 0;
        actor->x110 = 7;
        actor->stage++;
        state->x8 = 0;
        state->tick = 0;
        state->flags = (state->flags | 0x20) & 0xFFB3;
        actor->speed = 0x100;
        actor->rise = -0x300;
        actor->fall = 0x80;
        Sound_call2(0xA2, (s16 *)&actor->pos);
    case 1:
    case 2:
        Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        func_80047228(actor, &actor->pos, 1);
                    }
                    state->flags |= 0x80;
                }
                Sound_call2(0xDA, (s16 *)&actor->pos);
                actor->speed = 0x60;
                actor->rise = -0x200;
                actor->stage++;
            }
        }
        break;
    case 3:
        if (actor->xA4 == 0) {
            actor->sub = 0;
            actor->action = 5;
            actor->stage++;
        }
        break;
    }
    actor->x15E = 0x190C;
}

typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Walks toward the player, turning back at walls and ledges, until the timer lapses. */
void Actor00_r1_act4(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x44) = 0xC0;
        *(s16 *)(actor + 0x66) = 0x18;
        actor[0xAC] = 9;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(player + 0x14, actor + 0x14, *(s16 *)(actor + 0x56), 0x18)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        hit = func_8004B414(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
        if ((hit & 0xF00) || ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) >= 0 ? (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) : -(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E))) > 0x10) {
            *(Bytes8_8010B438 *)(actor + 0x14) = *(Bytes8_8010B438 *)(actor + 0x2C);
            *(Words4_8010B438 *)(actor + 0x1C) = *(Words4_8010B438 *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

extern u8 D_80130AEC[];
s32 Hit_side_calc(void *, void *, s16, s32);

/* Apply damage: lose health, scatter four pieces on death, else stagger. */
s32 func_8010B5BC(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = Actor_param_tbl[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)Effect_alloc();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= Actor_param_tbl[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = Hit_side_calc(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Actor00_r3_mode_tbl[])();

void Actor00_r3_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Actor00_r3_mode_tbl[actor[8]](actor);
}

/* Drops the actor onto the floor, then waits for its animation to end. */
void Actor00_r3_init(u8 *actor) {
    if (actor[9] == 0) {
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        actor[0xC] = 0;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) += func_80048E6C(actor)) << 16;
        ((UpdateActor *)actor)->prevPos = ((UpdateActor *)actor)->pos;
        ((UpdateActor *)actor)->prevFixed = ((UpdateActor *)actor)->fixed;
        ((UpdateActor *)actor)->prevRot = ((UpdateActor *)actor)->rot;
        Obj_anim_set(actor, 0xC, 0);
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[9] = 0;
            actor[8]++;
        }
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Plays the two animations in turn, then waits and moves to the next routine. */
void Actor00_r3_play(u8 *work) {
    u8 step = work[9];

    switch (step) {
    case 0:
        Obj_anim_set(work, 0xD, 0);
        work[9]++;
        break;
    case 1:
        if (*(s8 *)(work + 0xA7) == -1) {
            work[9] = step + 1;
        }
        Obj_anim_step((UpdateActor *)work);
        break;
    case 2:
        Obj_anim_set(work, 0x2A, 0);
        work[9]++;
        break;
    case 3:
        if (++*(s8 *)(work + 0xC) == 0x20) {
            work[0xC] = 0;
            work[9] = 0;
            work[8]++;
        }
        Obj_anim_step((UpdateActor *)work);
        break;
    }
}

extern s8 D_800C4C4F;

/* Plays the actor's short sequence and removes it when it ends. */
void Actor00_r3_mode2(u8 *actor) {
    switch (actor[9]) {
    case 0:
        Obj_anim_set(actor, 0x2A, 7);
        if ((s8)++actor[0xC] == 3) {
            D_800C4C4F = 3;
        }
        if ((s8)actor[0xC] == 0xF) {
            actor[9]++;
        }
        break;
    case 1:
        Obj_anim_set(actor, 0xE, 0);
        actor[9]++;
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            Actor_free(actor);
        }
        Obj_anim_step((UpdateActor *)actor);
        break;
    }
}

void Actor00_r5_main(u8 *work) {
    Actor00_r5_mode_tbl[work[0x8]](work);
}

#include "stage_homing_vec.h"
extern u8 D_80130B18[];

/* Sets up the actor and aims its second point ahead of it. */
void Actor00_r5_init(u8 *work) {
    HomingVec pos;

    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x368) = 0;
    *(s32 *)(work + 0x36C) = 0;
    pos = *(HomingVec *)(work + 0x1C);
    *(HomingSVec *)(work + 0x374) = *(HomingSVec *)(work + 0x14);
    Vec_move_by_heading(work + 0x374, &pos, *(s16 *)(work + 0x56), 0x100, 0, 0);
    *(s16 *)(work + 0x6E) = 0x80;
    *(s16 *)(work + 0xB0) = 0x80;
    *(s16 *)(work + 0xB2) = 0x80;
    *(u8 **)(work + 0x78) = D_80130B18;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    work[8] = 1;
    work[9] = 0;
    *(s16 *)(work + 0xA) = 0;
    Obj_anim_set(work, 0, 0);
    Actor00_r5_play((UpdateActor *)work);
}

extern void (*Actor00_r5_act_tbl[])(void *);

/* Runs the current step routine, then updates the animation. */
void Actor00_r5_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x36A) = rand();
    Actor00_r5_act_tbl[actor->step](actor);
    if (*(u16 *)((u8 *)actor + 0x368) & 1) {
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        *(u16 *)((u8 *)actor + 0x368) &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r5_free alone has 144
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

void Actor00_r5_free(void) {
    ((void (*)())Actor_free)();
}

/* Alternates between two poses on a timer. */
void Actor00_r5_act0(u8 *actor) {
    u8 phase = actor[0xA];

    switch (phase) {
    case 0:
        actor[0xA] = phase + 1;
        actor[0x110] = 9;
        actor[0xAC] = 0;
        *(u16 *)(actor + 0x36C) = 0xA;
        break;
    case 1:
        if ((s16)--*(u16 *)(actor + 0x36C) < 0) {
            actor[0x110] = 0xA;
            *(u16 *)(actor + 0x36C) = 5;
            actor[0xA]++;
        }
        break;
    case 2:
        if ((s16)--*(u16 *)(actor + 0x36C) < 0) {
            actor[0x110] = 9;
            *(u16 *)(actor + 0x36C) = (*(u16 *)(actor + 0x36A) & 0x3F) + 0x10;
            actor[0xA]--;
        }
        break;
    }
}

/* Plays the two-step pose change. */
void Actor00_r5_act1(u8 *actor) {
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 0x13;
        actor[0x110] = 0xA;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0x110] = 9;
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor00_r5_act3(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_v0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x21;
        Sound_call2(0xDA, arg0 + 0x14);
        M2C_FIELD(arg0, s8 *, 0x110) = 7;
    }
}

#include "stage_home_spot.h"
extern HomeSpot D_80130B24[];
void Sce_flag_on(s32);

/* Walks the actor back to its home spot and flags it on arrival. */
void Actor00_r5_act2(u8 *actor) {
    u16 speed;
    s32 dx;
    s32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x44) = 0x80;
        speed = D_80130B24[actor[3]].speed;
        actor[0x110] = 9;
        *(s16 *)(actor + 0x36C) = 0xA;
        *(u16 *)(actor + 0x64) = speed;
        break;
    case 1:
        if (--*(s16 *)(actor + 0x36C) < 0) {
            if (actor[0x110] == 9) {
                actor[0x110] = 0xA;
                *(s16 *)(actor + 0x36C) = 5;
            } else {
                actor[0x110] = 9;
                *(s16 *)(actor + 0x36C) = (*(u16 *)(actor + 0x36A) & 0x1F) + 0x10;
            }
        }
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0xD7, (s16 *)(actor + 0x14));
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &D_80130B24[actor[3]], *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        dx = *(s16 *)(actor + 0x14) - D_80130B24[actor[3]].x;
        dz = *(s16 *)(actor + 0x18) - D_80130B24[actor[3]].z;
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            actor[0xA]++;
            Sce_flag_on(actor[3] + 0x61A);
        }
        break;
    case 2:
        break;
    }
}

extern s32 (*Actor00_r6_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor00_r6_main(void *arg0) {
    Actor00_r6_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

extern u8 D_80130B60[];
void Actor00_r6_play(u8 *work);
/* Sets up the actor and picks its first behaviour from its variant. */
void Actor00_r6_init(u8 *work) {
    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    *(u16 *)(work + 0x348) = 0xE;
    *(s32 *)(work + 0x34C) = 0;
    *(s32 *)(work + 0x350) = 0;
    *(s32 *)(work + 0x35C) = 0;
    *(s32 *)(work + 0x360) = 0;
    *(s16 *)(work + 0x37C) = 0;
    Sight_probe_init(work + 0x36C, 0, -0x60);
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = Actor_param_tbl[work[2]][0x18];
    *(u8 **)(work + 0x78) = D_80130B60;
    *(s32 *)(work + 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 3:
        work[8] = 1;
        work[9] = 5;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0x21, 0);
        break;
    }
    Actor00_r6_play(work);
}

extern void (*Actor00_r6_act_tbl[])(u8 *);
s32 Sight_probe_check(s32, s32);
s32 func_8010D1A8(u8 *work);

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[0xA - 4];
    s16 wait;
    ActorVector mark;
    s32 markWork[4];
    u8 seen[4];
} State_8010C37C;

#define actor ((UpdateActor *)arg)

/* Update of the actor: saves its pose, notes whether it sees the player, runs its step, then animates it. */
void Actor00_r6_play(u8 *arg) {
    State_8010C37C *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    ((State_8010C37C *)&actor->state)->random = rand();
    work = (State_8010C37C *)&actor->state;
    if (!(work->flags & 0x20) && Sight_probe_check((s32)work->seen, (s32)actor)) {
        work->flags |= 0x10;
    } else {
        work->flags &= 0xFFEF;
    }
    if (work->flags & 4) {
        func_8010D1A8(arg);
    }
    Actor00_r6_act_tbl[actor->step](arg);
    if (work->flags & 1) {
        switch (actor->step) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            actor->step = 4;
            break;
        }
        *(s16 *)(arg + 0xA) = 0;
        work->flags &= 0xFFFE;
    }
    if (work->wait) {
        work->wait--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->flags & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            work->mark.y -= 0x28;
            if (work->flags & 0x20) {
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, arg[1], work->markWork, 0x04000000, 0x800000, 0x80);
            } else {
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, arg[1], work->markWork, 0x04000000, 0x800000, 0);
            }
        }
    }
}
#undef actor

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r6_free alone has 144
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

void Actor00_r6_free(void) {
    ((void (*)())Actor_free)();
}

/* Latch the request bit while the counter is non-zero. */
void Actor00_r6_act0(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void Actor00_r6_act1(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 9;
        }
        break;
    }
}

RODATA_FILE(03);
/* A jump back: the actor crouches for four frames, leaps (the rise grows by
   8 a frame from a negative start), lands, waits, and then gets up.
   In stage 2 the new count is kept in a whole-number local, read without its
   sign: the original subtracts it from 8 as it stands. Reading the field back
   after `tick--` extends the sign first, two instructions more. */
void Actor00_r6_act2(Actor_8010AECC *actor) {
    State_8010AECC *state = &actor->state;
    s32 hit;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->action = 0x25;
        actor->speed = -0xB;
        actor->rise = -0x18;
        actor->x110 = 7;
        actor->stage++;
        state->tick = 4;
        state->x8 = 0;
        state->flags &= 0xFFF7;
    case 1:
        state->tick--;
        if (state->tick >= 0) {
            if (state->tick < 2) {
                Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->tick = 0xB;
        actor->action = 0x26;
        actor->stage++;
    case 2:
        n = (u16)state->tick - 1;
        state->tick = n;
        actor->rise = (8 - n) * 8;
        Obj_move_by_heading(actor, actor->speed << 4, actor->rise << 4, 0);
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speed = 0;
            }
            if (hit & 0x1000) {
                if (state->tick <= 0) {
                    state->tick = 0x26;
                    actor->action = 0x27;
                    actor->stage++;
                }
            }
        }
        break;
    case 3:
        state->tick--;
        if (state->tick >= 0) {
            break;
        }
        state->tick = 0x11;
        actor->action = 0x28;
        actor->stage++;
    case 4:
        state->tick--;
        if (state->tick < 0) {
            state->flags |= 0x9;
            actor->x110 = 6;
        }
        break;
    }
}

extern u8 D_80130B6C[];
extern u8 D_80130B70[][4];

/* One of the routines of a large enemy, a twin of Actor00_r1_act3: it drops
   things from four of its parts (stage 4), then hops away (stages 0 to 2) and
   waits for the animation to end (stage 3). While it is drawn and its model is
   loaded it is also queued for drawing. */
void Actor00_r6_act3(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80130B6C[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80130B70[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80130B70[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80130B70[actor->sub][i]].z;
                }
                actor->sub = (actor->sub + 1) & 3;
            }
            state->tick = (state->tick + 1) & 0x3F;
            break;
        }
        hit = Hit_side_calc(&actor->pos, state->from, actor->angle, 0);
        if (hit & 0xFFFF0000) {
            actor->angle = (hit + 0x800) & 0xFFF;
        } else {
            actor->angle = hit;
        }
        *(s16 *)&actor->stage = 0;
    case 0:
        actor->action = 4;
        actor->speed = -0x100;
        actor->rise = 0x300;
        actor->sub = 0;
        actor->x110 = 7;
        actor->stage++;
        state->x8 = 0;
        state->tick = 0;
        state->flags = (state->flags | 0x20) & 0xFFB3;
        actor->speed = 0x100;
        actor->rise = -0x300;
        actor->fall = 0x80;
        Sound_call2(0xA2, (s16 *)&actor->pos);
    case 1:
    case 2:
        Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        func_80047228(actor, &actor->pos, 1);
                    }
                    state->flags |= 0x80;
                }
                Sound_call2(0xDA, (s16 *)&actor->pos);
                actor->speed = 0x60;
                actor->rise = -0x200;
                actor->stage++;
            }
        }
        break;
    case 3:
        if (actor->xA4 == 0) {
            actor->sub = 0;
            actor->action = 5;
            actor->stage++;
        }
        break;
    }
    actor->x15E = 0x190C;
    if (*(u32 *)((u8 *)actor + 0x80) > 0x800000 && !(*((u8 *)actor + 6) & 0x80)) {
        Actor_free(actor);
    }
}

/* Walks toward the player, turning back at walls and drops. */
void Actor00_r6_act4(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x44) = 0xC0;
        *(s16 *)(actor + 0x66) = 0x18;
        actor[0xAC] = 9;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(player + 0x14, actor + 0x14, *(s16 *)(actor + 0x56), 0x18)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        hit = func_8004B414(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
        if ((hit & 0xF00) || *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x10) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
    if (actor[0xA4] == 0 || actor[0xA4] == 8) {
        Sound_call2(0xD7, (s16 *)(actor + 0x14));
    }
}

/* Hops backwards, landing before it gets up again. */
void Actor00_r6_act5(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;
    s32 wait = 0xC;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 0x12;
        actor->speedY = -0x40;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = wait;
        actor->action = 0x22;
        actor->step++;
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 0x12;
                actor->action = 0x23;
                actor->step++;
                Sound_call(0xD8, 0, 0);
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 9;
        }
        break;
    }
}

extern u8 D_80130B88[];

/* Apply damage: lose health, scatter four pieces on death, else stagger. */
s32 func_8010D1A8(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = Actor_param_tbl[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)Effect_alloc();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= Actor_param_tbl[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = Hit_side_calc(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

void Npc_main(u8 *work) {
    Npc_mode_tbl[work[0x8]](work);
}

extern u8 D_801310DC[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void Npc_init(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        Obj_model_set((s32)actor, (s32)&actor->param);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = D_801310DC;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    Obj_anim_set(actor, 0, 0);
    Npc_play((UpdateActor *)actor);
}

extern ActorParams D_80130B8C[];
s32 func_8010FD68(struct ACTOR_WORK *, s16, s32);
void func_8010FBC0(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_80130B8C[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010FD68((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010FBC0(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Npc_free alone has 144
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

void Npc_free(void) {
    ((void (*)())Actor_free)();
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act0(u8 *work) {
    D_80131118[work[0xa]](work);
}

extern u8 D_80131128[][16];

s32 func_8010FCC8(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_8010D814(StageNpc *npc) {
    u8 *waits = D_80131128[npc->param0 & 3];

    npc->action = func_8010FCC8(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010FC28(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_8010D884(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010FC28(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D8F8(void *arg0) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x350);
    if (((temp_v0 == 0) || (temp_v0_2 = temp_v0 - 1, M2C_FIELD(arg0, s16 *, 0x350) = temp_v0_2, ((temp_v0_2 << 0x10) == 0))) && (M2C_FIELD(arg0, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(arg0, u8 *, 2) == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xA) = 0U;
    }
}

void func_8010D960(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act1(u8 *work) {
    D_80131168[work[0xa]](work);
}

s32 func_8010FD18(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_8010D9B8(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010FD18(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80131194[], D_801311D4[], D_801311F4[];
s32 func_8010FCD8(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_8010DA10(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_801311D4;
    u8 *choices = D_80131194 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010FCD8(actor->kind);
        actor->speed = func_8010FD18(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010FCC8(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010FCD8(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_801311F4;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_8010DB74(NpcActor *actor) {
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--actor->state.patrol.lane == 0) {
        if (actor->state.patrol.returning != 0) {
            actor->targetAngle = (actor->padE[1] & 0xF) << 8;
        } else {
            actor->targetAngle = ((u8) actor->padE[1] >> 4) << 8;
        }
        actor->phase = 5;
    } else if (--actor->state.patrol.timer == 0) {
        actor->phase = 1;
    } else if (func_8010FD68((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_8010FCC8(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

void func_8010DC58(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_8010DC80(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = 1;
        w->x35C = 1 - w->x35C;
        w->x35E = w->x366 - w->x35E;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_8010DCFC(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010FCC8(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_8010DD78(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010FC28(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DDDC(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(temp_a0);
        }
    }
    temp_v0 = M2C_FIELD(temp_s1, u16 *, 8) - 1;
    M2C_FIELD(temp_s1, u16 *, 8) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0_2 == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCD8(temp_a0_2);
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(temp_s1, s16 *, 0x14) != 0) {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) M2C_FIELD(temp_s1, u16 *, 0xA);
        } else {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) ((M2C_FIELD(temp_s1, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(temp_s1, u16 *, 0x16) = (u16) M2C_FIELD(temp_s1, u16 *, 0x1E);
    }
}

void func_8010DEC4(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    w->angle = (w->angle + turn) & 0xFFF;
    if (turn == 0) {
        w->xA = 1;
        if (w->x35C != 0) {
            w->pos = w->homePos;
            w->posFxX = w->pos.x << 16;
            w->posFxY = w->pos.y << 16;
            w->posFxZ = w->pos.z << 16;
            w->angle = w->homeAngle;
        }
        w->x35C = 1 - w->x35C;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DF80(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010FD68(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCD8(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_8010E024(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010FCD8(npc->kind);
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act2(u8 *work) {
    D_80131204[work[0xa]](work);
}

void func_8010E0A4(WORK *w) {
    w->x35C = 0;
    w->x35E = 0;
    w->x362 = 0;
    w->x46 = 0;
    w->x48 = 0;
    w->x366 = w->xE * 8;
    w->x360 = w->x366;
    w->xA++;
}

extern u8 D_80131220[], D_80131230[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80131230 holds sixteen delays for each. */
void func_8010E0D8(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80131230;

    switch (D_80131220[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010FD18(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010FD18(actor, 1);
            actor->action = func_8010FCD8(actor->kind);
        }
        delays = D_80131230;
        break;
    case 1:
        actor->action = func_8010FCC8(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010FCD8(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_8010E244(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_8010FD68((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010FCC8(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_8010E418(u8 *work) {
    u8 *st = work + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(work, s16 *, 0x64), M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s8 *, 0xF));
    if ((M2C_FIELD(work, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(work, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(st, s16 *, 0x14) = 1 - M2C_FIELD(st, u16 *, 0x14);
        M2C_FIELD(st, s16 *, 0x18) = M2C_FIELD(st, u16 *, 0x1E);
        M2C_FIELD(st, s16 *, 0x16) = 1 - M2C_FIELD(st, u16 *, 0x16);
        work[0xA] = 1;
    } else if (--M2C_FIELD(st, s16 *, 8) != 0) {
        if ((u8)func_8010FD68((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_8010FCC8(work[2]);
            M2C_FIELD(st, s16 *, 8) = 0x3C;
            work[0xA] = 6;
            return;
        }
    } else {
        work[0xA] = 1;
    }
    M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
}

void func_8010E548(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_8010E570(WORK *w) {
    s16 turn = Angle_turn_step(w->x364, w->angle, w->x350);

    if (turn == 0) {
        if (w->x35E != 0) {
            w->x35C = 1 - w->x35C;
        }
        w->xA = 1;
        w->x362 = 1 - w->x362;
        w->x360 = w->x366 - w->x360 + 1;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E618(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010FD68(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCD8(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act3(u8 *work) {
    D_80131260[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010E6E0(StageNpc *npc) {
    npc->speedX = func_8010FD18(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8013127C[], D_8013128C[], D_8013129C[], D_801312AC[], D_801312BC[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_8010E73C(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8013128C;
        runChances = D_801312AC;
        delays = D_801312BC;
    } else {
        choices = D_8013127C;
        runChances = D_8013129C;
        delays = D_801312BC;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010FD18(actor, 2);
        } else {
            actor->action = func_8010FCD8(actor->kind);
            actor->speed = func_8010FD18(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010FCC8(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010FD18(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010FCD8(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Walks a wandering actor forward and turns it round at the edge of its area.
 * It stops when the player is in the way. */
void func_8010E964(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_8010FD68((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

void func_8010EB04(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB2C(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_8010FD68(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_8010EBD4(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = w->x366;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Prepares a half turn, after which step 1 follows. */
void func_8010EC38(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010FCD8(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void Npc_act4(u8 *work) {
    D_801312CC[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010ECC4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010FCC8(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010EDB0(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010FC28(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010FCC8(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EE84(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the saved action is at a step that counts as busy: steps
   4, 5 and 8 of action 1, or steps 4 and 5 of action 3. */
u8 func_8010EF28(NpcActor *arg) {
    Actor_801096AC *actor = (void *)arg;

    switch (actor->savedAction) {
    case 1:
        switch (actor->phase) {
        case 4:
        case 5:
        case 8:
            return 1;
        }
        break;
    case 3:
        switch (actor->phase) {
        case 4:
        case 5:
            return 1;
        }
        break;
    }
    return 0;
}

u8 func_8010EF28(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010EFAC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010EF28(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act5(u8 *work) {
    D_801312DC[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010F0AC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010FCC8(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010F198(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010FC28(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010FCC8(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010F26C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010EF28(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act6(u8 *work) {
    D_801312E8[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_8010F36C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010FD68((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010FCC8(actor->kind);
        state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 Talk_work[];

/* Once Talk_work clears, picks the closing action and advances the talk. */
void func_8010F4C0(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (Talk_work[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* When the animation ends, leaves the talk and enters the next routine. */
void func_8010F510(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010FCC8(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void Npc_act7(u8 *work) {
    D_80131300[work[0x34b]](work);
}

extern s32 Camera_pitch;
s32 Vec_heading(void *, void *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010F5B0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    Camera_shot_start(&target, 0x100, Vec_heading(&pos, &player->pos), Camera_pitch + 0x6C);
    actor->action = func_8010FCC8(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

void func_8010F710(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;

    if (Camera_in_move() == 0) {
        func_80063BC8(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &pl->x14, work->x56, work->x34E)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F798(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

/* In main mode 3, restarts the message task and steps the counter back. */
void func_8010F850(void *arg) {
    u8 *work = arg;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        work[0x34B]--;
    }
}

void func_8010F8A8(ACTOR_WORK *work) {
    PL_WORK2 *pl = &Player_work;
    s16 turn = Angle_turn_step(work->x34C, work->x56, work->x34E);

    if ((turn == 0) || (work->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            pl->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            work->xAC = work->x34A;
            work->x348 |= 2;
            work->x9 = work->xD & 7;
        }
    }
    work->x56 = (work->x56 + turn) & 0xFFF;
}

void Npc_act8(u8 *work) {
    D_80131314[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_8010F9B8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

void func_8010FAA0(ACTOR_WORK *work) {
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &Player_work.x14, work->x56, work->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        work->xAC = 9;
        work->x348 &= ~4;
        work->x34B++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FB20(void *arg0) {
    s16 temp_s1;

    temp_s1 = Angle_turn_step(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_8010FBC0(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *talk = (u8 *)Player_examine_obj;
    u8 *st = work + 0x348;

    if (talk == work) {
        if (talk[2] == 0x34) {
            talk[9] = 6;
        } else if (talk[2] == 0x11) {
            talk[9] = 7;
        } else if (talk[2] == 0x49) {
            talk[9] = 8;
        } else {
            talk[9] = 4;
        }
        st[3] = 0;
        M2C_FIELD(st, u16 *, 0) = (M2C_FIELD(st, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Picks the talking motion number for a character kind. */
s32 func_8010FC28(u8 kind) {
    switch (kind) {
    case 0x0:
    case 0x50:
        return 0;
    case 0x11:
        return 1;
    case 0x39:
        return 0;
    case 0x2A:
        return 9;
    case 0x53:
        return (rand() & 1) | 8;
    default:
        return 8;
    }
}

s32 func_8010FCC8(u8 a) {
    return a == 0x11;
}

/* Return 0 for kinds 0x39, 0x4C and 0x4D, and 1 for every other kind. */
s32 func_8010FCD8(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_8013106C[];
/* Pick a height or size value for this actor kind. */
s32 func_8010FD18(void *arg, s32 mode) {
    NpcActor *actor = arg;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return D_8013106C[actor->kind];
}

/* Tests whether the point ahead of the object is within range of the player. */
s32 func_8010FD68(struct ACTOR_WORK *arg0, s16 arg1, s32 range) {
    extern void Vec_offset_by_heading(void *, s32, s32, s32, s32);
    extern s16 Player_pos_z;
    u8 *work = (u8 *)arg0;
    struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; } ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, *(s16 *)(work + 0x56), (s16)(arg1 << 4), 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (*(u16 *)(work + 0x14) + ox - *(u16 *)&Player_pos);
    dz = range + (*(u16 *)(work + 0x18) + oz - *(u16 *)&Player_pos_z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

void func_8010FE10(u8 *work) {
    D_80131320[work[0x8]](work);
}

typedef struct { s32 w[4]; } Block8010FE4C;
extern void func_8010FF58(u8 *actor);

// Set the actor up and start its second animation.
void func_8010FE4C(u8 *actor) {
    u8 *sub = actor + 0x368;
    s32 saved[4];

    actor[0] |= 2;
    if (actor[3] != 0) {
        Obj_model_set((s32) actor, (s32) (actor + 3));
    } else {
        Obj_model_set((s32) actor, 0);
    }
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(s16 *) sub = 0;
    *(s32 *) (sub + 4) = 0;
    *(Block8010FE4C *) saved = *(Block8010FE4C *) (actor + 0x1C);
    *(s16 *) (sub + 0xC) = -0xDFC;
    *(s16 *) (sub + 0x10) = 0x190;
    *(s16 *) (sub + 0xE) = 0;
    *(s16 *) (sub + 0xA) = 0;
    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x58) = 0;
    *(s32 *) (actor + 0x44) = 0;
    *(s32 *) (actor + 0x48) = 0;
    *(s16 *) (actor + 0x6E) = 0;
    *(s16 *) (actor + 0xB0) = 0;
    *(s16 *) (actor + 0xB2) = 0;
    *(s32 *) (actor + 0x78) = 0;
    *(s32 *) (actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *) (actor + 0xA) = 0;
    Obj_anim_set(actor, 2, 0);
    func_8010FF58(actor);
}

/* Saves the pose, runs the current step and draws the actor. */
void func_8010FF58(u8 *actor) {
    extern void (*D_8013132C[])(u8 *);
    void Obj_anim_set_pose(u8 *, s32, s32);
    void Obj_anim_step_pose(u8 *);
    void Obj_model_build_yaw(u8 *);

    actor[0xAD] = actor[0xAC];
    *(HomeShortVec *)(actor + 0x2C) = *(HomeShortVec *)(actor + 0x14);
    *(HomeLongVec *)(actor + 0x34) = *(HomeLongVec *)(actor + 0x1C);
    *(HomeShortVec *)(actor + 0x5C) = *(HomeShortVec *)(actor + 0x54);
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x36A) = rand();
    D_8013132C[actor[9]](actor);
    if (*(u16 *)(actor + 0x368) & 1) {
        Actor_free(actor);
        *(s16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0x368) &= 0xFFFE;
    }
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set_pose(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(s16 *)0x1F800132 = *(u16 *)(actor + 0x372);
    Obj_model_build_yaw(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    func_80051B68((UpdateActor *)actor, 1, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_801100BC alone has 144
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

void func_801100BC(void) {
    ((void (*)())Actor_free)();
}

typedef struct BOSS_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 top-level state */
    u8      step;                /* 0x009 sub-state */
    u8      phase;               /* 0x00A intro/spawn phase counter */
    u8      padB[0x14 - 0xB];
    s16     pos[4];              /* 0x014 position (passed by address) */
    u8      pad1C[0x46 - 0x1C];
    s16     pitch;               /* 0x046 */
    u8      pad48[0x56 - 0x48];
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetPitch;         /* 0x066 */
    u8      pad68[0xAC - 0x68];
    u8      flags;               /* 0x0AC */
    u8      padAD[0x348 - 0xAD];
    u16     timer;               /* 0x348 frame counter (u16: andi+sltiu) */
    s16     targetAngle;         /* 0x34A */
    s16     wobble;              /* 0x34C odd 1..0x7F */
} BOSS_WORK;
void func_801100DC(BOSS_WORK *work) {
    if (work->phase == 0) {
        work->phase++;
        work->flags = 0;
    }
}

/* Plays the animation and moves on when it ends. */
void func_801100FC(u8 *work) {
    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0x13;
        break;
    case 1:
        if (*(s8 *)(work + 0xA7) < 0) {
            work[9] = 4;
            *(s16 *)(work + 0xA) = 0;
        }
        break;
    }
}

/* Starts the animation and raises a flag when it finishes. */
void func_80110154(u8 *actor) {
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 0x11;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xA] = state + 1;
            actor[0xAC] = 0;
            Sce_flag_on(0x61F);
        }
        break;
    case 2:
        break;
    }
}

/* Starts an animation, then clears it once it finishes. */
void func_801101C0(u8 *work) {
    u8 step = work[0xA];

    switch (step) {
    case 0:
        work[0xA] = step + 1;
        work[0xAC] = 0x12;
        break;
    case 1:
        if (*(s8 *)(work + 0xA7) < 0) {
            work[0xA] = step + 1;
            work[0xAC] = 0;
        }
        break;
    case 2:
        break;
    }
}

RODATA_FILE(04);
/* Turns the actor toward the player for 0x28 frames, then turns only the angle in its work area for 0x14 frames. */
void func_80110214(u8 *actor) {
    u8 *work = actor + 0x368;
    u8 *player = (u8 *)&Player_work;
    s32 heading;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x64) = 0x20;
        actor[0xA]++;
        *(s16 *)(work + 4) = 0x28;
    case 1:
        *(s16 *)(actor + 0x56) = (*(s16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        if (--*(s16 *)(work + 4) == 0) {
            actor[0xA]++;
        }
        break;
    case 2:
        actor[0xAC] = 0;
        actor[0xA]++;
        *(s16 *)(work + 4) = 0x14;
        break;
    case 3:
        heading = *(s16 *)(actor + 0x56) + *(s16 *)(work + 0xA);
        *(s16 *)(work + 0xA) = (*(s16 *)(work + 0xA) + Vec_turn_step(actor + 0x14, player + 0x14, heading & 0xFFF, *(s16 *)(actor + 0x64))) & 0xFFF;
        if (--*(s16 *)(work + 4) == 0) {
            actor[0xA]++;
        }
        break;
    case 4:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Three-step wait: start an action, switch to action 8 when Moji flag 0x200000 is up, go back a step when the animation ends. */
void func_80110344(void *arg) {
    u8 step = actor_8010A914[0xA];

    switch (step) {
    case 0:
        actor_8010A914[0xA] = step + 1;
        actor_8010A914[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010A914[0xAC] = 8;
            actor_8010A914[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor_8010A914 + 0xA7) < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

extern void (*Actor07_r7_mode_tbl[])(u8 *, void *, u8 *);
extern s8 Scene_work;

/* Runs the actor's step and draws its shadow. */
void Actor07_r7_main(u8 *actor) {
    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    Actor07_r7_mode_tbl[actor[8]](actor, &Scene_work, actor + 0x348);
    Shadow_queue_obj((UpdateActor *)actor, 0x100, 0x200, 0);
}

/* Sets the actor's colours, rests it on the floor and arms its motion. */
void Actor07_r7_init(u8 *actor, s32 unused, u8 *motion) {
    s32 y;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = *(u16 *)(actor + 0x16) + func_80048E6C(actor) - 0x4C0;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s32 *)(motion + 4) = 0x88000;
    *(s16 *)(motion + 0) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor07_r7_play(UpdateActor *arg0, void *arg1, void *arg2) {
    s32 temp_v1;
    u16 temp_v0;

    temp_v1 = M2C_FIELD(arg2, s32 *, 4);
    if (temp_v1 > 0x8000) {
        arg0->pos.y += temp_v1 >> 0x10;
        arg0->fixed.y += M2C_FIELD(arg2, s32 *, 4);
        temp_v0 = M2C_FIELD(arg2, u16 *, 0) + 1;
        M2C_FIELD(arg2, u16 *, 0) = temp_v0;
        if ((s16) temp_v0 == 0x10) {
            M2C_FIELD(arg2, u16 *, 0) = 0U;
            M2C_FIELD(arg2, s32 *, 4) = (s32) (M2C_FIELD(arg2, s32 *, 4) - 0x8000);
        }
    } else if ((M2C_FIELD(arg1, u8 *, 9) == 4) && (M2C_FIELD(arg1, s32 *, 0x10) >= 0x79)) {
        M2C_FIELD(arg2, s16 *, 8) = 0;
        M2C_FIELD(arg2, s16 *, 0xA) = 0xE;
        M2C_FIELD(arg2, s16 *, 0xC) = 0;
        arg0->routine += 1;
    }
    Obj_anim_step(arg0);
}

/* Accelerates the scroll until it reaches its limit, then drives the actor. */
void Actor07_r7_mode2(u8 *actor, u8 *params, u8 *motion) {
    if (params[7] == 0) {
        if (*(s16 *)(motion + 8) < 0x600) {
            s32 count = *(u16 *)(motion + 0xC);

            *(s16 *)(motion + 8) += *(u16 *)(motion + 0xA);
            *(u16 *)(motion + 0xC) = ++count;
            if (!(count & 3)) {
                *(u16 *)(motion + 0xA) += 0x14;
            }
        } else {
            *(u16 *)(motion + 8) = 0x600;
            *(u16 *)(motion + 0xA) = 0xE;
            *(u16 *)(motion + 0xC) = 0;
            params[7] = 1;
        }
    }
    if (params[9] == 6 && *(s32 *)(params + 0x10) > 0xA) {
        actor[8]++;
    }
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800130 = *(u16 *)(motion + 8);
    Obj_model_build_yaw(actor);
}

void Obj_anim_step_pose(u8 *);
void Obj_model_build_yaw(u8 *);

/* Shrinks the effect size over time and ends the actor's state once its owner is done. */
void Actor07_r7_mode3(u8 *actor, u8 *owner, u8 *fade) {
    s16 size;
    s32 unused[1];

    size = *(s16 *)(fade + 8);
    if (size > 0) {
        s32 count = *(u16 *)(fade + 0xC);
        s32 speed = *(u16 *)(fade + 0xA);
        count++;
        *(s16 *)(fade + 8) = size - speed;
        *(u16 *)(fade + 0xC) = count;
        if (!(count & 3)) {
            *(u16 *)(fade + 0xA) += 0x14;
        }
    } else {
        *(s16 *)(fade + 8) = 0;
    }
    if (owner[9] == 6 && *(s32 *)(owner + 0x10) >= 0x33) {
        *(s16 *)fade = 0;
        *(s32 *)(fade + 4) = 0x10000;
        actor[8]++;
    }
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800130 = *(u16 *)(fade + 8);
    Obj_model_build_yaw(actor);
}

/* Lifts the actor by a growing amount. */
void Actor07_r7_mode4(u8 *actor, s32 unused, u8 *state) {
    s32 rise = *(s16 *)(state + 6);

    *(u16 *)(actor + 0x16) -= rise;
    *(s32 *)(actor + 0x20) -= *(s32 *)(state + 4);
    if ((s16)++*(u16 *)state == 5) {
        *(u16 *)state = 0;
        *(s32 *)(state + 4) += 0x8000;
    }
    Obj_anim_step((UpdateActor *)actor);
}

extern void (*Actor0C_r6_mode_tbl[])(UpdateActor *);

/* Per-frame update: saves the transform, runs the routine, animates, shades. */
void Actor0C_r6_main(UpdateActor *actor) {
    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    Actor0C_r6_mode_tbl[actor->routine](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else if (actor->state.flags & 1) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq0);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0C_r6_init(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s8 *, 2) = 0xC;
    M2C_FIELD(arg0, s16 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s16 *, 0x348) = 1;
    M2C_FIELD(arg0, s32 *, 0x34C) = 0;
    Obj_anim_set(arg0, 9, 0);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Picks the pose for the new phase, then runs that phase. */
void Actor0C_r6_play(u8 *actor) {
    u8 *state = actor + 0x348;
    s32 count;

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        *(s16 *)(actor + 0x34C) = 0;
        switch (actor[0xA]) {
        case 0:
            actor[0xAC] = 9;
            actor[0x110] = 7;
            *(s16 *)(actor + 0x44) = 0xC0;
            Obj_move_by_heading(actor, 0xC0, 0, 0);
            break;
        case 1:
            actor[0xAC] = 0;
            actor[0x110] = 6;
            *(s16 *)(actor + 0x44) = 0;
            break;
        case 2:
            actor[0xAC] = 9;
            actor[0x110] = 7;
            break;
        }
    } else {
        count = *(u16 *)(actor + 0x34C) + 1;
        *(s16 *)(actor + 0x34C) = count;
        switch (actor[0xA]) {
        case 0:
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
            break;
        case 1:
            if ((s16)count == 5 || (s16)count == 0xF) {
                actor[0x110] = 7;
            }
            if (*(s16 *)(state + 4) == 0xA || *(s16 *)(state + 4) == 0x14) {
                actor[0x110] = 6;
            }
            break;
        case 2:
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x100) & 0xFFF;
            break;
        }
    }
}

M2C_UNK Big_actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor0C_r6_mode2(void) {
    Big_actor_free();
}

extern void (*D_80131364[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131364[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 D_80131374[];
/* Set up the actor: flags, drawing values and starting height. */
void func_80110C64(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80131374;
    height = func_80048E6C(&actor->flags);
    actor->pos.y = height;
    actor->fixed.y = height << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void func_80110C64(UpdateActor *);
void func_80111450(UpdateActor *, s32);
void func_80111430(UpdateActor *, s32);
u8 func_8011161C(FlyingActor *actor, u32 *height);
void func_801112E0(UpdateActor *, u32);
void func_80111368(UpdateActor *);
void func_801115A8(UpdateActor *, u32);

RODATA_FILE(05);
void func_80110D38(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80110C64, func_80111450, func_80111430,
                         func_8011161C, func_801112E0, func_80111368,
                         func_801115A8);
}

s32 func_80111478(UpdateActor *);

void func_80111178(UpdateActor *actor) {
    updateTalkingActor(actor, func_80110C64, func_80111478, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_801112E0(UpdateActor *actor, u32 mask) {
    u8 *work = (u8 *)actor;
    s32 flags = mask;
    u8 *st = work + 0x348;
    s32 rate = M2C_FIELD(work, u16 *, 0x362);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        flags >>= 0xC;
        if (flags & 1) {
            rate = 0x10;
        }
        if (flags & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(st, s16 *, 0x18) = 0;
    M2C_FIELD(st, s16 *, 0x1A) = rate;
    M2C_FIELD(st, s16 *, 0x1C) = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Chooses the routine from the distance to the player. */
void func_80111368(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            func_80111450(actor, 0);
            func_80111430(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        func_80111450(actor, 0);
        func_80111430(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_80111430(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_80111450(UpdateActor *actor, s32 flag) {
    if (flag & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80137E80;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80111478(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80137E80.x = actor->head.x;
        D_80137E80.y = actor->head.y - 0x20;
        D_80137E80.z = actor->head.z;
        Camera_shot_start(&D_80137E80, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*D_80117104[])(void);
extern void (*D_80117140[])(void);
extern void (*D_80117460[])(void);
extern void (*D_8011734C[])(void);
extern void (*D_801170E0[])(void);
extern void (*D_801171D8[])(void);

/* ST03 ovl0, second high-duplicate cluster (119 functions).
 * 7 functions in this range use jump tables and MUST stay INCLUDE_ASM: a C
 * file's .rodata can only be a TAIL of the rodata section, so C-ifying a switch
 * here would shift every jump table after it.
 *
 * The tail-call wrappers below are the single most duplicated shape in the game:
 * the Shot_free one appears 6x in ST03 and 60x across all level files.
 * `void f(void)` and `void f(WORK *p) { callee(p); }` are byte-indistinguishable
 * here ($a0 is already in place), so the parameter is not recoverable from the
 * bytes; the void form is used for consistency.
 *
 * Mirror lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* Merged from the three handlers in this cluster. NOTE: the 0x38 identifier
 * block is declared 8 bytes, not 0x10 -- only its OFFSET matters for codegen
 * (it is just passed as a pointer), and 0x10 would overlap unk46 at 0x46. */
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;

extern s32  rand(void);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  Sce_flag_test(s32);

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */

extern void  Sound_call2(s32, s16 *);

void func_801115A8(UpdateActor * arg0_, u32 arg1_) {
    ENEMY_WORK * work = (ENEMY_WORK *)arg0_;
    s32 enable = (s32)arg1_;
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            work->routine = 8;
        }
    }
}

void Actor_free(void *actor);
s32 func_80048DAC(s16 *position);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_8011161C(FlyingActor *actor, u32 *height) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

void func_8011168C(ENEMY_WORK *work) {
    work->unk46 += 4;
    work->speed += 0x20;
    if (work->speed > 0x400) {
        work->speed = 0x400;
    }
    Obj_anim_step_pose(work);
    Obj_model_build_rot(work);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } PoseVec16;
typedef struct { s32 x, y, z, pad; } PoseVec32;
extern void (*D_8013136C[])();

void func_801116F0(u8 *actor) {
    *(PoseVec16 *)(actor + 0x2C) = *(PoseVec16 *)(actor + 0x14);
    *(PoseVec32 *)(actor + 0x34) = *(PoseVec32 *)(actor + 0x1C);
    *(PoseVec16 *)(actor + 0x5C) = *(PoseVec16 *)(actor + 0x54);
    D_8013136C[actor[8]](actor);
}

void Obj_anim_set();

typedef struct { s16 x, y, z, pad; } Vec16_8010C560;
typedef struct { s32 x, y, z, pad; } Vec32_8010C560;

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010C560 pos;
    Vec32_8010C560 fixed;
    u8 pad2C[0x1A];
    s16 speedY;
    u8 pad48[0x2C];
    u8 airborne;
} Actor_8010C560;

/* Starts a hop: picks one of four animations at random, lifts the actor a
   little, gives it an upward speed, plays a sound and moves on. */
void func_8011178C(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))func_80110C64)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))func_80111450)(actor, 1);
    ((void (*)(void *, s32))func_80111430)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_80111820(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!func_8011161C(actor, &height)) {
        Obj_anim_step(actor);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80111898;
typedef struct { s32 x, y, z, pad; } Fixed_80111898;
typedef struct { s32 m[8]; } Matrix_80111898;

typedef struct Actor_80111898 Actor_80111898;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad04[4];
    u16 color;
    u8 pad0A[2];
    Vec_80111898 markPos;
    s32 hit;
    u8 pad18[0x34 - 0x18];
    Actor_80111898 *owner;
    u8 pad38[8];
    s16 bend[2];
    Actor_80111898 *rider;
    s32 joint;
} Work_80111898;

struct Actor_80111898 {
    u8 flags;
    u8 area;
    u8 pad02[6];
    u8 state;
    u8 pad09[6];
    u8 drawFlags;
    u8 pad10[4];
    Vec_80111898 pos;
    Fixed_80111898 fixed;
    Vec_80111898 lastPos;
    Fixed_80111898 lastFixed;
    u8 pad44[0x10];
    Vec_80111898 rot;
    Vec_80111898 lastRot;
    u8 pad64[0xAC - 0x64];
    u8 anim;
    u8 lastAnim;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec_80111898 parts[13];
    Matrix_80111898 matrices[10];
    Work_80111898 work;
};

#define ANGLES_80111898 ((Vec_80111898 *)0x1F800120)

/* Runs one jointed enemy for a frame: remembers its pose, follows its carrier, runs its state, bends its joints and draws it. */
void Actor1A_main(void *arg) {
    extern void (*Actor1A_mode_tbl[])();
    extern Matrix_80111898 D_80137E90;
    extern Matrix_80111898 D_80137EB0;
    extern Matrix_80111898 D_80137ED0;
    extern Matrix_80111898 D_80137EF0;
    extern Matrix_80111898 D_80137F10;
    s32 RotMatrix();
    void Vec_fixed_to_short();
    void Obj_anim_set_pose();
    extern s32 MulMatrix0();
    extern s32 TransposeMatrix();
    Actor_80111898 *actor = arg;
    Work_80111898 *work;

    if (actor->state == 0) {
        Actor1A_mode_tbl[0]();
    }
    actor->lastAnim = actor->anim;
    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastRot = actor->rot;
    work = &actor->work;
    if (actor->drawFlags & 2) {
        actor->tint = 0x7FFF;
        actor->drawFlags &= ~2;
    } else {
        actor->tint = 0x4210;
    }
    work->random = rand();
    if (work->flags & 0x20) {
        actor->pos = work->owner->parts[0];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->rot.y = (actor->rot.y + (work->owner->rot.y - work->owner->lastRot.y)) & 0xFFF;
    }
    Actor1A_mode_tbl[actor->state](actor);
    if (actor->lastAnim != actor->anim) {
        ((void (*)(void *, s32, s32))Obj_anim_set_pose)(actor, actor->anim, 0);
    } else {
        Obj_anim_step_pose((u8 *)actor);
    }
    if (work->flags & 4) {
        for (work->joint = 3; work->joint < 7; work->joint += 2) {
            ANGLES_80111898[work->joint].x = work->bend[work->joint >> 2];
            ANGLES_80111898[work->joint].y = 0;
            ANGLES_80111898[work->joint].z = 0;
            RotMatrix(ANGLES_80111898, &D_80137E90);
            TransposeMatrix(&D_80137E90, &D_80137EB0);
            RotMatrix(&ANGLES_80111898[work->joint], &D_80137ED0);
            MulMatrix0(&D_80137E90, &D_80137ED0, &D_80137EF0);
            MulMatrix0(&D_80137EB0, &actor->matrices[work->joint], &D_80137F10);
            MulMatrix0(&D_80137EF0, &D_80137F10, &actor->matrices[work->joint]);
        }
    }
    Obj_model_build_yaw((u8 *)actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x80, 0x200, 1);
    }
    if (!(work->flags & 0x40)) {
        func_80051B68((void *)actor, 1, -1, 0x1000008);
    }
    if (work->flags & 0x80) {
        work->rider->fixed.x = actor->parts[0].x << 16;
        work->rider->fixed.z = actor->parts[0].z << 16;
        Vec_fixed_to_short(&work->rider->fixed, &work->rider->pos);
    }
    if ((actor->flags & 1) && (work->flags & 8)) {
        work->markPos = actor->parts[0];
        work->markPos.y += 0x38;
        Hit_sphere_add(&work->markPos, 0x100, 0, 0x8000, actor->area, &work->hit, work->color | 0x4880000, 0x800000, 0);
    }
    work->hit = 0;
}
#undef ANGLES_80111898

typedef struct { s16 v[4]; } Vec80111CEC;
extern void *Obj_work_get(s8);
extern u8 D_801313BC[];
extern s32 D_80138024;

// Set the enemy up and give it its attached part.
void Actor1A_init(u8 *actor) {
    u8 *work = actor + 0x328;
    u8 *info;
    u8 *part;
    s32 height;

    if (actor[3] & 0x40) {
        *(s16 *) (actor + 0x328) = 0x200;
    } else {
        *(s16 *) (actor + 0x328) = 0;
    }
    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x58) = 0;
    *(s32 *) (actor + 0x64) = 0;
    *(s32 *) (actor + 0x44) = 0;
    *(s32 *) (actor + 0x48) = 0;
    actor[0] |= 2;
    actor[3] &= 0x1F;
    *(u16 *) (actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    actor[0xC] &= 0xF0;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s32 *) (work + 4) = 0;
    *(s32 *) (work + 8) = 0;
    *(s32 *) (work + 0x14) = 0;
    *(s32 *) (work + 0x18) = 0;
    *(u16 *) work |= 0xB2;
    info = Obj_work_get(*(s8 *) (actor + 0xD));
    *(u8 **) (work + 0x34) = info;
    Sight_probe_init(work + 0x24, Actor_param_tbl[info[2]][0xF], -0x60);
    *(u8 **) (work + 0x3C) = work + 0x40;
    *(s16 *) (work + 0x40) = 0;
    *(s16 *) (work + 0x42) = 0;
    *(s32 *) (work + 0x48) = 0;
    *(s32 *) (work + 0x4C) = 0;
    *(s32 *) (work + 0x50) = 0;
    *(s32 *) (work + 0x54) = 0;
    *(s32 *) (work + 0x58) = 0;
    *(s32 *) (work + 0x5C) = 0;
    *(s16 *) (work + 0x38) = 0;
    *(s16 *) (actor + 0x6E) = 0;
    *(s16 *) (actor + 0xB0) = 0;
    *(s16 *) (actor + 0xB2) = 0;
    *(u8 **) (actor + 0x78) = D_801313BC;
    *(s32 *) (actor + 0x10) = 0;
    height = func_80048E6C(actor);
    *(s16 *) (actor + 0x16) = height;
    *(s32 *) (actor + 0x20) = height << 16;
    if ((*(u8 **) (work + 0x34))[0xF] & 4) {
        actor[8] = 5;
        actor[9] = 4;
        *(s16 *) (actor + 0xA) = 0;
    } else {
        s32 type = actor[3];

        actor[8] = 1;
        if (type == 2) {
            actor[9] = 3;
            D_80138024 = type;
            *(s16 *) (actor + 0xA) = 0;
        } else {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
        }
    }
    Obj_anim_set(actor, 0, 0);
    *(s16 *) (actor + 0x15E) = 0x4210;
    part = Actor_alloc();
    *(u8 **) (work + 0x44) = part;
    if (part) {
        part[0] = 1;
        (*(u8 **) (work + 0x44))[2] = 0;
        (*(u8 **) (work + 0x44))[3] = 0x40;
        *(s32 *) (*(u8 **) (work + 0x44) + 8) = 0;
        *(s32 *) (*(u8 **) (work + 0x44) + 0xC) = 0;
        *(s32 *) (*(u8 **) (work + 0x44) + 0x1C) = *(s16 *) (actor + 0x180) << 16;
        *(s32 *) (*(u8 **) (work + 0x44) + 0x20) = (*(s16 *) (actor + 0x182) - 0x180) << 16;
        *(s32 *) (*(u8 **) (work + 0x44) + 0x24) = *(s16 *) (actor + 0x184) << 16;
        Vec_fixed_to_short(*(u8 **) (work + 0x44) + 0x1C, *(u8 **) (work + 0x44) + 0x14);
        *(Vec80111CEC *) (*(u8 **) (work + 0x44) + 0x54) = *(Vec80111CEC *) (actor + 0x54);
    }
}

RODATA_FILE(06);
/* Checks for the player, runs the current routine, picks the next routine when it has ended, and counts two timers down. */
void Actor1A_play(u8 *actor) {
    typedef struct {
        u16 flags;
        u8 pad02[8];
        s16 wait;
        u8 pad0C[0x2C];
        s16 cooldown;
    } HunterWork;
    HunterWork *work = (HunterWork *)(actor + 0x328);
    s32 Sight_probe_check_heading();
    extern void (*Actor1A_act_tbl[])();
    extern s32 D_80138078;
    extern s32 D_80138080;

    if (Sight_probe_check_heading(actor + 0x34C, actor, *(s16 *)(actor + 0x56)) != 0) {
        work->flags |= 0x100;
    } else {
        work->flags &= 0xFEFF;
    }
    Actor1A_act_tbl[actor[9]](actor);
    if (work->flags & 1) {
        switch (actor[9]) {
        case 7:
            D_80138078 = 0;
            D_80138080 = 0xF0;
            /* fallthrough */
        case 0:
        case 6:
        case 8:
            if ((actor[0xE] & 1) || (work->flags & 0x100) || (actor[0xF] & 1)) {
                actor[9] = 6;
                actor[0xF] &= 0xFE;
            } else {
                actor[9] = 0;
            }
            break;
        case 1:
        case 3:
            if ((actor[0xE] & 1) || (work->flags & 0x100) || (actor[0xF] & 1)) {
                actor[9] = 3;
                actor[0xF] &= 0xFE;
            } else {
                actor[9] = 1;
                actor[0xF] &= 0xFE;
            }
            break;
        }
        *(s16 *)(actor + 0xA) = 0;
        work->flags &= 0xFFFE;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->cooldown != 0) {
        work->cooldown--;
    }
}

/* Runs the current step and counts down the two cooldowns. */
void Actor1A_mode5(u8 *work) {
    extern void (*Actor1A_act_tbl[])(u8 *);
    s32 Sight_probe_check_heading(u8 *, u8 *, s32);
    u8 *state = work + 0x328;
    s16 timer;
    s16 other;

    if (Sight_probe_check_heading(work + 0x34C, work, *(s16 *)(work + 0x56)) != 0) {
        *(u16 *)(work + 0x328) |= 0x100;
    } else {
        *(u16 *)(work + 0x328) &= 0xFEFF;
    }
    Actor1A_act_tbl[work[9]](work);
    if (*(u16 *)state & 1) {
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        *(u16 *)state &= 0xFFFE;
    }
    timer = *(s16 *)(state + 0xA);
    if (timer != 0) {
        *(s16 *)(state + 0xA) = timer - 1;
    }
    other = *(s16 *)(state + 0x38);
    if (other != 0) {
        *(s16 *)(state + 0x38) = other - 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor1A_free(void *arg0) {
    Actor_free(arg0);
    Actor_free(M2C_FIELD(arg0, void **, 0x36C));
}

void Actor1A_act1();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor1A_act0(void) {
    Actor1A_act1();
}

#include "stage_launch_vec.h"
extern LaunchSVec D_80137F30;
extern LaunchVec D_80137F38;

/* Aims at the target, spins for a while, then marks itself done. */
/* Old-style because a caller above passes nothing. The line below lets the
   tool retype the earlier declaration to void:
void Actor1A_act1() {
*/
void Actor1A_act1(work)
    u8 *work;
{
    u8 *part = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0;
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 0x20;
        D_80137F30 = *(LaunchSVec *)(*(u8 **)(work + 0x35C) + 0x14);
        D_80137F38 = *(LaunchVec *)(*(u8 **)(work + 0x35C) + 0x1C);
        Vec_move_by_heading(&D_80137F30, &D_80137F38, *(s16 *)(*(u8 **)(work + 0x35C) + 0x56), 0x100, 0, 0);
        *(s16 *)(work + 0x66) = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(work + 0x14, &D_80137F30, *(s16 *)(work + 0x56), 0x800) >> 5;
    case 1:
        if (--*(s16 *)(part + 4) < 0) {
            work[0xA]++;
            *(u16 *)(work + 0x56) = *(u16 *)(*(u8 **)(part + 0x34) + 0x56);
        } else {
            *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        }
    case 2:
        if ((*(u16 *)part & 0x100) || (work[0xF] & 1) || (work[0xE] & 1)) {
            *(u16 *)part |= 1;
        }
        break;
    }
}

/* Sends the part flying after its wind-up, then leaves a burst. */
void Actor1A_act2(u8 *actor) {
    u8 *work = actor + 0x328;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xA;
        *(u16 *)(actor + 0x56) = *(u16 *)(*(u8 **)(actor + 0x35C) + 0x56);
        *(s16 *)(actor + 0x32C) = 0x3C;
        *(s16 *)(actor + 0x330) = 0;
        *(u16 *)(actor + 0x328) |= 0x40;
        func_80052528(actor);
        (*(u8 **)(actor + 0x36C))[9] = 0xF;
    case 1:
        if (*(s16 *)(work + 4) == 0x2B) {
            *(u16 *)work &= 0xFF7F;
            (*(u8 **)(work + 0x44))[8] = 0;
            (*(u8 **)(work + 0x44))[3] = 1;
            (*(u8 **)(work + 0x44))[4] = 1;
            *(u16 *)(*(u8 **)(work + 0x44) + 0x56) = *(u16 *)(*(u8 **)(work + 0x34) + 0x56);
            *(ActorVector *)(*(u8 **)(work + 0x44) + 0x14) = *(ActorVector *)(actor + 0x188);
            *(s32 *)(*(u8 **)(work + 0x44) + 0x1C) = *(s16 *)(*(u8 **)(work + 0x44) + 0x14) << 16;
            *(s32 *)(*(u8 **)(work + 0x44) + 0x20) = *(s16 *)(*(u8 **)(work + 0x44) + 0x16) << 16;
            *(s32 *)(*(u8 **)(work + 0x44) + 0x24) = *(s16 *)(*(u8 **)(work + 0x44) + 0x18) << 16;
            Obj_move_by_heading(*(u8 **)(work + 0x44), -0x300, -0x400, 0);
            Sound_call2(0xE4, (s16 *)(actor + 0x14));
        }
        if (--*(s16 *)(work + 4) < 0) {
            if (actor[0xF] & 0x40) {
                D_80138094->step = 3;
                *(s16 *)((u8 *)D_80138094 + 0xA) = 0;
                D_80138094->pos = *(ActorVector *)(actor + 0x14);
                D_80138094->fixed = *(ActorFixed *)(actor + 0x1C);
            }
            if ((*(u8 **)(work + 0x4C) = Effect_alloc()) != 0) {
                (*(u8 **)(work + 0x4C))[0] = 5;
                (*(u8 **)(work + 0x4C))[2] = 0x80;
                (*(u8 **)(work + 0x4C))[3] = 0x42;
                *(ActorVector *)(*(u8 **)(work + 0x4C) + 0x38) = *(ActorVector *)(actor + 0x180);
            }
            if (*(u16 *)work & 0x200) {
                Actor_free(actor);
            }
            actor[0xF] = 0;
            actor[0] &= 0xFC;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_801126CC;
typedef struct {
    u8 kind, pad1, type, slot;
    u8 pad4[6];
    u8 step;
    u8 padB[4];
    u8 bits;
    u8 pad10[4];
    Vec_801126CC pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x2E];
    s16 angle;
    u8 pad58[0xC];
    s16 heading, pitch;
    u8 pad68[0x18];
    u32 distance;
    u8 pad84[0xFC];
    Vec_801126CC parts[1];
} Actor_801126CC;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 delay, unk6, unk8;
    u8 padA[0x2E];
    s16 busy, arm;
    s16 *aim;
    s16 aims[2];
    u8 pad44[0xC];
    Actor_801126CC *shot;
    u8 *player;
} Work_801126CC;
/* Turns the actor and one of its two arms to the player, fires from that arm on its turn, then passes the turn on. */
void Actor1A_act3(void *arg) {
#define actor ((Actor_801126CC *)arg)
#define ABS_801126CC(x) ((x) < 0 ? -(x) : (x))
    s16 Vec_pitch_step();
    void Sight_probe_reset();
    extern u8 D_801313D4[];
    Work_801126CC *work = (Work_801126CC *)((u8 *)actor + 0x328);
    s32 turn;
    s16 tilt;

    work->player = (u8 *)&Player_work;
    switch (actor->step) {
    case 0:
        actor->step = 1;
        work->unk8 = 0;
        work->flags |= 4;
        Sight_probe_reset((u8 *)work + 0x24);
        work->unk6 = 0x5A;
        ((Actor_801126CC *)D_801380A0[0])->bits |= 1;
        ((Actor_801126CC *)D_801380A0[1])->bits |= 1;
        ((Actor_801126CC *)D_801380A0[2])->bits |= 1;
    case 1:
        if (((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, work->player + 0x14, actor->angle, 0x800) < 0) {
            work->arm = 3;
            work->aim = &work->aims[0];
        } else {
            work->arm = 5;
            work->aim = &work->aims[1];
        }
        actor->step = 2;
    case 2:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->parts[work->arm], work->player + 0x3E8, actor->angle, 0x20);
        actor->angle = (actor->angle + turn) & 0xFFF;
        tilt = ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->parts[work->arm], work->player + 0x3E8, *work->aim, 0x10);
        *work->aim = (*work->aim + tilt) & 0xFFF;
        if (work->busy == 0 && ABS_801126CC((s16)turn) < 0x20 && ABS_801126CC((s16)tilt) < 0x10) {
            actor->step = 3;
            work->delay = D_801313D4[actor->slot];
        }
        break;
    case 3:
        *work->aim = (*work->aim + ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->parts[work->arm], work->player + 0x3E8, *work->aim, 0x10)) & 0xFFF;
        if (D_80138024 == actor->slot && work->busy == 0 && actor->distance < 0xC80000) {
            work->shot = (Actor_801126CC *)Shot_alloc();
            if (work->shot != NULL) {
                work->shot->kind = 1;
                work->shot->type = 0x2E;
                if (work->arm == 3) {
                    work->shot->slot = 0x40;
                } else {
                    work->shot->slot = 0x41;
                }
                work->shot->heading = actor->angle;
                work->shot->pitch = (*work->aim + 0x400) & 0xFFF;
                work->shot->pos = actor->parts[work->arm];
                work->shot->fixedX = work->shot->pos.x << 16;
                work->shot->fixedY = work->shot->pos.y << 16;
                work->shot->fixedZ = work->shot->pos.z << 16;
                work->busy = 5;
                ((void (*)(s32, void *))Sound_call2)(0xE3, &actor->pos);
            }
        }
        if (work->delay != 0) {
            work->delay--;
        } else if (D_80138024 == actor->slot) {
            actor->step++;
            work->delay = 0x1E;
        } else {
            work->flags |= 1;
            actor->bits &= ~1;
        }
        break;
    case 4:
        if (--work->delay < 0) {
            D_80138024 = (D_80138024 + 1) % 3;
            work->flags |= 1;
            actor->bits &= ~1;
        }
        break;
    }
#undef ABS_801126CC
#undef actor
}

#include "stage_gunner_80112b58.h"

/* Gun turret: turns the nearer gun at the player and fires bursts. Its hatch opens when the player is close in front. */
void Actor1A_act6(void *arg) {
#define actor ((GunnerActor_80112B58 *)arg)
#define ABS_80112B58(x) ((x) < 0 ? -(x) : (x))
    extern u32 D_801313C8[];
    extern u8 D_801313D8[];
    s16 Vec_pitch_step();
    s32 Vec_facing_check_fixed();
    M2C_UNK Sight_probe_reset(void *);
    GunnerWork_80112B58 *work = (GunnerWork_80112B58 *)((u8 *)arg + 0x328);
    s16 turn;
    s16 tilt;

    work->player = (u8 *)&Player_work;
    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        work->flags |= 4;
        work->x8 = 0;
        Sight_probe_reset(work->x24);
        work->rest = 0x5A;
    case 1:
        if (((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, work->player + 0x14, actor->rot.y, 0x800) < 0) {
            work->gun = 3;
            work->pitch = &work->leftPitch;
        } else {
            work->gun = 5;
            work->pitch = &work->rightPitch;
        }
        actor->phase = 2;
    case 2:
        turn = Vec_turn_step(&actor->joints[work->gun], work->player + 0x3E8, actor->rot.y, 0x20);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        tilt = ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->joints[work->gun], work->player + 0x3E8, *work->pitch, 0x10);
        *work->pitch = (*work->pitch + tilt) & 0xFFF;
        if (work->delay == 0 && ABS_80112B58(turn) < 0x20 && ABS_80112B58(tilt) < 0x10) {
            actor->phase = 3;
            work->timer = D_801313D8[actor->level];
        }
        break;
    case 3:
        *work->pitch = (*work->pitch + Vec_pitch_step(&actor->joints[work->gun], work->player + 0x3E8, *work->pitch, 0x10)) & 0xFFF;
        if (work->delay == 0 && actor->distance < D_801313C8[actor->level]) {
            work->shot = Shot_alloc();
            if (work->shot != NULL) {
                work->shot->flags = 1;
                work->shot->kind = 0x2E;
                if (work->gun == 3) {
                    ((u8 *)work->shot)[3] = 0x40;
                } else {
                    ((u8 *)work->shot)[3] = 0x41;
                }
                work->shot->turnRate = actor->rot.y;
                work->shot->targetAngle = (*work->pitch + 0x400) & 0xFFF;
                work->shot->pos = actor->joints[work->gun];
                work->shot->fixed.x = work->shot->pos.x << 16;
                work->shot->fixed.y = work->shot->pos.y << 16;
                work->shot->fixed.z = work->shot->pos.z << 16;
                work->delay = 5;
                Sound_call2(0xE3, (s16 *)&actor->pos);
            }
        }
        if (--work->timer < 0) {
            actor->phase = 1;
            work->delay = 0x2D;
            if (!(work->flags & 0x100)) {
                work->flags |= 1;
            }
        }
        break;
    }
    if (!(actor->options & 0x40) && !(work->flags & 0x200)) {
        if (work->rest == 0) {
            switch (actor->hatchPhase) {
            case 0:
                if (actor->distance > 0x200000) {
                    break;
                }
                if (Vec_facing_check_fixed(&actor->fixed, work->base->rot.y, 0x600, work->player + 0x1C, ((UpdateActor *)work->player)->rot.y, 0x800)) {
                    break;
                }
                actor->hatchPhase = 1;
                actor->xE |= 0x88;
                work->hatch->rot = actor->rot;
                work->hatch->pos.y = actor->joints[0].y - 0xD0;
                work->hatch->fixed.y = work->hatch->pos.y << 16;
            case 1:
                actor->hatchPhase = 2;
                actor->hatchTimer = 8;
                actor->action = 1;
                Sound_call2(0xDF, (s16 *)&actor->pos);
            case 2:
                if (--actor->hatchTimer == 0) {
                    actor->hatchPhase = 3;
                    work->hatch->step = 0x11;
                    *(s16 *)((u8 *)work->hatch + 0xA) = 0;
                }
                break;
            case 3:
                if (((s8 *)work->hatch)[0xD] == 1) {
                    actor->hatchPhase = 4;
                    actor->hatchTimer = 8;
                    actor->action = 2;
                }
                break;
            case 4:
                if (--actor->hatchTimer == 0) {
                    actor->hatchPhase = 0;
                    actor->action = 0;
                    actor->xE &= 0x7F;
                    work->rest = 0x5A;
                    actor->xE &= 0xF7;
                }
                break;
            }
        }
    }
    if (work->rest != 0) {
        work->rest--;
    }
#undef actor
#undef ABS_80112B58
}

typedef struct {
    u16 flags;
    u8 pad2[4 - 2];
    s16 timer;
    u8 pad6[8 - 6];
    s16 x8;
} GreetWork_80113100;

typedef struct {
    u8 pad0[9];
    u8 step, substep;
    u8 padB[0xD - 0xB];
    s8 partner;
    u8 xE, xF;
    u8 pad10[0x14 - 0x10];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0xCA - 0xAD];
    s16 delay;
    u8 padCC[0x328 - 0xCC];
    GreetWork_80113100 work;
} GreetActor_80113100;

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 xA;
} GreetLeader_80113100;

/* Turns the actor to face its partner, waits until both are ready, then plays the shared action. */
void Actor1A_act7(GreetActor_80113100 *actor) {
    GreetWork_80113100 *work = &actor->work;
    s16 turn;

    switch (actor->substep) {
    case 0:
        actor->substep = 1;
        actor->action = 1;
        work->x8 = 0;
    case 1:
        turn = Vec_turn_step(&actor->pos, &D_801380A0[actor->partner]->pos, actor->angle, 0x20);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn < 0) {
            break;
        }
        if (turn != 0) {
            break;
        }
        actor->substep = 2;
        actor->xE |= 0x10;
    case 2:
        if (((GreetActor_80113100 *)D_801380A0[actor->partner])->xE & 0x10) {
            actor->substep = 3;
        }
        if (actor->delay != 0) {
            actor->delay--;
        }
        break;
    case 3:
        if (actor->delay == 0) {
            actor->substep = 4;
            actor->action = 2;
            actor->xF |= 0x40;
            work->timer = 8;
            ((GreetLeader_80113100 *)D_80138094)->step = 1;
            ((GreetLeader_80113100 *)D_80138094)->xA = 0;
        } else {
            actor->delay--;
        }
        break;
    case 4:
        if (--work->timer < 0) {
            actor->action = 0;
            actor->xE &= 0xED;
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_aim_vec.h"
#define W4TARGET ((u8 *)D_801380A0[*(s8 *)(work + 0xD)])
#define W4SHOT (*(u8 **)(state + 0x44))
/* Turns to the target, launches the held shot when lined up, then recovers. */
void Actor1A_act8(u8 *work) {
    u8 *state = work + 0x328;
    s16 turn;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 8;
        work[0xE] |= 0x80;
    case 1:
        turn = Vec_turn_step(work + 0x14, W4TARGET + 0x14, *(s16 *)(work + 0x56), 0x20);
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
        if (*(s16 *)(state + 4) == 0) {
            if (turn >= 0) {
                if (turn == 0) {
                if (W4TARGET[0xE] & 0x50) {
                    work[0xA] = 2;
                    W4SHOT[0xE] = work[0xD];
                    *(AimRot *)(W4SHOT + 0x54) = *(AimRot *)(work + 0x54);
                    *(s16 *)(W4SHOT + 0x16) = *(u16 *)(work + 0x182) - 0xD0;
                    *(s32 *)(W4SHOT + 0x20) = *(s16 *)(W4SHOT + 0x16) << 16;
                    W4SHOT[9] = 0x12;
                    *(s16 *)(W4SHOT + 0xA) = 0;
                }
            }
            }
        } else {
            (*(s16 *)(state + 4))--;
        }
        break;
    case 2:
        if (*(s8 *)(*(u8 **)(work + 0x36C) + 0xD) == 1) {
            work[0xA] = 3;
            work[0xAC] = 2;
            *(s16 *)(work + 0x32C) = 8;
            work[0xE] |= 0x10;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 0x32C) < 0) {
            work[0xAC] = 0;
            work[0xE] &= 0x7F;
            *(u16 *)(work + 0x328) |= 1;
            work[0xE] &= 0xED;
        }
        break;
    }
}

s16 Vec_pitch_step();

/* Turns the body and both parts toward the target until all face it. */
void Actor1A_act4(u8 *actor) {
    u8 *st = actor + 0x328;
    s16 turn;
    s16 left;
    s16 right;

    *(void **)(actor + 0x37C) = &Player_work;
    switch (actor[0xA]) {
    case 0:
        if (!((*(u8 **)(actor + 0x35C))[0xF] & 8)) {
            break;
        }
    case 1:
        actor[0xA]++;
        *(u16 *)st |= 4;
        *(s16 *)(st + 0x38) = 7;
        *(s16 *)(st + 8) = 0;
        Sound_call2(0xE1, (s16 *)(actor + 0x14));
        Sound_call2(0xE2, (s16 *)(actor + 0x14));
    case 2:
        turn = Vec_turn_step(actor + 0x14, (void *)(*(s32 *)(st + 0x54) + 0x3E8), *(s16 *)(actor + 0x56), 0x80);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        left = Vec_pitch_step(actor + 0x198, *(s32 *)(st + 0x54) + 0x3E8, *(s16 *)(st + 0x40), 0x80);
        *(u16 *)(st + 0x40) = (*(u16 *)(st + 0x40) + left) & 0xFFF;
        right = Vec_pitch_step(actor + 0x1A8, *(s32 *)(st + 0x54) + 0x3E8, *(s16 *)(st + 0x42), 0x80);
        *(u16 *)(st + 0x42) = (*(u16 *)(st + 0x42) + right) & 0xFFF;
        if (turn == 0 && left == 0 && right == 0) {
            actor[9] = 5;
            *(u16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

typedef struct {
    /* 0x00 */ u8 pad00[0xF];
    /* 0x0F */ u8 flags;
} Switch_8011366C;

typedef struct {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad06[2];
    /* 0x08 */ s16 speed;
    /* 0x0A */ u8 pad0A[0x2A];
    /* 0x34 */ Switch_8011366C *trigger;
} Work_8011366C;

typedef struct {
    /* 0x000 */ u8 pad00[8];
    /* 0x008 */ u8 routine;
    /* 0x009 */ u8 step;
    /* 0x00A */ u8 phase;
    /* 0x00B */ u8 pad0B[9];
    /* 0x014 */ s16 pos[4];
    /* 0x01C */ u8 pad1C[0x90];
    /* 0x0AC */ u8 anim;
    /* 0x0AD */ u8 padAD[0x27B];
    /* 0x328 */ Work_8011366C work;
} Actor_8011366C;

/* Opens and shuts an actor when its trigger is set, with a sound each way, and leaves when bit 5 is set. */
void Actor1A_act5(Actor_8011366C *actor) {
    Work_8011366C *work = &actor->work;

    switch (actor->phase) {
    case 0:
        if (work->trigger->flags & 0x20) {
            actor->routine = 1;
            actor->step = 3;
            *(s16 *)&actor->phase = 0;
            break;
        }
        if (!(work->trigger->flags & 0x10)) {
            break;
        }
    case 1:
        actor->phase++;
        actor->anim = 1;
        work->timer = 8;
        work->speed = 0;
        work->trigger->flags &= 0xEF;
        Sound_call2(0xDF, actor->pos);
    case 2:
        if (!(work->trigger->flags & 0x10)) {
            break;
        }
        work->trigger->flags &= 0xEF;
    case 3:
        actor->phase = 4;
        actor->anim = 2;
        work->timer = 8;
        work->speed = 0;
        Sound_call2(0xE0, actor->pos);
    case 4:
        if (--work->timer < 0) {
            actor->anim = 0;
            actor->phase = 0;
        }
        break;
    }
}

extern void (*Actor1C_mode_tbl[])();

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 seed;
    /* 0x04 */ u8 pad04[4];
    /* 0x08 */ u16 color;
    /* 0x0A */ u8 pad0A[2];
    /* 0x0C */ ActorVector shadow;
    /* 0x14 */ s32 shadowWork;
    /* 0x18 */ u8 pad18[0x30];
    /* 0x48 */ s8 blend;
    /* 0x49 */ u8 pad49[5];
    /* 0x4E */ u16 wheel;
} Body_801137AC;

/* Updates the rolling actor: runs its routine, turns its wheels by its speed and draws its shadow. */
void Actor1C_main(UpdateActor *actor) {
    void Obj_anim_set_pose(u8 *, s32, s32);
    Body_801137AC *body;

    if (actor->routine == 0) {
        Actor1C_mode_tbl[0]();
    }
    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x30A) = rand();
    Actor1C_mode_tbl[actor->routine](actor);
    body = (Body_801137AC *)((u8 *)actor + 0x308);
    if (actor->prevAction != actor->action) {
        Obj_anim_set_pose((u8 *)actor, actor->action, body->blend);
    } else {
        Obj_anim_step_pose((u8 *)actor);
    }
    body->blend = 0;
    if (body->flags & 0x100) {
        body->wheel = (body->wheel + (-actor->forward >> 2)) & 0xFFF;
    } else {
        body->wheel = (body->wheel + (actor->forward >> 2)) & 0xFFF;
    }
    ((ActorVector *)0x1F800138)->x = body->wheel;
    ((ActorVector *)0x1F800148)->x = body->wheel * 2;
    Obj_model_build_yaw((u8 *)actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 1);
    }
    if ((actor->flags & 1) && (body->flags & 8)) {
        body->shadow = *(ActorVector *)((u8 *)actor + 0x180);
        body->shadow.y -= 0x40;
        Hit_sphere_add(&body->shadow, 0xC8, 0, 0x8000, actor->x1, &body->shadowWork, body->color | 0x4880000, 0x800000, 0);
    }
    body->shadowWork = 0;
}

typedef struct { s16 x, y, z, pad; } Pos_801139EC;
typedef struct { s32 x, y, z, pad; } Fixed_801139EC;
typedef struct { u8 pad00[4]; s16 time; s16 height; u8 pad08[0xC]; } Path_801139EC;

typedef struct {
    u8 flags;
    u8 area;
    u8 kind;
    u8 variant;
    u8 pad04[4];
    union { s32 word; struct { u8 state; u8 mode; s16 step; } part; } action;
    union { s32 word; struct { u8 options; u8 slot; u8 pad0E; u8 drawFlags; } part; } setup;
    s32 unk10;
    Pos_801139EC pos;
    Fixed_801139EC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed;
    u8 pad46[6];
    s16 turnSpeed;
    u8 pad4E[6];
    Pos_801139EC rot;
    u8 pad5C[8];
    union { s32 word; s16 half[2]; } spin;
    u8 pad68[6];
    s16 life;
    u8 pad70[8];
    void *model;
    u8 pad7C[0xB0 - 0x7C];
    s16 lifeShown;
    s16 lifeMax;
    u8 padB4[0x158 - 0xB4];
    s32 blink;
    s16 unk15C;
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Pos_801139EC joint;
} Actor_801139EC;

typedef struct {
    u16 flags;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    u8 pad0C[8];
    s32 hit;
    s32 unk18;
    u8 pad1C[8];
    u8 sight[0x10];
    Actor_801139EC *rider;
    Path_801139EC *path;
    Path_801139EC *pathEnd;
    s16 time;
    s16 unk42;
    s16 height;
    u8 pad46[2];
    u8 unk48;
    u8 lives;
    u8 course;
    u8 unk4B;
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s32 reach;
} Work_801139EC;

/* Sets up a mount and its rider from the kind bits: first state, place, life, sight and, for the racing kinds, the course it follows. */
void Actor1C_init(void *arg) {
    extern u8 *D_80131790[];
    extern s16 D_8013179C[];
    extern u16 D_801317A4[];
    extern s16 D_801317AC[];
    extern u8 D_801317B4[];
    extern u8 D_801317B7[];
    extern u8 D_801317BA[];
    extern u8 D_8013143C[];
    extern s32 D_80138020;
    extern s32 D_80138080;
    extern Actor_801139EC *D_801380B8[];
    Actor_801139EC *actor = arg;
    Work_801139EC *work = (Work_801139EC *)((u8 *)arg + 0x308);

    if (actor->variant & 0x20) {
        actor->action.part.state = 6;
        actor->action.part.mode = 0;
        work->flags = 8;
    } else if (actor->variant & 0x40) {
        actor->action.part.state = 4;
        actor->action.part.mode = 0;
        work->flags = 0x208;
    } else if (!(actor->variant & 0x80)) {
        actor->action.part.state = 1;
        actor->action.part.mode = 5;
        work->flags = 8;
    } else {
        actor->action.part.state = 5;
        actor->action.part.mode = 0;
        work->flags = 0;
    }
    actor->action.part.step = 0;
    work->rider = Actor_alloc();
    if (work->rider != NULL) {
        work->rider->flags = 1;
        work->rider->kind = 0x1A;
        work->rider->variant = actor->variant;
        work->rider->action.word = 0;
        work->rider->setup.word = actor->setup.word;
        work->rider->fixed.x = actor->joint.x << 16;
        work->rider->fixed.y = actor->joint.y << 16;
        work->rider->fixed.z = actor->joint.z << 16;
        work->rider->pos = actor->joint;
        work->rider->setup.part.slot = actor->area;
    } else {
        Actor_free(actor);
        return;
    }
    actor->flags |= 2;
    actor->rot.x = 0;
    actor->variant &= 0x1F;
    actor->rot.y = (actor->setup.part.options << 9) & 0xE00;
    actor->rot.z = 0;
    actor->spin.word = 0;
    if (!(work->flags & 0x200)) {
        actor->speed = D_8013179C[actor->variant];
        actor->turnSpeed = D_801317A4[actor->variant];
        actor->spin.half[1] = D_801317AC[actor->variant];
    }
    actor->setup.part.options &= 0xF0;
    actor->lifeMax = actor->lifeShown = actor->life = Actor_param_tbl[actor->kind][actor->variant + 0xA] << 5;
    actor->model = D_8013143C;
    actor->unk10 = 0;
    actor->pos.y = func_80048E6C((u8 *)actor);
    actor->fixed.y = actor->pos.y << 16;
    actor->tint = 0x4210;
    Obj_model_set((s32)actor, (s32)&actor->variant);
    actor->blink = 0x2000200;
    *(s32 *)&actor->unk15C = 0x200;
    work->flags |= 6;
    work->unk4 = 0;
    work->unk8 = 0;
    work->hit = 0;
    work->unk18 = 0;
    Sight_probe_init(work->sight, Actor_param_tbl[actor->kind][0xF], -0x200);
    if (!(work->flags & 0x200)) {
        work->path = (Path_801139EC *)D_80131790[actor->variant] + D_801317B4[actor->variant];
        work->pathEnd = (Path_801139EC *)D_80131790[actor->variant] + D_801317BA[actor->variant];
        work->lives = 3;
        work->time = work->path->time;
        work->unk42 = 0;
        work->height = work->path->height;
        work->course = D_801317B7[actor->variant];
        D_801380A0[actor->variant] = (void *)work->rider;
        D_801380B8[actor->variant] = actor;
        D_80138080 = 0;
        D_80138020 = *(u8 *)0x1F800000;
        if (actor->variant == 2) {
            D_80138094 = Shot_alloc();
            if (D_80138094 != NULL) {
                ((Actor_801139EC *)D_80138094)->flags = 1;
                ((Actor_801139EC *)D_80138094)->kind = 0xD;
                ((Actor_801139EC *)D_80138094)->variant = 0;
                ((Actor_801139EC *)D_801380A0[1])->setup.part.drawFlags |= 0x40;
            }
        }
    }
    work->unk4C = 0;
    work->unk4E = 0;
    work->unk48 = 0;
    work->unk52 = 0;
    work->reach = 0x140;
    work->unk50 = 0;
    work->unk4B = 0;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
}

RODATA_FILE(07);
typedef struct {
    s16 x, y, z, pad;
} Vec_80113E6C;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 delay;
    u8 padC[0x24 - 0xC];
    u8 beam[0x52 - 0x24];
    s16 rest;
} State_80113E6C;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage;
    u8 step, phase;
    u8 padC;
    u8 partner;
    s8 bitsE;
    u8 bitsF;
    u8 pad10[4];
    Vec_80113E6C pos;
    s32 fixed[4];
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0x308 - 0x58];
    State_80113E6C state;
} Actor_80113E6C;

typedef struct {
    u8 first, second;
} Pair_80113E6C;

/* The update routine of one of a group of enemies. The first of them to run in
   a frame looks for two of the group that are close to each other and sends
   both into a joint action, once. Then the enemy runs the handler of its stage
   and picks the next stage when the handler says it is done. */
void Actor1C_play(void *arg) {
    extern s32 D_80138078;
    extern s32 D_80138020;
    extern s32 D_80138080;
    extern Pair_80113E6C D_801317C0[];
    extern u8 D_801317C8[];
    extern u32 D_80138028[];
    extern UpdateActor *D_801380A0[];
    extern Actor_80113E6C *D_801380B8[];
    extern Actor_80113E6C *D_80137F48;
    extern Actor_80113E6C *D_80137F4C;
    extern Actor_80113E6C *D_80137F50;
    extern Actor_80113E6C *D_80137F54;
    extern void (*Actor1C_act_tbl[])(u8 *);
    extern u8 Player_pos_fixed[];
    extern s16 Player_heading;
    s32 Vec_facing_check_fixed();
    s32 func_80116254(u8 *);
    M2C_UNK func_80116528();
    Actor_80113E6C *actor = arg;
    State_80113E6C *state = &actor->state;
    s32 i;
    s32 dx, dz;

    if (D_80138078 == 0 && D_80138020 != *(u8 *)0x1F800000) {
        if (D_80138080 != 0) {
            D_80138080--;
        } else {
            for (i = 0; i < 3; i++) {
                D_80137F48 = (Actor_80113E6C *)D_801380A0[D_801317C0[i].first];
                D_80137F4C = (Actor_80113E6C *)D_801380A0[D_801317C0[i].second];
                dx = D_80137F48->pos.x - D_80137F4C->pos.x;
                dz = D_80137F48->pos.z - D_80137F4C->pos.z;
                D_80138028[i] = dx * dx + dz * dz;
            }
            for (i = 0; i < 3; i++) {
                if (D_80138028[i] <= 0x7FFFFF) {
                    D_80137F48 = (Actor_80113E6C *)D_801380A0[D_801317C0[i].first];
                    D_80137F4C = (Actor_80113E6C *)D_801380A0[D_801317C0[i].second];
                    D_80137F50 = D_801380B8[D_801317C0[i].first];
                    D_80137F54 = D_801380B8[D_801317C0[i].second];
                    if (((D_80137F48->bitsF | D_80137F4C->bitsF) & 0x40) &&
                        !(D_80137F48->bitsE & 0x4C) && !(D_80137F4C->bitsE & 0x4C)) {
                        D_80137F48->partner = D_801317C0[i].second;
                        D_80137F48->bitsE |= 2;
                        if (D_80137F48->bitsF & 0x40) {
                            D_80137F48->bitsE |= 0x80;
                            D_80137F48->stage = 8;
                            D_80137F50->stage = 0xA;
                        } else {
                            D_80137F48->stage = 7;
                            D_80137F50->stage = 0xA;
                        }
                        *(s16 *)&D_80137F48->step = 0;
                        *(s16 *)&D_80137F50->step = 0;
                        D_80137F4C->partner = D_801317C0[i].first;
                        D_80137F4C->bitsE |= 2;
                        if (D_80137F4C->bitsF & 0x40) {
                            D_80137F4C->bitsE |= 0x80;
                            D_80137F4C->stage = 8;
                            D_80137F54->stage = 0xA;
                        } else {
                            D_80137F4C->stage = 7;
                            D_80137F54->stage = 0xA;
                        }
                        *(s16 *)&D_80137F4C->step = 0;
                        *(s16 *)&D_80137F54->step = 0;
                        D_80138078 = 1;
                        break;
                    }
                }
            }
        }
        D_80138020 = *(u8 *)0x1F800000;
    }
    if (((s32 (*)(void *, void *))Sight_probe_check)(state->beam, actor) != 0) {
        state->flags |= 0x10;
    } else {
        state->flags &= 0xFFEF;
    }
    if (state->flags & 2) {
        func_80116254((u8 *)actor);
    }
    Actor1C_act_tbl[actor->stage]((u8 *)actor);
    if (state->flags & 1) {
        switch (actor->stage) {
        case 1:
            actor->stage = D_801317C8[actor->kind];
            break;
        case 9:
            if (Vec_facing_check_fixed(actor->fixed, actor->angle, 0x400, Player_pos_fixed, Player_heading, 0x800) != 0) {
                func_80116528(actor);
                actor->stage = 5;
            } else {
                state->flags &= 0xFFDF;
                actor->stage = 5;
            }
            break;
        case 5:
            if (!(state->flags & 0x20)) {
                actor->stage = 1;
                break;
            }
        case 4:
            actor->stage = 2;
            break;
        case 3:
            actor->stage = 1;
            break;
        case 10:
            state->flags &= 0xFF7F;
        case 6:
        case 7:
            actor->stage = 5;
            break;
        case 2:
        case 8:
        default:
            actor->stage = 0;
            break;
        }
        *(s16 *)&actor->step = 0;
        state->flags &= 0xFFFE;
    }
    if (state->delay != 0) {
        state->delay--;
    }
    if (state->rest != 0) {
        state->rest--;
    }
}

s32 func_80116254(u8 *actor);
extern void (*Actor1C_act_tbl[])(u8 *);

/* Runs the current action and counts down the two timers. */
void Actor1C_mode5(u8 *work) {
    u8 *state = work + 0x308;

    if (Sight_probe_check((s32)(work + 0x32C), (s32)work)) {
        *(u16 *)(work + 0x308) |= 0x10;
    } else {
        *(u16 *)(work + 0x308) &= 0xFFEF;
    }
    if (*(u16 *)state & 2) {
        func_80116254(work);
    }
    Actor1C_act_tbl[work[9]](work);
    if (*(u16 *)state & 1) {
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        *(u16 *)state &= 0xFFFE;
    }
    if (*(s16 *)(state + 0xA) != 0) {
        (*(s16 *)(state + 0xA))--;
    }
    if (*(s16 *)(state + 0x52) != 0) {
        (*(s16 *)(state + 0x52))--;
    }
}

s32 func_80116380(u8 *actor);

/* Runs the current action and counts down the two timers. */
void func_801144D4(u8 *work) {
    u8 *state = work + 0x308;

    if (Sight_probe_check((s32)(work + 0x32C), (s32)work)) {
        *(u16 *)(work + 0x308) |= 0x10;
    } else {
        *(u16 *)(work + 0x308) &= 0xFFEF;
    }
    if (*(u16 *)state & 2) {
        func_80116380(work);
    }
    Actor1C_act_tbl[work[9]](work);
    if (*(u16 *)state & 1) {
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        *(u16 *)state &= 0xFFFE;
    }
    if (*(s16 *)(state + 0xA) != 0) {
        (*(s16 *)(state + 0xA))--;
    }
    if (*(s16 *)(state + 0x52) != 0) {
        (*(s16 *)(state + 0x52))--;
    }
}

void Shot_free(void *work);

/* Runs the linked object's handler for its type and state. */
void Actor1C_free(u8 *actor) {
    u8 *object;

    Actor_free(actor);
    (*(u8 **)(actor + 0x33C))[8] = 2;
    object = *(u8 **)(actor + 0x33C);
    (*(void (****)(u8 *))0x1F800058)[object[2]][object[4]](object);
    if ((*(u8 **)(actor + 0x33C))[0xF] & 0x40) {
        Shot_free(D_80138094);
    }
}

/* Stops the actor and waits before flagging it done. */
void Actor1C_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x308);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x30C) = 0x3C;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

extern s32 (*D_80131424[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor1C_act1(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(arg0, u8 *, 0xA) = temp_v0;
    D_80131424[temp_v0]();
}

extern s32 (*D_80131430[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor1C_act2(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(arg0, u8 *, 0xA) = temp_v0;
    D_80131430[temp_v0]();
}

extern s16 D_8013179C[];

/* Drifts until something enters its box, then turns to it and closes in. */
void Actor1C_act3(u8 *actor) {
    u8 *state = actor + 0x308;
    u8 *box;
    s16 turn;
    s32 px, pz, left, near;
    s16 width, depth;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        box = *(u8 **)(state + 0x3C);
        width = *(s16 *)(box + 8);
        left = *(s16 *)(box + 4) - (width >> 1);
        px = *(s16 *)(actor + 0x14) - left;
        depth = *(s16 *)(box + 0xA);
        near = *(s16 *)(box + 6) - (depth >> 1);
        pz = *(s16 *)(actor + 0x18) - near;
        if ((u32)px < width && (u32)pz < depth) {
            actor[0xA] = 2;
            goto turning;
        }
        if ((D_8013179C[0] >> 1) < *(s16 *)(actor + 0x44)) {
            *(s16 *)(actor + 0x44) -= *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        break;
    case 2:
    turning:
        if (((*(s16 *)(actor + 0x56) - (s16)Vec_heading(actor + 0x14, state + 0x40) + 0x200) & 0xFFF) < 0x400) {
            actor[0xA] = 3;
        }
    case 3:
        turn = Vec_turn_step(actor + 0x14, state + 0x40, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        if (turn == 0) {
            *(u16 *)state |= 1;
            *(u8 *)(*(u8 **)(state + 0x34) + 0xE) &= 0xFB;
        }
        break;
    }
}

/* Charges the player once inside its range box, else drifts forward. */
void Actor1C_act4(u8 *actor) {
    u8 *st = actor + 0x308;
    u8 *box;
    s16 turn;
    s32 dx, dz, heading;
    s16 width, depth;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) |= 0x100;
    case 1:
        box = *(u8 **)(st + 0x3C);
        width = *(s16 *)(box + 8);
        dx = *(s16 *)(actor + 0x14) - (*(s16 *)(box + 4) - (width >> 1));
        depth = *(s16 *)(box + 0xA);
        dz = *(s16 *)(actor + 0x18) - (*(s16 *)(box + 6) - (depth >> 1));
        if ((u32)dx < width && (u32)dz < depth) {
            actor[0xA] = 2;
        } else {
            if ((*(s16 *)D_8013179C >> 1) < *(s16 *)(actor + 0x44)) {
                *(s16 *)(actor + 0x44) -= *(u16 *)(actor + 0x4C);
            }
            Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
            break;
        }
    case 2:
        heading = *(s16 *)(actor + 0x56);
        turn = Vec_turn_step(actor + 0x14, st + 0x40, (heading + 0x800) & 0xFFF, *(s16 *)(actor + 0x66));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
        if (turn == 0) {
            *(u16 *)st |= 1;
            *(u8 *)(*(u8 **)(st + 0x34) + 0xE) &= 0xFB;
        }
        break;
    }
}

/* Starts a timed pose and switches it when the time runs out. */
void Actor1C_act5(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x308);

    s16 speed;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        speed = D_8013179C[actor[3]];
        *(s16 *)(actor + 0x30C) = 5;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
        *(s16 *)(actor + 0x44) = speed >> 1;
    case 1:
        if ((s16)--work[2] < 0) {
            work[0] |= 1;
            actor[0xAC] = 4;
        }
        break;
    }
}

/* Moves at speed until half the limit is left, then waits. */
void Actor1C_act6(u8 *actor) {
    u8 *state = actor + 0x308;
    s32 speed;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if (((*(u16 *)&D_8013179C[actor[3]] << 16) >> 17) < *(s16 *)(actor + 0x44)) {
            *(s16 *)(actor + 0x44) = *(s16 *)(actor + 0x44) - *(u16 *)(actor + 0x4C);
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 6;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(state + 4) = 0xA;
    case 2:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

// Sink toward the floor, wait, then report done.
void Actor1C_act7(u8 *actor) {
    u8 *work = actor + 0x308;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *) (actor + 0x310) = 0;
        *(u16 *) (actor + 0x308) |= 0x100;
    case 1:
        if (*(s16 *) (actor + 0x44) > D_8013179C[actor[3]] >> 1) {
            *(s16 *) (actor + 0x44) -= *(u16 *) (actor + 0x4C);
            Obj_move_by_heading(actor, -*(s16 *) (actor + 0x44), 0, 0);
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 6;
        *(s16 *) (actor + 0x44) = 0;
        *(s16 *) (work + 4) = 0xA;
    case 2:
        if ((s16) --*(u16 *) (work + 4) < 0) {
            *(u16 *) work |= 1;
        }
        break;
    }
}

/* Walks the path nodes, turning toward the next one and speeding up. */
void func_80114DB8(u8 *work) {
    extern u8 *D_80131790[];
    extern s16 D_8013179C[];
    extern u16 D_801317A4[];
    M2C_UNK Sight_probe_reset(void *);
    s32 func_80115E98();
    M2C_UNK func_80116528();
    u8 *state = work + 0x308;
    u8 *node;
    s32 dx;
    s32 dz;
    s32 found;
    s8 side;
    u8 *owner;

    switch (work[0xB]) {
    case 0:
        work[0xB] = 1;
        *(s16 *)(work + 0x4C) = (s16)D_801317A4[work[3]] >> 1;
        *(s16 *)(work + 0x310) = 0;
        Sight_probe_reset(work + 0x32C);
        *(u16 *)(work + 0x308) &= 0xFEEF;
    case 1:
        node = *(u8 **)(state + 0x38);
        dx = *(s16 *)(work + 0x14) - *(s16 *)(node + 4);
        dz = *(s16 *)(work + 0x18) - *(s16 *)(node + 6);
        if (dx * dx + dz * dz <= 0x1FFFFF) {
            found = func_80115E98(work);
            state[0x49] = *(u16 *)*(u8 **)(state + 0x38);
            *(u8 **)(state + 0x3C) = *(u8 **)(state + 0x38);
            node = D_80131790[work[3]] + *(s8 *)(*(u8 **)(state + 0x38) + (s16)found + 0xC) * 20;
            *(u8 **)(state + 0x38) = node;
            *(u16 *)(state + 0x40) = *(u16 *)(node + 4);
            *(s16 *)(state + 0x42) = 0;
            *(u16 *)(state + 0x44) = *(u16 *)(*(u8 **)(state + 0x38) + 6);
            side = found & 3;
            if (*(s8 *)(state + 0x4A) != side) {
                work[9] = 3;
                *(s16 *)(work + 0xA) = 0;
                owner = *(u8 **)(state + 0x34);
                owner[0xE] |= 4;
            }
            state[0x4A] = side;
            *(u16 *)state &= 0xFFEF;
        } else {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + Vec_turn_step(work + 0x14, state + 0x40, *(s16 *)(work + 0x56), 0x800)) & 0xFFF;
        }
        if (*(s16 *)(work + 0x44) < D_8013179C[work[3]]) {
            *(u16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        }
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), 0, 0);
        if (*(s16 *)(state + 0x52) == 0 && (*(u16 *)state & 0x10)) {
            *(u16 *)state |= 0x21;
            func_80116528(work);
        }
        break;
    }
}

extern u8 *D_80131790[];
extern u16 D_801317A4[];

/* Follows the path nodes and turns toward the next one. */
void func_80114FF4(u8 *work) {
    u8 *part = work + 0x308;
    u8 *node;
    u8 *owner;
    s32 dx;
    s32 dz;
    s32 pick;
    s16 kind;

    switch (work[0xB]) {
    case 0:
        work[0xB] = 1;
        *(s16 *)(work + 0x4C) = (s16)D_801317A4[work[3]] >> 1;
        *(s16 *)(work + 0x310) = 0;
        *(u16 *)(work + 0x308) &= 0xFEFF;
    case 1:
        node = *(u8 **)(part + 0x38);
        dx = *(s16 *)(work + 0x14) - *(s16 *)(node + 4);
        dz = *(s16 *)(work + 0x18) - *(s16 *)(node + 6);
        if (dx * dx + dz * dz < 0x200000) {
            pick = func_80115E98(work);
            part[0x49] = *(u16 *)*(u8 **)(part + 0x38);
            *(u8 **)(part + 0x3C) = *(u8 **)(part + 0x38);
            node = D_80131790[work[3]] + *(s8 *)(*(u8 **)(part + 0x38) + (s16)pick + 0xC) * 0x14;
            *(u8 **)(part + 0x38) = node;
            *(u16 *)(part + 0x40) = *(u16 *)(node + 4);
            *(s16 *)(part + 0x42) = 0;
            *(u16 *)(part + 0x44) = *(u16 *)(*(u8 **)(part + 0x38) + 6);
            kind = pick & 3;
            if (*(s8 *)(part + 0x4A) != kind) {
                work[9] = 3;
                *(s16 *)(work + 0xA) = 0;
                owner = *(u8 **)(part + 0x34);
                owner[0xE] |= 4;
            }
            part[0x4A] = kind;
        } else {
            *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + Vec_turn_step(work + 0x14, part + 0x40, *(s16 *)(work + 0x56), 0x800)) & 0xFFF;
        }
        if (*(s16 *)(work + 0x44) < D_8013179C[work[3]]) {
            *(s16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        }
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), 0, 0);
        break;
    }
}

M2C_UNK Sight_probe_reset(void *);
s32 func_80115E98();

/* Follows a path of nodes, turning toward the next one. */
void func_801151E8(u8 *actor) {
    u8 *work = actor + 0x308;
    s32 dx;
    s32 dz;
    s32 found;
    s8 dir;
    u8 *node;
    u16 type;
    u16 speed;

    switch (actor[0xB]) {
    case 0:
        actor[0xB] = 1;
        speed = D_801317A4[actor[3]];
        *(s16 *)(actor + 0x310) = 0;
        *(s16 *)(actor + 0x4C) = (s16)speed >> 1;
        Sight_probe_reset(actor + 0x32C);
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(*(u8 **)(work + 0x38) + 4);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(*(u8 **)(work + 0x38) + 6);
        if (dx * dx + dz * dz <= 0x1FFFFF) {
            found = func_80115E98(actor);
            work[0x49] = *(u16 *)*(u8 **)(work + 0x38);
            *(u8 **)(work + 0x3C) = *(u8 **)(work + 0x38);
            node = D_80131790[actor[3]] + *(s8 *)(*(u8 **)(work + 0x38) + (s16)found + 0xC) * 0x14;
            *(u8 **)(work + 0x38) = node;
            *(u16 *)(work + 0x40) = *(u16 *)(node + 4);
            *(s16 *)(work + 0x42) = 0;
            *(u16 *)(work + 0x44) = *(u16 *)(*(u8 **)(work + 0x38) + 6);
            dir = found & 3;
            if (*(s8 *)(work + 0x4A) != dir) {
                actor[9] = 3;
                *(s16 *)(actor + 0xA) = 0;
                (*(u8 **)(work + 0x34))[0xE] |= 4;
            }
            work[0x4A] = dir;
            *(u16 *)work &= 0xFFEF;
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
                Vec_turn_step(actor + 0x14, work + 0x40, *(s16 *)(actor + 0x56), 0x800)) & 0xFFF;
        }
        if (*(s16 *)(actor + 0x44) < D_8013179C[actor[3]]) {
            *(s16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(s16 *)(work + 0x52) == 0 && (*(u16 *)work & 0x10) && *(u32 *)(actor + 0x80) <= 0x120000) {
            *(u16 *)work |= 0x21;
        }
        break;
    }
}

#include "stage_w5_path.h"

s32 func_801160F8();
M2C_UNK func_80116528();

/* Follows a path of nodes, turning at each one, and stops when it strays. */
void func_80115430(u8 *actor) {
    W5Path *st = (W5Path *)(actor + 0x308);
    W5Node *node;
    s32 dx;
    s32 dz;
    s32 dist = -1;
    s16 dir;
    s32 unused[2];

    switch (actor[0xB]) {
    case 0:
        actor[0xB] = 2;
        {
            u16 flags = st->flags | 0x100;

            *(s16 *)(actor + 0x4C) = (s16)D_801317A4[actor[3]] >> 1;
            st->flags = flags;
            if (flags & 0x40) {
            if (*(s8 *)(*(u8 **)(actor + 0x344) + ((*(s8 *)(actor + 0x352) + 2) & 3) + 0xC) != dist) {
                actor[0xB] = 3;
                *(u16 *)(actor + 0x358) |= 0x8000 >> ((*(s8 *)(actor + 0x353) + 2) & 3);
                goto check;
            }
            }
        }
        st->flags &= 0xFFBF;
    case 2:
        node = st->node;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist <= 0x1FFFFF) {
            if ((s16)func_801160F8(actor, dist) != 4) {
                actor[0xB] = 3;
                dir = st->dir;
            } else {
                dir = func_80115E98(actor);
                if (st->dir != dir) {
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    st->flags |= 0x40;
                    st->model[0xE] |= 4;
                }
            }
            st->nodeId = st->node->id;
            st->prevNode = st->node;
            st->node = (W5Node *)(D_80131790[actor[3]] + *(s8 *)((u8 *)st->node + dir + 0xC) * 0x14);
            st->targetX = st->node->x;
            st->targetY = 0;
            st->targetZ = st->node->z;
            {
                u8 old = st->dir;

                dir &= 3;
                st->dir = dir;
                st->prevDir = old;
            }
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &st->targetX, (*(s16 *)(actor + 0x56) + 0x800) & 0xFFF, 0x800)) & 0xFFF;
        }
        goto move;
    case 3:
    check:
        node = st->prevNode;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist > 0x200000) {
            actor[0xB] = 4;
            actor[0xAC] = 6;
            *(s16 *)(actor + 0x44) = 0;
            st->timer = 0xA;
            goto wait;
        }
    move:
        if (*(s16 *)(actor + 0x44) < D_8013179C[actor[3]]) {
            *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
        break;
    case 4:
    wait:
        if (--st->timer < 0) {
            u16 flags;

            actor[9] = 5;
            *(u16 *)(actor + 0xA) = 0;
            flags = st->flags;
            st->flags = flags & 0xFFDF;
            if (!(flags & 0x40)) {
                st->blocked |= 0x8000 >> ((st->dir + 2) & 3);
            }
            func_80116528(actor, dist);
            st->cooldown = 0x78;
            st->flags &= 0xFFBF;
        }
        break;
    }
}

/* Follows a path of nodes, turning at each one, and stops when it strays. */
void func_801157E4(u8 *actor) {
    W5Path *st = (W5Path *)(actor + 0x308);
    W5Node *node;
    s32 dx;
    s32 dz;
    s32 dist = -1;
    s16 dir;
    s32 unused[2];

    switch (actor[0xB]) {
    case 0:
        actor[0xB] = 2;
        {
            u16 flags = st->flags | 0x100;

            *(s16 *)(actor + 0x4C) = (s16)D_801317A4[actor[3]] >> 1;
            st->flags = flags;
            if (flags & 0x40) {
            if (*(s8 *)(*(u8 **)(actor + 0x344) + ((*(s8 *)(actor + 0x352) + 2) & 3) + 0xC) != dist) {
                actor[0xB] = 3;
                *(u16 *)(actor + 0x358) |= 0x8000 >> ((*(s8 *)(actor + 0x353) + 2) & 3);
                goto check;
            }
            }
        }
        st->flags &= 0xFFBF;
    case 2:
        node = st->node;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist <= 0x1FFFFF) {
            if ((s16)func_801160F8(actor, dist) != 4) {
                actor[0xB] = 3;
                dir = st->dir;
            } else {
                dir = func_80115E98(actor);
                if (st->dir != dir) {
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    st->flags |= 0x40;
                    st->model[0xE] |= 4;
                }
            }
            st->nodeId = st->node->id;
            st->prevNode = st->node;
            st->node = (W5Node *)(D_80131790[actor[3]] + *(s8 *)((u8 *)st->node + dir + 0xC) * 0x14);
            st->targetX = st->node->x;
            st->targetY = 0;
            st->targetZ = st->node->z;
            {
                u8 old = st->dir;

                dir &= 3;
                st->dir = dir;
                st->prevDir = old;
            }
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &st->targetX, (*(s16 *)(actor + 0x56) + 0x800) & 0xFFF, 0x800)) & 0xFFF;
        }
        goto move;
    case 3:
    check:
        node = st->prevNode;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist > 0x200000) {
            actor[0xB] = 4;
            actor[0xAC] = 6;
            *(s16 *)(actor + 0x44) = 0;
            st->timer = 0xA;
            goto wait;
        }
    move:
        if (*(s16 *)(actor + 0x44) < D_8013179C[actor[3]]) {
            *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
        break;
    case 4:
    wait:
        if (--st->timer < 0) {
            u16 flags;

            actor[9] = 5;
            *(u16 *)(actor + 0xA) = 0;
            flags = st->flags;
            st->flags = flags & 0xFFDF;
            if (!(flags & 0x40)) {
                st->blocked |= 0x8000 >> ((st->dir + 2) & 3);
            }
            func_80116528(actor, dist);
            st->cooldown = 0x78;
            st->flags &= 0xFFBF;
        }
        break;
    }
}

/* Winds up, waits twice, then releases the held object once high enough. */
void Actor1C_act9(u8 *work) {
    u8 *state = work + 0x308;
    u8 *held;

    switch (work[0xA]) {
    case 0:
        held = *(u8 **)(work + 0x33C);
        work[0xA] = 1;
        work[0xAC] = 6;
        *(s16 *)(work + 0x44) = 0;
        *(s16 *)(work + 0x30C) = 0xA;
        *(s16 *)(work + 0x310) = 0;
        held[0xE] |= 5;
        *(u16 *)(work + 0x308) &= 0xFEFF;
    case 1:
        if (--*(s16 *)(state + 4) < 0) {
            work[0xA] = 2;
            *(s16 *)(state + 4) = 0x78;
    case 2:
            if (--*(s16 *)(state + 4) < 0) {
                work[0xA] = 3;
    case 3:
                if (*(u32 *)(work + 0x80) > 0x120000) {
                    *(u16 *)state |= 1;
                    held = *(u8 **)(state + 0x34);
                    held[0xE] &= 0xFA;
                }
            }
        }
        break;
    }
}

/* Waits, bursts into an effect and removes the actor. */
void Actor1C_act8(u8 *actor) {
    u8 *st = actor + 0x308;
    u8 *child;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xD;
        *(s16 *)(actor + 0x30C) = 0x3C;
        *(s16 *)(actor + 0x310) = 0;
        (*(u8 **)(actor + 0x33C))[9] = 2;
        *(s16 *)(*(u8 **)(actor + 0x33C) + 0xA) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            child = Effect_alloc();
            if (child != 0) {
                child[0] = 5;
                child[2] = 0x80;
                child[3] = 0x42;
                *(W5Vec16 *)(child + 0x38) = *(W5Vec16 *)(actor + 0x180);
            }
            if (*(u16 *)st & 0x200) {
                Actor_free(actor);
            }
            actor[0xE] = 0;
            actor[0xF] = 0;
            actor[0] &= 0xFC;
            func_80047148(actor, actor + 0x14);
        }
        break;
    }
}

#include "stage_wait_state.h"

/* Holds a pose, then watches the player until free to move on. */
void Actor1C_act10(u8 *actor) {
    WaitState *state = (WaitState *)(actor + 0x308);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 6;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x30C) = 0xA;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if ((s16)--state->timer >= 0) {
            break;
        }
        actor[0xA] = 2;
    case 2:
        if (((*(s32 **)((u8 *)state + 0x34))[3] & 0x420000) != 0x20000) {
            state->flags |= 1;
        }
        break;
    }
}

typedef struct {
    u8 open[4];
} Sides_80115E98;

/* One cell of the grid. exits holds the next cell on each side, or -1. */
typedef struct {
    /* 0x0 */ u8 pad0[0xC];
    /* 0xC */ s8 exits[4];
} Cell_80115E98;

typedef struct {
    /* 0x00 */ u8 pad00[2];
    /* 0x02 */ u16 seed;
    /* 0x04 */ u8 pad04[0x34];
    /* 0x38 */ Cell_80115E98 *cell;
    /* 0x3C */ u8 pad3C[0xD];
    /* 0x49 */ s8 from;
    /* 0x4A */ u8 pad4A[6];
    /* 0x50 */ u16 blocked;
} Work_80115E98;

/* Picks one of the four ways out of the current cell, not back and not a blocked one. Returns 4 when there is none. */
s32 func_80115E98(u8 *actor) {
    extern Sides_80115E98 D_801004E0;
    Sides_80115E98 sides = D_801004E0;
    Work_80115E98 *work = (Work_80115E98 *)(actor + 0x308);
    s16 i;
    s16 count;
    s16 pick;
    u8 *way;
    u32 side;

    if (actor[3] == 1) {
        side = (u32)((Vec_heading(actor + 0x14, &Player_pos) + 0x200) & 0xFFF) >> 10;
        if (work->cell->exits[side] != -1 && work->from != work->cell->exits[side] && !(work->blocked & (0x8000 >> side))) {
            sides.open[side] = 1;
            count = 1;
            goto choose;
        }
    }
    count = 0;
    i = 0;
    do {
        if (work->cell->exits[i] != -1 && work->from != work->cell->exits[i] && !(work->blocked & (0x8000 >> i))) {
            sides.open[i] = 1;
            count++;
        }
        i++;
    } while (i < 4);
    if (actor[3] == 0) {
        way = &sides.open[(u32)((Vec_heading(actor + 0x14, &Player_pos) + 0x200) & 0xFFF) >> 10];
        if (*way != 0 && count >= 2) {
            *way = 0;
            count--;
        }
    }
choose:
    work->blocked = 0;
    if (count == 0) {
        return 4;
    }
    pick = (work->seed & 3) % count;
    count = 0;
    for (i = 0; i < 4; i++) {
        count += sides.open[i];
        if (pick < count) {
            break;
        }
    }
    return i;
}

typedef struct { u8 pad[0xC]; s8 cell[4]; } Grid;
typedef struct { u8 b[4]; } Found4;
extern Found4 D_801004E0;

/* Picks one of the occupied neighbour slots at random. */
s32 func_801160F8(u8 *actor) {
    Found4 found = D_801004E0;
    s16 count = 0;
    s16 i;
    s16 pick;
    s32 slot;
    s32 next;

    slot = (*(s8 *)(actor + 0x352) - 1) & 3;
    if (*(s8 *)(*(u8 **)(actor + 0x340) + slot + 0xC) != -1) {
        found.b[slot] = 1;
        count = 1;
    }
    next = (*(s8 *)(actor + 0x352) + 1) & 3;
    if (*(s8 *)(*(u8 **)(actor + 0x340) + next + 0xC) != -1) {
        found.b[next] = 1;
        count++;
    }
    if (((Grid *)*(u8 **)(actor + 0x340))->cell[*(s8 *)(actor + 0x352)] == -1 || count == 0) {
        return 4;
    }
    pick = (*(u16 *)(actor + 0x30A) & 3) % count;
    count = 0;
    for (i = 0; i < 4; i++) {
        count += found.b[i];
        if (pick < count) {
            break;
        }
    }
    return i;
}

/* Applies pending damage to the part and plays the matching sound. */
s32 func_80116254(u8 *actor) {
    u8 *state = actor + 0x308;
    u32 hit = *(u32 *)(actor + 0x31C);
    s32 damage = hit & 0xFFFFFF;
    s16 health;

    if (damage != 0) {
        if (hit & 0x38000000) {
            (*(u8 **)(actor + 0x33C))[0xF] |= 1;
            health = *(s16 *)(actor + 0x6E);
            if (health > 0) {
                *(s16 *)(actor + 0xB2) = health;
                *(u16 *)(actor + 0x6E) -= damage;
                if (*(s16 *)(actor + 0x6E) > 0) {
                    goto alive;
                }
            }
            if (!(*(s8 *)(*(u8 **)(actor + 0x33C) + 0xE) & 0x80)) {
                Sound_call2(0xA2, (s16 *)(actor + 0x14));
                actor[9] = 8;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x308) = (*(u16 *)(actor + 0x308) & 0xFFFD) | 4;
                (*(u8 **)(actor + 0x33C))[0xE] = 0x40;
            } else {
            alive:
                Sound_call2(0xA0, (s16 *)(actor + 0x14));
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
            (*(u8 **)(state + 0x34))[0xF] |= 2;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
    }
    return 1;
}

extern u8 D_801317CC[];
extern s32 D_801317D0[];
extern s32 D_80138020;
extern s32 D_80138078;
extern s32 D_80138080;
void func_8005D620(u8 *actor, s32 a, s32 b, s32 c, s32 d);
/* Takes damage, raising the flags and message when it breaks. */
s32 func_80116380(u8 *actor) {
    u8 *st = actor + 0x308;
    s32 hit = *(s32 *)(actor + 0x31C) & 0xFFFFFF;

    if (hit != 0) {
        if (*(s32 *)(actor + 0x31C) & 0x38000000) {
            *(u8 *)(*(u8 **)(actor + 0x33C) + 0xF) |= 1;
            if ((*(s32 *)(actor + 0x35C) -= hit) <= 0 && !(*(s8 *)(*(u8 **)(actor + 0x33C) + 0xE) & 0x80)) {
                Sound_call2(0xA2, (s16 *)(actor + 0x14));
                Sce_flag_on(0x605);
                if (Sce_flag_test((M2C_UNK)0x610) == 0) {
                    MojiTaskExec2(4, 5);
                    Sce_flag_on(0x610);
                    D_80138078 = 0;
                    D_80138080 = 8;
                    D_80138020 = *(u8 *)0x1F800000;
                }
            } else {
                Sound_call2(0xA0, (s16 *)(actor + 0x14));
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
            *(u8 *)(*(u8 **)(st + 0x34) + 0xF) |= 2;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
    }
    if (Sce_flag_test((M2C_UNK)0x605) != 0) {
        actor[8] = 1;
        actor[9] = 5;
        *(s16 *)(actor + 0xA) = 0;
        *(u8 *)(*(u8 **)(st + 0x34) + 9) = 0;
        *(u16 *)(*(u8 **)(st + 0x34) + 0xA) = 0;
        func_8005D620(actor, 0, D_801317CC[actor[3]], 0x60, D_801317D0[actor[3]]);
    }
    return 1;
}

#include "stage_swap_116528.h"

/* Swaps the two clips and restarts from the new one. */
M2C_UNK func_80116528(actor)
    u8 *actor;
{
    Swap116528 *swap = (Swap116528 *)actor;
    Clip116528 *next;
    Clip116528 *old;

    swap->frame = swap->cur->h0;
    swap->first = swap->next->h4;
    swap->zero = 0;
    swap->second = swap->next->h6;
    old = swap->cur;
    swap->cur = swap->next;
    swap->next = old;
    swap->slot = (swap->slot + 2) & 3;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor4E_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor4E_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void Obj_anim_set();

// Spawns the actor above the floor with a random drift and timer.
void Actor4E_init(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void func_801168C0(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_801168C0(actor);
}

/* Track the target point: wait until out of range, then turn until reached. */
void Actor4E_mode3(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *target = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)target) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, target, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_8011699C((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_801168C0((void *)work);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor4E_free alone has 144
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

void Actor4E_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* Moves the actor forward and keeps it between 0x64 and 0x190 above the
   ground, with a little random jitter. */
void func_801168C0(SpinningActor *arg) {
    extern u16 D_801317EC[];
#define actor ((Actor_8010E820 *)arg)
    s16 ground;
    u16 jitter;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))func_80048DAC)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))func_80048E6C)(actor);
    jitter = D_801317EC[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + jitter;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + jitter;
            actor->rise = 0x10;
        } else {
            actor->y += jitter;
        }
    }
}
#undef actor

#undef actor

void func_8011699C(BOSS_WORK *work) {
    work->wobble = (rand() & 0x7F) | 1;
    work->pitch = (rand() & 0xF) + 8;
    work->targetPitch = (rand() & 0xF) - 8;
}

void Actor24_r2_main(u8 *work) {
    Actor24_r2_mode_tbl[work[0x8]](work);
}

typedef struct { s32 v[4]; } Fix80116A2C;
typedef struct { s16 x, y, z, pad; } Vec80116A2C;
extern u8 D_80131814[];
extern Fix80116A2C D_80137F58;
s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Actor24_r2_play(u8 *);

/* Sets up the actor's model, size and starting position. */
void Actor24_r2_init(u8 *actor) {
    u8 *work;

    actor[0] |= 2;
    work = actor + 0x348;
    if (actor[3] != 0) {
        Obj_model_set((s32)actor, (s32)(actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x021A021A;
    *(s32 *)(actor + 0x15C) = 0x21A;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)work = 0;
    *(s32 *)(work + 4) = 0;
    D_80137F58 = *(Fix80116A2C *)(actor + 0x1C);
    *(Vec80116A2C *)(work + 0xC) = *(Vec80116A2C *)(actor + 0x14);
    Vec_move_by_heading(work + 0xC, &D_80137F58, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = D_80131814;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor24_r2_play(actor);
}

typedef struct { s16 v[4]; } Vec80116B70;
typedef struct { s32 v[4]; } Long80116B70;
extern void (*Actor24_r2_act_tbl[])(u8 *);
extern void Obj_anim_set_pose(u8 *, s32, s32);

// Per-frame update: run the state, animate and draw.
void Actor24_r2_play(u8 *actor) {
    actor[0xAD] = actor[0xAC];
    *(Vec80116B70 *) (actor + 0x2C) = *(Vec80116B70 *) (actor + 0x14);
    *(Long80116B70 *) (actor + 0x34) = *(Long80116B70 *) (actor + 0x1C);
    *(Vec80116B70 *) (actor + 0x5C) = *(Vec80116B70 *) (actor + 0x54);
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(s16 *) (actor + 0x34A) = rand();
    Actor24_r2_act_tbl[actor[9]](actor);
    if (*(u16 *) (actor + 0x348) & 1) {
        actor[9] = 0;
        *(s16 *) (actor + 0xA) = 0;
        *(u16 *) (actor + 0x348) &= 0xFFFE;
    }
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set_pose(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *) 0x1F800132 = *(u16 *) (actor + 0x352);
    Obj_model_build_yaw(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *) actor, 0x30, 0x200, 0);
    }
    func_80051B68((UpdateActor *) actor, 3, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor24_r2_free alone has 144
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

void Actor24_r2_free(void) {
    ((void (*)())Actor_free)();
}

void Actor24_r2_act0(BOSS_WORK *work) {
    if (work->phase == 0) {
        work->phase++;
        work->flags = 0;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Three-step wait: start an action, switch to action 8 when Moji flag 0x200000 is up, go back a step when the animation ends. */
void Actor24_r2_act1(void *arg) {
    u8 step = actor_8010A914[0xA];

    switch (step) {
    case 0:
        actor_8010A914[0xA] = step + 1;
        actor_8010A914[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010A914[0xAC] = 8;
            actor_8010A914[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor_8010A914 + 0xA7) < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

/* Keeps turning toward the player and picks the talking pose. */
void Actor24_r2_act2(u8 *work) {
    u8 *state = work + 0x348;
    u8 *player = (u8 *)&Player_work;
    s16 turn;
    s32 facing;
    s32 offset;

    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0;
        *(u16 *)(work + 0x64) = *(u16 *)(work + 0xC);
    case 1:
        facing = *(s16 *)(work + 0x56);
        offset = *(s16 *)(state + 0xA);
        turn = Vec_turn_step(work + 0x14, player + 0x14, (facing + offset) & 0xFFF, *(s16 *)(work + 0x64));
        *(u16 *)(state + 0xA) = (*(u16 *)(state + 0xA) + turn) & 0xFFF;
        break;
    }
    if (work[0xF] & 2) {
        if (*(s32 *)Moji_flag & 0x200000) {
            work[0xAC] = 8;
        } else if (*(s8 *)(work + 0xA7) < 0) {
            work[0xAC] = 0;
        }
    }
}

extern void (*D_80131820[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor26_r3_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131820[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

RODATA_WORDS(D_801004E0, "0x00000000");
RODATA_FILE(08);
extern u8 D_800987B5;
void func_80117130(u8 *arg0);
s32 func_801171D0(UpdateActor *update);
s32 func_80117300(void);

/* Actor that turns to the player, shows its message, and changes story flags when answer 0x48 was given. */
void func_80116F7C(UpdateActor *actor) {
    TalkPlayer *player = (TalkPlayer *)&Player_work;
    s16 turn;

    switch (actor->routine) {
    case 0:
        func_80117130((u8 *)actor);
        actor->routine++;
        break;
    case 1:
        if (func_801171D0(actor)) {
            actor->routine++;
        }
        break;
    case 2:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && !Camera_in_move()) {
            func_80063BC8(&actor->pos, 3, 0, func_80117300());
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            if (D_800987B5 == 0x48) {
                Sce_flag_off(0x546);
                Sce_flag_off(0x235);
                Sce_flag_on(0x213);
                actor->routine = 0xA;
            }
            actor->routine++;
        }
        break;
    case 4:
        if (!Camera_in_move()) {
            player->xBD &= ~0x40;
            player->flags |= 2;
            actor->routine = 1;
        }
        break;
    }
    func_80051B68(actor, 1, -1, 0);
}

extern M2C_UNK D_80131824;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117130(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x01D701D7;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x1D7;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_80131824;
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80137F68;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_801171D0(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80137F68.x = actor->head.x;
        D_80137F68.y = actor->head.y - 0x20;
        D_80137F68.z = actor->head.z;
        Camera_shot_start(&D_80137F68, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Picks the line number from the story flags. */
s32 func_80117300(void) {
    s32 line;

    if (!Sce_flag_test(0x679)) {
        if (Sce_flag_test(0x546)) {
            line = 0x48;
        } else {
            line = 0x46;
        }
    } else {
        line = 0x4A;
    }
    return line;
}

void Actor28_r1_main(u8 *work) {
    Actor28_r1_mode_tbl[work[0x8]](work);
}

extern u8 D_8013184C[];

/* Sets up the actor and aims its second point ahead of it. */
void Actor28_r1_init(u8 *work) {
    HomingVec pos;

    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x368) = 0;
    *(s32 *)(work + 0x36C) = 0;
    pos = *(HomingVec *)(work + 0x1C);
    *(HomingSVec *)(work + 0x374) = *(HomingSVec *)(work + 0x14);
    Vec_move_by_heading(work + 0x374, &pos, *(s16 *)(work + 0x56), 0x100, 0, 0);
    *(s16 *)(work + 0x6E) = 0x80;
    *(s16 *)(work + 0xB0) = 0x80;
    *(s16 *)(work + 0xB2) = 0x80;
    *(u8 **)(work + 0x78) = D_8013184C;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    work[8] = 1;
    work[9] = 0;
    *(s16 *)(work + 0xA) = 0;
    Obj_anim_set(work, 0, 0);
    Actor28_r1_play((UpdateActor *)work);
}

extern void (*Actor28_r1_act_tbl[])(void *);

/* Runs the current step routine, then updates the animation. */
void Actor28_r1_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x36A) = rand();
    Actor28_r1_act_tbl[actor->step](actor);
    if (*(u16 *)((u8 *)actor + 0x368) & 1) {
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        *(u16 *)((u8 *)actor + 0x368) &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor28_r1_free alone has 144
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

void Actor28_r1_free(void) {
    ((void (*)())Actor_free)();
}

void Actor28_r1_act0(BOSS_WORK *work) {
    if (work->phase == 0) {
        work->phase++;
        work->flags = 0;
    }
}

/* Cycles between the idle and attack animations. */
void Actor28_r1_act1(u8 *actor) {
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 0x11;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0xA]++;
            *(u16 *)(actor + 0x36C) = (*(u16 *)(actor + 0x36A) & 0x1F) + 0x10;
        }
        break;
    case 2:
        if (--*(s16 *)(actor + 0x36C) < 0) {
            actor[0xAC] = 0x11;
            actor[0xA]--;
        }
        break;
    }
}

extern u8 D_80131858[];
/* Waits for the animation, then turns until facing the target point. */
void Actor28_r1_act2(u8 *work) {
    u8 step = work[0xA];
    s16 turn;

    switch (step) {
    case 0:
        if (*(s8 *)(work + 0xA7) >= 0) {
            break;
        }
        work[0xA] = step + 1;
        work[0xAC] = 0x10;
        *(s16 *)(work + 0x64) = 0x1E;
    case 1:
        turn = Vec_turn_step(work + 0x14, D_80131858, *(s16 *)(work + 0x56), *(s16 *)(work + 0x64));
        if (turn != 0) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
        } else {
            work[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

extern s16 D_80131860[];
extern s16 D_80131864;

/* Waits, then walks back to its home point. */
void Actor28_r1_act3(u8 *actor) {
    s32 dx;
    s32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0x12;
        *(s16 *)(actor + 0x36C) = 0x10;
        break;
    case 1:
        if (--*(s16 *)(actor + 0x36C) < 0) {
            actor[0xAC] = 1;
            *(s16 *)(actor + 0x44) = 0x38;
            *(s16 *)(actor + 0x64) = 0x20;
            actor[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call(0x111, 0, 0);
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, D_80131860, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        dx = *(s16 *)(actor + 0x14) - D_80131860[0];
        dz = *(s16 *)(actor + 0x18) - D_80131864;
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            actor[0xA]++;
        }
        break;
    }
}

#include "stage_trail_transform.h"

extern void (*Actor2A_mode_tbl[])(u8 *);

/* Keeps the previous transform, runs the routine and draws the shadow. */
void Actor2A_main(u8 *actor) {
    s32 unused[2];

    *(u16 *)(actor + 0x15E) = 0x4210;
    *(TrailPos *)(actor + 0x5C) = *(TrailPos *)(actor + 0x54);
    *(TrailFixed *)(actor + 0x34) = *(TrailFixed *)(actor + 0x1C);
    *(TrailPos *)(actor + 0x2C) = *(TrailPos *)(actor + 0x14);
    Actor2A_mode_tbl[actor[8]](actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x100, 0);
    }
    func_80051B68((UpdateActor *)actor, 3, -1, 0);
}

extern s32 D_8013808C;
extern u8 D_801318C0[];
extern u8 D_801318CC[];
extern s32 D_80131894_[][2] asm("D_80131894");

/* Sets up an exit actor at its starting position. */
void Actor2A_init(u8 *actor) {
    s16 height;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(u8 **)(actor + 0x78) = D_801318CC;
    *(u8 **)(actor + 0x10) = D_801318C0;
    height = func_80048E6C(actor);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s16 *)(actor + 0x16) = height;
    *(s16 *)(actor + 0x56) = 0x400;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0xD] = 0;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    actor[0xE] = *(s32 *)D_80131894_;
    Obj_anim_set(actor, ((s32 *)D_80131894_)[*(s8 *)(actor + 0xD) * 2 - 1], 0);
    D_8013808C = (s32)actor;
    actor[8]++;
}

extern u8 D_80131898[];
extern s32 D_80131898_w asm("D_80131898");
extern s32 D_801318A0;
extern s32 D_80131890;
s32 rand(void);

#ifndef ANIM_TABLE_W8
#define ANIM_TABLE_W8
typedef struct { s32 frames; s32 next; } AnimEntry;
typedef struct { AnimEntry e[8]; } AnimList;
#endif

/* Steps the character's idle animations and releases the player when it takes over. */
void Actor2A_play(u8 *actor) {
    u8 *work = (u8 *)&Player_work;
    s32 (*table)[2] = D_80131894_;

    if ((s8)actor[0xE]++ == table[*(s8 *)(actor + 0xD)][0]) {
        switch (*(s8 *)(actor + 0xD)) {
        case 0:
            if (!(rand() & 3)) {
                actor[0xD] = 1;
                Obj_anim_set(actor, D_80131898_w, 0);
            } else if (!(rand() & 3)) {
                actor[0xD] = 4;
                actor[8] = 2;
                Obj_anim_set(actor, ((AnimList *)((s32 *)table - 1))->e[*(s8 *)(actor + 0xD)].frames, 0);
            } else {
                Sound_call2(0x16F, (s16 *)(actor + 0x14));
            }
            break;
        case 1:
            actor[0xD] = 2;
            Obj_anim_set(actor, D_801318A0, 0);
            break;
        case 2:
            if (!(rand() & 1)) {
                actor[0xD] = 3;
            }
            Obj_anim_set(actor, ((AnimList *)((s32 *)table - 1))->e[*(s8 *)(actor + 0xD)].frames, 0);
            break;
        case 3:
            actor[0xD] = 0;
            Obj_anim_set(actor, D_80131890, 0);
            Sound_call2(0x16F, (s16 *)(actor + 0x14));
            break;
        }
        actor[0xE] = 0;
    } else {
        if ((*(u32 *)(actor + 0xC) & 0xFFFF00) == 0x80200) {
            Sound_call2(0x171, (s16 *)(actor + 0x14));
        }
        Obj_anim_step((UpdateActor *)actor);
    }
    if (*(u8 **)(work + 0x184) == actor) {
        *(u8 **)(work + 0x184) = 0;
        actor[0xD] = 0;
        Obj_anim_set(actor, D_80131890, 0);
        if (Sce_flag_test(0x640) != 0) {
            actor[8] = 4;
            actor[0xB] = 0;
        } else {
            actor[8] = 3;
            work[0] ^= 2;
        }
        actor[9] = 0;
        work[0xBD] |= 0x20;
    }
}

#include "stage_w3_exit.h"
#include "stage_w3_exit_list.h"
extern W3ExitEntry D_80131894[];
/* Bobs up and down, switching animation at the end of each cycle. */
void Actor2A_mode2(u8 *actor) {
    s32 unused[2];
    W3ExitEntry *table;

    Obj_anim_step((UpdateActor *)actor);
    actor[0xE]++;
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s8 *)(actor + 0xE) == 8) {
        Sound_call2(0x171, (s16 *)(actor + 0x14));
    }
    table = D_80131894;
    if (*(s8 *)(actor + 0xE) == D_80131894[*(s8 *)(actor + 0xD)].value) {
        actor[0xD] = 0;
        actor[0xE] = 0;
        Obj_anim_set(actor, ((W3ExitList *)(table - 1))->entries[*(s8 *)(actor + 0xD)].other, 0);
        actor[8]--;
    }
    if (*(s8 *)(actor + 0xE) == 3) {
        *(s16 *)(actor + 0x46) = -0x24;
        *(s16 *)(actor + 0x4E) = 8;
    } else if (*(s8 *)(actor + 0xE) == 0xB) {
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x16) = func_80048E6C(actor);
    }
}

extern u8 D_800A3964[], D_800A3988[], D_80138034, D_80138084;
extern s8 D_800C4C49;

/* Shows the exit message, then sends the player through the exit. */
void Actor2A_mode3(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed pos;

    Obj_anim_step((UpdateActor *)actor);
    switch (actor[9]) {
    case 0:
        *(u8 *)&D_800C4C49 = 0xFF;
        *(u8 *)&Scene_work = 1;
        player[0] &= 0xFD;
        pos.x = *(s16 *)(actor + 0x180);
        pos.y = *(s16 *)(actor + 0x182) - 0x20;
        pos.z = *(s16 *)(actor + 0x184);
        Camera_shot_start(&pos, 0x100, 0x400, Camera_pitch + 0x40);
        actor[9]++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 0xB);
            actor[9]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[9]++;
            Camera_shot_end();
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            D_800A395A = D_80138084;
            D_800A395B = D_80138034;
            *(s32 *)D_800A3988 = *(s32 *)D_800A3964;
            Player_status_flag &= 0xDF;
            player[0] |= 2;
            actor[8] = 1;
            actor[0xE] = D_80131894_[*(s8 *)(actor + 0xD)][0];
            *(u8 *)&D_800C4C49 = 0;
            *(u8 *)&Scene_work = 0;
        }
        break;
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
extern u8 Sound_fade_bits;
extern s16 D_800AD146;
extern s8 Player_mode;
extern s8 Player_action;
extern s8 Player_place_anim;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117FC4(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (func_80042238(&Player_work) != 0) {
            Player_mode = 3;
            Player_action = 0;
            Player_place_anim = 0;
            Sound_fade_request(0x10);
            D_800AD146 = 0x64;
            M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
            return;
        }
        return;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0xB, 0, 0);
            M2C_FIELD(arg0, u8 *, 0xB) = 0U;
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
        break;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern s16 cameraX80118090 asm("Player_pos");
s32 rcos(s32);
s32 rsin(s32);
s32 Vec_distance2(void *, void *);
extern s16 Player_pos_y;
extern s16 Player_pos_z;
extern s32 D_80138098;
extern s32 D_801380AC;

/* Aims the camera between the player and the actor and starts the move. */
void func_80118090(u8 *actor) {
    s32 target[4];
    s32 angle;
    s32 first;
    u8 *pos;

    *(u8 *)&D_800C4C49 = 0xFF;
    Scene_work = 1;
    target[0] = (*(s16 *)(actor + 0x180) + cameraX80118090) >> 1;
    target[1] = ((*(s16 *)(actor + 0x182) + Player_pos_y) >> 1) - 0x60;
    target[2] = (*(s16 *)(actor + 0x184) + Player_pos_z) >> 1;
    pos = actor + 0x14;
    angle = Vec_heading(&Player_pos, pos);
    do { first = angle; } while (0);
    angle = Vec_heading(pos, &Player_pos);
    Camera_shot_start((ActorFixed *)target, 0x180, first - 0x500, Camera_pitch);
    *(s16 *)(actor + 0xB4) = Vec_turn_step(pos, &Player_pos, *(s16 *)(actor + 0x56), 0x80);
    Obj_anim_set(actor, 0x14, 0);
    if ((u32)Vec_distance2(&Player_pos, pos) < 0x80) {
        *(s32 *)(actor + 0x348) = 1;
        D_801380AC = -(rcos(angle) * 168) >> 10;
        D_80138098 = -(rsin(angle) * 168) >> 10;
    } else {
        *(s32 *)(actor + 0x348) = 0;
    }
    actor[9]++;
}

// Turn toward the player and hand over once close enough.
void func_8011822C(u8 *actor) {
    u8 *player = (u8 *) &Player_work;
    s32 angle;

    if (Camera_in_move() == 0 && (u32) Vec_distance2(player + 0x14, actor + 0x14) >= 0x80) {
        actor[9]++;
        *(u8 *) &Player_place_anim = 0x82;
        actor[0xF] = 0;
        Obj_anim_set(actor, D_80131890, 0);
        angle = Vec_heading(player + 0x14, actor + 0x14);
        Player_place_heading = angle;
        *(s16 *) (actor + 0x56) = angle - 0x800;
        return;
    }
    if (Camera_in_move() != 0) {
        if (*(s16 *) (actor + 0x56) - Vec_heading(actor + 0x14, player + 0x14) < 0) {
            if (((Vec_heading(actor + 0x14, player + 0x14) - *(s16 *) (actor + 0x56)) & 0xFFF) < 0x83) {
                goto set;
            }
        } else if (((*(s16 *) (actor + 0x56) - Vec_heading(actor + 0x14, player + 0x14)) & 0xFFF) < 0x83) {
            goto set;
        }
        *(u16 *) (actor + 0x56) += *(u16 *) (actor + 0xB4);
    } else {
    set:
        *(s16 *) (actor + 0x56) = Vec_heading(actor + 0x14, player + 0x14);
    }
    if ((u32) Vec_distance2(player + 0x14, actor + 0x14) < 0x80) {
        ((struct { s32 v[4]; } *) (player + 0x428))->v[0] += D_80138098 << 8;
        ((struct { s32 v[4]; } *) (player + 0x428))->v[2] += D_801380AC << 8;
        Vec_fixed_to_short(player + 0x428, player + 0x438);
        player[0x448] = 0xD;
        *(s16 *) (player + 0x442) = Vec_heading(player + 0x14, actor + 0x14);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801183FC(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xF) + 1;
    M2C_FIELD(arg0, u8 *, 0xF) = temp_v0;
    if ((s8) temp_v0 == 8) {
        MojiTaskExec2(0, 4);
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, s8 *, 0xE) = 0;
        M2C_FIELD(arg0, u8 *, 0xF) = 0U;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

/* Plays out the delayed fall and bounce, then the three recovery poses. */
void func_80118460(u8 *work) {
    extern s32 D_80131890;
    if (work[0xF]++ >= 0xAA) {
        work[0xE]++;
        switch (*(s8 *)(work + 0xC)) {
        case 0:
            *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
            *(u16 *)(work + 0x16) += *(u16 *)(work + 0x46);
            if (*(s8 *)(work + 0xE) == 0x13) {
                work[0xD] = 2;
                work[0xC] = 1;
                work[0xE] = 0;
                Obj_anim_set(work, (&D_80131890)[*(s8 *)(work + 0xD) * 2], 0);
            }
            if (*(s8 *)(work + 0xE) == 3) {
                *(s16 *)(work + 0x46) = -0x24;
                *(s16 *)(work + 0x4E) = 8;
            } else if (*(s8 *)(work + 0xE) == 0xB) {
                *(s16 *)(work + 0x46) = 0;
                *(s16 *)(work + 0x4E) = 0;
                *(s16 *)(work + 0x16) = func_80048E6C(work);
            }
            break;
        case 1:
            if (*(s8 *)(work + 0xE) == 0xC) {
                *(u8 *)&Player_place_anim = 0x83;
                work[0xD] = 2;
                work[0xC] = 2;
                work[0xE] = 0;
                Obj_anim_set(work, (&D_80131890)[*(s8 *)(work + 0xD) * 2], 0);
            }
            break;
        case 2:
            if (*(s8 *)(work + 0xE) == 0xC) {
                work[0xD] = 3;
                work[0xC] = 3;
                work[0xE] = 0;
                Obj_anim_set(work, (&D_80131890)[*(s8 *)(work + 0xD) * 2], 0);
            }
            break;
        case 3:
            if (*(s8 *)(work + 0xE) == 6) {
                work[0xD] = 0;
                work[0xC] = 4;
                work[0xE] = 0;
                Obj_anim_set(work, (&D_80131890)[*(s8 *)(work + 0xD) * 2], 0);
                work[9]++;
            }
            break;
        }
    }
}

/* Advances once the message is closed. */
void func_80118640(u8 *work) {
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        work[9]++;
        Sce_flag_on(0x641);
    }
}

/* Ends the scene once the message is gone. */
void func_80118684(u8 *actor) {
    if (Camera_in_move() == 0) {
        Player_status_flag &= 0xDF;
        actor[8] = 1;
        actor[0xE] = D_80131894[*(s8 *)(actor + 0xD)].value;
        D_800C4C49 = 0;
        Scene_work = 0;
    }
}

extern s32 (*D_801318D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor2A_mode4(UpdateActor *arg0) {
    Obj_anim_step(arg0);
    D_801318D8[arg0->step](arg0);
}

/* Launches the actor with its animation, then keeps it playing. */
void Actor2A_mode5(u8 *work) {
    if (work[9] == 0) {
        *(s32 *)(work + 0x24) = 0x105F0000;
        *(s32 *)(work + 0x1C) = 0x07900000;
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
        *(s16 *)(work + 0x56) = 0x800;
        work[0xF] = 0;
        work[0] |= 2;
        work[9]++;
        Obj_anim_set(work, D_80131890, 0);
    } else {
        Obj_anim_step((UpdateActor *)work);
    }
}

/* Spins the actor down, then drops it. */
void Actor2A_mode6(u8 *actor) {
    switch (actor[9]) {
    case 0:
        Obj_anim_set(actor, 0x14, 0);
        *(s16 *)(actor + 0xB4) = -0x80;
        actor[9]++;
        break;
    case 1:
        Obj_anim_step((UpdateActor *)actor);
        if ((s16)(*(u16 *)(actor + 0x56) += *(u16 *)(actor + 0xB4)) <= 0) {
            *(s16 *)(actor + 0x56) = 0;
            *(s16 *)(actor + 0x48) = -0x719;
            actor[9]++;
        }
        break;
    case 2:
        Obj_anim_step((UpdateActor *)actor);
        *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 8;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        break;
    }
}

void Sce_karma_add(s32);
void Obj_pose_unpack(u8 *);
void Vec_fixed_to_short(void *, void *);
void func_8004AC8C(void *, s32);
extern s16 Player_heading;
extern u16 D_801318B8[];

/* Launches the thrown object, then bounces it until it settles. */
void Actor2A_mode7(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *effect;
    s32 hit;
    s32 vx;
    s32 vz;
    s32 vy;

    switch (*(s8 *)(actor + 0xF)) {
    case 0:
        Sce_flag_on(0x42);
        Obj_anim_set(actor, 0x16, 0);
        *(s16 *)(actor + 0x48) = -(rcos(Player_heading) << 10) >> 12;
        *(s16 *)(actor + 0x44) = -(rsin(Player_heading) << 10) >> 12;
        *(u16 *)(actor + 0x46) = D_801318B8[0];
        *(u16 *)(actor + 0x4E) = 0x80;
        actor[0xE] = 0;
        actor[0xF]++;
        Player_status_flag |= 0x20;
        Sound_fade_request(0x10);
        Sce_karma_add(3);
        D_800AD146 = 0x64;
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0xB, 0, 0);
            actor[0xF]++;
        }
        break;
    }
    if (*(s8 *)(actor + 0xF) != 0) {
        *(u16 *)(actor + 0x54) += 0x200;
        *(u16 *)(actor + 0x56) += 0x100;
        Obj_anim_step_pose(actor);
        Obj_pose_unpack(actor);
        *(u16 *)0x1F800128 = *(u16 *)(actor + 0x54);
        Obj_model_build_yaw(actor);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 12;
        *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 12;
        *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    }
    hit = func_8004B414(actor);
    if (hit != 0) {
        Sound_call2(0x129, (s16 *)(actor + 0x14));
        if (hit & 0x1000) {
            if (*(s8 *)(actor + 0xE) >= 2) {
                actor[0xE]++;
                *(s16 *)(actor + 0x44) = 0;
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x48) = 0;
                *(s16 *)(actor + 0x4C) = 0;
                *(s16 *)(actor + 0x4E) = 0;
                *(s16 *)(actor + 0x50) = 0;
                *(s16 *)(actor + 0x54) = 0;
                return;
            }
            actor[0xE]++;
            *(u16 *)(actor + 0x46) = D_801318B8[*(s8 *)(actor + 0xE)];
            vx = *(s16 *)(actor + 0x44);
            vz = *(s16 *)(actor + 0x48);
            *(s16 *)(actor + 0x44) = (vx * 0x400) >> 12;
            *(s16 *)(actor + 0x48) = (vz * 0x400) >> 12;
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 1;
                effect[2] = 0x83;
                effect[3] = 0;
                *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14);
                *(u16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16);
                *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x18);
            }
        }
        func_8004AC8C(actor + 0x44, hit);
    }
    if (*(s8 *)(actor + 0xE) >= 3 && *(s8 *)(actor + 0xF) >= 2) {
        Sce_flag_on(0x642);
        player[0xBD] &= 0xDF;
    }
}

/* Flies the actor in and scatters sparks behind it. */
void Actor2A_mode8(u8 *actor) {
    u8 *spark;

    if (*(s8 *)(actor + 0xF) == 0x46) {
        *(s16 *)(actor + 0xB4) = 0x40;
    }
    if (*(s16 *)(actor + 0x56) > 0x400) {
        *(s16 *)(actor + 0xB4) = 0;
    }
    if (*(s8 *)(actor + 0xF) == 0) {
        *(s32 *)(actor + 0x1C) = 0x05430000;
        *(s32 *)(actor + 0x20) = 0xFFFF0000;
        *(s32 *)(actor + 0x24) = 0x11A00000;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        *(s16 *)(actor + 0x56) = 0;
        *(s16 *)(actor + 0xB4) = 0;
        actor[0xF]++;
    } else if (*(s8 *)(actor + 0xF) >= 0xA) {
        *(u16 *)(actor + 0x56) += *(u16 *)(actor + 0xB4);
        Obj_move_by_heading(actor, 0x500, 0, 0);
        spark = Effect_alloc();
        if (spark != 0) {
            spark[0] = 1;
            spark[2] = 0x83;
            spark[3] = 0;
            *(u16 *)(spark + 0x1C) = *(u16 *)(actor + 0x14) + (rand() & 0x1F) - 0xF;
            *(u16 *)(spark + 0x1E) = *(u16 *)(actor + 0x16) - (rand() & 0xF);
            *(u16 *)(spark + 0x20) = *(u16 *)(actor + 0x18) + (rand() & 0x1F) - 0xF;
        }
    }
    Obj_anim_step((UpdateActor *)actor);
    actor[0xF]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor2A_mode9(UpdateActor *arg0) {
    if (arg0->step == 0) {
        Obj_anim_set(arg0, 0x11, 0);
        arg0->step += 1;
        return;
    }
    Obj_anim_step(arg0);
}

s32 SquareRoot0(s32);

/* 3D distance between two s16 points. */
s32 Vec_distance2(void *a, void *b) {
    s16 *first = a;
    s16 *second = b;

    return SquareRoot0((first[0] - second[0]) * (first[0] - second[0]) + (first[1] - second[1]) * (first[1] - second[1]) + (first[2] - second[2]) * (first[2] - second[2]));
}

extern void (*Actor32_mode_tbl[])();

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[0x10 - 4];
    u16 color;
    u8 pad12[0x18 - 0x12];
    s32 ground;
    s32 landed;
    s32 shadow;
} Work_80118DE0;

/* Updates the actor each frame: saves its pose, runs its routine, animates it, tests the ground and draws its shadow. */
void Actor32_main(UpdateActor *actor) {
    Work_80118DE0 *work;
    s16 *turn;
    s32 shade;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    work = (Work_80118DE0 *)((u8 *)actor + 0x328);
    work->random = rand();
    Actor32_mode_tbl[actor->routine](actor, work);
    if ((work->flags & 0x200) || actor->action == 1) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        turn = (s16 *)0x1F800128;
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose((u8 *)actor, actor->action, 0);
        } else {
            Obj_anim_step_pose((u8 *)actor);
        }
        turn[0] = actor->rot.x;
        turn[2] = actor->rot.x != 0 ? 0 : actor->rot.z;
        Obj_model_build_yaw((u8 *)actor);
    }
    work->landed = 0;
    work->ground = func_8004B414(actor);
    if (!(work->ground & 0x1000) && actor->pos.y == (s16)func_80048E6C((u8 *)actor)) {
        work->landed = 1;
    }
    shade = work->flags >> 2 & 0x80;
    Hit_sphere_add((u8 *)actor + 0x180, 0xC0, 0, 0x8000, actor->x1, &work->shadow,
                  work->color | 0x5880000, 0x800000, shade);
    work->shadow = 0;
}

extern u8 D_80131910[];
extern u8 D_80131920[];
/* Sets up the actor at one of its preset places. */
void Actor32_init(u8 *actor, u8 *st) {
    u8 *place = D_80131910 + *(s8 *)(actor + 0xC) * 8;

    ((s16 *)st)[0 / 2] = 0xA;
    ((s16 *)st)[4 / 2] = 0;
    ((s16 *)st)[6 / 2] = 0;
    ((s16 *)st)[8 / 2] = 0;
    ((s16 *)st)[0xC / 2] = -1;
    ((s16 *)st)[0x10 / 2] = Actor_param_tbl[actor[2]][0xA];
    ((s32 *)st)[0x20 / 4] = 0;
    ((s32 *)st)[0x24 / 4] = 0;
    ((s32 *)st)[0x18 / 4] = 0;
    ((s32 *)st)[0x1C / 4] = 0;
    ((s16 *)st)[0x14 / 2] = 8;
    ((s16 *)st)[0x12 / 2] = 8;
    Sight_probe_init(st + 0x28, 0xB, 0);
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    ((s32 *)actor)[0x158 / 4] = 0x02000200;
    ((s32 *)actor)[0x15C / 4] = 0x200;
    ((s16 *)actor)[0x15E / 2] = 0x4210;
    ((s16 *)actor)[0x54 / 2] = 0;
    ((u16 *)actor)[0x56 / 2] = ((u16 *)place)[6 / 2];
    ((s16 *)actor)[0x58 / 2] = 0;
    ((u16 *)actor)[0x14 / 2] = ((u16 *)place)[0 / 2];
    ((u16 *)actor)[0x16 / 2] = ((u16 *)place)[2 / 2];
    ((u16 *)actor)[0x18 / 2] = ((u16 *)place)[4 / 2];
    ((s32 *)actor)[0x1C / 4] = ((s16 *)actor)[0x14 / 2] << 16;
    ((s32 *)actor)[0x20 / 4] = ((s16 *)actor)[0x16 / 2] << 16;
    ((s32 *)actor)[0x24 / 4] = ((s16 *)actor)[0x18 / 2] << 16;
    actor[0xAD] = 0xFF;
    ((s32 *)actor)[0x64 / 4] = 0;
    actor[0xAC] = 0;
    ((s16 *)actor)[0xB2 / 2] = ((s16 *)actor)[0xB0 / 2] = ((s16 *)actor)[0x6E / 2] = Actor_param_tbl[actor[2]][8] * 16;
    ((u8 * *)actor)[0x78 / 4] = D_80131920;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
}

void func_801193C8(u8 *actor, u8 *body);
void func_8011948C(u8 *actor, u8 *work);
void func_80119718(u8 *actor, u16 *part);
void func_80119A90(u8 *work, u8 *params);
void func_80119BE0(u8 *actor, u8 *work);
extern s32 (*Actor32_act_tbl[])();

/* Updates the actor's parts, picks its animation from its state flags, runs its current step and chooses the next one. */
void Actor32_play(u8 *actor, u8 *body) {
    if (*(u16 *)body & 2) {
        func_801193C8(actor, body);
    }
    func_8011948C(actor, body);
    if (!(*(u16 *)body & 0x200)) {
        func_80119718(actor, (u16 *)body);
        func_80119A90(actor, body);
        func_80119BE0(actor, body);
    }
    switch (actor[0xAC]) {
    case 0:
        if (*(u16 *)body & 4) {
            actor[0xAC] = 1;
        }
        if (*(u16 *)body & 0x400) {
            actor[0xAC] = 2;
        }
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) == -1) {
            if (*(u16 *)body & 4) {
                actor[0xAC] = 1;
                actor[0xAD] = 0xFF;
            } else {
                actor[0xAC] = 0;
            }
        }
        if (*(u16 *)body & 0x400) {
            actor[0xAC] = 2;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 3;
        }
        break;
    }
    Actor32_act_tbl[actor[9]](actor, body);
    if (*(u16 *)body & 1) {
        switch (actor[9]) {
        case 0:
            if (*(u16 *)body & 0x200) {
                actor[9] = 3;
            } else {
                actor[9] = 1;
            }
            break;
        case 1:
            if (*(u16 *)body & 0x200) {
                actor[9] = 3;
            } else {
                actor[9] = 2;
            }
            break;
        case 2:
            if (*(u16 *)body & 0x200) {
                actor[9] = 3;
            } else {
                actor[9] = 1;
            }
            break;
        case 3:
            actor[8] = 2;
            actor[9] = 0;
            break;
        }
        *(s16 *)(actor + 0xA) = 0;
        *(u16 *)body &= 0xFFFE;
    }
}

/* Takes a hit: lowers the actor's health and plays the hit or block sound. */
void func_801193C8(u8 *actor, u8 *body) {
    s32 damage = *(s32 *)(body + 0x20) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(body + 0x20) & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)body = (*(u16 *)body & 0xFF1D) | 0x201;
            }
            Sound_call2(0xA0, (s16 *)(actor + 0x14));
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
        *(u16 *)body |= 4;
    } else {
        *(u16 *)body &= 0xFFFB;
    }
}

extern s32 func_8011953C(s16, s16, s32);

/* Waits out the delay, then clears the pending flag once the turn is done. */
void func_8011948C(u8 *actor, u8 *work) {
    if (*(u16 *)work & 0x10) {
        if (*(s16 *)(work + 6) > 0) {
            *(s16 *)(work + 6) = *(s16 *)(work + 6) - 1;
            return;
        }
        *(u16 *)work &= 0xFFEF;
    }
    if (*(u16 *)work & 8) {
        if (func_8011953C(*(s16 *)(actor + 0x14), *(s16 *)(actor + 0x18),
                          ((*(s16 *)(actor + 0x56) + 0x200) & 0xFFF) / 0x400) != 0) {
            *(u16 *)work &= 0xFFF7;
        }
    }
}

/* Tells whether a point lies outside the walkable part of the L-shaped room for this kind of path. */
s32 func_8011953C(s16 x, s16 z, s32 kind) {
    if (x < 0x200) {
        switch ((s16)kind) {
        case 0:
            if (x < -0x848 || z < 0x1000) {
                return 1;
            }
            break;
        case 1:
            if (x < -0x848 || z < 0x1000 || z > 0x20B4) {
                return 1;
            }
            break;
        case 2:
            if (x < -0x848 || z > 0x20B4) {
                return 1;
            }
            break;
        case 3:
            if (z < 0x1000 || z > 0x20B4) {
                return 1;
            }
            break;
        }
    } else if (z > 0x1000) {
        switch ((s16)kind) {
        case 0:
            if (x > 0x1A00) {
                return 1;
            }
            break;
        case 1:
            if (z > 0x20B4) {
                return 1;
            }
            break;
        case 2:
            if (x > 0x1A00 || z > 0x20B4) {
                return 1;
            }
            break;
        case 3:
            if (x > 0x1A00 || z > 0x20B4) {
                return 1;
            }
            break;
        }
    } else {
        switch ((s16)kind) {
        case 0:
            if (x < 0x200 || x > 0x1A00 || z < -0x200) {
                return 1;
            }
            break;
        case 1:
            if (z < -0x200) {
                return 1;
            }
            break;
        case 2:
            if (x < 0x200 || x > 0x1A00) {
                return 1;
            }
            break;
        case 3:
            if (x > 0x1A00 || z < -0x200) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

void func_8011986C(u8 *, u16 *);

/* Tips the part over while its flag is set and tips it back when clear. */
void func_80119718(u8 *actor, u16 *part) {

    if (actor[0xAC] == 1) {
        part[0] &= 0xFF7F;
    }
    if (part[0] & 0x80) {
        if (part[0] & 0x100) {
            if (!(part[4] & 3)) {
                func_8011986C(actor, part);
            }
            part[4]++;
        } else {
            if (*(s16 *)(actor + 0x54) >= 0x200) {
                *(s16 *)(actor + 0x54) = 0x200;
                part[0] |= 0x100;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
        }
    } else {
        part[4] = 0;
        part[0] &= 0xFEFF;
        if (*(s16 *)(actor + 0x54) > 0) {
            *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
        }
    }
    if (*(u32 *)(actor + 0x80) <= 0x8FFFF) {
        if (!(part[0] & 0x800)) {
            part[0] |= 0x800;
            Sound_call2(0x150, (s16 *)(actor + 0x14));
        }
    }
    if (*(u32 *)(actor + 0x80) > 0x240000) {
        part[0] &= 0xF7FF;
    }
}

void Vec_offset_by_heading(void *, s32, s32, s32, s32);
typedef struct { s32 v[4]; } Fix8011986C;

/* Throws one spark to each side of the actor. */
void func_8011986C(u8 *actor, u16 *unused) {
    s32 played;
    s32 base[4];
    s16 step[4];
    s32 offset[4];
    u8 *part;

    played = 0;
    Vec_offset_by_heading(base, *(s16 *)(actor + 0x56), 0x600, 0, 0);
    Vec_fixed_to_short(base, step);
    part = (u8 *)Shot_alloc();
    if (part != 0) {
        part[0] = 3;
        part[2] = 1;
        part[4] = 0;
        part[0xF] = 0x24;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0x1900, 0x480);
        *(Fix8011986C *)(part + 0x1C) = *(Fix8011986C *)offset;
        *(s32 *)(part + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(part + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(part + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(part + 0x1C, part + 0x14);
        *(s16 *)(part + 0x44) = *(u16 *)&step[0] << 8;
        *(s16 *)(part + 0x46) = 0x6000;
        *(s16 *)(part + 0x48) = *(u16 *)&step[2] << 8;
        *(s16 *)(part + 0x4A) = 0;
        *(s16 *)(part + 0x50) = 0;
        *(s16 *)(part + 0x4E) = 0;
        *(s16 *)(part + 0x4C) = 0;
        played = 1;
    }
    part = (u8 *)Shot_alloc();
    if (part != 0) {
        part[0] = 3;
        part[2] = 1;
        part[4] = 0;
        part[0xF] = 0x24;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0x1900, -0x480);
        *(Fix8011986C *)(part + 0x1C) = *(Fix8011986C *)offset;
        *(s32 *)(part + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(part + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(part + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(part + 0x1C, part + 0x14);
        *(s16 *)(part + 0x44) = *(u16 *)&step[0] << 8;
        *(s16 *)(part + 0x46) = 0x6000;
        *(s16 *)(part + 0x48) = *(u16 *)&step[2] << 8;
        *(s16 *)(part + 0x4A) = 0;
        *(s16 *)(part + 0x50) = 0;
        *(s16 *)(part + 0x4E) = 0;
        *(s16 *)(part + 0x4C) = 0;
        played = 1;
    }
    if (played) {
        Sound_call2(0xD0, (s16 *)(part + 0x14));
    }
}

extern u16 D_8013192C[];

/* Steers the actor from the input bits, or plays its idle sway. */
void func_80119A90(u8 *work, u8 *params) {
    if (*(u16 *)params & 0x40) {
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 0x20) & 0xFFF;
        if (*(s16 *)(work + 0x58) >= -0x7F) {
            *(s16 *)(work + 0x58) -= 8;
        }
        *(s16 *)(params + 0xC) = -1;
    } else if (*(u16 *)params & 0x20) {
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) - 0x20) & 0xFFF;
        if (*(s16 *)(work + 0x58) < 0x80) {
            *(s16 *)(work + 0x58) += 8;
        }
        *(s16 *)(params + 0xC) = -1;
    } else if (*(s16 *)(params + 0xC) == -1) {
        if (*(s16 *)(work + 0x58)) {
            if (*(s16 *)(work + 0x58) > 0) {
                *(s16 *)(work + 0x58) -= 8;
            } else {
                *(s16 *)(work + 0x58) += 8;
            }
            if (*(s16 *)(work + 0x58)) {
                return;
            }
        }
        *(u16 *)(params + 0xC) = (*(u16 *)(params + 2) >> 4) & 3;
    } else {
        *(u16 *)(work + 0x58) = D_8013192C[*(s16 *)(params + 0xC) % 36];
        *(u16 *)(params + 0xC) = (*(u16 *)(params + 0xC) + 1) & 0x7FFF;
    }
}

extern s32 func_80048EA4(void *, s32, s32, s32);

// Steer the hover height toward the target that fits the ground ahead.
void func_80119BE0(u8 *actor, u8 *work) {
    s32 pos[4];
    s16 out[4];
    s16 target;
    s32 height;

    if (*(u16 *) work & 0x60) {
        Vec_offset_by_heading(pos, *(s16 *) (actor + 0x56) + 0x80, 0x300, 0, 0);
    } else {
        Vec_offset_by_heading(pos, *(s16 *) (actor + 0x56), 0x1800, 0, 0);
    }
    pos[0] += *(s32 *) (actor + 0x1C);
    pos[2] += *(s32 *) (actor + 0x24);
    Vec_fixed_to_short(pos, out);
    height = func_80048EA4(out, (s32) D_80131920, 0, 0xFFFF);
    target = -0x4C0;
    if (height >= -0x27F) {
        target = -0x340;
    }
    if (*(s16 *) (actor + 0x16) > target) {
        if (*(s16 *) (work + 0x12) < 0x18) {
            *(s16 *) (work + 0x12) += 8;
        }
        *(s16 *) (work + 0x14) = 8;
        *(s16 *) (actor + 0x16) -= *(u16 *) (work + 0x12);
        if (*(s16 *) (actor + 0x16) < target) {
            *(s16 *) (actor + 0x16) = target;
        }
    } else if (*(s16 *) (actor + 0x16) < target) {
        if (*(s16 *) (work + 0x14) < 0x18) {
            *(s16 *) (work + 0x14) += 8;
        }
        *(s16 *) (work + 0x12) = 8;
        *(s16 *) (actor + 0x16) += *(u16 *) (work + 0x14);
        if (target < *(s16 *) (actor + 0x16)) {
            *(s16 *) (actor + 0x16) = target;
        }
    } else {
        *(s16 *) (work + 0x14) = 8;
        *(s16 *) (work + 0x12) = 8;
    }
    *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x16) << 16;
}

/* Returns 1 when the actor faces the target within 0x50. */
extern u8 Player_pos_fixed[];
s32 Vec_heading_fixed(void *, void *);

/* Returns 1 when the actor faces the target within 0x50. */
#define actor ((u8 *)arg)
s32 func_80119D90(void *arg) {
    if (*(s16 *)(actor + 0x56) - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0) {
 if (Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) - *(s16 *)(actor + 0x56) < 0x50) goto yes;
 return 0;
    } else {
 if (*(s16 *)(actor + 0x56) - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0x50) goto yes;
    }
    goto no;
yes:
    return 1;
no:
    return 0;
#undef actor
}

/* Bobs the object on the wave table until the flag sinks it. */
void Actor32_act0(u8 *actor, u8 *state) {
    extern s16 Sin64_tbl[];
    s32 wave;

    if (Sce_flag_test(0x610) == 0) {
        wave = Sin64_tbl[*(u16 *)(state + 4) & 0x3F];
        *(s16 *)(actor + 0x16) = ((wave * 3) >> 9) - 0x400;
        *(u16 *)(state + 4) += 1;
    } else {
        *(s16 *)(actor + 0x16) = -0x400;
        *(u16 *)(state + 4) = 0;
        *(u16 *)state |= 1;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

/* Chases the player in bursts, turning left or right as the timer runs out. */
void Actor32_act1(u8 *work, u8 *state) {
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    if (work[0xA] == 0) {
        *(s16 *)(state + 4) = *(s16 *)(state + 2) % 40 + 0x5A;
        work[0xA]++;
    }
    if (*(u16 *)state & 8) {
        hit = Sight_probe_check((s32)(state + 0x28), (s32)work);
        Obj_move_by_heading(work, 0x200, 0, 0);
        if (!(*(u16 *)state & 0x10)) {
            if (hit != 0) {
                *(u16 *)state |= 0x80;
            } else if (*(s16 *)(state + 4) < 0) {
                *(u16 *)state &= 0xFF7F;
                if (Vec_turn_step(work + 0x14, player + 0x14, *(s16 *)(work + 0x56), 0x800) > 0) {
                    *(u16 *)state |= 0x41;
                } else {
                    *(u16 *)state |= 0x21;
                }
            }
        }
        if (!(*(u16 *)state & 0x80)) {
            --*(u16 *)(state + 4);
        }
    } else {
        Sight_probe_reset(state + 0x28);
        Obj_move_by_heading(work, 0xC0, 0, 0);
        *(u16 *)state &= 0xFF7F;
        if (*(u16 *)(state + 2) & 1) {
            *(u16 *)state |= 0x41;
        } else {
            *(u16 *)state |= 0x21;
        }
    }
}

M2C_UNK Sight_probe_reset(void *);
s32 func_80119D90(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor32_act2(void *arg0, void *arg1) {
    u16 var_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg1, s16 *, 4) = (s16) ((M2C_FIELD(arg1, u16 *, 2) & 0x1F) + 0x40);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    Obj_move_by_heading(arg0, 0xC0, 0, 0);
    if (M2C_FIELD(arg1, u16 *, 0) & 8) {
        Sight_probe_check((s32) (arg1 + 0x28), (s32) arg0);
        if ((func_80119D90(arg0) != 0) || (M2C_FIELD(arg1, s16 *, 4) == 0)) {
            var_v0 = (M2C_FIELD(arg1, u16 *, 0) & 0xFF9F) | 1;
            goto block_8;
        }
    } else {
        Sight_probe_reset(arg1 + 0x28);
        if (M2C_FIELD(arg1, s16 *, 4) == 0) {
            M2C_FIELD(arg1, s16 *, 6) = 0x20;
            var_v0 = (M2C_FIELD(arg1, u16 *, 0) & 0xFF9F) | 0x19;
block_8:
            M2C_FIELD(arg1, u16 *, 0) = var_v0;
        }
    }
    M2C_FIELD(arg1, s16 *, 4) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 4) - 1);
}

RODATA_FILE(09);
typedef struct {
    s16 x, y, z, w;
} Vec_8011A194;
typedef struct {
    s32 x, y, z, w;
} Fixed_8011A194;
typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ u8 type;
    /* 0x03 */ u8 sub;
    /* 0x04 */ u8 mode;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ Vec_8011A194 pos;
    /* 0x1C */ Fixed_8011A194 fixed;
    /* 0x2C */ u8 pad2C[0x28];
    /* 0x54 */ Vec_8011A194 angle;
} Actor_8011A194;
typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 phase;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad6[4];
    /* 0x0A */ s16 age;
    /* 0x0C */ u8 padC[0xA];
    /* 0x16 */ s16 fallSpeed;
    /* 0x18 */ s32 hitFlags;
    /* 0x1C */ s32 hitKind;
} State_8011A194;
typedef struct {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ u8 type;
    /* 0x03 */ u8 sub;
    /* 0x04 */ u8 pad4[5];
    /* 0x09 */ u8 phase;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ s16 smokeX;
    /* 0x1E */ s16 smokeY;
    /* 0x20 */ s16 smokeZ;
    /* 0x22 */ u8 pad22[0x16];
    /* 0x38 */ Vec_8011A194 pos;
} Effect_8011A194;

#define SUBSTEP (((u8 *)actor)[0xA])
#define MOVE(speed) Obj_move_by_heading(actor, speed, 0, 0)
#define QUARTER (((actor->angle.y + 0x200) & 0xFFF) / 0x400)

/* Shot-down flyer: burns and glides ahead or circles while it looks for open ground, then falls, breaks up and explodes. */
void Actor32_act3(Actor_8011A194 *actor, State_8011A194 *state) {
    Effect_8011A194 *effect;
    Actor_8011A194 *wreck;
    Fixed_8011A194 ahead;
    Vec_8011A194 spot;

    switch (SUBSTEP) {
    case 0:
        effect = (Effect_8011A194 *)Effect_alloc();
        if (effect != NULL) {
            effect->kind = 5;
            effect->type = 0x80;
            effect->sub = 0x41;
            effect->pos = actor->pos;
        }
        Sound_call2(0xA1, (s16 *)&actor->pos);
        state->timer = 0x78;
        state->fallSpeed = 8;
        state->age = 0;
        state->flags |= 4;
        Vec_offset_by_heading(&ahead, actor->angle.y, 0x3C00, 0, 0);
        ahead.x += actor->fixed.x;
        ahead.z += actor->fixed.z;
        Vec_fixed_to_short(&ahead, &spot);
        SUBSTEP = func_8011953C(spot.x, spot.z, QUARTER) ? 1 : 2;
        break;
    case 1:
        actor->angle.y = (actor->angle.y + 0x20) & 0xFFF;
        MOVE(0xC0);
        Vec_offset_by_heading(&ahead, actor->angle.y, 0x3C00, 0, 0);
        ahead.x += actor->fixed.x;
        ahead.z += actor->fixed.z;
        Vec_fixed_to_short(&ahead, &spot);
        if (func_8011953C(spot.x, spot.z, QUARTER) == 0) {
            state->timer = 0x78;
            state->flags |= 8;
            SUBSTEP++;
        } else if (state->timer <= 0) {
            state->timer = 0;
            SUBSTEP = 4;
        } else {
            state->timer--;
        }
        break;
    case 2:
        MOVE(0x100);
        Vec_offset_by_heading(&ahead, actor->angle.y, 0x3C00, 0, 0);
        ahead.x += actor->fixed.x;
        ahead.z += actor->fixed.z;
        Vec_fixed_to_short(&ahead, &spot);
        if (func_8011953C(spot.x, spot.z, QUARTER) == 0) {
            if (func_80048EA4(&spot, (s32)D_80131920, 0, 0xFFFF) >= -0x27F) {
                state->age = 0;
                state->flags |= 0x400;
                SUBSTEP++;
                break;
            }
        } else {
            actor->angle.y = (actor->angle.y + 0x20) & 0xFFF;
            MOVE(0xC0);
        }
        if (state->timer <= 0) {
            state->timer = 0;
            SUBSTEP = 4;
        } else {
            state->timer--;
        }
        break;
    case 3:
        if (state->age == 0xA) {
            state->fallSpeed = 8;
        }
        if (state->age == 0x1E) {
            state->fallSpeed = 0xC;
        } else if (state->age == 0x32) {
            state->fallSpeed = 0x10;
        }
        if (state->age < 0x3C) {
            MOVE(0x100);
        }
        actor->pos.y += state->fallSpeed;
        actor->fixed.y = actor->pos.y << 16;
        if (actor->pos.y >= -0xBF || (state->hitFlags & 0x1000) || state->hitKind == 1) {
            state->timer = 0;
            SUBSTEP++;
        }
        break;
    case 4:
        actor->pos.y += state->fallSpeed;
        actor->fixed.y = actor->pos.y << 16;
        if (state->timer == 4) {
            actor->flags &= ~2;
            wreck = (Actor_8011A194 *)Actor_alloc();
            if (wreck != NULL) {
                wreck->flags = 1;
                wreck->type = 0;
                wreck->mode = 1;
                wreck->sub = 1;
                wreck->unk8 = 0;
                wreck->unkC = 0;
                wreck->pos = actor->pos;
                wreck->fixed.y -= 0xC8;
                wreck->fixed.x = wreck->pos.x << 16;
                wreck->fixed.y = wreck->pos.y << 16;
                wreck->fixed.z = wreck->pos.z << 16;
                wreck->angle = actor->angle;
                Obj_move_by_heading(wreck, -0x300, -0x400, 0);
            }
            func_80047148(actor, &actor->pos);
        }
        if ((state->timer & 3) == 0) {
            effect = (Effect_8011A194 *)Effect_alloc();
            if (effect != NULL) {
                effect->kind = 5;
                effect->type = 0x80;
                effect->sub = 0x42;
                effect->pos.x = actor->pos.x + (rand() & 0x3F);
                effect->pos.y = actor->pos.y + (rand() & 0x3F);
                effect->pos.z = actor->pos.z + (rand() & 0x3F);
            }
            Sound_call2(0xA1, (s16 *)&effect->pos);
        }
        if (state->timer == 9) {
            SUBSTEP++;
        } else {
            state->timer++;
        }
        break;
    case 5:
        state->flags |= 1;
        break;
    }
    if (SUBSTEP < 4) {
        effect = (Effect_8011A194 *)Effect_alloc();
        if (effect != NULL) {
            effect->kind = 1;
            effect->type = 0xB;
            effect->sub = 3;
            effect->unkE = 0x14;
            effect->unkC = 0;
            effect->unkD = 0;
            effect->unkF = 8;
            effect->smokeX = actor->pos.x;
            effect->smokeY = actor->pos.y;
            effect->smokeZ = actor->pos.z;
            effect->phase = state->phase & 0xF;
        }
    }
    state->age++;
}
#undef SUBSTEP
#undef MOVE
#undef QUARTER

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor32_free alone has 144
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

void Actor32_free(void) {
    ((void (*)())Actor_free)();
}

/* Actor update: applies the sprite flag, runs the state routine, then sets the move mode from step. */
extern s32 (*D_80131974[])();

void func_8011A7E8(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        Shadow_queue_obj(arg0, 0x30, 0x200, 0);
    }
    D_80131974[arg0->routine](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

/* Sets up the actor and remembers its starting pose. */
void func_8011A87C(UpdateActor *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
    *(s32 *)((u8 *)actor + 0x15C) = 0x200;
    actor->rot.x = 0;
    actor->rot.z = 0;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    *(s32 *)((u8 *)actor + 0x10) = 0;
    actor->forward = 0;
    actor->rise = 0;
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    actor->prevPos.y = actor->pos.y;
    actor->prevPos.z = actor->pos.z;
    actor->prevRot.x = actor->rot.x;
    actor->prevRot.y = actor->rot.y;
    actor->prevRot.z = actor->rot.z;
    actor->prevFixed.x = actor->fixed.x;
    actor->prevFixed.y = actor->fixed.y;
    actor->prevFixed.z = actor->fixed.z;
    actor->prevPos.x = actor->pos.x;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x48) = 0;
    *(s16 *)((u8 *)actor + 0x4C) = 0;
    *(s16 *)((u8 *)actor + 0x4E) = 0;
    *(s16 *)((u8 *)actor + 0x50) = 0;
    actor->step = 0;
    Obj_anim_set(actor, *(s8 *)((u8 *)actor + 0xE), 0);
    actor->options = 0;
    actor->routine++;
}

/* Move, then end the actor or start the queued animation. */
void func_8011A988(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

#include "stage_big_walker_8011a9ec.h"

/* Runs the big walker for one frame: saves its old place, runs its mode, plays its
   animation, finds which zones it and the player are in, and leaves effects at its parts. */
void Big_actor00_main(void *arg) {
    extern void (*Big_actor00_mode_tbl[])();
    extern WalkerZone_8011A9EC D_801319D4[];
    extern void Shadow_queue_pos(void *, s32, s32, s32);
    extern s32 func_8011D830(u8 *actor);
    WalkerActor_8011A9EC *actor = arg;
    WalkerActor_8011A9EC *player = (WalkerActor_8011A9EC *)&Player_work;
    WalkerWork_8011A9EC *work = &actor->work;
    WalkerPos_8011A9EC pos;
    s16 i;

    actor->oldAnim = actor->anim;
    actor->oldPos = actor->pos;
    actor->oldFixed = actor->fixed;
    actor->oldRot = actor->rot;
    for (i = 0; i < 14; i++) {
        actor->parts[i].color = 0x4210;
    }
    work->random = rand();
    work->distance = SquareRoot0(actor->distance);
    Big_actor00_mode_tbl[actor->mode](actor);
    if (actor->oldAnim != actor->anim) {
        Obj_anim_set(actor, actor->anim, 0);
    } else if (work->flags & 0x10) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_anim_set(actor, actor->anim, actor->blend);
    }
    if (work->flags & 8) {
        func_8011D830((u8 *)actor);
    }
    for (i = 0; i < 16; i++) {
        if ((player->pos.x >> 9) >= D_801319D4[i].left && (player->pos.x >> 9) < D_801319D4[i].right
            && (player->pos.z >> 9) >= D_801319D4[i].top && (player->pos.z >> 9) < D_801319D4[i].bottom) {
            break;
        }
    }
    work->playerZone = i;
    for (i = 0; i < 4; i++) {
        if ((actor->pos.x >> 9) >= D_801319D4[i].left && (actor->pos.x >> 9) < D_801319D4[i].right
            && (actor->pos.z >> 9) >= D_801319D4[i].top && (actor->pos.z >> 9) < D_801319D4[i].bottom) {
            break;
        }
    }
    if (i == 4) {
        i = 3;
    }
    work->zone = i;
    if (work->flags & 0x100) {
        pos = actor->parts[0];
        pos.y += 0x1E0;
        Shadow_queue_pos(&pos, 0x12C, 0x200, 0);
    }
    if (work->flags & 0x80) {
        for (i = 3; i < 13; i += 3) {
            pos = actor->parts[i];
            pos.y += 0xA0;
            Shadow_queue_pos(&pos, 0xC8, 0x155, actor->rot.y);
        }
    }
}

void Obj_model_set_extra(s32, s32);
extern s32 *Big_actor_param_tbl;
extern u8 D_801319C8[];
typedef struct { s32 a, b, c, d; } W4Slot;
typedef struct { s32 head[4]; W4Slot slot[9]; } W4Slots;
typedef struct { s16 colour, rest[3]; } W4Tint;
typedef struct { u8 head[0x186]; W4Tint tint[14]; } W4Tinted;
/* Sets up the actor, its part slots and its starting routine by kind. */
void Big_actor00_init(u8 *work) {
    u8 *state = work + 0x440;
    s16 i;
    s16 size;

    work[0] |= 2;
    *(s16 *)(work + 0x54) = 0;
    if (work[3] == 0) {
        *(s16 *)(work + 0x56) = (work[0xC] << 9) & 0xE00;
    }
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0xC] &= 0xF0;
    if (work[3] == 1) {
        Obj_model_set_extra((s32)work, 0);
    } else {
        Obj_model_set((s32)work, 0);
    }
    *(s32 *)(work + 0x158) = 0x04000400;
    *(s32 *)(work + 0x15C) = 0x400;
    *(s16 *)state = 0x19E;
    *(s32 *)(state + 4) = 0;
    *(s32 *)(state + 8) = 0;
    for (i = 0; i < 9; i++) {
        ((W4Slots *)state)->slot[i].a = 0;
        ((W4Slots *)state)->slot[i].b = 0;
    }
    Sight_probe_init(state + 0xA0, 0xA, -0x1F4);
    size = *(u8 *)(Big_actor_param_tbl[work[2]] + 8) << 6;
    *(u8 **)(work + 0x78) = D_801319C8;
    *(s16 *)(work + 0x6E) = size;
    *(s16 *)(work + 0xB0) = size;
    *(s16 *)(work + 0xB2) = size;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        break;
    case 2:
        work[8] = 3;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        break;
    case 1:
        work[8] = 3;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        break;
    }
    Obj_anim_set(work, 0, 0);
    for (i = 0; i < 0xE; i++) {
        ((W4Tinted *)work)->tint[i].colour = 0x4210;
    }
    *(s16 *)(work + 0x15E) = 0;
    state[0xED] = 1;
    state[0xEE] = 1;
    state[0xEB] = 0;
    state[0xEA] = 0;
    *(s16 *)(state + 4) = 0xF;
}

extern void (*Big_actor00_act_tbl[])(u8 *);
M2C_UNK func_8005D4C0();
void func_8011D1E0(void *arg);
M2C_UNK func_8011DA0C();

/* Runs the boss's step, draws it and clears its hit slots. */
void Big_actor00_play(u8 *actor) {
    u8 *slot;
    s32 i;
    s16 timer;

    if (*(u32 *)(actor + 0x520) < 0x1801) {
        func_8005D4C0();
    }
    if (*(u16 *)(actor + 0x440) & 2) {
        func_8011DA0C(actor);
    }
    Big_actor00_act_tbl[actor[9]](actor);
    if (*(u16 *)(actor + 0x440) & 1) {
        func_8011D1E0(actor);
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0x440) &= 0xFFFE;
    }
    timer = *(s16 *)(actor + 0x44A);
    if (timer != 0) {
        *(s16 *)(actor + 0x44A) = timer - 1;
    }
    func_80051B68((UpdateActor *)actor, 1, 0, 0x01000008);
    for (i = 8, slot = actor + 0x4C0; i >= 0; i--, slot -= 0x10) {
        *(s32 *)(slot + 0x10) = 0;
    }
}

M2C_UNK Big_actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor00_free(void) {
    Big_actor_free();
}

typedef struct {
    u8 pad00[9];
    u8 step;
    u8 tinted;
    u8 pad0B[9];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x1C];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0xC];
    s16 heading;
    u8 pad58[0x4C];
    u8 frame;
    u8 padA5[7];
    u8 anim;
    u8 animDone;
    u8 padAE[0xD8];
    struct { u16 color; u8 pad[6]; } parts[14];
    u8 pad1F6[0x24A];
    u16 flags;
    u16 pad442;
    s16 timer;
} Actor_8011B0B4;

/* Runs one step of a character that leaps up out of the scene, moves to a new spot and lands there. */
void Big_actor00_mode3(void *arg) {
    void func_8011CF8C();
    Actor_8011B0B4 *actor = arg;
    struct { u16 flags; u16 pad; s16 timer; } *work = (void *)&actor->flags;
    s16 i;

    switch (actor->step) {
    case 0:
        break;
    case 1:
        actor->anim = 0x10;
        if (actor->frame == 4) {
            work->timer = 0x78;
            work->flags &= 0xFFEF;
            actor->step++;
        }
        break;
    case 2:
        if (work->timer & 1) {
            ((void (*)(void *))func_8011CF8C)(actor);
        }
        work->timer--;
        if (work->timer == 2) {
            work->flags |= 0x10;
        }
        if (work->timer == 0) {
            actor->speedY = -0x1000;
            actor->step++;
        }
        actor->heading = (actor->heading + 6) & 0xFFF;
        break;
    case 3:
        actor->anim = 0x11;
        actor->speedY += 0x80;
        Obj_move_by_heading(actor, 0, actor->speedY, 0);
        actor->fixedY = actor->y << 16;
        if (actor->tinted != 0) {
            for (i = 0; i < 14; i++) {
                actor->parts[i].color = 0x2108;
            }
        }
        break;
    case 4:
        work->flags = (work->flags & 0xFE7F) | 0x10;
        actor->x = 0x800;
        actor->y = -1;
        actor->z = 0x2A00;
        actor->speedY = -0x1400;
        actor->animDone = 0;
        actor->heading = 0;
        actor->step = 3;
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        break;
    case 5:
        work->flags |= 0x180;
        actor->x = 0x400;
        actor->y = -0x2800;
        actor->z = 0x2100;
        actor->step = 3;
        actor->animDone = 0;
        actor->speedY = 0;
        actor->tinted = 1;
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        for (i = 0; i < 14; i++) {
            actor->parts[i].color = 0x2108;
        }
        break;
    case 6:
        actor->speedY += 0x80;
        Obj_move_by_heading(actor, 0, actor->speedY, 0);
        if (actor->y >= 0) {
            actor->y = -1;
            actor->speedX = actor->speedY = actor->speedZ = 0;
            actor->anim = 0x13;
            actor->step = 0;
            ((void (*)(void *))func_8011CF8C)(actor);
        }
        actor->fixedY = actor->y << 16;
        break;
    case 7:
        work->flags &= 0xFE7F;
        actor->step = 0;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor00_act0(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x444);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x444) = (s16) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 1;
}

s32 func_8011D580(u8 *);
void func_8011D6F8(u8 *);

/* Waits, winds up, then charges until it hits or times out. */
void Big_actor00_act1(u8 *actor) {
    u8 phase = actor[0xA];

    switch (phase) {
    case 0:
        if ((s16)--*(u16 *)(actor + 0x444) <= 0) {
            actor[0xAC] = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        actor[0xA] = phase + 1;
        *(u16 *)(actor + 0x444) = 0x96;
        *(s16 *)(actor + 0x448) = 0;
        break;
    case 2:
        if (*(u16 *)(actor + 0x440) & 0x200) {
            if (actor[0x52D] != 1) {
                goto expire;
            }
        } else {
            if (func_8011D580(actor) != 0) {
                *(u16 *)(actor + 0x440) |= 1;
                break;
            }
            if ((s16)--*(u16 *)(actor + 0x444) <= 0) {
            expire:
                actor[0x52E] = 1;
                *(u16 *)(actor + 0x440) |= 1;
                break;
            }
        }
        func_8011D6F8(actor);
        break;
    }
}

void Big_actor00_act2(EVE_WORK *evp) {
}

#include "stage_return_hop_8011b534.h"

/* Sends the actor from one spot to the next: turns it, moves it for the time the two spots give, then turns it toward the player. */
void Big_actor00_act3(void *arg) {
    extern s16 Player_aim_point;
    extern HopPos_8011B534 D_80131A14[];
    extern s32 Obj_aim_bearing_flags();
    extern void func_8011CF8C();
    HopActor_8011B534 *actor = arg;
    HopWork_8011B534 *work = &actor->work;
    HopActor_8011B534 *player = (HopActor_8011B534 *)&Player_work;
    s32 turn;
    s32 angle;
    s16 diff;

    if (actor->step == 0) {
        actor->step = 1;
        switch (actor->stage) {
        case 0:
            actor->anim = 2;
            break;
        case 1:
            actor->anim = 3;
            Sound_call2(0xCB, &actor->pos.x);
            break;
        case 3:
            actor->anim = 4;
            break;
        }
    } else {
        switch (actor->stage) {
        case 0:
            actor->yaw = (work->timer * work->toYaw + (14 - work->timer) * work->fromYaw) / 14;
            work->timer++;
            if (actor->animEnd == -1) {
                actor->stage++;
                actor->step = 0;
                actor->yaw = work->toYaw;
                work->timer = D_80131A14[work->toSpot].pad + D_80131A14[work->fromSpot].pad;
            }
            break;
        case 1:
            if (work->timer & 1) {
                func_8011CF8C(actor);
            }
            actor->speed = 0x400;
            Obj_move_by_heading(actor, 0x400, 0, 0);
            if (--work->timer == 0) {
                actor->speed = 0;
                actor->pos = D_80131A14[work->toSpot];
                *(HopPos_8011B534 *)&Player_aim_point = player->pos;
                actor->before = actor->pos;
                work->path[0] = 2;
                work->path[1] = 9;
                work->path[2] = 4;
                turn = Obj_aim_bearing_flags(actor, player, work->path, work->result);
                angle = (Vec_heading(&actor->pos, &player->pos) + 0x1000) & 0xFFF;
                if (turn & 1) {
                    s16 yaw;

                    work->side = -1;
                    do { do { yaw = actor->yaw; } while (0); } while (0);
                    diff = yaw - (s16)(angle - 0x1000);
                } else {
                    s16 from;

                    work->side = 1;
                    from = actor->yaw - 0x1000;
                    diff = angle - from;
                }
                work->timer = (diff & 0xFFF) / 64;
                actor->stage++;
            }
            break;
        case 2:
            if (work->timer & 1) {
                func_8011CF8C(actor);
            }
            actor->yaw = (actor->yaw + (work->side * 64)) & 0xFFF;
            if (--work->timer <= 0) {
                actor->step = 0;
                actor->stage++;
            }
            break;
        case 3:
            if (actor->animEnd == -1) {
                work->flags |= 1;
            }
            break;
        }
    }
}

void Big_actor00_act4(EVE_WORK *evp) {
}

typedef struct { s16 x, y, z, angle; } Place_8011B8F8;

typedef struct {
    u16 flags;
    s16 unk2;
    s16 time;
    u8 pad06[0xB8 - 0x6];
    Place_8011B8F8 from;
    Place_8011B8F8 to;
    u8 padC8[0xE8 - 0xC8];
    u8 high;
} Work_8011B8F8;

typedef struct {
    u8 pad00[0xA];
    u8 routine;
    u8 step;
    u8 pad0C[0x14 - 0xC];
    Place_8011B8F8 pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x56 - 0x4A];
    s16 angle;
    u8 pad58[0x74 - 0x58];
    s8 airborne;
    u8 pad75[0xA7 - 0x75];
    s8 animEnd;
    u8 padA8[0xAC - 0xA8];
    s8 anim;
    u8 padAD[0x440 - 0xAD];
    Work_8011B8F8 work;
} Actor_8011B8F8;

/* Leaps from one place to another: crouches, flies along the line between them while turning, then lands with a shake of the camera. */
void Big_actor00_act5(u8 *arg) {
    extern s32 Swing_Camera2();
    void func_8011CF8C();
    Actor_8011B8F8 *actor = (Actor_8011B8F8 *)arg;
    Work_8011B8F8 *work = &actor->work;
    s16 duration;
    s16 fromAngle;
    s16 toAngle;

    if (actor->step == 0) {
        actor->step = 1;
        switch (actor->routine) {
        case 0:
            actor->anim = 0x10;
            break;
        case 1:
            actor->anim = 0x11;
            Sound_call2(0xC9, &actor->pos.x);
            break;
        case 2:
            actor->anim = 0x12;
            break;
        }
    } else {
        switch (actor->routine) {
        case 0:
            if (actor->animEnd == -1) {
                actor->routine++;
                actor->step = 0;
                actor->airborne = 1;
                if (work->high == 0) {
                    actor->speedY = -0x700;
                } else {
                    actor->speedY = -0xE00;
                }
                work->time = 0;
            }
            break;
        case 1:
            if (actor->animEnd == -1) {
                actor->routine++;
                actor->step = 0;
            }
            break;
        case 3:
            if (actor->animEnd == -1) {
                work->flags |= 1;
            }
            break;
        }
    }
    if (actor->airborne != 0) {
        duration = work->high == 0 ? 0x1C : 0x38;
        actor->speedY += 0x80;
        Obj_move_by_heading(actor, 0, actor->speedY, 0);
        actor->pos.x = (work->time * work->to.x + (duration - work->time) * work->from.x) / duration;
        actor->pos.z = (work->time * work->to.z + (duration - work->time) * work->from.z) / duration;
        fromAngle = work->from.angle;
        toAngle = work->to.angle;
        if (toAngle - fromAngle >= 0x800) {
            fromAngle += 0x1000;
        } else if (fromAngle - toAngle >= 0x800) {
            toAngle += 0x1000;
        }
        actor->angle = (work->time * toAngle + (duration - work->time) * fromAngle) / duration;
        work->time++;
        if (actor->pos.y >= 0) {
            actor->pos = work->to;
            actor->pos.angle = 0;
            actor->angle = work->to.angle;
            work->from = work->to;
            actor->routine = 3;
            actor->speedX = actor->speedY = actor->speedZ = 0;
            actor->airborne = 0;
            actor->anim = 0x13;
            Sound_call2(0xCA, &actor->pos.x);
            func_8011CF8C(actor);
            Swing_Camera2(0x1E, 0x400, 0x2800, &actor->pos);
        }
        actor->fixedX = actor->pos.x << 16;
        actor->fixedY = actor->pos.y << 16;
        actor->fixedZ = actor->pos.z << 16;
    }
}

typedef struct {
    u16 flags;
    u16 side;
    u8 pad4[0xE2];
    s16 timer;
    u8 mode;
    u8 rounds;
    u8 leftCount;
    u8 rightCount;
} Body_8011BCF4;

/* Runs one attack: chooses its pattern and number of rounds, repeats the shot that many times and then finishes. */
void Big_actor00_act6(u8 *actor) {
    Body_8011BCF4 *body = (Body_8011BCF4 *)(actor + 0x440);
    void func_8011C9B0();
    void func_8011D0E8();

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        switch (actor[0xA]) {
        case 0:
            actor[0xAC] = 0x40;
            break;
        case 0xFF:
            actor[0xAC] = 0x42;
            break;
        default:
            actor[0xAC] = 0x41;
            break;
        }
    } else {
        switch (actor[0xA]) {
        case 0:
            if (*(s8 *)(actor + 0xA7) == -1) {
                actor[0xA]++;
                actor[0xB] = 0;
                if (body->side & 1) {
                    if (body->leftCount != 3 && !(body->flags & 0x400)) {
                        body->mode = 0;
                        body->rounds = 8;
                    } else {
                        body->mode = 2;
                        body->rounds = 0x20;
                    }
                    body->leftCount = (body->leftCount + 1) & 3;
                } else {
                    if (body->rightCount != 3 && !(body->flags & 0x400)) {
                        body->mode = 1;
                        body->rounds = 4;
                    } else {
                        body->mode = 3;
                        body->rounds = 8;
                    }
                    body->rightCount = (body->rightCount + 1) & 3;
                }
            }
            break;
        case 0xFF:
            if (*(s8 *)(actor + 0xA7) == -1) {
                body->flags |= 1;
            }
            break;
        default:
            if (body->mode == 2 || *(s8 *)(actor + 0xA7) == -1) {
                body->timer = 0;
                func_8011C9B0(actor);
                actor[0xA] = actor[0xA] < body->rounds ? actor[0xA] + 1 : 0xFF;
                actor[0xB] = 0;
                actor[0xAD] = 0xFF;
            }
            break;
        }
    }
    func_8011D0E8(actor, 2, !(body->flags & 0x400) ? 8 : 0x18);
}

/* Runs the attack pose of this enemy and keeps its effect going. */
void Big_actor00_act7(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x440);
    void func_8011CC64();
    void func_8011D0E8();

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        switch (actor[0xA]) {
        case 0:
            actor[0xAC] = 8;
            break;
        case 0xFF:
            actor[0xAC] = 0xA;
            break;
        case 1:
            Sound_call2(0xCF, (s16 *)(actor + 0x14));
        default:
            actor[0xAC] = 9;
            break;
        }
    } else {
        switch (actor[0xA]) {
        case 0:
            if (*(s8 *)(actor + 0xA7) == -1) {
                actor[0xA]++;
                actor[0xB] = 0;
                *(u16 *)(actor + 0x444) = 0;
                *(u16 *)(actor + 0x440) |= 0x40;
            }
            break;
        case 0xFF:
            if (*(s8 *)(actor + 0xA7) == -1) {
                *(u16 *)(actor + 0x440) |= 1;
            }
            break;
        default:
            actor[0xA]++;
            if (!(++state[2] & 1)) {
                func_8011CC64(actor);
                if (!(state[0] & 0x40)) {
                    actor[0xA] = 0xFF;
                    actor[0xB] = 0;
                }
            }
            break;
        }
    }
    func_8011D0E8(actor, 2, !(state[0] & 0x400) ? 2 : 6);
}

void func_8011CE1C(u8 *);
s32 func_8011D0E8(u8 *actor, s32 range, s32 speed);

/* Waits for the pose to reach its key frame, then emits pieces until time is up. */
void Big_actor00_act8(u8 *actor) {
    u8 *state = actor + 0x440;

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        actor[0xAC] = 0x43;
    } else {
        switch (actor[0xA]) {
        case 0:
            if (actor[0xA4] == 0x10) {
                actor[0xA]++;
                *(s16 *)(actor + 0x444) = 0;
            }
            break;
        case 1:
            if (!(++*(u16 *)(actor + 0x444) & 3)) {
                func_8011CE1C(actor);
            }
            if (*(s16 *)(actor + 0x444) >= 0x3D) {
                *(u16 *)(actor + 0x440) |= 1;
            }
            break;
        }
    }
    func_8011D0E8(actor, 2, !(*(u16 *)state & 0x400) ? 4 : 0x10);
}

typedef struct {
    u16 flags, roll;
    s16 timer;
    u8 pad6[0xE0 - 6];
    u32 distance;
    u8 padE4[0xE6 - 0xE4];
    s16 burst;
    u8 rush, chain;
    u8 padEA[0xED - 0xEA];
    u8 pose, prevPose;
} Work_8011C198;

typedef struct {
    u8 pad0[0xA];
    u8 stage, started;
    u8 padC[0x14 - 0xC];
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x52 - 0x46];
    s16 turnRate;
    ActorVector rot;
    u8 pad5C[0xA7 - 0x5C];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim;
} Actor_8011C198;

/* Runs the spinning attack: wind up, turn towards the player, spin across the floor throwing sparks, then stop. */
void Big_actor00_act9(void *arg) {
    void func_8011C9B0();
    void func_8011CF8C();
    Actor_8011C198 *actor = arg;
    Work_8011C198 *work = (Work_8011C198 *)((u8 *)arg + 0x440);

    if (actor->started == 0) {
        actor->started = 1;
        switch (actor->stage) {
        case 0:
            actor->anim = 2;
            break;
        case 1:
            actor->anim = 3;
            Sound_call2(0xCC, (s16 *)&actor->pos);
            break;
        case 3:
            actor->anim = 4;
            break;
        }
    } else {
        switch (actor->stage) {
        case 0:
            if (actor->seqCode == -1) {
                work->prevPose = work->pose;
                if (!(work->flags & 0x400)) {
                    work->timer = 0x3C;
                    work->chain = work->roll & 3;
                } else {
                    work->timer = 0x78;
                    work->chain = 0;
                }
                actor->turnRate = 0;
                actor->stage = 1;
                actor->started = 0;
            }
            break;
        case 1:
            if (work->timer & 1) {
                func_8011CF8C(actor);
            }
            if (--work->timer == 0) {
                actor->stage = 2;
                work->rush = work->roll & 1;
                if (work->rush) {
                    work->timer = 0x70;
                } else {
                    work->timer = 0x90;
                }
            }
            if ((func_8011D0E8((u8 *)actor, 2, !(work->flags & 0x400) ? 8 : 0x10) & 2) && work->chain == 0) {
                work->timer = 0x40;
                work->rush = 0;
                actor->stage = 4;
            }
            break;
        case 2:
            if (work->timer & 1) {
                func_8011CF8C(actor);
            }
            if (work->timer % 10 == 0) {
                Sound_call2(0xCD, (s16 *)&actor->pos);
            }
            if (work->timer-- != 0) {
                if (work->rush) {
                    if (actor->turnRate < 0x80) {
                        actor->turnRate += 4;
                    } else {
                        if (!(work->flags & 0x200)) {
                            actor->speed = work->roll & 0x3FF;
                        } else {
                            actor->speed = 0;
                        }
                        if (work->timer >= 0x30 && work->distance >= 0x300) {
                            work->burst = 5;
                            func_8011C9B0(actor);
                        }
                    }
                } else {
                    if (actor->turnRate < 0x40) {
                        actor->turnRate += 2;
                    } else {
                        if (!(work->flags & 0x200)) {
                            actor->speed = work->roll & 0x1FF;
                        } else {
                            actor->speed = 0;
                        }
                        if (work->timer >= 0x30 && work->timer <= 0x50 && work->distance >= 0x300) {
                            func_8011C9B0(actor);
                        }
                    }
                }
                actor->rot.y = (actor->rot.y + actor->turnRate) & 0xFFF;
                Obj_move_by_heading(actor, actor->speed, 0, 0);
            } else {
                actor->speed = 0;
                actor->turnRate = 0;
                actor->stage = 3;
                actor->started = 0;
            }
            break;
        case 3:
            if (actor->seqCode == -1) {
                work->flags |= 1;
            }
            break;
        case 4:
            if (work->timer & 1) {
                func_8011CF8C(actor);
            }
            func_8011D0E8((u8 *)actor, 2, !(work->flags & 0x400) ? 0x10 : 0x20);
            if (work->timer-- != 0) {
                if (!(work->timer & 3)) {
                    func_8011C9B0(actor);
                }
            } else {
                actor->speed = 0;
                actor->turnRate = 0;
                actor->stage = 3;
                actor->started = 0;
            }
            break;
        }
    }
}

/* Walker settling onto the ground. Step 0 sets a 28-frame wait. Step 1 counts
 * it down, moves forward, snaps to the floor height, and goes back to its
 * last good position if the floor is more than 32 units above or below it. */
void Big_actor00_act10(u8 *actor) {
    u16 *wait = (u16 *)(actor + 0x440);
    s32 floor;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x20;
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

typedef struct { u8 a; s8 state; u8 c, d; } Part8011C720;
extern u8 D_80131A1C[];
extern u8 D_80131A4C[];
extern s16 D_800B521E;
M2C_UNK func_80052528();
void Sound_seq_stop_all(void);
/* Sinks into place, throws debris, rises again and bursts. */
void Big_actor00_act11(u8 *actor) {
    ActorVector pos;
    u8 *effect;
    s32 part;

    if (D_800B521E >= 0) {
        Sce_flag_on(0x660);
        Sound_seq_stop_all();
    }
    switch (actor[0xA]) {
    case 0:
        *(ActorVector *)(actor + 0x14) = *(ActorVector *)D_80131A1C;
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        actor[0xA]++;
        break;
    case 1:
        actor[0xAC] = 0x20;
        if ((actor[0xB] & 3) == 0) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 7;
                effect[2] = 0x80;
                effect[3] = 2;
                part = D_80131A4C[actor[0xB] >> 2];
                pos = *(ActorVector *)(actor + part * 8 + 0x180);
                *(ActorVector *)(effect + 0x38) = pos;
                *(s8 *)((s32)actor + (part << 2) + 0xF9) = -1;
            }
        }
        if (++actor[0xB] >= 0x30) {
            actor[0xB] = 0;
            *(s16 *)(actor + 0x46) = 0;
            actor[0xA]++;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x46) += 0x80;
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46), 0);
        if (*(s16 *)(actor + 0x182) >= -0x64) {
            actor[0xA]++;
        }
        break;
    case 3:
        pos = *(ActorVector *)(actor + 0x14);
        pos.y = -1;
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0x24;
            *(ActorVector *)(effect + 0x38) = pos;
        }
        actor[8] = 2;
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        func_80052528(actor);
        break;
    }
}

extern void Obj_aim_velocity(void *, void *, s32);
extern void func_8011D044(void *, s32);

/* Fires one shot from the actor, aimed from its muzzle point. */
void func_8011C9B0(u8 *actor) {
    u8 *shot;
    u8 *player;
    u8 *work;
    s16 spread;
    s32 side, ahead;
    s32 reach;
    u8 *dest;
    s32 angle;
    s32 flag;

    player = (u8 *)&Player_work;
    shot = (u8 *)Shot_alloc();
    work = actor + 0x440;
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        flag = actor[0x528] & 1;
        shot[0xF] = flag;
        if (!flag) {
            if (!(actor[0x528] & 2)) {
                spread = (*(u16 *)(actor + 0x442) & 0x1F) - 0x10;
            } else {
                spread = (*(u16 *)(actor + 0x442) & 0x7F) - 0x40;
            }
        } else {
            spread = 0;
        }
        angle = spread + 0x800;
        ahead = rcos(*(s16 *)(actor + 0x56) + angle);
        side = rsin(*(s16 *)(actor + 0x56) + angle);
        *(s16 *)(actor + 0xC4) = *(u16 *)(actor + 0x14) + ((u32)(side * *(s32 *)(work + 0xE0)) >> 12);
        if (*(s8 *)(shot + 0xF) == 1) {
            *(u16 *)(actor + 0xC6) = *(u16 *)(player + 0x3AA) + 0x50;
        } else {
            *(u16 *)(actor + 0xC6) = *(u16 *)(player + 0x3AA);
        }
        *(s16 *)(actor + 0xC8) = *(u16 *)(actor + 0x18) + ((u32)(ahead * *(s32 *)(work + 0xE0)) >> 12);
        if (*(s8 *)(shot + 0xF) == 1) {
            *(s32 *)(shot + 0x1C) = *(s16 *)(actor + 0x180) + (side * 3 >> 5);
            *(s32 *)(shot + 0x20) = *(s16 *)(actor + 0x182) - 0x3C;
            *(s32 *)(shot + 0x24) = *(s16 *)(actor + 0x184) + (ahead * 3 >> 5);
        } else {
            *(s32 *)(shot + 0x1C) = *(s16 *)(actor + 0x180) + (side >> 4);
            *(s32 *)(shot + 0x20) = *(s16 *)(actor + 0x182) + 0x100;
            *(s32 *)(shot + 0x24) = *(s16 *)(actor + 0x184) + (ahead >> 4);
        }
        *(s32 *)(shot + 0x1C) <<= 16;
        *(s32 *)(shot + 0x20) <<= 16;
        *(s32 *)(shot + 0x24) <<= 16;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(u16 *)(player + 0xC4) = *(u16 *)(actor + 0xC4);
        *(u16 *)(player + 0xC6) = *(u16 *)(actor + 0xC6);
        *(u16 *)(player + 0xC8) = *(u16 *)(actor + 0xC8);
        if (*(s8 *)(shot + 0xF) != 0) {
            reach = 0x28;
            if (work[0xE8] & 2) {
                reach = 0x78;
            }
            Obj_throw_at(shot, player, reach, *(s16 *)(work + 0xE6) << 9);
            Sound_call2(0xCE, (s16 *)(actor + 0x14));
        } else {
            reach = 0x60;
            do { dest = player + 0xC4; } while (0);
            if (work[0xE8] & 2) {
                reach = 0x80;
            }
            Obj_aim_velocity(shot, dest, reach);
            Sound_call2(0xE3, (s16 *)(actor + 0x14));
        }
        func_8011D044(shot, work[0xE8] & 1);
    }
}

typedef struct { s16 x, y, z, pad; } Vec8011CC64;
s32 Vec_distance(PathPoint *from, PathPoint *to);
void Map_break_hit(s32, s32);
s16 Map_hit_life_get(s32);
s32 func_80048EA4(void *, s32, s32, s32);
s32 func_80049C54(void *, void *, s32, s32);

/* Sweeps ahead of the actor and drops the guard when something is in the way. */
void func_8011CC64(u8 *actor) {
    s32 point = 0;
    u8 *effect = Effect_alloc();
    u8 *state = actor + 0x440;
    s32 sine;
    s32 hit;
    s16 pos[4];

    if (effect != 0) {
        effect[0] = 7;
        effect[2] = 0x80;
        effect[3] = 0xFE;
        point = rcos(*(s16 *)(actor + 0x56) + 0x800);
        sine = rsin(*(s16 *)(actor + 0x56) + 0x800);
        pos[0] = *(u16 *)(actor + 0x14) + ((sine * (actor[0xA] + 4)) >> 6);
        pos[1] = -1;
        pos[2] = *(u16 *)(actor + 0x18) + ((point * (actor[0xA] + 4)) >> 6);
        point = (s32)(effect + 0x14);
        *(Vec8011CC64 *)(effect + 0x38) = *(Vec8011CC64 *)pos;
    }
    if ((u32)Vec_distance((PathPoint *)(actor + 0x14), (PathPoint *)(point + 0x24)) > *(s32 *)(actor + 0x520) + 0x200
        && actor[0xA] >= 0x3D) {
        *(u16 *)(actor + 0x440) &= 0xFFBF;
    }
    point += 0x24;
    hit = func_80049C54((void *)point, (void *)point, 0, 0xFFFF);
    if (hit != 0) {
        if (Map_hit_life_get(hit) != 0) {
            Map_break_hit(hit, 0x190);
            *(u16 *)state &= 0xFFBF;
        } else if (func_80048EA4((void *)point, 0, 0, effect[1]) < -0x80) {
            *(u16 *)state &= 0xFFBF;
        }
    }
}

extern s16 Player_aim_point;
extern s16 Player_aim_point_y;
extern s16 D_800B5278;

// Spawn the muzzle object ahead of the actor and fire it.
void func_8011CE1C(u8 *actor) {
    u8 *obj = (u8 *) Shot_alloc();
    u16 aim;
    s32 cosine;
    s32 sine;
    s32 dist;

    if (obj) {
        obj[0] = 3;
        obj[2] = 1;
        obj[4] = 0;
        obj[0xF] = 1;
        aim = *(u16 *) (actor + 0x442);
        cosine = rcos(aim & 0xFFF);
        sine = rsin(aim & 0xFFF);
        dist = ((u16) (aim * 4) >> 6) + 0x80;
        *(s16 *) (actor + 0xC4) = *(u16 *) &Player_pos + ((sine * dist) >> 12);
        *(s16 *) (actor + 0xC6) = *(u16 *) &Player_pos_y;
        *(s16 *) (actor + 0xC8) = *(u16 *) &Player_pos_z + ((cosine * dist) >> 12);
        ((s32 *) (obj + 0x1C))[0] = *(s16 *) (actor + 0x180);
        ((s32 *) (obj + 0x1C))[1] = *(s16 *) (actor + 0x182) - 0x104;
        ((s32 *) (obj + 0x1C))[2] = *(s16 *) (actor + 0x184);
        ((s32 *) (obj + 0x1C))[0] <<= 16;
        ((s32 *) (obj + 0x1C))[1] <<= 16;
        ((s32 *) (obj + 0x1C))[2] <<= 16;
        Vec_fixed_to_short(obj + 0x1C, obj + 0x14);
        Player_aim_point = *(u16 *) (actor + 0xC4);
        Player_aim_point_y = *(u16 *) (actor + 0xC6);
        D_800B5278 = *(u16 *) (actor + 0xC8);
        Obj_throw_at(obj, &Player_work, 0x32, 0);
        Sound_call2(0xCE, (s16 *) (actor + 0x14));
    }
}

typedef struct { s16 x, y, z, pad6; u8 pad8[0x10]; } Part_8011CF8C;
typedef struct { u8 pad0[0x180]; Part_8011CF8C part[5]; } Actor_8011CF8C;
typedef struct { s8 x0; u8 x1; u8 x2; s8 x3, x4; u8 pad5[0x17]; s16 x, y, z; } Effect_8011CF8C;
/* Spawns four effects at the actor's parts 1 to 4. */
void func_8011CF8C(Actor_8011CF8C *actor) {
    s16 i;
    Effect_8011CF8C *effect;

    for (i = 0; i < 4; i++) {
        effect = (Effect_8011CF8C *)Effect_alloc();
        if (effect != NULL) {
effect->x0 = 3;
effect->x2 = 0x83;
effect->x4 = 0;
effect->x3 = 3;
            effect->x = actor->part[i + 1].x;
            effect->y = -0x14;
            effect->z = actor->part[i + 1].z;
        }
    }
}

/* Spawns an effect of one of two kinds at the actor's position. */
void func_8011D044(void *arg, s32 kind) {
#define actor ((u8 *)arg)
    u8 *child = Effect_alloc();

    if (child != 0) {
        if (!(kind & 0xFF)) {
            child[0] = 1;
            child[2] = 0x84;
            child[3] = 1;
            child[4] = 0;
            child[0xC] = 0x20;
        } else {
            child[0] = 1;
            child[2] = 0x83;
            child[4] = 0;
            child[3] = 3;
        }
        *(u16 *)(child + 0x1C) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x1E) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x20) = *(u16 *)(actor + 0x18);
    }
}
#undef actor

#include "stage_w5_pair_8011d0e8.h"
extern PairPos_8011D0E8 D_800B5558;
s32 Obj_aim_bearing_flags();

/* Runs the hit test with a box of the given reach and turns away when only one side is touched. */
s32 func_8011D0E8(u8 *actor, s32 range, s32 speed) {
    s32 hit;

    *(PairPos_8011D0E8 *)&Player_aim_point = D_800B5558;
    *(PairPos_8011D0E8 *)(actor + 0xC4) = *(PairPos_8011D0E8 *)(actor + 0x180);
    *(s16 *)(actor + 0x508) = range;
    *(s16 *)(actor + 0x50A) = 9;
    *(s16 *)(actor + 0x50C) = 4;
    hit = Obj_aim_bearing_flags(actor, &Player_work, actor + 0x508, actor + 0x510);
    if (!(hit & 2)) {
        if (hit & 1) {
            *(u16 *)(actor + 0x56) -= speed;
        } else {
            *(u16 *)(actor + 0x56) += speed;
        }
        *(u16 *)(actor + 0x56) &= 0xFFF;
    }
    return hit;
}

#include "stage_w6_vec8.h"
typedef struct {
    u16 flags, turn;
    s16 timer;
    u8 pad6[0xB8 - 6];
    W6Vec8 from, to;
    u8 padC8[0x20];
    u8 progress;
    u8 padE9[4];
    u8 facing, next;
} Work_8011D1E0;
typedef struct {
    u8 pad0[9];
    u8 state;
    s16 step;
    u8 padC[8];
    W6Vec8 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
} Actor_8011D1E0;
/* Chooses the next move of an actor that walks between marked spots: turns, waits, or sets the start and end of a step. */
void func_8011D1E0(void *arg) {
#define actor ((Actor_8011D1E0 *)arg)
#define ABS_8011D1E0(x) ((x) < 0 ? -(x) : (x))
    extern W6Vec8 D_80131A14[];
    Work_8011D1E0 *work = (Work_8011D1E0 *)((u8 *)actor + 0x440);
    u8 *player = (u8 *)&Player_work;
    s16 angle;

    work->timer = 0;
    switch (actor->state) {
    case 1:
        if (work->facing != work->next) {
            angle = (work->facing - work->next + 4) << 10;
            if (work->next == 3) {
                angle += 0x800;
            }
            angle &= 0xFFF;
            if (angle - (actor->angle - 0x1000) < ABS_8011D1E0(angle - actor->angle)) {
                angle += 0x1000;
            }
            work->from = actor->pos;
            work->to = D_80131A14[work->facing];
            work->from.w = actor->angle;
            work->to.w = angle;
            if (actor->pos.x == D_80131A14[work->facing].x && actor->pos.z == D_80131A14[work->facing].z) {
                actor->state = 3;
            } else {
                actor->state = 5;
                work->progress = 0;
                work->flags |= 0x40;
            }
        }
        break;
    case 5:
        if (work->flags & 0x40) {
            actor->state = 3;
            work->flags &= ~0x40;
        } else {
            actor->state = 1;
            work->timer = 0x1E;
        }
        break;
    case 3:
        work->timer = 0xA;
        func_8011D6F8((u8 *)actor);
        break;
    case 6:
        actor->state = 1;
        work->timer = 0xF;
        break;
    case 7:
        actor->state = 1;
        work->timer = 0x1E;
        break;
    case 8:
        actor->state = 1;
        work->timer = 0x5A;
        break;
    case 9:
        if ((work->flags & 0x200) && actor->pos.x == D_80131A14[1].x && actor->pos.z == D_80131A14[1].z) {
            actor->state = 1;
            actor->step = 0;
            work->timer = 0xA;
        } else {
            work->from = actor->pos;
            work->to = D_80131A14[work->next];
            angle = Vec_heading(&work->to, player + 0x14);
            work->from.w = actor->angle;
            work->to.w = angle;
            work->progress = 0;
            actor->state = 5;
        }
        break;
    case 10:
        work->flags &= ~0x40;
        if (actor->life <= 0) {
            work->flags &= ~0x80;
            actor->state = 0xB;
            actor->step = 0;
        } else if (work->facing == work->next) {
            actor->state = 1;
            actor->step = 0;
            work->timer = 1;
        } else {
            work->from = actor->pos;
            work->to = D_80131A14[work->facing];
            angle = Vec_heading(&work->to, player + 0x14);
            work->from.w = actor->angle;
            work->to.w = angle;
            work->progress = 0;
            actor->state = 5;
        }
        break;
    }
#undef ABS_8011D1E0
#undef actor
}

typedef struct {
    u16 flags, turn;
    u8 pad4[0xEC - 4];
    u8 area, facing, next;
} Work_8011D580;

/* Picks the direction to face next from the area the actor stands in. Returns 1 when one was chosen. */
s32 func_8011D580(u8 *actor) {
    s32 chosen = 0;
    Work_8011D580 *work = (Work_8011D580 *)(actor + 0x440);
    s16 quarter = work->turn & 3;
    u8 area = work->area;

    switch (work->facing) {
    case 0:
        if (area == 1 || area == 5 || area == 8 || (area == 4 && quarter == 0)) {
            work->next = 1;
            chosen = 1;
        }
        break;
    case 1:
        if (area == 0 || (area == 4 && quarter == 0)) {
            work->next = 0;
            chosen = 1;
        } else if (area == 2 || (area == 5 && quarter == 0)) {
            work->next = 2;
            chosen = 1;
        } else if (area == 3 || area == 0xE || (area == 8 && quarter == 0)) {
            work->next = 3;
            chosen = 1;
        }
        break;
    case 2:
        if (area == 1 || area == 4 || area == 8 || (area == 5 && quarter == 0)) {
            work->next = 1;
            chosen = 1;
        }
        break;
    case 3:
        if (area == 1 || area == 4 || area == 5 || (area == 8 && quarter == 0)) {
            work->next = 1;
            chosen = 1;
        }
        break;
    }
    return chosen;
}

#include "stage_w6_vec8.h"
extern W6Vec8 D_80131A14[];
extern u8 D_80131A34[][4];

/* Picks the next action from the angle and starts moving toward its offset. */
void func_8011D6F8(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 row = (s16)(*(s32 *)(actor + 0x520) >> 10);

    if (row >= 6) {
        actor[9] = 1;
        return;
    }
    actor[9] = D_80131A34[row][*(u16 *)(actor + 0x442) & 3];
    *(s16 *)(actor + 0xA) = 0;
    if (actor[9] != 9) {
        if (!(((s32 (*)(u8 *, s32, s32))func_8011D0E8)(actor, 9, 0) & 2)) {
            *(W6Vec8 *)(actor + 0x4F8) = *(W6Vec8 *)(actor + 0x14);
            *(W6Vec8 *)(actor + 0x500) = D_80131A14[actor[0x52E]];
            *(s16 *)(actor + 0x506) = Vec_heading(actor + 0x500, player + 0x14);
            *(s16 *)(actor + 0x4FE) = *(u16 *)(actor + 0x56);
            actor[0x528] = 0;
            actor[9] = 5;
            *(s16 *)(actor + 0xA) = 0;
        }
    }
}

#include "stage_w7_8011d830.h"

/* Draws a trail from each of eight parts to the actor's marker. */
s32 func_8011D830(u8 *actor)
{
    Work8011D830 *work;
    s16 i;

    work = (Work8011D830 *)(actor + 0x440);
    work->key = *(u8 *)(Big_actor_param_tbl[actor[2]] + 0xA);
    for (i = 0; i < 8; i++) {
        if (i < 4) {
            work->pos = ((Upper8011D830 *)actor)->upper[i].pos;
        } else {
            work->pos = ((Actor8011D830 *)actor)->lower[i].pos;
        }
        Hit_sphere_add(&work->pos, 0xC8, 0, 0x8000, actor[1], (s32 *)work->trail[i],
                      work->key | 0x04880000, 0x800000, 0);
    }
    work->pos = *(Vec8011D830 *)(actor + 0x180);
    work->pos.x += rsin(*(s16 *)(actor + 0x56) + 0x800) >> 5;
    work->pos.z += rcos(*(s16 *)(actor + 0x56) + 0x800) >> 5;
    Hit_sphere_add(&work->pos, 0xC8, 0, 0x8000, actor[1], (s32 *)work->last,
                  work->key | 0x04880000, 0x800000, 0);
    return 1;
}

#include "stage_walker_hits_8011da0c.h"

/* Takes the hits on the big walker's nine parts off its life, lights the parts hit,
   and changes its routine or its state flags when enough life is gone. Always returns 1. */
M2C_UNK func_8011DA0C(void *arg) {
    WalkerActor_8011DA0C *actor = arg;
    WalkerWork_8011DA0C *work = &actor->work;
    s32 headDamage = 0;
    s32 damage;
    s16 i;

    actor->lifeBefore = actor->life;
    if (actor->routine != 3) {
        for (i = 0; i < 4; i++) {
            damage = work->hits[i].hit & 0xFFFFFF;
            if (damage != 0 && (work->hits[i].hit & 0x18000000)) {
                actor->life -= damage;
                actor->parts[i * 3 + 1].color = 0x7FFF;
                actor->parts[i * 3 + 2].color = 0x7FFF;
                actor->parts[i * 3 + 3].color = 0x7FFF;
                if (i == 0) {
                    headDamage += damage;
                    Sound_call2(0xA2, actor->pos);
                } else {
                    Sound_call2(0xA0, actor->pos);
                }
            }
        }
        for (i = 4; i < 8; i++) {
            damage = work->hits[i].hit & 0xFFFFFF;
            if (damage != 0 && (work->hits[i].hit & 0x18000000)) {
                actor->life -= damage;
                actor->parts[(i - 4) * 3 + 1].color = 0x7FFF;
                actor->parts[(i - 4) * 3 + 2].color = 0x7FFF;
                actor->parts[(i - 4) * 3 + 3].color = 0x7FFF;
                if (i == 4) {
                    headDamage += damage;
                    Sound_call2(0xA2, actor->pos);
                } else {
                    Sound_call2(0xA0, actor->pos);
                }
            }
        }
        damage = work->hits[8].hit & 0xFFFFFF;
        if (damage != 0 && (work->hits[8].hit & 0x18000000)) {
            actor->life -= damage;
            actor->parts[0].color = 0x7FFF;
            actor->parts[13].color = 0x7FFF;
            Sound_call2(0xA0, actor->pos);
        }
        if (actor->weapon == 1) {
            headDamage = 0;
        }
    } else {
        for (i = 0; i < 9; i++) {
            damage = work->hits[i].hit & 0xFFFFFF;
            if (damage != 0 && (work->hits[i].hit & 0x18000000)) {
                Sound_call2(0xA3, actor->pos);
            }
        }
    }
    if (actor->lifeBefore != actor->life) {
        if (actor->life <= 0) {
            if (work->zone == 1) {
                work->flags |= 4;
                work->flags &= 0xFF7D;
                actor->routine = 0xB;
                actor->step = 0;
                return 1;
            }
            actor->life = 1;
        }
        if (work->flags & 4) {
            work->headDamage += headDamage;
            if (work->headDamage >= ((u8 **)Big_actor_param_tbl)[actor->kind][9] * 4) {
                actor->routine = 0xA;
                actor->step = 0;
                work->headDamage = 0;
            }
        }
        if (actor->life <= ((u8 **)Big_actor_param_tbl)[actor->kind][0xB] << 6) {
            work->flags |= 0x200;
        }
        if (actor->life <= ((u8 **)Big_actor_param_tbl)[actor->kind][0xC] << 6) {
            work->flags |= 0x400;
        }
    }
    return 1;
}

extern s32 (*Big_actor09_r5_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor09_r5_main(UpdateActor *arg0) {
    Big_actor09_r5_mode_tbl[arg0->routine]();
    if ((arg0->flags & 2) && (M2C_FIELD(arg0, s32 *, 0x524) != 0)) {
        Shadow_queue_obj(arg0, 0x20, 0x200, 0);
    }
}

/* Sets up the actor and remembers the matching 0x2A entry. */
#include "stage_rec_8011de74.h"
extern Rec8011DE74 Actor_pool[];
extern s32 D_80131A74[];
extern u8 D_80131B04[];
extern s16 D_8013807C;

void Big_actor09_r5_init(u8 *actor) {
    s16 i;
    s32 height;
    s32 facing;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    facing = *(s8 *)(actor + 0xC);
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x56) = facing << 4;
    D_8013807C = 0;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    *(u8 **)(actor + 0x10) = D_80131B04;
    height = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    actor[0xD] = 0;
    actor[0xE] = D_80131A74[0];
    Obj_anim_set(actor, D_80131A74[*(s8 *)(actor + 0xD) * 2 - 1], 0);
    for (i = 0; i < 0x10; i++) {
        if ((Actor_pool[i].flags & 1) && Actor_pool[i].kind == 0x2A) {
            *(Rec8011DE74 **)(actor + 0x520) = &Actor_pool[i];
        }
    }
    actor[9] = 0;
    *(s32 *)(actor + 0x524) = 0;
    D_80138088 = (s32)actor;
    actor[8]++;
}

typedef struct { s16 x, y, z, pad; } Vec_8011DFD4;
typedef struct { s32 x, y, z, pad; } Fixed_8011DFD4;

typedef struct {
    s32 anim, frames;
} Cue_8011DFD4;

typedef struct {
    s8 mouth, eyes;
} Face_8011DFD4;

typedef struct {
    u8 pad00[8];
    u8 routine, step, phase;
    u8 pad0B[2];
    s8 cue;
    s8 frame;
    u8 x0F;
    u8 pad10[4];
    Vec_8011DFD4 pos;
    Fixed_8011DFD4 fixed;
    Vec_8011DFD4 prevPos;
    Fixed_8011DFD4 prevFixed;
    u8 pad44[0x10];
    Vec_8011DFD4 rot, prevRot;
    u8 pad64[0x24];
    s32 model;
    u8 pad8C[0x494];
    u8 *partner;
} Actor_8011DFD4;

typedef struct {
    u8 flags;
    u8 pad01[0xBC];
    u8 modes;
    u8 padBE[0xC6];
    void *target;
} Player_8011DFD4;

/* Plays a bystander's idle animations in turn, sets its mouth and eyes, and starts its talk routine when the player addresses it. */
void Big_actor09_r5_play(void *arg) {
    extern Cue_8011DFD4 D_80131A70[];
    extern s32 D_80131A74[];
    extern Face_8011DFD4 D_80131B00[];
    void func_8011E750();
    Actor_8011DFD4 *actor = arg;
    Player_8011DFD4 *player;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    player = (Player_8011DFD4 *)&Player_work;
    if (actor->frame++ == D_80131A74[actor->cue * 2]) {
        switch (actor->cue) {
        case 0:
            actor->cue++;
            Obj_anim_set(actor, D_80131A70[actor->cue].anim, 0);
            break;
        case 1:
            actor->cue++;
            Obj_anim_set(actor, D_80131A70[actor->cue].anim, 0);
            break;
        case 2:
            actor->cue = 9;
            break;
        case 4:
            D_8013807C = 0;
            actor->cue++;
            Obj_anim_set(actor, D_80131A70[actor->cue].anim, 0);
            break;
        case 3:
        case 5:
            actor->cue++;
            break;
        case 7:
            actor->cue++;
            Obj_anim_set(actor, D_80131A70[actor->cue].anim, 0);
            break;
        case 8:
            D_8013807C = 1;
            actor->cue = 3;
            Obj_anim_set(actor, D_80131A70[3].anim, 0);
            break;
        case 6:
        case 9:
            actor->cue = 0;
            Obj_anim_set(actor, D_80131A70[0].anim, 0);
            break;
        }
        actor->frame = 0;
    } else if (actor->partner[8] == 2 && D_8013807C != 1) {
        D_8013807C = 1;
        actor->cue = 3;
        actor->frame = 0;
        Obj_anim_set(actor, D_80131A74[actor->cue * 2 - 1], 0);
    } else if (D_80131A70[actor->cue].anim != -1) {
        Obj_anim_step((void *)actor);
    }
    Model_part_uv_copy(actor->model, 0x10000F, Uv_cell_offset(D_80131B00[D_8013807C].mouth, 0x33, 0x37, 5));
    Model_part_uv_copy(actor->model, 0x120011, Uv_cell_offset(D_80131B00[D_8013807C].eyes, 0x33, 0x37, 5));
    if (player->target == actor) {
        actor->step = 1;
        actor->phase = 0;
        actor->x0F = 0;
        player->target = NULL;
        player->modes |= 0x20;
        player->flags ^= 2;
    }
    if (actor->step == 1) {
        func_8011E750((void *)actor);
    }
}

/* Counts the frames of the current animation step and starts the next step when its time is up. */
void Big_actor09_r5_mode2(void *arg) {
    typedef struct {
        u8 pad0[0xD];
        s8 step, timer;
        u8 padF[0xA4 - 0xF];
        u8 seq;
        u8 padA5[0xAC - 0xA5];
        u8 action;
        u8 padAD[0x524 - 0xAD];
        s32 done;
    } Actor_8011E334;
    extern s32 D_80131A74[];
    extern s32 D_80131A70[];
#define actor ((Actor_8011E334 *)arg)
    s8 timer = actor->timer++;
    s8 step = actor->step;

    if (timer == D_80131A74[step * 2]) {
        switch (step) {
        case 9:
            actor->step = 10;
            Obj_anim_set(actor, D_80131A70[actor->step * 2], 0);
            break;
        case 10:
        case 11:
        case 13:
            actor->step++;
            Obj_anim_set(actor, D_80131A70[actor->step * 2], 0);
            break;
        case 15:
            actor->step++;
            Obj_anim_set(actor, D_80131A70[actor->step * 2], 0);
            actor->done = 1;
            break;
        case 12:
        case 14:
        case 16:
            actor->step++;
            break;
        case 17:
            break;
        }
        actor->timer = 0;
    } else if (D_80131A74[step * 2 - 1] != -1) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq);
    }
}
#undef actor

typedef struct {
    u8 pad00[0xD];
    s8 step;
    u8 pad0E;
    s8 timer;
    u8 pad10[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[0x3C];
    u16 angle;
    u8 pad58[0x4C];
    u8 frame;
} Actor_8011E490;

typedef struct {
    u8 active;
    u8 pad01;
    u8 kind;
    u8 step;
    u8 pad04[0x18];
    s16 x;
    s16 y;
    s16 z;
} Effect_8011E490;

/* Runs the actor straight on, then round in a circle, kicking up dust behind it. */
void Big_actor09_r5_mode3(void *arg) {
    Actor_8011E490 *actor = arg;
    Effect_8011E490 *effect;

    if (actor->frame == 4 || actor->frame == 10) {
        Sound_call2(0x112, &actor->x);
    }
    switch (actor->step) {
    case 0:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 4);
        Obj_move_by_heading(actor, 0x166, 0, 0);
        effect = (Effect_8011E490 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 1;
            effect->kind = 0x83;
            effect->step = 0;
            effect->x = actor->x + (rand() & 0x3F) - 0x1F;
            effect->y = actor->y + (rand() & 0x1F) - 0xF;
            effect->z = actor->z + (rand() & 0x3F) - 0x1F;
        }
        actor->timer++;
        actor->step++;
        break;
    case 1:
        ((void (*)(void *))Obj_anim_step)(actor);
        if (++actor->timer == 0x3C) {
            actor->timer = 0;
            actor->step++;
        } else {
            Obj_move_by_heading(actor, 0x166, 0, 0);
            effect = (Effect_8011E490 *)Effect_alloc();
            if (effect != NULL) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->step = 0;
                effect->x = actor->x + (rand() & 0x3F) - 0x1F;
                effect->y = actor->y + (rand() & 0x1F) - 0xF;
                effect->z = actor->z + (rand() & 0x3F) - 0x1F;
            }
        }
        break;
    case 2:
        ((void (*)(void *))Obj_anim_step)(actor);
        if (++actor->timer == 0x3C) {
            actor->timer = 0;
            actor->step += 2;
        } else {
            actor->angle = (actor->angle - 0x10) & 0xFFF;
            Obj_move_by_heading(actor, 0x166, 0, 0);
            effect = (Effect_8011E490 *)Effect_alloc();
            if (effect != NULL) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->step = 0;
                effect->x = actor->x + (rand() & 0x3F) - 0x1F;
                effect->y = actor->y + (rand() & 0x1F) - 0xF;
                effect->z = actor->z + (rand() & 0x3F) - 0x1F;
            }
        }
        break;
    case 3:
        ((void (*)(void *))Obj_anim_step)(actor);
        if (++actor->timer == 0x78) {
            actor->step++;
        } else {
            actor->angle = (actor->angle - 0x10) & 0xFFF;
            Obj_move_by_heading(actor, 0x166, 0, 0);
            effect = (Effect_8011E490 *)Effect_alloc();
            if (effect != NULL) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->step = 0;
                effect->x = actor->x + (rand() & 0x3F) - 0x1F;
                effect->y = actor->y + (rand() & 0x1F) - 0xF;
                effect->z = actor->z + (rand() & 0x3F) - 0x1F;
            }
        }
        break;
    case 4:
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor09_r5_mode4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        Obj_anim_set(arg0, 2, 0);
        M2C_FIELD(arg0, s8 *, 0xF) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xF) + 1);
    }
}

/* Runs the talk scene: moves the camera to this actor, then to its partner, showing one message at each, and gives control back. */
void func_8011E750(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed pos;
    u8 *partner;

    switch (actor[0xA]) {
    case 0:
        *(u8 *)&D_800C4C49 = 0xFF;
        *(u8 *)&Scene_work = 1;
        player[0] &= 0xFD;
        pos.x = *(s16 *)(actor + 0x180);
        pos.y = *(s16 *)(actor + 0x182) + 0x10;
        pos.z = *(s16 *)(actor + 0x184);
        Camera_shot_start(&pos, 0x100, 0xC00, Camera_pitch);
        actor[0xF] = 0;
        actor[0xA]++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 1);
            actor[0xA]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[0xF] = 0;
            actor[0xA]++;
            partner = (u8 *)D_8013808C;
            pos.x = *(s16 *)(partner + 0x180);
            pos.y = *(s16 *)(partner + 0x182);
            pos.z = *(s16 *)(partner + 0x184);
            Camera_shot_start(&pos, 0x100, 0x400, 0x100);
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 0xB);
            actor[0xA]++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[0xA]++;
            Camera_shot_end();
        }
        break;
    case 5:
        if (Camera_in_move() == 0) {
            player[0xBD] &= 0xDF;
            player[0] |= 2;
            actor[9] = 0;
            *(u8 *)&D_800C4C49 = 0;
            *(u8 *)&Scene_work = 0;
        }
        break;
    }
}

extern void (*Big_actor09_r6_mode_tbl[])();
extern u16 *D_80137F80;
extern u16 *D_80137F84;
extern u16 *D_80137F88;
extern u16 *D_80137F8C;

typedef struct {
    u16 held, previous;
    u8 pad4[0xC - 4];
    s16 left, leftBefore, right, rightBefore;
    s16 random;
} Work_8011E92C;

/* Updates the actor each frame: saves its pose and input, runs its routine, animates it and refreshes two pictures that changed. */
void Big_actor09_r6_main(UpdateActor *actor) {
    Work_8011E92C *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (Work_8011E92C *)((u8 *)actor + 0x500);
    if (actor->step == 0) {
        if (*(u16 *)0x1F800002 & 1) {
            actor->x15E = 0x3126;
        } else {
            actor->x15E = 0x3547;
        }
    } else {
        actor->x15E = 0x4210;
    }
    work->previous = work->held;
    work->random = rand();
    work->leftBefore = work->left;
    work->rightBefore = work->right;
    D_80137F88 = D_80137F80;
    D_80137F8C = D_80137F84;
    Big_actor09_r6_mode_tbl[actor->routine](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else if (work->held & 1) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq0);
    }
    if (work->leftBefore != work->left) {
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x10000F,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(work->left, 0x33, 0x37, 5));
    }
    if (work->rightBefore != work->right) {
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(work->right, 0x33, 0x37, 5));
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor09_r6_init(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s16 *, 0x502) = 1;
    M2C_FIELD(arg0, s16 *, 0x500) = 1;
    M2C_FIELD(arg0, s32 *, 0x504) = 0;
    M2C_FIELD(arg0, s32 *, 0x508) = 0;
    M2C_FIELD(arg0, s32 *, 0x50C) = 0;
    M2C_FIELD(arg0, s32 *, 0x510) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    Obj_model_set((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    Big_actor09_r6_play(arg0);
}

M2C_UNK func_8011F5A0(void *);
extern s32 (*Big_actor09_r6_act_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor09_r6_play(void *arg0) {
    Big_actor09_r6_act_tbl[M2C_FIELD(arg0, u8 *, 9)]();
    func_8011F5A0(arg0);
}

M2C_UNK Big_actor_free();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Big_actor09_r6_free(void) {
    Big_actor_free();
}

#include "stage_scene_face_8011ec1c.h"

/* Sets up the pose of the current scene phase once, then changes eyes and mouth at set frames of it. */
void Big_actor09_r6_act0(void *arg) {
#define person ((ScenePerson_8011EC1C *)arg)
    extern u16 *D_80137F84;
    extern u16 *D_80131B84[];
    SceneFace_8011EC1C *face = &person->face;

    if (person->started == 0) {
        person->started = 1;
        face->timer = 0;
        switch (person->phase) {
        case 0:
            person->action = 1;
            face->flags &= 0xFFFE;
            D_80137F84 = D_80131B84[3];
            face->eyes = 0xC;
            face->mouth = 7;
            break;
        case 1:
            person->action = 1;
            face->flags &= 0xFFFE;
            D_80137F84 = D_80131B84[0];
            face->eyes = 3;
            face->mouth = 0;
            break;
        case 2:
            person->action = 1;
            face->flags &= 0xFFFE;
            D_80137F84 = D_80131B84[0];
            face->eyes = 3;
            face->mouth = 1;
            break;
        case 3:
            face->flags |= 1;
            D_80137F84 = D_80131B84[1];
            face->eyes = 4;
            face->mouth = 4;
            break;
        case 4:
            person->action = 2;
            D_80137F84 = D_80131B84[2];
            face->eyes = 9;
            face->mouth = 6;
            break;
        }
    } else {
        face->timer++;
        switch (person->phase) {
        case 0:
            switch (face->timer) {
            case 10:
                face->flags |= 4;
                break;
            case 210:
                face->eyes = 0xC;
                face->flags &= 0xFFFB;
                break;
            }
            break;
        case 1:
            switch (face->timer) {
            case 40:
                face->flags |= 4;
                break;
            case 70:
                face->eyes = 3;
                face->flags &= 0xFFFB;
                break;
            }
            break;
        case 2:
            switch (face->timer) {
            case 15:
            case 115:
                face->flags |= 4;
                break;
            case 85:
            case 195:
                face->eyes = 3;
                face->flags &= 0xFFFB;
                break;
            case 221:
                face->mouth = 3;
                break;
            case 220:
            case 224:
                face->mouth = 2;
                break;
            }
            break;
        case 3:
            switch (face->timer) {
            case 20:
            case 100:
                face->flags |= 4;
                break;
            case 80:
            case 210:
                face->eyes = 4;
                face->flags &= 0xFFFB;
                break;
            }
            if (face->timer == 255) {
                face->mouth = 5;
                face->eyes = 5;
            }
            break;
        case 4:
            switch (face->timer) {
            case 10:
                face->eyes = 7;
                break;
            case 35:
                face->eyes = 8;
                break;
            case 45:
                face->flags |= 4;
                break;
            case 100:
                face->eyes = 9;
                face->flags &= 0xFFFB;
                break;
            case 115:
            case 190:
                face->flags |= 4;
                break;
            case 170:
            case 382:
                face->eyes = 0xC;
                face->flags &= 0xFFFB;
                break;
            }
            if (face->timer == 110) {
                person->action = 3;
                D_80137F84 = D_80131B84[3];
                face->eyes = 0xC;
                face->mouth = 7;
            }
            break;
        }
    }
#undef person
}

typedef struct {
    u16 flags;
    u8 pad2[4 - 2];
    s16 clock;
    u8 pad6[0xC - 6];
    s16 face, hold, mouth, x12;
} Work_8011EFF8;

typedef struct {
    u8 pad0[9];
    u8 ready, step, started;
    u8 padC;
    s8 changed;
    u8 next;
    u8 padF[0xAC - 0xF];
    u8 anim, prevAnim;
    u8 padAE[0x108 - 0xAE];
    u8 x108;
    u8 pad109[0x500 - 0x109];
    Work_8011EFF8 work;
} Actor_8011EFF8;

/* Changes the actor's animation, eyes and mouth at scripted frames of each part of the scene. */
void Big_actor09_r6_act1(void *arg) {
    extern u16 *D_80137F84;
    extern u16 *D_80131B84[];
    Actor_8011EFF8 *actor = arg;
    Work_8011EFF8 *work = &actor->work;

    if (actor->changed != 0) {
        actor->step = actor->next;
        actor->changed = 0;
        actor->started = 0;
    }
    if (actor->started == 0) {
        actor->started = 1;
        actor->work.clock = 0;
        switch (actor->step) {
        case 0:
            actor->anim = 4;
            work->face = 7;
            work->flags &= 0xFFFE;
            D_80137F84 = D_80131B84[3];
            work->mouth = 0xC;
            work->x12 = work->hold = 0xFF;
            break;
        case 3:
            actor->anim = 5;
            work->face = 8;
            break;
        case 5:
            actor->anim = 6;
            actor->x108 = 0x13;
            D_80137F84 = D_80131B84[4];
            work->mouth = 0xF;
            work->face = 9;
            break;
        case 6:
            actor->anim = 7;
            actor->x108 = 4;
            break;
        case 8:
            D_80137F84 = D_80131B84[3];
            work->mouth = 4;
            work->face = 0xB;
            break;
        case 9:
            work->face = 7;
            D_80137F84 = D_80131B84[2];
            work->flags |= 4;
            break;
        }
    } else {
        actor->work.clock++;
        switch (actor->step) {
        case 0:
            switch (work->clock) {
            case 0x28:
                work->flags |= 4;
                break;
            case 0x4B:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            if (work->clock == 0x10) {
                work->flags |= 1;
                actor->ready = 1;
            }
            break;
        case 1:
            switch (work->clock) {
            case 0xA:
                work->flags |= 4;
                break;
            case 0x50:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            break;
        case 3:
            switch (work->clock) {
            case 5:
            case 0x32:
            case 0x5A:
                work->flags |= 4;
                break;
            case 0x1E:
            case 0x55:
            case 0x94:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            break;
        case 5:
            switch (work->clock) {
            case 0xA:
                work->flags |= 4;
                break;
            case 0xAA:
                work->mouth = 0xF;
                work->flags &= 0xFFFB;
                break;
            case 0x32:
            case 0xB4:
                work->face = 0xA;
                break;
            case 0x36:
            case 0xB8:
                work->face = 9;
                break;
            }
            break;
        case 6:
            switch (work->clock) {
            case 5:
            case 0xAA:
                work->flags |= 4;
                break;
            case 0x87:
            case 0xFF:
                work->mouth = 0xF;
                work->flags &= 0xFFFB;
                break;
            case 0x28:
            case 0xC8:
                work->face = 0xA;
                break;
            case 0x2C:
            case 0xCC:
                work->face = 9;
                break;
            }
            break;
        case 8:
            switch (work->clock) {
            case 0x1E:
            case 0x46:
            case 0x78:
            case 0xC8:
                work->flags |= 4;
                break;
            case 0x41:
            case 0x73:
            case 0xB9:
            case 0xFF:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            switch (work->clock) {
            case 0x1E:
                actor->anim = 8;
                work->face = 7;
                break;
            case 0x46:
                actor->anim = 9;
                break;
            case 0x5A:
            case 0x7D:
                actor->prevAnim = 0;
                break;
            case 0xD2:
                actor->anim = 0xA;
                break;
            }
            break;
        case 9:
            switch (work->clock) {
            case 1:
                actor->anim = 0xB;
                break;
            case 0xBE:
            case 0x113:
                actor->anim = 0xC;
                break;
            case 0xF5:
                actor->anim = 0xD;
                work->face = 0xC;
                work->mouth = 0x10;
                work->flags &= 0xFFFB;
                break;
            }
            break;
        }
    }
}

extern u16 *D_80137F84;
extern u16 *D_80137F8C;
#include "stage_repeat_8011f5a0.h"

/* While the button is held, read the next value of the table every third frame. */
M2C_UNK func_8011F5A0(void *arg) {
#define actor ((Actor_8011F5A0 *)arg)
    Repeat_8011F5A0 *input = &actor->input;
    if (D_80137F84 != D_80137F8C || ((actor->input.held ^ actor->input.previous) & 4)) {
        actor->input.count = 0;
    }
    if (input->held & 4) {
        s16 step = input->count / 3;
        s16 rest = input->count % 3;
        if (rest == 0) {
            input->value = D_80137F84[step];
        }
        input->count = (input->count + 1) & 0xF;
    }
}
#undef actor

extern void (*Big_actor09_r7_mode_tbl[])(UpdateActor *, u8 *);
void func_80120120(UpdateActor *actor, u8 *work);
/* Saves an actor's pose, runs its routine and the follow-up step. */
void Big_actor09_r7_main(UpdateActor *actor) {
    u8 *work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0x4E0;
    Big_actor09_r7_mode_tbl[actor->routine](actor, work);
    func_80120120(actor, work);
}

extern u8 D_80131BBC[];
extern u8 D_800C4C4D;
extern u8 Scene_part;
extern s32 Scene_cue_time;
void func_801200DC(u8 *, s32);
void func_80120268(UpdateActor *);

/* Drives an actor through the four steps of its sequence with a partner. */
void Big_actor09_r7_init(UpdateActor *actor, u8 *partner) {
    switch (actor->step) {
    case 0:
        if (actor->padA[0] == 0) {
            actor->flags |= 2;
            Obj_model_set((s32)actor, (s32)&actor->kind + 1);
            *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
            *(s32 *)((u8 *)actor + 0x15C) = 0x200;
            actor->x15E = 0x4210;
            *(s32 *)((u8 *)actor + 0x78) = 0;
            actor->pos.y += func_80048E6C((u8 *)actor);
            actor->fixed.y = actor->pos.y << 16;
            partner[0x15] = 0;
            func_801200DC(partner, 0);
            Obj_anim_set(actor, D_80131BBC[actor->routine], 0);
            func_80120268(actor);
            actor->padA[0]++;
        } else {
            if (!(actor->seq0 & 1)) {
                func_80120268(actor);
            }
            Obj_anim_step(actor);
        }
        break;
    case 1:
        if (actor->padA[0] == 0) {
            Obj_anim_set(actor, 0x19, 0);
            func_80120268(actor);
            actor->padA[0]++;
        } else {
            if (!(actor->seq0 & 1)) {
                func_80120268(actor);
            }
            Obj_anim_step(actor);
        }
        break;
    case 2:
        if (partner[0x15] & 1) {
            func_80120268(actor);
        }
        partner[0x15]++;
        Obj_anim_set(actor, 0x1A, 0);
        break;
    case 3:
        if (actor->padA[0] == 0) {
            Obj_anim_set(actor, 0x1A, 0);
            actor->padA[0]++;
        } else {
            if (actor->seq0 == 9) {
                func_80120348(actor);
            }
            Obj_anim_step(actor);
            if (D_800C4C4D == 4 && Scene_part == 0 && Scene_cue_time == 1) {
                actor->step = 0;
                actor->padA[0] = 0;
                actor->routine++;
            }
        }
        break;
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

void func_80120348(u8 *);
void func_80120434(u8 *);

#include "stage_w11_scene.h"

/* Starts the actor on its first frame, then follows the scene mode. */
void Big_actor09_r7_play(u8 *actor, u8 *piece) {
    SceneView8011F988 *scene = (SceneView8011F988 *)&Scene_work;

    if (actor[9] == 0) {
        piece[0x15] = 0;
        piece[0x14] = 0;
        func_801200DC(piece, 0);
        func_80120348(actor);
        Obj_anim_set(actor, D_80131BBC[actor[8]], 0);
        actor[9]++;
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (scene->busy == 0) {
        if (scene->mode == 0xE || scene->mode == 0x18 || scene->mode == 0x28) {
            func_801200DC(piece, 1);
            func_80120434(actor);
        }
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

void func_801200DC(u8 *state, s32 mode);

/* Run the actor's timed animation switching. */
void Big_actor09_r7_mode2(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        func_801200DC(state, 5);
        Obj_anim_set(actor, D_80131BBC[actor[8]], 0);
        state[0x16] = 0;
        actor[9]++;
    } else {
        switch (state[0x16]) {
        case 5:
        case 0x14:
        case 0x50:
            func_801200DC(state, 2);
            break;
        case 0xA:
        case 0x46:
        case 0x87:
            func_801200DC(state, 5);
            break;
        }
        Obj_anim_step((UpdateActor *)actor);
        state[0x16]++;
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

/* Advances the shared step counter, then fires or turns the actor. */
void Big_actor09_r7_mode3(u8 *work, u8 *other) {
    if (*(u8 *)&D_800C4C4F == 3) {
        work[9]++;
        D_800C4C4F++;
    }
    if (work[9] == 0) {
        ((void (*)(u8 *, s32))func_801200DC)(other, 3);
        Obj_anim_set(work, D_80131BBC[work[8]], 0);
    } else {
        if (*(s8 *)(work + 0xA7) == -1) {
            work[9] = 0;
            *(u16 *)(work + 0x56) += 0x80;
            work[8]++;
        }
        Obj_anim_step((UpdateActor *)work);
    }
    Shadow_queue_obj((UpdateActor *)work, 0x30, 0x200, 0);
}

void Big_actor09_r7_mode4(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        *(s16 *)(actor + 0x56) = 0x800;
        Obj_anim_set(actor, D_80131BBC[actor[8]], 0);
        state[0x14] = 0;
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) & 0x80) {
            if (state[0x14] != 0) {
                actor[9] = 0;
                actor[8]++;
                goto update;
            }
            state[0x14]++;
        }
        *(s32 *)(actor + 0x24) += 0x43E1D;
        *(u16 *)(actor + 0x18) += 4;
    update:
        Obj_anim_step((UpdateActor *)actor);
    }
    if (*(s8 *)(actor + 0xA6) != 0) {
        Sound_call(0x111, 0, 0);
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

// Plays the start motion, then drifts the actor for a while and spawns the trail at first.
void Big_actor09_r7_mode5(UpdateActor *actor, u8 *work) {
    if (actor->step == 0) {
        Obj_anim_set(actor, D_80131BBC[actor->routine], 0);
        work[0x15] = 0;
        actor->step++;
    } else {
        if (actor->seqCode == -1) {
            actor->step = 0;
            actor->routine++;
        } else {
            if (work[0x15] < 0x28) {
                if (!(work[0x15] & 1)) {
                    actor->fixed.y += 0xFFFC0000;
                    actor->pos.y -= 4;
                } else {
                    actor->fixed.y += 0xFFF98000;
                    actor->pos.y -= 3;
                }
                actor->fixed.x += 0x30000;
                actor->pos.x += 3;
            }
            work[0x15]++;
        }
        Obj_anim_step(actor);
    }
    if (work[0x15] < 8) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

void func_801200DC();

/* Runs one step of a timed animation sequence on the actor and its part. */
void Big_actor09_r7_mode6(u8 *actor, u8 *part) {
    if (actor[9] == 0) {
        *(u16 *)(actor + 0x56) += 0x200;
        func_801200DC(part, 6);
        Obj_anim_set(actor, D_80131BBC[actor[8]], 0);
        part[0x15] = 0;
        part[0x16] = 0;
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[9] = 0;
            actor[8]++;
        }
        switch (part[0x16]) {
        case 0:
        case 0x41:
        case 0xAA:
            func_801200DC(part, 4);
            break;
        case 0x3C:
        case 0xA5:
        case 0xFF:
            func_801200DC(part, 6);
            break;
        }
        part[0x16]++;
        if (part[0x15] < 0xAA && actor[0xA4] == 0xE) {
            Obj_anim_set(actor, D_80131BBC[actor[8]], 0xE);
            part[0x15]++;
        } else {
            Obj_anim_step((UpdateActor *)actor);
        }
    }
}

/* Starts the pose chosen by the actor's kind, then keeps it playing. */
void Big_actor09_r7_mode7(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        func_801200DC(state, 3);
        Obj_anim_set(actor, D_80131BBC[actor[8]], 0);
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            Big_actor_free(actor);
        }
        Obj_anim_step((UpdateActor *)actor);
    }
}

extern s32 D_80131C64[];
extern s32 D_80131C80[];

/* Resets two script channels and points them at the scripts of the mode. */
void func_801200DC(u8 *state, s32 mode) {
    *(s16 *)(state + 0x4) = 0;
    *(s16 *)(state + 0x2) = 0;
    *(s16 *)(state + 0x0) = 0;
    *(s16 *)(state + 0xA) = 0;
    *(s16 *)(state + 0x8) = 0;
    *(s16 *)(state + 0x6) = 0;
    *(s32 *)(state + 0xC) = D_80131C64[mode];
    *(s32 *)(state + 0x10) = D_80131C80[mode];
}

#include "stage_w7_80120120.h"

#define face ((Face80120120 *)work)

/* Advances the two face animation tracks and uploads changed frames. */
void func_80120120(UpdateActor *actor, u8 *work)
{
    s16 next;

    face->track[0].prevFrame = face->track[0].frame;
    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x10000F,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(face->track[0].frame, 0x33, 0x37, 5));
    }

    face->track[1].prevFrame = face->track[1].frame;
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(face->track[1].frame, 0x33, 0x37, 5));
    }
}
#undef face

/* Spawns eight scattered effects around the actor. */
extern u8 D_80131C9C[];
extern u8 D_80131CA4[];

void func_80120268(UpdateActor *self) {
    u8 *actor = (u8 *)self;
    u8 *effect;
    s32 i;

    for (i = 0; i < 8; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0xB;
            effect[3] = 1;
            effect[0xC] = 0;
            effect[0xD] = 0;
            *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + (s8)D_80131C9C[i];
            *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) + (rand() & 0x3F) - 0x20;
            *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + (s8)D_80131CA4[i];
            effect[9] = rand() & 0xF;
        }
    }
}

extern u8 D_80131CAC[];
extern u8 D_80131CB4[];
extern u8 D_80131CBC[];

/* Throws eight pieces around the actor. */
void func_80120348(u8 *actor) {
    u8 *effect;
    s32 i;
    for (i = 0; i < 8; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0xB;
            effect[3] = 1;
            effect[0xC] = 0;
            effect[0xD] = 0;
            *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + (s8)D_80131CAC[i];
            *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) + (s8)D_80131CB4[i] - 0x78;
            *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + (s8)D_80131CBC[i];
            effect[9] = rand() & 0xF;
        }
    }
}

/* Spawns a small effect just above the actor, jittered sideways. */
void func_80120434(u8 *actor) {
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 1;
        child[2] = 0xB;
        child[3] = 0;
        child[0xC] = 0;
        child[0xD] = 0;
        *(u16 *)(child + 0x1C) = *(u16 *)(actor + 0x14) + ((rand() & 1) - 8);
        *(s16 *)(child + 0x1E) = -0x84;
        *(u16 *)(child + 0x20) = *(u16 *)(actor + 0x18) + ((rand() & 1) - 0xF);
        child[9] = 0;
    }
}

#include "stage_w11_vec.h"
extern void (*Shot01_mode_tbl[])(u8 *);

/* Saves the position and angles, then runs the handler for this kind. */
void Shot01_main(u8 *actor) {
    *(Vec16_801204C4 *)(actor + 0x2C) = *(Vec16_801204C4 *)(actor + 0x14);
    *(Vec32_801204C4 *)(actor + 0x34) = *(Vec32_801204C4 *)(actor + 0x1C);
    *(Vec16_801204C4 *)(actor + 0x5C) = *(Vec16_801204C4 *)(actor + 0x54);
    Shot01_mode_tbl[actor[8]](actor);
}

extern u8 D_80131CC4[], D_80131CD0[];
s32 func_80049C24(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void Shot01_init(Hazard *hazard) {
    hazard->flags |= 0x22;
    hazard->spin = 0;
    if (!(hazard->options & 1)) {
        hazard->u = 0x40;
        hazard->v = 0x80;
        if (!(hazard->options & 0x10)) {
            hazard->color = 0x2C808080;
        } else {
            hazard->color = 0x2C6060C0;
        }
        hazard->texture = 0x3D08000E;
    } else {
        if (!(hazard->options & 8)) {
            hazard->u = D_80131CC4[0];
            hazard->v = D_80131CC4[1];
        } else {
            hazard->u = D_80131CD0[0];
            hazard->v = D_80131CD0[1];
        }
        hazard->color = 0x2C808080;
        hazard->texture = 0x3D48000E;
    }
    hazard->drawX = hazard->pos.x;
    hazard->drawY = hazard->pos.y;
    hazard->drawZ = hazard->pos.z;
    if (!(hazard->options & 2)) {
        hazard->radius = 0x20;
        if (!(hazard->options & 0x10)) {
            hazard->power = 4;
        } else {
            hazard->power = 0x20;
        }
    } else {
        hazard->radius = 0x10;
        hazard->power = 8;
    }
    if (hazard->options & 0x20) {
        hazard->lifetime = 75;
    } else {
        hazard->lifetime = 240;
    }
    hazard->x10 = 0;
    hazard->x78 = 0;
    hazard->hit = 0;
    Hit_sphere_add(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (func_80049C24(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

void Shadow_queue_pos(void *, s32, s32, s32);
void Map_break_hit(s32, s32);
extern u8 D_80131CC5[], D_80131CD1[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void Shot01_play(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_80131CC4[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80131CC5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_80131CD0[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80131CD1[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        Shadow_queue_pos(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        Shot_free(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        Hit_sphere_add(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = func_80049C24(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            Map_break_hit(hit, 0x28);
        }
    }
}

u8 *Effect_alloc(void);
void Shot_free(void *work);
void func_801209F8(u8 *work, u8 *spawned);
void func_80120A38(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void Shot01_free(u8 *work) {
    u8 *spawned = Effect_alloc();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_801209F8(work, spawned);
        } else {
            func_80120A38(work, spawned);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

/* Fills in the effect request of kind 7 at the object's position. */
void func_801209F8(u8 *work, u8 *spawned) {
    typedef struct { s16 x, y, z, w; } Pos_801209F8;
    spawned[0] = 7;
    spawned[2] = 0x80;
    spawned[3] = 0x42;
    *(Pos_801209F8 *)(spawned + 0x38) = *(Pos_801209F8 *)(work + 0x14);
}

/* Fills in the effect request of kind 3 at the object's position. */
void func_80120A38(u8 *work, u8 *spawned) {
    spawned[0] = 3;
    spawned[2] = 0x83;
    spawned[3] = 0;
    *(s16 *)(spawned + 0x1C) = *(u16 *)(work + 0x14);
    *(s16 *)(spawned + 0x1E) = -1;
    *(s16 *)(spawned + 0x20) = *(u16 *)(work + 0x18);
}

void Shot04_main(u8 *work) {
    Shot04_mode_tbl[work[0x8]](work);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK func_80121770(void *, s32);
extern s32 D_801320A0[];
extern HoverSpawn *D_801320CC[];
extern s32 D_801320F8[];

/* Sets up an actor from its spawn record and places it on the ground. */
void Shot04_init(HoverActor *work) {
    s32 scale[4];

    work->unkCC = D_801320A0[work->type];
    work->spawns = D_801320CC[work->type];
    work->unkD4 = D_801320F8[work->type];
    work->flags |= 2;
    work->pos.x = (work->spawns[work->index].x - 0x40) << 9;
    work->pos.y = 0;
    work->pos.z = (work->spawns[work->index].z - 0x40) << 9;
    work->fpos.x = work->pos.x << 16;
    work->fpos.y = work->pos.y << 16;
    work->fpos.z = work->pos.z << 16;
    work->rot.x = 0;
    work->rot.y = (work->spawns[work->index].flags & 0x30) << 6;
    work->rot.z = 0;
    work->unkD8 = work->unkD9 = (work->spawns[work->index].flags & 0x30) >> 4;
    work->prevFpos = work->fpos;
    work->prevPos = work->pos;
    work->prevRot = work->rot;
    work->vel.x = 0;
    work->vel.y = 0;
    work->vel.z = 0;
    work->vel.pad = 0;
    work->range = work->spawns[work->index].range << 4;
    work->unkDB = 0;
    work->unk78 = 0;
    work->pos.y = func_8004920C(&work->pos);
    func_80121770(work, 0x100);
    work->fpos.y = work->pos.y << 16;
    work->home = work->pos;
    RotMatrix(&work->rot, work->matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(work->matrix, scale);
    work->kind = work->spawns[work->index].kind;
    work->colour = 0x808080;
    Obj_model_set((s32)work, (s32)work + 3);
    work->unkE8 = 0;
    work->unkE6 = 0;
    work->sub = 0;
    work->state++;
}

extern void (*Shot04_act_tbl[])(u8 *);
s32 func_8004920C();
M2C_UNK func_80121770();

/* Runs the actor's step, snaps it to the ground and draws it. */
void Shot04_play(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x54) = 0;
    Shot04_act_tbl[actor[9]](actor);
    *(s16 *)(actor + 0x16) = func_8004920C(actor + 0x14);
    func_80121770(actor, 0x100);
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68((UpdateActor *)actor, 1, -1, 0x01000008);
}

void Shot04_free(void) {
    ((void (*)())Shot_free)();
}

void Shot04_mode3(EVE_WORK *evp) {
}

M2C_UNK func_801218A4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot04_act0(void *arg0) {
    func_801218A4();
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

s32 func_8012114C(void *);
M2C_UNK func_80121314(void *);
M2C_UNK func_801214A0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot04_act1(void *arg0) {
    func_801214A0();
    if ((func_8012114C(arg0) << 0x10) == 0) {
        Obj_move_by_heading(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, u16 *, 0xDE) = (u16) (M2C_FIELD(arg0, u16 *, 0xDE) + ((s32) (M2C_FIELD(arg0, s16 *, 0x44) * 3) >> 5));
    func_80121314(arg0);
}

#include "stage_grid_step.h"

/* Advances the actor along its grid path, snapping to the next cell past 0x400. */
void Shot04_act2(u8 *actor) {
    GridStep *step = (GridStep *)(actor + 0xCC);
    s32 angle;
    s8 dir;

    func_801214A0(actor);
    step->limit = 0x7FFF;
    step->distance += (*(s16 *)(actor + 0x44) * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        *(s16 *)(actor + 0x56) = angle & 0xFFF;
        *(s16 *)(actor + 0x14) = step->x;
        *(s16 *)(actor + 0x18) = step->z;
        if (step->heading == 0) {
            *(s16 *)(actor + 0x14) -= dir * step->distance;
            *(s16 *)(actor + 0x18) -= 0x200;
        } else if (step->heading == 1) {
            *(s16 *)(actor + 0x14) -= 0x200;
            *(s16 *)(actor + 0x18) += dir * step->distance;
        } else if (step->heading == 2) {
            *(s16 *)(actor + 0x14) += dir * step->distance;
            *(s16 *)(actor + 0x18) += 0x200;
        } else {
            *(s16 *)(actor + 0x14) += 0x200;
            *(s16 *)(actor + 0x18) -= dir * step->distance;
        }
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        func_801218A4(actor);
        step->distance = 0;
        step->flags &= 0xFE;
        actor[9] = 1;
    } else {
        func_80121314(actor);
    }
}

#include "stage_tile_step.h"

/* Checks the actor's tile against the next path step and sets up the turn. */
s32 func_8012114C(void *arg0) {
    u8 *work = arg0;
    TileStepPart *part = (TileStepPart *)(work + 0xCC);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work[0xDB] & 0xE0) == 0x40) {
        func_801218A4(work);
        work[0xDB] &= 0xBF;
        return 0;
    }
    result = 0;
    dir = *(s16 *)(work + 0x56) >> 10;
    tileX = *(s16 *)(work + 0x14) >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (*(s16 *)(work + 0x18) >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = (*(u16 *)(work + 0x14) & 0x1FF) + (*(u16 *)(work + 0x18) & 0x1FF);
        if (part->dir < 2) {
            part->offset = 0x200 - part->offset;
        }
        part->x = x - 0x40;
        part->z = z - 0x40;
        if (part->dir & 1) {
            base = z - 0x41;
            part->z = base + (((((part->dir >> 1) & 1) + flip + 1) & 1) << 1);
        } else {
            add = ((((part->dir >> 1) & 1) + flip) & 1);
            base = part->x - 1;
            part->x = base + add * 2;
        }
        part->x <<= 9;
        part->z <<= 9;
        if (flip) {
            part->nextDir = (part->dir + 3) & 3;
        } else {
            part->nextDir = (part->dir + 1) & 3;
        }
        result = 1;
    }
    return result;
}

/* Moves the actor along its heading, mirrored by an animation flag, then sets its facing. */
M2C_UNK func_80121314(void *arg)
{
#define actor ((u8 *)arg)
    s8 dir;
    s32 side;
    s32 forward;
    s32 sine;
    u8 *part;

    dir = 1;
    part = actor + 0xCC;
    if ((*(u8 **)(actor + 0xCC))[actor[0xDA] * 8 + 2] & 0x10) {
        dir = -1;
    }
    side = rcos(*(s16 *)(actor + 0xDE)) << 13;
    sine = rsin(*(s16 *)(actor + 0xDE));
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0xE2) << 16;
    *(volatile s32 *)(actor + 0x24) = *(s16 *)(actor + 0xE4) << 16;
    forward = sine << 13;
    if (actor[0xD8] == 0) {
        *(s32 *)(actor + 0x24) -= forward;
        *(s32 *)(actor + 0x1C) += dir * side;
    } else if (actor[0xD8] == 1) {
        *(s32 *)(actor + 0x1C) -= forward;
        *(s32 *)(actor + 0x24) -= dir * side;
    } else if (actor[0xD8] == 2) {
        *(s32 *)(actor + 0x24) += forward;
        *(s32 *)(actor + 0x1C) -= dir * side;
    } else {
        *(s32 *)(actor + 0x1C) += forward;
        *(s32 *)(actor + 0x24) += dir * side;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    *(s16 *)(actor + 0x56) = (part[0xC] << 10) + dir * *(u16 *)(part + 0x12);
#undef actor
}

typedef struct {
    u8 x, z, kind, pad3[5];
} Node_801214A0;
typedef struct {
    Node_801214A0 *path;
    u8 pad4[0xA];
    u8 index;
    u8 flags;
    s16 topSpeed;
    u8 pad12[2];
    s16 distance;
} Route_801214A0;
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[0xCC - 0x4E];
    Route_801214A0 route;
} Actor_801214A0;
/* Speed control on the way to the next node of the route: measures the
   distance left, brakes when the node calls for a turn or a stop, and eases
   the speed toward the allowed one by a slowly changing acceleration. */
M2C_UNK func_801214A0(void *arg) {
    Actor_801214A0 *actor = arg;
    s32 limit = 8;
    Route_801214A0 *route = &actor->route;
    Node_801214A0 *node;
    u8 flags;
    u8 kind;
    s16 topSpeed;
    s16 distance;
    s32 brake;
    s32 turn;
    node = (Node_801214A0 *)(route->index * sizeof(Node_801214A0) + (s32)route->path);
    flags = route->flags;
    topSpeed = route->topSpeed;
    distance = __builtin_abs((node->x - 0x40) * 0x200 - actor->x) + __builtin_abs((node->z - 0x40) * 0x200 - actor->z);
    kind = node->kind;
    route->distance = distance + 0x1FF;
    if (flags & 4) {
        limit = 0x20;
    }
    if (!(flags & 0x11)) {
        turn = kind & 0xE0;
        if (turn != 0) {
            brake = actor->speed;
            brake = ((brake * ((brake >> 4) + 6)) >> 4) + 0x180;
            if (turn == 0x40) {
                brake += 0x200;
            } else if (turn == 0x60) {
                brake += 0x400;
            }
            if (distance <= brake) {
                route->flags |= 0x10;
                actor->accel = 0;
            }
        } else {
            brake = actor->speed - 0x140;
            brake = ((brake * brake) >> 7) - brake + 0x400;
            if (distance <= brake) {
                route->flags = flags | 1;
                if (actor->accel > 0) {
                    actor->accel = 0;
                }
            }
        }
    }
    if (actor->speed < topSpeed) {
        if (actor->accel < 0) {
            actor->accel = 0;
        }
        if (actor->speed < topSpeed - 0xD) {
            if (actor->accel < limit) {
                actor->accel++;
            }
        } else if (actor->accel >= 3) {
            actor->accel -= 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed > topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    } else if (actor->speed > topSpeed) {
        if (actor->accel > 0) {
            actor->accel = 0;
        }
        if (actor->speed > topSpeed + 0xD) {
            if (actor->accel > -limit) {
                actor->accel--;
            }
        } else if (actor->accel < -2) {
            actor->accel += 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed < topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    }
}

/* Turns an actor by the height difference of the ground at two points around it. */
M2C_UNK func_80121770(void *arg0, s32 reach) {
#define actor ((u8 *)arg0)
    s16 pos[3];
    s16 flags;
    s16 front;
    s16 back;
    s32 speed;

    if ((s16)reach != 0) {
        flags = *(s16 *)(actor + 0x56) >> 10;
        pos[0] = *(u16 *)(actor + 0x14);
        pos[1] = *(u16 *)(actor + 0x16) - 0x80;
        pos[2] = *(u16 *)(actor + 0x18);
        if (flags & 1) {
            pos[0] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[0] += reach;
            back = func_8004920C(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[2] += reach;
            back = func_8004920C(pos);
        }
        *(u16 *)(actor + 0x54) += ((flags & 2) - 1) * (back - front) * 3;
        speed = *(s16 *)(actor + 0x4C);
        if (speed > 0) {
            *(u16 *)(actor + 0x54) -= speed >> 1;
        } else {
            *(u16 *)(actor + 0x54) -= speed << 1;
        }
    }
#undef actor
}

#include "stage_pick_1218a4.h"
extern Len1218A4 D_80131CEC[];

/* Advances the current move of the actor, or picks the next one at random. */
M2C_UNK func_801218A4(u8 *actor) {
    Set1218A4 *set = (Set1218A4 *)(actor + 0xCC);
    Step1218A4 *step = (Step1218A4 *)(*(s8 *)(actor + 0xD) * 8 + *(s32 *)(actor + 0xD0));
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor[9] == 0) {
            *(s16 *)(actor + 0xE6) = step->b5;
        }
        actor[0xDA] = (*(u8 **)(actor + 0xD4))[*(s16 *)(actor + 0xE6)];
        *(s16 *)(actor + 0xE6) = (*(s16 *)(actor + 0xE6) + 1) % D_80131CEC[*(s8 *)(actor + 0xC)].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor[9] == 0) {
                move = ((Seq1218A4 *)set->steps)[*(s8 *)(actor + 0xD)].next[i];
                if (i == 2) {
                    break;
                }
            } else {
                move = ((Move1218A4 *)set->moves)[set->move].next[i];
                if (i == 3) {
                    break;
                }
            }
            roll = rand() >> (i * 4);
            chance = set->moves[move].b2 & 0xF;
            if ((roll & 0xF) < chance) {
                break;
            }
            if (chance == 0) {
                break;
            }
        }
        set->move = move;
    }
}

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
            Hit_sphere_add(pos, 0x20, 0, 0x4000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(pos, 0x20, 0, 0x8000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        }
        func_80051BAC(actor);
    }
    Shadow_queue_obj(actor, 0x3C, 0x200, 0);
}

extern TextureOffset D_80132140[], D_80132158[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 func_801224C8(ThrownObject *);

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
        object->u = D_80132158[object->frame].u;
        object->v = D_80132158[object->frame].v;
    } else {
        object->u = D_80132140[object->frame].u;
        object->v = D_80132140[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801224C8(object)) {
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
void func_80122858(ThrownObject *object, void *request);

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
            func_80122858(obj, effect);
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
        obj->u = D_80132158[obj->frame].u;
        obj->v = D_80132158[obj->frame].v;
    } else {
        obj->u = D_80132140[obj->frame].u;
        obj->v = D_80132140[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (func_801224C8(obj)) {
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
        obj->u = D_80132158[obj->frame].u;
        obj->v = D_80132158[obj->frame].v;
    } else {
        obj->u = D_80132140[obj->frame].u;
        obj->v = D_80132140[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        func_80122858(obj, work);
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
        func_80122858(obj, effect); \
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
            obj->u = D_80132158[obj->frame].u;
            obj->v = D_80132158[obj->frame].v;
        } else {
            obj->u = D_80132140[obj->frame].u;
            obj->v = D_80132140[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    func_801224C8(obj);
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

#include "stage_effect_vec.h"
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
        M2C_FIELD(actor, u8 *, 0x96) = D_80132158[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80132158[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_80132140[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80132140[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Effect19_fill(ThrownObject *, void *);

/* Handles what a thrown object touched this frame. On the floor it bounces at
   five eighths of its speed, or stops when it is slow. It makes its sound and
   a puff of dust with its own sprite. Returns 1 once it has come to rest. */
s16 func_801224C8(ThrownObject *object) {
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
void func_80122858(ThrownObject *object, void *request) {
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

extern void (*Shot0D_mode_tbl[])(UpdateActor *);

/* Per-frame update: runs the routine, rebuilds the matrix and draws. */
void Shot0D_main(UpdateActor *actor) {
    s32 scale[4];
    s16 roll;
    u8 *matrix;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)((u8 *)actor + 0xBE) = rand();
    matrix = (u8 *)actor + 0x8C;
    Shot0D_mode_tbl[actor->routine](actor);
    RotMatrixYXZ(&actor->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    if (actor->flags & 2) {
        roll = actor->rot.z;
        Shadow_queue_obj(actor, 0x32 - (roll >> 6), 0x2C0 - (roll >> 4) * 3, 0);
    }
    if ((actor->flags & 1) && (*(u16 *)((u8 *)actor + 0xBC) & 2)) {
        actor->pos.y -= 0x20;
        actor->fixed.y = actor->pos.y << 16;
        Hit_sphere_add(&actor->pos, 0x20, 0, 0x8000, actor->x1, (s32 *)((u8 *)actor + 0xC4), 0x04880000, 0, 0x80);
        actor->pos.y += 0x20;
        actor->fixed.y = actor->pos.y << 16;
    }
}

typedef struct { s16 x, y, z, pad; } Vec80122A9C;
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
extern u8 D_801321A8[];

/* Saves the start position and sets up the part's pose and model. */
void Shot0D_init(u8 *actor) {
    s32 scale[4];

    *(Vec80122A9C *)(actor + 0xAC) = *(Vec80122A9C *)(actor + 0x14);
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x54) = 0x400;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 6;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_801321A8;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 1;
    *(u16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

#include "stage_st03_pose.h"
extern void (*Shot0D_act_tbl[])(u8 *);

/* Runs the current step and records the position, restarting when flagged. */
void Shot0D_play(u8 *actor) {
    Shot0D_act_tbl[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

void Shot0D_free(void) {
    ((void (*)())Shot_free)();
}

extern s16 Sin64_tbl[];

// Appear, rise, then hover and spin until the player touches it.
void Shot0D_act0(u8 *actor) {
    u8 *sub = actor + 0xBC;
    u8 *player = (u8 *) &Player_work;
    s32 dx;
    s32 dz;
    s32 dy;

    switch (actor[0xA]) {
    case 0:
        *(s16 *) (actor + 0xC0) = 0x3C;
        actor[0] |= 2;
        actor[0xA]++;
    case 1:
        if ((s16) --*(u16 *) (sub + 4) < 0) {
            *(s16 *) (actor + 0x46) = 0x10;
            actor[0xA]++;
            *(u16 *) (actor + 0x4E) = *(u16 *) (actor + 0x16);
            *(s16 *) (sub + 4) = 0;
            goto hover;
        } else {
            *(u16 *) (actor + 0x16) -= 2;
            *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x46) << 12;
            break;
        }
    case 2:
        do { } while (0);
    hover:
        if (*(s16 *) (sub + 4) == 0x40) {
            *(s16 *) (sub + 4) = 0;
        }
        if (*(s16 *) (actor + 0x54) != 0) {
            *(u16 *) (actor + 0x54) = (*(s16 *) (actor + 0x54) - 0x10) & 0xFFF;
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x20) & 0xFFF;
        if (*(s16 *) (actor + 0x58) != 0x400) {
            *(u16 *) (actor + 0x58) = (*(s16 *) (actor + 0x58) + 0x10) & 0xFFF;
        }
        *(u16 *) (actor + 0x16) = *(u16 *) (actor + 0x4E) + ((*(s16 *) (actor + 0x46) * Sin64_tbl[*(s16 *) (sub + 4)]) >> 12);
        *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x46) << 12;
        *(u16 *) (sub + 4) = (*(u16 *) (sub + 4) + 1) & 0x3F;
        break;
    }
    dx = *(s16 *) (actor + 0x14) - *(s16 *) (player + 0x14);
    dy = *(s16 *) (actor + 0x16) - *(s16 *) (player + 0x16);
    dz = *(s16 *) (actor + 0x18) - *(s16 *) (player + 0x18);
    if (__builtin_abs(dy) < 0x80 && dx * dx + dz * dz < 0x400) {
        Sound_call(5, 0, 0);
        actor[9] = 4;
        *(s16 *) (actor + 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot0D_act1(u8 *arg0) {
    *arg0 &= 0xFD;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot0D_act5(u8 *arg0) {
    *arg0 |= 2;
}

#include "stage_bounce_122e88.h"

/* Move a tumbling piece and halve its speed on each bounce. */
void Shot0D_act2(u8 *arg) {
    Bouncer122E88 *actor = (Bouncer122E88 *)arg;

    switch (actor->state) {
    case 0:
        actor->state = 1;
        actor->spin = 0x400;
        actor->flags |= 2;
    case 1:
        actor->velX += actor->accX;
        actor->velY += actor->accY;
        actor->velZ += actor->accZ;
        actor->posX += actor->velX << 8;
        actor->posY += actor->velY << 8;
        actor->posZ += actor->velZ << 8;
        Vec_fixed_to_short(&actor->posX, actor->out);
        if (func_8004B414(actor) & 0x1000) {
            if (actor->spin == 0) {
                actor->bits |= 1;
            }
            actor->velX >>= 1;
            actor->accX = 0;
            actor->velZ >>= 1;
            actor->angle = (actor->angle + actor->spin) & 0xFFF;
            actor->accZ = 0;
            actor->spin -= 0x20;
            actor->bits |= 2;
        }
        break;
    case 2:
        break;
    }
}

/* Launches the actor upward and lets it fall until it lands. */
void Shot0D_act3(u8 *work) {
    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(work + 0x46) = -0x32;
        *(s16 *)(work + 0x4E) = 4;
        work[0] |= 2;
    case 1:
        *(u16 *)(work + 0x16) += *(u16 *)(work + 0x46);
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        *(u16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
        if (func_8004B414(work) & 0x1000) {
            work[0xA] = 2;
            *(u16 *)(work + 0xBC) |= 1;
        }
        break;
    case 2:
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot0D_act4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        Shot_free(arg0);
        Sce_flag_on(0x611);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void Shot11_main(u8 *work) {
    D_801321B4[work[0x3]](work);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_801321BC[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

void func_80123124(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801321BC[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x01000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x104, 0x200, 1);
    }
}

extern u8 D_80132264[];
extern u8 D_80132270[];
void func_80123384(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_80132264;
    *(void **)(p + 0x10) = D_80132270;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_80123384(p);
}

/* Resets the actor's motion, builds its scaled matrix and starts the fade. */
void func_8012326C(u8 *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)(actor + 0xAC) = *(Bytes8_80110D70 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x4C) = 2;
    Obj_model_set((s32)actor, 0);
    actor[0xEC] = 1;
    *(s16 *)(actor + 0xEA) = 0x140;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern u16 D_800B5260;
extern void (*D_801321CC[])();
extern u8 D_80132260[];

/* Runs the current routine of the actor, then its messages: a warning when the
   player's life is under half, a hint each time the player's flag byte goes
   negative, and the parting message when the player lets go of the actor. */
void func_80123384(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(actor + 0xC) != 0) {
        return;
    }
    func_80123FB8(actor);
    D_801321CC[actor[9]](actor);
    if (actor[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        actor[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, D_80132260[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == actor) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            func_80042238(player);
            MojiTaskExec2(0, 0x13);
            actor[8] = 3;
            actor[9] = 0;
        }
    }
}

void func_8012354C(void) {
    ((void (*)())Shot_free)();
}

extern u8 Game_exit_stage_no, Game_exit_area_no;
s32 Screen_fade_start();

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_80111070;

/* While no message is on screen: starts the fade, sets up the camera move,
   and closes the scene when the move has finished. */
void func_8012356C(void *arg) {
#define actor ((Actor_80111070 *)arg)

    if (*(s32 *)&Moji_flag & 0x08000000) {
        return;
    }
    if (actor->step == 0) {
        ((void (*)(s32))Screen_fade_start)(0xA);
        actor->step++;
    } else if (actor->step == 1) {
        *(s8 *)&Area_change_state = 1;
        *(s8 *)&Area_change_stage_no = 3;
        *(s8 *)&Area_change_area_no = 1;
        *(s8 *)&Area_change_pos_from_list = 0;
        *(s16 *)&Area_change_pos = -0xCA0;
        *(s16 *)&Area_change_pos_y = -1;
        *(s16 *)&Area_change_pos_z = 0x600;
        *(s16 *)&Area_change_heading = 0xC00;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(s8 *)&Area_change_fade_in = 2;
        *(s8 *)&Game_exit_stage_no = 3;
        *(s8 *)&Game_exit_area_no = 1;
        actor->step++;
    } else if (*(s8 *)&Area_change_state == 2 && *(s16 *)&Screen_fade_state == 0) {
        *(s8 *)&Area_change_state += 1;
        ((void (*)(void *))func_80042314)(&Player_work);
    }
}
#undef actor

extern PathPoint D_801321F0[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_801236A0(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &D_801321F0[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&D_801321F0[actor->pathIndex - 1], &D_801321F0[actor->pathIndex]);
}

void func_80123F4C(void *);
/* Fly along the path; at each point choose the next heading. */
void func_80123718(u8 *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = M2C_FIELD(actor, s16 *, 0x44);
    if (speed != M2C_FIELD(actor, s16 *, 0xEA)) {
        M2C_FIELD(actor, s16 *, 0x44) = speed + M2C_FIELD(actor, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) func_80123F4C)(actor);
    M2C_FIELD(actor, s32 *, 0xE0) = M2C_FIELD(actor, s32 *, 0xDC);
    dist = ((s32 (*)(void *, void *)) Vec_distance)((void *) (actor + 0x14), ((u8 *) D_801321F0 + M2C_FIELD(actor, u8 *, 0xEC) * 8));
    M2C_FIELD(actor, s32 *, 0xDC) = dist;
    if (M2C_FIELD(actor, s32 *, 0xE0) < dist) {
        if (++M2C_FIELD(actor, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(actor, u8 *, 9) = 3;
            M2C_FIELD(actor, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (actor + 0x14));
        } else {
            M2C_FIELD(actor, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (actor + 0x14), ((u8 *) D_801321F0 + M2C_FIELD(actor, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE4) = angle;
            diff = __builtin_abs(M2C_FIELD(actor, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE6) = diff;
            if (diff >= 0x800) {
                M2C_FIELD(actor, s16 *, 0xE6) = 0x1000 - diff;
            }
            M2C_FIELD(actor, s16 *, 0xE8) = M2C_FIELD(actor, s16 *, 0xE6) / 2;
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    s16 heading;
    s16 limit, reach;
    u8 pad1E[2];
    u8 point;
} Patrol_80109974;

typedef struct {
    u8 pad0[9];
    u8 stage;
    u8 padA[0xA];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 angle;
    u8 pad58[0xCC - 0x58];
    Patrol_80109974 patrol;
} Actor_80109974;

#define ABS_80109974(x) __builtin_abs(x)
#define ARRIVE_80109974() \
    actor->angle = actor->patrol.heading; \
    actor->stage = 3; \
    func_80123A20(actor)

/* Turns the actor towards the heading of its patrol, 20 units a frame and
   the short way round, and calls func_80123A20 when it gets there. Then it
   speeds up or slows down and moves, and takes the heading to the next
   patrol point.
   The arrival is written out in each of the four arms, as the original has
   it. The frame has 40 spare bytes with no local to account for them: this
   compiler sets them aside by itself here. */
void func_80123878(Actor_80109974 *actor) {
    Patrol_80109974 *patrol = &actor->patrol;

    if (ABS_80109974(actor->angle - actor->patrol.heading) >= 0x800) {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        }
    } else {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        }
    }
    if (patrol->limit > patrol->reach) {
        actor->speed -= actor->accel;
    } else {
        actor->speed += actor->accel;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    func_80123F4C(actor);
    patrol->heading = Vec_heading(actor->pos, &D_801321F0[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 D_801321E8[];

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80123A20;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint_80123A20 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80123A20 script;
} ScriptedActor_80123A20;

#define TALKING_80123A20 (*(s32 *)&Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80123A20(bit) \
    if (!(script->blocked & (bit))) { \
        actor->stage++; \
    } else { \
        if (script->warned == 0) { \
            Sound_call2(0x17D, (void *)&actor->pos); \
            script->warned = 1; \
        } \
        actor->speed = 0; \
    } \
    if (actor->stage != 0) { \
        actor->step = 0; \
        if (actor->speed == 0) { \
            Sound_call2(0x17C, (void *)&actor->pos); \
        } \
        script->warned = 0; \
        func_801236A0((void *)actor); \
        actor->stage = 0

/* Drives an actor along its scripted path: `pathIndex` is the point it is
   heading for and `stage` counts the steps taken at that point. At some points
   it talks first, at some it waits while the way is blocked, and at the last
   one it slows to a stop and hands over to the next routine.
   The three waits are the same statements written out three times, as the
   original has them: the compiler folds the first two together by itself, and
   it can not fold the third, which has one more call at the end. */
void func_80123A20(ScriptedActor_80123A20 *actor) {
    PathScript_80123A20 *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80123A20) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80123A20) {
                actor->stage++;
                Cd_xa_seek(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80123A20) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                func_801236A0((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80123A20(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80123A20(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80123A20(8);
            Cd_xa_seek(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80123A20) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    Vec_distance((void *)&D_801321E8[script->pathIndex], (void *)&D_801321E8[script->pathIndex + 2]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80123A20) {
                actor->step = 4;
                Sound_call2(0x17B, (void *)&actor->pos);
                actor->stage++;
            }
        } else if (script->wait != 0) {
            script->wait--;
        } else {
            actor->step = 1;
            actor->slowdown = 0xF;
            Sound_call2(0x17E, (void *)&actor->pos);
            actor->stage = 0;
        }
        break;
    case 13:
        if (actor->speed > 0) {
            Obj_move_by_heading((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            Game_exit_stage_no = 0xC;
            Game_exit_area_no = 0;
        }
        break;
    default:
        actor->step = 0;
        func_801236A0((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 D_801321F8[][8];

/* Speed up along the path and move on when the next point is close. */
void func_80123E2C(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    Vec_move_by_heading(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    func_80123F4C((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_801321F8[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_801321F8[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

void func_80123F4C(void * arg0_) {
    BOSS_WORK * work = (BOSS_WORK *)arg0_;
    void *obj = ((void* (*)())func_80049C24)();

    if (obj != 0) {
        Map_hit_life_get(work);
        Map_break_hit(obj, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80123FB8(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_801321E0[])();

void func_80124060(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801321E0[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj(actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Stops the actor where it is and picks its next routine. */
void func_801241A8(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(void **)(actor + 0x78) = D_80132264;
    *(void **)(actor + 0x10) = D_80132270;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern u16 Game_stage_no;
extern u8 D_800C1B91;

/* Notices the player addressing this actor from in front. In area 0x1B it
 * opens message 0xD2 first and reports once the reply is in; anywhere else it
 * reports at once. */
void func_80124260(NpcActor *actor) {
    s32 flag;
    s32 diff;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (actor->phase == 0) {
            if (Player_examine_obj == actor) {
                Player_examine_obj = NULL;
                diff = ((Player_heading & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    func_80063BC8(&Player_work, 0, 0, 0xD2);
                    actor->phase = 1;
                }
            }
        } else {
            flag = *(u32 *)&Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    actor->phase = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == actor) {
            Player_examine_obj = NULL;
            diff = ((Player_heading & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

/* Wait for the player to touch this actor, then show its message. */
void func_801243B8(u8 *actor) {
    u8 *player = (u8 *) &Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

void func_80124474(void) {
    ((void (*)())Shot_free)();
}

s32 Sight_probe_check(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80124494(s32 arg0) {
    return Sight_probe_check(arg0 + 0xCC, arg0) != 0;
}

s32 Sight_probe_check(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_801244B8(s32 arg0) {
    return Sight_probe_check(arg0 + 0xCC, arg0) == 0;
}

extern u8 D_8013227C[];
/* Set up the hovering actor and measure its height above the floor. */
void Shot1A_init(u8 *actor) {
    u8 *part = actor + 0xCC;
    s32 ground;

    actor[0] |= 6;
    Obj_model_set((s32) actor, 0);
    *(u8 **) (actor + 0x78) = D_8013227C;
    actor[0x74] = 1;
    actor[0xC] = 0;
    *(s16 *) (actor + 0x44) = 0;
    *(s16 *) (actor + 0x56) = rand() & 0xFFF;
    *(s32 *) (actor + 0xB4) = 0x808080;
    *(s32 *) (actor + 0xE4) = 0x02000000;
    ((void (*)(void *, s32, s32)) Sight_probe_init)(part, 1, -0x60);
    *(s32 *) (actor + 0xEC) = 0;
    *(s32 *) (actor + 0xE8) = 0;
    *(s16 *) (actor + 0xDC) = rand() & 0xFFF;
    ground = func_80048E6C(actor);
    *(s16 *) (actor + 0xDE) = ground;
    if ((s16) ground - 0x82 < *(s16 *) (actor + 0x16)) {
        *(s16 *) (actor + 0x16) = ground - 0x82;
        *(s16 *) (actor + 0xE0) = 0x82;
    } else {
        *(s16 *) (actor + 0xE0) = *(s16 *) (actor + 0x16) - ground;
    }
    *(s16 *) (part + 0x16) = -0x82;
    actor[8]++;
}

/* Slow to a stop while bobbing and turning, keeping level with the ground. */
void Shot1A_act0(u8 *work) {
    u8 *st = work + 0xCC;
    s16 floor;
    s16 diff;

    if (func_80124494((s32)work) != 0) {
        work[9] = 1;
        M2C_FIELD(work, s16 *, 0x46) = 0;
        M2C_FIELD(work, u16 *, 0x66) = M2C_FIELD(work, u16 *, 0x56);
    }
    M2C_FIELD(work, s16 *, 0xDC) += 0x22;
    M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(work, s16 *, 0xDE) + M2C_FIELD(work, s16 *, 0xE0)) << 16) + rsin(M2C_FIELD(work, s16 *, 0xDC)) * 0x190;
    M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + 0x14) & 0xFFF;
    M2C_FIELD(work, s16 *, 0x44) -= 5;
    if (M2C_FIELD(work, s16 *, 0x44) < 0) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    Vec_move_by_heading(work + 0x14, work + 0x1C, M2C_FIELD(work, s16 *, 0x66), M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (func_8004B414((void *)work) == 0) {
        floor = func_80048E6C(work);
        diff = floor - M2C_FIELD(work, u16 *, 0xDE);
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                M2C_FIELD(st, u16 *, 0x12) += 10;
            } else {
                M2C_FIELD(st, u16 *, 0x12) -= 10;
            }
        } else {
            M2C_FIELD(st, u16 *, 0x12) = floor;
        }
        M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(st, s16 *, 0x12) + M2C_FIELD(st, s16 *, 0x14)) << 16) + rsin(M2C_FIELD(st, s16 *, 0x10)) * 0x190;
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
    }
}

void func_8004AE88();

typedef struct { s16 x, y, z, pad; } Vec16_801125F8;
typedef struct { s32 x, y, z, pad; } Vec32_801125F8;

typedef struct {
    u8 pad0[0x14];
    Vec16_801125F8 pos;
    Vec32_801125F8 fixed;
} Player_801125F8;

typedef struct {
    u8 pad0[0x10];
    s16 phase, base, rise, top;
} Work_801125F8;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_801125F8 pos;
    Vec32_801125F8 fixed;
    u8 pad2C[0x18];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0xE];
    s16 heading;
    u8 pad68[0xCC - 0x68];
    Work_801125F8 work;
} Actor_801125F8;

#define ABS_801125F8(x) ((x) < 0 ? -(x) : (x))

/* A flyer that follows the player. It bobs on a sine wave, climbs or sinks
   toward the player's height, turns toward the player a little each frame
   and speeds up to 160. Its height above the ground follows the ground in
   steps of at most 10, and it turns away from walls.
   `here` is filled in and never read, as in the original. The step is held
   in a variable and the limit test reads `rise > top`, in that order: both
   set which register each value lands in. */
void Shot1A_act1(Actor_801125F8 *actor) {
    Vec16_801125F8 here;
    s32 unused[4];
    Work_801125F8 *work = &actor->work;
    Player_801125F8 *player = (Player_801125F8 *)&Player_work;
    Vec16_801125F8 *pos;
    s32 hit;
    s32 step;
    s16 ground, d;

    if (((s32 (*)(void *))func_801244B8)(actor) != 0) {
        actor->routine = 0;
    }
    actor->work.phase += 0x22;
    actor->fixed.y = (actor->work.base + actor->work.rise) << 16;
    if (((Player_801125F8 *)&Player_work)->fixed.y - actor->fixed.y < 0) {
        step = -5;
    } else {
        step = 5;
    }
    actor->climb += step;
    if (ABS_801125F8(actor->climb) > 0xA0) {
        if (actor->climb > 0) {
            actor->climb = 0xA0;
        } else {
            actor->climb = -0xA0;
        }
    }
    work->rise += actor->climb >> 4;
    if (work->rise > work->top) {
        work->rise = work->top;
        actor->climb = 0;
    }
    actor->fixed.y = (work->base + work->rise) << 16;
    pos = &actor->pos;
    actor->fixed.y += ((s32 (*)(s32))rsin)(work->phase) * 400;
    actor->angle = (actor->angle + 0x14) & 0xFFF;
    here.x = actor->fixed.x >> 16;
    here.y = actor->fixed.y >> 16;
    here.z = actor->fixed.z >> 16;
    actor->heading = (actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, &player->pos, actor->heading, 0x20)) & 0xFFF;
    actor->speed += 5;
    if (actor->speed > 0xA0) {
        actor->speed = 0xA0;
    }
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(pos, &actor->fixed, actor->heading, actor->speed, 0, 0);
    hit = ((s32 (*)(void *))func_8004B414)(actor);
    if (hit == 0) {
        ground = ((s32 (*)(void *))func_80048E6C)(actor);
        if (ground != work->base) {
            d = ground - work->base;
            if (ABS_801125F8(d) > 0xA) {
                if (d >= 0) {
                    work->base += 0xA;
                } else {
                    work->base -= 0xA;
                }
            } else {
                work->base = ground;
            }
            actor->fixed.y = (work->base + work->rise) << 16;
            actor->fixed.y += ((s32 (*)(s32))rsin)(work->phase) * 400;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
        }
    } else {
        ((void (*)(void *, s32))func_8004AE88)(&actor->heading, hit);
    }
}
#undef ABS_801125F8

// Sinks a falling object and spawns a splash once it drops past the floor.
void Shot1A_act2(u8 *actor) {
    u8 *splash;

    if (*(s8 *)(actor + 0xC) == 1) {
        *(s16 *)(actor + 0x56) += 0x190;
        *(s16 *)(actor + 0x54) += 0x190;
        Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x66), 0x200, 0, 0);
    }
    if ((*(s32 *)(actor + 0xE4) += 0x330000) > 0x2FFFFFF) {
        splash = (u8 *)Effect_alloc();
        if (splash != 0) {
            splash[0] = 5;
            splash[2] = 0x80;
            splash[3] = 0x42;
            *(VecSt03 *)(splash + 0x38) = *(VecSt03 *)(actor + 0x14);
        }
        actor[8] = 2;
        func_80047148(actor, actor + 0x14);
    }
    func_8004B414((void *)actor);
}

s16 Vec_heading_coords(M2C_UNK, M2C_UNK, s16, s16);
extern s32 (*Shot1A_act_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot1A_play(void *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;
    void *temp_s1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0xE8);
    temp_s1 = arg0 + 0xCC;
    if (temp_v1 != 0) {
        if (temp_v1 & 0x20000000) {
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            M2C_FIELD(arg0, u8 *, 9) = 2U;
            M2C_FIELD(arg0, s16 *, 0x66) = Vec_heading_coords(0, 0, M2C_FIELD(arg0, s16 *, 0xF0), M2C_FIELD(arg0, s16 *, 0xF4));
        }
        if (M2C_FIELD(arg0, s32 *, 0xE8) & 0x02000000) {
            M2C_FIELD(arg0, u8 *, 9) = 2U;
        }
        temp_v1_2 = M2C_FIELD(arg0, s32 *, 0xE8);
        if ((temp_v1_2 & 0x08000000) && (temp_v1_2 & 0xFFFFFF)) {
            M2C_FIELD(arg0, u8 *, 9) = 2U;
        }
    }
    Shot1A_act_tbl[M2C_FIELD(arg0, u8 *, 9)](arg0);
    Hit_sphere_add(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), temp_s1 + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
}

void Shot1A_free(void) {
    ((void (*)())Shot_free)();
}

M2C_UNK MulMatrix();

typedef struct { s16 x, y, z, w; } Vec16_80112B18;
typedef struct { s32 x, y, z, w; } Vec32_80112B18;
typedef struct { s32 m00, m02, m11, m20, m22, t[3]; } Matrix_80112B18;
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 mode;
    u8 pad9[0xB];
    Vec16_80112B18 pos;
    Vec32_80112B18 pos32;
    Vec16_80112B18 oldPos;
    Vec32_80112B18 oldPos32;
    u8 pad44[0x10];
    Vec16_80112B18 rot;
    Vec16_80112B18 oldRot;
    u8 pad64[0x28];
    Matrix_80112B18 matrix;
    Vec16_80112B18 drawPos;
    u8 padB4[0x32];
    s16 size;
    u8 padE8[0x10];
    s32 scale[3];
} Actor_80112B18;

/* Remembers the old position and angles, runs the handler for the actor's
   mode, then rebuilds its matrix (scaled, then turned) and draws its shadow. */
void Shot1A_main(void *arg) {
    extern void (*Shot1A_mode_tbl[])();
    Actor_80112B18 *actor = arg;
    Matrix_80112B18 turn;

    actor->oldPos = actor->pos;
    actor->oldPos32 = actor->pos32;
    actor->oldRot = actor->rot;
    Shot1A_mode_tbl[actor->mode](actor);
    actor->drawPos = actor->pos;
    actor->matrix.m00 = 0x1000;
    actor->matrix.m02 = 0;
    actor->matrix.m11 = 0x1000;
    actor->matrix.m20 = 0;
    actor->matrix.m22 = 0x1000;
    actor->matrix.t[0] = 0;
    actor->matrix.t[1] = 0;
    actor->matrix.t[2] = 0;
    actor->scale[0] = actor->scale[1] = actor->scale[2] = actor->size;
    ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, actor->scale);
    turn.m00 = 0x1000;
    turn.m02 = 0;
    turn.m11 = 0x1000;
    turn.m20 = 0;
    turn.m22 = 0x1000;
    turn.t[0] = 0;
    turn.t[1] = 0;
    turn.t[2] = 0;
    ((void (*)(void *, void *))RotMatrix)(&actor->rot, &turn);
    ((void (*)(void *, void *))MulMatrix)(&actor->matrix, &turn);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_pos)(&actor->drawPos, 0x30, 0x200, actor->rot.y);
    }
}

void func_80124E28(u8 *actor, s16 size) {
    s32 scale[3];

    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = size;
    scale[1] = size;
    scale[2] = size;
    ScaleMatrix(actor + 0x8C, scale);
}

// Starts the actor: copies its position to the previous and fixed forms and sets it up.
void func_80124E88(u8 *actor) {
    UpdateActor *a = (UpdateActor *)actor;

    actor[0] |= 6;
    a->fixed.x = a->prevFixed.x = a->pos.x << 16;
    a->fixed.z = a->prevFixed.z = a->pos.z << 16;
    a->pos.y = func_80048E6C(actor);
    a->fixed.y = a->prevFixed.y = a->pos.y << 16;
    a->prevPos = a->pos;
    *(ActorVector *)(actor + 0xAC) = a->pos;
    *(s16 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    a->prevRot = a->rot;
    *(s32 *)(actor + 0xBC) = 0;
    func_80124E28(actor, 0x200);
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[8]++;
}

#include "stage_vec_124f9c.h"

/* Tints the actor while its part charges, then fires a hit box until it strikes. */
void func_80124F9C(u8 *actor) {
    u8 *part = Obj_work_get(*(s8 *)(actor + 0xE));
    Vec124F9C pos;
    u8 level;
    u16 frame;

    if (actor[3] < 4) {
        if (*(s8 *)(part + 0xC) < *(s8 *)(actor + 0xF)) {
            *(u32 *)(actor + 0xB4) = 0x404040;
        } else if (*(s8 *)(part + 0xC) == *(s8 *)(actor + 0xF)) {
            frame = *(u16 *)0x1F800002;
            if (frame & 0x10) {
                level = ((frame & 0xF) << 3) | 0x80;
            } else {
                level = -0x10 - ((frame & 0xF) << 3);
            }
            *(u32 *)(actor + 0xB4) = level | (level << 8) | (level << 16);
        } else {
            *(u32 *)(actor + 0xB4) = 0x808080;
        }
        func_80051B68((UpdateActor *)actor, 1, -1, 0);
    } else if (*(u32 *)(actor + 0xBC) & 0x22000000) {
        Sound_call2(0x168, &cameraX80118090);
        part[0xD] = 0x1E;
        actor[9] = 0;
        actor[8]++;
    } else {
        pos = *(Vec124F9C *)(actor + 0x14);
        pos.y -= 0x32;
        Hit_sphere_add(&pos, 0x32, 0, 0x8000, actor[1], (s32 *)(actor + 0xBC), 0x8800000, 0, 0x80);
        *(s32 *)(actor + 0xBC) = 0;
    }
}

extern s16 D_800B51F4;

/* Sets the launch velocity away from the current heading, doubled when flagged or far. */
void func_80125124(u8 *actor) {
    *(s16 *)(actor + 0x48) = (rcos(Player_heading) * -0x600) >> 12;
    *(s16 *)(actor + 0x44) = (rsin(Player_heading) * -0x600) >> 12;
    *(s16 *)(actor + 0x46) = -0x640;
    *(s16 *)(actor + 0x4E) = 0x80;
    if ((*(s32 *)(actor + 0xBC) & 0x20000000) || D_800B51F4 > 0x258) {
        *(u16 *)(actor + 0x44) *= 2;
        *(u16 *)(actor + 0x48) *= 2;
    }
    actor[9]++;
}

#include "stage_w6_move.h"

/* Spins and moves a falling piece, then advances when it finishes. */
void func_801251FC(u8 *actor) {
    *(W6SVec *)(actor + 0x2C) = *(W6SVec *)(actor + 0x14);
    *(W6LVec *)(actor + 0x34) = *(W6LVec *)(actor + 0x1C);
    *(W6SVec *)(actor + 0x5C) = *(W6SVec *)(actor + 0x54);
    *(u16 *)(actor + 0x54) += 0x200;
    *(u16 *)(actor + 0x56) += 0x100;
    func_80124E28(actor, 0x200);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 12;
    *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 12;
    *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    *(W6SVec *)(actor + 0xAC) = *(W6SVec *)(actor + 0x14);
    if (func_8004B414(actor)) {
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        *(s16 *)(actor + 0x4C) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x50) = 0;
        actor[8]++;
    }
}

void func_80125354(u8 *work) {
    D_801322A0[work[0x9]](work);
}

void func_80125390(void) {
    ((void (*)())Shot_free)();
}

void func_801253B0(u8 *work) {
    D_801322A8[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801253EC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Sets up the actor at the camera position and starts its first state. */
void func_80125400(UpdateActor *actor)
{
    u8 *bytes = (u8 *)actor;

    *(u8 *)&Player_work &= 0xFD;
    actor->pos = *(ActorVector *)&Player_pos;
    actor->flags |= 6;
    *(ActorVector *)(bytes + 0xAC) = actor->pos;
    actor->rot.x = 0;
    *(s32 *)(bytes + 0x58) = 0;
    *(s32 *)(bytes + 0x44) = 0;
    *(s32 *)(bytes + 0x48) = 0;
    *(s32 *)(bytes + 0x64) = 0;
    *(s32 *)(bytes + 0x70) = 0;
    *(s32 *)(bytes + 0x74) = 0;
    *(s32 *)(bytes + 0xBC) = 0;
    actor->fixed.x = actor->prevFixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->prevFixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->prevFixed.z = actor->pos.z << 16;
    func_80124E28(bytes, 0x100);
    actor->kind = 4;
    Obj_model_set((s32)actor, (s32)(bytes + 3));
    actor->kind = 0x1F;
    *(s32 *)(bytes + 0xB4) = 0x808080;
    actor->routine++;
}

/* Places the actor at the camera position and starts it. */
#include "stage_vec_8012551c.h"
extern Vec8012551C D_800B5204;

void func_8012551C(u8 *actor) {
    *(Vec8012551C *)(actor + 0x54) = D_800B5204;
    *(Vec8012551C *)(actor + 0x14) = *(Vec8012551C *)&Player_pos;
    func_80124E28(actor, 0x100);
    *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
    *(Vec8012551C *)(actor + 0xAC) = *(Vec8012551C *)(actor + 0x14);
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

void func_80125600(u8 *work) {
    D_801322B8[work[0x8]](work);
}

extern s32 (*D_801322C4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot1F_main(void *arg0) {
    D_801322C4[M2C_FIELD(arg0, s8 *, 0xC)]();
}

extern void (*Shot22_mode_tbl[])(UpdateActor *);

/* Saves the pose and runs the actor's state handler. */
void Shot22_main(UpdateActor *actor) {
    actor->prevFixed = actor->fixed;
    actor->prevPos = actor->pos;
    actor->prevRot = actor->rot;
    Shot22_mode_tbl[actor->routine](actor);
    *(s32 *)((u8 *)actor + 0xBC) = 0;
}

typedef struct { u16 x, y, z, pad; } StartPos_80125724;
extern StartPos_80125724 D_8013231C[];

/* Places the actor at its table position and sets up its model. */
void Shot22_init(UpdateActor *actor) {
    s32 scale[4];
    u8 *matrix;

    actor->flags |= 6;
    actor->pos.x = D_8013231C[((u8 *)actor)[3]].x;
    actor->pos.y = D_8013231C[((u8 *)actor)[3]].y;
    actor->pos.z = D_8013231C[((u8 *)actor)[3]].z;
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    *(s16 *)((u8 *)actor + 0x4C) = 0x10;
    actor->turnRate = 0x40;
    ((s16 *)actor)[0x44 / 2] = ((s16 *)actor)[0x46 / 2] = ((s16 *)actor)[0x48 / 2] = 0;
    ((s16 *)actor)[0x4E / 2] = ((s16 *)actor)[0x50 / 2] = 0;
    actor->rot.x = 0;
    actor->rot.z = 0;
    *(s32 *)((u8 *)actor + 0xCC) = 0;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    actor->pos.y = func_8004920C(&actor->pos);
    *(ActorVector *)((u8 *)actor + 0xAC) = actor->pos;
    matrix = (u8 *)actor + 0x8C;
    RotMatrix(&actor->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    *(s32 *)((u8 *)actor + 0xB4) = 0x808080;
    Obj_model_set((s32)actor, (s32)actor + 3);
    actor->routine = 1;
    actor->step = 0;
    actor->padA[0] = 0;
    actor->padA[1] = 0;
}

#include "stage_spinner_80125880.h"

/* Runs a spinning character that can be hit and touched: speaks when shot, shakes when stood on, and draws it turned by its spin. */
void Shot22_play(void *arg) {
    extern void (*Shot22_act_tbl[])();
    extern u8 D_801323A0[];
    extern u8 D_801323A8[];
    extern s16 D_80132390[];
    extern void func_80125FBC(u8 *work);
    extern void func_80125FF8(void *arg0);
    extern void func_801267B0(void *arg, M2C_UNK mode);
    SpinActor_80125880 *actor = arg;
    SpinPart_80125880 *part = &actor->part;
    SpinActor_80125880 *player;
    SpinPos_80125880 pos;
    s32 scale[4];
    s32 value; /* the message to speak, later the actor's own turn */

    Shot22_act_tbl[actor->routine](actor);
    do { player = (SpinActor_80125880 *)&Player_work; } while (0);
    if (actor->broken != 0 && actor->kind == 0) {
        func_80125FBC((u8 *)actor);
        func_80125FF8(actor);
    } else {
        if ((actor->hit & 0x28000000) == 0x8000000 && (actor->hit & 0xFFFFFF)) {
            actor->spin += 0x100;
            if (!(*(s32 *)Moji_flag & 0x8000000)) {
                if (actor->kind == 0) {
                    value = D_801323A0[actor->talk];
                    actor->talk = (actor->talk + 1) % 6;
                    if (--actor->life == 0) {
                        value = 0;
                        actor->roll = 0;
                        actor->broken = 1;
                    }
                } else {
                    value = D_801323A8[actor->talk];
                    actor->talk = (actor->talk + 1) % 4;
                    Sce_karma_add(0x1C);
                }
                if (value != 0) {
                    MojiTaskExec2(0, value);
                }
            }
        }
        if (actor->shake == 0) {
            if (actor->hit & 0x2000000) {
                if (__builtin_abs(player->pos.y - actor->pos.y) < 0x10) {
                    if (actor->kind == 0 && --actor->life == 0) {
                        actor->roll = 0;
                        actor->broken = 1;
                    } else {
                        actor->shake = 0x18;
                    }
                    Sound_call2(0x189, &actor->pos.x);
                }
            }
        } else {
            if (actor->shake >= 9) {
                actor->yaw += D_80132390[actor->shake & 7];
                func_801267B0(actor, 0);
            }
            actor->shake--;
        }
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    part->place = actor->pos;
    value = (u16)actor->yaw;
    actor->yaw = value + (actor->spin & 0xFFF);
    RotMatrixYXZ(&actor->pitch, part->matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(part->matrix, scale);
    if (actor->spin > actor->drag) {
        actor->spin -= actor->drag;
    } else {
        actor->spin = 0;
    }
    actor->yaw = value;
    func_80051B68((UpdateActor *)actor, 1, -1, 0x1000008);
    value = (u16)actor->yaw;
    pos = actor->pos;
    pos.y -= 0x50;
    pos.x += rsin((s16)value) * 0;
    pos.z += rcos((s16)value) * 0;
    Hit_sphere_add(&pos, 0x80, 0, 0x8000, actor->number, &actor->hit, 0x8880000, 0, 0x80);
    actor->hit = 0;
}

M2C_UNK func_80052528();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot22_mode3(void *arg0) {
    func_80052528();
    Shot_free(arg0);
}

void Shot22_mode2(EVE_WORK *evp) {
}

#include "stage_w11_vec125.h"

/* Spawns an effect just above the actor and clears its handle. */
void Shot22_mode4(u8 *actor) {
    Vec16_80125C8C tmp;
    s16 heading;

    func_80051B68((UpdateActor *)actor, 1, -1, 0);
    heading = *(u16 *)(actor + 0x56);
    tmp = *(Vec16_80125C8C *)(actor + 0x14);
    tmp.y -= 0x50;
    tmp.x += (rsin(heading) * 0) >> 12;
    tmp.z += (rcos(heading) * 0) >> 12;
    Hit_sphere_add(&tmp, 0x80, 0, 0x8000, actor[1], (s32 *)(actor + 0xBC), 0x08880000, 0, 0x80);
    *(s32 *)(actor + 0xBC) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot22_act0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 1;
}

#include "stage_aim_125d68.h"
extern AimEntry125D68 D_801322E4[];
extern u8 D_801322CC[];
extern u8 D_801322CD[];
s16 func_80125F34(u8 *actor);

/* Speed up, turn toward the table offset and check for the end. */
void Shot22_act1(u8 *actor) {
    s16 offset[4];
    AimEntry125D68 *entry;

    *(s16 *)(actor + 0x44) += *(s16 *)(actor + 0x4C);
    if (*(s16 *)(actor + 0x44) > 0x300) {
        *(s16 *)(actor + 0x44) = 0x300;
    }
    entry = &D_801322E4[actor[0xA]];
    offset[0] = D_801322CC[entry->id * 2] << 8;
    offset[2] = D_801322CD[entry->id * 2] << 8;
    offset[1] = *(u16 *)(actor + 0x16);
    *(s16 *)(actor + 0x56) =
        (*(s16 *)(actor + 0x56) +
         Vec_turn_step(actor + 0x14, offset, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
    if (func_80125F34(actor)) {
        actor[9] = 2;
    }
}

/* Turns the actor toward the next point of its path. */
void Shot22_act2(u8 *work) {
    s16 target[4];
    AimEntry125D68 *entry = &D_801322E4[work[0xA]];
    s32 turn;

    target[0] = D_801322CC[entry->pad[2] * 2] << 8;
    target[2] = D_801322CD[entry->pad[2] * 2] << 8;
    target[1] = *(u16 *)(work + 0x16);
    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(work + 0x14, target, *(s16 *)(work + 0x56), *(s16 *)(work + 0x64));
    *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
    if (turn == 0) {
        if (++work[0xA] >= 0xE) {
            work[0xA] = 0;
        }
        work[9] = 1;
    }
}

// Tells whether the actor is within 0x200 units of its current path spot.
s16 func_80125F34(u8 *actor) {
    s32 spot = D_801322E4[actor[0xA]].id;
    s32 z = (s16)(D_801322CD[spot * 2] << 8);
    s32 x = (s16)(D_801322CC[spot * 2] << 8);
    s32 ax = *(s16 *)(actor + 0x14);
    s32 az = *(s16 *)(actor + 0x18);

    if (__builtin_abs(x - ax) < 0x200 && __builtin_abs(z - az) < 0x200) {
        return 1;
    }
    return 0;
}

void func_80125FBC(u8 *work) {
    D_801323CC[work[0xb]](work);
}

extern s32 (*D_801323E4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80125FF8(void *arg0) {
    D_801323E4[M2C_FIELD(arg0, s8 *, 0xC)]();
}

void func_80126034(EVE_WORK *evp) {
}

void func_801267B0(void *arg, M2C_UNK mode);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012603C(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x44);
    if (temp_v0 < 0x20) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x4C) = 0;
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
    } else {
        M2C_FIELD(arg0, s16 *, 0x44) = (s16) (temp_v0 - 0x20);
    }
    if (M2C_FIELD(arg0, s16 *, 0x44) < 0x100) {
        if (temp_v0 >= 0x101) {
            Sound_call2(0x18B, arg0 + 0x14);
        }
    }
    func_801267B0(arg0, 1);
}

void func_801267B0(void *arg, M2C_UNK mode);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801260D0(void *arg0) {
    void *temp_v0;

    if ((M2C_FIELD(arg0, s32 *, 0xBC) & 0x08FFFFFF) == 0x08000000) {
        temp_v0 = M2C_FIELD(arg0, void **, 0xB8);
        M2C_FIELD(temp_v0, s16 *, 0x4C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x44) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s8 *, 8) = 4;
        M2C_FIELD(arg0, s16 *, 0x44) = 0x300;
        M2C_FIELD(arg0, s16 *, 0x50) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E) = 0;
        M2C_FIELD(arg0, s16 *, 0x4C) = 0;
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
        Sound_call2(0x18A, arg0 + 0x14);
    }
    func_801267B0(arg0, 1);
}

extern u8 D_80132354[];
u8 *Sce_actor_spawn_unslotted(void *);
// Spins down, then bursts into fragments, a model piece and an effect.
void func_80126160(UpdateActor *actor) {
    UpdateActor *piece;
    u8 *model;
    u8 *effect;

    if (actor->forward < 0x20 || func_8004B414(actor) != 0) {
        piece = (UpdateActor *)Sce_actor_spawn_unslotted(D_80132354);
        piece->pos = actor->pos;
        piece->fixed = actor->fixed;
        piece->rot = actor->rot;
        { u16 r = *(u16 *)0x1F800002; piece->rise = -0xC0; piece->rot.y += r & 0x1FF; }

        piece = (UpdateActor *)Sce_actor_spawn_unslotted(D_80132354);
        piece->pos = actor->pos;
        piece->fixed = actor->fixed;
        piece->rot = actor->rot;
        { u16 r = *(u16 *)0x1F800002; piece->rise = -0xC0; piece->rot.y -= r & 0x1FF; }

        model = Sce_actor_spawn_unslotted(D_80132354 + 0x14);
        *(ActorVector *)(model + 0x38) = actor->pos;
        model[0xF] = *(u8 *)&actor->rot.y >> 6;

        piece = (UpdateActor *)Sce_actor_spawn_unslotted(D_80132354 + 0x28);
        piece->pos = (*(UpdateActor **)((u8 *)actor + 0xB8))->pos;
        piece->fixed = (*(UpdateActor **)((u8 *)actor + 0xB8))->fixed;
        piece->rot = (*(UpdateActor **)((u8 *)actor + 0xB8))->rot;
        Obj_move_by_heading(piece, 0, 0, -0xC80);

        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x41;
            *(ActorVector *)(effect + 0x38) = actor->pos;
            *(u16 *)(effect + 0x3A) = *(u16 *)&actor->pos.y - 0x64;
            *(u8 **)((u8 *)actor + 0xB8) = effect;
            actor->forward = 0;
            actor->flags &= 0xFD;
            ((u8 *)actor)[0xB]++;
        }
    } else {
        actor->rot.y = (actor->rot.y + 0x40) & 0xFFF;
        actor->forward -= 0x20;
    }
    func_801267B0(actor, 1);
}

M2C_UNK Camera_reset();
extern s8 Camera_mode;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126440(void *arg0) {
    if (*M2C_FIELD(arg0, s8 **, 0xB8) == 0) {
        Camera_mode = 1;
        Camera_reset();
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
    }
}

/* Once the wait is over, releases the player and moves the actor to state 3. */
void func_8012649C(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    if (!Camera_in_move()) {
        func_80042314(player);
        player[0] |= 2;
        actor[8] = 3;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xB] = 0;
    }
}

extern s32 D_800B51BC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126508(void *arg0) {
    if (func_80042238(&Player_work) != 0) {
        Player_mode = 3;
        Player_action = 0;
        D_800B51BC = 0;
        M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) + 1);
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern u16 Pad_script_held;
extern u16 D_800C0F9A;
s32 Obj_bearing_flags();

/* Feeds button presses to the player during the scene, and moves the actor on after eleven of them. */
void func_8012656C(u8 *actor) {
    s16 offset[4];
    s16 result[8];
    u8 *player = (u8 *)&Player_work;

    Pad_script_held = D_800C0F9A = 0;
    switch (*(s8 *)&D_800B51BC) {
    case 0:
        player[9]++;
        player[0xC]++;
        break;
    case 1:
        player[0xBD] |= 0x20;
        player[0xC]++;
        break;
    case 2:
        offset[0] = 2;
        offset[1] = 9;
        offset[2] = 2;
        if (Obj_bearing_flags(actor, player, offset, result) & 1) {
            player[0xC] = 0xA;
            Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x128) | *(u16 *)(player + 0x138);
        } else {
            player[0xC] = 0x14;
            Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x12A) | *(u16 *)(player + 0x138);
        }
        break;
    case 10:
        Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x128) | *(u16 *)(player + 0x138);
        player[0xC]++;
    case 11:
        player[0xD]++;
        break;
    case 20:
        Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x12A) | *(u16 *)(player + 0x138);
        player[0xC]++;
    case 21:
        player[0xD]++;
        break;
    }
    if (*(s8 *)(player + 0xD) > 0xA) {
        *(s32 *)(player + 0xC) = 0;
        actor[0xC]++;
    }
}

extern s32 D_800BC740;
extern s32 D_800BC744;
extern s32 D_800BC748;
extern s32 D_800BC770;
extern s32 D_800BC774;
extern s32 D_800BC778;

/* Once the wait is over, places the camera just above the actor, looking from its side. */
void func_801266F0(u8 *actor) {
    if (actor[0xB] >= 4) {
        Sce_camera_start(0, 0, 0);
        D_800BC740 = *(s16 *)(actor + 0x14) << 16;
        D_800BC744 = (*(s16 *)(actor + 0x16) - 0x12C) << 16;
        D_800BC748 = *(s16 *)(actor + 0x18) << 16;
        D_800BC770 = (*(s16 *)(actor + 0x56) + 0x600) << 16;
        D_800BC774 = 0x1000000;
        D_800BC778 = 0x3000000;
        actor[0xC]++;
    }
}

/* Waits, then throws an effect at or above the actor depending on the mode. */
void func_801267B0(void *arg, M2C_UNK mode) {
#define actor ((u8 *)arg)
    u8 *player = (u8 *)&Player_work;
    s8 wait = actor[0xD];
    u8 *effect;

    if (wait != 0) {
        actor[0xD] = wait - 1;
    } else {
        effect = Effect_alloc();
        if (effect != NULL) {
            if ((u8)mode == 0) {
                s16 dx = cameraX80118090 - *(s16 *)(actor + 0x14);
                s16 dz;

                if (dx >> 4) {
                    if (dx < 0) {
                        dx = -100;
                    } else {
                        dx = 100;
                    }
                }
                dz = *(s16 *)(player + 0x18) - *(s16 *)(actor + 0x18);
                if (dz >> 4) {
                    if (dz < 0) {
                        dz = -100;
                    } else {
                        dz = 100;
                    }
                }
                effect[0] = 3;
                effect[2] = 0x83;
                effect[3] = 0;
                *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + dx;
                *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) - 0x50;
                *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + dz;
                actor[0xD] = 2;
            } else {
                effect[0] = 1;
                effect[2] = 0xB;
                effect[3] = 3;
                effect[0xC] = 0;
                effect[0xD] = 0;
                effect[0xE] = 0x14;
                effect[0xF] = 8;
                *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14);
                *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) - 0x50;
                *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) - 0x28;
                effect[9] = 4;
                actor[0xD] = 8;
            }
        }
    }
}
#undef actor

M2C_UNK func_80051BAC(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot2E_main(void *arg0) {
    Shot2E_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

s32 func_80126F10(void *arg);
void func_80127054(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
extern u8 D_801323F4[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_80126990;
typedef struct { s32 x, y, z, pad; } Vec32_80126990;
typedef struct { u16 lo; s16 hi; } Halves_80126990;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_80126990 pos;
    Vec32_80126990 fixed;
    Vec16_80126990 prevPos;
    Vec32_80126990 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
} Shot_80126990;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_80126990(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Starts a shot. It aims along the shooter's heading, or at the player when
   bit 0x40 of `opts` is clear; the aim is then spread at random, more widely
   on a harder setting (D_800B56B8). The speed comes from turning a unit vector
   by that aim, and is higher from the third level of D_800B56B7 on. Last, the
   position words are filled in and the shot is handed to the engine.
   The switch has a `case 2` beside `default`: with only two case values the
   compiler tests them one after the other, and the original has the three-way
   tree (the middle value first).
   The order of the first five statements and of the three stores into `dir`
   is the original's: both show in the order of the instructions. */
void Shot2E_init(Shot_80126990 *shot) {
    Vec16_80126990 rot;
    Vec32_80126990 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = D_801323F4;
    shot->x6 |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        Homing_slot_free(shot->aim);
        rot.x = Camera_aim_pitch();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_80126990(7, 4);
    } else {
        switch (D_800B56B8) {
        case 0:
            SPREAD_80126990(3, 2);
            break;
        case 1:
            SPREAD_80126990(7, 4);
            break;
        case 2:
        default:
            SPREAD_80126990(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, (s32 *)&dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->x7C = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_80126990 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_80126990 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_80126990 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    Obj_model_set((s32)shot, 0);
    shot->kind = 0x2E;
    shot->xB = Weapon_range_get(&Player_work, 2);
    shot->routine++;
    func_80127054(shot, 0);
    func_80126F10(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

s32 Shot_hit_check(void *, s32);
s32 func_80126F10(void *);
void func_80127054(void *arg, s32 variant);

/* Move the shot until it hits something or its lifetime runs out. */
void Shot2E_play(u8 *work) {
    u8 life;

    if (Shot_hit_check(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            Shot_free((void *)work);
        } else {
            Pl_shot_free((void *)work);
        }
        func_80127054(work, 1);
        return;
    }
    M2C_FIELD(work, ActorFixed *, 0x34) = M2C_FIELD(work, ActorFixed *, 0x1C);
    M2C_FIELD(work, ActorVector *, 0x2C) = M2C_FIELD(work, ActorVector *, 0x14);
    life = work[0xB];
    work[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(work, s32 *, 0x1C) += M2C_FIELD(work, s16 *, 0x44) << 8;
        M2C_FIELD(work, s32 *, 0x20) += M2C_FIELD(work, s16 *, 0x46) << 8;
        M2C_FIELD(work, s32 *, 0x24) += M2C_FIELD(work, s16 *, 0x48) << 8;
        M2C_FIELD(work, u16 *, 0xAC) = M2C_FIELD(work, u16 *, 0x14) = M2C_FIELD(work, u16 *, 0x1E);
        M2C_FIELD(work, u16 *, 0xAE) = M2C_FIELD(work, u16 *, 0x16) = M2C_FIELD(work, u16 *, 0x22);
        M2C_FIELD(work, u16 *, 0xB0) = M2C_FIELD(work, u16 *, 0x18) = M2C_FIELD(work, u16 *, 0x26);
    } else {
        if (work[3] & 0x40) {
            Shot_free((void *)work);
        } else {
            Pl_shot_free((void *)work);
        }
        return;
    }
    func_80126F10(work);
}

extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_80126F10(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = Weapon_attack_get(&Player_work, 2);

    mirrored.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    mirrored.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    mirrored.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        mode = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        mode = 0x8000005;
        Hit_capsule_add(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        Hit_capsule_add(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    }
}

typedef struct {
    u8 state, pad1, kind, variant;
    u8 pad4[0x10];
    s16 x, y, z, pad1A;
    s16 startX, startY, startZ, pad22;
    u8 pad24[0xC];
    s16 childX, childY, childZ, pad36;
    u8 pad38[8];
    s32 angle;
    s16 speedX, speedY, speedZ, pad4A;
    u8 pad4C[0x18];
    s16 heading;
} Actor_80127054;

/* Spawns effect 0x85 at the actor. It copies the position and the speed and
   turns the effect a quarter circle to the side given by the actor's variant;
   variant 0x42 has no direction. */
void func_80127054(void *arg, s32 variant) {
#define actor ((Actor_80127054 *)arg)
    Actor_80127054 *child = ((void *(*)(void))Effect_alloc)();

    if (child != NULL) {
        child->state = 1;
        child->kind = 0x85;
        child->startX = actor->x;
        child->startY = actor->y;
        child->startZ = actor->z;
        child->childX = actor->speedX;
        child->childY = actor->speedY;
        child->childZ = actor->speedZ;
        if (actor->variant == 0x40) {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x41) {
            child->angle = (actor->heading - 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x42) {
            child->angle = 0xFFFF;
            child->variant = variant + 0x10;
        } else {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant;
        }
    }
}
#undef actor

void Eve_work00_main(u8 *work) {
    Eve_work00_mode_tbl[work[0x8]](work);
}

#include "stage_event_tables.h"

/* Fetches the shared resource and caches its two tables, or closes the event. */
void Eve_work00_init(EventTableWork *work) {
    extern s32 D_80137F98;
    extern s32 D_80137F9C;
    s32 Model_find(s32);
    void Close_EVE_WORK(void *work);
    EventResource *res;

    res = (EventResource *)Model_find(0x50000);
    if (res == NULL) {
        Close_EVE_WORK(work);
        return;
    }
    res = (EventResource *)((u32)res & 0xFFFFFF);
    work->step++;
    D_80137F98 = (s32)res->first;
    D_80137F9C = (s32)res->second;
    work->firstData = res->first->data;
    work->secondData = res->second->data;
}

/* Brightens the two sprite primitives, clamping their colour words. */
void Eve_work00_play(u8 *work)
{
    s32 i;
    u32 *prim;
    u32 first;
    u32 second;

    for (i = 0; i < 2; i++) {
        prim = ((u32 **)(work + 0x1C))[i];
        first = prim[0];
        second = prim[1];
        first += 0x10001;
        second += 0x10001;
        if (first > 0xC0C0FEBF) {
            first = 0xC080FE80;
            second = 0xC0BFFEBF;
        }
        prim[0] = first;
        prim[1] = second;
        prim[2] = first;
        prim[3] = second;
        prim[4] = first;
        prim[5] = second;
        prim[6] = first;
        prim[7] = second;
    }
}

void Eve_work00_mode2(EVE_WORK *evp) {
}

void Eve_work00_mode3(EVE_WORK *evp) {
}

void Small_obj0B_main(u8 *work) {
    Small_obj0B_mode_tbl[work[0x8]](work);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void Small_obj0B_init(u8 *actor) {
    s32 *prim;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    prim = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = prim;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *prim = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *prim = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *prim = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *prim = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048C60(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj0B_play(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_80137634[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void Small_obj0B_mode2(u8 *work) {
    s32 unused[4];
    s32 i;
    u8 *prim;

    if (work[0xB] != 0) {
        work[0xB]--;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x20) = (work[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        for (i = 0; i < 4; i++) {
            prim = M2C_FIELD(work, u8 **, 0x44) + i * 0xC;
            prim[1] += D_80137634[i][0];
            prim[3] += D_80137634[i][1];
            prim[5] += D_80137634[i][2];
            prim[7] += D_80137634[i][3];
        }
    } else {
        work[8]++;
    }
}

/* Advances the routine once the name matches and event flag 0x7B1 is off. */
void Small_obj0B_mode3(void *arg) {
    u8 *work = arg;
    if (func_80048C60((void *)(work + 0x38)) == func_80048C60((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            work[8]++;
            work[0xB] = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80137634[][4];

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void Small_obj0B_mode4(SinkEffect *fx) {
    s32 pad[4];
    s32 i;

    if (fx->count < 0x18) {
        fx->count++;
        fx->matrix[0] = 0x1000;
        fx->matrix[1] = 0;
        fx->matrix[2] = 0x1000;
        fx->matrix[3] = 0;
        fx->matrix[4] = 0x1000;
        *(s16 *)&fx->matrix[2] = (fx->count << 12) / 24;
        RotMatrixY(fx->dir << 10, fx->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *p = &fx->prims[i];

            p->u0 -= D_80137634[i][0];
            p->v0 -= D_80137634[i][1];
            p->u1 -= D_80137634[i][2];
            p->v1 -= D_80137634[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

void Small_obj0B_mode5(EVE_WORK *evp) {
}

void Small_obj0B_mode6(EVE_WORK *evp) {
}

void Small_obj0E_main(u8 *work) {
    Small_obj0E_mode_tbl[work[0x8]](work);
}

/* Resets the actor's matrix at a small scale. */
void Small_obj0E_init(u8 *actor) {
    s32 scale[4];

    actor[0] |= 6;
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(actor + 0x18, scale);
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x40) = 0x808080;
    actor[8]++;
}

/* Move the actor forward at a fixed speed. */
void Small_obj0E_play(void *work) {
    func_80051B68(work, 0x7, 0, 0);
}

void Small_obj0F_main(u8 *work) {
    Small_obj0F_mode_tbl[work[0x8]](work);
}

extern s32 D_80137FA0[];
extern s32 D_80137FA4;
extern s32 D_80137FA8;
extern s16 D_80137FB0;

/* One-time setup: identity matrix, scaled by a quarter, then the next routine. */
void Small_obj0F_init(u8 *actor) {
    if (*(s8 *)(actor + 0xF) != 0) {
        s32 *matrix = (s32 *)(actor + 0x18);
        matrix[0] = 0x1000;
        matrix[2] = 0x1000;
        matrix[4] = 0x1000;
        matrix[1] = 0;
        matrix[3] = 0;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        actor[0] |= 6;
        D_80137FA0[0] = D_80137FA4 = D_80137FA8 = 0x400;
        ScaleMatrix(matrix, D_80137FA0);
        Obj_model_set((s32)actor, 0);
        D_80137FB0 = 0;
        *(s32 *)(actor + 0x40) = 0x808080;
        actor[0xE] = 0x10;
        actor[0xF] = 0;
        actor[9] = 0;
        actor[8]++;
    }
}

/* Swings the part back, then forward, and rebuilds its matrix. */
void Small_obj0F_play(u8 *actor) {
    s32 *matrix;

    switch (actor[9]) {
    case 0:
        if (*(s8 *)(actor + 0xE) != 0) {
            (*(s8 *)(actor + 0xE))--;
            D_80137FB0 -= 0x40;
        } else {
            actor[9] = 1;
        }
        break;
    case 1:
        if (*(s8 *)(actor + 0xF) != 0) {
            actor[9] = 2;
            actor[0xE] = 8;
            actor[0xF] = 0;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xE) != 0) {
            (*(s8 *)(actor + 0xE))--;
            D_80137FB0 += 0x80;
        } else {
            actor[8]++;
        }
        break;
    }
    matrix = (s32 *)(actor + 0x18);
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    func_8007BAC8(D_80137FB0, matrix);
    ScaleMatrix(matrix, D_80137FA0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj0F_free(void *arg0) {
    Small_obj_free(arg0);
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 80) to the effect helper. */
extern s32 (*Small_obj18_mode_tbl[])();

void Small_obj18_main(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    Small_obj18_mode_tbl[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x50;
    Hit_sphere_add(&tmp, 0x64, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u16 Game_stage_no;
extern u8 D_80137674[];
/* Set up the object and apply the saved state of its story flags. */
void Small_obj18_init(u8 *actor) {
    s32 unused[4];
    s8 index;

    actor[0] |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    *(s32 *) (actor + 0x18) = 0x1000;
    *(s32 *) (actor + 0x1C) = 0;
    *(s32 *) (actor + 0x20) = 0x1000;
    *(s32 *) (actor + 0x24) = 0;
    *(s32 *) (actor + 0x28) = 0x1000;
    *(s32 *) (actor + 0x2C) = 0;
    *(s32 *) (actor + 0x30) = 0;
    *(s32 *) (actor + 0x34) = 0;
    RotMatrixY((actor[3] & 3) << 0xA, actor + 0x18);
    *(s32 *) (actor + 0x40) = 0x808080;
    *(u8 **) (actor + 0x10) = D_80137674;
    *(s32 *) (actor + 0x48) = 0;
    *(s32 *) (actor + 0x4C) = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xC] = 0;
    actor[0xF] = 0x28;
    actor[8]++;
    if (Game_stage_no == 0x105) {
        index = *(s8 *) (actor + 0xD);
        if (Sce_flag_test(index * 4 + 0x681) != 0) {
            Small_obj_free(actor);
        } else if (Sce_flag_test(index * 4 + 0x682) != 0) {
            actor[0xC] |= 2;
            actor[3] += 4;
            Obj_model_set((s32) actor, (s32) (actor + 3));
        } else if (Sce_flag_test(index * 4 + 0x683) != 0) {
            actor[0xC] |= 1;
        }
    }
}

s32 func_8012897C(void *);

/* Advance the state when the player is near, or when hit. */
void Small_obj18_play(u8 *work) {
    if (func_80128930(work, &Player_work) & 0xFF) {
        if (func_8012897C(work) != 0) {
            work[8]++;
        }
        if (M2C_FIELD(work, s32 *, 0x48) & 0x20000000) {
            work[8]++;
            work[9] = 3;
            work[0xA] = 0;
        }
    }
    if (M2C_FIELD(work, s32 *, 0x48) < 0) {
        work[0xC] |= 8;
        work[9] = 3;
        work[0xA] = 0x1E;
        work[8]++;
    }
}

void Small_obj18_mode2(u8 *work) {
    D_80137664[work[0x9]](work);
}

extern s8 D_800B51BA;
extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Shows a message and releases the player when it closes or the player is hit. */
void func_80127F58(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 step = actor[0xA];

    switch (step) {
    case 0:
        Player_action = 0x10;
        D_800B51BA = 0;
        actor[0xA]++;
        break;
    case 1:
        MojiTaskExec(0, Moji_script_tbl[actor[0xB]], -1);
        actor[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            actor[0xA] = step + 1;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_examine_obj = 0;
            Player_action = 0;
            D_800B51BA = 0;
            actor[8] = 1;
            actor[9] = 0;
            actor[0xA] = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        actor[8] = 1;
        actor[9] = 0;
        actor[0xA] = 0;
    }
}

extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
extern s32 D_8008CE08;
void func_80043340(s32, s32);
void func_80128A90(s32, s32);
s32 func_8004327C();
s32 func_80043294();

typedef struct {
    u8 pad0[8];
    u8 routine, stage, step, message, flags, slot;
    s8 timer;
    u8 padF[0x29];
    s16 pos[4];
} Actor_801280A8;
typedef struct {
    u8 pad0[9];
    u8 stage, step;
    u8 padB[0x9C];
    s8 signal;
    u8 padA8[8];
    s16 room;
    u8 padB2[0x184 - 0xB2];
    s32 talk;
} Player_801280A8;
#define MOJI_BUSY_801280A8 (*(s32 *)&Moji_flag & 0x8000000)

/* A shop-like talk: walks the player up, shows the messages, takes 10 from the
   counter when the answer is yes, gives the item and lets the player go. */
void func_801280A8(void *arg) {
    extern s32 Moji_script_tbl[];
    Actor_801280A8 *actor = arg;
    Player_801280A8 *player = (Player_801280A8 *)&Player_work;

    switch (actor->step) {
    case 0:
        player->stage = 0x10;
        player->step = 0;
        actor->step++;
        break;
    case 1:
        ((void (*)(s32, s32, s32))MojiTaskExec)(0, Moji_script_tbl[actor->message], -1);
        actor->step++;
        break;
    case 2:
        if (!MOJI_BUSY_801280A8) {
            if ((*(s32 *)&Moji_flag & 0xFF) == 0) {
                actor->step++;
            } else {
                actor->step = 0x14;
            }
        }
        break;
    case 3:
        if (((s32 (*)(s32))func_8004327C)(-0xA) < 0) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE08, -1);
            actor->step = 0x14;
        } else {
            ((void (*)(s32, s32, s32))func_80043294)(-0xA, 0, 0);
            actor->timer = 0x10;
            actor->step++;
        }
        break;
    case 4:
        player->stage = 0x11;
        player->step = 0;
        actor->step++;
        break;
    case 5:
        if (player->signal < 0) {
            actor->timer = 0x10;
            actor->step++;
        }
        break;
    case 6:
        if (actor->timer != 0) {
            actor->timer--;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0x13E, actor->pos);
            actor->timer = 0x10;
            actor->step++;
        }
        break;
    case 7:
        if (actor->timer != 0) {
            actor->timer--;
        } else {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE00, -1);
            actor->step++;
        }
        break;
    case 8:
        if (!MOJI_BUSY_801280A8) {
            player->stage = 0x14;
            player->step = 0;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE04, -1);
            ((void (*)(s32, void *))Sound_call2)(0x13F, actor->pos);
            ((void (*)(s32, s32))func_80043340)(player->room, 0);
            actor->flags |= 1;
            ((void (*)(s32, s32))func_80128A90)(actor->slot, 2);
            actor->step++;
        }
        break;
    case 9:
        if (player->signal < 0) {
            actor->step++;
        }
        break;
    case 10:
        if (!MOJI_BUSY_801280A8) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE3C, -1);
            player->stage = 0x13;
            player->step = 0;
            actor->step++;
        }
        break;
    case 11:
        if (!MOJI_BUSY_801280A8 && player->signal < 0) {
            actor->step = 0x14;
        }
        break;
    case 20:
        if (!MOJI_BUSY_801280A8) {
            actor->step++;
        }
        break;
    case 21:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->stage = 0;
            player->step = 0;
            player->talk = 0;
            actor->routine = 1;
            actor->stage = 0;
            actor->step = 0;
        }
        break;
    }
    if (player->stage == 0xB || player->stage == 0xC) {
        ((void (*)(void))MojiTaskKill)();
        player->talk = 0;
        actor->routine = 1;
        actor->stage = 0;
        actor->step = 0;
    }
}
#undef MOJI_BUSY_801280A8

void Small_obj_free(void *);
void func_801289E4(void);
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
s32 func_8004324C(void *);
void func_80043340(s32, s32);
void func_80128A90(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 D_80137680[];

typedef struct {
    s8 active;
    u8 x1, kind, sub;
    u8 pad4[5];
    u8 x9;
    u8 padA[2];
    u8 xC, xD, xE, xF;
    u8 pad10[0x1C - 0x10];
    s16 x, y, z;
    u8 pad22[0x38 - 0x22];
    Vec16_801283B0 pos;
} Effect_801283B0;

typedef struct {
    u8 state, x1, x2, facing;
    u8 pad4[4];
    u8 routine, sub, stage, count, flags, who;
    s8 timer;
    u8 xF;
    u8 pad10[8];
    s32 matrix[8];
    Vec16_801283B0 pos;
    u8 pad40[4];
    Effect_801283B0 *effect;
} Actor_801283B0;

typedef struct {
    u8 pad0[9];
    u8 routine, stage;
    u8 padB[0xA7 - 0xB];
    s8 animEnd;
    u8 padA8[8];
    s16 xB0;
    u8 padB2[0xBD - 0xB2];
    u8 hold;
    u8 padBE[0x184 - 0xBE];
    s32 x184;
} Player_801283B0;

#define TALKING_801283B0 (*(s32 *)Moji_flag & 0x08000000)

/* A scripted scene between the player and a character, one step per stage.
   Stage 0 holds the player. Stage 1 picks one of two openings at random
   (stages 10 and 20), or goes to 30 when the scene was already played.
   10 to 17: a sound, two lines of text, the player's reaction, then on to 40.
   20 to 24: the character turns a quarter eight times, dropping an effect
   each time, says a line, then on to 40.
   30, 31: an effect is started above the character; wait for it to end.
   40, 41: let the player go and end the scene.
   After the switch: if the player was hit meanwhile (routines 0xB and 0xC)
   the text is closed and the scene ends at once.
   Every arm is written out in full, also where arms end alike. The compiler
   folds the alike ends together, and which copy it keeps gives the original's
   order of the code: writing a shared end once does not. */
void func_801283B0(Actor_801283B0 *actor) {
    Player_801283B0 *player = (Player_801283B0 *)&Player_work;
    Effect_801283B0 *effect;

    switch (actor->stage) {
    case 0:
        player->hold |= 0x40;
        if (func_8004324C(player) == 0) {
            player->routine = 0x10;
            player->stage = 0;
            actor->stage++;
        }
        break;
    case 1:
        if (actor->flags & 2) {
            actor->stage = 0x1E;
            break;
        }
        if (rand() & 1) {
            func_80128A90(actor->who, 1);
            actor->stage = 0x14;
            actor->flags |= 2;
            break;
        }
        actor->timer = 0x10;
        actor->stage = 0xA;
        break;
    case 10:
        if (actor->timer != 0) {
            actor->timer--;
            break;
        }
        Sound_call2(0x13E, (s16 *)&actor->pos);
        actor->timer = 0x10;
        actor->stage++;
        break;
    case 11:
        if (actor->timer != 0) {
            actor->timer--;
            break;
        }
        MojiTaskExec(0, D_8008CE00, -1);
        actor->stage++;
        break;
    case 12:
        if (!TALKING_801283B0) {
            player->routine = 0x14;
            player->stage = 0;
            MojiTaskExec(0, D_8008CE04, -1);
            Sound_call2(0x13F, (s16 *)&actor->pos);
            func_80043340(player->xB0, 0);
            actor->stage++;
        }
        break;
    case 13:
        if (player->animEnd < 0) {
            actor->stage++;
        }
        break;
    case 14:
        if (!TALKING_801283B0) {
            Sce_karma_add(0);
            actor->stage++;
        }
        break;
    case 15:
        if (!TALKING_801283B0) {
            MojiTaskExec(0, D_8008CE3C, -1);
            player->routine = 0x13;
            player->stage = 0;
            actor->stage++;
        }
        break;
    case 16:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            player->routine = 0x10;
            player->stage = 0;
            actor->stage++;
        }
        break;
    case 17:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            actor->stage = 0x28;
        }
        break;
    case 20:
        actor->facing += 4;
        Obj_model_set((s32)actor, (s32)&actor->facing);
        actor->matrix[0] = 0x1000;
        actor->matrix[1] = 0;
        actor->matrix[2] = 0x1000;
        actor->matrix[3] = 0;
        actor->matrix[4] = 0x1000;
        actor->matrix[5] = 0;
        actor->matrix[6] = 0;
        actor->matrix[7] = 0;
        RotMatrixY((actor->facing & 3) << 10, actor->matrix);
        actor->count = 0;
        actor->stage++;
        Sound_call2(0xA4, (s16 *)&actor->pos);
        break;
    case 21:
        effect = (Effect_801283B0 *)Effect_alloc();
        if (effect == NULL) {
            break;
        }
        effect->active = 1;
        effect->kind = 0xB;
        effect->sub = 3;
        effect->xE = 0x14;
        effect->xC = 0;
        effect->xD = 0;
        effect->xF = 8;
        effect->x = actor->pos.x + D_80137680[actor->facing & 3].x;
        effect->y = actor->pos.y - 0xC8;
        effect->z = actor->pos.z;
        effect->x9 = 4;
        actor->timer = 2;
        actor->stage++;
        break;
    case 22:
        if (actor->timer != 0) {
            actor->timer--;
            break;
        }
        if (actor->count < 8) {
            actor->stage--;
            actor->count++;
            break;
        }
        actor->count = 0;
        actor->stage++;
        break;
    case 23:
        MojiTaskExec(0, D_8008CE0C, -1);
        actor->stage++;
        break;
    case 24:
        if (!TALKING_801283B0) {
            actor->stage = 0x28;
        }
        break;
    case 30:
        effect = (Effect_801283B0 *)Effect_alloc();
        if (effect == NULL) {
            break;
        }
        effect->active = 5;
        effect->kind = 0x80;
        effect->sub = 0x41;
        effect->pos = actor->pos;
        effect->pos.y = actor->pos.y - 0x64;
        actor->effect = effect;
        actor->state &= 0xFD;
        if (!(actor->flags & 8)) {
            func_801289E4();
        }
        Sce_karma_add(1);
        actor->flags |= 4;
        func_80128A90(actor->who, 0);
        actor->stage++;
        break;
    case 31:
        effect = actor->effect;
        if (effect->active == 0) {
            actor->stage = 0x28;
        }
        break;
    case 40:
        if (Camera_in_move() == 0) {
            if (!(actor->flags & 8)) {
                player->routine = 0x10;
                player->stage = 2;
                player->x184 = 0;
                player->hold &= 0xBF;
            }
            actor->stage++;
        }
        break;
    case 41:
        actor->routine = 1;
        actor->sub = 0;
        actor->stage = 0;
        if (actor->flags & 4) {
            Small_obj_free(actor);
        }
        break;
    }
    if (player->routine == 0xB || player->routine == 0xC) {
        MojiTaskKill();
        player->x184 = 0;
        player->hold &= 0xBF;
        actor->routine = 1;
        actor->sub = 0;
        actor->stage = 0;
        if (actor->flags & 4) {
            Small_obj_free(actor);
        }
    }
}
#undef TALKING_801283B0

s32 Vec_facing_check(void *, s32, M2C_UNK, void *, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80128930(void *arg0, void *arg1) {
    return Vec_facing_check(arg0 + 0x38, ((M2C_FIELD(arg0, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, arg1 + 0x14, (s32) M2C_FIELD(arg1, s16 *, 0x56), 0x1FF) & 0xFF;
}

/* Sets the step and the talk state from the talk flags when this actor is the one spoken to. Returns 1 when it is. */
#define actor ((u8 *)arg)
s32 func_8012897C(void *arg) {
    u8 flags;
    s32 state;

    if (*(void **)&Player_examine_obj == arg) {
        flags = actor[0xC];
        if (flags & 2) {
            actor[9] = 0;
            state = 0xCB;
        } else if (flags & 1) {
            actor[9] = 1;
            state = 0xCA;
        } else {
            actor[9] = 2;
            state = 0xCC;
        }
        actor[0xB] = state;
        return 1;
    }
    return 0;
}
#undef actor

void Sce_flag_pick_2E0(s32);
/* Keep the pair of story flags in step. */
void func_801289E4(void) {
    if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_off(0x220);
        Sce_flag_off(0x221);
        Sce_flag_pick_2E0(0x2E0);
    } else if (Sce_flag_test(0x220) == 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_on(0x220);
    } else if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) == 0) {
        Sce_flag_off(0x220);
        Sce_flag_on(0x221);
    } else {
        Sce_flag_on(0x220);
    }
}

/* Sets the flag for this room and slot when the area is 0x105. */
void func_80128A90(s32 room, s32 slot) {
    s32 bit;

    if (Game_stage_no == 0x105) {
        bit = (u8)room * 4;
        bit += 0x681;
        Sce_flag_on(bit + (u8)slot);
    }
}

void Small_obj19_main(u8 *work) {
    Small_obj19_mode_tbl[work[0x8]](work);
}

extern u8 D_801376B4[];
/* Set up the model matrix, colour and data table. */
void Small_obj19_init(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    if (actor[3] == 0) {
        s32 param = M2C_FIELD(actor, s16 *, 0x3E);

        M2C_FIELD(actor, s16 *, 0x3E) = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 6, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_801376B4;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_8013769C[])();

/* Run the handler for this kind, then draw it a little above its position. */
void Small_obj19_play(u8 *work) {
    ActorVector pos;

    D_8013769C[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

void Small_obj_free(void *);

/* Spawns an effect just above the actor, then removes the actor. */
void Small_obj19_mode2(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        Small_obj_free(actor);
    }
}

void func_80128D08(u8 *work) {
    D_801376A8[work[0x9]](work);
}

void func_8012916C(void *arg0);
s32 func_801294C8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80128D44(void *arg0) {
    s32 temp_v1;

    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_801294C8(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8012916C(arg0);
        Sound_call2(0x13D, arg0 + 0x38);
        return;
    }
    if (temp_v1 < 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, step;
    u8 padA[2];
    s32 xC;
    u8 pad10[0x448 - 0x10];
    u8 x448;
} EventPlayer_801092F8;

/* Chest event: opens, hands out the contents, then releases the player. */
void func_80128DE8(u8 *event) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (event[0xA]) {
    case 0:
        if (func_80042238(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            event[0xA]++;
        }
        break;
    case 1:
        if ((u8)func_801294C8(event)) {
            if (*(s8 *)(event + 0xD) == 0) {
                func_80063BC8(event + 0x38, 2, 0, *(s8 *)(event + 0xE));
            } else if (*(s8 *)(event + 0xD) != 1) {
                if (*(s8 *)(event + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(event + 0xD) & 0x7F) << 8) | event[0xE]) * 10;
                    func_8005C150(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else if (*(s8 *)(event + 0xE) != -1) {
                    func_8005C150(0, 0, (u8)*(s8 *)(event + 0xE), 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else {
                    func_8005C150(0, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(0, 2, 0, 0);
        }
        event[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            event[9] = 0;
            event[0xA] = 0;
        }
        break;
    }
}

extern s16 D_801376C0[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_80128FC8(FallingPart *part) {

    switch (part->xA) {
    case 0:
        if (M2C_FIELD(part, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)part + 0x38);
        }
        M2C_FIELD(part, u8 *, 0xF) = (part->count + 0x10) & 0x3F;
        part->xA++;
        /* fall through */
    case 1:
        part->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(part, s8 *, 0xF) != part->count) {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)D_801376C0)[part->count & 7] >> 2, part->matrix);
            RotMatrixY(part->count << 6, part->matrix);
            part->count = (part->count + 1) & 0x3F;
        } else if (part->xA == 2) {
            part->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(part, s8 *, 0xD) == 1 && M2C_FIELD(part, s8 *, 0xE) != -1) {
            func_80063BC8((u8 *)part + 0x38, 2, 0, M2C_FIELD(part, s8 *, 0xE));
        }
        part->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            part->step = 0;
            part->xA = 0;
            M2C_FIELD(part, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *Small_obj_alloc(void);

/* Splits off a copy above the actor and re-initialises the actor's own model. */
void func_8012916C(void *arg0) {
    u8 *actor = arg0;
    u8 *copy = Small_obj_alloc();

    if (copy != NULL) {
        copy[0] = actor[0];
        copy[3] = 2;
        copy[2] = actor[2];
        M2C_FIELD(copy, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(copy, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x50;
        copy[9] = 0;
        copy[0xB] = 0;
        M2C_FIELD(copy, u8 **, 0x44) = actor;
        Obj_model_set((s32)copy, (s32)(copy + 3));
        actor[3] = 1;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x24) = 0;
        M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x2C) = 0;
        M2C_FIELD(actor, s32 *, 0x30) = 0;
        M2C_FIELD(actor, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)actor)[0xF] << 6, actor + 0x18);
        actor[9] = 0;
    }
}

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_80109754;

/* Resets the actor's matrix to identity, tilts it by a table angle and turns it by its facing. */
void func_80129244(void *arg) {
    Actor_80109754 *actor = arg;
    extern s16 D_801376C0[];

    actor->m[0] = 0x1000;
    actor->m[1] = 0;
    actor->m[2] = 0x1000;
    actor->m[3] = 0;
    actor->m[4] = 0x1000;
    actor->t[0] = 0;
    actor->t[1] = 0;
    actor->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(D_801376C0[actor->facing & 7] >> 2, actor->m);
    ((void (*)(s32, void *))RotMatrixY)(actor->facing << 6, actor->m);
}

extern s16 D_801376C0[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_80129550(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_801292D0(FallingPart *part) {
    FallingPart *owner = part->owner;
    s16 landingY;

    switch (part->step) {
    case 0:
        part->fallSpeed = 0x200000;
        part->step = 1;
        part->height.fixed = part->y << 16;
        /* fallthrough */
    case 1:
        if ((owner->xC & 0xFFFF00) == 0x100100) {
            func_80129550(owner);
        }
        part->step++;
        /* fallthrough */
    case 2:
        landingY = owner->y - 0x50;
        part->height.fixed -= part->fallSpeed;
        part->fallSpeed -= 0x40000;
        part->y = part->height.part.high;
        if (landingY < part->y) {
            owner->x3 = 0;
            owner->routine = 1;
            owner->step = 0;
            owner->height.fixed = 0;
            owner->fallSpeed = 0;
            Obj_model_set(owner, &owner->x3);
            owner->matrix[0] = 0x1000;
            owner->matrix[1] = 0;
            owner->matrix[2] = 0x1000;
            owner->matrix[3] = 0;
            owner->matrix[4] = 0x1000;
            owner->matrix[5] = 0;
            owner->matrix[6] = 0;
            owner->matrix[7] = 0;
            func_8007BAC8(0, owner->matrix);
            RotMatrixY(owner->count << 6, owner->matrix);
            func_8007BE08(0, owner->matrix);
            Small_obj_free(part);
        } else {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08(D_801376C0[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_801294C8(void *arg0) {
    u32 kind = M2C_FIELD(arg0, u32 *, 0xC) & 0xFFFF00;
    s32 flag = M2C_FIELD(arg0, s32 *, 0x44);

    if (kind == 0x100100) {
        goto none;
    }
    if (flag != 0) {
        if (Sce_flag_test(flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)arg0)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)arg0)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

/* Drops three pieces around the broken object. */
void func_80129550(FallingPart *arg0) {
    u8 *source = (u8 *)arg0;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(source, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*Small_obj1C_mode_tbl[])();

void Small_obj1C_main(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    Small_obj1C_mode_tbl[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    Hit_sphere_add(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_801376E0[];
/* Set up the model matrix, colour and data table. */
void Small_obj1C_init(u8 *actor) {
    s32 unused[4];
    u8 flags = actor[0];
    s32 param = M2C_FIELD(actor, s16 *, 0x3E);

    M2C_FIELD(actor, s16 *, 0x3E) = 0;
    actor[0] = flags | 6;
    M2C_FIELD(actor, s32 *, 0x44) = param;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 10, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_801376E0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj1C_play(void *arg0) {
    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) < 0) {
        M2C_FIELD(arg0, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_80129A24(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void Small_obj1C_mode2(TreasureEvent *event) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (event->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            event->step++;
        }
        break;
    case 1:
        if ((u8)func_80129A24(event)) {
            if (event->contents == 0) {
                func_80063BC8(&event->pos, 2, 0, event->amount);
            } else if (event->contents != 1) {
                if (event->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((event->contents & 0x7F) << 8) | (u8)event->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else if (event->amount != -1) {
                    func_8005C150(1, 0, (u8)event->amount, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        event->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            event->routine = 1;
            event->step = 0;
        }
        break;
    }
}

/* Spawns an effect just above the actor, then removes the actor. */
void Small_obj1C_mode3(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        Small_obj_free(actor);
    }
}

/* Tells whether the treasure event is available: its flag is set and it has not been taken. */
s32 func_80129A24(TreasureEvent *event) {

    if (M2C_FIELD(event, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(event, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)event)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)event)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

void Small_obj1D_main(u8 *work) {
    Small_obj1D_mode_tbl[work[0x8]](work);
}

/* Picks the group of enemies for this area and scene, then spawns every member of it and keeps their slots. Removes itself when there is no group. */
void Small_obj1D_init(void *arg) {
    typedef struct { u8 pad0[0x51]; s8 noGroup; } Game_80129ACC;
    typedef struct { s16 count; u8 pad2[6]; } Group_80129ACC;
    typedef struct {
        u8 flags;
        u8 pad1;
        u8 type;
        u8 kind;
        u8 pad4[4];
        u8 routine;
        u8 pad9[3];
        u8 group;
        u8 member;
        u8 padE[6];
        u8 slots[0xF8];
    } Actor_80129ACC;
    extern Group_80129ACC D_801376EC[];
    extern u8 Shot_pool[];
    extern void *D_80137FC8[];
    Actor_80129ACC *actor = arg;
    Game_80129ACC *game = (Game_80129ACC *)&Game_work;
    Actor_80129ACC *part;
    s16 i;

    switch (*(s8 *)&Game_stage_no) {
    case 5:
        if (*(s8 *)&Game_story_phase == 0) {
            actor->kind = 0;
        } else if (*(s8 *)&Game_story_phase == 1) {
            actor->kind = 1;
        } else if (*(s8 *)&Game_story_phase < 8) {
            actor->kind = 2;
        } else {
            actor->kind = 3;
        }
        break;
    case 6:
        if (*(s8 *)&Game_story_phase == 0) {
            actor->kind = 4;
        } else if (*(s8 *)&Game_story_phase < 6) {
            actor->kind = 5;
        } else if (*(s8 *)&Game_story_phase < 8) {
            actor->kind = 6;
        } else {
            actor->kind = 7;
        }
        break;
    case 8:
        if (*(s8 *)&Game_story_phase < 8) {
            actor->kind = 8;
        } else {
            actor->kind = 9;
        }
        break;
    case 0x19:
        actor->kind = 0xA;
        break;
    default:
        actor->kind = 0xFF;
        break;
    }
    if (game->noGroup) {
        actor->kind = 0xFF;
    }
    if (actor->kind == 0xFF) {
        ((void (*)(void *))Small_obj_free)(actor);
    } else {
        for (i = 0; i < D_801376EC[actor->kind].count; i++) {
            part = ((Actor_80129ACC *(*)(void))Shot_alloc)();
            if (part != 0) {
                part->flags = 5;
                part->type = 4;
                part->group = actor->kind;
                part->member = i;
                ((u8 *)(i + (s32)actor))[0x14] = (u32)((u8 *)part - (u8 *)Shot_pool) / 0x10C;
                D_80137FC8[i] = part;
            }
        }
        actor->routine++;
    }
}

void func_80129DD4();
void func_80129E84(s32 arg0);
void func_8012A778(s32 arg0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj1D_play(s32 arg0) {
    func_80129DD4();
    func_80129E84(arg0);
    func_8012A778(arg0);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("D_801376EC");
extern void *D_80137FC8[];

/* Releases every object of the actor's group, then the actor. */
void Small_obj1D_free(u8 *actor) {
    s16 i;

    for (i = 0; i < groups80129D1C[actor[3]].count; i++) {
        Shot_free(D_80137FC8[i]);
    }
    Small_obj_free(actor);
}

void Small_obj1D_mode3(EVE_WORK *evp) {
}

extern u8 D_80138008[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("D_801376EC");

// Unpack the packed state words of the actor's group into D_80138008.
void func_80129DD4(u8 *actor)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[actor[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(actor + 0x14 + (i >> 2) * 4);
            D_80138008[i] = word;
        } else {
            D_80138008[i] = word >> ((i & 3) << 3);
        }
    }
}

#include "stage_group_body_80129e84.h"
#include "stage_w3_group.h"
extern GroupMember Shot_pool[];
void func_8012A16C(void *arg, void *arg2);
s16 func_8012A3A8();

/* Updates the push flags and hold timers of every member of the actor's group. */
void func_80129E84(s32 arg0) {
    u8 *actor = (u8 *)arg0;
    GroupView80129E84 *member;
    GroupBody80129E84 *body;
    s16 i;
    s16 j;
    s16 moved = 0;

    for (i = 0; i < counts80129DD4[actor[3]].count; i++) {
        member = (GroupView80129E84 *)&Shot_pool[D_80138008[i]];
        member->body.flags &= 0xF9;
        body = &member->body;
        for (j = 0; j < counts80129DD4[actor[3]].count; j++) {
            if (i != j) {
                func_8012A16C(member, &Shot_pool[D_80138008[j]]);
            }
        }
        if (body->flags & 0x20) {
            if ((body->flags & 0x50) == 0x50) {
                if (body->timer > 0) {
                    body->timer--;
                    continue;
                }
                body->flags &= 0xEF;
                body->timer = 0xF;
            }
            for (j = 0; j < counts80129DD4[actor[3]].count; j++) {
                if (i != j) {
                    moved = func_8012A3A8(member, &Shot_pool[D_80138008[j]]);
                    if (!moved) {
                        break;
                    }
                }
            }
            if (moved) {
                if (++body->timer >= 0x10) {
                    body->timer = 0;
                    if (!(body->flags & 0x40)) {
                        body->flags |= 1;
                    }
                    body->flags &= 0xCF;
                }
            } else {
                body->timer = 0;
            }
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 side;
    u8 facing;
    u8 padE;
    u8 flags;
    s16 height;
    u8 pad12[2];
    s16 gap;
} Contact_8012A16C;

typedef struct {
    u8 pad0[9];
    u8 kind;
    u8 padA[0xA];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[0xCC - 0x46];
    Contact_8012A16C contact;
} Actor_8012A16C;

/* Checks whether two walkers share a lane of the 0x200 grid. When the other
   one is ahead and inside the braking distance, notes the gap, takes over its
   speed limit and asks for a stop when the gap is very short. */
void func_8012A16C(void *arg, void *arg2) {
    Actor_8012A16C *actor = arg;
    Actor_8012A16C *other = arg2;
    Contact_8012A16C *mine = &actor->contact;
    Contact_8012A16C *theirs = &other->contact;
    s16 n;
    s16 lane;
    s16 otherLane;
    s16 height;
    s32 diff;
    s32 limit;

    n = actor->contact.facing | (actor->contact.side << 2) | (other->contact.facing << 4) | (other->contact.side << 6);
    if (n & 1) {
        lane = (actor->z >> 9) + 0x40;
        otherLane = (other->z >> 9) + 0x40;
        if (actor->kind == 2 && (n & 0xC) == 8) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0 || (n & 0xF3) == 0xB3 || (n & 0xF3) == 0x91)) {
            otherLane++;
        }
    } else {
        lane = (actor->x >> 9) + 0x40;
        otherLane = (other->x >> 9) + 0x40;
        if (actor->kind == 2 && (n & 0xC) == 0xC) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0x10 || (n & 0xF3) == 0xE2 || (n & 0xF3) == 0xC0)) {
            otherLane++;
        }
    }
    if (lane == otherLane) {
        diff = actor->speed - other->speed;
        limit = (diff * ((diff >> 4) + 6)) >> 4;
        if (actor->speed > 0x100 || actor->speed == 0) {
            limit += 0x600;
        } else {
            limit += 0x400;
        }
        if (n & 1) {
            n = ((n & 3) - 2) * (other->x - actor->x);
        } else {
            n = ((n & 3) - 1) * (other->z - actor->z);
        }
        if (n >= 0 && n < limit && n < mine->gap) {
            do { height = theirs->height; } while (0);
            if (actor->speed > height) {
                mine->height = height;
            }
            mine->flags |= 2;
            if (n < 0x3C0) {
                mine->flags |= 4;
                mine->height = 0;
            }
            do { mine->gap = n; } while (0);
        }
    }
}

s32 func_8012A5E0(s16 *box, s16 side, s16 gap, s16 slack);

typedef struct {
    u8 pad0[3];
    u8 ways;
    u8 pad4[4];
} Step_8012A3A8;

typedef struct {
    Step_8012A3A8 *steps;
    u8 pad4[9];
    u8 side;
    u8 step;
} Work_8012A3A8;

typedef struct {
    u8 pad0[0x14];
    u16 x, y, z;
    u8 pad1A[0xCC - 0x1A];
    Work_8012A3A8 work;
} Actor_8012A3A8;

#define CLEAR_8012A3A8(side, gap, slack) \
    ((s16 (*)(s16 *, s32, s32, s32))func_8012A5E0)(box, side, gap, slack)

/* Says whether the way between the actor and its target is clear. The two
   places are turned into map squares, the actor's own square is moved one
   on when it faces side 3 or 2, and each way the current step allows is
   tested in turn. */
s16 func_8012A3A8(u8 *arg, u8 *arg1) {
    s16 box[4];
    Actor_8012A3A8 *actor = (Actor_8012A3A8 *)arg;
    Actor_8012A3A8 *target = (Actor_8012A3A8 *)arg1;
    Work_8012A3A8 *work = &actor->work;
    s16 side = work->side;
    u8 ways;
    s16 clear;
    s16 squareX, squareZ;

    squareX = ((s16)actor->x >> 9) + 0x40;
    if (side == 3) {
        box[0] = squareX + 1;
    } else {
        box[0] = squareX;
    }
    squareZ = ((s16)actor->z >> 9) + 0x40;
    if (side == 2) {
        box[1] = squareZ + 1;
    } else {
        box[1] = squareZ;
    }
    box[2] = ((s16)target->x >> 9) + 0x40;
    box[3] = ((s16)target->z >> 9) + 0x40;
    ways = work->steps[work->step].ways;
    clear = 1;
    if (ways & 1) {
        if (CLEAR_8012A3A8(side, 1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x10) {
        if (CLEAR_8012A3A8((side + 2) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 2) {
        if (CLEAR_8012A3A8(side, 2, 0x10) == 0) goto blocked;
    }
    if (ways & 0x20) {
        if (CLEAR_8012A3A8((side + 2) & 3, -2, 0x10) == 0) goto blocked;
    }
    if (ways & 4) {
        if (CLEAR_8012A3A8(side, 3, 0x10) == 0) goto blocked;
    }
    if (ways & 0x40) {
        if (CLEAR_8012A3A8((side + 2) & 3, -3, 0x10) == 0) goto blocked;
    }
    if (ways & 8) {
        if (CLEAR_8012A3A8((side + 3) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x80) {
        if (CLEAR_8012A3A8((side + 3) & 3, 0, 6) == 0) {
        blocked:
            clear = 0;
        }
    }
    return clear;
}
#undef CLEAR_8012A3A8

/* Returns 0 when the point on the box's far corner lies on the given side within tolerance. */
s32 func_8012A5E0(s16 *box, s16 side, s16 gap, s16 slack) {
    s16 x = box[0];
    s16 y = box[1];
    s16 px = box[2];
    s16 py = box[3];
    s8 miss = 1;

    switch (side) {
    case 0:
        if (py == y - gap && px >= x - slack && px <= x + 1) {
            miss = 0;
        }
        break;
    case 1:
        if (px == x - gap && py >= y - 1 && py <= y + slack) {
            miss = 0;
        }
        break;
    case 2:
        if (py == y + gap && px >= x - 1 && px <= x + slack) {
            miss = 0;
        }
        break;
    case 3:
        if (px == x + gap && py >= y - slack && py <= y + 1) {
            miss = 0;
        }
        break;
    }
    return miss;
}

#include "stage_w3_group.h"
extern GroupInfo D_801376EC[];
extern GroupMember Shot_pool[];
void func_8012A83C(GroupMember *member);

/* Runs the update for every member of this object's group. */
void func_8012A778(s32 arg0) {
    s16 i;

    for (i = 0; i < D_801376EC[((u8 *)arg0)[3]].count; i++) {
        func_8012A83C(&Shot_pool[D_80138008[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Updates a group member's wait timer and speed from its record flags. */
void func_8012A83C(GroupMember *member) {
    u8 attr = (*(u8 **)(W4BASE + 0xCC))[W4BASE[0xDA] * 8 + 2];
    u8 flags = W4BASE[0xDB];
    u8 group = attr & 0xE0;

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(s16 *)(W4BASE + 0xDC) = 0;
            if (*(s16 *)(W4BASE + 0x44) == 0) {
                if (attr & 0x80) {
                    W4BASE[0xDB] |= 0x60;
                    if (group == 0x80) {
                        *(s16 *)(W4BASE + 0xE8) = 0xF;
                    } else if (group == 0xA0) {
                        *(s16 *)(W4BASE + 0xE8) = 0x1E;
                    } else {
                        *(s16 *)(W4BASE + 0xE8) = 0xF0;
                    }
                } else {
                    W4BASE[0xDB] |= 0x20;
                }
                *(s16 *)(W4BASE + 0x4C) = 0;
            }
        } else if (!(flags & 2)) {
            if (flags & 1) {
                *(s16 *)(W4BASE + 0xDC) = 0x140;
            } else {
                *(s16 *)(W4BASE + 0xDC) = (*(u8 **)(W4BASE + 0xD0))[*(s8 *)(W4BASE + 0xD) * 8 + 2] << 4;
            }
        }
    }
}

extern s32 (*Small_obj1E_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj1E_main(void *arg0) {
    Small_obj1E_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

extern u8 D_80137760[];

/* Set up the effect's matrix and primitive. */
void Small_obj1E_init(u8 *actor) {
    s32 scale[4];

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x400;
    ScaleMatrix(actor + 0x18, scale);
    *(s16 *)(actor + 0x3A) = func_80048EA4(actor + 0x38, 0, 0, actor[1]) - 0xA;
    *(s32 *)(actor + 0x40) = 0x808080;
    *(u8 **)(actor + 0x10) = D_80137760;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x4C) = 0;
    actor[9] = 0;
    actor[8]++;
}

/* Counts down while waiting for the player to take the item, drawing its shadow. */
void Small_obj1E_play(u8 *actor) {
    struct PL_WORK2 *player = &Player_work;

    if (!Sce_flag_test(0x670)) {
        if (*(s8 *)(actor + 0xD)) {
            *(s8 *)(actor + 0xD) = *(s8 *)(actor + 0xD) - 1;
        } else if (*(s8 *)(actor + 0xC) == 0) {
            actor[9] = 0;
            actor[8]++;
            Sce_flag_on(0x670);
            return;
        } else {
            *(s8 *)(actor + 0xC) = *(s8 *)(actor + 0xC) - 1;
            *(s8 *)(actor + 0xD) = 0x3C;
        }
    }
    if (*(u8 **)((u8 *)player + 0x184) == actor) {
        actor[9] = 0xA;
        actor[8]++;
        Sce_flag_on(0x670);
    } else {
        Hit_sphere_add(actor + 0x38, 0x28, 0, 0x8000, actor[1], (s32 *)(actor + 0x48), 0x4000000, 0, 0x80);
    }
}

RODATA_FILE(10);
typedef struct {
    s16 x, y, z, pad;
} Vec_8012AB24;

typedef struct {
    s32 x, y, z;
} View_8012AB24;

typedef struct {
    u8 pad0[0x10];
    View_8012AB24 eye;
    u8 pad1C[0x40 - 0x1C];
    View_8012AB24 target;
} Camera_8012AB24;

typedef struct {
    u8 state;
    u8 pad1[7];
    u8 action, step;
    u8 padA[2];
    s32 speed;
    u8 pad10[0xA7 - 0x10];
    s8 poseEnd;
    u8 padA8[0x448 - 0xA8];
    u8 pose;
} Player_8012AB24;

typedef struct {
    s8 state;
    u8 pad1;
    u8 kind, type;
    u8 pad4[0x38 - 4];
    Vec_8012AB24 spot;
} Effect_8012AB24;

typedef struct {
    u8 state;
    u8 pad1[2];
    u8 kind;
    u8 pad4[5];
    u8 step;
    u8 padA[2];
    s8 timer;
    u8 padD;
    s8 place;
    u8 padF[0x38 - 0xF];
    Vec_8012AB24 spot;
    u8 pad40[4];
    Effect_8012AB24 *blast;
} Actor_8012AB24;

/* The scene script of a breakable object. Steps 0 to 7: hold the player, turn
   the camera to the object, blow it up, record it with a flag and give control
   back. Steps 10 to 15: the same end after the player did it by hand, with a
   message in between. */
void Small_obj1E_mode2(void *arg) {
    extern Camera_8012AB24 D_800BC730;
    extern Vec_8012AB24 D_80137820[];
    extern Vec_8012AB24 D_80137840[][4];
    s32 func_8012AFA0(void);
    Actor_8012AB24 *actor = arg;
    Camera_8012AB24 *camera = &D_800BC730;
    Player_8012AB24 *player = (Player_8012AB24 *)&Player_work;
    Effect_8012AB24 *blast;
    Vec_8012AB24 *spot;

    switch (actor->step) {
    case 0:
        if (func_80042238(player) != 0 && Camera_in_move() == 0) {
            actor->step++;
        }
        break;
    case 1:
        Sce_camera_start(0, 0, 0);
        camera->eye.x = actor->spot.x << 16;
        camera->eye.y = actor->spot.y << 16;
        camera->eye.z = actor->spot.z << 16;
        camera->target.x = D_80137840[actor->kind][actor->place].x << 16;
        camera->target.y = D_80137840[actor->kind][actor->place].y << 16;
        camera->target.z = D_80137840[actor->kind][actor->place].z << 16;
        actor->step++;
        break;
    case 2:
        if (Camera_in_move() == 0) {
            actor->timer = 0x1E;
            actor->step++;
        }
        break;
    case 3:
        actor->timer--;
        if (actor->timer == 0) {
            actor->step++;
        }
        break;
    case 4:
        blast = (Effect_8012AB24 *)Effect_alloc();
        if (blast != NULL) {
            blast->state = 5;
            blast->kind = 0x80;
            blast->type = 0x41;
            blast->spot = actor->spot;
            blast->spot.y = actor->spot.y - 0x32;
            Sound_call(0xA4, 0, 0);
            spot = &actor->spot;
            if (actor->kind == 0) {
                Map_break_hit(func_80048C60((M2C_UNK *)spot) | 0xF0000, 0x2710);
            } else if (actor->kind == 1) {
                Map_break_hit(func_80048C60((M2C_UNK *)spot) | 0xF0000, 0x2710);
                Sce_flag_on(0x671);
            } else if (actor->kind == 2) {
                Map_break_hit(func_80048C60((M2C_UNK *)&D_80137820[actor->place]) | 0xF0000, 0x2710);
                Sce_flag_on(0x672);
            }
            func_8012AFA0();
            actor->blast = blast;
            actor->state &= 0xFD;
            actor->step++;
        }
        break;
    case 5:
        blast = actor->blast;
        if (blast->state == 0) {
            func_80063BC8(&actor->spot, 2, 0, actor->kind != 0 ? 0x41 : 0x3E);
            actor->step++;
        }
        break;
    case 6:
        if (Talk_work[0] == 0) {
            Camera_mode = 1;
            Camera_reset();
            actor->step++;
        }
        break;
    case 10:
        if (func_80042238(player) != 0) {
            player->action = 3;
            player->step = 0;
            player->pose = 0x30;
            player->speed = 0;
            actor->step++;
        }
        break;
    case 11:
        player->pose = 0x34;
        actor->timer = 0x10;
        actor->step++;
        break;
    case 12:
        if (actor->timer != 0) {
            actor->timer--;
        } else {
            actor->state &= 0xFD;
        }
        if (player->poseEnd < 0) {
            actor->step++;
        }
        break;
    case 13:
        func_80063BC8(&actor->spot, 2, 0,
                      Sce_flag_test(0x671) != 0 || Sce_flag_test(0x672) != 0 ? 0x40 : 0x3F);
        actor->step++;
        break;
    case 14:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if (actor->kind == 1) {
                Sce_flag_on(0x671);
            } else if (actor->kind == 2) {
                Sce_flag_on(0x672);
            }
            func_8012AFA0();
            actor->step++;
        }
        break;
    case 7:
    case 15:
        if (Camera_in_move() == 0) {
            func_80042314(player);
            player->state |= 2;
            Small_obj_free(actor);
            Sce_flag_off(0x670);
        }
        break;
    case 20:
        break;
    }
}

extern u8 D_800C1B88;

// Once both story flags are set, plays the matching scene and records it.
s32 func_8012AFA0(void) {
    if (Sce_flag_test(0x671) != 0 && Sce_flag_test(0x672) != 0) {
        if (Sce_flag_test(0x575) == 0 || Sce_flag_test(0x576) == 0) {
            if (Sce_flag_test(0x575) != 0) {
                Sce_karma_add(4);
            } else if (Sce_flag_test(0x576) == 0) {
                Sce_karma_add(5);
            } else {
                Sce_karma_add(4);
            }
            Sce_flag_on(0x205);
            Sce_flag_pick_2E0(0x2E6);
        } else {
            Sce_karma_add(8);
            Sce_flag_pick_2E0(0x2E5);
        }
        Sce_flag_off(0x7E0);
        Sce_flag_off(0x236);
        Sce_flag_on(0x206);
        D_800C1B88 = 1;
        return 1;
    }
    return 0;
}

void Small_obj23_main(u8 *work) {
    Small_obj23_mode_tbl[work[0x8]](work);
}

extern u8 D_801378B0[];
// Sets up the part: flags, rotation matrix, colour and table, then runs its first step.
void Small_obj23_init(u8 *part) {
    s32 unused[4];

    part[0] |= 6;
    Obj_model_set((s32)part, (s32)(part + 3));
    *(s32 *)(part + 0x18) = 0x1000;
    *(s32 *)(part + 0x1C) = 0;
    *(s32 *)(part + 0x20) = 0x1000;
    *(s32 *)(part + 0x24) = 0;
    *(s32 *)(part + 0x28) = 0x1000;
    *(s32 *)(part + 0x2C) = 0;
    *(s32 *)(part + 0x30) = 0;
    *(s32 *)(part + 0x34) = 0;
    RotMatrixY(*(s8 *)(part + 0xF) << 10, part + 0x18);
    func_8012B44C(part);
    *(s32 *)(part + 0x40) = 0x808080;
    *(u8 **)(part + 0x10) = D_801378B0;
    *(s32 *)(part + 0x48) = 0;
    *(s32 *)(part + 0x4C) = 0;
    part[9] = 0;
    part[0xA] = 0;
    part[8]++;
}

void func_8012B44C();

/* Drops a spinning piece until it lands on the floor. */
void Small_obj23_play(u8 *actor) {
    s16 height;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    switch (actor[9]) {
    case 0:
        *(s32 *)(actor + 0x4C) = 0x400000;
        *(s32 *)(actor + 0x48) = *(s16 *)(actor + 0x3A) << 16;
        actor[9]++;
    case 1:
        height = func_8004920C(actor + 0x38) - 0x14;
        *(s32 *)(actor + 0x48) -= *(s32 *)(actor + 0x4C);
        *(s32 *)(actor + 0x4C) += -0x40000;
        *(u16 *)(actor + 0x3A) = *(u16 *)(actor + 0x4A);
        if (height < *(s16 *)(actor + 0x3A)) {
            func_8007BAC8(0x400, actor + 0x18);
            *(u16 *)(actor + 0x3A) = height;
            actor[0xA] = 0;
            actor[8]++;
        } else {
            func_8007BAC8(actor[0xA] << 4, actor + 0x18);
            RotMatrixY(actor[0xA] << 4, actor + 0x18);
            actor[0xA] += 0xD;
        }
        break;
    }
    func_8012B44C(actor);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj23_mode2(void *arg0) {
    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    Hit_sphere_add(arg0 + 0x38, 0x28, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0x48, 0x04000000, 0, 0x80);
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

RODATA_FILE(11);
/* Holds the player, plays a pose and a sound, sets flag 0x546 and releases the player when the text is over. */
void Small_obj23_mode3(void *arg) {
    typedef struct {
        u8 flags;
        u8 pad1[0x9 - 0x1];
        u8 step, timer;
        u8 padB[0x38 - 0xB];
        s16 sound[4];
    } Actor_8012B314;
    typedef struct {
        u8 pad0[0x8];
        u8 mode, phase;
        u8 padA[0xC - 0xA];
        s32 xC;
        u8 pad10[0xA7 - 0x10];
        s8 animCode;
        u8 padA8[0x448 - 0xA8];
        u8 action;
    } Player_8012B314;
    Actor_8012B314 *actor = arg;
    Player_8012B314 *player = (Player_8012B314 *)&Player_work;

    switch (actor->step) {
    case 0:
        if (func_80042238(player)) {
            player->mode = 3;
            player->phase = 0;
            player->xC = 0;
            actor->timer = 0;
            actor->step++;
        }
        break;
    case 1:
        player->action = 0x34;
        actor->timer = 0;
        actor->step++;
        break;
    case 2:
        if (actor->timer > 0x10) {
            actor->timer = 0;
            actor->flags &= 0xFD;
            actor->step++;
        } else {
            actor->timer++;
        }
        break;
    case 3:
        if (player->animCode < 0) {
            func_80063BC8(actor->sound, 2, 0, 0x45);
            Sce_flag_on(0x546);
            actor->step++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            Small_obj_free(actor);
        }
        break;
    }
}

/* Shrinks the matrix at 0x18 to an eighth. */
void func_8012B44C(u8 *part) {
    s32 scale[4];

    scale[0] = scale[1] = scale[2] = 0x200;
    scale[3] = 0;
    ScaleMatrix(part + 0x18, scale);
}

/* Spawns a piece at the given position, taking the owner's variant. */
void func_8012B484(u8 *owner, s32 x, s32 z, u8 kind, u8 still, u8 index) {
    u8 *effect = (u8 *)Shot_alloc();

    if (effect != NULL) {
        effect[0] = 1;
        effect[2] = 0x1F;
        *(s16 *)(effect + 0x16) = -1;
        effect[3] = kind;
        effect[0xC] = 0;
        *(s16 *)(effect + 0x14) = x;
        *(s16 *)(effect + 0x18) = z;
        if (kind < 4 && still == 0) {
            *(s16 *)(effect + 0x56) = 0x400;
        } else {
            *(s16 *)(effect + 0x56) = 0;
        }
        effect[0xE] = owner[1];
        effect[0xF] = index;
    }
}

#include "stage_w7_8012b544.h"

extern SpotSet8012B544 D_801379E4[];
extern PointSet8012B544 D_801379E8[];

/* Spawns the objects listed for the actor's room layout. */
void func_8012B544(u8 *actor)
{
    Spot8012B544 *spot;
    Point8012B544 *point;
    s32 i;

    i = 0;
    for (spot = D_801379E4[*(s8 *)(actor + 0xF)].spots; spot->x != 0; spot++) {
        if (spot->still == 0) {
            func_8012B484(actor, spot->x, spot->z, spot->kind, 0, i);
        } else {
            func_8012B484(actor, spot->x, spot->z, spot->kind, spot->still, i);
        }
        i++;
    }
    for (point = D_801379E8[*(s8 *)(actor + 0xF)].points; point->x != 0; point++) {
        func_8012B484(actor, point->x, point->z, 4, 0, 0);
    }
}

typedef struct { s16 x, z, turn; u8 pad6[0x2E]; } Cam8012B680;
typedef struct { s32 x, y, z, pad; s16 px, py, pz, pad2; s16 rx, ry, rz, pad3; s8 done; } View8012B680;
#define VIEW_8012B680 ((View8012B680 *)&Player_place_x_fixed)
extern Cam8012B680 D_80137A10[];

/* Places the camera at the spot the actor names and turns it to face its way. */
void func_8012B680(u8 *actor) {
    Player_mode = 3;
    Player_action = 1;
    Player_status_flag |= 0x10;
    VIEW_8012B680->px = D_80137A10[*(s8 *)(actor + 0xF)].x;
    VIEW_8012B680->py = -1;
    VIEW_8012B680->pz = D_80137A10[*(s8 *)(actor + 0xF)].z;
    VIEW_8012B680->x = VIEW_8012B680->px << 16;
    VIEW_8012B680->y = VIEW_8012B680->py << 16;
    VIEW_8012B680->z = VIEW_8012B680->pz << 16;
    VIEW_8012B680->rx = 0;
    VIEW_8012B680->ry = D_80137A10[*(s8 *)(actor + 0xF)].turn;
    VIEW_8012B680->rz = 0;
    VIEW_8012B680->done = 0;
}
#undef VIEW_8012B680

#include "stage_course_player_8012b788.h"

/* Finds the course gate the player has just crossed: 0 for none, 1 for one out
 * of turn, 2 for the last one and 3 for the next one in turn. A gate lies along
 * x when still is 0 and along z otherwise, and kind sets its width. */
u8 func_8012B788(u8 *actor) {
    s32 passed = 0;
    CoursePlayer8012B788 *player = (CoursePlayer8012B788 *)&Player_work;
    Spot8012B544 *gate = D_801379E4[*(s8 *)(actor + 0xF)].spots;
    s16 *pos = (s16 *)(actor + 0x14);
    s16 line;
    s32 width;

    for (;; passed++, gate++) {
        line = gate->x;
        if (line == 0) {
            return 0;
        }
        width = gate->kind + 1;
        if (gate->still == 0) {
            s32 mid = (player->z + player->prevZ) >> 1;

            if (gate->z + width * 64 < mid || mid < gate->z - width * 64) {
                continue;
            }
            {
                s16 before = line - player->prevX;
                s16 now = line - pos[0];

                if (before * now < 0) {
                    break;
                }
                if (before == 0) {
                    break;
                }
            }
        } else {
            s32 mid = (player->x + player->prevX) >> 1;

            if (line + width * 64 < mid || mid < line - width * 64) {
                continue;
            }
            {
                s16 before = gate->z - player->prevZ;
                s16 now = gate->z - pos[2];

                if (before * now < 0) {
                    break;
                }
                if (before == 0) {
                    break;
                }
            }
        }
    }
    if (passed != *(s8 *)(actor + 0xC)) {
        return 1;
    }
    actor[0xC]++;
    if (gate[1].x == 0) {
        return 2;
    }
    return 3;
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012B8FC(void *arg0) {
    Sound_call(0x1D, 1, 0);
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xE) = (s8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
}

typedef struct { s32 state; u8 pad4[0x2C]; } Slot_8012B948;
typedef struct { s32 limit; s32 score[3]; s32 bonus; s32 pad14[8]; } Rank_8012B948;
extern Slot_8012B948 D_800C1BA0[];
extern Rank_8012B948 D_801379F8[];
void func_8005C224(s32);

/* Awards the score for this slot, with a time bonus on the last stage. */
void func_8012B948(u8 *actor) {
    s32 index = *(s8 *)(actor + 0xF);
    s32 state = D_800C1BA0[index].state;
    u32 left;
    s32 unused[2];

    if (state == 3) {
        left = (u32)(D_801379F8[index].limit - (*(s32 *)(actor + 0x48) & ~3)) / 15;
        func_8005C224(D_801379F8[index].bonus + left * left);
    } else {
        func_8005C224(D_801379F8[index].score[state]);
    }
}

#include "stage_w11_record.h"
extern Record_8012BA14 D_800C1B94[];

/* Inserts the run's time into the three best times of its course; returns the rank. */
u8 func_8012BA14(u8 *run) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++) {
        if (*(u32 *)(run + 0x48) <= D_800C1B94[*(s8 *)(run + 0xF) * 3 + i].time) {
            for (j = 2; j > i; j--) {
                D_800C1B94[*(s8 *)(run + 0xF) * 3 + j].time = D_800C1B94[*(s8 *)(run + 0xF) * 3 + j - 1].time;
                for (k = 0; k < 4; k++) {
                    D_800C1B94[*(s8 *)(run + 0xF) * 3 + j].name[k] = D_800C1B94[*(s8 *)(run + 0xF) * 3 + j - 1].name[k];
                }
            }
            D_800C1B94[*(s8 *)(run + 0xF) * 3 + i].time = *(u32 *)(run + 0x48);
            return i;
        }
    }
    return 3;
}

extern s32 Small_obj_live_bits;
extern u8 D_800BF118[];

/* Release the flagged objects of the listed kinds. */
void func_8012BB3C(void) {
    s32 mask = Small_obj_live_bits;
    u8 *object = D_800BF118;
    s32 i;

    for (i = 0; i < 0x20; i++, object += 0x50) {
        if ((mask << i) < 0) {
            switch (object[2]) {
            case 0xE:
            case 0x18:
            case 0x19:
            case 0x21:
                ((void (*)(u8 *))func_80052528)(object);
                Small_obj_free(object);
                break;
            }
        }
    }
}

/* Runs the actor's message sequence, then moves on. */
void Small_obj32_init(u8 *actor) {
    switch (actor[9]) {
    case 0:
        Sound_fade_request(0x10);
        Sce_flag_on(0x7E0);
        func_8012BB3C();
        actor[9]++;
        break;
    case 1:
        if (func_80042238(&Player_work)) {
            actor[9]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            D_800AD146 = 0x50;
            Sound_call(0x1D, 1, 0);
            MojiTaskExec2(0, 0x2F);
            actor[9]++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            actor[0xE] = 0;
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}

RODATA_FILE(12);
typedef struct { u8 message; u8 course[4]; } Menu_8012BD2C;

/* Runs the course menu: ask, load the chosen course, show its record, then start it. */
void Small_obj32_act0(u8 *actor) {
#define TALKING 0x8000000
    extern Menu_8012BD2C D_801378BC[];
    M2C_UNK Cd_xa_play(M2C_UNK);

    switch (actor[0xA]) {
    case 0:
        MojiTaskExec2(0, D_801378BC[(s8)actor[0xE]].message);
        actor[0xA]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & TALKING)) {
            u8 course = D_801378BC[(s8)actor[0xE]].course[*(s32 *)Moji_flag & 0xFF];

            if (course == 0xFF) {
                actor[9] = 0;
                actor[0xA] = 0;
                actor[8]++;
            } else {
                actor[0xF] = course;
                Screen_fade_start(9);
                actor[0xA]++;
            }
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x18, 0x80);
            func_8012B680(actor);
            actor[0xA]++;
        }
        break;
    case 3:
        Screen_fade_start(1);
        func_8012B544(actor);
        actor[0xC] = 0;
        *(s32 *)(actor + 0x48) = 0;
        actor[0xD] = 0;
        actor[0xA]++;
        break;
    case 4:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            s32 course;
            s32 message;

            course = (s8)actor[0xF];
            message = D_800C1BA0[course].state + 0x4E;
            MojiTaskExec2(0, course * 4 + message);
            Sound_fade_request(0x10);
            actor[0xA]++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & TALKING) && Sound_fade_bits == 0) {
            s32 course;
            s32 message;

            func_80042314(&Player_work);
            MojiTaskExec2(2, 0x39);
            course = (s8)actor[0xF];
            message = D_800C1BA0[course].state + 0x64;
            MojiTaskExec2(3, course * 4 + message);
            Cd_xa_play(0x2001000D);
            actor[0xA] = 0;
            actor[9]++;
        }
        break;
    }
#undef TALKING
}

extern u8 D_80138018;
#include "stage_limits_8012bf74.h"
extern Limits8012BF74 D_801379EC[];
u8 func_8012B788(u8 *run);
void func_80053AA4(s32);

// Runs the countdown and the step-by-step result of one slot.
void Small_obj32_act1(u8 *actor) {
    if (*(s8 *)(actor + 0xD) == 0) {
        *(s32 *)(actor + 0x48) += 1;
    } else {
        if (*(s8 *)(actor + 0xD) % 7 == 0) {
            Sound_call2(0x169, (s16 *)&Player_pos);
        }
        actor[0xD]--;
    }
    switch (func_8012B788(actor)) {
    case 1:
        actor[0xA] = 0;
        actor[9]++;
        break;
    case 2:
        Sound_call2(0x16A, (s16 *)&Player_pos);
        D_80138018 = func_8012BA14(actor);
        actor[9]++;
        if (D_80138018 != 0) {
            if (D_800C1BA0[*(s8 *)(actor + 0xF)].state == 3 && Sce_flag_test(*(s8 *)(actor + 0xF) + 0x201) == 0) {
                actor[0xA] = 3;
            } else {
                actor[0xA] = 2;
            }
        } else {
            if (D_800C1BA0[*(s8 *)(actor + 0xF)].state == 3 && Sce_flag_test(*(s8 *)(actor + 0xF) + 0x201) == 0) {
                actor[0xA] = 5;
            } else {
                actor[0xA] = 4;
            }
        }
        break;
    case 3:
        Sound_call2(0x167, (s16 *)&Player_pos);
    case 0:
        if (*(u32 *)(actor + 0x48) >= D_801379EC[*(s8 *)(actor + 0xF)].limit[D_800C1BA0[*(s8 *)(actor + 0xF)].state]) {
            actor[0xA] = 1;
            actor[9]++;
        }
        break;
    }
    if (actor[9] == 2) {
        func_80053AA4(2);
        func_80053AA4(3);
        Sound_fade_request(0x40);
    }
}

s32 Sound_seq_playing_check(s32);

/* Waits for the player, shows the message, then continues once it is closed. */
void func_8012C1F4(u8 *work) {
    switch (work[0xB]) {
    case 0:
        if (func_80042238(&Player_work)) {
            MojiTaskExec2(0, 0x32);
            work[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000) && !Sound_seq_playing_check(0)) {
            func_8012B8FC(work);
        }
        break;
    }
}

/* Waits for the player, shows the message, then continues once it is closed. */
void func_8012C29C(u8 *work) {
    switch (work[0xB]) {
    case 0:
        if (func_80042238(&Player_work)) {
            MojiTaskExec2(0, 0x34);
            work[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000) && !Sound_seq_playing_check(0)) {
            func_8012B8FC(work);
        }
        break;
    }
}

void func_8005C24C(s32);
// Runs the talk sequence of the object: greet, show messages, then finish.
void func_8012C344(u8 *actor) {
    switch (actor[0xB]) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_8012B948(actor);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x35);
            if ((u32)D_800C1BA0[*(s8 *)(actor + 0xF)].state < 3) {
                D_800C1BA0[*(s8 *)(actor + 0xF)].state++;
            }
            actor[0xB]++;
        }
        break;
    case 1:
        if (D_80138018 < 3) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                func_8005C24C(*(s8 *)(actor + 0xF) * 3 + D_80138018);
                MojiTaskExec2(0, 2);
                actor[0xB]++;
            }
        } else {
            actor[0xB] = 3;
        }
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, *(s8 *)(actor + 0xF) + 3);
            actor[0xB]++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if (Sound_seq_playing_check(0) == 0) {
                func_8012B8FC(actor);
            }
        }
        break;
    }
}

#include "stage_w6_item.h"
extern W6Item8012C830 D_80137A0C[];
void func_8005C218(u8);

/* Walks the player through a pickup: flag, two messages, then removal. */
void func_8012C4F4(u8 *actor) {
    switch (actor[0xB]) {
    case 0:
        if (func_80042238(&Player_work)) {
            Sce_flag_on(*(s8 *)(actor + 0xF) + 0x201);
            func_8005C218(D_80137A0C[*(s8 *)(actor + 0xF)].sound);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x36);
            actor[0xB]++;
        }
        break;
    case 1:
        if (D_80138018 < 3) {
            if (!(*(u32 *)Moji_flag & 0x8000000)) {
                func_8005C24C(*(s8 *)(actor + 0xF) * 3 + D_80138018);
                MojiTaskExec2(0, 2);
                actor[0xB]++;
            }
        } else {
            actor[0xB] = 3;
        }
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, *(s8 *)(actor + 0xF) + 3);
            actor[0xB]++;
        }
        break;
    case 3:
        if (!(*(u32 *)Moji_flag & 0x8000000) && !Sound_seq_playing_check(0)) {
            Sce_flag_on(*(s8 *)(actor + 0xF) + 0x201);
            func_8012B8FC(actor);
        }
        break;
    }
}

/* Runs the pick-up message sequence of the thing named by byte 0xF. */
void func_8012C6A0(u8 *actor) {
    switch (actor[0xB]) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_8012B948(actor);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x37);
            if ((u32)D_800C1BA0[*(s8 *)(actor + 0xF)].state < 3) {
                D_800C1BA0[*(s8 *)(actor + 0xF)].state++;
            }
            actor[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            func_8005C24C(*(s8 *)(actor + 0xF) * 3 + D_80138018);
            MojiTaskExec2(0, 2);
            actor[0xB]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, *(s8 *)(actor + 0xF) + 3);
            actor[0xB]++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            if (Sound_seq_playing_check(0) == 0) {
                func_8012B8FC(actor);
            }
        }
        break;
    }
}

/* Gives the pickup, shows its messages and then closes. */
void func_8012C830(u8 *actor) {
    switch (actor[0xB]) {
    case 0:
        if (func_80042238(&Player_work)) {
            Sce_flag_on((s8)actor[0xF] + 0x201);
            func_8005C218(D_80137A0C[(s8)actor[0xF]].sound);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x4D);
            actor[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            func_8005C24C((s8)actor[0xF] * 3 + D_80138018);
            MojiTaskExec2(0, 2);
            actor[0xB]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, (s8)actor[0xF] + 3);
            actor[0xB]++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            if (Sound_seq_playing_check(0) == 0) {
                func_8012B8FC(actor);
            }
        }
        break;
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Small_obj32_act2(u8 *work) {
    D_80137A80[work[0xa]](work);
}

M2C_UNK func_8005C230(s32);
extern s32 (*Small_obj32_act_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj32_play(void *arg0) {
    Small_obj32_act_tbl[M2C_FIELD(arg0, u8 *, 9)]();
    func_8005C230(M2C_FIELD(arg0, s32 *, 0x48));
}

/* Shows a message, then moves the camera and closes the event. */
void Small_obj32_mode2(u8 *actor)
{
    switch (actor[9]) {
    case 0:
        MojiTaskExec2(0, 0x38);
        actor[9]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Area_change_state = 1;
            Area_change_stage_no = 8;
            Area_change_area_no = 2;
            Area_change_pos = 0x35F;
            Area_change_pos_y = -0x41;
            Area_change_pos_z = 0x160;
            Area_change_heading = 0xC00;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xA;
            Area_change_fade_in = 2;
            actor[9]++;
        }
        break;
    case 2:
        if (Area_change_state == 2) {
            Area_change_state++;
            D_800AD146 = 0x7F;
            Sce_flag_off(0x7E0);
            Sce_flag_off(0x200);
            D_800C1B88 = 1;
            func_80042314(&Player_work);
            Small_obj_free(actor);
        }
        break;
    }
}

/* Runs the current step, then follows the camera position. */
#include "stage_vec_8012cba8.h"
extern Vec8012CBA8 D_800B51DC;
extern void (*Small_obj32_mode_tbl[])(u8 *);

void Small_obj32_main(u8 *actor) {
    Small_obj32_mode_tbl[actor[8]](actor);
    *(Vec8012CBA8 *)(actor + 0x14) = D_800B51DC;
}

extern void (*D_80137AC0[])();
extern void (*D_80137AB0[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80137AB0[work[3]];
    } else {
        handler = D_80137AC0[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_8012CC84(u8 *actor) {
    u8 *puff;

    if (actor[9] < 7) {
        if (!(actor[9] & 3)) {
            puff = Effect_alloc();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = actor[2];
                puff[3] = actor[3];
                puff[0xC] = actor[0xC];
                puff[0xD] = 1;
                puff[0xE] = 8;
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(actor, u16 *, 0x20);
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(actor, u16 *, 0x1C);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(actor, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        actor[9] += rand() & 1;
    } else {
        Effect_free(actor);
    }
}

s32 Effect_free(void *);

/* Drift a smoke puff upward while it fades, then free it. */
void func_8012CD7C(u8 *work) {
    if ((s8)work[0xE] > 0) {
        if ((s8)work[0xE] % 3 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        M2C_FIELD(work, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(work, u16 *, 0x20) += rand() & 1;
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x24) += 1;
        }
        M2C_FIELD(work, s32 *, 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        Effect_free(work);
    }
}

/* Emits a jittered spark every sixteenth frame, then frees the emitter. */
void func_8012CEB8(u8 *emitter) {
    u8 *spark;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            spark = Effect_alloc();
            if (spark != NULL) {
                spark[0] = 3;
                spark[2] = emitter[2];
                spark[3] = emitter[3];
                spark[0xC] = emitter[0xC];
                spark[0xD] = 1;
                spark[0xE] = 0x10;
                *(s16 *)(spark + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(spark + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(spark + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(spark + 0x14) = 0x3D48004E;
                *(s32 *)(spark + 0x18) = 0x2E404040;
                spark[0x22] = 0x20;
                spark[0x23] = 0;
                *(s16 *)(spark + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

/* Drifts a fading puff: every sixth frame it gets a step more transparent, its
   position jitters by a random unit, it rises, and it is removed at the end
   of its countdown. */
void func_8012CFDC(void *arg) {
#define work ((u8 *)arg)

    if (*(s8 *)&work[0xE] > 0) {
        if (*(s8 *)&work[0xE] % 6 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        *(u16 *)(work + 0x1C) += ((s32 (*)(void))rand)() & 1;
        *(u16 *)(work + 0x20) += ((s32 (*)(void))rand)() & 1;
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 2) - (((s32 (*)(void))rand)() & 1);
        } else {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 1) - (((s32 (*)(void))rand)() & 1);
        }
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x24) += 1;
        }
        *(s32 *)(work + 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        ((void (*)(void *))Effect_free)(work);
    }
}
#undef work

/* Emits drifting smoke puffs while the actor is in its burning state. */
void func_8012D11C(u8 *work) {
    u8 *puff;

    if (*(s8 *)(work + 0xF) == 1) {
        if (!(work[9] & 7)) {
            puff = Effect_alloc();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = work[2];
                puff[3] = work[3];
                puff[0xC] = work[0xC];
                puff[0xD] = 1;
                puff[0xE] = 0x40 - (rand() & 0xF);
                puff[0xF] = work[0xF];
                *(u16 *)(puff + 0x1C) = *(u16 *)(work + 0x1C) - (rand() & 0x7F);
                *(u16 *)(puff + 0x20) = *(u16 *)(work + 0x20) - (rand() & 0x7F);
                *(u16 *)(puff + 0x1E) = *(u16 *)(work + 0x1E);
                *(s32 *)(puff + 0x14) = 0x3D48004E;
                *(s32 *)(puff + 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                *(s16 *)(puff + 0x24) = (rand() & 0x3F) + 0xDC;
            }
        }
        work[9] += rand() & 3;
    }
}

/* Drift and fade the puff until its timer runs out. */
void func_8012D244(u8 *actor) {
    s32 r;
    u16 y;

    if (M2C_FIELD(actor, s8 *, 0xE) > 0) {
        M2C_FIELD(actor, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(actor, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(actor, u16 *, 0x1E) - 0xA;
        M2C_FIELD(actor, u16 *, 0x1E) = y - r;
        actor[0xE]--;
        M2C_FIELD(actor, u16 *, 0x24) += 2;
        M2C_FIELD(actor, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        Effect_free(actor);
    }
}

/* Shed a smoke puff every fourth tick for a while, then free the emitter. */
void func_8012D2F4(u8 *work) {
    u8 *puff;

    if (work[9] < 7) {
        if (!(work[9] & 3)) {
            puff = (u8 *)Effect_alloc();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = work[2];
                puff[3] = work[3];
                puff[0xC] = work[0xC];
                puff[0xD] = 1;
                puff[0xE] = work[0xE] - (rand() & 0xF);
                puff[0xF] = work[0xF];
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        work[9] += rand() & 1;
    } else {
        Effect_free(work);
    }
}

#include "stage_fading_spark.h"

/* Drifts and fades the spark until its life runs out. */
void func_8012D420(FadingSpark *spark) {
    if (spark->life > 0) {
        spark->x -= rand() & 3;
        spark->z -= rand() & 3;
        spark->y -= spark->speed + (rand() & 3);
        spark->life--;
        spark->size += 2;
        spark->color += 0xFFFEFEFF;
    } else {
        Effect_free(spark);
    }
}

void Eve_work04_main(u8 *work) {
    Eve_work04_mode_tbl[work[0x8]](work);
}

extern u16 Palette_buf[];
extern PaletteStep *D_80137C88[];

/* Starts the palette animation chosen by the actor kind. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80137C88[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (func_8012D810(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_8012D810(PaletteAnim *anim);
void func_8012D61C(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_8012D810 reports the
 * end, closes the work. The per-frame update runs either way. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8012D810(work)) {
        Close_EVE_WORK(work);
    }
    func_8012D61C((PaletteAnim *)work);
}

extern PaletteTarget D_80137CF4[];

void func_8012D61C(PaletteAnim *anim) {
    s32 first = D_80137CF4[anim->kind].first;
    u16 blend = D_80137CF4[anim->kind].blend;
    s32 count = D_80137CF4[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8012D810(PaletteAnim *anim) {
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

