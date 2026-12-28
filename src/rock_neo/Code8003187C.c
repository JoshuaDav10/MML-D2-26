#include "common.h"
#include "rock_neo/player_work.h"

/* Keep these routines in link order. */
/* Releases one of the 4 big actor slots (0x5A4 bytes each): marks it in Big_actor_free_bits for
 * Obj_free_commit to free, and clears its state byte. A slot that is not live is not marked. */
void Big_actor_free(u8 *slot) {
    extern u8 Big_actor_pool[];
    extern u32 Big_actor_free_bits;
    extern u32 Big_actor_live_bits;
    u32 index = (u32)(slot - Big_actor_pool) / 0x5A4;

    Big_actor_free_bits |= 0x80000000U >> index;
    Big_actor_free_bits &= Big_actor_live_bits;
    *slot = 0;
}

/* Releases one of the 32 slots of the shot pool at Shot_pool (0x10C bytes each: stage
 * shots, thrown objects and other small things). Freed for reuse by Obj_free_commit. */
void Shot_free(u8 *slot) {
    extern u8 Shot_pool[];
    extern u32 Shot_free_bits;
    extern u32 Shot_live_bits;
    u32 index = (u32)(slot - Shot_pool) / 0x10C;

    Shot_free_bits |= 0x80000000U >> index;
    Shot_free_bits &= Shot_live_bits;
    *slot = 0;
}

/* Releases one of the 16 slots of the 0x10C-byte pool at Pl_shot_pool (the weapon
 * programs use it for the player's shots). Freed for reuse by Obj_free_commit. */
void Pl_shot_free(u8 *slot) {
    extern u8 Pl_shot_pool[];
    extern u32 Pl_shot_free_bits;
    extern u32 Pl_shot_live_bits;
    u32 index = (u32)(slot - Pl_shot_pool) / 0x10C;

    Pl_shot_free_bits |= 0x80000000U >> index;
    Pl_shot_free_bits &= Pl_shot_live_bits;
    *slot = 0;
}

/* Releases one of the 64 effect slots (0x48 bytes each, class 0x80, two bit words
 * of 32), taken with Effect_alloc. The slot is freed for reuse by Obj_free_commit. */
void Effect_free(u8 *slot) {
    extern u8 Effect_pool[];
    extern u32 Effect_free_bits[];
    extern u32 Effect_live_bits[];
    u32 index = (u32)(slot - Effect_pool) / 72;

    Effect_free_bits[index >> 5] |= 0x80000000U >> (index & 0x1F);
    Effect_free_bits[index >> 5] &= Effect_live_bits[index >> 5];
    *slot = 0;
}

/* Releases one of the 0x24-byte event work slots. Freed for reuse by Obj_free_commit. */
void Close_EVE_WORK(u8 *slot) {
    extern u8 Eve_work_pool[];
    extern u32 Eve_work_free_bits;
    extern u32 Eve_work_live_bits;
    u32 index = (u32)(slot - Eve_work_pool) / 36;

    Eve_work_free_bits |= 0x80000000U >> index;
    Eve_work_free_bits &= Eve_work_live_bits;
    *slot = 0;
}

/* Releases one of the 32 small object slots at Small_obj_pool (0x50 bytes each;
 * what they have in common is unknown). Freed for reuse by Obj_free_commit. */
void Small_obj_free(u8 *slot) {
    extern u8 Small_obj_pool[];
    extern u32 Small_obj_free_bits;
    extern u32 Small_obj_live_bits;
    u32 index = (u32)(slot - Small_obj_pool) / 0x50;

    Small_obj_free_bits |= 0x80000000U >> index;
    Small_obj_free_bits &= Small_obj_live_bits;
    *slot = 0;
}

