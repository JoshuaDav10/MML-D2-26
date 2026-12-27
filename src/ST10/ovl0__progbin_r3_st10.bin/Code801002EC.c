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
#include "auto_draft.h"

/* ST10 ovl0 (== ST10B, sha1-verified over the whole code chunk).
 * Whole text is one C segment. The initial 42 matches were solved in
 * ST03/ST0C and are byte-identical here; each was re-verified against
 * ST10's own assembly before landing.
 */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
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
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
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
    u8      x34B;                /* 0x34B subtask counter / handler index */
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
typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;
typedef struct SWEEP_WORK {
    u8  pad0[0x9];
    u8  x9;                      /* 0x009 routine */
    u8  padA[0xC - 0xA];
    s16 xC;                      /* 0x00C */
    u8  padE[0x22 - 0xE];
    u8  x22;                     /* 0x022 */
    u8  pad23[0x38 - 0x23];
    s16 x38;                     /* 0x038 */
    s16 x3A;                     /* 0x03A */
} SWEEP_WORK;
typedef struct LATCH_WORK {
    u8  pad0[0xD];
    s8  xD;                      /* 0x00D pending-next-routine */
    u8  padE[0x168 - 0xE];
    u8  x168;
    u8  x169;
    u8  pad16A[0x448 - 0x16A];
    u8  x448;                    /* 0x448 requested action */
} LATCH_WORK;
typedef struct FLAG_WORK {
    u8  pad0[0xFF];
    s8  xFF;
    u8  pad100[0x103 - 0x100];
    s8  x103;
    u8  pad104[0x107 - 0x104];
    s8  x107;
} FLAG_WORK;

void func_80103AB0(s32 idx);
void func_80101B70(void);
void Sce_flag_on(s32 id);
u8  *Actor_alloc(void);
void Sce_actor_spawn_unslotted(u8 *p);
extern u8 D_801151DC[];

/* Byte-indexed handlers receive the same work pointer as the dispatcher. */
extern void (*Scene1D_step_tbl[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*Npc_stand_step_tbl[])(WORK *);
extern void (*Npc_patrol_step_tbl[])(WORK *);
extern void (*Npc_circuit_step_tbl[])(WORK *);
extern void (*Npc_wander_step_tbl[])(WORK *);
extern void (*Npc_talk_step_tbl[])(ACTOR_WORK *);
extern void (*Npc_talk2_step_tbl[])(ACTOR_WORK *);
extern void (*Npc_talk_side_step_tbl[])(ACTOR_WORK *);
extern void (*Npc_talk_save_step_tbl[])(ACTOR_WORK *);
extern void (*Npc_talk_anim8_step_tbl[])(ACTOR_WORK *);
extern void (*Actor09_r4_mode_tbl[])(u8 *);

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);
void Actor_free(void);
s16  Angle_turn_step(s16 target, s16 current, s16 step);
extern PL_WORK2 Player_work;
extern GAME_WORK2 Game_work;
extern s8 Talk_work[];
s32  Camera_in_move(void);
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);
extern void (*D_80117104[])(void);
extern void (*D_80117140[])(void);
extern void (*D_80117460[])(void);
extern void (*D_8011734C[])(void);
extern void (*D_801170E0[])(void);
extern void (*D_801171D8[])(void);
void Shot_free(void);
void Effect_free(void);
extern s32  rand(void);
extern void Obj_anim_step_pose(ENEMY_WORK *);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  Sce_flag_test(s32);
extern void *Obj_map_hit_check(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);
extern void (*D_8010D414[])(void);
extern void (*D_8010D444[])(void);
extern void (*D_8010D494[])(void);
extern void (*D_8010D530[])(void);
extern void (*D_8010D58C[])(void);
void Sce_event_start(s32);
extern void (*D_8010D608[])(void);
extern void (*D_8010D640[])(void);
extern void (*D_8010D62C[])(void);
extern void (*D_8010D82C[])(void);
extern void (*D_8010D614[])(void);
extern void (*D_8010D808[])(void);
extern void (*D_8010D81C[])(void);
extern void (*D_8010D5F8[])(void);
extern void (*D_8010D6FC[])(void);
void Sce_actor_spawn_table(SCE_TBL *st);
extern SCE_TBL D_8010CB40;
extern SCE_TBL D_8010CB48;
extern SCE_TBL D_8011005C;
extern SCE_TBL D_80110084;
extern SCE_TBL D_80110054;
extern SCE_TBL D_80110064;
extern SCE_TBL D_8011008C;
extern SCE_TBL D_8011006C;
extern SCE_TBL D_80110074;
extern SCE_TBL D_8011007C;
void Map_block_life_clear(s32 id);
extern u8 Game_stage_no;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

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

void Bg_init();
void Obj_list_create();
void Area_look_load();
void Map_block_model_set();
void Area_map_set();
void St10_exit_locks_set();
s32 Map_cell_get();
extern s8 Game_area_no;
extern u16 D_800C1B72;

typedef struct { u8 x, y, w, h; s32 image; } AreaPicture_80100354;

typedef struct {
    u8 u0, v0, u1, v1;
    s16 width, height;
    s32 image, address, palette;
} PictureScratch_80100354;

typedef struct { s16 v[12]; } AreaDoor_80100354;

typedef struct {
    u8 pad0[0x44E];
    s8 inTown;
} Player_80100354;

/* Sets up the area: background, map grid, objects and block looks, then the exit locks. Once
 * 11 stage loads are counted it sets story flag 0x21B (with 0x21A) and 0x218 (with 0x217). In area 0 flag 0x21B,
 * or else 0x218, replaces a door record and a map block's model. */
void Stage_area_enter(void) {
    extern s32 D_8010F394[], D_8010F58C[], D_8010F754[], D_8010F8F4[];
    extern AreaDoor_80100354 D_8010F5D4, D_8010F5EC, D_8010F604;
    extern u8 D_8010F76C[][0x28], D_8010F85C[][8], D_8010F90C[];
    extern AreaPicture_80100354 Map_area_grids[];
    PictureScratch_80100354 *scratch = (PictureScratch_80100354 *)0x1F800040;
    Player_80100354 *player;
    s8 *areaPtr = &Game_area_no;
    s32 areaNo, objList, posFromList, listNo;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    ((void (*)(s32))Bg_init)(D_8010F394[*areaPtr]);
    areaNo = *areaPtr;
    width = Map_area_grids[areaNo].w;
    scratch->width = width;
    height = Map_area_grids[areaNo].h;
    scratch->height = height;
    u = Map_area_grids[areaNo].x;
    scratch->u0 = u;
    v = Map_area_grids[areaNo].y;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[areaNo].image;
    scratch->address = address;
    scratch->image = image;
    player = (Player_80100354 *)&Player_work;
    if (Sce_flag_test(0x21B) == 0 && Sce_flag_test(0x21A) != 0 && *(u16 *)&D_800C1B72 >= 11) {
        Sce_flag_on(0x21B);
    }
    if (Sce_flag_test(0x218) == 0 && Sce_flag_test(0x217) != 0 && *(u16 *)&D_800C1B72 >= 11) {
        Sce_flag_on(0x218);
    }
    if (Game_area_no == 0) {
        if (Sce_flag_test(0x21B) != 0) {
            D_8010F5D4 = D_8010F604;
            ((void (*)(s32, s32))Map_block_model_set)(((s32 (*)(void *))Map_cell_get)(D_8010F90C), 0x180300);
        } else if (Sce_flag_test(0x218) != 0) {
            D_8010F5D4 = D_8010F5EC;
            ((void (*)(s32, s32))Map_block_model_set)(((s32 (*)(void *))Map_cell_get)(D_8010F90C), 0x180200);
        }
        player->inTown = 1;
    } else {
        player->inTown = 0;
    }
    areaPtr = &Game_area_no;
    posFromList = *(s8 *)&Area_change_pos_from_list;
    listNo = *areaPtr;
    objList = D_8010F58C[listNo];
    *(s32 *)0x1F800050 = D_8010F754[listNo];
    ((void (*)(s32, s32))Obj_list_create)(objList, posFromList);
    ((void (*)(void *, void *))Area_look_load)(D_8010F85C[D_8010F8F4[*areaPtr]], D_8010F76C[*areaPtr]);
    ((void (*)(s32))Area_map_set)(0);
    ((void (*)(void))St10_exit_locks_set)();
}

extern u8 Sce_area_step;
extern s8 Game_story_phase;
void Sce_actor_tbl_clear();
void Sce_exit_lock_set_list(void *, void *);
extern u8 D_80110094[];
extern u8 D_8011009C[];

/* Restarts the area routine, empties the scene actor slots and sets the exit locks: the stage's list of
 * exit numbers with the eight lock states of the story phase. */
void St10_exit_locks_set(void) {
    *(s32 *)&Sce_area_step = 0;
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(D_80110094, D_8011009C + Game_story_phase * 8);
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_8010FA44[])();
extern s32 *D_8010FA04[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_8010FA44[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_8010FA04[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

void *Sce_actor_spawn(M2C_UNK *);
extern SCE_TBL D_8011004C;
extern M2C_UNK D_801101B4;

/* Area routine, step 0: spawns the area's actor table; the first time (story flag 0x48 clear) starts scene
 * 0x63, later spawns one shot of the scene and clears bit 0x20 of its byte 6. */
void St10_area0_phase1_run(void *work) {
    void *spawned;

    if (M2C_FIELD(work, u8 *, 4) == 0) {
        Sce_actor_spawn_table(&D_8011004C);
        if (Sce_flag_test(0x48) == 0) {
            Sce_event_start(0x63);
            Sce_flag_on(0x48);
        } else {
            spawned = Sce_actor_spawn(&D_801101B4);
            M2C_FIELD(spawned, u8 *, 6) = (u8) (M2C_FIELD(spawned, u8 *, 6) & 0xDF);
        }
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
    }
}

/* Does nothing. */
void func_80100838(EVE_WORK *work) {
}

/* Area routine: spawns its actor table once. */
void func_80100840(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8011005C);
        evp->x4++;
    }
}

/* Area routine: spawns its actor table once. */
void func_80100894(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80110084);
        evp->x4++;
    }
}

/* Area routine: spawns its actor table once. */
void func_801008E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80110054);
        evp->x4++;
    }
}

/* Does nothing. */
void func_8010093C(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void func_80100944(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80110064);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100990(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8011008C);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_801009DC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8011006C);
        evp->x4 = 0xFF;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void func_80100A28(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100A44(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80110074);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100A90(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_8011007C);
        evp->x4 = 0xFF;
    }
}

extern u8 Sce_area_step;
extern u8 D_801149C0;

/* Area routine run while story flag 0x1FF is clear: on step 0, with flag 0x21B set and 0x229 clear,
 * spawns one actor; then sets 0x1FF. */
