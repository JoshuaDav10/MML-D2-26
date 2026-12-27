#include "common.h"

/* Keep these routines in link order. */
/* Effect 0x85, mode 5, where variant 1 starts: next picture of a short run of three (texture u, v from the table by
   mode), with sound 0x121 at its position. */
void Effect85_frame1(u8 *effect) {
    typedef struct { u16 u, v; } Frame_8004559C;
    extern Frame_8004559C Effect85_frame_uv_tbl[];
    void Sound_call2();

    effect[0x22] = Effect85_frame_uv_tbl[effect[8] - 5].u;
    effect[0x23] = Effect85_frame_uv_tbl[effect[8] - 5].v;
    effect[8]++;
    Sound_call2(0x121, effect + 0x1C);
}

/* Effect 0x85, mode 6: second of the three pictures of variant 1. */
void Effect85_frame2(u8 *effect) {
    typedef struct { u16 u, v; } Frame_80045608;
    extern Frame_80045608 Effect85_frame_uv_tbl[];

    effect[0x22] = Effect85_frame_uv_tbl[effect[8] - 5].u;
    effect[0x23] = Effect85_frame_uv_tbl[effect[8] - 5].v;
    effect[8]++;
}

/* Effect 0x85, mode 7: third picture of variant 1, then mode 4, which frees the effect. */
void Effect85_frame3(u8 *effect) {
    typedef struct { u16 u, v; } Frame_80045650;
    extern Frame_80045650 Effect85_frame_uv_tbl[];

    effect[0x22] = Effect85_frame_uv_tbl[effect[8] - 5].u;
    effect[0x23] = Effect85_frame_uv_tbl[effect[8] - 5].v;
    effect[8] = 4;
}

