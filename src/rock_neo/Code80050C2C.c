#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80050C2C", func_80050C2C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80050C2C", func_800514FC);
/* Reports whether the player is pressing the talk button and is free to use it. */
s32 func_80051970(u8 *player) {
    s32 func_8004324C();

    if (player != 0) {
        u32 state = player[9];
        s32 busy = *(s32 *)(player + 0x184);
        u16 pressed = *(u16 *)(player + 0x11E);

        if (busy == 0 && (state < 2 || state == 4)) {
            if ((*(u16 *)(player + 0x136) & pressed) && !func_8004324C()) {
                return 1;
            }
        }
    }
    return 0;
}

/* Opens the message for a locked object unless its flags say it was already dealt with. */
s32 func_800519E4(u16 *object) {
    s32 Sce_flag_test();
    void func_80063BC8();

    if (Sce_flag_test(0x7E0) == 0 && Sce_flag_test((*object & 0x1F) | 0x7E0) == 0) {
        return 0;
    }
    if (Sce_flag_test(0x7C0) != 0 || Sce_flag_test((*object & 0x1F) | 0x7C0) != 0) {
        return 1;
    }
    func_80063BC8(0, 0, 0, *(s16 *)&object[2]);
    return 1;
}

/* Runs the one-time event attached to a trigger kind and reports whether it fired. */
s32 func_80051A78(s16 *trigger) {
    typedef struct {
        u8 pad0[0x52];
        s8 busy;
    } Game_80051A78;
    extern Game_80051A78 Game_work;
    s32 Sce_flag_test();
    void Sce_flag_on();
    void func_8001DDE4();

    switch (trigger[1]) {
    case 0:
        break;
    case 1:
        if (Game_work.busy == 0) {
            if (Sce_flag_test(0x2C) != 0) {
                func_8001DDE4(0x1B);
                return 1;
            }
            return 0;
        }
        break;
    case 2:
        if (Sce_flag_test(0x28) == 0) {
            Sce_flag_on(0x28);
            func_8001DDE4(0x18);
            return 1;
        }
        break;
    case 3:
        if (Sce_flag_test(0x29) == 0) {
            Sce_flag_on(0x29);
            func_8001DDE4(0x27);
            return 1;
        }
        break;
    }
    return 0;
}

