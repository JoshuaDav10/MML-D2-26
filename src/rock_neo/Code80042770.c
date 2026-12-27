#include "common.h"

/* Keep these routines in link order. */
/* Runs the aim, fire and reload pose of the buster arm and its recoil lift. */
void func_80042770(u8 *actor) {
    typedef struct { u8 ready, fire, cool, burst, pad[8]; } Frames_80042770;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042770;
    typedef struct { s16 max, ammo; u8 pad[4]; } Slot_80042770;
    typedef struct { u8 pad[0x4F8]; Slot_80042770 slots[2]; } Actor_80042770;
    extern Game_80042770 Game_work;
    extern Frames_80042770 D_80089A84[];
    void Pl_anim_set();
    void Pl_anim2_set();
    s32 Weapon_repeat_get();
    s32 func_80042458();
    void Pl_move_by_heading();
    s8 state = *(s8 *)(actor + 0x178);
    s32 kind = *(s8 *)(actor + 0x170);
    u16 pressed = *(u16 *)(actor + 0x11C);
    u8 frame;

    switch (state) {
    case 0:
        if (actor[0x100] == D_80089A84[kind].ready) {
            actor[0x178] += 2;
            actor[0x174] |= 0x10;
        }
        break;
    case 1:
        if (!(actor[0x174] & 4)) {
            Pl_anim_set(actor, actor[0xAC], D_80089A84[kind].ready);
        }
        actor[0x104] = func_80042458(actor);
        Pl_anim2_set(actor, actor[0x174] & 3, actor[0x104], D_80089A84[kind].ready);
        actor[0x178]++;
        actor[0x174] |= 0x10;
        break;
    case 2:
        actor[0x174] &= 0xCF;
        if (D_80089A84[kind].burst != 0 && ((Actor_80042770 *)actor)->slots[kind].ammo > 0) {
            frame = actor[0x100];
            if (frame != D_80089A84[kind].fire + Weapon_repeat_get(actor, kind)) {
                break;
            }
            actor[0x178]++;
        } else {
            actor[0x178] += 2;
            break;
        }
    case 3:
        if (actor[0x100] == D_80089A84[kind].cool) {
            actor[0x178]++;
        } else if ((*(u16 *)(actor + 0x13C) & pressed) && (actor[0x175] & 3) == 3) {
            actor[0x174] = 0;
            actor[0x177] = 2;
        }
        break;
    case 4:
        if (*(s8 *)(actor + 0x103) == -1) {
            actor[0x174] = 0;
            actor[0x177] = 0;
            if (kind == 0) {
                *(s16 *)(actor + 0x44) = 0;
            }
        }
        break;
    }
    if (kind == 0) {
        if (Game_work.flag == 0) {
            if (*(s32 *)(actor + 0x198) != 0) {
                *(s16 *)(actor + 0x44) = -0x300;
            } else {
                *(s16 *)(actor + 0x44) += 0x80;
                if (*(s16 *)(actor + 0x44) > 0) {
                    *(s16 *)(actor + 0x44) = 0;
                }
            }
            Pl_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        } else {
            *(s16 *)(actor + 0x44) = 0;
        }
    }
}

/* Runs the recoil pose of a weapon and returns it to rest. */
void func_80042A40(u8 *actor) {
    typedef struct { u8 ready, fire, cool, pad[9]; } Frames_80042A40;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042A40;
    extern Game_80042A40 Game_work;
    extern Frames_80042A40 D_80089A84[];
    void Pl_move_by_heading();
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
        Pl_move_by_heading(actor, lift, 0, 0);
    } else {
        *(s16 *)(actor + 0x44) = 0;
    }
}

