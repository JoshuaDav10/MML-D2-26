#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Feeds the pad state to the handler of the current menu mode. */
void func_800665FC(s32 arg)
{
    extern u8 D_80098910[];
    extern u16 D_80098912[];
    extern s8 D_80098914[];
    extern u16 D_80098918[];
    extern u16 D_8009891A[];
    extern u16 D_800C0C26;
    extern u16 D_800C0C2A;
    extern void (*D_8008FD10[])();

    D_80098912[0] = arg;
    D_8009891A[0] = D_800C0C2A;
    D_80098918[0] = D_800C0C26;
    D_8008FD10[D_80098914[0]](D_80098910);
}

M2C_UNK func_800666D8(void *);
M2C_UNK func_80066714(void *);
M2C_UNK func_80067884();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80066664(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = 1;
    if (M2C_FIELD(arg0, u16 *, 2) == 0) {
        M2C_FIELD(arg0, s8 *, 4) = 2;
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s16 *, 6) = 0;
        func_80067884();
        func_80066714(arg0);
        return;
    }
    M2C_FIELD(arg0, s8 *, 4) = 1;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s16 *, 6) = 0;
    func_80067884();
    func_800666D8(arg0);
}

