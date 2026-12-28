#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/obj_work.h"
#include "stage_talk_update.h"
#include "stage_npc_actor.h"
#include "stage_actor_update.h"
#include "auto_draft.h"

/* Split from Code801004B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor10_talker_run and no later than Actor14_scene_run. */

extern void (*Actor14_r1_v0_mode_tbl[])(u8 *);
extern void (*Actor14_r1_v1_mode_tbl[])(u8 *);
extern void (*Actor14_r2_mode_tbl[])(u8 *);

typedef struct {
    u8 running;
    u8 pad1[9 - 1];
    u8 step;
    u8 padA[0x1C - 0xA];
    s32 clock;
} Scene_8010D2E8;

typedef struct {
    u8 flags;
    u8 pad1[0x14 - 1];
    ActorVector pos;
} Player_8010D2E8;

/* The conversation of a scene (messages 0x2A to 0x2F, 0x32 to 0x36 and 0x59). The actor waits for the
   scene's steps, turns to the player before some messages, waits for each to close and moves the
   scene's cues on. When no scene is running it turns itself into routine 2 of kind 0x14 with variant 0x80. */
void Actor14_scene_run(void *param) {
    extern Scene_8010D2E8 Scene_work;
    void Sce_cue_next();
    void Actor14_setup(ACTOR14_WORK *);
    UpdateActor *actor = param;
    Scene_8010D2E8 *scene = &Scene_work;
    Player_8010D2E8 *player = (Player_8010D2E8 *)&Player_work;
    s16 turn;

    if (scene->running == 0) {
        actor->routine = 27;
    }
    switch (actor->routine) {
    case 0:
        Actor14_setup(actor);
        actor->routine++;
        break;
    case 1:
        if (scene->step == 2) {
            player->flags &= 0xFD;
            actor->routine++;
        }
        break;
    case 2:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            MojiTaskExec2(0, 0x2A);
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
    case 5:
    case 9:
    case 16:
    case 18:
    case 20:
    case 22:
    case 24:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            actor->routine++;
        }
        break;
    case 4:
        MojiTaskExec2(0, 0x2B);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 6:
        MojiTaskExec2(0, 0x2C);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 7:
    case 13:
    case 26:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Sce_cue_next();
            player->flags |= 2;
            actor->routine++;
        }
        break;
    case 8:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            MojiTaskExec2(0, 0x2D);
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 10:
        MojiTaskExec2(0, 0x2E);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 11:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if (scene->clock >= 0x103) {
                actor->routine++;
                Sce_cue_next();
                player->flags |= 2;
            } else if (scene->clock < 0x100) {
                scene->clock = 0x100;
            }
        }
        break;
    case 12:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            player->flags &= 0xFD;
            MojiTaskExec2(0, 0x2F);
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 14:
        if (scene->step == 6) {
            actor->routine++;
        }
        break;
    case 15:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            MojiTaskExec2(0, 0x32);
            player->flags &= 0xFD;
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 17:
        MojiTaskExec2(0, 0x59);
        actor->routine++;
        break;
    case 19:
        MojiTaskExec2(0, 0x33);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 21:
        MojiTaskExec2(0, 0x34);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 23:
        MojiTaskExec2(0, 0x35);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 25:
        MojiTaskExec2(0, 0x36);
        Obj_anim_set(actor, 8, 0);
        actor->step = 0;
        actor->routine++;
        break;
    case 27:
        actor->kind = 0x14;
        ((u8 *)actor)[4] = 2;
        ((u8 *)actor)[3] = 0x80;
        *(s32 *)&((u8 *)actor)[0xC] = 0;
        *(s32 *)&((u8 *)actor)[8] = 0;
        break;
    }
}

void Actor14_setup(ACTOR14_WORK *);
s32 Actor14_talk_try(UpdateActor *);

/* A talk when examined, with message 0x48: the shared talking steps with this actor's set-up and
 * its own test for being examined. */
void Actor14_talk_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor14_setup, Actor14_talk_try, 0x48);
}

extern u8 Actor14_setup_examine_box[];

