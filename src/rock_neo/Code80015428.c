#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/obj_work.h"

/* Keep these routines in link order. */
/* The title screen's actor show: makes sixteen actors of script set work+8, after
   300 frames closes all actors and moves to the next of nine sets, and starts
   again once no fade runs and the title state work[0] is 4, 5 or 6. */
void Title_show_update(TITLE_WORK *work)
{
    extern s16 Screen_fade_state;
    extern u8 *Actor_alloc();
    extern void Obj_work_flag_change();
    s32 i;
    ACTOR00_TITLE_WORK *actor;

    switch ((s16)work->show_step) {
    case 0:
        if (Screen_fade_state == 0) {
            for (i = 0; i < 0x10; i++) {
                actor = Actor_alloc();
                if (actor != 0) {
                    actor->flags = 1;
                    actor->variant = i;
                    actor->kind = 0;
                    *(s16 *)&actor->routine = 0;
                    *(s32 *)&actor->script_set = 0;
                    actor->script_set = work->show_set;
                }
            }
            work->show_timer = 0x12C;
            (work->show_step)++;
        }
        break;
    case 1:
        if (work->show_timer == 0) {
            Obj_work_flag_change(2, 0x80);
            if ((s16)++(work->show_set) >= 9) {
                work->show_set = 0;
            }
            (work->show_step)++;
        } else {
            (work->show_timer)--;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            if ((u32)(work->state - 4) < 2 || (s8)((u8 *)work)[0] == 6) {
                work->show_step = 0;
            }
        }
        break;
    }
}

