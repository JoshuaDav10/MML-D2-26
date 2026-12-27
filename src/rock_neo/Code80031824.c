#include "common.h"

/* D_8009F108 is the base of a 16-entry array of 0x3C0-byte work slots (stride confirmed
 * by func_800411DC, which walks it with `+= 0x3C0` for 0x10 iterations).
 * Its address is taken via lui/addiu, so it must be an unsized ARRAY extern — a scalar
 * extern would compile to a $gp-relative access and flip the addressing mode. (LESSONS §2.) */
extern u8 D_8009F108[];

/* Both are reached by bare lui/%lo, never %gp_rel, so plain scalar externs are correct. */
extern u32 D_8009880C;
extern u32 D_800987E8;

/* Releases a slot of the 16-entry pool of 0x3C0-byte objects (stage enemies, it seems).
 * The slot is only marked for release (D_8009880C); func_80031AA4 later clears it from
 * the live mask (D_800987E8), so it cannot be claimed again before then.
 * The index is an unsigned divide by 0x3C0, not a pointer subtraction: needed for the match. */
void func_80031824(u8 *slot) {
    u32 index = ((u32)slot - (u32)D_8009F108) / 0x3C0;

    D_8009880C |= 0x80000000 >> index;
    D_8009880C &= D_800987E8;
    *slot = 0;
}
