#include "common.h"

/* Keep these routines in link order. */
/* Ends the player's aiming view: starts a move back to distance 0x200, pitch 0x30 and height 0x96,
   keeping the angle. With no aiming view on, sets distance and pitch and lets any move jump to its
   end. It does not end the far zoom: zoomStep stays set, and Camera_run goes on running it. */
void Camera_aim_off(void) {
    typedef struct { s32 x, y, z, pad; } Vector_800394AC;
    typedef struct {
        u8 active;          /* 00 */
        u8 lock;            /* 01 */
        u8 mixWeight;
        u8 mixBias;
        u8 gameCamera;
        u8 follow;
        u8 zoomStep;        /* 06 */
        u8 jolt;            /* 07 */
        u8 aim;            /* 08 */
        s8 blendStep;        /* 09 */
        s8 blend;           /* 0A */
        u8 padB;
        s32 distance;       /* 0C */
        s32 angle;          /* 10 */
        s32 pitch;          /* 14 */
        s32 addDistance, addAngle, addPitch;
        s32 oldDistance;    /* 24 */
        s32 oldAngle;       /* 28 */
        s32 oldPitch;       /* 2C */
        s32 unk30, unk34, unk38;
        s32 newDistance;    /* 3C */
        s32 newAngle;       /* 40 */
        s32 newPitch;       /* 44 */
        Vector_800394AC target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_800394AC oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_800394AC newTarget; /* 88 */
    } Camera_800394AC;
    typedef struct { u8 pad[0x14]; s16 x, y, z; } Player_800394AC;
    extern Player_800394AC Player_work;
    extern Camera_800394AC Camera_work;
    extern u8 Camera_aim_state;
    extern u8 Camera_blend;

    if (Camera_aim_state != 0) {
        Camera_work.blend = 0x40 - Camera_blend;
        Camera_work.oldDistance = Camera_work.distance;
        Camera_work.oldPitch = Camera_work.pitch;
        Camera_work.oldTarget = Camera_work.target;
        Camera_work.newDistance = 0x200;
        Camera_work.newPitch = 0x30;
        Camera_work.newTarget = Camera_work.target;
        Camera_work.height = 0x96;
        Camera_work.newTarget.y = Player_work.y - 0x96;
        Camera_work.aim = 0;
        Camera_work.blendStep = -8;
        Camera_work.oldAngle = Camera_work.newAngle = Camera_work.angle;
    } else {
        Camera_work.pitch = 0x30;
        Camera_work.distance = 0x200;
        Camera_work.blend = 0;
    }
}

