#include "common.h"
#include "rock_neo/scene_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
s32 Camera_return();
extern s32 Camera_shot_saved_active;
extern s32 Camera_shot_saved_number;
extern M2C_UNK Scene_work;

/* Ends a scripted camera shot begun by Camera_shot_start: restores the two scene bytes it saved and
   sends the camera back behind the player. */
void Camera_shot_end(void) {
    ((SCENE_WORK *)&Scene_work)->number = (s8) Camera_shot_saved_number;
    ((SCENE_WORK *)&Scene_work)->active = (s8) Camera_shot_saved_active;
    Camera_return();
}

/* Starts a camera move from the current view to the normal one behind the player, turning the short
   way round; the camera is released when the move ends (lock 2). */
s32 Camera_return() {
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
    extern Camera_80039E50 Camera_work;
    extern s32 Camera_follow_distance;

    Camera_work.lock = 2;
    Camera_work.blend = 0x40;
    Camera_work.oldTarget = Camera_work.target;
    Camera_follow_distance = 0x200;
    Camera_work.height = 0x96;
    Camera_work.newDistance = 0x200;
    Camera_work.newPitch = 0x30;
    Camera_work.modeStep = -4;
    Camera_work.oldDistance = Camera_work.distance;
    Camera_work.newTarget.x = Player_work.x;
    Camera_work.oldAngle = Camera_work.angle & 0xFFF;
    Player_work.flag = 0;
    Camera_work.oldPitch = Camera_work.pitch;
    Camera_work.newTarget.y = Player_work.y - 0x96;
    Camera_work.newTarget.z = Player_work.z;
    Camera_work.newAngle = (Player_work.angle + 0x800) & 0xFFF;
    if (Camera_work.newAngle < Camera_work.oldAngle) {
        s32 diff = Camera_work.oldAngle - Camera_work.newAngle;
        s32 wrapped = Camera_work.oldAngle - 0x1000;

        if (Camera_work.newAngle - wrapped < diff) {
            Camera_work.newAngle += 0x1000;
        }
    } else {
        s32 diff = Camera_work.newAngle - Camera_work.oldAngle;
        s32 wrapped = Camera_work.newAngle - 0x1000;

        if (Camera_work.oldAngle - wrapped < diff) {
            Camera_work.oldAngle += 0x1000;
        }
    }
}

/* Starts a scripted camera shot: marks a scene as running but with no routine (saves Scene_work bytes
   0 and 1, then sets them to 1 and 0xFF; Camera_shot_end puts them back), then moves the
   camera to look at `target` from the given distance, angle and pitch. */
void Camera_shot_start(void *target, s32 distance, s32 angle, s32 pitch) {
    /* The flag is Scene_work[1]. The original declares Scene_work as an array or a large struct. This
       file declares it as one word above, which would fold the address into each access, so the byte is
       reached from the end of the block in front of it. With "extern u8 Scene_work[];" at the top of the
       file, &Scene_work[1] gives the same instructions. */
    extern u8 Debug_work[];
    extern s32 Camera_shot_saved_active;
    extern s32 Camera_shot_saved_number;
    void Camera_move_to();
    u8 *flag = &Debug_work[0x39];
    s32 sub;
    s32 mode;

    sub = *flag;
    *flag = 0xFF;
    mode = *(u8 *)&Scene_work;
    *(u8 *)&Scene_work = 1;
    Camera_shot_saved_number = sub;
    Camera_shot_saved_active = mode;
    Camera_move_to(target, distance, angle, pitch);
}

/* Starts a camera move to look at `target` from the given distance, angle and pitch, turning the short
   way round, and holds that view (lock 1). */
void Camera_move_to(void *target, s32 distance, s32 angle, s32 pitch) {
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
    extern Camera_80039FFC Camera_work;
    extern s32 Camera_follow_distance;

    Camera_work.lock = 1;
    Camera_work.blend = 0x40;
    Camera_work.oldTarget = Camera_work.target;
    Camera_work.oldDistance = Camera_work.distance;
    Camera_follow_distance = 0x200;
    Camera_work.oldAngle = Camera_work.angle & 0xFFF;
    angle &= 0xFFF;
    Player_work.flag = 0;
    Camera_work.oldPitch = Camera_work.pitch;
    Camera_work.newTarget = *(Vector_80039FFC *)target;
    Camera_work.newDistance = distance;
    Camera_work.newAngle = angle;
    Camera_work.newPitch = pitch;
    Camera_work.modeStep = -4;
    if (Camera_work.newAngle < Camera_work.oldAngle) {
        s32 diff = Camera_work.oldAngle - Camera_work.newAngle;
        s32 wrapped = Camera_work.oldAngle - 0x1000;

        if (Camera_work.newAngle - wrapped < diff) {
            Camera_work.newAngle += 0x1000;
        }
    } else {
        s32 diff = Camera_work.newAngle - Camera_work.oldAngle;
        s32 wrapped = Camera_work.newAngle - 0x1000;

        if (Camera_work.oldAngle - wrapped < diff) {
            Camera_work.oldAngle += 0x1000;
        }
    }
}

