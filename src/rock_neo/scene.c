#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"
#include "rock_neo/game.h"
#include "rock_neo/scene.h"

void Sce_flag_on(s32 flagno);

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
extern s8 Area_change_state;

extern void (*Sce_event_check_tbl[])(void);

extern void (*Sce_event_tbl[])(SCENE_WORK *);

extern u8 *Sce_actor_tbl[];

u8 *Sce_actor_spawn(); /* unprototyped: Sce_actor_spawn_unslotted must call it with no arg setup */

/* Sce_actor_spawn_table's argument: {count, base} of the same 0x14-stride entry table
   that Sce_actor_spawn_table_entry indexes one element of.  It MUST be a struct pointer, not
   the `u8 **st` view Sce_actor_spawn_table_entry uses: GCC 2.7.2 true_dependence() only lets
   the loop-bound reload (`lw $v0,0($s2)`) hop above the plain-scalar store to
   Sce_actor_live_bits when the reload is MEM_IN_STRUCT_P with a varying address, i.e. a
   COMPONENT_REF.  With `st[0]` it is an INDIRECT_REF on a scalar and the two
   stay ordered (+2 mismatches at the loop tail). */
typedef struct {
    u32 num;
    u8 *list;
} SCE_TBL;

extern s16 Pl_equip_resist_file_tbl[];

extern s16 Pl_equip_move_file_tbl[];

extern s16 Pl_equip_weapon_file_tbl[];

/* --- decls: parallel grind wave 1, 2026-07-26 --- */
/* Sce_cue_next */
extern u8 Scene_work_b __asm__("Scene_work");
#define SW(off, type) (*(type *)((u8 *)&Scene_work_b + (off)))
/* 0x80089248: per stage, {count, default file list, live file list}. It MUST be
 * one struct array, not three parallel arrays. */
typedef struct {
    s32 num;
    u16 *src;
    u16 *dst;
} SCE_COPY;

extern SCE_COPY Sce_file_copy_tbl[];
/* Sce_file_list_st06 */
extern s16 Sce_st06_area_file; // sdata ($gp)
extern s16 Sce_st06_area_file_2;
/* Sce_actor_spawn */
u8 *Sce_actor_alloc(s32, s32, s32, SPAWN_PLACE *);
/* Sce_flag_off */
/* 0x800B51B0; +0x450 rb_parts_equip_data[4], +0x454 rb_parts_sort_data[0x20]
   (names from include/rock_neo/player.h).  Declared flat here on purpose:
   scene.c must not #include rock_neo/player.h — that drags in rock_neo.h and
   would put new prototypes in scope for the already-matched functions in this
   file.  Same local-extern style scene.c already uses for Sce_flag. */
extern u8 Player_work[];

extern u8 Stream_word_low;
extern u8 Stream_word_high;
extern u8 Area_change_stage_no[];
extern s16 *Sce_file_list_tbl[];

extern u8 Cd_status[];
extern s32 D_800BE438[];
extern s32 Sce_area_work; // lui-accessed (not sdata)
extern s32 Sce_area_step; // lui-accessed (not sdata)
extern s32 Sce_area_word2; // lui-accessed (not sdata)
extern s32 Sce_actor_live_bits;    // lui-accessed (not sdata)
extern s32 Sce_actor_tbl_last[];
extern s32 Sce_camera_target_x;
extern s32 Sce_camera_target_y;
extern s32 Sce_camera_target_z;
extern s32 Sce_camera_heading;
extern s32 Sce_camera_pitch;
extern s32 Sce_camera_distance;
extern s32 Sce_camera_script;
extern s16 Sce_st10_stage_file; // sdata ($gp)
extern s16 Sce_st10_area_file;
extern s16 Sce_st11_stage_file;
extern s16 Sce_st11_area_file;
extern s16 Sce_st07_area5_file; // sdata ($gp), stored as a block of four
extern s16 Sce_st07_area6_file;
extern s16 Sce_st07_area7_file;
extern s16 Sce_st07_area8_file;
extern s16 Sce_st0D_area_file;
extern s16 Sce_st0C_stage_file;
extern s16 Sce_st1B_area0_file;
extern s16 Sce_st1B_area1_file;
extern s16 Sce_st1B_area2_file;
extern s16 Sce_st0F_area_file_2;
extern s16 Sce_st04_stage_file;
extern s16 Sce_st04_area_file;
extern s16 Sce_st05_area_file;

/* Asks the sound driver for fades: two bits each for master, effects, music and
 * CD (read by Sound_mix_step). Ignored while an earlier request is pending. */
void Sound_fade_request(u8 fades) {
    if (Sound_fade_bits == 0) {
        Sound_fade_bits = fades;
    }
}

/* Non-zero while the disc drive reports that it is reading (status bit 0x20).
 * Scenes wait on this after starting a voice or movie track. The status byte is
 * refreshed only while such a track is streaming, so this is no test for an
 * ordinary file load. */
s32 Cd_reading_check(void) {
    return Cd_status[0] & 0x20;
}

s32 Cd_read_sync2();
s32 Task_sleep(s32);

/* Waits, a frame at a time, until the disc queue is empty.
 * Callers pass either 0 or 1. This version ignores the flag. */
void Cd_read_wait(s32 unused) {
    while (Cd_read_sync2()) {
        Task_sleep(1);
    }
}

extern u8 Sce_flag[];
extern u8 Save_sce_flags[];
void Sce_new_game_words_set(void);
void Pl_start_weapon_give(void);
void func_800176DC(u8 *, u8 *, s32);

/* Sets up the story flags when a game begins: a new game clears all 0x100 bytes
 * (and calls two further resets), a loaded game copies them from the save. */
void Sce_flag_init(s32 loaded) {
    s32 *word;
    s32 i;

    if (loaded == 0) {
        word = (s32 *)Sce_flag;
        for (i = 0x3F; i >= 0; i--) {
            *word++ = 0;
        }
        Sce_new_game_words_set();
        Pl_start_weapon_give();
    } else {
        func_800176DC(Save_sce_flags, Sce_flag, 8);
    }
}

/* On entering a stage, clears the first four bytes of Scene_work (running flag and
 * scene number among them) and the three words at Sce_area_work, the first of which
 * stages hand to their area routines. Unless this is a loaded game, also clears
 * the 16 words at D_800BE438 (meaning unknown). */
void Sce_work_reset(s32 loaded) {
    s32 *word;
    s32 i;

    if (loaded == 0) {
        word = D_800BE438;
        for (i = 0xF; i >= 0; i--) {
            *word++ = 0;
        }
    }
    *(s32 *)&Scene_work = 0;
    Sce_area_work = 0;
    Sce_area_step = 0;
    Sce_area_word2 = 0;
}

/* Moves the story on one phase. Game_work.next_phase is the pending phase; it is copied
 * into x52 (which picks stage files) when the game changes area. */
void Sce_phase_advance(void) {
    Game_work.next_phase++;
}

/* Once a frame: with no scene running, lets the stage decide whether to start
 * one; runs the running scene's routine, and when it ends sets its "seen" flag
 * (0x380 + scene number). */
