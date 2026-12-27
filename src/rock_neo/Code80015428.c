#include "common.h"

/* Keep these routines in link order. */
/* The title screen's actor show: makes sixteen actors of script set work+8, after
   300 frames closes all actors and moves to the next of nine sets, and starts
   again once no fade runs and the title state work[0] is 4, 5 or 6. */
void Title_show_update(u8 *work)
{
    extern s16 Screen_fade_state;
    extern u8 *Actor_alloc();
    extern void Obj_work_flag_change();
    s32 i;
    u8 *actor;

    switch (*(s16 *)(work + 0xA)) {
    case 0:
        if (Screen_fade_state == 0) {
            for (i = 0; i < 0x10; i++) {
                actor = Actor_alloc();
                if (actor != 0) {
                    actor[0] = 1;
                    actor[3] = i;
                    actor[2] = 0;
                    *(s16 *)(actor + 4) = 0;
                    *(s32 *)(actor + 0xC) = 0;
                    actor[0xC] = *(u16 *)(work + 8);
                }
            }
            *(s16 *)(work + 6) = 0x12C;
            (*(u16 *)(work + 0xA))++;
        }
        break;
    case 1:
        if (*(s16 *)(work + 6) == 0) {
            Obj_work_flag_change(2, 0x80);
            if ((s16)++(*(u16 *)(work + 8)) >= 9) {
                *(u16 *)(work + 8) = 0;
            }
            (*(u16 *)(work + 0xA))++;
        } else {
            (*(s16 *)(work + 6))--;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            if ((u32)(work[0] - 4) < 2 || (s8)work[0] == 6) {
                *(s16 *)(work + 0xA) = 0;
            }
        }
        break;
    }
}

