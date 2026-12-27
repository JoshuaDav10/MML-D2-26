#include "common.h"

INCLUDE_ASM("config/overlay/splat.us.ARM07R/../../../asm/ARM07R/ovl0__progbin_r3_shl07.bin/nonmatchings/Code800D8804", func_800D8804);

#include "types.h"
/* Moves to the next step of the routine at 0x8 and sounds 0x12B. */
void func_800D8840(u8 *shot) {
    void func_800354E0();
    void Sound_call2();
    u8 unused[24];

    func_800354E0(*(s8 *)(shot + 0xD));
    shot[0xB] = 0;
    shot[8]++;
    Sound_call2(0x12B, shot + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ARM07R/../../../asm/ARM07R/ovl0__progbin_r3_shl07.bin/nonmatchings/Code800D8804", func_800D888C);

INCLUDE_ASM("config/overlay/splat.us.ARM07R/../../../asm/ARM07R/ovl0__progbin_r3_shl07.bin/nonmatchings/Code800D8804", func_800D8C20);
