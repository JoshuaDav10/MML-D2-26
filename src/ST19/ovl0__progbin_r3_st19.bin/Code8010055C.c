#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_hazard.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
void Sce_actor_remove(s8);
extern SCE_TBL D_801171A8;
extern SCE_TBL D_80117188;
extern SCE_TBL D_801171B0;
extern SCE_TBL D_80117190;
extern SCE_TBL D_801171B8;
extern SCE_TBL D_80117198;
extern SCE_TBL D_801171C8;
extern SCE_TBL D_801171A0;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*Npc_stand_step_tbl[])(u8 *);
extern void (*Npc_patrol_step_tbl[])(u8 *);
extern void (*Npc_circuit_step_tbl[])(u8 *);
extern void (*Npc_wander_step_tbl[])(u8 *);
extern void (*Npc_talk_step_tbl[])(u8 *);
extern void (*Npc_talk2_step_tbl[])(u8 *);
extern void (*Npc_talk_side_step_tbl[])(u8 *);
extern void (*Npc_talk_save_step_tbl[])(u8 *);
extern void (*Npc_talk_anim8_step_tbl[])(u8 *);
extern void (*Actor63_mode_tbl[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*D_80118164[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*D_80118264[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_801182A8[])(u8 *);
extern void (*D_801182EC[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*D_80118480[])(u8 *);
extern void (*D_80118488[])(u8 *);
extern void (*D_80118494[])(u8 *);
extern void (*Scene41_step_tbl[])(u8 *);
extern void (*Big_actor09_r66_act_tbl[])(u8 *);
extern void (*Big_actor0A_r66_act_tbl[])(u8 *);
extern void (*Big_actor0B_r66_act_tbl[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];
extern u8 Player_weapon_right_no;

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

extern u8 Player_weapon_mode;
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 Area_map_set();
extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
void func_80100780(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_801005CC;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_801005CC;
typedef struct { u8 b[0x28]; } Panel_801005CC;
typedef struct { u8 b[8]; } Part_801005CC;
#define SLOT_801005CC ((TexSlot_801005CC *)0x1F800040)

/* Sets up the area being entered: its background, map grid, exit records, object list and look.
   Area 0 puts the chosen weapons on; area 3 sets story flag 0x31D; every area but 0 takes the
   weapons off. */
void Stage_area_enter(void) {
    extern s32 D_80116820[];
    extern void *D_80116970[];
    extern void *D_80116A88[];
    extern Panel_801005CC D_80116A98[];
    extern Part_801005CC D_80116B38[];
    extern s32 D_80116B90[];
    extern TexRect_801005CC Map_area_grids[];
    s8 *room = &Game_area_no;
    s32 area = *room;
    TexRect_801005CC *rect = (TexRect_801005CC *)0x80164004 + area;
    s8 *current;
    u8 *player;
    void *data;

    ((void (*)(s32))Bg_init)(D_80116820[area]);
    SLOT_801005CC->w = Map_area_grids[area].w;
    SLOT_801005CC->h = Map_area_grids[area].h;
    SLOT_801005CC->x = rect->x;
    SLOT_801005CC->y = Map_area_grids[area].y;
    SLOT_801005CC->right = SLOT_801005CC->w + SLOT_801005CC->x;
    SLOT_801005CC->bottom = SLOT_801005CC->h + SLOT_801005CC->y;
    data = Map_area_grids[area].data;
    SLOT_801005CC->buffer = 0x8015C000;
    SLOT_801005CC->data = data;
    player = (u8 *)&Player_work;
    switch (*room) {
    case 0:
        Player_weapon_mode = 1;
        break;
    case 3:
        Sce_flag_on(0x31D);
    default:
        player[0x44E] = 0;
        break;
    }
    current = &Game_area_no;
    *(void **)0x1F800050 = D_80116A88[*current];
    ((void (*)(void *, s32))Obj_list_create)(D_80116970[*current], *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_80116B38[D_80116B90[*current]], &D_80116A98[*current]);
    ((void (*)(s32))Area_map_set)(0);
    func_80100780();
}
#undef SLOT_801005CC

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 D_801171D0[];
extern u8 D_801171D8[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Empties the scene actor slots, sets the exit locks from a common list and the list of the
 * story phase, and clears the area routine's step. */
void func_80100780(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(D_801171D0, D_801171D8 + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80116C20[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_80116C20[Game_story_phase][Game_area_no](&Sce_area_work);
}

extern u8 Player_status_flag;
extern s16 Screen_fade_state;
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
s32 Screen_fade_start();
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine: once story flag 0x52 is set, takes the pad away, fades the sound
   and the screen out, and starts scene 0x42 when the fade has finished. */
void St19_area0_phase0_run(u8 *work) {
    u8 *flags;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x52)) {
            flags = &Player_status_flag;
            *flags |= 0x40;
            work[4]++;
        }
        break;
    case 1:
        Sound_fade_request(0x10);
        Screen_fade_start(0xD);
        work[4]++;
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Sce_event_start(0x42);
            work[4]++;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine: starts scene 0x41, once, when story flag 0x34 is set. */
void St19_area1_phase0_run(void *work) {
    if ((M2C_FIELD(work, u8 *, 4) == 0) && (Sce_flag_test(0x34) != 0)) {
        Sce_event_start(0x41);
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
    }
}

/* Does nothing. */
void func_8010094C(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void func_80100954(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_801171A8);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_801009A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80117188);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_801009EC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_801171B0);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100A38(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80117190);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100A84(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_801171B8);
        evp->x4 = 0xFF;
    }
}

/* Area routine: once, spawns one actor table and then removes the actors of
   scene slots 10 and 11. */
void St19_area3_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80117198);
        Sce_actor_remove(10);
        Sce_actor_remove(11);
        evp->x4 = 0xFF;
    }
}

/* Area routine. When flag 0x34 is set, removes the scene's actors and locks all
   exits; when flag 0x52 follows, takes the pad away, fades out, drops the message
   and starts scene 0x42, unlocking the exits. Does nothing if 0x52 was already set. */
void St19_area0_phase9_run(void *arg) {
    extern s16 Screen_fade_state;
    extern u8 Sound_fade_bits;
    extern u8 Player_status_flag;
    void MojiTaskKill(void);
    void Sce_actor_remove_all();
    void Sce_exit_lock_set();
    u8 *work = arg;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x52)) {
            work[4] = 0xFF;
        } else if (Sce_flag_test(0x34)) {
            Sce_actor_remove_all();
            Sce_exit_lock_set(0, 1, 0);
            work[4]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x52)) {
            u8 *flags = &Player_status_flag;

            *flags |= 0x40;
            work[4]++;
        }
        break;
    case 2:
        Sound_fade_request(0x10);
        Screen_fade_start(0xD);
        MojiTaskKill();
        work[4]++;
        break;
    case 3:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Sce_event_start(0x42);
            Sce_exit_lock_set(0, 0, 0);
            work[4]++;
        }
        break;
    case 4:
        work[4] = 0xFF;
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine: if story flag 0x34 is clear, sets it and starts scene 0x41. */
void St19_area1_phase9_run(void *work) {
    if ((M2C_FIELD(work, u8 *, 4) == 0) && (Sce_flag_test(0x34) == 0)) {
        Sce_flag_on(0x34);
        Sce_event_start(0x41);
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
    }
}

extern SCE_TBL D_801171C0;

