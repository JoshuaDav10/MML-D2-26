#include "common.h"
#include "rock_neo/player_work.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player.h"
#include "rock_neo/game.h"
#include "rock_neo/scene.h"
#include "rock_neo/sound.h"
#include "rock_neo/part_kinds.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
/* Pl_run_strafe — forward proto; the ANSI definition is later in this same
   file (src/rock_neo/player.c, `void Pl_move_by_heading(PL_WORK *pl, s16 x, s16 y,
   s16 z)`), and no header declares it. */
void Pl_move_by_heading(PL_WORK*, s16, s16, s16);

/* Pl_aim_turn_keys calls Pl_turn_ramp, which is defined later in this file
   (player.c:743) with exactly this signature. Place this prototype anywhere
   above Pl_aim_turn_keys. */
s32 Pl_turn_ramp(PL_WORK *pl, s32 a1, s32 a2, s32 a3);

/* Pl_update */
extern void (*Pl_mode_tbl[])();

s32 Pl_arm_busy_check(PL_WORK*);

void Pl_anim2_set(PL_WORK*, s32, s32, s32);

void Pl_anim2_step(PL_WORK*, s32);

void Pl_anim_set(PL_WORK*, s32, s32);

void Pl_anim_step(PL_WORK*);

/* forward decl for the definition further down player.c (line ~723);

Pl_act_sidestep sits above it and needs the prototype. */
void Pl_move_by_heading(PL_WORK *pl, s16 x, s16 y, s16 z);

/* Pl_mode_dead: block-copy helper types. PL_BLK8 has alignment 1 (all-u8),
   which is what makes cc1 emit the lwl/lwr + swl/swr pairs; PL_BLK16 has
   alignment 4 and gives the plain lw/sw quartet. Do not change the member
   types -- the alignment IS the codegen. */
typedef struct { u8 b[8]; } PL_BLK8;

typedef struct { s32 w[4]; } PL_BLK16;

void Obj_map_collide(PL_WORK*);

/* Pl_act_turn */
void Pl_turn_keys(PL_WORK*, s32, s32);

/* --- decls: parallel grind wave 1, 2026-07-26 --- */
/* Pl_aim_turn_step */
s32 abs(s32);   /* gcc-2.7 builtin: expands inline to the mips abssi2 triple
                   `bgez $a1,1f / move $v0,$a1 / neg $v0,$v0` — no libc call,
                   no undefined symbol. No header in include/ declares it. */
/* Pl_arm_fire_start */
/* add above Pl_arm_fire_start in src/rock_neo/player.c (player.h is already
   included there; nothing else calls Pl_arm_state_set from this TU) */
s32 Pl_arm_state_set(PL_WORK* pl, s16 no);

s32 Pl_jump_try(PL_WORK*);
void Pl_work_init(PL_WORK*, s32);
s32 Pl_anim_request(PL_WORK*, s32, s32, s32);
s32 Pl_flinch_flip_try();

/* Sets up the first player's record when the game starts; `restore` is passed
   on to Pl_work_init. */
void Pl_work_init_main(s32 restore) {
    Pl_work_init(&Player_work, restore);
}

extern s32 Player_live_bits;
extern u8 Io_buf[];
extern u8 Pl_body_box[];
void Pl_pad_layout_set(PL_WORK*, s32);
void func_800177CC(u8*, u8*);
void func_800176DC(u8*, u8*, s32);
void Weapon_slots_reset(PL_WORK*);
void Weapon_ammo_refill(void);

/* Initialises a player record. With `restore` 0 the life, upgrades and weapon
   slots start fresh; otherwise they are read back from the saved block at
   Io_buf. Bit 0x80 of Game_work.run_flags leaves the player switched off. */
void Pl_work_init(PL_WORK* pl, s32 restore) {
    u8* save;

    Player_live_bits = 0x80000000;
    save = Io_buf;
    if (*(s8*)&Game_work.run_flags & 0x80) {
        pl->flags = 0;
        pl->enable = 0;
    } else {
        pl->flags = 3;
        pl->enable = 3;
        *(u16 *)&pl->kind = 0;
        *(u16 *)&pl->x4 = 0;
        *(s32 *)&pl->script_no = 0;
        *(s32 *)&pl->mode = 0;
    }
    pl->body_box = Pl_body_box;
    pl->control = 0;
    pl->was_airborne = 0;
    pl->airborne = 0;
    pl->was_ridden = 0;
    pl->ridden = 0;
    pl->examine_obj = 0;
    pl->blink = 0;
    pl->blink_time = 0;
    pl->invincible = 0;
    if (pl == &Player_work) {
        Player_work.kind = 0;
    } else {
        pl->kind = 1;
    }
    Pl_pad_layout_set(pl, Game_work.pad_layout);
    if (restore == 0) {
        pl->life = pl->life_max = 0x50;
        pl->knockdown_resist = 0;
        pl->move_options = 0;
        pl->armor = 0;
        pl->weapon_right_no = 0;
        pl->chosen_weapon_no = 0;
        pl->weapon_left_no = 0;
        pl->chosen_left_no = 1;
        pl->weapon12_flags = 0;
        pl->weapon_mode = 0;
        *(s32 *)&pl->rb_parts_equip_data[0] = 0;
        func_800177CC(pl->rb_parts_sort_data, &pl->rb_parts_sort_data[4]);
        func_800177CC(pl->unk_474, &pl->unk_474[60]);
        Weapon_slots_reset(pl);
    } else {
        pl->life = pl->life_max = ((SAVE_DATA*)save)->life_max;
        pl->knockdown_resist = ((SAVE_DATA*)save)->knockdown_resist;
        pl->move_options = ((SAVE_DATA*)save)->move_options;
        pl->armor = ((SAVE_DATA*)save)->armor;
        pl->weapon_right_no = ((SAVE_DATA*)save)->weapon_right_no;
        pl->weapon_left_no = ((SAVE_DATA*)save)->weapon_left_no;
        pl->chosen_weapon_no = save[0x1DA];
        pl->chosen_left_no = save[0x1DB];
        pl->weapon12_flags = save[0x1DC];
        pl->weapon_mode = ((SAVE_DATA*)save)->weapon_mode;
        pl->weapon_on = ((SAVE_DATA*)save)->weapon_on;
        *(s32 *)&pl->rb_parts_equip_data[0] = *(s32*)(save + 0x208); /* the four parts worn */
        func_800176DC(save + 0x20C, pl->rb_parts_sort_data, 1); /* the parts list */
        func_800176DC(save + 0x1C80, pl->unk_474, 4);
        func_800176DC(save + 0x22C, pl->weapon_data, 8); /* weapon levels and ammo */
        Weapon_ammo_refill();
    }
}

#include "stage_pad_state.h"

extern PL_WORK Player_work2;
extern u16 Pad_held, Pad_pressed, Pad_released, Pad_double_tapped;
extern u16 Pad_script_held, Pad_script_pressed, Pad_script_released, Pad_script_double_tapped;
extern u16 Pad_player2_held, Pad_player2_pressed, Pad_player2_released, Pad_player2_double_tapped;
void Pl_update(PL_WORK*);

/* Once a frame: gives each active player its held and pressed buttons and runs
   Pl_update. Bits of control choose the input: 0x40 none, 0x20 another source
   (not the pad's usual one). With 0x20 or 0x40 set, 0x10 puts the saved
   position back once. */
void Pl_update_all(void) {
    u8 flags;

    if ((s8)Player_work.flags & Player_work.enable & 1) {
        flags = Player_work.control;
        if (!(flags & 0x40)) {
            if (!(flags & 0x20)) {
                Player_work.keys_held = Pad_held;
                Player_work.keys_pressed = Pad_pressed;
                ((PLAYER_WORK *)&Player_work)->keys_released = Pad_released;
                *(u16*)((u8*)&Player_work + 0x122) = Pad_double_tapped;
            } else {
                Player_work.keys_held = Pad_script_held;
                Player_work.keys_pressed = Pad_script_pressed;
                (*(u16 *)&((PLAYER_WORK *)&Player_work)->keys_released) = Pad_script_released;
                *(u16*)((u8*)&Player_work + 0x122) = Pad_script_double_tapped;
            if (flags & 0x10) {
                *(PLAYER_SPOT *)&Player_work.x = *(PLAYER_SPOT *)&Player_work.saved_x;
                *(PLAYER_SPOT_FIXED *)&Player_work.x_fixed = *(PLAYER_SPOT_FIXED *)&Player_work.saved_x_fixed;
                *(PLAYER_SPOT *)&Player_work.pitch = *(PLAYER_SPOT *)&Player_work.saved_pitch;
                Player_work.control &= 0xEF;
            }
            }
        } else {
            *(s32 *)&Player_work.keys_held = 0;
            *(s32 *)&Player_work.keys_released = 0;
            if (flags & 0x10) {
                *(PLAYER_SPOT *)&Player_work.x = *(PLAYER_SPOT *)&Player_work.saved_x;
                *(PLAYER_SPOT_FIXED *)&Player_work.x_fixed = *(PLAYER_SPOT_FIXED *)&Player_work.saved_x_fixed;
                *(PLAYER_SPOT *)&Player_work.pitch = *(PLAYER_SPOT *)&Player_work.saved_pitch;
                Player_work.control &= 0xEF;
            }
        }
        Pl_update(&Player_work);
    }
    if ((s8)Player_work2.flags & Player_work2.enable & 1) {
        if (!(Player_work2.control & 0x40)) {
            Player_work2.keys_held = Pad_player2_held;
            Player_work2.keys_pressed = Pad_player2_pressed;
            Player_work2.keys_released = Pad_player2_released;
            *(u16*)((u8*)&Player_work2 + 0x122) = Pad_player2_double_tapped;
        } else {
            *(s32 *)&Player_work2.keys_held = 0;
            *(s32 *)&Player_work2.keys_released = 0;
        }
        Pl_update(&Player_work2);
    }
}

void Pl_finish(PL_WORK*);
void Hit_sphere_add(u8*, s32, s32, s32, s32, u8*, s32, s32, s32);

/* Once a frame, for each active player: runs Pl_finish, then adds the
   player's hit sphere unless hits are switched off (invincible not zero) or the
   player cannot be hit for the moment (blink not zero). */
void Pl_finish_all(void) {
    PL_WORK* pl;

    pl = &Player_work;
    if ((s8)pl->flags & Player_work.enable & 1) {
        Pl_finish(pl);
        if (Player_work.invincible == 0 && Player_work.blink == 0) {
            Hit_sphere_add(&pl->part_pos[8].x, 0x20, 0, 0, Player_work.id, &pl->hit_word,
                          0x2000000, 0x800000, 0);
        }
    }
    pl = &Player_work2;
    if ((s8)pl->flags & Player_work2.enable & 1) {
        Pl_finish(pl);
        if (Player_work2.invincible == 0 && Player_work2.blink == 0) {
            Hit_sphere_add(&pl->part_pos[8].x, 0x20, 0, 0x2000, Player_work2.id, &pl->hit_word,
                          0x2000000, 0x800000, 0);
        }
    }
}

/* One frame of a player: runs the function for the mode (start, play,
   dead, scripted), then sets or steps both animation tracks. The second track
   copies the first while the arms are not in use (Pl_arm_busy_check). */
void Pl_update(PL_WORK* pl) {
    Pl_mode_tbl[pl->mode]();
    if (Pl_arm_busy_check(pl) == 0) {
        pl->anim2_no = pl->anim_no;
        pl->anim2_start = pl->anim_start;
    }
    if (pl->anim2_no != pl->anim2_prev) {
        Pl_anim2_set(pl, pl->arm_flags & 3, pl->anim2_no,
                      pl->anim2_start);
        pl->anim2_prev = pl->anim2_no;
    } else {
        Pl_anim2_step(pl, pl->arm_flags & 3);
    }
    if (pl->anim_no != pl->anim_prev) {
        Pl_anim_set(pl, pl->anim_no, pl->anim_start);
    } else {
        Pl_anim_step(pl);
    }
}


/* Second half of a player's frame: handles a head bump in a jump, a moving
   thing stood on, starting to fall or snapping down to the floor, and undoes
   the move if map collision refuses it. Then builds the model and shadow. */
void Pl_finish(PL_WORK* pl) {
    extern s32 Sce_flag_test();
    extern s32 Map_trigger_run();
    extern s32 Obj_ground_height_get();
    extern void Obj_carry(), Pl_place_carry(), Camera_aim_off();
    extern void Pl_face_set(), Pl_pose_unpack(), Pl_model_build();
    extern void Model_Shadow_Trans();
    s32 floor;

    if (pl->airborne == 1 && (pl->contact & 0x2000) && (pl->act == 7 || pl->act == 8) &&
        pl->step < 4) {
        Pl_anim_request(pl, 0x15, 0, 1);
        pl->step = 4;
        pl->speed_y = 0;
        pl->accel_y = 0;
    }
    if ((pl->mode == 1 || pl->mode == 2) && pl->ridden != 0) {
        Obj_carry(pl, pl->carrier);
    }
    if (pl->mode == 3 && pl->ridden != 0) {
        Pl_place_carry(pl, pl->carrier);
    }
    if (Sce_flag_test(0x200) == 0) {
        Map_trigger_run(pl);
    }
    if ((pl->mode == 1 || pl->mode == 2) && pl->airborne == 0 && pl->ridden == 0) {
        if (pl->y < (floor = Obj_ground_height_get(pl) - ((s16 *)pl->body_box)[5]) - 0x20) {
            if (pl->was_airborne == 0) {
                if (pl->act == 0xE) {
                    Camera_aim_off();
                    pl->aim_pitch = 0;
                }
                if (pl->act == 3 && pl->step < 5) {
                    Sound_call(0x8E, 0, 0);
                    Sound_call(0x8F, 0, 0);
                }
                pl->act = 7;
                PL_STEP_SIDE(pl) = 4;
                pl->speed_y = 0;
                pl->face_a = 0;
                pl->face_b = 0;
                pl->blink = 1;
                pl->blink_time = 0;
            }
            pl->airborne = 1;
        } else if (pl->y < floor) {
            pl->y = floor;
            pl->y_fixed = floor << 16;
        }
    }
    if (((s32 (*)(PL_WORK*))Obj_map_collide)(pl) < 0) {
        pl->speed_z = 0;
        pl->speed_x = 0;
        pl->x = pl->prev_x;
        pl->z = pl->prev_z;
        pl->x_fixed = pl->prev_x_fixed;
        pl->z_fixed = pl->prev_z_fixed;
        if (pl->airborne != 0) {
            pl->airborne = 0;
            pl->speed_y = 0;
            pl->y = pl->prev_y;
            pl->y_fixed = pl->prev_y_fixed;
        }
    }
    Pl_face_set(pl, pl->face_a, pl->face_b);
    Pl_pose_unpack(pl);
    Pl_model_build(pl);
    if (pl->flags & 2) {
        Model_Shadow_Trans(pl, 0x32, 0x2AB, 0);
    }
}

/* Mode 0 of a player: clears speed, hit, animation and arm state, sets the
   mode to 1 and starts the standing animation. */
void Pl_mode_start(PL_WORK* pl) {
    *(s32 *)&pl->mode = 1;
    pl->unk_6C = 60;
    pl->speed_x = 0;
    pl->speed_y = 0;
    pl->speed_z = 0;
    pl->unk_114 = 0;
    pl->yaw_offset = 0;
    pl->unk_118 = 0;
    pl->move_dir = 0;
    pl->prev_move_dir = 0;
    pl->blink = 0;
    pl->hurt_side = 0;
    pl->stagger = 0;
    pl->hit_word = 0;
    pl->hit_word_second = 0;
    *(s32 *)&pl->hit_from_x = 0;
    *(s32 *)&pl->hit_from_z = 0;
    pl->face_a = 0;
    pl->face_b = 0;
    pl->anim2_no = 0;
    pl->anim_no = 0;
    pl->anim2_prev = 0;
    pl->anim_prev = 0;
    pl->arm_flags = 0;
    pl->fire_pending = 0;
    pl->fire_enable = 7;
    pl->aim_pitch = 0;
    pl->wanted_heading = 0;
    pl->dash_blocked = 0;
    pl->dash_hold = 0;
    pl->examine_obj = 0;
    pl->enable |= 3;
    Pl_anim_request(pl, 0, 0, 1);
    Pl_anim2_set(pl, 0, 5, 0);
}


