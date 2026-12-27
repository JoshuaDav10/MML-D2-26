#include "common.h"

/* Keep these routines in link order. */

/* Once a frame: runs every live actor (16 slots) through the stage's table for
 * its kind (byte 2) and routine (byte 4). Here and in all the loops below, a
 * record runs only if bit 0 is set both in byte 0 (live) and in byte 6 (the
 * update bit, which Obj_work_flag_change can clear). */
void Actor_run_all(void)
{
    extern u8 *Actor_run_ptr;
    extern u8 Actor_pool[];

    for (Actor_run_ptr = Actor_pool; Actor_run_ptr < Actor_pool + 0x3C00; Actor_run_ptr += 0x3C0) {
        if (*(s8 *)Actor_run_ptr & Actor_run_ptr[6] & 1) {
            (*(void (****)())0x1F800058)[Actor_run_ptr[2]][Actor_run_ptr[4]]();
        }
    }
}

/* Once a frame: the same for the 4 big actors, through the stage's big actor
 * table for the record's kind and routine. */
void Big_actor_run_all(void)
{
    extern u8 *Big_actor_run_ptr;
    extern u8 Big_actor_pool[];

    for (Big_actor_run_ptr = Big_actor_pool; Big_actor_run_ptr < Big_actor_pool + 0x1690; Big_actor_run_ptr += 0x5a4) {
        if (*(s8 *)Big_actor_run_ptr & Big_actor_run_ptr[6] & 1) {
            (*(void (****)())0x1f80005c)[Big_actor_run_ptr[2]][Big_actor_run_ptr[4]]();
        }
    }
}

/* Once a frame: runs every live player shot (16 slots) through the main
 * program's handler for its kind. The kind is used as it is, and the handlers
 * are the entries from 0x80 on (0x80089A20): what lies at Pl_shot_kind_tbl itself
 * belongs to another table. */
void Pl_shot_run_all(void)
{
    extern u8 *Shot_run_ptr;
    extern u8 Pl_shot_pool[];
    extern void (*Pl_shot_kind_tbl[])();

    for (Shot_run_ptr = Pl_shot_pool; Shot_run_ptr < Pl_shot_pool + 0x10C0; Shot_run_ptr += 0x10C) {
        if (*(s8 *)Shot_run_ptr & Shot_run_ptr[6] & 1) {
            Pl_shot_kind_tbl[Shot_run_ptr[2]]();
        }
    }
}

/* Once a frame: runs every live shot (32 slots). Kinds below 0x80 use the
 * stage's table and get the record; 0x80 and up use the player shots' table. */
void Shot_run_all(void)
{
    extern u8 *Shot_run_ptr;
    extern u8 Shot_pool[];
    extern void (*Pl_shot_kind_tbl[])();

    for (Shot_run_ptr = Shot_pool; Shot_run_ptr < Shot_pool + 0x2180; Shot_run_ptr += 0x10C) {
        if (*(s8 *)Shot_run_ptr & Shot_run_ptr[6] & 1) {
            if (Shot_run_ptr[2] < 0x80) {
                (*(void (***)())0x1F800060)[Shot_run_ptr[2]](Shot_run_ptr);
            } else {
                Pl_shot_kind_tbl[Shot_run_ptr[2]]();
            }
        }
    }
}

/* Once a frame: runs the live effects (64 slots) of a kind below 0x80 through
 * the stage's table. Effect_run_main_all runs the other kinds, later in the frame. */
void Effect_run_stage_all(void)
{
    extern u8 *Effect_run_ptr;
    extern u8 Effect_pool[];

    for (Effect_run_ptr = Effect_pool; Effect_run_ptr < Effect_pool + 0x1200; Effect_run_ptr += 0x48) {
        if (*(s8 *)Effect_run_ptr & Effect_run_ptr[6] & 1) {
            if (Effect_run_ptr[2] < 0x80) {
                (*(void (***)())0x1F800064)[Effect_run_ptr[2]](Effect_run_ptr);
            }
        }
    }
}

/* Once a frame: runs the live effects of kind 0x80 and up through the main
 * program's table, whose first real entry is number 0x80 (0x80089A58). The
 * other half of Effect_run_stage_all. */
void Effect_run_main_all(void)
{
    extern u8 *Effect_run_ptr;
    extern u8 Effect_pool[];
    extern void (*Effect_main_kind_tbl[])();
    for (Effect_run_ptr = Effect_pool; Effect_run_ptr < Effect_pool + 0x1200; Effect_run_ptr += 0x48) {
        if (*(s8 *)Effect_run_ptr & Effect_run_ptr[6] & 1) {
            if (Effect_run_ptr[2] >= 0x80) {
                Effect_main_kind_tbl[Effect_run_ptr[2]]();
            }
        }
    }
}

/* Once a frame: runs every live event work (16 slots) through the stage's table
 * for its kind. */
void Eve_work_run_all(void)
{
    extern u8 *Eve_work_run_ptr;
    extern u8 Eve_work_pool[];

    for (Eve_work_run_ptr = Eve_work_pool; Eve_work_run_ptr < Eve_work_pool + 0x240; Eve_work_run_ptr += 0x24) {
        if (*(s8 *)Eve_work_run_ptr & Eve_work_run_ptr[6] & 1) {
            (*(void (***)())0x1F800068)[Eve_work_run_ptr[2]](Eve_work_run_ptr);
        }
    }
}

/* Once a frame: runs every live small object (32 slots) through the stage's
 * table for its kind. */
void Small_obj_run_all(void)
{
    extern u8 *Small_obj_run_ptr;
    extern u8 Small_obj_pool[];

    for (Small_obj_run_ptr = Small_obj_pool; Small_obj_run_ptr < Small_obj_pool + 0xa00; Small_obj_run_ptr += 0x50) {
        if (*(s8 *)Small_obj_run_ptr & Small_obj_run_ptr[6] & 1) {
            (*(void (***)())0x1f80006c)[Small_obj_run_ptr[2]](Small_obj_run_ptr);
        }
    }
}

