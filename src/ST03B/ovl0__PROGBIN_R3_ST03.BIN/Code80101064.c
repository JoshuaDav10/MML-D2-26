#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/scene_work.h"

/* ST03 ovl0, first C segment: a 32-function run of scenario-event handlers.
 * rom = vram - 0x800FF800 (overlay constant; the main exe uses 0x8000F800).
 *
 * Field 0x4 is an "already fired" latch: each handler runs its body once, then
 * writes 0xFF. Named EVE_WORK after ST1A/eve19, whose main_dummy body hash is
 * identical to ST03's Eve_work14_init, so this is very likely Capcom's struct.
 * Only the fields this segment touches are typed.
 *
 * The code chunk of ST03.BIN and ST03B.BIN is byte-identical, so
 * src/ST03B/.../Code80101064.c is a mechanical copy of this file with the
 * ST03 -> ST03B path tokens substituted. Keep the two in sync.
 */
/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

/* --- ST03-internal --- */
void Sce_actor_set_spawn(s32 idx);
void Actor62_group_spawn(void);

/* --- engine --- */
s32  Sce_flag_test(s32 id);
void Sce_flag_on(s32 id);
u8  *Actor_alloc(void);
void Sce_actor_spawn_unslotted(u8 *p);

extern u8 St03_area7_prep_run_spawn[];

/* Area routine: on its first call spawns an actor of kind 9 (routine 2) and marks itself done. */
void St03_area0_phase2_run(SCE_AREA_WORK *work) {
    OBJ_WORK *actor;

    if (work->step == 0) {
        actor = Actor_alloc();
        if (actor != 0) {
            actor->flags = 1;
            actor->kind = 9;
            actor->x4 = 2;
        }
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor sets 0x13 and 0x25 and marks itself done. */
void St03_area1_phase2_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x13);
        Sce_actor_set_spawn(0x25);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x15 and marks itself done. */
void St03_area2_phase2_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x15);
        work->step = 0xFF;
    }
}

/* Does nothing. */
void St03_area0_phase3_run(EVE_WORK *work) {
}

/* Area routine: on its first call spawns actor sets 0x13 and 0x25 and marks itself done. */
void St03_area1_phase3_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x13);
        Sce_actor_set_spawn(0x25);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x15 and marks itself done. */
void St03_area2_phase3_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x15);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x17 and marks itself done. */
void St03_area0_phase4_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x17);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x18 and marks itself done. */
void St03_area1_phase4_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x18);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x19 and marks itself done. */
void St03_area2_phase4_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x19);
        work->step = 0xFF;
    }
}

/* Does nothing. */
void St03_area0_phase5_run(EVE_WORK *work) {
}

/* Area routine: on its first call spawns actor set 0x13 and marks itself done. */
void St03_area1_phase5_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x13);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x15 and marks itself done. */
void St03_area2_phase5_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x15);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x1A and marks itself done. */
void St03_area0_phase6_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x1A);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x1B and marks itself done. */
void St03_area1_phase6_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x1B);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x1C and marks itself done. */
void St03_area2_phase6_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x1C);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x1D and marks itself done. */
void St03_area6_phase7_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x1D);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x1E and marks itself done. */
void St03_area7_phase7_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x1E);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x1F and marks itself done. */
void St03_area0_phase8_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x1F);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x20 and marks itself done. */
void St03_area1_phase8_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x20);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x21 and marks itself done. */
void St03_area2_phase8_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x21);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x22 and marks itself done. */
void St03_area0_phase9_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x22);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x23 and marks itself done. */
void St03_area1_phase9_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x23);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x24 and marks itself done. */
void St03_area2_phase9_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x24);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x22 and marks itself done. */
void St03_area0_phase10_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x22);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x23 and marks itself done. */
void St03_area1_phase10_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x23);
        work->step = 0xFF;
    }
}

/* Area routine: on its first call spawns actor set 0x24 and marks itself done. */
void St03_area2_phase10_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_set_spawn(0x24);
        work->step = 0xFF;
    }
}

/* PARKED: the x4==0xFF arm returns with $v0 still holding the 0xFF
 * comparison constant, and the li $v0,1 in the beq delay slot is dead.
 * No clean source shape reproduces that; revisit with ./diff.py. */
/* Area routine run while story flag 0x1FF is clear: on step 0, if flag 0x235 is set, sets flags
 * 0x7E2, 0x7E3, 0x7E4 and 0x7E8. Sets 0x1FF so the story phase's routine runs, and returns 0; at
 * step 0xFF it only returns 1. The callers seen ignore the result. */
s32 St03_area0_prep_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    default:
        Sce_flag_on(0x1FF);
        return 0;
    case 0xFF:
        return 1;
    }
}

/* Area routine run while story flag 0x1FF is clear: if flag 0x235 is set, sets flags 0x7E2, 0x7E3,
 * 0x7E4 and 0x7E8; then sets 0x1FF. */
s32 St03_area1_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine run while story flag 0x1FF is clear: if flag 0x235 is set, sets flags 0x7E2, 0x7E3,
 * 0x7E4 and 0x7E8; then sets 0x1FF. */
s32 St03_area2_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine run while story flag 0x1FF is clear: once flag 0x238 is set, the first visit sets
 * flag 0x239 and spawns one scene entry, and later visits spawn the group that flags 0x23A and
 * 0x23B pick. Sets 0x1FF. */
s32 St03_area7_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x238)) {
            if (Sce_flag_test(0x239)) {
                Actor62_group_spawn();
            } else {
                Sce_flag_on(0x239);
                Sce_actor_spawn_unslotted(St03_area7_prep_run_spawn);
            }
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine run while story flag 0x1FF is clear: spawns the group when flag 0x239 is set, then
 * sets 0x1FF. */
s32 St03_area8_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x239)) {
            Actor62_group_spawn();
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 St03_area8_flag1FF_set(void) {
    Sce_flag_on(0x1FF);
    return 0;
}