extern s32 Shot_live_bits;
extern s32 Actor_live_bits;
extern s32 Eve_work_live_bits;
extern s32 Shot_free_bits;
extern s32 Actor_free_bits;
extern s32 Eve_work_free_bits;
extern s32 Effect_live_bits;
extern s32 Effect_live_bits_second;
extern s32 Effect_free_bits;
extern s32 Effect_free_bits_second;
extern s32 Small_obj_live_bits;
extern s32 Pl_shot_live_bits;
extern s32 Small_obj_free_bits;
extern s32 Pl_shot_free_bits;
extern s32 Big_actor_live_bits;
extern s32 Big_actor_free_bits;

/* Carries out the releases asked for since the last call: takes each pool's pending bits
 * out of its live mask and empties the pending words. Called from the main loop and on
 * area loads. */
void Obj_free_commit(void) {
    s32 actors;
    s32 big;
    s32 shots;
    s32 effects0;
    s32 effects1;
    s32 events;
    s32 small;
    s32 pl_shots;

    pl_shots = Pl_shot_free_bits;
    actors = Actor_free_bits;
    big = Big_actor_free_bits;
    shots = Shot_free_bits;
    effects0 = Effect_free_bits;
    effects1 = Effect_free_bits_second;
    events = Eve_work_free_bits;
    small = Small_obj_free_bits;
    Pl_shot_free_bits = 0;
    Actor_free_bits = 0;
    Big_actor_free_bits = 0;
    Shot_free_bits = 0;
    Effect_free_bits = 0;
    Effect_free_bits_second = 0;
    Eve_work_free_bits = 0;
    Small_obj_free_bits = 0;
    Pl_shot_live_bits &= ~pl_shots;
    Actor_live_bits &= ~actors;
    Big_actor_live_bits &= ~big;
    Shot_live_bits &= ~shots;
    Effect_live_bits &= ~effects0;
    Effect_live_bits_second &= ~effects1;
    Eve_work_live_bits &= ~events;
    Small_obj_live_bits &= ~small;
}

/* How much to add to `heading` this frame to turn from `from` toward `to` on the ground
 * plane (0x1000 is a full turn). Returns `rate`, or the whole remaining gap once that is
 * under twice `rate`, so the turn ends exactly on the target and a step can be nearly
 * twice `rate`. Positive when the short way round is up, negative when it is down. */
s16 Vec_turn_step(void *from, void *to, s16 heading, s16 rate) {
    s32 Vec_heading();
    s16 step = rate;
    u32 turn = (Vec_heading(from, to) - heading) & 0xFFF;

    if (turn < 0x800 && turn < rate << 1) {
        step = turn;
    } else if (turn >= 0x800 && 0x1000 - turn < step << 1) {
        step = 0x1000 - turn;
    }
    return (turn > 0x800) ? -step : step;
}

/* The same stepping as Vec_turn_step, for the pitch angle from `from` toward `to` (used to
 * aim joints and guns up and down): `rate`, or the whole gap once it is under twice
 * `rate`, signed by direction. 0xC00 is level, as in Vec_pitch. */
s16 Vec_pitch_step(void *from, void *to, s16 heading, s16 rate) {
    s32 Vec_pitch();
    s16 step = rate;
    u32 turn = (Vec_pitch(from, to) - heading) & 0xFFF;

    if (turn < 0x800 && turn < rate << 1) {
        step = turn;
    } else if (turn >= 0x800 && 0x1000 - turn < step << 1) {
        step = 0x1000 - turn;
    }
    return (turn > 0x800) ? -step : step;
}

/* The signed step that turns the angle `current` toward the angle `target` the short way
 * round, at most `limit`. For callers that already know the target angle. */
s16 Angle_turn_step(s32 target, s32 current, s16 limit) {
    s16 step = limit;
    s16 turn = target - current;

    if (turn < 0) {
        turn += 0x1000;
    }
    if (turn < 0x800) {
        if (turn < limit) {
            step = turn;
        }
    } else {
        if (limit > 0x1000 - turn) {
            step = turn - 0x1000;
        } else {
            step = -limit;
        }
    }
    return step;
}

