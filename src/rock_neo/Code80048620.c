#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Waits for the player to be ready, then queues the next voice clip and advances the actor. */
void func_80048620(void *arg) {
    typedef struct {
        u8 pad0[6];
        u8 flags;
    } Player_80048620;
    extern s32 Player_work;
    extern u8 D_800C3558[];
    extern s32 D_8008A9D4[];
    extern u8 D_8008A9F4[];
    extern s32 D_800BC7F0;
    void Obj_work_flag_change();
    s32 func_80042238();
    u8 *actor = arg;
    u8 *clock = D_800C3558;

    switch (actor[5]) {
    case 0:
        ((Player_80048620 *)&Player_work)->flags |= 3;
        Obj_work_flag_change(8, 0x80);
        actor[5]++;
    case 1:
        if (func_80042238(&Player_work) != 0) {
            D_800BC7F0 = D_8008A9D4[*(s16 *)(clock + 0x10) >> 10];
            *(u8 **)(actor + 0xA4) = D_8008A9F4;
            *(s32 *)(actor + 0xC) = 0;
            actor[5] = 0;
            actor[4]++;
        }
        break;
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80048620", func_80048704);
M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK func_80039820();
M2C_UNK func_80042314(M2C_UNK *);
extern s8 D_800A395C;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80048A40(s8 *arg0) {
    func_80042314(&Player_work);
    M2C_FIELD(&Player_work, s32 *, 8) = 0;
    D_800A395C = 1;
    func_80039820();
    Sce_flag_off(0x7B3);
    *arg0 = 0;
}

/* Holds the player's buttons for a timed charge action, then releases it. */
void func_80048A9C(void *arg) {
    typedef struct {
        u8 pad0[0xBD];
        u8 status;
        u8 padBE[0x66];
        u16 buttons;
    } Player_80048A9C;
    typedef struct {
        u8 pad0[0x50];
        s8 level;
    } Game_80048A9C;
    extern s32 Player_work;
    extern Game_80048A9C Game_work;
    extern u8 D_8008AA04[];
    extern u16 D_800C0F96[];
    u8 *actor = arg;
    u16 *out;
    Player_80048A9C *player = (Player_80048A9C *)&Player_work;

    D_800C0F96[0] = 0;
    switch (actor[0xA]) {
    case 0:
        actor[0xB] = D_8008AA04[Game_work.level];
        ((Player_80048A9C *)&Player_work)->status |= 0x20;
        actor[0xA]++;
    case 1:
        out = D_800C0F96;
        *out = player->buttons;
        if (*(s32 *)(actor + 0x10) >= 0x25) {
            goto release;
        }
        break;
    case 2:
        ((Player_80048A9C *)&Player_work)->status |= 0x20;
        actor[0xA]++;
    case 3:
        out = D_800C0F96;
        *out = player->buttons;
        if (actor[0xB] < *(s32 *)(actor + 0x10)) {
        release:
            actor[5]++;
            actor[0xA]++;
            {
                u8 status = player->status;

                *out = 0;
                player->status = (status & 0xDF) | 0x40;
            }
        }
        break;
    }
}

