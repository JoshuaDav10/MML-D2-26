#include "common.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_talk_update.h"
#include "auto_draft.h"

/* Split from Code801002EC.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor10_talker_run and no later than Actor62_play. */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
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
typedef struct EFFECT_REQ {
    u8      x0;                  /* 0x000 effect kind */
    u8      pad1;
    u8      x2;                  /* 0x002 sub-kind / flags */
    u8      x3;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x1C;                 /* 0x01C X */
    s16     x1E;                 /* 0x01E Y (-1 = use default) */
    s16     x20;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;
s32  Sce_flag_test(s32 id);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*D_80114920[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_80114964[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern s32  rand(void);
extern s32  Map_cell_get(void *);
extern u8   Player_pos[];

void Sce_karma_add();
s32 Actor62_talk_try();
u32 Obj_distance();
s32 Actor62_player_block_try();
void Obj_move_by_heading(void *, s16, s16, s16);
s32 Obj_map_collide();
void Actor62_fall_move();
s32 Vec_distance();
void Actor62_turn_rate_set();
void Actor62_wall_turn_try();
s16 Angle_turn_step(s16 target, s16 current, s16 step);

typedef struct {
    u16 flags;
    s16 heading;
    s16 timer;
    s16 pad6;
    u32 distance;
    s32 hit;
    u8 pad10[0x24 - 0x10];
    s16 target[4];
} Walk_80108C68;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[3];
    u8 reach;
    u8 padE[6];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    s16 turn;
    u8 pad68[0xA7 - 0x68];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Walk_80108C68 walk;
} Actor_80108C68;

/* Mode 1: walks about, faster while the player is within 300, and heads home when farther than byte 0xD
   allows. Steps 2 and 3 pause; 10, 11 and 15 go home; 20 turns about. A hit goes to mode 6, being
   examined to mode 4.
   The countdown at the end of steps 3 and 15 is written twice for the match: the compiler folds the two
   copies into the later one. A shared copy or a third one in step 2 changes the bytes. */
void Actor62_play(Actor_80108C68 *actor) {
    Walk_80108C68 *walk = &actor->walk;
    s32 floor;
    s8 reach;
    s16 turn;

    if (actor->walk.hit & 0x20000000) {
        ((void (*)(s32))Sce_karma_add)(2);
        actor->routine = 6;
        actor->stage = 0;
        return;
    }
    if (((s32 (*)(void *))Actor62_talk_try)(actor) != 0) {
        actor->routine = 4;
        actor->stage = 0;
        return;
    }
    actor->walk.distance = ((u32 (*)(void *, void *))Obj_distance)(&Player_work, actor);
    switch (actor->stage) {
    case 0:
        walk->timer = rand() & 0xFF;
        actor->stage++;
    case 1:
        if ((u8)((s32 (*)(void *))Actor62_player_block_try)(actor) == 0) {
            break;
        }
        if (walk->distance < 0x12C) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
            }
        } else {
            actor->speed = 0x40;
            if (actor->action != 1) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
            }
        }
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        floor = ((s32 (*)(void *))Obj_map_collide)(actor);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, floor);
        reach = actor->reach;
        if (reach != 0 && reach < ((s32 (*)(void *, void *))Vec_distance)(actor->pos, walk->target) >> 7) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
            }
            walk->timer = (s8)actor->reach << 2;
            actor->stage = 0xA;
            break;
        }
        ((void (*)(void *, s32))Actor62_turn_rate_set)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))Actor62_wall_turn_try)(actor, floor);
        if (actor->rise != 0) {
            break;
        }
        if (walk->timer == 0) {
            actor->stage++;
            walk->timer = (rand() & 0x1F) + 1;
        } else {
            walk->timer--;
        }
        break;
    case 2:
        if (actor->animEnd < 0) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->speed = 0;
            actor->rise = 0;
            actor->stage++;
        }
    case 3:
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 10:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor->pos, walk->target, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage++;
        }
        break;
    case 11:
        if ((u8)((s32 (*)(void *))Actor62_player_block_try)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, ((s32 (*)(void *))Obj_map_collide)(actor));
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 20:
        turn = ((s16 (*)(s16, s16, s16))Angle_turn_step)(walk->heading, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage = 1;
        }
        break;
    }
}

