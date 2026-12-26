#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 D_800A38F0;
extern u8 D_800A38F8;
extern u8 D_800A38F9;
extern u8 D_800A38FA;
extern u8 D_800A38FB;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8005EBE4(void) {
    D_800A38F0 = 0;
    D_800A38F8 = M2C_FIELD(&Player_work, u8 *, 0x450);
    D_800A38F9 = M2C_FIELD(&Player_work, u8 *, 0x451);
    D_800A38FA = M2C_FIELD(&Player_work, u8 *, 0x452);
    D_800A38FB = M2C_FIELD(&Player_work, u8 *, 0x170);
}