void Sce_event_update(void) {
    /* the local base pointer is load-bearing: with bare Scene_work field refs
       cc1 re-materialises the base as &Scene_work+1 after the first call,
       costing a second lui/addiu pair and an `addiu $a0,$s0,-1` (+3 insns). */
    SCENE_WORK *sw = &Scene_work;

    if (sw->active == 0) {
        if (Area_change_state == 0) {
            Sce_event_check_tbl[Game_work.stage_no]();
        }
        if (sw->active == 0) {
            return;
        }
    }
    if (sw->number != 0xFF) {
        Sce_event_tbl[sw->number](sw);
    }
    if (sw->active == 0) {
        Sce_flag_on(sw->number + 0x380);
    }
}

extern u8 Sce_flag[];

/* Tests one story flag (a bit array, highest bit of each byte first). */
s32 Sce_flag_test(s32 flagno) {
    u8 buf[8]; // unused, but the original allocates an 8-byte frame here
    s32 bit, mask;

    bit = flagno & 7;
    flagno = (u32)flagno >> 3;
    mask = 0x80 >> bit;
    return (Sce_flag[flagno] & mask) != 0;
}

/* Sets a story flag and the flags that follow from it. 0x500-0x57F look like
 * items: 0x500-0x51F also enter the parts list (PL_WORK 0x454); flags 0x53A-C
 * are counted into PL_WORK 0x16C once that is non-zero. */
void Sce_flag_on(s32 flagno) {
    u8 *p;
    s32 mask;
    s32 i;
    u32 item;

    p = Sce_flag;
    p += (u32)flagno >> 3;
    mask = 0x80;
    mask >>= flagno & 7;
    *p |= mask;
    if ((u32)(flagno - 0x500) < 0x20) {
        for (i = 0; i < 0x20; i++) {
            if (Player_work[0x454 + i] == 0) {
                Player_work[0x454 + i] = flagno - 0x4FF;
                break;
            }
        }
    }
    if (*(s8 *)&Player_work[0x16C] != 0 && (u32)(flagno - 0x53A) < 3) {
        Player_work[0x16C] = Sce_flag_test(0x53A) + Sce_flag_test(0x53B) + Sce_flag_test(0x53C);
    }
    item = flagno - 0x500;
    if (item < 0x80) {
        if (item < 0x20) {
            Sce_flag_on(flagno + 0x80);
        } else if ((u32)(flagno - 0x520) < 0x20) {
            if (flagno == 0x528) {
                Sce_flag_on(0x582);
                Sce_flag_on(0x583);
                Sce_flag_on(0x584);
                Sce_flag_on(0x585);
                Sce_flag_on(0x586);
                Sce_flag_on(0x587);
                Sce_flag_on(0x5C1);
                Sce_flag_on(0x5C2);
            }
            if (flagno == 0x53A) {
                Sce_flag_off(0x5BA);
                Sce_flag_on(0x5BB);
            }
            if (flagno == 0x53B) {
                Sce_flag_off(0x5BB);
                Sce_flag_on(0x5BC);
            }
            if (flagno == 0x53C) {
                Sce_flag_off(0x5BC);
            }
            goto done;
        } else if ((u32)(flagno - 0x540) < 4) {
            Sce_flag_on(flagno + 0x80);
        } else if ((u32)(flagno - 0x544) < 0x14) {
            goto done;
        } else if ((u32)(flagno - 0x558) < 0x28) {
            Sce_flag_on(flagno + 0x80);
        }
    }
    if (flagno == 0x2A) {
        Sce_flag_on(0x580);
        Sce_flag_on(0x581);
        Sce_flag_on(0x5C3);
    }
    if (flagno == 0x51) {
        Sce_flag_on(0x5BA);
        Sce_flag_on(0x588);
        Sce_flag_on(0x589);
    }
done:;
}

/* Clears a story flag. 0x500-0x51F are also taken out of the parts list and the
 * equipped parts. */
