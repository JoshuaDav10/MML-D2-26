#include "common.h"
#include "auto_draft.h"

extern M2C_UNK Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8004327C(s32 arg0) {
    return -((u32) M2C_FIELD(&Game_work, u32 *, 0x1C) < (u32) -arg0);
}

