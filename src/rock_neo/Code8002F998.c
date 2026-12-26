#include "common.h"
#include "auto_draft.h"

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002F998(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) + M2C_FIELD(arg1, u16 *, 4));
}

