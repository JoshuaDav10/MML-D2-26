#include "common.h"

/* Keep these routines in link order. */
/* Clears the six panels of the status display, turns on panels 0 and 1 and leaves
   the display in its shown state (5). */
void Hud_reset(void) {
    extern u8 Hud_panel_work[];
    extern u8 Hud_panel1_state[];
    extern u8 Scene_work[];
    extern s32 Hud_bar_count;
    extern s32 Hud_slide_state;
    extern s32 Hud_scene_last;
    extern s32 Area_map_mini_placed;
    void func_800177CC();

    func_800177CC(Hud_panel_work, Hud_panel_work + 0xD4);
    Hud_panel_work[0] = 3;
    Hud_panel1_state[0] = 3;
    Hud_bar_count = 0;
    Hud_slide_state = 5;
    Scene_work[0] = 0;
    Hud_scene_last = 0;
    Area_map_mini_placed = 0;
}

/* Runs the status display for one frame. When the scene byte turns on, the panels
   slide off the screen in 10 frames and stay undrawn; when it turns off they slide
   back. Then draws each panel that its flag bits ask for. */
void Hud_run(void) {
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
    extern s32 Hud_scene_last;
    extern s32 Hud_slide_state;
    extern s32 Hud_slide_frames;
    extern s32 Area_map_mini_x;
    extern s32 Area_map_mini_y;
    extern s32 Area_map_mini_placed;
    extern s32 Hud_drawn_bits;
    void Hud_life_run();
    void Hud_weapon_run();
    void Hud_bar_run();
    void Hud_life_draw();
    void Hud_ammo_draw();
    void Hud_bar_draw();
    void Hud_stage_gauge_draw();
    s32 shift;
    s32 hidden;
    u32 i;

    Hud_weapon_run(&Hud_panel_work[1]);
    if (Hud_panel_work[0].timerA > 0) {
        Hud_panel_work[0].timerA--;
    }
    if (Hud_panel_work[0].timerB > 0) {
        Hud_panel_work[0].timerB--;
    }
    Hud_drawn_bits = 0;
    if (Hud_scene_last != Scene_work[0]) {
        if (Hud_scene_last != 0) {
            Hud_slide_state = 3;
        } else {
            Hud_slide_state = 0;
        }
    }
    Hud_scene_last = Scene_work[0];
    switch (Hud_slide_state) {
    case 0:
    default:
        Hud_slide_frames = 10;
        Hud_slide_state = 1;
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
        Area_map_mini_x = 8;
        Area_map_mini_y = 0x60;
        Area_map_mini_placed = 1;
        break;
    case 1:
        if (Hud_slide_frames-- != 0) {
            shift = (10 - Hud_slide_frames) * 8;
            Hud_panel_work[0].x = 8 - shift;
            Hud_panel_work[1].x = shift + 0x118;
            Hud_panel_work[2].x = shift + 0x120;
            Hud_panel_work[3].x = shift + 0x120;
            Hud_panel_work[4].x = shift + 0x120;
            Hud_panel_work[5].x = -shift;
            Area_map_mini_x = 8 - shift;
        } else {
            Hud_slide_state = 2;
        }
        break;
    case 2:
        return;
    case 3:
        Hud_slide_frames = 10;
        Hud_slide_state = 4;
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
        Area_map_mini_x = hidden;
        break;
    case 4:
        if (Hud_slide_frames-- != 0) {
            shift = Hud_slide_frames * 8;
            Hud_panel_work[0].x = 8 - shift;
            Hud_panel_work[1].x = shift + 0x118;
            Hud_panel_work[2].x = shift + 0x120;
            Hud_panel_work[3].x = shift + 0x120;
            Hud_panel_work[4].x = shift + 0x120;
            Hud_panel_work[5].x = -shift;
            Area_map_mini_x = 8 - shift;
        } else {
            Hud_slide_state = 5;
        }
        break;
    case 5:
        Hud_panel_work[0].visible = 0;
        Hud_panel_work[1].visible = 0;
        Hud_panel_work[2].visible = 0;
        Hud_panel_work[3].visible = 0;
        Hud_panel_work[4].visible = 0;
        Hud_panel_work[5].visible = 0;
        Area_map_mini_placed = 0;
        break;
    }
    if (Hud_panel_work[0].flags & 1) {
        Hud_life_run(&Hud_panel_work[0]);
    }
    if (Hud_panel_work[0].flags & 2) {
        Hud_life_draw(&Hud_panel_work[0]);
    }
    if (Player_work.showWeapon != 0 && (Hud_panel_work[1].flags & 2)) {
        Hud_ammo_draw(&Hud_panel_work[1]);
    }
    for (i = 0; i < 3; i++) {
        if (Hud_panel_work[i + 2].flags & 1) {
            Hud_bar_run(&Hud_panel_work[i + 2]);
        }
        if (Hud_panel_work[i + 2].flags & 2) {
            Hud_bar_draw(&Hud_panel_work[i + 2]);
        }
    }
    if (Hud_panel_work[5].flags & 2) {
        Hud_stage_gauge_draw(&Hud_panel_work[5]);
    }
}