/* Mode 3: waits for the player to come within 300, plays animation 4, then goes to mode 1. */
void Actor62_wait_near(UpdateActor *actor) {
    u32 distance;
    s32 step;

    distance = Obj_distance(&Player_work, actor);
    step = actor->step;
    M2C_FIELD(actor, u32 *, 0x350) = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            Obj_anim_set(actor, 4, 0);
            actor->padA[1] = 0;
            actor->step += 1;
            return;
        }
        return;
    case 1:
        if (actor->seqCode < 0) {
            Obj_anim_set(actor, 0, 0);
            actor->routine = 1;
            actor->step = 0;
            actor->padA[1] = 0;
        }
        break;
    }
}

void Obj_anim_set(void *, s32, s32);
extern u16 Game_stage_no;
void Sce_flag_on();
void Actor_free();
extern struct PL_WORK2 Player_work;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA;
    u8 count;
    s8 message;
    u8 padD[0x56 - 0xD];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
} Actor_80109074;

typedef struct {
    u8 flags;
    u8 pad1[0xBC];
    u8 hold;
} Player_80109074;

/* Mode 4, talk: shows the message numbered by byte 0xC, waits for it to close, then ends the
 * camera shot and gives the player control back before going to play. In stage 0x12, message 0,
 * when the low byte of Moji_flag is then 0, it takes steps 20 to 22 instead: the actor is hidden,
 * story flag 0x238 is set and the actor is freed. */
void Actor62_talk(Actor_80109074 *actor) {
    s16 turn = 0;
    Player_80109074 *player = (Player_80109074 *)&Player_work;

    switch (actor->step) {
    case 0:
        if (actor->action != 3) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->count = 0;
            actor->step++;
        }
    case 1:
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, actor->message);
            actor->step++;
        }
        break;
    case 2:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            break;
        }
        if (*(s8 *)&Game_stage_no == 0x12 && actor->message == 0 && !(*(s32 *)&Moji_flag & 0xFF)) {
            actor->step = 0x14;
        } else {
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            player->flags |= 2;
            if (actor->action != 3) {
                actor->state = 1;
                actor->step = 0;
            }
        }
        break;
    case 20:
        actor->flags &= ~2;
        actor->step++;
        break;
    case 3:
    case 21:
        ((void (*)(void))Camera_shot_end)();
        actor->step++;
        break;
    case 22:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            ((void (*)(s32))Sce_flag_on)(0x238);
            player->flags |= 2;
            ((void (*)(void *))Actor_free)(actor);
        }
        break;
    }
}

/* Mode 5: goes straight back to play (mode 1, action 0). What sets mode 5 is unknown. */
void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

extern u16 Player_heading;
void Vec_map_reflect();

typedef struct { s16 x, y, z, pad; } Vec16_8010F248;
typedef struct { s32 x, y, z, pad; } Vec32_8010F248;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    s16 drag, x1E, x20;
    u8 pad22[2];
    Vec16_8010F248 start;
} Work_8010F248;

typedef struct {
    u8 pad0[8];
    u8 state, routine, padA, xB;
    u8 padC[8];
    Vec16_8010F248 pos;
    Vec32_8010F248 fixed;
    Vec16_8010F248 prevPos;
    Vec32_8010F248 prevFixed;
    s16 speed, rise, x48;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F248 work;
} Actor_8010F248;

#define SET_ACTION_8010F248(a, n, f) ((void (*)(void *, s32, s32))Obj_anim_set)(a, n, f)

/* Mode 6, hurt: slides along the player's heading at speed 0x200, slowing by 0x18 each frame and
 * bouncing off walls, until the animation ends; then back to play. It is put back where it was
 * last frame when more than 0x1000 from its start point, and does not move at all while bit 25 of
 * the hit word is set. */
