#include "common.h"

/* Keep these routines in link order. */

/* Once a frame: runs every live actor (16 slots) through the stage's table for
 * its kind (byte 2) and routine (byte 4). Here and in all the loops below, a
 * record runs only if bit 0 is set both in byte 0 (live) and in byte 6 (the
 * update bit, which Obj_work_flag_change can clear). */
void Actor_run_all(void)
{
    extern u8 *D_80098820;
    extern u8 Actor_pool[];

    for (D_80098820 = Actor_pool; D_80098820 < Actor_pool + 0x3C00; D_80098820 += 0x3C0) {
        if (*(s8 *)D_80098820 & D_80098820[6] & 1) {
            (*(void (****)())0x1F800058)[D_80098820[2]][D_80098820[4]]();
        }
    }
}

/* Once a frame: the same for the 4 big actors, through the stage's big actor
 * table for the record's kind and routine. */
void Big_actor_run_all(void)
{
    extern u8 *D_800989D0;
    extern u8 Big_actor_pool[];

    for (D_800989D0 = Big_actor_pool; D_800989D0 < Big_actor_pool + 0x1690; D_800989D0 += 0x5a4) {
        if (*(s8 *)D_800989D0 & D_800989D0[6] & 1) {
            (*(void (****)())0x1f80005c)[D_800989D0[2]][D_800989D0[4]]();
        }
    }
}

/* Once a frame: runs every live player shot (16 slots) through the main
 * program's handler for its kind. The kind is used as it is, and the handlers
 * are the entries from 0x80 on (0x80089A20): what lies at D_80089820 itself
 * belongs to another table. */
void Pl_shot_run_all(void)
{
    extern u8 *D_800988F8;
    extern u8 Pl_shot_pool[];
    extern void (*D_80089820[])();

    for (D_800988F8 = Pl_shot_pool; D_800988F8 < Pl_shot_pool + 0x10C0; D_800988F8 += 0x10C) {
        if (*(s8 *)D_800988F8 & D_800988F8[6] & 1) {
            D_80089820[D_800988F8[2]]();
        }
    }
}

/* Once a frame: runs every live shot (32 slots). Kinds below 0x80 use the
 * stage's table and get the record; 0x80 and up use the player shots' table. */
void Shot_run_all(void)
{
    extern u8 *D_800988F8;
    extern u8 Shot_pool[];
    extern void (*D_80089820[])();

    for (D_800988F8 = Shot_pool; D_800988F8 < Shot_pool + 0x2180; D_800988F8 += 0x10C) {
        if (*(s8 *)D_800988F8 & D_800988F8[6] & 1) {
            if (D_800988F8[2] < 0x80) {
                (*(void (***)())0x1F800060)[D_800988F8[2]](D_800988F8);
            } else {
                D_80089820[D_800988F8[2]]();
            }
        }
    }
}

/* Once a frame: runs the live effects (64 slots) of a kind below 0x80 through
 * the stage's table. Effect_run_main_all runs the other kinds, later in the frame. */
void Effect_run_stage_all(void)
{
    extern u8 *D_800988E4;
    extern u8 Effect_pool[];

    for (D_800988E4 = Effect_pool; D_800988E4 < Effect_pool + 0x1200; D_800988E4 += 0x48) {
        if (*(s8 *)D_800988E4 & D_800988E4[6] & 1) {
            if (D_800988E4[2] < 0x80) {
                (*(void (***)())0x1F800064)[D_800988E4[2]](D_800988E4);
            }
        }
    }
}

/* Once a frame: runs the live effects of kind 0x80 and up through the main
 * program's table, whose first real entry is number 0x80 (0x80089A58). The
 * other half of Effect_run_stage_all. */
void Effect_run_main_all(void)
{
    extern u8 *D_800988E4;
    extern u8 Effect_pool[];
    extern void (*D_80089858[])();
    for (D_800988E4 = Effect_pool; D_800988E4 < Effect_pool + 0x1200; D_800988E4 += 0x48) {
        if (*(s8 *)D_800988E4 & D_800988E4[6] & 1) {
            if (D_800988E4[2] >= 0x80) {
                D_80089858[D_800988E4[2]]();
            }
        }
    }
}

/* Once a frame: runs every live event work (16 slots) through the stage's table
 * for its kind. */
void Eve_work_run_all(void)
{
    extern u8 *D_800988F0;
    extern u8 Eve_work_pool[];

    for (D_800988F0 = Eve_work_pool; D_800988F0 < Eve_work_pool + 0x240; D_800988F0 += 0x24) {
        if (*(s8 *)D_800988F0 & D_800988F0[6] & 1) {
            (*(void (***)())0x1F800068)[D_800988F0[2]](D_800988F0);
        }
    }
}

/* Once a frame: runs every live small object (32 slots) through the stage's
 * table for its kind. */
void Small_obj_run_all(void)
{
    extern u8 *D_80098924;
    extern u8 Small_obj_pool[];

    for (D_80098924 = Small_obj_pool; D_80098924 < Small_obj_pool + 0xa00; D_80098924 += 0x50) {
        if (*(s8 *)D_80098924 & D_80098924[6] & 1) {
            (*(void (***)())0x1f80006c)[D_80098924[2]](D_80098924);
        }
    }
}