/* Area routine: once, spawns one of two actor tables, chosen by story flag 0x52. */
void St19_area2_phase9_run(u8 *work) {
    SCE_TBL *table;
    s32 flag_set;

    if (work[4] == 0) {
        flag_set = Sce_flag_test(0x52);
        table = &D_801171B8;
        if (flag_set != 0) {
            table = &D_801171C0;
        }
        Sce_actor_spawn_table(table);
        work[4] = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Area routine: once, spawns an actor table and then removes some of its actors;
   which scene slots go depends on story flag 0x52. */
void St19_area3_phase9_run(void *work) {
    s8 last_slot;

    if (M2C_FIELD(work, u8 *, 4) == 0) {
        Sce_actor_spawn_table(&D_80117198);
        if (Sce_flag_test(0x52) != 0) {
            Sce_actor_remove(0);
            Sce_actor_remove(1);
            Sce_actor_remove(6);
            Sce_actor_remove(7);
            Sce_actor_remove(8);
            last_slot = 9;
        } else {
            Sce_actor_remove(0xA);
            Sce_actor_remove(0xB);
            last_slot = 6;
        }
        Sce_actor_remove(last_slot);
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100DDC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_801171C8);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100E28(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_801171A0);
        evp->x4 = 0xFF;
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
s32 func_801037DC(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_801037DC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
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

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(u8 *work) {
    Npc_stand_step_tbl[work[0xa]](work);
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
/* Standing, step 3: when the animation ends, starts again at step 0. */
void Npc_act_stand_after(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_patrol(u8 *work) {
    Npc_patrol_step_tbl[work[0xa]](work);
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
    } else if (func_801037DC((void *) actor, 0x40, 0x64) & 0xFF) {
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
        if (func_801037DC(actor, 0x40, 0x64) & 0xFF) {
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
    Npc_circuit_step_tbl[work[0xa]](work);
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
    } else if ((u8)func_801037DC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
        if ((u8)func_801037DC((void *)actor, 0x40, 0x64)) {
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
        if (func_801037DC(actor, 0x40, 0x64) & 0xFF) {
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
    Npc_wander_step_tbl[work[0xa]](work);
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

    if ((u8)func_801037DC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

    if (func_801037DC(actor, 0x40, 0x64) & 0xFF) {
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
    Npc_talk_step_tbl[actor[0x34b]](actor);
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
    Npc_talk2_step_tbl[actor[0x34b]](actor);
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
    Npc_talk_side_step_tbl[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_801037DC((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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
    Npc_talk_save_step_tbl[actor[0x34b]](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(void *, void *);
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
    Npc_talk_anim8_step_tbl[actor[0x34b]](actor);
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

extern s32 Player_examine_obj;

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

/* Tests whether the point `ahead` world units in front of the object is within `range` of the player on both X and Z.
   Height is not looked at. */
s32 func_801037DC(struct ACTOR_WORK *obj, s16 ahead, s32 range) {
    extern void Vec_offset_by_heading(void *, s32, s32, s32, s32);
    extern s16 Player_pos_z;
    u8 *work = (u8 *)obj;
    struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; } ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, *(s16 *)(work + 0x56), (s16)(ahead << 4), 0, 0);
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

#include "stage_colors_80103884.h"
/* Actor 0x40, routine 0: the part that rides on actor 0x41. Keeps last frame's placement, stores a
   random number, gives the five parts their normal colour (or the hit flash while byte 0xE is set),
   runs the mode routine and clears the flash. */
void Actor40_main(UpdateActor *actor) {
    extern void (*Actor40_mode_tbl[])();
#define self ((u8 *)actor)
    s8 i;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)(self + 0x15E) = 0;
    *(s16 *)(self + 0x346) = rand();
    if (*(s8 *)(self + 0xE) == 0) {
        i = 0;
        do {
            ((Parts_80103884 *)actor)->part[i].color = 0x4210;
            i++;
        } while (i < 5);
    } else {
        i = 0;
        do {
            ((Parts_80103884 *)actor)->part[i].color = 0x7FFF;
            i++;
        } while (i < 5);
    }
    Actor40_mode_tbl[self[8]](actor);
    self[0xE] = 0;
#undef self
}

/* Mode 0. Loads the model and body box. The contact attack (byte 0x73) and the life of the two guns
   come from the parameter row of kind 0x41, not 0x40. Starts the attack timer at 2400 frames and the
   gun timer at 180, and clears the three hit words. */
void Actor40_init(void *obj) {
    extern u8 *Actor_param_tbl;
    extern u8 Actor40_body_box[];
    void Sight_probe_init();
    typedef struct {
        u8 flags, pad1[7], routine, pad9[0x4B]; s16 x54, pad56, x58, pad5A[5]; s32 x64; u8 pad68[8]; s32 x70; u8 pad74[4]; u8 *x78;
        u8 pad7C[0x30]; u8 xAC, padAD[0xAB]; s32 x158, x15C; u8 pad160[0x168]; s32 x2C8, x2CC; u8 pad2D0[0x5C];
        s16 x32C, x32E, x330, x332;
    } Actor_801039B8;
    typedef struct { u8 pad0[6]; u16 color; } Part_801039B8;
    typedef struct { u8 pad0[0x180]; Part_801039B8 part[5]; } Parts_801039B8;
    typedef struct { s32 handle, pad4; } Slot_801039B8;
    typedef struct { u8 pad0[0x20]; Slot_801039B8 slot[3]; } Slots_801039B8;
    u8 *actor = obj;
    Actor_801039B8 *a = obj;
    u8 *work;
    u8 i;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 0x42;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    Sight_probe_init(actor + 0x300, 0, -0x60);
    a->x330 = 0;
    a->x332 = 0;
    a->x78 = Actor40_body_box;
    actor[0x73] = (*(u8 **)(Actor_param_tbl + 0x104))[0xA];
    work = actor + 0x2C8;
    a->x32C = (*(u8 **)(Actor_param_tbl + 0x104))[0xC] << 4;
    a->x32E = (*(u8 **)(Actor_param_tbl + 0x104))[0xC] << 4;
    actor[0x34B] = 0;
    actor[0x34C] = 0;
    a->x2C8 = 0;
    a->x2CC = 0;
    actor[8] = 1;
    *(s16 *)(actor + 0x15E) = 0;
    for (i = 0; i < 5; i++) {
        ((Parts_801039B8 *)actor)->part[i].color = 0x4210;
    }
    actor[0xAC] = 0;
    Obj_anim_set(actor, 0, 0);
    *(s16 *)(work + 0x6C) = 0x960;
    *(s16 *)(work + 0x7C) = 0xB4;
    work[0x81] = 0;
    work[0x82] = 0;
    *(s16 *)(work + 0x6E) = 0;
    *(s16 *)(work + 0x70) = 0;
    *(s16 *)(work + 0x72) = 0;
    work[0x85] = 0;
    for (i = 0; i < 3; i++) {
        ((Slots_801039B8 *)work)->slot[i].handle = 0;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80103B3C;
typedef struct { s32 value, pad; } Hit_80103B3C;
typedef struct {
    s32 pad0[2];
    Vec16_80103B3C spot, left, right;
    Hit_80103B3C hits[3];
} Work_80103B3C;
typedef struct {
    u8 flags, layer, kind, side, pad4[5], routine, padA[2];
    s8 owner;
    u8 padD[7];
    Vec16_80103B3C pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x56 - 0x28];
    u16 heading;
    u8 pad58[0x73 - 0x58];
    s8 shade;
    u8 pad74[0x180 - 0x74];
    Vec16_80103B3C joints[21];
    u8 leftMatrix[0x40];
    u8 rightMatrix[0x2C8 - 0x268];
    s32 pad2C8[2];
    Vec16_80103B3C spot, left, right;
    Hit_80103B3C hits[3];
    u8 path[0x14];
    s32 turned[4];
    Vec16_80103B3C offset;
    s16 leftLife, rightLife;
    u16 tilt, twist;
    u8 pad334[0x349 - 0x334];
    u8 mode, pad34A, action, pad34C, state;
} Actor_80103B3C;

#define actor ((Actor_80103B3C *)arg0)
/* Move a point forwards and to the side of the actor. */
#define PUSH_80103B3C(SPOT, FRONT, SIDE) \
    actor->turned[0] = actor->SPOT.x << 16; \
    actor->turned[1] = actor->SPOT.y << 16; \
    actor->turned[2] = actor->SPOT.z << 16; \
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&actor->SPOT, actor->turned, actor->heading & 0xFFF, 0, FRONT, SIDE);
/* Turn the leg offset by a limb's matrix and add it to a joint. */
#define LEG_80103B3C(MATRIX, JOINT) \
    actor->offset.x = 0; \
    actor->offset.y = 0xC59; \
    actor->offset.z = 0; \
    ((void (*)(void *, void *, void *))ApplyMatrix)(actor->MATRIX, &actor->offset, actor->turned); \
    actor->spot.x = actor->joints[JOINT].x + actor->turned[0]; \
    actor->spot.y = actor->joints[JOINT].y + actor->turned[1]; \
    actor->spot.z = actor->joints[JOINT].z + actor->turned[2];
#define TEST_80103B3C(SPOT, RADIUS, SLOT, TAIL) \
    ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)( \
        &actor->SPOT, RADIUS, 0, 0x8000, actor->layer, &actor->hits[SLOT].value, actor->shade | 0x5080000, 0, TAIL);

/* Mode 1. Takes hits on the two guns, then runs the homing attack table (byte 0x349), the action
   table (byte 9, skipped while bit 3 of byte 0x34D is set) and the gun table (byte 0x34B); the two
   own tables only for variant 0. Sits on its owner's first joint and adds its hit spheres, one on
   each gun only while that gun has life. */
void Actor40_play(void *arg0) {
    extern void (*Actor40_homing_tbl[])();
    extern void (*Actor40_gun_tbl[])();
    extern void (*Actor40_act_tbl[])();
    extern s32 Sight_probe_check();
    s32 Obj_work_get();
    void Actor40_gun_damage_take(u8 *actor_);
    void ApplyMatrix();
    M2C_UNK Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
    M2C_UNK Obj_anim_step_pose();
    M2C_UNK Obj_model_build_yaw();
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    Work_80103B3C *work = (Work_80103B3C *)((u8 *)actor + 0x2C8);
    u8 i;

    Actor40_gun_damage_take((u8 *)actor);
    Sight_probe_check(actor->path, actor);
    if (actor->side == 0) {
        Actor40_homing_tbl[actor->mode](actor);
    }
    if (!(actor->state & 8)) {
        Actor40_act_tbl[actor->routine](actor);
    }
    if (actor->side == 0) {
        Actor40_gun_tbl[actor->action](actor);
    }
    actor->pos = ((Actor_80103B3C *)((void *(*)(s8))Obj_work_get)(actor->owner))->joints[0];
    actor->fixedX = actor->pos.x << 16;
    actor->fixedY = actor->pos.y << 16;
    actor->fixedZ = actor->pos.z << 16;
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800138 = actor->tilt;
    *(u16 *)0x1F800148 = *(u16 *)((u8 *)actor + 0x332);
    Obj_model_build_yaw(actor);
    actor->spot = actor->joints[0];
    actor->spot.y -= 0xB8;
    TEST_80103B3C(spot, 0x118, 0, 0x80)
    actor->spot = actor->joints[1];
    PUSH_80103B3C(spot, 0x3C0, 0x3C0)
    TEST_80103B3C(spot, 0xB4, 0, 0x80)
    actor->spot = actor->joints[3];
    PUSH_80103B3C(spot, 0x3C0, -0x3C0)
    TEST_80103B3C(spot, 0xB4, 0, 0x80)
    LEG_80103B3C(leftMatrix, 2)
    TEST_80103B3C(spot, 0x118, 0, 0x80)
    LEG_80103B3C(rightMatrix, 4)
    TEST_80103B3C(spot, 0x118, 0, 0x80)
    actor->left = actor->joints[1];
    PUSH_80103B3C(left, -0xD40, -0x698)
    if (actor->leftLife >= 0) {
        TEST_80103B3C(left, 0x8C, 1, 0)
    }
    actor->right = actor->joints[3];
    PUSH_80103B3C(right, -0xD40, 0x698)
    if (actor->rightLife >= 0) {
        TEST_80103B3C(right, 0x8C, 2, 0)
    }
    for (i = 0; i < 3; i++) {
        work->hits[i].value = 0;
    }
}
#undef TEST_80103B3C
#undef LEG_80103B3C
#undef PUSH_80103B3C
#undef actor

/* Mode 2: gives the actor's slot back. */
void Actor40_free(void) {
    Actor_free();
}

/* Homing attack, entry 0 of the table by byte 0x349: once the timer at 0x334 is 0, turns to face the
   player, makes shot kind 2, holds it under joint 2 (later joint 4) and aims that side at the
   player. When the shot is ready, waits 10 frames and releases it; after the second one it goes to
   entry 1. The timer word is also written by the turning action (action 0).
   The do/while (0) is there for the match. */
void Actor40_homing_shoot(u8 *actor) {
    extern s16 Player_heading;
    s32 Shot_alloc();
    s32 Vec_pitch_step();
    s32 Vec_facing_check_fixed();
    void ApplyMatrix();
    u8 *work = actor + 0x2C8;
    u8 *player = (u8 *)&Player_work;
    u8 *shot;
    u8 *newShot;
    u8 *joint;
    u8 *pitchBase;
    u8 side;
    s32 jointNo;
    s32 offset;
    s32 angle;
    s32 turn;
    s16 pitch;
    s32 pitchStep;

    if (*(s16 *)(actor + 0x334) == 0) {
        side = 4;
        actor[0x34D] |= 8;
        if (actor[0xB] == 0) {
            side = 2;
        }
        if (actor[0x34A] == 0) {
            do {
            if (actor[0xB] == 0) {
                angle = (*(u16 *)(actor + 0x56) +
                         ((s32 (*)())Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
                *(u16 *)(actor + 0x56) = angle;
                if (Vec_facing_check_fixed(actor + 0x1C, angle, 0x400, player + 0x1C, Player_heading, 0x800) == 0) {
                    goto launched;
                }
            }
            } while (0);
            newShot = (u8 *)Shot_alloc();
            if (newShot != 0) {
                *(u8 **)(actor + 0x310) = newShot;
                newShot[0] = 1;
                newShot[2] = 2;
                newShot[4] = 0;
                newShot[3] = 0;
                newShot[0xD] = 2;
                actor[0x34E] = 0xA;
                actor[0x34D] |= 1;
            }
        }
    launched:
        if (work[0x85] & 1) {
            if (side == 2) {
                *(s16 *)(*(u8 **)(work + 0x48) + 0x14) = -0x400;
            } else {
                *(s16 *)(*(u8 **)(work + 0x48) + 0x14) = 0x400;
            }
            jointNo = side;
            offset = jointNo * 8;
            *(s16 *)(*(u8 **)(work + 0x48) + 0x16) = 0x11E0;
            *(s16 *)(*(u8 **)(work + 0x48) + 0x18) = -0x160;
            ApplyMatrix(actor + (jointNo * 32 + 0x1E8), (*(u8 **)(work + 0x48)) + 0x14, (*(u8 **)(work + 0x48)) + 0x1C);
            *(u16 *)((*(u8 **)(work + 0x48)) + 0x14) = *(u16 *)(actor + offset + 0x180) + *(s32 *)((*(u8 **)(work + 0x48)) + 0x1C);
            *(u16 *)((*(u8 **)(work + 0x48)) + 0x16) = *(u16 *)(actor + offset + 0x182) + *(s32 *)((*(u8 **)(work + 0x48)) + 0x20);
            *(u16 *)((*(u8 **)(work + 0x48)) + 0x18) = *(u16 *)(actor + offset + 0x184) + *(s32 *)((*(u8 **)(work + 0x48)) + 0x24);
            *(s32 *)((*(u8 **)(work + 0x48)) + 0x1C) = *(s16 *)((*(u8 **)(work + 0x48)) + 0x14) << 16;
            *(s32 *)((*(u8 **)(work + 0x48)) + 0x20) = *(s16 *)((*(u8 **)(work + 0x48)) + 0x16) << 16;
            *(s32 *)((*(u8 **)(work + 0x48)) + 0x24) = *(s16 *)((*(u8 **)(work + 0x48)) + 0x18) << 16;
            if (work[0x82] != 0) {
                joint = actor + (offset + 0x180);
                turn = ((s32 (*)())Vec_turn_step)(joint, &Player_pos, Vec_heading(joint, *(u8 **)(work + 0x48) + 0x14), 0x20);
                *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
                pitchBase = work + jointNo;
                pitchStep = Vec_pitch_step(joint, &Player_pos, *(s16 *)(pitchBase + 0x66), 0x20);
                pitch = *(s16 *)(pitchBase + 0x66);
                if (pitch == 0 || pitch >= 0xC01) {
                    *(u16 *)(pitchBase + 0x66) = (pitch + pitchStep) & 0xFFF;
                }
                shot = *(u8 **)(work + 0x48);
                if (*(s8 *)(shot + 0xC) != 0) {
                    if (work[0x86] == 0) {
                        turn = Vec_heading(actor + (side * 8 + 0x180), shot + 0x14);
                        *(s16 *)(*(u8 **)(work + 0x48) + 0x64) = turn;
                        *(s8 *)((*(u8 **)(work + 0x48)) + 0xC) -= 0x80;
                        work[0x82] = 0;
                        if (actor[0xB] != 0) {
                            *(s16 *)(work + 0x6C) = 0x12C;
                            work[0x81] = 1;
                            work[0x82] = 0;
                            actor[0xB] = 0;
                            work[0x85] &= 0xFE;
                        } else {
                            actor[0xB] = 1;
                            work[0x86] = 0xA;
                            work[0x85] &= 0xFE;
                        }
                    } else {
                        work[0x86]--;
                    }
                }
            } else {
                work[0x82] = 1;
            }
        }
    } else {
        (*(s16 *)(actor + 0x334))--;
    }
}

/* Homing attack, entry 1: brings the two aim pitches (0x330 and 0x332) back to 0, up through 0xFFF
   by 0x20 a frame or at once if already 0x800 or less. When both are done, goes to entry 2. */
void Actor40_homing_lower(void *actor) {
    s16 pitch0;
    s16 pitch1;
    void *work;

    pitch0 = M2C_FIELD(actor, s16 *, 0x330);
    work = actor + 0x2C8;
    if (pitch0 >= 0x801) {
        M2C_FIELD(actor, s16 *, 0x330) = (s16) ((pitch0 + 0x20) & 0xFFF);
    } else {
        M2C_FIELD(actor, s16 *, 0x330) = 0;
        M2C_FIELD(actor, u8 *, 0x34A) = (u8) (M2C_FIELD(actor, u8 *, 0x34A) | 1);
    }
    pitch1 = M2C_FIELD(work, s16 *, 0x6A);
    if (pitch1 >= 0x801) {
        M2C_FIELD(work, s16 *, 0x6A) = (s16) ((pitch1 + 0x20) & 0xFFF);
    } else {
        M2C_FIELD(work, s16 *, 0x6A) = 0;
        M2C_FIELD(work, u8 *, 0x82) = (u8) (M2C_FIELD(work, u8 *, 0x82) | 2);
    }
    if (M2C_FIELD(work, u8 *, 0x82) == 3) {
        M2C_FIELD(work, u8 *, 0x82) = 0U;
        M2C_FIELD(work, s8 *, 0x81) = 2;
    }
}

/* Homing attack, entry 2: turns toward a point ahead of the owner, 0x20 a frame. When no turn is
   left and the owner is not in action 5, goes back to entry 0 and lets the action table run again. */
void Actor40_homing_turn_back(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_80104548;
    typedef struct { s32 x, y, z, pad; } LVec_80104548;
    M2C_UNK Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
    s32 Obj_work_get();
    s16 Vec_turn_step(void *, void *, s16, s16);
    s32 raw;
    u8 *point = actor + 0x324;
    u8 *owner;
    s16 turn;

    owner = (u8 *)Obj_work_get(*(s8 *)(actor + 0xC));
    *(SVec_80104548 *)(actor + 0x324) = *(SVec_80104548 *)(owner + 0x14);
    *(LVec_80104548 *)(actor + 0x314) = *(LVec_80104548 *)(owner + 0x1C);
    Vec_move_by_heading(point, actor + 0x314, *(s16 *)(owner + 0x56), 0xC00, 0, 0);
    turn = raw = ((int (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, point, *(s16 *)(actor + 0x56), 0x20);
    if (turn == 0 && owner[9] != 5) {
        actor[0x349] = 0;
        actor[0xD] = 0;
        actor[0xA] = 0;
        actor[0x34D] &= 0xF7;
    } else {
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    }
}

extern s16 Player_pos_y;

/* Gun table, entry 0: counts down the timer at 0x344, then waits until the player is level with this
   actor or higher (Y grows downward) and starts the gun volleys. */
void Actor40_gun_wait(u8 *actor) {
    if (*(u16 *)(actor + 0x344) != 0) {
        *(u16 *)(actor + 0x344) -= 1;
        return;
    }
    if (Player_pos_y <= *(s16 *)(actor + 0x16)) {
        *(u16 *)(actor + 0x344) = 0;
        actor[0x34B] = 1;
        actor[0x34F] = 0;
        actor[0x34D] |= 2;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Vec_fixed_to_short();
void Vec_offset_by_heading();

typedef struct { s16 x, y, z; u16 angle; } Muzzle_801046A0;
typedef struct { s32 x, y, z, pad; } Fixed_801046A0;
extern Muzzle_801046A0 Actor40_gun_offset_tbl[];

typedef struct { s16 x, y, z, pad; } Cell_801046A0;
typedef struct { u8 pad00[0x180]; Cell_801046A0 cells[4]; } Actor_801046A0;

/* Gun table, entry 1: every sixth frame fires shot kind 1 from each gun that has life left, with the
   position and angle offsets of the current volley (six of them, mirrored for the second gun). After
   twelve volleys sets the timer to 180 and goes back to entry 0. */
void Actor40_gun_shoot(u8 *actor) {
    u8 *work = actor + 0x2C8;
    s8 volley;
    s8 i;
    s32 joint;
    u16 angle;
    u8 *shot;
    s32 velocity[4];

    if (work[0x87] >= 6) {
        volley = work[0x87] - 6;
    } else {
        volley = work[0x87];
    }
    if (*(u16 *)(work + 0x7C) == 0) {
        i = 1;
        Sound_call2(0x1B3, actor + 0x14);
        do {
            if (((s16 *)(work + 0x64))[i] > 0) {
                shot = Shot_alloc();
                if (shot != NULL) {
                    shot[0] = 3;
                    shot[2] = 1;
                    shot[4] = 0;
                    shot[0xF] = 4;
                    if (i == 0) {
                        angle = Actor40_gun_offset_tbl[volley].angle;
                    } else {
                        angle = (0xFFF - Actor40_gun_offset_tbl[volley].angle) & 0xFFF;
                    }
                    *(s16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + angle) & 0xFFF;
                    joint = 3;
                    if (i == 0) {
                        joint = 1;
                    }
                    *(s16 *)(shot + 0x14) = ((Actor_801046A0 *)actor)->cells[joint].x;
                    *(s16 *)(shot + 0x18) = ((Actor_801046A0 *)actor)->cells[joint].z;
                    *(s16 *)(shot + 0x16) = ((Actor_801046A0 *)actor)->cells[joint].y;
                    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                    if (i == 0) {
                        Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF,
                                      Actor40_gun_offset_tbl[volley].x, Actor40_gun_offset_tbl[volley].y, Actor40_gun_offset_tbl[volley].z);
                    } else {
                        Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF,
                                      Actor40_gun_offset_tbl[volley].x, Actor40_gun_offset_tbl[volley].y, -Actor40_gun_offset_tbl[volley].z);
                    }
                    Vec_offset_by_heading(velocity, *(s16 *)(shot + 0x64), 0x600, 0, 0);
                    *(Fixed_801046A0 *)(work + 0x4C) = *(Fixed_801046A0 *)velocity;
                    Vec_fixed_to_short(work + 0x4C, work + 0x5C);
                    *(s16 *)(shot + 0x44) = *(u16 *)(work + 0x5C) << 8;
                    *(s16 *)(shot + 0x48) = *(u16 *)(work + 0x60) << 8;
                    *(s16 *)(shot + 0x46) = 0;
                }
            }
            i--;
        } while (i >= 0);
        *(u16 *)(work + 0x7C) = 6;
        work[0x87]++;
    }
    *(u16 *)(work + 0x7C) -= 1;
    if (work[0x87] == 0xC) {
        *(u16 *)(work + 0x7C) = 0xB4;
        work[0x83] = 0;
    }
}

s32 Obj_work_get();

typedef struct {
    u8 pad0[0x4C];
    ActorFixed fixed;
    ActorVector pos;
    u8 pad64[0x6C - 0x64];
    s16 timer;
    u8 pad6E[0x74 - 0x6E];
    s16 turn;
    s16 x76;
    u8 pad78[0x80 - 0x78];
    u8 stage;
} Turn_80104954;
typedef struct {
    u8 pad0[0xA];
    u8 phase, padB;
    s8 target;
    u8 options;
    u8 padE[0x14 - 0xE];
    ActorVector pos;
    ActorFixed fixed;
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0x2C8 - 0x58];
    Turn_80104954 work;
} Actor_80104954;

/* Action 0: keeps turned toward a point ahead of the owner. When the owner sets bit 2 of byte 0xD,
   clears the word at 0x334 and then turns with a rate that grows at set frames until its angle equals
   the owner's. The word is also the homing attack's timer: with variant 0 the clearing starts that
   attack on the next frame, and the attack skips this action until it is over. */
void Actor40_act_turn(Actor_80104954 *actor) {
    extern s16 D_80117A44[];
    extern s16 D_80117A50[];
    Turn_80104954 *work = &actor->work;
    Actor_80104954 *target;

    if (actor->phase == 0) {
        if (actor->options & 4) {
            actor->phase++;
            work->turn = 0xC;
            work->x76 = 8;
            work->timer = 0;
            work->stage = 0;
        } else {
            ActorVector *pos;

            target = ((Actor_80104954 *(*)(s32))Obj_work_get)(actor->target);
            pos = &work->pos;
            work->pos = target->pos;
            work->fixed = target->fixed;
            Vec_move_by_heading(pos, &work->fixed, target->angle, 0xC00, 0, 0);
            actor->angle = (actor->angle + Vec_turn_step(&actor->pos, pos, actor->angle, 0x20)) & 0xFFF;
        }
    } else if (actor->options & 4) {
        ActorVector *pos;

        work->timer++;
        if (work->stage != 4 && work->timer == D_80117A50[work->stage]) {
            work->turn = D_80117A44[work->stage];
            work->stage++;
        }
        target = ((Actor_80104954 *(*)(s32))Obj_work_get)(actor->target);
        pos = &work->pos;
        work->pos = target->pos;
        work->fixed = target->fixed;
        Vec_move_by_heading(pos, &work->fixed, target->angle, 0xC00, 0, 0);
        actor->angle = (actor->angle + Vec_turn_step(&actor->pos, pos, actor->angle, work->turn)) & 0xFFF;
        if (target->angle == actor->angle) {
            actor->options = 0;
            actor->phase = 0;
        }
    }
}

extern u8 D_80117A5C;
extern u8 D_80117A5D;
extern s16 D_80117A5E;
extern s32 D_80117A60;
u8 *Effect_alloc(void);
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);

typedef struct {
    u8 *smoke[4];
    ActorVector pos[2];
    s32 hit[8][2];
    u8 pad60[2];
    struct {
        s16 left;
    } life[3];
} PartWork_80104B80;

typedef struct {
    u8 pad0[0x180];
    ActorVector points[6];
} PartActor_80104B80;

/* Takes hits on the two guns (hit words 1 and 2): sound, flash on that part, life off. A gun with
   life below 0 gets an effect kind 0 that follows it, with one blast when it is made. */
void Actor40_gun_damage_take(u8 *actor) {
    PartWork_80104B80 *work = (PartWork_80104B80 *)(actor + 0x2C8);
    u8 i;
    s32 damage;
    u8 *blast;

    for (i = 1; i < 3; i++) {
        damage = work->hit[i][0] & 0xFFFFFF;
        if (damage != 0) {
            Sound_call2(0xA0, &((PartActor_80104B80 *)actor)->points[i * 2 - 1]);
            work->life[i].left -= damage;
            ((PartActor_80104B80 *)actor)->points[i * 2 - 1].pad = 0x7FFF;
        }
        if (work->life[i].left < 0) {
            if (work->smoke[i - 1] == NULL) {
                work->smoke[i - 1] = ((u8 *(*)(void *, u8, u8, s16, s32, s32))Effect00_emitter_spawn)(
                    &work->pos[i - 1], D_80117A5C, D_80117A5D, D_80117A5E, D_80117A60, 0);
                blast = Effect_alloc();
                if (blast != NULL) {
                    blast[0] = 5;
                    blast[2] = 0x80;
                    blast[3] = 0x40;
                    blast[0xD] = 1;
                    *(s16 *)(blast + 0x38) = work->pos[i - 1].x;
                    *(s16 *)(blast + 0x3A) = work->pos[i - 1].y;
                    *(s16 *)(blast + 0x3C) = work->pos[i - 1].z;
                }
            } else {
                *(s16 *)(work->smoke[i - 1] + 0x1C) = work->pos[i - 1].x;
                *(s16 *)(work->smoke[i - 1] + 0x1E) = work->pos[i - 1].y;
                *(s16 *)(work->smoke[i - 1] + 0x20) = work->pos[i - 1].z;
            }
        }
    }
}

M2C_UNK Obj_anim_step_pose();
void Actor40_gun_damage_take(u8 *actor);
M2C_UNK Obj_model_build_yaw();
extern void (*Actor40_die_act_tbl[])();

/* Mode 3, set by the owner when its life is gone. Still takes gun hits, runs the dying action table
   (byte 9), keeps the two gun points on their joints and builds the model. */
void Actor40_die(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_80104D38;
    typedef struct { s32 x, y, z, pad; } Fixed_80104D38;
    typedef struct {
        u8 pad0[0x56];
        u16 angle;
        u8 pad58[0x188 - 0x58];
        Vec_80104D38 leftPart, pad190, rightPart;
        u8 pad1A0[0x2D8 - 0x1A0];
        Vec_80104D38 left, right;
        u8 pad2E8[0x314 - 0x2E8];
        Fixed_80104D38 fixed;
    } Actor_80104D38;
#define self ((Actor_80104D38 *)actor)

    Actor40_gun_damage_take(actor);
    Actor40_die_act_tbl[actor[9]](actor);
    self->left = self->leftPart;
    self->fixed.x = self->left.x << 16;
    self->fixed.y = self->left.y << 16;
    self->fixed.z = self->left.z << 16;
    Vec_move_by_heading(&self->left, &self->fixed, self->angle & 0xFFF, 0, -0xD40, -0x698);
    self->right = self->rightPart;
    self->fixed.x = self->right.x << 16;
    self->fixed.y = self->right.y << 16;
    self->fixed.z = self->right.z << 16;
    Vec_move_by_heading(&self->right, &self->fixed, self->angle & 0xFFF, 0, -0xD40, 0x698);
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800138 = *(u16 *)(actor + 0x330);
    *(u16 *)0x1F800148 = *(u16 *)(actor + 0x332);
    Obj_model_build_yaw(actor);
#undef self
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Dying action 0: starts animation 1 with its sound and frees a homing shot still being held. */
void Actor40_die_start(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 1;
    Obj_anim_set(actor, 1, 0);
    M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    Sound_call2(0x1B4, actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 0x34D) & 1) {
        Shot_free(M2C_FIELD(actor, void **, 0x310));
    }
}

/* Dying action 1: at the animation's mark (bit 0 of byte 0xA6) clears the fall speed, sets the fall
   acceleration to 0x40 and goes on. */
void Actor40_die_wait(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA6) & 1) {
        M2C_FIELD(actor, s16 *, 0x46) = 0;
        M2C_FIELD(actor, s16 *, 0x4E) = 0x40;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

M2C_UNK Swing_Camera2(M2C_UNK, M2C_UNK, M2C_UNK, ActorVector *);
s32 Obj_map_collide(NpcActor *);

/* Dying action 2: falls until the map stops it, then plays the landing sound, shakes the camera,
   starts animation 2 and adds 0x120 to Y. */
void Actor40_die_fall(NpcActor *actor) {
    ActorVector *pos;

    Obj_move_by_heading(actor, 0, M2C_FIELD(actor, s16 *, 0x46), 0);
    M2C_FIELD(actor, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x46) + M2C_FIELD(actor, u16 *, 0x4E));
    if (Obj_map_collide(actor) & 0x3000) {
        pos = &actor->pos;
        Sound_call2(0x1B5, pos);
        actor->action = 2;
        actor->step += 1;
        Obj_anim_set(actor, 2, 0);
        Swing_Camera2(0xF, 0x7D0, 0x1388, pos);
        M2C_FIELD(actor, s16 *, 0x334) = 0;
        actor->pos.y = (u16) actor->pos.y + 0x120;
    }
}

#include "stage_debris_80104fe8.h"
/* Dying action 3: while the animation is over, makes a blast (effect 0x80) at a random one of eight
   joint offsets, one every fifth frame, until story flag 0x52 is set. */
void Actor40_die_blast(u8 *actor) {
    extern Spot_80104FE8 D_80117A64[];
    u8 *blast;
    u8 joint;
    u8 index;

    if (*(s8 *)(actor + 0xA7) == -1) {
        if (*(s16 *)(actor + 0x334) == 0) {
            index = actor[0x346] & 7;
            joint = D_80117A64[index].joint;
            *(Vec_80104FE8 *)(actor + 0x324) = D_80117A64[actor[0x346] & 7].offset;
            blast = Effect_alloc();
            if (blast != 0) {
                blast[0] = 5;
                blast[2] = 0x80;
                blast[3] = 0x40;
                blast[0xD] = actor[0x346] & 3;
                *(s16 *)(blast + 0x38) = ((Vec_80104FE8 *)((joint << 3) + actor + 0x180))[0].x + *(u16 *)(actor + 0x324);
                *(s16 *)(blast + 0x3A) = ((Vec_80104FE8 *)((joint << 3) + actor + 0x180))[0].y + *(u16 *)(actor + 0x326);
                *(s16 *)(blast + 0x3C) = ((Vec_80104FE8 *)((joint << 3) + actor + 0x180))[0].z + *(u16 *)(actor + 0x328);
            }
            *(s16 *)(actor + 0x334) = 4;
        } else {
            (*(s16 *)(actor + 0x334))--;
        }
        if (Sce_flag_test(0x52) != 0) {
            actor[9]++;
        }
    }
}

/* Does nothing. */
void func_8010514C(EVE_WORK *work) {
}

#include "stage_st14_pose.h"
extern void (*Actor40_r1_act_tbl[])(u8 *);

/* Runs the action picked by byte 9 (no mode table), saves the last position and angles, and steps
   the animation; while byte 0xD is not 0 it only rebuilds the present pose. */
void Actor40_r1_main(u8 *actor) {
    Actor40_r1_act_tbl[actor[9]](actor);
    *(St14Vec *)(actor + 0x2C) = *(St14Vec *)(actor + 0x14);
    *(St14Fix *)(actor + 0x34) = *(St14Fix *)(actor + 0x1C);
    *(St14Vec *)(actor + 0x5C) = *(St14Vec *)(actor + 0x54);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((void *)actor);
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
}

extern u8 Scene_shot;

/* Routine 1 action 0: sets scale, colour, heading and model and holds
   the first frame of animation 8 (byte 0xD not 0 stops the animation). If the scene is already at
   shot 5, goes straight to action 4. */
void Actor40_r1_act_start(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
        M2C_FIELD(actor, s16 *, 0x56) = 0x400;
        M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
        Obj_model_set((s32) actor, (s32) (actor + 3));
        Obj_anim_set(actor, 8, 0);
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        if (Scene_shot == 5) {
            M2C_FIELD(actor, s8 *, 9) = 4;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
    }
}

M2C_UNK Obj_anim_step_pose();
M2C_UNK Obj_model_build_rot(void *);

/* Routine 1 action 1: once, sets Y to -0x82 and rebuilds the model. */
void Actor40_r1_act1(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x16) = -0x82;
        Obj_anim_step_pose();
        Obj_model_build_rot(actor);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

M2C_UNK Obj_anim_step_pose();
M2C_UNK Obj_model_build_rot(void *);

/* Routine 1 action 2: once, sets Y to 0x46 and rebuilds the model. */
void Actor40_r1_act2(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x16) = 0x46;
        Obj_anim_step_pose();
        Obj_model_build_rot(actor);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Routine 1 action 3: lets the animation run again (byte 0xD = 0). */
void Actor40_r1_act_resume(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s8 *, 0xD) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

extern s32 Scene_cue_time;

/* Routine 1 action 4: moves to a fixed point, and lets the animation run from cue time 0x2D. */
void Actor40_r1_act4(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x14) = -0x6A4;
        M2C_FIELD(actor, s16 *, 0x16) = -0x14;
        M2C_FIELD(actor, s16 *, 0x18) = -0x9F6;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x2D) {
        M2C_FIELD(actor, s8 *, 0xD) = 0;
    }
}

/* Routine 1 action 5: sets animation 9, held still until cue time 5. */
void Actor40_r1_act5(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 9, 0);
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 5) {
        M2C_FIELD(actor, u8 *, 0xD) = 0U;
    }
}

/* Actor 0x41, routine 0: keeps last frame's placement, gives the eight parts their normal colour,
   stores a random number and runs the mode routine. */
void Actor41_main(void *obj) {
    extern void (*Actor41_mode_tbl[])(void *);
    UpdateActor *actor = obj;
    u8 *work = (u8 *)actor + 0x2E8;
    s8 i;
    typedef struct { u8 pad0[6]; u16 color; } Part_80105474;
    typedef struct { u8 pad0[0x180]; Part_80105474 part[8]; } Parts_80105474;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0;
    for (i = 0; i < 8; i++) {
        ((Parts_80105474 *)actor)->part[i].color = 0x4210;
    }
    *(s16 *)(work + 0x78) = rand();
    Actor41_mode_tbl[((u8 *)actor)[8]](actor);
}

#include "stage_big_enemy_8010556c.h"
/* Mode 0. Body life, contact attack and the life of the two guns come from the kind's parameter
   row (the guns' two words are called armor and armorMax by the type here). Makes actor 0x40 on its
   first joint and links the two by byte 0xC, and opens a life bar. */
void Actor41_init(u8 *actor) {
    extern u8 **Actor_param_tbl;
    extern u8 Actor41_body_box[];
    u8 *Actor_alloc();
    s32 Obj_anim_set_pose();
    void Sight_probe_init();
    void Hud_bar_color_alloc();
    void Obj_model_set();
    u8 *work;
    u8 *rider;
    s8 i;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 0x42;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(u8 **)(actor + 0x78) = Actor41_body_box;
    Sight_probe_init(actor + 0x334, 0, -0x60);
    work = actor + 0x2E8;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    ((BigEnemy_8010556C *)actor)->healthMax = ((BigEnemy_8010556C *)actor)->healthShown = ((BigEnemy_8010556C *)actor)->health = Actor_param_tbl[actor[2]][8] << 6;
    i = 0;
    ((BigEnemy_8010556C *)actor)->armor = Actor_param_tbl[actor[2]][0xB] << 4;
    ((BigEnemy_8010556C *)actor)->armorMax = Actor_param_tbl[actor[2]][0xB] << 4;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0x15E) = 0;
    do {
        ((BigEnemy_8010556C *)actor)->shade[i].color = 0x4210;
    } while (++i < 8);
    work[0x7B] |= 4;
    actor[0xAD] = actor[0xAC] = 3;
    Obj_anim_set_pose(actor, actor[0xAC], 0);
    Obj_model_build_yaw(actor);
    rider = Actor_alloc();
    if (rider != 0) {
        rider[0] = 1;
        rider[2] = 0x40;
        rider[3] = 0;
        rider[4] = 0;
        rider[5] = 0;
        *(u16 *)(rider + 0x56) = *(u16 *)(actor + 0x56);
        rider[0xC] = actor[1];
        rider[0xD] = 0;
        rider[0xE] = 0;
        rider[0xF] = 0;
        *(u16 *)(rider + 0x14) = *(u16 *)(actor + 0x180);
        *(u16 *)(rider + 0x16) = *(u16 *)(actor + 0x182);
        *(u16 *)(rider + 0x18) = *(u16 *)(actor + 0x184);
        *(s32 *)(rider + 0x1C) = *(s16 *)(rider + 0x14) << 16;
        *(s32 *)(rider + 0x20) = *(s16 *)(rider + 0x16) << 16;
        *(s32 *)(rider + 0x24) = *(s16 *)(rider + 0x18) << 16;
    }
    actor[0xC] = rider[1];
    *(u8 **)(actor + 0x78) = Actor41_body_box;
    work[0x7C] = 0x14;
    work[0x80] = 0xC;
    work[0x81] = 8;
    *(s16 *)(work + 0x6C) = 0;
    *(s16 *)(work + 0x68) = 0;
    *(s16 *)(work + 0x6C) = 0xF0;
    *(s16 *)(work + 0x6A) = 0;
    work[0x7E] = 0;
    work[0x82] = 0;
    *(s16 *)(work + 0x6E) = 0;
    work[0x7F] = 0;
    *(s32 *)(work + 0x2C) = 0;
    *(s32 *)(work + 0x34) = 0;
    *(s32 *)(work + 0x3C) = 0;
    work[0x7D] = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 8) = 0;
    *(s32 *)(work + 0) = 0;
    *(s32 *)(work + 4) = 0;
    *(s16 *)(work + 0x74) = 0;
    *(s16 *)(work + 0x6E) = 0x68;
    Hud_bar_color_alloc(actor, 0, 0, 0x60, 0x2C786060);
}

typedef struct { s16 x, y, z, pad; } Vec16_80105818;
typedef struct { s32 value, pad; } Hit_80105818;
typedef struct {
    u8 pad0[0xC];
    s32 turned[4];
    Vec16_80105818 spot;
    u8 pad24[8];
    Hit_80105818 hits[4];
    u8 path[0x1C];
    u16 tilt, twist;
    u8 pad6C[4];
    s16 leftLife, rightLife;
    u8 pad74[7];
    u8 state, pad7C, attack;
    s8 target;
} Work_80105818;
typedef struct {
    u8 flags, layer, kind, side, pad4[4], routine, step, padA[0xA];
    Vec16_80105818 pos;
    u8 pad1C[0x56 - 0x1C];
    u16 heading;
    u8 pad58[0x73 - 0x58];
    s8 shade;
    u8 pad74[0xA6 - 0x74];
    u8 cue;
    u8 padA7[0x180 - 0xA7];
    Vec16_80105818 joints[20];
    u8 pad220[0x2E8 - 0x220];
    Work_80105818 work;
} Actor_80105818;

#define actor ((Actor_80105818 *)arg0)
/* Test one body sphere: its centre is a joint raised or lowered by RISE. */
#define SPOT_80105818(JOINT, RISE) \
    work->spot = actor->joints[JOINT]; \
    work->spot.y += RISE;
#define PUSH_80105818(FRONT) \
    work->turned[0] = work->spot.x << 16; \
    work->turned[1] = work->spot.y << 16; \
    work->turned[2] = work->spot.z << 16; \
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->spot, work->turned, actor->heading & 0xFFF, FRONT, 0, 0);
#define TEST_80105818(RADIUS, SLOT, COLOR, TAIL) \
    ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)( \
        &work->spot, RADIUS, 0, 0x8000, actor->layer, &work->hits[SLOT].value, actor->shade | COLOR, 0, TAIL);

/* Mode 1, a walker: takes damage, breaks the map it walks into, runs the action (byte 9) and, while a
   gun is left, the gun table (byte 0x365). Adds its body and gun hit spheres. The animation's marks
   give the footfall (sound and camera shake; walking stops) and the start of the next stride. */
void Actor41_play(UpdateActor *arg0) {
    extern void (*Actor41_act_tbl[])();
    extern void (*Actor41_gun_tbl[])();
    extern u8 D_800A395F;
    extern s32 Sight_probe_check();
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    void Actor41_damage_take();
    void Actor41_map_break(void *arg0_);
    Work_80105818 *work = &actor->work;

    Actor41_damage_take(actor);
    if (actor->routine != 3) {
        if (actor->work.state & 4) {
            Actor41_map_break(actor);
        }
        Sight_probe_check(actor->work.path, actor);
        Actor41_act_tbl[actor->step](actor);
        if (actor->work.target != -1 && (actor->work.state & 4)) {
            Actor41_gun_tbl[actor->work.attack](actor);
        }
        Obj_anim_step_pose(actor);
        *(u16 *)0x1F80014A = work->tilt;
        *(u16 *)0x1F800162 = *(u16 *)((u8 *)work + 0x6A);
        Obj_model_build_yaw(actor);
        SPOT_80105818(0, 0x40)
        TEST_80105818(0xB4, 0, 0x5080000, 0)
        SPOT_80105818(1, 0x14)
        TEST_80105818(0xA0, 3, 0x5080000, 0x80)
        SPOT_80105818(2, 0x59)
        TEST_80105818(0xA0, 3, 0x5080000, 0x80)
        SPOT_80105818(5, 0x59)
        TEST_80105818(0xA0, 3, 0x5080000, 0x80)
        SPOT_80105818(3, 0xA0)
        PUSH_80105818(0x2C0)
        TEST_80105818(0xA3, 3, 0x5080000, 0x80)
        SPOT_80105818(6, 0xA0)
        PUSH_80105818(0x2C0)
        TEST_80105818(0xA3, 3, 0x5080000, 0x80)
        if (work->leftLife > 0) {
            SPOT_80105818(4, -0x20)
            TEST_80105818(0x24, 1, 0x4080000, 0)
        }
        if (work->rightLife > 0) {
            SPOT_80105818(7, -0x20)
            TEST_80105818(0x24, 2, 0x4080000, 0)
        }
        if ((actor->cue & 1) || (work->state & 1)) {
            work->state &= 0xFD;
            if (work->state & 1) {
                if (D_800A395F == 0) {
                    Swing_Camera2(0xF, 0x7D0, 0x1388, (ActorVector *)&actor->pos);
                }
            } else {
                Sound_call2(0x1B0, &actor->pos);
                Swing_Camera2(0xF, 0x7D0, 0x1388, (ActorVector *)&actor->pos);
            }
            work->state |= 1;
        }
        if (actor->cue & 4) {
            work->state = (work->state & 0xFE) | 2;
        }
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_yaw(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x12C, 0x200, 1);
    }
    work->hits[0].value = 0;
    work->hits[1].value = 0;
    work->hits[2].value = 0;
    work->hits[3].value = 0;
}
#undef SPOT_80105818
#undef PUSH_80105818
#undef TEST_80105818
#undef actor

/* Mode 2: gives the actor's slot back. */
void Actor41_free(void) {
    Actor_free();
}

/* Gun table, entry 0: while the player is not above actor 0x40 and is within a quarter turn either
   way of straight ahead, turns the current gun toward the player. After the delay, goes to the firing
   entry once the player is near enough (squared distance at 0x80) and the gun points at the player;
   at once if that gun is broken. */
void Actor41_gun_aim(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_80105E30;
    typedef struct { u8 pad0[0x180]; SVec_80105E30 point[8]; } Body_80105E30;
    typedef struct { u8 pad[0x68]; s16 aim[4]; s16 ammo[4]; } Work_80105E30;
    s32 Obj_work_get();
    s16 Vec_turn_step(void *, void *, s16, s16);
    s32 Vec_facing_check_fixed();
    extern s16 Player_heading, Player_pos_y;
    Work_80105E30 *work = (Work_80105E30 *)(actor + 0x2E8);
    u8 *rider;
    u8 *player;
    s32 joint;
    s16 turn;
    s32 angle;

    rider = (u8 *)Obj_work_get(*(s8 *)(actor + 0xC));
    player = (u8 *)&Player_work;
    do {} while (0);
    if (*(s16 *)(player + 0x16) >= *(s16 *)(rider + 0x16)) {
        if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            joint = 7;
            if (*(s8 *)(actor + 0x366) == 0) {
                joint = 4;
            }
            if (work->ammo[*(s8 *)(actor + 0x366)] > 0) {
                turn = ((s16 (*)(void *, void *, s32, s32))Vec_turn_step)(&((Body_80105E30 *)actor)->point[joint], player + 0x14,
                                     (*(s16 *)(actor + 0x56) + work->aim[*(s8 *)(actor + 0x366)]) & 0xFFF, 0xC);
                work->aim[*(s8 *)(actor + 0x366)] = (work->aim[*(s8 *)(actor + 0x366)] + turn) & 0xFFF;
            }
            if (*(s8 *)(actor + 0x364) == 0) {
                if (work->ammo[*(s8 *)(actor + 0x366)] > 0) {
                    if (*(u32 *)(actor + 0x80) > 0x7FFFFF) {
                        return;
                    }
                    *(s32 *)(actor + 0x2F4) = ((Body_80105E30 *)actor)->point[joint].x << 16;
                    *(s32 *)(actor + 0x2F8) = ((Body_80105E30 *)actor)->point[joint].y << 16;
                    *(s32 *)(actor + 0x2FC) = ((Body_80105E30 *)actor)->point[joint].z << 16;
                    if (Vec_facing_check_fixed(actor + 0x2F4, (*(s16 *)(actor + 0x56) + work->aim[*(s8 *)(actor + 0x366)]) & 0xFFF,
                                      0x10, player + 0x1C, Player_heading, 0x800) == 0) {
                        return;
                    }
                }
                actor[0x365]++;
            } else {
                actor[0x364]--;
            }
        }
    }
}

typedef struct {
    u8 pad00[0x68];
    s16 turn[2];
    u8 pad6C[4];
    s16 armLife[2];
    u8 pad74[0x7C - 0x74];
    u8 timer, x7D;
    s8 arm;
} GunnerWork_8010601C;

typedef struct {
    u8 pad00[0x14];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0x180 - 0x58];
    ActorVector joints[16];
    u8 pad200[0x2E8 - 0x200];
    GunnerWork_8010601C work;
} Gunner_8010601C;

typedef struct {
    u8 kind, x1, x2, x3, x4;
    u8 pad05[0xF - 5];
    u8 xF;
    u8 pad10[4];
    ActorVector pos;
    ActorFixed fixed;
} Shot_8010601C;

typedef struct {
    u8 kind, x1, life, type;
    u8 pad04[0xC - 4];
    u8 xC;
    u8 pad0D[0x1C - 0xD];
    s16 x, y, z;
} Flash_8010601C;

typedef struct {
    u8 pad00[0x14];
    ActorVector pos;
    u8 pad1C[0xC4 - 0x1C];
    s16 aimX, aimY, aimZ;
} Target_8010601C;

s32 Vec_distance();
void Obj_aim_velocity(void *, void *, s32);

/* Gun table, entry 1: fires shot kind 1 at the player from the current gun and makes effect 0x0F
   there, then changes to the other gun. With both guns broken the gun number becomes -1. The effect
   reads the shot even if no slot was free. */
void Actor41_gun_shoot(Gunner_8010601C *actor) {
    GunnerWork_8010601C *work = &actor->work;
    Target_8010601C *player = (Target_8010601C *)&Player_work;
    Shot_8010601C *shot;
    Flash_8010601C *flash;
    s32 joint, life;

    if (actor->work.arm == 0) {
        life = actor->work.armLife[0];
    } else if (actor->work.arm == 1) {
        life = actor->work.armLife[1];
    } else {
        return;
    }
    if (life <= 0) {
        actor->work.timer = 0x14;
        actor->work.x7D = 0;
        actor->work.arm ^= 1;
        return;
    }
    joint = 4;
    if (work->arm != 0) {
        joint = 7;
    }
    shot = Shot_alloc();
    if (shot != NULL) {
        do {
            Sound_call2(0x1B1, &actor->pos);
            shot->kind = 3;
            shot->x2 = 1;
            shot->x4 = 0;
            shot->xF = 1;
            shot->pos.x = actor->joints[joint].x;
            shot->pos.y = actor->joints[joint].y - 0x20;
            shot->pos.z = actor->joints[joint].z;
            shot->fixed.x = shot->pos.x << 16;
            shot->fixed.y = shot->pos.y << 16;
            shot->fixed.z = shot->pos.z << 16;
            Vec_move_by_heading(&shot->pos, &shot->fixed, (actor->angle + work->turn[work->arm]) & 0xFFF, 0x770, 0, 0);
            Vec_distance(&player->pos, &actor->joints[joint]);
            player->aimX = player->pos.x;
            player->aimY = player->pos.y;
            player->aimZ = player->pos.z;
            Obj_aim_velocity(shot, &player->aimX, 0x62);
        } while (0);
    }
    flash = (Flash_8010601C *)Effect_alloc();
    if (flash != NULL) {
        flash->kind = 3;
        flash->life = 0xF;
        flash->type = 3;
        flash->xC = 1;
        flash->x = shot->pos.x;
        flash->y = shot->pos.y;
        flash->z = shot->pos.z;
    }
    work->timer = 0x14;
    work->x7D = 0;
    work->arm ^= 1;
    if (work->armLife[0] <= 0 && work->armLife[1] <= 0) {
        work->arm = -1;
    }
}

extern u8 Actor41_route_next_tbl[];
s32 Obj_bearing_flags_heading();

typedef struct { s16 x, y, z, pad; } Vec_80106238;

/* Action 0: picks the next route point from a table by the present point and the quarter the player
   is in (with a side test where the entry is 0xFF), then goes to action 5 to turn there. */
void Actor41_act_route_pick(u8 *actor) {
    u8 *work = actor + 0x2E8;
    u8 *player = (u8 *)&Player_work;
    s32 sector = 0;
    s16 angle;
    u8 entry;
    s16 nextPoint;
    u32 side;

    if (work[0x7B] & 4) {
        angle = Vec_heading(actor + 0x14, player + 0x14);
        if (((angle - 0x600) & 0xFFF) < 0x400) {
            sector = ((angle + 0x800) & 0xFFF) | 0x20000;
        } else if (((angle - 0x200) & 0xFFF) < 0x400) {
            sector = ((angle - 0x400) & 0xFFF) | 0x10000;
        } else if (((angle + 0x200) & 0xFFF) < 0x400) {
            sector = (angle & 0xFFF) | 0x30000;
        } else if (((angle + 0x600) & 0xFFF) < 0x400) {
            sector = (angle + 0x400) & 0xFFF;
        }
        entry = Actor41_route_next_tbl[work[0x7F] * 4 + (sector >> 16)];
        if (entry == 0xFF) {
            *(s16 *)(work + 0x24) = 2;
            *(s16 *)(work + 0x26) = 9;
            *(s16 *)(work + 0x28) = 2;
            *(Vec_80106238 *)(actor + 0xC4) = *(Vec_80106238 *)(actor + 0x14);
            *(Vec_80106238 *)(player + 0xC4) = *(Vec_80106238 *)(player + 0x14);
            side = Obj_bearing_flags_heading(actor, player, work + 0x24, work + 0xC, 0x800);
            if (Actor41_route_next_tbl[work[0x7F] * 4 + (side & 1)] == 0xFF) {
                nextPoint = Actor41_route_next_tbl[work[0x7F] * 4 + 2 + ((side & 0x10) >> 4)];
            } else {
                nextPoint = 0xFF;
            }
        } else {
            nextPoint = entry;
        }
        *(s16 *)(actor + 0x44) = 0x7C;
        work[0x80] = 0xC;
        work[0x81] = 8;
        if (nextPoint == 0xFF) {
            sector = 0;
            do {
                nextPoint = Actor41_route_next_tbl[work[0x7F] * 4 + sector];
                sector++;
                if (nextPoint != 0xFF) {
                    sector = 4;
                }
            } while (sector < 4u);
        }
        work[0x7F] = nextPoint;
        actor[9] = 5;
        work[0x7B] &= 0xFE;
    }
}

void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
extern u8 D_800B5558[];
s32 Shot_alloc();
s32 Obj_anim_set_pose();

typedef struct {
    u8 pad0[0xC];
    s32 scaleX, scaleY, scaleZ;
    u8 pad18[0x24 - 0x18];
    s16 rotX, rotY, rotZ;
} Work_801064A0;
typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[0x14 - 0xA];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animState;
    u8 padA8[0xAC - 0xA8];
    u8 action, prevAction;
    u8 padAE[0x180 - 0xAE];
    ActorVector joints[(0x2E8 - 0x180) / 8];
    Work_801064A0 work;
} Actor_801064A0;
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0x14 - 4];
    ActorVector pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x8C - 0x28];
    u8 matrix[0xB8 - 0x8C];
    void *xB8;
} Shell_801064A0;
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0xC - 4];
    u8 xC;
    u8 padD[0x1C - 0xD];
    s16 x, y, z;
} Smoke_801064A0;