/* Runs the held-fire pose of a weapon, its recoil lift and its cancel. */
void func_80042B58(u8 *actor) {
    typedef struct { u8 ready, fire, cool, burst, pad[8]; } Frames_80042B58;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042B58;
    typedef struct { s16 max, ammo; u8 pad[4]; } Slot_80042B58;
    typedef struct { u8 pad[0x4F8]; Slot_80042B58 slots[2]; } Actor_80042B58;
    extern Game_80042B58 Game_work;
    extern Frames_80042B58 D_80089A84[];
    void Pl_anim_set();
    void Pl_anim2_set();
    void Pl_move_by_heading();
    void Pl00_shot_enable_off();
    s8 state = *(s8 *)(actor + 0x178);
    s32 kind = *(s8 *)(actor + 0x170);
    u16 pressed = *(u16 *)(actor + 0x11C);

    switch (state) {
    case 0:
        if (actor[0x100] == D_80089A84[kind].ready) {
            actor[0x178] += 2;
            actor[0x174] |= 0x10;
        }
        break;
    case 1:
    case 2:
        actor[0x174] &= 0xCF;
        if (actor[0x100] >= D_80089A84[kind].cool) {
            Pl_anim_set(actor, actor[0xAC], D_80089A84[kind].fire);
            Pl_anim2_set(actor, actor[0x174] & 3, actor[0x104], D_80089A84[kind].fire);
        }
        if ((pressed & *(u16 *)(actor + 0x13C)) && ((Actor_80042B58 *)actor)->slots[kind].ammo > 0) {
            break;
        }
        actor[0x178]++;
        actor[0x110] = 0;
        break;
    case 3:
        Pl_anim_set(actor, actor[0xAC], D_80089A84[kind].cool);
        Pl_anim2_set(actor, actor[0x174] & 3, actor[0x104], D_80089A84[kind].cool);
        actor[0x178]++;
        actor[0x110] = 0;
        break;
    case 4:
        if (*(s8 *)(actor + 0x103) == -1) {
            actor[0x174] = 0;
            actor[0x177] = 0;
            actor[0x110] = 0;
        }
        break;
    }
    if (kind == 0xC) {
        if (Game_work.flag == 0) {
            if (*(s8 *)(actor + 0x44C) != 0) {
                if (*(s8 *)(actor + 0x44C) & 2) {
                    *(s16 *)(actor + 0x44) = -0x280;
                }
                if (*(s8 *)(actor + 0x44C) & 1) {
                    *(s8 *)(actor + 0x110) = -1;
                }
                actor[0x44C] = 0;
            }
            if (actor[9] == 0 || actor[9] == 4 || actor[9] == 0xE) {
                *(s16 *)(actor + 0x44) += 0x80;
                if (*(s16 *)(actor + 0x44) > 0) {
                    *(s16 *)(actor + 0x44) = 0;
                    actor[0x110] = 0;
                }
            }
            Pl_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        } else {
            *(s16 *)(actor + 0x44) = 0;
        }
    }
    if (*(s8 *)(actor + 0x74) != 0) {
        Pl00_shot_enable_off(actor);
        actor[0x110] = 0;
    }
}

/* Runs the charge, fire and recovery pose of a weapon. */
void func_80042DF8(u8 *actor) {
    typedef struct { u8 ready, fire, cool, pad[9]; } Frames_80042DF8;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042DF8;
    extern Game_80042DF8 Game_work;
    extern Frames_80042DF8 D_80089A84[];
    void Pl_move_by_heading();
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
    Pl_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
}

/* Runs the aim, fire and reload pose of the left-hand weapon and its recoil lift. */
void func_80042F78(u8 *actor) {
    typedef struct { u8 ready, fire, cool, burst, pad[8]; } Frames_80042F78;
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042F78;
    typedef struct { s16 max, ammo; u8 pad[4]; } Slot_80042F78;
    typedef struct { u8 pad[0x4F8]; Slot_80042F78 slots[2]; } Actor_80042F78;
    extern Game_80042F78 Game_work;
    extern Frames_80042F78 D_80089A84[];
    void Pl_anim_set();
    void Pl_anim2_set();
    s32 Weapon_repeat_get();
    s32 func_800423DC();
    void Pl_move_by_heading();
    s8 state = *(s8 *)(actor + 0x178);
    s32 kind = *(s8 *)(actor + 0x171);
    u16 pressed = *(u16 *)(actor + 0x11C);
    u8 frame;

    switch (state) {
    case 0:
        if (actor[0x100] == D_80089A84[kind].ready) {
            actor[0x178] += 2;
            actor[0x174] |= 0x20;
        }
        break;
    case 1:
        if (!(actor[0x174] & 4)) {
            Pl_anim_set(actor, actor[0xAC], D_80089A84[kind].ready);
        }
        actor[0x104] = func_800423DC(actor);
        Pl_anim2_set(actor, actor[0x174] & 3, actor[0x104], D_80089A84[kind].ready);
        actor[0x178]++;
        actor[0x174] |= 0x20;
        break;
    case 2:
        actor[0x174] &= 0xCF;
        if (D_80089A84[kind].burst != 0 && ((Actor_80042F78 *)actor)->slots[kind].ammo > 0) {
            frame = actor[0x100];
            if (frame != D_80089A84[kind].fire + Weapon_repeat_get(actor, kind)) {
                break;
            }
            actor[0x178]++;
        } else {
            actor[0x178] += 2;
            break;
        }
    case 3:
        if (actor[0x100] == D_80089A84[kind].cool) {
            actor[0x178]++;
        } else if ((pressed & *(u16 *)(actor + 0x13A)) && (actor[0x175] & 5) == 5) {
            actor[0x174] = 0;
            actor[0x177] = 1;
        }
        break;
    case 4:
        if (*(s8 *)(actor + 0x103) == -1) {
            actor[0x174] = 0;
            actor[0x177] = 0;
            if (kind == 0) {
                *(s16 *)(actor + 0x44) = 0;
            }
        }
        break;
    }
    if (kind == 0) {
        if (Game_work.flag == 0) {
            if (*(s32 *)(actor + 0x198) != 0) {
                *(s32 *)(actor + 0x198) = 0;
                *(s16 *)(actor + 0x44) = -0x300;
            } else {
                *(s16 *)(actor + 0x44) += 0x80;
                if (*(s16 *)(actor + 0x44) > 0) {
                    *(s16 *)(actor + 0x44) = 0;
                }
            }
            Pl_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        } else {
            *(s16 *)(actor + 0x44) = 0;
        }
    }
}

