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
    extern Camera_80039630 D_800A3958;
    extern s32 D_80097D2C;
    extern u8 D_800A3959;
    extern u8 D_800A395E;
    extern u8 D_800A3960;
    extern s8 D_800A3962;

    if (D_800A395E != 0) {
        D_800A3958.pitch = distance;
        return;
    }
    if (D_800A3959 != 0) {
        return;
    }
    if (D_800A3960 == 0) {
        D_800A3958.blend = 0x40;
        D_80097D2C = 0x200;
        D_800A3958.oldDistance = D_800A3958.distance;
        D_800A3958.oldPitch = D_800A3958.pitch;
        D_800A3958.oldTarget = D_800A3958.target;
        D_800A3958.newDistance = 400;
        D_800A3958.newPitch = distance;
        D_800A3958.newTarget = D_800A3958.target;
        D_800A3958.height = 0xD2;
        D_800A3958.newTarget.y = Player_work.y - 0xD2;
        D_800A3958.mode = 3;
        D_800A3958.modeStep = -8;
        D_800A3958.oldAngle = D_800A3958.newAngle = D_800A3958.angle;
    } else if (D_800A3960 == 3) {
        D_800A3958.pitch = distance;
        D_800A3958.newPitch = distance;
        if (D_800A3962 <= 0) {
            D_800A3958.target.x = Player_work.x;
            D_800A3958.target.y = Player_work.y - D_800A3958.height;
            D_800A3958.target.z = Player_work.z;
        }
    }
}

