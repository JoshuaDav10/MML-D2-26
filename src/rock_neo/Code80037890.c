#include "common.h"

/* Keep these routines in link order. */
/* Burst a breakable object: shake the camera and throw two rings of debris. */
void func_80037890(s32 big, s32 small, u16 id) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80037890;
    typedef struct { u8 pad0[0xC]; SVec_80037890 off; u32 size; } Info_80037890;
    typedef struct { Info_80037890 *info; s32 pad[2]; } Ref_80037890;
    typedef struct { SVec_80037890 pos; s32 pad; } Rec_80037890;
    extern Ref_80037890 D_8015C008[];
    extern Rec_80037890 STAGE_IDX_LOAD_ADDRESS[];
    void Swing_Camera2();
    u8 *func_80031618();
    s32 rand();
    s32 rcos();
    s32 rsin();
    SVec_80037890 pos;
    SVec_80037890 off;
    s32 radius;
    u32 height;
    s32 stepBig;
    s32 stepSmall;
    s32 countBig;
    s32 countSmall;
    u8 *spark;
    u32 r;
    s32 angle;
    u32 i;
    Info_80037890 *info;

    info = D_8015C008[id].info;
    off = info->off;
    radius = info->size;
    pos = STAGE_IDX_LOAD_ADDRESS[id].pos;
    height = radius & 0xFFFF;
    radius = (u32)radius >> 17;
    pos.vx += off.vx;
    pos.vy += off.vy >> 1;
    pos.vz += off.vz;
    Swing_Camera2(0x1E, 0x3E8, 0x1388, &pos);
    stepBig = 0x1000 >> (big - 1);
    countBig = 1 << (big - 1);
    stepSmall = 0x1000 >> (small - 1);
    countSmall = 1 << (small - 1);
    if (big != 0) {
        for (i = 0; i < countBig; i++) {
            spark = func_80031618();
            if (spark != 0) {
                spark[0] = 5;
                spark[2] = 0x80;
                spark[3] = 2;
                r = rand();
                angle = i * stepBig - (r & 0x1F);
                if (countBig == 1) {
                    radius = 0;
                }
                *(s16 *)(spark + 0x38) = pos.vx + ((u32)(rcos(angle) * radius) >> 12);
                *(s16 *)(spark + 0x3A) = pos.vy - ((u32)(((r & 0xFF) + ((r >> 7) & 0xFF) - 0x100) * (height >> 1)) >> 8);
                *(s16 *)(spark + 0x3C) = pos.vz + ((u32)(rsin(angle) * radius) >> 12);
            }
        }
    }
    if (small != 0) {
        for (i = 0; i < countSmall; i++) {
            spark = func_80031618();
            if (spark != 0) {
                spark[2] = 0x83;
                spark[0] = 1;
                spark[3] = 2;
                r = rand();
                angle = i * stepSmall - (r & 0x1F);
                if (countSmall == 1) {
                    radius = 0;
                }
                *(s16 *)(spark + 0x1C) = pos.vx + ((u32)(rcos(angle) * radius) >> 12);
                *(s16 *)(spark + 0x1E) = pos.vy - ((u32)(((r & 0xFF) + ((r >> 7) & 0xFF) - 0x100) * (height >> 1)) >> 8);
                *(s16 *)(spark + 0x20) = pos.vz + ((u32)(rsin(angle) * radius) >> 12);
            }
        }
    }
}

/* Return the life left on the breakable object a hit code names, or -1. */
s32 func_80037BB4(s32 hit) {
    typedef struct { u16 life; u16 pad[5]; } Life_80037BB4;
    extern Life_80037BB4 D_8015C006[];
    s32 life;

    if (hit > 0 && (u16)hit <= 0x7FFFu) {
        life = D_8015C006[(u16)hit].life & 0xFFF;
        if (life == 0) {
            return 0;
        }
        if (hit & 0xF0000) {
            return life;
        }
    }
    return -1;
}

