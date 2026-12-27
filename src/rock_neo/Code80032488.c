#include "common.h"

#include "stage_anim_step.h"

void func_80033A28(StageAnimActor *actor);
void func_8003346C(StageAnimActor *actor);

/* One frame of an object's animation: when the step's time runs out, go to the next step,
 * hold (next == -1) or jump to step next & 0x7F. Then unpacks the pose and builds the
 * joint matrices from the object's heading. */
void func_80032488(StageAnimActor *actor) {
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
    func_80033A28(actor);
    func_8003346C(actor);
}

