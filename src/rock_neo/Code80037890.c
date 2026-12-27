#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* The effects of map block `id` bursting: shakes the camera and throws two rings of debris effects
   (kinds 0x80 and 0x83) sized from the block's model. A ring has 1 << (n - 1) pieces for its
   argument n, and none when n is 0. */
void Map_break_debris(s32 ringA, s32 ringB, u16 id) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80037890;
    typedef struct { u8 pad0[0xC]; SVec_80037890 off; u32 size; } Info_80037890;
    typedef struct { Info_80037890 *info; s32 pad[2]; } Ref_80037890;
    typedef struct { SVec_80037890 pos; s32 pad; } Rec_80037890;
    extern Ref_80037890 Map_block_models[];
    extern Rec_80037890 STAGE_IDX_LOAD_ADDRESS[];
    void Swing_Camera2();
    u8 *Effect_alloc();
    s32 rand();
    s32 rcos();
    s32 rsin();
    SVec_80037890 pos;
    SVec_80037890 off;
    s32 radius;
    u32 height;
    s32 stepA;
    s32 stepB;
    s32 countA;
    s32 countB;
    EFFECT_WORK *debris;
    u32 r;
    s32 angle;
    u32 i;
    Info_80037890 *info;

    info = Map_block_models[id].info;
    off = info->off;
    radius = info->size;
    pos = STAGE_IDX_LOAD_ADDRESS[id].pos;
    height = radius & 0xFFFF;
    radius = (u32)radius >> 17;
    pos.vx += off.vx;
    pos.vy += off.vy >> 1;
    pos.vz += off.vz;
    Swing_Camera2(0x1E, 0x3E8, 0x1388, &pos);
    stepA = 0x1000 >> (ringA - 1);
    countA = 1 << (ringA - 1);
    stepB = 0x1000 >> (ringB - 1);
    countB = 1 << (ringB - 1);
    if (ringA != 0) {
        for (i = 0; i < countA; i++) {
            debris = Effect_alloc();
            if (debris != 0) {
                debris->flags = 5;
                debris->kind = 0x80;
                debris->variant = 2;
                r = rand();
                angle = i * stepA - (r & 0x1F);
                if (countA == 1) {
                    radius = 0;
                }
                M2C_FIELD(debris, s16 *, 0x38) = pos.vx + ((u32)(rcos(angle) * radius) >> 12);
                M2C_FIELD(debris, s16 *, 0x3A) = pos.vy - ((u32)(((r & 0xFF) + ((r >> 7) & 0xFF) - 0x100) * (height >> 1)) >> 8);
                M2C_FIELD(debris, s16 *, 0x3C) = pos.vz + ((u32)(rsin(angle) * radius) >> 12);
            }
        }
    }
    if (ringB != 0) {
        for (i = 0; i < countB; i++) {
            debris = Effect_alloc();
            if (debris != 0) {
                debris->kind = 0x83;
                debris->flags = 1;
                debris->variant = 2;
                r = rand();
                angle = i * stepB - (r & 0x1F);
                if (countB == 1) {
                    radius = 0;
                }
                M2C_FIELD(debris, s16 *, 0x1C) = pos.vx + ((u32)(rcos(angle) * radius) >> 12);
                M2C_FIELD(debris, s16 *, 0x1E) = pos.vy - ((u32)(((r & 0xFF) + ((r >> 7) & 0xFF) - 0x100) * (height >> 1)) >> 8);
                M2C_FIELD(debris, s16 *, 0x20) = pos.vz + ((u32)(rsin(angle) * radius) >> 12);
            }
        }
    }
}

/* The life left (low 12 bits) of the breakable map block that a map hit code names: 0 when it is
   used up, otherwise -1 unless the code has one of bits 0xF0000. -1 for codes that name no
   block. Copies of one routine in several stages pass their own object instead of the hit code and
   ignore the answer, which is then always -1. */
s32 Map_hit_life_get(s32 hit) {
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

