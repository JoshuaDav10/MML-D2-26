#include "common.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Right arm, ordinary shot (weapons 0, 1, 2, 5, 6, 8, 10, 11), by arm_state: asks for the shot
   (bit 0x10 of arm_flags) at the weapon's frame. For a weapon that repeats and has ammo, a key still held then cuts
   the pose short and asks for the next shot (fire_pending = 2). Weapon 0 also pushes the player back when its shot has
   touched something (weapon0_touch). */
void Pl_arm_right_shoot(PLAYER_WORK *actor) {
    typedef struct { u8 ready, fire, cool, burst, pad[8]; } Frames_80042770;
    typedef struct { u8 pad[0x83]; u8 aim_lock; } Game_80042770;
    extern Game_80042770 Game_work;
    extern Frames_80042770 Pl_arm_pose_tbl[];
    void Pl_anim_set();
    void Pl_anim2_set();
    s32 Weapon_repeat_get();
    s32 Pl_arm_right_anim_get();
    void Pl_move_by_heading();
    s8 state = actor->arm_state;
    s32 kind = actor->weapon_right_no;
    u16 pressed = actor->keys_held;
    u8 frame;

    switch (state) {
    case 0:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].ready) {
            actor->arm_state += 2;
            actor->arm_flags |= 0x10;
        }
        break;
    case 1:
        if (!(actor->arm_flags & 4)) {
            Pl_anim_set(actor, actor->anim_no, Pl_arm_pose_tbl[kind].ready);
        }
        actor->anim2_no = Pl_arm_right_anim_get(actor);
        Pl_anim2_set(actor, actor->arm_flags & 3, actor->anim2_no, Pl_arm_pose_tbl[kind].ready);
        actor->arm_state++;
        actor->arm_flags |= 0x10;
        break;
    case 2:
        actor->arm_flags &= 0xCF;
        if (Pl_arm_pose_tbl[kind].burst != 0 && actor->weapon_data[kind].ammo > 0) {
            frame = actor->anim2_start;
            if (frame != Pl_arm_pose_tbl[kind].fire + Weapon_repeat_get(actor, kind)) {
                break;
            }
            actor->arm_state++;
        } else {
            actor->arm_state += 2;
            break;
        }
    case 3:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].cool) {
            actor->arm_state++;
        } else if ((actor->key_weapon_right & pressed) && (actor->fire_enable & 3) == 3) {
            actor->arm_flags = 0;
            actor->fire_pending = 2;
        }
        break;
    case 4:
        if (actor->anim2_end == -1) {
            actor->arm_flags = 0;
            actor->fire_pending = 0;
            if (kind == 0) {
                actor->speed_x = 0;
            }
        }
        break;
    }
    if (kind == 0) {
        if (Game_work.aim_lock == 0) {
            if (actor->weapon0_touch != 0) {
                actor->speed_x = -0x300;
            } else {
                actor->speed_x += 0x80;
                if (actor->speed_x > 0) {
                    actor->speed_x = 0;
                }
            }
            Pl_move_by_heading(actor, actor->speed_x, 0, 0);
        } else {
            actor->speed_x = 0;
        }
    }
}

/* Right arm, weapon 3: one shot at its frame with a backward kick of 0x300 that eases by 0xE0 a frame. */
void Weapon3_arm_shoot(PLAYER_WORK *actor) {
    typedef struct { u8 ready, fire, cool, pad[9]; } Frames_80042A40;
    typedef struct { u8 pad[0x83]; u8 aim_lock; } Game_80042A40;
    extern Game_80042A40 Game_work;
    extern Frames_80042A40 Pl_arm_pose_tbl[];
    void Pl_move_by_heading();
    s8 state = actor->arm_state;
    s32 kind = actor->weapon_right_no;
    s16 lift;

    switch (state) {
    case 0:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].ready) {
            actor->arm_state = state + 2;
            actor->arm_flags |= 0x10;
            if (Game_work.aim_lock != 1) {
                goto kick;
            }
        }
        actor->speed_x = 0;
        break;
    kick:
        actor->speed_x = -0x300;
        break;
    case 1:
    case 2:
        actor->arm_flags &= 0xCF;
        actor->arm_state++;
        break;
    case 3:
        if (actor->anim2_end == -1) {
            actor->arm_flags = 0;
            actor->fire_pending = 0;
        }
        break;
    }
    lift = (u16)actor->speed_x + 0xE0;
    actor->speed_x = lift;
    if (lift < 0) {
        Pl_move_by_heading(actor, lift, 0, 0);
    } else {
        actor->speed_x = 0;
    }
}

