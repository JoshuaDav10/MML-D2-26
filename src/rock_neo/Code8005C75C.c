#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 0 of the status display's life panel: recharges the life shield. While the shield is down but not broken,
 * counts the frames, those in a row with the alert mark lit and those in a row with the player at rest. The
 * shield comes back (Pl_shield_restore) after 150 frames, 90 at rest, or 60 at rest with the mark lit for 60. */
void Pl_shield_recharge_run(LIFE_PANEL *arg) {
    typedef struct {
        u8 pad0[0x14];
        s32 x;
        s16 y;
        u8 pad1A[0x12];
        s32 lastX;
        s16 lastY;
    } Player_8005C75C;
    extern s32 Player_work;
    void Pl_shield_restore();
    LIFE_PANEL *panel = arg;

    if (panel->shield_broken == 0 /* the shield is not broken */) {
        Player_8005C75C *player = (Player_8005C75C *)&Player_work;

        if (panel->shield_state == 1 || panel->shield_state == 2) {
            (panel->down_frames)++;
            if (panel->alert_lit != 0) {
                panel->alert_frames++;
            } else {
                panel->alert_frames = 0;
            }
            if (player->x == player->lastX && player->y == player->lastY) {
                panel->rest_frames++;
            } else {
                panel->rest_frames = 0;
            }
        }
        if ((s16)panel->down_frames >= 0x96 || (s8)panel->rest_frames >= 0x5A
            || ((s8)panel->alert_frames >= 0x3C && (s8)panel->rest_frames >= 0x3C)) {
            Pl_shield_restore();
        }
    }
}

