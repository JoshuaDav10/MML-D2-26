#include "common.h"

/* EVE_WORK field offsets recovered from the ST1A asm; names from Capcom's own
   eve19.c (left uncompiled in the JP/PSP ST1E.BIN, documented on TCRF).
   Only the fields eve19 touches are typed so far. */
typedef struct EVE_WORK {
    u8 pad0[0x3];    /* 0x00 */
    u8 type;         /* 0x03 — lbu, indexes eve19_main_tbl */
    u8 pad4[0x4];    /* 0x04 */
    u8 routine_0;    /* 0x08 — lbu, indexes eve19_move_tbl */
    u8 routine_1;    /* 0x09 */
    u8 routine_2;    /* 0x0A */
    u8 padB[0x1C - 0xB];
    u32 eve_free[1]; /* 0x1C — compared with sltiu, so unsigned */
} EVE_WORK;

typedef struct CHECK_BLOCK {
    s8 x;   /* 0x0 */
    s8 z;   /* 0x1 */
    u8 dx;  /* 0x2 */
    u8 dz;  /* 0x3 */
} CHECK_BLOCK;

typedef struct SVECTOR_ { s16 vx, vy, vz, pad; } SVECTOR_;

extern struct { u8 pad0[0x14]; SVECTOR_ pos; } Player_work[]; /* base 0x800B51B0, pos @ +0x14 = 0x800B51C4 */
extern u8 Camera_swing; /* byte 7 of the camera record at Camera_work: its routine_3 (splat name) */
void Swing_Camera2(s32 a, s32 b, s32 c, SVECTOR_ *p);

extern void (*eve19_move_tbl[])(EVE_WORK *evp);
extern void (*eve19_main_tbl[])(EVE_WORK *evp);
void Close_EVE_WORK(EVE_WORK *evp);
s32 check_block(EVE_WORK *evp, CHECK_BLOCK *cbp);
s32 check_swing_camera(EVE_WORK *evp);

extern u32 Moji_flag;                 /* engine, 0x80098A58 */
extern u16 D_800C1C8A[];              /* eve19_check_flag — ARRAY extern: target
                                         materializes the address (lui+addiu), which per
                                         LESSONS means unsized array, not scalar */
extern u16 Small_obj36_open_request;                /* st1a_console_flag */
extern u8  Player_status_flag[];              /* Player_work[0].status_flag (base+0xBD) */
s32  Sce_flag_test(s32 id);
void Sce_flag_on(s32 id);
void Sound_call(s32 req_no, s32 pos_xy, s32 pos_z);
s32  MojiTaskExec2(s32 task_no, s32 mess_no);

#define eve19_check_flag   D_800C1C8A[0]
#define st1a_console_flag  Small_obj36_open_request
#define pl_status_flag     Player_status_flag[0]

#define MOJI_TASK0_ON 0x8000000
#define MOJI_TASK4_ON 0x800000
#define PL_STATUS_CONTROL_OFF 0x40

#define OPEN_SUB_GATE_FLAG    0x56
#define JUNO_ENTER_DEMO_FLAG  0x35
#define JUNO_BOX_CHECK_FLAG   0x604
#define ST1A_DIFFRACTER_FLAG  0x6D

#define FLG_EXE_EV43  0x01
#define FLG_MES_B7F   0x04
#define FLG_MES_B5F   0x08
#define FLG_MES_B3F   0x10
#define FLG_MES_B1F   0x20
#define FLG_OPEN_SUB  0x40

#define MES_OPEN_SUB_0 0x01
#define MES_B5F        0x06
#define MES_B1F        0x07
#define MES_B3F        0x08
#define MES_B8F        0x1B
#define MES_OPEN_SUB_1 0x1D

#define SE_MAIN_CHIKA_YURE      0x208
#define SE_MAIN_CHIKA_YURE_STOP 0x209

#define R0_MAIN 0
#define R0_END  1

/* Entry of event work 0x19: runs the routine of its mode (byte 8). */
void StXX_eve19_move(EVE_WORK *evp) {
    eve19_move_tbl[evp->routine_0](evp);
}

/* Mode 0: runs the routine its variant (byte 3) picks; they are named by area number. */
void eve19_main(EVE_WORK *evp) {
    eve19_main_tbl[evp->type](evp);
}

