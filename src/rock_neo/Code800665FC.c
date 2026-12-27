#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Runs the memory card menu for one frame: stores arg and the pad state in its record and calls the routine
 * of the menu's mode. The caller adds the result to its own step: non-zero once the menu is done. */
void func_800665FC(s32 arg)
{
    extern u8 D_80098910[];
    extern u16 D_80098912[];
    extern s8 D_80098914[];
    extern u16 D_80098918[];
    extern u16 D_8009891A[];
    extern u16 Pad_held;
    extern u16 Pad_pressed;
    extern void (*D_8008FD10[])();

    D_80098912[0] = arg;
    D_8009891A[0] = Pad_pressed;
    D_80098918[0] = Pad_held;
    D_8008FD10[D_80098914[0]](D_80098910);
}

M2C_UNK func_800666D8(void *);
M2C_UNK func_80066714(void *);
M2C_UNK func_80067884();

/* Mode 0 of the memory card menu: sets up the file rows and goes to mode 1 (save) when the caller's arg is non-zero,
 * to mode 2 (load) when it is 0, running that mode's first step at once. */
void func_80066664(void *menu) {
    M2C_FIELD(menu, s16 *, 0) = 1;
    if (M2C_FIELD(menu, u16 *, 2) == 0) {
        M2C_FIELD(menu, s8 *, 4) = 2;
        M2C_FIELD(menu, s8 *, 5) = 0;
        M2C_FIELD(menu, s16 *, 6) = 0;
        func_80067884();
        func_80066714(menu);
        return;
    }
    M2C_FIELD(menu, s8 *, 4) = 1;
    M2C_FIELD(menu, s8 *, 5) = 0;
    M2C_FIELD(menu, s16 *, 6) = 0;
    func_80067884();
    func_800666D8(menu);
}

