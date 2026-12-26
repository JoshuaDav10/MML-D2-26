#include "common.h"
#include "auto_draft.h"

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002DE34(s32 arg0, s32 arg1, void *arg2) {
    void *temp_a1;

    temp_a1 = (arg1 * 0x10) + arg0;
    M2C_FIELD(temp_a1, s32 *, 4) = (s32) M2C_FIELD(arg2, s32 *, 0);
    M2C_FIELD(temp_a1, s32 *, 8) = (s32) M2C_FIELD(arg2, s32 *, 4);
    M2C_FIELD(temp_a1, s32 *, 0xC) = (s32) M2C_FIELD(arg2, s32 *, 8);
}

