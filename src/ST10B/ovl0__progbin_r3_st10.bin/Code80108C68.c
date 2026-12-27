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
 * func_801059CC and no later than Actor62_play. */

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
extern s32  func_80048C60(void *);
extern u8   Player_pos[];

void Sce_karma_add();
s32 func_80109748();
u32 Obj_distance();
s32 func_801098FC();
void Obj_move_by_heading(void *, s16, s16, s16);
s32 func_8004B414();
void func_80109800();
s32 Vec_distance();
void func_801096CC();
void func_8010988C();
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

/* The walking-about routine of an enemy that patrols.
   A hit with bit 0x20000000 or a sighting ends it (routines 6 and 4).
   Stage 0 and 1: walk, faster when the player is nearer than 300, turning by
   `turn` each frame; when the home point is farther than `reach`, go to stage
   10. Every so often stop for a while (stages 2 and 3).
   Stage 10, 11, 15: turn to the home point, walk towards it for a time.
   Stage 20: turn to the heading kept in `walk`, then walk again.
   The countdown at the end of stages 3 and 15 is written out twice, as the
   original has it: the compiler folds the two copies into the later one,
   which is why the code of stage 3 sits after that of stage 15. One copy
   shared through a fall from 15 into 3 gives a different order of two
   instructions in stage 15, and a third copy in stage 2 moves `walk` to
   another register. */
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
    if (((s32 (*)(void *))func_80109748)(actor) != 0) {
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
        if ((u8)((s32 (*)(void *))func_801098FC)(actor) == 0) {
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
        floor = ((s32 (*)(void *))func_8004B414)(actor);
        ((void (*)(void *, s32))func_80109800)(actor, floor);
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
        ((void (*)(void *, s32))func_801096CC)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))func_8010988C)(actor, floor);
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
        if ((u8)((s32 (*)(void *))func_801098FC)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))func_80109800)(actor, ((s32 (*)(void *))func_8004B414)(actor));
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

void Actor62_mode3(UpdateActor *arg0) {
    u32 distance;
    s32 step;

    distance = Obj_distance(&Player_work, arg0);
    step = arg0->step;
    M2C_FIELD(arg0, u32 *, 0x350) = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            Obj_anim_set(arg0, 4, 0);
            arg0->padA[1] = 0;
            arg0->step += 1;
            return;
        }
        return;
    case 1:
        if (arg0->seqCode < 0) {
            Obj_anim_set(arg0, 0, 0);
            arg0->routine = 1;
            arg0->step = 0;
            arg0->padA[1] = 0;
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

/* Runs a talking character's conversation: stop the walk, open the message,
   wait for it to close, then give control back to the player. Step 20 is the
   ending used when the message asked for the special exit; it sets scenario
   flag 0x238 and removes the character. */
void Actor62_mode4(Actor_80109074 *actor) {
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

void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

extern u16 Player_heading;
void func_8004AC8C();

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

/* Thrown clear of the player: routine 0 sets the speeds, the drag and the
   player's heading, routine 1 slides it along that heading, slowing by the
   drag each frame, until its animation ends. It is put back where it was
   last frame if it has moved more than 0x1000 from its start, or while
   bit 25 of its flags is set. */
void Actor62_mode6(Actor_8010F248 *actor) {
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
        hit = ((s32 (*)(void *))func_8004B414)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))func_8004AC8C)(&actor->speed, hit);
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
        ((void (*)(void *, s32))func_80109800)(actor, hit);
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
s32 func_80042238();
void func_80042314();
s32 func_80063BC8();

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

/* The carried-off scene: something picks the player up and flies away.
   Routine 0 waits until the player can be taken and freezes them, 1 sets the
   player's animation, 2 waits for the message to close and then places this
   actor on the player, 3 counts 180 frames, and 3 and 4 fly it forward until
   the screen has faded, then release the player and set scene flag 0x239. */
void Actor62_mode7(Actor_80109488 *actor) {
    State_80109488 *work = &actor->work;
    Player_80109488 *player = (Player_80109488 *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player) != 0) {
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
            ((void (*)(void *, s32, s32, s32))func_80063BC8)(&actor->pos, 2, 0, 5);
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
        ((void (*)(void *, s32))func_80109800)(actor, ((s32 (*)(void *))func_8004B414)(actor));
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(void *))func_80042314)(player);
            player->flags |= 2;
            ((void (*)(s32))Sce_flag_on)(0x239);
            actor->state = 1;
            actor->routine = 0;
        }
        break;
    }
}

