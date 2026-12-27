#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK func_80039E50();
extern s32 D_80098670;
extern s32 D_80098674;
extern M2C_UNK Scene_work;

/* Ends a scripted camera shot begun by func_80039FAC: restores the two scene bytes it saved and
   sends the camera back behind the player. */
void func_80039E18(void) {
    M2C_FIELD(&Scene_work, s8 *, 1) = (s8) D_80098674;
    M2C_FIELD(&Scene_work, s8 *, 0) = (s8) D_80098670;
    func_80039E50();
}

/* Starts a camera move from the current view to the normal one behind the player, turning the short
   way round; the camera is released when the move ends (lock 2). */
M2C_UNK func_80039E50() {
    typedef struct { s32 x, y, z, pad; } Vector_80039E50;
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
        Vector_80039E50 target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_80039E50 oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_80039E50 newTarget; /* 88 */
    } Camera_80039E50;
    typedef struct { u8 pad[0x14]; s16 x, y, z; u8 pad1A[0x3C]; s16 angle; u8 pad58[0x3F5]; u8 flag; } Player_80039E50;
    extern Player_80039E50 Player_work;
    extern Camera_80039E50 D_800A3958;
    extern s32 D_80097D2C;

    D_800A3958.lock = 2;
    D_800A3958.blend = 0x40;
    D_800A3958.oldTarget = D_800A3958.target;
    D_80097D2C = 0x200;
    D_800A3958.height = 0x96;
    D_800A3958.newDistance = 0x200;
    D_800A3958.newPitch = 0x30;
    D_800A3958.modeStep = -4;
    D_800A3958.oldDistance = D_800A3958.distance;
    D_800A3958.newTarget.x = Player_work.x;
    D_800A3958.oldAngle = D_800A3958.angle & 0xFFF;
    Player_work.flag = 0;
    D_800A3958.oldPitch = D_800A3958.pitch;
    D_800A3958.newTarget.y = Player_work.y - 0x96;
    D_800A3958.newTarget.z = Player_work.z;
    D_800A3958.newAngle = (Player_work.angle + 0x800) & 0xFFF;
    if (D_800A3958.newAngle < D_800A3958.oldAngle) {
        s32 diff = D_800A3958.oldAngle - D_800A3958.newAngle;
        s32 wrapped = D_800A3958.oldAngle - 0x1000;

        if (D_800A3958.newAngle - wrapped < diff) {
            D_800A3958.newAngle += 0x1000;
        }
    } else {
        s32 diff = D_800A3958.newAngle - D_800A3958.oldAngle;
        s32 wrapped = D_800A3958.newAngle - 0x1000;

        if (D_800A3958.oldAngle - wrapped < diff) {
            D_800A3958.oldAngle += 0x1000;
        }
    }
}

/* Starts a scripted camera shot: marks a scene as running but with no routine (saves Scene_work bytes
   0 and 1, then sets them to 1 and 0xFF; func_80039E18 puts them back), then moves the
   camera to look at `target` from the given distance, angle and pitch. */
void func_80039FAC(void *target, s32 distance, s32 angle, s32 pitch) {
    /* The flag is Scene_work[1]. The original declares Scene_work as an array or a large struct. This
       file declares it as one word above, which would fold the address into each access, so the byte is
       reached from the end of the block in front of it. With "extern u8 Scene_work[];" at the top of the
       file, &Scene_work[1] gives the same instructions. */
    extern u8 Debug_work[];
    extern s32 D_80098670;
    extern s32 D_80098674;
    void func_80039FFC();
    u8 *flag = &Debug_work[0x39];
    s32 sub;
    s32 mode;

    sub = *flag;
    *flag = 0xFF;
    mode = *(u8 *)&Scene_work;
    *(u8 *)&Scene_work = 1;
    D_80098674 = sub;
    D_80098670 = mode;
    func_80039FFC(target, distance, angle, pitch);
}

/* Starts a camera move to look at `target` from the given distance, angle and pitch, turning the short
   way round, and holds that view (lock 1). */
void func_80039FFC(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039FFC;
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
        Vector_80039FFC target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_80039FFC oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_80039FFC newTarget; /* 88 */
    } Camera_80039FFC;
    typedef struct { u8 pad[0x14]; s16 x, y, z; u8 pad1A[0x3C]; s16 angle; u8 pad58[0x3F5]; u8 flag; } Player_80039FFC;
    extern Player_80039FFC Player_work;
    extern Camera_80039FFC D_800A3958;
    extern s32 D_80097D2C;

    D_800A3958.lock = 1;
    D_800A3958.blend = 0x40;
    D_800A3958.oldTarget = D_800A3958.target;
    D_800A3958.oldDistance = D_800A3958.distance;
    D_80097D2C = 0x200;
    D_800A3958.oldAngle = D_800A3958.angle & 0xFFF;
    angle &= 0xFFF;
    Player_work.flag = 0;
    D_800A3958.oldPitch = D_800A3958.pitch;
    D_800A3958.newTarget = *(Vector_80039FFC *)target;
    D_800A3958.newDistance = distance;
    D_800A3958.newAngle = angle;
    D_800A3958.newPitch = pitch;
    D_800A3958.modeStep = -4;
    if (D_800A3958.newAngle < D_800A3958.oldAngle) {
        s32 diff = D_800A3958.oldAngle - D_800A3958.newAngle;
        s32 wrapped = D_800A3958.oldAngle - 0x1000;

        if (D_800A3958.newAngle - wrapped < diff) {
            D_800A3958.newAngle += 0x1000;
        }
    } else {
        s32 diff = D_800A3958.newAngle - D_800A3958.oldAngle;
        s32 wrapped = D_800A3958.newAngle - 0x1000;

        if (D_800A3958.oldAngle - wrapped < diff) {
            D_800A3958.oldAngle += 0x1000;
        }
    }
}

