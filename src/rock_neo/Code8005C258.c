#include "common.h"

/* Keep these routines in link order. */
/* Clears the six panels of the status display, turns on panels 0 and 1 and leaves
   the display in its shown state (5). */
void func_8005C258(void) {
    extern u8 Hud_panel_work[];
    extern u8 D_800BBD9C[];
    extern u8 Scene_work[];
    extern s32 D_80098AF0;
    extern s32 D_8009800C;
    extern s32 D_80098008;
    extern s32 D_8009801C;
    void func_800177CC();

    func_800177CC(Hud_panel_work, Hud_panel_work + 0xD4);
    Hud_panel_work[0] = 3;
    D_800BBD9C[0] = 3;
    D_80098AF0 = 0;
    D_8009800C = 5;
    Scene_work[0] = 0;
    D_80098008 = 0;
    D_8009801C = 0;
}

/* Runs the status display for one frame. When the scene byte turns on, the panels
   slide off the screen in 10 frames and stay undrawn; when it turns off they slide
   back. Then draws each panel that its flag bits ask for. */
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
    extern Panel_8005C2B8 Hud_panel_work[];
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

    func_8005C868(&Hud_panel_work[1]);
    if (Hud_panel_work[0].timerA > 0) {
        Hud_panel_work[0].timerA--;
    }
    if (Hud_panel_work[0].timerB > 0) {
        Hud_panel_work[0].timerB--;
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
        Hud_panel_work[0].visible = 1;
        Hud_panel_work[1].visible = 1;
        Hud_panel_work[2].visible = 1;
        Hud_panel_work[3].visible = 1;
        Hud_panel_work[4].visible = 1;
        Hud_panel_work[5].visible = 1;
        Hud_panel_work[0].x = 8;
        Hud_panel_work[0].y = 0x88;
        Hud_panel_work[1].x = 0x118;
        Hud_panel_work[1].y = 0xBE;
        Hud_panel_work[2].x = 0x120;
        Hud_panel_work[2].y = 0x10;
        Hud_panel_work[3].x = 0x120;
        Hud_panel_work[3].y = 0x10;
        Hud_panel_work[4].x = 0x120;
        Hud_panel_work[4].y = 0x10;
        Hud_panel_work[5].x = 0;
        Hud_panel_work[5].y = 0x18;
        D_80098014 = 8;
        D_80098018 = 0x60;
        D_8009801C = 1;
        break;
    case 1:
        if (D_80098010-- != 0) {
            shift = (10 - D_80098010) * 8;
            Hud_panel_work[0].x = 8 - shift;
            Hud_panel_work[1].x = shift + 0x118;
            Hud_panel_work[2].x = shift + 0x120;
            Hud_panel_work[3].x = shift + 0x120;
            Hud_panel_work[4].x = shift + 0x120;
            Hud_panel_work[5].x = -shift;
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
        Hud_panel_work[0].visible = 1;
        Hud_panel_work[1].visible = 1;
        Hud_panel_work[2].visible = 1;
        Hud_panel_work[3].visible = 1;
        Hud_panel_work[4].visible = 1;
        Hud_panel_work[5].visible = 1;
        hidden = -0x48;
        Hud_panel_work[0].x = hidden;
        Hud_panel_work[0].y = 0x88;
        Hud_panel_work[1].x = 0x168;
        Hud_panel_work[1].y = 0xBE;
        Hud_panel_work[2].x = 0x170;
        Hud_panel_work[2].y = 0x10;
        Hud_panel_work[3].x = 0x170;
        Hud_panel_work[3].y = 0x10;
        Hud_panel_work[4].x = 0x170;
        Hud_panel_work[4].y = 0x10;
        Hud_panel_work[5].x = -0x50;
        Hud_panel_work[5].y = 0x18;
        D_80098014 = hidden;
        break;
    case 4:
        if (D_80098010-- != 0) {
            shift = D_80098010 * 8;
            Hud_panel_work[0].x = 8 - shift;
            Hud_panel_work[1].x = shift + 0x118;
            Hud_panel_work[2].x = shift + 0x120;
            Hud_panel_work[3].x = shift + 0x120;
            Hud_panel_work[4].x = shift + 0x120;
            Hud_panel_work[5].x = -shift;
            D_80098014 = 8 - shift;
        } else {
            D_8009800C = 5;
        }
        break;
    case 5:
        Hud_panel_work[0].visible = 0;
        Hud_panel_work[1].visible = 0;
        Hud_panel_work[2].visible = 0;
        Hud_panel_work[3].visible = 0;
        Hud_panel_work[4].visible = 0;
        Hud_panel_work[5].visible = 0;
        D_8009801C = 0;
        break;
    }
    if (Hud_panel_work[0].flags & 1) {
        func_8005C720(&Hud_panel_work[0]);
    }
    if (Hud_panel_work[0].flags & 2) {
        func_8005C9BC(&Hud_panel_work[0]);
    }
    if (Player_work.showWeapon != 0 && (Hud_panel_work[1].flags & 2)) {
        func_8005CCF4(&Hud_panel_work[1]);
    }
    for (i = 0; i < 3; i++) {
        if (Hud_panel_work[i + 2].flags & 1) {
            func_8005C978(&Hud_panel_work[i + 2]);
        }
        if (Hud_panel_work[i + 2].flags & 2) {
            func_8005CEFC(&Hud_panel_work[i + 2]);
        }
    }
    if (Hud_panel_work[5].flags & 2) {
        func_8005D0FC(&Hud_panel_work[5]);
    }
}