/* Mode 1 of a player: saves last frame's values, starts a slide on floor marked
   for it (action 0xA), applies a hit or runs the invulnerability blink, then calls
   the input check (Pl_input_tbl) and the function (Pl_act_tbl) of the action
   `act`, and tests map collision. Bit 0x80 of control leaves both calls out. */
void Pl_mode_play(PL_WORK* pl) {
    extern s32 Map_slide_dir_get();
    extern void Pl_hit_apply(), Pl_arm_left_run(), Pl_arm_right_run(), Obj_mover_add();
    extern void (*Pl_input_tbl[])();
    extern void (*Pl_act_tbl[])();
    s32 result;

    *(PLAYER_SPOT *)&pl->prev_x = *(PLAYER_SPOT *)&pl->x;
    *(PLAYER_SPOT_FIXED *)&pl->prev_x_fixed = *(PLAYER_SPOT_FIXED *)&pl->x_fixed;
    *(PLAYER_SPOT *)&pl->prev_pitch = *(PLAYER_SPOT *)&pl->pitch;
    pl->anim_prev = pl->anim_no;
    pl->life_before = pl->life;
    pl->was_airborne = pl->airborne;
    pl->was_ridden = pl->ridden;
    pl->control &= ~8;
    result = Map_slide_dir_get(&pl->x);
    if (result != 0) {
        pl->act = 0xA;
        pl->step = 0;
        pl->side = result;
    } else if (pl->act == 0xA && pl->step == 0) {
        pl->step = 1;
    }
    if (pl->invincible == 0) {
        if (pl->blink == 0) {
            pl->enable |= 3;
            Pl_hit_apply(pl);
        } else if (pl->blink > 0) {
            if (--pl->blink_time < 0) {
                pl->hurt_side = 0;
                pl->blink = 0;
                pl->enable |= 3;
            } else if (pl->blink_time & 2) {
                pl->enable &= 0xFD;
            } else {
                pl->enable |= 3;
            }
        } else {
            pl->enable |= 3;
        }
    } else {
        pl->enable |= 3;
    }
    pl->hit_word = 0;
    if ((s8)pl->arm_flags & 0xC0) {
        if (((s8)pl->arm_flags & 0xC0) == 0x80) {
            Pl_arm_left_run(pl);
        } else {
            Pl_arm_right_run(pl);
        }
    }
    if (!((s8)pl->control & 0x80)) {
        Pl_input_tbl[pl->act](pl);
        Pl_act_tbl[pl->act](pl);
    }
    result = ((s32 (*)(PL_WORK*))Obj_map_collide)(pl);
    if (pl->airborne == 1 && (result & 0x2000) && (pl->act == 7 || pl->act == 8) &&
        pl->step < 4) {
        Pl_anim_request(pl, 0x15, 0, 1);
        pl->step = 4;
        pl->speed_y = 0;
        pl->accel_y = 0;
    }
    Obj_mover_add(pl);
}

/* Action 0 of the player, standing: stops the forward and sideways speed and
   plays the standing animation, or an arm animation while a weapon arm is out.

   The `jal Pl00_shot_enable_on` has no `move $a0,$s0` in front of it in the
   original: $a0 still holds pl on that fall-through path, so cse deletes the
   redundant hard-reg copy. Writing the call normally reproduces that. */
void Pl_act_stand(PL_WORK* pl) {
    if (pl->step == 0) {
        pl->step = 1;
        pl->speed_x = 0;
        pl->speed_z = 0;
        pl->arm_flags &= 0xFC;
        if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0, 0, 0);
        } else if (pl->arm_flags & 0x40) {
            Pl_anim_request(pl, 0x40, pl->anim2_start, 0);
        } else {
            Pl_anim_request(pl, 0x60, pl->anim2_start, 0);
        }
    } else {
        pl->camera_distance_test = 0;
        pl->turn_speed = 0;
        if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
            Pl_anim_request(pl, 0, 0, 0);
        }
    }
}

/* Action 1 of the player, the slow walk with key_dash held: side 0
   walks forward, otherwise backward. The held turn keys still turn. */
void Pl_act_walk(PL_WORK* pl) {
    u8 arms;

    if (pl->step == 0) {
        pl->step = 1;
        pl->speed_z = 0;
        if (pl->side == 0) {
            pl->speed_x = 0x50;
        } else {
            pl->speed_x = -0x50;
        }
        arms = pl->arm_flags |= 4;
        if ((arms & 0xC0) || (s8)pl->fire_pending != 0) {
            if (arms & 0x40) {
                Pl_anim_request(pl, 0x40, pl->anim2_start, 0);
            } else {
                Pl_anim_request(pl, 0x60, pl->anim2_start, 0);
            }
            return;
        }
    }
    if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
        if (pl->side == 0) {
            Pl_anim_request(pl, 0xC, 0, 0);
            Pl_turn_keys(pl, 0x20, 0x20);
        } else {
            Pl_anim_request(pl, 0xD, 0, 0);
            Pl_turn_keys(pl, 0x40, 0x40);
        }
        if (pl->anim_marks & 0x80) {
            Sound_call(0x90, 0, 0);
        }
        Pl_move_by_heading(pl, pl->speed_x, 0, 0);
    }
}

/* Action 2 of the player, running: move_dir is the direction run, which is also the
   way the body is turned from the heading (0 forward, 1 left, 2 back, 3 right),
   and prev_move_dir the one before. Starts from a motion
   picked from both, runs, and stops when the input check (Pl_input_run) sets step 5. */
void Pl_act_run(PL_WORK* pl) {
    void Pl_run_strafe(PL_WORK *pl, s16 no);
    s32 motion = 0;

    switch (pl->step) {
    case 0:
        switch (pl->move_dir) {
        case 0:
            pl->yaw_offset = 0;
            switch (pl->prev_move_dir) {
            case 0:
                motion = 4;
                break;
            case 1:
                motion = 5;
                Pl00_shot_enable_off(pl);
                break;
            case 2:
                motion = 9;
                Pl00_shot_enable_off(pl);
                break;
            case 3:
                motion = 7;
                Pl00_shot_enable_off(pl);
                break;
            }
            break;
        case 1:
            pl->yaw_offset = 0x400;
            switch (pl->prev_move_dir) {
            case 0:
                motion = 7;
                break;
            case 2:
                motion = 5;
                break;
            case 3:
                motion = 9;
                break;
            }
            Pl00_shot_enable_off(pl);
            break;
        case 2:
            pl->yaw_offset = 0x800;
            switch (pl->prev_move_dir) {
            case 0:
                motion = 9;
                break;
            case 1:
                motion = 7;
                break;
            case 3:
                motion = 5;
                break;
            }
            Pl00_shot_enable_off(pl);
            break;
        case 3:
            *(s16 *)&pl->yaw_offset = -0x400;
            switch (pl->prev_move_dir) {
            case 0:
                motion = 5;
                break;
            case 1:
                motion = 9;
                break;
            case 2:
                motion = 7;
                break;
            }
            Pl00_shot_enable_off(pl);
            break;
        }
        pl->speed_x = 0x200;
        pl->prev_move_dir = 0;
        pl->step += 2;
        pl->arm_flags |= 4;
        Pl_anim_request(pl, motion, 0, 1);
        Pl_run_strafe(pl, pl->move_dir);
        break;
    case 1:
        if (pl->anim_start == 1) {
            pl->step += 1;
        }
        break;
    case 2:
        if ((s8)pl->anim_end == -1) {
            pl->camera_distance_test = 1;
            pl->step += 2;
            Pl00_shot_enable_on(pl);
            if (pl->move_dir != 1) {
                Pl_anim_request(pl, 1, 0, 0);
            } else {
                Pl_anim_request(pl, 1, 9, 0);
            }
        }
        Pl_run_strafe(pl, pl->move_dir);
        break;
    case 3:
        if (pl->anim_start == 5) {
            pl->camera_distance_test = 1;
            pl->step += 1;
        }
    case 4:
        Pl_turn_keys(pl, 0x28, 0x28);
        Pl_run_strafe(pl, pl->move_dir);
        if ((s8)pl->anim_marks & 0x80) {
            Sound_call(0x91, 0, 0);
        }
        break;
    case 5:
        switch (pl->move_dir) {
        case 0:
            pl->act = 0;
            PL_STEP_SIDE(pl) = 0;
            break;
        case 1:
            Pl00_shot_enable_off(pl);
            Pl_anim_request(pl, 8, 0, 0);
            break;
        case 2:
            Pl00_shot_enable_off(pl);
            Pl_anim_request(pl, 0xA, 0, 0);
            break;
        case 3:
            Pl00_shot_enable_off(pl);
            Pl_anim_request(pl, 6, 0, 0);
            break;
        }
        pl->accel_x = 0x30;
        pl->step += 1;
        Pl_run_strafe(pl, pl->move_dir);
        break;
    case 6:
        if ((s8)pl->anim_marks == 1) {
            pl->act = 0;
            PL_STEP_SIDE(pl) = 0;
            pl->yaw_offset = 0;
            pl->move_dir = 0;
            pl->speed_x = 0;
            pl->turn_speed = 0;
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0, 0, 0);
        }
        break;
    }
}

/* Used while running: the keys across the run direction `heading` slide the
   player to that side (speed 0x48) and set turn_speed, then moves.

   Sibling of Pl_air_move, which has this exact shape twice.  Three idioms are load-bearing:
   - `s32` (NOT u16) mask locals: with u16 masks cc1 ANDs the HI subregs and
     zero-extends the RESULT (and + andi); the original zero-extends KEY first
     (andi $v0,$a3,0xFFFF then and $v1,$v0,$a0), which only happens when the
     other operand is already SImode.  The andi then survives combine because
     CSE gives it two uses (the `both` and `half` ANDs) so it cannot be deleted.
   - the scaled base hoisted into the pointer `row`: every inline form
     emits `addu $a1,$a1,$a2`; the pointer local emits `addu $a1,$a2,$a1`.
   - turn_speed is signed, which keeps -0x40 an `addiu $v0,$zero,-0x40` rather than `ori $v0,0xffc0`. */
void Pl_run_strafe(PL_WORK *pl, s16 heading) {
    u16 key = pl->keys_held;
    PL_WORK *row = (PL_WORK *)((u8 *)pl + heading * 8); /* pl moved so that steer_keys[0] is steer_keys[heading] */
    s32 both = row->steer_keys[0].across;
    s32 half = row->steer_keys[0].to_right;

    if ((key & both) != 0 && (key & both) != both) {
        if (key & half) {
            pl->speed_z = -0x140;
            if (!(key & (pl->key_turn_left | pl->key_turn_right))) {
                pl->turn_speed = 0x40;
            }
        } else {
            pl->speed_z = 0x140;
            if (!(key & (pl->key_turn_left | pl->key_turn_right))) {
                pl->turn_speed = -0x40;
            }
        }
    } else {
        pl->speed_z = 0;
    }
    Pl_move_by_heading(pl, pl->speed_x, 0, pl->speed_z);
}


/* Action 3 of the player, the dash: starts up, then goes forward by itself with
   some sideways and turn control while key_dash stays held and option
   bit 2 of move_options is set, then slows to a stand. The forward key makes it faster
   and the back key slower. A landing enters at step 1, past the start.
   The option is an item switched on the sub screen, probably the jet skates. */
void Pl_act_dash(PL_WORK *pl) {
    extern u8 *Effect_alloc();
    extern void Pl_puff_set();
    u16 held = pl->keys_held;
    u16 pressed = pl->keys_pressed;
    s32 both;
    s32 turned;
    EFFECT_WORK *effect;

    switch (pl->step) {
    case 0:
        pl->arm_flags |= 4;
        Pl_anim_request(pl, 0x38, 0, 0);
        pl->dash_hold++;
        pl->step += 2;
        break;
    case 1:
        if (pl->key_turn_left & held) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 0;
            }
        }
        if (pl->key_turn_right & held) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 1;
            }
        }
        pl->step++;
    case 2:
        if (pl->anim_marks == 0) {
            pl->dash_hold++;
            break;
        }
        pl->step = 3;
        pl->speed_x = 0x340;
    case 3:
        if (pl->anim_end != -1) {
            Pl_move_by_heading(pl, pl->speed_x, 0, 0);
            break;
        }
        Sound_call(0x8C, 0, 0);
        pl->step++;
    case 4:
        if (held & (pl->key_forward | pl->key_back)) {
            if (held & pl->key_forward) {
                turned = ((s32 (*)(PL_WORK *, s32, s32))Pl_turn_keys)(pl, 0x10, 0x10);
                pl->speed_x = 0x400;
                pl->speed_z = 0xC0;
            } else {
                turned = ((s32 (*)(PL_WORK *, s32, s32))Pl_turn_keys)(pl, 0x20, 0x20);
                pl->speed_x = 0x280;
                pl->speed_z = 0x140;
                effect = Effect_alloc();
                if (effect != 0) {
                    Pl_puff_set(pl, effect, 1);
                }
                effect = Effect_alloc();
                if (effect != 0) {
                    Pl_puff_set(pl, effect, 2);
                }
            }
        } else {
            turned = ((s32 (*)(PL_WORK *, s32, s32))Pl_turn_keys)(pl, 0x18, 0x18);
            pl->speed_x = 0x340;
            pl->speed_z = 0x100;
        }
        both = pl->key_run_left | pl->key_run_right;
        if ((held & both) && (held & both) != both) {
            if (held & pl->key_run_right) {
                if (turned == 0) {
                    turned = 1;
                }
                pl->speed_z = -pl->speed_z;
                if (!(held & (pl->key_turn_left | pl->key_turn_right))) {
                    pl->turn_speed = 0x40;
                }
            } else {
                if (turned == 0) {
                    turned = 2;
                }
                if (!(held & (pl->key_turn_left | pl->key_turn_right))) {
                    pl->turn_speed = -0x40;
                }
            }
        } else {
            pl->speed_z = 0;
        }
        switch (turned) {
        case 0:
            Pl_anim_request(pl, 0x39, 0, 0);
            Sound_call(0x8F, 0, 0);
            break;
        case 1:
            Pl_anim_request(pl, 0x3C, 0, 0);
            if (pl->key_turn_left & held) {
                Sound_call(0x8F, 0, 0);
            }
            break;
        case 2:
            Pl_anim_request(pl, 0x3D, 0, 0);
            if (pl->key_turn_right & held) {
                Sound_call(0x8F, 0, 0);
            }
            break;
        }
        Pl_move_by_heading(pl, pl->speed_x, 0, pl->speed_z);
        pl->camera_distance_test = 1;
        if (!(pl->key_dash & held) || !(pl->move_options & 2)) {
            Sound_call(0x8E, 0, 0);
            Sound_call(0x8F, 0, 0);
            Pl_anim_request(pl, 0x3A, 0, 0);
            pl->step++;
        }
        break;
    case 5:
        pl->speed_x -= 0x28;
        Pl_turn_keys(pl, 0x20, 0x20);
        Pl_move_by_heading(pl, pl->speed_x, 0, 0);
        if (pl->anim_end == -1) {
            pl->act = 0;
            PL_STEP_SIDE(pl) = 0;
            pl->speed_x = 0;
            pl->dash_hold = 0;
        }
        break;
    }
    if (pl->step == 3 || pl->step == 4) {
        if (pl->key_turn_right & pressed) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 1;
            }
        }
        if (pl->key_turn_left & pressed) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 0;
            }
        }
    }
}

