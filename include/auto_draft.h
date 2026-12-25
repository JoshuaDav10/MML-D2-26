#ifndef AUTO_DRAFT_H
#define AUTO_DRAFT_H

/* Helpers for functions that ./mml auto translated with no person or model.
 * Such a function is byte-exact but reaches fields by raw offset. When one is
 * read and named, give it real struct fields and drop this include. */

#include "types.h"

#ifndef NULL
#define NULL 0
#endif

typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;

/* The field of the given type at a byte offset from a pointer. */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_UNALIGNED32(expr) (expr)

#endif