void Actor62_hurt(Actor_8010F248 *actor) {
    Work_8010F248 *work = &actor->work;
    s32 hit;
    s16 speed, drag;

    switch (actor->routine) {
    case 0:
        actor->rise = 0x200;
        actor->speed = 0x200;
        actor->work.drag = 0x18;
        actor->work.x20 = 0;
        actor->work.x1E = 0;
        actor->angle = *(s16 *)&Player_heading;
        SET_ACTION_8010F248(actor, 4, 0);
        actor->xB = 0;
        actor->routine++;
    case 1:
        if (work->flags & 0x2000000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            if (actor->action != 0) {
                SET_ACTION_8010F248(actor, 0, 0);
                actor->xB = 0;
            }
            break;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))Vec_map_reflect)(&actor->speed, hit);
        }
        speed = actor->speed;
        drag = work->drag;
        if (__builtin_abs(speed) <= __builtin_abs(drag)) {
            work->drag = 0;
            actor->speed = 0;
        } else if (speed < 0) {
            actor->speed = speed + drag;
        } else {
            actor->speed = speed - drag;
        }
        if (((s32 (*)(void *, void *))Vec_distance)(&actor->pos, &work->start) > 0x1000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        ((void (*)(void *, s32))Actor62_fall_move)(actor, hit);
        if (actor->animEnd < 0) {
            SET_ACTION_8010F248(actor, 0, 0);
            actor->x48 = 0;
            actor->rise = 0;
            actor->speed = 0;
            actor->state = 1;
            actor->routine = 0;
            actor->xB = 0;
        }
        break;
    }
}
#undef SET_ACTION_8010F248

extern s16 Screen_fade_state;
extern s8 Talk_work;
s32 Pl_control_take_try();
void Pl_control_return();
s32 Talk_start();

typedef struct { s16 x, y, z, pad; } Vec16_80109488;
typedef struct { s32 x, y, z, pad; } Vec32_80109488;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[2];
    s32 xC;
    u8 pad10[4];
    Vec16_80109488 pos;
    Vec32_80109488 fixed;
    u8 pad2C[0x448 - 0x2C];
    u8 x448;
} Player_80109488;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x24 - 6];
    Vec16_80109488 start;
} State_80109488;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[0xA];
    Vec16_80109488 pos;
    Vec32_80109488 fixed;
    Vec16_80109488 prevPos;
    Vec32_80109488 prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x348 - 0x58];
    State_80109488 work;
} Actor_80109488;

/* Mode 7: takes control of the player, shows message 5 after the screen fade, starts above the player and
   runs off; when the message has ended gives control back and sets story flag 0x239. */
void Actor62_run_off(Actor_80109488 *actor) {
    State_80109488 *work = &actor->work;
    Player_80109488 *player = (Player_80109488 *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player->state = 3;
            player->routine = 0;
            player->xC = 0;
            actor->routine++;
        }
        break;
    case 1:
        player->x448 = 0x30;
        actor->routine++;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 5);
            actor->speed = 0x200;
            actor->angle = 0xA8C;
            actor->flags |= 2;
            work->timer = 0xB4;
            actor->pos = player->pos;
            actor->prevPos = actor->pos;
            work->start = actor->prevPos;
            actor->fixed = player->fixed;
            actor->prevFixed = actor->fixed;
            actor->pos.y -= 0x32;
            actor->routine++;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            actor->routine++;
        }
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, ((s32 (*)(void *))Obj_map_collide)(actor));
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(void *))Pl_control_return)(player);
            player->flags |= 2;
            ((void (*)(s32))Sce_flag_on)(0x239);
            actor->state = 1;
            actor->routine = 0;
        }
        break;
    }
}

/* Updates the turn added to the heading each walking frame: random when the map test hit nothing,
 * +0x10 for hit bits 0x500, reversed for 0xA00, else unchanged. */
void Actor62_turn_rate_set(u8 *actor, s32 flags) {
    s32 rate = M2C_FIELD(actor, u16 *, 0x66);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        if (flags & 0x500) {
            rate = 0x10;
        }
        if (flags & 0xA00) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(actor, s16 *, 0x66) = rate;
}

extern s32 Player_examine_obj;
extern s32 Camera_pitch;
extern u8 Player_status_flag;
s32 Vec_heading(void *, void *);
void Camera_shot_start(void *, s32, s32, s32);
typedef struct { s32 x, y, z; } LookTarget_80109748;
extern LookTarget_80109748 Actor62_look_point;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_80109748;

/* If the player examined this actor: takes control from the player, points a camera shot at the actor's
 * head from the player's side and returns 1. */
