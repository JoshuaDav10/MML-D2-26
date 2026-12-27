#include "common.h"

/* Animation/sequence actor. Layout derived from this function plus Obj_anim_step,
 * Obj_pose_unpack and Obj_model_build_yaw, which share it. No header type exists yet; both
 * single-function TUs declare it locally rather than couple through include/. */
typedef struct {
    u8 b0;
    u8 cnt;
    u8 b2;
    s8 code;
    u32 w4;
} SEQ_CMD; /* 8 bytes */

/* The 0xA5 tick counter overlaps byte 1 of the 0xA4 command word — the union is
 * mandatory, not stylistic: Obj_anim_step decrements 0xA5 while this function stores
 * the whole word at 0xA4. */
typedef union {
    u32 w;
    struct {
        u8 b0;
        s8 tick;
        u8 b2;
        s8 code;
    } b;
} SEQ_CUR;

typedef struct {
    char pad00[0x90];
    SEQ_CMD **tbl;  /* 0x90 — per-index sequence table */
    SEQ_CMD *base;  /* 0x94 — current sequence base    */
    SEQ_CMD *cur;   /* 0x98 — current command          */
    char pad9C[8];
    SEQ_CUR cc;     /* 0xA4 (tick at 0xA5)             */
    char padA8[4];
    u8 idx;         /* 0xAC — current sequence index   */
} SEQ_WORK;

void Obj_pose_unpack(SEQ_WORK *);
void Obj_model_build_yaw(SEQ_WORK *);

/* Starts animation `anim` of an object at step `step` and shows it at once: unpacks the
 * pose and builds the joint matrices from the object's heading. */
void Obj_anim_set(SEQ_WORK *actor, s32 anim, s32 step) {
    SEQ_CMD *steps;

    /* Store order is load-bearing: base must be written before anim, and `steps + step` must be
     * recomputed rather than read back from actor->base, or a reload of 0x94 appears. */
    actor->base = steps = actor->tbl[anim];
    actor->idx = anim;
    actor->cur = steps + step;
    actor->cc.w = *(u32 *)(steps + step);

    Obj_pose_unpack(actor);
    Obj_model_build_yaw(actor);
}
