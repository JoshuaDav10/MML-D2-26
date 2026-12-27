#include "common.h"

/* Keep these routines in link order. */
/* Keeps the camera in the aiming view with the given pitch; call it each frame. The first call starts
   a move to distance 400, 0xD2 above the player. Does nothing on a locked camera; in the far zoom it
   only sets the pitch. The player code passes a second argument that is not used. */
void Camera_aim_on(s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039630;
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
        Vector_80039630 target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_80039630 oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_80039630 newTarget; /* 88 */
    } Camera_80039630;
    typedef struct { u8 pad[0x14]; s16 x, y, z; } Player_80039630;
    extern Player_80039630 Player_work;
    extern Camera_80039630 Camera_work;
    extern s32 Camera_follow_distance;
    extern u8 Camera_locked;
    extern u8 Camera_zoom_step;
    extern u8 Camera_aim_state;
    extern s8 Camera_blend;

    if (Camera_zoom_step != 0) {
        Camera_work.pitch = pitch;
        return;
    }
    if (Camera_locked != 0) {
        return;
    }
    if (Camera_aim_state == 0) {
        Camera_work.blend = 0x40;
        Camera_follow_distance = 0x200;
        Camera_work.oldDistance = Camera_work.distance;
        Camera_work.oldPitch = Camera_work.pitch;
        Camera_work.oldTarget = Camera_work.target;
        Camera_work.newDistance = 400;
        Camera_work.newPitch = pitch;
        Camera_work.newTarget = Camera_work.target;
        Camera_work.height = 0xD2;
        Camera_work.newTarget.y = Player_work.y - 0xD2;
        Camera_work.aim = 3;
        Camera_work.blendStep = -8;
        Camera_work.oldAngle = Camera_work.newAngle = Camera_work.angle;
    } else if (Camera_aim_state == 3) {
        Camera_work.pitch = pitch;
        Camera_work.newPitch = pitch;
        if (Camera_blend <= 0) {
            Camera_work.target.x = Player_work.x;
            Camera_work.target.y = Player_work.y - Camera_work.height;
            Camera_work.target.z = Player_work.z;
        }
    }
}