/* Closes the event work. */
void eve19_end(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

/* Unless story flag 0x56 is set: when check flag 0x40 is raised, stops the player and shows
 * message 1. If flag 0x56 is set when it closes, shakes the screen with sound 0x208 and shows
 * message 0x1D; if not, gives control back and waits again. */
void eve19_main_area_00(EVE_WORK *evp) {
    switch (evp->routine_1) {
    case 0:
        if (Sce_flag_test(OPEN_SUB_GATE_FLAG)) {
            evp->routine_0 = R0_END;
        } else {
            evp->routine_1++;
        }
        break;
    case 1:
        if (eve19_check_flag & FLG_OPEN_SUB) {
            evp->routine_1++;
        }
        break;
    case 2:
        if (!(Moji_flag & MOJI_TASK0_ON)) {
            MojiTaskExec2(0, MES_OPEN_SUB_0);
            eve19_check_flag &= ~FLG_OPEN_SUB;
            pl_status_flag |= PL_STATUS_CONTROL_OFF;
            evp->routine_1++;
        }
        break;
    case 3:
        if (!(Moji_flag & MOJI_TASK0_ON)) {
            if (Sce_flag_test(OPEN_SUB_GATE_FLAG)) {
                Sound_call(SE_MAIN_CHIKA_YURE, 0, 0);
                evp->routine_1++;
                evp->routine_2 = 0;
                evp->eve_free[0] = 0;
            } else {
                pl_status_flag &= ~PL_STATUS_CONTROL_OFF;
                evp->routine_1 = 1;
            }
        }
        break;
    case 4:
        if (check_swing_camera(evp)) {
            Sound_call(SE_MAIN_CHIKA_YURE_STOP, 0, 0);
            evp->routine_1++;
        }
        break;
    case 5:
        if (!(Moji_flag & MOJI_TASK0_ON)) {
            st1a_console_flag = 1;
            MojiTaskExec2(0, MES_OPEN_SUB_1);
            evp->routine_1++;
        }
        break;
    case 6:
        if (!(Moji_flag & MOJI_TASK0_ON)) {
            pl_status_flag &= ~PL_STATUS_CONTROL_OFF;
            evp->routine_0 = R0_END;
        }
        break;
    }
}

/* Raises check flag 1 once the player stands in the box (or at once if flag 0x35 is set); on
 * entering the box it also sets story flag 0x604. */
void eve19_main_area_01(EVE_WORK *evp) {
    CHECK_BLOCK check_block_data = {0xfe, 0xfe, 0x04, 0x01};

    if (Sce_flag_test(JUNO_ENTER_DEMO_FLAG)) {
        eve19_check_flag |= FLG_EXE_EV43;
        evp->routine_0 = R0_END;
        return;
    }
    if (check_block(evp, &check_block_data)) {
        Sce_flag_on(JUNO_BOX_CHECK_FLAG);
        eve19_check_flag |= FLG_EXE_EV43;
        evp->routine_0 = R0_END;
    }
}

/* Once only (story flag 0x6D): when the player stays in the box until no message is up, shows
 * message 0x1B with the player stopped. */
void eve19_main_area_02(EVE_WORK *evp) {
    CHECK_BLOCK check_block_data = {0x0a, 0xfa, 0x03, 0x01};

    switch (evp->routine_1) {
    case 0:
        if (Sce_flag_test(ST1A_DIFFRACTER_FLAG)) {
            evp->routine_0 = R0_END;
            return;
        }
        if (check_block(evp, &check_block_data)) {
            evp->routine_1++;
        }
        break;
    case 1:
        if (!(Moji_flag & MOJI_TASK0_ON)) {
            if (check_block(evp, &check_block_data)) {
                evp->routine_1++;
            } else {
                evp->routine_1 = 0;
            }
        }
        break;
    case 2:
        MojiTaskExec2(0, MES_B8F);
        pl_status_flag |= PL_STATUS_CONTROL_OFF;
        Sce_flag_on(ST1A_DIFFRACTER_FLAG);
        evp->routine_1++;
        break;
    case 3:
        if (!(Moji_flag & MOJI_TASK0_ON)) {
            pl_status_flag &= (~PL_STATUS_CONTROL_OFF);
            evp->routine_0 = R0_END;
        }
        break;
    }
}

/* Shows message 6 once when the player is in the box; not if flag 0x56 is set. */
void eve19_main_area_05(EVE_WORK *evp) {
    CHECK_BLOCK check_block_data = {0xfb, 0xea, 0x01, 0x01};

    switch (evp->routine_1) {
    case 0:
        if ((eve19_check_flag & FLG_MES_B5F) || Sce_flag_test(OPEN_SUB_GATE_FLAG)) {
            eve19_check_flag |= FLG_MES_B5F;
            evp->routine_0 = R0_END;
            return;
        }
        if (check_block(evp, &check_block_data)) {
            evp->routine_1++;
        }
        break;
    case 1:
        if (!(Moji_flag & MOJI_TASK4_ON)) {
            if (check_block(evp, &check_block_data)) {
                evp->routine_1++;
            } else {
                evp->routine_1 = 0;
            }
        }
        break;
    case 2:
        MojiTaskExec2(4, MES_B5F);
        eve19_check_flag |= FLG_MES_B5F;
        evp->routine_1++;
        break;
    case 3:
        if (!(Moji_flag & MOJI_TASK4_ON)) {
            evp->routine_0 = R0_END;
        }
        break;
    }
}

/* Shows message 8 once when the player is in the box; not if flag 0x56 is set. */
void eve19_main_area_06(EVE_WORK *evp) {
    CHECK_BLOCK check_block_data = {0x01, 0xfa, 0x01, 0x01};

    switch (evp->routine_1) {
    case 0:
        if ((eve19_check_flag & FLG_MES_B3F) || Sce_flag_test(OPEN_SUB_GATE_FLAG)) {
            eve19_check_flag |= FLG_MES_B3F;
            evp->routine_0 = R0_END;
            return;
        }
        if (check_block(evp, &check_block_data)) {
            evp->routine_1++;
        }
        break;
    case 1:
        if (!(Moji_flag & MOJI_TASK4_ON)) {
            if (check_block(evp, &check_block_data)) {
                evp->routine_1++;
            } else {
                evp->routine_1 = 0;
            }
        }
        break;
    case 2:
        MojiTaskExec2(4, MES_B3F);
        eve19_check_flag |= FLG_MES_B3F;
        evp->routine_1++;
        break;
    case 3:
        if (!(Moji_flag & MOJI_TASK4_ON)) {
            evp->routine_0 = R0_END;
        }
        break;
    }
}

/* Shows message 7 once when the player is in the box; with flag 0x56 set it only marks the
 * message as shown, together with check flag 4. */
void eve19_main_area_09(EVE_WORK *evp) {
    CHECK_BLOCK check_block_data = {0xfb, 0x24, 0x01, 0x01};

    switch (evp->routine_1) {
    case 0:
        if (eve19_check_flag & FLG_MES_B1F) {
            evp->routine_0 = R0_END;
            return;
        } else if (Sce_flag_test(OPEN_SUB_GATE_FLAG)) {
            eve19_check_flag |= (FLG_MES_B1F | FLG_MES_B7F);
            evp->routine_0 = R0_END;
            return;
        }
        if (check_block(evp, &check_block_data)) {
            evp->routine_1++;
        }
        break;
    case 1:
        if (!(Moji_flag & MOJI_TASK4_ON)) {
            if (check_block(evp, &check_block_data)) {
                evp->routine_1++;
            } else {
                evp->routine_1 = 0;
            }
        }
        break;
    case 2:
        MojiTaskExec2(4, MES_B1F);
        eve19_check_flag |= FLG_MES_B1F;
        evp->routine_1++;
        break;
    case 3:
        if (!(Moji_flag & MOJI_TASK4_ON)) {
            evp->routine_0 = R0_END;
        }
        break;
    }
}

/* For variants with nothing to do: goes to mode 1. */
void eve19_main_dummy(EVE_WORK *evp) {
    evp->routine_0 = R0_END;
}

/* 1 when the player's map cell (x and z divided by 0x200) is inside the box: corner x and z and
 * size dx and dz. */
s32 check_block(EVE_WORK *evp, CHECK_BLOCK *cbp) {
    if (((u16)((s8)(Player_work[0].pos.vx >> 9) - cbp->x) < (u16)cbp->dx) &&
        ((u16)((s8)(Player_work[0].pos.vz >> 9) - cbp->z) < (u16)cbp->dz)) {
        return 1;
    } else {
        return 0;
    }
}

/* Shakes the camera at the player, starting again each time the swing dies out until 90 frames
 * have passed; then returns 1. */
s32 check_swing_camera(EVE_WORK *evp) {
    s32 ret = 0;

    switch (evp->routine_2) {
    case 0:
        Swing_Camera2(4, 512, 1024, &Player_work[0].pos);
        evp->routine_2++;
        break;
    case 1:
        if (Camera_swing == 0) {
            if (evp->eve_free[0] >= 90) {
                ret = 1;
            } else {
                evp->routine_2 = 0;
            }
        }
        break;
    }
    evp->eve_free[0]++;
    return ret;
}
