#include "common.h"

/* Keep these routines in link order. */
/* Starts or holds the raised camera view at the requested distance. */
void func_80039630(s32 distance) {
    typedef struct { s32 x, y, z, pad; } Vector_80039630;
    typedef struct {
        u8 active;          /* 00 */
        u8 lock;            /* 01 */
        u8 unk2;
        u8 unk3;
        u8 unk4;
        u8 unk5;
        u8 zoomStep;        /* 06 */
        u8 drop;            /* 07 */
        u8 mode;            /* 08 */
        s8 modeStep;        /* 09 */
        s8 blend;           /* 0A */
        u8 padB;
        s32 distance;       /* 0C */
        s32 angle;          /* 10 */
        s32 pitch;          /* 14 */
        s32 unk18, unk1C, unk20;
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
    extern s32 D_80097D2C;
    extern u8 D_800A3959;
    extern u8 D_800A395E;
    extern u8 D_800A3960;
    extern s8 D_800A3962;

    if (D_800A395E != 0) {
        Camera_work.pitch = distance;
        return;
    }
    if (D_800A3959 != 0) {
        return;
    }
    if (D_800A3960 == 0) {
        Camera_work.blend = 0x40;
        D_80097D2C = 0x200;
        Camera_work.oldDistance = Camera_work.distance;
        Camera_work.oldPitch = Camera_work.pitch;
        Camera_work.oldTarget = Camera_work.target;
        Camera_work.newDistance = 400;
        Camera_work.newPitch = distance;
        Camera_work.newTarget = Camera_work.target;
        Camera_work.height = 0xD2;
        Camera_work.newTarget.y = Player_work.y - 0xD2;
        Camera_work.mode = 3;
        Camera_work.modeStep = -8;
        Camera_work.oldAngle = Camera_work.newAngle = Camera_work.angle;
    } else if (D_800A3960 == 3) {
        Camera_work.pitch = distance;
        Camera_work.newPitch = distance;
        if (D_800A3962 <= 0) {
            Camera_work.target.x = Player_work.x;
            Camera_work.target.y = Player_work.y - Camera_work.height;
            Camera_work.target.z = Player_work.z;
        }
    }
}