/* Whether two facing windows both hold, for 16.16 positions: `to` lies within +-range of
 * `heading` as seen from `from`, and `from` lies within +-range2 of `heading2` (usually the
 * heading of `to`) as seen from `to`. Both windows are on the ground plane. */
s32 Vec_facing_check_fixed(void *from, s32 heading, s32 range, void *to, s32 heading2, s32 range2) {
    s32 Vec_heading_fixed();
    s32 bearing = Vec_heading_fixed(from, to);
    s32 reverse;
    s32 turn;

    heading2 -= 0x800;
    reverse = (range2 + (bearing - heading2)) & 0xFFF;
    turn = (range + (bearing - heading)) & 0xFFF;
    if (turn <= (s16)range * 2 && reverse <= (s16)range2 * 2) {
        return 1;
    }
    return 0;
}

/* Like Vec_facing_check_fixed but the second window is not turned round: the direction from `from`
 * to `to` must be within +-width of `facing` and within +-width2 of `facing2`, so with
 * facing2 the heading of `to`, it asks whether `to` is turned away. 16.16 positions. */
s32 Vec_facing_away_check_fixed(void *from, s32 facing, s32 width, void *to, s32 facing2, s32 width2) {
    s32 Vec_heading_fixed();
    s32 heading = Vec_heading_fixed(from, to);
    s32 turn2 = (width2 + (heading - facing2)) & 0xFFF;
    s32 turn = (width + (heading - facing)) & 0xFFF;

    if (turn <= (s16)width * 2 && turn2 <= (s16)width2 * 2) {
        return 1;
    }
    return 0;
}

/* Vec_facing_check_fixed for s16 positions: `to` is inside +-range of `heading`, and `from` is
 * inside +-range2 of `heading2` as seen from `to`. */
s32 Vec_facing_check(void *from, s32 heading, s32 range, void *to, s32 heading2, s32 range2) {
    s32 Vec_heading();
    s32 bearing = Vec_heading(from, to);
    s32 reverse;
    s32 turn;

    heading2 -= 0x800;
    reverse = (range2 + (bearing - heading2)) & 0xFFF;
    turn = (range + (bearing - heading)) & 0xFFF;
    if (turn <= (s16)range * 2 && reverse <= (s16)range2 * 2) {
        return 1;
    }
    return 0;
}

/* Which side of an object a hit came from. Bits 16-17: 0 front, 1 back, 3 the side of
 * Obj_move_by_heading's positive `side`, 2 the other one (only 0 and 1 when mode is 0).
 * The low 12 bits plus 0x800 are the heading that would put the source squarely on that
 * side. So for a front hit they point away from the source, for a back hit toward it, and
 * for the sides a quarter turn from it.
 * If bit 0 of `other`+6 is set, `other` is the source's position; if not, the direction is
 * taken from `other` to Vec_zero, a zero vector (`other` is probably then a velocity). */
s32 Hit_side_calc(void *self, void *other, s16 heading, u16 mode) {
    extern u8 Vec_zero[];
    s32 Vec_heading();
    s32 code = 0;
    s32 angle;

    if (((u16 *)other)[3] & 1) {
        angle = Vec_heading(self, other);
    } else {
        angle = Vec_heading(other, Vec_zero);
    }
    if (mode == 0) {
        if (((((s16)angle - heading) + 0x400) & 0xFFF) < 0x800) {
            code = ((s16)angle + 0x800) & 0xFFF;
        } else {
            code = (angle & 0xFFF) | 0x10000;
        }
    } else {
        if (((((s16)angle - heading) + 0x200) & 0xFFF) < 0x400) {
            code = ((s16)angle + 0x800) & 0xFFF;
        } else if (((((s16)angle - heading) + 0x600) & 0xFFF) < 0x400) {
            code = (((s16)angle - 0x400) & 0xFFF) | 0x30000;
        } else if (((((s16)angle - heading) + 0xA00) & 0xFFF) < 0x400) {
            code = (angle & 0xFFF) | 0x10000;
        } else if (((((s16)angle - heading) + 0xE00) & 0xFFF) < 0x400) {
            code = (((s16)angle + 0x400) & 0xFFF) | 0x20000;
        }
    }
    return code;
}