/* Action 1: when the animation is over, plays animation 1 and fires two shots of kind 0 at the
   player, one from each side, with an effect 0x0F at each. The effect reads the shot even if no
   slot was free. */
void Actor41_act_shoot(Actor_801064A0 *actor) {
    Work_801064A0 *work = &actor->work;
    Shell_801064A0 *shell;
    Smoke_801064A0 *flash;
    void *matrix;
    s8 i;

    if (actor->animState == -1) {
        actor->step++;
        actor->prevAction = 0xFF;
        actor->action = 1;
        Obj_anim_set_pose(actor, 1, 0);
        Sound_call2(0x1B2, &actor->pos);
        for (i = 0; i < 2; i++) {
            shell = ((Shell_801064A0 *(*)(void))Shot_alloc)();
            if (shell != NULL) {
                shell->active = 1;
                shell->kind = 0;
                shell->x3 = 5;
                shell->xB8 = D_800B5558;
                shell->pos.x = actor->joints[i * 3 + 2].x;
                shell->pos.y = actor->joints[i * 3 + 2].y - 0x50;
                shell->pos.z = actor->joints[i * 3 + 2].z;
                shell->fixedX = shell->pos.x << 16;
                shell->fixedY = shell->pos.y << 16;
                shell->fixedZ = shell->pos.z << 16;
                if (i == 0) {
                    Vec_move_by_heading(&shell->pos, &shell->fixedX, actor->angle & 0xFFF, 0xA30, 0, 0xB0);
                } else {
                    Vec_move_by_heading(&shell->pos, &shell->fixedX, actor->angle & 0xFFF, 0xA30, 0, -0xB0);
                }
                work->rotZ = 0;
                work->rotX = -(rand() & 0x3FF);
                work->rotY = rand() & 0xFFF;
                matrix = shell->matrix;
                RotMatrixYXZ(&work->rotX, matrix);
                work->scaleX = work->scaleY = work->scaleZ = 0x200;
                ScaleMatrix(matrix, &work->scaleX);
            }
            flash = (Smoke_801064A0 *)Effect_alloc();
            if (flash != NULL) {
                flash->active = 3;
                flash->kind = 0xF;
                flash->x3 = 3;
                flash->xC = 1;
                flash->x = shell->pos.x;
                flash->y = shell->pos.y;
                flash->z = shell->pos.z;
            }
        }
    }
}

typedef struct {
    s16 x, z;
} RoutePoint_801066C0;
extern RoutePoint_801066C0 Actor41_route_tbl[];

/* Action 2: walks toward the route point while bit 1 of byte 0x363 allows it. Once the distance
   grows again, snaps to the point and goes on to action 3. */
void Actor41_act_walk(NpcActor *arg0) {
#define actor ((u8 *)arg0)
    if (actor[0x363] & 2) {
        Obj_move_by_heading(arg0, arg0->speed, 0, 0);
        *(s16 *)(actor + 0x30C) = Actor41_route_tbl[actor[0x367]].x;
        *(s16 *)(actor + 0x310) = Actor41_route_tbl[actor[0x367]].z;
        *(s16 *)(actor + 0x30E) = arg0->pos.y;
        if (actor[0x363] & 8) {
            *(s32 *)(actor + 0x344) = Vec_distance(&arg0->pos, actor + 0x30C);
            actor[0x363] &= 0xF7;
        }
        *(s32 *)(actor + 0x348) = *(s32 *)(actor + 0x344);
        *(s32 *)(actor + 0x344) = Vec_distance(&arg0->pos, actor + 0x30C);
        if (*(s32 *)(actor + 0x348) - *(s32 *)(actor + 0x344) < 0) {
            arg0->pos.x = Actor41_route_tbl[actor[0x367]].x;
            arg0->pos.z = Actor41_route_tbl[actor[0x367]].z;
            arg0->step++;
        }
    }
#undef actor
}

/* Action 3: waits for the animation's mark to choose stop animation 5 or 4, then goes to action 4. */
void Actor41_act_walk_stop(UpdateActor *actor) {
    if (actor->seq2 & 0x10) {
        actor->action = 5;
        Obj_anim_set_pose(actor, 5, 0);
        actor->step++;
    }
    if (actor->seq2 & 0x20) {
        actor->action = 4;
        Obj_anim_set_pose(actor, 4, 0);
        actor->step++;
    }
}

#include "stage_walker_80106860.h"
/* Action 5: turns toward the route point, 0xC or 0xD a frame, with turn animation 2 or 3. An animation
   mark tells actor 0x40 to turn too. Once facing the point, goes to action 6. */
void Actor41_act_turn(u8 *actor) {
    extern RoutePoint_801066C0 Actor41_route_tbl[];
    Walk_80106860 *walk = (Walk_80106860 *)(actor + 0x2E8);
    s16 turn;
    s32 result;

    if (walk->flags & 4) {
        walk->targetX = Actor41_route_tbl[walk->point].x;
        walk->targetZ = Actor41_route_tbl[walk->point].z;
        walk->targetY = *(u16 *)(actor + 0x16);
        result = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &walk->targetX, *(s16 *)(actor + 0x56), walk->speed);
        turn = result;
        if (!(walk->flags & 0x10)) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        if (turn != 0 && actor[0xAC] != actor[0xAD]) {
            if (turn > 0) {
                actor[0xAD] = actor[0xAC] = 2;
            } else {
                actor[0xAD] = actor[0xAC] = 3;
            }
            Obj_anim_set_pose(actor, actor[0xAC], 0);
        }
        if (actor[0xA6] & 8) {
            ((u8 *)Obj_work_get(*(s8 *)(actor + 0xC)))[0xD] = 4;
        }
        walk->count += 8;
        walk->speed = walk->count / 10 + 0xC;
        walk->count %= 10;
        if (turn == 0) {
            if (*(s8 *)(actor + 0xA7) == -1) {
                actor[9]++;
                walk->flags |= 8;
                walk->flags &= ~0x10;
            }
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            walk->flags &= ~0x10;
            Obj_anim_set_pose(actor, actor[0xAC], 0);
            walk->speed = 0xC;
            walk->count = 8;
        } else if (actor[0xA6] & 0x40) {
            walk->speed = 0xC;
            walk->count = 8;
            walk->flags |= 0x10;
        }
    }
}

#define actor ((u8 *)arg0)
/* Action 6: when the animation is over, goes to action 1 (from any other value of byte 9, to the
   next one). */
void Actor41_act_turn_end(void *arg0) {
    if (*(s8 *)(actor + 0xA7) == -1) {
        u8 step = actor[9];

        actor[9] = step == 6 ? 1 : step + 1;
    }
}
#undef actor

/* Action 4: when the stopping animation is over, goes back to action 0. */
void Actor41_act_walk_end(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 9) = 0;
    }
}

/* Action 7: when the animation is over, goes back to action 0. If the delay at 0x35C is 0, first fires
   the same two shots as action 1 and sets the delay to 180, else takes 1 off it: it counts uses of this
   action, not frames. No code that sets action 7 was found. */
void Actor41_act_shoot_delayed(u8 *actor) {
    u8 *work = actor + 0x2E8;
    u8 *shot;
    u8 *flash;
    u8 *joint;
    s8 i;
    extern u8 D_800B5558[];

    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[9] = 0;
        if (*(s16 *)(actor + 0x35C) == 0) {
            Sound_call2(0x1B2, actor + 0x14);
            for (i = 0; i < 2; i++) {
                shot = (u8 *)Shot_alloc();
                if (shot != 0) {
                    shot[3] = 5;
                    joint = actor + (i * 3 + 2) * 8;
                    shot[0] = 1;
                    shot[2] = 0;
                    *(u8 **)(shot + 0xB8) = D_800B5558;
                    *(u16 *)(shot + 0x14) = *(u16 *)(joint + 0x180);
                    *(u16 *)(shot + 0x16) = *(u16 *)(joint + 0x182) - 0x50;
                    *(u16 *)(shot + 0x18) = *(u16 *)(joint + 0x184);
                    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
                    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
                    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
                    if (i == 0) {
                        Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0xA30, 0, 0xB0);
                    } else {
                        Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0xA30, 0, -0xB0);
                    }
                    *(s16 *)(work + 0x28) = 0;
                    *(s16 *)(work + 0x24) = -(rand() & 0x3FF);
                    *(s16 *)(work + 0x26) = rand() & 0xFFF;
                    RotMatrixYXZ(work + 0x24, shot + 0x8C);
                    *(s32 *)(work + 0xC) = *(s32 *)(work + 0x10) = *(s32 *)(work + 0x14) = 0x200;
                    ScaleMatrix(shot + 0x8C, (s32 *)(work + 0xC));
                }
                flash = Effect_alloc();
                if (flash != 0) {
                    flash[0] = 3;
                    flash[2] = 0xF;
                    flash[3] = 3;
                    flash[0xC] = 1;
                    *(u16 *)(flash + 0x1C) = *(u16 *)(shot + 0x14);
                    *(u16 *)(flash + 0x1E) = *(u16 *)(shot + 0x16);
                    *(u16 *)(flash + 0x20) = *(u16 *)(shot + 0x18);
                }
            }
            *(s16 *)(work + 0x74) = 0xB4;
        } else {
            (*(s16 *)(actor + 0x35C))--;
        }
    }
}

/* Takes hits on the body (hit word 0; the rider flashes) and on the two guns. A broken gun gets an
   effect kind 0 that follows it and one blast. Body life below 0 puts this actor and actor 0x40 in
   mode 3. */
void Actor41_damage_take(actor)
    u8 *actor;
{
    typedef struct { s16 x, y, z, pad; } SVec_80106CF4;
    typedef struct { u32 hit; s32 pad; } Hit_80106CF4;
    typedef struct { u8 r, g, b; s8 a; } Color_80106CF4;
    typedef struct {
        u8 *flame[2];
        u8 *bodyFlame;
        u8 pad0C[0x28];
        Hit_80106CF4 arm[2];
        u8 pad44[0x2C];
        s16 armHp[2];
    } Work_80106CF4;
    typedef struct {
        u8 pad0[0x180];
        SVec_80106CF4 point[10];
    } Body_80106CF4;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    u8 *Effect_alloc();
    s32 Obj_anim_set_pose();
    s32 Obj_work_get();
    u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag);
    extern u8 D_80117B30, D_80117B31;
    extern s16 D_80117B32;
    extern s32 D_80117B34;
    Work_80106CF4 *work = (Work_80106CF4 *)(actor + 0x2E8);
    u8 *rider;
    u8 *effect;
    s32 damage;
    s32 n;
    u8 i;

    damage = *(s32 *)(actor + 0x314) & 0xFFFFFF;
    if (damage != 0) {
        rider = (u8 *)Obj_work_get(*(s8 *)(actor + 0xC));
        *(u16 *)(actor + 0x6E) -= damage;
        if (*(s16 *)(actor + 0x6E) >= 0) {
            for (i = 0; i < 8; i++) {
                ((Body_80106CF4 *)actor)->point[i].pad = 0x7FFF;
            }
            rider[0xE] = 1;
            Sound_call2(0xA0, actor + 0x14);
        }
    }
    if (*(s16 *)(actor + 0x6E) < 0) {
        if (actor[8] != 3) {
            rider = (u8 *)Obj_work_get(*(s8 *)(actor + 0xC));
            actor[8] = 3;
            actor[9] = 0;
            actor[0xA] = 0;
            rider[8] = 3;
            rider[9] = 0;
            rider[0xA] = 0;
            actor[0xAC] = 6;
            Obj_anim_set_pose(actor, 6, 0);
        }
        if (work->bodyFlame == NULL) {
            work->bodyFlame = ((u8 *(*)())Effect00_emitter_spawn)(actor + 0x180, D_80117B30, D_80117B31, D_80117B32, D_80117B34);
        } else {
            *(u16 *)(work->bodyFlame + 0x1C) = *(u16 *)(actor + 0x180);
            *(u16 *)(work->bodyFlame + 0x1E) = *(u16 *)(actor + 0x182);
            *(u16 *)(work->bodyFlame + 0x20) = *(u16 *)(actor + 0x184);
        }
    }
    for (i = 0; i < 2; i++) {
        damage = work->arm[i].hit & 0xFFFFFF;
        if (damage != 0) {
            if (work->armHp[i] >= 0) {
                Sound_call2(0xA0, actor + (i * 16 + 0x1A0));
                work->armHp[i] -= damage;
 ((Body_80106CF4 *)actor)->point[i * 2 + i + 4].pad = 0x7FFF;
            }
        }
        if (work->armHp[i] < 0) {
            if (work->flame[i] == NULL) {
                n = i << 1;
                n = n + i;
                effect = ((u8 *(*)())Effect00_emitter_spawn)(actor + (n * 8 + 0x1A0), D_80117B30, D_80117B31, D_80117B32, D_80117B34);
                do {} while (0);
                n += 4;
                work->flame[i] = effect;
                *(s8 *)((n << 2) + actor + 0xFB) = -1;
                effect = Effect_alloc();
                if (effect != NULL) {
                    effect[0] = 5;
                    effect[2] = 0x80;
                    effect[3] = 0x40;
                    effect[0xD] = 1;
                    *(u16 *)(effect + 0x38) = ((Body_80106CF4 *)actor)->point[n].x;
                    *(u16 *)(effect + 0x3A) = ((Body_80106CF4 *)actor)->point[n].y - 0x20;
                    *(u16 *)(effect + 0x3C) = ((Body_80106CF4 *)actor)->point[n].z;
                }
            } else {
                *(u16 *)(work->flame[i] + 0x1C) = ((Body_80106CF4 *)actor)->point[i * 3 + 4].x;
                *(u16 *)(work->flame[i] + 0x1E) = ((Body_80106CF4 *)actor)->point[i * 3 + 4].y - 0x20;
                *(u16 *)(work->flame[i] + 0x20) = ((Body_80106CF4 *)actor)->point[i * 3 + 4].z;
            }
        }
    }
}

M2C_UNK Map_break_hit(s32, M2C_UNK);
M2C_UNK Map_hit_life_get(void *);

/* If the move ran into the map, damages the block hit by 0x8000. The Map_hit_life_get call passes
   the actor, not the hit code, and its result is not used: probably a fault of the original. */
void Actor41_map_break(void *actor) {
    s32 hit;

    hit = Obj_map_hit_check(actor);
    if (hit != 0) {
        Map_hit_life_get(actor);
        Map_break_hit(hit, 0x8000);
    }
}

void Actor41_damage_take();
extern s32 (*Actor41_die_act_tbl[])();

/* Mode 3, dying: keeps the damage effects up to date, runs the dying action (byte 9), animates and
   clears the hit words. */
void Actor41_die(UpdateActor *actor) {
    Actor41_damage_take();
    Actor41_die_act_tbl[actor->step](actor);
    Obj_anim_step_pose(actor);
    Obj_model_build_yaw(actor);
    M2C_FIELD(actor, s32 *, 0x314) = 0;
    M2C_FIELD(actor, s32 *, 0x31C) = 0;
    M2C_FIELD(actor, s32 *, 0x324) = 0;
    M2C_FIELD(actor, s32 *, 0x32C) = 0;
}

M2C_UNK Obj_anim_set_pose(void *, s32, s32);

/* Dying action 0: starts animation 6 with its sound. */
void Actor41_die_start(u8 *actor) {
    actor[0xAC] = 6;
    Obj_anim_set_pose(actor, 6, 0);
    actor[9]++;
    Sound_call2(0x1B4, actor + 0x14);
}

/* Dying action 1: at the animation's mark (bit 0 of byte 0xA6) sets the speed to 0x4C and goes on. */
void Actor41_die_wait(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA6) & 1) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x4C;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

M2C_UNK Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
M2C_UNK Hud_bar_free(void *);

/* Dying action 2: moves backward while the animation runs (faster after its mark), then frees the
   life bar and sets 120 frames of blasts. */
void Actor41_die_back_away(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != -1) {
        if (M2C_FIELD(actor, u8 *, 0xA6) & 2) {
            M2C_FIELD(actor, s16 *, 0x44) = 0x6C;
        }
        Vec_move_by_heading(actor + 0x14, actor + 0x1C, (M2C_FIELD(actor, s16 *, 0x56) + 0x800) & 0xFFF, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    Hud_bar_free(actor);
    M2C_FIELD(actor, s16 *, 0x35E) = 0x78;
}

s32 Pl_invincible_on();
void Sce_flag_on();

typedef struct { s16 x, y, z, pad; } Vec_8010720C;
typedef struct { u8 joint; u8 pad01; Vec_8010720C offset; } Burst_8010720C;
typedef struct { u8 pad00[0x180]; Vec_8010720C cells[16]; } Actor_8010720C;
extern Burst_8010720C D_80117B84[];

/* Dying action 3: after the animation, makes a blast at a random joint offset every fourth frame for
   120 frames. Then, if the player is alive (Pl_invincible_on), sets story flag 0x52, which also ends
   actor 0x40's blasts; if not, runs another 120 frames. */
void Actor41_die_blast(u8 *actor) {
    u8 *work = actor + 0x2E8;
    u8 *blast;
    u8 joint;
    u8 other;

    if (*(s8 *)(actor + 0xA7) == -1) {
        if (work[0x82] == 0) {
            Sound_call2(0x1B5, actor + 0x14);
            work[0x82] = 1;
        }
        if (*(s16 *)(work + 0x76) != 0) {
            if (!(*(s16 *)(work + 0x76) & 3)) {
                other = work[0x78] & 7;
                joint = D_80117B84[other].joint;
                *(Vec_8010720C *)(work + 0x24) = D_80117B84[work[0x78] & 7].offset;
                blast = Effect_alloc();
                if (blast != NULL) {
                    blast[0] = 5;
                    blast[2] = 0x80;
                    blast[3] = 0x40;
                    blast[0xD] = work[0x78] & 3;
                    *(s16 *)(blast + 0x38) = ((Actor_8010720C *)actor)->cells[joint].x + *(u16 *)(work + 0x24);
                    *(s16 *)(blast + 0x3A) = ((Actor_8010720C *)actor)->cells[joint].y + *(u16 *)(work + 0x26);
                    *(s16 *)(blast + 0x3C) = ((Actor_8010720C *)actor)->cells[joint].z + *(u16 *)(work + 0x28);
                }
            }
            *(s16 *)(work + 0x76) -= 1;
        } else if (Pl_invincible_on() != 0) {
            Sce_flag_on(0x52);
            Sound_call2(0xA4, actor + 0x14);
            actor[9]++;
        } else {
            *(s16 *)(work + 0x76) = 0x78;
        }
    }
}

/* Does nothing. */
void func_801073C4(EVE_WORK *work) {
}

extern void (*Actor41_r1_act_tbl[])(u8 *);

/* Runs the action picked by byte 9 (no mode table), saves the last position and angles, and steps
   the animation; while byte 0xD is not 0 it only rebuilds the present pose. */
void Actor41_r1_main(u8 *actor) {
    Actor41_r1_act_tbl[actor[9]](actor);
    *(St14Vec *)(actor + 0x2C) = *(St14Vec *)(actor + 0x14);
    *(St14Fix *)(actor + 0x34) = *(St14Fix *)(actor + 0x1C);
    *(St14Vec *)(actor + 0x5C) = *(St14Vec *)(actor + 0x54);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((void *)actor);
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
}

/* Routine 1 action 0: sets scale, colour, heading and model and holds
   the first frame of animation 8 (byte 0xD not 0 stops the animation). If the scene is already at
   shot 5, goes straight to action 4. */
void Actor41_r1_act_start(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
        M2C_FIELD(actor, s16 *, 0x56) = 0x400;
        M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
        Obj_model_set((s32) actor, (s32) (actor + 3));
        Obj_anim_set(actor, 8, 0);
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        if (Scene_shot == 5) {
            M2C_FIELD(actor, s8 *, 9) = 4;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
    }
}

M2C_UNK Obj_anim_step_pose();
M2C_UNK Obj_model_build_rot(void *);

/* Routine 1 action 1: once, sets Y to -0x50 and rebuilds the model. */
void Actor41_r1_act1(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x16) = -0x50;
        Obj_anim_step_pose();
        Obj_model_build_rot(actor);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

M2C_UNK Obj_anim_step_pose();
M2C_UNK Obj_model_build_rot(void *);

/* Routine 1 action 2: once, sets Y to 0 and rebuilds the model. */
void Actor41_r1_act2(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x16) = 0;
        Obj_anim_step_pose();
        Obj_model_build_rot(actor);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Routine 1 action 3: lets the animation run again (byte 0xD = 0). */
void Actor41_r1_act_resume(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s8 *, 0xD) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Routine 1 action 4: moves to a fixed point on the ground, and lets the animation run from cue
   time 0x2D. */
void Actor41_r1_act4(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x14) = -0x6A4;
        M2C_FIELD(actor, s16 *, 0x16) = 0;
        M2C_FIELD(actor, s16 *, 0x18) = -0x9F6;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x2D) {
        M2C_FIELD(actor, s8 *, 0xD) = 0;
    }
}

/* Routine 1 action 5: sets animation 9, held still until cue time 5. */
void Actor41_r1_act5(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 9, 0);
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 5) {
        M2C_FIELD(actor, u8 *, 0xD) = 0U;
    }
}

/* Entry: runs the mode routine. */
void Actor63_main(u8 *obj) {
    Actor63_mode_tbl[obj[0x8]](obj);
}

typedef struct {
    ActorVector home;
    s16 homeAngle;
    u8 padA[0xC - 0xA];
    void *kind;
    void *steps;
    u8 x14, x15;
    s16 x16;
    s32 x18;
    u8 pad1C[0x34 - 0x1C];
    s32 x34;
    u8 pad38[0x40 - 0x38];
    s32 x40, x44;
} Work_80107724;
typedef struct {
    u8 flags, x1, x2, kind;
    u8 pad4[8 - 4];
    u8 routine, step, xA, xB;
    u8 padC[0x10 - 0xC];
    s32 x10;
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x54 - 0x4A];
    s16 rotX, angle, rotZ;
    u8 pad5A[0x6E - 0x5A];
    s16 x6E;
    u8 pad70[0x78 - 0x70];
    void *x78;
    u8 pad7C[0xAC - 0x7C];
    u8 action;
    u8 padAD[0xB0 - 0xAD];
    s16 xB0, xB2;
    u8 padB4[0x158 - 0xB4];
    s32 color0, color1;
    u8 pad160[0x348 - 0x160];
    Work_80107724 work;
} Actor_80107724;
typedef struct { u8 b[0x38]; } Kind_80107724;
typedef union { s32 word; struct { s8 on; u8 area, room, x3; } at; } Event_80107724;
void Actor63_command_run(UpdateActor *actor);

/* Sets the actor up: draw words, box, the script set of its variant, home position
   and heading and animation 0. Turns the test against the fixed box on if the exit
   item leads to stage 0x19, area 3 (a shot of kind 0x11 then stands in that box).
   Mode becomes 1; the routine of mode 2 is run once in this same frame. */
void Actor63_init(Actor_80107724 *actor) {
    extern Event_80107724 D_800C1B88;
    extern u8 Actor63_start_script[];
    extern Kind_80107724 Actor63_variant_tbl[];
    extern u8 Actor63_body_box[];
    extern u8 Actor63_obstacle_on;
    Work_80107724 *work = &actor->work;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->color0 = 0x2000200;
    actor->color1 = 0x200;
    ((s16 *)&actor->color1)[1] = 0x4210;
    work->x14 = 0;
    work->x16 = 0;
    work->x18 = 0;
    work->x15 = 1;
    work->x34 = 0x4800000;
    work->x40 = 0;
    work->x44 = 0;
    work->steps = Actor63_start_script;
    work->kind = &Actor63_variant_tbl[actor->kind];
    if (D_800C1B88.at.on != 0 && D_800C1B88.at.area == 0x19 && D_800C1B88.at.room == 3) {
        Actor63_obstacle_on = 1;
    }
    work->home = actor->pos;
    work->homeAngle = actor->angle;
    actor->rotX = 0;
    actor->rotZ = 0;
    actor->speedX = 0;
    actor->speedZ = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = Actor63_body_box;
    actor->x10 = 0;
    actor->step = 0;
    actor->xA = 0;
    actor->xB = 0;
    actor->action = 0;
    actor->routine++;
    Obj_anim_set(actor, 0, 0);
    Actor63_command_run(actor);
}

RODATA_FILE(01);
typedef struct {
    ActorVector home;
    u8 pad8[0xC - 8];
    u8 **scripts;
    u8 *ip;
    u8 flags;
    u8 pad15[0x16 - 0x15];
    s16 timer;
    u8 pad18[0x1C - 0x18];
    s16 goalX, goalZ, x20;
    u8 pad22[0x2C - 0x22];
    s32 *path;
    s16 leg;
    u8 pad32[0x34 - 0x32];
    s32 color;
} Work_80107898;

typedef struct {
    u8 pad0[0x14];
    ActorVector pos;
} Player_80107898;

/* Mode 1: reads commands from the actor's script up to the next byte with bit
   0x40. A command below 0x80 picks the action (byte 9) and its animation, speed,
   time or goal; 0x90 and up jump, take a random script, turn about or set the hit
   sphere's attack word. Then goes to mode 2. */
void Actor63_play(void *arg) {
    extern s32 Actor63_sound_tbl[];
    u8 Vec_xz_box_check(ActorVector, ActorVector, s32, s32);
    UpdateActor *actor = arg;
    Work_80107898 *work = (Work_80107898 *)((u8 *)arg + 0x348);
    Player_80107898 *player = (Player_80107898 *)&Player_work;
    u8 op;
    u8 anim;

    do {
        op = *work->ip++;
        if (!(op & 0x80)) {
            actor->step = op;
        }
        switch (op) {
        case 1:
            actor->action = *work->ip++;
            work->timer = *work->ip++ * 16;
            actor->step = 1;
            break;
        case 2:
            anim = *work->ip;
            if (anim != 3 || actor->action == 0) {
                actor->action = anim;
            }
            work->ip += 2;
            work->path = &Actor63_sound_tbl[work->ip[-1]];
            work->leg = 1;
            actor->step = 2;
            work->timer = 0;
            break;
        case 3:
            if (Vec_xz_box_check(player->pos, actor->pos, 0x64, 0x64)) {
                work->ip += 5;
                Actor63_play(actor);
                return;
            }
            actor->action = *work->ip++;
            actor->forward = ((s32)(*work->ip++ << 24) >> 20);
            work->goalX = work->home.x + ((s32)(*work->ip++ << 24) >> 20);
            work->goalZ = work->home.z + ((s32)(*work->ip++ << 24) >> 20);
            actor->step = 3;
            break;
        case 9:
            actor->action = *work->ip++;
            actor->forward = ((s32)(*work->ip++ << 24) >> 20);
            work->goalX = player->pos.x + ((s32)(*work->ip++ << 24) >> 20);
            work->goalZ = player->pos.z + ((s32)(*work->ip++ << 24) >> 20);
            actor->step = 3;
            break;
        case 4:
            actor->action = *work->ip++;
            actor->forward = ((s32)(*work->ip++ << 24) >> 20);
            work->timer = *work->ip++ * 8;
            actor->step = 4;
            break;
        case 5:
            Sound_call2(0x1AD, &actor->pos);
            Sound_call2(0x1AE, &actor->pos);
            actor->step = 5;
            ((u8 *)actor)[0xA] = 0;
            break;
        case 6:
            actor->step = 6;
            ((u8 *)actor)[0xA] = 0;
            break;
        case 7:
            actor->action = *work->ip++;
            actor->turnRate = *work->ip++;
            actor->step = 7;
            break;
        case 8:
            actor->action = *work->ip++;
            actor->forward = ((s32)(*work->ip++ << 24) >> 20);
            work->goalX = *work->ip++ * 8;
            work->goalZ = rand() & 0x3F;
            work->x20 = rand() & 0x3F;
            work->path = &Actor63_sound_tbl[*work->ip++];
            work->leg = 1;
            actor->step = 8;
            ((u8 *)actor)[0xA] = 0;
            break;
        case 0x90:
            work->ip += *(s8 *)work->ip;
            break;
        case 0x92:
            work->color = 0x4800001;
            work->flags |= 2;
            break;
        case 0x93:
            work->color = 0x5800001;
            work->flags |= 2;
            break;
        case 0x94:
            work->color = 0x4800000;
            work->flags &= 0xFD;
            break;
        case 0x95:
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
            break;
        case 0x91:
            work->ip = work->scripts[rand() & 3];
            break;
        }
    } while (!(*work->ip & 0x40));
    work->ip++;
    actor->routine++;
    Actor63_command_run(actor);
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
u8 Vec_xz_box_check(ActorVector, ActorVector, s32, s32);
u8 Actor63_obstacle_keep_out(u8 *actor);
void Actor63_react_try();
extern void (*Actor63_act_tbl[])();
extern u8 Actor63_obstacle_on;

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u8 flags;
    /* 0x15 */ u8 hasShadow;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ s32 hit;
    /* 0x1C */ u8 pad1C[0x18];
    /* 0x34 */ s32 shadowColor;
    /* 0x38 */ ActorVector shadow;
    /* 0x40 */ s32 shadowWork;
} Body_80107DD4;

/* Mode 2: while the player is within 8000 units, runs the action, checks for a
   reaction, animates, adds its hit sphere (while reactions are left), queues the
   test against solid objects, moves against the map and draws the shadow. */
