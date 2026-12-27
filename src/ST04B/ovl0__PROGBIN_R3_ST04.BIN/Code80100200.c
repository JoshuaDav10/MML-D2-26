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

void Sce_actor_set_spawn(s8);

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

#include "stage_area_picture.h"
void Bg_init(s32);
void Obj_list_create(s32, s8);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void St04_exit_locks_set(void);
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

/* Run on entering an area: sets the background, the area's map grid in the
   scratchpad (first cell, size and cells), the exit table, the object list,
   the block looks and the exit locks, and turns the small map on the screen
   off. In area 0 two bytes of the stage's data are first set from story flags
   6 and 0x2C and from the story phase. */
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
    Area_map_set(0);
    St04_exit_locks_set();
}

void Sce_exit_lock_set_list(void *, void *);
extern s32 Sce_area_step;
extern u8 D_8010AF44[];
extern u8 D_8010AF4C[][8];

/* Sets the exit locks for the current story phase. In phase 0 flag 2, or else
   flag 0x46, lays another list over them. Also restarts the area routine at
   step 0. */
void St04_exit_locks_set(void) {
    u8 *locks = D_8010AF44;
    s8 *phase = &Game_story_phase;

    Sce_exit_lock_set_list(locks, D_8010AF4C[*phase]);
    if (*phase == 0) {
        if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(locks, D_8010AF4C[13]);
        } else if (Sce_flag_test(0x46) != 0) {
            Sce_exit_lock_set_list(locks, D_8010AF4C[12]);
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

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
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
M2C_UNK Sce_actor_set_remove_one(M2C_UNK);
void *Sce_actor_spawn_unslotted();
s32 Pl_control_take_try(void *);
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

/* Area routine, run every frame. Step 0 spawns the actor set that the story flags pick
 * and is usually finished. With flag 0x46 and not 0x20 it adds four actors of its own,
 * waits for the player to pass z 0xE00, puts the player in mode 3 and sets flag 0x60F
 * (player's action was 1, walking) or 0x610 (any other action). Step 0xC then waits for
 * flag 0x20 (spawns set 0x1C) or goes back to waiting when both flags are clear. */
void St04_area0_phase0_run(void *arg) {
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
            ((void (*)(s32))Sce_actor_set_spawn)(4);
            event->state = 0xFF;
            ((void (*)(s32))Sce_actor_set_remove_one)(1);
        } else if (((s32 (*)(s32))Sce_flag_test)(0xF)) {
            ((void (*)(s32))Sce_actor_set_spawn)(4);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(6)) {
            ((void (*)(s32))Sce_actor_set_spawn)(3);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(1)) {
            ((void (*)(s32))Sce_actor_set_spawn)(0x21);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(0x20)) {
            ((void (*)(s32))Sce_actor_set_spawn)(0x22);
            ((void (*)(s32))Sce_actor_set_remove_one)(2);
            ((void (*)(s32))Sce_actor_set_remove_one)(3);
            event->state = 0xFF;
        } else if (((s32 (*)(s32))Sce_flag_test)(0x46)) {
            ((void (*)(s32))Sce_actor_set_spawn)(2);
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
            ((void (*)(s32))Sce_actor_set_spawn)(1);
            event->state = 0xFF;
        } else {
            ((void (*)(s32))Sce_actor_set_spawn)(0);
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
        if (((s32 (*)(void *))Pl_control_take_try)((void *)&Player_work)) {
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
            ((void (*)(s32))Sce_actor_set_remove_one)(2);
            ((void (*)(s32))Sce_actor_set_remove_one)(3);
            ((void (*)(s32))Sce_actor_set_spawn)(0x1C);
            event->state = 0xFF;
        }
        break;
    }
}
#undef PLAYER_80100594

M2C_UNK Sce_actor_set_remove_one(M2C_UNK);

/* Area routine, on its first frame: spawns one actor set picked by the story flags
 * (7 with flag 1 or 0x46, else 6 with flag 0xC, else 5) and set 0x36 as well with
 * flag 0x22. With flag 1 the actors in slots 1 and 2 are removed again. */
void St04_area1_phase0_run(u8 *work) {
    if (work[4] == 0) {
        if (Sce_flag_test(1) != 0) {
            Sce_actor_set_spawn(7);
            Sce_actor_set_remove_one(1);
            Sce_actor_set_remove_one(2);
        } else if (Sce_flag_test(0x46) != 0) {
            Sce_actor_set_spawn(7);
        } else {
            Sce_actor_set_spawn(Sce_flag_test(0xC) != 0 ? 6 : 5);
        }
        if (Sce_flag_test(0x22) != 0) {
            Sce_actor_set_spawn(0x36);
        }
        work[4] = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 24, then does nothing more. */
void St04_area2_phase0_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(24);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 11, then does nothing more. */
void func_8010098C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(11);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 12, then does nothing more. */
void func_801009D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(12);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 47, then does nothing more. */
void St04_area5_phase0_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(47);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 8, then does nothing more. */
void St04_area0_phase1_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(8);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 13, then does nothing more. */
void St04_area1_phase1_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(13);
        evp->x4 = 0xFF;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void Area_routine_none(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 32, then does nothing more. */
void St04_area3_phase1_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(32);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 12, then does nothing more. */
void func_80100B40(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(12);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 9, then does nothing more. */
void St04_area0_phase2_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(9);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 14, then does nothing more. */
void func_80100BC8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(14);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 25, then does nothing more. */
void func_80100C0C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(25);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 16, then does nothing more. */
void func_80100C50(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(16);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 19, then does nothing more. */
void func_80100C94(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(19);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 48, then does nothing more. */
void func_80100CD8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(48);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 9, then does nothing more
 * (this one counts the step up instead of writing 0xFF). */
void St04_area0_phase3_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(9);
        evp->x4++;
    }
}

/* Area routine: on its first frame spawns actor set 14, then does nothing more. */
void func_80100D68(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(14);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 25, then does nothing more. */
void func_80100DAC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(25);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 16, then does nothing more. */
void func_80100DF0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(16);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 19, then does nothing more. */
void func_80100E34(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(19);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 48, then does nothing more. */
void func_80100E78(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(48);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 10, then does nothing more. */
void func_80100EBC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(10);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor sets 15 and 55, then does nothing more. */
void func_80100F00(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(15);
        Sce_actor_set_spawn(55);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 26, then does nothing more. */
void func_80100F4C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(26);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 17, then does nothing more. */
void func_80100F90(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(17);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 20, then does nothing more. */
void func_80100FD4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(20);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 49, then does nothing more. */
void func_80101018(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(49);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 10, then does nothing more. */
void func_8010105C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(10);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor sets 15 and 55, then does nothing more. */
void func_801010A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(15);
        Sce_actor_set_spawn(55);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 26, then does nothing more. */
void func_801010EC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(26);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 17, then does nothing more. */
void func_80101130(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(17);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 20, then does nothing more. */
void func_80101174(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(20);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 49, then does nothing more. */
void func_801011B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(49);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 21, then does nothing more. */
void func_801011FC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(21);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 23, then does nothing more. */
void func_80101240(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(23);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 27, then does nothing more. */
void func_80101284(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(27);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 18, then does nothing more. */
void func_801012C8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(18);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 22, then does nothing more. */
void func_8010130C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(22);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 50, then does nothing more. */
void func_80101350(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(50);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 21, then does nothing more. */
void func_80101394(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(21);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 23, then does nothing more. */
void func_801013D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(23);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 27, then does nothing more. */
void func_8010141C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(27);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 18, then does nothing more. */
void func_80101460(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(18);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 22, then does nothing more. */
void func_801014A4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(22);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 50, then does nothing more. */
void func_801014E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(50);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_actor_set_remove_one(M2C_UNK);

/* Area routine, on its first frame: spawns actor set 29 and, when story flag 0x22E is
 * set, removes the set's actor in slot 3 again. */
void St04_area0_phase8_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        Sce_actor_set_spawn(0x1D);
        if (Sce_flag_test(0x22E) != 0) {
            Sce_actor_set_remove_one(3);
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 35, then does nothing more. */
void St04_area1_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(35);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 38, then does nothing more. */
void St04_area2_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(38);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 41, then does nothing more. */
void St04_area3_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(41);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 44, then does nothing more. */
void St04_area4_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(44);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 51, then does nothing more. */
void St04_area5_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(51);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_actor_set_remove_one(M2C_UNK);

/* Area routine, on its first frame: spawns actor set 30 and, when story flag 0x22E is
 * set, removes the set's actor in slot 3 again. */
void St04_area0_phase9_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        Sce_actor_set_spawn(0x1e);
        if (Sce_flag_test(0x22E) != 0) {
            Sce_actor_set_remove_one(3);
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 36, then does nothing more. */
void St04_area1_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(36);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 39, then does nothing more. */
void St04_area2_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(39);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 42, then does nothing more. */
void St04_area3_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(42);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 45, then does nothing more. */
void St04_area4_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(45);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 52, then does nothing more. */
void St04_area5_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(52);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_actor_set_remove_one(M2C_UNK);

/* Area routine, on its first frame: spawns actor set 31 and, when story flag 0x22E is
 * set, removes the set's actor in slot 3 again. */
void St04_area0_phase10_run(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        Sce_actor_set_spawn(0x1f);
        if (Sce_flag_test(0x22E) != 0) {
            Sce_actor_set_remove_one(3);
        }
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 37, then does nothing more. */
void St04_area1_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(37);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 40, then does nothing more. */
void St04_area2_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(40);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 43, then does nothing more. */
void St04_area3_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(43);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 46, then does nothing more. */
void St04_area4_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(46);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 53, then does nothing more. */
void St04_area5_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(53);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 56, then does nothing more. */
void St04_area0_phase11_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(56);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 57, then does nothing more. */
void St04_area1_phase11_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(57);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Area routine used while story flag 0x1FF is clear: sets flags 0x7E2 to 0x7E7 when
 * flag 0x235 is set, then sets 0x1FF so the story phase tables are used from now on. */
s32 St04_area0_prep_run(void) {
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

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 func_80101B24(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

/* Scene 0x09: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene09_main(u8 *scene) {
    Scene09_step_tbl[scene[0x4]](scene);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_cue_reset();
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_8010BFCC;
extern M2C_UNK D_8010BFD4;

/* Scene 0x09 step 0: the first time, takes over the camera and sets the
   camera script and the cue list; every frame runs the current cue until the
   shot byte reads 0xFF. */
void Scene09_cue_start(void *scene) {
    M2C_UNK *cue;

    if (M2C_FIELD(scene, u8 *, 6) == 0) {
        Sce_cue_reset();
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_8010BFD4;
        M2C_FIELD(scene, M2C_UNK **, 0xA4) = &D_8010BFCC;
        M2C_FIELD(scene, u8 *, 6) = (u8) (M2C_FIELD(scene, u8 *, 6) + 1);
    }
    cue = M2C_FIELD(scene, M2C_UNK **, 0xA4);
    if (M2C_FIELD(cue, u8 *, 0) != 0xFF) {
        M2C_FIELD(cue, M2C_UNK (**)(void *), 4)(scene);
    }
}

void Vec_fixed_to_short(void *, void *);
void Pl_control_return(void *);
s32 rand(void);
extern u8 Camera_mode;

/* Scene 0x09 step 1: once the player can be taken over, places them, sets
   animation 0x30 and starts message 0 in text task 1. Ten frames later it
   sets animation 0x32, and again at random intervals each time it ends. When
   the sign bit of Moji_flag is clear it releases the player and ends the
   scene. Also runs the current cue. */
void Scene09_talk(void *arg) {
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
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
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
            ((void (*)(void *))Pl_control_return)(player);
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
            ((void (*)(void *))Pl_control_return)(player);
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

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80101E40(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_st03_model_set.h"
extern u8 *Scene_actors[];
extern u32 Sce_actor_set_live_bits;
extern St03ModelSet Sce_actor_set_tbl[];
extern u8 *Sce_actor_set_slot_tbl[];

/* Spawns every actor of one set for a scene, keeps a pointer to each by its scene slot, clears bit
 * 0x20 of its byte 6 and marks the slot in a bit mask of actors to remove later. */
void Sce_actor_set_spawn(s8 set) {
    St03ModelSet *list;
    s16 i;
    s32 id;
    u8 *actor;

    list = &Sce_actor_set_tbl[set];
    Sce_actor_set_live_bits = 0;
    for (i = 0; i < list->count; i++) {
        id = list->entries[i].id;
        Sce_actor_spawn(&list->entries[i]);
        actor = Sce_actor_set_slot_tbl[id] = Scene_actors[id];
        actor[6] &= 0xDF;
        Sce_actor_set_live_bits |= 0x80000000 >> id;
    }
}

extern u32 Sce_actor_set_live_bits;
extern u8 *Sce_actor_set_slot_tbl[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Removes every actor still marked in the mask: sets mode 2 and runs the object's own routine, for
 * the actor and shot pools. */
void Sce_actor_set_remove(void) {
    s32 i;
    u8 *obj;
    s32 pool_class;

    for (i = 0; Sce_actor_set_live_bits != 0; i++) {
        if (Sce_actor_set_live_bits & (0x80000000 >> i)) {
            obj = Sce_actor_set_slot_tbl[i];
            pool_class = Obj_class_from_id(obj[1]);
            switch (pool_class) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            Sce_actor_set_live_bits &= ~(0x80000000 >> i);
        }
    }
}

/* If the actor spawned into this slot by an actor set is still marked, writes mode 2
 * to it, runs its routine once so it is removed, and unmarks the slot. An object of the
 * shot pool is looked up in the actor kind table too, which would be the wrong table. */
M2C_UNK Sce_actor_set_remove_one(slot)
    s8 slot;
{
    u8 *actor;
    s32 kind;

    if (Sce_actor_set_live_bits & (0x80000000U >> slot)) {
        actor = Sce_actor_set_slot_tbl[slot];
        kind = Obj_class_from_id(actor[1]);
        if (kind == 0x20 || kind == 0x60) {
            actor[8] = 2;
            (*(void (****)(u8 *))0x1F800058)[actor[2]][actor[4]](actor);
        }
        Sce_actor_set_live_bits &= ~(0x80000000U >> slot);
    }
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
s32 func_80104AC4(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104AC4((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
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
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Npc_free(void) {
    Actor_free();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(u8 *work) {
    D_8010C76C[work[0xa]](work);
}

extern u8 Npc_stand_wait_tbl[][16];

s32 Npc_idle_anim_get(u8 kind);
s32 rand(void);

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

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_patrol(u8 *work) {
    D_8010C7BC[work[0xa]](work);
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

/* Townsperson patrol, walking: one frame forward. At the end of the line it
   takes a facing from the placement byte and goes to step 5; when the walk
   time is up it picks again (step 1); with the player just ahead it stands
   and goes to step 9. */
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
    } else if (func_80104AC4((void *) actor, 0x40, 0x64) & 0xFF) {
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

s16 Angle_turn_step(s16 target, s16 current, s16 step);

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

/* Townsperson patrol, blocked by the player: when the wait ends and the
   player is still just ahead, either waits 60 frames more (within 5 frames of
   the start of the line) or turns back (step 4). With the way clear it picks
   again (step 1). */
void Npc_act_patrol_blocked(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_80104AC4(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, s8 *, 0xA) = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void Npc_act_patrol_end_anim(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = Npc_walk_anim_get(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_circuit(u8 *work) {
    D_8010C858[work[0xa]](work);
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

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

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
    } else if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
        if ((u8)func_80104AC4((void *)actor, 0x40, 0x64)) {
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

/* Townsperson circuit, blocked by the player: when the wait ends and the
   player is still just ahead it turns to go round the other way (step 5),
   writing 0x64 to the timer word that the turn uses as its rate. With the way
   clear it picks again (step 1). */
void Npc_act_circuit_blocked(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_80104AC4(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            M2C_FIELD(actor, s8 *, 0xA) = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_wander(u8 *work) {
    D_8010C8B4[work[0xa]](work);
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

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_wander_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Wandering townsperson, running in a circle: moves forward while turning
   0x80 a frame, until the time is up (step 1). With the player just ahead it
   goes to step 6, the half turn; it first stores the step and animation, but
   no step of the wander action reads them back. */
void Npc_act_wander_circle(struct ACTOR_WORK *actor) {
    u16 time_left;
    u8 step;

    if (func_80104AC4(actor, 0x40, 0x64) & 0xFF) {
        step = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) step;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading((NpcActor *) actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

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

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk(u8 *actor) {
    D_8010C920[actor[0x34b]](actor);
}

s32 Talk_start(void *, s32, s32, s32);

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

extern s8 Talk_work[];
extern u8 Moji_flag[8];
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

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk2(u8 *actor) {
    D_8010C930[actor[0x34b]](actor);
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

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_side(u8 *actor) {
    D_8010C93C[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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

extern s8 Talk_work[];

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

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_save(u8 *actor) {
    D_8010C954[actor[0x34b]](actor);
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

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Talk with the camera on the speaker, while the message shows: keeps turning
   to the player. When the message closes it ends the camera shot and skips to
   the turn back. If the game goes to its save routine (6) it moves on one
   step to wait for the return. */
void Npc_act_talk_save_listen(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void Npc_act_talk_save_after(void *actor_ptr) {
    u8 *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor[0x34B]--;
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

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_anim8(u8 *actor) {
    D_8010C968[actor[0x34b]](actor);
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
s32 func_80104AC4(ACTOR_WORK *actor, s16 ahead, s32 range) {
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
void func_80104B6C(u8 *obj) {
    D_8010C974[obj[0x8]](obj);
}

void Sce_flag_on(s32);
void Actor00_r1_play(UpdateActor *);

/* First mode of this actor: sets up the model, takes the fixed point x -0xDFC z 0xB90
 * as the place to walk to, starts animation 2, sets story flag 0xF and runs one frame. */
void Actor00_r1_init(UpdateActor *actor) {
    u8 *work;
    ActorFixed start;

    actor->flags |= 2;
    work = (u8 *)actor + 0x368;
    if (actor->pad3[0] != 0) {
        Obj_model_set((s32)actor, (s32)((u8 *)actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(work, s16 *, 0) = 0;
    M2C_FIELD(work, s32 *, 4) = 0;
    start = actor->fixed;
    M2C_FIELD(work, s16 *, 0xC) = -0xDFC;
    M2C_FIELD(work, s16 *, 0x10) = 0xB90;
    M2C_FIELD(work, s16 *, 0xE) = 0;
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
    Actor00_r1_play(actor);
}

void Actor_free(UpdateActor *);
extern void (*D_8010C980[])(UpdateActor *);

/* Play mode: saves last frame's placement, runs the action, frees the actor when the
 * action has raised flag 1 of the word at 0x368, then animates and draws it. */
void Actor00_r1_play(UpdateActor *actor) {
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
    Obj_solid_add(actor, 1, -1, 0x01000000);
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

/* Trap mode 2: frees the actor. */
void func_80104E08(void) {
    ((void (*)())Actor_free)();
}

void Sound_call(s32, s32, s32);
s32 MojiTaskExec2(s32, s32);
s16 Vec_turn_step(void *, void *, s16, s16);
extern s8 D_800B5221;

/* Walks to the fixed point, showing the message numbered by byte 0xD at the start, and
 * raises the flag to be freed on arrival. Once, when the player's byte 0x71 is negative
 * (meaning unknown), it shows message 0. */
void Actor00_r1_act_leave(NpcActor *actor) {
    u8 *work = (u8 *)actor + 0x368;

    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->speed = 0x1C0;
        Talk_start((u8 *)actor + 0x14, 2, 0, (s8)actor->voice);
    case 1:
        actor->rot.y = (actor->rot.y + Vec_turn_step((u8 *)actor + 0x14, work + 0xC, actor->rot.y, 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed, 0, 0);
        if ((actor->pos.x - M2C_FIELD(work, s16 *, 0xC)) * (actor->pos.x - M2C_FIELD(work, s16 *, 0xC)) +
                (actor->pos.z - M2C_FIELD(work, s16 *, 0x10)) * (actor->pos.z - M2C_FIELD(work, s16 *, 0x10)) <
            0x800) {
            M2C_FIELD(work, u16 *, 0) |= 1;
        }
        break;
    }
    if ((s8)actor->pad66[0x40] == 1) {
        Sound_call(0x112, 0, 0);
    }
    if (D_800B5221 < 0 && !(M2C_FIELD(work, u16 *, 0) & 2)) {
        M2C_FIELD(work, u16 *, 0) |= 2;
        MojiTaskExec2(0, 0);
    }
}

extern void (*D_8010C984[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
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
s32 Actor09_r2_message_pick();

/* Person to talk to, step in byte 8: when examined, turns to the player, shows the
 * message picked by the story state, ends the camera shot when the text is over, hands
 * control back and waits to be examined again. */
void Actor_talk_run(void *arg) {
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
            ((s32 (*)(void *, s32, s32, s32))Talk_start)(actor->pos, 3, 0, Actor09_r2_message_pick());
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
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
}

extern M2C_UNK D_8010C98C;

/* Sets up the talking actor: model, floor height under it and animation 0. */
void func_801051EC(u8 *actor) {
    s16 floor_y;

    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    M2C_FIELD(actor, u8 *, 0) |= 2;
    Obj_model_set((s32) actor, actor + 3);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(actor, s32 *, 0x78) = 0;
    floor_y = Obj_ground_height_get(actor);
    M2C_FIELD(actor, s16 *, 0x16) = floor_y;
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (floor_y << 0x10);
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, M2C_UNK **, 0x10) = &D_8010C98C;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 9) = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80111D50;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 func_8010528C(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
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

/* Returns the message number for the story phase and flags; 0 in phases with none.
 * In phase 3 with flag 0x20B it also sets flag 0x20C. */
s32 Actor09_r2_message_pick(void) {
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

/* Entry: runs the mode routine. */
void Actor09_r4_main(u8 *obj) {
    Actor09_r4_mode_tbl[obj[0x8]](obj);
}

#include "stage_st04_box.h"
extern u8 D_8010C9C0[];
void Obj_anim_set(void *, s32, s32);
void Vec_move_by_heading(void *, St04Fix *, s32, s32, s32, s32);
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

/* Trap mode 2: frees the actor. */
void Actor09_r4_free(void) {
    ((void (*)())Actor_free)();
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

extern s8 Game_stage_no;
extern u8 Scene_step;
void Sce_event_start(s32);

/* When the player examines this actor: sets action 1 and starts scene 9 at step 1
 * (stage 4) or scene 0x1D at step 0 (other stages). */
s32 Actor09_r4_examine_try(NpcActor *actor) {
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

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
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
void Pl_control_return(void *);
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

/* One of three scene actors, step in byte 8. After flag 0x610 it takes the camera,
 * shows message 0x4E with the player placed before it, gives control back and sets flag
 * 0x60E. After flag 0x60F it says messages 0x4A and 0x4C, each when the flag for its
 * turn is set, and once flag 0x20 is set walks off and frees itself. Flag 0x618 frees
 * it at once. */
void Actor0D_r2_scene(void *arg) {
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
            ((void (*)(void *))Pl_control_return)(player);
            ((void (*)(s32))Sce_flag_off)(0x610);
            ((void (*)(s32))Sce_flag_on)(0x60E);
            actor->state = 1;
        }
        break;
    case 0x14:
        if (((s32 (*)(s32))Sce_flag_test)(0x612) != 0) {
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 0x4A);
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
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 0x4C);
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

/* Sets up the talking actor: model, floor height under it and animation 0. */
void func_80106048(u8 *actor) {
    s16 floor_y;

    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    M2C_FIELD(actor, u8 *, 0) |= 2;
    Obj_model_set((s32) actor, actor + 3);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(actor, s32 *, 0x78) = 0;
    floor_y = Obj_ground_height_get(actor);
    M2C_FIELD(actor, s16 *, 0x16) = floor_y;
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (floor_y << 0x10);
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, M2C_UNK **, 0x10) = &D_8010C9D0;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 9) = 0;
}

extern void (*D_8010CA2C[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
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
void Moji_task_kill();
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
#define SAY_801061D8 ((s32 (*)(void *, s32, s32, s32))Talk_start)
#define ANIM_801061D8 ((void (*)(void *, s32, s32))Obj_anim_set)
#define TURN_801061D8 ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)

/* Scene actor, step in byte 8: after flag 0x60F it sets the scripted camera, turns the
 * player toward itself, says messages 0x48 and (after flag 0x615) 0x4D, sets flag 0x20,
 * walks off and hands camera and player back. Skipping the scene from step 0x15 on sets
 * flags 0x618 and 0x20 and goes straight to the last step. */
void Actor0F_r2_scene(void *arg) {
    Camera_801061D8 *camera = (Camera_801061D8 *)&D_800BC730;
    Player_801061D8 *player = (Player_801061D8 *)&Player_work;
    s16 turn;
    s32 unused[4];

    if (actor->state > 0x14 && ((s32 (*)(void))Sce_skip_check)() != 0) {
        Sce_flag_on(0x618);
        Sce_flag_on(0x20);
        ((void (*)(s32))Moji_task_kill)(0);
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
            ((void (*)(void *))Pl_control_return)(player);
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

/* Init: model by the variant byte, scale 0x200, on the floor, no body box, life words 0, animation 0. */
void func_80106568(u8 *actor) {
    s32 floorY;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    floorY = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = floorY;
    *(s32 *)(actor + 0x20) = floorY << 16;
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

/* Saves last frame's placement, runs the mode, animates with the extra yaw kept at
 * 0x386, adds a hit sphere while flag 8 at 0x348 is set, and draws. */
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
    Obj_solid_add(actor, 1, -1, 0);
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

void Sight_probe_init(void *, s32, s32);
extern u8 **Actor_param_tbl;
extern u8 D_8010CA64[];
extern u8 D_8010CA70[];

/* Sets up the actor, its life and boxes from the kind's parameters, and picks by
 * variant: 0 walks the areas (mode 1), 1 stands (mode 5), 2 idles and steps aside
 * (mode 4). The word 0x1E at 0x348 is its first set of flags. */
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

M2C_UNK Actor13_r2_examine_try();
extern s32 (*Actor13_r2_act_tbl[])();

/* Mode of the walking variant: starts a talk when examined, runs the action, and when
 * it is done goes on: talk to turn, turn or walk to walk, wait to wait. */
void Actor13_r2_play(u8 *actor) {
    u8 *work = actor + 0x348;
    s16 delay;
    s8 unused;

    if (M2C_FIELD(work, u16 *, 0) & 0x10) {
        Actor13_r2_examine_try(actor);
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
        M2C_FIELD(work, u16 *, 0) &= 0xFFFE;
    }
}

/* Mode of variant 2: like play, but when done: after talking it turns, after the side
 * walk it idles, and after idling or turning the next action is picked at random. */
void Actor13_r2_play_idle(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    if (actor->state.flags & 0x10) {
        Actor13_r2_examine_try(actor);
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
            Actor13_r2_act_pick(actor);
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

M2C_UNK Actor13_r2_examine_try();
extern s32 (*Actor13_r2_act_tbl[])();

/* Mode of variant 1: starts a talk when examined, runs the action and goes back to
 * action 0 (wait) whenever one is done. */
void Actor13_r2_play_stand(void *actor) {
    s16 delay;

    if (M2C_FIELD(actor, u16 *, 0x348) & 0x10) {
        Actor13_r2_examine_try();
    }
    Actor13_r2_act_tbl[M2C_FIELD(actor, u8 *, 9)](actor);
    delay = M2C_FIELD(actor, s16 *, 0x352);
    if (delay != 0) {
        M2C_FIELD(actor, s16 *, 0x352) = (s16) (delay - 1);
    }
    if (M2C_FIELD(actor, u16 *, 0x348) & 1) {
        M2C_FIELD(actor, u8 *, 9) = 0U;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFE);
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

/* Trap mode 2: frees the actor. */
void Actor13_r2_free(void) {
    ((void (*)())Actor_free)();
}

/* Waits thirty frames, then raises the done flag. */
void Actor13_r2_act_wait(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x34C) = 0x1E;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (--*(s16 *)&work[2] < 0) {
            work[0] |= 1;
        }
        break;
    }
}

#include "stage_patrol_area.h"
s32 Obj_map_collide(NpcActor *);
s32 Obj_ground_height_get(u8 *);
extern StagePatrolArea D_8010CA7C[];

/* Walks toward the middle of the current rectangle of a list of four, turning round at
 * a height change of over 0x20 or a wall. Inside it, moves on to the next rectangle and
 * raises the done flag. */
void Actor13_r2_act_walk(NpcActor *actor) {
    u8 *work = (u8 *)actor + 0x348;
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
        actor->rot.y = (actor->rot.y + Vec_turn_step((u8 *)actor + 0x14, work + 0x34, actor->rot.y, 8)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed, 0, 0);
        hit = Obj_map_collide(actor);
        actor->pos.y = Obj_ground_height_get((u8 *)actor);
        M2C_FIELD(actor, s32 *, 0x20) = actor->pos.y << 16;
        if ((actor->pos.y - M2C_FIELD(actor, s16 *, 0x2E) >= 0 ? actor->pos.y - M2C_FIELD(actor, s16 *, 0x2E) : M2C_FIELD(actor, s16 *, 0x2E) - actor->pos.y) > 0x20) {
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
            actor->pos.y = M2C_FIELD(actor, s16 *, 0x2E);
            M2C_FIELD(actor, s32 *, 0x20) = M2C_FIELD(actor, s32 *, 0x38);
        } else {
            if (hit & 0xF00) {
                actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
            }
            index = M2C_FIELD(work, u16 *, 0x3C);
            x = actor->pos.x - D_8010CA7C[index].x;
            z = actor->pos.z - D_8010CA7C[index].z;
            if (x < D_8010CA7C[index].width && z < D_8010CA7C[index].depth) {
                if (++M2C_FIELD(work, u16 *, 0x3C) >= 4) {
                    M2C_FIELD(work, u16 *, 0x3C) = 0;
                }
                M2C_FIELD(work, u16 *, 0) |= 1;
            }
        }
        break;
    }
}

/* Three timed animations (0x10, 0x11 for a random length, 0x17), then raises the done
 * flag. */
void Actor13_r2_act_idle(u8 *actor) {
    u8 *work = actor + 0x348;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x10;
        M2C_FIELD(actor, s16 *, 0x34C) = 0x14;
        M2C_FIELD(actor, s16 *, 0x350) = 0;
    case 1:
        if ((s16)--M2C_FIELD(work, u16 *, 4) >= 0) {
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 0x11;
        M2C_FIELD(work, u16 *, 4) = (M2C_FIELD(work, u16 *, 2) & 3) * 0x17;
    case 2:
        if ((s16)--M2C_FIELD(work, u16 *, 4) >= 0) {
            break;
        }
        actor[0xA] = 3;
        actor[0xAC] = 0x17;
        M2C_FIELD(work, u16 *, 4) = 0x14;
    case 3:
        if ((s16)--M2C_FIELD(work, u16 *, 4) < 0) {
            M2C_FIELD(work, u16 *, 0) |= 1;
        }
        break;
    }
}

#define actor ((Actor_80106F90 *)arg)
/* Side walk: turns its body a quarter to one side (flag 0x40 picks which) while the
 * extra yaw at 0x386 eases, walks 32 to 128 frames or until a wall, then turns back. */
void Actor13_r2_act_side_walk(void *arg) {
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
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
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

/* Talk: moves the camera in on the actor, turns it to the player, shows the message
 * numbered by byte 0xD, then restores the camera and player and raises the flags for
 * done and for being examined again. */
void Actor13_r2_act_talk(u8 *actor) {
    u8 *work = actor + 0x348;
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
        M2C_FIELD(work, s16 *, 0x3E) = 0;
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

/* Picks a point to face (middle of the current rectangle for variant 0, else 0x100
 * back in z from itself) and turns toward it for eight frames. */
void Actor13_r2_act_turn(u8 *actor) {
    u8 *work = actor + 0x348;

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
            (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, work + 0x34, M2C_FIELD(actor, s16 *, 0x56), 0x800) < 0
                      ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, work + 0x34, M2C_FIELD(actor, s16 *, 0x56), 0x800)
                      : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, work + 0x34, M2C_FIELD(actor, s16 *, 0x56), 0x800)) >> 3;
        M2C_FIELD(work, s16 *, 4) = 8;
        M2C_FIELD(work, s16 *, 8) = 0;
    case 1:
        if ((s16)--M2C_FIELD(work, u16 *, 4) <= 0) {
            M2C_FIELD(work, u16 *, 0) |= 1;
        }
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + Vec_turn_step(actor + 0x14, work + 0x34, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x64))) & 0xFFF;
        break;
    }
}

extern u8 D_8010CA9C[][3];

/* Picks the next action at random with the weights of row 0x384: action 3, or action 5
 * to one side or the other (flag 0x40). */
s32 Actor13_r2_act_pick(u8 *actor) {
    u8 *work = actor + 0x348;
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
        M2C_FIELD(work, u16 *, 0) |= 0x40;
        break;
    case 2:
        actor[9] = 5;
        M2C_FIELD(work, u16 *, 0) &= 0xFFBF;
        break;
    }
    return 1;
}

/* Subtracts the damage of a hit at 0x35C from life, flashes the model and raises flag 4
 * (dropping flag 2) when life runs out. No call or table that reaches it was found. */
s32 Actor13_r2_damage_take(u8 *actor) {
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

/* When the player examines this actor: sets action 1 (talk), sets bit 0x80 of the
 * player's status flags and stops further examining until the talk is over. */
s32 Actor13_r2_examine_try(NpcActor *actor) {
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

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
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

/* Scene actor, step in byte 8: after flag 0x60F it places the player, says messages
 * 0x49 and 0x4B, each when the flag for its turn is set, then walks off after flag 0x20
 * and frees itself. Flag 0x618 frees it at once. */
void Actor16_r2_scene(void *arg) {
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
            ((s32 (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 0x49);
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
            ((s32 (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 0x4B);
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

/* Init: model by the variant byte, scale 0x200, on the floor, no body box, life words 0, animation 0. */
void func_80107C24(u8 *actor) {
    s32 floorY;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    floorY = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = floorY;
    *(s32 *)(actor + 0x20) = floorY << 16;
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

/* Entry of the shot: keeps last frame's pose, runs the mode routine, rebuilds the model matrix
 * at scale 0x200 and queues the test against solid objects. */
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
    Obj_solid_add(actor, 1, -1, 0x1000008);
}

extern u8 D_8010CAC0[];

/* Mode 0: faces the eighth turn given by byte 0xC, loads the model, sets its body box and starts
 * action 0 of play. */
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

/* Mode 1: shows the object once flag 4 (Sce_flag_test) is set, runs the action (byte 9) and goes
 * back to action 0 when the action raises bit 1 of the word at 0xBC. */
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

/* Mode 2: gives the shot's slot back. */
void Shot0E_free(void) {
    Shot_free();
}

/* Action: stays still for 30 frames, then raises the done bit, so it starts over until something
 * else changes the action. */
void Shot0E_act_wait(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0xBC);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0xC0) = 0x1E;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
    case 1:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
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

/* Action: drives along a list of rectangles (one of two lists, by bit 0x40 of byte 0xF), steering to
 * each in turn, faster when far and slower when near, and ends at the last one. Every fourth frame it
 * leaves four puffs at offsets picked at random from four sets. */
void Shot0E_act_follow_path(void *arg) {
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

/* A loose object that can be knocked about: runs the mode, clears the hit
   words, records the position, adds a hit sphere of radius 0x20 and queues
   the shadow. */
void Shot2C_main(u8 *actor) {
    s32 unused[2];

    Shot2C_mode_tbl[actor[8]](actor);
    M2C_FIELD(actor, s32 *, 0xBC) = 0;
    M2C_FIELD(actor, ActorVector *, 0xAC) = M2C_FIELD(actor, ActorVector *, 0x14);
    Hit_sphere_add(actor + 0x14, 0x20, 0, 0x8000, actor[1], actor + 0xBC, 0x04000000, 0, 0x80);
    Shadow_queue_obj((UpdateActor *)actor, 0x14, 0x200, 0);
}

extern u8 Shot2C_body_box[];

/* First frame: loads the model, lays it on its side (angle 0x400) turned by
   the placement byte, clears speed and hit words, and sets the box for the
   map test. */
void Shot2C_init(u8 *actor) {
    s32 scale[4];
    s32 *matrix;
    s32 facing;

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    matrix = (s32 *)(actor + 0x8C);
    facing = ((signed char *)actor)[0xF];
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
    M2C_FIELD(actor, s16 *, 0x56) = facing << 4;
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
    M2C_FIELD(actor, u8 **, 0x78) = Shot2C_body_box;
    Obj_map_collide((NpcActor *)actor);
    actor[0x74] = 0;
    actor[8]++;
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void Vec_fixed_to_short(void *, void *);
s32 Shot2C_map_bounce(u8 *actor);
void Shot2C_move(u8 *);
s32 rcos(s32);
s32 rsin(s32);
extern s16 Player_heading;

/* One frame: moves, spins while in step 1, and bounces off the map. A hit
   with bit 0x20000000 sends it up and away in the direction the player faces,
   with sound 0x138, and sets step 1. */
void Shot2C_play(u8 *actor) {
    s32 scale[4];
    s32 speed;
    s32 up_speed;
    s16 *heading;
    s32 unused[2];

    M2C_FIELD(actor, ActorFixed *, 0x34) = M2C_FIELD(actor, ActorFixed *, 0x1C);
    M2C_FIELD(actor, ActorVector *, 0x2C) = M2C_FIELD(actor, ActorVector *, 0x14);
    Shot2C_move(actor);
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
    Shot2C_map_bounce(actor);
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x20000000) {
        heading = &Player_heading;
        speed = (rand() & 0xF) + 0x20;
        up_speed = (rand() & 0xF) + 0x28;
        M2C_FIELD(actor, s16 *, 0x44) = (-rsin(*heading) * speed) >> 4;
        M2C_FIELD(actor, s16 *, 0x46) = -up_speed << 8;
        M2C_FIELD(actor, s16 *, 0x48) = (-rcos(*heading) * speed) >> 4;
        M2C_FIELD(actor, s16 *, 0x4E) = 0x300;
        actor[0xA] = 1;
        Sound_call2(0x138, actor + 0x14);
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

void Vec_map_reflect(void *, s32);

/* Map test for this object: on a floor or ceiling hit faster than 0xA00 it
   bounces at 5/8 of the speed with half the sideways speed; a slower one
   stops it, lays it on its side and sets step 0. Reflects the velocity off
   what it hit. Returns 1 when it came to rest. */
s32 Shot2C_map_bounce(u8 *actor) {
    s32 hit;
    s32 speed;
    s32 at_rest = 0;

    hit = Obj_map_collide((NpcActor *)actor);
    if (hit != 0) {
        if (hit & 0x1000) {
            if (M2C_FIELD(actor, s16 *, 0x46) >= 0) {
                if (M2C_FIELD(actor, s16 *, 0x46) > 0xA00) {
                    goto bounce;
                }
                at_rest = 1;
            } else {
                if (-M2C_FIELD(actor, s16 *, 0x46) <= 0xA00) {
                    at_rest = 1;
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
        Vec_map_reflect(actor + 0x44, hit);
    }
    return at_rest;
}

/* One frame of motion: adds the acceleration to the velocity, limits each
   axis to 0x6000 either way and adds the velocity to the position. */
void Shot2C_move(u8 *actor) {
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

/* Entry: runs the mode routine. */
void Small_obj0B_main(u8 *obj) {
    Small_obj0B_mode_tbl[obj[0x8]](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(u8 *actor) {
    s32 *face;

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
    face = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = face;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *face = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *face = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *face = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *face = 0x87D087E7;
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
s32 Map_cell_get(M2C_UNK *);

/* Waits until the map grid holds the same number under the player as under
   this object while story flag 0x7B1 is set, then starts a 24-frame countdown
   in byte 0xB and moves to mode 2, which shrinks it. */
void Small_obj0B_play(void *obj) {
    s32 own_cell;

    own_cell = Map_cell_get(obj + 0x38);
    if ((own_cell == Map_cell_get(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(obj, s8 *, 0xB) = 0x18;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
}

extern u8 D_8010CBD4[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(u8 *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj[0xB] != 0) {
        obj[0xB]--;
        M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x1C) = 0;
        M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x24) = 0;
        M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
        M2C_FIELD(obj, s16 *, 0x20) = (obj[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(obj, s8 *, 0xC) << 0xA, obj + 0x18);
        for (i = 0; i < 4; i++) {
            face = M2C_FIELD(obj, u8 **, 0x44) + i * 0xC;
            face[1] += D_8010CBD4[i][0];
            face[3] += D_8010CBD4[i][1];
            face[5] += D_8010CBD4[i][2];
            face[7] += D_8010CBD4[i][3];
        }
    } else {
        obj[8]++;
    }
}

/* Shrunk, waiting: when the map grid holds the same number under the player as
   under this object and story flag 0x7B1 is clear, moves to mode 4, which
   grows it back. */
void Small_obj0B_hidden(void *obj) {
    u8 *bytes = obj;
    if (Map_cell_get((void *)(bytes + 0x38)) == Map_cell_get((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            bytes[8]++;
            bytes[0xB] = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_8010CBD4[][4];

/* Growing back: takes the Y scale from 0 up to 1 over 24 frames, moving the V texture coordinates
   back, then returns to mode 1. */
void Small_obj0B_grow(SinkEffect *obj) {
    s32 pad[4];
    s32 i;

    if (obj->count < 0x18) {
        obj->count++;
        obj->matrix[0] = 0x1000;
        obj->matrix[1] = 0;
        obj->matrix[2] = 0x1000;
        obj->matrix[3] = 0;
        obj->matrix[4] = 0x1000;
        *(s16 *)&obj->matrix[2] = (obj->count << 12) / 24;
        RotMatrixY(obj->dir << 10, obj->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *face = &obj->prims[i];

            face->u0 -= D_8010CBD4[i][0];
            face->v0 -= D_8010CBD4[i][1];
            face->u1 -= D_8010CBD4[i][2];
            face->v1 -= D_8010CBD4[i][3];
        }
    } else {
        obj->mode = 1;
    }
}

/* Does nothing. */
void Small_obj0B_mode5(EVE_WORK *work) {
}

/* Does nothing. */
void Small_obj0B_mode6(EVE_WORK *work) {
}

/* Entry: runs the mode routine. */
void Small_obj19_main(u8 *obj) {
    Small_obj19_mode_tbl[obj[0x8]](obj);
}

extern u8 Small_obj19_examine_box[];
/* Sets up a container that can be examined or hit. For variant 0 the
   placement's word at 0x3E is kept at 0x44 as a story flag that its contents
   need. Loads the model, turns it by byte 0xF and sets at 0x10 the box that
   Pl_examine_check tests. */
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
    M2C_FIELD(actor, u8 **, 0x10) = Small_obj19_examine_box;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*Small_obj19_variant_tbl[])();

/* Runs the routine for the variant (container, container without its top, top
   in the air). All but the top also join the solid test and add a hit sphere
   0x2D above the position. */
void Small_obj19_play(u8 *obj) {
    ActorVector pos;

    Small_obj19_variant_tbl[obj[3]]();
    if (obj[3] != 2) {
        Obj_solid_add((void *)obj, 7, 0, 0);
        pos = M2C_FIELD(obj, ActorVector *, 0x38);
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj[1], obj + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(obj, s32 *, 0x48) = 0;
    }
}

u8 *Effect_alloc(void);
void Small_obj_free(void *);

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj19_break(u8 *obj) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(obj, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(obj, u16 *, 0x3A) - 0x28;
        Small_obj_free(obj);
    }
}

/* Runs the routine for the action byte. */
void func_80109218(u8 *obj) {
    D_80111C9C[obj[0x9]](obj);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void Small_obj19_top_spawn(void *arg0);
s32 Small_obj19_contents_check(void *);

/* Waiting container. Examined: goes to action 1. Hit with bit 0x20000000:
   rocks (action 2) if it has contents, else its top flies off with sound
   0x13D. A hit with bit 31 of the hit words moves it to mode 2, destroyed. */
void Small_obj19_act_wait(void *obj) {
    s32 hits;

    if (Player_examine_obj == obj) {
        M2C_FIELD(obj, s8 *, 9) = 1;
        M2C_FIELD(obj, s8 *, 0xA) = 0;
        return;
    }
    hits = M2C_FIELD(obj, s32 *, 0x48);
    if (hits & 0x20000000) {
        if (Small_obj19_contents_check(obj) & 0xFF) {
            M2C_FIELD(obj, s8 *, 9) = 2;
            return;
        }
        Small_obj19_top_spawn(obj);
        Sound_call2(0x13D, obj + 0x38);
        return;
    }
    if (hits < 0) {
        M2C_FIELD(obj, s8 *, 9) = 0;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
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

/* Examine the container: takes hold of the player, then shows the message for
   its contents (byte 0xD 0: message number in byte 0xE; 1: none; top bit:
   zenny; else item byte 0xE; nothing left: the empty message) and releases the
   player. Only zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void Small_obj19_act_examine(u8 *obj) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (obj[0xA]) {
    case 0:
        if (Pl_control_take_try(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            obj[0xA]++;
        }
        break;
    case 1:
        if ((u8)Small_obj19_contents_check(obj)) {
            if (*(s8 *)(obj + 0xD) == 0) {
                Talk_start(obj + 0x38, 2, 0, *(s8 *)(obj + 0xE));
            } else if (*(s8 *)(obj + 0xD) != 1) {
                if (*(s8 *)(obj + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(obj + 0xD) & 0x7F) << 8) | obj[0xE]) * 10;
                    Text_found_start(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(obj + 0xC) + 0x400);
                } else if (*(s8 *)(obj + 0xE) != -1) {
                    Text_found_start(0, 0, (u8)*(s8 *)(obj + 0xE), 0);
                    Sce_flag_on(*(s8 *)(obj + 0xC) + 0x400);
                } else {
                    Text_found_start(0, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(0, 2, 0, 0);
        }
        obj[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            obj[9] = 0;
            obj[0xA] = 0;
        }
        break;
    }
}

RODATA_FILE(02);
extern s16 Small_obj19_tilt_tbl[];
void func_8007BE08(s32, void *);

/* Rocks the container after a hit: sound 0x13C (not when byte 0xD is 1),
   sixteen frames of tilt from a table with a turn of 0x40 a frame, then for
   byte 0xD 1 the message in byte 0xE, and back to waiting once it closes. */
void Small_obj19_act_rock(FallingPart *obj) {

    switch (obj->xA) {
    case 0:
        if (M2C_FIELD(obj, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)obj + 0x38);
        }
        M2C_FIELD(obj, u8 *, 0xF) = (obj->count + 0x10) & 0x3F;
        obj->xA++;
        /* fall through */
    case 1:
        obj->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(obj, s8 *, 0xF) != obj->count) {
            obj->matrix[0] = 0x1000;
            obj->matrix[1] = 0;
            obj->matrix[2] = 0x1000;
            obj->matrix[3] = 0;
            obj->matrix[4] = 0x1000;
            obj->matrix[5] = 0;
            obj->matrix[6] = 0;
            obj->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)Small_obj19_tilt_tbl)[obj->count & 7] >> 2, obj->matrix);
            RotMatrixY(obj->count << 6, obj->matrix);
            obj->count = (obj->count + 1) & 0x3F;
        } else if (obj->xA == 2) {
            obj->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(obj, s8 *, 0xD) == 1 && M2C_FIELD(obj, s8 *, 0xE) != -1) {
            Talk_start((u8 *)obj + 0x38, 2, 0, M2C_FIELD(obj, s8 *, 0xE));
        }
        obj->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            obj->step = 0;
            obj->xA = 0;
            M2C_FIELD(obj, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *Small_obj_alloc(void);

/* The top flies off: makes a second object (variant 2) 0x50 above that points
   back to this one, changes this one to variant 1 and loads both models. */
void Small_obj19_top_spawn(void *obj) {
    u8 *self = obj;
    u8 *top = Small_obj_alloc();

    if (top != NULL) {
        top[0] = self[0];
        top[3] = 2;
        top[2] = self[2];
        M2C_FIELD(top, ActorVector *, 0x38) = M2C_FIELD(self, ActorVector *, 0x38);
        M2C_FIELD(top, u16 *, 0x3A) = M2C_FIELD(self, u16 *, 0x3A) - 0x50;
        top[9] = 0;
        top[0xB] = 0;
        M2C_FIELD(top, u8 **, 0x44) = self;
        Obj_model_set((s32)top, (s32)(top + 3));
        self[3] = 1;
        Obj_model_set((s32)self, (s32)(self + 3));
        M2C_FIELD(self, s32 *, 0x18) = 0x1000;
        M2C_FIELD(self, s32 *, 0x1C) = 0;
        M2C_FIELD(self, s32 *, 0x20) = 0x1000;
        M2C_FIELD(self, s32 *, 0x24) = 0;
        M2C_FIELD(self, s32 *, 0x28) = 0x1000;
        M2C_FIELD(self, s32 *, 0x2C) = 0;
        M2C_FIELD(self, s32 *, 0x30) = 0;
        M2C_FIELD(self, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)self)[0xF] << 6, self + 0x18);
        self[9] = 0;
    }
}

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_80109754;

/* Variant 1, the container without its top: rebuilds its matrix from byte
   0xB, a tilt from a table and a turn of 0x40 for each count. The flying top
   advances the count. */
void Small_obj19_open_move(void *obj) {
    Actor_80109754 *self = obj;
    extern s16 Small_obj19_tilt_tbl[];

    self->m[0] = 0x1000;
    self->m[1] = 0;
    self->m[2] = 0x1000;
    self->m[3] = 0;
    self->m[4] = 0x1000;
    self->t[0] = 0;
    self->t[1] = 0;
    self->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(Small_obj19_tilt_tbl[self->facing & 7] >> 2, self->m);
    ((void (*)(s32, void *))RotMatrixY)(self->facing << 6, self->m);
}

extern s16 Small_obj19_tilt_tbl[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void Small_obj19_actor_spawn(FallingPart *);

/* The top in the air: rises, falls back and, at 0x50 above the container,
   turns the container back into variant 0 and frees itself. A container with
   byte 0xD 1 and byte 0xE 0x10 also throws out three actors at the start. */
void Small_obj19_top_move(FallingPart *top) {
    FallingPart *box = top->owner;
    s16 landing_y;

    switch (top->step) {
    case 0:
        top->fallSpeed = 0x200000;
        top->step = 1;
        top->height.fixed = top->y << 16;
        /* fallthrough */
    case 1:
        if ((box->xC & 0xFFFF00) == 0x100100) {
            Small_obj19_actor_spawn(box);
        }
        top->step++;
        /* fallthrough */
    case 2:
        landing_y = box->y - 0x50;
        top->height.fixed -= top->fallSpeed;
        top->fallSpeed -= 0x40000;
        top->y = top->height.part.high;
        if (landing_y < top->y) {
            box->x3 = 0;
            box->routine = 1;
            box->step = 0;
            box->height.fixed = 0;
            box->fallSpeed = 0;
            Obj_model_set(box, &box->x3);
            box->matrix[0] = 0x1000;
            box->matrix[1] = 0;
            box->matrix[2] = 0x1000;
            box->matrix[3] = 0;
            box->matrix[4] = 0x1000;
            box->matrix[5] = 0;
            box->matrix[6] = 0;
            box->matrix[7] = 0;
            func_8007BAC8(0, box->matrix);
            RotMatrixY(box->count << 6, box->matrix);
            func_8007BE08(0, box->matrix);
            Small_obj_free(top);
        } else {
            top->matrix[0] = 0x1000;
            top->matrix[1] = 0;
            top->matrix[2] = 0x1000;
            top->matrix[3] = 0;
            top->matrix[4] = 0x1000;
            top->matrix[5] = 0;
            top->matrix[6] = 0;
            top->matrix[7] = 0;
            func_8007BE08(Small_obj19_tilt_tbl[box->count & 7], top->matrix);
            RotMatrixY(((s8 *)top)[0xF] << 6, top->matrix);
            box->count++;
        }
        break;
    }
}

/* Says whether the container has something to give: not for byte 0xD 1 with
   byte 0xE 0x10, not while the story flag at 0x44 is clear, not once flag
   0x400 plus byte 0xC is set, and not when byte 0xE is -1. */
s32 Small_obj19_contents_check(void *obj) {
    u32 contents_key = M2C_FIELD(obj, u32 *, 0xC) & 0xFFFF00;
    s32 need_flag = M2C_FIELD(obj, s32 *, 0x44);

    if (contents_key == 0x100100) {
        goto none;
    }
    if (need_flag != 0) {
        if (Sce_flag_test(need_flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)obj)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)obj)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

u8 *Actor_alloc(void);

/* Makes three actors of kind 0x10 (routine 1) at this object's position,
   facing 0x600 apart. */
void Small_obj19_actor_spawn(FallingPart *obj) {
    u8 *bytes = (u8 *)obj;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(bytes, ActorVector *, 0x38);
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

/* A second kind of container: joins the solid test, runs the mode and adds a
   hit sphere of radius 0x32 0x2D above its position. */
void Small_obj1C_main(UpdateActor *obj) {
    ActorVector center;

    Obj_solid_add(obj, 7, 0, 0);
    Small_obj1C_mode_tbl[obj->routine](obj);
    center = *(ActorVector *)&obj->prevFixed.y;
    center.y -= 0x2D;
    Hit_sphere_add(&center, 0x32, 0, 0x8000, obj->x1, obj->pad48, 0x04000000, 0, 0x80);
    *(s32 *)obj->pad48 = 0;
}

extern u8 Small_obj1C_examine_box[];
/* Keeps the placement's word at 0x3E at 0x44 as a story flag that the
   contents need, loads the model, turns it in quarter turns by byte 0xF and
   sets at 0x10 the box that Pl_examine_check tests. */
void Small_obj1C_init(u8 *obj) {
    s32 unused[4];
    u8 flags = obj[0];
    s32 need_flag = M2C_FIELD(obj, s16 *, 0x3E);

    M2C_FIELD(obj, s16 *, 0x3E) = 0;
    obj[0] = flags | 6;
    M2C_FIELD(obj, s32 *, 0x44) = need_flag;
    Obj_model_set((s32) obj, (s32) (obj + 3));
    M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x1C) = 0;
    M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x24) = 0;
    M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x2C) = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(obj, s8 *, 0xF) << 10, obj + 0x18);
    M2C_FIELD(obj, s32 *, 0x40) = 0x808080;
    M2C_FIELD(obj, u8 **, 0x10) = Small_obj1C_examine_box;
    M2C_FIELD(obj, s32 *, 0x48) = 0;
    M2C_FIELD(obj, s32 *, 0x4C) = 0;
    obj[8]++;
}

/* Examined: moves to mode 2. A hit with bit 31 of the hit words moves it to
   mode 3, destroyed. */
void Small_obj1C_play(void *obj) {
    if (Player_examine_obj == obj) {
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
    if (M2C_FIELD(obj, s32 *, 0x48) < 0) {
        M2C_FIELD(obj, u8 *, 8) = 3U;
    }
}

s32 Pl_control_take_try(void *);
void Pl_control_return(void *);
void Text_found_start(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 Small_obj1C_contents_check(TreasureEvent *);

/* Examine: takes hold of the player, shows the message for the contents (or
   that there is none), then releases the player and goes back to mode 1. Only
   zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void Small_obj1C_examine(TreasureEvent *obj) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (obj->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            obj->step++;
        }
        break;
    case 1:
        if ((u8)Small_obj1C_contents_check(obj)) {
            if (obj->contents == 0) {
                Talk_start(&obj->pos, 2, 0, obj->amount);
            } else if (obj->contents != 1) {
                if (obj->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((obj->contents & 0x7F) << 8) | (u8)obj->amount) * 10;
                    Text_found_start(1, 1, zenny / 10, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else if (obj->amount != -1) {
                    Text_found_start(1, 0, (u8)obj->amount, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else {
                    Text_found_start(1, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(1, 2, 0, 0);
        }
        obj->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            player->x184 = 0;
            player->flags |= 2;
            obj->routine = 1;
            obj->step = 0;
        }
        break;
    }
}

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj1C_break(u8 *obj) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(obj, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(obj, u16 *, 0x3A) - 0x28;
        Small_obj_free(obj);
    }
}

/* Says whether this container has something to give: the story flag at 0x44,
   if any, is set, flag 0x400 plus byte 0xC is clear and byte 0xE is not -1. */
s32 Small_obj1C_contents_check(TreasureEvent *obj) {

    if (M2C_FIELD(obj, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(obj, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)obj)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)obj)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

/* Entry: runs the mode routine. */
void Eve_work15_main(u8 *obj) {
    Eve_work15_mode_tbl[obj[0x8]](obj);
}

/* Init of event work 0x15: goes straight to mode 1. */
void Eve_work15_init(void *work) {
    *(s8 *)((u8 *)work + 8) = 1;
}

extern u8 D_800987B5;
extern u8 Eve_work15_clip_tbl[];

/* Watches the message being shown: when one of a few low message numbers
   opens (a table gives each a clip number), keeps the number in byte 0xC and
   moves to mode 2. */
void Eve_work15_play(u8 *work) {
    if (Talk_work[0] != 0 && D_800987B5 < 0x10) {
        if ((work[0xC] = Eve_work15_clip_tbl[D_800987B5]) != 0) {
            work[8] = 2;
            work[9] = 0;
            work[0xF] = 0;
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

/* Plays a streamed XA clip after a message with a question: takes hold of the
   player and waits for the text; on the first answer (low byte of Moji_flag 0)
   it fades the sound out, shows message 0xB and plays the clip for byte 0xC
   until a button is held, the text closes or the drive stops, then fades back.
   Releases the player either way. */
void Eve_work15_xa_play(void *arg) {
    extern u8 D_80111D0C[];
    extern s32 Eve_work15_xa_tbl[];
    u8 *work = arg;
    u8 *player = (u8 *)&Player_work;

    switch (work[9]) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            *(s32 *)(player + 0xC) = 0;
            work[9]++;
        }
        break;
    case 1:
        player[0x448] = 0x30;
        work[9]++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if ((*(s32 *)&Moji_flag & 0xFF) == 0) {
                ((s32 (*)(s32))Sound_fade_request)(0x10);
                work[9]++;
            } else {
                work[9] = 0xA;
            }
        }
        break;
    case 3:
        if (*(u8 *)&Sound_fade_bits == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xB);
            *(s16 *)&D_800AD146 = D_80111D0C[*(s8 *)(work + 0xC)];
            ((s32 (*)(s32))Cd_xa_play)(Eve_work15_xa_tbl[*(s8 *)(work + 0xC)]);
            work[9]++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Cd_reading_check)() != 0) {
            work[9]++;
        }
        break;
    case 5:
        if (*(u16 *)&Pad_held != 0 || !(*(s32 *)&Moji_flag & 0x8000000)
            || ((s32 (*)(void))Cd_reading_check)() == 0) {
            player[0x448] = 0x31;
            ((void (*)(s32))Moji_task_kill)(0);
            ((s32 (*)(s32))Sound_fade_request)(0x40);
            work[9]++;
        }
        break;
    case 6:
        if (*(u8 *)&Sound_fade_bits == 0) {
            *(s16 *)&D_800AD146 = 0x7F;
            work[9]++;
        }
        break;
    case 7:
        ((s32 (*)(s32))Sound_fade_request)(0x20);
        work[9] = 0xA;
        break;
    case 10:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *))Pl_control_return)(&Player_work);
            *(s32 *)(player + 0x184) = 0;
            player[0] |= 2;
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Eve_work16_main(u8 *obj) {
    Eve_work16_mode_tbl[obj[0x8]](obj);
}

void *Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80111D2C;

/* Spawns the scene object of its list entry (a shot of kind 0x2C, the loose
   object), keeps its pointer at 0x1C and moves to mode 1. */
void Eve_work16_init(void *work) {
    void *obj;

    obj = Sce_actor_spawn(&D_80111D2C);
    M2C_FIELD(obj, u8 *, 6) = (u8) (M2C_FIELD(obj, u8 *, 6) & 0xDF);
    M2C_FIELD(work, void **, 0x1C) = obj;
    M2C_FIELD(work, s8 *, 8) = 1;
}

s32 Eve_work16_box_check(void *);

/* Waits for the object it spawned to be at rest (step 0) inside a fixed box,
   then moves to mode 2. */
void Eve_work16_play(void *work) {
    void *obj;

    obj = M2C_FIELD(work, void **, 0x1C);
    if ((M2C_FIELD(obj, u8 *, 0xA) == 0) && (Eve_work16_box_check(obj) & 0xFF)) {
        M2C_FIELD(work, s8 *, 8) = 2;
        M2C_FIELD(work, s8 *, 9) = 0;
    }
}

RODATA_FILE(04);
void Sce_karma_add();

/* Scene for the object reaching the box: once the text is free, takes hold of
   the player, shows messages 0xD2 and 0xD3, releases the player and adds
   karma entry 0x1A, which lowers the meter by 8. Then does nothing more. */
void Eve_work16_goal_scene(void *arg) {
    u8 *work = arg;
    u8 *player = (u8 *)&Player_work;

    switch (work[9]) {
    case 0:
        if (*(s32 *)&Moji_flag & 0xF800000) {
            break;
        }
        work[9]++;
        break;
    case 1:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            *(s32 *)(player + 0xC) = 0;
            work[9]++;
        }
        break;
    case 2:
        player[0x448] = 0x30;
        work[9]++;
        break;
    case 3:
        player[0x448] = 0x35;
        ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xD2);
        work[9]++;
        break;
    case 4:
        if (*(s8 *)(player + 0xA7) < 0 && !(*(s32 *)&Moji_flag & 0x8000000)) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, 0xD3);
            work[9]++;
        }
        break;
    case 5:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            break;
        }
        work[9]++;
        break;
    case 6:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *))Pl_control_return)(player);
            player[0] |= 2;
            ((void (*)(s32))Sce_karma_add)(0x1A);
            work[9]++;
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

/* Tells whether the object's position is inside a fixed box, tested on all
   three axes. */
s32 Eve_work16_box_check(void *obj) {
    ActorVector *pos = (ActorVector *)((u8 *)obj + 0x14);

    if (D_80111D40 >= pos->x && pos->x >= D_80111D48 && D_80111D42 >= pos->y && pos->y >= D_80111D4A &&
           D_80111D44 >= pos->z && pos->z >= D_80111D4C) {
        return 1;
    }
    return 0;
}

