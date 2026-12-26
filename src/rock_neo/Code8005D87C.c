#include "common.h"

/* Keep these routines in link order. */
extern s32 D_800BBE2C;
extern s32 D_800BBE30;
extern s32 D_800BBE34;
extern s32 D_800BBE38;
extern s32 D_800BBE3C;
extern s32 D_800BBE40;
extern s32 D_800BBE44;
extern s32 D_800BBE48;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8005D87C(void) {
    D_800BBE2C = 0;
    D_800BBE30 = 0;
    D_800BBE34 = 0;
    D_800BBE38 = 0;
    D_800BBE3C = 0;
    D_800BBE40 = 0;
    D_800BBE44 = 0;
    D_800BBE48 = 0;
}

/* Releases voice slot 0 if it is idle and the caller asks; returns whether it is free or busy. */
s32 func_8005D8C4(s32 release)
{
    extern s8 D_800BBD82;
    extern s8 D_800BBD83;
    extern s16 D_800BBD90;
    extern s16 D_800BBD94;
    void func_8005D4F8();
    extern u8 D_800BBD85;

    if (D_800BBD94 > 0) {
        return 0;
    }
    if (D_800BBD85 == 0 || D_800BBD85 == 3) {
        if (release != 0) {
            func_8005D4F8();
            D_800BBD82 = 0;
            D_800BBD83 = 0;
            D_800BBD90 = 0;
            return 1;
        }
        return 0;
    }
    return 1;
}

