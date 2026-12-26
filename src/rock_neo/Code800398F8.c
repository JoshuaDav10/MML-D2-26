#include "common.h"

/* Keep these routines in link order. */
/* Sets the camera drop from how far the eye is from a point, between near and far. */
void Swing_Camera2(s32 strength, u32 near, u32 far, void *point) {
    typedef struct { s32 x, y, z, pad; } Vector_800398F8;
    typedef struct { s16 x, y, z, pad; } SVector_800398F8;
    extern u8 D_800A395F;
    s32 SquareRoot0();
    Vector_800398F8 delta;
    u32 dist;
    u32 part;

    if (strength > 0) {
        delta.x = *(s16 *)0x1F800028 - ((SVector_800398F8 *)point)->x;
        delta.y = *(s16 *)0x1F80002A - ((SVector_800398F8 *)point)->y;
        delta.z = *(s16 *)0x1F80002C - ((SVector_800398F8 *)point)->z;
        dist = SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (dist <= far) {
            if (dist < near) {
                delta.z = near;
            }
            part = (far - dist) * strength;
            D_800A395F = part / (far - near);
        }
    }
}

/* Adds an entry to the eight-slot camera request ring. Returns 0 when the ring is full. */
s32 func_800399EC(s32 request) {
    extern s32 D_80097D6C;
    extern u32 D_80097D70;
    extern s32 D_8009869C[];

    if (D_80097D70 >= 8) {
        return 0;
    }
    D_8009869C[(D_80097D6C + D_80097D70++) & 7] = request;
    return 1;
}