/* Set-up: heading, turn rate, model, colour and scale; puts the actor on the floor, gives it its
 * pointer at 0x10 and starts animation 0. */
void Actor14_setup(ACTOR14_WORK *actor) {
    ACTOR14_WORK *work = (u8 *)actor;
    s16 floor_y;

    work->heading = -0xC8;
    work->pitch = 0;
    work->roll = 0;
    work->turn_rate = 0x80;
    work->speed_z = 0;
    work->speed_y = 0;
    work->speed_x = 0;
    work->flags |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    work->color = 0x4210;
    work->body_box = 0;
    floor_y = Obj_ground_height_get(work);
    work->y = floor_y;
    work->y_fixed = floor_y << 16;
    work->life = 0;
    work->life_max = 0;
    work->life_before = 0;
    work->examine_box = Actor14_setup_examine_box;
    Obj_anim_set(work, 0, 0);
    work->act = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Actor14_talk_camera_target;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor14_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Actor14_talk_camera_target.x = actor->head.x;
        Actor14_talk_camera_target.y = actor->head.y - 0x20;
        Actor14_talk_camera_target.z = actor->head.z;
        Camera_shot_start(&Actor14_talk_camera_target, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor14_r1_variant_tbl[])(UpdateActor *);
/* Entry of an actor routine: sets the colour, draws the shadow if flag 2 is set, runs the variant
 * (byte 3) and queues the actor as solid, with shape kind 3 while byte 9 is set and 1 otherwise. */
void Actor14_r1_main(UpdateActor *actor) {
    actor->color = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor14_r1_variant_tbl[actor->pad3[0]](actor);
    if (actor->step != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Entry: runs the mode routine. */
void Actor14_r1_v0_run(OBJ_WORK *obj) {
    Actor14_r1_v0_mode_tbl[obj->mode](obj);
}

/* Entry: runs the mode routine. */
void Actor14_r1_v1_run(OBJ_WORK *obj) {
    Actor14_r1_v1_mode_tbl[obj->mode](obj);
}

#include "stage_actor_history_8010dae0.h"
void Obj_model_set(s32, s32);

/* Mode 0: sets the model, colour and scale, stops the actor, keeps its starting position and angles
 * as home, starts its animation and goes to mode 1. */
void Actor14_r1_v0_init(OBJ_WORK *work) {
    Actor8010DAE0 *actor = (Actor8010DAE0 *)work;

    actor->flags |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)&work->scale_x = 0x2000200;
    *(s32 *)&work->scale_z = 0x200;
    actor->rx = 0;
    actor->rz = 0;
    actor->link = 0;
    actor->timer = 0;
    actor->speed = 0;
    actor->accel = 0;
    actor->fx = actor->x << 16;
    actor->fy = actor->y << 16;
    actor->fz = actor->z << 16;
    work->color = 0x4210;
    actor->oldY = actor->y;
    actor->oldZ = actor->z;
    actor->oldRx = actor->rx;
    actor->oldRy = actor->ry;
    actor->oldRz = actor->rz;
    actor->oldFx = actor->fx;
    actor->oldFy = actor->fy;
    actor->oldFz = actor->fz;
    actor->oldX = actor->x;
    actor->turn48 = 0;
    actor->v4C = 0;
    actor->v4E = 0;
    actor->v50 = 0;
    actor->state9 = 0;
    actor->scale = 0x80;
    Obj_anim_set(work, actor->anim, 0);
    actor->stateD = 0;
    work->mode++;
}

extern u8 Player_status_flag;
extern s16 Actor14_r1_talk_heading;

/* Mode 1: waits to be examined. Then hides the player, suspends the player's routine, points the
 * camera at this actor's head, keeps the heading to the player and goes to mode 2. Until then it
 * animates, or starts the animation in byte 0xE when byte 0xD asks for it. */
void Actor14_r1_play(UpdateActor *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)Player_examine_obj == (u8 *)actor) {
        Player_examine_obj = 0;
        player->flags &= 0xFD;
        Player_status_flag |= 0x80;
        /* 0x180 is joint0_x. Read by offset: a struct member here changes the code. */
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = ((ACTOR14_R1_WORK *)actor)->joint0_y - 0x20;
        target.z = ((ACTOR14_R1_WORK *)actor)->joint0_z;
        Camera_shot_start(&target, 0x100, Vec_heading((ActorVector *)(&player->x), &actor->pos) + 0x800, Camera_pitch);
        Obj_anim_set(actor, 1, 0);
        Actor14_r1_talk_heading = Vec_heading(&actor->pos, (ActorVector *)(&player->x));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
/* Moves forward at the actor's speed and animates, or starts the animation in byte 0xE when byte
 * 0xD asks for it. */
void Actor14_r1_v0_move(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (*(s8 *) ((u8 *) actor + 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, *(s8 *) ((u8 *) actor + 0xE), 0);
    *(s8 *) ((u8 *) actor + 0xD) = 0;
}

extern u8 Actor14_r1_v1_examine_box[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010C0F4;

/* Mode 0: as the plain set-up (model, colour, scale, home position and angles, animation from
 * byte 0xE), and also gives the actor its pointer at 0x10. Goes to mode 1. */
void Actor14_r1_v1_init(OBJ_WORK *work) {
    Spawned_8010C0F4 *actor = (Spawned_8010C0F4 *)work;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->table = Actor14_r1_v1_examine_box;
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    actor->rx = 0;
    actor->rz = 0;
    actor->x78 = 0;
    actor->speed = 0;
    actor->sink = 0;
    actor->fx = actor->x << 16;
    actor->fy = actor->y << 16;
    actor->fz = actor->z << 16;
    work->color = 0x4210;
    actor->homeFz = actor->fz;
    actor->homeX = actor->x;
    actor->homeY = actor->y;
    actor->homeZ = actor->z;
    actor->homeRx = actor->rx;
    actor->homeRy = actor->ry;
    actor->homeRz = actor->rz;
    actor->homeFx = actor->fx;
    actor->homeFy = actor->fy;
    actor->x48 = 0;
    actor->x4C = 0;
    actor->x4E = 0;
    actor->x50 = 0;
    actor->radius = 0x80;
    Obj_anim_set(actor, actor->kind, 0);
    actor->done = 0;
    actor->routine++;
}

/* Turns to the heading kept when the actor was examined. Once there and the camera has arrived,
 * starts the message numbered by byte 0xC, plays animation 8 and goes to the next mode. */
void Actor14_r1_v1_talk_turn(UpdateActor *actor) {
    s16 turn = Angle_turn_step(Actor14_r1_talk_heading, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Talk_start(&actor->pos, 3, 0, (s8)actor->padA[2]);
        Obj_anim_set(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

extern s8 Talk_work;

/* Waits for the message to end, then ends the camera shot, returns to animation 1 and goes to the
 * next mode. */
void Actor14_r1_v1_talk_wait(UpdateActor *actor) {
    if (Talk_work == 0) {
        Camera_shot_end();
        Obj_anim_set(actor, 1, 0);
        actor->routine += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Turns back to the home angle. Once there and the camera has arrived, returns to animation 0,
 * lets the player move and be drawn again and goes back to mode 1. */
void Actor14_r1_v1_talk_turn_back(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = Angle_turn_step(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step = 0;
        Player_status_flag &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 (*Actor14_r2_variant_tbl[])();

/* Entry of routine 2: sets the colour, draws the shadow if flag 2 is set, runs the variant (low 4
 * bits of byte 3; bit 0x80 is an option) and queues the actor as solid, with shape kind 3 while
 * byte 0xB is set and 1 otherwise. */
void Actor14_r2_main(UpdateActor *actor) {
    actor->color = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor14_r2_variant_tbl[actor->pad3[0] & 0xF](actor);
    if (actor->padA[1] != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Entry: runs the mode routine. */
void Actor14_r2_v0_run(OBJ_WORK *obj) {
    Actor14_r2_mode_tbl[obj->mode](obj);
}

extern s16 Actor14_r2_talk_heading;

/* Mode 1: waits to be examined. Then hides the player, suspends the player's routine, points the
 * camera at this actor's head, keeps the heading to the player and goes to mode 2. Until then it
 * animates, or starts the animation in byte 0xE when byte 0xD asks for it. */
void Actor14_r2_play(UpdateActor *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)Player_examine_obj == (u8 *)actor) {
        Player_examine_obj = 0;
        player->flags &= 0xFD;
        Player_status_flag |= 0x80;
        /* 0x180 is joint0_x. Read by offset: a struct member here changes the code. */
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = ((ACTOR14_R2_WORK *)actor)->joint0_y - 0x20;
        target.z = ((ACTOR14_R2_WORK *)actor)->joint0_z;
        Camera_shot_start(&target, 0x100, Vec_heading((ActorVector *)(&player->x), &actor->pos) + 0x800, Camera_pitch);
        Obj_anim_set(actor, 1, 0);
        Actor14_r2_talk_heading = Vec_heading(&actor->pos, (ActorVector *)(&player->x));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

void Obj_model_set(s32, s32);
extern u8 Actor14_r2_examine_box[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010E234;

/* Mode 0: as the plain set-up (model, colour, scale, home position and angles, animation from
 * byte 0xE), and also gives the actor its pointer at 0x10. Goes to mode 1. */
void Actor14_r2_init(OBJ_WORK *work) {
    Spawned_8010E234 *actor = (Spawned_8010E234 *)work;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->table = Actor14_r2_examine_box;
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    actor->rx = 0;
    actor->rz = 0;
    actor->x78 = 0;
    actor->speed = 0;
    actor->sink = 0;
    actor->fx = actor->x << 16;
    actor->fy = actor->y << 16;
    actor->fz = actor->z << 16;
    work->color = 0x4210;
    actor->homeFz = actor->fz;
    actor->homeX = actor->x;
    actor->homeY = actor->y;
    actor->homeZ = actor->z;
    actor->homeRx = actor->rx;
    actor->homeRy = actor->ry;
    actor->homeRz = actor->rz;
    actor->homeFx = actor->fx;
    actor->homeFy = actor->fy;
    actor->x48 = 0;
    actor->x4C = 0;
    actor->x4E = 0;
    actor->x50 = 0;
    actor->radius = 0x80;
    Obj_anim_set(actor, actor->kind, 0);
    actor->done = 0;
    actor->routine++;
}

s32 Sce_flag_test(s32);
s32 Angle_turn_step(s16, s16, s16);
s16 Actor14_r2_repair_flags_set();
/* Mode 2 of the talk about donations: turns to the player, then opens the message that fits and
 * sets the talk's first step (byte 9). With variant bit 0x80 it asks for a donation, or says that
 * nothing needs repair. Without it the player is offered a menu, which has a donation choice only
 * while something needs repair and one more choice while story flag 0x232 is set and 0x233 is not.
 * Goes to mode 3. */
void Actor14_r2_talk_turn(UpdateActor *actor) {
    s32 turn = Angle_turn_step(Actor14_r2_talk_heading, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if ((s16)turn == 0 && Camera_in_move() == 0) {
        if (((u8 *)actor)[3] & 0x80) {
            if (Actor14_r2_repair_flags_set() != 0) {
                MojiTaskExec2(0, 0x48);
                actor->step = 0xA;
            } else {
                MojiTaskExec2(0, 0x7C);
                actor->step = 0xFF;
            }
        } else if (Actor14_r2_repair_flags_set() != 0) {
            if (Sce_flag_test(0x232) != 0 && Sce_flag_test(0x233) == 0) {
                MojiTaskExec2(0, 0x66);
            } else {
                MojiTaskExec2(0, 0x65);
            }
            actor->step = 0;
        } else {
            if (Sce_flag_test(0x232) != 0 && Sce_flag_test(0x233) == 0) {
                MojiTaskExec2(0, 0x61);
            } else {
                MojiTaskExec2(0, 0x60);
            }
            actor->step = 8;
        }
        Obj_anim_set(actor, 8, 0);
        ((u8 *)actor)[0xE] = 8;
        actor->options = 1;
        ((u8 *)actor)[0xB] = 1;
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