s32 Actor62_talk_try(u8 *actor) {
    u8 *examined = (u8 *)Player_examine_obj;
    PlayerHead_80109748 *player = (PlayerHead_80109748 *)&Player_work;

    if (examined == actor) {
        ((struct { s32 p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_80109748 *)&Player_work)->state |= 0x40;
        Actor62_look_point.x = *(s16 *)(examined + 0x180);
        Actor62_look_point.y = *(s16 *)(examined + 0x182) - 0x20;
        Actor62_look_point.z = *(s16 *)(examined + 0x184);
        Camera_shot_start((void *)&Actor62_look_point, 0x100, Vec_heading((void *)((u8 *)player + 0x14), (void *)(examined + 0x14)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Lets the actor fall: adds 4 to the fall speed and moves it down, stopping at the floor. Map hit
 * bit 0x1000 puts it on the floor at once. */
void Actor62_fall_move(u8 *actor, s32 hit) {
    s32 floor = Obj_ground_height_get(actor);
    s32 speed, y;

    if (!(hit & 0x1000)) {
        speed = *(u16 *)(actor + 0x46) + 4;
        y = *(u16 *)(actor + 0x16) + speed;
        *(s16 *)(actor + 0x16) = y;
        *(s16 *)(actor + 0x46) = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    *(s16 *)(actor + 0x16) = floor;
    *(s16 *)(actor + 0x46) = 0;
done:
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

/* While the walk keeps hitting the map, counts those frames; past 60 it sets the target heading to
 * about the opposite one and sends the actor to step 20 to turn there. The count is not cleared by
 * frames without a hit. */
void Actor62_wall_turn_try(BOSS_WORK *actor, s32 hit) {
    if (hit) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            actor->step = 0x14;
        }
    }
}

#include "stage_npc_actor.h"

extern struct PL_WORK2 Player_work;
void Obj_anim_set(void *, s32, s32);
s32 Obj_aim_bearing_flags(void *, void *, s16 *, u8 *);
extern ActorVector Player_aim_point;

/* Returns 0 while the actor is held because the player is within 100 and not behind it: puts it back where it
   was last frame and after 61 frames sends it to step 0x14 to turn about. Else returns 1. */
s32 Actor62_player_block_try(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 held;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        Player_aim_point = *(ActorVector *)&Player_pos;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(Obj_aim_bearing_flags(actor, &Player_work, probe, hit) & 0x10)) {
            /* The player is not behind: go back to last frame's position, kept at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                Obj_anim_set(actor, 0, 0);
                actor->xB = 0;
            } else {
                held = actor->xB + 1;
                actor->xB = held;
                if (held >= 61) {
                    Obj_anim_set(actor, 1, 0);
                    actor->step = 0x14;
                    *(s16 *)((u8 *)actor + 0x34A) = ((u16)actor->rot.y + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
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

extern Kind_80109AA8 D_80114748[];
#define KINDS_80109AA8 D_80114748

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

extern ShotKind_8011B998 D_8011474C[];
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

#define KIND_8011B998 D_8011474C[shot->opts]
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
void func_8010A324(EVE_WORK *work) {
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
void func_8010A380(void) {
    Shot00_blast_spawn();
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_8010A3A0(void) {
    Shot00_blast_spawn();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_80114767[];
extern u8 D_80114769[];
/* Adds the shot's hit sphere for this frame, with the radius and attack of its
   variant's record, then clears the shot's hit word. */
void Shot00_hit_add(u8 *shot) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        shot + 0x14, D_80114767[shot[3] * 0x2C], 0, 0x8000, shot[1], shot + 0xC4,
        D_80114769[shot[3] * 0x2C] | 0x040A0000, 0, 0x80);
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

void Shadow_queue_pos(void *, s32, s32, s32);
void Map_break_hit(s32, s32);
extern u8 D_801148A9[], D_801148B5[];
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
            M2C_FIELD(actor, u8 *, 0x97) = D_801148A9[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv2_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801148B5[frame * 2];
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

EFFECT_REQ *Effect_alloc(void);
void Shot_free(void *work);
void Shot01_blast_set(WORK *work, EFFECT_REQ *spawned);
void Shot01_puff_set(WORK *work, EFFECT_REQ *spawned);

/* Leaves a blast (bit 0 of byte 0xF set) or else a puff, then frees the shot. */
void Shot01_free(u8 *shot) {
    EFFECT_REQ *effect = Effect_alloc();

    if (effect != 0) {
        if (shot[0xF] & 1) {
            Shot01_blast_set((WORK *)shot, effect);
        } else {
            Shot01_puff_set((WORK *)shot, effect);
        }
    }
    shot[0] = 0;
    Shot_free(shot);
}

/* Sets an allocated effect up as a blast (kind 0x80, variant 0x42) at the shot. */
void Shot01_blast_set(WORK *shot, EFFECT_REQ *effect) {
    effect->x0 = 7;
    effect->x2 = 0x80;
    effect->x3 = 0x42;
    effect->pos = shot->pos;
}

/* Sets an allocated effect up as a puff (kind 0x83) at the shot's x and z and height -1. */
void Shot01_puff_set(WORK *shot, EFFECT_REQ *effect) {
    effect->x0 = 3;
    effect->x2 = 0x83;
    effect->x3 = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    effect->x1C = shot->pos.x;
    effect->x1E = -1;
    effect->x20 = shot->pos.z;
}

extern void (*Shot2D_mode_tbl[])(UpdateActor *);

/* Entry of shot kind 0x2D: keeps last frame's position and angles, then runs the routine for its mode. */
void Shot2D_main(UpdateActor *shot) {
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->prevRot = shot->rot;
    Shot2D_mode_tbl[shot->routine](shot);
}

void RotMatrix();
void ScaleMatrix();

/* Mode 0: clears its motion, builds its matrix at one eighth scale with a neutral colour, sets the model
 * and goes to mode 1. */
void Shot2D_init(void *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_8010ACA4;
    u8 *shot = arg;
    u8 *matrix = shot + 0x8C;
    s32 scale[4];

    *(s16 *)(shot + 0x54) = 0;
    *(s16 *)(shot + 0x58) = 0;
    *(s16 *)(shot + 0x48) = 0;
    *(s16 *)(shot + 0x46) = 0;
    *(s16 *)(shot + 0x44) = 0;
    *(s16 *)(shot + 0x64) = 0x40;
    *(s32 *)(shot + 0x78) = 0;
    shot[0] |= 6;
    *(Vec_8010ACA4 *)(shot + 0xAC) = *(Vec_8010ACA4 *)(shot + 0x14);
    ((void (*)(void *, void *))RotMatrix)(shot + 0x54, matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ((void (*)(void *, void *))ScaleMatrix)(matrix, scale);
    *(s32 *)(shot + 0xB4) = 0x808080;
    ((void (*)(void *, void *))Obj_model_set)(shot, shot + 3);
    shot[8] = 1;
    shot[9] = 0;
    shot[0xA] = 0;
    shot[0xB] = 0;
}

#include "stage_glow_8010ad74.h"
/* Mode 1: spawns its effect when due, rebuilds its scaled matrix, queues itself for the test against
 * solid objects and adds a hit sphere of radius 0x80 a little above it. */
void Shot2D_play(void *arg) {
    void Shot2D_effect_spawn();
    s32 RotMatrixYXZ();
    s32 rsin();
    s32 rcos();
    void ScaleMatrix();
    void Hit_sphere_add();
    void Obj_solid_add();
    u8 *shot = arg;
    Vec16_8010AD74 at;
    Vec32_8010AD74 scale;
    s16 heading;
    u8 *matrix;

    ((void (*)(void *))Shot2D_effect_spawn)(shot);
    *(Vec16_8010AD74 *)(shot + 0xAC) = *(Vec16_8010AD74 *)(shot + 0x14);
    matrix = shot + 0x8C;
    ((void (*)(void *, void *))RotMatrixYXZ)(shot + 0x54, matrix);
    scale.z = scale.y = scale.x = 0x200;
    ((void (*)(void *, void *))ScaleMatrix)(matrix, &scale);
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(shot, 1, -1, 0);
    heading = *(u16 *)(shot + 0x56);
    at = *(Vec16_8010AD74 *)(shot + 0x14);
    at.y -= 0x50;
    at.x += (((s32 (*)(s32))rsin)(heading) * 0) >> 12;
    at.z += (((s32 (*)(s32))rcos)(heading) * 0) >> 12;
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
        &at, 0x80, 0, 0x8000, shot[1], shot + 0xBC, 0x08880000, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
}

#define actor ((u8 *)arg0)
/* Counts down byte 0xC; at zero spawns effect kind 0xB variant 3 above and beside the shot and
 * reloads the count with 8. */
void Shot2D_effect_spawn(void *arg0) {
    u8 *effect;

    if (*(s8 *)(actor + 0xC) == 0) {
        effect = (u8 *)Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0xB;
            effect[3] = 3;
            effect[0xC] = 0;
            effect[0xD] = 0;
            effect[0xE] = 0x14;
            effect[0xF] = 8;
            *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14);
            *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) - 0x50;
            *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) - 0x28;
            effect[9] = 4;
            actor[0xC] = 8;
        }
    } else {
        --*(s8 *)(actor + 0xC);
    }
}
#undef actor

M2C_UNK Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(void *shot) {
    Shot2E_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    Obj_mover_add(shot);
}

s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
extern u8 Shot2E_body_box[];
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

/* Mode 0. With bit 0x40 of the variant clear the shot is the player's (aiming pitch; faster from
 * weapon 2's repeat level 3; spread by its special level), else it keeps its own pitch, has a set
 * spread and starts 1.75 frames ahead. Sets the box and the life from the distance level, then the
 * first effect and attack and sound 0x120.
 * The `case 2` beside `default` and the order of the first five statements and of the three stores
 * into `dir` are there for the match. */
void Shot2E_init(Shot_80126990 *shot) {
    Vec16_80126990 rot;
    Vec32_80126990 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = Shot2E_body_box;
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
    Shot2E_effect_spawn(shot, 0);
    Shot2E_hit_add(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

s32 Shot_hit_check(void *, s32);
s32 Shot2E_hit_add(void *);
void Shot2E_effect_spawn(void *arg, s32 variant);

/* Mode 1: frees the shot with an effect on a hit or a touch with a solid object. Else counts down the
 * life at 0xB (freed without effect at 0), moves and adds its attack. Variant bit 0x40 means it is
 * from the shot pool and not the player's. */
void Shot2E_play(u8 *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    M2C_FIELD(shot, ActorFixed *, 0x34) = M2C_FIELD(shot, ActorFixed *, 0x1C);
    M2C_FIELD(shot, ActorVector *, 0x2C) = M2C_FIELD(shot, ActorVector *, 0x14);
    life = shot[0xB];
    shot[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(shot, s32 *, 0x1C) += M2C_FIELD(shot, s16 *, 0x44) << 8;
        M2C_FIELD(shot, s32 *, 0x20) += M2C_FIELD(shot, s16 *, 0x46) << 8;
        M2C_FIELD(shot, s32 *, 0x24) += M2C_FIELD(shot, s16 *, 0x48) << 8;
        M2C_FIELD(shot, u16 *, 0xAC) = M2C_FIELD(shot, u16 *, 0x14) = M2C_FIELD(shot, u16 *, 0x1E);
        M2C_FIELD(shot, u16 *, 0xAE) = M2C_FIELD(shot, u16 *, 0x16) = M2C_FIELD(shot, u16 *, 0x22);
        M2C_FIELD(shot, u16 *, 0xB0) = M2C_FIELD(shot, u16 *, 0x18) = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Adds the shot's attack for this frame: a capsule of radius 0x20 from the place to the point as far
 * ahead as the last place is behind, with weapon 2's attack
 * (0x1000 while player byte 0x171 is 0). Variant bit 0x40 uses its own value and
 * mask. */
s32 Shot2E_hit_add(void *arg) {
    Vec_80126F10 ahead;
    s32 attack = Weapon_attack_get(&Player_work, 2);

    ahead.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    ahead.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    ahead.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        attack = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        attack = 0x8000005;
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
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

/* Makes effect 0x85 at the shot with its speed and a side angle (heading plus or minus a quarter turn,
 * or none) chosen by the variant. `variant` passed in is 0 at firing and 1 at a hit. */
void Shot2E_effect_spawn(void *arg, s32 variant) {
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

/* Full height: when the player is on the same map cell value as this object and story flag 0x7B1 is
   set, starts the 24 frames of shrinking (mode 2). */
void Small_obj0B_play(void *obj) {
    s32 cell;

    cell = Map_cell_get(obj + 0x38);
    if ((cell == Map_cell_get(Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(obj, s8 *, 0xB) = 0x18;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
}

extern u8 D_80114904[4][4];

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
            face[1] += D_80114904[i][0];
            face[3] += D_80114904[i][1];
            face[5] += D_80114904[i][2];
            face[7] += D_80114904[i][3];
        }
    } else {
        obj[8]++;
    }
}

/* Shrunk away: once the player is on the same map cell value and story flag 0x7B1 is clear, goes
   to mode 4 to grow back. */
void Small_obj0B_hidden(ENEMY_WORK *obj) {
    if (Map_cell_get(obj->name) == Map_cell_get(Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            obj->routine++;
            obj->step = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80114904[][4];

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

            face->u0 -= D_80114904[i][0];
            face->v0 -= D_80114904[i][1];
            face->u1 -= D_80114904[i][2];
            face->v1 -= D_80114904[i][3];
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
extern u8 D_80114930[];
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
    *(u8 **) (machine + 0x10) = D_80114930;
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
    D_80114920[obj[0x9]](obj);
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

RODATA_FILE(01);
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
extern Offset_801283B0 D_8011493C[];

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
        effect->x = machine->pos.x + D_8011493C[machine->facing & 3].x;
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
void func_8010CE48(u8 *obj) {
    D_80114964[obj[0x9]](obj);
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
void Obj_model_set(s32, s32);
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
s32 Talk_start(void *, s32, s32, s32);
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

extern s32 (*Small_obj28_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj28_main(void *bomb) {
    Small_obj28_mode_tbl[M2C_FIELD(bomb, u8 *, 8)]();
    M2C_FIELD(bomb, s32 *, 0x48) = 0;
}

#include "stage_area_sprite.h"
extern u8 D_801149B4[];
extern AreaSpriteImage Small_obj28_image_tbl[];
extern AreaSpriteSize Small_obj28_size_tbl[];

/* Init of small object 0x28. Variant 0 gets a model; the others a sprite whose picture is looked
 * up by stage number (freed if the stage has none) and whose size by variant. */
void Small_obj28_init(u8 *obj) {
    s32 scale[4];
    u8 i;

    obj[0] |= 2;
    if (obj[3] == 0) {
        obj[0] |= 4;
        Obj_model_set((s32)obj, (s32)(obj + 3));
        *(s32 *)(obj + 0x18) = 0x1000;
        *(s32 *)(obj + 0x20) = 0x1000;
        *(s32 *)(obj + 0x28) = 0x1000;
        *(s32 *)(obj + 0x1C) = 0;
        *(s32 *)(obj + 0x24) = 0;
        *(s32 *)(obj + 0x2C) = 0;
        *(s32 *)(obj + 0x30) = 0;
        *(s32 *)(obj + 0x34) = 0;
        scale[0] = scale[1] = scale[2] = 0x300;
        ScaleMatrix(obj + 0x18, scale);
        func_8007BAC8(0x400, obj + 0x18);
        *(s32 *)(obj + 0x40) = 0x808080;
    } else {
        for (i = 0; Small_obj28_image_tbl[i].area != *(s8 *)&Game_stage_no; i++) {
            if (Small_obj28_image_tbl[i].area < 0) {
                Small_obj_free(obj);
                return;
            }
        }
        obj[0] |= 0x28;
        obj[0x22] = Small_obj28_size_tbl[obj[3]].width;
        obj[0x23] = Small_obj28_size_tbl[obj[3]].height;
        *(s16 *)(obj + 0x24) = Small_obj28_size_tbl[obj[3]].offsetY;
        *(s16 *)(obj + 0x26) = Small_obj28_size_tbl[obj[3]].offsetX;
        *(s32 *)(obj + 0x18) = 0x808080;
        *(s16 *)(obj + 0x1C) = *(u16 *)(obj + 0x38);
        *(s16 *)(obj + 0x1E) = *(u16 *)(obj + 0x3A);
        *(s16 *)(obj + 0x20) = *(u16 *)(obj + 0x3C);
        if (obj[3] != 3) {
            *(s32 *)(obj + 0x14) = (((Small_obj28_image_tbl[i].clutY << 6) | (Small_obj28_image_tbl[i].clutX / 16)) << 16)
                | ((Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row);
        } else {
            *(s32 *)(obj + 0x14) = (Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row | 0x3EC00000;
            *(u16 *)(obj + 0x1E) -= *(u16 *)(obj + 0x24);
        }
    }
    *(u8 **)(obj + 0x10) = D_801149B4;
    *(s32 *)(obj + 0x48) = 0;
    *(s32 *)(obj + 0x4C) = 0;
    obj[8]++;
}

#include "stage_effect_pos.h"
void Small_obj28_anim_set(void *arg0);

/* Play of small object 0x28: examining it starts mode 2. Animates the sprite (not variant 0 or 3)
 * and adds its hit sphere every frame. */
void Small_obj28_play(u8 *obj) {
    EffectPos pos;

    if ((u8 *)Player_examine_obj == obj) {
        obj[8]++;
    }
    if (obj[3] == 0) {
        pos = *(EffectPos *)(obj + 0x38);
    } else {
        pos.x = *(u16 *)(obj + 0x1C);
        pos.y = *(u16 *)(obj + 0x1E);
        pos.z = *(u16 *)(obj + 0x20);
        pos.pad = 0;
        if (obj[3] != 3) {
            Small_obj28_anim_set(obj);
        }
    }
    Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj[1], obj + 0x48, 0x4000000, 0, 0x80);
}

RODATA_FILE(02);
void ScaleMatrix();

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[5];
    u8 step, count;
    u8 padB[0xD];
    s32 matrix[8];
    s16 x, y, z;
} Actor_8010DFB8;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA[2];
    s32 mode;
    u8 pad10[4];
    s16 x, y, z;
    u8 pad1A[0xA7 - 0x1A];
    s8 frame;
    u8 padA8[0x184 - 0xA8];
    s32 held;
    u8 pad188[0x448 - 0x188];
    u8 action;
} Player_8010DFB8;

/* Picking up a story item: takes hold of the player, plays the raise and the message (variant 0
 * shows its model turning above the player), then sets the item's story flag, lets the player go
 * and frees the object. */
void Small_obj28_item_get(void *arg) {
    s32 scale[4];
    Actor_8010DFB8 *actor = arg;
    Player_8010DFB8 *player = (Player_8010DFB8 *)&Player_work;
    extern s32 Small_obj28_message_tbl[];
    extern s32 Small_obj28_flag_tbl[];

    switch (actor->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->state = 3;
            player->step = 0;
            player->mode = 0;
            actor->step++;
        }
        break;
    case 1:
        player->action = 0x34;
        actor->count = 0;
        actor->step++;
        break;
    case 2:
        if (actor->count > 0x10) {
            actor->count = 0;
            actor->flags &= ~2;
            actor->step++;
        } else {
            actor->count++;
        }
        break;
    case 3:
        if (player->frame < 0) {
            ((void (*)(s32, s32, s32, s32))Text_found_start)(2, 0, Small_obj28_message_tbl[actor->kind], 0);
            if (actor->kind == 0) {
                actor->flags |= 2;
                actor->x = player->x;
                actor->y = player->y - 0xC8;
                actor->z = player->z;
            }
            actor->step++;
        }
        break;
    case 4:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            if (actor->kind == 0) {
                actor->matrix[0] = 0x1000;
                actor->matrix[1] = 0;
                actor->matrix[2] = 0x1000;
                actor->matrix[3] = 0;
                actor->matrix[4] = 0x1000;
                actor->matrix[5] = 0;
                actor->matrix[6] = 0;
                actor->matrix[7] = 0;
                scale[0] = scale[1] = scale[2] = 0x400;
                ((void (*)(void *, s32 *))ScaleMatrix)(actor->matrix, scale);
                ((void (*)(s32, void *))func_8007BE08)(0, actor->matrix);
                ((void (*)(s32, void *))RotMatrixY)(actor->count << 4, actor->matrix);
                ((void (*)(s32, void *))func_8007BAC8)(0, actor->matrix);
            }
            actor->count += 10;
        } else {
            if (actor->kind == 0) {
                player->action = 0x35;
                actor->step++;
            } else {
                actor->step = 10;
            }
            actor->flags &= ~2;
        }
        break;
    case 5:
        if (player->frame < 0) {
            actor->step = 10;
        }
        break;
    case 10:
        ((void (*)(s32))Sce_flag_on)(Small_obj28_flag_tbl[actor->kind]);
        ((void (*)(void *))Pl_control_return)(player);
        player->held = 0;
        player->flags |= 2;
        ((void (*)(void *))Small_obj_free)(actor);
        break;
    }
}

/* Sets byte 0x22 of the sprite from the frame counter, stepping through four values 0x20 apart. */
void Small_obj28_anim_set(void *obj) {
    M2C_FIELD(obj, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

extern void (*D_80114A70[])();
extern void (*D_80114A60[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80114A60[work[3]];
    } else {
        handler = D_80114A70[work[3]];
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

void Effect_free();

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

void Effect_free(void *work);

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