s32 St10_area0_prep_run(void) {
    if ((Sce_area_step == 0) && (Sce_flag_test(0x21B) != 0) && (Sce_flag_test(0x229) == 0)) {
        Sce_actor_spawn_unslotted(&D_801149C0);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

extern u8 D_801100FC;

/* Area routine run while story flag 0x1FF is clear: with flag 0x1E set spawns three actors; then
 * sets 0x1FF. */
s32 St10_area1_prep_run(void) {
    if (Sce_flag_test(0x1E) != 0) {
        Sce_actor_spawn_unslotted(&D_801100FC);
        Sce_actor_spawn_unslotted(&D_801100FC + 0x14);
        Sce_actor_spawn_unslotted(&D_801100FC + 0x28);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 func_80100B94(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 func_80100BB4(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

/* Scene 0x1D: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene1D_main(u8 *scene) {
    Scene1D_step_tbl[scene[0x4]](scene);
}

extern u8 Player_mode;
extern u8 Player_action;
extern u8 *Sce_camera_script;
extern u8 Camera_mode;
extern s8 D_800B5257;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern s8 Player_place_anim;
extern u8 D_8011013C[];
extern u8 D_8011014C[];
s32 Sce_cue_reset();
s32 Pl_control_take_try();
void Pl_control_return();
s32 Sce_camera_start();
M2C_UNK Vec_fixed_to_short(void *, void *);

typedef struct {
    u8 kind;
    void (*update)();
} Script_80100C10;

typedef struct {
    u8 active;
    u8 pad1[5];
    u8 step;
    u8 pad7[5];
    s32 timer;
    u8 pad10[0xA4 - 0x10];
    Script_80100C10 *script;
} Scene_80100C10;

/* A scene step: once the player can be taken over, starts the camera script and cues, puts the player
 * at the scene's place and shows message 0. Then changes the player's animation and replays that wait at random,
 * until the message is over, when it gives control back and ends the scene. Runs the current cue. */
void Scene1D_step0(void *arg) {
#define scene ((Scene_80100C10 *)arg)
    u8 *player = (u8 *)&Player_work;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            ((void (*)(void))Sce_cue_reset)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            Sce_camera_script = (u8 *)&D_8011014C;
            scene->script = (Script_80100C10 *)&D_8011013C;
            *(u8 *)&Player_mode = 3;
            *(u8 *)&Player_action = 1;
            Player_place_x_fixed = 0xFF000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0xFEDD0000;
            Player_status_flag |= 0x10;
            ((void (*)(void *, void *))Vec_fixed_to_short)(player + 0x428, player + 0x438);
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_rot_z = 0;
            Player_place_anim = 0x30;
            scene->timer = 0xA;
            scene->step++;
            ((s32 (*)(s32, s32))MojiTaskExec2)(1, 0);
        }
        break;
    case 1:
        if (--scene->timer < 0) {
            Player_place_anim = 0x32;
            scene->step++;
        }
        if (*(s32 *)&Moji_flag >= 0) {
            Camera_mode = 1;
            scene->active = 0;
            ((void (*)(void *))Pl_control_return)(player);
        }
        break;
    case 2:
        if (D_800B5257 < 0) {
            scene->timer = (((s32 (*)(void))rand)() & 0x1F) + 0x10;
            scene->step--;
        }
        if (*(s32 *)&Moji_flag >= 0) {
            Camera_mode = 1;
            scene->active = 0;
            ((void (*)(void *))Pl_control_return)(player);
        }
        break;
    }
    if (scene->step != 0 && scene->script->kind != 0xFF) {
        scene->script->update(scene);
    }
#undef scene
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80100E38(void) {
    Sce_camera_move();
    Sce_cue_update();
}

/* Does nothing. */
void func_80100E60(EVE_WORK *work) {
}

void *Effect_alloc(void);
void Sce_cue_next();

typedef struct { s16 x, y, z, pad; } Vec16_80100E68;
typedef struct { s32 x, y, z; } Vec32_80100E68;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x10];
    Vec16_80100E68 pos;
    u8 pad1C[0x1C];
    Vec16_80100E68 effectPos;
} Object_80100E68;

typedef struct {
    u8 flags;
    u8 pad1[0xC];
    s8 step;
    u8 padE[0x184 - 0xE];
    s32 speed;
    u8 pad188[0x428 - 0x188];
    Vec32_80100E68 fixed;
    u8 pad434[4];
    Vec16_80100E68 pos;
    s16 turnX, turnY, turnZ;
    u8 pad446[2];
    u8 height;
} Actor_80100E68;

/* A scene's steps for the player (byte 0xD): puts them at a fixed place, shows messages 6, 7 and 8 in
 * turn, then makes a blast above the object in scene slot 0, frees it and moves to the next cue. */
void Scene63_player_run(void *arg) {
    extern s16 Screen_fade_state;
    extern Object_80100E68 *Scene_actors;
    Actor_80100E68 *player = arg;
    Object_80100E68 *target = Scene_actors;
    Object_80100E68 *blast;

    switch (player->step) {
    case 0:
        player->flags &= ~2;
        player->pos.x = -0x220C;
        player->pos.y = -0x201;
        player->pos.z = -0x15B0;
        player->turnX = 0;
        player->turnY = 0x800;
        player->turnZ = 0;
        player->height = 0x30;
        player->speed = 0;
        player->fixed.x = player->pos.x << 16;
        player->fixed.y = player->pos.y << 16;
        player->fixed.z = player->pos.z << 16;
        player->step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 6);
            player->step++;
        }
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->step++;
        }
        break;
    case 3:
        ((s32 (*)(s32, s32))MojiTaskExec2)(0, 7);
        player->step++;
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->step++;
        }
        break;
    case 5:
        ((s32 (*)(s32, s32))MojiTaskExec2)(0, 8);
        player->step++;
        break;
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->step++;
        }
        break;
    case 7:
        blast = ((void *(*)(void))Effect_alloc)();
        if (blast != 0) {
            blast->kind = 5;
            blast->size = 0x80;
            blast->look = 0x41;
            blast->effectPos = target->pos;
            blast->effectPos.y = target->pos.y - 0x64;
            ((void (*)(void *))Shot_free)(target);
            player->step++;
        }
        break;
    case 8:
        player->step++;
        ((void (*)(void))Sce_cue_next)();
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_801101E0[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80101068(void *player) {
    D_801101E0[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

extern s32 D_800B51BC;
/* Starts the scene's camera script and cue list, spawns its two objects and puts the player in scripted
 * mode. */
void Scene63_cue_start(void *arg) {
    extern u8 D_80110174[];
    extern u8 D_801101A0[];
    extern u8 D_801101C8[];
    u8 *scene = arg;
    u8 *spawned;

    ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
    *(u8 **)&Sce_camera_script = D_80110174;
    *(u8 **)(scene + 0xA4) = D_801101C8;
    spawned = ((u8 *(*)(void *))Sce_actor_spawn)(D_801101A0);
    spawned[6] &= 0xDF;
    spawned = ((u8 *(*)(void *))Sce_actor_spawn)(D_801101A0 + 0x14);
    spawned[6] &= 0xDF;
    *(u8 *)&Player_mode = 3;
    *(u8 *)&Player_action = 0;
    *(s32 *)&D_800B51BC = 0;
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void func_80101178(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

void Cd_xa_control();
s32 Sce_skip_check();
void Camera_reset();
void Camera_return_from_last();
void Moji_task_kill();

/* Scene 0x63: starts once the player can be taken over, runs the player's steps and the cues until
 * the cue list ends or the skip button is pressed (which also stops the message and sound and resets the camera),
 * then gives control back and frees the scene. */
void Scene63_main(void *arg) {
    void Scene63_cue_start();
    void func_80101068();
    void func_80101178();
    u8 *scene = arg;

    switch (scene[4]) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(&Player_work) != 0) {
            ((void (*)(void *))Scene63_cue_start)(scene);
            ((void (*)(void))Sce_camera_move)();
            scene[4]++;
        }
        break;
    case 1:
        if (**(u8 **)(scene + 0xA4) == 0xFF) {
            scene[4]++;
        }
        if (((s32 (*)(void))Sce_skip_check)() != 0) {
            scene[4] = 0xA;
        }
    case 2:
        ((void (*)(void *))func_80101178)(scene);
        ((void (*)(void *))func_80101068)(&Player_work);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene[4] == 2) {
            scene[4] = 0xB;
        }
        break;
    case 10:
        ((void (*)(s32))Moji_task_kill)(0);
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        *(u8 *)&Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        ((void (*)(void *))Shot_free)(*(void **)(scene + 0x24));
        scene[4]++;
        break;
    case 11:
        ((void (*)(void *))Pl_control_return)(&Player_work);
        *(u8 *)&Camera_mode = 1;
        *(u8 *)&Player_work |= 2;
        ((void (*)(void))Camera_return_from_last)();
        scene[0] = 0;
        break;
    }
}

extern s32 (*Actor00_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r1_main(void *actor) {
    Actor00_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x35c) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_80113EA4[];
s32 Sight_probe_init(void *, s32, s32);
s32 Actor00_r1_play(void *);

/* Mode 0: loads the model, life (from the kind's parameter row), body box and sight probe. The
   variant picks the first action: 0 waits, 1 jumps back (with flag 0x100, which lets hits count,
   cleared until that ends), 2 starts in action 3, the one used when life is gone. */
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
    M2C_FIELD(work, u8 **, 0x78) = D_80113EA4;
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

s32 Actor00_r1_damage_take();
void Hit_sphere_add();
extern void (*Actor00_r1_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_80101E90;
typedef struct { s32 x, y, z, pad; } Vec32_80101E90;

typedef struct {
    u16 flags;
    s16 chance;
    s16 tick;
    u8 pad6[4];
    s16 wait;
    Vec16_80101E90 mark;
    s32 markWork;
    u8 pad18[0x36 - 0x18];
    u16 rest;
} State_80101E90;

typedef struct {
    u8 state, slot;
    u8 pad2[4];
    u8 x6;
    u8 pad7[2];
    u8 routine, stage, sub;
    u8 padC[8];
    Vec16_80101E90 pos;
    Vec32_80101E90 fixed;
    Vec16_80101E90 prevPos;
    Vec32_80101E90 prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec16_80101E90 turn;
    Vec16_80101E90 prevTurn;
    u8 pad64[0x80 - 0x64];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 x15E;
    u8 pad160[0x348 - 0x160];
    State_80101E90 work;
} Actor_80101E90;

/* Per-frame play of actor kind 0x00, routine 1. Keeps last frame's pose, takes damage, runs the
 * action of byte 9 and sends actions 0, 1, 2 and 4 to action 4 when flag 1 of the work flags is
 * set. Also: frees the actor when it is far from the player and its countdown is over, runs two
 * countdowns, animates, queues the shadow, and while flag 2 of the work flags is set adds a hit
 * sphere 0x28 above it.
 * The height is worked out before a do { } while (0) that holds the store and the call. It is
 * there for the match: only this form leaves the empty slot after the load. The original
 * probably had a macro that ended in such a loop. */
s32 Actor00_r1_play(void *arg) {
    Actor_80101E90 *actor = arg;
    State_80101E90 *work;
    s32 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevTurn = actor->turn;
    actor->x15E = 0x4210;
    actor->work.chance = rand();
    work = &actor->work;
    if ((actor->work.flags & 0x104) == 0x104) {
        ((s32 (*)(void *))Actor00_r1_damage_take)(actor);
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
        ((void (*)(void *))Actor_free)(actor);
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->prevAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    if (actor->state & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    if (actor->state & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            y = (u16)work->mark.y - 0x28;
            do {
                work->mark.y = y;
                ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(&work->mark, 0x28, 0, 0x8000, actor->slot, &work->markWork, 0x04000000, 0x800000, 0x80);
            } while (0);
        }
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor00_r1_free(void) {
    Actor_free();
}

#include "stage_bits_state.h"
/* Waits, holding animation 0, until flag 0x10 is set or the hit word shows damage; then marks the
   action done. */
void Actor00_r1_act_wait(u8 *actor) {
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
s32 Obj_map_collide(void *);

/* Leaps forward: crouches, rises and falls along an arc (a wall stops the forward speed), lands,
   recovers, then marks the action done and sets flags 8 and 0x100. */
void Actor00_r1_act_leap(HopActor *actor) {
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
                Obj_map_collide(actor);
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
        contact = Obj_map_collide(actor);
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

/* Leaps back: crouches for four frames, leaps away from where it faces (the rise grows by 8 a frame
   from a negative start), lands, waits and gets up; then the action is done.
   In stage 2 the new count stays in a whole-number local, read without its sign: reading the field
   back after `tick--` would extend the sign first, two instructions more. */
void Actor00_r1_act_leap_back(Actor_8010AECC *actor) {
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
                Obj_map_collide(actor);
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
        hit = Obj_map_collide(actor);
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
extern u8 D_80113EB0[];
extern u8 D_80113EB4[][4];
void Obj_drops_row_spawn(void *, void *, s32);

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

/* The action the damage routine sets when life is gone. It hops (turning first by the side of the hit,
   if one started the hop), and on landing it can throw out pickups, at most three times and never on
   the first landing. It then lies in step 4, starting puffs at four joints four times in every 64
   frames (no more after the third drop), until a hit with bit 0x20000000 starts another hop.
   Step 0 writes the speed twice, as the original does. */
void Actor00_r1_act_die(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80113EB0[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80113EB4[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80113EB4[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80113EB4[actor->sub][i]].z;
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
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        Obj_drops_row_spawn(actor, &actor->pos, 1);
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

/* Runs away from the player: turns its heading to point away from them and moves forward. On a wall or a change
   of floor height over 0x10 it goes back to its last position and turns round. On a frame where the random
   halfword is a multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r1_act_back_away(u8 *actor) {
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
        hit = Obj_map_collide(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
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

extern u8 D_80113EC4[];
s32 Hit_side_calc(void *, void *, s16, s32);

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 Actor00_r1_damage_take(u8 *work) {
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
                    joint1 = work + D_80113EC4[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80113EC4[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80113EC4[i] * 8;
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

/* Entry: runs the mode routine. */
void Npc_main(u8 *obj) {
    Npc_mode_tbl[obj[0x8]](obj);
}

extern u8 Npc_examine_box[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a townsperson: model, scale by kind, home point and facing, and how near
 * the player must be for it to run (more when options bit 4 is set). The low three
 * bits of the options pick its first action. Runs one frame at once. */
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
    actor->table = Npc_examine_box;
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

extern ActorParams Npc_shadow_tbl[];
s32 func_80104CA0(ACTOR_WORK *work, s16 arg1, s32 range);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104CA0((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

/* Mode 2: gives the actor's slot back. */
void Npc_free(void) {
    Actor_free();
}

/* Action 0 (stand) of the townsperson code: runs the routine of the current step, byte 0xA. */
void Npc_act_stand(WORK *work) {
    Npc_stand_step_tbl[work->xA](work);
}

extern u8 Npc_stand_wait_tbl[][16];

s32 Npc_idle_anim_get(u8 kind);

/* Standing, step 0: plays the idle animation and picks a random wait from the row
 * that the placement byte at 0xE selects. */
void Npc_act_stand_start(StageNpc *npc) {
    u8 *waits = Npc_stand_wait_tbl[npc->param0 & 3];

    npc->action = Npc_idle_anim_get(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 Npc_gesture_anim_get(u8 kind);

/* Standing, step 1: when the wait ends, plays a gesture animation. Kind 0x49 then
 * waits 120 frames in the next step and every other kind 1. */
void Npc_act_stand_wait(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = Npc_gesture_anim_get(npc->kind);
        npc->step++;
    }
}

/* Standing, step 2: waits for the timer and the end of the animation. Kind 0x49 plays
 * animation 9 and goes to step 3; other kinds start again at step 0. */
void Npc_act_stand_gesture(void *actor) {
    s16 timer;
    s16 left;

    timer = M2C_FIELD(actor, s16 *, 0x350);
    if (((timer == 0) || (left = timer - 1, M2C_FIELD(actor, s16 *, 0x350) = left, ((left << 0x10) == 0))) && (M2C_FIELD(actor, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(actor, u8 *, 2) == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(actor, u8 *, 0xA) = 0U;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void Npc_act_stand_after(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Action 0 (stand) of the townsperson code: runs the routine of the current step, byte 0xA. */
void Npc_act_patrol(WORK *work) {
    Npc_patrol_step_tbl[work->xA](work);
}

s32 Npc_speed_get(void *, s32);

/* Patrol, step 0: the path is a straight line of (byte 0xE) * 8 frames of walking.
 * Sets the walking speed and the frames left to the far end. */
void Npc_act_patrol_start(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 Npc_patrol_choice_tbl[], Npc_patrol_time_tbl[], Npc_patrol_back_time_tbl[];
s32 Npc_walk_anim_get(u8 kind);

/* Patrol, step 1: picks at random to walk on, stand, or turn back (not when at the
 * start of the line) and how long. Options bits 4 and 5 choose the row of choices. */
void Npc_act_patrol_pick(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = Npc_patrol_time_tbl;
    u8 *choices = Npc_patrol_choice_tbl + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = Npc_walk_anim_get(actor->kind);
        actor->speed = Npc_speed_get(actor, 1);
        break;
    case 1:
        waits += 0x10;
        actor->action = Npc_idle_anim_get(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = Npc_walk_anim_get(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            waits = Npc_patrol_back_time_tbl;
        }
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol, step 2: walks forward. At the end of the line it turns to the facing that a
 * nibble of the byte at 0xF gives; if the player is in the way it stops for 60 frames. */
void Npc_act_patrol_walk(NpcActor *actor) {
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
    } else if (func_80104CA0((ACTOR_WORK *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = Npc_idle_anim_get(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_patrol_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Patrol, step 4: turns round on the spot, then walks the other way. The frames left
 * become the frames already walked. */
void Npc_act_patrol_turn_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = 1;
        actor->x35C = 1 - actor->x35C;
        actor->x35E = actor->x366 - actor->x35E;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Patrol, step 5: turns at the end of the line, then stands for 20 frames. */
void Npc_act_patrol_end_turn(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = Npc_idle_anim_get(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* Patrol, step 6: after the wait, plays a gesture animation for 70 frames. */
void Npc_act_patrol_end_wait(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = Npc_gesture_anim_get(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Patrol, step 7: when the 70 frames end, sets the facing to go back along the line.
 * Kind 0x49 first plays animation 9 (step 10); other kinds turn at once (step 8). */
void Npc_act_patrol_end_gesture(void *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = actor + 0x348;
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        kind = M2C_FIELD(actor, u8 *, 2);
        if (kind != 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(kind);
        }
    }
    timer = M2C_FIELD(state, u16 *, 8) - 1;
    M2C_FIELD(state, u16 *, 8) = timer;
    if ((timer << 0x10) == 0) {
        kind_now = M2C_FIELD(actor, u8 *, 2);
        if (kind_now == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(kind_now);
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(state, s16 *, 0x14) != 0) {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) M2C_FIELD(state, u16 *, 0xA);
        } else {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) ((M2C_FIELD(state, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(state, u16 *, 0x16) = (u16) M2C_FIELD(state, u16 *, 0x1E);
    }
}

/* Patrol, step 8: turns to the new direction. After a walk back it is also put at its
 * home point and facing again, so that errors do not build up. */
void Npc_act_patrol_end_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    actor->angle = (actor->angle + turn) & 0xFFF;
    if (turn == 0) {
        actor->xA = 1;
        if (actor->x35C != 0) {
            actor->pos = actor->homePos;
            actor->posFxX = actor->pos.x << 16;
            actor->posFxY = actor->pos.y << 16;
            actor->posFxZ = actor->pos.z << 16;
            actor->angle = actor->homeAngle;
        }
        actor->x35C = 1 - actor->x35C;
    }
}

/* Patrol, step 9: after stopping for the player. If the player is still in the way it
 * turns back, or waits longer near the start of the line; if not it walks on. */
void Npc_act_patrol_blocked(ACTOR_WORK *actor) {
    u16 timer;

    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        if (func_80104CA0(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            actor->xAC = Npc_walk_anim_get(actor->pad0[2]);
            actor->padA[0] = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((actor->x56 + 0x800) & 0xFFF);
            return;
        }
        actor->padA[0] = 1;
    }
}

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void Npc_act_patrol_end_anim(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = Npc_walk_anim_get(npc->kind);
    }
}

/* Action 0 (stand) of the townsperson code: runs the routine of the current step, byte 0xA. */
void Npc_act_circuit(WORK *work) {
    Npc_circuit_step_tbl[work->xA](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void Npc_act_circuit_start(WORK *actor) {
    actor->x35C = 0;
    actor->x35E = 0;
    actor->x362 = 0;
    actor->x46 = 0;
    actor->x48 = 0;
    actor->x366 = actor->xE * 8;
    actor->x360 = actor->x366;
    actor->xA++;
}

extern u8 Npc_circuit_choice_tbl[], Npc_circuit_time_tbl[];

/* Circuit, step 1: picks at random to go on (straight or round the bend), stand, or
 * turn back the other way, and how long. Options bit 3 makes it run. */
void Npc_act_circuit_pick(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = Npc_circuit_time_tbl;

    switch (Npc_circuit_choice_tbl[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = Npc_speed_get(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = Npc_speed_get(actor, 1);
            actor->action = Npc_walk_anim_get(actor->kind);
        }
        waits = Npc_circuit_time_tbl;
        break;
    case 1:
        actor->action = Npc_idle_anim_get(actor->kind);
        waits += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = Npc_walk_anim_get(actor->kind);
        waits += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = waits[rand() & 0xF];
}

/* Circuit, step 2: walks a straight side, then goes on to the half turn. At the home end
 * of the first side (its start, or its last frame the other way round) the position and
 * facing are set back to the home point. With the player in the way it stops for 60 frames. */
void Npc_act_circuit_side(NpcActor *actor) {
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
    } else if ((u8)func_80104CA0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void Npc_act_circuit_bend(u8 *actor) {
    u8 *state = actor + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x64), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s8 *, 0xF));
    if ((M2C_FIELD(actor, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(actor, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(state, s16 *, 0x14) = 1 - M2C_FIELD(state, u16 *, 0x14);
        M2C_FIELD(state, s16 *, 0x18) = M2C_FIELD(state, u16 *, 0x1E);
        M2C_FIELD(state, s16 *, 0x16) = 1 - M2C_FIELD(state, u16 *, 0x16);
        actor[0xA] = 1;
    } else if (--M2C_FIELD(state, s16 *, 8) != 0) {
        if ((u8)func_80104CA0((void *)actor, 0x40, 0x64)) {
            actor[0xAC] = Npc_idle_anim_get(actor[2]);
            M2C_FIELD(state, s16 *, 8) = 0x3C;
            actor[0xA] = 6;
            return;
        }
    } else {
        actor[0xA] = 1;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_circuit_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Circuit, step 5: turns round on the spot to go round the course the other way, at the
 * rate in the word at 0x350. */
void Npc_act_circuit_turn_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->x364, actor->angle, actor->x350);

    if (turn == 0) {
        if (actor->x35E != 0) {
            actor->x35C = 1 - actor->x35C;
        }
        actor->xA = 1;
        actor->x362 = 1 - actor->x362;
        actor->x360 = actor->x366 - actor->x360 + 1;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Circuit, step 6: after stopping for the player. If the player is still in the way it
 * turns back the other way; if not it picks again. */
void Npc_act_circuit_blocked(ACTOR_WORK *actor) {
    u16 timer;

    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        if (func_80104CA0(actor, 0x40, 0x64) & 0xFF) {
            actor->xAC = Npc_walk_anim_get(actor->pad0[2]);
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            actor->padA[0] = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((actor->x56 + 0x800) & 0xFFF);
            return;
        }
        actor->padA[0] = 1;
    }
}

/* Action 0 (stand) of the townsperson code: runs the routine of the current step, byte 0xA. */
void Npc_act_wander(WORK *work) {
    Npc_wander_step_tbl[work->xA](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void Npc_act_wander_start(StageNpc *npc) {
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 Npc_wander_choice_tbl[], Npc_wander_2A_choice_tbl[], Npc_wander_run_tbl[], Npc_wander_2A_run_tbl[], Npc_wander_time_tbl[];

/* Wander, step 1: picks at random to walk or run, stand, or turn to a random angle, and
 * how long. Kind 0x2A can also run in a circle, when it is near its home point. */
void Npc_act_wander_pick(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *waits;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = Npc_wander_2A_choice_tbl;
        runChances = Npc_wander_2A_run_tbl;
        waits = Npc_wander_time_tbl;
    } else {
        choices = Npc_wander_choice_tbl;
        runChances = Npc_wander_run_tbl;
        waits = Npc_wander_time_tbl;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = Npc_speed_get(actor, 2);
        } else {
            actor->action = Npc_walk_anim_get(actor->kind);
            actor->speed = Npc_speed_get(actor, 1);
        }
        break;
    case 1:
        actor->action = Npc_idle_anim_get(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = Npc_speed_get(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = Npc_walk_anim_get(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Wander, step 2: walks or runs forward and turns off the edges of its area. With the
 * player in the way it picks again; kind 0x2A turns round instead. */
void Npc_act_wander_walk(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80104CA0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_wander_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Wander, step 4: runs in a small circle until the timer ends. With the player in the
 * way it stops and turns round (step 6). */
void Npc_act_wander_circle(ACTOR_WORK *actor) {
    u16 timer;
    u8 phase;

    if (func_80104CA0(actor, 0x40, 0x64) & 0xFF) {
        phase = actor->padA[0];
        actor->padA[0] = 6;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) phase;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) actor->xAC;
        actor->xAC = Npc_idle_anim_get(actor->pad0[2]);
        return;
    }
    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        actor->padA[0] = 1;
    }
    Obj_move_by_heading((NpcActor *) actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    actor->x56 = (actor->x56 + 0x80) & 0xFFF;
}

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void Npc_act_wander_turn(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = actor->x366;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void Npc_act_wander_half_turn(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = Npc_walk_anim_get(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

/* Action 4 (talk) of the townsperson code: runs the routine of the talk step, byte 0x34B. */
void Npc_act_talk(ACTOR_WORK *work) {
    Npc_talk_step_tbl[work->x34B](work);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void Npc_act_talk_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void Npc_act_talk_listen(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = Npc_gesture_anim_get(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = Npc_idle_anim_get(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void Npc_act_talk_gesture(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u8 *, 0x34B) = 3U;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the interrupted animation and step are ones where the actor was already
 * turning (animation 1 at step 4, 5 or 8; animation 3 at step 4 or 5). */
u8 Npc_talk_return_skip_check(NpcActor *arg) {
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

u8 Npc_talk_return_skip_check(NpcActor *actor);

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void Npc_act_talk_return(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || Npc_talk_return_skip_check(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Action 4 (talk) of the townsperson code: runs the routine of the talk step, byte 0x34B. */
void Npc_act_talk2(ACTOR_WORK *work) {
    Npc_talk2_step_tbl[work->x34B](work);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void Npc_act_talk2_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void Npc_act_talk2_listen(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = Npc_gesture_anim_get(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = Npc_idle_anim_get(actor[2]);
    }
}

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void Npc_act_talk2_return(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || Npc_talk_return_skip_check(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Action 4 (talk) of the townsperson code: runs the routine of the talk step, byte 0x34B. */
void Npc_act_talk_side(ACTOR_WORK *work) {
    Npc_talk_side_step_tbl[work->x34B](work);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104CA0((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = Npc_idle_anim_get(actor->kind);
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
    Talk_start(&actor->pos, 0, 0, voice);
}

/* Talk from the side, step 4: when the message has ended, plays animation 5 or 6, to
 * match the side chosen at the start. */
void Npc_act_talk_side_end(StageNpc *npc) {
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

/* Talk from the side, step 5: when that animation ends, resumes the old animation and
 * the action in the options. */
void Npc_act_talk_side_return(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = Npc_idle_anim_get(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

/* Action 4 (talk) of the townsperson code: runs the routine of the talk step, byte 0x34B. */
void Npc_act_talk_save(ACTOR_WORK *work) {
    Npc_talk_save_step_tbl[work->x34B](work);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Talk with a camera shot, first step: puts the player in action 0x10, aims the camera at
 * the speaker and works out the turn rate toward the player. */
void Npc_act_talk_save_start(NpcActor *actor) {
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
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

/* Talk with a camera shot, step 1: faces the player and starts the message once the
 * camera has stopped moving. */
void Npc_act_talk_save_open(ACTOR_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        Talk_start(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &player->x14, work->x56, work->x34E)) & 0xFFF;
}

/* Talk with a camera shot, step 2: faces the player. Ends the shot when the message ends;
 * goes to step 3 if the save screen opens (Game_work routine 6). */
void Npc_act_talk_save_listen(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work.routine_0 == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk with a camera shot, step 3: once back in play after the save screen, shows message
 * 0xDC and returns to step 2. */
void Npc_act_talk_save_after(ACTOR_WORK *actor) {
    if (Game_work.routine_0 == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor->x34B--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void Npc_act_talk_save_return(ACTOR_WORK *actor) {
    PL_WORK2 *player = &Player_work;
    s16 turn = Angle_turn_step(actor->x34C, actor->x56, actor->x34E);

    if ((turn == 0) || (actor->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            player->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            actor->xAC = actor->x34A;
            actor->x348 |= 2;
            actor->x9 = actor->xD & 7;
        }
    }
    actor->x56 = (actor->x56 + turn) & 0xFFF;
}

/* Action 4 (talk) of the townsperson code: runs the routine of the talk step, byte 0x34B. */
void Npc_act_talk_anim8(ACTOR_WORK *work) {
    Npc_talk_anim8_step_tbl[work->x34B](work);
}

/* Talk with animation 8, first step: starts the animation and the message and keeps the
 * facing and animation to return to. */
void Npc_act_talk_anim8_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk with animation 8, step 1: faces the player until the message ends, then plays
 * animation 9. */
void Npc_act_talk_anim8_listen(ACTOR_WORK *actor) {
    actor->x56 = (actor->x56 + Vec_turn_step(&actor->x14, &Player_work.x14, actor->x56, actor->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->xAC = 9;
        actor->x348 &= ~4;
        actor->x34B++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void Npc_act_talk_anim8_return(void *actor) {
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x34C), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E));
    if ((M2C_FIELD(actor, s8 *, 0xA7) < 0) && ((turn << 0x10) == 0)) {
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0xAC) = (u8) M2C_FIELD(actor, u8 *, 0x34A);
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) | 2);
        M2C_FIELD(actor, s8 *, 9) = (s8) (M2C_FIELD(actor, u8 *, 0xD) & 7);
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void Npc_talk_try(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *examined = (u8 *)Player_examine_obj;
    u8 *talk_state = work + 0x348;

    if (examined == work) {
        if (examined[2] == 0x34) {
            examined[9] = 6;
        } else if (examined[2] == 0x11) {
            examined[9] = 7;
        } else if (examined[2] == 0x49) {
            examined[9] = 8;
        } else {
            examined[9] = 4;
        }
        talk_state[3] = 0;
        M2C_FIELD(talk_state, u16 *, 0) = (M2C_FIELD(talk_state, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Returns the number of the gesture animation for a kind; random (8 or 9) for kind 0x53. */
s32 Npc_gesture_anim_get(u8 kind) {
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

/* Returns the number of the idle animation: 1 for kind 0x11 and 0 for the others. */
s32 Npc_idle_anim_get(u8 kind) {
    return kind == 0x11;
}

/* Returns the number of the walk animation: 0 for kinds 0x39, 0x4C and 0x4D and 1 for others. */
s32 Npc_walk_anim_get(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 Npc_walk_speed_tbl[];
/* Returns a speed for the actor's kind: mode 1 is the walking speed from a table, any
 * other mode a faster (running) speed. */
s32 Npc_speed_get(void *obj, s32 mode) {
    NpcActor *actor = obj;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return Npc_walk_speed_tbl[actor->kind];
}

/* Tells whether the player is within `range` in x and in z of the point `ahead` in front
 * of the actor. Both are in whole position units; ahead 0 is the actor's own position. */
s32 func_80104CA0(ACTOR_WORK *actor, s16 ahead, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, actor->x56, ahead << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (actor->x14 + ox - Player_work.x14);
    dz = range + (actor->x18 + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

/* Entry: runs the mode routine. */
void Actor09_r4_main(u8 *obj) {
    Actor09_r4_mode_tbl[obj[0x8]](obj);
}

#include "stage_st04_box.h"
extern u8 D_80114670[];
void Obj_anim_set(void *, s32, s32);
void Actor09_r4_play(u8 *);

/* Sets up the actor, takes the point 0x100 ahead of its start as the one to face,
 * allows it to be examined (flag 2 at 0x348) and runs one frame. */
void Actor09_r4_init(u8 *actor) {
    St04Fix origin;
    u8 *state = actor + 0x348;

    actor[0] |= 2;
    if (actor[3] != 0) {
        Obj_model_set((s32)actor, (s32)(actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)state = 2;
    *(s32 *)(state + 4) = 0;
    *(s32 *)(state + 8) = 0;
    origin = *(St04Fix *)(actor + 0x1C);
    *(St04Vec *)(state + 0xC) = *(St04Vec *)(actor + 0x14);
    Vec_move_by_heading(state + 0xC, &origin, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x10) = D_80114670;
    *(s32 *)(actor + 0x78) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor09_r4_play(actor);
}

s32 Actor09_r4_examine_try();

/* Saves last frame's state, starts the talk scene when examined, runs the action, goes
 * back to action 0 when flag 1 at 0x348 is raised, then animates and draws. */
void Actor09_r4_play(u8 *arg) {
    typedef struct { s16 x, y, z, w; } SVec_801055F0;
    typedef struct { s32 x, y, z, w; } Vec_801055F0;
    typedef struct { u16 flags; u16 random; } Work_801055F0;
    typedef struct {
        u8 flags;
        u8 pad1[8];
        u8 routine;
        u16 step;
        u8 padC[8];
        SVec_801055F0 pos;
        Vec_801055F0 fixed;
        SVec_801055F0 lastPos;
        Vec_801055F0 lastFixed;
        u8 pad44[0x10];
        SVec_801055F0 rot;
        SVec_801055F0 lastRot;
        u8 pad64[0x48];
        u8 action;
        u8 lastAction;
        u8 padAE[0xB0];
        u16 color;
        u8 pad160[0x1E8];
        Work_801055F0 work;
    } Actor_801055F0;
    extern void (*Actor09_r4_act_tbl[])();
    Actor_801055F0 *actor = (Actor_801055F0 *)arg;
    Work_801055F0 *work = &actor->work;

    actor->lastAction = actor->action;
    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastRot = actor->rot;
    actor->color = 0x4210;
    work->random = ((s32 (*)(void))rand)();
    if (work->flags & 2) {
        ((void (*)(void *))Actor09_r4_examine_try)(actor);
    }
    Actor09_r4_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 0:
        case 1:
            actor->routine = 0;
            break;
        }
        actor->step = 0;
        work->flags &= ~1;
    }
    if (actor->lastAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    if (actor->flags & 1) {
        ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor09_r4_free(void) {
    Actor_free();
}

#define TURN ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)
/* Turns to face the point ahead of its start, then allows itself to be examined and
 * stays there. */
void Actor09_r4_act_wait(u8 *actor) {
    u8 *work = actor + 0x348;
    s32 turn;

    switch (actor[0xA]) {
    case 2:
        break;
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
        if (TURN(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), 0x800) < 0) {
            turn = -TURN(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), 0x800);
        } else {
            turn = TURN(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), 0x800);
        }
        *(s16 *)(actor + 0x64) = (u32)turn >> 3;
        *(s16 *)(work + 4) = 0x1E;
    case 1:
        turn = TURN(actor + 0x14, work + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if ((s16)turn == 0) {
            *(u16 *)work |= 2;
            actor[0xA]++;
        }
        break;
    }
}
#undef TURN

#define TURN ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)
extern struct PL_WORK2 Player_work;
extern u8 Scene_work;

/* Talking: turns to the player and alternates animation 0 for a random time with one
 * run of animation 8 until the scene is over, then raises the done flag. */
void Actor09_r4_act_talk(u8 *actor) {
    u8 *work = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
        if (TURN(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) < 0) {
            turn = -TURN(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800);
        } else {
            turn = TURN(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800);
        }
        *(s16 *)(actor + 0x64) = (u32)turn >> 3;
        *(s16 *)(work + 4) = (*(u16 *)(work + 2) & 0x3F) + 8;
        break;
    case 1:
        turn = TURN(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (--*(s16 *)(actor + 0x34C) < 0) {
            actor[0xAC] = 8;
            actor[0xA]++;
        }
        goto check;
    case 2:
        turn = TURN(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0xA]--;
            *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x3F) + 8;
        }
    check:
        if (Scene_work == 0) {
            *(u16 *)(actor + 0x348) |= 1;
        }
        break;
    }
}
#undef TURN

extern u8 Scene_step;

/* If the player examined this actor: sets action 1, clears bit 1 of the work flags and starts
 * scene 9 at its step 1 (stage 4) or else scene 0x1D at step 0. Returns 1 in every case. */
s32 Actor09_r4_examine_try(NpcActor *actor) {
    NpcActor *examined = Player_examine_obj;

    if (examined == actor) {
        ((u8 *)examined)[9] = 1;
        *(u16 *)((u8 *)examined + 0xA) = 0;
        *(u16 *)((u8 *)examined + 0x348) &= 0xFFFD;
        Player_examine_obj = 0;
        if (*(s8 *)&Game_stage_no == 4) {
            Sce_event_start(9);
            Scene_step = 1;
        } else {
            Sce_event_start(0x1D);
            Scene_step = 0;
        }
    }
    return 1;
}

extern void (*Actor10_variant_tbl[])(UpdateActor *);

/* Actor kind 0x10, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor10_variant_tbl[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 D_8011468C[];
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void Actor10_setup(UpdateActor *actor) {
    s16 floorY;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_8011468C;
    floorY = Obj_ground_height_get(&actor->flags);
    actor->pos.y = floorY;
    actor->fixed.y = floorY << 0x10;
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

void Actor10_setup(UpdateActor *);
void Actor10_parts12_show_set(UpdateActor *, s32);
void Actor10_part3_show_set(UpdateActor *, s32);
u8 Actor10_flyer_move(FlyingActor *actor, u32 *height);
void Actor10_flyer_spin_pick(UpdateActor *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void func_80105DFC(ENEMY_WORK *work, s32 enable);

RODATA_FILE(01);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         func_80105DFC);
}

s32 Actor10_talk_try(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void Actor10_talker_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor10_setup, Actor10_talk_try, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void Actor10_flyer_spin_pick(UpdateActor *actor, u32 contactBits) {
    u8 *bytes = (u8 *)actor;
    s32 contact = contactBits;
    u8 *state = bytes + 0x348;
    s32 rate = M2C_FIELD(bytes, u16 *, 0x362);

    if (contact == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        contact >>= 0xC;
        if (contact & 1) {
            rate = 0x10;
        }
        if (contact & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(state, s16 *, 0x18) = 0;
    M2C_FIELD(state, s16 *, 0x1A) = rate;
    M2C_FIELD(state, s16 *, 0x1C) = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Picks the mode by the distance to the player: under 400 mode 4; under 600 mode 3 (animation 2, parts 1
 * and 2 hidden); farther, back to mode 1 if in neither 1 nor 2. */
void Actor10_flyer_player_watch(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            Actor10_parts12_show_set(actor, 0);
            Actor10_part3_show_set(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        Actor10_parts12_show_set(actor, 0);
        Actor10_part3_show_set(actor, 1);
    }
}

/* Shows (flag nonzero) or hides model part 3: writes its shown byte at 0x107. */
void Actor10_part3_show_set(UpdateActor *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    hidden = -1;
    *(s8 *)((u8 *)actor + 0x107) = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void Actor10_parts12_show_set(UpdateActor *actor, s32 shown) {
    if (shown & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80114A94;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor10_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80114A94.x = actor->head.x;
        D_80114A94.y = actor->head.y - 0x20;
        D_80114A94.z = actor->head.z;
        Camera_shot_start(&D_80114A94, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Counts frames with wall contact (the count is never reset by a free frame). Past 60 it sets the target
 * angle to about 0x7D0 from the heading, nearly a half turn, and goes to mode 8. */
void func_80105DFC(ENEMY_WORK *actor, s32 blocked) {
    if (blocked) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            actor->routine = 8;
        }
    }
}

s32 Map_outside_check(s16 *position);

/* Moves the flyer one frame with the map test. Returns 1 after freeing it if it left the map grid;
 * else puts the map contact flags in the second argument and returns 0. */
u8 Actor10_flyer_move(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (Map_outside_check(&actor->x)) {
        ((void (*)(void *))Actor_free)(actor);
        return 1;
    }
    *contact = Obj_map_collide(actor);
    return 0;
}

/* No caller or table entry was found. Adds 4 to the vertical speed (down) and tips the actor forward by
 * 0x20 up to a quarter turn, then steps the pose and rebuilds the model. It does not move it. */
void func_80105EE0(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Actor10_r1_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Actor10_r1_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Actor10_r1_mode_tbl[actor[8]](actor);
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

/* Take-off for good: runs the setup, starts animation 3 at a random step (0 to 3), changes which model
 * parts show, lifts the actor 0x50, gives it an upward speed, plays sound 0x109 and goes to the next mode. */
void Actor10_r1_init(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))Actor10_setup)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))Actor10_parts12_show_set)(actor, 1);
    ((void (*)(void *, s32))Actor10_part3_show_set)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Climbs away: the upward speed grows by 0x10 each frame, and the actor is freed once it is more than 2000
 * above the floor or its move leaves the map. The height test is unsigned, so a y of 0 or more also passes
 * it while the limit is negative. */
void Actor10_r1_play(FlyingActor *actor) {
    u32 height = (s16)Obj_ground_height_get((u8 *)actor) - 2000;

    if (actor->y < height) {
        ((void (*)(void *))Actor_free)(actor);
    }
    actor->speedY -= 0x10;
    if (!Actor10_flyer_move(actor, &height)) {
        Obj_anim_step(actor);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80104D04;
typedef struct { s32 x, y, z, pad; } Fixed_80104D04;
typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 pad09[0xB];
    Vec_80104D04 pos;
    Fixed_80104D04 fixed;
    Vec_80104D04 prevPos;
    Fixed_80104D04 prevFixed;
    u8 pad44[0x10];
    Vec_80104D04 rot;
    Vec_80104D04 prevRot;
    u8 pad64[0xFA];
    s16 color;
    u8 pad160[0x190];
    s32 found;
} Actor_80104D04;

/* Saves last frame's position and angles, sets the colour word to 0x4210, runs the
   routine for the actor's mode, then clears the hit word of its hit sphere. */
void Actor33_main(void *arg) {
    extern void (*Actor33_mode_tbl[])();
    Actor_80104D04 *actor = arg;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    Actor33_mode_tbl[actor->routine](actor);
    actor->found = 0;
}

void Obj_model_set_extra(void *, void *);
void Obj_anim_set_pose(void *, s32, s32);
void Obj_model_build_yaw(void *);
extern u8 Actor33_body_box[];

/* Init of actor kind 0x33: model (a second one in stage 0xA area 0), flags and counters of the
 * record at 0x2E8, sight probe and life from Actor_param_tbl. Variant 1 starts with speed 0xA0. */
void Actor33_init(u8 *actor) {
    u8 *body;
    s16 life;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    body = actor + 0x2E8;
    if (*(u16 *)&Game_stage_no == 0xA) {
        Obj_model_set_extra(actor, 0);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x03000300;
    *(s32 *)(actor + 0x15C) = 0x300;
    body[0x4A] = 8;
    *(s16 *)(body + 0x28) = 2;
    *(s16 *)(body + 0x2A) = 9;
    *(s16 *)(body + 0x44) = 0;
    *(s32 *)(body + 0x8) = 0;
    *(s32 *)(body + 0xC) = 0;
    *(s16 *)(body + 0x2C) = 4;
    body[0x50] = 0;
    body[0x53] = 0;
    body[0x54] = 0;
    body[0x4E] = 0;
    body[0x48] = 0;
    body[0x49] = 0;
    *(s16 *)(body + 0x40) = 0;
    switch (actor[3]) {
    case 0:
        break;
    case 1:
        *(s16 *)(actor + 0x44) = 0xA0;
        break;
    }
    *(s16 *)(body + 0x42) = 0;
    Sight_probe_init(body + 0x18, 0xB, -0x60);
    life = Actor_param_tbl[actor[2]][8] << 4;
    actor[0xAC] = 0;
    actor[0x8] = 1;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAD] = 0;
    actor[0x9] = 0;
    actor[0x74] = 0;
    *(u8 **)(actor + 0x78) = Actor33_body_box;
    *(s16 *)(actor + 0x6E) = life;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0xB2) = life;
    Obj_anim_set_pose(actor, actor[0xAC], 0);
    Obj_model_build_yaw(actor);
}

s32 Sight_probe_check();
s32 Hit_side_calc();
void Obj_anim_step_pose();
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_80109664;

typedef struct {
    u8 pad0[0x76];
    s8 holding;
    u8 pad77[0x49];
    void *held;
} Player_80109664;

typedef struct {
    Vec16_80109664 mark;
    s32 hit;
    u8 padC[4];
    Vec16_80109664 from;
    u8 sight[0x28];
    u16 total, markLook;
    s16 reach;
    u8 pad46[4];
    u8 flags, recoil, routineBefore;
} Work_80109664;

typedef struct {
    u8 status, slot, moveSet;
    u8 pad3[6];
    u8 routine, stage;
    u8 padB[9];
    Vec16_80109664 pos;
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 action;
    u8 padAD[5];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x20];
    Vec16_80109664 centre;
    u8 pad188[0x2E8 - 0x188];
    Work_80109664 work;
} Actor_80109664;

/* Mode 1: notes whether the player is in sight, then takes any damage. Life at 0
   starts action 6; otherwise, unless the player stands on it (player 0x76 and 0xC0), damage adds up
   and past a per-kind limit starts action 5, reacting to the side the hit came from.
   Runs the action (not while a scene runs), turns the model's turret, queues itself
   for the solid-object test, draws the shadow and adds its hit sphere. */
void Actor33_play(Actor_80109664 *actor) {
    extern void (*Actor33_act_tbl[])();
    Work_80109664 *work = &actor->work;
    Player_80109664 *player = (Player_80109664 *)&Player_work;
    s32 damage;
    s32 held;
    u32 side;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) == 0) {
        work->flags &= ~0x10;
    } else {
        work->flags |= 0x10;
    }
    if (work->total != 0) {
        work->total--;
    }
    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        actor->lifeBefore = actor->life;
        actor->life -= damage;
        if (actor->life <= 0) {
            work->flags &= ~8;
            actor->routine = 6;
        } else {
            if (player->holding == 0) {
                held = 0;
            } else {
                held = player->held == actor;
            }
            if (!held) {
                work->total += damage;
                if (!(work->flags & 4) && work->total >= (*(u8 ***)&Actor_param_tbl)[actor->moveSet][9]) {
                    work->flags |= 4;
                    work->total = 0;
                    work->routineBefore = actor->routine;
                    actor->routine = 5;
                    side = ((u32 (*)(void *, void *, s32, s32))Hit_side_calc)(&actor->pos, &work->from, actor->angle, 1) >> 16;
                    switch (side) {
                    case 0:
                    case 1:
                        actor->stage = side;
                        work->recoil = 8;
                        actor->speed = 0x8C;
                        break;
                    case 2:
                        actor->stage = 2;
                        actor->action = 3;
                        break;
                    case 3:
                        actor->stage = 2;
                        actor->action = 2;
                        break;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                } else {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                }
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
        }
    }
    if (*(u8 *)&Scene_work == 0) {
        Actor33_act_tbl[actor->routine](actor);
    }
    ((void (*)(void *))Obj_anim_step_pose)(actor);
    *(s16 *)0x1F800132 = work->reach;
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (work->flags & 8) {
        ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0x1000008);
    }
    if (actor->status & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0xA0, 0x200, 0);
    }
    if (work->flags & 8) {
        work->mark.x = actor->centre.x;
        work->mark.y = actor->centre.y - 0x8C;
        work->mark.z = actor->centre.z;
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
            &work->mark, 0x118, 0, 0x8000, actor->slot, &work->hit, work->markLook | 0x4080000, 0x800000, 0);
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor33_free(void) {
    Actor_free();
}

/* Action 0: waits until the player is in sight. Then starts action 1, or, when the
   variant's high digit is set, action 2 with a timer of byte 0xD times 60 frames. */
void Actor33_act_wait(void *actor) {
    if (!(M2C_FIELD(actor, u8 *, 3) & 0xF0)) {
        if (M2C_FIELD(actor, u8 *, 0x332) & 0x10) {
            M2C_FIELD(actor, s8 *, 9) = 1;
        }
    } else if (M2C_FIELD(actor, u8 *, 0x332) & 0x10) {
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s16 *, 0x32E) = (s16) (M2C_FIELD(actor, s8 *, 0xD) * 0x3C);
    }
}

void Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);
void Actor33_attack_pick();

typedef struct { s16 x, y, z, pad; } Vec16_801099DC;
typedef struct { s32 x, y, z, pad; } Vec32_801099DC;

typedef struct {
    u8 pad0[0x44];
    s16 head, stun;
    s8 treadSound, headSound;
    u8 flags;
    u8 pad4B[3];
    u8 state;
} Work_801099DC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    u8 padA[4];
    u8 lean;
    u8 padF[5];
    Vec16_801099DC pos;
    Vec32_801099DC fixed;
    u8 pad2C[0x18];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x2E8 - 0x58];
    Work_801099DC work;
} Actor_801099DC;

#define AIM_801099DC(angle, step) \
    ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, (angle) & 0xFFF, step)
#define SOUND_801099DC(n) ((void (*)(s32, void *))Sound_call2)(n, &actor->pos)
/* Plays a sound when the count is at zero and reloads it, else counts down. */
#define TICK_801099DC(count, sound, reload) \
    if (count == 0) { \
        SOUND_801099DC(sound); \
        count = reload; \
    } else { \
        count--; \
    }
/* The head turns fast toward the player when it lags the body's turn and
   slowly when it already turns the same way. */
#define HEAD_801099DC(same) \
    if (same) { \
        aim = AIM_801099DC(actor->angle + work->head, 6); \
    } else { \
        aim = AIM_801099DC(actor->angle + work->head, 0x18); \
    }

/* Action 1: turns the body and the turret toward the player and runs the weapons.
   The variant's low digit picks the movement: 0 turns on the spot, 1 also drives
   forward and starts action 4 when it meets a wall, 2 drives while turning by byte
   0xE each frame. Variants 0 and 1 do nothing while the player is out of sight. The
   tread and the turret each have a sound with its own repeat count. */
M2C_UNK Actor33_act_attack(void *arg) {
    Actor_801099DC *actor = arg;
    Work_801099DC *work = &actor->work;
    s32 mode;
    s32 turn, hit;
    s16 body, aim;

    mode = actor->kind & 0xF;
    if (mode == 0) {
        if (!(work->flags & 0x10)) {
            return;
        }
        turn = AIM_801099DC(actor->angle, 6);
        body = turn;
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if ((s16)turn != 0) {
            TICK_801099DC(work->treadSound, 0xDB, 0x18)
        } else {
            work->treadSound = 0;
        }
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        HEAD_801099DC(aim * body > 0)
        work->head = (work->head + aim) & 0xFFF;
        ((void (*)(void *))Actor33_attack_pick)(actor);
    } else if (mode == 1) {
        if (!(work->flags & 0x10)) {
            return;
        }
        if (!(work->state & 8)) {
            body = AIM_801099DC(actor->angle, 0xC);
            actor->angle = (actor->angle + body) & 0xFFF;
        } else {
            body = 0;
        }
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        if (body != 0) {
            TICK_801099DC(work->treadSound, 0xDB, 0x18)
        } else {
            work->treadSound = 0;
        }
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        if (body != 0) {
            HEAD_801099DC(body * aim > 0)
        }
        work->head = (work->head + aim) & 0xFFF;
        actor->speed = 0xA0;
        TICK_801099DC(work->treadSound, 0xDB, 0x10)
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (!(hit & 0x3000)) {
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->fixed.y = actor->pos.y << 16;
        }
        if (hit & 0xF00) {
            actor->routine = 4;
            work->stun = 0x3C;
            return;
        }
        ((void (*)(void *))Actor33_attack_pick)(actor);
    } else if (mode == 2) {
        actor->angle = (actor->angle + (s8)actor->lean) & 0xFFF;
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        HEAD_801099DC(aim * (s8)actor->lean > 0)
        work->head = (work->head + aim) & 0xFFF;
        actor->speed = 0xA0;
        TICK_801099DC(work->treadSound, 0xDB, 0x18)
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *))Actor33_attack_pick)(actor);
    }
}
#undef AIM_801099DC
#undef SOUND_801099DC
#undef TICK_801099DC
#undef HEAD_801099DC

void Obj_move_by_heading(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Actor33_act_attack(void *);

/* Chases the player, body and head turning, until the timer at 0x32E runs out (then action 0).
 * When the player is in sight (work flag 0x10) it goes back to action 1 at once. */
void Actor33_act_chase(void *actor) {
    s32 headTurn;
    s32 heading;

    if (M2C_FIELD(actor, s16 *, 0x32E) != 0) {
        if ((M2C_FIELD(actor, u8 *, 0x333) & 0x18) == 0x18) {
            Sound_call2(0xDB, actor + 0x14);
        }
        heading = (M2C_FIELD(actor, u16 *, 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &Player_pos, M2C_FIELD(actor, u16 *, 0x56) & 0xFFF, 0xC)) & 0xFFF;
        M2C_FIELD(actor, u16 *, 0x56) = heading;
        headTurn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &Player_pos, (heading + M2C_FIELD(actor, s16 *, 0x32C)) & 0xFFF, 0xC);
        M2C_FIELD(actor, s16 *, 0x44) = 0xA0;
        M2C_FIELD(actor, s16 *, 0x32C) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x32C) + headTurn) & 0xFFF);
        Obj_move_by_heading(actor, 0xA0, 0, 0);
        M2C_FIELD(actor, s16 *, 0x32E) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x32E) - 1);
        if (M2C_FIELD(actor, u8 *, 0x332) & 0x10) {
            M2C_FIELD(actor, s8 *, 9) = 1;
            Actor33_act_attack(actor);
        }
    } else {
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0x330) = 0;
        Actor33_act_wait(actor);
    }
}

extern s16 Player_aim_point_y;
extern s16 D_800B5278;
M2C_UNK Vec_move_by_heading(void *, void *, s32, s32, s32, s32);
s32 Obj_bearing_flags_heading(void *, void *, void *, void *, s32);
void Obj_aim_velocity(void *, void *, s32);
u8 *Shot_alloc(void);
void Sound_call2(s32, s16 *);

/* Action 3: the head's shot. On the animation change it fires a shot of kind 1 that starts 192
 * units ahead of the muzzle and flies straight along the head's heading, slightly down, with a flash
 * effect; the player's aim point only serves as scratch space for the target. While the cooldown at
 * record 0x53 runs, a lost view of the player returns to the saved action and step. Once the
 * animation has ended it returns there too: the branch that would fire again needs record 0x52 to be
 * 0, and the only code that sets it writes 3. */
void Actor33_act_shoot(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x2E8;
    u8 *player = (u8 *)&Player_work;
    u8 *shot;
    u8 *flash;
    u8 *aim;

    body[0x48] = 0;
    if (actor[0xAD] != actor[0xAC]) {
        if (body[0x53] == 0) {
            Obj_anim_set_pose(actor, actor[0xAC], 0);
            actor[0xAD] = actor[0xAC];
            shot = Shot_alloc();
            if (shot != NULL) {
                Sound_call2(0xDD, (s16 *)(actor + 0x14));
                shot[0] = 3;
                shot[2] = 1;
                shot[4] = 0;
                shot[0xF] = 3;
                *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x188);
                *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x18A) - 0x41;
                *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x18C);
                *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                Vec_move_by_heading(shot + 0x14, shot + 0x1C, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 0xFFF, 0xC00, 0, 0);
                *(ActorVector *)(player + 0xC4) = *(ActorVector *)(shot + 0x14);
                aim = player + 0xC4;
                *(s32 *)(body + 0x30) = *(s16 *)(player + 0xC4) << 16;
                *(s32 *)(body + 0x34) = Player_aim_point_y << 16;
                *(s32 *)(body + 0x38) = D_800B5278 << 16;
                Vec_move_by_heading(aim, body + 0x30, (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 0xFFF, 0x2000, 0, 0);
                Player_aim_point_y += 0x50;
                Obj_aim_velocity(shot, aim, 0x30);
                flash = (u8 *)Effect_alloc();
                if (flash != NULL) {
                    flash[0] = 3;
                    flash[2] = 0xF;
                    flash[3] = 3;
                    flash[0xC] = 1;
                    *(s16 *)(flash + 0x1C) = *(s16 *)(shot + 0x14);
                    *(s16 *)(flash + 0x1E) = *(s16 *)(shot + 0x16);
                    *(s16 *)(flash + 0x20) = *(s16 *)(shot + 0x18);
                }
            }
        } else {
            body[0x53]--;
            if (!(Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 2)) {
                actor[0xAC] = 0;
                Obj_anim_set_pose(actor, 0, 0);
                actor[0xAD] = actor[0xAC];
                actor[0x9] = body[0x4C];
                actor[0xA] = body[0x4D];
                body[0x53] = 0x1E;
            }
        }
    } else if (*(s8 *)(actor + 0xA7) == -1) {
        if ((Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x44)) & 2) && body[0x52] == 0) {
            actor[0xAC] = 1;
            actor[0xAD] = 0;
            body[0x4E] |= 4;
            body[0x52]--;
        } else {
            actor[0xAC] = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor[0xAD] = actor[0xAC];
            actor[0x9] = body[0x4C];
            actor[0xA] = body[0x4D];
            body[0x53] = 0x1E;
        }
    }
}

/* Action 4, after running into a wall: drives backward while the timer lasts, with
   the tread sound, keeping to the floor. Then returns to action 1. */
void Actor33_act_back_away(u8 *actor) {
    s16 floorY;
    s8 soundTimer;
    u8 *body = actor + 0x2E8;

    if (M2C_FIELD(actor, s16 *, 0x32E) != 0) {
        soundTimer = M2C_FIELD(actor, s8 *, 0x330);
        if (soundTimer == 0) {
            Sound_call2(0xDB, actor + 0x14);
            M2C_FIELD(actor, s8 *, 0x330) = 0x30;
        } else {
            M2C_FIELD(actor, s8 *, 0x330) = soundTimer - 1;
        }
        Vec_move_by_heading(actor + 0x14, actor + 0x1C, M2C_FIELD(actor, s16 *, 0x56) + 0x800, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
        if (!(Obj_map_collide(actor) & 0x3000)) {
            floorY = Obj_ground_height_get(actor);
            M2C_FIELD(actor, s16 *, 0x16) = floorY;
            M2C_FIELD(actor, s32 *, 0x20) = (s32) (floorY << 0x10);
        }
        M2C_FIELD(body, s16 *, 0x46) = (s16) (M2C_FIELD(body, u16 *, 0x46) - 1);
        return;
    }
    M2C_FIELD(actor, s8 *, 9) = 1;
    M2C_FIELD(actor, s8 *, 0x336) = 0;
    M2C_FIELD(actor, s8 *, 0x33B) = 0;
}

/* Action 5, the reaction to heavy damage. Steps 0 and 1 slide it backward or forward
   for the frames counted at body 0x4B, losing speed; step 2 waits for its animation
   to end. Each then goes back to action 1. The actor is put on the floor unless the
   map test reports an up or down push. */
void Actor33_act_hurt(u8 *actor) {
    u8 *body = actor + 0x2E8;
    s32 y;

    body[0x48] = 0;
    switch (actor[0xA]) {
    case 0:
        if (body[0x4B] != 0) {
            body[0x4B]--;
            Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x56) + 0x800, *(s16 *)(actor + 0x44), 0, 0);
            *(s16 *)(actor + 0x44) -= 0xA;
        } else {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
        }
        break;
    case 1:
        if (body[0x4B] != 0) {
            body[0x4B]--;
            Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x44), 0, 0);
            *(s16 *)(actor + 0x44) -= 0xA;
        } else {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
        }
        break;
    case 2:
        if (actor[0xAD] != actor[0xAC]) {
            Obj_anim_set_pose(actor, actor[0xAC], 0);
            actor[0xAD] = actor[0xAC];
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0x9] = 1;
            body[0x4E] = 0;
            body[0x53] = 0;
            body[0x4A] &= ~4;
            actor[0xAC] = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor[0xAD] = actor[0xAC];
        }
        break;
    }
    if (!(Obj_map_collide(actor) & 0x3000)) {
        y = Obj_ground_height_get(actor);
        *(s16 *)(actor + 0x16) = y;
        *(s32 *)(actor + 0x20) = y << 16;
    }
}

#include "stage_w5_pos_8010a5b0.h"
void Obj_drops_spawn(u8 *, u8 *, u8 *);
void Obj_riders_release(u8 *);

/* Action 6, death: leaves a blast at its centre and throws out its pickups. Then it
   turns its own record into actor kind 0, variant 1, routine 1, placed at the point
   at 0x190 and moved back and up from there. */
void Actor33_act_die(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Pos_8010A5B0 *)(effect + 0x38) = *(Pos_8010A5B0 *)(actor + 0x188);
        Obj_drops_spawn(actor, actor + 0x180, effect);
    }
    Obj_riders_release(actor);
    actor[0] = 1;
    actor[2] = 0;
    actor[3] = 1;
    actor[4] = 1;
    *(s32 *)(actor + 8) = 0;
    *(s32 *)(actor + 0xC) = 0;
    *(Pos_8010A5B0 *)(actor + 0x14) = *(Pos_8010A5B0 *)(actor + 0x190);
    ((Actor_8010A5B0 *)actor)->fx = *(s16 *)(actor + 0x188) << 16;
    ((Actor_8010A5B0 *)actor)->fy = *(s16 *)(actor + 0x18A) << 16;
    ((Actor_8010A5B0 *)actor)->fz = *(s16 *)(actor + 0x18C) << 16;
    Obj_move_by_heading(actor, (M2C_UNK)-0x300, (M2C_UNK)-0x400, (M2C_UNK)0);
    *(Pos_8010A5B0 *)(actor + 0x54) = *(Pos_8010A5B0 *)(actor + 0x54);
}

s32 Obj_aim_bearing_flags(void *, void *, void *, void *);
M2C_UNK Actor33_gun_run(void *);
extern ActorVector Player_aim_point;

/* Attack choice of actor kind 0x33, called from action 1. If the player is near and in the head's
 * view cone and the cooldown is over, saves the action and step and goes to action 3 (the shot).
 * Unless it is in action 3: starts a burst when the player is in the body's cone, then runs the
 * burst routine. */
void Actor33_attack_pick(void *actor) {
    u8 action;
    u8 gunFlags;
    void *work;
    u8 *player;

    Player_aim_point = *(ActorVector *)&Player_pos;
    M2C_FIELD(actor, ActorVector *, 0xC4) = M2C_FIELD(actor, ActorVector *, 0x188);
    work = actor + 0x2E8;
    player = (u8 *)&Player_work;
    if (((u32) M2C_FIELD(actor, u32 *, 0x80) <= 0x7FFFFFU) && (M2C_FIELD(actor, u8 *, 6) & 0x80)) {
        if (Obj_bearing_flags_heading(actor, player, actor + 0x310, actor + 0x318, M2C_FIELD(actor, s16 *, 0x56) + M2C_FIELD(actor, s16 *, 0x32C)) & 2) {
            if (M2C_FIELD(actor, u8 *, 0x33B) == 0) {
                action = M2C_FIELD(actor, u8 *, 9);
                M2C_FIELD(actor, u8 *, 9) = 3U;
                M2C_FIELD(actor, u8 *, 0x334) = action;
                M2C_FIELD(actor, u8 *, 0x335) = (u8) M2C_FIELD(actor, u8 *, 0xA);
                M2C_FIELD(actor, u8 *, 0x336) = (u8) (M2C_FIELD(actor, u8 *, 0x336) | 4);
            } else {
                goto block_6;
            }
        } else if (M2C_FIELD(actor, u8 *, 0x33B) != 0) {
block_6:
            M2C_FIELD(work, u8 *, 0x53) = (u8) (M2C_FIELD(work, u8 *, 0x53) - 1);
        }
    }
    if (M2C_FIELD(actor, u8 *, 9) != 3) {
        M2C_FIELD(actor, ActorVector *, 0xC4) = M2C_FIELD(actor, ActorVector *, 0x180);
        if (Obj_aim_bearing_flags(actor, player, work + 0x28, work + 0x30) & 2) {
            gunFlags = M2C_FIELD(work, u8 *, 0x4E);
            if (!(gunFlags & 0xA)) {
                M2C_FIELD(work, u8 *, 0x4E) = (u8) (gunFlags | 2);
                M2C_FIELD(work, s8 *, 0x50) = 0x14;
                M2C_FIELD(work, s8 *, 0x4F) = 3;
                M2C_FIELD(work, s8 *, 0x51) = 0;
            }
        }
    }
    if (M2C_FIELD(actor, u8 *, 9) == 3) {
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        M2C_FIELD(work, s8 *, 0x52) = 3;
        M2C_FIELD(work, u8 *, 0x53) = 0U;
        M2C_FIELD(work, u8 *, 0x4E) = (u8) (M2C_FIELD(work, u8 *, 0x4E) & 0xF5);
        Actor33_act_shoot(actor);
    } else {
        Actor33_gun_run(actor);
    }
}

/* The gun burst. While bit 1 or 3 of the gun flags at body 0x4E is set it waits out
   two counters, then spawns a pair of shots, one to each side, and counts down the
   bursts at body 0x4F. When the player is near, the pair starts lower and closer
   together and shot field 0x66 is 0 instead of 0x80. */
s32 Actor33_gun_run(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x2E8;
    u8 *shot;
    s8 side;

    if (*(u32 *)(actor + 0x80) <= 0x1FFFFF) {
        body[0x54] = 1;
    } else {
        body[0x54] = 0;
    }
    if (body[0x4E] & 0xA) {
        if (body[0x50] == 0) {
            body[0x4E] |= 8;
            if (body[0x51] == 0) {
                body[0x51] = 5;
                if (body[0x4F] != 0) {
                    side = 1;
                    do {
                        shot = Shot_alloc();
                        if (shot != NULL) {
                            Sound_call2(0xEB, actor + 0x14);
                            shot[0] = 1;
                            shot[2] = 0x2E;
                            shot[3] = 0x42;
                            *(s16 *)(shot + 0x64) = *(s16 *)(actor + 0x56);
                            *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x188);
                            *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x18C);
                            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                            if (body[0x54] == 0) {
                                s32 y = *(u16 *)(actor + 0x18A) + 0x22;

                                *(s16 *)(shot + 0x66) = 0x80;
                                *(s16 *)(shot + 0x16) = y;
                                *(s32 *)(shot + 0x20) = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, 0x8F0);
                                } else {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, -0x8F0 & 0xFFFFF);
                                }
                            } else {
                                s32 y = *(u16 *)(actor + 0x18A) + 0x78;

                                *(s16 *)(shot + 0x66) = 0;
                                *(s16 *)(shot + 0x16) = y;
                                *(s32 *)(shot + 0x20) = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, 0x280);
                                } else {
                                    Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0, -0x280 & 0xFFFFF);
                                }
                            }
                        }
                    } while (--side >= 0);
                    body[0x4F]--;
                } else {
                    body[0x4E] &= 0xF5;
                }
            } else {
                body[0x51]--;
            }
        } else {
            body[0x50]--;
        }
    }
}

extern void (*Actor3B_mode_tbl[])(u8 *);
void Mem_copy_words(void *, void *, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Entry of the second turret actor. Saves last frame's position and turret angles,
   runs the routine for its mode, builds the model and draws the shadow. While flag 8
   at 0x36A is set it plays a sound as the turret turns, adds its hit sphere and
   clears the hit word. */
void Actor3B_main(u8 *actor) {
    u8 *body = actor + 0x308;
    s16 *pos = (s16 *)(actor + 0x14);

    *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
    *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x320);
    *(u16 *)(actor + 0x15E) = 0x4210;
    Actor3B_mode_tbl[actor[8]](actor);
    Mem_copy_words(actor + 0x310, (void *)0x1F800120, 8);
    Obj_model_build_yaw(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x50, 0x200, 0);
    }
    if (actor[0x36A] & 8) {
        if (*(s32 *)(actor + 0x5C) != *(s32 *)(actor + 0x320)) {
            if (*(s8 *)(actor + 0x370) == 0) {
                Sound_call2(0x147, pos);
                actor[0x370] = 0xA;
            } else {
                (*(s8 *)(actor + 0x370))--;
            }
        } else {
            actor[0x370] = 0;
        }
        *(ActorVector *)body = *(ActorVector *)(actor + 0x190);
        Hit_sphere_add(body, 0xA0, 0, 0x8000, actor[1], (s32 *)(body + 0x28),
                      *(u16 *)(body + 0x5C) | 0x04080000, 0, 0);
    }
    *(s32 *)(body + 0x28) = 0;
}

/* Mode 0 of the second turret actor: loads the model, clears the turret angles and
   work at 0x308, takes its contact attack and life from the parameter table and sets
   up its sight probe. */
void Actor3B_init(u8 *actor) {
    u8 value;
    s32 link;
    u16 size;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x328) = 0;
    size = *(u16 *)(actor + 0x328);
    link = *(s32 *)(actor + 0x80);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    actor[0x36A] = 8;
    *(s16 *)(actor + 0x366) = 0x28;
    *(s16 *)(actor + 0x34C) = 2;
    *(s16 *)(actor + 0x34E) = 9;
    *(s16 *)(actor + 0x350) = 4;
    *(s32 *)(actor + 0x310) = 0;
    *(s32 *)(actor + 0x314) = 0;
    *(s32 *)(actor + 0x318) = 0;
    *(s32 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x320) = 0;
    *(s32 *)(actor + 0x324) = 0;
    *(s32 *)(actor + 0x32C) = 0;
    *(s32 *)(actor + 0x330) = 0;
    *(s32 *)(actor + 0x334) = 0;
    actor[0x36C] = 0;
    actor[0x36B] = 0;
    actor[0x370] = 0;
    *(s16 *)(actor + 0x368) = size;
    ((s32 *)actor)[0x348 / 4] = link;
    *(s16 *)(actor + 0x364) = Actor_param_tbl[actor[2]][0xA];
    Sight_probe_init(actor + 0x338, 0xC, -0x60);
    value = Actor_param_tbl[actor[2]][8];
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    *(s16 *)(actor + 0x6E) = value << 4;
    *(s16 *)(actor + 0xB0) = value << 4;
    *(s16 *)(actor + 0xB2) = value << 4;
}

s32 Sight_probe_check_heading(void *, void *, s32);
extern void (*Actor3B_act_tbl[])(u8 *);

/* Mode 1 of the second turret actor. Notes whether the player is in sight along the
   turret's heading, takes off any damage (low 24 bits of the hit word), starts action
   3 when life is gone, then runs the action. */
void Actor3B_play(u8 *actor) {
    u8 *body = actor + 0x308;
    s32 damage;

    if (Sight_probe_check_heading(body + 0x30, actor, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) == 0) {
        body[0x62] &= ~0x10;
    } else {
        body[0x62] = (body[0x62] | 0x10) & ~4;
    }
    damage = *(s32 *)(body + 0x28) & 0xFFFFFF;
    if (damage != 0) {
        *(s16 *)(actor + 0x15E) = 0x7FFF;
        *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0x6E);
        *(s16 *)(actor + 0x6E) -= damage;
        body[0x62] |= 4;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[0x9] = 3;
            actor[0xA] = 0;
            body[0x62] &= ~8;
        } else {
            Sound_call2(0xA0, actor + 0x14);
        }
    }
    Actor3B_act_tbl[actor[0x9]](actor);
}

/* Mode 2: gives the actor's slot back. */
void Actor3B_free(void) {
    Actor_free();
}

void Actor3B_gun_pitch_move(void *);

/* Action 0 of actor kind 0x3B: waits. Remembers a sighting of the player for 0xB4 frames. When the
 * player is seen, is in range and in the view cone, goes to action 1 with three shots. While the
 * player is seen or has just hit it (flag 4), turns the head toward them and sets the gun pitch. */
void Actor3B_act_wait(void *actor) {
    s8 cooldown;
    u8 flags;
    u8 memory;
    void *work;
    u8 *player;

    work = actor + 0x308;
    player = (u8 *)&Player_work;
    cooldown = M2C_FIELD(actor, s8 *, 0x36C);
    if (cooldown != 0) {
        M2C_FIELD(actor, s8 *, 0x36C) = (s8) (cooldown - 1);
    }
    flags = M2C_FIELD(actor, u8 *, 0x36A);
    if (!(flags & 0x10)) {
        memory = M2C_FIELD(actor, u8 *, 0x36B);
        if (memory == 0) {
            M2C_FIELD(actor, u8 *, 0x36A) = (u8) (flags & 0xEF);
        } else {
            M2C_FIELD(actor, u8 *, 0x36B) = (u8) (memory - 1);
            M2C_FIELD(actor, u8 *, 0x36A) = (u8) (M2C_FIELD(actor, u8 *, 0x36A) | 0x10);
        }
    } else {
        M2C_FIELD(actor, u8 *, 0x36B) = 0xB4U;
        if ((u32) (M2C_FIELD(actor, s32 *, 0x80) + 0xFFFF7FFF) <= 0xA17FFEU) {
            Player_aim_point = *(ActorVector *)&Player_pos;
            M2C_FIELD(actor, ActorVector *, 0xC4) = M2C_FIELD(actor, ActorVector *, 0x190);
            if ((Obj_bearing_flags_heading(actor, player, actor + 0x34C, actor + 0x354, M2C_FIELD(actor, s16 *, 0x56) + M2C_FIELD(actor, s16 *, 0x322)) & 2) && (M2C_FIELD(actor, s8 *, 0x36C) == 0)) {
                M2C_FIELD(actor, s8 *, 9) = 1;
                M2C_FIELD(actor, s8 *, 0x36E) = 0;
                M2C_FIELD(actor, s8 *, 0x36D) = 3;
            }
        }
    }
    if (M2C_FIELD(work, u8 *, 0x62) & 0x14) {
        M2C_FIELD(work, s16 *, 0x1A) = (s16) (((u16) M2C_FIELD(work, s16 *, 0x1A) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, (M2C_FIELD(actor, s16 *, 0x56) + M2C_FIELD(work, s16 *, 0x1A)) & 0xFFF, 0x10)) & 0xFFF);
        Actor3B_gun_pitch_move(actor);
    }
}

extern s16 Player_pos_y;
extern s16 Player_pos_z;
s32 SquareRoot0(s32);
void Obj_throw_at_gravity(void *, void *, s32, s32, s32);
void *Effect_alloc(void);
s32 rcos(s32);
s32 rsin(s32);

/* Action 1: if shots are left, turns the head a little toward the player and throws a shot of kind
 * 1 under gravity, with a puff. The point aimed at is the player if in the view cone, else a
 * point straight ahead of the head at the player's distance. Then uses up one shot and goes to
 * action 2. */
void Actor3B_act_shoot(u8 *actor) {
    u8 *body = actor + 0x308;
    u8 *player = (u8 *)&Player_work;
    u8 *shot;
    u8 *flash;
    s32 cosine;
    s32 facing;

    if (*(s8 *)(body + 0x65) != 0) {
        facing = (*(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) & 0xFFF;
        *(s16 *)(body + 0x1A) = (*(u16 *)(body + 0x1A) + Vec_turn_step(actor + 0x14, player + 0x14, facing, 0x10)) & 0xFFF;
        shot = Shot_alloc();
        if (shot != NULL) {
            Sound_call2(0x148, actor + 0x14);
            shot[0] = 3;
            shot[2] = 1;
            shot[4] = 0;
            shot[0xF] = 3;
            *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x198);
            *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x19A);
            *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x19C);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
            *(ActorVector *)((u8 *)&Player_work + 0xC4) = *(ActorVector *)(player + 0x14);
            *(ActorVector *)(actor + 0xC4) = *(ActorVector *)(actor + 0x190);
            if (Obj_bearing_flags_heading(actor, player, body + 0x44, body + 0x4C, *(s16 *)(actor + 0x56) + *(s16 *)(body + 0x1A)) & 2) {
                Player_aim_point.x = *(s16 *)(player + 0x14);
                Player_aim_point_y = Player_pos_y - 0x50;
                D_800B5278 = Player_pos_z;
            } else {
                *(u32 *)(actor + 0x80) = SquareRoot0(*(u32 *)(actor + 0x80));
                cosine = rcos(*(s16 *)(actor + 0x56) + 0x800 + *(s16 *)(body + 0x1A));
                Player_aim_point.x = *(s16 *)(actor + 0x14) + ((rsin(*(s16 *)(actor + 0x56) + 0x800 + *(s16 *)(body + 0x1A)) * *(u32 *)(actor + 0x80)) >> 12);
                Player_aim_point_y = Player_pos_y - 0x50;
                D_800B5278 = *(s16 *)(actor + 0x18) + ((cosine * *(u32 *)(actor + 0x80)) >> 12);
            }
            Obj_throw_at_gravity(shot, player, *(s16 *)(body + 0x5E), 0, 0xAC);
            Actor3B_gun_pitch_move(actor);
            flash = (u8 *)Effect_alloc();
            if (flash != NULL) {
                flash[0] = 3;
                flash[2] = 0x83;
                flash[3] = 0;
                *(s16 *)(flash + 0x1C) = *(s16 *)(actor + 0x198);
                *(s16 *)(flash + 0x1E) = *(s16 *)(actor + 0x19A);
                *(s16 *)(flash + 0x20) = *(s16 *)(actor + 0x19C);
            }
        }
        body[0x66] = 0x46;
        body[0x65]--;
        actor[0x9] = 2;
    }
}

/* Action 2: the wait after a shot; keeps turning the head for a while. Then goes back to action 1
 * if shots are left, else reloads three, sets a cooldown and goes to action 0. */
void Actor3B_act_shoot_wait(void *actor) {
    u8 wait;
    void *work;
    s32 heading;
    u8 *player;

    work = actor + 0x308;
    player = (u8 *)&Player_work;
    if ((M2C_FIELD(actor, u8 *, 0x36A) & 0x14) && ((u8) M2C_FIELD(actor, u8 *, 0x36E) < 0x3CU)) {
        heading = M2C_FIELD(actor, s16 *, 0x56) + M2C_FIELD(actor, s16 *, 0x322);
        M2C_FIELD(actor, s16 *, 0x322) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x322) + Vec_turn_step(actor + 0x14, player + 0x14, heading & 0xFFF, 0x10)) & 0xFFF);
        Actor3B_gun_pitch_move(actor);
    }
    wait = M2C_FIELD(work, u8 *, 0x66);
    if (wait == 0) {
        if (M2C_FIELD(work, s8 *, 0x65) != 0) {
            M2C_FIELD(actor, s8 *, 9) = 1;
            return;
        }
        M2C_FIELD(work, s8 *, 0x65) = 3;
        M2C_FIELD(work, s8 *, 0x64) = 0x3C;
        M2C_FIELD(actor, s8 *, 9) = 0;
        return;
    }
    M2C_FIELD(work, u8 *, 0x66) = (u8) (wait - 1);
}

/* Action 3 of the second turret actor, death: leaves a blast at its body point and
   throws out its pickups. Variant 0 then turns its own record into actor kind 0,
   variant 1, routine 1 at that point; other variants go to mode 2.
   The test of actor after the move does nothing. It keeps actor in use past the call,
   as the original must have, so that the lines before it read through the saved
   register. */
void Actor3B_act3(u8 *actor) {
    u8 *blast = Effect_alloc();

    if (blast != NULL) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0x40;
        *(ActorVector *)(blast + 0x38) = *(ActorVector *)(actor + 0x190);
        Obj_drops_spawn(actor, actor + 0x180, blast);
    }
    if (actor[3] == 0) {
        actor[0] = 1;
        actor[2] = 0;
        actor[3] = 1;
        actor[4] = 1;
        *(s32 *)(actor + 0x8) = 0;
        *(s32 *)(actor + 0xC) = 0;
        *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x190);
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x190) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x192) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x194) << 16;
        Obj_move_by_heading(actor, -0x300, -0x400, 0);
        if (actor != NULL) {
            blast = NULL;
        }
    } else {
        actor[8] = 2;
    }
}

s32 Vec_throw_pitch(void *, void *, s32, s32, s32);
void Actor3B_gun_pitch_wrap_move(void *arg, s16 wanted, s16 current);
void Actor3B_gun_pitch_direct_move(void *, s32, s32);

/* Aims the gun's pitch at the player. A new launch pitch is worked out only when the
   distance to the player has changed; otherwise the pitch keeps stepping toward the
   stored one. A change that crosses the 0 angle is stepped through 0. */
void Actor3B_gun_pitch_move(void *arg) {
    u8 *actor = arg;
    u8 *body = actor + 0x308;
    u8 *player = (u8 *)&Player_work;
    s16 from;
    s16 to;

    if (*(s32 *)(actor + 0x348) == *(s32 *)(actor + 0x80)) {
        if (*(s16 *)(actor + 0x368) != *(s16 *)(actor + 0x328)) {
            to = *(s16 *)(actor + 0x328) & 0xFFF;
            from = *(s16 *)(actor + 0x368) & 0xFFF;
            if (from >= 0 && from < 0x800) {
                if (to >= 0x800 && to < 0xFFF) {
                    Actor3B_gun_pitch_wrap_move(actor, from, to);
                } else {
                    Actor3B_gun_pitch_direct_move(actor, from, to);
                }
            }
            if (from >= 0x800 && from < 0xFFF) {
                if (to >= 0 && to < 0x800) {
                    Actor3B_gun_pitch_wrap_move(actor, from, to);
                } else {
                    Actor3B_gun_pitch_direct_move(actor, from, to);
                }
            }
        }
    } else {
        from = *(s16 *)(actor + 0x328) & 0xFFF;
        *(ActorVector *)(player + 0xC4) = *(ActorVector *)&Player_pos;
        to = *(s16 *)(actor + 0x328) = *(s16 *)(actor + 0x368) = Vec_throw_pitch(actor + 0x198, player + 0xC4, *(s16 *)(actor + 0x366), 0, 0xAC) & 0xFFF;
        if (from >= 0 && from < 0x800) {
            if (to >= 0x800 && to < 0xFFF) {
                Actor3B_gun_pitch_wrap_limit(actor, from, to);
            } else {
                Actor3B_gun_pitch_direct_limit(actor, from, to);
            }
        }
        if (from >= 0x800 && from < 0xFFF) {
            if (to >= 0 && to < 0x800) {
                Actor3B_gun_pitch_wrap_limit(actor, from, to);
            } else {
                Actor3B_gun_pitch_direct_limit(actor, from, to);
            }
        }
    }
    *(s32 *)(body + 0x40) = *(s32 *)(actor + 0x80);
}

/* Steps the pitch toward the wanted one by 0x20 the way round through 0, or sets it
   when the two are within 0x20 as numbers. */
void Actor3B_gun_pitch_wrap_move(void *arg, s16 wanted, s16 current) {
    typedef struct { u8 pad0[0x328]; s16 angle; } Actor_8010B710;
    Actor_8010B710 *actor = arg;

    if (__builtin_abs(wanted - current) > 0x20) {
        if (current < wanted) {
            actor->angle = current - 0x20;
        } else {
            actor->angle = current + 0x20;
        }
    } else {
        actor->angle = wanted;
    }
}

/* Steps the pitch toward the wanted one by 0x20 without passing through 0, or sets it
   when the two are within 0x20. */
void Actor3B_gun_pitch_direct_move(arg, wanted, current)
    void *arg;
    s16 wanted;
    s16 current;
{
    typedef struct { u8 pad0[0x328]; s16 angle; } Actor_8010B768;
    Actor_8010B768 *actor = arg;

    if (__builtin_abs(wanted - current) > 0x20) {
        if (current < wanted) {
            actor->angle = current + 0x20;
        } else {
            actor->angle = current - 0x20;
        }
    } else {
        actor->angle = wanted;
    }
}

/* Gun pitch step when the old and new angles are in different halves of the circle: if they are
 * more than 0x20 apart, sets the pitch 0x20 from the old angle, the way round through 0. */
void Actor3B_gun_pitch_wrap_limit(WORK *actor, s16 old, s16 target) {
    s32 gap;

    gap = old - target;
    if (gap < 0) {
        gap = -gap;
    }
    if (gap >= 0x21) {
        actor->x328 = (target < old) ? old + 0x20 : old - 0x20;
    }
}

/* Gun pitch step when the old and new angles are in the same half of the circle: if they are more
 * than 0x20 apart, sets the pitch 0x20 from the old angle toward the new one. */
void Actor3B_gun_pitch_direct_limit(WORK *actor, s16 old, s16 target) {
    s32 gap;

    gap = old - target;
    if (gap < 0) {
        gap = -gap;
    }
    if (gap >= 0x21) {
        actor->x328 = (target < old) ? old - 0x20 : old + 0x20;
    }
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Frame routine of actor kind 0x4E: keeps last frame's positions and angles, runs the
 * routine of its mode, draws the shadow and steps the animation. The first frame only
 * counts itself and does not animate. */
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

/* Init: 100 above the floor, keeps that start point at 0x364, forward speed 0x10, random turn rate
 * (-8 to 7) and a random time (1 to 127 frames) to wander. */
void Actor4E_init(u8 *actor) {
    s32 startY;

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
    startY = Obj_ground_height_get(actor) - 0x64;
    *(s16 *)(actor + 0x16) = startY;
    *(s32 *)(actor + 0x20) = startY << 16;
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

void Actor4E_hover_move(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    Actor4E_hover_move(actor);
}

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_return(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *home = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, home, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            Actor4E_wander_set((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    Actor4E_hover_move((void *)work);
}

/* Mode 2: gives the actor's slot back. */
void Actor4E_free(void) {
    Actor_free();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void Actor4E_hover_move(SpinningActor *obj) {
    extern u16 Actor4E_bob_tbl[];
#define actor ((Actor_8010E820 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))Map_outside_check)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    bob = Actor4E_bob_tbl[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + bob;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + bob;
            actor->rise = 0x10;
        } else {
            actor->y += bob;
        }
    }
}
#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

extern s32 (*Actor62_mode_tbl[])();

/* Actor 0x62 each frame: keeps the last position and angles, runs the routine of its mode, steps
 * the animation (not on the frame byte 0xB is still 0), queues the shadow, and except in mode 7
 * queues it as a solid object. In play it keeps at +0x35C a point 30 above itself (reader not
 * found). Ends by clearing the hit word at +0x354. */
void Actor62_main(AnimActor *actor) {
    u8 *st;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    M2C_FIELD(actor, u8 *, 0xAD) = M2C_FIELD(actor, u8 *, 0xAC);
    Actor62_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (M2C_FIELD(actor, u8 *, 0xB) != 0) {
        Obj_anim_step((void *)actor);
    } else {
        M2C_FIELD(actor, u8 *, 0xB)++;
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x30, 0x200, 0);
    }
    if (actor->routine != 7) {
        Obj_solid_add((void *)actor, 2, -1, 0);
    }
    if (actor->routine == 1) {
        M2C_FIELD(st, AnimVector *, 0x14) = actor->pos;
        M2C_FIELD(st, u16 *, 0x16) -= 0x1E;
    }
    M2C_FIELD(st, s32 *, 0xC) = 0;
}

extern u8 D_80114728[];
extern u8 D_80114734[];
extern u16 Actor62_scale_tbl[];
typedef struct { u8 b[8]; } Bytes8_8010876C;

/* Sets up the actor with the size picked by byte 0xE. Variant 0 starts in mode 1 (walk about), 1 in
   mode 3 (wait for the player to come near), 2 in mode 7 (run off) and hidden. */
void Actor62_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x15C) = Actor62_scale_tbl[*(s8 *)(actor + 0xE)];
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(void **)(actor + 0x78) = D_80114734;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
    *(Bytes8_8010876C *)(actor + 0x36C) = *(Bytes8_8010876C *)(actor + 0x14);
    *(void **)(actor + 0x10) = D_80114728;
    *(s32 *)(actor + 0x350) = 0x7FFFFFFF;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    actor[8] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x348) = 0;
    *(s32 *)(actor + 0x354) = 0;
    *(s32 *)(actor + 0x358) = 0;
    switch (actor[3]) {
    case 0:
    default:
        Obj_anim_set(actor, 1, 0);
        actor[8] = 1;
        break;
    case 1:
        Obj_anim_set(actor, 3, 0);
        actor[8] = 3;
        break;
    case 2:
        Obj_anim_set(actor, 2, 0);
        actor[8] = 7;
        actor[0] &= 0xFD;
        break;
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor62_free(void) {
    Actor_free();
}
