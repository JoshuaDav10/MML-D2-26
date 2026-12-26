#include "common.h"

/* Keep these routines in link order. */
/* Start animation `index` of an object at frame `step`. */
void func_80032304(u8 *actor, s32 index, s32 step) {
    void func_80033A28();
    u8 *frames;

    frames = (*(u8 ***)(actor + 0x90))[index];
    actor[0xAC] = index;
    *(u8 **)(actor + 0x94) = frames;
    frames += step * 8;
    *(u8 **)(actor + 0x98) = frames;
    *(s32 *)(actor + 0xA4) = *(s32 *)frames;
    func_80033A28(actor);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80032304", func_8003234C);
#include "stage_anim_323fc.h"

/* Advance the second animation track of an object by one tick. */
void func_800323FC(u8 *actor, s16 arg1) {
    Frame_800323FC *frame;
    s8 next;
    s32 count;

    count = actor[0x101];
    frame = *(Frame_800323FC **)(actor + 0xFC);
    *(s16 *)(actor + 0x106) = arg1;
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

