#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800364B0", func_800364B0);
M2C_UNK SetFogNear(u16, M2C_UNK);
extern u16 D_800BC81C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8003697C(void) {
    *(s8 *)0x1F800074 = 0;
    *(s16 *)0x1F800006 = 0xE00;
    *(s16 *)0x1F800076 = 0xE00;
    SetFogNear(D_800BC81C, 0x180);
}

/* Set up fog depth for render mode 1. */
void func_800369C0(void) {
    s32 near;

    *(u8 *)0x1F800074 = 1;
    *(u16 *)0x1F800006 = 0x680;
    *(u16 *)0x1F800076 = 0x680;
    near = D_800BC81C * 2;
    if ((u32)near >= 0x3333) {
        near = D_800BC81C;
    }
    ((void (*)(s32, s32))SetFogNear)(near, 0x180);
}

/* Set up fog depth for render mode 2. */
void func_80036A1C(void) {
    s32 near;

    *(u8 *)0x1F800074 = 2;
    *(u16 *)0x1F800006 = 0x300;
    *(u16 *)0x1F800076 = 0x300;
    near = D_800BC81C * 4;
    if ((u32)near >= 0x3333) {
        near = D_800BC81C;
    }
    ((void (*)(s32, s32))SetFogNear)(near, 0x180);
}

