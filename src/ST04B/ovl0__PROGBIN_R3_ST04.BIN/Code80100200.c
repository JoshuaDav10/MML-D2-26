#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_anim_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_80101E68(s8);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene09_step_tbl[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_8010C76C[])(u8 *);
extern void (*D_8010C7BC[])(u8 *);
extern void (*D_8010C858[])(u8 *);
extern void (*D_8010C8B4[])(u8 *);
extern void (*D_8010C920[])(u8 *);
extern void (*D_8010C930[])(u8 *);
extern void (*D_8010C93C[])(u8 *);
extern void (*D_8010C954[])(u8 *);
extern void (*D_8010C968[])(u8 *);
extern void (*D_8010C974[])(u8 *);
extern void (*Actor09_r4_mode_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_80111C9C[])(u8 *);
extern void (*Eve_work15_mode_tbl[])(u8 *);
extern void (*Eve_work16_mode_tbl[])(u8 *);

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
void func_8005DC10(s32);
void func_8010044C(void);
s32 Sce_flag_test(M2C_UNK);
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern s8 Area_change_pos_from_list;
extern s32 D_8010A8C8[];
extern s32 D_8010AA84[];
extern s8 D_8010AAA2;
extern s8 D_8010AABB;
extern s32 D_8010AC4C[];
extern u8 D_8010AC64[][0x28];
extern u8 D_8010AD54[][8];
extern s32 D_8010AD9C[];
extern StageAreaPicture Map_area_grids[];

/* Loads the resources of the current area and sets up its picture in the scratchpad. */
void Stage_area_enter(void) {
    s8 *current = &Game_area_no;
    s8 *player;
    s32 area;
    s32 handle;
    s32 index;
    s32 mode;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    Bg_init(D_8010A8C8[*current]);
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
    player = (s8 *)&Player_work;
    if (area == 0) {
        if (Sce_flag_test(6) != 0 && Sce_flag_test(0x2C) == 0) {
            D_8010AABB = 1;
        } else {
            D_8010AABB = 0;
        }
        if (Game_story_phase >= 7) {
            D_8010AAA2 = 0x1B;
        } else {
            D_8010AAA2 = 3;
        }
        current = &Game_area_no;
    }
    mode = Area_change_pos_from_list;
    index = *current;
    player[0x44E] = 0;
    handle = D_8010AA84[index];
    *(s32 *)0x1F800050 = D_8010AC4C[index];
    Obj_list_create(handle, mode);
    Area_look_load(D_8010AD54[D_8010AD9C[*current]], D_8010AC64[*current]);
    func_8005DC10(0);
    func_8010044C();
}

void Sce_exit_lock_set_list(void *, void *);
extern s32 Sce_area_step;
extern u8 D_8010AF44[];
extern u8 D_8010AF4C[][8];

/* Starts the area's event script, with story-flag overrides for the first room. */
void func_8010044C(void) {
    u8 *script = D_8010AF44;
    s8 *room = &Game_story_phase;

    Sce_exit_lock_set_list(script, D_8010AF4C[*room]);
    if (*room == 0) {
        if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(script, D_8010AF4C[13]);
        } else if (Sce_flag_test(0x46) != 0) {
            Sce_exit_lock_set_list(script, D_8010AF4C[12]);
        }
    }
    Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_8010AF2C[])();
extern s32 *D_8010AEEC[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_8010AF2C[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_8010AEEC[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

void Sce_flag_on(s32);
void Sce_flag_off(s32);
M2C_UNK func_8010207C(M2C_UNK);
void *Sce_actor_spawn_unslotted();
s32 func_80042238(void *);
extern struct PL_WORK2 Player_work;

typedef struct {
    u8 pad00[4];
    u8 state;
    u8 other;
} Event_80100594;
typedef struct { s16 x, y, z, pad; } Vec_80100594;
typedef struct {
    u8 pad00[0x14];
    Vec_80100594 pos;
    u8 pad1C[0xA8];
    Vec_80100594 home;
} Actor_80100594;
typedef struct { u8 bytes[0x14]; } Spawn_80100594;
typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 step;
    u8 pad0A[2];
    s32 phase;
    u8 pad10[8];
    s16 z;
    u8 pad1A[0x42E];
    u8 pose;
} Player_80100594;
#define PLAYER_80100594 ((Player_80100594 *)&Player_work)

/* Area set-up: picks the actor set from the story flags, then waits for the player to cross the line and sets flag 0x60F or 0x610. */
void func_80100594(void *arg) {
    extern Spawn_80100594 D_8010C9DC[];
    Event_80100594 *event = arg;
    Actor_80100594 *leader;
    Actor_80100594 *follower;
    Spawn_80100594 *spawn;

    switch (event->state) {
    case 0:
        ((void (*)(s32))Sce_flag_on)(0xD);
        ((void (*)(s32))Sce_flag_off)(0x16);
        if (((s32 (*)(s32))Sce_flag_test)(0xC)) {
            ((void (*)(s32))Sce_flag_on)(0x609);
            ((void (*)(s32))Sce_flag_on)(0x60A);
            ((void (*)(s32))Sce_flag_on)(0x60B);
            ((void (*)(s32))Sce_flag_on)(0x60C);
            ((void (*)(s32))Sce_flag_on)(0x60D);
        }
        if (((s32 (*)(s32))Sce_flag_test)(9)) {
            ((void (*)(s32))func_80101E68)(4);
            event->state = 0xFF;
            ((void (*)(s32))func_8010207C)(1);
        } else if (((s32 (*)(s32))Sce_flag_test)(0xF)) {
            ((void (*)(s32))func_80101E68)(4);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(6)) {
            ((void (*)(s32))func_80101E68)(3);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(1)) {
            ((void (*)(s32))func_80101E68)(0x21);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(0x20)) {
            ((void (*)(s32))func_80101E68)(0x22);
            ((void (*)(s32))func_8010207C)(2);
            ((void (*)(s32))func_8010207C)(3);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(0x46)) {
            ((void (*)(s32))func_80101E68)(2);
            if (!((s32 (*)(s32))Sce_flag_test)(0x20)) {
                spawn = D_8010C9DC;
                leader = ((void *(*)(void *))Sce_actor_spawn_unslotted)(&spawn[0]);
                follower = ((void *(*)(void *))Sce_actor_spawn_unslotted)(&spawn[1]);
                follower->home = leader->pos;
                follower = ((void *(*)(void *))Sce_actor_spawn_unslotted)(&spawn[2]);
                follower->home = leader->pos;
                ((void *(*)(void *))Sce_actor_spawn_unslotted)(&spawn[3]);
                event->state = 0xA;
            } else {
                event->state = 0xFF;
            }
        } else if (((s32 (*)(s32))Sce_flag_test)(0xC)) {
            ((void (*)(s32))func_80101E68)(1);
            event->state = 0xFF;
        } else {
            ((void (*)(s32))func_80101E68)(0);
            event->state = 0xFF;
        }
        break;
    case 0xA:
        if (PLAYER_80100594->z < 0xE00) {
            event->state = 0xB;
            event->other = PLAYER_80100594->step != 1;
        }
        break;
    case 0xB:
        if (((s32 (*)(void *))func_80042238)((void *)&Player_work)) {
            PLAYER_80100594->routine = 3;
            PLAYER_80100594->step = 0;
            PLAYER_80100594->pose = 0x30;
            PLAYER_80100594->phase = 0;
            if (event->other == 0) {
                ((void (*)(s32))Sce_flag_on)(0x60F);
            } else {
                ((void (*)(s32))Sce_flag_on)(0x610);
            }
            event->state = 0xC;
        }
        break;
    case 0xFF: /* Finished. */
        break;
    case 0xC:
        if (!((s32 (*)(s32))Sce_flag_test)(0x60F) && !((s32 (*)(s32))Sce_flag_test)(0x610)) {
            event->state = 0xA;
            event->other = 0;
        } else if (((s32 (*)(s32))Sce_flag_test)(0x20)) {
            ((void (*)(s32))func_8010207C)(2);
            ((void (*)(s32))func_8010207C)(3);
            ((void (*)(s32))func_80101E68)(0x1C);
            event->state = 0xFF;
        }
        break;
    }
}
#undef PLAYER_80100594

M2C_UNK func_8010207C(M2C_UNK);

/* Spawns the area's actors once, according to story flags. */
void func_80100890(u8 *actor) {
    if (actor[4] == 0) {
        if (Sce_flag_test(1) != 0) {
            func_80101E68(7);
            func_8010207C(1);
            func_8010207C(2);
        } else if (Sce_flag_test(0x46) != 0) {
            func_80101E68(7);
        } else {
            func_80101E68(Sce_flag_test(0xC) != 0 ? 6 : 5);
        }
        if (Sce_flag_test(0x22) != 0) {
            func_80101E68(0x36);
        }
        actor[4] = 0xFF;
    }
}

void func_80100948(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(24);
        evp->x4 = 0xFF;
    }
}

void func_8010098C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(11);
        evp->x4 = 0xFF;
    }
}

void func_801009D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(12);
        evp->x4 = 0xFF;
    }
}

void func_80100A14(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(47);
        evp->x4 = 0xFF;
    }
}

void func_80100A58(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(8);
        evp->x4 = 0xFF;
    }
}

void func_80100A9C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(13);
        evp->x4 = 0xFF;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AE0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80100AFC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(32);
        evp->x4 = 0xFF;
    }
}

void func_80100B40(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(12);
        evp->x4 = 0xFF;
    }
}

void func_80100B84(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(9);
        evp->x4 = 0xFF;
    }
}

void func_80100BC8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(14);
        evp->x4 = 0xFF;
    }
}

void func_80100C0C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(25);
        evp->x4 = 0xFF;
    }
}

void func_80100C50(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(16);
        evp->x4 = 0xFF;
    }
}

void func_80100C94(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(19);
        evp->x4 = 0xFF;
    }
}

void func_80100CD8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(48);
        evp->x4 = 0xFF;
    }
}

void func_80100D1C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(9);
        evp->x4++;
    }
}

void func_80100D68(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(14);
        evp->x4 = 0xFF;
    }
}

void func_80100DAC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(25);
        evp->x4 = 0xFF;
    }
}

void func_80100DF0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(16);
        evp->x4 = 0xFF;
    }
}

void func_80100E34(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(19);
        evp->x4 = 0xFF;
    }
}

void func_80100E78(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(48);
        evp->x4 = 0xFF;
    }
}

void func_80100EBC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(10);
        evp->x4 = 0xFF;
    }
}

void func_80100F00(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(15);
        func_80101E68(55);
        evp->x4 = 0xFF;
    }
}

void func_80100F4C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(26);
        evp->x4 = 0xFF;
    }
}

void func_80100F90(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(17);
        evp->x4 = 0xFF;
    }
}

void func_80100FD4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(20);
        evp->x4 = 0xFF;
    }
}

