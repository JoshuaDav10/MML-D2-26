#ifndef STAGE_FLYER_UPDATE_H
#define STAGE_FLYER_UPDATE_H

#include "stage_talk_update.h"

/* Private state of a flyer, kept where other actors keep UpdateState. */
typedef struct {
    s32 x0;
    u8 pad4[0x18 - 0x4];
    /* Added to the actor's rotation every frame. */
    ActorVector spin;
} FlyerState;

s16 Angle_turn_step(s16 target, s16 current, s16 step);
/* The flyer uses the whole result word of Angle_turn_step. Other code in the
 * same stage files needs the 16-bit result declared above, so the flyer calls
 * it through this type. */
typedef s32 (*WordTurnStep)(s16 target, s16 current, s16 step);
void Sound_call2(s32, s16 *);
s32 rand(void);

/* An animal that wanders on the ground, turns its back when the player comes
 * near, takes off when the player comes nearer still and then circles
 * overhead.
 *
 * Each stage has its own copies of the seven routines passed in, declared
 * with that stage's own view of the actor, so the parameters carry no
 * prototype.
 *   setup       loads the model and animations
 *   setFlagsFF  clears or sets the bytes at 0xFF and 0x103
 *   setFlag107  clears or sets the byte at 0x107
 *   move        moves the actor, writes the wall contact flags, and returns
 *               nonzero if the actor left the map and was removed
 *   pickSpin    picks a turning speed, away from a wall if the flags name one
 *   watchPlayer changes routine by the distance to the player
 *   countBlocked turns the flyer around after it has been blocked for a while */
static inline void updateWanderingFlyer(UpdateActor *actor, void (*setup)(),
                                        void (*setFlagsFF)(),
                                        void (*setFlag107)(), u8 (*move)(),
                                        void (*pickSpin)(),
                                        void (*watchPlayer)(),
                                        void (*countBlocked)()) {
    FlyerState *state = (FlyerState *)&actor->state;
    TalkPlayer *player = (TalkPlayer *)&Player_work;
    /* One scratch word: a turn or a height going in, wall contact flags
     * coming out of move. */
    u32 temp;
    s32 y;

    switch (actor->routine) {
    case 0:
        setup(actor);
        Obj_anim_set(actor, 1, 0);
        setFlagsFF(actor, 0);
        setFlag107(actor, 1);
        actor->routine = 1;
        break;
    case 1:
        /* Walk and turn until the step count runs out. */
        actor->rot.x = (actor->rot.x + state->spin.x) & 0xFFF;
        actor->rot.y = (actor->rot.y + state->spin.y) & 0xFFF;
        actor->rot.z = (actor->rot.z + state->spin.z) & 0xFFF;
        if (move(actor, &temp)) {
            return;
        }
        y = Obj_ground_height_get((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = (u32)y << 16;
        if (temp) {
            pickSpin(actor, temp);
        }
        watchPlayer(actor);
        Obj_anim_step(actor);
        if (actor->step == 0) {
            actor->routine = 2;
        } else {
            actor->step--;
        }
        break;
    case 2:
        /* Stand for ten frames, then walk again for a random time. */
        if (actor->step == 10) {
            pickSpin(actor, 0);
            actor->routine = 1;
            actor->step = rand() & 0x3F;
        }
        watchPlayer(actor);
        actor->step++;
        break;
    case 3:
        /* The player is near: walk with the back turned to the player. */
        temp = Vec_turn_step(&player->pos, &actor->pos, actor->rot.y,
                             actor->turnRate);
        actor->rot.y = (actor->rot.y + temp) & 0xFFF;
        if (move(actor, &temp)) {
            return;
        }
        y = Obj_ground_height_get((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = (u32)y << 16;
        if (temp) {
            pickSpin(actor, temp);
        }
        watchPlayer(actor);
        goto animate;
    case 4:
        /* The player is nearer: take off at the right point of the animation. */
        if (actor->seq0 == 0 || actor->seq0 == 8) {
            Sound_call2(0x109, &actor->pos.x);
            Obj_anim_set(actor, 4, 0);
            setFlagsFF(actor, 1);
            setFlag107(actor, 1);
            actor->rise = -0x100;
            actor->airborne = 1;
            actor->routine++;
        } else {
            Obj_anim_step(actor);
        }
        if (move(actor, &temp)) {
            return;
        }
        y = Obj_ground_height_get((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = (u32)y << 16;
        if (temp) {
            pickSpin(actor, temp);
        }
        break;
    case 5:
        /* Climb until the take-off animation ends. */
        if (actor->seqCode < 0) {
            Obj_anim_set(actor, 3, 0);
            setFlagsFF(actor, 1);
            setFlag107(actor, 0);
            actor->routine++;
        } else {
            Obj_anim_step(actor);
        }
        if (move(actor, &temp)) {
            return;
        }
        if (temp) {
            pickSpin(actor, temp);
        }
        break;
    case 6:
        /* Circle, holding a height of 600 above the ground. */
        actor->rot.y = (actor->rot.y + state->spin.y) & 0xFFF;
        temp = (s16)Obj_ground_height_get((u8 *)actor) - 600;
        if (temp < actor->pos.y) {
            actor->rise = -0x100;
        } else if (actor->pos.y < temp) {
            actor->rise = 0x40;
        } else {
            actor->rise = 0;
        }
        if (move(actor, &temp)) {
            return;
        }
        if (temp || !(actor->step & 0x3F)) {
            pickSpin(actor, temp);
        }
        countBlocked(actor, temp);
        actor->step++;
        goto animate;
    case 8:
        /* Turn to the new heading, then go back to circling. */
        temp = ((WordTurnStep)Angle_turn_step)(actor->targetAngle, actor->rot.y,
                                             actor->turnRate);
        actor->rot.y = (actor->rot.y + temp) & 0xFFF;
        if (temp == 0) {
            actor->routine = 6;
        }
    /* Written out in each of the three cases, this call compiles differently. */
    animate:
        Obj_anim_step(actor);
        break;
    }
    state->x0 = 0;
}

#endif