void Actor63_command_run(UpdateActor *actor) {
    Body_80107DD4 *body = (Body_80107DD4 *)((u8 *)actor + 0x348);

    if (Vec_xz_box_check(*(ActorVector *)&Player_pos, actor->pos, 0x1F40, 0x1F40)) {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        actor->x15E = 0x4210;
        Actor63_act_tbl[actor->step](actor);
        Actor63_react_try(actor);
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        actor->prevAction = actor->action;
        body->shadow = *(ActorVector *)((u8 *)actor + 0x180);
        if (body->hasShadow) {
            Hit_sphere_add(&body->shadow, 0x3C, 0, 0x8000, actor->x1, &body->shadowWork, body->shadowColor, 0, 0);
        }
        if (!(body->flags & 2)) {
            Obj_solid_add(actor, 3, -1, 0);
        }
        body->shadowWork = 0;
        body->hit = Obj_map_collide((NpcActor *)actor);
        if (Actor63_obstacle_on) {
            body->hit |= Actor63_obstacle_keep_out((u8 *)actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x30, 0x200, 0);
        }
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor63_mode3(void) {
    Actor_free();
}

/* Init of event work 0x14: goes straight to mode 1. */
void Actor63_act0(void *work) {
    *(s8 *)((u8 *)work + 8) = 1;
}

/* Action 1 (script command 1): counts the timer down, then back to mode 1 for the
   next command. */
void Actor63_act_wait(void *actor) {
    u16 timer;

    timer = M2C_FIELD(actor, u16 *, 0x35E) - 1;
    M2C_FIELD(actor, u16 *, 0x35E) = timer;
    if (!(timer & 0xFFFF)) {
        M2C_FIELD(actor, s8 *, 8) = 1;
    }
}

M2C_UNK Actor63_sound_run();

/* Action 2: plays the command's animation with its timed sounds, and goes back to
   mode 1 when the animation ends. The first frame only counts. */
void Actor63_act_anim(void *actor) {
    u16 frames;

    frames = M2C_FIELD(actor, u16 *, 0x35E);
    M2C_FIELD(actor, u16 *, 0x35E) = (u16) (frames + 1);
    if (frames != 0) {
        Actor63_sound_run();
        if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
            M2C_FIELD(actor, s8 *, 8) = 1;
        }
    }
}

#define actor ((NpcActor *)arg0)
/* Action 3: turns toward the goal point (faster in animation 2) and moves at its
   speed. Back to mode 1 near the goal, on a map hit or with the player within 100. */
void Actor63_act_walk(u8 *arg0) {
    s16 target[4];
    NpcPatrolState *work = (NpcPatrolState *)(arg0 + 0x348);
    u8 *player = (u8 *)&Player_work;
    s16 turn = 0x20;

    if (actor->action == 2) {
        turn = 0xC8;
    }
    target[0] = *(s16 *)(arg0 + 0x364);
    target[2] = *(s16 *)(arg0 + 0x366);
    actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, target, actor->rot.y, turn)) & 0xFFF;
    actor->pos.y = Obj_ground_height_get(arg0);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (NPC_ABS(actor->pos.x - *(s16 *)((u8 *)work + 0x1C)) <= 0x28 &&
        NPC_ABS(actor->pos.z - *(s16 *)((u8 *)work + 0x1E)) <= 0x28) {
        arg0[8] = 1;
    }
    if (*(s32 *)((u8 *)work + 0x18) != 0 || (u8)Vec_xz_box_check(*(ActorVector *)(player + 0x14), actor->pos, 0x64, 0x64)) {
        arg0[8] = 1;
    }
}
#undef actor

/* Action 4: moves forward along the ground; back to mode 1 when the timer runs
   out, on a map hit or with the player within 100. */
void Actor63_act_walk_timed(u8 *arg) {
#define actor ((UpdateActor *)arg)
    actor->pos.y = Obj_ground_height_get(arg);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    Obj_move_by_heading((NpcActor *)arg, actor->forward, 0, 0);
    if (--*(u16 *)(arg + 0x35E) == 0) {
        actor->routine = 1;
    }
    if (*(s32 *)(arg + 0x360) != 0 ||
        Vec_xz_box_check(*(ActorVector *)&Player_pos, actor->pos, 0x64, 0x64)) {
        actor->routine = 1;
    }
#undef actor
}

/* Action 5: faces the player and jumps backward, then slides to the end of the
   landing animation. Each jump uses up one of the actor's reactions (byte 0x35D). */
void Actor63_act_jump_back(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 step = actor[0xA];
    s16 turn;

    switch (step) {
    case 0:
        turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800);
        *(s16 *)(actor + 0x46) = -0x21C;
        *(s16 *)(actor + 0x48) = 0x5A;
        actor[0xAC] = 5;
        *(u16 *)(actor + 0x56) += turn;
        if (actor[0x35D] != 0) {
            actor[0x35D]--;
        }
        actor[0xA]++;
        break;
    case 1:
        actor[0xA] = step + 1;
        (*(u16 *)(actor + 0x16))--;
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        break;
    case 2:
        if (*(s16 *)(actor + 0x16) >= (s16)Obj_ground_height_get(actor)) {
            actor[0xAC] = 6;
            *(s16 *)(actor + 0x48) = 0;
            *(s16 *)(actor + 0x46) = 0;
            *(s16 *)(actor + 0x16) = Obj_ground_height_get(actor);
            *(s16 *)(actor + 0x35E) = 0x14;
            *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
            actor[0xA]++;
        }
        Obj_move_by_heading((NpcActor *)actor, -0xA0, *(s16 *)(actor + 0x46), 0);
        if (*(s16 *)(actor + 0x16) >= 0) {
            *(s16 *)(actor + 0x16) = -1;
        }
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x48);
        break;
    case 3:
        *(s16 *)(actor + 0x16) = Obj_ground_height_get(actor);
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        Obj_move_by_heading((NpcActor *)actor, -0x20, 0, 0);
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[8] = 1;
        }
        break;
    }
}

/* Action 6: a fixed forward leap in animations 9, 10 and 11, with speeds changed
   on set frames (byte 0xA counts them); back to mode 1 on frame 26. */
void Actor63_act_leap(void *arg) {
    typedef struct {
        u8 pad0[0x8];
        u8 routine, x9, frame;
        u8 padB[0x14 - 0xB];
        s16 x, y, z, pad1A;
        s32 fixedX, fixedY, fixedZ;
        u8 pad28[0x44 - 0x28];
        s16 forward, rise;
        u8 pad48[0xAC - 0x48];
        u8 action;
    } Actor_801085A4;
    Actor_801085A4 *actor = arg;

    switch (actor->frame) {
    case 0:
        actor->action = 9;
        actor->forward = 0x1E0;
        actor->rise = 0;
        actor->y = Obj_ground_height_get((u8 *)actor);
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        break;
    case 7:
        actor->action = 0xA;
        actor->forward = 0x1E0;
        actor->rise = -0x120;
        break;
    case 8:
        actor->rise = -0x40;
        break;
    case 12:
        actor->rise = -0xC0;
        break;
    case 13:
        actor->rise = 0x170;
        break;
    case 15:
        actor->forward = 0xB0;
        actor->y = -1;
        actor->rise = 0;
        actor->action = 0xB;
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        break;
    case 26:
        actor->routine = 1;
        actor->y = Obj_ground_height_get((u8 *)actor);
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        break;
    }
    actor->frame++;
    Obj_move_by_heading((NpcActor *)actor, actor->forward, actor->rise, 0);
}

/* Action 7: turns toward the player at its turn rate and goes back to mode 1 when
   it faces them. */
void Actor63_act_turn(void *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x64));
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
    if ((turn << 0x10) == 0) {
        M2C_FIELD(actor, s8 *, 8) = 1;
    }
}

/* Action 8: goes toward a point by the player (a random offset) with timed sounds,
   until within the command's radius. If it leaves its variant's home box it takes
   the "lost" script and the calm set. Either way, back to mode 1. */
void Actor63_act_chase(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_80108750;
    typedef struct { s16 value; u8 pad2[0x38 - 2]; } Row_80108750;
    typedef struct { u8 b[0x38]; } Set_80108750;
    extern Row_80108750 D_80117CC4[];
    extern Row_80108750 D_80117CC6[];
    extern u8 Actor63_lost_script[];
    extern Set_80108750 Actor63_variant_tbl[];
    u8 Vec_xz_box_check(ActorVector, ActorVector, s32, s32);
    Vec_80108750 target;
    s16 speed;
    s32 dx, dz;

    target = *(Vec_80108750 *)&Player_pos;
    target.x += *(u16 *)(actor + 0x366);
    target.z += *(u16 *)(actor + 0x368);
    speed = 0x20;
    if (actor[0xAC] == 2) {
        speed = 0xC8;
    }
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &target, *(s16 *)(actor + 0x56), speed)) & 0xFFF;
    *(s16 *)(actor + 0x16) = Obj_ground_height_get(actor);
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    Obj_move_by_heading((NpcActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
    Actor63_sound_run(actor);
    dx = *(s16 *)(actor + 0x14) - target.x;
    dz = *(s16 *)(actor + 0x18) - target.z;
    if (dx * dx + dz * dz < *(s16 *)(actor + 0x364) * *(s16 *)(actor + 0x364)) {
        actor[8] = 1;
    } else if (!(u8)((s32 (*)(ActorVector, ActorVector, s32, s32))Vec_xz_box_check)(*(ActorVector *)(actor + 0x14), *(ActorVector *)(actor + 0x348),
                              D_80117CC4[actor[3]].value, D_80117CC6[actor[3]].value)) {
        *(u8 **)(actor + 0x358) = Actor63_lost_script;
        actor[8] = 1;
        *(Set_80108750 **)(actor + 0x354) = &Actor63_variant_tbl[actor[3]];
    }
}

#include "stage_shield_8010896c.h"
/* May break off the script and go to mode 1 with another. When hit (bit 0x8000000 of
   its hit words): the hit script and set. Otherwise, outside actions 5 and 6: when
   the player is inside the home box and near the actor, and the actor's animation is
   not 0 or the player's action is 2, 3 (run, dash) or 7 and up, it is alerted: the
   notice script and the alert set, if it has a reaction left. The alert ends, back to
   the calm set, when the player leaves the home box. */
void Actor63_react_try(u8 *actor) {
    extern u8 Player_action;
    extern u8 Actor63_notice_script[];
    extern u8 Actor63_hit_script[];
    extern Kind_8010896C Actor63_variant_tbl[];
    extern Kind_8010896C D_80117CA4[];
    extern Kind_8010896C D_80117CB4[];
    extern Size_8010896C D_80117CC4[];
    extern Size_8010896C D_80117CC6[];
    extern Size_8010896C D_80117CC8[];
    extern Size_8010896C D_80117CCA[];
    Work_8010896C *work = (Work_8010896C *)(actor + 0x348);

    if (*(s32 *)(actor + 0x388) & 0x8000000) {
        work->anim = Actor63_hit_script;
        if (work->count < 2) {
            work->move = &D_80117CB4[actor[3]];
        }
        actor[8] = 1;
    } else if (actor[9] != 5) {
        if (actor[9] != 6) {
        if (!(work->flags & 1)) {
            if (Vec_xz_box_check(((Target_8010896C *)((u8 *)&Player_pos - 0x14))->pos, *(ActorVector *)work,
                              D_80117CC4[actor[3]].value, D_80117CC6[actor[3]].value) & 0xFF) {
                if (Vec_xz_box_check(((Target_8010896C *)((u8 *)&Player_pos - 0x14))->pos, *(ActorVector *)(actor + 0x14),
                                  D_80117CC8[actor[3]].value, D_80117CCA[actor[3]].value) & 0xFF) {
                    if (actor[0xAC] != 0 || Player_action >= 7 || (u32)(Player_action - 2) < 2) {
                        work->flags |= 1;
                        if (work->count != 0) {
                            s32 kind = actor[3];

                            work->anim = Actor63_notice_script;
                            work->move = &D_80117CA4[kind];
                            actor[8] = 1;
                        }
                    }
                }
            }
        } else if (!(Vec_xz_box_check(((Target_8010896C *)((u8 *)&Player_pos - 0x14))->pos, *(ActorVector *)work,
                                  D_80117CC4[actor[3]].value, D_80117CC6[actor[3]].value) & 0xFF)) {
            work->flags &= 0xFE;
            work->move = &Actor63_variant_tbl[actor[3]];
        }
        }
    }
}

/* Tests whether a and b are closer than rangeX in x and rangeZ in z (a box, not a
   circle). */
u8 Vec_xz_box_check(ActorVector a, ActorVector b, s32 rangeX, s32 rangeZ) {
    if ((u16)(rangeX + (a.x - b.x)) < (s16)rangeX * 2 && (u16)(rangeZ + (a.z - b.z)) < (s16)rangeZ * 2) {
        return 1;
    }
    return 0;
}

typedef struct {
    u16 sound, hold;
} SoundCue_80108D18;

typedef struct {
    u8 pad00[0x14];
    ActorVector pos;
    u8 pad1C[0x374 - 0x1C];
    SoundCue_80108D18 *cue;
    u16 timer;
} CueActor_80108D18;

/* Counts down to the next entry of the actor's timed sound list and plays it
   (sound 0 is silent). Sound 0xFFFF jumps back by that entry's hold count. */
M2C_UNK Actor63_sound_run(CueActor_80108D18 *actor) {
    if (--actor->timer == 0) {
        if (actor->cue->sound != 0) {
            Sound_call2(actor->cue->sound, &actor->pos);
        }
        actor->timer = actor->cue->hold;
        actor->cue++;
        if (actor->cue->sound == 0xFFFF) {
            actor->cue -= actor->cue->hold;
        }
    }
}

extern ActorVector Actor63_obstacle_pos;

/* Keeps the actor out of a box of half sizes 170 (x) and 250 (z): undoes the x or
   z step that would enter it. Returns 1 for x, 2 for z, 3 for both. */
u8 Actor63_obstacle_keep_out(u8 *actor) {
    u8 undone = 0;
    ActorVector place;

    place.x = *(s16 *)(actor + 0x14);
    place.z = *(s16 *)(actor + 0x30);
    if (Vec_xz_box_check(Actor63_obstacle_pos, place, 0xAA, 0xFA)) {
        undone = 1;
        *(s16 *)(actor + 0x14) = *(s16 *)(actor + 0x2C);
        *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34);
    }
    place.x = *(s16 *)(actor + 0x2C);
    place.z = *(s16 *)(actor + 0x18);
    if (Vec_xz_box_check(Actor63_obstacle_pos, place, 0xAA, 0xFA)) {
        undone |= 2;
        *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x30);
        *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C);
    }
    return undone;
}

/* Entry: runs the mode routine. */
void Shot00_main(u8 *obj) {
    Shot00_mode_tbl[obj[0x8]](obj);
}

extern u8 Shot00_start_tbl[];
void ApplyMatrix();
s32 VectorNormal();
void Obj_model_set();
void Shot00_hit_add();

typedef struct { s16 x, y, z; } Point_80109AA8;
typedef struct { s16 vx, vy, vz, pad; } SVec_80109AA8;
typedef struct { s32 vx, vy, vz, pad; } LVec_80109AA8;

/* One record per kind of shot, 44 bytes. */
typedef struct {
    u8 sound, soundData;
    s16 speed;
    s16 push;
    u8 pad6[0xA];
    u8 hitBox[0xC];
    u8 routine;
    u8 pad1D[3];
    u8 life;
    u8 pad21[0xB];
} Kind_80109AA8;

typedef struct {
    u8 flags, x1, sound, kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[2];
    u8 life;
    u8 padC[8];
    SVec_80109AA8 pos;
    LVec_80109AA8 fixed;
    SVec_80109AA8 prevPos;
    LVec_80109AA8 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX, pushY, pushZ;
    u8 pad52[0x6E - 0x52];
    s16 speed;
    u8 pad70[8];
    u8 *hitBox;
    u8 pad7C[0x10];
    u8 matrix[0x20];
    Point_80109AA8 last;
    u8 padB2[2];
    s32 colour;
    u8 padB8[4];
    s32 hit[4];
    SVec_80109AA8 heading;
    SVec_80109AA8 trail[4];
} Shot_80109AA8;

extern Kind_80109AA8 D_80117EF8[];
#define KINDS_80109AA8 D_80117EF8

/* Sets a homing shot up when it is fired. Its heading is the forward axis of its
   own matrix, made unit length. The record for its variant gives the speed, the
   acceleration along the heading, the model it borrows, the body box, the life and
   the number that picks its start, per-frame and hit routines. Every remembered
   position starts where it is.
   One variable holds first the speed and then the acceleration: the original keeps
   both in the same register, and two variables get two other registers. */
void Shot00_init(Shot_80109AA8 *shot) {
    SVec_80109AA8 v;
    LVec_80109AA8 unit;
    LVec_80109AA8 dir;
    s32 unused[8];
    s32 scale;

    shot->flags |= 6;
    shot->hit[0] = 0;
    shot->hit[1] = 0;
    shot->hit[2] = 0;
    shot->hit[3] = 0;
    shot->hitBox = KINDS_80109AA8[shot->kind].hitBox;
    v.vx = 0;
    v.vy = 0;
    v.vz = -0x1000;
    ((void (*)(void *, void *, void *))ApplyMatrix)(shot->matrix, &v, &dir);
    ((void (*)(void *, void *))VectorNormal)(&dir, &unit);
    v.vx = unit.vx;
    v.vy = unit.vy;
    v.vz = unit.vz;
    shot->heading = v;
    shot->speed = KINDS_80109AA8[shot->kind].speed;
    scale = shot->speed;
    shot->speedX = (v.vx * scale) >> 4;
    shot->speedY = (v.vy * scale) >> 4;
    shot->speedZ = (v.vz * scale) >> 4;
    scale = KINDS_80109AA8[shot->kind].push;
    shot->pushX = (v.vx * scale) >> 4;
    shot->pushY = (v.vy * scale) >> 4;
    shot->pushZ = (v.vz * scale) >> 4;
    shot->sound = KINDS_80109AA8[shot->kind].sound;
    ((void (*)(void *, void *))Obj_model_set)(shot, &KINDS_80109AA8[shot->kind].soundData);
    shot->sound = 0;
    shot->last.x = shot->pos.vx;
    shot->last.y = shot->pos.vy;
    shot->last.z = shot->pos.vz;
    shot->fixed.vx = shot->pos.vx << 16;
    shot->fixed.vy = shot->pos.vy << 16;
    shot->fixed.vz = shot->pos.vz << 16;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[0] = shot->pos;
    shot->trail[1] = shot->trail[0];
    shot->trail[2] = shot->trail[1];
    shot->trail[3] = shot->trail[2];
    shot->colour = 0x808080;
    shot->state++;
    shot->life = KINDS_80109AA8[shot->kind].life;
    ((void (*)(void *))Shot00_hit_add)(shot);
    ((void (**)(void *))&Shot00_start_tbl)[KINDS_80109AA8[shot->kind].routine](shot);
}
#undef KINDS_80109AA8

void Shot00_hit_add(u8 *actor);
void Shot00_trail_queue(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void Shot00_matrix_set(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8011B998;
typedef struct { s32 x, y, z, pad; } Vec32_8011B998;
typedef struct { u16 lo; s16 hi; } Halves_8011B998;

/* What each kind of homing shot is like. One record per kind, 44 bytes. */
typedef struct {
    s16 accel;
    u16 topSpeed;
    s32 turn, turnStep;
    u8 padC[0x18 - 0xC];
    u8 handler;
    u8 pad19[0x1E - 0x19];
    u8 hitKind;
    u8 pad1F;
    s32 hitMask;
    u8 pad24[0x2C - 0x24];
} ShotKind_8011B998;

extern ShotKind_8011B998 D_80117EFC[];
extern void (*Shot00_frame_tbl[])(void *);
extern void (*Shot00_hit_tbl[])(void *);

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[7];
    u8 life;
    u8 padC[8];
    Vec16_8011B998 pos;
    Vec32_8011B998 fixed;
    Vec16_8011B998 prevPos;
    Vec32_8011B998 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x6E - 0x4A];
    s16 speed;
    u8 pad70[0xAC - 0x70];
    s16 drawX, drawY, drawZ;
    u8 padB2[0xB8 - 0xB2];
    Vec16_8011B998 *target;
    u8 padBC[0xC4 - 0xBC];
    s32 hitBits;
    u8 padC8[4];
    Vec16_8011B998 aim;
    Vec16_8011B998 trail[4];
} Shot_8011B998;

#define KIND_8011B998 D_80117EFC[shot->opts]
#define TOO_FAR_8011B998(d) ((d) < -0x687E || (d) > 0x687E)

/* One frame of a homing shot.
   If an object was touched it runs its hit routine and is freed only when one of
   the variant's bits is set in the hit word; that path has no return in the
   original, so a freed shot goes on through the frame. A map hit runs the routine
   and frees the shot. Otherwise, until its life runs out, it turns its aim a step
   towards the target, takes its velocity along the aim, speeds up to the variant's
   top speed and moves; its last four positions are kept for the trail. Then it
   adds its hit sphere, queues the trail and runs its per-frame routine.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The hit routine and free are written out at each of their three places, as the
   original has it; the compiler folds the two that end in return into one. */