/* Pick the actor's turn rate: random when no flags are set, else by flag. */
void func_801096CC(u8 *work, s32 flags) {
    s32 rate = M2C_FIELD(work, u16 *, 0x66);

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
    M2C_FIELD(work, s16 *, 0x66) = rate;
}

extern s32 Player_examine_obj;
extern s32 Camera_pitch;
extern u8 Player_status_flag;
s32 Vec_heading(void *, void *);
void Camera_shot_start(void *, s32, s32, s32);
typedef struct { s32 x, y, z; } LookTarget_80109748;
extern LookTarget_80109748 D_80114AA4;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_80109748;

/* If this actor is waiting for the camera, aims the camera at its head. */
s32 func_80109748(u8 *actor) {
    u8 *target = (u8 *)Player_examine_obj;
    PlayerHead_80109748 *player = (PlayerHead_80109748 *)&Player_work;

    if (target == actor) {
        ((struct { s32 p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_80109748 *)&Player_work)->state |= 0x40;
        D_80114AA4.x = *(s16 *)(target + 0x180);
        D_80114AA4.y = *(s16 *)(target + 0x182) - 0x20;
        D_80114AA4.z = *(s16 *)(target + 0x184);
        Camera_shot_start((void *)&D_80114AA4, 0x100, Vec_heading((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

// Applies gravity and snaps the actor to the floor once it lands.
void func_80109800(u8 *actor, s32 flags) {
    s32 floor = func_80048E6C(actor);
    s32 speed, y;

    if (!(flags & 0x1000)) {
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

void func_8010988C(BOSS_WORK *work, s32 enable) {
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            work->step = 0x14;
        }
    }
}

#include "stage_npc_actor.h"

extern struct PL_WORK2 Player_work;
void Obj_anim_set(void *, s32, s32);
s32 Obj_aim_bearing_flags(void *, void *, s16 *, u8 *);
extern ActorVector Player_aim_point;

/* Steps toward the player while the chase timer is under 100. Returns 1 when
 * the timer is up or the step was blocked, 0 otherwise. A step that leaves it
 * standing 61 frames in a row turns it around and moves it to step 0x14. */
s32 func_801098FC(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 idle;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        Player_aim_point = *(ActorVector *)&Player_pos;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(Obj_aim_bearing_flags(actor, &Player_work, probe, hit) & 0x10)) {
            /* Not blocked: go back to the position saved at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                Obj_anim_set(actor, 0, 0);
                actor->xB = 0;
            } else {
                idle = actor->xB + 1;
                actor->xB = idle;
                if (idle >= 61) {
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

void Shot00_main(u8 *work) {
    Shot00_mode_tbl[work[0x8]](work);
}

extern u8 D_8011487C[];
void ApplyMatrix();
s32 VectorNormal();
void Obj_model_set();
void func_8010A3C0();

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

/* Sets a shot up when it is fired. Its heading is the forward axis of its
   own matrix, made unit length; the speed and the sideways push come from
   the record for its kind, and so do its hit box, its life and which flight
   routine it starts with. Every remembered position starts where it is.
   One variable holds first the speed and then the push: the original keeps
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
    ((void (*)(void *))func_8010A3C0)(shot);
    ((void (**)(void *))&D_8011487C)[KINDS_80109AA8[shot->kind].routine](shot);
}
#undef KINDS_80109AA8

void func_8010A3C0(u8 *actor);
void func_8010A584(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void func_8010A468(void *);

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
extern void (*D_80114884[])(void *);
extern void (*D_8011488C[])(void *);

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
   If it has hit something it bursts; a hit of the kind 0x7FFF bursts it only
   when one of the kind's bits is set. (That burst has no return in the
   original, so the frame goes on.) Otherwise, until its time runs out, it
   turns its aim a step towards the target, takes its speed along the aim,
   speeds up to the kind's top speed and moves; its last four positions are
   kept for the trail. Then the routine of its kind runs.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The burst is written out at each of its three places, as the original has
   it; the compiler folds the two that end in return into one. */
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
                D_8011488C[KIND_8011B998.handler](shot);
                Shot_free((s32)shot);
            }
        } else {
            D_8011488C[KIND_8011B998.handler](shot);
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
        func_8010A468(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        D_8011488C[KIND_8011B998.handler](shot);
        Shot_free((s32)shot);
        return;
    }
    func_8010A3C0((u8 *)shot);
    func_8010A584((u8 *)shot);
    D_80114884[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

void Shot00_mode2(EVE_WORK *evp) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A2D0(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A2F4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

void func_8010A324(EVE_WORK *evp) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A32C(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

void func_8010A518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A380(void) {
    func_8010A518();
}

void func_8010A518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A3A0(void) {
    func_8010A518();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_80114767[];
extern u8 D_80114769[];
/* Test this part's hit box using its table entry. */
void func_8010A3C0(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        actor + 0x14, D_80114767[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_80114769[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the model along its velocity and rebuilds its matrix. */
void func_8010A468(void *arg) {
    u8 *work = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = *(s16 *)(work + 0x44);
    dz = *(s16 *)(work + 0x48);
    rot[0] = ratan2(*(s16 *)(work + 0x46), SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, work + 0x8C);
    ScaleMatrix(work + 0x8C, scale);
}

/* Spawns a child effect at the actor's position. */
void func_8010A518(actor)
    u8 *actor;
{
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x3A) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x3C) = *(u16 *)(actor + 0x18);
    }
}

extern u8 D_80114894[][2];
s32 *Sprite_queue_alloc();

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_8010A584(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_80114894[i][0];
        v = D_80114894[i][1];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(work + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(work + i * 8, s32 *, 0xD8);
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

void Shot01_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Shot01_mode_tbl[actor[8]](actor);
}

extern u8 D_801148A8[], D_801148B4[];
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
            hazard->u = D_801148A8[0];
            hazard->v = D_801148A8[1];
        } else {
            hazard->u = D_801148B4[0];
            hazard->v = D_801148B4[1];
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
extern u8 D_801148A9[], D_801148B5[];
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
            M2C_FIELD(actor, u8 *, 0x96) = D_801148A8[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_801148A9[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_801148B4[frame * 2];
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
        hit = func_80049C24(actor);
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
void func_8010AB98(WORK *work, EFFECT_REQ *spawned);
void func_8010ABD8(WORK *work, EFFECT_REQ *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void Shot01_free(u8 *work) {
    EFFECT_REQ *spawned = Effect_alloc();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010AB98((WORK *)work, spawned);
        } else {
            func_8010ABD8((WORK *)work, spawned);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

void func_8010AB98(WORK *work, EFFECT_REQ *req) {
    req->x0 = 7;
    req->x2 = 0x80;
    req->x3 = 0x42;
    req->pos = work->pos;
}

void func_8010ABD8(WORK *work, EFFECT_REQ *req) {
    req->x0 = 3;
    req->x2 = 0x83;
    req->x3 = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    req->x1C = work->pos.x;
    req->x1E = -1;
    req->x20 = work->pos.z;
}

extern void (*Shot2D_mode_tbl[])(UpdateActor *);

/* Saves last frame's position, then runs the actor's current routine. */
void Shot2D_main(UpdateActor *actor) {
    actor->prevFixed = actor->fixed;
    actor->prevPos = actor->pos;
    actor->prevRot = actor->rot;
    Shot2D_mode_tbl[actor->routine](actor);
}

void RotMatrix();
void ScaleMatrix();

/* Sets up a flat effect: clears its motion, builds a matrix at one eighth
 * scale and gives it a neutral colour. */
void Shot2D_init(void *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_8010ACA4;
    u8 *actor = arg;
    u8 *matrix = actor + 0x8C;
    s32 scale[4];

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    *(s32 *)(actor + 0x78) = 0;
    actor[0] |= 6;
    *(Vec_8010ACA4 *)(actor + 0xAC) = *(Vec_8010ACA4 *)(actor + 0x14);
    ((void (*)(void *, void *))RotMatrix)(actor + 0x54, matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ((void (*)(void *, void *))ScaleMatrix)(matrix, scale);
    *(s32 *)(actor + 0xB4) = 0x808080;
    ((void (*)(void *, void *))Obj_model_set)(actor, actor + 3);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

#include "stage_glow_8010ad74.h"
/* Rebuilds the part's scaled matrix and draws its glow a little above its position. */
void Shot2D_play(void *arg) {
    void func_8010AE98();
    s32 RotMatrixYXZ();
    s32 rsin();
    s32 rcos();
    void ScaleMatrix();
    void Hit_sphere_add();
    void func_80051B68();
    u8 *actor = arg;
    Vec16_8010AD74 at;
    Vec32_8010AD74 scale;
    s16 heading;
    u8 *matrix;

    ((void (*)(void *))func_8010AE98)(actor);
    *(Vec16_8010AD74 *)(actor + 0xAC) = *(Vec16_8010AD74 *)(actor + 0x14);
    matrix = actor + 0x8C;
    ((void (*)(void *, void *))RotMatrixYXZ)(actor + 0x54, matrix);
    scale.z = scale.y = scale.x = 0x200;
    ((void (*)(void *, void *))ScaleMatrix)(matrix, &scale);
    ((void (*)(void *, s32, s32, s32))func_80051B68)(actor, 1, -1, 0);
    heading = *(u16 *)(actor + 0x56);
    at = *(Vec16_8010AD74 *)(actor + 0x14);
    at.y -= 0x50;
    at.x += (((s32 (*)(s32))rsin)(heading) * 0) >> 12;
    at.z += (((s32 (*)(s32))rcos)(heading) * 0) >> 12;
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
        &at, 0x80, 0, 0x8000, actor[1], actor + 0xBC, 0x08880000, 0, 0x80);
    *(s32 *)(actor + 0xBC) = 0;
}

#define actor ((u8 *)arg0)
/* Counts down the emitter's delay and spawns one effect each time it runs out. */
void func_8010AE98(void *arg0) {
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

M2C_UNK func_80051BAC(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Shot2E_main(void *arg0) {
    Shot2E_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

s32 func_8010B51C(void *arg);
void func_8010B660(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
extern u8 D_801148D4[];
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
    shot->x78 = D_801148D4;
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
    func_8010B660(shot, 0);
    func_8010B51C(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

s32 Shot_hit_check(void *, s32);
s32 func_8010B51C(void *);
void func_8010B660(void *arg, s32 variant);

/* Move the shot until it hits something or its lifetime runs out. */
void Shot2E_play(u8 *work) {
    u8 life;

    if (Shot_hit_check(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            Shot_free((void *)work);
        } else {
            Pl_shot_free((void *)work);
        }
        func_8010B660(work, 1);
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
    func_8010B51C(work);
}

extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_8010B51C(void *arg) {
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
void func_8010B660(void *arg, s32 variant) {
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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj0B_play(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_80114904[4][4];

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
            prim[1] += D_80114904[i][0];
            prim[3] += D_80114904[i][1];
            prim[5] += D_80114904[i][2];
            prim[7] += D_80114904[i][3];
        }
    } else {
        work[8]++;
    }
}

void Small_obj0B_mode3(ENEMY_WORK *work) {
    if (func_80048C60(work->name) == func_80048C60(Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            work->routine++;
            work->step = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80114904[][4];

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

            p->u0 -= D_80114904[i][0];
            p->v0 -= D_80114904[i][1];
            p->u1 -= D_80114904[i][2];
            p->v1 -= D_80114904[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

void Small_obj0B_mode5(EVE_WORK *evp) {
}

void Small_obj0B_mode6(EVE_WORK *evp) {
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
extern u8 D_80114930[];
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
    *(u8 **) (actor + 0x10) = D_80114930;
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

s32 func_8010CABC(void *);

/* Advance the state when the player is near, or when hit. */
void Small_obj18_play(u8 *work) {
    if (func_8010CA70(work, &Player_work) & 0xFF) {
        if (func_8010CABC(work) != 0) {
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
    D_80114920[work[0x9]](work);
}

extern s8 Player_action;
extern s8 D_800B51BA;
extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Shows a message and releases the player when it closes or the player is hit. */
void func_8010C098(u8 *actor) {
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

RODATA_FILE(01);
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
extern s32 D_8008CE08;
void func_80043340(s32, s32);
void func_8010CBD0(s32, s32);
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
void func_8010C1E8(void *arg) {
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
            ((void (*)(s32, s32))func_8010CBD0)(actor->slot, 2);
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
void func_8010CB24(void);
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
s32 func_8004324C(void *);
void func_80043340(s32, s32);
void func_8010CBD0(s32, s32);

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
void func_8010C4F0(Actor_801283B0 *actor) {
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
            func_8010CBD0(actor->who, 1);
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
        effect->x = actor->pos.x + D_8011493C[actor->facing & 3].x;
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
            func_8010CB24();
        }
        Sce_karma_add(1);
        actor->flags |= 4;
        func_8010CBD0(actor->who, 0);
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
s32 func_8010CA70(void *arg0, void *arg1) {
    return Vec_facing_check(arg0 + 0x38, ((M2C_FIELD(arg0, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, arg1 + 0x14, (s32) M2C_FIELD(arg1, s16 *, 0x56), 0x1FF) & 0xFF;
}

/* Sets the step and the talk state from the talk flags when this actor is the one spoken to. Returns 1 when it is. */
#define actor ((u8 *)arg)
s32 func_8010CABC(void *arg) {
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
void func_8010CB24(void) {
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
void func_8010CBD0(s32 room, s32 slot) {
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

extern u8 D_80114970[];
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
    M2C_FIELD(actor, u8 **, 0x10) = D_80114970;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_80114958[])();

/* Run the handler for this kind, then draw it a little above its position. */
void Small_obj19_play(u8 *work) {
    ActorVector pos;

    D_80114958[work[3]]();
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

void func_8010CE48(u8 *work) {
    D_80114964[work[0x9]](work);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8010D2AC(void *arg0);
s32 func_8010D608(void *);
extern s32 Player_examine_obj;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE84(void *arg0) {
    s32 temp_v1;

    if (Player_examine_obj == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_8010D608(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010D2AC(arg0);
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
void func_8010CF28(u8 *event) {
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
        if ((u8)func_8010D608(event)) {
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

extern s16 D_8011497C[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_8010D108(FallingPart *part) {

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
            func_8007BE08((s16)((u16 *)D_8011497C)[part->count & 7] >> 2, part->matrix);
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
void func_8010D2AC(void *arg0) {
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
void func_8010D384(void *arg) {
    Actor_80109754 *actor = arg;
    extern s16 D_8011497C[];

    actor->m[0] = 0x1000;
    actor->m[1] = 0;
    actor->m[2] = 0x1000;
    actor->m[3] = 0;
    actor->m[4] = 0x1000;
    actor->t[0] = 0;
    actor->t[1] = 0;
    actor->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(D_8011497C[actor->facing & 7] >> 2, actor->m);
    ((void (*)(s32, void *))RotMatrixY)(actor->facing << 6, actor->m);
}

extern s16 D_8011497C[];
void Obj_model_set(s32, s32);
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010D690(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010D410(FallingPart *part) {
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
            func_8010D690(owner);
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
            func_8007BE08(D_8011497C[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_8010D608(void *arg0) {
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
void func_8010D690(FallingPart *arg0) {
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

extern u8 D_8011499C[];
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
    M2C_FIELD(actor, u8 **, 0x10) = D_8011499C;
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
s32 func_80063BC8(void *, s32, s32, s32);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010DB64(TreasureEvent *);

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
        if ((u8)func_8010DB64(event)) {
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
s32 func_8010DB64(TreasureEvent *event) {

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

extern s32 (*Small_obj28_mode_tbl[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Small_obj28_main(void *arg0) {
    Small_obj28_mode_tbl[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

#include "stage_area_sprite.h"
extern u8 D_801149B4[];
extern AreaSpriteImage D_80114A20[];
extern AreaSpriteSize D_80114A40[];

/* Sets up a sprite whose picture depends on the current area. */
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
        for (i = 0; D_80114A20[i].area != *(s8 *)&Game_stage_no; i++) {
            if (D_80114A20[i].area < 0) {
                Small_obj_free(obj);
                return;
            }
        }
        obj[0] |= 0x28;
        obj[0x22] = D_80114A40[obj[3]].width;
        obj[0x23] = D_80114A40[obj[3]].height;
        *(s16 *)(obj + 0x24) = D_80114A40[obj[3]].offsetY;
        *(s16 *)(obj + 0x26) = D_80114A40[obj[3]].offsetX;
        *(s32 *)(obj + 0x18) = 0x808080;
        *(s16 *)(obj + 0x1C) = *(u16 *)(obj + 0x38);
        *(s16 *)(obj + 0x1E) = *(u16 *)(obj + 0x3A);
        *(s16 *)(obj + 0x20) = *(u16 *)(obj + 0x3C);
        if (obj[3] != 3) {
            *(s32 *)(obj + 0x14) = (((D_80114A20[i].clutY << 6) | (D_80114A20[i].clutX / 16)) << 16)
                | ((D_80114A20[i].page << 7) | (D_80114A20[i].column << 5) | D_80114A20[i].row);
        } else {
            *(s32 *)(obj + 0x14) = (D_80114A20[i].page << 7) | (D_80114A20[i].column << 5) | D_80114A20[i].row | 0x3EC00000;
            *(u16 *)(obj + 0x1E) -= *(u16 *)(obj + 0x24);
        }
    }
    *(u8 **)(obj + 0x10) = D_801149B4;
    *(s32 *)(obj + 0x48) = 0;
    *(s32 *)(obj + 0x4C) = 0;
    obj[8]++;
}

#include "stage_effect_pos.h"
void func_8010E248(void *arg0);

/* Places the actor's effect at its own or its anchor position. */
void Small_obj28_play(u8 *actor) {
    EffectPos pos;

    if ((u8 *)Player_examine_obj == actor) {
        actor[8]++;
    }
    if (actor[3] == 0) {
        pos = *(EffectPos *)(actor + 0x38);
    } else {
        pos.x = *(u16 *)(actor + 0x1C);
        pos.y = *(u16 *)(actor + 0x1E);
        pos.z = *(u16 *)(actor + 0x20);
        pos.pad = 0;
        if (actor[3] != 3) {
            func_8010E248(actor);
        }
    }
    Hit_sphere_add(&pos, 0x28, 0, 0x8000, actor[1], actor + 0x48, 0x4000000, 0, 0x80);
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

/* The scene of picking up a story item: takes hold of the player, plays the
   raise and the message, shows the item turning above the player's head while
   the message is up, then sets the item's flag and lets the player go. */
void Small_obj28_mode2(void *arg) {
    s32 scale[4];
    Actor_8010DFB8 *actor = arg;
    Player_8010DFB8 *player = (Player_8010DFB8 *)&Player_work;
    extern s32 D_80114A50[];
    extern s32 D_80114A10[];

    switch (actor->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player)) {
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
            ((void (*)(s32, s32, s32, s32))func_8005C150)(2, 0, D_80114A50[actor->kind], 0);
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
        ((void (*)(s32))Sce_flag_on)(D_80114A10[actor->kind]);
        ((void (*)(void *))func_80042314)(player);
        player->held = 0;
        player->flags |= 2;
        ((void (*)(void *))Small_obj_free)(actor);
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E248(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

extern void (*D_80114A70[])();
extern void (*D_80114A60[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80114A60[work[3]];
    } else {
        handler = D_80114A70[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_8010E2D0(u8 *actor) {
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

/* Drift a smoke puff upward while it fades, then free it. */
void func_8010E3C8(u8 *work) {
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
void func_8010E504(u8 *emitter) {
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

void Effect_free();

/* Drifts a fading puff: every sixth frame it gets a step more transparent, its
   position jitters by a random unit, it rises, and it is removed at the end
   of its countdown. */
void func_8010E628(void *arg) {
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
void func_8010E768(u8 *work) {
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
void func_8010E890(u8 *actor) {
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
void func_8010E940(u8 *work) {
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
void func_8010EA6C(FadingSpark *spark) {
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

void Effect0F_main(u8 *work) {
    Effect0F_mode_tbl[work[0x8]](work);
}

RODATA_FILE(03);
#include "stage_effect_init.h"
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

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

