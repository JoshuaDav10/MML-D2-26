#include "common.h"

INCLUDE_ASM("config/overlay/splat.us.ARM11R/../../../asm/ARM11R/ovl0__progbin_r3_shl0c.bin/nonmatchings/Code800D8804", func_800D8804);

INCLUDE_ASM("config/overlay/splat.us.ARM11R/../../../asm/ARM11R/ovl0__progbin_r3_shl0c.bin/nonmatchings/Code800D8804", func_800D8840);

INCLUDE_ASM("config/overlay/splat.us.ARM11R/../../../asm/ARM11R/ovl0__progbin_r3_shl0c.bin/nonmatchings/Code800D8804", func_800D8A88);

/*
 * Returns 0 when a bit of D_800B52CC and D_800B52EC is shared and
 * func_8004324C accepts the player, else 1.
 */
s32 func_800D8D28(void) {
    s32 func_8004324C();
    extern u8 Player_work[];
    extern u16 D_800B52CC;
    extern u16 D_800B52EC;

    if ((D_800B52CC & D_800B52EC) && func_8004324C(Player_work) != 0) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM("config/overlay/splat.us.ARM11R/../../../asm/ARM11R/ovl0__progbin_r3_shl0c.bin/nonmatchings/Code800D8804", func_800D8D74);

INCLUDE_ASM("config/overlay/splat.us.ARM11R/../../../asm/ARM11R/ovl0__progbin_r3_shl0c.bin/nonmatchings/Code800D8804", func_800D8E8C);
