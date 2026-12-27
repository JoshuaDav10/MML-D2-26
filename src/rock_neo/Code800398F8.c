#include "common.h"

/* Keep these routines in link order. */
/* Jolts the camera by how close the camera is to `point`: nothing past `far`, else (far - gap) * strength
   / (far - near). The limit at `near` does not work: it is stored where nothing reads it, so a gap
   under `near` gives more than `strength`. */
void Swing_Camera2(s32 strength, u32 near, u32 far, void *point) {
    typedef struct { s32 x, y, z, pad; } Vector_800398F8;
    typedef struct { s16 x, y, z, pad; } SVector_800398F8;
    extern u8 Camera_swing;
    s32 SquareRoot0();
    Vector_800398F8 delta;
    u32 gap;
    u32 scaled;

    if (strength > 0) {
        delta.x = *(s16 *)0x1F800028 - ((SVector_800398F8 *)point)->x;
        delta.y = *(s16 *)0x1F80002A - ((SVector_800398F8 *)point)->y;
        delta.z = *(s16 *)0x1F80002C - ((SVector_800398F8 *)point)->z;
        gap = SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (gap <= far) {
            if (gap < near) {
                delta.z = near;
            }
            scaled = (far - gap) * strength;
            Camera_swing = scaled / (far - near);
        }
    }
}

/* Adds a camera command (a pointer to its number) to the eight-slot queue. Returns 0 if it is full.
   Camera_command_run never moves the queue's head, so only one entry is safe; Camera_command_set, the one
   caller, empties the queue first. */
s32 Camera_command_push(s32 command) {
    extern s32 Camera_command_head;
    extern u32 Camera_command_count;
    extern s32 Camera_command_queue[];

    if (Camera_command_count >= 8) {
        return 0;
    }
    Camera_command_queue[(Camera_command_head + Camera_command_count++) & 7] = command;
    return 1;
}