/* Action 4 of the player, turning on the spot with the turn keys; it turns
   more slowly while key_dash is held.

   Two knobs are load-bearing:
   - Both `k & <field>` tests must be written with the CACHED key FIRST:
     `held & pl->key_dash` / `held & pl->key_turn_left` give `and $v0,$v0,$a1` / `and $v0,$a0,$a1`;
     the natural `pl->key_dash & held` spelling emits the operands swapped (rs<->rt)
     and costs exactly those two words.  (`(held & both) != both` keeps its written
     order, so the rule is not a blanket "flip everything".)
   - The five Pl_anim_request calls are written out separately, one per leg (not
     hoisted into a single call on a `mode` local).  cc1 cross-jumps the common
     `move $a2,0 / move $a3,0 / jal` tail into one block but leaves each leg its
     own `move $a0,pl` + `li $a1,K` -- including the two duplicate 0xD legs,
     which stay as two `li $a1,13` blocks exactly as in the original.
   - The two outer conditions are written inverted relative to the obvious
     reading (`(pl->arm_flags & 0xC0) == 0` with the 0x60/0x40 pair in the else,
     `(held & both) != both` with the 0-leg in the else) so the fall-through block is
     the one the original places first. */
void Pl_act_turn(PL_WORK *pl) {
    u16 held = pl->keys_held;
    s32 turn_accel;
    s32 turn_max;
    s32 both;

    if (pl->step == 0) {
        (pl->step)++;
        pl->turn_accel = 0;
        pl->camera_distance_test = 0;
    }

    if (held & pl->key_dash) {
        turn_accel = 2;
        turn_max = 0x20;
    } else {
        turn_accel = 4;
        turn_max = 0x48;
    }

    if (((s8)pl->arm_flags & 0xC0) == 0) {
        both = pl->key_turn_left | pl->key_turn_right;
        if ((held & both) != both) {
            if (held & pl->key_turn_left) {
                Pl_anim_request(pl, 0xD, 0, 0);
            } else {
                Pl_anim_request(pl, 0xD, 0, 0);
            }
        } else {
            Pl_anim_request(pl, 0, 0, 0);
        }
    } else {
        if ((s8)pl->arm_flags & 0x80) {
            Pl_anim_request(pl, 0x60, 0, 0);
        } else {
            Pl_anim_request(pl, 0x40, 0, 0);
        }
    }

    Pl_turn_keys(pl, turn_accel, turn_max);
}

/* Action 5 of the player, the face turn: turns the heading to the direction being
   run (move_dir), until the yaw_offset is 0, then returns to standing. If only
   that direction's key stayed held all the way, `side` is left at 1, which
   keeps standing from starting a run until a direction is newly pressed. */
void Pl_act_face_turn(PL_WORK* pl) {
    u16 held;

    switch (pl->step) {
    case 0:
        switch (pl->move_dir) {
        case 1:
            pl->face_turn_rate = -0x80;
            pl->face_turn_key = pl->key_run_left;
            break;
        case 2:
            pl->face_turn_rate = 0x100;
            pl->face_turn_key = pl->key_back;
            break;
        case 3:
            pl->face_turn_rate = 0x80;
            pl->face_turn_key = pl->key_run_right;
            break;
        }
        pl->step++;
    case 1:
        held = pl->keys_held;
        if (!(held & *(s16*)((u8*)pl + 0x164))
            || (held & ((pl->key_forward | pl->key_back)
                       | (pl->key_run_left | pl->key_run_right))
                & ~(s16)pl->face_turn_key)) {
            pl->face_turn_key = 0;
        }
        pl->heading = (pl->heading + pl->face_turn_rate) & 0xFFF;
        pl->yaw_offset = (pl->yaw_offset + pl->face_turn_rate) & 0xFFF;
        if (pl->yaw_offset == 0) {
            pl->move_dir = 0;
            pl->act = 0;
            if ((s16)pl->face_turn_key != 0) {
                PL_STEP_SIDE(pl) = 0x100;
            } else {
                PL_STEP_SIDE(pl) = 0;
            }
            Pl00_shot_enable_on(pl);
        }
        break;
    }
    if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
        pl->turn_speed = 0;
        Pl_anim_request(pl, 0, 0, 0);
    }
}

/* Action 6 of the player, the slow side-step with key_dash held:
   moves left (key_step_left) or right (key_step_right), with a sound on animation frame 8.

   `u16 held = pl->keys_held;` up top is what schedules the lhu above the first branch
   (same idiom as Pl_input_dash / Pl_input_aim).
   The `held & pl->key_step_left` operand ORDER is load-bearing: spelled `pl->key_step_left & held`,
   cc1 emits `and $v0,$a1,$a0` where the original has `and $v0,$a0,$a1`.
   The outer test is written `!= m` (not `== m` with the arms swapped) so the
   zero-store lands in the else block, out of line after the call -- matching
   `beq $v1,$v0,.L8003D9EC`.
   Two SEPARATE Pl_anim_request calls, not one call with a merged argument:
   cc1's cross-jumping merges their tails, which is what leaves
   `addu $a0,$s0,$zero` duplicated in both arms plus the `j .L8003D9D8`. */
void Pl_act_sidestep(PL_WORK *pl) {
    u16 held = pl->keys_held;
    u16 both;

    if (pl->step == 0) {
        pl->step = 1;
        pl->turn_speed = 0;
        pl->arm_flags |= 4;
    }
    both = pl->key_step_left | pl->key_step_right;
    if ((held & both) != both) {
        if (held & pl->key_step_left) {
            pl->speed_z = 0x20;
            Pl_anim_request(pl, 0xF, 0, 0);
        } else {
            pl->speed_z = -0x20;
            Pl_anim_request(pl, 0xE, 0, 0);
        }
    } else {
        pl->speed_z = 0;
    }
    Pl_move_by_heading(pl, 0, 0, pl->speed_z);
    if (pl->anim_start == 8) {
        Sound_call(0x95, 0, 0);
    }
}

void Pl_air_move(PL_WORK *pl, s16 n);
/* Action 7 of the player, the jump from standing, and the fall: crouches,
   leaves the ground (higher with option bit 1 of move_options), rises while the jump
   button is held, then falls. Pl_air_move steers it and ends it. */
void Pl_act_jump(PL_WORK *pl) {
    u16 held = pl->keys_held;

    switch (pl->step) {
    case 0:
        pl->move_dir = 0;
        pl->yaw_offset = 0;
        pl->turn_speed = 0;
        pl->step++;
        if (!(held & pl->steer_keys[0].across)) {
            pl->speed_z = 0;
        }
        Pl00_shot_enable_off(pl);
        Pl_anim_request(pl, 0x10, 0, 1);
        break;
    case 1:
        if (pl->anim_end == -1) {
            pl->airborne = 1;
            pl->step++;
            pl->anim_prev = pl->anim_no;
            if (pl->move_options & 1) {
                pl->speed_y = -0x320;
            } else {
                pl->speed_y = -0x1C0;
            }
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0x11, 0, 1);
            Pl_air_move(pl, 0);
            Sound_call(0x92, 0, 0);
        }
        break;
    case 2:
        Pl_air_move(pl, pl->move_dir);
        if (held & pl->key_jump) {
            if ((pl->speed_y += 0x30) >= 0) {
                Pl_anim_request(pl, 0x12, 0, 1);
                pl->step += 2;
            }
        } else {
            pl->step++;
        }
        break;
    case 3:
        Pl_air_move(pl, pl->move_dir);
        if (-pl->speed_y > 0x240) {
            pl->speed_y += 0x240;
        } else {
            Pl_anim_request(pl, 0x12, 0, 1);
            pl->speed_y = 0;
            pl->step += 2;
        }
        break;
    case 4:
        Pl_anim_request(pl, 0x12, 0, 1);
        pl->step++;
    case 5:
        Pl_air_move(pl, pl->move_dir);
        pl->speed_y += 0x30;
        break;
    case 6:
        break;
    }
}

/* Action 8 of the player, the jump from a run, and every landing (step 6 on),
   which getting up from a hit uses too: after touching down it goes back to running, into the dash, or to a stop,
   depending on the direction run and the keys still held. */
void Pl_act_run_jump(PL_WORK *pl) {
    u16 held = pl->keys_held;

    switch (pl->step) {
    case 0:
        pl->airborne = 1;
        pl->camera_distance_test = 1;
        pl->step += 2;
        pl->anim_prev = pl->anim_no;
        if (pl->move_options & 1) {
            pl->speed_y = -0x320;
        } else {
            pl->speed_y = -0x1C0;
        }
        if (!(held & pl->steer_keys[pl->move_dir].across)) {
            pl->speed_z = 0;
        }
        Pl00_shot_enable_on(pl);
        Pl_anim_request(pl, 0x14, 0, 1);
        Pl_air_move(pl, pl->move_dir);
        Sound_call(0x92, 0, 0);
        break;
    case 1:
    case 2:
        Pl_air_move(pl, pl->move_dir);
        if (held & pl->key_jump) {
            if ((pl->speed_y += 0x30) >= 0) {
                Pl_anim_request(pl, 0x15, 0, 1);
                pl->step += 3;
            }
        } else {
            pl->step++;
        }
        break;
    case 3:
        Pl_air_move(pl, pl->move_dir);
        if (-pl->speed_y > 0x240) {
            pl->speed_y += 0x240;
        } else {
            Pl_anim_request(pl, 0x15, 0, 1);
            pl->speed_y = 0;
            pl->step += 2;
        }
        break;
    case 4:
        Pl_anim_request(pl, 0x12, 0, 1);
        pl->speed_x = 0x200;
        pl->step++;
    case 5:
        Pl_air_move(pl, pl->move_dir);
        pl->speed_y += 0x30;
        break;
    case 6:
        if (pl->anim_end != -1) {
            break;
        }
        Pl00_shot_enable_off(pl);
        switch (pl->move_dir) {
        case 0:
            if (!(held & pl->key_dash)) {
                if (held & pl->key_forward) {
                    break;
                }
                Pl_anim_request(pl, 0x2A, 0, 0);
                pl->step++;
                return;
            }
            if (pl->dash_hold > 0x10) {
                pl->act = 3;
                PL_STEP_SIDE(pl) = 1;
                pl->speed_x = 0x300;
                pl->speed_z = 0;
                Pl_anim_request(pl, 0x3B, 0, 0);
                return;
            }
            Pl_anim_request(pl, 0x2A, 0, 0);
            pl->step++;
            return;
        case 1:
            if (!(held & pl->key_dash) && (held & pl->key_run_left)) {
                break;
            }
            Pl_anim_request(pl, 0x2B, 0, 0);
            pl->step++;
            return;
        case 2:
            if (!(held & pl->key_dash) && (held & pl->key_back)) {
                break;
            }
            Pl_anim_request(pl, 0x2D, 0, 0);
            pl->step++;
            return;
        case 3:
            if (!(held & pl->key_dash) && (held & pl->key_run_right)) {
                break;
            }
            Pl_anim_request(pl, 0x2C, 0, 0);
            pl->step++;
            return;
        }
        pl->speed_x = 0x200;
        pl->act = 2;
        pl->speed_y = 0;
        PL_STEP_SIDE(pl) = 2;
        Pl_anim_request(pl, 0x17, 0, 0);
        break;
    case 7:
        if (pl->anim_end == -1) {
            pl->act = 0;
            PL_STEP_SIDE(pl) = 0;
            pl->speed_x = 0;
            pl->speed_z = 0;
            pl->dash_hold = 0;
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0, 0, 0);
            pl->yaw_offset = 0;
            pl->move_dir = 0;
            pl->turn_speed = 0;
        }
        break;
    }
}

/* One frame in the air for the jump routines: the keys for direction `heading`
   change the forward and sideways speeds within limits, turns and moves. On
   touching the ground it sets action 8 step 6, the landing. */
void Pl_air_move(PL_WORK* pl, s16 heading) {
    u16 held;
    s32 mask;
    s32 half;

    held = pl->keys_held;
    mask = ((PL_WORK *)((u8 *)pl + heading * 8))->steer_keys[0].along;
    half = ((PL_WORK *)((u8 *)pl + heading * 8))->steer_keys[0].ahead;
    if ((held & mask) && (held & mask) != mask) {
        if (held & half) {
            if ((pl->speed_x += 0x28) > 0x280) {
                pl->speed_x = 0x280;
            }
        } else {
            if ((pl->speed_x -= 0x28) < -0x280) {
                pl->speed_x = -0x280;
            }
        }
    }
    mask = ((PL_WORK *)((u8 *)pl + (heading << 3)))->steer_keys[0].across;
    half = ((PL_WORK *)((u8 *)pl + (heading << 3)))->steer_keys[0].to_right;
    if (held & mask) {
        if ((held & mask) != mask) {
            if (held & half) {
                if ((pl->speed_z -= 0x20) < -0x100) {
                    pl->speed_z = -0x100;
                }
            } else {
                if ((pl->speed_z += 0x20) > 0x100) {
                    pl->speed_z = 0x100;
                }
            }
        } else {
            pl->speed_z = 0;
        }
    }
    Pl_turn_keys(pl, 4, 0x20);
    Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
    if (pl->airborne == 0) {
        if (pl->act == 7) {
            Pl_anim_request(pl, 0x13, 0, 1);
        } else {
            Pl_anim_request(pl, 0x16, 0, 1);
        }
        Sound_call(0x93, 0, 0);
        pl->act = 8;
        pl->step = 6;
    }
}

/* Action 9 of the player, the side flip, out of a jump's crouch or a flinch: leaps
   to the side in `side` (0 left, 1 right) and cannot be hit (blink = -1) until step
   2 ends. The body ends a quarter turn from the heading, landing or falling. */
void Pl_act_flip(PL_WORK *pl) {
    switch (pl->step) {
    case 0:
        pl->blink = -1;
        if (pl->anim_end != -1) {
            return;
        }
        pl->airborne = 1;
        pl->speed_x = 0;
        pl->speed_y = 0;
        pl->step++;
        if (pl->side != 0) {
            pl->speed_z = -0x200;
            Pl_anim_request(pl, 0x18, 0, 1);
        } else {
            pl->speed_z = 0x200;
            Pl_anim_request(pl, 0x19, 0, 1);
        }
        Sound_call(0x92, 0, 0);
        return;
    case 1:
        if (pl->anim_end == -1) {
            pl->speed_x = 0x200;
            pl->speed_y = -0x80;
            pl->speed_z = 0;
            pl->step++;
            if (pl->side != 0) {
                pl->move_dir = 3;
                *(s16 *)&pl->yaw_offset = -0x400;
            } else {
                pl->move_dir = 1;
                pl->yaw_offset = 0x400;
            }
            Pl_anim_request(pl, 0x1A, 0, 1);
        }
        pl->airborne = 1;
        break;
    case 2:
        pl->speed_y += 0x30;
        if (pl->anim_end == -1) {
            pl->blink = 0;
            if (pl->airborne != 0) {
                pl->step++;
                Pl_anim_request(pl, 0x1C, 0, 1);
            } else {
                pl->speed_y = 0;
                pl->step += 2;
                Pl_anim_request(pl, 0x1B, 0, 1);
            }
        } else {
            pl->airborne = 1;
        }
        break;
    case 3:
        pl->speed_y += 0x30;
        if (pl->airborne == 0) {
            pl->speed_y = 0;
            pl->step++;
            Pl_anim_request(pl, 0x1B, pl->anim_start, 1);
        } else if (pl->anim_end == -1) {
            Pl_anim_request(pl, 0x12, 0, 1);
            pl->act = 7;
            pl->step = 5;
        }
        break;
    case 4:
        if (pl->anim_marks == 1) {
            if (pl->side == 0) {
                pl->speed_z = -0xC0;
            } else {
                pl->speed_z = 0xC0;
            }
            Sound_call(0x93, 0, 0);
            pl->act = 8;
            pl->step = 6;
            return;
        }
        break;
    }
    Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
}

