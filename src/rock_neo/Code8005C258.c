#include "common.h"

/* Keep these routines in link order. */
/* Resets the message window state. */
void func_8005C258(void) {
    extern u8 D_800BBD78[];
    extern u8 D_800BBD9C[];
    extern u8 Scene_work[];
    extern s32 D_80098AF0;
    extern s32 D_8009800C;
    extern s32 D_80098008;
    extern s32 D_8009801C;
    void func_800177CC();

    func_800177CC(D_800BBD78, D_800BBD78 + 0xD4);
    D_800BBD78[0] = 3;
    D_800BBD9C[0] = 3;
    D_80098AF0 = 0;
    D_8009800C = 5;
    Scene_work[0] = 0;
    D_80098008 = 0;
    D_8009801C = 0;
}

/* Runs one frame of the status display: opens or closes its six panels, slides them and draws them. */
void func_8005C2B8(void) {
    typedef struct {
        u8 flags;
        u8 pad1[0xD];
        u8 visible;
        u8 padF[0x5];
        s16 x;
        s16 y;
        u8 pad18[0x4];
        s16 timerA;
        s16 timerB;
        u8 pad20[0x4];
    } Panel_8005C2B8;
    typedef struct {
        u8 pad0[0x171];
        s8 showWeapon;
        u8 pad172[0x8];
    } Player_8005C2B8;
    extern Panel_8005C2B8 D_800BBD78[];
    extern Player_8005C2B8 Player_work;
    extern u8 Scene_work[];
    extern s32 D_80098008;
    extern s32 D_8009800C;
    extern s32 D_80098010;
    extern s32 D_80098014;
    extern s32 D_80098018;
    extern s32 D_8009801C;
    extern s32 D_80098B18;
    void func_8005C720();
    void func_8005C868();
    void func_8005C978();
    void func_8005C9BC();
    void func_8005CCF4();
    void func_8005CEFC();
    void func_8005D0FC();
    s32 shift;
    s32 hidden;
    u32 i;

    func_8005C868(&D_800BBD78[1]);
    if (D_800BBD78[0].timerA > 0) {
        D_800BBD78[0].timerA--;
    }
    if (D_800BBD78[0].timerB > 0) {
        D_800BBD78[0].timerB--;
    }
    D_80098B18 = 0;
    if (D_80098008 != Scene_work[0]) {
        if (D_80098008 != 0) {
            D_8009800C = 3;
        } else {
            D_8009800C = 0;
        }
    }
    D_80098008 = Scene_work[0];
    switch (D_8009800C) {
    case 0:
    default:
        D_80098010 = 10;
        D_8009800C = 1;
        D_800BBD78[0].visible = 1;
        D_800BBD78[1].visible = 1;
        D_800BBD78[2].visible = 1;
        D_800BBD78[3].visible = 1;
        D_800BBD78[4].visible = 1;
        D_800BBD78[5].visible = 1;
        D_800BBD78[0].x = 8;
        D_800BBD78[0].y = 0x88;
        D_800BBD78[1].x = 0x118;
        D_800BBD78[1].y = 0xBE;
        D_800BBD78[2].x = 0x120;
        D_800BBD78[2].y = 0x10;
        D_800BBD78[3].x = 0x120;
        D_800BBD78[3].y = 0x10;
        D_800BBD78[4].x = 0x120;
        D_800BBD78[4].y = 0x10;
        D_800BBD78[5].x = 0;
        D_800BBD78[5].y = 0x18;
        D_80098014 = 8;
        D_80098018 = 0x60;
        D_8009801C = 1;
        break;
    case 1:
        if (D_80098010-- != 0) {
            shift = (10 - D_80098010) * 8;
            D_800BBD78[0].x = 8 - shift;
            D_800BBD78[1].x = shift + 0x118;
            D_800BBD78[2].x = shift + 0x120;
            D_800BBD78[3].x = shift + 0x120;
            D_800BBD78[4].x = shift + 0x120;
            D_800BBD78[5].x = -shift;
            D_80098014 = 8 - shift;
        } else {
            D_8009800C = 2;
        }
        break;
    case 2:
        return;
    case 3:
        D_80098010 = 10;
        D_8009800C = 4;
        D_800BBD78[0].visible = 1;
        D_800BBD78[1].visible = 1;
        D_800BBD78[2].visible = 1;
        D_800BBD78[3].visible = 1;
        D_800BBD78[4].visible = 1;
        D_800BBD78[5].visible = 1;
        hidden = -0x48;
        D_800BBD78[0].x = hidden;
        D_800BBD78[0].y = 0x88;
        D_800BBD78[1].x = 0x168;
        D_800BBD78[1].y = 0xBE;
        D_800BBD78[2].x = 0x170;
        D_800BBD78[2].y = 0x10;
        D_800BBD78[3].x = 0x170;
        D_800BBD78[3].y = 0x10;
        D_800BBD78[4].x = 0x170;
        D_800BBD78[4].y = 0x10;
        D_800BBD78[5].x = -0x50;
        D_800BBD78[5].y = 0x18;
        D_80098014 = hidden;
        break;
    case 4:
        if (D_80098010-- != 0) {
            shift = D_80098010 * 8;
            D_800BBD78[0].x = 8 - shift;
            D_800BBD78[1].x = shift + 0x118;
            D_800BBD78[2].x = shift + 0x120;
            D_800BBD78[3].x = shift + 0x120;
            D_800BBD78[4].x = shift + 0x120;
            D_800BBD78[5].x = -shift;
            D_80098014 = 8 - shift;
        } else {
            D_8009800C = 5;
        }
        break;
    case 5:
        D_800BBD78[0].visible = 0;
        D_800BBD78[1].visible = 0;
        D_800BBD78[2].visible = 0;
        D_800BBD78[3].visible = 0;
        D_800BBD78[4].visible = 0;
        D_800BBD78[5].visible = 0;
        D_8009801C = 0;
        break;
    }
    if (D_800BBD78[0].flags & 1) {
        func_8005C720(&D_800BBD78[0]);
    }
    if (D_800BBD78[0].flags & 2) {
        func_8005C9BC(&D_800BBD78[0]);
    }
    if (Player_work.showWeapon != 0 && (D_800BBD78[1].flags & 2)) {
        func_8005CCF4(&D_800BBD78[1]);
    }
    for (i = 0; i < 3; i++) {
        if (D_800BBD78[i + 2].flags & 1) {
            func_8005C978(&D_800BBD78[i + 2]);
        }
        if (D_800BBD78[i + 2].flags & 2) {
            func_8005CEFC(&D_800BBD78[i + 2]);
        }
    }
    if (D_800BBD78[5].flags & 2) {
        func_8005D0FC(&D_800BBD78[5]);
    }
}

