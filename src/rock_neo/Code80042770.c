#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80042770", func_80042770);
/* Runs the recoil pose of a weapon and returns it to rest. */
void func_80042A40(u8 *actor) {
    typedef struct { u8 ready, fire, cool, pad[9]; } Frames_80042A40;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042A40;
    extern Game_80042A40 Game_work;
    extern Frames_80042A40 D_80089A84[];
    void func_80041E90();
    s8 state = *(s8 *)(actor + 0x178);
    s32 kind = *(s8 *)(actor + 0x170);
    s16 lift;

    switch (state) {
    case 0:
        if (actor[0x100] == D_80089A84[kind].ready) {
            actor[0x178] = state + 2;
            actor[0x174] |= 0x10;
            if (Game_work.flag != 1) {
                goto kick;
            }
        }
        *(s16 *)(actor + 0x44) = 0;
        break;
    kick:
        *(s16 *)(actor + 0x44) = -0x300;
        break;
    case 1:
    case 2:
        actor[0x174] &= 0xCF;
        actor[0x178]++;
        break;
    case 3:
        if (*(s8 *)(actor + 0x103) == -1) {
            actor[0x174] = 0;
            actor[0x177] = 0;
        }
        break;
    }
    lift = *(u16 *)(actor + 0x44) + 0xE0;
    *(s16 *)(actor + 0x44) = lift;
    if (lift < 0) {
        func_80041E90(actor, lift, 0, 0);
    } else {
        *(s16 *)(actor + 0x44) = 0;
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80042770", func_80042B58);
/* Runs the charge, fire and recovery pose of a weapon. */
void func_80042DF8(u8 *actor) {
    typedef struct { u8 ready, fire, cool, pad[9]; } Frames_80042DF8;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042DF8;
    extern Game_80042DF8 Game_work;
    extern Frames_80042DF8 D_80089A84[];
    void func_80041E90();
    s8 state = *(s8 *)(actor + 0x178);
    s32 kind = *(s8 *)(actor + 0x170);

    switch (state) {
    case 0:
        if (actor[0x100] == D_80089A84[kind].ready) {
            actor[0x178] = state + 1;
            actor[0x174] |= 0x10;
        }
        if (Game_work.flag == 1) {
            *(s16 *)(actor + 0x44) = 0;
        } else {
            *(s16 *)(actor + 0x44) = 0x90;
        }
        break;
    case 1:
        actor[0x174] &= 0xCF;
        if (actor[0x100] == D_80089A84[kind].fire) {
            *(s16 *)(actor + 0x44) = 0;
            actor[0x178]++;
        }
        break;
    case 2:
        if (actor[0x100] >= D_80089A84[kind].cool) {
            if (Game_work.flag == 1) {
                *(s16 *)(actor + 0x44) = 0;
            } else {
                *(s16 *)(actor + 0x44) = 0x60;
            }
            actor[0x178]++;
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0x103) == -1) {
            actor[0x174] = 0;
            actor[0x177] = 0;
            *(s16 *)(actor + 0x44) = 0;
        }
        break;
    }
    func_80041E90(actor, *(s16 *)(actor + 0x44), 0, 0);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80042770", func_80042F78);
