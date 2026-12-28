#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"

/* Keep these routines in link order. */
/* Starts animation `index` of an object at step `step` and unpacks its pose. Unlike
 * Obj_anim_set it leaves the matrices to the caller. */
void Obj_anim_set_pose(MODEL_OBJ *actor, s32 index, s32 step) {
    void Obj_pose_unpack();
    u8 *steps;

    steps = ((u8 **)actor->anim_step_table)[index];
    actor->anim_no = index;
    actor->anim_steps = steps;
    steps += step * 8;
    actor->anim_step = steps;
    *(s32 *)&actor->anim_frame = *(s32 *)steps;
    Obj_pose_unpack(actor);
}

#include "stage_anim_step.h"

void Pl_pose_unpack(StageAnimActor *actor);
void Pl_model_build(StageAnimActor *actor);

/* One frame of the player's main animation track, shown at once. When the step's time runs
 * out: go to the next step, or for a negative `next` either hold (-1) or jump to step
 * next & 0x7F. Every frame it then unpacks the pose of both tracks (Pl_pose_unpack) and
 * builds the player's part matrices (Pl_model_build). */
void Pl_anim_step(StageAnimActor *actor) {
    StageAnimStep *step = actor->step;

    if (--*((s8 *)actor + 0xA5) == 0) {
        s8 next = step->next;

        if (next < 0) {
            if (next == -1) {
                *((u8 *)actor + 0xA5) = step->time;
            } else {
                step = &actor->steps[next & 0x7F];
                actor->step = step;
                actor->current = *(s32 *)step;
            }
        } else {
            actor->step++;
            actor->current = *(s32 *)actor->step;
        }
    }
    Pl_pose_unpack(actor);
    Pl_model_build(actor);
}

#include "stage_anim_323fc.h"

/* One frame of the player's second animation track, stepping as Pl_anim_step does.
 * `parts` (kept in anim2_parts) says which parts Pl_model_build takes from this track. */
void Pl_anim2_step(PLAYER_WORK *actor, s16 parts) {
    Frame_800323FC *frame;
    s8 next;
    s32 count;

    count = actor->anim2_time;
    frame = (Frame_800323FC *)actor->anim2_step;
    actor->anim2_parts = parts;
    count--;
    actor->anim2_time = count;
    if ((count << 24) == 0) {
        next = frame->next;
        if (next < 0) {
            if (next == -1) {
                actor->anim2_time = frame->time;
            } else {
                frame = (Frame_800323FC *)actor->anim2_steps + (next & 0x7F);
                actor->anim2_step = frame;
                *(s32 *)&actor->anim2_start = *(s32 *)frame; /* pose, time and next at once */
            }
        } else {
            frame = ((Frame_800323FC *)actor->anim2_step)++;
            *(s32 *)&actor->anim2_start = *(s32 *)&frame[1];
        }
    }
}