/* Action 0xA of the player, sliding off a floor part the map marks (slab flag
   0x4000, found by Map_slide_dir_get): while on it, shifts the player in one of
   eight directions (`side`) and down; once off, plays the landing. */
void Pl_act_slide_off(PL_WORK *pl) {
    extern u8 *Effect_alloc();
    extern void Pl_puff_set();
    extern void Vec_fixed_to_short();
    u8 *effect;

    switch (pl->step) {
    case 0:
        switch (pl->side) {
        case 1:
            pl->z_fixed -= 0x180000;
            pl->y_fixed += 0x200000;
            break;
        case 2:
            pl->z_fixed += 0x180000;
            pl->y_fixed += 0x200000;
            break;
        case 3:
            pl->x_fixed += 0x180000;
            pl->y_fixed += 0x200000;
            break;
        case 4:
            pl->x_fixed -= 0x180000;
            pl->y_fixed += 0x200000;
            break;
        case 5:
            pl->x_fixed += 0xC0000;
            pl->z_fixed -= 0xC0000;
            pl->y_fixed += 0x200000;
            break;
        case 6:
            pl->x_fixed -= 0xC0000;
            pl->z_fixed += 0xC0000;
            pl->y_fixed += 0x200000;
            break;
        case 7:
            pl->x_fixed -= 0xC0000;
            pl->z_fixed -= 0xC0000;
            pl->y_fixed += 0x200000;
            break;
        case 8:
            pl->x_fixed += 0xC0000;
            pl->z_fixed += 0xC0000;
            pl->y_fixed += 0x200000;
            break;
        }
        effect = Effect_alloc();
        if (effect != 0) {
            Pl_puff_set(pl, effect, 0);
        }
        Vec_fixed_to_short(&pl->x_fixed, &pl->x);
        Pl_anim_request(pl, 0x12, 0, 0);
        pl->speed_x = pl->speed_y = pl->speed_z = 0;
        break;
    case 1:
        Pl_anim_request(pl, 0x13, 0, 1);
        pl->step++;
        break;
    case 2:
        if (pl->anim_end == -1) {
            pl->act = 8;
            pl->step = 6;
        }
        break;
    }
}

void Camera_aim_cancel(void);

/* Action 0xB of the player, the flinch from a lighter hit: slides back, or forward
   if the hit came from behind (`side` is 1), while the speed dies away, then
   goes to the landing (action 8 step 6). */
void Pl_act_flinch(PL_WORK* pl) {
    switch (pl->step) {
    case 0:
        if (pl->side == 0) {
            Pl_anim_request(pl, 0x20, 0, 1);
            pl->speed_x = -0x200;
        } else {
            Pl_anim_request(pl, 0x21, 0, 1);
            pl->speed_x = 0x200;
        }
        pl->speed_y = 0;
        pl->speed_z = 0;
        pl->face_a = 1;
        pl->face_b = 1;
        pl->dash_hold = 0;
        Pl00_shot_enable_off(pl);
        Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
        Sound_voice_off(0x16);
        Sound_call(0x97, 0, 0);
        Camera_aim_cancel();
        pl->aim_pitch = 0;
        pl->step++;
        break;
    case 1:
        if (pl->anim_marks == 1) {
            pl->step++;
        }
    case 2:
        if (pl->side == 0) {
            pl->speed_x += 0x40;
        } else {
            pl->speed_x -= 0x40;
        }
        if (pl->speed_x != 0) {
            Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
        } else {
            pl->speed_x = 0;
            pl->step++;
        }
        break;
    case 3:
        if (pl->anim_end == -1) {
            pl->act = 8;
            pl->step = 6;
            pl->hurt_side = 0;
            pl->face_a = 0;
            pl->face_b = 0;
        }
        break;
    }
}

/* Action 0xC of the player, knocked down: flies backward and lands. A late landing
   shakes the camera and, without the item of knockdown_resist, costs 8 more life. Then gets
   up with a blink of invulnerability, or goes to mode 2 if life is below 0. */
void Pl_act_knockdown(PL_WORK *pl) {
    extern s32 Pl_camera_command[];
    extern s32 Pl_shield_drop_try();
    extern void Pl_shield_restore();
    extern void Swing_Camera2();
    void Camera_command_set(s32 *);

    switch (pl->step) {
    case 0:
    case 1:
        Pl_anim_request(pl, 0x22, pl->step != 0 ? 6 : 0, 1);
        pl->speed_x = -0x200;
        Pl00_shot_enable_off(pl);
        pl->speed_y = -0x160;
        pl->speed_z = 0;
        pl->airborne = 1;
        pl->blink = -1;
        pl->face_a = 1;
        pl->face_b = 1;
        pl->dash_hold = 0;
        Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
        Sound_voice_off(0x16);
        Sound_call(0x98, 0, 0);
        Camera_aim_cancel();
        pl->aim_pitch = 0;
        pl->step++;
        break;
    case 2:
        if (pl->airborne == 0) {
            Pl_anim_request(pl, 0x23, 0, 1);
            Sound_call(0x99, 0, 0);
            pl->step++;
        } else {
            if (pl->anim_marks == 1) {
                pl->step += 2;
            }
            pl->speed_y += 0x30;
            Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
        }
        break;
    case 3:
        if (pl->anim_end == -1) {
            if (pl->life >= 0) {
                Pl_anim_request(pl, 0x25, 0, 1);
                pl->move_dir = 0;
                pl->heading -= pl->yaw_offset;
                pl->yaw_offset = 0;
                Camera_command_set(Pl_camera_command);
                Pl_shield_restore();
                pl->act = 8;
                pl->step = 6;
                pl->blink = 1;
                pl->hurt_side = 0;
                pl->face_a = 0;
                pl->face_b = 0;
                pl->blink_time = 0x30;
            } else {
                pl->mode = 2;
                pl->act = 0;
            }
        }
        break;
    case 4:
        if (pl->airborne == 0) {
            Pl_anim_request(pl, 0x24, 0, 1);
            if (Pl_shield_drop_try(8)) {
                if (pl->knockdown_resist == 0) {
                    pl->life -= 8;
                }
            }
            Swing_Camera2(0x1E, 0x400, 0x2800, &pl->x);
            Sound_call(0x99, 0, 0);
            pl->step++;
        } else {
            pl->speed_y += 0x30;
            Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, pl->speed_z);
        }
        break;
    case 5:
        if (pl->anim_end == -1) {
            if (pl->life >= 0) {
                Pl_anim_request(pl, 0x29, 0, 1);
                pl->move_dir = 0;
                pl->heading -= pl->yaw_offset;
                pl->yaw_offset = 0;
                Camera_command_set(Pl_camera_command);
                Pl_shield_restore();
                pl->act = 8;
                pl->step = 6;
                pl->blink = 1;
                pl->hurt_side = 0;
                pl->face_a = 0;
                pl->face_b = 0;
                pl->blink_time = 0x30;
            } else {
                pl->mode = 2;
                pl->act = 0;
            }
        }
        break;
    }
}

/* Action 0xD of the player, on a ledge: grabs and hangs; forward climbs up,
   back lets go, and if the floor probe no longer finds the ledge the player
   falls (Pl_fall_start). */
void Pl_act_ledge(PL_WORK *pl) {
    extern s32 Map_ground_height_box_get();
    extern void Pl_fall_start();
    u16 held = pl->keys_held;
    PLAYER_SPOT probe;
    s32 quarter;
    s32 ground;

    switch (pl->step) {
    case 0:
        Pl00_shot_enable_off(pl);
        Pl_anim_request(pl, 0x1D, 0, 0);
        Sound_call(0x9F, 0, 0);
        pl->dash_hold = 0;
        pl->turn_speed = 0;
        pl->camera_distance_test = 0;
        pl->step++;
        break;
    case 1:
        if (pl->anim_end == -1) {
            Pl_anim_request(pl, 0x1E, 0, 0);
            pl->step++;
        }
        break;
    case 2:
        if (pl->key_back & held) {
            pl->step = 6;
            break;
        }
        probe = *(PLAYER_SPOT *)&pl->x;
        quarter = (pl->heading - (s16)pl->yaw_offset + 0x200) >> 10;
        if (quarter & 1) {
            if (quarter & 2) {
                probe.x = ((s16 *)pl->body_box)[1] + 1 + probe.x;
            } else {
                probe.x = ((s16 *)pl->body_box)[0] - 1 + probe.x;
            }
        } else {
            if (quarter & 2) {
                probe.z = ((s16 *)pl->body_box)[3] + 1 + probe.z;
            } else {
                probe.z = ((s16 *)pl->body_box)[2] - 1 + probe.z;
            }
        }
        probe.y -= 0x98;
        ground = Map_ground_height_box_get(&probe, 0, 0, pl->id) + 0x98;
        if (pl->y - ground >= 0) {
            if (pl->y - ground < 0x20) {
                pl->y = ground;
                pl->y_fixed = ground << 16;
            } else {
                Pl_fall_start(pl);
                break;
            }
        } else {
            if (ground - pl->y < 0x20) {
                pl->y = ground;
                pl->y_fixed = ground << 16;
            } else {
                Pl_fall_start(pl);
                break;
            }
        }
        if (pl->key_forward & held) {
            pl->step++;
            pl->airborne = pl->was_airborne = 2;
            pl->ridden = 0;
            pl->speed_x = 0;
            pl->speed_z = 0;
            pl->speed_y = ((pl->y - pl->prev_y) << 5) - 0x90;
            Pl_anim_request(pl, 0x1F, 0, 0);
        }
        break;
    case 3:
        Pl_move_by_heading(pl, 0, pl->speed_y, 0);
        if (pl->anim_marks == 1) {
            pl->step++;
        }
        break;
    case 4:
        pl->speed_x = 0x50;
        pl->speed_y = -0x1B0;
        pl->speed_z = 0;
        Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, 0);
        pl->step++;
        break;
    case 5:
        pl->speed_y += 0x30;
        Pl_move_by_heading(pl, pl->speed_x, pl->speed_y, 0);
        if (pl->airborne == 0) {
            Pl_anim_request(pl, 0x13, 0, 1);
            Sound_call(0x93, 0, 0);
            pl->act = 8;
            pl->step = 6;
        }
        if (pl->anim_end == -1) {
            Pl_fall_start(pl);
        }
        break;
    case 6:
        pl->speed_x = -0x2A;
        pl->speed_y = 0;
        pl->speed_z = 0;
        Pl_move_by_heading(pl, pl->speed_x, 0, 0);
        Pl_fall_start(pl);
        break;
    }
}

/* Lets the player fall: action 7 (standing jump) at step 4, the falling step, marked
 * airborne, firing allowed again. Only the ledge action (0xD) calls it, when the player
 * lets go, loses the ledge, or ends the climb still in the air. */
void Pl_fall_start(PL_WORK* pl) {
    pl->act = 7;
    PL_STEP_SIDE(pl) = 4;
    pl->was_airborne = 1;
    pl->airborne = 1;
    Pl00_shot_enable_on(pl);
    Pl_anim_request(pl, 0x12, 0, 1);
}


/* Action 0xE, the aim mode: the player stands and aims. With a target (Target_current) and
 * no manual aiming, turns and pitches toward it; otherwise the keys turn and pitch.
 * Keeps the raised camera view (Camera_aim_on) going. */
void Pl_act_aim(PL_WORK* pl) {
    extern u8* Target_current[];
    extern s32 Hud_drawn_bits[];
    extern s32 Vec_heading_ratan();
    extern s32 Vec_pitch();
    extern void Camera_aim_on();
    void Pl_aim_turn_step(PL_WORK*, s32, s32);
    s32 Pl_aim_manual_check(PL_WORK*);
    s32 Pl_trigger_halts_move(PL_WORK*);
    s32 Pl_arm_halts_turn(PL_WORK*);
    void Pl_aim_pitch_keys(PL_WORK*, s32, s32);
    s32 Pl_aim_turn_keys(PL_WORK*, s32, s32, s32);
    u8* target;
    s32 diff;

    if (pl->step == 0) {
        pl->step = 1;
        pl->speed_x = 0;
        pl->speed_y = 0;
        pl->speed_z = 0;
        pl->aim_pitch = 0;
        pl->wanted_heading = 0;
        pl->face_turn_rate = 0;
    }
    target = Target_current[0];
    if (target == 0 || !(Hud_drawn_bits[0] & 2) || Pl_aim_manual_check(pl)) {
        Pl_aim_pitch_keys(pl, 2, 0x40);
        Camera_aim_on(pl->aim_pitch, 0x15E);
        pl->face_turn_rate = 0;
        if (!((s8)pl->arm_flags & 0xC0)) {
            Pl_aim_turn_keys(pl, 4, 0x48, 1);
        } else if (Pl_arm_halts_turn(pl) == 0) {
            Pl_aim_turn_keys(pl, 4, 0x48, 0);
        } else {
            pl->turn_speed = 0;
        }
    } else {
        pl->wanted_heading = Vec_heading_ratan(&pl->x, target + 0x14) & 0xFFF;
        diff = pl->heading - pl->wanted_heading;
        if (diff > 0x800) {
            diff -= 0x1000;
        }
        if (diff < -0x800) {
            diff += 0x1000;
        }
        if (!((s8)pl->arm_flags & 0xC0)) {
            Pl_aim_turn_step(pl, diff, 1);
        } else if (Pl_trigger_halts_move(pl) == 0) {
            Pl_aim_turn_step(pl, diff, 0);
        }
        diff = Vec_pitch(&pl->x, target + 0x14) - 0xC00;
        if (diff == pl->aim_pitch) {
            pl->face_turn_rate = 0;
        } else if (diff - pl->aim_pitch > 0) {
            if (pl->face_turn_rate < 0) {
                pl->face_turn_rate = 0;
            } else {
                pl->face_turn_rate += 4;
                if (pl->face_turn_rate > 0x40) {
                    pl->face_turn_rate = 0x40;
                }
            }
            if (diff - pl->aim_pitch > pl->face_turn_rate) {
                pl->aim_pitch += pl->face_turn_rate;
            } else {
                pl->aim_pitch = diff;
            }
            if (pl->aim_pitch > 0x1C0) {
                pl->aim_pitch = 0x1C0;
            }
        } else {
            if (pl->face_turn_rate > 0) {
                pl->face_turn_rate = 0;
            } else {
                pl->face_turn_rate -= 4;
                if (pl->face_turn_rate < -0x40) {
                    pl->face_turn_rate = -0x40;
                }
            }
            if (diff - pl->aim_pitch < pl->face_turn_rate) {
                pl->aim_pitch += pl->face_turn_rate;
            } else {
                pl->aim_pitch = diff;
            }
            if (pl->aim_pitch < -0x1C0) {
                pl->aim_pitch = -0x1C0;
            }
        }
        Camera_aim_on(pl->aim_pitch, 0x15E);
    }
}

/* Aim mode's turn toward the target. `diff` is heading minus wanted heading: under 0x80
 * it snaps to the wanted heading, else turns 0x80. A non-zero `animate` also asks for
 * the standing (0) or turning (0xD) animation. */
void Pl_aim_turn_step(PL_WORK* pl, s32 diff, s32 animate) {
    if (abs(diff) < 0x80) {
        pl->turn_speed = 0;
        pl->heading = pl->wanted_heading;
        if (animate != 0) {
            Pl_anim_request(pl, 0, 0, 0);
        }
    } else {
        /* the signed rate MUST go through an s32 local: assigning the ternary
           straight to the u16 field folds -0x80 to 0xFF80 and emits ori
           (0x3402FF80) instead of the original's addiu (0x2402FF80).
           Written (diff <= 0) ? 0x80 : -0x80 so cc1's inversion yields
           bgtz + (-0x80 in the delay slot); the (diff > 0) ? -0x80 : 0x80
           spelling produces blez with the arms swapped. */
        s32 v = (diff <= 0) ? 0x80 : -0x80;
        pl->turn_speed = v;
        if (animate != 0) {
            Pl_anim_request(pl, 0xD, 0, 0);
        }
        pl->heading += pl->turn_speed;
    }
}

