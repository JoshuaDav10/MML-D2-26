#include "common.h"

/* Keep these routines in link order. */
/* Effect 0x85, mode 5, where variant 1 starts: next picture of a short run of three (texture u, v from the table by
   mode), with sound 0x121 at its position. */
void func_8004559C(u8 *effect) {
    typedef struct { u16 u, v; } Frame_8004559C;
    extern Frame_8004559C D_80097E08[];
    void Sound_call2();

    effect[0x22] = D_80097E08[effect[8] - 5].u;
    effect[0x23] = D_80097E08[effect[8] - 5].v;
    effect[8]++;
    Sound_call2(0x121, effect + 0x1C);
}

/* Effect 0x85, mode 6: second of the three pictures of variant 1. */
void func_80045608(u8 *effect) {
    typedef struct { u16 u, v; } Frame_80045608;
    extern Frame_80045608 D_80097E08[];

    effect[0x22] = D_80097E08[effect[8] - 5].u;
    effect[0x23] = D_80097E08[effect[8] - 5].v;
    effect[8]++;
}

/* Effect 0x85, mode 7: third picture of variant 1, then mode 4, which frees the effect. */
void func_80045650(u8 *effect) {
    typedef struct { u16 u, v; } Frame_80045650;
    extern Frame_80045650 D_80097E08[];

    effect[0x22] = D_80097E08[effect[8] - 5].u;
    effect[0x23] = D_80097E08[effect[8] - 5].v;
    effect[8] = 4;
}

