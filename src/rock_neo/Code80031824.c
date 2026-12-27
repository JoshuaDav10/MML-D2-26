#include "common.h"

/* Actor_pool is the base of a 16-entry array of 0x3C0-byte work slots (stride confirmed
 * by Pl_examine_check, which walks it with `+= 0x3C0` for 0x10 iterations).
 * Its address is taken via lui/addiu, so it must be an unsized ARRAY extern — a scalar
 * extern would compile to a $gp-relative access and flip the addressing mode. (LESSONS §2.) */
extern u8 Actor_pool[];

/* Both are reached by bare lui/%lo, never %gp_rel, so plain scalar externs are correct. */
extern u32 Actor_free_bits;
extern u32 Actor_live_bits;

/* Releases a slot of the 16-entry pool of 0x3C0-byte objects (stage enemies, it seems).
 * The slot is only marked for release (Actor_free_bits); Obj_free_commit later clears it from
 * the live mask (Actor_live_bits), so it cannot be claimed again before then.
 * The index is an unsigned divide by 0x3C0, not a pointer subtraction: needed for the match. */
void Actor_free(u8 *slot) {
    u32 index = ((u32)slot - (u32)Actor_pool) / 0x3C0;

    Actor_free_bits |= 0x80000000 >> index;
    Actor_free_bits &= Actor_live_bits;
    *slot = 0;
}