/* Whether the player is aiming by hand instead of following the target in aim mode.
 * Depends on the option at Game_work.aim_by_hand and on which lock control scheme
 * Game_work.aim_lock selects (hold key_manual_aim to aim by hand, or release key_aim). */
s32 Pl_aim_manual_check(PL_WORK *pl) {
    u16 k = pl->keys_held;
    s32 g;

    if (Game_work.aim_by_hand != 0) goto one;
    /* the shared return-1 label keeps the tail a branch (separate returns
       collapse to a setcc/sltiu) — same trick as scene Sce_skip_check */
    g = (u8)Game_work.aim_lock;
    if (g == 0) {
        if (pl->key_manual_aim & k) {
            return 1;
        }
    }
    if (g != 1) {
        return 0;
    }
    if (pl->key_aim & k) {
        return 0;
    }
one:
    return 1;
}

/* Action 0xF: held at the saved position and angle with animation 0x80 until the step is
 * set to 2 from outside, then knocked down (action 0xC). Nothing in player.c selects
 * this action or sets that step. */
void Pl_act_held_then_down(PL_WORK* pl) {
    switch (pl->step) {
    case 0:
        Pl_anim_request(pl, 0x80, 0, 1);
        pl->step++;
        break;
    case 1:
        *(PadShortVec *)&pl->prev_x = *(PadShortVec *)&pl->x;
        *(PadLongVec *)&pl->prev_x_fixed = *(PadLongVec *)&pl->x_fixed;
        *(PadShortVec *)&pl->prev_pitch = *(PadShortVec *)&pl->pitch;
        pl->anim_prev = pl->anim_no;
        *(PadShortVec *)&pl->x = *(PadShortVec *)&pl->saved_x;
        *(PadLongVec *)&pl->x_fixed = *(PadLongVec *)&pl->saved_x_fixed;
        *(PadShortVec *)&pl->pitch = *(PadShortVec *)&pl->saved_pitch;
        break;
    case 2:
        pl->act = 0xC;
        pl->step = 0;
        break;
    }
}

/* Action 0x10, standing through a message: plays animation 0x30, waits at step 1 until
 * something outside moves it to step 2, then plays 0x31 and returns to standing. The
 * message code (Talk_run) and scenes in stages 05, 08, 10 and 19 select it. The
 * message code ends it with step 2; the scenes set action 0 instead. */
void Pl_act_message_stand(PL_WORK* pl) {
    switch (pl->step) {
    case 0:
        Pl_anim_request(pl, 0x30, 0, 1);
        pl->step += 1;
        break;
    case 1:
        break;
    case 2:
        Pl_anim_request(pl, 0x31, 0, 1);
        pl->step += 1;
        break;
    case 3:
        if (pl->anim_end == -1) {
            pl->act = 0;
            pl->step = 0;
        }
        break;
    }
}

/* Action 0x11: starts animation 0x33 once and stays in it. No C code found selects it. */
void Pl_act_anim_33(PL_WORK* pl) {
    if (pl->step == 0) {
        Pl_anim_request(pl, 0x33, 0, 1);
        pl->step += 1;
    }
}

/* Action 0x12: starts animation 0x34 once and stays in it. No C code found selects it. */
void Pl_act_anim_34(PL_WORK* pl) {
    if (pl->step == 0) {
        Pl_anim_request(pl, 0x34, 0, 1);
        pl->step += 1;
    }
}

/* Action 0x13, a reaction in a scene: starts animation 0x35 once and stays in it. A talk
 * scene in stages 05, 08, 10 and 19 (func_8010C4F0 in 10) selects it. */
void Pl_act_anim_35(PL_WORK* pl) {
    if (pl->step == 0) {
        Pl_anim_request(pl, 0x35, 0, 1);
        pl->step += 1;
    }
}

/* Action 0x14, a reaction in a scene: starts animation 0x36 once and stays in it. A talk
 * scene in stages 05, 08, 10 and 19 (func_8010C4F0 in 10) selects it. */
void Pl_act_anim_36(PL_WORK* pl) {
    if (pl->step == 0) {
        Pl_anim_request(pl, 0x36, 0, 1);
        pl->step += 1;
    }
}

#define kind (pl->side)

/* Input check of action 0, standing: starts whichever action the keys ask for (aim,
 * examine, jump, run, walk, turn, side step, dash) and fires the weapons. `side`
 * is cleared by a newly pressed direction. */
void Pl_input_stand(PL_WORK* pl) {
    s32 Pl_walk_fwd_try(PL_WORK*);
    s32 Pl_walk_back_try(PL_WORK*, s32);
    s32 Pl_run_fwd_try(PL_WORK*);
    s32 Pl_run_left_try(PL_WORK*, s32);
    s32 Pl_run_right_try(PL_WORK*, s32);
    s32 Pl_run_back_try(PL_WORK*, s32);
    s32 Pl_dash_try(PL_WORK*);
    s32 Pl_turn_try(PL_WORK*);
    s32 Pl_sidestep_try(PL_WORK*, s32);
    s32 Pl_aim_try(PL_WORK*);
    void Pl_fire_try(PL_WORK*, s32);
    s32 Pl_arm_run_check(PL_WORK*);
    s32 Pl_trigger_halts_move(PL_WORK*);
    s32 Pl_arm_halts_move(PL_WORK*);
    s32 Pl_arm_halts_turn(PL_WORK*);
    s32 Pl_examine_check(PL_WORK*);
    u16 held = pl->keys_held;
    u16 pressed = pl->keys_pressed;

    if (Pl_aim_try(pl) || Pl_examine_check(pl)) {
        pl->dash_hold = 0;
        return;
    }
    if (pressed & ((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right))) {
        kind = 0;
    }
    if ((held & (((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right)) | pl->key_jump | (pl->key_weapon_left | pl->key_weapon_right) |
                 (pl->key_turn_left | pl->key_turn_right))) ||
        (pl->fire_queue & 3)) {
        pl->dash_hold = 0;
        if (!Pl_arm_halts_move(pl)) {
            Pl_fire_try(pl, 0);
            if (Pl_jump_try(pl)) {
                return;
            }
            if (!Pl_trigger_halts_move(pl) && Pl_arm_run_check(pl) && kind == 0) {
                if (Pl_run_fwd_try(pl) || Pl_run_left_try(pl, kind) || Pl_run_right_try(pl, kind) ||
                    Pl_run_back_try(pl, kind)) {
                    return;
                }
            }
            if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
                if (Pl_walk_fwd_try(pl) || Pl_sidestep_try(pl, kind) || Pl_walk_back_try(pl, kind)) {
                    return;
                }
            }
        }
        if (!Pl_arm_halts_turn(pl)) {
            Pl_turn_try(pl);
        }
    }
    Pl_dash_try(pl);
}
#undef kind

s32 Pl_walk_fwd_try(PL_WORK*);
s32 Pl_walk_back_try(PL_WORK*, s32);
s32 Pl_run_fwd_try(PL_WORK*);
s32 Pl_run_back_try(PL_WORK*, s32);
/* Fires a weapon arm when its key (key_weapon_left with weapon_left_no, key_weapon_right with weapon_right_no)
 * is held or queued in fire_queue, the arm is free and it has ammo; a repeat shot asked for
 * in fire_pending (the key was still held as the last shot ended) is served first. `movement` is 0 standing, 1 running, 2 in a jump.
 * Returns 0 when nothing was started. */
s32 Pl_fire_try(PL_WORK* pl, s32 arg1);
/* On the ground with key_examine held and the weapon arm free, finds the nearest actor,
 * big actor, shot (kind under 0x80) or small object with a box just ahead. Stores it at
 * examine_obj (stage code reads it: talk or examine) and its distance in examine_dist. Returns 1
 * when one is nearer than 0xD0. */
s32 Pl_examine_check(PL_WORK*);

/* Input check of action 1, walking forward or (`side` set) backward: leaves for a
 * shot, a jump, a run or the other walking direction; back to standing when no
 * movement key is held. */
void Pl_input_walk(PL_WORK* pl) {
    u16 pad = pl->keys_held;

    if (Pl_examine_check(pl)) {
        return;
    }
    if (pad & (((pl->key_forward | pl->key_back)
                | (pl->key_run_left | pl->key_run_right))
               | pl->key_jump
               | (pl->key_weapon_left | pl->key_weapon_right))) {
        if (!((s32 (*)(PL_WORK*, s32))Pl_fire_try)(pl, 0)) {
            if (Pl_jump_try(pl) || Pl_run_fwd_try(pl) || Pl_run_back_try(pl, 0)) {
                return;
            }
            if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
                if (Pl_walk_fwd_try(pl) || Pl_walk_back_try(pl, 0)) {
                    return;
                }
                if (pl->side != 0) {
                    if (pad & pl->key_forward) {
                        if (pad & pl->key_dash) {
                            return;
                        }
                        pl->act = 2;
                        PL_STEP_SIDE(pl) = 0;
                        pl->move_dir = 0;
                        return;
                    }
                } else {
                    if (pad & pl->key_back) {
                        if (pad & pl->key_dash) {
                            return;
                        }
                        pl->act = 2;
                        PL_STEP_SIDE(pl) = 0;
                        pl->move_dir = 2;
                        return;
                    }
                }
            }
        }
    }
    pl->act = 0;
    PL_STEP_SIDE(pl) = 0;
}

/* Input check of action 2, running, by the direction run (move_dir: 0 forward, 1 left, 2 back,
 * 3 right): changes to a running jump, another run, the walk or the face turn
 * (action 5), else keeps running or goes to the run's stop (step 5 of the action). Running forward with
 * no forward key returns to standing at once. A weapon key pressed while running back
 * is queued in fire_queue and ends the run. */
void Pl_input_run(PL_WORK* pl) {
    s32 Pl_run_left_try(PL_WORK*, s32);
    s32 Pl_run_right_try(PL_WORK*, s32);
    s32 Pl_run_jump_try(PL_WORK*);
    s32 Pl_trigger_halts_move(PL_WORK*);
    u16 pad = pl->keys_held;
    s8 direction = pl->move_dir;
    u16 pressed = pl->keys_pressed;

    switch (direction) {
    case 0:
        if (pad & (((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right)) | pl->key_jump | (pl->key_weapon_left | pl->key_weapon_right))) {
            Pl_fire_try(pl, 1);
            if (Pl_run_jump_try(pl) || Pl_walk_back_try(pl, 0) || Pl_run_back_try(pl, 0)) {
                return;
            }
            if (pad & pl->key_forward) {
                if (pad & pl->key_dash) {
                    pl->act = 1;
                    PL_STEP_SIDE(pl) = 0;
                }
                return;
            }
        }
        pl->act = 0;
        PL_STEP_SIDE(pl) = 0;
        Pl00_shot_enable_off(pl);
        return;
    case 1:
        if (!(pad & (((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right)) | pl->key_jump | (pl->key_weapon_left | pl->key_weapon_right)))) {
            break;
        }
        if ((pad & (pl->key_run_left | pl->key_run_right)) == (pl->key_run_left | pl->key_run_right)) {
            break;
        }
        if (Pl_trigger_halts_move(pl)) {
            break;
        }
        Pl_fire_try(pl, 1);
        if (Pl_run_jump_try(pl)) {
            return;
        }
        if (!(pad & pl->key_dash)) {
            if (Pl_run_fwd_try(pl) || Pl_run_back_try(pl, 0) || Pl_run_right_try(pl, 0)) {
                return;
            }
            if (pad & pl->key_run_left) {
                return;
            }
        } else if ((u8)Game_work.aim_lock == 0) {
            if (pad & pl->key_run_left) {
                if (pl->step < 5) {
                    pl->act = 5;
                    PL_STEP_SIDE(pl) = 0;
                    Pl00_shot_enable_off(pl);
                }
                return;
            }
        }
        break;
    case 2:
        if (!(pad & (((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right)) | pl->key_jump | (pl->key_weapon_left | pl->key_weapon_right)))) {
            break;
        }
        if (pressed & (pl->key_weapon_left | pl->key_weapon_right)) {
            if (pressed & pl->key_weapon_left) {
                pl->fire_queue = 2;
            } else {
                pl->fire_queue = 1;
            }
            break;
        }
        if (Pl_run_jump_try(pl)) {
            return;
        }
        if (!(pad & pl->key_dash)) {
            if (pad & pl->key_back) {
                return;
            }
            if (Pl_run_fwd_try(pl) || Pl_run_left_try(pl, 0) || Pl_run_right_try(pl, 0)) {
                return;
            }
        } else if ((u8)Game_work.aim_lock == 0) {
            if (pad & pl->key_back) {
                if (pl->step < 5) {
                    pl->act = 5;
                    PL_STEP_SIDE(pl) = 0;
                    Pl00_shot_enable_off(pl);
                }
                return;
            }
        }
        break;
    case 3:
        if (!(pad & (((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right)) | pl->key_jump | (pl->key_weapon_left | pl->key_weapon_right)))) {
            break;
        }
        if ((pad & (pl->key_run_left | pl->key_run_right)) == (pl->key_run_left | pl->key_run_right)) {
            break;
        }
        if (Pl_trigger_halts_move(pl)) {
            break;
        }
        Pl_fire_try(pl, 1);
        if (Pl_run_jump_try(pl)) {
            return;
        }
        if (pad & pl->key_dash) {
            if ((u8)Game_work.aim_lock == 0) {
                if (pad & pl->key_run_right) {
                    if (pl->step < 5) {
                        pl->act = 5;
                        PL_STEP_SIDE(pl) = 0;
                        Pl00_shot_enable_off(pl);
                    }
                    return;
                }
            }
        } else {
            if (Pl_run_fwd_try(pl) || Pl_run_left_try(pl, 0) || Pl_run_back_try(pl, 0)) {
                return;
            }
            if (pad & pl->key_run_right) {
                return;
            }
        }
        break;
    }
    if (pl->step < 5) {
        pl->step = 5;
    }
}

/* Input check of action 3, the dash: before its step 3, letting go of key_dash
 * ends it (sound 0x8F), into a jump if one is asked for, else standing. */
void Pl_input_dash(PL_WORK* pl) {
    u16 k = pl->keys_held; /* preloaded so the lhu schedules above the first branch */
    if (pl->step < 3) {
        if ((k & pl->key_dash) == 0) {
            pl->dash_hold = 0;
            Sound_call(0x8F, 0, 0);
            if (Pl_jump_try(pl) == 0) {
                pl->act = 0;
                PL_STEP_SIDE(pl) = 0;
            }
        }
    }
}

/* Input check of action 4, turning in place: leaves for a shot, a jump, a run, a walk or
 * a side step; stays while a turn key is held, else back to standing. Also goes back
 * to standing when the busy weapon arm forbids turning. */
void Pl_input_turn(PL_WORK* pl) {
    s32 Pl_run_left_try(PL_WORK*, s32);
    s32 Pl_run_right_try(PL_WORK*, s32);
    s32 Pl_sidestep_try(PL_WORK*, s32);
    s32 Pl_trigger_halts_move(PL_WORK*);
    s32 Pl_arm_halts_turn(PL_WORK*);
    u16 pad = pl->keys_held;

    if (!Pl_arm_halts_turn(pl)) {
        if (pad & ((((pl->key_forward | pl->key_back) | (pl->key_run_left | pl->key_run_right)) | pl->key_jump | (pl->key_weapon_left | pl->key_weapon_right))
                   | (pl->key_turn_left | pl->key_turn_right))) {
            if (((s32 (*)(PL_WORK*, s32))Pl_fire_try)(pl, 0) || Pl_jump_try(pl)) {
                return;
            }
            if (!Pl_trigger_halts_move(pl)) {
                if (Pl_run_left_try(pl, 0) || Pl_run_right_try(pl, 0) || Pl_run_fwd_try(pl)) {
                    return;
                }
                if (!((s8)pl->arm_flags & 0xC0)) {
                    if (Pl_run_back_try(pl, 0)) {
                        return;
                    }
                }
            }
            if (!((s8)pl->arm_flags & 0xC0) && (s8)pl->fire_pending == 0) {
                if (Pl_walk_fwd_try(pl) || Pl_sidestep_try(pl, 0) || Pl_walk_back_try(pl, 0)) {
                    return;
                }
            }
            if (pad & (pl->key_turn_left | pl->key_turn_right)) {
                return;
            }
        }
    }
    pl->act = 0;
    PL_STEP_SIDE(pl) = 0;
}