unknown_t Sce_flag_off(unknown_t flagno) {
    u8 *p;
    s32 mask;
    s32 i;

    p = Sce_flag;
    p += (u32)flagno >> 3;
    /* the mask MUST be built in two statements: cc1 has to materialise the
       li 0x80 BEFORE the andi.  Inline `~(0x80 >> (flagno & 7))` emits andi
       first, which swaps the $v0/$v1 assignment, which in turn lets the sb
       migrate into the beqz delay slot and drops the nop (+3 mismatches). */
    mask = 0x80;
    mask >>= flagno & 7;
    *p &= ~mask;
    if ((u32)(flagno - 0x500) < 0x20) {
        for (i = 0; i < 0x20; i++) {
            if (Player_work[0x454 + i] == flagno - 0x4FF) {
                Player_work[0x454 + i] = 0;
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (Player_work[0x450 + i] == flagno - 0x4FF) {
                Player_work[0x450 + i] = 0;
                break;
            }
        }
    }
}

extern u8 *Stream_read_ptr;

/* Reads the next little-endian s16 from the byte stream at Stream_read_ptr and steps
 * past it. No caller found in the C source. */
s32 Stream_s16_read(void) {
    u8 *stream = Stream_read_ptr;
    Stream_word_low = stream[0];
    Stream_word_high = stream[1];
    Stream_read_ptr = stream + 2;
    // read via Stream_word_high-1 (same address as Stream_word_low): forces the lh to
    // alias the Stream_word_high store so it schedules after it, as in the original
    return *(s16*)(&Stream_word_high - 1);
}

/* Reads a little-endian s16 from two bytes that may be unaligned. No caller
 * found in the C source. */
s32 Stream_s16_from_bytes(u8 *bytes) {
    Stream_word_low = bytes[0];
    Stream_word_high = bytes[1];
    return *(s16*)&Stream_word_low;
}

/* Starts scene number `scene`: marks a scene as running and clears its clocks,
 * cues and the 16 actor slots of Scene_work. Does nothing when the player's life
 * is negative. */
void Sce_event_start(u8 scene) {
    s32 i;

    if (((PLAYER_WORK *)Player_work)->life >= 0) {
        Scene_work.active = 1;
        Scene_work.part = 0;
        Scene_work.shot = 0;
        Scene_work.number = scene;
        Scene_work.cue_time = 0;
        *(s32 *)&Scene_work.timer = 0;
        Scene_work.part_time = 0;
        Scene_work.shot_time = 0;
        *(s32 *)&Scene_work.time = 0;
        *(s32 *)&Scene_work.step = 0; /* clears step through x7 in one word */
        Scene_work.xB = 0;
        Scene_work.xA = 0;
        Scene_work.cue = 0;
        for (i = 0xF; i >= 0; i--) {
            ((SCENE_WORK *)((u8 *)&Scene_work + i * 4))->actors[0] = 0;
        }
    }
}

extern u16 Pad_pressed; // Joy1.trg, lui-accessed

/* True when the player asks to skip the running scene: skipping is allowed
 * (Game_work.skip_ok, or the scene's "seen" flag 0x380 + number) and the skip
 * button (bit 3 of the pad's new presses) is down. */
s32 Sce_skip_check(void) {
    if (Game_work.skip_ok == 0) {
        if (Sce_flag_test(Scene_work.number + 0x380) == 0) goto zero;
    }
    /* the goto (shared return-0 label) is load-bearing: separate
       `return 0;`s let cc1 collapse the tail to a setcc (sltu) */
    if (Pad_pressed & 8) {
        return 1;
    }
zero:
    return 0;
}

/* Does nothing. No caller found in the C source. */
void Area_routine_empty(void) {}

/* Empties the 32 scene actor slots (Sce_actor_tbl, cleared from the last one down)
 * and the mask of slots whose actor can still be removed (Sce_actor_live_bits). It only
 * forgets the actors, it does not release them. Stages call it as they set up. */
void Sce_actor_tbl_clear(void) {
    s32 *slot;
    s32 i;

    Sce_actor_live_bits = 0;
    i = 0x1F;
    slot = &Sce_actor_tbl_last[0];
    for (; i >= 0; i--) {
        *slot-- = 0;
    }
}

/* Spawns every actor in a table of scene entries, records each in the actor
 * table (Sce_actor_tbl), clears the bit 0x20 of actor[6] that spawning set, and
 * marks its slot in Sce_actor_live_bits, so that Sce_actor_remove or Sce_actor_remove_all can remove
 * the actor later. */
void Sce_actor_spawn_table(SCE_TBL *table) {
    s16 i;
    u8 *entry;
    s32 slot;

    for (i = 0; (u32)i < table->num; i++) {
        entry = (u8 *)(i * 0x14 + (s32)table->list); /* integer add keeps the scaled index in $rs */
        slot = entry[0];
        Sce_actor_spawn(entry);
        /* Sce_actor_tbl must be NAMED TWICE: that is what makes loop-invariant
           motion park its address in $s3 (lui+addiu in the preheader).  With a
           single use cc1 hoists the OTHER symbol (Scene_work+0x24) instead and
           folds this one into the store -- the mirror image of the target. */
        Sce_actor_tbl[slot] = Scene_work.actors[slot];
        Sce_actor_tbl[slot][6] &= 0xDF;
        Sce_actor_live_bits |= 0x80000000 >> slot;
    }
}

u8 *Sce_actor_spawn(); /* unprototyped: Sce_actor_spawn_unslotted must call it with no arg setup */

/* Like Sce_actor_spawn_table for entry n alone, except that actor[6] is left as it is.
 * No caller found in the C source. */
void Sce_actor_spawn_table_entry(u8 **table, s32 n) {
    u8 *entry = (u8 *)(n * 0x14 + (s32)table[1]); /* integer add keeps the scaled index in $rs */
    s32 slot = entry[0];

    Sce_actor_spawn(entry);
    Sce_actor_tbl[slot] = Scene_work.actors[slot];
    Sce_actor_live_bits |= 0x80000000 >> slot;
}

/* Removes every actor still marked in Sce_actor_live_bits (those spawned from a table): sets
 * its state (actor[8]) to 2, calls its own routine from the stage's tables once,
 * and unmarks the slot. In the four class 0x20 actors checked (ST08, ST12, ST19)
 * state 2 only releases the slot (Actor_free); the other classes were not
 * checked. Class 0x20 kind 0x10 is released directly. */
void Sce_actor_remove_all(void) {
    typedef void (*Handler_8001E068)(u8 *);
    s32 Obj_class_from_id(u32);
    void Actor_free(u8 *);
    s32 slot;
    u8 *actor;

    for (slot = 0; Sce_actor_live_bits != 0; slot++) {
        if (Sce_actor_live_bits & (0x80000000U >> slot)) {
            actor = Sce_actor_tbl[slot];
            switch (Obj_class_from_id(actor[1])) {
            case 0x40:
                actor[8] = 2;
                (*(Handler_8001E068 ***)0x1F80005C)[actor[2]][actor[4]](actor);
                break;
            case 0x20:
                if (actor[2] != 0x10) {
                    actor[8] = 2;
                    (*(Handler_8001E068 ***)0x1F800058)[actor[2]][actor[4]](actor);
                } else {
                    Actor_free(actor);
                }
                break;
            case 0x60:
                actor[8] = 2;
                (*(Handler_8001E068 **)0x1F800060)[actor[2]](actor);
                break;
            case 0xE0:
                actor[8] = 2;
                (*(Handler_8001E068 **)0x1F80006C)[actor[2]](actor);
                break;
            }
            Sce_actor_live_bits &= ~(0x80000000U >> slot);
        }
    }
}

s32 Obj_class_from_id(u32);
void Actor_free(u8 *);

/* Scratchpad holds handler tables. Types 0x40 and 0x20 use a second index. */
typedef void (*SceneHandler)(u8 *);

/* Removes the table-spawned actor of one slot, as Sce_actor_remove_all does for all;
 * nothing happens if the slot is not marked. Stages use it to drop actors that the
 * story no longer needs. Scratchpad 0x1F800058-6C holds the stage's routine tables. */
void Sce_actor_remove(s8 slot) {
    u8 *actor;

    if (Sce_actor_live_bits & (0x80000000U >> slot)) {
        actor = Sce_actor_tbl[slot];
        switch (Obj_class_from_id(actor[1])) {
        case 0x40:
            actor[8] = 2;
            (*(SceneHandler ***)0x1F80005C)[actor[2]][actor[4]](actor);
            break;
        case 0x20:
            if (actor[2] != 0x10) {
                actor[8] = 2;
                (*(SceneHandler ***)0x1F800058)[actor[2]][actor[4]](actor);
            } else {
                Actor_free(actor);
            }
            break;
        case 0x60:
            actor[8] = 2;
            (*(SceneHandler **)0x1F800060)[actor[2]](actor);
            break;
        case 0xE0:
            actor[8] = 2;
            (*(SceneHandler **)0x1F80006C)[actor[2]](actor);
            break;
        }
        Sce_actor_live_bits &= ~(0x80000000U >> slot);
    }
}

/* Turns flag n on and every other flag of the group 0x2E0-0x2EB off, so at most
 * one is set. What the group records is unknown. */
void Sce_flag_pick_2E0(s32 flagno) {
    u32 flag;

    for (flag = 0x2E0; flag < 0x2EC; flag++) {
        if (flagno == flag) {
            Sce_flag_on(flag);
        } else {
            Sce_flag_off(flag);
        }
    }
}

extern u16 Sce_karma_tbl[];
void Palette_dim_set();

/* Adds entry n of Sce_karma_tbl to the meter at Game_work.karma (kept in 0..0xFF) and
 * redraws two palette rows, darker when it is low: it looks like the hidden
 * good/bad deeds meter. */
void Sce_karma_add(s16 deed) {
    u16 *meter = &Game_work.karma;
    s16 value = *meter + Sce_karma_tbl[deed];
    *meter = value;
    if (value < 0) {
        *meter = 0;
    } else if (value >= 0x100) {
        *meter = 0xFF;
    }
    Palette_dim_set();
}

/* Sets the lock flags of exit n of a stage: 0x7E0+n locked, and 0x7C0+n locked
 * with no message. Unlocking clears both. Sce_exit_lock_message tests them when the player
 * tries an exit, and also tests number 0, so `object` 0 locks every exit. */
void Sce_exit_lock_set(s32 object, s32 locked, s32 silent) {
    if (locked != 0) {
        Sce_flag_on(object + 0x7E0);
        if (silent != 0) {
            Sce_flag_on(object + 0x7C0);
            return;
        }
    } else {
        Sce_flag_off(object + 0x7E0);
    }
    Sce_flag_off(object + 0x7C0);
}

/* Applies a list of up to 8 exit lock states: exit numbers (0 ends the list) and,
 * for each, bit 0 locked, bit 1 silent, or 0xFF to leave it alone.
 * The two-armed `if (i)` is there for the match. */
void Sce_exit_lock_set_list(u8 *objects, u8 *states) {
    s32 i;
    long object;
    for (i = 0; i < 8; i++, states++, objects++) {
        if (i) {
            object = *objects;
        } else {
            object = *objects;
        }
        if (object == 0) {
            break;
        }
        if (*states != 0xFF) {
            Sce_exit_lock_set(object, *states & 1, (*states >> 1) & 1);
        }
    }
}

#include "stage_vec4.h"

extern u8 Sce_camera_work;
extern u8 Sce_camera_follow;
extern u8 Sce_camera_actor_slot;
extern s32 Sce_camera_origin_x;
extern s32 Sce_camera_origin_y;
extern s32 Sce_camera_origin_z;
extern s32 Sce_camera_actor_offset_x;
extern s32 Sce_camera_actor_offset_y;
extern s32 Sce_camera_actor_offset_z;
void Camera_orbit_set(StageVec4 *, s16, s16, s16);
void Camera_look_from_set(StageVec4 *, StageVec4 *);

/* Places the view for the scripted camera. The point looked at is either its own
 * position (0x10) plus the origin, or an actor's position plus an offset. The
 * camera stands away from it by a heading, pitch and distance (0x40, 0x44, 0x48)
 * or, when byte 8 is set, at the point at 0x70 plus the origin. With a distance
 * near 0, which some stages set, it stands at the point at 0x10 itself. */
void Sce_camera_apply(void) {
    SCE_CAMERA *camera = &Sce_camera_work;
    StageVec4 target;
    StageVec4 eye;

    if (Sce_camera_follow == 0) {
        target.x = (Sce_camera_target_x + Sce_camera_origin_x) >> 16;
        target.y = (Sce_camera_target_y + Sce_camera_origin_y) >> 16;
        target.z = (Sce_camera_target_z + Sce_camera_origin_z) >> 16;
    } else {
        OBJ_WORK *actor = Scene_work.actors[Sce_camera_actor_slot];

        Sce_camera_target_x = actor->x_fixed + Sce_camera_actor_offset_x;
        Sce_camera_target_y = *(u32 *)&actor->y_fixed + Sce_camera_actor_offset_y;
        Sce_camera_target_z = *(u32 *)&actor->z_fixed + Sce_camera_actor_offset_z;
        target.x = Sce_camera_target_x >> 16;
        target.y = Sce_camera_target_y >> 16;
        target.z = Sce_camera_target_z >> 16;
    }
    if (camera->use_eye == 0) {
        Camera_orbit_set(&target, camera->distance, camera->heading, camera->pitch);
    } else {
        eye.x = (camera->eye_x + camera->origin_x) >> 16;
        eye.y = (camera->eye_y + camera->origin_y) >> 16;
        eye.z = (camera->eye_z + camera->origin_z) >> 16;
        Camera_look_from_set(&target, &eye);
    }
}

extern s8 Camera_mode;
extern s32 Camera_distance;
extern s32 Camera_angle;
extern s32 Camera_pitch;
extern s32 Camera_target;
extern s32 Camera_target_y;
extern s32 Camera_target_z;
extern s8 Sce_camera_use_eye;
extern s32 Sce_camera_target_speed_x;
extern s32 Sce_camera_target_speed_y;
extern s32 Sce_camera_target_speed_z;
extern s32 Sce_camera_heading_speed;
extern s32 Sce_camera_pitch_speed;
extern s32 Sce_camera_distance_speed;
extern s32 Sce_camera_eye_speed_x;
extern s32 Sce_camera_eye_speed_y;
extern s32 Sce_camera_eye_speed_z;
void Camera_swing_set(s32);

/* Takes the camera over for a scene: (x, y, z) becomes the origin the scene's
 * camera works from; the point looked at, heading, pitch and distance start from
 * the game camera's; all speeds are zeroed. */
void Sce_camera_start(s16 x, s16 y, s16 z) {
    Sce_camera_origin_x = x << 16;
    Camera_mode = 3;
    Sce_camera_origin_y = y << 16;
    Sce_camera_origin_z = z << 16;
    Sce_camera_target_x = Camera_target << 16;
    Sce_camera_target_y = Camera_target_y << 16;
    Sce_camera_target_z = Camera_target_z << 16;
    Sce_camera_heading = (Camera_angle & 0xFFF) << 16;
    Sce_camera_pitch = (Camera_pitch & 0xFFF) << 16;
    Sce_camera_distance = (Camera_distance & 0xFFF) << 16;
    Sce_camera_target_speed_x = Sce_camera_target_speed_y = Sce_camera_target_speed_z = 0;
    Sce_camera_heading_speed = Sce_camera_pitch_speed = Sce_camera_distance_speed = 0;
    Sce_camera_eye_speed_x = Sce_camera_eye_speed_y = Sce_camera_eye_speed_z = 0;
    Sce_camera_use_eye = 0;
    Camera_swing_set(0);
}

/* Sets the point the scripted camera looks at. No caller found in the C source. */
void Sce_camera_target_set(s32 x, s32 y, s32 z) {
    Sce_camera_target_x = x << 16;
    Sce_camera_target_y = y << 16;
    Sce_camera_target_z = z << 16;
}

/* Sets how the scripted camera stands to the point it looks at: x is the heading,
 * y the pitch and z the distance. No caller found in the C source. */
void Sce_camera_orbit_set(s32 x, s32 y, s32 z) {
    Sce_camera_heading = x << 16;
    Sce_camera_pitch = y << 16;
    Sce_camera_distance = z << 16;
}

extern s32 Vec_quadrant_angle_tbl[];
s32 catan(s32);

/* Angle from point (x1, y1) to point (x2, y2), 0x1000 to a full turn, worked
 * out by quadrant from catan of the slope. */
s32 Vec_heading_coords(s16 x1, s16 y1, s16 x2, s16 y2) {
    s32 dx = x2 - x1;
    s32 dy = (y2 - y1) << 12;
    s32 quadrant = 0;

    if (dx < 0) {
        dx = -dx;
        quadrant = 2;
    }
    if (dy < 0) {
        dy = -dy;
        quadrant++;
    }
    if (dx == 0) {
        return (1 - quadrant) << 11;
    }
    if (quadrant == 0 || quadrant == 3) {
        return Vec_quadrant_angle_tbl[quadrant] - catan(dy / dx);
    }
    return catan(dy / dx) + Vec_quadrant_angle_tbl[quadrant];
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Shot_alloc();
u8 *Small_obj_alloc();

/* Takes a free actor of the given class (0x20, 0x40, 0x60 or 0xE0), gives it its
 * id and position from `data`, and records it in scene slot `slot`. Returns 0
 * if the pool is full. */
u8 *Sce_actor_alloc(s32 slot, s32 id, s32 kind, SPAWN_PLACE *data) {
    SCE_SPAWNED *result = 0;
    SCE_SPAWNED *actor;

    switch (kind) {
    case 0x20:
        actor = Actor_alloc();
        goto setup;
    case 0x40:
        actor = Big_actor_alloc();
        goto setup;
    case 0xE0:
        actor = Small_obj_alloc();
        if (actor == 0) {
            break;
        }
        ((OBJ_WORK *)actor)->flags = 1;
        actor->kind = id;
        actor->enable |= 0x20;
        actor->small_xy = *(s32 *)&data->pos_x;
        result = actor;
        result->small_z_param = *(s32 *)&data->pos_z;
        goto store;
    case 0x60:
        actor = Shot_alloc();
    setup:
        if (actor == 0) {
            break;
        }
        ((OBJ_WORK *)actor)->flags = 1;
        actor->kind = id;
        actor->enable |= 0x20;
        actor->pos_xy = *(s32 *)&data->pos_x;
        actor->pos_z = data->pos_z;
        actor->pitch = 0;
        actor->roll = 0;
        actor->heading = data->heading;
        actor->fixed_x = data->pos_x << 16;
        actor->fixed_y = data->pos_y << 16;
        result = actor;
        result->fixed_z = (s16)data->pos_z << 16;
    store:
        Scene_work.actors[slot] = result;
        break;
    }
    return result;
}

/* Spawns the actor described by one 0x14-byte scene entry: slot, id, two bytes
 * for actor[4] and [3], kind, a word for actor[0xC], position. 0 if no room.
 * Old-style definition ON PURPOSE: Sce_actor_spawn_unslotted calls it with no argument. */
u8 *Sce_actor_spawn(entry)
u8 *entry;
{
    u8 *actor = Sce_actor_alloc(entry[0], entry[1], entry[3], entry + 0xC);

    if (actor == 0) {
        return 0;
    }
    switch (entry[3]) {
    case 0x20:
    case 0x40:
    case 0x60:
    case 0xE0:
        actor[3] = entry[4];
        actor[4] = entry[2];
        *(s32 *)&((OBJ_WORK *)actor)->xC = ((SPAWN_RECORD *)entry)->spawn_param;
        break;
    }
    return actor;
}

/* Spawns a scene entry as an ordinary actor: the slot it would take keeps its
 * old pointer, and bit 0x20 of actor[6] is cleared. */
void Sce_actor_spawn_unslotted(u8 *entry) {
    u8 pad[8]; /* dead frame space, present in the original */
    u8 *saved = Scene_work.actors[entry[0]];
    u8 *actor = Sce_actor_spawn();
    u32 value;

    value = actor[6] & 0xDF;
    actor[6] = value;
    value = entry[0]; /* reload+shift stay in one register only via reassignment */
    value <<= 2;
    *(u8 **)((u8 *)Scene_work.actors + value) = saved;
}

/* Once a frame in a scene: runs the camera script until a command has to wait
 * (on the scene, shot or part clock), then adds the camera's speeds to the point
 * it looks at, to its heading, pitch and distance, and to its standing point. */
void Sce_camera_move(void) {
    typedef struct {
        s32 x, y, z, w;
    } Vec_8001EC0C;
    typedef struct {
        u8 x0[3];
        u8 follow;             /* 0x03 */
        u8 x4[4];
        u8 useEye;             /* 0x08: stand at eye, not by orbit */
        u8 slot;               /* 0x09 */
        u8 xA[6];
        Vec_8001EC0C target;      /* 0x10: point looked at */
        Vec_8001EC0C targetSpeed;    /* 0x20 */
        Vec_8001EC0C x30;
        Vec_8001EC0C orbit;       /* 0x40: heading, pitch, distance */
        Vec_8001EC0C orbitSpeed;  /* 0x50 */
        Vec_8001EC0C x60;
        Vec_8001EC0C eye;         /* 0x70: where the camera stands */
        Vec_8001EC0C eyeSpeed; /* 0x80 */
        Vec_8001EC0C x90;
        Vec_8001EC0C xA0;
        Vec_8001EC0C offset;      /* 0xB0 */
        u32 *script;           /* 0xC0 */
    } Camera_8001EC0C;
    void Draw_scale_1(void);
    void Draw_scale_2(void);
    void Draw_scale_4(void);
    SCENE_WORK *scene = &Scene_work;
    Camera_8001EC0C *camera = (Camera_8001EC0C *)&Sce_camera_work;
    s32 done;

    if (*(s32 *)Sce_camera_script != -1) {
        done = 0;
        do {
            switch (*camera->script >> 24) {
            case 0:
                if (*(u32 *)&scene->time >= (*camera->script & 0xFFFFFF)) {
                    camera->script++;
                } else {
                    done = 1;
                }
                break;
            case 1:
                if (scene->shot == (*camera->script & 0xFF0000) >> 16 && scene->shot_time == (*camera->script & 0xFFFF)) {
                    camera->script++;
                } else {
                    done = 1;
                }
                break;
            case 2:
                if (scene->part == (*camera->script & 0xFF0000) >> 16 && scene->part_time == (*camera->script & 0xFFFF)) {
                    camera->script++;
                } else {
                    done = 1;
                }
                break;
            case 3:
                camera->useEye = 0;
                camera->script++;
                break;
            case 4:
                camera->useEye = 1;
                camera->script++;
                break;
            case 5:
                camera->follow = 0;
                camera->script++;
                break;
            case 6:
                camera->follow = 1;
                camera->script++;
                break;
            case 0x10:
                camera->follow = 0;
                camera->target.x = camera->script[1];
                camera->target.y = camera->script[2];
                camera->target.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x11:
                camera->orbit.x = camera->script[1];
                camera->orbit.y = camera->script[2];
                camera->orbit.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x12:
                camera->targetSpeed.x = camera->script[1];
                camera->targetSpeed.y = camera->script[2];
                camera->targetSpeed.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x13:
                camera->orbitSpeed.x = camera->script[1];
                camera->orbitSpeed.y = camera->script[2];
                camera->orbitSpeed.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x14:
                camera->follow = 1;
                camera->slot = (*camera->script & 0xFF0000) >> 16;
                camera->offset.x = camera->script[1];
                camera->offset.y = camera->script[2];
                camera->offset.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x15:
                camera->eye.x = camera->script[1];
                camera->eye.y = camera->script[2];
                camera->eye.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x16:
                camera->eyeSpeed.x = camera->script[1];
                camera->eyeSpeed.y = camera->script[2];
                camera->eyeSpeed.z = camera->script[3];
                camera->script += 4;
                break;
            case 0x20:
                Draw_scale_1();
                camera->script++;
                break;
            case 0x21:
                Draw_scale_2();
                camera->script++;
                break;
            case 0x22:
                Draw_scale_4();
                camera->script++;
                break;
            case 0xFF:
                done = 1;
                break;
            }
        } while (done == 0);
    }
    camera->target.x += camera->targetSpeed.x;
    camera->target.y += camera->targetSpeed.y;
    camera->target.z += camera->targetSpeed.z;
    camera->orbit.x += camera->orbitSpeed.x;
    camera->orbit.y += camera->orbitSpeed.y;
    camera->orbit.z += camera->orbitSpeed.z;
    camera->eye.x += camera->eyeSpeed.x;
    camera->eye.y += camera->eyeSpeed.y;
    camera->eye.z += camera->eyeSpeed.z;
}

/* Once a frame in a scene: advances the scene clocks and, when the current cue
 * has lasted its time (-1: never ends), takes the next 8-byte cue. A cue sets
 * the shot and part numbers. Uses the SW alias like Sce_cue_next. */
void Sce_cue_update(void) {
    SCENE_CUE_ROW *cue;
    s32 duration;

    SW(0x14, s32)++;
    SW(0x18, s32)++;
    SW(0x1C, s32)++;
    SW(0x10, s32)++;
    cue = SW(0xA4, u8 *);
    duration = M2C_FIELD(cue, s16 *, 2); /* cue->duration, which reads in another order */
    if (duration == -1) {
        return;
    }
    if (duration != SW(0x10, s32)) {
        return;
    }
    SW(0xA4, u8 *) = &cue->next_shot;
    if (SW(0x8, u8) != cue->next_shot) {
        SW(0x18, s32) = 0;
        SW(0x1C, s32) = 0;
    }
    SW(0x8, u8) = cue->next_shot;
    if (SW(0x9, u8) != cue->next_part) {
        SW(0x1C, s32) = 0;
    }
    SW(0x9, u8) = cue->next_part;
    SW(0x10, s32) = 0;
}

/* Scene_work is 0xA8 bytes, so -G8 makes cc1 treat its address as expensive: it
 * CSEs &Scene_work.cue into a register (`la $3,Scene_work+164`) because the field
 * is read AND written in this basic block -- one instruction more than the target,
 * and it also loses the load-delay fill.  A 1-byte alias for the same symbol is
 * "small" to ENCODE_SECTION_INFO, so the constant address is free, cc1 emits two
 * independent bare refs and hoists the Scene_work+8 load into the delay slot --
 * exactly the target.  gprel.py drops the resulting `.extern Scene_work,1`, and
 * Scene_work is not gp-accessed in the original, so GAS -G0 gives lui/%lo. */
extern u8 Scene_work_b __asm__("Scene_work");
#define SW(off, type) (*(type *)((u8 *)&Scene_work_b + (off)))

/* Moves on to the next cue at once, without waiting for the current one's time:
 * new shot and part numbers, cue clock back to 0. Uses the SW alias (above). */
void Sce_cue_next(void) {
    u8 *cue = SW(0xA4, u8 *); /* Scene_work.cue */

    SW(0xA4, u8 *) = cue + 8;
    if (SW(0x8, u8) != cue[8]) { /* Scene_work.shot */
        SW(0x18, s32) = 0;
        SW(0x1C, s32) = 0;
    }
    SW(0x8, u8) = cue[8];
    if (SW(0x9, u8) != cue[9]) { /* Scene_work.part */
        SW(0x1C, s32) = 0;
    }
    SW(0x9, u8) = cue[9];
    SW(0x10, s32) = 0;
}

/* Sets the cue, shot and part clocks and the shot and part numbers back to 0.
 * The whole-scene clock keeps running. */
void Sce_cue_reset(void) {
    Scene_work.cue_time = 0;
    Scene_work.shot_time = 0;
    Scene_work.part_time = 0;
    Scene_work.shot = 0;
    Scene_work.part = 0;
}

/* Gives a scene its two scripts: the list of 8-byte cues and the camera script.
 * The first cue's shot and part numbers take effect at once. */
void Sce_script_set(u8 *cues, s32 cameraScript) {
    Sce_camera_script = cameraScript;
    Scene_work.cue = cues;
    Scene_work.shot = cues[0];
    Scene_work.part = cues[1];
}

extern u16 Sound_stage_reverb_tbl[];
extern void (*Sce_stage_init_tbl[])(void);
void Sound_reverb_set(s32);
void func_800177CC(u32, u32);
void Cd_read_comb(s32);
void Sce_file_list_set(void);
void Palette_semi_on(void);
void Map_blocks_init(void);
void Map_state_load(void);

/* The scene reset also touches eight words beyond the partial GAME_WORK
 * declaration. Game_work occupies 0x210 bytes in the US executable. */
typedef struct {
    u8 pad0[0x50];
    s8 stage;
    u8 pad51[0x62 - 0x51];
    u16 stage_loads;
    u8 repair_pending[2];
    u8 pad66[0x174 - 0x66];
    s32 stage_vars[8]; /* free for the stage programs */
} SCENE_GAME_WORK;
extern SCENE_GAME_WORK Scene_game __asm__("Game_work");

/* Loads the current stage: its file list, the stage file (if not already in) and
 * area file, then the stage's own setup and a reset of per-stage state. */
s32 Sce_stage_load(void) {
    s32 stage = Game_work.stage_no;
    s32 area = Game_work.area_no;
    s16 **table;
    s32 file;
    s32 extra;
    SCENE_GAME_WORK *g = &Scene_game;

    Sce_file_list_set();
    file = Sound_stage_reverb_tbl[stage];
    Sound_reverb_set(file);
    {
        s16 **base = Sce_file_list_tbl;
        table = base + stage;
    }
    if (Game_work.stage_file != (file = **table)) {
        Game_work.stage_file = file;
        func_800177CC(0x8015C000, 0x80161FFC);
        Cd_read_comb(file);
        extra = (*table)[area + 1];
        Game_work.area_file = extra;
        if (extra >= 0) {
            Cd_read_comb(extra);
        }
        Cd_read_wait(0);
        Map_blocks_init();
        Map_state_load();
    }

    Sce_stage_init_tbl[stage]();
    Sce_work_reset(Game_work.run_flags & 1);
    g->stage_loads++;
    if (g->stage != 5 && g->stage != 6 && g->stage != 15) {
        g->repair_pending[1] = 1;
        g->repair_pending[0] = 1;
    }
    for (stage = 7; stage >= 0; stage--) {
        g->stage_vars[stage] = 0;
    }
    Palette_semi_on();
    return 0;
}

/* Enters an area of the loaded stage: loads the area's file, runs the stage's
 * setup for it, gives the player the chosen weapons and restarts the systems. */
unknown_t Sce_area_enter(void) {
    extern void (*Sce_stage_area_enter_tbl[])();
    void Pl_equip_file_load(void);
    void Obj_work_flag_change();
    void Draw_queues_init(void);
    void Obj_solid_lists_reset(void);
    void Target_reset(void);
    void Debug_menu_reset(void);
    GAME_WORK *game = &Game_work;
    s32 stage = game->stage_no;
    s32 area = game->area_no;
    s32 file;
    PLAYER_ARMS *player = Player_work;

    Sce_file_list_set();
    if (Area_change_state != -1) {
        file = Sce_file_list_tbl[stage][area + 1];
        if (file >= 0 && Game_work.area_file != file) {
            Cd_read_comb(file);
            Game_work.area_file = file;
        }
        Pl_equip_file_load();
        Cd_read_wait(0);
        Obj_work_flag_change(0x3FE, 0x80);
        Obj_free_commit();
    }
    Sce_stage_area_enter_tbl[stage]();
    if (Scene_work.active == 0) {
        *(u8 *)0x1F800074 = 0;
        if (Area_change_state != -1) {
            player->state_word = 0;
            player->control &= 0xBF;
        }
    }
    if (player->weapon_mode >= 0) {
        if (player->weapon_mode != 0) {
            if (player->weapon_on != 0) {
                player->weapon_right_no = (u8)player->chosen_weapon_no;
            } else {
                player->weapon_right_no = 0;
            }
            player->weapon_left_no = ((PLAYER_WORK *)player)->chosen_left_no;
        } else {
            player->weapon_right_no = 0;
            player->weapon_left_no = 0;
        }
    }
    Draw_queues_init();
    Obj_solid_lists_reset();
    Target_reset();
    Debug_menu_reset();
    Palette_dim_set();
    game->x7E[0] = 0;
    Sce_flag_off(0x1FF);
    return 0;
}

void Obj_free_below_load_area(void);

/* Loads disc file `no`; on request first closes the live objects whose model data
 * lies below 0x80190000 (Obj_free_below_load_area), and records the file as the loaded area
 * file. */
void Sce_file_load(u16 no, s32 clear, s32 record) {
    u16 keep = no; /* the distinct u16 copy is load-bearing: s32 keep gets
                      merged back into no's register (one callee-save short) */

    if (clear != 0) {
        Obj_free_below_load_area();
    }
    if (record != 0) {
        Game_work.area_file = keep;
    }
    Cd_read_comb((s16)no);
}

/* Loads the files that go with the player's equipment (knockdown_resist, move_options and
 * chosen_weapon_no) when they differ from the ones already in. */
void Pl_equip_file_load(void) {
    /* `file` MUST be s32, not s16: with s16 cc1 re-loads the table element for the
       store (lhu) and spills 8 bytes of frame (vars=8 -> frame 0x20). With s32
       the value stays in $a0 for compare + store + call arg, and cc1 emits the
       `la $v1, Game_work+0x70` address CSE on the FIRST Game_work reference
       only (0x72/0x74 stay absolute) — that asymmetry is the compiler's, not
       the source's. */
    s32 file;
    s32 weapon;

    file = Pl_equip_resist_file_tbl[*(s8 *)&((PLAYER_WORK *)Player_work)->knockdown_resist];
    if (Game_work.equip_files[0] != file) {
        Game_work.equip_files[0] = file;
        Cd_read_comb(file);
    }

    file = Pl_equip_move_file_tbl[(((PLAYER_WORK *)Player_work)->move_options << 24) >> 25];
    if (Game_work.equip_files[1] != file) {
        Game_work.equip_files[1] = file;
        Cd_read_comb(file);
    }

    weapon = *(s8 *)&((PLAYER_WORK *)Player_work)->chosen_weapon_no;
    if (weapon >= 2) {
        file = Pl_equip_weapon_file_tbl[weapon];
        if (Game_work.equip_files[2] != file) {
            Game_work.equip_files[2] = file;
            Cd_read_comb(file);
        }
    }
}

/* Called as the player takes an exit: queues the drive towards the file the
 * destination will need (its stage file, or its area file). */
void Sce_next_area_seek(void) {
    s16 *list = Sce_file_list_tbl[Area_change_stage_no[0]];
    s32 file = list[0];
    s32 area = Area_change_area_no[0];
    if (Game_work.stage_file == file) {
        file = list[area + 1];
        if (file < 0) {
            return;
        }
        if (Game_work.area_file == file) {
            return;
        }
    }
    Cd_file_seek(file);
}

extern void (*Sce_stage_file_list_tbl[])(void);
void Sce_file_list_reset(s32);

/* Builds the current stage's list of disc files: the defaults, then the changes
 * that the stage makes for the story so far. */
void Sce_file_list_set(void) {
    s8 *stage = &Game_work.stage_no;

    Sce_file_list_reset(*stage);
    Sce_stage_file_list_tbl[*stage]();
}

/* Copies stage n's default file list into its live one. */
void Sce_file_list_reset(s32 stage) {
    s32 i;

    for (i = 0; i < Sce_file_copy_tbl[stage].num; i++) {
        Sce_file_copy_tbl[stage].dst[i] = Sce_file_copy_tbl[stage].src[i];
    }
}

/* For stages whose file list never changes. */
void Sce_file_list_keep(void) {}

extern s16 Sce_st03_stage_file;
extern s16 Sce_st03_area_file_0;
extern s16 Sce_st03_area_file_1;
extern s16 Sce_st03_area_file_2;
s32 Sce_flag_test(s32 flagno);

/* Stage 0x03's file list: the stage file and three area files, by story phase. In
 * phase 0 flag 0xC picks the stage file and the area files keep their defaults. */
void Sce_file_list_st03(void) {
    s32 file;

    switch (Game_work.story_phase) {
    case 0:
        if (Sce_flag_test(0xC)) {
            Sce_st03_stage_file = 0x32;
        } else {
            Sce_st03_stage_file = 0x31;
        }
        return;
    case 1:
        Sce_st03_stage_file = 0x32;
        file = 0x36;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        Sce_st03_stage_file = 0x32;
        file = 0x34;
        break;
    default:
        Sce_st03_stage_file = 0x32;
        file = 0x35;
        break;
    }
    Sce_st03_area_file_0 = Sce_st03_area_file_1 = Sce_st03_area_file_2 = file;
}

/* Stage 0x04's stage file and first area file, by story phase and flags.
 * Case 0 keeps its gotos for the match (jump table jtbl_800108C0). */
void Sce_file_list_st04(void) {
    s8 v = Game_work.story_phase;
    s16 out;
    switch (v) {
    case 0:
        if (Sce_flag_test(6) == 0) goto d0_3C;
        if (Sce_flag_test(0x59) != 0) goto d0_3C;
        Sce_st04_stage_file = 0x3D;
        return;
    d0_3C:
        Sce_st04_stage_file = 0x3C;
        return;
    case 1:
        Sce_st04_stage_file = 0x3C;
        out = 0x3F;
        break;
    case 2:
    case 3:
        Sce_st04_stage_file = 0x3C;
        out = 0x40;
        break;
    case 4:
    case 5:
        Sce_st04_stage_file = 0x3C;
        out = 0x41;
        break;
    case 0xB:
        Sce_st04_stage_file = 0x3C;
        out = 0x43;
        break;
    default:
        Sce_st04_stage_file = 0x3C;
        out = 0x42;
        break;
    }
    Sce_st04_area_file = out;
}

/* Stage 0x05's first area file, by flags, then story phase. The || ternary is
 * needed for the match: it keeps `out` in $v0 (jump table jtbl_800108F0). */
void Sce_file_list_st05(void) {
    s8 v;
    s16 out;
    if (Sce_flag_test(0x204) != 0 && Sce_flag_test(0x206) == 0) {
        out = 0x4F;
    } else if (Sce_flag_test(0x212) != 0 && Sce_flag_test(0x213) == 0) {
        out = 0x4E;
    } else if (Sce_flag_test(0x200) != 0) {
        out = 0x4C;
    } else {
        v = Game_work.story_phase;
        switch (v) {
        case 0:
            out = (Sce_flag_test(2) == 0 || Sce_flag_test(1) != 0) ? 0x4A : 0x4B;
            break;
        case 1:
            out = 0x4D;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            out = 0x50;
            break;
        case 6:
        case 7:
            out = 0x51;
            break;
        case 0xB:
            out = 0x53;
            break;
        default:
            out = 0x52;
            break;
        }
    }
    Sce_st05_area_file = out;
}

/* Stage 0x06's first area file, by story phase; in phase 0 also the third one, by
 * flag 0x630. */
void Sce_file_list_st06(void) {
    s8 v = Game_work.story_phase;
    s16 out;

    switch (v) {
    case 0:
        Sce_st06_area_file = 0x59;
        if (Sce_flag_test(0x630)) {
            Sce_st06_area_file_2 = 0x61;
        } else {
            Sce_st06_area_file_2 = 0x5F;
        }
        return;
    case 1:
        out = 0x5A;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        out = 0x5B;
        break;
    default:
        out = 0x5C;
        break;
    }
    Sce_st06_area_file = out;
}

/* Stage 0x07's files for areas 5 to 8: a different one in story phase 6. */
void Sce_file_list_st07(void) {
    if (Game_work.story_phase == 6) {
        Sce_st07_area8_file = 0x67;
        Sce_st07_area7_file = 0x67;
        Sce_st07_area6_file = 0x67;
        Sce_st07_area5_file = 0x67;
    } else {
        Sce_st07_area8_file = 0x66;
        Sce_st07_area7_file = 0x66;
        Sce_st07_area6_file = 0x66;
        Sce_st07_area5_file = 0x66;
    }
}

extern s16 Sce_st08_area_file; // sdata ($gp)

/* Stage 0x08's first area file, by story phase. */
void Sce_file_list_st08(void) {
    s8 v = Game_work.story_phase;
    Sce_st08_area_file = (v < 0) ? 0x6B : (v < 6) ? 0x69 : (v < 8) ? 0x6A : 0x6B;
}

extern s16 Sce_st0A_area_file; // sdata ($gp)

/* Stage 0x0A's first area file, by story phase. */
void Sce_file_list_st0A(void) {
    s8 v = Game_work.story_phase;
    Sce_st0A_area_file = (v < 0) ? 0x78 : (v < 2) ? 0x76 : (v < 6) ? 0x77 : 0x78;
}

extern s16 Sce_st0B_area0_file; /* gp-accessed scalars (sdata) */
extern s16 Sce_st0B_area2_file;
extern s16 Sce_st0B_area3_file;

/* Stage 0x0B's files for areas 0, 2 and 3, by story phase and flags 0x1B and
 * 0x1C; -1 means the area has no file. */
void Sce_file_list_st0B(void) {
    s16 v;

    if (Game_work.story_phase == 5) {
        if (Sce_flag_test(0x1C)) {
            Sce_st0B_area0_file = 0x7A;
            Sce_st0B_area2_file = 0x7C;
            Sce_st0B_area3_file = -1;
            return;
        }
        if (Sce_flag_test(0x1B)) {
            Sce_st0B_area3_file = -1;
            Sce_st0B_area2_file = -1;
            Sce_st0B_area0_file = -1;
            return;
        }
        v = 0x7A;
    } else {
        v = 0x7B;
    }
    Sce_st0B_area3_file = v;
    Sce_st0B_area2_file = v;
}

/* Stage 0x0C's stage file, by story phase and flag 0x30. The switch shape is
 * needed for the match. */
void Sce_file_list_st0C(void) {
    s8 v = Game_work.story_phase;
    s16 out;
    switch (v) { /* switch keeps the case tree + un-cross-jumped 0x81 legs */
    case 1:
    case 2:
    case 3:
        if (Sce_flag_test(0x30) == 0) {
            out = 0x82;
            break;
        }
        /* fallthrough */
    case 0:
    default:
        out = 0x81;
        break;
    }
    Sce_st0C_stage_file = out;
}

/* Stage 0x0D's first area file, by story phase. The switch is needed for the
 * match (if/else inverts a branch). */
void Sce_file_list_st0D(void) {
    s8 v = Game_work.story_phase;
    s16 out;
    switch (v) { /* irregular — switch keeps ==5 leg beqz+j shape; if/else inverts */
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        out = 0x85;
        break;
    case 5:
        out = 0x86;
        break;
    default:
        out = 0x87;
        break;
    }
    Sce_st0D_area_file = out;
}

/* Stage 0x0F's third area file, by story phase. Its jump table sits in .rodata
 * at 0x80010920. */
void Sce_file_list_st0F(void) {
    s8 v = Game_work.story_phase;
    s16 out;
    switch (v) {
    case 0:
        out = 0x8E;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        out = 0x8F;
        break;
    case 6:
    case 7:
        out = 0x90;
        break;
    default:
        out = 0x91;
        break;
    }
    Sce_st0F_area_file_2 = out;
}

/* Stage 0x10's stage file and first area file, by story phase. */
void Sce_file_list_st10(void) {
    s8 x;

    if (Game_work.story_phase == 1) {
        Sce_st10_stage_file = 0x93;
    } else {
        Sce_st10_stage_file = 0x94;
    }
    x = Game_work.story_phase;
    Sce_st10_area_file = (x < 0) ? 0x97 : (x < 2) ? 0x95 : (x < 5) ? 0x96 : 0x97;
}

/* Stage 0x11's stage file and first area file, by story phase. */
void Sce_file_list_st11(void) {
    s8 x;

    if (Game_work.story_phase == 1) {
        Sce_st11_stage_file = 0x9D;
    } else {
        Sce_st11_stage_file = 0x9E;
    }
    x = Game_work.story_phase;
    Sce_st11_area_file = (x < 0) ? 0xA1 : (x < 2) ? 0x9F : (x < 5) ? 0xA0 : 0xA1;
}

/* Stage 0x1B's files for areas 0 to 2, in story phases 0 to 5 and 0xB only. */
void Sce_file_list_st1B(void) {
    s8 v = Game_work.story_phase;
    s16 out;
    switch (v) {
    case 0:
    case 1:
    case 2:
    case 3:
        out = 0xC3;
        break;
    case 4:
        out = 0xC4;
        break;
    case 0xB:
        out = 0xC4;
        break;
    default:
        return;
    }
    Sce_st1B_area2_file = out;
    Sce_st1B_area1_file = out;
    Sce_st1B_area0_file = out;
}
