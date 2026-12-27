#include "common.h"

extern s16 D_800986F8;
extern s16 D_800986FC;

/* Centres the full-screen map again: clears its scroll offset. */
unknown_t func_8005DF3C(void) {
    D_800986F8 = 0;
    D_800986FC = 0;
}
