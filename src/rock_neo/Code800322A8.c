#include "common.h"

/* Animation/sequence actor. Layout derived from this function plus func_80032488,
 * func_80033A28 and func_8003346C, which share it. No header type exists yet; both
 * single-function TUs declare it locally rather than couple through include/. */
typedef struct {
    u8 b0;
    u8 cnt;
    u8 b2;
    s8 code;
    u32 w4;
} SEQ_CMD; /* 8 bytes */

/* The 0xA5 tick counter overlaps byte 1 of the 0xA4 command word — the union is
 * mandatory, not stylistic: func_80032488 decrements 0xA5 while this function stores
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

void func_80033A28(SEQ_WORK *);
void func_8003346C(SEQ_WORK *);

/* Select sequence `idx` and seek to command `sub`. */
void func_800322A8(SEQ_WORK *m, s32 idx, s32 sub) {
    SEQ_CMD *b;

    /* Store order is load-bearing: base must be written before idx, and `b + sub` must be
     * recomputed rather than read back from m->base, or a reload of 0x94 appears. */
    m->base = b = m->tbl[idx];
    m->idx = idx;
    m->cur = b + sub;
    m->cc.w = *(u32 *)(b + sub);

    func_80033A28(m);
    func_8003346C(m);
}