void func_80101018(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(49);
        evp->x4 = 0xFF;
    }
}

void func_8010105C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(10);
        evp->x4 = 0xFF;
    }
}

void func_801010A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(15);
        func_80101E68(55);
        evp->x4 = 0xFF;
    }
}

void func_801010EC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(26);
        evp->x4 = 0xFF;
    }
}

void func_80101130(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(17);
        evp->x4 = 0xFF;
    }
}

void func_80101174(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(20);
        evp->x4 = 0xFF;
    }
}

void func_801011B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(49);
        evp->x4 = 0xFF;
    }
}

void func_801011FC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(21);
        evp->x4 = 0xFF;
    }
}

void func_80101240(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(23);
        evp->x4 = 0xFF;
    }
}

void func_80101284(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(27);
        evp->x4 = 0xFF;
    }
}

void func_801012C8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(18);
        evp->x4 = 0xFF;
    }
}

void func_8010130C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(22);
        evp->x4 = 0xFF;
    }
}

void func_80101350(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(50);
        evp->x4 = 0xFF;
    }
}

void func_80101394(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(21);
        evp->x4 = 0xFF;
    }
}

void func_801013D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(23);
        evp->x4 = 0xFF;
    }
}

void func_8010141C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(27);
        evp->x4 = 0xFF;
    }
}

void func_80101460(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(18);
        evp->x4 = 0xFF;
    }
}

void func_801014A4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(22);
        evp->x4 = 0xFF;
    }
}

void func_801014E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(50);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8010207C(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010152C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_80101E68(0x1D);
        if (Sce_flag_test(0x22E) != 0) {
            func_8010207C(3);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80101588(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(35);
        evp->x4 = 0xFF;
    }
}

void func_801015CC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(38);
        evp->x4 = 0xFF;
    }
}

void func_80101610(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(41);
        evp->x4 = 0xFF;
    }
}

void func_80101654(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(44);
        evp->x4 = 0xFF;
    }
}

void func_80101698(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(51);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8010207C(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801016DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_80101E68(0x1e);
        if (Sce_flag_test(0x22E) != 0) {
            func_8010207C(3);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80101738(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(36);
        evp->x4 = 0xFF;
    }
}

void func_8010177C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(39);
        evp->x4 = 0xFF;
    }
}

void func_801017C0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(42);
        evp->x4 = 0xFF;
    }
}

void func_80101804(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(45);
        evp->x4 = 0xFF;
    }
}

void func_80101848(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(52);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8010207C(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010188C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_80101E68(0x1f);
        if (Sce_flag_test(0x22E) != 0) {
            func_8010207C(3);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801018E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(37);
        evp->x4 = 0xFF;
    }
}

void func_8010192C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(40);
        evp->x4 = 0xFF;
    }
}

void func_80101970(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(43);
        evp->x4 = 0xFF;
    }
}

void func_801019B4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(46);
        evp->x4 = 0xFF;
    }
}

void func_801019F8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(53);
        evp->x4 = 0xFF;
    }
}

void func_80101A3C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(56);
        evp->x4 = 0xFF;
    }
}