/* Right arm, weapons 4, 7, 12 and 13: holds the firing pose while the weapon key is held and there is ammo.
   Weapon 12 also takes the push back and invincibility its program asks for in weapon12_flags. Calls
   Pl00_shot_enable_off while airborne. */
void Pl_arm_right_hold(PLAYER_WORK *actor) {
    typedef struct { u8 ready, fire, cool, burst, pad[8]; } Frames_80042B58;
    typedef struct { u8 pad[0x83]; u8 aim_lock; } Game_80042B58;
    extern Game_80042B58 Game_work;
    extern Frames_80042B58 Pl_arm_pose_tbl[];
    void Pl_anim_set();
    void Pl_anim2_set();
    void Pl_move_by_heading();
    void Pl00_shot_enable_off();
    s8 state = actor->arm_state;
    s32 kind = actor->weapon_right_no;
    u16 pressed = actor->keys_held;

    switch (state) {
    case 0:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].ready) {
            actor->arm_state += 2;
            actor->arm_flags |= 0x10;
        }
        break;
    case 1:
    case 2:
        actor->arm_flags &= 0xCF;
        if (actor->anim2_start >= Pl_arm_pose_tbl[kind].cool) {
            Pl_anim_set(actor, actor->anim_no, Pl_arm_pose_tbl[kind].fire);
            Pl_anim2_set(actor, actor->arm_flags & 3, actor->anim2_no, Pl_arm_pose_tbl[kind].fire);
        }
        if ((pressed & actor->key_weapon_right) && actor->weapon_data[kind].ammo > 0) {
            break;
        }
        actor->arm_state++;
        actor->blink = 0;
        break;
    case 3:
        Pl_anim_set(actor, actor->anim_no, Pl_arm_pose_tbl[kind].cool);
        Pl_anim2_set(actor, actor->arm_flags & 3, actor->anim2_no, Pl_arm_pose_tbl[kind].cool);
        actor->arm_state++;
        actor->blink = 0;
        break;
    case 4:
        if (actor->anim2_end == -1) {
            actor->arm_flags = 0;
            actor->fire_pending = 0;
            actor->blink = 0;
        }
        break;
    }
    if (kind == 0xC) {
        if (Game_work.aim_lock == 0) {
            if ((s8)actor->weapon12_flags != 0) {
                if ((s8)actor->weapon12_flags & 2) {
                    actor->speed_x = -0x280;
                }
                if ((s8)actor->weapon12_flags & 1) {
                    actor->blink = -1;
                }
                actor->weapon12_flags = 0;
            }
            if (actor->act == 0 || actor->act == 4 || actor->act == 0xE) {
                actor->speed_x += 0x80;
                if (actor->speed_x > 0) {
                    actor->speed_x = 0;
                    actor->blink = 0;
                }
            }
            Pl_move_by_heading(actor, actor->speed_x, 0, 0);
        } else {
            actor->speed_x = 0;
        }
    }
    if (actor->airborne != 0) {
        Pl00_shot_enable_off(actor);
        actor->blink = 0;
    }
}

