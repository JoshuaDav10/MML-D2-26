#include "common.h"

/* Keep these routines in link order. */
/* Sets the far colour and the distance where fog starts, and keeps both for func_80036B00 to
   read. ST1A uses the pair to fade from one setting to another. */
void func_80036A88(s32 r, s32 g, s32 b, s32 near) {
    extern u8 D_8009A370, D_8009A371, D_8009A372;
    extern s16 D_8009A374;
    void SetFarColor();
    void SetFogNear();

    SetFarColor(r, g, b);
    SetFogNear(near, 0x180);
    D_8009A370 = r;
    D_8009A371 = g;
    D_8009A372 = b;
    D_8009A374 = near;
}