void Shot00_play(Shot_8011B998 *shot) {
    Vec16_8011B998 dir;
    Vec16_8011B998 unit;
    Vec32_8011B998 diff;
    s32 hit;
    s32 speed;

    hit = Shot_hit_check(shot, KIND_8011B998.hitKind);
    if (hit != 0) {
        if (hit == 0x7FFF) {
            if (shot->hitBits & KIND_8011B998.hitMask) {
                Shot00_hit_tbl[KIND_8011B998.handler](shot);
                Shot_free((s32)shot);
            }
        } else {
            Shot00_hit_tbl[KIND_8011B998.handler](shot);
            Shot_free((s32)shot);
            return;
        }
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[3] = shot->trail[2];
    shot->trail[2] = shot->trail[1];
    shot->trail[1] = shot->trail[0];
    shot->trail[0] = shot->pos;
    if (shot->life-- != 0) {
        diff.x = shot->target->x - shot->pos.x;
        diff.y = shot->target->y - shot->pos.y;
        diff.z = shot->target->z - shot->pos.z;
        if (TOO_FAR_8011B998(diff.x) || TOO_FAR_8011B998(diff.y) || TOO_FAR_8011B998(diff.z)) {
            diff.x >>= 2;
            diff.y >>= 2;
            diff.z >>= 2;
        }
        VectorNormalS(&diff, &unit);
        Vec_turn_toward(&dir, &unit, &shot->aim, KIND_8011B998.turn, KIND_8011B998.turnStep);
        shot->aim = dir;
        speed = shot->speed;
        shot->speedX = (dir.x * speed) >> 4;
        shot->speedY = (dir.y * speed) >> 4;
        shot->speedZ = (dir.z * speed) >> 4;
        speed = shot->speed + KIND_8011B998.accel;
        if (speed >= KIND_8011B998.topSpeed) {
            shot->speed = KIND_8011B998.topSpeed;
        } else {
            shot->speed = speed;
        }
        Shot00_matrix_set(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        Shot00_hit_tbl[KIND_8011B998.handler](shot);
        Shot_free((s32)shot);
        return;
    }
    Shot00_hit_add((u8 *)shot);
    Shot00_trail_queue((u8 *)shot);
    Shot00_frame_tbl[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

/* Does nothing. */
void Shot00_mode2(EVE_WORK *work) {
}

/* Start routine 0 of a homing shot: plays sound 0x144 at the shot. */
void Shot00_start0(s32 shot) {
    Sound_call2(0x144, shot + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Start routine 1 of a homing shot: sets the count at byte 0xC to 10 for the
   per-frame routine and plays sound 0x141 at the shot. */
void Shot00_start1(void *shot) {
    M2C_FIELD(shot, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, shot + 0x14);
}

/* Does nothing. */
void func_801097D8(EVE_WORK *work) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Per-frame routine 1 of a homing shot: counts byte 0xC down to 0 and plays sound
   0x142 on the frame it goes from 1 to 0. */
void Shot00_frame1(void *shot) {
    s8 count;

    count = M2C_FIELD(shot, s8 *, 0xC);
    if (count != 0) {
        if (count == 1) {
            Sound_call2(0x142, shot + 0x14);
        }
        M2C_FIELD(shot, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(shot, s8 *, 0xC) - 1);
    }
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_80109834(void) {
    Shot00_blast_spawn();
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_80109854(void) {
    Shot00_blast_spawn();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_80117F17[];
extern u8 D_80117F19[];
/* Adds the shot's hit sphere for this frame, with the radius and attack of its
   variant's record, then clears the shot's hit word. */
void Shot00_hit_add(u8 *shot) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        shot + 0x14, D_80117F17[shot[3] * 0x2C], 0, 0x8000, shot[1], shot + 0xC4,
        D_80117F19[shot[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (shot + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the shot's matrix along its velocity (pitch and heading) at scale 0x200. */
void Shot00_matrix_set(void *arg) {
    u8 *shot = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = *(s16 *)(shot + 0x44);
    dz = *(s16 *)(shot + 0x48);
    rot[0] = ratan2(*(s16 *)(shot + 0x46), SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, shot + 0x8C);
    ScaleMatrix(shot + 0x8C, scale);
}

/* Spawns a blast (effect 0x80, variant 0x42) where the shot is. */
void Shot00_blast_spawn(shot)
    u8 *shot;
{
    u8 *blast = Effect_alloc();

    if (blast != 0) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0x42;
        *(u16 *)(blast + 0x38) = *(u16 *)(shot + 0x14);
        *(u16 *)(blast + 0x3A) = *(u16 *)(shot + 0x16);
        *(u16 *)(blast + 0x3C) = *(u16 *)(shot + 0x18);
    }
}

extern u8 Shot00_trail_uv_tbl[][2];
s32 *Sprite_queue_alloc();

/* Queues the shot's trail: a camera-facing semi-transparent sprite of size 0x14 at
   each of its four remembered positions, each with its own 32-pixel tile. */
void Shot00_trail_queue(u8 *shot) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = Shot00_trail_uv_tbl[i][0];
        v = Shot00_trail_uv_tbl[i][1];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(shot + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(shot + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Shot01_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Shot01_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Shot01_mode_tbl[actor[8]](actor);
}

extern u8 Shot01_uv_tbl[], Shot01_uv2_tbl[];
s32 Obj_map_hit_check(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Picks sprite, radius, attack and lifetime from the option bits in byte 0xF, adds the first hit sphere,
   and goes straight to removal if the start is already in the map. */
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
            hazard->u = Shot01_uv_tbl[0];
            hazard->v = Shot01_uv_tbl[1];
        } else {
            hazard->u = Shot01_uv2_tbl[0];
            hazard->v = Shot01_uv2_tbl[1];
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
    if (Obj_map_hit_check(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

extern u8 Shot01_uv_tbl[], Shot01_uv2_tbl[], D_80118059[], D_80118065[];
void Shadow_queue_pos(void *, s32, s32, s32);
extern u8 D_80118059[], D_80118065[];
/* Moves the thrown shot by its speed and acceleration, turning it or cycling six frames. Frees it when its time ends
   or it reaches height 0; a hit or the map sends it to removal, and unless byte 0xF has 0x4 the block is damaged.
   After the free it still goes on to the hit tests. */
void Shot01_play(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80118059[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv2_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80118065[frame * 2];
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
        hit = Obj_map_hit_check(actor);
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
void Shot01_blast_set(u8 *work, u8 *spawned);
void Shot01_puff_set(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(u8 *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work[0xF] & 1) {
            Shot01_blast_set(work, effect);
        } else {
            Shot01_puff_set(work, effect);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

/* Sets up the effect as a blast (kind 0x80, variant 0x42) at the shot's position. */
void Shot01_blast_set(u8 *work, u8 *effect) {
    typedef struct { s16 x, y, z, w; } Pos_801209F8;
    effect[0] = 7;
    effect[2] = 0x80;
    effect[3] = 0x42;
    *(Pos_801209F8 *)(effect + 0x38) = *(Pos_801209F8 *)(work + 0x14);
}

/* Sets up the effect as a puff (kind 0x83) at the x and z of the shot, at height -1. */
void Shot01_puff_set(u8 *work, u8 *effect) {
    effect[0] = 3;
    effect[2] = 0x83;
    effect[3] = 0;
    *(s16 *)(effect + 0x1C) = *(u16 *)(work + 0x14);
    *(s16 *)(effect + 0x1E) = -1;
    *(s16 *)(effect + 0x20) = *(u16 *)(work + 0x18);
}

/* Entry: runs the mode routine. */
void Shot02_main(u8 *obj) {
    Shot02_mode_tbl[obj[0x8]](obj);
}

#include "stage_pos_110298.h"

/* Mode 0 of shot kind 0x02, a homing shot that first charges where its holder keeps it: sets
   the sprite, clears the frame clock, counts 24 sparks still to gather and plays sound 0xF0. */
void Shot02_init(u8 *shot) {
    shot[8] = 1;
    shot[0xB] = 0x18;
    shot[0x96] = 0x60;
    shot[0x97] = 0x20;
    *(s16 *)(shot + 0x98) = 8;
    shot[0] |= 2;
    *(s32 *)(shot + 0x88) = 0x3D48002E;
    *(s32 *)(shot + 0x8C) = 0x2E40E040;
    shot[9] = 0;
    shot[0xA] = 0;
    shot[0xC] = 0;
    shot[0xE] = 0;
    shot[0xF] = 0;
    *(s32 *)(shot + 0xCC) = 0;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(Long110298 *)(shot + 0x34) = *(Long110298 *)(shot + 0x1C);
    *(Pos110298 *)(shot + 0x2C) = *(Pos110298 *)(shot + 0x14);
    *(s32 *)(shot + 0x9C) = 0;
    Sound_call2(0xF0, shot + 0x14);
}

ActorVector Shot02_player_dir_get(u8 *actor);
void Shot02_charge_draw(u8 *actor);

/* Mode 1: the charge. Draws the gathering sparks until all 24 are in (byte 0xB is 0), then marks
   itself charged (byte 0xC = 1), aims at the player and goes on to the flight. */
void Shot02_charge(u8 *shot) {
    *(s32 *)(shot + 0xCC) += 1;
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16);
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18);
    if (shot[0xB] == 0) {
        shot[0xC] = 1;
        shot[0x8]++;
        *(ActorVector *)(shot + 0xA4) = Shot02_player_dir_get(shot);
        Sound_call2(0xF1, shot + 0x14);
    } else {
        Shot02_charge_draw(shot);
    }
}

void Vec_fixed_to_short();
void Shot02_trail_draw();

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 step;
    u8 pad9[2];
    u8 timer;
    s8 delay, kind;
    u8 padE[6];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    Vec16_80110E58 prevPos;
    Vec32_80110E58 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x46];
    s16 hitX, hitY, hitZ;
    u8 pad96[6];
    s32 hitFlags;
    u8 padA0[4];
    Vec16_80110E58 heading;
    u8 padAC[0x20];
    s32 unkCC;
    u8 padD0[4];
    Vec16_80110E58 trail[6];
} Actor_80110E58;

/* Mode 2: the flight. A map hit (which can break a block) or a hit on a target starts the burst.
   While byte 0xC is not negative the holder still has it and the trail stays on one point;
   once released it turns toward the player, moves, shifts its trail and lasts 256 frames. */
void Shot02_fly(void *arg) {
    extern s32 Shot02_break_tbl[], Shot02_attack_tbl[];
    Actor_80110E58 *shot = arg;
    Vec32_80110E58 *fixed;
    Vec16_80110E58 *pos;
    Vec16_80110E58 heading;
    Vec16_80110E58 wanted;
    s32 hit;

    hit = ((s32 (*)(void *))Obj_map_hit_check)(shot);
    if (hit != 0) {
        ((void (*)(s32, s32))Map_break_hit)(hit, Shot02_break_tbl[shot->kind]);
        shot->timer = 0x18;
        shot->unkCC = 0;
        shot->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &shot->pos);
        return;
    }
    if (shot->hitFlags & 0x2000000) {
        shot->timer = 0x18;
        shot->unkCC = 0;
        shot->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &shot->pos);
        return;
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    fixed = &shot->fixed;
    pos = &shot->pos;
    if (shot->delay >= 0) {
        shot->hitX = shot->pos.x;
        shot->hitY = shot->pos.y;
        shot->hitZ = shot->pos.z;
        shot->trail[0] = shot->pos;
        shot->trail[1] = shot->trail[0];
        shot->trail[2] = shot->trail[1];
        shot->trail[3] = shot->trail[2];
        shot->trail[4] = shot->trail[3];
        shot->trail[5] = shot->trail[4];
        return;
    }
    if (--shot->timer == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        wanted = ((Vec16_80110E58 (*)(void *))Shot02_player_dir_get)(shot);
        heading = ((Vec16_80110E58 (*)(void *, void *, s32, s32))Vec_turn_toward)(&wanted, &shot->heading, 0x32, 0xFFFB10B);
        shot->heading = heading;
        shot->speedX = (heading.x * 25) >> 2;
        shot->speedY = (heading.y * 25) >> 2;
        shot->speedZ = (heading.z * 25) >> 2;
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, pos);
        ((void (*)(void *))Shot02_trail_draw)(shot);
        shot->trail[5] = shot->trail[4];
        shot->trail[4] = shot->trail[3];
        shot->trail[3] = shot->trail[2];
        shot->trail[2] = shot->trail[1];
        shot->trail[1] = shot->trail[0];
        shot->trail[0] = shot->pos;
        shot->hitX = shot->pos.x;
        shot->hitY = shot->pos.y;
        shot->hitZ = shot->pos.z;
    }
    if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&shot->pos, 0xC0, 0, 0xA000, shot->layer, &shot->hitFlags,
            Shot02_attack_tbl[shot->kind] | 0x49000000, 0, 0x80);
    }
    shot->hitFlags = 0;
}

void Shot02_burst_draw(u8 *actor);

/* Mode 3: the burst. The sprite colour fades for four frames and the shot stops being drawn;
   the sparks fly out and the shot is freed when the last of the 24 has ended. */
void Shot02_burst(u8 *shot) {
    u8 red;
    u8 green;
    u8 blue;

    if (*(u32 *)(shot + 0xCC) < 4) {
        red = 0x40 - *(u32 *)(shot + 0xCC) * 0x10;
        green = 0xE0 - *(u32 *)(shot + 0xCC) * 0x38;
        blue = red;
        *(s32 *)(shot + 0x8C) = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        *(s32 *)(shot + 0x8C) = 0x2E000000;
        shot[0] &= ~2;
    }
    (*(s32 *)(shot + 0xCC))++;
    if (shot[0xB] == 0) {
        Shot_free(shot);
    } else {
        Shot02_burst_draw(shot);
    }
}

extern s16 Player_pos_y;
extern s16 Player_pos_z;

/* Returns the unit vector from the shot to the player's position. */
ActorVector Shot02_player_dir_get(u8 *shot) {
    ActorVector dir;
    s32 delta[4];

    delta[0] = *(s16 *)&Player_pos - *(s16 *)(shot + 0x14);
    delta[1] = Player_pos_y - *(s16 *)(shot + 0x16);
    delta[2] = Player_pos_z - *(s16 *)(shot + 0x18);
    if (delta[0] < -0x687E || delta[0] > 0x687E || delta[1] < -0x687E || delta[1] > 0x687E || delta[2] < -0x687E || delta[2] > 0x687E) {
        delta[0] >>= 2;
        delta[1] >>= 2;
        delta[2] >>= 2;
    }
    VectorNormalS(delta, &dir);
    return dir;
}

/* Queues the shot's trail: six sprites at the kept positions, each smaller than the one before. */
void Shot02_trail_draw(u8 *shot) {
    u8 i;

    for (i = 0; i < 6; i++) {
        s32 *sprite = Sprite_queue_alloc();

        sprite[1] = 0x2E80C080;
        sprite[2] = *(s32 *)(shot + 0xD4 + i * 8);
        sprite[4] = *(s32 *)(shot + 0xD8 + i * 8);
        sprite[3] = 0x3D482080;
        sprite[5] = 0x2E209F;
        sprite[7] = 0x3F80;
        sprite[9] = 0x3F9F;
        sprite[6] = 0xC0 - i * 24;
        sprite[8] = 0;
    }
}

typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark Shot02_spark_tbl[24];

/* Draws the 24 charging sparks. Each lives 16 frames from its own start frame, spiralling in on
   the shot and brightening; as one ends, byte 0xB counts down and the word at 0x98 grows by 8. */
void Shot02_charge_draw(u8 *shot) {
    ActorVector pos;
    s32 *sprite;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = *(s32 *)(shot + 0xCC);
        if (Shot02_spark_tbl[i].start < frame && frame < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            frame = *(s32 *)(shot + 0xCC) - Shot02_spark_tbl[i].start;
            angle = (Shot02_spark_tbl[i].angle + frame * 0x18) & 0xFFF;
            rise = Shot02_spark_tbl[i].height - frame * (Shot02_spark_tbl[i].height / 16);
            radius = Shot02_spark_tbl[i].radius - frame * (Shot02_spark_tbl[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = *(s16 *)(shot + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(shot + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(shot + 0x16) + rise;
            sprite[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            sprite[2] = (pos.y << 16) + pos.x;
            sprite[4] = pos.z;
            sprite[3] = 0x3D482040;
            sprite[5] = 0x2E205F;
            sprite[7] = 0x3F40;
            sprite[9] = 0x3F5F;
            sprite[6] = 0x40;
            sprite[8] = 0;
        }
        if (frame == Shot02_spark_tbl[i].start + 0x10) {
            shot[0xB]--;
            *(u16 *)(shot + 0x98) += 8;
        }
    }
}

/* Draws the 24 sparks of the burst. Until its start frame a spark moves out from the shot; for
   16 frames after that it moves at half the pace and fades, then byte 0xB counts it off. */
void Shot02_burst_draw(u8 *shot) {
    ActorVector pos;
    s32 *sprite;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if (*(u32 *)(shot + 0xCC) < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            if (*(u32 *)(shot + 0xCC) < Shot02_spark_tbl[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = Shot02_spark_tbl[i].angle;
                rise = (Shot02_spark_tbl[i].height / 16) * *(u32 *)(shot + 0xCC);
                radius = (Shot02_spark_tbl[i].radius / 16) * *(u32 *)(shot + 0xCC);
            } else {
                elapsed = *(u32 *)(shot + 0xCC) - Shot02_spark_tbl[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = Shot02_spark_tbl[i].angle;
                rise = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].height / 16);
                radius = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].radius / 16);
                rise += elapsed * (Shot02_spark_tbl[i].height / 32);
                radius += elapsed * (Shot02_spark_tbl[i].radius / 32);
            }
            pos.x = *(s16 *)(shot + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(shot + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(shot + 0x16) + rise;
            sprite[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            sprite[2] = (pos.y << 16) + pos.x;
            sprite[4] = pos.z;
            sprite[3] = 0x3D482040;
            sprite[5] = 0x2E205F;
            sprite[7] = 0x3F40;
            sprite[9] = 0x3F5F;
            sprite[6] = 0x30;
            sprite[8] = 0;
        }
        if (*(u32 *)(shot + 0xCC) == Shot02_spark_tbl[i].start + 0x10) {
            shot[0xB]--;
        }
    }
}

/* Runs the routine for the variant byte. */
void Shot11_main(u8 *obj) {
    D_80118164[obj[0x3]](obj);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*Shot11_path_mode_tbl[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 0 of shot kind 0x11 (the one that drives a path): keeps the last place and angles, runs the
 * mode, builds the matrix at 1/8 size, then by bits 0 and 1 of byte 0 adds it to the solid objects and
 * draws a shadow. */
void Shot11_path_main(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    Shot11_path_mode_tbl[shot[8]](shot);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    if (shot[0] & 1) {
        Obj_solid_add(shot, 1, -1, 0x01000008);
    }
    if (shot[0] & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 D_80118220[];
void Shot11_path_play(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = Shot11_body_box;
    *(void **)(p + 0x10) = D_80118220;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    Shot11_path_play(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void Shot11_path_init(u8 *actor) {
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

extern s16 D_800B521E;
extern u16 D_800B5260;
extern void (*Shot11_path_act_tbl[])();
extern u8 Shot11_hint_tbl[];

/* Mode 1 of the path variant, only while byte 0xC is 0: runs the action, then speaks. Message 0x15
 * once when the player's life is under half; a list of three hints, one each time player byte 0x71
 * turns negative; and when the player examines it, message 0x13 with input off, then mode 3. */
void Shot11_path_play(void *arg) {
    u8 *shot = arg;
    u8 *work = shot + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(shot + 0xC) != 0) {
        return;
    }
    Shot11_blocked_update(shot);
    Shot11_path_act_tbl[shot[9]](shot);
    if (shot[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        shot[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, Shot11_hint_tbl[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == shot) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            Pl_control_take_try(player);
            MojiTaskExec2(0, 0x13);
            shot[8] = 3;
            shot[9] = 0;
        }
    }
}

/* Gives the shot slot back. */
void func_8010B320(void) {
    ((void (*)())Shot_free)();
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
extern u8 Game_exit_stage_no, Game_exit_area_no;
extern s16 Screen_fade_state;
s32 Screen_fade_start();
void Pl_control_return(void *);

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_8010B340;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
#define actor ((Actor_8010B340 *)arg)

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
        ((void (*)(void *))Pl_control_return)(&Player_work);
    }
}
#undef actor

extern PathPoint Shot11_path_tbl[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Path action: turns at once to face the next path point, stores the length of that stretch and
   starts driving (action 1). */
void Shot11_path_act_aim(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &Shot11_path_tbl[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&Shot11_path_tbl[actor->pathIndex - 1], &Shot11_path_tbl[actor->pathIndex]);
}

void Shot11_block_break_try(void *);
/* Action 1 of the path variant: speeds up to the value at 0xEA, moves and breaks what block it hits.
 * When the distance to the path point grows again the point is passed: take the next one and go to
 * action 2 to turn to it, or to action 3 at point 0xD. */
void Shot11_path_act_drive(u8 *shot) {
    s16 speed;
    s32 distance;
    s32 angle;
    s32 turnGap;

    speed = M2C_FIELD(shot, s16 *, 0x44);
    if (speed != M2C_FIELD(shot, s16 *, 0xEA)) {
        M2C_FIELD(shot, s16 *, 0x44) = speed + M2C_FIELD(shot, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(shot, M2C_FIELD(shot, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) Shot11_block_break_try)(shot);
    M2C_FIELD(shot, s32 *, 0xE0) = M2C_FIELD(shot, s32 *, 0xDC);
    distance = ((s32 (*)(void *, void *)) Vec_distance)((void *) (shot + 0x14), ((u8 *) Shot11_path_tbl + M2C_FIELD(shot, u8 *, 0xEC) * 8));
    M2C_FIELD(shot, s32 *, 0xDC) = distance;
    if (M2C_FIELD(shot, s32 *, 0xE0) < distance) {
        if (++M2C_FIELD(shot, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(shot, u8 *, 9) = 3;
            M2C_FIELD(shot, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (shot + 0x14));
        } else {
            M2C_FIELD(shot, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (shot + 0x14), ((u8 *) Shot11_path_tbl + M2C_FIELD(shot, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE4) = angle;
            turnGap = __builtin_abs(M2C_FIELD(shot, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE6) = turnGap;
            if (turnGap >= 0x800) {
                M2C_FIELD(shot, s16 *, 0xE6) = 0x1000 - turnGap;
            }
            M2C_FIELD(shot, s16 *, 0xE8) = M2C_FIELD(shot, s16 *, 0xE6) / 2;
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
    Shot11_path_act_point(actor)

/* Path action: turns toward the new heading 0x14 a frame, the short way round, while driving on;
   on arrival it runs action 3. It compares the whole turn with half of it and neither changes here,
   so it slows down through any turn above 0 (possibly a fault of the original).
   The arrival is written out in all four arms and the frame has 40 unused bytes: both for the match. */
void Shot11_path_act_turn(Actor_80109974 *actor) {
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
    Shot11_block_break_try(actor);
    patrol->heading = Vec_heading(actor->pos, &Shot11_path_tbl[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

RODATA_FILE(02);
extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 D_80118198[];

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
        Shot11_path_act_aim((void *)actor); \
        actor->stage = 0

/* Path action at a path point: points 5 7 and 10 wait while that place is blocked, 2 shows messages
   around a wait, 12 talks, backs up and then charges at top speed 0x400, and after point 13 it brakes to a
   stop, becomes variant 1 and sets the game-exit stage and area. Others just drive on.
   The three waits are written out three times for the match. */
void Shot11_path_act_point(ScriptedActor_80123A20 *actor) {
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
                Shot11_path_act_aim((void *)actor);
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
                    Vec_distance((void *)&D_80118198[script->pathIndex], (void *)&D_80118198[script->pathIndex + 2]);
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
        Shot11_path_act_aim((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 D_801181A8[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(u8 *work) {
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
    Shot11_block_break_try((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_801181A8[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_801181A8[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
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
/* Tests the shot's move against the map. On a hit it damages the block with 0x8000, sets story flags
 * 0x30 and 0x31C and sounds 0x17F. */
void Shot11_block_break_try(void * shot_) {
    BOSS_WORK * shot = (BOSS_WORK *)shot_;
    void *hitCode = ((void* (*)())Obj_map_hit_check)();

    if (hitCode != 0) {
        Map_hit_life_get(shot);
        Map_break_hit(hitCode, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, shot->pos);
    }
}

/* The work area starts with four object pointers; clears blocked bit i (byte 0xEE) once object i is
   no longer of kind 0x33. */
void Shot11_blocked_update(void *shot) {
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*Shot11_examine_mode_tbl[])();

/* Variant 1 of shot kind 0x11 (stands to be examined): like the path variant's entry with its own mode
 * table, and another value when it is added to the solid objects. */
void Shot11_examine_main(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    Shot11_examine_mode_tbl[shot[8]](shot);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    if (shot[0] & 1) {
        Obj_solid_add(shot, 1, -1, 0x20000008);
    }
    if (shot[0] & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(u8 *actor) {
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
    *(void **)(actor + 0x78) = Shot11_body_box;
    *(void **)(actor + 0x10) = D_80118220;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern s16 Player_heading;
extern u16 Game_stage_no;
extern u8 D_800C1B91;

/* Mode 1 of the examined variant. When the player examines it while heading the same way as it does (within
 * 0x180, so from behind), sets the byte at D_800C1B91. In stage 0x1B it first shows message 0xD2 and sets the
 * byte only if the answer is 0. */
void Shot11_examine_play(NpcActor *shot) {
    s32 textFlags;
    s32 facingGap;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (shot->phase == 0) {
            if (Player_examine_obj == shot) {
                Player_examine_obj = NULL;
                facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (facingGap < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    Talk_start(&Player_work, 0, 0, 0xD2);
                    shot->phase = 1;
                }
            }
        } else {
            textFlags = *(u32 *)&Moji_flag;
            if (!(textFlags & 0x08000000)) {
                if ((textFlags & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    shot->phase = 0;
                } else if ((textFlags & 0xFF) == 1) {
                    shot->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == shot) {
            Player_examine_obj = NULL;
            facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (facingGap < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

/* Mode 3 of the examined variant: when the player examines it, shows the message numbered by byte 0xC,
 * then waits for the talk to end before it can be asked again. */
void Shot11_examine_talk(u8 *shot) {
    u8 *player = (u8 *) &Player_work;

    switch (shot[0xA]) {
    case 0:
        shot[0xA]++;
        M2C_FIELD(shot, s32 *, 0x44) = 0;
        M2C_FIELD(shot, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == shot) {
            Talk_start(shot + 0x14, 0, 0, M2C_FIELD(shot, s8 *, 0xC));
            shot[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            shot[0xA] = 1;
        }
        break;
    }
}

/* Gives the shot slot back. */
void func_8010C248(void) {
    ((void (*)())Shot_free)();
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

extern u8 D_80118248[4][4];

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
            face[1] += D_80118248[i][0];
            face[3] += D_80118248[i][1];
            face[5] += D_80118248[i][2];
            face[7] += D_80118248[i][3];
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

extern u8 D_80118248[][4];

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

            face->u0 -= D_80118248[i][0];
            face->v0 -= D_80118248[i][1];
            face->u1 -= D_80118248[i][2];
            face->v1 -= D_80118248[i][3];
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

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 80) to the effect helper. */
extern s32 (*Small_obj18_mode_tbl[])();

/* Vending machine (small object 0x18): joins the test against solid objects, runs the routine for byte 8 and
   adds a hit sphere 0x50 above its position, then clears the hit word the next frame reads. */
void Small_obj18_main(UpdateActor *machine) {
    ActorVector spherePos;

    Obj_solid_add(machine, 7, 0, 0);
    Small_obj18_mode_tbl[machine->routine](machine);
    spherePos = *(ActorVector *)&machine->prevFixed.y;
    spherePos.y -= 0x50;
    Hit_sphere_add(&spherePos, 0x64, 0, 0x8000, machine->x1, machine->pad48, 0x04000000, 0, 0x80);
    *(s32 *)machine->pad48 = 0;
}

extern u16 Game_stage_no;
extern u8 D_80118274[];
/* Sets up the vending machine, turned by the low two bits of byte 3. In stage 5 area 1 it applies the three story
   flags of this machine (byte 0xD): 0x681 gone, 0x682 broken (model variant + 4, bit 2 of byte 0xC),
   0x683 sold out (bit 1 of byte 0xC). */
void Small_obj18_init(u8 *machine) {
    s32 unused[4];
    s8 slot;

    machine[0] |= 6;
    Obj_model_set((s32) machine, (s32) (machine + 3));
    *(s32 *) (machine + 0x18) = 0x1000;
    *(s32 *) (machine + 0x1C) = 0;
    *(s32 *) (machine + 0x20) = 0x1000;
    *(s32 *) (machine + 0x24) = 0;
    *(s32 *) (machine + 0x28) = 0x1000;
    *(s32 *) (machine + 0x2C) = 0;
    *(s32 *) (machine + 0x30) = 0;
    *(s32 *) (machine + 0x34) = 0;
    RotMatrixY((machine[3] & 3) << 0xA, machine + 0x18);
    *(s32 *) (machine + 0x40) = 0x808080;
    *(u8 **) (machine + 0x10) = D_80118274;
    *(s32 *) (machine + 0x48) = 0;
    *(s32 *) (machine + 0x4C) = 0;
    machine[9] = 0;
    machine[0xA] = 0;
    machine[0xC] = 0;
    machine[0xF] = 0x28;
    machine[8]++;
    if (Game_stage_no == 0x105) {
        slot = *(s8 *) (machine + 0xD);
        if (Sce_flag_test(slot * 4 + 0x681) != 0) {
            Small_obj_free(machine);
        } else if (Sce_flag_test(slot * 4 + 0x682) != 0) {
            machine[0xC] |= 2;
            machine[3] += 4;
            Obj_model_set((s32) machine, (s32) (machine + 3));
        } else if (Sce_flag_test(slot * 4 + 0x683) != 0) {
            machine[0xC] |= 1;
        }
    }
}

s32 Small_obj18_examine_try(void *);

/* While the player and the machine face each other: being examined starts the action for its state, and a hit with
   bit 0x20000000 starts action 3 (struck). A hit with the sign bit set blows it up at once, from any side. */
void Small_obj18_play(u8 *machine) {
    if (Small_obj18_facing_check(machine, &Player_work) & 0xFF) {
        if (Small_obj18_examine_try(machine) != 0) {
            machine[8]++;
        }
        if (M2C_FIELD(machine, s32 *, 0x48) & 0x20000000) {
            machine[8]++;
            machine[9] = 3;
            machine[0xA] = 0;
        }
    }
    if (M2C_FIELD(machine, s32 *, 0x48) < 0) {
        machine[0xC] |= 8;
        machine[9] = 3;
        machine[0xA] = 0x1E;
        machine[8]++;
    }
}

/* Runs the routine for the action byte. */
void Small_obj18_mode2(u8 *obj) {
    D_80118264[obj[0x9]](obj);
}

extern s8 Player_action;
extern s8 D_800B51BA;
extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Actions 0 and 1: the player examines a machine that cannot be used. Shows the message in byte 0xB and lets the
   player go when the camera is still. A player in action 0xB or 0xC (flinch or knockdown) closes the text. */
void Small_obj18_act_message(u8 *machine) {
    u8 *player = (u8 *)&Player_work;
    u8 step = machine[0xA];

    switch (step) {
    case 0:
        Player_action = 0x10;
        D_800B51BA = 0;
        machine[0xA]++;
        break;
    case 1:
        MojiTaskExec(0, Moji_script_tbl[machine[0xB]], -1);
        machine[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            machine[0xA] = step + 1;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_examine_obj = 0;
            Player_action = 0;
            D_800B51BA = 0;
            machine[8] = 1;
            machine[9] = 0;
            machine[0xA] = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        machine[8] = 1;
        machine[9] = 0;
        machine[0xA] = 0;
    }
}

extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
extern s32 D_8008CE08;
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);
s32 Game_money_short_check();
s32 Game_money_add();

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

/* Action 2: buying a drink. Asks; on yes takes 10 zenny (or says there is not enough), plays the player's
   drinking poses and the messages, restores full life and marks the machine sold out. A flinch or knockdown of
   the player ends it. */
void Small_obj18_act_buy(void *machineArg) {
    extern s32 Moji_script_tbl[];
    Actor_801280A8 *machine = machineArg;
    Player_801280A8 *player = (Player_801280A8 *)&Player_work;

    switch (machine->step) {
    case 0:
        player->stage = 0x10;
        player->step = 0;
        machine->step++;
        break;
    case 1:
        ((void (*)(s32, s32, s32))MojiTaskExec)(0, Moji_script_tbl[machine->message], -1);
        machine->step++;
        break;
    case 2:
        if (!MOJI_BUSY_801280A8) {
            if ((*(s32 *)&Moji_flag & 0xFF) == 0) {
                machine->step++;
            } else {
                machine->step = 0x14;
            }
        }
        break;
    case 3:
        if (((s32 (*)(s32))Game_money_short_check)(-0xA) < 0) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE08, -1);
            machine->step = 0x14;
        } else {
            ((void (*)(s32, s32, s32))Game_money_add)(-0xA, 0, 0);
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 4:
        player->stage = 0x11;
        player->step = 0;
        machine->step++;
        break;
    case 5:
        if (player->signal < 0) {
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 6:
        if (machine->timer != 0) {
            machine->timer--;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0x13E, machine->pos);
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 7:
        if (machine->timer != 0) {
            machine->timer--;
        } else {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE00, -1);
            machine->step++;
        }
        break;
    case 8:
        if (!MOJI_BUSY_801280A8) {
            player->stage = 0x14;
            player->step = 0;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE04, -1);
            ((void (*)(s32, void *))Sound_call2)(0x13F, machine->pos);
            ((void (*)(s32, s32))Pl_life_add)(player->room, 0);
            machine->flags |= 1;
            ((void (*)(s32, s32))Small_obj18_flag_set)(machine->slot, 2);
            machine->step++;
        }
        break;
    case 9:
        if (player->signal < 0) {
            machine->step++;
        }
        break;
    case 10:
        if (!MOJI_BUSY_801280A8) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE3C, -1);
            player->stage = 0x13;
            player->step = 0;
            machine->step++;
        }
        break;
    case 11:
        if (!MOJI_BUSY_801280A8 && player->signal < 0) {
            machine->step = 0x14;
        }
        break;
    case 20:
        if (!MOJI_BUSY_801280A8) {
            machine->step++;
        }
        break;
    case 21:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->stage = 0;
            player->step = 0;
            player->talk = 0;
            machine->routine = 1;
            machine->stage = 0;
            machine->step = 0;
        }
        break;
    }
    if (player->stage == 0xB || player->stage == 0xC) {
        ((void (*)(void))MojiTaskKill)();
        player->talk = 0;
        machine->routine = 1;
        machine->stage = 0;
        machine->step = 0;
    }
}
#undef MOJI_BUSY_801280A8

void Small_obj_free(void *);
void Small_obj18_destroy_count(void);
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
s32 Pl_arm_busy_check(void *);
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 D_80118280[];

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

/* Action 3: the machine was struck. The player is held. A machine already broken, or one hit with the sign bit,
   blows up (steps 30, 31): a blast, the model hidden and then the record freed. Otherwise one time in two it breaks
   (steps 20 to 24: model variant + 4, eight effects, a line of text) and one time in two it gives a free drink
   (steps 10 to 17: full life). Steps 40 and 41 let the player go. A flinch or knockdown closes the text and ends it.
   Every arm is written out in full, also where arms end alike. The compiler folds the alike ends together, and
   which copy it keeps gives the original's order of the code: writing a shared end once does not. */
void Small_obj18_act_struck(Actor_801283B0 *machine) {
    Player_801283B0 *player = (Player_801283B0 *)&Player_work;
    Effect_801283B0 *effect;

    switch (machine->stage) {
    case 0:
        player->hold |= 0x40;
        if (Pl_arm_busy_check(player) == 0) {
            player->routine = 0x10;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 1:
        if (machine->flags & 2) {
            machine->stage = 0x1E;
            break;
        }
        if (rand() & 1) {
            Small_obj18_flag_set(machine->who, 1);
            machine->stage = 0x14;
            machine->flags |= 2;
            break;
        }
        machine->timer = 0x10;
        machine->stage = 0xA;
        break;
    case 10:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        Sound_call2(0x13E, (s16 *)&machine->pos);
        machine->timer = 0x10;
        machine->stage++;
        break;
    case 11:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        MojiTaskExec(0, D_8008CE00, -1);
        machine->stage++;
        break;
    case 12:
        if (!TALKING_801283B0) {
            player->routine = 0x14;
            player->stage = 0;
            MojiTaskExec(0, D_8008CE04, -1);
            Sound_call2(0x13F, (s16 *)&machine->pos);
            Pl_life_add(player->xB0, 0);
            machine->stage++;
        }
        break;
    case 13:
        if (player->animEnd < 0) {
            machine->stage++;
        }
        break;
    case 14:
        if (!TALKING_801283B0) {
            Sce_karma_add(0);
            machine->stage++;
        }
        break;
    case 15:
        if (!TALKING_801283B0) {
            MojiTaskExec(0, D_8008CE3C, -1);
            player->routine = 0x13;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 16:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            player->routine = 0x10;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 17:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            machine->stage = 0x28;
        }
        break;
    case 20:
        machine->facing += 4;
        Obj_model_set((s32)machine, (s32)&machine->facing);
        machine->matrix[0] = 0x1000;
        machine->matrix[1] = 0;
        machine->matrix[2] = 0x1000;
        machine->matrix[3] = 0;
        machine->matrix[4] = 0x1000;
        machine->matrix[5] = 0;
        machine->matrix[6] = 0;
        machine->matrix[7] = 0;
        RotMatrixY((machine->facing & 3) << 10, machine->matrix);
        machine->count = 0;
        machine->stage++;
        Sound_call2(0xA4, (s16 *)&machine->pos);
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
        effect->x = machine->pos.x + D_80118280[machine->facing & 3].x;
        effect->y = machine->pos.y - 0xC8;
        effect->z = machine->pos.z;
        effect->x9 = 4;
        machine->timer = 2;
        machine->stage++;
        break;
    case 22:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        if (machine->count < 8) {
            machine->stage--;
            machine->count++;
            break;
        }
        machine->count = 0;
        machine->stage++;
        break;
    case 23:
        MojiTaskExec(0, D_8008CE0C, -1);
        machine->stage++;
        break;
    case 24:
        if (!TALKING_801283B0) {
            machine->stage = 0x28;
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
        effect->pos = machine->pos;
        effect->pos.y = machine->pos.y - 0x64;
        machine->effect = effect;
        machine->state &= 0xFD;
        if (!(machine->flags & 8)) {
            Small_obj18_destroy_count();
        }
        Sce_karma_add(1);
        machine->flags |= 4;
        Small_obj18_flag_set(machine->who, 0);
        machine->stage++;
        break;
    case 31:
        effect = machine->effect;
        if (effect->active == 0) {
            machine->stage = 0x28;
        }
        break;
    case 40:
        if (Camera_in_move() == 0) {
            if (!(machine->flags & 8)) {
                player->routine = 0x10;
                player->stage = 2;
                player->x184 = 0;
                player->hold &= 0xBF;
            }
            machine->stage++;
        }
        break;
    case 41:
        machine->routine = 1;
        machine->sub = 0;
        machine->stage = 0;
        if (machine->flags & 4) {
            Small_obj_free(machine);
        }
        break;
    }
    if (player->routine == 0xB || player->routine == 0xC) {
        MojiTaskKill();
        player->x184 = 0;
        player->hold &= 0xBF;
        machine->routine = 1;
        machine->sub = 0;
        machine->stage = 0;
        if (machine->flags & 4) {
            Small_obj_free(machine);
        }
    }
}
#undef TALKING_801283B0

s32 Vec_facing_check(void *, s32, M2C_UNK, void *, s32, s32);

/* True when the machine and the player face each other (window 0x1FF each way); the machine's side comes from the
   low two bits of byte 3. */
s32 Small_obj18_facing_check(void *machine, void *player) {
    return Vec_facing_check(machine + 0x38, ((M2C_FIELD(machine, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, player + 0x14, (s32) M2C_FIELD(player, s16 *, 0x56), 0x1FF) & 0xFF;
}

/* Sets the step and the talk state from the talk flags when this actor is the one spoken to. Returns 1 when it is. */
#define actor ((u8 *)arg)
/* When the player examines this machine: picks the action and message by byte 0xC (broken, sold out, or for sale)
   and returns 1. */
s32 Small_obj18_examine_try(void *arg) {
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
/* Counts destroyed machines in story flags 0x220 (low bit) and 0x221 (high bit). On the fourth the count
 * goes back to 0 and flag 0x2E0 is picked from the set 0x2E0 to 0x2EB. */
void Small_obj18_destroy_count(void) {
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

/* In stage 5 area 1, turns on one story flag of a machine: the first argument is the machine's number, the second
   is 0 for gone, 1 for broken, 2 for sold out. */
void Small_obj18_flag_set(s32 machineNo, s32 which) {
    s32 bit;

    if (Game_stage_no == 0x105) {
        bit = (u8)machineNo * 4;
        bit += 0x681;
        Sce_flag_on(bit + (u8)which);
    }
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
void func_8010D950(u8 *obj) {
    D_801182A8[obj[0x9]](obj);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void Small_obj19_top_spawn(void *arg0);
s32 Small_obj19_contents_check(void *);
extern s32 Player_examine_obj;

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

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void Effect00_piece_play(u8 *actor) {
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
void Effect00_piece_init(void *record) {
    u8 *piece = record;

    piece[0] |= 2;
    piece[8]++;
    ((void (*)(void *))Effect00_piece_play)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_8010E798(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void func_8010E7B8(u8 *obj) {
    D_801182EC[obj[0x8]](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void Effect00_emitter_run(u8 *work) {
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
                func_8010E7B8(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void Effect00_emitter_run(u8 *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(u8 *effect) {
    if (effect[0x3] == 1) {
        func_8010E7B8(effect);
    } else if (effect[0x8] != 2) {
        Effect00_emitter_run(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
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
            Effect00_emitter_run(work);
        }
    }
    return work;
}

extern void (*Effect05_mode_tbl[])();
extern void (*Effect05_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect05_main(u8 *effect) {
    void (*handler)();

    if (M2C_FIELD(effect, s8 *, 0xD) == 0) {
        handler = Effect05_emit_tbl[effect[3]];
    } else {
        handler = Effect05_mode_tbl[effect[8]];
    }
    handler();
}

/* Emitter: spawns one particle of its kind and variant when the counter is 0 and 16, then frees itself. */
void Effect05_emit(u8 *emitter) {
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

extern s32 Effect05_color_unit_tbl[];

/* A particle's mode 0, run every frame: fades its colour in over the first 16 frames. Variant 0 also fades out
 * over the last 32. Byte 0xB counts the life down, then mode 1. */
void Effect05_particle_run(void *arg0) {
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
            *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - (Effect05_color_unit_tbl[(s8)a[0xE]] << 2);
        }
        break;
    case 1:
        if (a[0xB] < 0xE1) {
            break;
        }
add:
        *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + (Effect05_color_unit_tbl[(s8)a[0xE]] << 3);
        break;
    }
    a[0xB] = a[0xB] - 1;
    if (a[0xB] == 0) {
        a[8] = a[8] + 1;
    }
}

/* Mode 1: frees the effect. */
void Effect05_free(void) {
    ((void (*)())Effect_free)();
}

extern void (*D_80118338[])();
extern void (*D_80118328[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80118328[work[3]];
    } else {
        handler = D_80118338[work[3]];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void Effect0B_var0_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 8;
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20);
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void Effect0B_var0_move(u8 *particle) {
    if ((s8)particle[0xE] > 0) {
        if ((s8)particle[0xE] % 3 == 0) {
            if (particle[0x22] < 0x80) {
                particle[0x22] += 0x20;
            }
        }
        M2C_FIELD(particle, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(particle, u16 *, 0x20) += rand() & 1;
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x24) += 1;
        }
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFDFDFE;
        particle[0xE]--;
    } else {
        Effect_free(particle);
    }
}

/* Variant 1 emitter: while its counter (byte 9) is a multiple of 16 it adds a particle a few
 * units off its position each frame; the counter rises by 0 to 3 and it frees itself at 0x30. */
void Effect0B_var1_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x10;
                *(s16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 1 particle: as the variant 0 one (rise, drift, grow, darken, free at the end of its
 * life) but it moves to the next picture (u in byte 0x22) only every sixth frame. */
void Effect0B_var1_move(void *particle) {
#define work ((u8 *)particle)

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

/* Variant 2 emitter: while byte 0xF is 1 it adds large particles, up to 0x7F units off down x
 * and z, while its counter is a multiple of 8 (it rises by 0 to 3 a frame). It never frees
 * itself here. */
void Effect0B_var2_emit(u8 *emitter) {
    u8 *particle;

    if (*(s8 *)(emitter + 0xF) == 1) {
        if (!(emitter[9] & 7)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x40 - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) - (rand() & 0x7F);
                *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) - (rand() & 0x7F);
                *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 0x3F) + 0xDC;
            }
        }
        emitter[9] += rand() & 3;
    }
}

/* Variant 2 particle: rises 10 to 17 units a frame, drifts down x and z, grows and darkens;
 * frees itself when its life (byte 0xE) runs out. */
void Effect0B_var2_move(u8 *particle) {
    s32 r;
    u16 y;

    if (M2C_FIELD(particle, s8 *, 0xE) > 0) {
        M2C_FIELD(particle, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(particle, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(particle, u16 *, 0x1E) - 0xA;
        M2C_FIELD(particle, u16 *, 0x1E) = y - r;
        particle[0xE]--;
        M2C_FIELD(particle, u16 *, 0x24) += 2;
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Variant 3 emitter: like the variant 0 one, but its particles are large, spread up to 0x3F
 * units and take their life and rising speed from the emitter's bytes 0xE and 0xF. */
void Effect0B_var3_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = (u8 *)Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = emitter[0xE] - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

#include "stage_fading_spark.h"

/* Variant 3 particle: rises by its speed plus 0 to 3, drifts down x and z, grows and darkens;
 * frees itself when its life runs out. */
void Effect0B_var3_move(FadingSpark *particle) {
    if (particle->life > 0) {
        particle->x -= rand() & 3;
        particle->z -= rand() & 3;
        particle->y -= particle->speed + (rand() & 3);
        particle->life--;
        particle->size += 2;
        particle->color += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(03);
#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Mode 2: picks red, green or yellow by byte 0xC, then brightens while the size grows by 6 up to 0x20 or more;
 * then sets the size to 0 and stays. */
void Effect0F_grow_brighten(ColorFade *fade) {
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

/* Mode 3: each frame shrinks by 8 and takes the value at +0x26 off the colour; freed when the size is 0 or less. */
void Effect0F_shrink(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Runs the routine for the variant byte. */
void Effect1B_main(u8 *obj) {
    D_80118480[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void Effect1B_v0_main(u8 *obj) {
    D_80118488[obj[0x8]](obj);
}

typedef struct { s16 x, y, z; } Vec_8010FB3C;
typedef struct { u8 angle, tilt; } Ray_8010FB3C;
typedef struct {
    u8 pad0[8];
    u8 routine, step, xA, xB;
    s8 place;
    u8 xD, timer, xF;
    u8 pad10[0x1C - 0x10];
    s16 x, y, z;
    u8 pad22[0x24 - 0x22];
    s16 x24;
    u8 pad26[0x28 - 0x26];
    Ray_8010FB3C rays[16];
} Burst_8010FB3C;

/* Variant 0, mode 0: takes the position for the number in byte 0xC from a table, staggers the
   frame counter (byte 0xE) by that number and gives sixteen rising sprites evenly spaced starting
   ages; then mode 1. */
void Effect1B_v0_init(Burst_8010FB3C *burst) {
    extern Vec_8010FB3C Effect1B_v0_pos_tbl[];
    Ray_8010FB3C *ray;
    s32 place;
    u32 i;

    burst->routine = 1;
    burst->step = 0;
    burst->xA = 0;
    burst->xB = 0;
    burst->xD = 1;
    place = burst->place;
    burst->timer = place << 2;
    burst->xF = 0;
    burst->x = Effect1B_v0_pos_tbl[burst->place].x;
    burst->y = Effect1B_v0_pos_tbl[burst->place].y;
    burst->z = Effect1B_v0_pos_tbl[burst->place].z;
    burst->x24 = 8;
    for (i = 0, ray = burst->rays; i < 16; i++, ray++) {
        ray->angle = i << 3;
    }
}

extern u8 Effect1B_v0_shot_tbl[][2];

/* Variant 0, mode 1: waits, drawing nothing and counting every second frame, until the scene's
   shot reaches this number's start shot, then mode 2. */
void Effect1B_v0_wait(u8 *actor) {
    if (*(u16 *)0x1F800002 & 1) {
        actor[0xE]++;
    }
    if (Effect1B_v0_shot_tbl[((s8 *)actor)[0xC]][0] <= Scene_shot) {
        actor[8] = 2;
    }
}

extern u8 D_8011835D[];
void Effect1B_v0_sprites_draw();

/* Variant 0, mode 2: draws the rising sprites and frees the effect when the scene's shot equals
   this number's end shot. */
void Effect1B_v0_play(u8 *actor) {
    if (*(u16 *)0x1F800002 & 1) {
        actor[0xE]++;
    }
    Effect1B_v0_sprites_draw(actor);
    if (Scene_shot == D_8011835D[((s8 *)actor)[0xC] * 2]) {
        Effect_free(actor);
    }
}

typedef struct { u8 frame; u8 pad; } Spark_8010FCD4;
typedef struct { s16 x, y, z, pad; } Point_8010FCD4;

/* Ages sixteen sprites (0 to 0x80, then again) and queues each as a semi-transparent textured
   sprite that rises with age from the effect's position, sways along X and darkens. */
void Effect1B_v0_sprites_draw(u8 *actor) {
    s32 rsin();
    Spark_8010FCD4 *sparks = (Spark_8010FCD4 *)(actor + 0x28);
    u8 i = 0;
    u8 u = 0x40;
    u8 v = 0;

    do {
        Point_8010FCD4 pos;
        u8 shade;
        u16 reach;
        u16 size;
        s32 angle;
        s32 high, low;
        s32 *prim;

        if (sparks[i].frame < 0x80) {
            sparks[i].frame++;
        } else {
            sparks[i].frame = 0;
        }
        shade = 0x40 - (sparks[i].frame >> 3) * 4;
        reach = ((rsin((actor[0xE] & 0x7F) << 5) * 0x3C) >> 12) + 0x50;
        angle = sparks[i].frame;
        size = (sparks[i].frame >> 1) + 0x14;
        angle <<= 3;
        pos.x = *(u16 *)(actor + 0x1C) + ((rsin(angle) * reach) >> 12);
        pos.z = *(u16 *)(actor + 0x20);
        pos.y = *(u16 *)(actor + 0x1E) - (sparks[i].frame << 2);
        i++;
        prim = Sprite_queue_alloc();
        high = shade << 16;
        low = (shade << 8) | 0x2E000000;
        prim[1] = high | low | shade;
        /* Corners of a 32-pixel square of the texture, with its palette and page. */
        prim[3] = (v << 8) | 0x3D480000 | u;
        prim[5] = (v << 8) | 0x2E0000 | (u + 0x1F);
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = size;
        prim[8] = 0;
        prim[2] = *(s32 *)&pos.x;
        prim[4] = *(s32 *)&pos.z;
    } while (i < 0x10);
}

/* Entry: runs the mode routine. */
void Effect1B_v1_main(u8 *obj) {
    D_80118494[obj[0x8]](obj);
}

/* Variant 1, mode 0: from the table row for byte 0xC sets the rotation and scale matrix, the
   position and a grey colour, and takes a model of effect kind 0x16 (the row names its model
   variant); then mode 1. */
void Effect1B_v1_init(void *object) {
    typedef struct { u16 pos[3]; s16 scale; u16 rot[3]; u8 box[2]; } Entry_8010FEC4;
    extern Entry_8010FEC4 Effect1B_v1_piece_tbl[];
    u8 *actor = object;
    Entry_8010FEC4 *entry = &Effect1B_v1_piece_tbl[*(s8 *)(actor + 0xC)];
    s32 scale[4];
    struct { s16 vx, vy, vz, pad; } rot;

    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[0xD] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    rot.vx = entry->rot[0];
    rot.vy = entry->rot[1];
    rot.vz = entry->rot[2];
    RotMatrixYXZ(&rot, actor + 0x18);
    scale[0] = scale[2] = scale[1] = entry->scale;
    ScaleMatrix(actor + 0x18, scale);
    *(u16 *)(actor + 0x38) = entry->pos[0];
    *(u16 *)(actor + 0x3A) = entry->pos[1];
    *(u16 *)(actor + 0x3C) = entry->pos[2];
    *(s32 *)(actor + 0x40) = 0x808080;
    actor[2] = 0x16;
    Obj_model_set(actor, entry->box);
    actor[2] = 0x1B;
}

/* Variant 1, mode 1: once the scene's shot reaches this number's start shot, goes to mode 2 and
   sets bits 0x6 of byte 0: 2 shows the effect and 4 picks the draw routine of a model. */
void Effect1B_v1_wait(u8 *actor) {
    extern u8 Effect1B_v1_shot_tbl[];

    if (Effect1B_v1_shot_tbl[*(s8 *)(actor + 0xC) * 2] <= Scene_shot) {
        actor[8] = 2;
        actor[0] |= 6;
    }
}

/* Variant 1, mode 2: frees the effect when the scene's shot equals this number's end shot. */
void Effect1B_v1_play(u8 *actor) {
    extern u8 Scene_shot, D_80118371[];

    if (Scene_shot == D_80118371[*(s8 *)(actor + 0xC) * 2]) {
        ((void (*)(void *))Effect_free)(actor);
    }
}

extern void (*D_801184A8[])();
extern void (*D_801184A0[])();

/* Entry of the effect: byte 0xD picks a mode table, 0 for an emitter and anything else for one
   particle; byte 8 picks the routine in it. */
void Effect1F_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_801184A0[work[8]];
    } else {
        handler = D_801184A8[work[8]];
    }
    handler();
}

typedef struct {
    s16 x, y, z, pad6;
    u8 size;
    u8 pad9[7];
} Vent_801100AC;
extern Vent_801100AC Effect1F_row_tbl[];

/* The emitter: while byte 0xF is 1, every eighth frame spawns a particle (the same kind with byte
   0xD set, life 0x40, a see-through textured sprite) near the point its table row gives for byte
   0xC and the variant. */
void Effect1F_emitter_run(u8 *vent_effect) {
    u8 *cloud;
    s8 row;

    if (*(s8 *)(vent_effect + 0xF) == 1) {
        if (!(vent_effect[9] & 7)) {
            cloud = Effect_alloc();
            if (cloud != NULL) {
                row = vent_effect[0xC] + vent_effect[3] * 2;
                cloud[0] = 3;
                cloud[2] = vent_effect[2];
                cloud[3] = vent_effect[3];
                cloud[0xC] = vent_effect[0xC];
                cloud[0xD] = 1;
                cloud[0xE] = 0x40;
                cloud[0xF] = vent_effect[0xF];
                *(u16 *)(cloud + 0x1C) = Effect1F_row_tbl[row].x - (rand() & 0x7F);
                *(u16 *)(cloud + 0x20) = Effect1F_row_tbl[row].z - (rand() & 0x7F);
                *(u16 *)(cloud + 0x1E) = Effect1F_row_tbl[row].y;
                *(s32 *)(cloud + 0x14) = 0x3D48000E;
                *(s32 *)(cloud + 0x18) = 0x2E808080;
                cloud[0x22] = 0x40;
                cloud[0x23] = 0;
                *(s16 *)(cloud + 0x24) = (s8)Effect1F_row_tbl[row].size;
            }
        }
        vent_effect[9]++;
    }
}

/* Mode 1: frees the effect. */
void Effect1F_emitter_free(void) {
    ((void (*)())Effect_free)();
}

typedef struct {
    u8 x, y, z, w;
    u8 maskX, maskY, maskZ;
    u8 pad07[9];
} Drift_80110220;
extern Drift_80110220 D_801184B9[];

/* One particle: each frame moves it by its row's step plus a masked random part, adds the row's
   change of size, darkens it and counts down its life (byte 0xE); freed when the life is spent. */
void Effect1F_particle_run(u8 *cloud) {
    s8 row;
    s32 r;

    if (*(s8 *)(cloud + 0xE) > 0) {
        row = cloud[0xC] + cloud[3] * 2;
        r = rand();
        *(s16 *)(cloud + 0x1C) += (s8)D_801184B9[row].x + ((s8)D_801184B9[row].maskX & r);
        r = rand();
        *(s16 *)(cloud + 0x1E) -= (s8)D_801184B9[row].y + ((s8)D_801184B9[row].maskY & r);
        r = rand();
        *(s16 *)(cloud + 0x20) += (s8)D_801184B9[row].z + ((s8)D_801184B9[row].maskZ & r);
        *(s16 *)(cloud + 0x24) += (s8)D_801184B9[row].w;
        *(s32 *)(cloud + 0x18) += 0xFFFEFEFF;
        cloud[0xE]--;
    } else {
        Effect_free(cloud);
    }
}

/* Mode 1: frees the effect. */
void Effect1F_particle_free(void) {
    ((void (*)())Effect_free)();
}

/* Scene 0x41: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene41_main(u8 *scene) {
    Scene41_step_tbl[scene[0x4]](scene);
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
void Pl_face_script_set(s32 index);
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern u8 Player_place_anim;
extern u8 Player_mode;
extern u8 D_800B5224;
extern u8 D_800B5226;
extern u8 *Sce_camera_script;
s32 Sound_effect_off_all();
s32 Cd_xa_play();
s32 Cd_reading_check();
s32 Sce_skip_check();
s32 Sce_camera_start();
s32 Sce_camera_move();
s32 Sce_cue_update();
s32 Sce_cue_reset();

/* Step 0: frees actors, shots and effects, takes over the camera and spawns two actors; once the player
   can be taken, holds and hides them; after the fade starts an XA clip, and when it plays sets
   the cue list and camera script going and moves to step 1. */
void Scene41_cue_start(u8 *scene) {
    extern u8 Scene41_actor_tbl[];
    extern u8 Scene41_start_camera_script[];
    extern u8 Scene41_camera_script[];
    extern u8 Scene41_start_cue_tbl[];
    extern u8 Scene41_cue_tbl[];
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(0x7E, 0x80);
        Sound_effect_off_all();
        Sce_camera_start(0, 0, 0);
        scene[0xA] = 0x80;
        *(s32 *)(scene + 0xC) = 0;
        scene[0xB] = 0;
        Sce_camera_script = Scene41_start_camera_script;
        *(u8 **)(scene + 0xA4) = Scene41_start_cue_tbl;
        Sce_actor_spawn((M2C_UNK *)Scene41_actor_tbl);
        Sce_actor_spawn((M2C_UNK *)(Scene41_actor_tbl + 0x14));
        scene[5]++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            D_800B5226 = 0;
            D_800B5224 = 0;
            Player_place_x = 0;
            Player_place_y = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_y_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0;
            Player_place_rot_z = 0;
            Player_place_anim = 0x30;
            Player_status_flag |= 0x10;
            player[0] &= 0xFD;
            Pl_face_script_set(0);
            scene[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20000019);
            scene[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = Scene41_camera_script;
            *(u8 **)(scene + 0xA4) = Scene41_cue_tbl;
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[0xA] &= 3;
            scene[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Step 1: runs the current cue's routine until the shot is 0xFF or the scene is skipped, then
   starts a fade to black and moves to step 2. */
void Scene41_cue_run(u8 *scene) {
    if (scene[8] == 0xFF) {
        Screen_fade_start(0xA);
        scene[5] = 0;
        scene[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (Sce_skip_check() != 0 || scene[0xA] == 1) {
            Screen_fade_start(0xA);
            scene[5] = 0;
            scene[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

RODATA_FILE(04);
/* Step 2: after the fade clears the scene's objects, resets and shows the player, reads file 0xB5
   (ST19B.BIN) if no cue has yet, asks for a seamless area change to stage 0x19 area 0, clears six
   map blocks, spawns actor 0x41, fades in and closes the scene. */
void Scene41_end(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    extern s8 Camera_mode;
    s32 Cd_read_comb();
    s32 Cd_read_sync2();
    s32 Sound_call();
    s32 Cd_xa_control();
    s32 Draw_scale_1();
    s32 Map_block_life_clear();
    s32 Camera_reset();
    void Obj_work_flag_change();
    void Scene41_actor41_spawn();

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            scene[5]++;
        }
        break;
    case 1:
        Pl_control_return(player);
        player[0x76] = 0;
        player[0] |= 3;
        scene[5]++;
        break;
    case 2:
        if (scene[0xB] == 0) {
            Cd_read_comb(0xB5);
        }
        scene[5]++;
        break;
    case 3:
        if (scene[0xB] == 0 && Cd_read_sync2() != 0) {
            break;
        }
        scene[5]++;
        break;
    case 4:
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        Area_change_state = -1;
        Area_change_stage_no = 0x19;
        Area_change_pos = -0xCE4;
        Area_change_pos_y = -1;
        Area_change_pos_z = -0x99C;
        Area_change_heading = 0xC00;
        Area_change_area_no = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        scene[5]++;
        break;
    case 5:
        Map_block_life_clear(0x1B);
        Map_block_life_clear(0x1C);
        Map_block_life_clear(0x1D);
        Map_block_life_clear(0x25);
        Map_block_life_clear(0x26);
        Map_block_life_clear(0x27);
        Scene41_actor41_spawn();
        Sound_call(0x26, 0, 0);
        Screen_fade_start(2);
        scene[0] = 0;
        break;
    }
    if (scene[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

void Pl_face_script_step(u8 *actor);

/* Cue of shot 0 part 0: walks the player along +X; at frame 0xEB sets their place and unhides
   them, then plays sound 0x90 every 16 frames. */
void Scene41_cue_0_0(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    s32 frame;

    if (*(s32 *)(scene + 0x10) == 0xEB) {
        Player_place_anim = 0x80;
        Player_place_x = -0x1C2;
        Player_place_y = 0;
        Player_place_z = 0x64;
        Player_place_x_fixed = -0x1C20000;
        Player_place_y_fixed = 0;
        Player_place_z_fixed = 0x640000;
        Player_place_rot_x = 0;
        Player_place_heading = 0xC00;
        Player_place_rot_z = 0;
        player[0] |= 2;
    }
    Player_place_x += 3;
    Player_place_x_fixed = Player_place_x << 16;
    frame = *(s32 *)(scene + 0x10);
    if (frame >= 0xEC && (frame & 0xF) == 0) {
        Sound_call2(0x90, player + 0x438);
    }
    Pl_face_script_step(player);
}

/* Cue of shot 0 part 1: places the player, walks them along +X with sound 0x90 every 16 frames
   and changes their face at set frames. */
void Scene41_cue_0_1(u8 *scene) {
    extern s32 Player_place_x_fixed;
    extern s16 Player_place_x;
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Player_place_x = -0x352;
        Player_place_x_fixed = 0xFCAE0000;
        Pl_face_script_set(1);
        break;
    case 0x46:
        Pl_face_script_set(2);
        break;
    case 0x3C:
        Pl_face_script_set(3);
        break;
    case 0x14:
        Pl_face_script_set(2);
        break;
    case 0x5A:
        Pl_face_script_set(4);
        break;
    }
    *(u16 *)(player + 0x438) += 4;
    *(s32 *)(player + 0x428) = *(u16 *)(player + 0x438) << 16;
    if ((*(s32 *)(scene + 0x10) & 0xF) == 0) {
        Sound_call2(0x90, &Player_place_x);
    }
    Pl_face_script_step(player);
}

/* Does nothing. */
void func_80110AB8(EVE_WORK *work) {
}

/* Cue of shot 0 part 3: places the player and at set frames changes their animation and face and
   plays sound 0x90. */
void Scene41_cue_0_3(void *scene) {
    extern s32 Player_place_x_fixed;
    extern s16 Player_place_x;
    extern u8 Player_place_anim;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    switch (*(s32 *)((u8 *)scene + 0x10)) {
    case 0:
        Player_place_x = -0xC8;
        Player_place_x_fixed = 0xFF380000;
        Player_place_anim = 0x81;
        Pl_face_script_set(5);
        break;
    case 2:
    case 8:
        Sound_call2(0x90, &Player_place_x);
        break;
    case 0xA:
        Pl_face_script_set(6);
        break;
    case 0x3A:
        Pl_face_script_set(5);
        break;
    case 0x6E:
        Player_place_anim = 0x82;
        Pl_face_script_set(8);
        break;
    case 0x28:
        Pl_face_script_set(7);
        break;
    }
    Pl_face_script_step((u8 *)&Player_work);
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
void Pl_face_script_set(s32 index);
void Pl_face_script_step(u8 *actor);
extern M2C_UNK Scene41_big_actor09_entry;

/* Cue of shot 0 part 4: starts action 1 of the actors in scene slots 2 and 3; at frame 0x3A
   spawns the slot 0 big actor and sets its action 0; steps the player's face. */
void Scene41_cue_0_4(void *scene) {
    s32 time;

    time = M2C_FIELD(scene, s32 *, 0x10);
    switch (time) {                              /* irregular */
    case 0x0:
        M2C_FIELD(M2C_FIELD(scene, void **, 0x2C), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x2C), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x30), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x30), s8 *, 0xA) = 0;
        Pl_face_script_set(9);
        break;
    case 0x3A:
        Sce_actor_spawn(&Scene41_big_actor09_entry);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
        break;
    }
    Pl_face_script_step(&Player_work);
}

extern s32 Player_place_y_fixed;
extern s16 Player_place_y;

/* Cue of shot 0 part 5: on its first frame sets the player's place height to -5 and starts action
   2 of the slot 0 actor. */
void Scene41_cue_0_5(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_y = -5;
        Player_place_y_fixed = 0xFFFB0000;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Cue of shot 0 part 6: on its first frame gives the player animation 0x83 and face 0xA; steps
   the face. */
void Scene41_cue_0_6(u8 *scene) {
    extern u8 Player_place_anim;
    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_anim = 0x83;
        Pl_face_script_set(0xA);
    }
    Pl_face_script_step((u8 *)&Player_work);
}

/* Cue of shot 0 part 7: starts action 3 of the slot 0 actor, then changes the player's animation
   and face at set frames. */
void Scene41_cue_0_7(u8 *scene) {
    void Pl_face_script_set();
    void Pl_face_script_step();
    extern u8 Player_place_anim;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        (*(u8 **)(scene + 0x24))[9] = 3;
        (*(u8 **)(scene + 0x24))[0xA] = 0;
        Pl_face_script_set(0xA);
        break;
    case 0xA:
        *(u8 *)&Player_place_anim = 0x84;
        Pl_face_script_set(0xB);
        break;
    case 0x14:
        Pl_face_script_set(0xC);
        break;
    }
    Pl_face_script_step(&Player_work);
}

extern s32 Player_place_x_fixed;
extern s16 Player_place_x;

/* Cue of shot 0 part 8: on its first frame moves the player's place to X -300 and starts action 4
   of the slot 0 actor. */
void Scene41_cue_0_8(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_x = -300;
        Player_place_x_fixed = 0xfed40000;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

void Pl_face_script_set(s32 index);
void Pl_face_script_step(u8 *actor);

/* Cue of shot 0 part 9: on its first frame moves the player's place to X -180 and gives face 0xE;
   steps the face. */
void Scene41_cue_0_9(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_x = -0xB4;
        Player_place_x_fixed = 0xFF4C0000;
        Pl_face_script_set(0xE);
    }
    Pl_face_script_step(&Player_work);
}

/* Cue of shot 0 part 10: at frame 5 changes the player's height and animation and starts action 5
   of the slot 0 actor; changes the face at set frames. */
void Scene41_cue_0_10(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 5:
        Player_place_y = -7;
        Player_place_y_fixed = -0x70000;
        *(u8 *)&Player_place_anim = 0x85;
        Pl_face_script_set(0xF);
        (*(u8 **)(scene + 0x24))[9] = 5;
        (*(u8 **)(scene + 0x24))[0xA] = 0;
        break;
    case 0xA:
        Pl_face_script_set(0x10);
        break;
    case 0x5C:
        Pl_face_script_set(0x11);
        break;
    }
    Pl_face_script_step((u8 *)&Player_work);
}

/* Cue of shot 0 part 11: on its first frame moves the player's place to X -300 and starts action
   6 of the slot 0 actor. */
void Scene41_cue_0_11(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_x = -300;
        Player_place_x_fixed = 0xfed40000;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Cue of shot 0 part 12: places the player with animation 0x86, starts action 7 of the slot 0
   actor, and changes the player's face at frames 0 and 0x14. */
void Scene41_cue_0_12(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_x = -0xB4;
        Player_place_x_fixed = 0xFF4C0000;
        Player_place_anim = 0x86;
        Pl_face_script_set(0x11);
        (*(u8 **)(scene + 0x24))[9] = 7;
        (*(u8 **)(scene + 0x24))[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x14) {
        Pl_face_script_set(0x12);
    }
    Pl_face_script_step((u8 *)&Player_work);
}

/* Cue of shot 0 part 13: on its first frame moves the player's place to X -300 and starts action
   8 of the slot 0 actor. */
void Scene41_cue_0_13(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_x = -300;
        Player_place_x_fixed = 0xfed40000;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 8;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

extern M2C_UNK Scene41_big_actor0B_entry;
s32 Big_actor_free();

/* Cue of shot 0 part 14: moves the player, starts action 9 of the slot 0 actor and spawns the
   slot 1 big actor, which is freed at frame 0x262. */
void Scene41_cue_0_14(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_z = 0x12C;
        Player_place_z_fixed = 0x12C0000;
        Player_place_anim = 0x84;
        (*(u8 **)(scene + 0x24))[9] = 9;
        (*(u8 **)(scene + 0x24))[0xA] = 0;
        Sce_actor_spawn(&Scene41_big_actor0B_entry);
    }
    if (*(s32 *)(scene + 0x10) == 0x262) {
        Big_actor_free(*(u8 **)(scene + 0x28));
    }
}

void Pl_face_script_set(s32 index);
void Pl_face_script_step(u8 *actor);
extern s32 Player_place_z_fixed;
extern s16 Player_place_z;

/* Cue of shot 0 part 15: on its first frame places the player, gives face 0 and starts action 0xA
   of the slot 0 actor; steps the face. */
void Scene41_cue_0_15(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Player_place_x = -0xF0;
        Player_place_z = 0x64;
        Player_place_x_fixed = 0xFF100000;
        Player_place_z_fixed = 0x640000;
        Pl_face_script_set(0);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 0xA;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
    Pl_face_script_step(&Player_work);
}

/* Cue of shot 0 part 16: starts action 0xB of the slot 0 actor, and action 0xC at frame 0x82. */
void Scene41_cue_0_16(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 0xB;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x82) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 0xC;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Cue of shot 0 part 17: sets the player's animation and changes their face at set frames. */
void Scene41_cue_0_17(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Player_place_anim = 0x87;
        Pl_face_script_set(0x14);
        break;
    case 0x18:
        Pl_face_script_set(0x19);
        break;
    case 0x4A:
        Pl_face_script_set(0x15);
        break;
    case 0x64:
        Pl_face_script_set(0x15);
        break;
    }
    Pl_face_script_step((u8 *)&Player_work);
}

/* Cue of shot 0 part 18: on its first frame starts action 0xD of the slot 0 actor. */
void Scene41_cue_0_18(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 13;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

extern s16 Scene41_shake_y_tbl[];
extern s32 D_800BC7D4;

/* Cue of shot 0 part 19: starts action 2 of the slot 2 and 3 actors, spawns two effects of kind 5
   at frame 0xA, and from frame 0x3C shakes the scripted camera up and down. */
void Scene41_cue_0_19(u8 *scene) {
    u8 *effect;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        (*(u8 **)(scene + 0x2C))[9] = 2;
        (*(u8 **)(scene + 0x2C))[0xA] = 0;
        (*(u8 **)(scene + 0x30))[9] = 2;
        (*(u8 **)(scene + 0x30))[0xA] = 0;
        break;
    case 0xA:
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 5;
            effect[0xC] = 5;
            effect[0xD] = 0;
            effect[0xE] = 2;
            *(s16 *)(effect + 0x1C) = 0x1C2;
            *(s16 *)(effect + 0x1E) = -0x26E;
            *(s16 *)(effect + 0x20) = 0x1D;
        }
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 5;
            effect[0xC] = 5;
            effect[0xD] = 0;
            effect[0xE] = 2;
            *(s16 *)(effect + 0x1C) = 0x1C2;
            *(s16 *)(effect + 0x1E) = -0x26E;
            *(s16 *)(effect + 0x20) = -0x20;
        }
        break;
    case 0x3C:
        scene[6]++;
        break;
    }
    if (scene[6] != 0) {
        D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 16;
    }
}

/* Cue of shot 1: hides the slot 2 and 3 actors, asks for a seamless change to area 0 and shakes
   the camera. */
void Scene41_cue_1_0(u8 *scene) {
    extern s32 D_800BC7D4;
    extern s16 Scene41_shake_y_tbl[];
    void Scene41_area_change_set();

    if (*(s32 *)(scene + 0x10) == 0) {
        **(s8 **)(scene + 0x2C) &= ~2;
        **(s8 **)(scene + 0x30) &= ~2;
        Scene41_area_change_set(0, 0);
    }
    D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 17;
}

/* Cue of shot 2: asks for a seamless change to area 1, changes the player's animation and face
   and shakes the camera; after frame 0x32 moves the place Z. The 16.16 Z is then set from the X
   value, not from the Z: a slip of the original. */
void Scene41_cue_2_0(void *scene) {
    void Scene41_area_change_set();
    extern u8 Player_place_anim;
    extern s32 D_800BC7D4;
    extern s16 Scene41_shake_y_tbl[];
    u8 *bytes = scene;
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(bytes + 0x10)) {
    case 0:
        Player_place_anim = 0x89;
        Pl_face_script_set(0x16);
        Scene41_area_change_set(1, 1);
        break;
    case 0xA:
        Pl_face_script_set(0x17);
        break;
    case 0x32:
        Player_place_anim = 0x88;
        break;
    }
    D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 16;
    if (*(s32 *)(bytes + 0x10) >= 0x33) {
        *(u16 *)(player + 0x43C) += 3;
        *(s32 *)(player + 0x430) = *(s16 *)(player + 0x438) << 16;
    }
    Pl_face_script_step(player);
}

#include "stage_pair_80111564.h"
/* Cue of shot 3: shows the slot 2 and 3 actors and starts their action 1, switches the slot 2 one
   to action 3 at frame 0x3C, and shakes the camera. */
void Scene41_cue_3_0(Scene_80111564 *scene) {
    extern s32 D_800BC7D4;
    extern s16 Scene41_shake_y_tbl[];
    if (scene->timer == 0) {
        scene->first->flags |= 2;
        scene->second->flags |= 2;
        scene->first->state = 1;
        scene->first->step = 0;
        scene->second->state = 1;
        scene->second->step = 0;
    }
    if (scene->timer == 0x3C) {
        scene->first->state = 3;
        scene->first->step = 0;
    }
    D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 17;
}

/* Cue of shot 4: frees the slot 2 and 3 actors, asks for a seamless change to area 0, fades to
   white at frame 0x55, shakes the camera, plays sound 0xA1 at random after frame 0x50 and moves
   the player along +Z until frame 0x64. */
void Scene41_cue_4_0(u8 *scene) {
    extern s32 Player_place_z_fixed, D_800BC7D4;
    extern s16 Player_place_x, Player_place_z, Scene41_shake_y_tbl[];
    void Actor_free();
    void Sound_call();
    void Scene41_area_change_set();
    extern u8 Player_place_anim;
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Actor_free(*(u8 **)(scene + 0x2C));
        Actor_free(*(u8 **)(scene + 0x30));
        Player_place_z = -0xD02;
        *(u8 *)&Player_place_anim = 1;
        Player_place_z_fixed = Player_place_x << 16;
        Scene41_area_change_set(2, 0);
        break;
    case 0x50:
        *(u8 *)&Player_place_anim = 0x30;
        break;
    case 0x55:
        ((void (*)(s32))Screen_fade_start)(0xE);
        break;
    }
    D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 17;
    if (*(s32 *)(scene + 0x10) > 0x50 && !(rand() & 7)) {
        Sound_call(0xA1, 0, 0);
    }
    if (*(s32 *)(scene + 0x10) < 0x64) {
        *(u16 *)(player + 0x43C) += 0x18;
        *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
    }
}

/* Cue of shot 5 part 0, stepped by scene byte 5: after the fade stops the XA clip, frees the
   objects and reads file 0xB5 (ST19B.BIN), then starts another clip; then spawns the two actors
   and the first pair of emitters, places the player, clears six map blocks and fades in; takes
   the next cue at frame 0x8C and frees the effects. Shakes the camera. */
void Scene41_cue_5_0(u8 *scene) {
    void Obj_work_flag_change();
    void Effect1F_emitter_pair_spawn();
    s32 Cd_read_comb();
    s32 Cd_read_sync2();
    extern u8 Scene41_actor_tbl[][0x14];
    void Cd_xa_control();
    void Sce_cue_next();
    void Map_block_life_clear();
    extern s16 Screen_fade_state;
    extern s32 Player_place_x_fixed;
    extern s32 Player_place_z_fixed;
    extern s16 Player_place_x;
    extern s16 Player_place_z;
    extern s16 Player_place_heading;
    extern s32 D_800BC7D4;
    extern s16 Scene41_shake_y_tbl[];

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x5E, 0x80);
            scene[0xA] = 0x80;
            Cd_read_comb(0xB5);
            scene[5]++;
        }
        break;
    case 1:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x2000001C);
            scene[0xB]++;
            scene[5]++;
        }
        break;
    case 2:
        if (Cd_reading_check()) {
            Sce_actor_spawn((M2C_UNK *)Scene41_actor_tbl[0]);
            Sce_actor_spawn((M2C_UNK *)Scene41_actor_tbl[1]);
            Player_place_heading = 0xC00;
            Player_place_x = -0xBB8;
            Player_place_z = -0xA00;
            Player_place_x_fixed = -0xBB8 << 16;
            Player_place_z_fixed = -0xA00 << 16;
            Map_block_life_clear(0x1B);
            Map_block_life_clear(0x1C);
            Map_block_life_clear(0x1D);
            Map_block_life_clear(0x25);
            Map_block_life_clear(0x26);
            Map_block_life_clear(0x27);
            Effect1F_emitter_pair_spawn(0);
            Screen_fade_start(6);
            scene[5]++;
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            *(s32 *)(scene + 0x10) = 0;
            scene[0xA] &= 1;
            scene[5]++;
        }
        break;
    case 4:
        if (*(s32 *)(scene + 0x10) == 0x8C) {
            Sce_cue_next();
            Obj_work_flag_change(0x60, 0x80);
            scene[5] = 0;
        }
        break;
    }
    D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 16;
    if (Sce_skip_check()) {
        scene[0xA] |= 1;
    }
}

void Effect1F_emitter_pair_spawn(s32);

/* Cue of shot 5 part 1: at frame 1 spawns the second pair of emitters and starts action 5 of the
   slot 2 and 3 actors; shakes the camera. */
void Scene41_cue_5_1(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        Effect1F_emitter_pair_spawn(1);
        (*(u8 **)(scene + 0x2C))[9] = 5;
        (*(u8 **)(scene + 0x2C))[0xA] = 0;
        (*(u8 **)(scene + 0x30))[9] = 5;
        (*(u8 **)(scene + 0x30))[0xA] = 0;
    }
    D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 17;
}

void Obj_work_flag_change();
void Effect1F_emitter_pair_spawn();

/* Cue of shot 5 part 2: frees the effects, spawns the third pair of emitters, and ends at frame 0x46
   the camera shake that scene byte 6 keeps on. */
void Scene41_cue_5_2(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Obj_work_flag_change(0x60, 0x80);
        Effect1F_emitter_pair_spawn(2);
    }
    if (*(s32 *)(scene + 0x10) == 0x46) {
        scene[6] = 0;
        D_800BC7D4 = 0;
    }
    if (scene[6] != 0) {
        D_800BC7D4 = Scene41_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 15;
    }
}

typedef struct { s16 x, y, z, angle; } Spot_80111B1C;
typedef struct { Spot_80111B1C spots[3]; } Spots_80111B1C;
typedef struct {
    s16 x, y, z;
    u8 pad6[0xA - 6];
    s16 angle;
    s8 mode;
    u8 xD, stage, param, x10, x11;
} Request_80111B1C;
#define request ((Request_80111B1C *)&Area_change_pos)

/* Asks for a seamless area change inside stage 0x19 to the given area; spot picks one of three
   places and headings for the player to arrive at. */
void Scene41_area_change_set(s32 spot, s32 area) {
    extern Spots_80111B1C Scene41_spot_tbl;
    Spots_80111B1C table = Scene41_spot_tbl;

    request->mode = -1;
    request->stage = 0x19;
    request->param = area;
    request->xD = 0;
    request->x11 = 0xFF;
    request->x10 = 0xFF;
    request->x = table.spots[spot].x;
    request->y = table.spots[spot].y;
    request->z = table.spots[spot].z;
    request->angle = table.spots[spot].angle;
}
#undef request

#include "stage_script_cursors.h"

extern s32 D_80118FCC[];
extern s32 D_80119034[];
extern ScriptCursors D_8011F4B8;

/* Picks pair number `index` of animation scripts for the two face pictures and restarts both. */
void Pl_face_script_set(s32 index) {
    D_8011F4B8.b68 = D_8011F4B8.b69 = D_8011F4B8.b6A = 0;
    D_8011F4B8.first = D_80118FCC[index];
    D_8011F4B8.b6B = D_8011F4B8.b6C = D_8011F4B8.b6D = 0;
    D_8011F4B8.second = D_80119034[index];
}

#include "stage_face_script_st17.h"

/* One frame of the two face scripts: each goes to its next entry (0x7F starts again; 0x7E holds the last
 * one), and the two picture numbers are written to the object at 0x168 and 0x169. */
void Pl_face_script_step(u8 *actor) {
    FaceScript *face = (FaceScript *)&D_8011F4B8;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    actor[0x168] = face->track[0].frame;
    actor[0x169] = face->track[1].frame;
}

void *Actor_alloc();

/* Spawns actor kind 0x41, routine 0, at a fixed place with heading 0x400. */
void Scene41_actor41_spawn(void) {
    void *temp_v0;

    temp_v0 = Actor_alloc();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 0x41;
        M2C_FIELD(temp_v0, s16 *, 0x14) = -0x3E8;
        M2C_FIELD(temp_v0, s16 *, 0x16) = -1;
        M2C_FIELD(temp_v0, s16 *, 0x18) = -0x99C;
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0x400;
        M2C_FIELD(temp_v0, s8 *, 4) = 0;
        M2C_FIELD(temp_v0, s8 *, 3) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xE) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xF) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_v0, s16 *, 0x14) << 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0, s16 *, 0x16) << 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_v0, s16 *, 0x18) << 0x10);
    }
}

extern u8 *Effect1F_emitter_ptr_tbl[];

/* Spawns two emitters (effect kind 0x1F) of the given variant, numbered 0 and 1, and keeps their
   pointers. */
void Effect1F_emitter_pair_spawn(s32 variant) {
    s32 i;
    u8 *effect;

    for (i = 0; i < 2; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            Effect1F_emitter_ptr_tbl[i] = effect;
            effect[0] = 1;
            effect[2] = 0x1F;
            effect[3] = variant;
            effect[0xC] = i;
            effect[0xD] = 0;
            effect[0xE] = 0;
            effect[0xF] = 1;
            effect[9] = i;
            effect[0xA] = 0;
        }
    }
}

typedef struct {
    void *data;  /* 0x0 */
    s32 unk4;
    u8 step;     /* 0x8 */
    s8 current;  /* 0x9 */
    u8 wait;     /* 0xA */
} SequenceReader;

extern void *Scene42_face_a_tbl[];
extern SequenceReader D_8011F4CC;

/* Starts script number index on the first of the scene's two face picture tracks. */
void Scene42_face_a_set(s32 index) {
    D_8011F4CC.wait = 0;
    D_8011F4CC.step = 0;
    D_8011F4CC.current = -1;
    D_8011F4CC.data = Scene42_face_a_tbl[index];
}

#include "stage_sequence_pair.h"

extern void *Scene42_face_b_tbl[];

/* Starts script number index on the second of the scene's two face picture tracks. */
s32 Scene42_face_b_set(s32 index) {
    SequencePair *pair = (SequencePair *)&D_8011F4CC;

    pair->cursor[1].wait = 0;
    pair->cursor[1].step = 0;
    pair->cursor[1].current = -1;
    pair->data[1] = Scene42_face_b_tbl[index];
}

#include "stage_face_pair.h"
extern FacePair Scene42_face_pair;
/* One frame of both face scripts, written to the player's two face picture numbers. A byte of
   0x7E holds the last picture and 0x7F starts the script again. */
M2C_UNK Scene42_face_step() {
    u8 *player = (u8 *) &Player_work;
    FacePair *face = &Scene42_face_pair;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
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

/* Asks for a seamless area change to stage 7, area index, at position and heading 0. */
void func_80111FE4(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 7;
    Area_change_area_no = index;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Cue of shot 0. Shows the slot 1, 2 and 3 actors in action 0, then from frame 0x28 to 0xFA
   starts action 1 of slot 2 or slot 1 again every 10 or so frames. */
void Scene42_cue_0_0(void *scene) {
    void *slot1_1;
    void *slot2_5;
    void *slot1_5;
    void *slot2_6;
    void *slot1_6;
    void *slot2_7;
    void *slot1_7;
    void *slot2_8;
    void *slot2_9;
    void *slot2_10;
    void *slot1_8;
    void *slot2_11;
    void *slot1_9;
    void *slot2_12;
    void *slot1_10;
    void *slot2_1;
    void *slot3;
    void *slot2_2;
    void *slot1_2;
    void *slot2_3;
    void *slot1_3;
    void *slot2_4;
    void *slot1_4;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1_1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_1, s8 *, 9) = 0;
        M2C_FIELD(slot1_1, u8 *, 0) = (u8) (M2C_FIELD(slot1_1, u8 *, 0) | 2);
        slot2_1 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_1, s8 *, 9) = 0;
        M2C_FIELD(slot2_1, u8 *, 0) = (u8) (M2C_FIELD(slot2_1, u8 *, 0) | 2);
        slot3 = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(slot3, s8 *, 9) = 0;
        M2C_FIELD(slot3, u8 *, 0) = (u8) (M2C_FIELD(slot3, u8 *, 0) | 2);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x28) {
        slot2_2 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_2, s8 *, 9) = 1;
        M2C_FIELD(slot2_2, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x32) {
        slot1_2 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_2, s8 *, 9) = 1;
        M2C_FIELD(slot1_2, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3C) {
        slot2_3 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_3, s8 *, 9) = 1;
        M2C_FIELD(slot2_3, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x46) {
        slot1_3 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_3, s8 *, 9) = 1;
        M2C_FIELD(slot1_3, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x50) {
        slot2_4 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_4, s8 *, 9) = 1;
        M2C_FIELD(slot2_4, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x5A) {
        slot1_4 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_4, s8 *, 9) = 1;
        M2C_FIELD(slot1_4, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x64) {
        slot2_5 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_5, s8 *, 9) = 1;
        M2C_FIELD(slot2_5, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x6E) {
        slot1_5 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_5, s8 *, 9) = 1;
        M2C_FIELD(slot1_5, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x78) {
        slot2_6 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_6, s8 *, 9) = 1;
        M2C_FIELD(slot2_6, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x82) {
        slot1_6 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_6, s8 *, 9) = 1;
        M2C_FIELD(slot1_6, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x8C) {
        slot2_7 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_7, s8 *, 9) = 1;
        M2C_FIELD(slot2_7, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x96) {
        slot1_7 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_7, s8 *, 9) = 1;
        M2C_FIELD(slot1_7, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xA0) {
        slot2_8 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_8, s8 *, 9) = 1;
        M2C_FIELD(slot2_8, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xB4) {
        slot2_9 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_9, s8 *, 9) = 1;
        M2C_FIELD(slot2_9, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xC8) {
        slot2_10 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_10, s8 *, 9) = 1;
        M2C_FIELD(slot2_10, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xD2) {
        slot1_8 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_8, s8 *, 9) = 1;
        M2C_FIELD(slot1_8, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xDC) {
        slot2_11 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_11, s8 *, 9) = 1;
        M2C_FIELD(slot2_11, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xE6) {
        slot1_9 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_9, s8 *, 9) = 1;
        M2C_FIELD(slot1_9, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xF0) {
        slot2_12 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2_12, s8 *, 9) = 1;
        M2C_FIELD(slot2_12, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xFA) {
        slot1_10 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1_10, s8 *, 9) = 1;
        M2C_FIELD(slot1_10, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 1. Slot 1 actor to action 1, slots 2 and 3 hidden, the player put at x 0x104. Slot
   1 gets action 1 again at frame 0xA and action 2 at 0x1E. */
void Scene42_cue_1_0(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *slot;

    if (*(s32 *)(scene + 0x10) == 0) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 1;
        slot[0xA] = 0;
        slot = *(u8 **)(scene + 0x2C);
        *(s8 *)slot &= ~2;
        slot = *(u8 **)(scene + 0x30);
        *(s8 *)slot &= ~2;
        Player_place_x_fixed = 0x1040000;
        Vec_fixed_to_short(player + 0x428, player + 0x438);
    }
    if (*(s32 *)(scene + 0x10) == 0xA) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 1;
        slot[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x1E) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 2;
        slot[0xA] = 0;
    }
}

void Scene42_face_a_set(s32 index);
M2C_UNK Scene42_face_b_set(M2C_UNK);
M2C_UNK Scene42_face_step();

/* Cue of shot 2. Starts face script 0 on both tracks, again at frame 0x1E, and steps them. */
void Scene42_cue_2_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene42_face_a_set(0);
        Scene42_face_b_set(0);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        Scene42_face_a_set(0);
        Scene42_face_b_set(0);
    }
    Scene42_face_step();
}

/* Cue of shot 3. Slot 1 actor to action 3, player animation 0x81; moves the player's place 3
   units a frame for 12 frames, then face script 1 and animation 0x82. */
void Scene42_cue_3_0(u8 *scene) {
    extern s32 Player_place_x_fixed;
    extern u8 Player_place_anim;
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *slot1 = *(u8 **)(scene + 0x28);
        slot1[9] = 3;
        slot1[0xA] = 0;
        Player_place_anim = 0x81;
    }
    if (*(s32 *)(scene + 0x10) < 0xC) {
        Player_place_x_fixed += 0xFFFD0000;
        Vec_fixed_to_short(player + 0x428, player + 0x438);
    }
    if (*(s32 *)(scene + 0x10) == 0xC) {
        Scene42_face_a_set(1);
        Player_place_anim = 0x82;
    }
    Scene42_face_step();
}

/* Cue of shot 4. Slot 1 actor to action 4. */
void Scene42_cue_4_0(void *scene) {
    void *slot1;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 4;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 5. Face script 2 at frame 0xA; second track's script 2 and player animation 0x83 at
   frame 0x19. */
void Scene42_cue_5_0(void *arg0) {
    extern u8 Player_place_anim;
    u8 *scene = arg0;

    if (*(s32 *)(scene + 0x10) == 0xA) {
        Scene42_face_a_set(2);
    }
    if (*(s32 *)(scene + 0x10) == 0x19) {
        Scene42_face_b_set(2);
        Player_place_anim = 0x83;
    }
    Scene42_face_step();
}

#include "stage_cue_801125ac.h"
/* Cue of shot 6. Face scripts at frame 0xA; then timed changes to the slot 1 actor: action 8 at
   steps 0, 2, 3 and 4, and other meshes for its model parts 5 and 8 (bytes 0x10C and 0x118) from frame 0xB6
   to 0xDC. */
void Scene42_cue_6_0(Scene_801125AC *scene) {
    Model_801125AC *slot1;

    if (scene->timer == 0xA) {
        Scene42_face_a_set(1);
        Scene42_face_b_set(0);
    }
    if (scene->timer == 0x19) {
        slot1 = scene->model;
        slot1->state = 8;
        slot1->step = 0;
    }
    if (scene->timer == 0xAA) {
        slot1 = scene->model;
        slot1->state = 8;
        slot1->step = 2;
    }
    if (scene->timer == 0xB6) {
        slot1 = scene->model;
        slot1->left = 0x14;
        slot1->right = 0x15;
    }
    if (scene->timer == 0xDC) {
        slot1 = scene->model;
        slot1->left = 5;
        slot1->right = 8;
    }
    if (scene->timer == 0x15E) {
        slot1 = scene->model;
        slot1->state = 8;
        slot1->step = 3;
    }
    if (scene->timer == 0x1B8) {
        slot1 = scene->model;
        slot1->state = 8;
        slot1->step = 4;
    }
    Scene42_face_step();
}

/* Cue of shot 7. Slot 2 actor shown in action 2 and slot 1 in action 0xA; both go to step 2 at
   frame 5. */
void Scene42_cue_7_0(u8 *scene) {
    u8 *slot;

    if (*(s32 *)(scene + 0x10) == 0) {
        slot = *(u8 **)(scene + 0x2C);
        slot[9] = 2;
        slot[0xA] = 0;
        slot[0] |= 2;
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 0xA;
        slot[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 5) {
        slot = *(u8 **)(scene + 0x28);
        slot[0xA] = 2;
        slot = *(u8 **)(scene + 0x2C);
        slot[0xA] = 2;
    }
}

/* Cue of shot 8. Slot 1 actor to action 0xB, then its step 2 at frame 0xA. */
void Scene42_cue_8_0(void *scene) {
    void *slot1;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 0xB;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xA) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 0xA) = 2;
    }
}

/* Cue of shot 9. Gives the slot 1, 2 and 3 actors their actions and steps frame by frame, and
   swaps the meshes of the slot 1 actor's model parts 5 and 8 (bytes 0x10C and 0x118) from frame 8 to 0x58. */
void Scene42_cue_9_0(u8 *scene) {
    u8 *slot;

    if (*(s32 *)(scene + 0x10) == 0) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 0xC;
        slot[0xA] = 0;
        slot = *(u8 **)(scene + 0x2C);
        slot[9] = 3;
        slot[0xA] = 0;
        slot = *(u8 **)(scene + 0x30);
        slot[9] = 1;
        slot[0xA] = 0;
        slot[0] |= 2;
    }
    if (*(s32 *)(scene + 0x10) == 8) {
        slot = *(u8 **)(scene + 0x28);
        slot[0x10C] = 0x14;
        slot[0x118] = 0x15;
    }
    if (*(s32 *)(scene + 0x10) == 0x50) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 0xD;
        slot[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x55) {
        slot = *(u8 **)(scene + 0x2C);
        slot[9] = 4;
        slot[0xA] = 0;
        slot = *(u8 **)(scene + 0x30);
        slot[0xA] = 2;
    }
    if (*(s32 *)(scene + 0x10) == 0x58) {
        slot = *(u8 **)(scene + 0x28);
        slot[0x10C] = 5;
        slot[0x118] = 8;
    }
    if (*(s32 *)(scene + 0x10) == 0x62) {
        slot = *(u8 **)(scene + 0x2C);
        slot[9] = 5;
        slot[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x6D) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 0xE;
        slot[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x82) {
        slot = *(u8 **)(scene + 0x2C);
        slot[9] = 6;
        slot[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x98) {
        slot = *(u8 **)(scene + 0x30);
        slot[9] = 2;
        slot[0xA] = 0;
    }
}

/* Cue of shot 10. Player animations 0x80 and 0x84 and face scripts early on. The new actions at frame 0x190
   never start: the cue list gives this cue 200 frames, and the cue of shot 11 starts the same ones. */
void Scene42_cue_10_0(u8 *scene) {
    u8 *slot;

    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_anim = 0x80;
    }
    if (*(s32 *)(scene + 0x10) == 1) {
        Scene42_face_a_set(3);
        Scene42_face_b_set(0);
    }
    if (*(s32 *)(scene + 0x10) == 0xA) {
        Scene42_face_a_set(4);
    }
    if (*(s32 *)(scene + 0x10) == 0x28) {
        Scene42_face_b_set(4);
        Player_place_anim = 0x84;
    }
    if (*(s32 *)(scene + 0x10) == 0x190) {
        slot = *(u8 **)(scene + 0x28);
        slot[9] = 0xF;
        slot[0xA] = 0;
        slot = *(u8 **)(scene + 0x2C);
        slot[9] = 7;
        slot[0xA] = 0;
        slot = *(u8 **)(scene + 0x30);
        slot[9] = 3;
        slot[0xA] = 0;
    }
    Scene42_face_step();
}

/* Cue of shot 11. Slot 1 actor to action 0xF, slot 2 to 7, slot 3 to 3. */
void Scene42_cue_11_0(void *scene) {
    void *slot1;
    void *slot2;
    void *slot3;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 0xF;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
        slot2 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2, s8 *, 9) = 7;
        M2C_FIELD(slot2, s8 *, 0xA) = 0;
        slot3 = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(slot3, s8 *, 9) = 3;
        M2C_FIELD(slot3, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 12. Slot 2 actor to action 8. */
void Scene42_cue_12_0(void *scene) {
    void *slot2;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot2 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2, s8 *, 9) = 8;
        M2C_FIELD(slot2, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 13. Slot 1 actor to action 0x10. */
void Scene42_cue_13_0(void *scene) {
    void *slot1;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 16;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 14. Slot 2 actor to action 9. */
void Scene42_cue_14_0(void *scene) {
    void *slot2;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot2 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2, s8 *, 9) = 9;
        M2C_FIELD(slot2, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 15. Slot 1 actor to action 0x11 and slot 3 to action 4; slot 3 goes to step 2 at
   frame 0x6E. */
void Scene42_cue_15_0(void *scene) {
    void *slot1;
    void *slot3;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 0x11;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
        slot3 = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(slot3, s8 *, 9) = 4;
        M2C_FIELD(slot3, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x6E) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x30), s8 *, 0xA) = 2;
    }
}

/* Cue of shot 16. Slot 2 actor to action 0xA. */
void Scene42_cue_16_0(void *scene) {
    void *slot2;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot2 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2, s8 *, 9) = 10;
        M2C_FIELD(slot2, s8 *, 0xA) = 0;
    }
}

/* Cue of shot 17. Slot 1 actor to action 0x12, slot 2 to 0xB, slot 3 to 5, then timed step
   changes; slot 3 starts action 5 again at frame 0xE6. */
void Scene42_cue_17_0(void *scene) {
    void *slot1;
    void *slot2;
    void *slot3_1;
    void *slot3_2;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        slot1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(slot1, s8 *, 9) = 0x12;
        M2C_FIELD(slot1, s8 *, 0xA) = 0;
        slot2 = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(slot2, s8 *, 9) = 0xB;
        M2C_FIELD(slot2, s8 *, 0xA) = 0;
        slot3_1 = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(slot3_1, s8 *, 9) = 5;
        M2C_FIELD(slot3_1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xA0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 0xA) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x2C), s8 *, 0xA) = 3;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xB9) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 0xA) = 2;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x2C), s8 *, 0xA) = 1;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xC8) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x30), s8 *, 0xA) = 2;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xE6) {
        slot3_2 = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(slot3_2, s8 *, 9) = 5;
        M2C_FIELD(slot3_2, s8 *, 0xA) = 0;
    }
}

typedef struct { u8 b[0x14]; } Part_80112BD8;

/* Sets the scene's camera script and cue list, spawns 21 effects of kind 0x1B (9 of variant 0 and
   12 of variant 1, numbered in byte 0xC) and the actors of scene slots 1 to 3. */
void Scene42_cue_start(u8 *scene) {
    extern Part_80112BD8 Scene42_actor_tbl[];
    extern u8 Scene42_camera_script[];
    extern u8 Scene42_cue_tbl[];
    u8 *effect;
    s32 i;

    Sce_camera_script = Scene42_camera_script;
    *(u8 **)(scene + 0xA4) = Scene42_cue_tbl;
    for (i = 0; i < 9; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x1B;
            effect[3] = 0;
            effect[0xC] = i;
        }
    }
    for (i = 0; i < 12; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x1B;
            effect[3] = 1;
            effect[0xC] = i;
        }
    }
    for (i = 0; i < 3; i++) {
        Sce_actor_spawn((M2C_UNK *)&Scene42_actor_tbl[i]);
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

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void func_80112CC0(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(05);
RODATA_WORDS(Scene41_spot_tbl, "0x00000000, 0x00000000, 0x0000FEAC, 0x080000C8, 0x0000F380, 0x0800F768");
typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_80112D00;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 routine, step;
    u8 pad0A[0xB3];
    u8 modes;
    u8 padBE[0xB2];
    u8 weapon, ammo;
    u8 pad172[0x2B6];
    s32 fixed[4];
    s16 pos[4];
    s16 turn[4];
    u8 walkSpeed;
} Player_80112D00;

/* Scene 0x42, by step: takes over the player and takes the weapons off, adds deed 0xF to the karma
   meter, loads file 0xB6, starts the streamed sound, fades in and runs the cues. At the last cue or a skip
   it fades out, gives the weapons back and asks for area 3 of stage 0x19. */
void Scene42_main(void *arg) {
    extern u8 Sound_fade_bits;
    extern u8 Scene42_saved_weapon_right;
    extern u8 Scene42_saved_weapon_left;
    s32 Cd_read_sync2();
    void Cd_xa_control();
    void Sce_karma_add();
    void Sce_file_load();
    void func_80112CC0();
    Scene_80112D00 *scene = arg;
    Player_80112D00 *player = (Player_80112D00 *)&Player_work;

    switch (scene->step) {
    case 0:
        if (Sound_fade_bits == 0 && Pl_control_take_try(&Player_work) != 0) {
            player->routine = 3;
            player->step = 1;
            player->fixed[0] = 0x230 << 16;
            player->fixed[1] = -1 << 16;
            player->fixed[2] = 0x17C << 16;
            player->modes |= 0x10;
            Vec_fixed_to_short(player->fixed, player->pos);
            player->turn[0] = 0;
            player->turn[1] = 0x400;
            player->turn[2] = 0;
            player->walkSpeed = 0x30;
            Scene42_saved_weapon_right = player->weapon;
            Scene42_saved_weapon_left = player->ammo;
            player->weapon = player->ammo = 0;
            Sce_karma_add(0xF);
            Sce_camera_start(0, 0, 0);
            Obj_work_flag_change(0x56, 0x80);
            MojiTaskKill();
            scene->step++;
        }
        break;
    case 1:
        Sce_file_load(0xB6, 1, 1);
        scene->step++;
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010014);
            scene->step++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            scene->timer = 5;
            scene->step++;
        }
        break;
    case 4:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 5:
        Screen_fade_start(5);
        player->flags |= 2;
        scene->step++;
    case 6:
        Scene42_cue_start((void *)scene);
        scene->step++;
    case 7:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check() != 0)) {
            Screen_fade_start(0xB);
            scene->step = 10;
        }
    case 10:
        func_80112CC0(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 10 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x19;
            Area_change_area_no = 3;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            player->fixed[0] = 0x104 << 16;
            player->fixed[1] = -1 << 16;
            player->fixed[2] = 0x17C << 16;
            player->weapon = Scene42_saved_weapon_right;
            player->ammo = Scene42_saved_weapon_left;
            Vec_fixed_to_short(player->fixed, player->pos);
            player->turn[0] = 0;
            player->turn[2] = 0;
            player->turn[1] = 0;
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            Pl_control_return(&Player_work);
        }
        break;
    }
}

extern void (*Big_actor09_r12_act_tbl[])(u8 *);
void Big_actor09_r12_face_step(u8 *actor, WideFaceAnim *face);
/* Runs the action (byte 9), saves the pose, then animates, or holds the current
   pose while byte 0xD is set, and runs the two face texture lists. */
void Big_actor09_r12_main(u8 *actor) {
    u8 *face = actor + 0x4E0;

    Big_actor09_r12_act_tbl[actor[9]](actor);
    *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
    *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x54);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw((UpdateActor *)actor);
    }
    Big_actor09_r12_face_step(actor, (WideFaceAnim *)face);
}

void func_801139E4();

/* Action 0: sets the actor up (upright, animation 2, face script 0), sets the
   move flag (byte 0xE) and goes on to action 1. */
void Big_actor09_r12_act_init(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        actor[0] |= 2;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        *(s16 *)(actor + 0x58) = 0;
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        Obj_anim_set(actor, 2, 0);
        func_801139E4(actor, channels, 0);
        actor[0xD] = 0;
        actor[0xE]++;
        actor[9]++;
        actor[0xA]++;
    }
}

void func_801139E4(s32 unused, ChannelPair *channels, s32 index);

/* Action 1: moves toward -Z while byte 0xE is set; at cue time 90 changes the face
   and stops, at 155 changes to animation 3. */
void Big_actor09_r12_act1(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    switch (Scene_cue_time) {
    case 0x5A:
        func_801139E4((s32)actor, channels, 1);
        actor[0xE] = 0;
        break;
    case 0x9B:
        Obj_anim_set(actor, 3, 0);
        break;
    }
    if (*(s8 *)(actor + 0xE) != 0) {
        *(s16 *)(actor + 0x18) -= 3;
    }
}

/* Action 2: animation 4 at a set place and heading; changes the face at cue times
   10 and 22. */
void Big_actor09_r12_act2(u8 *actor) {
    void func_801139E4(s32 unused, ChannelPair *channels, s32 index);
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    s32 *cue;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        func_801139E4((s32)actor, channels, 4);
        actor[0x108] = 0x13;
        *(s16 *)(actor + 0x14) = -0x64;
        *(s16 *)(actor + 0x18) = 0x64;
        *(s16 *)(actor + 0x56) = 0x400;
        actor[0xD] = 0;
        actor[0xA]++;
    }
    cue = &Scene_cue_time;
    if (*cue == 0xA) {
        func_801139E4((s32)actor, channels, 8);
    }
    if (*cue == 0x16) {
        func_801139E4((s32)actor, channels, 7);
    }
}

/* Action 3: animation 5 with face script 7; script 8 at cue time 10. */
void Big_actor09_r12_act3(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 5, 0);
        M2C_FIELD(actor, s8 *, 0x108) = 4;
        func_801139E4((s32) actor, face, 7);
        M2C_FIELD(actor, s8 *, 0xD) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0xA) {
        func_801139E4((s32) actor, face, 8);
    }
}

/* Action 4: changes the face script at set cue times. */
void Big_actor09_r12_act4(void *arg0) {
    void func_801139E4(s32 unused, ChannelPair *channels, s32 index);
    ChannelPair *channels = (ChannelPair *)((u8 *)arg0 + 0x4E0);

    switch (Scene_cue_time) {
    case 5:
    case 0x28:
        func_801139E4((s32)arg0, channels, 0xB);
        break;
    case 0x14:
        func_801139E4((s32)arg0, channels, 0xC);
        break;
    case 0x5A:
        func_801139E4((s32)arg0, channels, 0xD);
        break;
    case 0x69:
        func_801139E4((s32)arg0, channels, 0xE);
        break;
    }
}

/* Action 5: animation 6; restarts face script 15 at cue times 10 and 30. */
void Big_actor09_r12_act5(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    if (Scene_cue_time == 0xA || Scene_cue_time == 0x1E) {
        func_801139E4((s32)actor, channels, 0xF);
    }
}

/* Action 6: restarts face script 17 at cue times 1, 30, 50 and 80. */
void Big_actor09_r12_act6(u8 *actor) {
    u8 *channels = actor + 0x4E0;
    extern s32 Scene_cue_time;
    void func_801139E4();

    switch (Scene_cue_time) {
    case 1:
    case 0x1E:
    case 0x32:
    case 0x50:
        func_801139E4(actor, channels, 0x11);
        break;
    }
}

typedef struct {
    s32 frame;
} Clock_80113548;

/* Action 7: animation 7 with face script 18; script 19 at cue time 5 and 18 again
   at 60. */
void Big_actor09_r12_act7(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        func_801139E4((s32)actor, channels, 0x12);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    if (((Clock_80113548 *)&Scene_cue_time)->frame == 5) {
        func_801139E4((s32)actor, channels, 0x13);
    }
    if (((Clock_80113548 *)&Scene_cue_time)->frame == 0x3C) {
        func_801139E4((s32)actor, channels, 0x12);
    }
}

/* Action 8: animation 8 with face script 20; new face scripts at cue times 30, 135,
   140 and 150. */
void Big_actor09_r12_act8(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        func_801139E4((s32)actor, channels, 0x14);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x1E:
        func_801139E4((s32)actor, channels, 0x15);
        break;
    case 0x87:
        func_801139E4((s32)actor, channels, 0x16);
        break;
    case 0x8C:
    case 0x96:
        func_801139E4((s32)actor, channels, 0x17);
        break;
    }
}

/* Action 9: puts the actor at z 300, once, and lets the animation run. */
void Big_actor09_r12_act9(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x18) = 0x12C;
        M2C_FIELD(actor, s8 *, 0xD) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 10: animation 9 at z 100; changes the face at set cue times. */
void Big_actor09_r12_act10(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 9, 0);
        func_801139E4((s32)actor, channels, 0x18);
        *(s16 *)(actor + 0x18) = 0x64;
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0xA:
    case 0x69:
        func_801139E4((s32)actor, channels, 0x19);
        break;
    case 0x50:
        func_801139E4((s32)actor, channels, 0x1A);
        break;
    case 0xAA:
        func_801139E4((s32)actor, channels, 0x18);
        break;
    }
}

/* Action 11: animation 10 at cue time 10; a new face script at 10 and 105. */
void Big_actor09_r12_act11(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    switch (Scene_cue_time) {
    case 0xA:
        Obj_anim_set(actor, 0xA, 0);
        func_801139E4(actor, channels, 0x19);
        break;
    case 0x69:
        func_801139E4(actor, channels, 0x18);
        break;
    }
}

/* Action 12: animation 11 at cue time 155; new face scripts at 155, 170 and 200. */
void Big_actor09_r12_act12(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    switch (Scene_cue_time) {
    case 0x9B:
        Obj_anim_set(actor, 0xB, 0);
        actor[0x114] = 0x14;
        func_801139E4((s32)actor, channels, 0x1B);
        actor[0xD] = 0;
        break;
    case 0xAA:
        func_801139E4((s32)actor, channels, 0x1C);
        break;
    case 0xC8:
        func_801139E4((s32)actor, channels, 0x1D);
        break;
    }
}

/* Action 13: set up at a set place with animation 1, then moves toward -Z by 8 a
   frame. */
void Big_actor09_r12_act13(u8 *actor) {
    void func_801139E4(s32 unused, ChannelPair *channels, s32 index);
    ChannelPair *channels = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x14) = 0x3C;
        *(s16 *)(actor + 0x16) = 0;
        *(s16 *)(actor + 0x18) = 0x96;
        *(s16 *)(actor + 0x56) = 0;
        Obj_anim_set(actor, 1, 0);
        actor[0x114] = 7;
        func_801139E4((s32)actor, channels, 0x1F);
        actor[0xD] = 0;
        actor[0xE]++;
        actor[0xA]++;
    }
    if (*(s8 *)(actor + 0xE) != 0) {
        *(u16 *)(actor + 0x18) -= 8;
    }
}

extern s32 D_80119AE0[];
extern s32 D_80119B60[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void func_801139E4(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = D_80119AE0[script_no];
    face->secondScript = D_80119B60[script_no];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the face's two picture lists by one entry (0x3FFF holds the last one, 0x7FFF starts again). For each
   picture that changed it writes the texture coordinates of model part 0xF (first list) or 0x11 (second): those
   of part 0x10 or 0x12 moved to the picture's cell. */
void Big_actor09_r12_face_step(u8 *actor, WideFaceAnim *face) {
    s16 next;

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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Action 0: turns to heading -0x600, sets animation 1 and holds its current
   frame. */
void Big_actor09_r66_act0(UpdateActor *actor) {
    if (actor->padA[0] == 0) {
        actor->rot.y = -0x600;
        Obj_anim_set(actor, 1, 0);
        actor->padA[0] += 1;
    }
    Obj_pose_unpack(actor);
    Obj_model_build_yaw(actor);
}

/* Action: starts animation 1 once, then steps it every frame. */
void Big_actor09_r66_act1(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    Obj_anim_step(actor);
}

M2C_UNK Obj_model_build_yaw(UpdateActor *);

/* Action 2: placed, with animation 2; held on the frame until something sets step
   (byte 0xA) to 2, then played. */
void Big_actor09_r66_act2(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x5A;
        actor->pos.y = -0x23;
        actor->pos.z = 0x154;
        actor->rot.y = -0x1C0;
        Obj_anim_set(actor, 2, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 2:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 3: placed at heading -0x200, plays animation 3. */
void Big_actor09_r66_act3(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x1E;
        actor->pos.y = -1;
        actor->pos.z = 0x122;
        actor->rot.y = -0x200;
        Obj_anim_set(actor, 3, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 4: placed at heading -0x3C0, plays animation 4. */
void Big_actor09_r66_act4(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x1E;
        actor->pos.y = -1;
        actor->pos.z = 0x122;
        actor->rot.y = -0x3c0;
        Obj_anim_set(actor, 4, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 5: placed at heading 0x400, plays animation 5. */
void Big_actor09_r66_act5(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x1E;
        actor->pos.y = -1;
        actor->pos.z = 0x122;
        actor->rot.y = 0x400;
        Obj_anim_set(actor, 5, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 6: plays animation 6 from a set place while moving toward -X by 2 a
   frame. */
void Big_actor09_r66_act6(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x1E;
        actor->pos.y = -1;
        actor->pos.z = 0x122;
        Obj_anim_set(actor, 6, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        actor->pos.x = (u16) actor->pos.x - 2;
        return;
    }
}

/* Action 7: from x -1200, steps the current animation and moves toward -X by 1 a
   frame (the first frame steps twice). */
void Big_actor09_r66_act7(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x4B0;
        Obj_anim_step(actor);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        actor->pos.x = (u16) actor->pos.x - 1;
        return;
    }
}

/* Action 8: plays animation 7. */
void Big_actor09_r66_act8(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        Obj_anim_set(actor, 7, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 9: plays animation 8. */
void Big_actor09_r66_act9(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        Obj_anim_set(actor, 8, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 10: plays animation 9. */
void Big_actor09_r66_act10(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        Obj_anim_set(actor, 9, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 11: by step (byte 0xA). Step 0 places the actor with animation 10 and
   step 2 holds that frame; step 1 starts animation 11 and step 3 plays it. */
void Big_actor09_r66_act11(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0xA5A;
        actor->rot.y = 0x4FC;
        actor->pos.z = 0x15E;
        Obj_anim_set(actor, 0xA, 0);
        actor->padA[0] = 2;
        return;
    case 1:
        Obj_anim_set(actor, 0xB, 0);
        actor->padA[0] = 3;
        return;
    case 2:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 3:
        Obj_anim_step(actor);
        return;
    }
}

/* Runs the routine for the action byte. */
void func_801141B8(u8 *obj) {
    Big_actor09_r66_act_tbl[obj[0x9]](obj);
}

RODATA_FILE(06);
typedef struct {
    u8 pad0[0x10];
    s32 clock;
} Scene_801141F4;

/* Saves last frame's pose, sets the actor up on the first call, runs the action
   (byte 9), then changes the face scripts at set frames of each shot of the scene
   and steps them. */
void Big_actor09_r66_main(void *arg) {
    extern Scene_801141F4 Scene_work;
    void func_80114668(s32 unused, s8 *entry, s32 index);
    void func_80114690(s32 unused, s8 *entry, s32 index);
    void func_801146B8(u8 *actor, FaceAnim *face);
    UpdateActor *actor = arg;
    u16 *face = (u16 *)((u8 *)arg + 0x4E0);
    Scene_801141F4 *scene = &Scene_work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&((u8 *)actor)[0x158] = 0x2000200;
        *(s32 *)&((u8 *)actor)[0x15C] = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)&((u8 *)actor)[0x78] = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        face[1] = 0;
        face[0] = 0;
        func_80114668((s32)actor, (s8 *)face, 0);
        func_80114690((s32)actor, (s8 *)face, 0);
        actor->routine++;
    }
    func_801141B8((u8 *)actor);
    switch (Scene_shot) {
    case 0:
        if (scene->clock == 1) {
            func_80114690((s32)actor, (s8 *)face, 0);
            func_80114668((s32)actor, (s8 *)face, 0);
        }
        break;
    case 7:
        if (scene->clock == 1) {
            func_80114668((s32)actor, (s8 *)face, 1);
        }
        if (scene->clock == 20) {
            func_80114690((s32)actor, (s8 *)face, 1);
            func_80114668((s32)actor, (s8 *)face, 2);
        }
        break;
    case 9:
        if (scene->clock == 1) {
            func_80114668((s32)actor, (s8 *)face, 3);
        }
        if (scene->clock == 24) {
            func_80114668((s32)actor, (s8 *)face, 4);
        }
        if (scene->clock == 32) {
            func_80114668((s32)actor, (s8 *)face, 12);
        }
        break;
    case 11:
        if (scene->clock == 1) {
            func_80114690((s32)actor, (s8 *)face, 3);
            func_80114668((s32)actor, (s8 *)face, 5);
        }
        if (scene->clock == 20) {
            func_80114668((s32)actor, (s8 *)face, 5);
        }
        if (scene->clock == 50) {
            func_80114668((s32)actor, (s8 *)face, 5);
        }
        break;
    case 12:
        if (scene->clock == 1) {
            func_80114668((s32)actor, (s8 *)face, 5);
            func_80114690((s32)actor, (s8 *)face, 3);
        }
        if (scene->clock == 50) {
            func_80114668((s32)actor, (s8 *)face, 5);
        }
        if (scene->clock == 140) {
            func_80114668((s32)actor, (s8 *)face, 7);
        }
        break;
    case 14:
        if (scene->clock == 1) {
            func_80114668((s32)actor, (s8 *)face, 8);
            func_80114690((s32)actor, (s8 *)face, 4);
        }
        if (scene->clock == 10) {
            func_80114668((s32)actor, (s8 *)face, 9);
            func_80114690((s32)actor, (s8 *)face, 5);
        }
        break;
    case 16:
        if (scene->clock == 10) {
            func_80114668((s32)actor, (s8 *)face, 10);
            func_80114690((s32)actor, (s8 *)face, 2);
        }
        if (scene->clock == 41) {
            func_80114668((s32)actor, (s8 *)face, 10);
            func_80114690((s32)actor, (s8 *)face, 2);
        }
        if (scene->clock == 50) {
            func_80114668((s32)actor, (s8 *)face, 10);
        }
        if (scene->clock == 70) {
            func_80114668((s32)actor, (s8 *)face, 10);
            func_80114690((s32)actor, (s8 *)face, 7);
        }
        break;
    case 17:
        if (scene->clock == 1) {
            func_80114668((s32)actor, (s8 *)face, 11);
            func_80114690((s32)actor, (s8 *)face, 6);
        }
        break;
    }
    func_801146B8((u8 *)actor, (FaceAnim *)face);
    face[0]++;
}

extern s32 D_80119CCC[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void func_80114668(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = D_80119CCC[index];
}

extern s32 D_80119D00[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void func_80114690(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = D_80119D00[index];
}

/* Advances the two face tracks by one entry a frame: 0x7E holds the last picture and
 * 0x7F starts over. A changed picture is copied onto its model part. */
void func_801146B8(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Action 0: turns to heading -0x600, sets animation 1 and holds its current
   frame. */
void Big_actor0A_r66_act0(UpdateActor *actor) {
    if (actor->padA[0] == 0) {
        actor->rot.y = -0x600;
        Obj_anim_set(actor, 1, 0);
        actor->padA[0] += 1;
    }
    Obj_pose_unpack(actor);
    Obj_model_build_yaw(actor);
}

M2C_UNK Obj_model_build_yaw(UpdateActor *);

/* Action 1: placed, with animation 2; held on the frame until step (byte 0xA) is
   2, then played. */
void Big_actor0A_r66_act1(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x50;
        actor->pos.y = -0x1;
        actor->pos.z = 0x258;
        actor->rot.y = -0x300;
        Obj_anim_set(actor, 2, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 2:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 2: plays animation 3 from a set place while moving toward -X by 2 a
   frame. */
void Big_actor0A_r66_act2(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x50;
        actor->pos.y = -1;
        actor->pos.z = 0x258;
        actor->rot.y = 0x480;
        Obj_anim_set(actor, 3, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        actor->pos.x = (u16) actor->pos.x - 2;
        return;
    }
}

/* Action 3: from x -1300, steps the current animation and moves toward -X by 1 a
   frame (the first frame steps twice). */
void Big_actor0A_r66_act3(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x514;
        Obj_anim_step(actor);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        actor->pos.x = (u16) actor->pos.x - 1;
        return;
    }
}

M2C_UNK Obj_model_build_yaw(UpdateActor *);

/* Action 4: placed, with animation 4; held on the frame until step (byte 0xA) is
   2, then played. */
void Big_actor0A_r66_act4(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x672;
        actor->pos.y = -0xA;
        actor->pos.z = 0x28A;
        Obj_anim_set(actor, 4, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 2:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 5: placed at heading 0x200, with animation 5; held on the frame until
   step (byte 0xA) is 2, then played. */
void Big_actor0A_r66_act5(UpdateActor *self) {
    M2C_UNK Obj_pose_unpack();
    u8 *actor = (u8 *)self;

    switch (actor[0xA]) {
    case 0:
        self->pos.x = -0x9F6;
        self->pos.z = 0x186;
        *(s16 *)(actor + 0x56) = 0x200;
        Obj_anim_set(self, 5, 0);
        actor[0xA]++;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(self);
        Obj_model_build_yaw(self);
        break;
    case 2:
        Obj_anim_step(self);
        break;
    }
}

/* Runs the routine for the action byte. */
void func_80114BA0(u8 *obj) {
    Big_actor0A_r66_act_tbl[obj[0x9]](obj);
}

/* Saves last frame's pose, sets the actor up on the first call, then runs the
   action (byte 9). */
void Big_actor0A_r66_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    ((u8 *)actor)[0xAD] = ((u8 *)actor)[0xAC];
    if (actor->routine == 0) {
        ((void (*)(u8 *, s32))Obj_model_set)((u8 *)actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        ((u8 *)actor)[0xAC] = 0;
        ((u8 *)actor)[0xAD] = 0xFF;
        actor->routine++;
    }
    func_80114BA0((u8 *)actor);
}

extern void (*Big_actor0B_r7_act_tbl[])(u8 *);
void func_80115008(u8 *actor, WideFaceAnim *face);
/* Runs the action (byte 9), saves the pose, then animates, or holds the current
   pose while byte 0xD is set, and runs the two face texture lists. */
void Big_actor0B_r7_main(u8 *actor) {
    u8 *face = actor + 0x4E0;

    Big_actor0B_r7_act_tbl[actor[9]](actor);
    *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
    *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x54);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw((UpdateActor *)actor);
    }
    func_80115008(actor, (WideFaceAnim *)face);
}

/* Action 0: sets the angles (heading 0x400), the model, animation 1 and face script 1, then
   action 1. */
void Big_actor0B_r7_act_init(u8 *actor) {
    u8 *face = actor + 0x4E0;
    void func_80114FC4();

    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0x400;
        *(s16 *)(actor + 0x58) = 0;
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        actor[0] |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        func_80114FC4(actor, face, 1);
        actor[9]++;
        actor[0xD] = 0;
        actor[0xA]++;
    }
}

void func_80114FC4(s32 unused, ChannelPair *channels, s32 index);

/* Action 1: changes the animation and face script at set frames of the running scene's cue. */
void Big_actor0B_r7_act1(u8 *actor) {
    ChannelPair *face = (ChannelPair *)(actor + 0x4E0);

    switch (Scene_cue_time) {
    case 0xBA:
        Obj_anim_set(actor, 2, 0);
        func_80114FC4((s32)actor, face, 4);
        break;
    case 0xEB:
        func_80114FC4((s32)actor, face, 5);
        break;
    case 0x104:
        Obj_anim_set(actor, 3, 0);
        func_80114FC4((s32)actor, face, 6);
        break;
    case 0x17C:
        func_80114FC4((s32)actor, face, 7);
        break;
    case 0x1F4:
        Obj_anim_set(actor, 4, 0);
        break;
    case 0x168:
    case 0x214:
        func_80114FC4((s32)actor, face, 8);
        break;
    case 0x258:
        Obj_anim_set(actor, 5, 0);
        break;
    }
}

extern s32 Big_actor0B_r4_face_tbl[];

/* Starts one numbered list of face pictures on both face tracks. */
void func_80114FC4(s32 unused, ChannelPair *face, s32 index) {
    face->second.current = -1;
    face->first.current = -1;
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->firstScript = (void *)Big_actor0B_r4_face_tbl[index];
    face->secondScript = (void *)Big_actor0B_r4_face_tbl[index];
}

/* Steps both face tracks one entry a call (0x3FFF holds; 0x7FFF goes back to the start) and, when a
 * track's picture changes, copies that cell (42 x 64; 6 a row) onto its model part. */
void func_80115008(u8 *actor, WideFaceAnim *face) {
    s16 next;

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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Action 0: heading -0x380 and animation 1, then holds that pose. */
void Big_actor0B_r66_act0(UpdateActor *actor) {
    if (actor->padA[0] == 0) {
        actor->rot.y = -0x380;
        Obj_anim_set(actor, 1, 0);
        actor->padA[0] += 1;
    }
    Obj_pose_unpack(actor);
    Obj_model_build_yaw(actor);
}

/* Action: starts animation 1 once, then steps it every frame. */
void Big_actor0B_r66_act1(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    Obj_anim_step(actor);
}

/* Action 2: plays animation 2. */
void Big_actor0B_r66_act2(UpdateActor *actor) {
    if (actor->padA[0] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->padA[0] += 1;
    }
    Obj_anim_step(actor);
}

/* Action 3: heading -0x400 and plays animation 3. */
void Big_actor0B_r66_act3(UpdateActor *actor) {
    if (actor->padA[0] == 0) {
        actor->rot.y = -0x400;
        Obj_anim_set(actor, 3, 0);
        actor->padA[0] += 1;
    }
    Obj_anim_step(actor);
}

/* Action 4: plays animation 4. */
void Big_actor0B_r66_act4(UpdateActor *actor) {
    if (actor->padA[0] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->padA[0] += 1;
    }
    Obj_anim_step(actor);
}

/* Does nothing. */
void Big_actor0B_r66_act5(EVE_WORK *work) {
}

/* Does nothing. */
void Big_actor0B_r66_act6(EVE_WORK *work) {
}

/* Does nothing. */
void Big_actor0B_r66_act7(EVE_WORK *work) {
}

/* Action 8: the step byte picks animation 5 (step 0) or 6 to 10 (steps 2 to 6); step 1 plays it. */
void Big_actor0B_r66_act8(UpdateActor *actor) {
    switch (actor->padA[0]) {
    case 0:
        Obj_anim_set(actor, 5, 0);
        actor->padA[0] = 1;
        break;
    case 2:
        Obj_anim_set(actor, 6, 0);
        actor->padA[0] = 1;
        break;
    case 3:
        Obj_anim_set(actor, 7, 0);
        actor->padA[0] = 1;
        break;
    case 4:
        Obj_anim_set(actor, 8, 0);
        actor->padA[0] = 1;
        break;
    case 5:
        Obj_anim_set(actor, 9, 0);
        actor->padA[0] = 1;
        break;
    case 6:
        Obj_anim_set(actor, 10, 0);
        actor->padA[0] = 1;
        break;
    }
    Obj_anim_step(actor);
}

/* Does nothing. */
void Big_actor0B_r66_act9(EVE_WORK *work) {
}

M2C_UNK Obj_model_build_yaw(UpdateActor *);

/* Action 10: heading -0x200 and animation 0xB; step 1 holds the pose and step 2 plays it. */
void Big_actor0B_r66_act10(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->rot.y = -0x200;
        Obj_anim_set(actor, 0xB, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 2:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 11: animation 0xC; step 1 holds the pose and step 2 plays it. */
void Big_actor0B_r66_act11(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        Obj_anim_set(actor, 0xC, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 2:
        Obj_anim_step(actor);
        return;
    }
}

M2C_UNK Obj_model_build_yaw(UpdateActor *);

/* Action 12: heading -0x300 and animation 0xD; step 1 holds the pose and step 2 plays it. */
void Big_actor0B_r66_act12(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->rot.y = -0x300;
        Obj_anim_set(actor, 0xd, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        return;
    case 2:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 13: heading -0x300 and plays animation 0xE. */
void Big_actor0B_r66_act13(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->rot.y = -0x300;
        Obj_anim_set(actor, 0xE, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 14: heading 0x480 and plays animation 0xF while X falls by 2 a frame. */
void Big_actor0B_r66_act14(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->rot.y = 0x480;
        Obj_anim_set(actor, 0xF, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        actor->pos.x = (u16) actor->pos.x - 2;
        return;
    }
}

/* Action 15: starts at X -0x4E2 and keeps the animation going while X falls by 1 a frame. */
void Big_actor0B_r66_act15(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        actor->pos.x = -0x4e2;
        Obj_anim_step(actor);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        actor->pos.x = (u16) actor->pos.x - 1;
        return;
    }
}

M2C_UNK Obj_pose_unpack();

/* Action 16: holds the current pose. */
void Big_actor0B_r66_act16(void *actor) {
    Obj_pose_unpack();
    Obj_model_build_yaw(actor);
}

/* Action 17: plays animation 16. */
void Big_actor0B_r66_act17(UpdateActor *actor) {
    u8 step;

    step = actor->padA[0];
    switch (step) {                              /* irregular */
    case 0:
        Obj_anim_set(actor, 16, 0);
        actor->padA[0] += 1;
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        return;
    }
}

/* Action 18: the step byte picks animation 0x11 (step 0, which also places the actor), 0x12 or
   0x13; step 3 plays it. */
void Big_actor0B_r66_act18(u8 *actor) {
    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x14) = -0xAF0;
        *(s16 *)(actor + 0x56) = -0x400;
        Obj_anim_set(actor, 0x11, 0);
        actor[0xA] = 3;
        break;
    case 1:
        Obj_anim_set(actor, 0x12, 0);
        actor[0xA] = 3;
        break;
    case 2:
        Obj_anim_set(actor, 0x13, 0);
        actor[0xA] = 3;
        break;
    case 3:
        Obj_anim_step((UpdateActor *)actor);
        break;
    }
}

/* Runs the routine for the action byte. */
void func_80115888(u8 *obj) {
    Big_actor0B_r66_act_tbl[obj[0x9]](obj);
}

#include "stage_scene_cast.h"

/* Entry of routine 66: sets up the model and both face lists once, runs the action, then changes
   the face lists at set frames of each shot and steps the face. */
void Big_actor0B_r66_main(UpdateActor *actor) {
    extern SceneClock Scene_work;
    void func_80116038();
    void func_80116060();
    void Big_actor0B_r66_face_step();
    SceneClock *scene;
    SceneFace *face;
#define LIST_A(n) func_80116060(actor, face, n)
#define LIST_B(n) func_80116038(actor, face, n)

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (SceneFace *)((u8 *)actor + 0x4E0);
    scene = &Scene_work;
    if (actor->routine == 0) {
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        face->startFrame = 0;
        face->timer = 0;
        LIST_A(0);
        LIST_B(0x1B);
        actor->routine++;
    }
    func_80115888((u8 *)actor);
    switch (Scene_shot) {
    case 0:
        if (scene->frame == 1) {
            LIST_A(0);
        }
        if (scene->frame == 0x32) {
            LIST_B(0);
        }
        if (scene->frame == 0x46) {
            LIST_B(0);
        }
        if (scene->frame == 0x5A) {
            LIST_B(0);
        }
        if (scene->frame == 0x6E) {
            LIST_B(0);
        }
        if (scene->frame == 0x82) {
            LIST_B(0);
        }
        if (scene->frame == 0x96) {
            LIST_B(0);
        }
        if (scene->frame == 0xD2) {
            LIST_B(0);
        }
        if (scene->frame == 0xE6) {
            LIST_B(0);
        }
        if (scene->frame == 0xFA) {
            LIST_B(0);
        }
        break;
    case 1:
        if (scene->frame == 1) {
            LIST_B(0);
        }
        if (scene->frame == 0xA) {
            LIST_B(0);
        }
        if (scene->frame == 0x1E) {
            LIST_B(1);
            LIST_A(2);
        }
        break;
    case 3:
        if (scene->frame == 1) {
            LIST_A(3);
            LIST_B(2);
        }
        break;
    case 4:
        if (scene->frame == 1) {
            LIST_B(2);
            LIST_A(3);
        }
        if (scene->frame == 0xA) {
            LIST_B(3);
        }
        if (scene->frame == 0x14) {
            LIST_B(4);
            LIST_A(4);
        }
        break;
    case 6:
        if (scene->frame == 1) {
            LIST_A(5);
        }
        if (scene->frame == 0x14) {
            LIST_B(6);
        }
        if (scene->frame == 0x3C) {
            LIST_B(0x11);
        }
        if (scene->frame == 0x5A) {
            LIST_B(0x11);
        }
        if (scene->frame == 0xC8) {
            LIST_B(0x12);
        }
        if (scene->frame == 0x118) {
            LIST_B(0x12);
        }
        if (scene->frame == 0x145) {
            LIST_B(0x13);
        }
        if (scene->frame == 0x186) {
            LIST_B(0x14);
        }
        break;
    case 7:
        if (scene->frame == 1) {
            LIST_A(3);
        }
        if (scene->frame == 5) {
            LIST_B(2);
        }
        break;
    case 8:
        if (scene->frame == 1) {
            LIST_A(6);
        }
        if (scene->frame == 5) {
            LIST_B(7);
        }
        if (scene->frame == 0x14) {
            LIST_B(8);
        }
        if (scene->frame == 0x46) {
            LIST_B(0x15);
        }
        if (scene->frame == 0xAA) {
            LIST_B(0x16);
        }
        if (scene->frame == 0xFA) {
            LIST_B(0x17);
        }
        if (scene->frame == 0x12C) {
            LIST_B(0x17);
        }
        if (scene->frame == 0x17C) {
            LIST_B(0x18);
        }
        break;
    case 9:
        if (scene->frame == 1) {
            LIST_B(9);
            LIST_A(7);
        }
        if (scene->frame == 0xA) {
            LIST_B(0xA);
        }
        if (scene->frame == 0x20) {
            LIST_B(0xC);
            LIST_A(8);
        }
        if (scene->frame == 0x32) {
            LIST_B(0xD);
            LIST_A(9);
        }
        break;
    case 15:
        if (scene->frame == 1) {
            LIST_B(0xC);
            LIST_A(7);
        }
        if (scene->frame == 0x28) {
            LIST_B(0xE);
            LIST_A(0xA);
        }
        if (scene->frame == 0x46) {
            LIST_B(0xE);
        }
        if (scene->frame == 0x6E) {
            LIST_B(0x1A);
        }
        break;
    case 17:
        if (scene->frame == 1) {
            LIST_B(0xF);
            LIST_A(0xB);
        }
        if (scene->frame == 0xE6) {
            LIST_B(5);
        }
        break;
    }
    Big_actor0B_r66_face_step(actor, face);
    face->timer++;
#undef LIST_A
#undef LIST_B
}

extern s32 D_8011A308[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void func_80116038(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = D_8011A308[index];
}

extern s32 D_8011A378[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void func_80116060(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = D_8011A378[index];
}

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_r66_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