/* Right arm, weapon 9: asks for the hit at its frame and steps the player forward before and after it. */
void Weapon9_arm_swing(PLAYER_WORK *actor) {
    typedef struct { u8 ready, fire, cool, pad[9]; } Frames_80042DF8;
    typedef struct { u8 pad[0x83]; u8 aim_lock; } Game_80042DF8;
    extern Game_80042DF8 Game_work;
    extern Frames_80042DF8 Pl_arm_pose_tbl[];
    void Pl_move_by_heading();
    s8 state = actor->arm_state;
    s32 kind = actor->weapon_right_no;

    switch (state) {
    case 0:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].ready) {
            actor->arm_state = state + 1;
            actor->arm_flags |= 0x10;
        }
        if (Game_work.aim_lock == 1) {
            actor->speed_x = 0;
        } else {
            actor->speed_x = 0x90;
        }
        break;
    case 1:
        actor->arm_flags &= 0xCF;
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].fire) {
            actor->speed_x = 0;
            actor->arm_state++;
        }
        break;
    case 2:
        if (actor->anim2_start >= Pl_arm_pose_tbl[kind].cool) {
            if (Game_work.aim_lock == 1) {
                actor->speed_x = 0;
            } else {
                actor->speed_x = 0x60;
            }
            actor->arm_state++;
        }
        break;
    case 3:
        if (actor->anim2_end == -1) {
            actor->arm_flags = 0;
            actor->fire_pending = 0;
            actor->speed_x = 0;
        }
        break;
    }
    Pl_move_by_heading(actor, actor->speed_x, 0, 0);
}

/* The left arm's form of the ordinary shot: weapon_left_no, request bit 0x20 and the left weapon key. */
void Pl_arm_left_shoot(PLAYER_WORK *actor) {
    typedef struct { u8 ready, fire, cool, burst, pad[8]; } Frames_80042F78;
    typedef struct { u8 pad[0x83]; u8 aim_lock; } Game_80042F78;
    extern Game_80042F78 Game_work;
    extern Frames_80042F78 Pl_arm_pose_tbl[];
    void Pl_anim_set();
    void Pl_anim2_set();
    s32 Weapon_repeat_get();
    s32 Pl_arm_left_anim_get();
    void Pl_move_by_heading();
    s8 state = actor->arm_state;
    s32 kind = actor->weapon_left_no;
    u16 pressed = actor->keys_held;
    u8 frame;

    switch (state) {
    case 0:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].ready) {
            actor->arm_state += 2;
            actor->arm_flags |= 0x20;
        }
        break;
    case 1:
        if (!(actor->arm_flags & 4)) {
            Pl_anim_set(actor, actor->anim_no, Pl_arm_pose_tbl[kind].ready);
        }
        actor->anim2_no = Pl_arm_left_anim_get(actor);
        Pl_anim2_set(actor, actor->arm_flags & 3, actor->anim2_no, Pl_arm_pose_tbl[kind].ready);
        actor->arm_state++;
        actor->arm_flags |= 0x20;
        break;
    case 2:
        actor->arm_flags &= 0xCF;
        if (Pl_arm_pose_tbl[kind].burst != 0 && actor->weapon_data[kind].ammo > 0) {
            frame = actor->anim2_start;
            if (frame != Pl_arm_pose_tbl[kind].fire + Weapon_repeat_get(actor, kind)) {
                break;
            }
            actor->arm_state++;
        } else {
            actor->arm_state += 2;
            break;
        }
    case 3:
        if (actor->anim2_start == Pl_arm_pose_tbl[kind].cool) {
            actor->arm_state++;
        } else if ((pressed & actor->key_weapon_left) && (actor->fire_enable & 5) == 5) {
            actor->arm_flags = 0;
            actor->fire_pending = 1;
        }
        break;
    case 4:
        if (actor->anim2_end == -1) {
            actor->arm_flags = 0;
            actor->fire_pending = 0;
            if (kind == 0) {
                actor->speed_x = 0;
            }
        }
        break;
    }
    if (kind == 0) {
        if (Game_work.aim_lock == 0) {
            if (actor->weapon0_touch != 0) {
                actor->weapon0_touch = 0;
                actor->speed_x = -0x300;
            } else {
                actor->speed_x += 0x80;
                if (actor->speed_x > 0) {
                    actor->speed_x = 0;
                }
            }
            Pl_move_by_heading(actor, actor->speed_x, 0, 0);
        } else {
            actor->speed_x = 0;
        }
    }
}

