#include "common.h"

/* Keep these routines in link order. */
/* Resets the message window state. */
void func_8005C258(void) {
    extern u8 D_800BBD78[];
    extern u8 D_800BBD9C[];
    extern u8 Scene_work[];
    extern s32 D_80098AF0;
    extern s32 D_8009800C;
    extern s32 D_80098008;
    extern s32 D_8009801C;
    void func_800177CC();

    func_800177CC(D_800BBD78, D_800BBD78 + 0xD4);
    D_800BBD78[0] = 3;
    D_800BBD9C[0] = 3;
    D_80098AF0 = 0;
    D_8009800C = 5;
    Scene_work[0] = 0;
    D_80098008 = 0;
    D_8009801C = 0;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8005C258", func_8005C2B8);
