#include "common.h"

/* Keep these routines in link order. */
/* Switches the effect to its burst frame and plays the sound. */
void func_8004559C(u8 *actor) {
    typedef struct { u16 width, height; } Frame_8004559C;
    extern Frame_8004559C D_80097E08[];
    void Sound_call2();

    actor[0x22] = D_80097E08[actor[8] - 5].width;
    actor[0x23] = D_80097E08[actor[8] - 5].height;
    actor[8]++;
    Sound_call2(0x121, actor + 0x1C);
}

/* Takes the next frame size from the table and advances the step. */
void func_80045608(u8 *actor) {
    typedef struct { u16 width, height; } Frame_80045608;
    extern Frame_80045608 D_80097E08[];

    actor[0x22] = D_80097E08[actor[8] - 5].width;
    actor[0x23] = D_80097E08[actor[8] - 5].height;
    actor[8]++;
}

/* Takes the current frame size from the table and sets step 4. */
void func_80045650(u8 *actor) {
    typedef struct { u16 width, height; } Frame_80045650;
    extern Frame_80045650 D_80097E08[];

    actor[0x22] = D_80097E08[actor[8] - 5].width;
    actor[0x23] = D_80097E08[actor[8] - 5].height;
    actor[8] = 4;
}

