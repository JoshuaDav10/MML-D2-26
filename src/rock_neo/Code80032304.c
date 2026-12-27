#include "common.h"

/* Keep these routines in link order. */
/* Starts animation `index` of an object at step `step` and unpacks its pose. Unlike
 * func_800322A8 it leaves the matrices to the caller. */
void func_80032304(u8 *actor, s32 index, s32 step) {
    void func_80033A28();
    u8 *steps;

    steps = (*(u8 ***)(actor + 0x90))[index];
    actor[0xAC] = index;
    *(u8 **)(actor + 0x94) = steps;
    steps += step * 8;
    *(u8 **)(actor + 0x98) = steps;
    *(s32 *)(actor + 0xA4) = *(s32 *)steps;
    func_80033A28(actor);
}

#include "stage_anim_step.h"

void func_800329D4(StageAnimActor *actor);
void func_800325D4(StageAnimActor *actor);

/* One frame of the player's main animation track, shown at once. When the step's time runs
 * out: go to the next step, or for a negative `next` either hold (-1) or jump to step
 * next & 0x7F. Every frame it then unpacks the pose of both tracks (func_800329D4) and
 * builds the player's part matrices (func_800325D4). */
void func_8003234C(StageAnimActor *actor) {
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
    func_800329D4(actor);
    func_800325D4(actor);
}

#include "stage_anim_323fc.h"

/* One frame of the player's second animation track, stepping as func_8003234C does.
 * `parts` (kept at +0x106) says which parts func_800325D4 takes from this track. */
void func_800323FC(u8 *actor, s16 parts) {
    Frame_800323FC *frame;
    s8 next;
    s32 count;

    count = actor[0x101];
    frame = *(Frame_800323FC **)(actor + 0xFC);
    *(s16 *)(actor + 0x106) = parts;
    count--;
    actor[0x101] = count;
    if ((count << 24) == 0) {
        next = frame->next;
        if (next < 0) {
            if (next == -1) {
                actor[0x101] = frame->time;
            } else {
                frame = *(Frame_800323FC **)(actor + 0xF8) + (next & 0x7F);
                *(Frame_800323FC **)(actor + 0xFC) = frame;
                *(s32 *)(actor + 0x100) = *(s32 *)frame;
            }
        } else {
            frame = (*(Frame_800323FC **)(actor + 0xFC))++;
            *(s32 *)(actor + 0x100) = *(s32 *)(frame + 1);
        }
    }
}