/* Input check of action 5, the face turn: none. */
void Pl_input_act5_none(void) {}

/* Input check of action 6, the side step: keeps stepping while key_dash and a movement
 * key are held, unless both side-step keys are down; else back to standing. A shot,
 * jump, walk or run takes over. */
void Pl_input_sidestep(PL_WORK* pl) {
    u16 pad;
    s32 both;

    if ((((pl->key_forward | pl->key_back)
          | (pl->key_run_left | pl->key_run_right))
         | pl->key_jump
         | (pl->key_weapon_left | pl->key_weapon_right)
         | (pl->key_step_left | pl->key_step_right))
        & (pad = pl->keys_held)) {
        if (!((s32 (*)(PL_WORK*, s32))Pl_fire_try)(pl, 0)) {
            if (Pl_jump_try(pl) || Pl_walk_fwd_try(pl) || Pl_walk_back_try(pl, 0) || Pl_run_back_try(pl, 0)) {
                return;
            }
            both = pl->key_step_left | pl->key_step_right;
            if ((pad & both) != both && (pad & pl->key_dash)) {
                return;
            }
        }
    }
    pl->act = 0;
    PL_STEP_SIDE(pl) = 0;
}

/* Grabs a ledge (action 0xD): while airborne and moving down, high enough over the floor,
 * with a wall close ahead whose top is within reach at two points. Snaps the player to
 * it, squared to one of the four directions. Returns 1 if it did. */
s32 Pl_ledge_try(PL_WORK*);
s32 Pl_flip_try(PL_WORK*);
s32 Pl_fire_try(PL_WORK* pl, s32 arg1);

/* Input check of actions 7 and 8, the jumps: tries to grab a ledge; else a turn key held
 * on the ground at step 1 starts a side flip, and the weapons may fire (not while the
 * body faces back). */
void Pl_input_jump(PL_WORK* pl) {
    if (Pl_ledge_try(pl) == 0) {
        if (pl->airborne == 0 && pl->step == 1) {
            if (Pl_flip_try(pl) != 0) {
                return;
            }
        }
        if (pl->move_dir != 2) {
            Pl_fire_try(pl, 2);
        }
    }
}

/* Input check of action 9, the side flip: none. */
void Pl_input_act9_none(void) {}

/* Input check of action 0xA, the slide off: none. */
void Pl_input_act10_none(void) {}

/* Input check of action 0xB, the flinch: in step 2 a jump press flips out of it. */
void Pl_input_flinch(PL_WORK* pl) {
    if (pl->step == 2) {
        Pl_flinch_flip_try();
    }
}

/* Input check of action 0xC, the knock-down: none. */
void Pl_input_act12_none(void) {}

s32 Obj_ground_height_get(void);

/* Input check of action 0xD, the ledge grab: at step 1, if the floor has come too close
 * under the player, lets go and falls (the same as Pl_fall_start, with a backward
 * speed of 0x2A). */
void Pl_input_ledge(PL_WORK *pl) {
    s32 v;

    if (pl->step == 1) {
        s32 r;
        v = pl->y;
        r = Obj_ground_height_get() - 0x20;
        if (r - ((s16 *)pl->body_box)[5] < v) {
            pl->act = 7;
            PL_STEP_SIDE(pl) = 4;
            pl->was_airborne = 1;
            pl->airborne = 1;
            pl->speed_x = -0x2A;
            pl->speed_y = 0;
            pl->speed_z = 0;
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0x12, 0, 1);
        }
    }
}

void Camera_aim_off(void);

/* Input check of action 0xE, aim mode: fires the weapons; once key_aim is let
 * go and Game_work.aim_lock is not 1, returns to standing and restores the camera. */
void Pl_input_aim(PL_WORK *pl) {
    u16 k = pl->keys_held;

    Pl_fire_try(pl, 0);
    if ((u8)Game_work.aim_lock != 1) {
        if (!(pl->key_aim & k)) {
            pl->act = 0;
            PL_STEP_SIDE(pl) = 0;
            Camera_aim_off();
            pl->aim_pitch = 0;
        }
    }
}

/* Input check of action 0xF: none. */
void Pl_input_act15_none(void) {}

/* Input check of action 0x10: none. */
void Pl_input_act16_none(void) {}

/* Input check of action 0x11: none. */
void Pl_input_act17_none(void) {}

/* Input check of action 0x12: none. */
void Pl_input_act18_none(void) {}

/* Input check of action 0x13: none. */
void Pl_input_act19_none(void) {}

/* Input check of action 0x14: none. */
void Pl_input_act20_none(void) {}

/* Starts walking forward (action 1, side 0) when the forward key and key_dash are both
 * held. Returns 1 if it did. */
s32 Pl_walk_fwd_try(PL_WORK* pl) {
    if (pl->keys_held & pl->key_forward) {
        if (pl->keys_held & pl->key_dash) {
            pl->act = 1;
            PL_STEP_SIDE(pl) = 0;
            return 1;
        }
    }
    return 0;
}

/* Starts walking backward (action 1, side 1) when the back key and key_dash are down.
 * With `pressed_only` set and no scene running, only newly pressed keys count. */
s32 Pl_walk_back_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->keys_held;
    } else {
        keys = pl->keys_pressed;
    }
    if (keys & pl->key_back) {
        if (keys & pl->key_dash) {
            pl->act = 1;
            PL_STEP_SIDE(pl) = 0x100;
            return 1;
        }
    }
    return 0;
}

/* Starts running forward (action 2, direction 0) when the forward key is held without key
 * key_dash. The old direction is kept in prev_move_dir. */
s32 Pl_run_fwd_try(PL_WORK* pl) {
    u8 facing;

    if ((pl->keys_held & pl->key_forward) && !(pl->keys_held & pl->key_dash)) {
        facing = pl->move_dir;
        pl->act = 2;
        PL_STEP_SIDE(pl) = 0;
        pl->move_dir = 0;
        pl->prev_move_dir = facing;
        return 1;
    }
    return 0;
}

/* Starts running to the left (action 2, direction 1) when key_run_left is down,
 * without its pair key_run_right or key_dash. `pressed_only` as in Pl_walk_back_try. */
s32 Pl_run_left_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys, m0, m1;
    u8 facing;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->keys_held;
    } else {
        keys = pl->keys_pressed;
    }
    m0 = pl->key_run_left;
    m1 = pl->key_run_right;
    if ((keys & (m0 | m1)) != (m0 | m1)) {
        if (keys & m0) {
            if (!(keys & pl->key_dash)) {
                facing = pl->move_dir;
                pl->act = 2;
                PL_STEP_SIDE(pl) = 0;
                pl->move_dir = 1;
                pl->prev_move_dir = facing;
                return 1;
            }
        }
    }
    return 0;
}

/* Starts running to the right (action 2, direction 3) when key_run_right is
 * down, without its pair key_run_left or key_dash. `pressed_only` as in Pl_walk_back_try. */
s32 Pl_run_right_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys, m0, m1;
    u8 facing;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->keys_held;
    } else {
        keys = pl->keys_pressed;
    }
    m0 = pl->key_run_left;
    m1 = pl->key_run_right;
    if ((keys & (m0 | m1)) != (m0 | m1)) {
        if (keys & m1) {
            if (!(keys & pl->key_dash)) {
                facing = pl->move_dir;
                pl->act = 2;
                PL_STEP_SIDE(pl) = 0;
                pl->move_dir = 3;
                pl->prev_move_dir = facing;
                return 1;
            }
        }
    }
    return 0;
}

/* Starts running backward (action 2, direction 2) when the back key is down without key
 * key_dash. `pressed_only` as in Pl_walk_back_try. */
s32 Pl_run_back_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys;
    u8 t;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->keys_held;
    } else {
        keys = pl->keys_pressed;
    }
    if ((keys & pl->key_back) && !(keys & pl->key_dash)) {
        t = pl->move_dir;
        pl->act = 2;
        PL_STEP_SIDE(pl) = 0;
        pl->move_dir = 2;
        pl->prev_move_dir = t;
        return 1;
    }
    return 0;
}

/* Starts the dash (action 3) once key_dash has been held for 9 calls in a row, if option
 * bit 2 of move_options is set (probably the jet skates are worn) and dash_blocked is 0. */
