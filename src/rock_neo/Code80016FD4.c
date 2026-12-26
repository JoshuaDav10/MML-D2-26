#include "common.h"

/* Keep these routines in link order. */
/* Calls the update handler of every live object in the 16-slot pool. */
void func_80016FD4(void)
{
    extern u8 *D_80098820;
    extern u8 D_8009F108[];

    for (D_80098820 = D_8009F108; D_80098820 < D_8009F108 + 0x3C00; D_80098820 += 0x3C0) {
        if (*(s8 *)D_80098820 & D_80098820[6] & 1) {
            (*(void (****)())0x1F800058)[D_80098820[2]][D_80098820[4]]();
        }
    }
}

/* Calls the update handler of every live object in the 16-slot pool. */
void func_80017094(void)
{
    extern u8 *D_800989D0;
    extern u8 D_800C3580[];

    for (D_800989D0 = D_800C3580; D_800989D0 < D_800C3580 + 0x1690; D_800989D0 += 0x5a4) {
        if (*(s8 *)D_800989D0 & D_800989D0[6] & 1) {
            (*(void (****)())0x1f80005c)[D_800989D0[2]][D_800989D0[4]]();
        }
    }
}

/* Calls the update handler of every live object in the 16-entry effect list. */
void func_80017154(void)
{
    extern u8 *D_800988F8;
    extern u8 D_800BFB20[];
    extern void (*D_80089820[])();

    for (D_800988F8 = D_800BFB20; D_800988F8 < D_800BFB20 + 0x10C0; D_800988F8 += 0x10C) {
        if (*(s8 *)D_800988F8 & D_800988F8[6] & 1) {
            D_80089820[D_800988F8[2]]();
        }
    }
}

/* Calls the handler of every live effect, from the stage table for low ids and the main table otherwise. */
void func_80017210(void)
{
    extern u8 *D_800988F8;
    extern u8 D_8009CF88[];
    extern void (*D_80089820[])();

    for (D_800988F8 = D_8009CF88; D_800988F8 < D_8009CF88 + 0x2180; D_800988F8 += 0x10C) {
        if (*(s8 *)D_800988F8 & D_800988F8[6] & 1) {
            if (D_800988F8[2] < 0x80) {
                (*(void (***)())0x1F800060)[D_800988F8[2]](D_800988F8);
            } else {
                D_80089820[D_800988F8[2]]();
            }
        }
    }
}

/* Calls the stage-table handler of every live object with a low id. */
void func_800172F4(void)
{
    extern u8 *D_800988E4;
    extern u8 D_800A3B40[];

    for (D_800988E4 = D_800A3B40; D_800988E4 < D_800A3B40 + 0x1200; D_800988E4 += 0x48) {
        if (*(s8 *)D_800988E4 & D_800988E4[6] & 1) {
            if (D_800988E4[2] < 0x80) {
                (*(void (***)())0x1F800064)[D_800988E4[2]](D_800988E4);
            }
        }
    }
}

/* Calls the main-table handler of every live object with a high id. */
void func_800173B4(void)
{
    extern u8 *D_800988E4;
    extern u8 D_800A3B40[];
    extern void (*D_80089858[])();
    for (D_800988E4 = D_800A3B40; D_800988E4 < D_800A3B40 + 0x1200; D_800988E4 += 0x48) {
        if (*(s8 *)D_800988E4 & D_800988E4[6] & 1) {
            if (D_800988E4[2] >= 0x80) {
                D_80089858[D_800988E4[2]]();
            }
        }
    }
}

/* Calls the stage-table handler of every live object in the small pool. */
void func_80017478(void)
{
    extern u8 *D_800988F0;
    extern u8 D_800A2D08[];

    for (D_800988F0 = D_800A2D08; D_800988F0 < D_800A2D08 + 0x240; D_800988F0 += 0x24) {
        if (*(s8 *)D_800988F0 & D_800988F0[6] & 1) {
            (*(void (***)())0x1F800068)[D_800988F0[2]](D_800988F0);
        }
    }
}

/* Calls the stage-table handler of every live object in the small pool. */
void func_80017528(void)
{
    extern u8 *D_80098924;
    extern u8 D_800BF118[];

    for (D_80098924 = D_800BF118; D_80098924 < D_800BF118 + 0xa00; D_80098924 += 0x50) {
        if (*(s8 *)D_80098924 & D_80098924[6] & 1) {
            (*(void (***)())0x1f80006c)[D_80098924[2]](D_80098924);
        }
    }
}