/* Starts animation `anim` of the player's main track at step `frame`, then unpacks the
 * pose and builds the model at once. Groups 0x4x/0x5x and 0x6x/0x7x use other tables
 * when the right (+0x170) or left (+0x171) weapon number is not 0. */
void Pl_anim_set(PLAYER_WORK *actor, u32 anim, s32 frame) {
    typedef struct {
        s32 word;
        s32 pose;
    } Frame_800320B8;
    extern Frame_800320B8 *Pl_anim_steps_tbl[];
    extern Frame_800320B8 *Pl_anim_steps_80_tbl[];
    extern Frame_800320B8 *Pl_anim_steps_right_bare_tbl[];
    extern Frame_800320B8 *Pl_anim_steps_right_armed_tbl[];
    extern Frame_800320B8 *Pl_anim_steps_left_bare_tbl[];
    extern Frame_800320B8 *Pl_anim_steps_left_armed_tbl[];
    void Pl_model_build();
    void Pl_pose_unpack();
    Frame_800320B8 *track;
    Frame_800320B8 *current;

    switch (anim >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        track = Pl_anim_steps_tbl[anim];
        break;
    case 4:
    case 5:
        if (actor->weapon_right_no != 0) {
            track = Pl_anim_steps_right_armed_tbl[anim];
        } else {
            track = Pl_anim_steps_right_bare_tbl[anim];
        }
        break;
    case 6:
    case 7:
        if (actor->weapon_left_no != 0) {
            track = Pl_anim_steps_left_armed_tbl[anim];
        } else {
            track = Pl_anim_steps_left_bare_tbl[anim];
        }
        break;
    case 8:
    default:
        track = Pl_anim_steps_80_tbl[anim];
        break;
    }
    current = track + frame;
    actor->anim_steps = track;
    actor->anim_step = current;
    actor->anim_no = anim;
    *(s32 *)&actor->anim_start = current->word;
    Pl_pose_unpack(actor);
    Pl_model_build(actor);
}

/* Starts animation `anim` of the player's second track (the parts that move apart from
 * the main one) at step `frame`. Does not build the model; the second argument, the part
 * set the callers pass, is not used here. */
void Pl_anim2_set(PLAYER_WORK *actor, s32 unused, u32 anim, s32 frame) {
    typedef struct {
        s32 word;
        s32 pose;
    } Frame_800321C8;
    extern Frame_800321C8 *Pl_anim_steps_tbl[];
    extern Frame_800321C8 *Pl_anim_steps_80_tbl[];
    extern Frame_800321C8 *Pl_anim_steps_right_bare_tbl[];
    extern Frame_800321C8 *Pl_anim_steps_right_armed_tbl[];
    extern Frame_800321C8 *Pl_anim_steps_left_bare_tbl[];
    extern Frame_800321C8 *Pl_anim_steps_left_armed_tbl[];
    Frame_800321C8 *track;
    Frame_800321C8 *current;

    switch (anim >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        track = Pl_anim_steps_tbl[anim];
        break;
    case 4:
    case 5:
        if (actor->weapon_right_no != 0) {
            track = Pl_anim_steps_right_armed_tbl[anim];
        } else {
            track = Pl_anim_steps_right_bare_tbl[anim];
        }
        break;
    case 6:
    case 7:
        if (actor->weapon_left_no != 0) {
            track = Pl_anim_steps_left_armed_tbl[anim];
        } else {
            track = Pl_anim_steps_left_bare_tbl[anim];
        }
        break;
    case 8:
    default:
        track = Pl_anim_steps_80_tbl[anim];
        break;
    }
    current = track + frame;
    actor->anim2_steps = track;
    actor->anim2_step = current;
    actor->anim2_no = anim;
    *(s32 *)&actor->anim2_start = current->word;
}

RODATA_WORDS(D_80010AE0, "0x00000000");