void func_80101A80(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(57);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101AC4(void) {
    if (Sce_flag_test(0x235) != 0) {
        Sce_flag_on(0x7E2);
        Sce_flag_on(0x7E3);
        Sce_flag_on(0x7E4);
        Sce_flag_on(0x7E5);
        Sce_flag_on(0x7E6);
        Sce_flag_on(0x7E7);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

s32 func_80101B24(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

void Scene09_main(u8 *work) {
    Scene09_step_tbl[work[0x4]](work);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_cue_reset();
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_8010BFCC;
extern M2C_UNK D_8010BFD4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101B80(void *arg0) {
    M2C_UNK *temp_a0;

    if (M2C_FIELD(arg0, u8 *, 6) == 0) {
        Sce_cue_reset();
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_8010BFD4;
        M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_8010BFCC;
        M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) + 1);
    }
    temp_a0 = M2C_FIELD(arg0, M2C_UNK **, 0xA4);
    if (M2C_FIELD(temp_a0, u8 *, 0) != 0xFF) {
        M2C_FIELD(temp_a0, M2C_UNK (**)(void *), 4)(arg0);
    }
}

void Vec_fixed_to_short(void *, void *);
void func_80042314(void *);
s32 rand(void);
extern u8 Camera_mode;

/* Opening of a scene: takes hold of the player and places them, keeps their mouth moving at random while they speak, then lets go when the talk ends. Also runs the event's own script step. */
void func_80101C1C(void *arg) {
    typedef struct { u8 kind; u8 pad1[3]; void (*run)(); } Step_80101C1C;
    typedef struct {
        u8 active;
        u8 pad1[5];
        u8 state;
        u8 pad7[5];
        s32 timer;
        u8 pad10[0x94];
        Step_80101C1C *script;
    } Event_80101C1C;
    typedef struct {
        u8 pad0[8];
        u8 mode;
        u8 step;
        u8 padA[0x9D];
        s8 animDone;
        u8 padA8[0x15];
        u8 flagsBD;
        u8 padBE[0x36A];
        s32 fixed[3];
        u8 pad434[4];
        s16 pos[4];
        s16 rot[4];
        u8 timer;
    } Player_80101C1C;
    extern Step_80101C1C D_8010BFD8[];
    extern u8 D_8010BFE8[];
#define PLAYER_80101C1C ((Player_80101C1C *)&Player_work)
    Event_80101C1C *event = arg;
    Player_80101C1C *player = PLAYER_80101C1C;

    switch (event->state) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player)) {
            ((void (*)(void))Sce_cue_reset)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            *(void **)&Sce_camera_script = D_8010BFE8;
            event->script = D_8010BFD8;
            PLAYER_80101C1C->mode = 3;
            PLAYER_80101C1C->step = 1;
            PLAYER_80101C1C->fixed[0] = 0xFFE00000;
            PLAYER_80101C1C->fixed[1] = 0xFFFF0000;
            PLAYER_80101C1C->fixed[2] = 0x1300000;
            PLAYER_80101C1C->flagsBD |= 0x10;
            ((void (*)(void *, void *))Vec_fixed_to_short)(player->fixed, player->pos);
            PLAYER_80101C1C->rot[0] = 0;
            PLAYER_80101C1C->rot[1] = 0;
            PLAYER_80101C1C->rot[2] = 0;
            PLAYER_80101C1C->timer = 0x30;
            event->timer = 0xA;
            event->state++;
            ((s32 (*)(s32, s32))MojiTaskExec2)(1, 0);
        }
        break;
    case 1:
        if (--event->timer < 0) {
            PLAYER_80101C1C->timer = 0x32;
            event->state++;
        }
        if (*(s32 *)&Moji_flag >= 0) {
            *(u8 *)&Camera_mode = 1;
            event->active = 0;
            ((void (*)(void *))func_80042314)(player);
        }
        break;
    case 2:
        if (PLAYER_80101C1C->animDone < 0) {
            event->timer = (((s32 (*)(void))rand)() & 0x1F) + 0x10;
            event->state--;
        }
        if (*(s32 *)&Moji_flag >= 0) {
            *(u8 *)&Camera_mode = 1;
            event->active = 0;
            ((void (*)(void *))func_80042314)(player);
        }
        break;
    }
    if (event->state != 0 && event->script->kind != 0xFF) {
        event->script->run(event);
    }
}
#undef PLAYER_80101C1C

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E40(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_st03_model_set.h"
extern u8 *Scene_actors[];
extern u32 D_8010AFBC;
extern St03ModelSet D_8010C010[];
extern u8 *D_80111D98[];

/* Loads every model of a set, records its pointer and marks its slot bit. */
void func_80101E68(s8 set) {
    St03ModelSet *models;
    s16 i;
    s32 id;
    u8 *model;

    models = &D_8010C010[set];
    D_8010AFBC = 0;
    for (i = 0; i < models->count; i++) {
        id = models->entries[i].id;
        Sce_actor_spawn(&models->entries[i]);
        model = D_80111D98[id] = Scene_actors[id];
        model[6] &= 0xDF;
        D_8010AFBC |= 0x80000000 >> id;
    }
}

extern u32 D_8010AFBC;
extern u8 *D_80111D98[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80101F58(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8010AFBC != 0; i++) {
        if (D_8010AFBC & (0x80000000 >> i)) {
            obj = D_80111D98[i];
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
            D_8010AFBC &= ~(0x80000000 >> i);
        }
    }
}

/* Fires a pending actor event once and clears its slot bit. */
M2C_UNK func_8010207C(slot)
    s8 slot;
{
    u8 *actor;
    s32 kind;

    if (D_8010AFBC & (0x80000000U >> slot)) {
        actor = D_80111D98[slot];
        kind = Obj_class_from_id(actor[1]);
        if (kind == 0x20 || kind == 0x60) {
            actor[8] = 2;
            (*(void (****)(u8 *))0x1F800058)[actor[2]][actor[4]](actor);
        }
        D_8010AFBC &= ~(0x80000000U >> slot);
    }
}

void Npc_main(u8 *work) {
    Npc_mode_tbl[work[0x8]](work);
}

extern u8 D_8010C730[];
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
    actor->table = D_8010C730;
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

extern ActorParams D_8010C1E0[];
s32 func_80104AC4(struct ACTOR_WORK *, s16, s32);
void func_8010491C(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_8010C1E0[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104AC4((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010491C(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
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
extern PL_WORK2 Player_work;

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
s32  func_80063BC8(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

void Npc_free(void) {
    Actor_free();
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act0(u8 *work) {
    D_8010C76C[work[0xa]](work);
}

extern u8 D_8010C77C[][16];

s32 func_80104A24(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80102570(StageNpc *npc) {
    u8 *waits = D_8010C77C[npc->param0 & 3];

    npc->action = func_80104A24(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80104984(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_801025E0(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80104984(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102654(void *arg0) {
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

void func_801026BC(WORK *p) {
    if (p->xA7 < 0) {
        p->xA = 0;
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act1(u8 *work) {
    D_8010C7BC[work[0xa]](work);
}

s32 func_80104A74(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80102714(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80104A74(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010C7E8[], D_8010C828[], D_8010C848[];
s32 func_80104A34(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_8010276C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010C828;
    u8 *choices = D_8010C7E8 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80104A34(actor->kind);
        actor->speed = func_80104A74(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80104A24(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80104A34(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010C848;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_801028D0(NpcActor *actor) {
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
    } else if (func_80104AC4((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80104A24(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

void func_801029B4(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_801029DC(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = 1;
        w->x35C = 1 - w->x35C;
        w->x35E = w->x366 - w->x35E;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

s16 Angle_turn_step(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80102A58(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80104A24(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80102AD4(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80104984(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102B38(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A24(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A34(temp_a0_2);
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

void func_80102C20(WORK *w) {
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
void func_80102CDC(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80104AC4(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A34(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80102D80(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80104A34(npc->kind);
    }
}

/* Action 3: the attack from close range, made without moving from the spot. Runs the
   step routine. */
void Npc_act2(u8 *work) {
    D_8010C858[work[0xa]](work);
}

void func_80102E00(WORK *w) {
    w->x35C = 0;
    w->x35E = 0;
    w->x362 = 0;
    w->x46 = 0;
    w->x48 = 0;
    w->x366 = w->xE * 8;
    w->x360 = w->x366;
    w->xA++;
}

extern u8 D_8010C874[], D_8010C884[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010C884 holds sixteen delays for each. */
void func_80102E34(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010C884;

    switch (D_8010C874[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80104A74(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80104A74(actor, 1);
            actor->action = func_80104A34(actor->kind);
        }
        delays = D_8010C884;
        break;
    case 1:
        actor->action = func_80104A24(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80104A34(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80102FA0(NpcActor *actor) {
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
    } else if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80104A24(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_80103174(u8 *work) {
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
        if ((u8)func_80104AC4((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_80104A24(work[2]);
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

void func_801032A4(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

void func_801032CC(WORK *w) {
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
void func_80103374(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80104AC4(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A34(M2C_FIELD(arg0, u8 *, 2));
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
    D_8010C8B4[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010343C(StageNpc *npc) {
    npc->speedX = func_80104A74(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010C8D0[], D_8010C8E0[], D_8010C8F0[], D_8010C900[], D_8010C910[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80103498(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010C8E0;
        runChances = D_8010C900;
        delays = D_8010C910;
    } else {
        choices = D_8010C8D0;
        runChances = D_8010C8F0;
        delays = D_8010C910;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80104A74(actor, 2);
        } else {
            actor->action = func_80104A34(actor->kind);
            actor->speed = func_80104A74(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80104A24(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80104A74(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80104A34(actor->kind);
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
void func_801036C0(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

void func_80103860(WORK *p) {
    if (--p->x350 == 0) {
        p->xA = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103888(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80104AC4(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80104A24(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading((NpcActor *) arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80103930(WORK *w) {
    s16 turn = Angle_turn_step(w->targetAngle, w->angle, 0x40);

    if (turn == 0) {
        w->xA = w->x366;
    }
    w->angle = (w->angle + turn) & 0xFFF;
}

/* Prepares a half turn, after which step 1 follows. */
void func_80103994(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80104A34(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void Npc_act4(u8 *work) {
    D_8010C920[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80103A20(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104A24(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80103B0C(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80104984(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80104A24(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103BE0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A24(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A24(M2C_FIELD(arg0, u8 *, 2));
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
u8 func_80103C84(NpcActor *arg) {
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

u8 func_80103C84(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80103D08(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80103C84(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act5(u8 *work) {
    D_8010C930[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80103E08(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104A24(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80103EF4(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80104984(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80104A24(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80103FC8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80103C84(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void Npc_act6(u8 *work) {
    D_8010C93C[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_801040C8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80104A24(actor->kind);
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
void func_8010421C(StageNpc *npc) {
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
void func_8010426C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80104A24(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void Npc_act7(u8 *work) {
    D_8010C954[work[0x34b]](work);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010430C(NpcActor *actor) {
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
    actor->action = func_80104A24(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

void func_8010446C(ACTOR_WORK *work) {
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
void func_801044F4(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + Vec_turn_step(arg0 + 0x14, &Player_pos, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80104A24(M2C_FIELD(arg0, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

/* In main mode 3, restarts the message task and steps the counter back. */
void func_801045AC(void *arg) {
    u8 *work = arg;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        work[0x34B]--;
    }
}

void func_80104604(ACTOR_WORK *work) {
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
    D_8010C968[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_80104714(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

void func_801047FC(ACTOR_WORK *work) {
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &Player_work.x14, work->x56, work->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        work->xAC = 9;
        work->x348 &= ~4;
        work->x34B++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010487C(void *arg0) {
    s16 temp_s1;

    temp_s1 = Angle_turn_step(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80104A24(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_8010491C(UpdateActor *actor) {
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
s32 func_80104984(u8 kind) {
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

s32 func_80104A24(u8 a) {
    return a == 0x11;
}

/* Return 0 for kinds 0x39, 0x4C and 0x4D, and 1 for every other kind. */
s32 func_80104A34(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_8010C6C0[];
/* Pick a height or size value for this actor kind. */
s32 func_80104A74(void *arg, s32 mode) {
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
    return D_8010C6C0[actor->kind];
}

s32 func_80104AC4(ACTOR_WORK *work, s16 arg1, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, work->x56, arg1 << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (work->x14 + ox - Player_work.x14);
    dz = range + (work->x18 + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

void func_80104B6C(u8 *work) {
    D_8010C974[work[0x8]](work);
}

void Sce_flag_on(s32);
void func_80104CB8(UpdateActor *);

/* Sets the actor up at its starting point and runs its first frame. */
void func_80104BA8(UpdateActor *actor) {
    u8 *state;
    ActorFixed start;

    actor->flags |= 2;
    state = (u8 *)actor + 0x368;
    if (actor->pad3[0] != 0) {
        Obj_model_set((s32)actor, (s32)((u8 *)actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(state, s16 *, 0) = 0;
    M2C_FIELD(state, s32 *, 4) = 0;
    start = actor->fixed;
    M2C_FIELD(state, s16 *, 0xC) = -0xDFC;
    M2C_FIELD(state, s16 *, 0x10) = 0xB90;
    M2C_FIELD(state, s16 *, 0xE) = 0;
    actor->rot.x = 0;
    actor->rot.z = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x78) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    actor->routine = 1;
    actor->step = 0;
    M2C_FIELD(actor, s16 *, 0xA) = 0;
    Obj_anim_set(actor, 2, 0);
    Sce_flag_on(0xF);
    func_80104CB8(actor);
}

void Actor_free(UpdateActor *);
extern void (*D_8010C980[])(UpdateActor *);

/* Saves last frame's placement, runs the current step and draws the actor. */
void func_80104CB8(UpdateActor *actor) {
    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x36A) = rand();
    D_8010C980[actor->step](actor);
    if (M2C_FIELD(actor, u16 *, 0x368) & 1) {
        Actor_free(actor);
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(actor, u16 *, 0x368) &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    func_80051B68(actor, 1, -1, 0x01000000);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_80104E08 alone has 144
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

void func_80104E08(void) {
    ((void (*)())Actor_free)();
}

void Sound_call(s32, s32, s32);
s32 MojiTaskExec2(s32, s32);
s16 Vec_turn_step(void *, void *, s16, s16);
extern s8 D_800B5221;

/* Walks the actor to its goal, playing its step sound and prompting the player. */
void func_80104E28(NpcActor *actor) {
    u8 *state = (u8 *)actor + 0x368;

    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->speed = 0x1C0;
        func_80063BC8((u8 *)actor + 0x14, 2, 0, (s8)actor->voice);
    case 1:
        actor->rot.y = (actor->rot.y + Vec_turn_step((u8 *)actor + 0x14, state + 0xC, actor->rot.y, 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed, 0, 0);
        if ((actor->pos.x - M2C_FIELD(state, s16 *, 0xC)) * (actor->pos.x - M2C_FIELD(state, s16 *, 0xC)) +
                (actor->pos.z - M2C_FIELD(state, s16 *, 0x10)) * (actor->pos.z - M2C_FIELD(state, s16 *, 0x10)) <
            0x800) {
            M2C_FIELD(state, u16 *, 0) |= 1;
        }
        break;
    }
    if ((s8)actor->pad66[0x40] == 1) {
        Sound_call(0x112, 0, 0);
    }
    if (D_800B5221 < 0 && !(M2C_FIELD(state, u16 *, 0) & 2)) {
        M2C_FIELD(state, u16 *, 0) |= 2;
        MojiTaskExec2(0, 0);
    }
}

extern void (*D_8010C984[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor09_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010C984[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

void Obj_anim_set(void *, s32, s32);

typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 step;
    u8 pad0A[0xA];
    s16 pos[4];
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xC];

    s16 turn;
} Actor_8010506C;
typedef struct {
    u8 state;
    u8 pad01[0x13];
    s16 pos[4];
    u8 pad1C[0xA1];
    u8 flags;
} Player_8010506C;

void func_801051EC();
s32 func_8010528C();
s32 func_801053BC();

/* Talk event: turns to the player, opens the message for this area, waits until it is closed and gives control back. */
void func_8010506C(void *arg) {
    Actor_8010506C *actor = arg;
    Player_8010506C *player = (Player_8010506C *)&Player_work;

    s16 turn;

    switch (actor->routine) {
    case 0:
        ((void (*)(void *))func_801051EC)(actor);
        actor->routine++;
        break;
    case 1:
        if (((s32 (*)(void *))func_8010528C)(actor)) {
            actor->routine++;
        }
        break;
    case 2:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, player->pos, actor->angle, actor->turn);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            ((s32 (*)(void *, s32, s32, s32))func_80063BC8)(actor->pos, 3, 0, func_801053BC());
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (*(s8 *)&Talk_work == 0) {
            Camera_shot_end();
            actor->routine++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            player->flags &= ~0x40;
            player->state |= 2;
            actor->routine = 1;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
}

extern M2C_UNK D_8010C98C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801051EC(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    Obj_model_set((s32) arg0, arg0 + 3);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_8010C98C;
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80111D50;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010528C(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80111D50.x = actor->head.x;
        D_80111D50.y = actor->head.y - 0x20;
        D_80111D50.z = actor->head.z;
        Camera_shot_start(&D_80111D50, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

// Picks a message number from the area and the scenario flags. 0 means none.
s32 func_801053BC(void) {
    s32 message = 0;

    switch (Game_story_phase) {
    case 0:
        if (!Sce_flag_test(0x20)) {
            if (Sce_flag_test(0x60E)) {
                message = 0x3F;
            } else {
                message = 0x3E;
            }
        } else {
            message = 0x40;
        }
        break;
    case 3:
        if (Sce_flag_test(0x211)) {
            message = 0;
        } else if (Sce_flag_test(0x20B)) {
            message = 0x20;
            Sce_flag_on(0x20C);
        } else {
            message = 0;
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        break;
    }
    return message;
}

void Actor09_r4_main(u8 *work) {
    Actor09_r4_mode_tbl[work[0x8]](work);
}

#include "stage_st04_box.h"
extern u8 D_8010C9C0[];
void Obj_anim_set(void *, s32, s32);
void Vec_move_by_heading(void *, St04Fix *, s32, s32, s32, s32);
void Actor09_r4_play(u8 *);

/* Initialises the enemy and picks its first target position. */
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
    *(u8 **)(actor + 0x10) = D_8010C9C0;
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

s32 func_80105A8C();

/* Per-frame update of the actor: saves last frame's state, runs the current routine, returns to routine 0 when told to, then animates, draws and shades it. */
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
        ((void (*)(void *))func_80105A8C)(actor);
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
        ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor09_r4_free alone has 144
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

void Actor09_r4_free(void) {
    ((void (*)())Actor_free)();
}

#define TURN ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)
/* Turns to face the home point, then waits before acting. */
void Actor09_r4_act0(u8 *actor) {
    u8 *state = actor + 0x348;
    s32 turn;

    switch (actor[0xA]) {
    case 2:
        break;
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
        if (TURN(actor + 0x14, state + 0xC, *(s16 *)(actor + 0x56), 0x800) < 0) {
            turn = -TURN(actor + 0x14, state + 0xC, *(s16 *)(actor + 0x56), 0x800);
        } else {
            turn = TURN(actor + 0x14, state + 0xC, *(s16 *)(actor + 0x56), 0x800);
        }
        *(s16 *)(actor + 0x64) = (u32)turn >> 3;
        *(s16 *)(state + 4) = 0x1E;
    case 1:
        turn = TURN(actor + 0x14, state + 0xC, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if ((s16)turn == 0) {
            *(u16 *)state |= 2;
            actor[0xA]++;
        }
        break;
    }
}
#undef TURN

#define TURN ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)
extern struct PL_WORK2 Player_work;
extern u8 Scene_work;

/* Turns to the player, shoots, recovers and clears up once the scene ends. */
void Actor09_r4_act1(u8 *actor) {
    u8 *state = actor + 0x348;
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
        *(s16 *)(state + 4) = (*(u16 *)(state + 2) & 0x3F) + 8;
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

extern s8 Game_stage_no;
extern u8 Scene_step;
void Sce_event_start(s32);

/* Releases the shared helper if this actor owns it and restarts the music. */
s32 func_80105A8C(NpcActor *actor) {
    NpcActor *owner = Player_examine_obj;

    if (owner == actor) {
        ((u8 *)owner)[9] = 1;
        *(u16 *)((u8 *)owner + 0xA) = 0;
        *(u16 *)((u8 *)owner + 0x348) &= 0xFFFD;
        Player_examine_obj = 0;
        if (Game_stage_no == 4) {
            Sce_event_start(9);
            Scene_step = 1;
        } else {
            Sce_event_start(0x1D);
            Scene_step = 0;
        }
    }
    return 1;
}

extern void (*D_8010C9CC[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor0D_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010C9CC[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

void Sce_flag_off(s32);
M2C_UNK Sound_call2(M2C_UNK, void *);
void func_80042314(void *);
void func_80106048(u8 *);

typedef struct { s16 x, y, z, pad; } Vec16_80105C08;
typedef struct { s32 x, y, z, pad; } Vec32_80105C08;

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 talking;
    u8 timer;
    u8 padB[9];
    Vec16_80105C08 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x56 - 0x46];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnSpeed;
    u8 pad66[0xA4 - 0x66];
    u8 frame;
    u8 padA5[0xC4 - 0xA5];
    Vec16_80105C08 target;
    u8 padCC[0x180 - 0xCC];
    Vec16_80105C08 head;
} Actor_80105C08;

typedef struct {
    u8 flags;
    u8 pad1[0x184 - 1];
    s32 speed;
    u8 pad188[0x428 - 0x188];
    Vec32_80105C08 fixed;
    Vec16_80105C08 pos;
} Player_80105C08;

/* Scene actor: waits for the scene's flags, turns toward its marks, opens
   the talks, sets the player on his place, walks off and removes itself. */
void func_80105C08(void *arg) {
    Actor_80105C08 *actor = arg;
    Player_80105C08 *player = (Player_80105C08 *)&Player_work;
    Vec16_80105C08 place;
    Vec32_80105C08 view;
    s16 turn;

    if (((s32 (*)(s32))Sce_flag_test)(0x618) != 0) {
        actor->state = 0x1A;
    }
    switch (actor->state) {
    case 0:
        ((void (*)(void *))func_80106048)(actor);
        actor->state++;
        break;
    case 1:
        if (((s32 (*)(s32))Sce_flag_test)(0x610) != 0) {
            view.x = actor->head.x;
            view.y = actor->head.y - 0x20;
            view.z = actor->head.z;
            place.x = -0xE10;
            place.y = -1;
            place.z = 0xE10;
            ((void (*)(void *, s32, s32, s32))Camera_shot_start)(&view, 0x100, ((s32 (*)(void *, void *))Vec_heading)(&place, &actor->pos) + 0x800, *(s32 *)&Camera_pitch);
            player->flags &= ~2;
            actor->state = 0xA;
        } else if (((s32 (*)(s32))Sce_flag_test)(0x60F) != 0) {
            actor->target.x = -0xE80;
            actor->target.y = -1;
            actor->target.z = 0x111D;
            actor->state = 0x14;
        }
        break;
    case 0xA:
        place.x = -0xE10;
        place.y = -1;
        place.z = 0x10CC;
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &place, actor->angle, actor->turnSpeed);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x4E);
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            player->pos.x = -0xE10;
            player->pos.y = -1;
            player->pos.z = 0xE10;
            player->fixed.x = player->pos.x << 16;
            player->fixed.y = player->pos.y << 16;
            player->fixed.z = player->pos.z << 16;
            player->speed = 0;
            actor->talking = 1;
            actor->state++;
        }
        break;
    case 0xB:
        if ((*(s32 *)&Moji_flag & 0x8000000) == 0) {
            ((void (*)(void))Camera_shot_end)();
            player->flags |= 2;
            actor->state++;
        }
        break;
    case 0xC:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->target, actor->angle, actor->turnSpeed);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *))func_80042314)(player);
            ((void (*)(s32))Sce_flag_off)(0x610);
            ((void (*)(s32))Sce_flag_on)(0x60E);
            actor->state = 1;
        }
        break;
    case 0x14:
        if (((s32 (*)(s32))Sce_flag_test)(0x612) != 0) {
            ((void (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 2, 0, 0x4A);
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            actor->talking = 1;
            actor->state++;
        }
        break;
    case 0x15:
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(s32))Sce_flag_on)(0x613);
            actor->state++;
        }
        break;
    case 0x16:
        if (((s32 (*)(s32))Sce_flag_test)(0x614) != 0) {
            ((void (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 2, 0, 0x4C);
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            actor->talking = 1;
            actor->state++;
        }
        break;
    case 0x17:
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(s32))Sce_flag_on)(0x615);
            actor->state++;
        }
        break;
    case 0x18:
        if (((s32 (*)(s32))Sce_flag_test)(0x20) != 0) {
            turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->target, actor->angle, actor->turnSpeed);
            actor->angle = (actor->angle + turn) & 0xFFF;
            if (turn == 0) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
                actor->speed = 0x140;
                actor->talking = 1;
                actor->timer = 0x28;
                actor->state++;
            }
        }
        break;
    case 0x19:
        if (--actor->timer == 0) {
            actor->state++;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            if (actor->frame == 3 || actor->frame == 0xA) {
                ((void (*)(s32, void *))Sound_call2)(0x10C, &actor->pos);
            }
        }
        break;
    case 0x1A:
        ((void (*)(void *))Actor_free)(actor);
        break;
    }
}

extern M2C_UNK D_8010C9D0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106048(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    Obj_model_set((s32) arg0, arg0 + 3);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_8010C9D0;
    Obj_anim_set(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 0;
}

extern void (*D_8010CA2C[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor0F_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010CA2C[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

RODATA_FILE(01);
void func_80106568();
void Camera_reset();
void func_80053AA4();
s32 Sce_skip_check();
extern u8 D_800BC730[];
extern u8 Camera_mode;

typedef struct { s16 x, y, z, pad; } Vec16_801061D8;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step, timer;
    u8 padB[9];
    Vec16_801061D8 pos;
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xA4 - 0x66];
    u8 frame;
    u8 padA5[0xC4 - 0xA5];
    Vec16_801061D8 goal;
} Actor_801061D8;

typedef struct {
    u8 flags;
    u8 pad1[0x13];
    Vec16_801061D8 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x442 - 0x58];
    s16 aim;
    u8 pad444[4];
    u8 turnTime;
} Player_801061D8;

typedef struct {
    u8 pad0[0x10];
    s32 x, y, z;
    u8 pad1C[0x24];
    s32 pitch, yaw, distance;
} Camera_801061D8;

#define actor ((Actor_801061D8 *)arg)
#define SAY_801061D8 ((s32 (*)(void *, s32, s32, s32))func_80063BC8)
#define ANIM_801061D8 ((void (*)(void *, s32, s32))Obj_anim_set)
#define TURN_801061D8 ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)

/* Scene of an actor who waits for the player, turns the camera and the player
   toward itself, says two lines, then turns away and walks off. Skipping the
   scene (Sce_skip_check) goes straight to the last step. */
void func_801061D8(void *arg) {
    Camera_801061D8 *camera = (Camera_801061D8 *)&D_800BC730;
    Player_801061D8 *player = (Player_801061D8 *)&Player_work;
    s16 turn;
    s32 unused[4];

    if (actor->state > 0x14 && ((s32 (*)(void))Sce_skip_check)() != 0) {
        Sce_flag_on(0x618);
        Sce_flag_on(0x20);
        ((void (*)(s32))func_80053AA4)(0);
        actor->state = 0x1D;
    }
    switch (actor->state) {
    case 0:
        ((void (*)(void *))func_80106568)(actor);
        actor->state++;
        break;
    case 1:
        if (Sce_flag_test(0x60F) != 0) {
            actor->goal.x = -0xCB8;
            actor->goal.y = -1;
            actor->goal.z = 0x111D;
            actor->state = 0x14;
        }
        break;
    case 20:
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        camera->x = 0xF2180000;
        camera->y = 0xFF380000;
        camera->z = 0x0BDB0000;
        camera->pitch = 0;
        camera->yaw = 0x01800000;
        camera->distance = 0x02000000;
        player->aim = (player->aim + TURN_801061D8(&player->pos, &actor->pos, player->angle, 0x800)) & 0xFFF;
        player->turnTime = 0x30;
        actor->state++;
        break;
    case 21:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            SAY_801061D8(&actor->pos, 2, 0, 0x48);
            ANIM_801061D8(actor, 8, 0);
            actor->step = 1;
            actor->state++;
        }
        break;
    case 22:
        if (*(s8 *)&Talk_work == 0) {
            Sce_flag_on(0x611);
            actor->state++;
        }
        break;
    case 23:
        if (Sce_flag_test(0x615) != 0) {
            SAY_801061D8(&actor->pos, 2, 0, 0x4D);
            ANIM_801061D8(actor, 8, 0);
            actor->step = 1;
            actor->state++;
        }
        break;
    case 24:
        if (*(s8 *)&Talk_work == 0) {
            actor->state++;
        }
        break;
    case 25:
        turn = TURN_801061D8(&actor->pos, &actor->goal, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->speed = 0x140;
            actor->timer = 0x14;
            actor->state++;
            Sce_flag_on(0x20);
        }
        break;
    case 26:
        if (--actor->timer == 0) {
            ANIM_801061D8(actor, 2, 0);
            actor->step = 0;
            actor->timer = 0x3C;
            actor->state++;
        }
        break;
    case 27:
        if (--actor->timer == 0) {
            actor->timer = 0x1E;
            actor->flags &= ~2;
            actor->state++;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            if (actor->frame == 3 || actor->frame == 10) {
                ((void (*)(s32, void *))Sound_call2)(0x10C, &actor->pos);
            }
        }
        break;
    case 28:
        if (--actor->timer == 0) {
            actor->state++;
        }
        break;
    case 29:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            Camera_mode = 1;
            ((void (*)(void))Camera_reset)();
            ((void (*)(void *))func_80042314)(player);
            player->flags |= 2;
            ((void (*)(void *))Actor_free)(actor);
        }
        break;
    }
}
#undef actor
#undef SAY_801061D8
#undef ANIM_801061D8
#undef TURN_801061D8

// Initialises the actor's model and height, then resets its step.
void func_80106568(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[9] = 0;
}

void Obj_anim_set_pose(UpdateActor *, s32, s32);
void Obj_anim_step_pose(UpdateActor *);
void Obj_model_build_yaw(UpdateActor *);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern void (*Actor13_r2_mode_tbl[])(UpdateActor *);

/* Per-frame update: runs the routine, animates, and draws the actor and its effect. */
void Actor13_r2_main(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x34A) = rand();
    Actor13_r2_mode_tbl[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (actor->prevAction != actor->action) {
        Obj_anim_set_pose(actor, actor->action, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *)0x1F800132 = M2C_FIELD(st, u16 *, 0x3E);
    Obj_model_build_yaw(actor);
    if (M2C_FIELD(st, u16 *, 0) & 8) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(st + 0xC, 0x20, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0x80);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
    func_80051B68(actor, 1, -1, 0);
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

void Sight_probe_init(void *, s32, s32);
extern u8 **Actor_param_tbl;
extern u8 D_8010CA64[];
extern u8 D_8010CA70[];

/* Sets up a new actor and picks its first routine by variant. */
void Actor13_r2_init(u8 *actor) {
    u8 **table;
    s32 kind;

    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    actor[0] |= 2;
    M2C_FIELD(actor, s16 *, 0x56) = (actor[0xC] << 9) & 0xE00;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x348) = 0x1E;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x35C) = 0;
    Sight_probe_init(actor + 0x36C, 0, -0x60);
    kind = actor[2];
    table = Actor_param_tbl;
    M2C_FIELD(actor, s16 *, 0x384) = 0;
    M2C_FIELD(actor, s16 *, 0x386) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = M2C_FIELD(actor, s16 *, 0xB0) = M2C_FIELD(actor, s16 *, 0x6E) = table[kind][8];
    M2C_FIELD(actor, u8 **, 0x78) = D_8010CA64;
    M2C_FIELD(actor, u8 **, 0x10) = D_8010CA70;
    switch (actor[3]) {
    case 0:
        actor[8] = 1;
        actor[9] = 2;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 1, 0);
        break;
    case 1:
        actor[8] = 5;
        actor[9] = 0;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 2:
        actor[8] = 4;
        actor[9] = 3;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    }
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
}

M2C_UNK func_80107850();
extern s32 (*Actor13_r2_act_tbl[])();

/* Runs the current step, counts down the delay and advances the step on request. */
void Actor13_r2_play(u8 *actor) {
    u8 *st = actor + 0x348;
    s16 delay;
    s8 unused;

    if (M2C_FIELD(st, u16 *, 0) & 0x10) {
        func_80107850(actor);
    }
    Actor13_r2_act_tbl[actor[9]](actor);
    delay = M2C_FIELD(actor, s16 *, 0x352);
    if (delay != 0) {
        M2C_FIELD(actor, s16 *, 0x352) = delay - 1;
    }
    if (M2C_FIELD(actor, u16 *, 0x348) & 1) {
        switch (actor[9]) {
        case 1:
            actor[9] = 4;
            break;
        case 2:
        case 4:
            actor[9] = 2;
            break;
        case 0:
            actor[9] = 0;
            break;
        }
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(st, u16 *, 0) &= 0xFFFE;
    }
}

// Per-frame update: run the current step, count a timer down, and on the "done" flag choose the next step.
void Actor13_r2_mode4(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    if (actor->state.flags & 0x10) {
        func_80107850(actor);
    }
    Actor13_r2_act_tbl[actor->step](actor);
    if (M2C_FIELD(actor, s16 *, 0x352) != 0) {
        M2C_FIELD(actor, s16 *, 0x352)--;
    }
    if (actor->state.flags & 1) {
        switch (actor->step) {
        case 5:
            actor->step = 3;
            break;
        case 3:
        case 4:
            func_801076F0(actor);
            break;
        case 1:
            actor->step = 4;
            break;
        case 0:
            actor->step = 0;
            break;
        }
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        state->flags &= ~1;
    }
}

M2C_UNK func_80107850();
extern s32 (*Actor13_r2_act_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Actor13_r2_mode5(void *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u16 *, 0x348) & 0x10) {
        func_80107850();
    }
    Actor13_r2_act_tbl[M2C_FIELD(arg0, u8 *, 9)](arg0);
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x352);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x352) = (s16) (temp_v0 - 1);
    }
    if (M2C_FIELD(arg0, u16 *, 0x348) & 1) {
        M2C_FIELD(arg0, u8 *, 9) = 0U;
        M2C_FIELD(arg0, s16 *, 0xA) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFE);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor13_r2_free alone has 144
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

void Actor13_r2_free(void) {
    ((void (*)())Actor_free)();
}

/* Holds still for thirty frames, then raises the done flag. */
void Actor13_r2_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x34C) = 0x1E;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

#include "stage_patrol_area.h"
s32 func_8004B414(NpcActor *);
s32 func_80048E6C(u8 *);
extern StagePatrolArea D_8010CA7C[];

/* Walks between patrol areas, turning back at drops and walls. */
void Actor13_r2_act2(NpcActor *actor) {
    u8 *st = (u8 *)actor + 0x348;
    s32 hit;
    s32 index;
    u32 x;
    u32 z;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->speed = 0x31;
        M2C_FIELD(actor, s16 *, 0x37C) = D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].x + (D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].width >> 1);
        M2C_FIELD(actor, s16 *, 0x37E) = 0;
        M2C_FIELD(actor, s16 *, 0x380) = D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].z + (D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].depth >> 1);
        M2C_FIELD(actor, s16 *, 0x350) = 0;
    case 1:
        actor->rot.y = (actor->rot.y + Vec_turn_step((u8 *)actor + 0x14, st + 0x34, actor->rot.y, 8)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed, 0, 0);
        hit = func_8004B414(actor);
        actor->pos.y = func_80048E6C((u8 *)actor);
        M2C_FIELD(actor, s32 *, 0x20) = actor->pos.y << 16;
        if ((actor->pos.y - M2C_FIELD(actor, s16 *, 0x2E) >= 0 ? actor->pos.y - M2C_FIELD(actor, s16 *, 0x2E) : M2C_FIELD(actor, s16 *, 0x2E) - actor->pos.y) > 0x20) {
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
            actor->pos.y = M2C_FIELD(actor, s16 *, 0x2E);
            M2C_FIELD(actor, s32 *, 0x20) = M2C_FIELD(actor, s32 *, 0x38);
        } else {
            if (hit & 0xF00) {
                actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
            }
            index = M2C_FIELD(st, u16 *, 0x3C);
            x = actor->pos.x - D_8010CA7C[index].x;
            z = actor->pos.z - D_8010CA7C[index].z;
            if (x < D_8010CA7C[index].width && z < D_8010CA7C[index].depth) {
                if (++M2C_FIELD(st, u16 *, 0x3C) >= 4) {
                    M2C_FIELD(st, u16 *, 0x3C) = 0;
                }
                M2C_FIELD(st, u16 *, 0) |= 1;
            }
        }
        break;
    }
}

/* Timed sequence of three animations, then flags the step as done. */
void Actor13_r2_act3(u8 *actor) {
    u8 *st = actor + 0x348;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x10;
        M2C_FIELD(actor, s16 *, 0x34C) = 0x14;
        M2C_FIELD(actor, s16 *, 0x350) = 0;
    case 1:
        if ((s16)--M2C_FIELD(st, u16 *, 4) >= 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 0x11;
        M2C_FIELD(st, u16 *, 4) = (M2C_FIELD(st, u16 *, 2) & 3) * 0x17;
    case 2:
        if ((s16)--M2C_FIELD(st, u16 *, 4) >= 0) {
            break;
        }
        actor[0xA] = 3;
        actor[0xAC] = 0x17;
        M2C_FIELD(st, u16 *, 4) = 0x14;
    case 3:
        if ((s16)--M2C_FIELD(st, u16 *, 4) < 0) {
            M2C_FIELD(st, u16 *, 0) |= 1;
        }
        break;
    }
}

#define actor ((Actor_80106F90 *)arg)
/* Side-step state: turns to a side, hops for a set time while swinging the angle, walks until time or a wall stops it, then turns back. */
void Actor13_r2_act5(void *arg) {
    typedef struct {
        u16 flags;
        u16 random;
        s16 timer;
        s16 duration;
        s16 count;
        u8 padA[0x32];
        s16 blocked;
        u16 swing;
    } Work_80106F90;
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[0x39];
        s16 speed;
        u8 pad46[0x10];
        u16 angle;
        u8 pad58[0x54];
        u8 action;
        u8 padAD[0x29B];
        Work_80106F90 work;
    } Actor_80106F90;
    Work_80106F90 *work = &actor->work;
    s32 hit;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->angle = (actor->angle + 0x10) & 0xF00;
        if (work->flags & 0x40) {
            actor->action = 0x12;
        } else {
            actor->action = 0x13;
        }
        work->timer = 0x27;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            if (work->flags & 0x40) {
                actor->angle = (actor->angle + 0x400) & 0xFFF;
                work->swing = 0xE53;
            } else {
                actor->angle = (actor->angle - 0x400) & 0xFFF;
                work->swing = 0x1AD;
            }
            actor->step = 2;
            actor->action = 0x14;
            actor->speed = 0x26;
            work->timer = work->duration = ((work->random & 3) + 1) << 5;
        } else {
            if (work->flags & 0x40) {
                work->swing -= 0xB;
            } else {
                work->swing += 0xB;
            }
            break;
        }
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (--work->timer < 0) {
            actor->step = 3;
            if (work->flags & 0x40) {
                actor->action = 0x13;
            } else {
                actor->action = 0x12;
            }
            work->blocked = 0;
            work->timer = 0x27;
        }
        if (hit & 0xF00) {
            actor->step = 3;
            if (work->flags & 0x40) {
                actor->action = 0x13;
                work->blocked = 1;
            } else {
                actor->action = 0x12;
                work->blocked = 2;
            }
            work->timer = 0x27;
        }
        break;
    case 3:
        if (--work->timer < 0) {
            actor->action = 0;
            if (work->flags & 0x40) {
                actor->angle = (actor->angle - 0x400) & 0xFFF;
            } else {
                actor->angle = (actor->angle + 0x400) & 0xFFF;
            }
            work->swing = 0;
            work->flags |= 1;
        } else {
            if (work->flags & 0x40) {
                work->swing += 0xB;
            } else {
                work->swing -= 0xB;
            }
        }
        break;
    }
}
#undef actor

extern u8 D_800A395A[];
extern s32 D_800A3964;
extern s32 D_800A3988;
extern s32 D_800A398C;
extern s32 D_800A3990;
extern s32 D_800A39D0;
extern s32 D_800A39D4;
extern s32 D_800A39D8;
extern u8 Player_status_flag;
extern u8 D_80111D60;
extern u8 D_80111D64;

/* Turns to face the player, talks, and restores the view afterwards. */
void Actor13_r2_act1(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s16 turn;
    s32 y;
    u8 saved0;
    u8 saved1;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        M2C_FIELD(actor, u16 *, 0x64) = (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, M2C_FIELD(actor, s16 *, 0x56), 0x800) < 0
                                                  ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, M2C_FIELD(actor, s16 *, 0x56), 0x800)
                                                  : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, M2C_FIELD(actor, s16 *, 0x56), 0x800)) >> 3;
        M2C_FIELD(st, s16 *, 0x3E) = 0;
        saved0 = D_800A395A[0];
        D_800A395A[0] = 0x10;
        *player &= 0xFD;
        saved1 = D_800A395A[1];
        D_800A395A[1] = 0xF0;
        D_800A39D0 = M2C_FIELD(actor, s16 *, 0x180);
        y = M2C_FIELD(actor, s16 *, 0x182);
        D_80111D60 = saved0;
        D_80111D64 = saved1;
        D_800A39D4 = y;
        D_800A39D8 = M2C_FIELD(actor, s16 *, 0x184);
        D_800A3988 = 0x100;
        D_800A398C = Vec_heading((ActorVector *)(player + 0x14), (ActorVector *)(actor + 0x14)) + 0x800;
        D_800A3990 = Camera_pitch;
        break;
    case 1:
        if (D_800A395A[0] != 0) {
            D_800A395A[0]--;
        }
        turn = Vec_turn_step(actor + 0x14, player + 0x14, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x64));
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF;
        if (turn == 0 && D_800A395A[0] == 1) {
            actor[0xA] = 2;
            actor[0xAC] = 8;
            MojiTaskExec2(0, M2C_FIELD(actor, s8 *, 0xD));
            M2C_FIELD(actor, u16 *, 0x34C) = 0x78;
        }
        break;
    case 2:
        if ((s16)--M2C_FIELD(actor, u16 *, 0x34C) < 0) {
            actor[0xAD] = 0xFF;
            M2C_FIELD(actor, u16 *, 0x34C) = 0x78;
        }
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[0xA] = 3;
        }
        break;
    case 3:
        if (D_800A395A[0] >= 0x10) {
            Player_examine_obj = 0;
            D_800A395A[0] = D_80111D60;
            D_800A395A[1] = D_80111D64;
            D_800A3988 = D_800A3964;
            Player_status_flag &= 0x7F;
            *player |= 2;
            M2C_FIELD(actor, u16 *, 0x348) |= 0x11;
        } else {
            D_800A395A[0]++;
        }
        break;
    }
}

/* Picks a destination, turns towards it and walks for a few frames. */
void Actor13_r2_act4(u8 *actor) {
    u8 *st = actor + 0x348;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        if (actor[3] == 0) {
            M2C_FIELD(actor, s16 *, 0x37C) = D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].x + (D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].width >> 1);
            M2C_FIELD(actor, s16 *, 0x37E) = 0;
            M2C_FIELD(actor, s16 *, 0x380) = D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].z + (D_8010CA7C[M2C_FIELD(actor, u16 *, 0x384)].depth >> 1);
        } else {
            M2C_FIELD(actor, s16 *, 0x37C) = M2C_FIELD(actor, u16 *, 0x14);
            M2C_FIELD(actor, s16 *, 0x37E) = 0;
            M2C_FIELD(actor, s16 *, 0x380) = M2C_FIELD(actor, u16 *, 0x18) - 0x100;
        }
        M2C_FIELD(actor, u16 *, 0x64) =
            (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, st + 0x34, M2C_FIELD(actor, s16 *, 0x56), 0x800) < 0
                      ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, st + 0x34, M2C_FIELD(actor, s16 *, 0x56), 0x800)
                      : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, st + 0x34, M2C_FIELD(actor, s16 *, 0x56), 0x800)) >> 3;
        M2C_FIELD(st, s16 *, 4) = 8;
        M2C_FIELD(st, s16 *, 8) = 0;
    case 1:
        if ((s16)--M2C_FIELD(st, u16 *, 4) <= 0) {
            M2C_FIELD(st, u16 *, 0) |= 1;
        }
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + Vec_turn_step(actor + 0x14, st + 0x34, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x64))) & 0xFFF;
        break;
    }
}

extern u8 D_8010CA9C[][3];

/* Picks the next step at random, weighted by the area's table. */
s32 func_801076F0(u8 *actor) {
    u8 *st = actor + 0x348;
    s16 sum = 0;
    s16 i;

    for (i = 0; i < 3; i++) {
        sum += D_8010CA9C[M2C_FIELD(actor, u16 *, 0x384)][i];
        if ((M2C_FIELD(actor, u16 *, 0x34A) & 0xF) < sum) {
            break;
        }
    }
    switch (i) {
    case 0:
        actor[9] = 3;
        break;
    case 1:
        actor[9] = 5;
        M2C_FIELD(st, u16 *, 0) |= 0x40;
        break;
    case 2:
        actor[9] = 5;
        M2C_FIELD(st, u16 *, 0) &= 0xFFBF;
        break;
    }
    return 1;
}

/* Applies pending damage to the actor and marks it defeated when health runs out. */
s32 func_801077E8(u8 *actor) {
    s32 hit = M2C_FIELD(actor, s32 *, 0x35C);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x18000000)) {
        M2C_FIELD(actor, u16 *, 0xB2) = M2C_FIELD(actor, u16 *, 0x6E);
        if ((s16)(M2C_FIELD(actor, u16 *, 0x6E) -= damage) <= 0) {
            M2C_FIELD(actor, u16 *, 0x348) = (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFD) | 4;
        }
        M2C_FIELD(actor, s16 *, 0x15E) = 0x7FFF;
    }
    return 1;
}

/* Makes the current target start reacting when it is this actor. */
s32 func_80107850(NpcActor *actor) {
    NpcActor *target = Player_examine_obj;

    if (target == actor) {
        target->step = 1;
        M2C_FIELD(target, s16 *, 0xA) = 0;
        Player_status_flag |= 0x80;
        M2C_FIELD(target, u16 *, 0x348) &= 0xFFEF;
    }
    return 1;
}

extern void (*D_8010CAA8[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor16_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010CAA8[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

void func_80107C24(u8 *actor);

/* Runs the actor's part in the scene: waits for story flags, places the player, speaks its two lines, then turns, walks off and removes itself. */
void func_80107990(void *arg) {
    typedef struct { s16 x, y, z, w; } Vec_80107990;
    typedef struct {
        u8 pad0[8];
        u8 state;
        u8 step;
        u8 timer;
        u8 padB[9];
        Vec_80107990 pos;
        u8 pad1C[0x28];
        s16 speed;
        u8 pad46[0x10];
        s16 angle;
        u8 pad58[0xC];
        s16 turnRate;
        u8 pad66[0x3E];
        u8 frame;
        u8 padA5[0x1F];
        Vec_80107990 goal;
    } Actor_80107990;
    typedef struct {
        u8 pad0[0x428];
        s32 fixedX, fixedY, fixedZ;
        u8 pad434[4];
        Vec_80107990 pos;
    } Player_80107990;
    Actor_80107990 *actor = arg;
    Player_80107990 *player = (Player_80107990 *)&Player_work;
    s16 turn;

    if (((s32 (*)(s32))Sce_flag_test)(0x618)) {
        actor->state = 0x1A;
    }
    switch (actor->state) {
    case 0:
        ((void (*)(void *))func_80107C24)(actor);
        actor->state++;
        break;
    case 1:
        if (((s32 (*)(s32))Sce_flag_test)(0x60F)) {
            player->pos.x = -0xE10;
            player->pos.y = -1;
            player->pos.z = 0xE10;
            player->fixedX = player->pos.x << 16;
            player->fixedY = player->pos.y << 16;
            player->fixedZ = player->pos.z << 16;
            actor->goal.x = -0xD80;
            actor->goal.y = -1;
            actor->goal.z = 0x111D;
            actor->state = 0x14;
        }
        break;
    case 20:
        if (((s32 (*)(s32))Sce_flag_test)(0x611)) {
            ((s32 (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 2, 0, 0x49);
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            actor->step = 1;
            actor->state++;
        }
        break;
    case 21:
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(s32))Sce_flag_on)(0x612);
            actor->state++;
        }
        break;
    case 22:
        if (((s32 (*)(s32))Sce_flag_test)(0x613)) {
            ((s32 (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 2, 0, 0x4B);
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 8, 0);
            actor->step = 1;
            actor->state++;
        }
        break;
    case 23:
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(s32))Sce_flag_on)(0x614);
            actor->state++;
        }
        break;
    case 24:
        if (((s32 (*)(s32))Sce_flag_test)(0x20)) {
            turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->goal, actor->angle, actor->turnRate);
            actor->angle = (actor->angle + turn) & 0xFFF;
            if (turn == 0) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
                actor->speed = 0x140;
                actor->step = 1;
                actor->timer = 0x28;
                actor->state++;
            }
        }
        break;
    case 25:
        if (--actor->timer == 0) {
            actor->state++;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            if (actor->frame == 3 || actor->frame == 10) {
                ((void (*)(s32, void *))Sound_call2)(0x10C, &actor->pos);
            }
        }
        break;
    case 26:
        ((void (*)(void *))Actor_free)(actor);
        break;
    }
}

// Initialises the actor's model and height, then resets its step.
void func_80107C24(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[9] = 0;
}

#include "stage_st03_pose.h"
extern void (*Shot0E_mode_tbl[])(u8 *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Saves the pose, runs the current routine and rebuilds the scaled matrix. */
void Shot0E_main(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0x2C) = *(St03Vec *)(actor + 0x14);
    *(St03Fix *)(actor + 0x34) = *(St03Fix *)(actor + 0x1C);
    *(St03Vec *)(actor + 0x5C) = *(St03Vec *)(actor + 0x54);
    *(s16 *)(actor + 0xBE) = rand();
    Shot0E_mode_tbl[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68(actor, 1, -1, 0x1000008);
}

extern u8 D_8010CAC0[];

/* Initialises the small hazard object. */
void Shot0E_init(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 4;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_8010CAC0;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern s32 Sce_flag_test(s32);
extern void (*Shot0E_act_tbl[])(u8 *);

/* Runs the current step and records the position, restarting when flagged. */
void Shot0E_play(u8 *actor) {
    if (Sce_flag_test(4)) {
        actor[0] |= 2;
    }
    Shot0E_act_tbl[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

void Shot0E_free(void) {
    Shot_free();
}

/* Holds still for thirty frames, then raises the done flag. */
void Shot0E_act0(u8 *actor) {
    u16 *state = (u16 *)(actor + 0xBC);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0xC0) = 0x1E;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

u8 *Effect_alloc(void);

typedef struct { s16 x, y, z, pad; } Vec16_80107FF4;
typedef struct { s32 x, y, z, pad; } Vec32_80107FF4;
typedef struct { s16 x, z, width, depth; } Area_80107FF4;

typedef struct {
    u16 flags;
    u16 kind;
    s16 timer;
    u8 pad6[2];
    s16 index;
} Work_80107FF4;

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 stage;
    u8 padB[4];
    u8 options;
    u8 pad10[4];
    Vec16_80107FF4 pos;
    Vec32_80107FF4 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 step;
    u8 pad4E[6];
    s16 tilt;
    s16 angle;
    s16 bank;
    u8 pad5A[0xBC - 0x5A];
    Work_80107FF4 work;
} Actor_80107FF4;

typedef struct {
    u8 active;
    u8 pad1;
    u8 kind;
    u8 mode;
    u8 pad4[0x18];
    s16 x, y, z;
} Puff_80107FF4;

/* Flies along a list of areas (one of two lists, by option 0x40), turning
   toward each in turn, slowing near it and stopping at the last one. Every
   fourth frame it leaves four puffs of smoke behind. */
void Shot0E_act1(void *arg) {
    extern Area_80107FF4 D_8010CACC[];
    extern Area_80107FF4 D_8010CAFC[];
    extern Vec16_80107FF4 D_8010CB24[][4];
    extern Vec32_80107FF4 D_80111D68;
    extern Vec16_80107FF4 D_80111D78;
    extern Vec16_80107FF4 D_80111D80;
    extern u8 D_80111D88;
    Actor_80107FF4 *actor = arg;
    Work_80107FF4 *work = &actor->work;
    Area_80107FF4 *area;
    Puff_80107FF4 *puff;
    s32 turn;
    u32 dx;
    u32 dz;
    s16 i;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        work->timer = 0x1E;
        actor->flags |= 2;
        if (actor->options & 0x40) {
            actor->speedX = 0;
            D_80111D88 = 4;
        } else {
            actor->speedX = 0x240;
            D_80111D88 = 5;
        }
        actor->step = 0x16;
        actor->speedZ = 0;
        work->index = 1;
    case 1:
        if (actor->options & 0x40) {
            area = &D_8010CAFC[work->index];
        } else {
            area = &D_8010CACC[work->index];
        }
        D_80111D78.x = area->x;
        D_80111D78.y = 0;
        D_80111D78.z = area->z;
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &D_80111D78, actor->angle, 0x20);
        actor->speedZ = turn * 4;
        actor->bank = (u16)(turn * 8) >> 4;
        actor->angle = (actor->angle + turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, 0, actor->speedZ);
        dx = actor->pos.x - (area->x - (area->width >> 1));
        dz = actor->pos.z - (area->z - (area->depth >> 1));
        if (dx < area->width && dz < area->depth) {
            if (work->index == D_80111D88) {
                work->flags |= 1;
                actor->speedX = 0;
                actor->speedY = 0;
                actor->speedZ = 0;
                actor->tilt = 0;
                actor->bank = 0;
            }
            work->index++;
        }
        D_80111D78.x -= actor->pos.x;
        D_80111D78.z -= actor->pos.z;
        if (D_80111D78.x * D_80111D78.x + D_80111D78.z * D_80111D78.z > 0x4000) {
            if (actor->speedX < 0x320) {
                actor->speedX += actor->step;
            }
        } else if (actor->speedX > 0x160) {
            actor->speedX -= actor->step;
        }
        break;
    }
    if ((*(u16 *)0x1F800002 & 3) == 0) {
        for (i = 0; i < 4; i++) {
            puff = ((void *(*)(void))Effect_alloc)();
            if (puff == NULL) {
                break;
            }
            puff->active = 1;
            puff->kind = 0x83;
            puff->mode = 1;
            D_80111D80 = actor->pos;
            D_80111D68 = actor->fixed;
            n = i * 8 + (work->kind & 3) * 32;
            ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&D_80111D80, &D_80111D68, actor->angle, (*(Vec16_80107FF4 *)(n + (u8 *)D_8010CB24)).x, (*(Vec16_80107FF4 *)(n + (u8 *)D_8010CB24)).y, (*(Vec16_80107FF4 *)(n + (u8 *)D_8010CB24)).z);
            puff->x = D_80111D80.x;
            puff->y = D_80111D80.y;
            puff->z = D_80111D80.z;
        }
    }
}

extern void (*Shot2C_mode_tbl[])(u8 *);

/* Runs the routine, remembers the position and draws the actor's shadow. */
void Shot2C_main(u8 *actor) {
    s32 unused[2];

    Shot2C_mode_tbl[actor[8]](actor);
    M2C_FIELD(actor, s32 *, 0xBC) = 0;
    M2C_FIELD(actor, ActorVector *, 0xAC) = M2C_FIELD(actor, ActorVector *, 0x14);
    Hit_sphere_add(actor + 0x14, 0x20, 0, 0x8000, actor[1], actor + 0xBC, 0x04000000, 0, 0x80);
    Shadow_queue_obj((UpdateActor *)actor, 0x14, 0x200, 0);
}

extern u8 D_8010CBA4[];

/* Initialises a thrown object: scaled matrix, spin and saved position. */
void Shot2C_init(u8 *actor) {
    s32 scale[4];
    s32 *matrix;
    s32 turn;

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    matrix = (s32 *)(actor + 0x8C);
    turn = ((signed char *)actor)[0xF];
    M2C_FIELD(actor, s16 *, 0x54) = 0x400;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    M2C_FIELD(actor, s16 *, 0x56) = turn << 4;
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(matrix, scale);
    M2C_FIELD(actor, s16 *, 0x64) = 0x200;
    M2C_FIELD(actor, s16 *, 0x44) = 0;
    M2C_FIELD(actor, s16 *, 0x46) = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s16 *, 0x4C) = 0;
    M2C_FIELD(actor, s16 *, 0x4E) = 0;
    M2C_FIELD(actor, s16 *, 0x50) = 0;
    M2C_FIELD(actor, s16 *, 0x66) = 0x80;
    M2C_FIELD(actor, s32 *, 0xC8) = 0;
    M2C_FIELD(actor, s32 *, 0xC4) = 0;
    M2C_FIELD(actor, s32 *, 0xC0) = 0;
    M2C_FIELD(actor, s32 *, 0xBC) = 0;
    M2C_FIELD(actor, s32 *, 0xB4) = 0x808080;
    M2C_FIELD(actor, ActorFixed *, 0x34) = M2C_FIELD(actor, ActorFixed *, 0x1C);
    M2C_FIELD(actor, ActorVector *, 0x2C) = M2C_FIELD(actor, ActorVector *, 0x14);
    M2C_FIELD(actor, u8 **, 0x78) = D_8010CBA4;
    func_8004B414((NpcActor *)actor);
    actor[0x74] = 0;
    actor[8]++;
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void Vec_fixed_to_short(void *, void *);
s32 func_80108794(u8 *actor);
void func_801088BC(u8 *);
s32 rcos(s32);
s32 rsin(s32);
extern s16 Player_heading;

/* Spins the thrown object and, when it lands, bounces it off away from the camera. */
void Shot2C_play(u8 *actor) {
    s32 scale[4];
    s32 speed;
    s32 lift;
    s16 *angle;
    s32 unused[2];

    M2C_FIELD(actor, ActorFixed *, 0x34) = M2C_FIELD(actor, ActorFixed *, 0x1C);
    M2C_FIELD(actor, ActorVector *, 0x2C) = M2C_FIELD(actor, ActorVector *, 0x14);
    func_801088BC(actor);
    if (actor[0xA] != 0) {
        actor[0x74] = 1;
        M2C_FIELD(actor, u16 *, 0x54) = (M2C_FIELD(actor, u16 *, 0x54) + M2C_FIELD(actor, u16 *, 0x64)) & 0xFFF;
        M2C_FIELD(actor, s16 *, 0x58) = 0;
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + M2C_FIELD(actor, u16 *, 0x66)) & 0xFFF;
    } else {
        actor[0x74] = 0;
    }
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80108794(actor);
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x20000000) {
        angle = &Player_heading;
        speed = (rand() & 0xF) + 0x20;
        lift = (rand() & 0xF) + 0x28;
        M2C_FIELD(actor, s16 *, 0x44) = (-rsin(*angle) * speed) >> 4;
        M2C_FIELD(actor, s16 *, 0x46) = -lift << 8;
        M2C_FIELD(actor, s16 *, 0x48) = (-rcos(*angle) * speed) >> 4;
        M2C_FIELD(actor, s16 *, 0x4E) = 0x300;
        actor[0xA] = 1;
        Sound_call2(0x138, actor + 0x14);
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

void func_8004AC8C(void *, s32);

/* Handles the thrown object hitting the ground or a wall; returns 1 when it comes to rest. */
s32 func_80108794(u8 *actor) {
    s32 hit;
    s32 speed;
    s32 rested = 0;

    hit = func_8004B414((NpcActor *)actor);
    if (hit != 0) {
        if (hit & 0x1000) {
            if (M2C_FIELD(actor, s16 *, 0x46) >= 0) {
                if (M2C_FIELD(actor, s16 *, 0x46) > 0xA00) {
                    goto bounce;
                }
                rested = 1;
            } else {
                if (-M2C_FIELD(actor, s16 *, 0x46) <= 0xA00) {
                    rested = 1;
                } else {
                    goto bounce;
                }
            }
            M2C_FIELD(actor, s16 *, 0x44) = 0;
            M2C_FIELD(actor, s16 *, 0x46) = 0;
            M2C_FIELD(actor, s16 *, 0x48) = 0;
            M2C_FIELD(actor, s16 *, 0x4C) = 0;
            M2C_FIELD(actor, s16 *, 0x4E) = 0;
            M2C_FIELD(actor, s16 *, 0x50) = 0;
            actor[0xA] = 0;
            M2C_FIELD(actor, s16 *, 0x54) = 0x400;
            Sound_call2(0x13A, actor + 0x14);
            goto pushed;

        bounce:
            do {
                speed = __builtin_abs(M2C_FIELD(actor, s16 *, 0x46) * 160);
            } while (0);
            M2C_FIELD(actor, s16 *, 0x46) = (u32)speed >> 8;
            M2C_FIELD(actor, s16 *, 0x44) >>= 1;
            M2C_FIELD(actor, s16 *, 0x48) >>= 1;
            Sound_call2(0x139, actor + 0x14);
        } else {
            Sound_call2(0x13B, actor + 0x14);
        }
    pushed:
        func_8004AC8C(actor + 0x44, hit);
    }
    return rested;
}

/* Accelerates the thrown object, limits its speed and moves it. */
void func_801088BC(u8 *actor) {
    M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
    M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
    M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
    if (M2C_FIELD(actor, s16 *, 0x44) < -0x6000) {
        M2C_FIELD(actor, s16 *, 0x44) = -0x6000;
    } else if (M2C_FIELD(actor, s16 *, 0x44) > 0x6000) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x6000;
    }
    if (M2C_FIELD(actor, s16 *, 0x46) < -0x6000) {
        M2C_FIELD(actor, s16 *, 0x46) = -0x6000;
    } else if (M2C_FIELD(actor, s16 *, 0x46) > 0x6000) {
        M2C_FIELD(actor, s16 *, 0x46) = 0x6000;
    }
    if (M2C_FIELD(actor, s16 *, 0x48) < -0x6000) {
        M2C_FIELD(actor, s16 *, 0x48) = -0x6000;
    } else if (M2C_FIELD(actor, s16 *, 0x48) > 0x6000) {
        M2C_FIELD(actor, s16 *, 0x48) = 0x6000;
    }
    M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
    M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
    M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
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

extern u8 D_8010CBD4[4][4];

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
            prim[1] += D_8010CBD4[i][0];
            prim[3] += D_8010CBD4[i][1];
            prim[5] += D_8010CBD4[i][2];
            prim[7] += D_8010CBD4[i][3];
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

extern u8 D_8010CBD4[][4];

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

            p->u0 -= D_8010CBD4[i][0];
            p->v0 -= D_8010CBD4[i][1];
            p->u1 -= D_8010CBD4[i][2];
            p->v1 -= D_8010CBD4[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

void Small_obj0B_mode5(EVE_WORK *evp) {
}

void Small_obj0B_mode6(EVE_WORK *evp) {
}

void Small_obj19_main(u8 *work) {
    Small_obj19_mode_tbl[work[0x8]](work);
}

extern u8 D_80111CA8[];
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
    M2C_FIELD(actor, u8 **, 0x10) = D_80111CA8;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_80111C90[])();

/* Run the handler for this kind, then draw it a little above its position. */
void Small_obj19_play(u8 *work) {
    ActorVector pos;

    D_80111C90[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

u8 *Effect_alloc(void);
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

void func_80109218(u8 *work) {
    D_80111C9C[work[0x9]](work);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8010967C(void *arg0);
s32 func_801099D8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109254(void *arg0) {
    s32 temp_v1;

    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_801099D8(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010967C(arg0);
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
void func_801092F8(u8 *event) {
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
        if ((u8)func_801099D8(event)) {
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

RODATA_FILE(02);
extern s16 D_80111CB4[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_801094D8(FallingPart *part) {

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
            func_8007BE08((s16)((u16 *)D_80111CB4)[part->count & 7] >> 2, part->matrix);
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
void func_8010967C(void *arg0) {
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
void func_80109754(void *arg) {
    Actor_80109754 *actor = arg;
    extern s16 D_80111CB4[];

    actor->m[0] = 0x1000;
    actor->m[1] = 0;
    actor->m[2] = 0x1000;
    actor->m[3] = 0;
    actor->m[4] = 0x1000;
    actor->t[0] = 0;
    actor->t[1] = 0;
    actor->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(D_80111CB4[actor->facing & 7] >> 2, actor->m);
    ((void (*)(s32, void *))RotMatrixY)(actor->facing << 6, actor->m);
}

extern s16 D_80111CB4[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_80109A60(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_801097E0(FallingPart *part) {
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
            func_80109A60(owner);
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
            func_8007BE08(D_80111CB4[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_801099D8(void *arg0) {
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

u8 *Actor_alloc(void);

/* Drops three pieces around the broken object. */
void func_80109A60(FallingPart *arg0) {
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
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

void Small_obj1C_main(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    Small_obj1C_mode_tbl[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    Hit_sphere_add(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_80111CD4[];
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
    M2C_FIELD(actor, u8 **, 0x10) = D_80111CD4;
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
s32 func_80109F34(TreasureEvent *);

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
        if ((u8)func_80109F34(event)) {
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
s32 func_80109F34(TreasureEvent *event) {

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

void Eve_work15_main(u8 *work) {
    Eve_work15_mode_tbl[work[0x8]](work);
}

/* Marks the object's first routine byte as ended. */
void Eve_work15_init(void *arg) {
    *(s8 *)((u8 *)arg + 8) = 1;
}

extern u8 D_800987B5;
extern u8 D_80111CE0[];

/* Gives the actor the reaction for the player's current equipment, if it has one. */
void Eve_work15_play(u8 *actor) {
    if (Talk_work[0] != 0 && D_800987B5 < 0x10) {
        if ((actor[0xC] = D_80111CE0[D_800987B5]) != 0) {
            actor[8] = 2;
            actor[9] = 0;
            actor[0xF] = 0;
        }
    }
}

RODATA_FILE(03);
extern u8 Sound_fade_bits;
extern s16 D_800AD146;
extern u16 Pad_held;
s32 Cd_xa_play();
s32 Sound_fade_request();
s32 Cd_reading_check();

/* Runs the stage's conversation scene step by step: hold the player, show the messages, then hand control back. */
void Eve_work15_mode2(void *arg) {
    extern u8 D_80111D0C[];
    extern s32 D_80111CF0[];
    u8 *actor = arg;
    u8 *player = (u8 *)&Player_work;

    switch (actor[9]) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            *(s32 *)(player + 0xC) = 0;
            actor[9]++;
        }
        break;
    case 1:
        player[0x448] = 0x30;
        actor[9]++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if ((*(s32 *)&Moji_flag & 0xFF) == 0) {
                ((s32 (*)(s32))Sound_fade_request)(0x10);
                actor[9]++;
            } else {
                actor[9] = 0xA;
            }
        }
        break;
    case 3:
        if (*(u8 *)&Sound_fade_bits == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB);
            *(s16 *)&D_800AD146 = D_80111D0C[*(s8 *)(actor + 0xC)];
            ((s32 (*)(s32))Cd_xa_play)(D_80111CF0[*(s8 *)(actor + 0xC)]);
            actor[9]++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Cd_reading_check)() != 0) {
            actor[9]++;
        }
        break;
    case 5:
        if (*(u16 *)&Pad_held != 0 || !(*(s32 *)&Moji_flag & 0x8000000)
            || ((s32 (*)(void))Cd_reading_check)() == 0) {
            player[0x448] = 0x31;
            ((void (*)(s32))func_80053AA4)(0);
            ((s32 (*)(s32))Sound_fade_request)(0x40);
            actor[9]++;
        }
        break;
    case 6:
        if (*(u8 *)&Sound_fade_bits == 0) {
            *(s16 *)&D_800AD146 = 0x7F;
            actor[9]++;
        }
        break;
    case 7:
        ((s32 (*)(s32))Sound_fade_request)(0x20);
        actor[9] = 0xA;
        break;
    case 10:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *))func_80042314)(&Player_work);
            *(s32 *)(player + 0x184) = 0;
            player[0] |= 2;
            actor[8] = 1;
            actor[9] = 0;
        }
        break;
    }
}

void Eve_work16_main(u8 *work) {
    Eve_work16_mode_tbl[work[0x8]](work);
}

void *Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80111D2C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work16_init(void *arg0) {
    void *temp_v0;

    temp_v0 = Sce_actor_spawn(&D_80111D2C);
    M2C_FIELD(temp_v0, u8 *, 6) = (u8) (M2C_FIELD(temp_v0, u8 *, 6) & 0xDF);
    M2C_FIELD(arg0, void **, 0x1C) = temp_v0;
    M2C_FIELD(arg0, s8 *, 8) = 1;
}

s32 func_8010A484(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Eve_work16_play(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x1C);
    if ((M2C_FIELD(temp_a0, u8 *, 0xA) == 0) && (func_8010A484(temp_a0) & 0xFF)) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
    }
}

RODATA_FILE(04);
void Sce_karma_add();

/* Scene of the actor: once the message closes, poses the player, shows two messages and gives control back. */
void Eve_work16_mode2(void *arg) {
    u8 *actor = arg;
    u8 *player = (u8 *)&Player_work;

    switch (actor[9]) {
    case 0:
        if (*(s32 *)&Moji_flag & 0xF800000) {
            break;
        }
        actor[9]++;
        break;
    case 1:
        if (((s32 (*)(void *))func_80042238)(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            *(s32 *)(player + 0xC) = 0;
            actor[9]++;
        }
        break;
    case 2:
        player[0x448] = 0x30;
        actor[9]++;
        break;
    case 3:
        player[0x448] = 0x35;
        ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xD2);
        actor[9]++;
        break;
    case 4:
        if (*(s8 *)(player + 0xA7) < 0 && !(*(s32 *)&Moji_flag & 0x8000000)) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xD3);
            actor[9]++;
        }
        break;
    case 5:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            break;
        }
        actor[9]++;
        break;
    case 6:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *))func_80042314)(player);
            player[0] |= 2;
            ((void (*)(s32))Sce_karma_add)(0x1A);
            actor[9]++;
        }
        break;
    case 7:
    case 8:
        break;
    }
}

extern s16 D_80111D40;
extern s16 D_80111D42;
extern s16 D_80111D44;
extern s16 D_80111D48;
extern s16 D_80111D4A;
extern s16 D_80111D4C;

/* Tells whether the object is inside the current box. */
s32 func_8010A484(void *arg0) {
    ActorVector *pos = (ActorVector *)((u8 *)arg0 + 0x14);

    if (D_80111D40 >= pos->x && pos->x >= D_80111D48 && D_80111D42 >= pos->y && pos->y >= D_80111D4A &&
           D_80111D44 >= pos->z && pos->z >= D_80111D4C) {
        return 1;
    }
    return 0;
}

