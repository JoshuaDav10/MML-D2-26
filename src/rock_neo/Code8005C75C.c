#include "common.h"

/* Keep these routines in link order. */
/* Mode 0 of the status display's life panel: recharges the life shield. While the shield is down but not broken,
 * counts the frames, those in a row with the alert mark lit and those in a row with the player at rest. The
 * shield comes back (Pl_shield_restore) after 150 frames, 90 at rest, or 60 at rest with the mark lit for 60. */
void Pl_shield_recharge_run(void *arg) {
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
    u8 *panel = arg;

    if (panel[0xF] == 0) {
        Player_8005C75C *player = (Player_8005C75C *)&Player_work;

        if (panel[0xD] == 1 || panel[0xD] == 2) {
            (*(u16 *)(panel + 0x18))++;
            if (panel[0xC] != 0) {
                panel[0xA]++;
            } else {
                panel[0xA] = 0;
            }
            if (player->x == player->lastX && player->y == player->lastY) {
                panel[0xB]++;
            } else {
                panel[0xB] = 0;
            }
        }
        if (*(s16 *)(panel + 0x18) >= 0x96 || *(s8 *)(panel + 0xB) >= 0x5A
            || (*(s8 *)(panel + 0xA) >= 0x3C && *(s8 *)(panel + 0xB) >= 0x3C)) {
            Pl_shield_restore();
        }
    }
}