s32 Pl_dash_try(PL_WORK* pl) {
    u8 count;

    if ((pl->keys_held & pl->key_dash) && (pl->move_options & 2)) {
        count = pl->dash_hold + 1;
        pl->dash_hold = count;
        if (count < 9) {
            return 0;
        }
        if (pl->dash_blocked != 0) {
            return 0;
        }
        pl->act = 3;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    pl->dash_hold = 0;
    return 0;
}

/* Starts turning in place (action 4) when a turn key (key_turn_left or key_turn_right) is held. */
s32 Pl_turn_try(PL_WORK* pl) {
    if (pl->keys_held & (pl->key_turn_left | pl->key_turn_right)) {
        pl->act = 4;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    return 0;
}

/* Starts a side step (action 6) when key_dash and a side-step key (key_step_left or key_step_right) are
 * down. `keys` comes in as the pressed-only flag of Pl_walk_back_try and is then reused
 * for the keys read. */
s32 Pl_sidestep_try(PL_WORK* pl, s32 keys) {
    if (Scene_work.active != 0 || keys == 0) {
        keys = pl->keys_held;
    } else {
        keys = pl->keys_pressed;
    }
    if (pl->key_dash & keys) {
        if (keys & (pl->key_step_left | pl->key_step_right)) {
            pl->act = 6;
            PL_STEP_SIDE(pl) = 0;
            return 1;
        }
    }
    return 0;
}

/* Starts a standing jump (action 7) when the jump key is newly pressed. */
s32 Pl_jump_try(PL_WORK* pl) {
    if (pl->keys_pressed & pl->key_jump) {
        pl->act = 7;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    return 0;
}

/* Starts a running jump (action 8) when the jump key is newly pressed. */
s32 Pl_run_jump_try(PL_WORK* pl) {
    if (pl->keys_pressed & pl->key_jump) {
        pl->act = 8;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    return 0;
}

/* Starts a side flip (action 9) toward whichever one of the two turn keys is held; does
 * nothing when neither or both are. */
s32 Pl_flip_try(PL_WORK* pl) {
    u16 m0 = pl->key_turn_left;
    u16 m1 = pl->key_turn_right;
    u16 k = pl->keys_held & (m0 | m1);

    if (k == m0) {
        pl->act = 9;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    if (k == m1) {
        pl->act = 9;
        PL_STEP_SIDE(pl) = 0x100;
        return 1;
    }
    return 0;
}

/* Flips out of a flinch: on a new jump press starts action 9, to the side named by the
 * held turn or side keys, or at random when they name none or both. */
s32 Pl_flinch_flip_try(pl) /* K&R: caller Pl_input_flinch passes the leftover $a0 */
PL_WORK *pl;
{
    u16 k = pl->keys_held;
    s32 a;
    s32 b;
    s32 g2;
    u16 m;

    m = pl->keys_pressed;
    if (!(m & pl->key_jump)) {
        return 0;
    }
    a = (k & (pl->key_turn_right | pl->key_run_right)) == 0;
    g2 = k & (pl->key_turn_left | pl->key_run_left);
    b = g2 == 0;
    if (a != b) {
        if (g2 != 0) {
            pl->act = 9;
            PL_STEP_SIDE(pl) = 0;
        } else {
            pl->act = 9;
            PL_STEP_SIDE(pl) = 0x100;
        }
    } else if (rand() & 1) {
        pl->act = 9;
        PL_STEP_SIDE(pl) = 0;
    } else {
        pl->act = 9;
        PL_STEP_SIDE(pl) = 0x100;
    }
    pl->face_a = 0;
    pl->face_b = 0;
    return 1;
}

extern s32 Pl_camera_command[];
s32 Map_ground_height_box_get(PadShortVec*, s32, s32, s32);
s32 Obj_wall_ahead_get(PL_WORK*);
void Camera_command_set(s32*);

/* Grabs a ledge in front of the player when one is in reach: only in the air, moving down
 * and high enough over the floor. Moves the player to it, squared to one of the four
 * directions, and starts action 0xD. Returns 1 if it did. */
s32 Pl_ledge_try(PL_WORK* pl) {
    PadShortVec w;
    PadShortVec v;
    PadShortVec d;
    s32 dist;
    s32 dir;
    s32 quad;
    s32 h;
    s32 top;
    u16 n;
    s32 y;

    v = *(PadShortVec *)&pl->x;
    w = v;
    if (pl->airborne != 0 && pl->speed_y > 0) {
        y = pl->y;
        top = ((s32 (*)(PL_WORK*))Obj_ground_height_get)(pl) - 0x30;

        if (top - ((s16 *)pl->body_box)[5] >= y) {
            dist = Obj_wall_ahead_get(pl);
            dir = (pl->heading - (s16)pl->yaw_offset + 0x200) >> 10;
            quad = dir & 3;
            if (dir & 1) {
                dist -= *(s16*)0x1F8000C0;
                w.vz += *(u16*)((pl->body_box) + 4);
                v.vz += *(u16*)((pl->body_box) + 6);
                d.vx = dist;
                d.vz = 0;
                if (dir & 2) {
                    n = v.vx + 1;
                    n += (*(u16*)((pl->body_box) + 2) + dist);
                    w.vx = v.vx = n;
                } else {
                    n = v.vx - 1;
                    n += (*(u16*)((pl->body_box) + 0) + dist);
                    w.vx = v.vx = n;
                }
            } else {
                dist -= *(s16*)0x1F8000C4;
                w.vx += *(u16*)((pl->body_box) + 0);
                v.vx += *(u16*)((pl->body_box) + 2);
                d.vx = 0;
                d.vz = dist;
                if (dir & 2) {
                    n = v.vz + 1;
                    n += (*(u16*)((pl->body_box) + 6) + dist);
                    w.vz = v.vz = n;
                } else {
                    n = v.vz - 1;
                    n += (*(u16*)((pl->body_box) + 4) + dist);
                    w.vz = v.vz = n;
                }
            }
            if ((dist >= 0 ? dist : -dist) <= 0x40) {
                w.vy -= 0x98;
                v.vy -= 0x98;
                h = Map_ground_height_box_get(&w, 0, 0, pl->id);
                if (h == Map_ground_height_box_get(&v, 0, 0, pl->id)) {
                    if (h < pl->y - 0x68) {
                        if (h <= pl->y - 0x98) {
                            return 0;
                        }
                        pl->x += d.vx;
                        pl->z += d.vz;
                        pl->y = h + 0x98;
                        pl->y_fixed = (h + 0x98) << 16;
                        pl->heading = quad << 10;
                        pl->yaw_offset = 0;
                        pl->move_dir = 0;
                        Camera_command_set(Pl_camera_command);
                        pl->act = 0xD;
                        PL_STEP_SIDE(pl) = quad << 8;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Starts aim mode (action 0xE) when key_aim is held or Game_work.aim_lock is 1. */
s32 Pl_aim_try(PL_WORK* pl) {
    u16 k = pl->keys_held;

    if (((u8)Game_work.aim_lock == 1) || (k & pl->key_aim)) {
        pl->act = 0xE;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    return 0;
}

/* Starts action 5 (the face turn) when key_manual_aim is held. No C code
 * calls it. */
s32 Pl_face_turn_key_try(PL_WORK* pl) {
    if (pl->keys_held & pl->key_manual_aim) {
        pl->act = 5;
        PL_STEP_SIDE(pl) = 0;
        return 1;
    }
    return 0;
}

/* Fires the weapon in the left or the right hand when its button asks for it. Returns 1
 * when a shot was started. */
s32 Pl_fire_try(PL_WORK* pl, s32 movement) {
    typedef struct {
        u8 kind;
        u8 x1[11];
    } WeaponStat_80040B68;
    extern WeaponStat_80040B68 Weapon_stat_tbl[];
    s32 Pl_arm_fire_start(PL_WORK*, s16, s16, s16);
    s32 Shot_weapon_ready();
    u16 pad = pl->keys_held;
    s16 moving = movement;
    s32 right = Weapon_stat_tbl[pl->weapon_right_no].kind;
    s32 left = Weapon_stat_tbl[pl->weapon_left_no].kind;

    if (!((s8)pl->arm_flags & 0xC0)) {
        if (((s8)pl->fire_pending == 1
             && ((pad & pl->key_weapon_left) || (pl->fire_queue & 3) == 2)
             && (pl->fire_enable & 5) == 5
             && Pl_arm_fire_start(pl, 0, moving, left))
            || ((s8)pl->fire_pending == 2
                && ((pad & pl->key_weapon_right) || (pl->fire_queue & 3) == 1)
                && (pl->fire_enable & 3) == 3
                && Shot_weapon_ready()
                && Pl_arm_fire_start(pl, 2, moving, right))) {
            *(s16 *)&pl->arm_state = 1;
            pl->fire_pending = 0;
            pl->fire_queue = 0;
            return 1;
        }
        if (((pad & pl->key_weapon_left) || (pl->fire_queue & 3) == 2)
            && pl->weapon_data[pl->weapon_left_no].ammo > 0
            && (pl->fire_enable & 5) == 5) {
            pl->fire_queue = 0;
            return Pl_arm_fire_start(pl, 4, moving, left);
        }
        if (((pad & pl->key_weapon_right) || (pl->fire_queue & 3) == 1)
            && pl->weapon_data[pl->weapon_right_no].ammo > 0
            && (pl->fire_enable & 3) == 3
            && Shot_weapon_ready()) {
            pl->fire_queue = 0;
            return Pl_arm_fire_start(pl, 6, moving, right);
        }
    }
    pl->fire_queue = 0;
    return 0;
}

/* Starts arm state `arm` for a shot made while `movement` (see Pl_fire_try).
 * `fires_moving` 0 means the weapon cannot be used on the move: running stops and no
 * shot yet (1), or no shot in the air (2). Standing uses the next state (arm + 1). */
s32 Pl_arm_fire_start(PL_WORK* pl, s16 arm, s16 movement, s16 fires_moving) {
    /* three SEPARATE call sites are load-bearing: post-reload cross-jumping
       merges the identical `sll/sra/jal/li 1` tails, which keeps the s16 param
       in $a1 (case 0 does `addiu $a1,$a1,1` in place).  A single trailing
       `Pl_arm_state_set(pl, arm); return 1;` with `arm++; break;` in case 0 makes `arm`
       an assigned pseudo, costs an entry `move $v1,$a1`, and pushes
       `sw $ra,0x10($sp)` out of the first branch delay slot. */
    switch (movement) {
    case 0:
        Pl_arm_state_set(pl, arm + 1);
        return 1;
    case 1:
        if (fires_moving == 0) {
            pl->act = 0;
            PL_STEP_SIDE(pl) = 0;
            return 0;
        }
        Pl_arm_state_set(pl, arm);
        return 1;
    case 2:
        if (fires_moving == 0) {
            return 0;
        }
        Pl_arm_state_set(pl, arm);
        return 1;
    }
    return 1;
}

/* Puts the weapon arm in one of eight firing states: sets arm_flags.
 * States 4 to 7 also pick the arm animation by weapon and restart the second track. */
s32 Pl_arm_state_set(PL_WORK *pl, s16 arm) {
    extern s32 Pl_arm_left_anim_get();
    extern s32 Pl_arm_right_anim_get();

    switch (arm) {
    case 0:
        *(s8 *)&pl->arm_flags = -0x7A;
        return;
    case 1:
        *(s8 *)&pl->arm_flags = -0x7E;
        return;
    case 2:
        pl->arm_flags = 0x45;
        return;
    case 3:
        pl->arm_flags = 0x41;
        return;
    case 4:
        *(s8 *)&pl->arm_flags = -0x7A;
        pl->anim2_no = Pl_arm_left_anim_get(pl);
        break;
    case 5:
        *(s8 *)&pl->arm_flags = -0x7E;
        pl->anim2_no = Pl_arm_left_anim_get(pl);
        break;
    case 6:
        pl->arm_flags = 0x45;
        pl->anim2_no = Pl_arm_right_anim_get(pl);
        break;
    case 7:
        pl->arm_flags = 0x41;
        pl->anim2_no = Pl_arm_right_anim_get(pl);
        break;
    }
    *(u16 *)&pl->arm_state = 0;
    pl->anim2_prev = 0;
    pl->anim2_start = 0;
    if (!(pl->arm_flags & 4) && pl->anim_no == pl->anim_prev) {
        Pl_anim_request(pl, pl->anim2_no, 0, 1);
    }
}

extern u8 Pl_arm_pose_tbl[]; // weapon stride-12 stat table, level column

/* Whether the weapon arm allows a run to start: it is free, or its animation has passed
 * the frame the weapon's table gives (Pl_arm_pose_tbl). */
s32 Pl_arm_run_check(PL_WORK* pl) {
    s32 c = (s8)pl->arm_flags & 0xC0;

    if (c == 0) {
        goto ret1;
    }
    if (c == 0x40) {
        if ((u32)pl->anim2_start > Pl_arm_pose_tbl[pl->weapon_right_no * 12]) {
            return 1;
        }
    }
    if (c != 0x80) {
        return 0;
    }
    if ((u32)pl->anim2_start > Pl_arm_pose_tbl[pl->weapon_left_no * 12]) {
    ret1:
        return 1;
    }
    return 0;
}

extern u8 Weapon_stat_tbl[]; // weapon stride-12 stat table, +4 column

/* Whether a held weapon key belongs to a weapon that cannot be used on the move (stat
 * byte +4 is 0), so no movement may start. */
s32 Pl_trigger_halts_move(PL_WORK* pl) {
    u16 k = pl->keys_held;

    if (k & pl->key_weapon_right) {
        if (Weapon_stat_tbl[pl->weapon_right_no * 12] == 0) {
            goto ret1;
        }
    }
    if (!(k & pl->key_weapon_left)) {
        return 0;
    }
    if (Weapon_stat_tbl[pl->weapon_left_no * 12] == 0) {
    ret1:
        return 1;
    }
    return 0;
}

extern u8 Weapon_arm_move_tbl[]; // weapon stride-12 stat table, +5 column

/* Whether the busy weapon arm holds the player in place (stat byte +5 of its weapon is 0). */
s32 Pl_arm_halts_move(PL_WORK* pl) {
    s32 c = (s8)pl->arm_flags & 0xC0;

    if (c == 0x40) {
        if (Weapon_arm_move_tbl[pl->weapon_right_no * 12] == 0) {
            goto ret1;
        }
    }
    if (c != 0x80) {
        return 0;
    }
    if (Weapon_arm_move_tbl[pl->weapon_left_no * 12] == 0) {
    ret1:
        return 1;
    }
    return 0;
}

extern u8 Weapon_arm_turn_tbl[]; // weapon stride-12 stat table, +6 column

/* Whether the busy weapon arm stops the player turning (stat byte +6 of its weapon is 0). */
s32 Pl_arm_halts_turn(PL_WORK* pl) {
    s32 c = (s8)pl->arm_flags & 0xC0;

    if (c == 0x40) {
        if (Weapon_arm_turn_tbl[pl->weapon_right_no * 12] == 0) {
            goto ret1;
        }
    }
    if (c != 0x80) {
        return 0;
    }
    if (Weapon_arm_turn_tbl[pl->weapon_left_no * 12] == 0) {
    ret1:
        return 1;
    }
    return 0;
}

#include "stage_hit_vec.h"

/* While key_examine is held on the ground, finds the nearest object with
 * a box just ahead of the player and keeps it in examine_obj and its distance in examine_dist. Returns 1
 * when one is near enough (under 0xD0). Not while the weapon arm is busy or the camera moves. */
s32 Pl_examine_check(PL_WORK* pl) {
    typedef struct { u8 b[0x3C0]; } Actor3C0_800411DC;
    typedef struct { u8 b[0x5A4]; } Actor5A4_800411DC;
    typedef struct { u8 b[0x10C]; } Actor10C_800411DC;
    typedef struct { u8 b[0x50]; } Part_800411DC;
    extern Actor3C0_800411DC Actor_pool[];
    extern Actor5A4_800411DC Big_actor_pool[];
    extern Actor10C_800411DC Shot_pool[];
    extern Part_800411DC Small_obj_pool[];
    s32 Pl_front_box_check(PL_WORK*, s16*, HitShortVec*, s16*);
    s32 Camera_in_move(void);
    s32 rsin();
    s32 rcos();
    s16 pos[4];
    HitShortVec rot;
    s32 i;
    Part_800411DC* part;
    u8* object;
    u32 nearest;
    u32 distance;
    u16 pad;
    u8* found = 0;

#define SOLID ((OBJ_WORK*)object)
    if (Camera_in_move()) {
        return 0;
    }
    if ((s8)pl->arm_flags & 0xC0) {
        return 0;
    }
    if ((s8)pl->fire_pending != 0) {
        return 0;
    }
    pad = pl->keys_held;
    rot.vx = rot.vy = rot.vz = 0;
    nearest = 0x7FFF;
    *(s16*)0x1F800100 = rsin(pl->heading);
    *(s16*)0x1F800102 = rcos(pl->heading);
    if ((pad & pl->key_examine) && pl->airborne == 0) {
        for (object = (u8*)Actor_pool, i = 0; i < 0x10; i++, object += 0x3C0) {
            if ((SOLID->flags & 3) == 3 && SOLID->examine_box != 0) {
                distance = Pl_front_box_check(pl, &SOLID->x, &SOLID->pitch, SOLID->examine_box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        for (object = (u8*)Big_actor_pool, i = 0; i < 4; i++, object += 0x5A4) {
            if ((SOLID->flags & 3) == 3 && SOLID->examine_box != 0) {
                distance = Pl_front_box_check(pl, &SOLID->x, &SOLID->pitch, SOLID->examine_box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        for (object = (u8*)Shot_pool, i = 0; i < 0x20; i++, object += 0x10C) {
            if ((SOLID->flags & 3) == 3 && SOLID->kind < 0x80 && SOLID->examine_box != 0) {
                distance = Pl_front_box_check(pl, &SOLID->x, &SOLID->pitch, SOLID->examine_box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        for (part = Small_obj_pool, i = 0, object = (u8*)part; i < 0x20; i++, object += 0x50, part++) {
            u8 flags = part->b[0];

            if ((flags & 3) == 3 && SOLID->examine_box != 0) {
                if (flags & 4) {
                    pos[0] = ((SMALL_OBJ_WORK *)object)->x;
                    pos[1] = ((SMALL_OBJ_WORK *)object)->y;
                    pos[2] = ((SMALL_OBJ_WORK *)object)->z;
                } else { /* a flat one has its place where effects have it */
                    pos[0] = ((EFFECT_WORK *)object)->x;
                    pos[1] = ((EFFECT_WORK *)object)->y;
                    pos[2] = ((EFFECT_WORK *)object)->z;
                }
                distance = Pl_front_box_check(pl, pos, &rot, SOLID->examine_box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        if (nearest < 0xD0) {
            pl->examine_dist = nearest;
            pl->examine_obj = found;
            return 1;
        }
    }
    pl->examine_obj = 0;
    return 0;
#undef SOLID
}

#include "stage_hit_vec.h"

void RotMatrixYXZ(HitShortVec*, HitMatrix*);
void Vec_rotate_about(HitMatrix*, HitLongVec*, HitLongVec*);
s32 Vec_distance_xz(u8*, HitShortVec*);

/* Tests whether an object's box, turned by the object's angles, lies just ahead of the
 * player, at three probe points further and further out. Returns the ground distance to
 * the box's centre, or 0. Needs the player's sine and cosine at 0x1F800100. */
s32 Pl_front_box_check(PL_WORK* pl, s16* pos, HitShortVec* rot, s16* box) {
    HitShortVec v;
    HitShortVec u;
    HitLongVec a;
    HitLongVec b;
    HitMatrix m;
    s32 x0, x1, z0, z1, mid;
    s32 i;
    s32 r;
    s32 d;

    b.vx = pos[0] << 16;
    a.vx = b.vx + ((box[0] + box[1]) << 15);
    b.vz = pos[2] << 16;
    a.vz = b.vz + ((box[2] + box[3]) << 15);
    a.vy = b.vy = pos[1] << 16;
    mid = (box[0] + box[1]) / 2;
    x0 = box[0] - mid;
    x1 = box[1] - mid;
    mid = (box[2] + box[3]) / 2;
    z0 = box[2] - mid;
    z1 = box[3] - mid;
    RotMatrixYXZ(rot, &m);
    Vec_rotate_about(&m, &a, &b);
    for (i = 0, r = 12, d = 0x50; i < 3; r += 12, i++, d += 0x30) {

        v.vx = pl->x - (*(s16*)0x1F800100 * d) / 4096;
        v.vz = pl->z - (*(s16*)0x1F800102 * d) / 4096;
        v.vy = pl->y;
        u.vx = a.vx >> 16;
        u.vy = a.vy >> 16;
        u.vz = a.vz >> 16;
        if (u.vx >= v.vx - r - x1 && v.vx + r - x0 >= u.vx
            && u.vz >= v.vz - r - z1 && v.vz + r - z0 >= u.vz
            && u.vy >= v.vy - box[5] && v.vy - box[4] >= u.vy) {
            return Vec_distance_xz(&pl->x, &u);
        }
    }
    return 0;
}

/* Applies the hit recorded for the player (hit_word): damage cut by armor quarters,
 * the side it came from, then the reaction. Life and the knock-down total (stagger) only change
 * while the life shield is down or broken (Pl_shield_drop_try, Pl_shield_broken_check); otherwise the hit
 * only drops the shield. Bit 0x1000000 drops the shield first, bit 0x40000000 breaks it.
 * A total over (knockdown_resist + 1) * 16 knocks down, anything
 * less is left to Pl_hurt_action_set. Life stops at 0 once, which breaks the shield; a hit after
 * that makes it negative, which is death. Without a hit the total falls by 4 a frame, except in
 * the flinch and the knock-down. Does nothing during a scene. */
void Pl_hit_apply(PL_WORK* pl) {
    s32 Vec_heading(s16*, s16*);
    s32 ratan2();
    s32 Pl_shield_drop_try(s32);
    s32 Pl_shield_broken_check(void);
    void Pl_shield_break(void);
    s32 Pl_hurt_action_set(PL_WORK*, s32);
    s32 hit;
    s32 yaw;
    s32 damage;
    s32 angle;
    s32 turn;
    s16* from;

    if (Scene_work.active != 0) {
        return;
    }
    hit = pl->hit_word;
    from = &pl->hit_from_x;
    damage = hit & 0xFFFFFF;
    if (damage != 0 || (hit & 0x1000000)) {
        /* Written as a local because the plain constant lets the compiler join
           the two tests of damage earlier than the original did. */
        s32 least = 1;

        if (damage != 0) {
            damage -= (damage * pl->armor) >> 2;
            if (damage == 0) {
                damage = least;
            }
        }
        if ((s8)pl->hurt_side <= 0) {
            if ((s8)pl->hurt_side == 0) {
                if (from[3] != 0) {
                    angle = Vec_heading(from, &pl->x);
                } else {
                    angle = ratan2(from[0], from[2]) + 0x800;
                }
                pl->hurt_side = ((u32)((angle - pl->heading + (s16)pl->yaw_offset + 0x200) & 0xFFF) >> 10) + 1;
            } else if ((pl->hurt_side & 0x7F) == 1) {
                pl->yaw_offset += 0x800;
            }
            switch (pl->hurt_side & 0x7F) {
            case 2:
                pl->move_dir = (pl->move_dir + 1) & 3;
                pl->yaw_offset += 0x400;
                break;
            case 4:
                pl->move_dir = (pl->move_dir - 1) & 3;
                pl->yaw_offset -= 0x400;
                break;
            }
        }
        pl->arm_flags = 0;
        pl->fire_pending = 0;
        if (hit & 0x1000000) {
            Pl_shield_drop_try(damage);
        }
        if (hit & 0x40000000) {
            Pl_shield_break();
        }
        if (Pl_shield_drop_try(0) || Pl_shield_broken_check()) {
            if (pl->life > 0) {
                pl->life -= damage;
                if (pl->life <= 0) {
                    pl->life = 0;
                    Pl_shield_break();
                }
            } else {
                pl->life -= damage;
            }
            pl->stagger += damage;
            if (pl->stagger > (pl->knockdown_resist + 1) << 4) {
                pl->act = 0xC;
                pl->step = 1;
            } else {
                Pl_hurt_action_set(pl, hit);
            }
        } else {
            if (pl->life > 0) {
                Pl_shield_drop_try(damage);
            } else {
                Pl_shield_break();
            }
            Pl_hurt_action_set(pl, hit);
        }
        turn = rand() & 0x100;
        yaw = (u16)pl->heading - 0x80;
        pl->heading = yaw + turn;
        if ((pl->hurt_side & 0x7F) == 1) {
            pl->side = 1;
        } else {
            pl->side = 0;
        }
    } else {
        if (pl->act != 0xB && pl->act != 0xC) {
            pl->stagger -= 4;
            if (pl->stagger < 0) {
                pl->stagger = 0;
            }
        }
    }
}

/* Picks the reaction to a hit and sets it as the action: knock-down (0xC) when airborne,
 * out of life (0 or less) or the hit word has a bit of 0x41000000, else flinch (0xB). A
 * flinch still in its first two steps is left to run. */
s32 Pl_hurt_action_set(PL_WORK* pl, s32 hit) {
    s32 action;
    if (pl->airborne != 0) action = 0xC;
    else if (hit & 0x41000000) action = 0xC;
    else if (pl->life <= 0) action = 0xC;
    else if (pl->act == 0xB && pl->step < 2) return 0xB; /* action assigned only after the compares — keeps action dead there so it lands in $v0 */
    else action = 0xB;
    pl->act = action;
    pl->step = 0;
    return action;
}

/* Mode 2 of a player, dead: no longer acts, but is still tested against the map, and the
 * first time sets game routine 9, the game over. */
void Pl_mode_dead(PL_WORK* pl) {
    /* align-1 struct copies -> lwl/lwr + swl/swr. Statement ORDER in the
       4-pair block below is load-bearing: cc1 rotates the block (source
       stmt 3 is emitted first), so the target's emitted 0x74/0xAC/0x6E/0x76
       order requires the source order 0xAC, 0x6E, 0x74, 0x76. All 24
       permutations were tried; only this one reproduces the register
       sequence $a0,$v0,$v1,$a1 against the right offsets. */
    *(PL_BLK8 *)&pl->prev_pitch = *(PL_BLK8 *)&pl->pitch;
    pl->anim_prev = pl->anim_no;
    pl->life_before = pl->life;
    pl->was_airborne = pl->airborne;
    pl->was_ridden = pl->ridden;
    Obj_map_collide(pl);
    /* 0x14 block is align 1 (lwl/lwr), the 0x1C block is align 4 (lw/sw);
       two separate copies, both +0x18 -- Obj_map_collide takes pl+0x14 and
       pl+0x2C as a current/backup pair. */
    *(PL_BLK8 *)&pl->prev_x = *(PL_BLK8 *)&pl->x;
    *(PL_BLK16 *)&pl->prev_x_fixed = *(PL_BLK16 *)&pl->x_fixed;
    if (pl->act == 0) {
        Game_work.routine_0 = 9;
        Game_work.step = 0;
        pl->act++;
    }
}

void Obj_mover_add(PL_WORK*);

/* Mode 3 of a player, scripted: saves the pose once, then each frame puts the player at
 * the saved position and angle, which stage code moves, and plays the animation written at
 * script_anim (0xFF for none). Stage code and the door code (Sce_exit_scene_walk) set this mode. Here
 * `act` is the step: set to 1 it keeps the saved pose as it is, set to 3 it returns to
 * mode 1. */
void Pl_mode_scripted(PL_WORK* pl) {
    switch (pl->act) {
    case 0:
        *(PadShortVec *)&pl->saved_x = *(PadShortVec *)&pl->x;
        *(PadLongVec *)&pl->saved_x_fixed = *(PadLongVec *)&pl->x_fixed;
        *(PadShortVec *)&pl->saved_pitch = *(PadShortVec *)&pl->pitch;
        pl->script_anim = 0xFF;
    case 1:
        Pl00_shot_enable_off(pl);
        pl->control = 0x40;
        pl->act = 2;
    case 2:
        *(PadShortVec *)&pl->prev_x = *(PadShortVec *)&pl->x;
        *(PadLongVec *)&pl->prev_x_fixed = *(PadLongVec *)&pl->x_fixed;
        *(PadShortVec *)&pl->prev_pitch = *(PadShortVec *)&pl->pitch;
        pl->anim_prev = pl->anim_no;
        *(PadShortVec *)&pl->x = *(PadShortVec *)&pl->saved_x;
        *(PadLongVec *)&pl->x_fixed = *(PadLongVec *)&pl->saved_x_fixed;
        *(PadShortVec *)&pl->pitch = *(PadShortVec *)&pl->saved_pitch;
        pl->control &= 0xF7;
        {
            u8 next = pl->script_anim;
            u8 now;

            if (next != 0xFF) {
                now = pl->anim_no;
                if (now != next) {
                    Pl_anim_request(pl, next, 0, 1);
                    pl->script_anim = 0xFF;
                } else if (pl->anim_end == -1) {
                    Pl_anim_request(pl, now, 0, 1);
                    pl->script_anim = 0xFF;
                }
            }
        }
        if (pl->anim_marks & 0x80) {
            Sound_call(0x90, 0, 0);
        }
        break;
    case 3:
        Pl00_shot_enable_on(pl);
        *(s32 *)&pl->mode = 1;
        pl->control = 8;
        break;
    }
    Obj_mover_add(pl);
}

/* Asks for animation `anim` on the main track, from step `start`; Pl_update starts it
   after the action has run. Without `restart`, does nothing if it was already playing
   last frame. Changing between animations 1 and 0xC carries the cycle's phase over.

   K&R definition: the narrow declared types are load-bearing -- `u8 restart` gives the
   in-place entry `andi $a3,$a3,0xff`, `s32 anim` + explicit (u8) casts give the two
   separate use-site `andi ..,$a1,0xff`, and `s16 start` (HImode) is what turns the
   final `start >>= 1` into `sll 16 / sra 17`.  Promoted K&R types are int/int/int, so
   the ANSI prototype at player.c:9 stays byte-for-byte untouched (callers unaffected).
   No value is returned: every caller ignores it and the original never writes $v0. */
s32 Pl_anim_request(pl, anim, start, restart)
PL_WORK *pl;
s32 anim;
s16 start;
u8 restart;
{
    if (restart != 0) {
        pl->anim_prev = 0xFF;
    } else if ((u8)anim == pl->anim_prev) {
        return;
    }
    /* case 0xC first: its body must fall through from the 2-leg beq dispatch */
    switch ((u8)anim) {
    case 0xC:
        if (pl->anim_prev == 1) {
            start = pl->anim_start * 2 + 4;
            if (start >= 0x20) {
                start -= 0x20;
            }
        }
        break;
    case 1:
        if (pl->anim_prev == 0xC) {
            start = pl->anim_start - 4;
            if (start < 0) {
                start += 0x20;
            }
            start >>= 1;
        }
        break;
    }
    pl->anim_no = anim;
    pl->anim_start = start;
}

void Obj_move_by_heading(PL_WORK *, s16, s16, s16);

/* Moves the player by forward, up and side amounts relative to the way the body faces,
 * which is the heading less yaw_offset: Obj_move_by_heading with that offset. */
void Pl_move_by_heading(PL_WORK *pl, s16 x, s16 y, s16 z) {
    pl->heading -= pl->yaw_offset;
    Obj_move_by_heading(pl, x, y, z);
    pl->heading += pl->yaw_offset;
}

/* Ramps pitch_speed by `accel` up to `limit`, upward while `up_key` is held and
 * downward otherwise, and adds it to the pitch (aim_pitch), kept within -0x200..0x200. */
void Pl_aim_pitch_ramp(PL_WORK*, s32, s32, s32);

/* Aim mode's manual pitch: while the forward or back key is held, steps
 * aim_pitch; Game_work.aim_pitch_flip picks which of the two raises it. No key stops the motion. */
void Pl_aim_pitch_keys(PL_WORK* pl, s32 accel, s32 limit) {
    u16 forward = pl->key_forward;
    u16 back = pl->key_back;

    if (pl->keys_held & (forward | back)) {
        Pl_aim_pitch_ramp(pl, accel, limit, Game_work.aim_pitch_flip ? back : forward);
    } else {
        pl->pitch_speed = 0;
    }
}

/* Sibling of Pl_turn_ramp (same file, already matched) - identical skeleton on
   pitch_speed/aim_pitch instead of turn_speed/heading, no return value, and a +-0x200 clamp instead of
   the & 0xFFF wrap.
   The two HImode locals are load-bearing (LESSONS 2026-07-11): `v` buys the
   otherwise unexplained `addiu $sp,-0x10` frame plus the `lh` + `move $v1,$v0`
   copy in each arm, and `w` is what turns the post-store re-read of aim_pitch into
   `sll 16 / sra 16` on the value still in $v0 rather than a reload.
   `w = -0x200; pl->aim_pitch = w;` (NOT `pl->aim_pitch = -0x200;`) is required: assigning
   the constant straight to the u16 member folds it to 0xFE00 and emits
   `ori $v0,$zero,0xFE00`; routing it through the s16 local keeps it signed and
   gives the original's `addiu $v0,$zero,-0x200`.
   `-limit` written inline at both use sites keeps the `negu` AFTER the sll/sra. */
void Pl_aim_pitch_ramp(PL_WORK *pl, s32 accel, s32 limit, s32 up_key) {
    s16 v;
    s16 w;

    if (pl->keys_held & up_key) {
        v = pl->pitch_speed;
        if (v < 0) {
            pl->pitch_speed = 0;
        } else {
            v += accel;
            pl->pitch_speed = v;
            if (v > limit) {
                pl->pitch_speed = limit;
            }
        }
        w = pl->aim_pitch + pl->pitch_speed;
        pl->aim_pitch = w;
        if (w > 0x200) {
            pl->aim_pitch = 0x200;
        }
    } else {
        v = pl->pitch_speed;
        if (v > 0) {
            pl->pitch_speed = 0;
        } else {
            v -= accel;
            pl->pitch_speed = v;
            if (v < -limit) {
                pl->pitch_speed = -limit;
            }
        }
        w = pl->aim_pitch + pl->pitch_speed;
        pl->aim_pitch = w;
        if (w < -0x200) {
            w = -0x200;
            pl->aim_pitch = w;
        }
    }
}

s32 Pl_turn_keys_value(PL_WORK* pl, s32 a1, s32 a2) __asm__("Pl_turn_keys");

/* Turns the player with the two turn keys: while exactly one is held, ramps the turn speed
 * (see Pl_turn_ramp) and returns 1 or 2; otherwise stops turning and returns 0.
 * Declared through an __asm__ label because other callers here use a void prototype. */
s32 Pl_turn_keys_value(PL_WORK* pl, s32 accel, s32 limit) {
    s32 keys = pl->key_turn_left;
    s32 positive = pl->key_turn_right;
    s32 ret = 0;
    s32 held;

    keys |= positive;
    held = pl->keys_held & keys;
    if (held && held != keys) {
        ret = Pl_turn_ramp(pl, accel, limit, positive);
    } else {
        pl->turn_speed = 0;
    }
    return ret;
}

/* Aim mode's turn: like Pl_turn_keys but the side keys turn too. A non-zero `animate`
   asks for the turning (0xD) or standing (0) animation.

   `pl->turn_speed = k >> 16` IS A WRITE OF ZERO -- k is u16, so the promoted shift is
   identically 0 and cc1's combine pass folds it to `sh $zero,0xB4($s0)`.  The
   spelling is load-bearing: at life_analysis time the read of k sits AFTER the
   Pl_turn_ramp call, so the keys_held pseudo gets calls_crossed=1 and is forced
   into a callee-saved reg ($s1).  That is what leaves $a1/$a2 free to carry
   accel/limit straight through to Pl_turn_ramp.  Written `pl->turn_speed = 0;` the pseudo
   is block-local, grabs $a1, and cc1 spills the accel param into $t0: +1 insn,
   one fewer saved register, frame 0x20 instead of 0x28. */
s32 Pl_aim_turn_keys(PL_WORK *pl, s32 accel, s32 limit, s32 animate) {
    u16 k = pl->keys_held;
    s32 ret = 0;

    if (!(k & (pl->key_turn_right | pl->key_run_right)) != !(k & (pl->key_turn_left | pl->key_run_left))) {
        ret = Pl_turn_ramp(pl, accel, limit, pl->key_turn_right | pl->key_run_right);
        if (animate != 0) {
            Pl_anim_request(pl, 0xD, 0, 0);
        }
    } else {
        if (animate != 0) {
            Pl_anim_request(pl, 0, 0, 0);
        }
        pl->turn_speed = k >> 16;
    }
    return ret;
}

/* Ramps turn_speed by `accel` up to `limit`, positive while `key` is held and
   negative otherwise, and turns the heading by it. Returns 1 or 2 for the direction.

   The two per-arm `s16 v` HImode locals are load-bearing: they buy the otherwise
   unexplained `addiu $sp,-0x10` frame and the `lh` + `move $v1,$v0` copy in each
   arm (LESSONS 2026-07-11).  `ret` accumulated in a local (not direct returns)
   is what produces the trailing `move $v0,$a3`.  `-limit` written inline at both
   use sites (not hoisted to `limit = -limit;`) keeps the `negu` AFTER the sll/sra. */
s32 Pl_turn_ramp(PL_WORK *pl, s32 accel, s32 limit, s32 key) {
    s32 ret;

    if (pl->keys_held & key) {
        s16 v = pl->turn_speed;
        ret = 1;
        if (v < 0) {
            pl->turn_speed = 0;
        } else {
            v += accel;
            pl->turn_speed = v;
            if (v > limit) {
                pl->turn_speed = limit;
            }
            pl->turn_accel = accel;
        }
    } else {
        s16 v = pl->turn_speed;
        ret = 2;
        if (v > 0) {
            pl->turn_speed = 0;
        } else {
            v -= accel;
            pl->turn_speed = v;
            if (v < -limit) {
                pl->turn_speed = -limit;
            }
            pl->turn_accel = -accel;
        }
    }
    pl->heading = (pl->heading + pl->turn_speed) & 0xFFF;
    return ret;
}

/* If the player is still alive (life 0 or more), makes the player immune to hits (sets
 * invincible) and returns 1. Boss code calls it when the boss's life runs out, and lets the
 * boss die only if it returns 1; else the boss keeps 1 life. Other stage code calls it
 * before starting a scene. Pl_control_return lifts the immunity. */
s32 Pl_invincible_on(void) {
    if (Player_work.life >= 0) {
        Player_work.invincible = 1;
        return 1;
    }
    return 0;
}
