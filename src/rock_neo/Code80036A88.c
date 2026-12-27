#include "common.h"

/* Keep these routines in link order. */
/* Sets the far colour and the distance where fog starts, and keeps both for Fog_get to
   read. ST1A uses the pair to fade from one setting to another. */
void Fog_set(s32 r, s32 g, s32 b, s32 near) {
    extern u8 Fog_red, Fog_green, Fog_blue;
    extern s16 Fog_near;
    void SetFarColor();
    void SetFogNear();

    SetFarColor(r, g, b);
    SetFogNear(near, 0x180);
    Fog_red = r;
    Fog_green = g;
    Fog_blue = b;
    Fog_near = near;
}

