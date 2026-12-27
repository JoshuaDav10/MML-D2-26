#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 D_80097D2C;
extern s8 D_800A3959;
extern s8 D_800A3962;
extern s32 D_800A3964;
extern s32 D_800A3968;
extern s32 Camera_pitch;
extern s32 D_800A39A0;
extern s32 D_800A39A4;
extern s32 D_800A39A8;
extern s32 D_800A39B4;
extern s32 D_800A39C0;
extern s32 D_800A39C4;
extern s32 D_800A39C8;
extern s32 D_800A39E0;
extern s32 D_800A39E4;
extern s32 D_800A39E8;
extern M2C_UNK Player_work;

/* Snaps the game camera to its normal view behind the player, with no move in progress: the current,
   old and new targets all become the player's position. */
void Camera_reset(void) {
    Camera_pitch = 0x30;
    D_80097D2C = 0x200;
    D_800A3964 = 0x200;
    D_800A3962 = -1;
    D_800A3959 = 0;
    M2C_FIELD(&Player_work, s8 *, 0x44D) = 0;
    D_800A39B4 = 0x96;
    D_800A39E0 = (s32) M2C_FIELD(&Player_work, s16 *, 0x14);
    D_800A39C0 = (s32) M2C_FIELD(&Player_work, s16 *, 0x14);
    D_800A39A0 = (s32) M2C_FIELD(&Player_work, s16 *, 0x14);
    D_800A39E4 = (s32) M2C_FIELD(&Player_work, s16 *, 0x16);
    D_800A39C4 = (s32) M2C_FIELD(&Player_work, s16 *, 0x16);
    D_800A39A4 = (s32) M2C_FIELD(&Player_work, s16 *, 0x16);
    D_800A39E8 = (s32) M2C_FIELD(&Player_work, s16 *, 0x18);
    D_800A39C8 = (s32) M2C_FIELD(&Player_work, s16 *, 0x18);
    D_800A39A8 = (s32) M2C_FIELD(&Player_work, s16 *, 0x18);
    D_800A3968 = M2C_FIELD(&Player_work, s16 *, 0x56) + 0x800;
}

