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

/* Runs the scripted warp: moves the player to the marked spots and steps through its flags. */
void func_80048704(void *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_80048704;
    typedef struct {
        u8 pad0[8];
        u8 routine, step;
        u8 padA[0xC];
        s16 height;
        u8 pad18[0x410];
        s32 fixedX, fixedY, fixedZ, pad434;
        s16 x, y, z, pad43E;
        s16 rotX, rotY, rotZ, pad446;
        u8 timer;
    } Player_80048704;
    typedef struct {
        Vec_80048704 from;
        Vec_80048704 to;
        s16 fromYaw, toYaw;
        u8 state, pad15[3], count, mode;
    } Warp_80048704;
    extern s32 Player_work;
    extern Warp_80048704 D_800C3558;
    extern s8 D_800C356C;
    extern u8 D_800C3570;
    extern u8 D_800C3571;
    extern s32 D_8008A9E4[];
    extern s32 D_800BC7F0;
    extern s32 rsin();
    extern s32 rcos();
    s32 Sce_flag_test();
    M2C_UNK Sce_flag_on();
    M2C_UNK Sce_flag_off();
    void Sce_camera_start();
    void Sce_camera_move();
    void Sce_cue_update();
    void func_80048A9C();
    u8 *actor = arg;
    Player_80048704 *player = (Player_80048704 *)&Player_work;
    Warp_80048704 *warp = &D_800C3558;

    switch (actor[5]) {
    case 0:
        Sce_camera_start(warp->from.x, warp->from.y, warp->from.z);
        player->routine = 3;
        player->step = 1;
        player->x = warp->from.x + ((rsin(warp->fromYaw) * 0x40) >> 12);
        player->y = player->height;
        player->z = warp->from.z + ((rcos(warp->fromYaw) * 0x40) >> 12);
        player->rotX = 0;
        player->rotZ = 0;
        player->timer = 0x30;
        player->fixedX = player->x << 16;
        player->fixedY = player->y << 16;
        player->fixedZ = player->z << 16;
        player->rotY = warp->fromYaw;
        actor[5]++;
        break;
    case 2:
        if (Sce_flag_test(0x7B2) == 0) {
            player->step++;
            actor[0xA] = 0;
            actor[5]++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x7B2) == 0) {
            D_800C356C = 1;
            D_800C3571 = 0xA;
            D_800C3570 = 2;
            actor[5]++;
        }
        break;
    case 6:
        if (D_800C356C == 2) {
            actor[5]++;
        }
        break;
    case 7:
        if (Sce_flag_test(0x7B2) == 0) {
            D_800C356C = 3;
            actor[5]++;
        }
        break;
    case 8:
        if (D_800C356C == 0) {
            D_800BC7F0 = D_8008A9E4[warp->toYaw >> 10];
            Sce_camera_start(warp->to.x, warp->to.y, warp->to.z);
            player->routine = 3;
            player->step = 1;
            player->x = warp->to.x + ((rsin(warp->toYaw) * 0x40) >> 12);
            player->y = warp->to.y - 1;
            player->z = warp->to.z + ((rcos(warp->toYaw) * 0x40) >> 12);
            player->rotX = 0;
            player->rotZ = 0;
            player->timer = 0x30;
            player->fixedX = player->x << 16;
            player->fixedY = player->y << 16;
            player->fixedZ = player->z << 16;
            player->rotY = warp->toYaw;
            actor[5]++;
        }
        break;
    case 1:
    case 9:
        actor[5]++;
        Sce_flag_on(0x7B1);
        break;
    case 10:
        if (Sce_flag_test(0x7B2) == 0) {
            player->step++;
            actor[5]++;
        }
        break;
    case 3:
    case 11:
        func_80048A9C(actor);
        break;
    case 4:
    case 12:
        Sce_flag_off(0x7B1);
        actor[5]++;
        break;
    case 13:
        if (Sce_flag_test(0x7B2) == 0) {
            Sce_flag_off(0x7B0);
            Sce_flag_on(0x7B3);
            actor[5] = 0;
            actor[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Camera_reset();
M2C_UNK func_80042314(M2C_UNK *);
extern s8 D_800A395C;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80048A40(s8 *arg0) {
    func_80042314(&Player_work);
    M2C_FIELD(&Player_work, s32 *, 8) = 0;
    D_800A395C = 1;
    Camera_reset();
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

