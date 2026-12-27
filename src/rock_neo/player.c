#include "common.h"
#include "rock_neo/player_work.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player.h"
#include "rock_neo/game.h"
#include "rock_neo/scene.h"
#include "rock_neo/sound.h"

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
   Io_buf. Bit 0x80 of Game_work.x82 leaves the player switched off. */
void Pl_work_init(PL_WORK* pl, s32 restore) {
    u8* save;

    Player_live_bits = 0x80000000;
    save = Io_buf;
    if (*(s8*)&Game_work.x82 & 0x80) {
        ((u8*)pl)[0] = 0;
        ((u8*)pl)[6] = 0;
    } else {
        ((u8*)pl)[0] = 3;
        ((u8*)pl)[6] = 3;
        *(u16*)((u8*)pl + 2) = 0;
        *(u16*)((u8*)pl + 4) = 0;
        *(s32*)((u8*)pl + 0xC) = 0;
        *(s32*)((u8*)pl + 8) = 0;
    }
    *(u8**)((u8*)pl + 0x78) = Pl_body_box;
    pl->xBD = 0;
    pl->x75 = 0;
    pl->x74 = 0;
    ((u8*)pl)[0x77] = 0;
    ((u8*)pl)[0x76] = 0;
    *(s32*)((u8*)pl + 0x184) = 0;
    pl->x110 = 0;
    pl->x111 = 0;
    pl->x449 = 0;
    if (pl == &Player_work) {
        Player_work.x0[2] = 0;
    } else {
        pl->x0[2] = 1;
    }
    Pl_pad_layout_set(pl, Game_work.x54[0]);
    if (restore == 0) {
        pl->life = *(u16*)((u8*)pl + 0xB0) = 0x50;
        ((u8*)pl)[0x16A] = 0;
        pl->x16B = 0;
        ((u8*)pl)[0x16C] = 0;
        pl->weapon_right_no = 0;
        ((u8*)pl)[0x172] = 0;
        pl->x171 = 0;
        ((u8*)pl)[0x173] = 1;
        ((u8*)pl)[0x44C] = 0;
        ((u8*)pl)[0x44E] = 0;
        *(s32*)((u8*)pl + 0x450) = 0;
        func_800177CC((u8*)pl + 0x454, (u8*)pl + 0x458);
        func_800177CC((u8*)pl + 0x474, (u8*)pl + 0x4B0);
        Weapon_slots_reset(pl);
    } else {
        pl->life = *(u16*)((u8*)pl + 0xB0) = *(u16*)(save + 0x1CE);
        ((u8*)pl)[0x16A] = save[0x1D4];
        pl->x16B = save[0x1D5];
        ((u8*)pl)[0x16C] = save[0x1D6];
        pl->weapon_right_no = save[0x1D8];
        pl->x171 = save[0x1D9];
        ((u8*)pl)[0x172] = save[0x1DA];
        ((u8*)pl)[0x173] = save[0x1DB];
        ((u8*)pl)[0x44C] = save[0x1DC];
        ((u8*)pl)[0x44E] = save[0x1DE];
        ((u8*)pl)[0x44F] = save[0x1DF];
        *(s32*)((u8*)pl + 0x450) = *(s32*)(save + 0x208);
        func_800176DC(save + 0x20C, (u8*)pl + 0x454, 1);
        func_800176DC(save + 0x1C80, (u8*)pl + 0x474, 4);
        func_800176DC(save + 0x22C, (u8*)pl + 0x4F4, 8);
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
   Pl_update. Bits of 0xBD choose the input: 0x40 none, 0x20 another source
   (not the pad's usual one). With 0x20 or 0x40 set, 0x10 puts the saved
   position back once. */
void Pl_update_all(void) {
    u8 flags;

    if ((s8)Player_work.x0[0] & Player_work.x0[6] & 1) {
        flags = Player_work.xBD;
        if (!(flags & 0x40)) {
            if (!(flags & 0x20)) {
                Player_work.x11C = Pad_held;
                Player_work.x11E = Pad_pressed;
                ((PLAYER_WORK *)&Player_work)->keys_released = Pad_released;
                *(u16*)((u8*)&Player_work + 0x122) = Pad_double_tapped;
            } else {
                Player_work.x11C = Pad_script_held;
                Player_work.x11E = Pad_script_pressed;
                (*(u16 *)&((PLAYER_WORK *)&Player_work)->keys_released) = Pad_script_released;
                *(u16*)((u8*)&Player_work + 0x122) = Pad_script_double_tapped;
            if (flags & 0x10) {
                *(PadShortVec*)((u8*)&Player_work + 0x14) = *(PadShortVec*)((u8*)&Player_work + 0x438);
                *(PadLongVec*)((u8*)&Player_work + 0x1C) = *(PadLongVec*)((u8*)&Player_work + 0x428);
                *(PadShortVec*)((u8*)&Player_work + 0x54) = *(PadShortVec*)((u8*)&Player_work + 0x440);
                Player_work.xBD &= 0xEF;
            }
            }
        } else {
            *(s32*)((u8*)&Player_work + 0x11C) = 0;
            *(s32*)((u8*)&Player_work + 0x120) = 0;
            if (flags & 0x10) {
                *(PadShortVec*)((u8*)&Player_work + 0x14) = *(PadShortVec*)((u8*)&Player_work + 0x438);
                *(PadLongVec*)((u8*)&Player_work + 0x1C) = *(PadLongVec*)((u8*)&Player_work + 0x428);
                *(PadShortVec*)((u8*)&Player_work + 0x54) = *(PadShortVec*)((u8*)&Player_work + 0x440);
                Player_work.xBD &= 0xEF;
            }
        }
        Pl_update(&Player_work);
    }
    if ((s8)Player_work2.x0[0] & Player_work2.x0[6] & 1) {
        if (!(Player_work2.xBD & 0x40)) {
            Player_work2.x11C = Pad_player2_held;
            Player_work2.x11E = Pad_player2_pressed;
            *(u16*)((u8*)&Player_work2 + 0x120) = Pad_player2_released;
            *(u16*)((u8*)&Player_work2 + 0x122) = Pad_player2_double_tapped;
        } else {
            *(s32*)((u8*)&Player_work2 + 0x11C) = 0;
            *(s32*)((u8*)&Player_work2 + 0x120) = 0;
        }
        Pl_update(&Player_work2);
    }
}

void Pl_finish(PL_WORK*);
void Hit_sphere_add(u8*, s32, s32, s32, s32, u8*, s32, s32, s32);

/* Once a frame, for each active player: runs Pl_finish, then adds the
   player's hit sphere unless hits are switched off (0x449 not zero) or the
   player cannot be hit for the moment (0x110 not zero). */
void Pl_finish_all(void) {
    PL_WORK* pl;

    pl = &Player_work;
    if ((s8)pl->x0[0] & Player_work.x0[6] & 1) {
        Pl_finish(pl);
        if ((s8)Player_work.x449 == 0 && Player_work.x110 == 0) {
            Hit_sphere_add((u8*)pl + 0x3E8, 0x20, 0, 0, Player_work.x0[1], (u8*)pl + 0x188,
                          0x2000000, 0x800000, 0);
        }
    }
    pl = &Player_work2;
    if ((s8)pl->x0[0] & Player_work2.x0[6] & 1) {
        Pl_finish(pl);
        if ((s8)Player_work2.x449 == 0 && Player_work2.x110 == 0) {
            Hit_sphere_add((u8*)pl + 0x3E8, 0x20, 0, 0x2000, Player_work2.x0[1], (u8*)pl + 0x188,
                          0x2000000, 0x800000, 0);
        }
    }
}

/* One frame of a player: runs the function for the mode at 0x8 (start, play,
   dead, scripted), then sets or steps both animation tracks. The second track
   copies the first while the arms are not in use (Pl_arm_busy_check). */
void Pl_update(PL_WORK* pl) {
    Pl_mode_tbl[((u8*)pl)[0x8]]();
    if (Pl_arm_busy_check(pl) == 0) {
        ((u8*)pl)[0x104] = ((u8*)pl)[0xAC];
        ((u8*)pl)[0x100] = ((u8*)pl)[0xA4];
    }
    if (((u8*)pl)[0x104] != ((u8*)pl)[0x105]) {
        Pl_anim2_set(pl, ((u8*)pl)[0x174] & 3, ((u8*)pl)[0x104],
                      ((u8*)pl)[0x100]);
        ((u8*)pl)[0x105] = ((u8*)pl)[0x104];
    } else {
        Pl_anim2_step(pl, ((u8*)pl)[0x174] & 3);
    }
    if (((u8*)pl)[0xAC] != ((u8*)pl)[0xAD]) {
        Pl_anim_set(pl, ((u8*)pl)[0xAC], ((u8*)pl)[0xA4]);
    } else {
        Pl_anim_step(pl);
    }
}

typedef struct { s16 x, y, z, pad; } PlayerShortVec_8003C4EC;
typedef struct { s32 x, y, z, pad; } PlayerLongVec_8003C4EC;
typedef struct {
    u8 flags;                /* 0x00 */
    u8 pad01[5];
    u8 visible;              /* 0x06 */
    u8 pad07;
    u8 mode;                 /* 0x08 */
    u8 routine;              /* 0x09 */
    u8 step;                 /* 0x0A */
    u8 kind;                 /* 0x0B */
    u8 pad0C[8];
    PlayerShortVec_8003C4EC pos;   /* 0x14 */
    PlayerLongVec_8003C4EC fixed;  /* 0x1C */
    PlayerShortVec_8003C4EC oldPos;  /* 0x2C */
    PlayerLongVec_8003C4EC oldFixed; /* 0x34 */
    s16 speedX, speedY, speedZ;  /* 0x44 */
    u8 pad4A[4];
    s16 accelY;              /* 0x4E */
    u8 pad50[4];
    PlayerShortVec_8003C4EC rot;   /* 0x54 */
    PlayerShortVec_8003C4EC oldRot; /* 0x5C */
    u8 pad64[0xA];
    u16 life;                /* 0x6E */
    u8 pad70;
    u8 hurt;                 /* 0x71 */
    u8 pad72[2];
    s8 airborne;             /* 0x74 */
    s8 wasAirborne;          /* 0x75 */
    s8 ridden;               /* 0x76 */
    s8 wasRidden;            /* 0x77 */
    s16* size;               /* 0x78 */
    u16 ground;              /* 0x7C */
    u8 pad7E[0x2E];
    u8 action;               /* 0xAC */
    u8 oldAction;            /* 0xAD */
    u8 padAE[4];
    u16 oldLife;             /* 0xB2 */
    u8 padB4[9];
    s8 status;               /* 0xBD */
    u8 padBE[2];
    void* carrier;           /* 0xC0 */
    u8 padC4[0x44];
    s16 turn;                /* 0x108 */
    u8 pad10A[6];
    s8 blink;                /* 0x110 */
    s8 blinkTime;            /* 0x111 */
    u8 pad112[0x56];
    s8 tiltX, tiltY;         /* 0x168 */
    u8 pad16A[0xA];
    s8 weapon;               /* 0x174 */
    u8 pad175[0x13];
    s32 effect;              /* 0x188 */
    u8 pad18C[0x2BD];
    s8 hidden;               /* 0x449 */
} Player_8003C4EC;
#define w ((Player_8003C4EC*)pl)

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

    if (w->airborne == 1 && (w->ground & 0x2000) && (w->routine == 7 || w->routine == 8) &&
        w->step < 4) {
        Pl_anim_request(pl, 0x15, 0, 1);
        w->step = 4;
        w->speedY = 0;
        w->accelY = 0;
    }
    if ((w->mode == 1 || w->mode == 2) && w->ridden != 0) {
        Obj_carry(w, w->carrier);
    }
    if (w->mode == 3 && w->ridden != 0) {
        Pl_place_carry(w, w->carrier);
    }
    if (Sce_flag_test(0x200) == 0) {
        Map_trigger_run(w);
    }
    if ((w->mode == 1 || w->mode == 2) && w->airborne == 0 && w->ridden == 0) {
        if (w->pos.y < (floor = Obj_ground_height_get(w) - w->size[5]) - 0x20) {
            if (w->wasAirborne == 0) {
                if (w->routine == 0xE) {
                    Camera_aim_off();
                    w->turn = 0;
                }
                if (w->routine == 3 && w->step < 5) {
                    Sound_call(0x8E, 0, 0);
                    Sound_call(0x8F, 0, 0);
                }
                w->routine = 7;
                *(u16*)&w->step = 4;
                w->speedY = 0;
                w->tiltX = 0;
                w->tiltY = 0;
                w->blink = 1;
                w->blinkTime = 0;
            }
            w->airborne = 1;
        } else if (w->pos.y < floor) {
            w->pos.y = floor;
            w->fixed.y = floor << 16;
        }
    }
    if (((s32 (*)(PL_WORK*))Obj_map_collide)(pl) < 0) {
        w->speedZ = 0;
        w->speedX = 0;
        w->pos.x = w->oldPos.x;
        w->pos.z = w->oldPos.z;
        w->fixed.x = w->oldFixed.x;
        w->fixed.z = w->oldFixed.z;
        if (w->airborne != 0) {
            w->airborne = 0;
            w->speedY = 0;
            w->pos.y = w->oldPos.y;
            w->fixed.y = w->oldFixed.y;
        }
    }
    Pl_face_set(w, w->tiltX, w->tiltY);
    Pl_pose_unpack(w);
    Pl_model_build(w);
    if (w->flags & 2) {
        Model_Shadow_Trans(w, 0x32, 0x2AB, 0);
    }
}
#undef w

/* Mode 0 of a player: clears speed, hit, animation and arm state, sets the
   mode to 1 and starts the standing animation.
   Every offset falls inside PL_WORK pad arrays, hence the byte offsets. */
void Pl_mode_start(PL_WORK* pl) {
    *(s32*)((u8*)pl + 0x8) = 1;
    *(s16*)((u8*)pl + 0x6C) = 60;
    *(s16*)((u8*)pl + 0x44) = 0;
    *(s16*)((u8*)pl + 0x46) = 0;
    *(s16*)((u8*)pl + 0x48) = 0;
    *(s16*)((u8*)pl + 0x114) = 0;
    *(s16*)((u8*)pl + 0x116) = 0;
    *(s16*)((u8*)pl + 0x118) = 0;
    *((u8*)pl + 0x112) = 0;
    *((u8*)pl + 0x113) = 0;
    *((u8*)pl + 0x110) = 0;
    *((u8*)pl + 0x71) = 0;
    *((u8*)pl + 0x73) = 0;
    *(s32*)((u8*)pl + 0x188) = 0;
    *(s32*)((u8*)pl + 0x18C) = 0;
    *(s32*)((u8*)pl + 0x190) = 0;
    *(s32*)((u8*)pl + 0x194) = 0;
    *((u8*)pl + 0x168) = 0;
    *((u8*)pl + 0x169) = 0;
    *((u8*)pl + 0x104) = 0;
    *((u8*)pl + 0xAC) = 0;
    *((u8*)pl + 0x105) = 0;
    *((u8*)pl + 0xAD) = 0;
    *((u8*)pl + 0x174) = 0;
    *((u8*)pl + 0x177) = 0;
    *((u8*)pl + 0x175) = 7;
    *(s16*)((u8*)pl + 0x108) = 0;
    *(s16*)((u8*)pl + 0x10A) = 0;
    *((u8*)pl + 0x44B) = 0;
    *((u8*)pl + 0x44A) = 0;
    *(s32*)((u8*)pl + 0x184) = 0;
    *((u8*)pl + 0x6) |= 3;
    Pl_anim_request(pl, 0, 0, 1);
    Pl_anim2_set(pl, 0, 5, 0);
}

typedef struct { s16 x, y, z, pad; } PlayerShortVec_8003C88C;
typedef struct { s32 x, y, z, pad; } PlayerLongVec_8003C88C;
typedef struct {
    u8 flags;                /* 0x00 */
    u8 pad01[5];
    u8 visible;              /* 0x06 */
    u8 pad07;
    u8 mode;                 /* 0x08 */
    u8 routine;              /* 0x09 */
    u8 step;                 /* 0x0A */
    u8 kind;                 /* 0x0B */
    u8 pad0C[8];
    PlayerShortVec_8003C88C pos;   /* 0x14 */
    PlayerLongVec_8003C88C fixed;  /* 0x1C */
    PlayerShortVec_8003C88C oldPos;  /* 0x2C */
    PlayerLongVec_8003C88C oldFixed; /* 0x34 */
    s16 speedX, speedY, speedZ;  /* 0x44 */
    u8 pad4A[4];
    s16 accelY;              /* 0x4E */
    u8 pad50[4];
    PlayerShortVec_8003C88C rot;   /* 0x54 */
    PlayerShortVec_8003C88C oldRot; /* 0x5C */
    u8 pad64[0xA];
    u16 life;                /* 0x6E */
    u8 pad70;
    u8 hurt;                 /* 0x71 */
    u8 pad72[2];
    s8 airborne;             /* 0x74 */
    s8 wasAirborne;          /* 0x75 */
    s8 ridden;               /* 0x76 */
    s8 wasRidden;            /* 0x77 */
    s16* size;               /* 0x78 */
    u16 ground;              /* 0x7C */
    u8 pad7E[0x2E];
    u8 action;               /* 0xAC */
    u8 oldAction;            /* 0xAD */
    u8 padAE[4];
    u16 oldLife;             /* 0xB2 */
    u8 padB4[9];
    s8 status;               /* 0xBD */
    u8 padBE[2];
    void* carrier;           /* 0xC0 */
    u8 padC4[0x44];
    s16 turn;                /* 0x108 */
    u8 pad10A[6];
    s8 blink;                /* 0x110 */
    s8 blinkTime;            /* 0x111 */
    u8 pad112[0x56];
    s8 tiltX, tiltY;         /* 0x168 */
    u8 pad16A[0xA];
    s8 weapon;               /* 0x174 */
    u8 pad175[0x13];
    s32 effect;              /* 0x188 */
    u8 pad18C[0x2BD];
    s8 hidden;               /* 0x449 */
} Player_8003C88C;
#define w ((Player_8003C88C*)pl)

/* Mode 1 of a player: saves last frame's values, starts a slide on floor marked
   for it (action 0xA), applies a hit or runs the invulnerability blink, then calls
   the input check (Pl_input_tbl) and the function (Pl_act_tbl) of the action at
   0x9, and tests map collision. Bit 0x80 of 0xBD leaves both calls out. */
void Pl_mode_play(PL_WORK* pl) {
    extern s32 Map_slide_dir_get();
    extern void Pl_hit_apply(), Pl_arm_left_run(), Pl_arm_right_run(), Obj_mover_add();
    extern void (*Pl_input_tbl[])();
    extern void (*Pl_act_tbl[])();
    s32 result;

    w->oldPos = w->pos;
    w->oldFixed = w->fixed;
    w->oldRot = w->rot;
    w->oldAction = w->action;
    w->oldLife = w->life;
    w->wasAirborne = w->airborne;
    w->wasRidden = w->ridden;
    w->status &= ~8;
    result = Map_slide_dir_get(&w->pos);
    if (result != 0) {
        w->routine = 0xA;
        w->step = 0;
        w->kind = result;
    } else if (w->routine == 0xA && w->step == 0) {
        w->step = 1;
    }
    if (w->hidden == 0) {
        if (w->blink == 0) {
            w->visible |= 3;
            Pl_hit_apply(pl);
        } else if (w->blink > 0) {
            if (--w->blinkTime < 0) {
                w->hurt = 0;
                w->blink = 0;
                w->visible |= 3;
            } else if (w->blinkTime & 2) {
                w->visible &= 0xFD;
            } else {
                w->visible |= 3;
            }
        } else {
            w->visible |= 3;
        }
    } else {
        w->visible |= 3;
    }
    w->effect = 0;
    if (w->weapon & 0xC0) {
        if ((w->weapon & 0xC0) == 0x80) {
            Pl_arm_left_run(w);
        } else {
            Pl_arm_right_run(w);
        }
    }
    if (!(w->status & 0x80)) {
        Pl_input_tbl[w->routine](pl);
        Pl_act_tbl[w->routine](pl);
    }
    result = ((s32 (*)(PL_WORK*))Obj_map_collide)(pl);
    if (w->airborne == 1 && (result & 0x2000) && (w->routine == 7 || w->routine == 8) &&
        w->step < 4) {
        Pl_anim_request(pl, 0x15, 0, 1);
        w->step = 4;
        w->speedY = 0;
        w->accelY = 0;
    }
    Obj_mover_add(pl);
}
#undef w

/* Action 0 of the player, standing: stops the forward and sideways speed and
   plays the standing animation, or an arm animation while a weapon arm is out.

   xA is u16 in PL_WORK but this function touches only its low byte -> the
   file's usual *(u8*)&pl->xA view. 0x44/0x48/0x177/0x44D fall inside pad
   arrays, so byte-offset casts.
   The `jal Pl00_shot_enable_on` has no `move $a0,$s0` in front of it in the
   original: $a0 still holds pl on that fall-through path, so cse deletes the
   redundant hard-reg copy. Writing the call normally reproduces that. */
void Pl_act_stand(PL_WORK* pl) {
    if (*(u8*)&pl->xA == 0) {
        *(u8*)&pl->xA = 1;
        *(s16*)((u8*)pl + 0x44) = 0;
        *(s16*)((u8*)pl + 0x48) = 0;
        pl->x174 &= 0xFC;
        if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0, 0, 0);
        } else if (pl->x174 & 0x40) {
            Pl_anim_request(pl, 0x40, pl->x100, 0);
        } else {
            Pl_anim_request(pl, 0x60, pl->x100, 0);
        }
    } else {
        *((u8*)pl + 0x44D) = 0;
        pl->xB4 = 0;
        if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
            Pl_anim_request(pl, 0, 0, 0);
        }
    }
}

/* Action 1 of the player, the slow walk with the button at 0x134 held: side 0
   (0xB) walks forward, otherwise backward. The held turn keys still turn. */
void Pl_act_walk(PL_WORK* pl) {
    u8 arms;

    if (((u8*)pl)[0xA] == 0) {
        ((u8*)pl)[0xA] = 1;
        *(u16*)((u8*)pl + 0x48) = 0;
        if (((u8*)pl)[0xB] == 0) {
            *(s16*)((u8*)pl + 0x44) = 0x50;
        } else {
            *(s16*)((u8*)pl + 0x44) = -0x50;
        }
        arms = *(u8*)&pl->x174 |= 4;
        if ((arms & 0xC0) || *(s8*)((u8*)pl + 0x177) != 0) {
            if (arms & 0x40) {
                Pl_anim_request(pl, 0x40, pl->x100, 0);
            } else {
                Pl_anim_request(pl, 0x60, pl->x100, 0);
            }
            return;
        }
    }
    if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
        if (((u8*)pl)[0xB] == 0) {
            Pl_anim_request(pl, 0xC, 0, 0);
            Pl_turn_keys(pl, 0x20, 0x20);
        } else {
            Pl_anim_request(pl, 0xD, 0, 0);
            Pl_turn_keys(pl, 0x40, 0x40);
        }
        if (*(s8*)((u8*)pl + 0xA6) & 0x80) {
            Sound_call(0x90, 0, 0);
        }
        Pl_move_by_heading(pl, *(s16*)((u8*)pl + 0x44), 0, 0);
    }
}

/* Action 2 of the player, running: 0x112 is the direction run, which is also the
   way the body is turned from the heading (0 forward, 1 left, 2 back, 3 right),
   and 0x113 the one before. Starts from a motion
   picked from both, runs, and stops when the input check (Pl_input_run) sets step 5. */
void Pl_act_run(PL_WORK* pl) {
    void Pl_run_strafe(PL_WORK *pl, s16 no);
#define STEP (*(u8*)&pl->xA)
#define PLB ((u8*)pl)
    s32 motion = 0;

    switch (STEP) {
    case 0:
        switch ((s8)pl->x112) {
        case 0:
            pl->x116 = 0;
            switch ((s8)pl->x113) {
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
            pl->x116 = 0x400;
            switch ((s8)pl->x113) {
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
            pl->x116 = 0x800;
            switch ((s8)pl->x113) {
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
            *(s16*)&pl->x116 = -0x400;
            switch ((s8)pl->x113) {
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
        *(s16*)(PLB + 0x44) = 0x200;
        pl->x113 = 0;
        STEP += 2;
        *(u8*)&pl->x174 |= 4;
        Pl_anim_request(pl, motion, 0, 1);
        Pl_run_strafe(pl, (s8)pl->x112);
        break;
    case 1:
        if (PLB[0xA4] == 1) {
            STEP += 1;
        }
        break;
    case 2:
        if ((s8)PLB[0xA7] == -1) {
            PLB[0x44D] = 1;
            STEP += 2;
            Pl00_shot_enable_on(pl);
            if ((s8)pl->x112 != 1) {
                Pl_anim_request(pl, 1, 0, 0);
            } else {
                Pl_anim_request(pl, 1, 9, 0);
            }
        }
        Pl_run_strafe(pl, (s8)pl->x112);
        break;
    case 3:
        if (PLB[0xA4] == 5) {
            PLB[0x44D] = 1;
            STEP += 1;
        }
    case 4:
        Pl_turn_keys(pl, 0x28, 0x28);
        Pl_run_strafe(pl, (s8)pl->x112);
        if ((s8)PLB[0xA6] & 0x80) {
            Sound_call(0x91, 0, 0);
        }
        break;
    case 5:
        switch ((s8)pl->x112) {
        case 0:
            pl->x9 = 0;
            pl->xA = 0;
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
        *(s16*)(PLB + 0x4C) = 0x30;
        STEP += 1;
        Pl_run_strafe(pl, (s8)pl->x112);
        break;
    case 6:
        if ((s8)PLB[0xA6] == 1) {
            pl->x9 = 0;
            pl->xA = 0;
            pl->x116 = 0;
            pl->x112 = 0;
            *(s16*)(PLB + 0x44) = 0;
            pl->xB4 = 0;
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0, 0, 0);
        }
        break;
    }
#undef STEP
#undef PLB
}

/* Used while running: the keys across the run direction `heading` slide the
   player to that side (speed 0x48) and set a turn value at 0xB4, then moves.

   Sibling of Pl_air_move, which has this exact shape twice.  Three idioms are load-bearing:
   - `s32` (NOT u16) mask locals: with u16 masks cc1 ANDs the HI subregs and
     zero-extends the RESULT (and + andi); the original zero-extends KEY first
     (andi $v0,$a3,0xFFFF then and $v1,$v0,$a0), which only happens when the
     other operand is already SImode.  The andi then survives combine because
     CSE gives it two uses (the `both` and `half` ANDs) so it cannot be deleted.
   - the scaled base hoisted into `u16 *p`: every inline form
     ((u8*)pl + no*8 + 0x148, ((u16*)pl)[no*4+0xA4], const-first, parenthesised)
     emits `addu $a1,$a1,$a2`; the pointer local emits `addu $a1,$a2,$a1`.
   - `*(s16 *)((u8 *)pl + 0xB4)` instead of pl->xB4 (u16): the signed lvalue
     keeps -0x40 an `addiu $v0,$zero,-0x40` rather than `ori $v0,0xffc0`. */
void Pl_run_strafe(PL_WORK *pl, s16 heading) {
    u16 key = pl->x11C;
    u16 *p = (u16 *)((u8 *)pl + heading * 8);
    s32 both = p[0xA4];
    s32 half = p[0xA5];

    if ((key & both) != 0 && (key & both) != both) {
        if (key & half) {
            *(s16 *)((u8 *)pl + 0x48) = -0x140;
            if (!(key & (pl->x128 | pl->x12A))) {
                *(s16 *)((u8 *)pl + 0xB4) = 0x40;
            }
        } else {
            *(s16 *)((u8 *)pl + 0x48) = 0x140;
            if (!(key & (pl->x128 | pl->x12A))) {
                *(s16 *)((u8 *)pl + 0xB4) = -0x40;
            }
        }
    } else {
        *(s16 *)((u8 *)pl + 0x48) = 0;
    }
    Pl_move_by_heading(pl, *(s16 *)((u8 *)pl + 0x44), 0, *(s16 *)((u8 *)pl + 0x48));
}

#include "stage_player_move.h"

#define mv ((PlayerMove *)pl)
/* Action 3 of the player, the dash: starts up, then goes forward by itself with
   some sideways and turn control while the button at 0x134 stays held and option
   bit 2 of 0x16B is set, then slows to a stand. The forward key makes it faster
   and the back key slower. A landing enters at step 1, past the start.
   The option is an item switched on the sub screen, probably the jet skates. */
void Pl_act_dash(PL_WORK *pl) {
    extern u8 *Effect_alloc();
    extern void Pl_puff_set();
    u16 held = mv->held;
    u16 pressed = mv->pressed;
    s32 both;
    s32 turned;
    EFFECT_WORK *effect;

    switch (mv->step) {
    case 0:
        *(u8 *)&mv->armFlags |= 4;
        Pl_anim_request(pl, 0x38, 0, 0);
        mv->dashCount++;
        mv->step += 2;
        break;
    case 1:
        if (mv->keyTurnA & held) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 0;
            }
        }
        if (mv->keyTurnB & held) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 1;
            }
        }
        mv->step++;
    case 2:
        if (mv->animCue == 0) {
            mv->dashCount++;
            break;
        }
        mv->step = 3;
        mv->speedX = 0x340;
    case 3:
        if (mv->animEnd != -1) {
            Pl_move_by_heading(pl, mv->speedX, 0, 0);
            break;
        }
        Sound_call(0x8C, 0, 0);
        mv->step++;
    case 4:
        if (held & (mv->keyForward | mv->keyBack)) {
            if (held & mv->keyForward) {
                turned = ((s32 (*)(PL_WORK *, s32, s32))Pl_turn_keys)(pl, 0x10, 0x10);
                mv->speedX = 0x400;
                mv->speedZ = 0xC0;
            } else {
                turned = ((s32 (*)(PL_WORK *, s32, s32))Pl_turn_keys)(pl, 0x20, 0x20);
                mv->speedX = 0x280;
                mv->speedZ = 0x140;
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
            mv->speedX = 0x340;
            mv->speedZ = 0x100;
        }
        both = mv->keySideA | mv->keySideB;
        if ((held & both) && (held & both) != both) {
            if (held & mv->keySideB) {
                if (turned == 0) {
                    turned = 1;
                }
                mv->speedZ = -mv->speedZ;
                if (!(held & (mv->keyTurnA | mv->keyTurnB))) {
                    mv->turn = 0x40;
                }
            } else {
                if (turned == 0) {
                    turned = 2;
                }
                if (!(held & (mv->keyTurnA | mv->keyTurnB))) {
                    mv->turn = -0x40;
                }
            }
        } else {
            mv->speedZ = 0;
        }
        switch (turned) {
        case 0:
            Pl_anim_request(pl, 0x39, 0, 0);
            Sound_call(0x8F, 0, 0);
            break;
        case 1:
            Pl_anim_request(pl, 0x3C, 0, 0);
            if (mv->keyTurnA & held) {
                Sound_call(0x8F, 0, 0);
            }
            break;
        case 2:
            Pl_anim_request(pl, 0x3D, 0, 0);
            if (mv->keyTurnB & held) {
                Sound_call(0x8F, 0, 0);
            }
            break;
        }
        Pl_move_by_heading(pl, mv->speedX, 0, mv->speedZ);
        mv->x44D = 1;
        if (!(mv->keyDash & held) || !(mv->options & 2)) {
            Sound_call(0x8E, 0, 0);
            Sound_call(0x8F, 0, 0);
            Pl_anim_request(pl, 0x3A, 0, 0);
            mv->step++;
        }
        break;
    case 5:
        mv->speedX -= 0x28;
        Pl_turn_keys(pl, 0x20, 0x20);
        Pl_move_by_heading(pl, mv->speedX, 0, 0);
        if (mv->animEnd == -1) {
            mv->action = 0;
            *(u16 *)&mv->step = 0;
            mv->speedX = 0;
            mv->dashCount = 0;
        }
        break;
    }
    if (mv->step == 3 || mv->step == 4) {
        if (mv->keyTurnB & pressed) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 1;
            }
        }
        if (mv->keyTurnA & pressed) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x89;
                effect->variant = 0;
            }
        }
    }
}
#undef mv

/* Action 4 of the player, turning on the spot with the turn keys; it turns
   more slowly while the button at 0x134 is held.

   0xB6 and 0x44D fall inside PL_WORK pad arrays -> byte-offset form; xA's low
   byte is the `*(u8 *)&pl->xA` view already used by Pl_hurt_action_set.
   Two knobs are load-bearing:
   - Both `k & <field>` tests must be written with the CACHED key FIRST:
     `held & pl->x134` / `held & pl->x128` give `and $v0,$v0,$a1` / `and $v0,$a0,$a1`;
     the natural `pl->x134 & held` spelling emits the operands swapped (rs<->rt)
     and costs exactly those two words.  (`(held & both) != both` keeps its written
     order, so the rule is not a blanket "flip everything".)
   - The five Pl_anim_request calls are written out separately, one per leg (not
     hoisted into a single call on a `mode` local).  cc1 cross-jumps the common
     `move $a2,0 / move $a3,0 / jal` tail into one block but leaves each leg its
     own `move $a0,pl` + `li $a1,K` -- including the two duplicate 0xD legs,
     which stay as two `li $a1,13` blocks exactly as in the original.
   - The two outer conditions are written inverted relative to the obvious
     reading (`(pl->x174 & 0xC0) == 0` with the 0x60/0x40 pair in the else,
     `(held & both) != both` with the 0-leg in the else) so the fall-through block is
     the one the original places first. */
void Pl_act_turn(PL_WORK *pl) {
    u16 held = pl->x11C;
    s32 turn_accel;
    s32 turn_max;
    s32 both;

    if (*(u8 *)&pl->xA == 0) {
        (*(u8 *)&pl->xA)++;
        *(s16 *)((u8 *)pl + 0xB6) = 0;
        *(u8 *)((u8 *)pl + 0x44D) = 0;
    }

    if (held & pl->x134) {
        turn_accel = 2;
        turn_max = 0x20;
    } else {
        turn_accel = 4;
        turn_max = 0x48;
    }

    if ((pl->x174 & 0xC0) == 0) {
        both = pl->x128 | pl->x12A;
        if ((held & both) != both) {
            if (held & pl->x128) {
                Pl_anim_request(pl, 0xD, 0, 0);
            } else {
                Pl_anim_request(pl, 0xD, 0, 0);
            }
        } else {
            Pl_anim_request(pl, 0, 0, 0);
        }
    } else {
        if (pl->x174 & 0x80) {
            Pl_anim_request(pl, 0x60, 0, 0);
        } else {
            Pl_anim_request(pl, 0x40, 0, 0);
        }
    }

    Pl_turn_keys(pl, turn_accel, turn_max);
}

/* Action 5 of the player, the face turn: turns the heading to the direction being
   run (0x112), until the yaw offset 0x116 is 0, then returns to standing. If only
   that direction's key stayed held all the way, side 0xB is left at 1, which
   keeps standing from starting a run until a direction is newly pressed. */
void Pl_act_face_turn(PL_WORK* pl) {
    u16 held;

    switch (((u8*)pl)[0xA]) {
    case 0:
        switch (*(s8*)((u8*)pl + 0x112)) {
        case 1:
            *(s16*)((u8*)pl + 0x10E) = -0x80;
            *(u16*)((u8*)pl + 0x164) = *(u16*)((u8*)pl + 0x12C);
            break;
        case 2:
            *(s16*)((u8*)pl + 0x10E) = 0x100;
            *(u16*)((u8*)pl + 0x164) = *(u16*)((u8*)pl + 0x126);
            break;
        case 3:
            *(s16*)((u8*)pl + 0x10E) = 0x80;
            *(u16*)((u8*)pl + 0x164) = *(u16*)((u8*)pl + 0x12E);
            break;
        }
        ((u8*)pl)[0xA]++;
    case 1:
        held = pl->x11C;
        if (!(held & *(s16*)((u8*)pl + 0x164))
            || (held & ((*(u16*)((u8*)pl + 0x124) | *(u16*)((u8*)pl + 0x126))
                       | (*(u16*)((u8*)pl + 0x12C) | *(u16*)((u8*)pl + 0x12E)))
                & ~*(s16*)((u8*)pl + 0x164))) {
            *(u16*)((u8*)pl + 0x164) = 0;
        }
        *(u16*)((u8*)pl + 0x56) = (*(u16*)((u8*)pl + 0x56) + *(u16*)((u8*)pl + 0x10E)) & 0xFFF;
        *(u16*)((u8*)pl + 0x116) = (*(u16*)((u8*)pl + 0x116) + *(u16*)((u8*)pl + 0x10E)) & 0xFFF;
        if (*(u16*)((u8*)pl + 0x116) == 0) {
            *((u8*)pl + 0x112) = 0;
            ((u8*)pl)[9] = 0;
            if (*(s16*)((u8*)pl + 0x164) != 0) {
                *(u16*)((u8*)pl + 0xA) = 0x100;
            } else {
                *(u16*)((u8*)pl + 0xA) = 0;
            }
            Pl00_shot_enable_on(pl);
        }
        break;
    }
    if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
        *(u16*)((u8*)pl + 0xB4) = 0;
        Pl_anim_request(pl, 0, 0, 0);
    }
}

/* Action 6 of the player, the slow side-step with the button at 0x134 held:
   moves left (key 0x130) or right (0x132), with a sound on animation frame 8.

   x48/xA4 fall inside PL_WORK pad arrays -> byte-offset form.
   `u16 held = pl->x11C;` up top is what schedules the lhu above the first branch
   (same idiom as Pl_input_dash / Pl_input_aim).
   The `held & pl->x130` operand ORDER is load-bearing: spelled `pl->x130 & held`,
   cc1 emits `and $v0,$a1,$a0` where the original has `and $v0,$a0,$a1`.
   The outer test is written `!= m` (not `== m` with the arms swapped) so the
   zero-store lands in the else block, out of line after the call -- matching
   `beq $v1,$v0,.L8003D9EC`.
   Two SEPARATE Pl_anim_request calls, not one call with a merged argument:
   cc1's cross-jumping merges their tails, which is what leaves
   `addu $a0,$s0,$zero` duplicated in both arms plus the `j .L8003D9D8`. */
void Pl_act_sidestep(PL_WORK *pl) {
    u16 held = pl->x11C;
    u16 both;

    if (*(u8 *)&pl->xA == 0) {
        *(u8 *)&pl->xA = 1;
        pl->xB4 = 0;
        pl->x174 |= 4;
    }
    both = pl->x130 | pl->x132;
    if ((held & both) != both) {
        if (held & pl->x130) {
            *(s16 *)((u8 *)pl + 0x48) = 0x20;
            Pl_anim_request(pl, 0xF, 0, 0);
        } else {
            *(s16 *)((u8 *)pl + 0x48) = -0x20;
            Pl_anim_request(pl, 0xE, 0, 0);
        }
    } else {
        *(s16 *)((u8 *)pl + 0x48) = 0;
    }
    Pl_move_by_heading(pl, 0, 0, *(s16 *)((u8 *)pl + 0x48));
    if (*(u8 *)((u8 *)pl + 0xA4) == 8) {
        Sound_call(0x95, 0, 0);
    }
}

#define mv ((PlayerMove *)pl)
void Pl_air_move(PL_WORK *pl, s16 n);
/* Action 7 of the player, the jump from standing, and the fall: crouches,
   leaves the ground (higher with option bit 1 of 0x16B), rises while the jump
   button is held, then falls. Pl_air_move steers it and ends it. */
void Pl_act_jump(PL_WORK *pl) {
    u16 held = mv->held;

    switch (mv->step) {
    case 0:
        mv->heading = 0;
        mv->headingYaw = 0;
        mv->turn = 0;
        mv->step++;
        if (!(held & mv->steer[0].bothZ)) {
            mv->speedZ = 0;
        }
        Pl00_shot_enable_off(pl);
        Pl_anim_request(pl, 0x10, 0, 1);
        break;
    case 1:
        if (mv->animEnd == -1) {
            mv->airborne = 1;
            mv->step++;
            mv->lastAnim = mv->anim;
            if (mv->options & 1) {
                mv->speedY = -0x320;
            } else {
                mv->speedY = -0x1C0;
            }
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0x11, 0, 1);
            Pl_air_move(pl, 0);
            Sound_call(0x92, 0, 0);
        }
        break;
    case 2:
        Pl_air_move(pl, mv->heading);
        if (held & mv->keyJump) {
            if ((mv->speedY += 0x30) >= 0) {
                Pl_anim_request(pl, 0x12, 0, 1);
                mv->step += 2;
            }
        } else {
            mv->step++;
        }
        break;
    case 3:
        Pl_air_move(pl, mv->heading);
        if (-mv->speedY > 0x240) {
            mv->speedY += 0x240;
        } else {
            Pl_anim_request(pl, 0x12, 0, 1);
            mv->speedY = 0;
            mv->step += 2;
        }
        break;
    case 4:
        Pl_anim_request(pl, 0x12, 0, 1);
        mv->step++;
    case 5:
        Pl_air_move(pl, mv->heading);
        mv->speedY += 0x30;
        break;
    case 6:
        break;
    }
}
#undef mv

#define mv ((PlayerMove *)pl)
/* Action 8 of the player, the jump from a run, and every landing (step 6 on),
   which getting up from a hit uses too: after touching down it goes back to running, into the dash, or to a stop,
   depending on the direction run and the keys still held. */
void Pl_act_run_jump(PL_WORK *pl) {
    u16 held = mv->held;

    switch (mv->step) {
    case 0:
        mv->airborne = 1;
        mv->x44D = 1;
        mv->step += 2;
        mv->lastAnim = mv->anim;
        if (mv->options & 1) {
            mv->speedY = -0x320;
        } else {
            mv->speedY = -0x1C0;
        }
        if (!(held & mv->steer[mv->heading].bothZ)) {
            mv->speedZ = 0;
        }
        Pl00_shot_enable_on(pl);
        Pl_anim_request(pl, 0x14, 0, 1);
        Pl_air_move(pl, mv->heading);
        Sound_call(0x92, 0, 0);
        break;
    case 1:
    case 2:
        Pl_air_move(pl, mv->heading);
        if (held & mv->keyJump) {
            if ((mv->speedY += 0x30) >= 0) {
                Pl_anim_request(pl, 0x15, 0, 1);
                mv->step += 3;
            }
        } else {
            mv->step++;
        }
        break;
    case 3:
        Pl_air_move(pl, mv->heading);
        if (-mv->speedY > 0x240) {
            mv->speedY += 0x240;
        } else {
            Pl_anim_request(pl, 0x15, 0, 1);
            mv->speedY = 0;
            mv->step += 2;
        }
        break;
    case 4:
        Pl_anim_request(pl, 0x12, 0, 1);
        mv->speedX = 0x200;
        mv->step++;
    case 5:
        Pl_air_move(pl, mv->heading);
        mv->speedY += 0x30;
        break;
    case 6:
        if (mv->animEnd != -1) {
            break;
        }
        Pl00_shot_enable_off(pl);
        switch (mv->heading) {
        case 0:
            if (!(held & mv->keyDash)) {
                if (held & mv->keyForward) {
                    break;
                }
                Pl_anim_request(pl, 0x2A, 0, 0);
                mv->step++;
                return;
            }
            if (mv->dashCount > 0x10) {
                mv->action = 3;
                *(u16 *)&mv->step = 1;
                mv->speedX = 0x300;
                mv->speedZ = 0;
                Pl_anim_request(pl, 0x3B, 0, 0);
                return;
            }
            Pl_anim_request(pl, 0x2A, 0, 0);
            mv->step++;
            return;
        case 1:
            if (!(held & mv->keyDash) && (held & mv->keySideA)) {
                break;
            }
            Pl_anim_request(pl, 0x2B, 0, 0);
            mv->step++;
            return;
        case 2:
            if (!(held & mv->keyDash) && (held & mv->keyBack)) {
                break;
            }
            Pl_anim_request(pl, 0x2D, 0, 0);
            mv->step++;
            return;
        case 3:
            if (!(held & mv->keyDash) && (held & mv->keySideB)) {
                break;
            }
            Pl_anim_request(pl, 0x2C, 0, 0);
            mv->step++;
            return;
        }
        mv->speedX = 0x200;
        mv->action = 2;
        mv->speedY = 0;
        *(u16 *)&mv->step = 2;
        Pl_anim_request(pl, 0x17, 0, 0);
        break;
    case 7:
        if (mv->animEnd == -1) {
            mv->action = 0;
            *(u16 *)&mv->step = 0;
            mv->speedX = 0;
            mv->speedZ = 0;
            mv->dashCount = 0;
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0, 0, 0);
            mv->headingYaw = 0;
            mv->heading = 0;
            mv->turn = 0;
        }
        break;
    }
}
#undef mv

/* One frame in the air for the jump routines: the keys for direction `heading`
   change the forward and sideways speeds within limits, turns and moves. On
   touching the ground it sets action 8 step 6, the landing. */
void Pl_air_move(PL_WORK* pl, s16 heading) {
    u16 held;
    s32 mask;
    s32 half;

    held = pl->x11C;
    mask = *(u16*)((u8*)pl + heading * 8 + 0x144);
    half = *(u16*)((u8*)pl + heading * 8 + 0x146);
    if ((held & mask) && (held & mask) != mask) {
        if (held & half) {
            if ((*(s16*)((u8*)pl + 0x44) += 0x28) > 0x280) {
                *(s16*)((u8*)pl + 0x44) = 0x280;
            }
        } else {
            if ((*(s16*)((u8*)pl + 0x44) -= 0x28) < -0x280) {
                *(s16*)((u8*)pl + 0x44) = -0x280;
            }
        }
    }
    mask = *(u16*)((u8*)pl + (heading << 3) + 0x148);
    half = *(u16*)((u8*)pl + (heading << 3) + 0x14A);
    if (held & mask) {
        if ((held & mask) != mask) {
            if (held & half) {
                if ((*(s16*)((u8*)pl + 0x48) -= 0x20) < -0x100) {
                    *(s16*)((u8*)pl + 0x48) = -0x100;
                }
            } else {
                if ((*(s16*)((u8*)pl + 0x48) += 0x20) > 0x100) {
                    *(s16*)((u8*)pl + 0x48) = 0x100;
                }
            }
        } else {
            *(s16*)((u8*)pl + 0x48) = 0;
        }
    }
    Pl_turn_keys(pl, 4, 0x20);
    Pl_move_by_heading(pl, *(s16*)((u8*)pl + 0x44), *(s16*)((u8*)pl + 0x46), *(s16*)((u8*)pl + 0x48));
    if (*(s8*)&pl->x74 == 0) {
        if (((u8*)pl)[9] == 7) {
            Pl_anim_request(pl, 0x13, 0, 1);
        } else {
            Pl_anim_request(pl, 0x16, 0, 1);
        }
        Sound_call(0x93, 0, 0);
        ((u8*)pl)[9] = 8;
        ((u8*)pl)[0xA] = 6;
    }
}

#define mv ((PlayerMove *)pl)
/* Action 9 of the player, the side flip, out of a jump's crouch or a flinch: leaps
   to the side in 0xB (0 left, 1 right) and cannot be hit (0x110 = -1) until step
   2 ends. The body ends a quarter turn from the heading, landing or falling. */
void Pl_act_flip(PL_WORK *pl) {
    switch (mv->step) {
    case 0:
        mv->x110 = -1;
        if (mv->animEnd != -1) {
            return;
        }
        mv->airborne = 1;
        mv->speedX = 0;
        mv->speedY = 0;
        mv->step++;
        if (mv->side != 0) {
            mv->speedZ = -0x200;
            Pl_anim_request(pl, 0x18, 0, 1);
        } else {
            mv->speedZ = 0x200;
            Pl_anim_request(pl, 0x19, 0, 1);
        }
        Sound_call(0x92, 0, 0);
        return;
    case 1:
        if (mv->animEnd == -1) {
            mv->speedX = 0x200;
            mv->speedY = -0x80;
            mv->speedZ = 0;
            mv->step++;
            if (mv->side != 0) {
                mv->heading = 3;
                mv->headingYaw = -0x400;
            } else {
                mv->heading = 1;
                mv->headingYaw = 0x400;
            }
            Pl_anim_request(pl, 0x1A, 0, 1);
        }
        mv->airborne = 1;
        break;
    case 2:
        mv->speedY += 0x30;
        if (mv->animEnd == -1) {
            mv->x110 = 0;
            if (mv->airborne != 0) {
                mv->step++;
                Pl_anim_request(pl, 0x1C, 0, 1);
            } else {
                mv->speedY = 0;
                mv->step += 2;
                Pl_anim_request(pl, 0x1B, 0, 1);
            }
        } else {
            mv->airborne = 1;
        }
        break;
    case 3:
        mv->speedY += 0x30;
        if (mv->airborne == 0) {
            mv->speedY = 0;
            mv->step++;
            Pl_anim_request(pl, 0x1B, mv->animFrame, 1);
        } else if (mv->animEnd == -1) {
            Pl_anim_request(pl, 0x12, 0, 1);
            mv->action = 7;
            mv->step = 5;
        }
        break;
    case 4:
        if (mv->animCue == 1) {
            if (mv->side == 0) {
                mv->speedZ = -0xC0;
            } else {
                mv->speedZ = 0xC0;
            }
            Sound_call(0x93, 0, 0);
            mv->action = 8;
            mv->step = 6;
            return;
        }
        break;
    }
    Pl_move_by_heading(pl, mv->speedX, mv->speedY, mv->speedZ);
}
#undef mv

#define mv ((PlayerMove *)pl)
/* Action 0xA of the player, sliding off a floor part the map marks (slab flag
   0x4000, found by Map_slide_dir_get): while on it, shifts the player in one of
   eight directions (0xB) and down; once off, plays the landing. */
void Pl_act_slide_off(PL_WORK *pl) {
    extern u8 *Effect_alloc();
    extern void Pl_puff_set();
    extern void Vec_fixed_to_short();
    u8 *effect;

    switch (mv->step) {
    case 0:
        switch (mv->side) {
        case 1:
            mv->fixedZ -= 0x180000;
            mv->fixedY += 0x200000;
            break;
        case 2:
            mv->fixedZ += 0x180000;
            mv->fixedY += 0x200000;
            break;
        case 3:
            mv->fixedX += 0x180000;
            mv->fixedY += 0x200000;
            break;
        case 4:
            mv->fixedX -= 0x180000;
            mv->fixedY += 0x200000;
            break;
        case 5:
            mv->fixedX += 0xC0000;
            mv->fixedZ -= 0xC0000;
            mv->fixedY += 0x200000;
            break;
        case 6:
            mv->fixedX -= 0xC0000;
            mv->fixedZ += 0xC0000;
            mv->fixedY += 0x200000;
            break;
        case 7:
            mv->fixedX -= 0xC0000;
            mv->fixedZ -= 0xC0000;
            mv->fixedY += 0x200000;
            break;
        case 8:
            mv->fixedX += 0xC0000;
            mv->fixedZ += 0xC0000;
            mv->fixedY += 0x200000;
            break;
        }
        effect = Effect_alloc();
        if (effect != 0) {
            Pl_puff_set(pl, effect, 0);
        }
        Vec_fixed_to_short(&mv->fixedX, &mv->pos);
        Pl_anim_request(pl, 0x12, 0, 0);
        mv->speedX = mv->speedY = mv->speedZ = 0;
        break;
    case 1:
        Pl_anim_request(pl, 0x13, 0, 1);
        mv->step++;
        break;
    case 2:
        if (mv->animEnd == -1) {
            mv->action = 8;
            mv->step = 6;
        }
        break;
    }
}
#undef mv

void Camera_aim_cancel(void);

/* Action 0xB of the player, the flinch from a lighter hit: slides back, or forward
   if the hit came from behind (side 0xB is 1), while the speed dies away, then
   goes to the landing (action 8 step 6). */
void Pl_act_flinch(PL_WORK* pl) {
    switch (((u8*)pl)[0xA]) {
    case 0:
        if (((u8*)pl)[0xB] == 0) {
            Pl_anim_request(pl, 0x20, 0, 1);
            *(s16*)((u8*)pl + 0x44) = -0x200;
        } else {
            Pl_anim_request(pl, 0x21, 0, 1);
            *(s16*)((u8*)pl + 0x44) = 0x200;
        }
        *(s16*)((u8*)pl + 0x46) = 0;
        *(s16*)((u8*)pl + 0x48) = 0;
        ((u8*)pl)[0x168] = 1;
        ((u8*)pl)[0x169] = 1;
        ((u8*)pl)[0x44A] = 0;
        Pl00_shot_enable_off(pl);
        Pl_move_by_heading(pl, *(s16*)((u8*)pl + 0x44), *(s16*)((u8*)pl + 0x46), *(s16*)((u8*)pl + 0x48));
        Sound_voice_off(0x16);
        Sound_call(0x97, 0, 0);
        Camera_aim_cancel();
        *(u16*)((u8*)pl + 0x108) = 0;
        ((u8*)pl)[0xA]++;
        break;
    case 1:
        if (*(s8*)((u8*)pl + 0xA6) == 1) {
            ((u8*)pl)[0xA]++;
        }
    case 2:
        if (((u8*)pl)[0xB] == 0) {
            *(u16*)((u8*)pl + 0x44) += 0x40;
        } else {
            *(u16*)((u8*)pl + 0x44) -= 0x40;
        }
        if (*(s16*)((u8*)pl + 0x44) != 0) {
            Pl_move_by_heading(pl, *(s16*)((u8*)pl + 0x44), *(s16*)((u8*)pl + 0x46), *(s16*)((u8*)pl + 0x48));
        } else {
            *(u16*)((u8*)pl + 0x44) = 0;
            ((u8*)pl)[0xA]++;
        }
        break;
    case 3:
        if (*(s8*)((u8*)pl + 0xA7) == -1) {
            ((u8*)pl)[9] = 8;
            ((u8*)pl)[0xA] = 6;
            ((u8*)pl)[0x71] = 0;
            ((u8*)pl)[0x168] = 0;
            ((u8*)pl)[0x169] = 0;
        }
        break;
    }
}

#define mv ((PlayerMove *)pl)
/* Action 0xC of the player, knocked down: flies backward and lands. A late landing
   shakes the camera and, without the item at 0x16A, costs 8 more life. Then gets
   up with a blink of invulnerability, or goes to mode 2 if life is below 0. */
void Pl_act_knockdown(PL_WORK *pl) {
    extern s32 Pl_camera_command[];
    extern s32 Pl_shield_drop_try();
    extern void Pl_shield_restore();
    extern void Swing_Camera2();
    void Camera_command_set(s32 *);

    switch (mv->step) {
    case 0:
    case 1:
        Pl_anim_request(pl, 0x22, mv->step != 0 ? 6 : 0, 1);
        mv->speedX = -0x200;
        Pl00_shot_enable_off(pl);
        mv->speedY = -0x160;
        mv->speedZ = 0;
        mv->airborne = 1;
        mv->x110 = -1;
        mv->x168 = 1;
        mv->x169 = 1;
        mv->dashCount = 0;
        Pl_move_by_heading(pl, mv->speedX, mv->speedY, mv->speedZ);
        Sound_voice_off(0x16);
        Sound_call(0x98, 0, 0);
        Camera_aim_cancel();
        mv->x108 = 0;
        mv->step++;
        break;
    case 2:
        if (mv->airborne == 0) {
            Pl_anim_request(pl, 0x23, 0, 1);
            Sound_call(0x99, 0, 0);
            mv->step++;
        } else {
            if (mv->animCue == 1) {
                mv->step += 2;
            }
            mv->speedY += 0x30;
            Pl_move_by_heading(pl, mv->speedX, mv->speedY, mv->speedZ);
        }
        break;
    case 3:
        if (mv->animEnd == -1) {
            if (mv->life >= 0) {
                Pl_anim_request(pl, 0x25, 0, 1);
                mv->heading = 0;
                mv->yaw -= mv->headingYaw;
                mv->headingYaw = 0;
                Camera_command_set(Pl_camera_command);
                Pl_shield_restore();
                mv->action = 8;
                mv->step = 6;
                mv->x110 = 1;
                mv->x71 = 0;
                mv->x168 = 0;
                mv->x169 = 0;
                mv->x111 = 0x30;
            } else {
                mv->mode = 2;
                mv->action = 0;
            }
        }
        break;
    case 4:
        if (mv->airborne == 0) {
            Pl_anim_request(pl, 0x24, 0, 1);
            if (Pl_shield_drop_try(8)) {
                if (mv->x16A == 0) {
                    mv->life -= 8;
                }
            }
            Swing_Camera2(0x1E, 0x400, 0x2800, &mv->pos);
            Sound_call(0x99, 0, 0);
            mv->step++;
        } else {
            mv->speedY += 0x30;
            Pl_move_by_heading(pl, mv->speedX, mv->speedY, mv->speedZ);
        }
        break;
    case 5:
        if (mv->animEnd == -1) {
            if (mv->life >= 0) {
                Pl_anim_request(pl, 0x29, 0, 1);
                mv->heading = 0;
                mv->yaw -= mv->headingYaw;
                mv->headingYaw = 0;
                Camera_command_set(Pl_camera_command);
                Pl_shield_restore();
                mv->action = 8;
                mv->step = 6;
                mv->x110 = 1;
                mv->x71 = 0;
                mv->x168 = 0;
                mv->x169 = 0;
                mv->x111 = 0x30;
            } else {
                mv->mode = 2;
                mv->action = 0;
            }
        }
        break;
    }
}
#undef mv

#define mv ((PlayerMove *)pl)
/* Action 0xD of the player, on a ledge: grabs and hangs; forward climbs up,
   back lets go, and if the floor probe no longer finds the ledge the player
   falls (Pl_fall_start). */
void Pl_act_ledge(PL_WORK *pl) {
    extern s32 Map_ground_height_box_get();
    extern void Pl_fall_start();
    u16 held = mv->held;
    PlayerMovePos probe;
    s32 quarter;
    s32 ground;

    switch (mv->step) {
    case 0:
        Pl00_shot_enable_off(pl);
        Pl_anim_request(pl, 0x1D, 0, 0);
        Sound_call(0x9F, 0, 0);
        mv->dashCount = 0;
        mv->turn = 0;
        mv->x44D = 0;
        mv->step++;
        break;
    case 1:
        if (mv->animEnd == -1) {
            Pl_anim_request(pl, 0x1E, 0, 0);
            mv->step++;
        }
        break;
    case 2:
        if (mv->keyBack & held) {
            mv->step = 6;
            break;
        }
        probe = mv->pos;
        quarter = (mv->yaw - mv->headingYaw + 0x200) >> 10;
        if (quarter & 1) {
            if (quarter & 2) {
                probe.x = mv->box[1] + 1 + probe.x;
            } else {
                probe.x = mv->box[0] - 1 + probe.x;
            }
        } else {
            if (quarter & 2) {
                probe.z = mv->box[3] + 1 + probe.z;
            } else {
                probe.z = mv->box[2] - 1 + probe.z;
            }
        }
        probe.y -= 0x98;
        ground = Map_ground_height_box_get(&probe, 0, 0, ((u8 *)pl)[1]) + 0x98;
        if (mv->pos.y - ground >= 0) {
            if (mv->pos.y - ground < 0x20) {
                mv->pos.y = ground;
                mv->fixedY = ground << 16;
            } else {
                Pl_fall_start(pl);
                break;
            }
        } else {
            if (ground - mv->pos.y < 0x20) {
                mv->pos.y = ground;
                mv->fixedY = ground << 16;
            } else {
                Pl_fall_start(pl);
                break;
            }
        }
        if (mv->keyForward & held) {
            mv->step++;
            mv->airborne = mv->x75 = 2;
            mv->x76 = 0;
            mv->speedX = 0;
            mv->speedZ = 0;
            mv->speedY = ((mv->pos.y - mv->lastPos.y) << 5) - 0x90;
            Pl_anim_request(pl, 0x1F, 0, 0);
        }
        break;
    case 3:
        Pl_move_by_heading(pl, 0, mv->speedY, 0);
        if (mv->animCue == 1) {
            mv->step++;
        }
        break;
    case 4:
        mv->speedX = 0x50;
        mv->speedY = -0x1B0;
        mv->speedZ = 0;
        Pl_move_by_heading(pl, mv->speedX, mv->speedY, 0);
        mv->step++;
        break;
    case 5:
        mv->speedY += 0x30;
        Pl_move_by_heading(pl, mv->speedX, mv->speedY, 0);
        if (mv->airborne == 0) {
            Pl_anim_request(pl, 0x13, 0, 1);
            Sound_call(0x93, 0, 0);
            mv->action = 8;
            mv->step = 6;
        }
        if (mv->animEnd == -1) {
            Pl_fall_start(pl);
        }
        break;
    case 6:
        mv->speedX = -0x2A;
        mv->speedY = 0;
        mv->speedZ = 0;
        Pl_move_by_heading(pl, mv->speedX, 0, 0);
        Pl_fall_start(pl);
        break;
    }
}
#undef mv

/* Lets the player fall: action 7 (standing jump) at step 4, the falling step, marked
 * airborne, firing allowed again. Only the ledge action (0xD) calls it, when the player
 * lets go, loses the ledge, or ends the climb still in the air. */
void Pl_fall_start(PL_WORK* pl) {
    pl->x9 = 7;
    pl->xA = 4;
    pl->x75 = 1;
    pl->x74 = 1;
    Pl00_shot_enable_on(pl);
    Pl_anim_request(pl, 0x12, 0, 1);
}

typedef struct {
    u8 pad00[0xA];
    u8 step;         /* 0x0A */
    u8 pad0B[9];
    s16 pos[4];      /* 0x14 */
    u8 pad1C[0x28];
    s16 speedX, speedY, speedZ; /* 0x44 */
    u8 pad4A[0xC];
    s16 yaw;         /* 0x56 */
    u8 pad58[0x5C];
    u16 turnRate;    /* 0xB4 */
    u8 padB6[0x52];
    s16 pitch;       /* 0x108: aim up or down */
    s16 wantedYaw;   /* 0x10A */
    u8 pad10C[2];
    s16 pitchSpeed;  /* 0x10E */
    u8 pad110[0x64];
    s8 weapon;       /* 0x174 */
} AimPlayer_8003EEC0;
#define w ((AimPlayer_8003EEC0*)pl)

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

    if (w->step == 0) {
        w->step = 1;
        w->speedX = 0;
        w->speedY = 0;
        w->speedZ = 0;
        w->pitch = 0;
        w->wantedYaw = 0;
        w->pitchSpeed = 0;
    }
    target = Target_current[0];
    if (target == 0 || !(Hud_drawn_bits[0] & 2) || Pl_aim_manual_check(pl)) {
        Pl_aim_pitch_keys(pl, 2, 0x40);
        Camera_aim_on(w->pitch, 0x15E);
        w->pitchSpeed = 0;
        if (!(w->weapon & 0xC0)) {
            Pl_aim_turn_keys(pl, 4, 0x48, 1);
        } else if (Pl_arm_halts_turn(pl) == 0) {
            Pl_aim_turn_keys(pl, 4, 0x48, 0);
        } else {
            w->turnRate = 0;
        }
    } else {
        w->wantedYaw = Vec_heading_ratan(w->pos, target + 0x14) & 0xFFF;
        diff = w->yaw - w->wantedYaw;
        if (diff > 0x800) {
            diff -= 0x1000;
        }
        if (diff < -0x800) {
            diff += 0x1000;
        }
        if (!(w->weapon & 0xC0)) {
            Pl_aim_turn_step(pl, diff, 1);
        } else if (Pl_trigger_halts_move(pl) == 0) {
            Pl_aim_turn_step(pl, diff, 0);
        }
        diff = Vec_pitch(w->pos, target + 0x14) - 0xC00;
        if (diff == w->pitch) {
            w->pitchSpeed = 0;
        } else if (diff - w->pitch > 0) {
            if (w->pitchSpeed < 0) {
                w->pitchSpeed = 0;
            } else {
                w->pitchSpeed += 4;
                if (w->pitchSpeed > 0x40) {
                    w->pitchSpeed = 0x40;
                }
            }
            if (diff - w->pitch > w->pitchSpeed) {
                w->pitch += w->pitchSpeed;
            } else {
                w->pitch = diff;
            }
            if (w->pitch > 0x1C0) {
                w->pitch = 0x1C0;
            }
        } else {
            if (w->pitchSpeed > 0) {
                w->pitchSpeed = 0;
            } else {
                w->pitchSpeed -= 4;
                if (w->pitchSpeed < -0x40) {
                    w->pitchSpeed = -0x40;
                }
            }
            if (diff - w->pitch < w->pitchSpeed) {
                w->pitch += w->pitchSpeed;
            } else {
                w->pitch = diff;
            }
            if (w->pitch < -0x1C0) {
                w->pitch = -0x1C0;
            }
        }
        Camera_aim_on(w->pitch, 0x15E);
    }
}
#undef w

/* Aim mode's turn toward the target. `diff` is heading minus wanted heading: under 0x80
 * it snaps to the wanted heading, else turns 0x80. A non-zero `animate` also asks for
 * the standing (0) or turning (0xD) animation. */
void Pl_aim_turn_step(PL_WORK* pl, s32 diff, s32 animate) {
    if (abs(diff) < 0x80) {
        pl->xB4 = 0;
        pl->x56 = *(u16*)pl->x10A;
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
        pl->xB4 = v;
        if (animate != 0) {
            Pl_anim_request(pl, 0xD, 0, 0);
        }
        pl->x56 += pl->xB4;
    }
}

/* Whether the player is aiming by hand instead of following the target in aim mode.
 * Depends on the option at Game_work+0x56 and on which lock control scheme
 * Game_work+0x83 selects (hold 0x13E to aim by hand, or release 0x140). */
s32 Pl_aim_manual_check(PL_WORK *pl) {
    u16 k = pl->x11C;
    s32 g;

    if (Game_work.x54[2] != 0) goto one;
    /* the shared return-1 label keeps the tail a branch (separate returns
       collapse to a setcc/sltiu) — same trick as scene Sce_skip_check */
    g = ((u8 *)&Game_work)[0x83];
    if (g == 0) {
        if (pl->x13E & k) {
            return 1;
        }
    }
    if (g != 1) {
        return 0;
    }
    if (pl->x140 & k) {
        return 0;
    }
one:
    return 1;
}

/* Action 0xF: held at the saved position and angle with animation 0x80 until the step is
 * set to 2 from outside, then knocked down (action 0xC). Nothing in player.c selects
 * this action or sets that step. */
void Pl_act_held_then_down(PL_WORK* pl) {
    switch (((u8*)pl)[0xA]) {
    case 0:
        Pl_anim_request(pl, 0x80, 0, 1);
        ((u8*)pl)[0xA]++;
        break;
    case 1:
        *(PadShortVec*)((u8*)pl + 0x2C) = *(PadShortVec*)((u8*)pl + 0x14);
        *(PadLongVec*)((u8*)pl + 0x34) = *(PadLongVec*)((u8*)pl + 0x1C);
        *(PadShortVec*)((u8*)pl + 0x5C) = *(PadShortVec*)((u8*)pl + 0x54);
        ((u8*)pl)[0xAD] = ((u8*)pl)[0xAC];
        *(PadShortVec*)((u8*)pl + 0x14) = *(PadShortVec*)((u8*)pl + 0x438);
        *(PadLongVec*)((u8*)pl + 0x1C) = *(PadLongVec*)((u8*)pl + 0x428);
        *(PadShortVec*)((u8*)pl + 0x54) = *(PadShortVec*)((u8*)pl + 0x440);
        break;
    case 2:
        ((u8*)pl)[9] = 0xC;
        ((u8*)pl)[0xA] = 0;
        break;
    }
}

/* Action 0x10, standing through a message: plays animation 0x30, waits at step 1 until
 * something outside moves it to step 2, then plays 0x31 and returns to standing. The
 * message code (Talk_run) and scenes in stages 05, 08, 10 and 19 select it. The
 * message code ends it with step 2; the scenes set action 0 instead. */
void Pl_act_message_stand(PL_WORK* pl) {
    switch (*(u8*)&pl->xA) {
    case 0:
        Pl_anim_request(pl, 0x30, 0, 1);
        *(u8*)&pl->xA += 1;
        break;
    case 1:
        break;
    case 2:
        Pl_anim_request(pl, 0x31, 0, 1);
        *(u8*)&pl->xA += 1;
        break;
    case 3:
        if (*(s8*)((u8*)pl + 0xA7) == -1) {
            pl->x9 = 0;
            *(u8*)&pl->xA = 0;
        }
        break;
    }
}

/* Action 0x11: starts animation 0x33 once and stays in it. No C code found selects it. */
void Pl_act_anim_33(PL_WORK* pl) {
    if (*(u8*)&pl->xA == 0) {
        Pl_anim_request(pl, 0x33, 0, 1);
        *(u8*)&pl->xA += 1;
    }
}

/* Action 0x12: starts animation 0x34 once and stays in it. No C code found selects it. */
void Pl_act_anim_34(PL_WORK* pl) {
    if (*(u8*)&pl->xA == 0) {
        Pl_anim_request(pl, 0x34, 0, 1);
        *(u8*)&pl->xA += 1;
    }
}

/* Action 0x13, a reaction in a scene: starts animation 0x35 once and stays in it. A talk
 * scene in stages 05, 08, 10 and 19 (func_8010C4F0 in 10) selects it. */
void Pl_act_anim_35(PL_WORK* pl) {
    if (*(u8*)&pl->xA == 0) {
        Pl_anim_request(pl, 0x35, 0, 1);
        *(u8*)&pl->xA += 1;
    }
}

/* Action 0x14, a reaction in a scene: starts animation 0x36 once and stays in it. A talk
 * scene in stages 05, 08, 10 and 19 (func_8010C4F0 in 10) selects it. */
void Pl_act_anim_36(PL_WORK* pl) {
    if (*(u8*)&pl->xA == 0) {
        Pl_anim_request(pl, 0x36, 0, 1);
        *(u8*)&pl->xA += 1;
    }
}

#define kind (((u8*)pl)[0xB])

/* Input check of action 0, standing: starts whichever action the keys ask for (aim,
 * examine, jump, run, walk, turn, side step, dash) and fires the weapons. Side byte 0xB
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
    u16 held = pl->x11C;
    u16 pressed = pl->x11E;

    if (Pl_aim_try(pl) || Pl_examine_check(pl)) {
        pl->x44A = 0;
        return;
    }
    if (pressed & ((pl->x124 | pl->x126) | (pl->x12C | pl->x12E))) {
        kind = 0;
    }
    if ((held & (((pl->x124 | pl->x126) | (pl->x12C | pl->x12E)) | pl->x138 | (pl->x13A | pl->x13C) |
                 (pl->x128 | pl->x12A))) ||
        (((u8*)pl)[0x176] & 3)) {
        pl->x44A = 0;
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
            if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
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
/* Fires a weapon arm when its key (0x13A with weapon 0x171, 0x13C with weapon_right_no)
 * is held or queued in 0x176, the arm is free and it has ammo; a repeat shot asked for
 * in 0x177 (the key was still held as the last shot ended) is served first. `movement` is 0 standing, 1 running, 2 in a jump.
 * Returns 0 when nothing was started. */
s32 Pl_fire_try(PL_WORK* pl, s32 arg1);
/* On the ground with key 0x136 held and the weapon arm free, finds the nearest actor,
 * big actor, shot (kind under 0x80) or small object with a box just ahead. Stores it at
 * 0x184 (stage code reads it: talk or examine) and its distance at 0x182. Returns 1
 * when one is nearer than 0xD0. */
s32 Pl_examine_check(PL_WORK*);

/* Input check of action 1, walking forward or (side byte 0xB set) backward: leaves for a
 * shot, a jump, a run or the other walking direction; back to standing when no
 * movement key is held. */
void Pl_input_walk(PL_WORK* pl) {
    u16 pad = pl->x11C;

    if (Pl_examine_check(pl)) {
        return;
    }
    if (pad & (((*(u16*)((u8*)pl + 0x124) | *(u16*)((u8*)pl + 0x126))
                | (*(u16*)((u8*)pl + 0x12C) | *(u16*)((u8*)pl + 0x12E)))
               | *(u16*)((u8*)pl + 0x138)
               | (*(u16*)((u8*)pl + 0x13A) | *(u16*)((u8*)pl + 0x13C)))) {
        if (!((s32 (*)(PL_WORK*, s32))Pl_fire_try)(pl, 0)) {
            if (Pl_jump_try(pl) || Pl_run_fwd_try(pl) || Pl_run_back_try(pl, 0)) {
                return;
            }
            if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
                if (Pl_walk_fwd_try(pl) || Pl_walk_back_try(pl, 0)) {
                    return;
                }
                if (((u8*)pl)[0xB] != 0) {
                    if (pad & *(u16*)((u8*)pl + 0x124)) {
                        if (pad & *(u16*)((u8*)pl + 0x134)) {
                            return;
                        }
                        ((u8*)pl)[9] = 2;
                        *(u16*)((u8*)pl + 0xA) = 0;
                        ((u8*)pl)[0x112] = 0;
                        return;
                    }
                } else {
                    if (pad & *(u16*)((u8*)pl + 0x126)) {
                        if (pad & *(u16*)((u8*)pl + 0x134)) {
                            return;
                        }
                        ((u8*)pl)[9] = 2;
                        *(u16*)((u8*)pl + 0xA) = 0;
                        ((u8*)pl)[0x112] = 2;
                        return;
                    }
                }
            }
        }
    }
    ((u8*)pl)[9] = 0;
    *(u16*)((u8*)pl + 0xA) = 0;
}

/* Input check of action 2, running, by the direction run (0x112: 0 forward, 1 left, 2 back,
 * 3 right): changes to a running jump, another run, the walk or the face turn
 * (action 5), else keeps running or goes to the run's stop (step 5 of the action). Running forward with
 * no forward key returns to standing at once. A weapon key pressed while running back
 * is queued in 0x176 and ends the run. */
void Pl_input_run(PL_WORK* pl) {
    s32 Pl_run_left_try(PL_WORK*, s32);
    s32 Pl_run_right_try(PL_WORK*, s32);
    s32 Pl_run_jump_try(PL_WORK*);
    s32 Pl_trigger_halts_move(PL_WORK*);
    u16 pad = pl->x11C;
    s8 direction = *(s8*)&pl->x112;
    u16 pressed = pl->x11E;

    switch (direction) {
    case 0:
        if (pad & (((pl->x124 | pl->x126) | (pl->x12C | pl->x12E)) | pl->x138 | (pl->x13A | pl->x13C))) {
            Pl_fire_try(pl, 1);
            if (Pl_run_jump_try(pl) || Pl_walk_back_try(pl, 0) || Pl_run_back_try(pl, 0)) {
                return;
            }
            if (pad & pl->x124) {
                if (pad & pl->x134) {
                    pl->x9 = 1;
                    pl->xA = 0;
                }
                return;
            }
        }
        pl->x9 = 0;
        pl->xA = 0;
        Pl00_shot_enable_off(pl);
        return;
    case 1:
        if (!(pad & (((pl->x124 | pl->x126) | (pl->x12C | pl->x12E)) | pl->x138 | (pl->x13A | pl->x13C)))) {
            break;
        }
        if ((pad & (pl->x12C | pl->x12E)) == (pl->x12C | pl->x12E)) {
            break;
        }
        if (Pl_trigger_halts_move(pl)) {
            break;
        }
        Pl_fire_try(pl, 1);
        if (Pl_run_jump_try(pl)) {
            return;
        }
        if (!(pad & pl->x134)) {
            if (Pl_run_fwd_try(pl) || Pl_run_back_try(pl, 0) || Pl_run_right_try(pl, 0)) {
                return;
            }
            if (pad & pl->x12C) {
                return;
            }
        } else if (((u8*)&Game_work)[0x83] == 0) {
            if (pad & pl->x12C) {
                if (*(u8*)&pl->xA < 5) {
                    pl->x9 = 5;
                    pl->xA = 0;
                    Pl00_shot_enable_off(pl);
                }
                return;
            }
        }
        break;
    case 2:
        if (!(pad & (((pl->x124 | pl->x126) | (pl->x12C | pl->x12E)) | pl->x138 | (pl->x13A | pl->x13C)))) {
            break;
        }
        if (pressed & (pl->x13A | pl->x13C)) {
            if (pressed & pl->x13A) {
                ((u8*)pl)[0x176] = 2;
            } else {
                ((u8*)pl)[0x176] = 1;
            }
            break;
        }
        if (Pl_run_jump_try(pl)) {
            return;
        }
        if (!(pad & pl->x134)) {
            if (pad & pl->x126) {
                return;
            }
            if (Pl_run_fwd_try(pl) || Pl_run_left_try(pl, 0) || Pl_run_right_try(pl, 0)) {
                return;
            }
        } else if (((u8*)&Game_work)[0x83] == 0) {
            if (pad & pl->x126) {
                if (*(u8*)&pl->xA < 5) {
                    pl->x9 = 5;
                    pl->xA = 0;
                    Pl00_shot_enable_off(pl);
                }
                return;
            }
        }
        break;
    case 3:
        if (!(pad & (((pl->x124 | pl->x126) | (pl->x12C | pl->x12E)) | pl->x138 | (pl->x13A | pl->x13C)))) {
            break;
        }
        if ((pad & (pl->x12C | pl->x12E)) == (pl->x12C | pl->x12E)) {
            break;
        }
        if (Pl_trigger_halts_move(pl)) {
            break;
        }
        Pl_fire_try(pl, 1);
        if (Pl_run_jump_try(pl)) {
            return;
        }
        if (pad & pl->x134) {
            if (((u8*)&Game_work)[0x83] == 0) {
                if (pad & pl->x12E) {
                    if (*(u8*)&pl->xA < 5) {
                        pl->x9 = 5;
                        pl->xA = 0;
                        Pl00_shot_enable_off(pl);
                    }
                    return;
                }
            }
        } else {
            if (Pl_run_fwd_try(pl) || Pl_run_left_try(pl, 0) || Pl_run_back_try(pl, 0)) {
                return;
            }
            if (pad & pl->x12E) {
                return;
            }
        }
        break;
    }
    if (*(u8*)&pl->xA < 5) {
        *(u8*)&pl->xA = 5;
    }
}

/* Input check of action 3, the dash: before its step 3, letting go of the dash key (0x134)
 * ends it (sound 0x8F), into a jump if one is asked for, else standing. */
void Pl_input_dash(PL_WORK* pl) {
    u16 k = pl->x11C; /* preloaded so the lhu schedules above the first branch */
    if (*(u8*)&pl->xA < 3) {
        if ((k & pl->x134) == 0) {
            pl->x44A = 0;
            Sound_call(0x8F, 0, 0);
            if (Pl_jump_try(pl) == 0) {
                pl->x9 = 0;
                pl->xA = 0;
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
    u16 pad = pl->x11C;

    if (!Pl_arm_halts_turn(pl)) {
        if (pad & ((((pl->x124 | pl->x126) | (pl->x12C | pl->x12E)) | pl->x138 | (pl->x13A | pl->x13C))
                   | (pl->x128 | pl->x12A))) {
            if (((s32 (*)(PL_WORK*, s32))Pl_fire_try)(pl, 0) || Pl_jump_try(pl)) {
                return;
            }
            if (!Pl_trigger_halts_move(pl)) {
                if (Pl_run_left_try(pl, 0) || Pl_run_right_try(pl, 0) || Pl_run_fwd_try(pl)) {
                    return;
                }
                if (!(pl->x174 & 0xC0)) {
                    if (Pl_run_back_try(pl, 0)) {
                        return;
                    }
                }
            }
            if (!(pl->x174 & 0xC0) && *(s8*)((u8*)pl + 0x177) == 0) {
                if (Pl_walk_fwd_try(pl) || Pl_sidestep_try(pl, 0) || Pl_walk_back_try(pl, 0)) {
                    return;
                }
            }
            if (pad & (pl->x128 | pl->x12A)) {
                return;
            }
        }
    }
    pl->x9 = 0;
    pl->xA = 0;
}

/* Input check of action 5, the face turn: none. */
void Pl_input_act5_none(void) {}

/* Input check of action 6, the side step: keeps stepping while key 0x134 and a movement
 * key are held, unless both side-step keys are down; else back to standing. A shot,
 * jump, walk or run takes over. */
void Pl_input_sidestep(PL_WORK* pl) {
    u16 pad;
    s32 both;

    if ((((*(u16*)((u8*)pl + 0x124) | *(u16*)((u8*)pl + 0x126))
          | (*(u16*)((u8*)pl + 0x12C) | *(u16*)((u8*)pl + 0x12E)))
         | *(u16*)((u8*)pl + 0x138)
         | (*(u16*)((u8*)pl + 0x13A) | *(u16*)((u8*)pl + 0x13C))
         | (*(u16*)((u8*)pl + 0x130) | *(u16*)((u8*)pl + 0x132)))
        & (pad = pl->x11C)) {
        if (!((s32 (*)(PL_WORK*, s32))Pl_fire_try)(pl, 0)) {
            if (Pl_jump_try(pl) || Pl_walk_fwd_try(pl) || Pl_walk_back_try(pl, 0) || Pl_run_back_try(pl, 0)) {
                return;
            }
            both = *(u16*)((u8*)pl + 0x130) | *(u16*)((u8*)pl + 0x132);
            if ((pad & both) != both && (pad & *(u16*)((u8*)pl + 0x134))) {
                return;
            }
        }
    }
    ((u8*)pl)[9] = 0;
    *(u16*)((u8*)pl + 0xA) = 0;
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
        if (*(s8*)&pl->x74 == 0 && *(u8*)&pl->xA == 1) {
            if (Pl_flip_try(pl) != 0) {
                return;
            }
        }
        if (*(s8*)&pl->x112 != 2) {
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
    if (*(u8*)&pl->xA == 2) {
        Pl_flinch_flip_try();
    }
}

/* Input check of action 0xC, the knock-down: none. */
void Pl_input_act12_none(void) {}

s32 Obj_ground_height_get(void);

/* Input check of action 0xD, the ledge grab: at step 1, if the floor has come too close
 * under the player, lets go and falls (the same as Pl_fall_start, with a backward
 * speed of 0x2A).
 * x16/x44/x46/x48/x78 fall inside PL_WORK pad arrays -> byte-offset form. */
void Pl_input_ledge(PL_WORK *pl) {
    s32 v;

    if (*(u8 *)&pl->xA == 1) {
        s32 r;
        v = *(s16 *)((u8 *)pl + 0x16);
        r = Obj_ground_height_get() - 0x20;
        if (r - *(s16 *)(*(u8 **)((u8 *)pl + 0x78) + 0xA) < v) {
            pl->x9 = 7;
            pl->xA = 4;
            pl->x75 = 1;
            pl->x74 = 1;
            *(s16 *)((u8 *)pl + 0x44) = -0x2A;
            *(s16 *)((u8 *)pl + 0x46) = 0;
            *(s16 *)((u8 *)pl + 0x48) = 0;
            Pl00_shot_enable_on(pl);
            Pl_anim_request(pl, 0x12, 0, 1);
        }
    }
}

void Camera_aim_off(void);

/* Input check of action 0xE, aim mode: fires the weapons; once the aim key (0x140) is let
 * go and Game_work+0x83 is not 1, returns to standing and restores the camera. */
void Pl_input_aim(PL_WORK *pl) {
    u16 k = pl->x11C;

    Pl_fire_try(pl, 0);
    if (((u8 *)&Game_work)[0x83] != 1) {
        if (!(pl->x140 & k)) {
            pl->x9 = 0;
            pl->xA = 0;
            Camera_aim_off();
            pl->x108 = 0;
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

/* Starts walking forward (action 1, side 0) when the forward key and key 0x134 are both
 * held. Returns 1 if it did. */
s32 Pl_walk_fwd_try(PL_WORK* pl) {
    if (pl->x11C & pl->x124) {
        if (pl->x11C & pl->x134) {
            pl->x9 = 1;
            pl->xA = 0;
            return 1;
        }
    }
    return 0;
}

/* Starts walking backward (action 1, side 1) when the back key and key 0x134 are down.
 * With `pressed_only` set and no scene running, only newly pressed keys count. */
s32 Pl_walk_back_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->x11C;
    } else {
        keys = pl->x11E;
    }
    if (keys & pl->x126) {
        if (keys & pl->x134) {
            pl->x9 = 1;
            pl->xA = 0x100;
            return 1;
        }
    }
    return 0;
}

/* Starts running forward (action 2, direction 0) when the forward key is held without key
 * 0x134. The old direction is kept in 0x113. */
s32 Pl_run_fwd_try(PL_WORK* pl) {
    u8 facing;

    if ((pl->x11C & pl->x124) && !(pl->x11C & pl->x134)) {
        facing = pl->x112;
        pl->x9 = 2;
        pl->xA = 0;
        pl->x112 = 0;
        pl->x113 = facing;
        return 1;
    }
    return 0;
}

/* Starts running to the left (action 2, direction 1) when side key 0x12C is down,
 * without its pair 0x12E or key 0x134. `pressed_only` as in Pl_walk_back_try. */
s32 Pl_run_left_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys, m0, m1;
    u8 facing;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->x11C;
    } else {
        keys = pl->x11E;
    }
    m0 = pl->x12C;
    m1 = pl->x12E;
    if ((keys & (m0 | m1)) != (m0 | m1)) {
        if (keys & m0) {
            if (!(keys & pl->x134)) {
                facing = pl->x112;
                pl->x9 = 2;
                pl->xA = 0;
                pl->x112 = 1;
                pl->x113 = facing;
                return 1;
            }
        }
    }
    return 0;
}

/* Starts running to the right (action 2, direction 3) when side key 0x12E is
 * down, without its pair 0x12C or key 0x134. `pressed_only` as in Pl_walk_back_try. */
s32 Pl_run_right_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys, m0, m1;
    u8 facing;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->x11C;
    } else {
        keys = pl->x11E;
    }
    m0 = pl->x12C;
    m1 = pl->x12E;
    if ((keys & (m0 | m1)) != (m0 | m1)) {
        if (keys & m1) {
            if (!(keys & pl->x134)) {
                facing = pl->x112;
                pl->x9 = 2;
                pl->xA = 0;
                pl->x112 = 3;
                pl->x113 = facing;
                return 1;
            }
        }
    }
    return 0;
}

/* Starts running backward (action 2, direction 2) when the back key is down without key
 * 0x134. `pressed_only` as in Pl_walk_back_try. */
s32 Pl_run_back_try(PL_WORK* pl, s32 pressed_only) {
    u16 keys;
    u8 t;

    if (Scene_work.active != 0 || pressed_only == 0) {
        keys = pl->x11C;
    } else {
        keys = pl->x11E;
    }
    if ((keys & pl->x126) && !(keys & pl->x134)) {
        t = pl->x112;
        pl->x9 = 2;
        pl->xA = 0;
        pl->x112 = 2;
        pl->x113 = t;
        return 1;
    }
    return 0;
}

/* Starts the dash (action 3) once key 0x134 has been held for 9 calls in a row, if option
 * bit 2 of 0x16B is set (probably the jet skates are worn) and 0x44B is 0. */
s32 Pl_dash_try(PL_WORK* pl) {
    u8 count;

    if ((pl->x11C & pl->x134) && (pl->x16B & 2)) {
        count = pl->x44A + 1;
        pl->x44A = count;
        if (count < 9) {
            return 0;
        }
        if (pl->x44B != 0) {
            return 0;
        }
        pl->x9 = 3;
        pl->xA = 0;
        return 1;
    }
    pl->x44A = 0;
    return 0;
}

/* Starts turning in place (action 4) when a turn key (0x128 or 0x12A) is held. */
s32 Pl_turn_try(PL_WORK* pl) {
    if (pl->x11C & (pl->x128 | pl->x12A)) {
        pl->x9 = 4;
        pl->xA = 0;
        return 1;
    }
    return 0;
}

/* Starts a side step (action 6) when key 0x134 and a side-step key (0x130 or 0x132) are
 * down. `keys` comes in as the pressed-only flag of Pl_walk_back_try and is then reused
 * for the keys read. */
s32 Pl_sidestep_try(PL_WORK* pl, s32 keys) {
    if (Scene_work.active != 0 || keys == 0) {
        keys = pl->x11C;
    } else {
        keys = pl->x11E;
    }
    if (pl->x134 & keys) {
        if (keys & (pl->x130 | pl->x132)) {
            pl->x9 = 6;
            pl->xA = 0;
            return 1;
        }
    }
    return 0;
}

/* Starts a standing jump (action 7) when the jump key is newly pressed. */
s32 Pl_jump_try(PL_WORK* pl) {
    if (pl->x11E & pl->x138) {
        pl->x9 = 7;
        pl->xA = 0;
        return 1;
    }
    return 0;
}

/* Starts a running jump (action 8) when the jump key is newly pressed. */
s32 Pl_run_jump_try(PL_WORK* pl) {
    if (pl->x11E & pl->x138) {
        pl->x9 = 8;
        pl->xA = 0;
        return 1;
    }
    return 0;
}

/* Starts a side flip (action 9) toward whichever one of the two turn keys is held; does
 * nothing when neither or both are. */
s32 Pl_flip_try(PL_WORK* pl) {
    u16 m0 = pl->x128;
    u16 m1 = pl->x12A;
    u16 k = pl->x11C & (m0 | m1);

    if (k == m0) {
        pl->x9 = 9;
        pl->xA = 0;
        return 1;
    }
    if (k == m1) {
        pl->x9 = 9;
        pl->xA = 0x100;
        return 1;
    }
    return 0;
}

/* Flips out of a flinch: on a new jump press starts action 9, to the side named by the
 * held turn or side keys, or at random when they name none or both. */
s32 Pl_flinch_flip_try(pl) /* K&R: caller Pl_input_flinch passes the leftover $a0 */
PL_WORK *pl;
{
    u16 k = pl->x11C;
    s32 a;
    s32 b;
    s32 g2;
    u16 m;

    m = pl->x11E;
    if (!(m & pl->x138)) {
        return 0;
    }
    a = (k & (pl->x12A | pl->x12E)) == 0;
    g2 = k & (pl->x128 | pl->x12C);
    b = g2 == 0;
    if (a != b) {
        if (g2 != 0) {
            pl->x9 = 9;
            pl->xA = 0;
        } else {
            pl->x9 = 9;
            pl->xA = 0x100;
        }
    } else if (rand() & 1) {
        pl->x9 = 9;
        pl->xA = 0;
    } else {
        pl->x9 = 9;
        pl->xA = 0x100;
    }
    *(u8 *)((u8 *)pl + 0x168) = 0;
    *(u8 *)((u8 *)pl + 0x169) = 0;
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

    v = *(PadShortVec*)((u8*)pl + 0x14);
    w = v;
    if (*(s8*)((u8*)pl + 0x74) != 0 && *(s16*)((u8*)pl + 0x46) > 0) {
        y = *(s16*)((u8*)pl + 0x16);
        top = ((s32 (*)(PL_WORK*))Obj_ground_height_get)(pl) - 0x30;

        if (top - *(s16*)(*(u8**)((u8*)pl + 0x78) + 0xA) >= y) {
            dist = Obj_wall_ahead_get(pl);
            dir = (*(s16*)((u8*)pl + 0x56) - *(s16*)((u8*)pl + 0x116) + 0x200) >> 10;
            quad = dir & 3;
            if (dir & 1) {
                dist -= *(s16*)0x1F8000C0;
                w.vz += *(u16*)((*(u8**)((u8*)pl + 0x78)) + 4);
                v.vz += *(u16*)((*(u8**)((u8*)pl + 0x78)) + 6);
                d.vx = dist;
                d.vz = 0;
                if (dir & 2) {
                    n = v.vx + 1;
                    n += (*(u16*)((*(u8**)((u8*)pl + 0x78)) + 2) + dist);
                    w.vx = v.vx = n;
                } else {
                    n = v.vx - 1;
                    n += (*(u16*)((*(u8**)((u8*)pl + 0x78)) + 0) + dist);
                    w.vx = v.vx = n;
                }
            } else {
                dist -= *(s16*)0x1F8000C4;
                w.vx += *(u16*)((*(u8**)((u8*)pl + 0x78)) + 0);
                v.vx += *(u16*)((*(u8**)((u8*)pl + 0x78)) + 2);
                d.vx = 0;
                d.vz = dist;
                if (dir & 2) {
                    n = v.vz + 1;
                    n += (*(u16*)((*(u8**)((u8*)pl + 0x78)) + 6) + dist);
                    w.vz = v.vz = n;
                } else {
                    n = v.vz - 1;
                    n += (*(u16*)((*(u8**)((u8*)pl + 0x78)) + 4) + dist);
                    w.vz = v.vz = n;
                }
            }
            if ((dist >= 0 ? dist : -dist) <= 0x40) {
                w.vy -= 0x98;
                v.vy -= 0x98;
                h = Map_ground_height_box_get(&w, 0, 0, ((u8*)pl)[1]);
                if (h == Map_ground_height_box_get(&v, 0, 0, ((u8*)pl)[1])) {
                    if (h < *(s16*)((u8*)pl + 0x16) - 0x68) {
                        if (h <= *(s16*)((u8*)pl + 0x16) - 0x98) {
                            return 0;
                        }
                        *(u16*)((u8*)pl + 0x14) += d.vx;
                        *(u16*)((u8*)pl + 0x18) += d.vz;
                        *(s16*)((u8*)pl + 0x16) = h + 0x98;
                        *(s32*)((u8*)pl + 0x20) = (h + 0x98) << 16;
                        *(s16*)((u8*)pl + 0x56) = quad << 10;
                        *(s16*)((u8*)pl + 0x116) = 0;
                        ((u8*)pl)[0x112] = 0;
                        Camera_command_set(Pl_camera_command);
                        ((u8*)pl)[9] = 0xD;
                        *(u16*)((u8*)pl + 0xA) = quad << 8;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Starts aim mode (action 0xE) when the aim key (0x140) is held or Game_work+0x83 is 1. */
s32 Pl_aim_try(PL_WORK* pl) {
    u16 k = pl->x11C;

    if ((((u8*)&Game_work)[0x83] == 1) || (k & pl->x140)) {
        pl->x9 = 0xE;
        pl->xA = 0;
        return 1;
    }
    return 0;
}

/* Starts action 5 (the face turn) when key 0x13E is held. No C code
 * calls it. */
s32 Pl_face_turn_key_try(PL_WORK* pl) {
    if (pl->x11C & pl->x13E) {
        pl->x9 = 5;
        pl->xA = 0;
        return 1;
    }
    return 0;
}

/* Fires the weapon in the left or the right hand when its button asks for it. Returns 1
 * when a shot was started. */
s32 Pl_fire_try(PL_WORK* pl, s32 movement) {
    typedef struct {
        u8 x0[0x4F4];
        struct {
            u8 x0[6];
            s16 shots; /* 0x4FA */
        } weapons[2];
    } Arms_80040B68;
    typedef struct {
        u8 kind;
        u8 x1[11];
    } WeaponStat_80040B68;
    extern WeaponStat_80040B68 Weapon_stat_tbl[];
    s32 Pl_arm_fire_start(PL_WORK*, s16, s16, s16);
    s32 Shot_weapon_ready();
    u16 pad = pl->x11C;
    s16 moving = movement;
    s32 right = Weapon_stat_tbl[pl->weapon_right_no].kind;
    s32 left = Weapon_stat_tbl[pl->x171].kind;

    if (!(pl->x174 & 0xC0)) {
        if ((*(s8*)((u8*)pl + 0x177) == 1
             && ((pad & pl->x13A) || (((u8*)pl)[0x176] & 3) == 2)
             && (((u8*)pl)[0x175] & 5) == 5
             && Pl_arm_fire_start(pl, 0, moving, left))
            || (*(s8*)((u8*)pl + 0x177) == 2
                && ((pad & pl->x13C) || (((u8*)pl)[0x176] & 3) == 1)
                && (((u8*)pl)[0x175] & 3) == 3
                && Shot_weapon_ready()
                && Pl_arm_fire_start(pl, 2, moving, right))) {
            *(s16*)((u8*)pl + 0x178) = 1;
            ((u8*)pl)[0x177] = 0;
            ((u8*)pl)[0x176] = 0;
            return 1;
        }
        if (((pad & pl->x13A) || (((u8*)pl)[0x176] & 3) == 2)
            && ((Arms_80040B68*)pl)->weapons[pl->x171].shots > 0
            && (((u8*)pl)[0x175] & 5) == 5) {
            ((u8*)pl)[0x176] = 0;
            return Pl_arm_fire_start(pl, 4, moving, left);
        }
        if (((pad & pl->x13C) || (((u8*)pl)[0x176] & 3) == 1)
            && ((Arms_80040B68*)pl)->weapons[pl->weapon_right_no].shots > 0
            && (((u8*)pl)[0x175] & 3) == 3
            && Shot_weapon_ready()) {
            ((u8*)pl)[0x176] = 0;
            return Pl_arm_fire_start(pl, 6, moving, right);
        }
    }
    ((u8*)pl)[0x176] = 0;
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
            pl->x9 = 0;
            pl->xA = 0;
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

#define mv ((PlayerMove *)pl)
/* Puts the weapon arm in one of eight firing states: sets the arm flags (0x174).
 * States 4 to 7 also pick the arm animation by weapon and restart the second track. */
s32 Pl_arm_state_set(PL_WORK *pl, s16 arm) {
    extern s32 Pl_arm_left_anim_get();
    extern s32 Pl_arm_right_anim_get();

    switch (arm) {
    case 0:
        mv->armFlags = -0x7A;
        return;
    case 1:
        mv->armFlags = -0x7E;
        return;
    case 2:
        mv->armFlags = 0x45;
        return;
    case 3:
        mv->armFlags = 0x41;
        return;
    case 4:
        mv->armFlags = -0x7A;
        mv->armAnim = Pl_arm_left_anim_get(pl);
        break;
    case 5:
        mv->armFlags = -0x7E;
        mv->armAnim = Pl_arm_left_anim_get(pl);
        break;
    case 6:
        mv->armFlags = 0x45;
        mv->armAnim = Pl_arm_right_anim_get(pl);
        break;
    case 7:
        mv->armFlags = 0x41;
        mv->armAnim = Pl_arm_right_anim_get(pl);
        break;
    }
    mv->x178 = 0;
    mv->x105 = 0;
    mv->armFrame = 0;
    if (!(mv->armFlags & 4) && mv->anim == mv->lastAnim) {
        Pl_anim_request(pl, mv->armAnim, 0, 1);
    }
}
#undef mv

extern u8 Pl_arm_pose_tbl[]; // weapon stride-12 stat table, level column

/* Whether the weapon arm allows a run to start: it is free, or its animation has passed
 * the frame the weapon's table gives (Pl_arm_pose_tbl). */
s32 Pl_arm_run_check(PL_WORK* pl) {
    s32 c = pl->x174 & 0xC0;

    if (c == 0) {
        goto ret1;
    }
    if (c == 0x40) {
        if ((u32)pl->x100 > Pl_arm_pose_tbl[pl->weapon_right_no * 12]) {
            return 1;
        }
    }
    if (c != 0x80) {
        return 0;
    }
    if ((u32)pl->x100 > Pl_arm_pose_tbl[pl->x171 * 12]) {
    ret1:
        return 1;
    }
    return 0;
}

extern u8 Weapon_stat_tbl[]; // weapon stride-12 stat table, +4 column

/* Whether a held weapon key belongs to a weapon that cannot be used on the move (stat
 * byte +4 is 0), so no movement may start. */
s32 Pl_trigger_halts_move(PL_WORK* pl) {
    u16 k = pl->x11C;

    if (k & pl->x13C) {
        if (Weapon_stat_tbl[pl->weapon_right_no * 12] == 0) {
            goto ret1;
        }
    }
    if (!(k & pl->x13A)) {
        return 0;
    }
    if (Weapon_stat_tbl[pl->x171 * 12] == 0) {
    ret1:
        return 1;
    }
    return 0;
}

extern u8 Weapon_arm_move_tbl[]; // weapon stride-12 stat table, +5 column

/* Whether the busy weapon arm holds the player in place (stat byte +5 of its weapon is 0). */
s32 Pl_arm_halts_move(PL_WORK* pl) {
    s32 c = pl->x174 & 0xC0;

    if (c == 0x40) {
        if (Weapon_arm_move_tbl[pl->weapon_right_no * 12] == 0) {
            goto ret1;
        }
    }
    if (c != 0x80) {
        return 0;
    }
    if (Weapon_arm_move_tbl[pl->x171 * 12] == 0) {
    ret1:
        return 1;
    }
    return 0;
}

extern u8 Weapon_arm_turn_tbl[]; // weapon stride-12 stat table, +6 column

/* Whether the busy weapon arm stops the player turning (stat byte +6 of its weapon is 0). */
s32 Pl_arm_halts_turn(PL_WORK* pl) {
    s32 c = pl->x174 & 0xC0;

    if (c == 0x40) {
        if (Weapon_arm_turn_tbl[pl->weapon_right_no * 12] == 0) {
            goto ret1;
        }
    }
    if (c != 0x80) {
        return 0;
    }
    if (Weapon_arm_turn_tbl[pl->x171 * 12] == 0) {
    ret1:
        return 1;
    }
    return 0;
}

#include "stage_hit_vec.h"

/* While the talk or examine key (0x136) is held on the ground, finds the nearest object with
 * a box just ahead of the player and keeps it at 0x184 and its distance at 0x182. Returns 1
 * when one is near enough (under 0xD0). Not while the weapon arm is busy or the camera moves. */
s32 Pl_examine_check(PL_WORK* pl) {
    typedef struct {
        u8 flags;
        u8 x1;
        u8 kind;
        u8 x3[0xD];
        s16* box;       /* 0x10 */
        s16 pos[4];     /* 0x14 */
        u16 fixed[6];   /* 0x1C */
        u8 x28[0x10];
        u16 x38[6];     /* 0x38 */
        u8 x44[0x10];
        HitShortVec rot; /* 0x54 */
    } Solid_800411DC;
    typedef struct {
        u8 x0[0x56];
        s16 yaw;        /* 0x56 */
        u8 x58[0x1C];
        s8 airborne;    /* 0x74 */
        u8 x75[0xC1];
        u16 pushMask;   /* 0x136 */
    } Runner_800411DC;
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

#define RUNNER ((Runner_800411DC*)pl)
#define SOLID ((Solid_800411DC*)object)
    if (Camera_in_move()) {
        return 0;
    }
    if (pl->x174 & 0xC0) {
        return 0;
    }
    if (*(s8*)((u8*)pl + 0x177) != 0) {
        return 0;
    }
    pad = pl->x11C;
    rot.vx = rot.vy = rot.vz = 0;
    nearest = 0x7FFF;
    *(s16*)0x1F800100 = rsin(RUNNER->yaw);
    *(s16*)0x1F800102 = rcos(RUNNER->yaw);
    if ((pad & RUNNER->pushMask) && RUNNER->airborne == 0) {
        for (object = (u8*)Actor_pool, i = 0; i < 0x10; i++, object += 0x3C0) {
            if ((SOLID->flags & 3) == 3 && SOLID->box != 0) {
                distance = Pl_front_box_check(pl, SOLID->pos, &SOLID->rot, SOLID->box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        for (object = (u8*)Big_actor_pool, i = 0; i < 4; i++, object += 0x5A4) {
            if ((SOLID->flags & 3) == 3 && SOLID->box != 0) {
                distance = Pl_front_box_check(pl, SOLID->pos, &SOLID->rot, SOLID->box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        for (object = (u8*)Shot_pool, i = 0; i < 0x20; i++, object += 0x10C) {
            if ((SOLID->flags & 3) == 3 && SOLID->kind < 0x80 && SOLID->box != 0) {
                distance = Pl_front_box_check(pl, SOLID->pos, &SOLID->rot, SOLID->box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        for (part = Small_obj_pool, i = 0, object = (u8*)part; i < 0x20; i++, object += 0x50, part++) {
            u8 flags = part->b[0];

            if ((flags & 3) == 3 && SOLID->box != 0) {
                if (flags & 4) {
                    pos[0] = *(u16*)(object + 0x38);
                    pos[1] = *(u16*)(object + 0x3A);
                    pos[2] = *(u16*)(object + 0x3C);
                } else {
                    pos[0] = *(u16*)(object + 0x1C);
                    pos[1] = *(u16*)(object + 0x1E);
                    pos[2] = *(u16*)(object + 0x20);
                }
                distance = Pl_front_box_check(pl, pos, &rot, SOLID->box);
                if (distance != 0 && distance < nearest) {
                    nearest = distance;
                    found = object;
                }
            }
        }
        if (nearest < 0xD0) {
            *(s16*)((u8*)pl + 0x182) = nearest;
            *(u8**)((u8*)pl + 0x184) = found;
            return 1;
        }
    }
    *(u8**)((u8*)pl + 0x184) = 0;
    return 0;
#undef SOLID
#undef RUNNER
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

        v.vx = *(u16*)((u8*)pl + 0x14) - (*(s16*)0x1F800100 * d) / 4096;
        v.vz = *(u16*)((u8*)pl + 0x18) - (*(s16*)0x1F800102 * d) / 4096;
        v.vy = *(u16*)((u8*)pl + 0x16);
        u.vx = a.vx >> 16;
        u.vy = a.vy >> 16;
        u.vz = a.vz >> 16;
        if (u.vx >= v.vx - r - x1 && v.vx + r - x0 >= u.vx
            && u.vz >= v.vz - r - z1 && v.vz + r - z0 >= u.vz
            && u.vy >= v.vy - box[5] && v.vy - box[4] >= u.vy) {
            return Vec_distance_xz((u8*)pl + 0x14, &u);
        }
    }
    return 0;
}

/* Applies the hit recorded for the player (0x188): damage cut by armour (0x16C quarters),
 * the side it came from, then the reaction. Life and the knock-down total (0x73) only change
 * while the life shield is down or broken (Pl_shield_drop_try, Pl_shield_broken_check); otherwise the hit
 * only drops the shield. Bit 0x1000000 drops the shield first, bit 0x40000000 breaks it.
 * A total over (0x16A + 1) * 16 knocks down, anything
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
    hit = *(s32*)((u8*)pl + 0x188);
    from = (s16*)((u8*)pl + 0x190);
    damage = hit & 0xFFFFFF;
    if (damage != 0 || (hit & 0x1000000)) {
        /* Written as a local because the plain constant lets the compiler join
           the two tests of damage earlier than the original did. */
        s32 least = 1;

        if (damage != 0) {
            damage -= (damage * *(s8*)((u8*)pl + 0x16C)) >> 2;
            if (damage == 0) {
                damage = least;
            }
        }
        if (*(s8*)((u8*)pl + 0x71) <= 0) {
            if (*(s8*)((u8*)pl + 0x71) == 0) {
                if (from[3] != 0) {
                    angle = Vec_heading(from, (s16*)((u8*)pl + 0x14));
                } else {
                    angle = ratan2(from[0], from[2]) + 0x800;
                }
                ((u8*)pl)[0x71] = ((u32)((angle - *(s16*)&pl->x56 + *(s16*)&pl->x116 + 0x200) & 0xFFF) >> 10) + 1;
            } else if ((*(s8*)((u8*)pl + 0x71) & 0x7F) == 1) {
                pl->x116 += 0x800;
            }
            switch (((u8*)pl)[0x71] & 0x7F) {
            case 2:
                pl->x112 = (pl->x112 + 1) & 3;
                pl->x116 += 0x400;
                break;
            case 4:
                pl->x112 = (pl->x112 - 1) & 3;
                pl->x116 -= 0x400;
                break;
            }
        }
        pl->x174 = 0;
        ((u8*)pl)[0x177] = 0;
        if (hit & 0x1000000) {
            Pl_shield_drop_try(damage);
        }
        if (hit & 0x40000000) {
            Pl_shield_break();
        }
        if (Pl_shield_drop_try(0) || Pl_shield_broken_check()) {
            if (*(s16*)&pl->life > 0) {
                *(s16*)&pl->life -= damage;
                if (*(s16*)&pl->life <= 0) {
                    pl->life = 0;
                    Pl_shield_break();
                }
            } else {
                *(s16*)&pl->life -= damage;
            }
            *(s8*)((u8*)pl + 0x73) += damage;
            if (*(s8*)((u8*)pl + 0x73) > (*(s8*)((u8*)pl + 0x16A) + 1) << 4) {
                pl->x9 = 0xC;
                *(u8*)&pl->xA = 1;
            } else {
                Pl_hurt_action_set(pl, hit);
            }
        } else {
            if (*(s16*)&pl->life > 0) {
                Pl_shield_drop_try(damage);
            } else {
                Pl_shield_break();
            }
            Pl_hurt_action_set(pl, hit);
        }
        turn = rand() & 0x100;
        yaw = pl->x56 - 0x80;
        pl->x56 = yaw + turn;
        if ((((u8*)pl)[0x71] & 0x7F) == 1) {
            ((u8*)pl)[0xB] = 1;
        } else {
            ((u8*)pl)[0xB] = 0;
        }
    } else {
        if (pl->x9 != 0xB && pl->x9 != 0xC) {
            *(s8*)((u8*)pl + 0x73) -= 4;
            if (*(s8*)((u8*)pl + 0x73) < 0) {
                ((u8*)pl)[0x73] = 0;
            }
        }
    }
}

/* Picks the reaction to a hit and sets it as the action: knock-down (0xC) when airborne,
 * out of life (0 or less) or the hit word has a bit of 0x41000000, else flinch (0xB). A
 * flinch still in its first two steps is left to run. */
s32 Pl_hurt_action_set(PL_WORK* pl, s32 hit) {
    s32 action;
    if (*(s8*)&pl->x74 != 0) action = 0xC;
    else if (hit & 0x41000000) action = 0xC;
    else if (*(s16*)&pl->life <= 0) action = 0xC;
    else if (pl->x9 == 0xB && *(u8*)&pl->xA < 2) return 0xB; /* action assigned only after the compares — keeps action dead there so it lands in $v0 */
    else action = 0xB;
    pl->x9 = action;
    *(u8*)&pl->xA = 0;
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
    *(PL_BLK8*)((u8*)pl + 0x5C) = *(PL_BLK8*)((u8*)pl + 0x54);
    *((u8*)pl + 0xAD) = *((u8*)pl + 0xAC);
    *(u16*)((u8*)pl + 0xB2) = pl->life;
    pl->x75 = pl->x74;
    *((u8*)pl + 0x77) = *((u8*)pl + 0x76);
    Obj_map_collide(pl);
    /* 0x14 block is align 1 (lwl/lwr), the 0x1C block is align 4 (lw/sw);
       two separate copies, both +0x18 -- Obj_map_collide takes pl+0x14 and
       pl+0x2C as a current/backup pair. */
    *(PL_BLK8*)((u8*)pl + 0x2C) = *(PL_BLK8*)((u8*)pl + 0x14);
    *(PL_BLK16*)((u8*)pl + 0x34) = *(PL_BLK16*)((u8*)pl + 0x1C);
    if (pl->x9 == 0) {
        Game_work.routine_0 = 9;
        Game_work.x1 = 0;
        pl->x9++;
    }
}

void Obj_mover_add(PL_WORK*);

/* Mode 3 of a player, scripted: saves the pose once, then each frame puts the player at
 * the saved position and angle, which stage code moves, and plays the animation written at
 * 0x448 (0xFF for none). Stage code and the door code (Sce_exit_scene_walk) set this mode. Here
 * byte 9 is the step: set to 1 it keeps the saved pose as it is, set to 3 it returns to
 * mode 1. */
void Pl_mode_scripted(PL_WORK* pl) {
    switch (((u8*)pl)[9]) {
    case 0:
        *(PadShortVec*)((u8*)pl + 0x438) = *(PadShortVec*)((u8*)pl + 0x14);
        *(PadLongVec*)((u8*)pl + 0x428) = *(PadLongVec*)((u8*)pl + 0x1C);
        *(PadShortVec*)((u8*)pl + 0x440) = *(PadShortVec*)((u8*)pl + 0x54);
        ((u8*)pl)[0x448] = 0xFF;
    case 1:
        Pl00_shot_enable_off(pl);
        ((u8*)pl)[0xBD] = 0x40;
        ((u8*)pl)[9] = 2;
    case 2:
        *(PadShortVec*)((u8*)pl + 0x2C) = *(PadShortVec*)((u8*)pl + 0x14);
        *(PadLongVec*)((u8*)pl + 0x34) = *(PadLongVec*)((u8*)pl + 0x1C);
        *(PadShortVec*)((u8*)pl + 0x5C) = *(PadShortVec*)((u8*)pl + 0x54);
        ((u8*)pl)[0xAD] = ((u8*)pl)[0xAC];
        *(PadShortVec*)((u8*)pl + 0x14) = *(PadShortVec*)((u8*)pl + 0x438);
        *(PadLongVec*)((u8*)pl + 0x1C) = *(PadLongVec*)((u8*)pl + 0x428);
        *(PadShortVec*)((u8*)pl + 0x54) = *(PadShortVec*)((u8*)pl + 0x440);
        ((u8*)pl)[0xBD] &= 0xF7;
        {
            u8 next = ((u8*)pl)[0x448];
            u8 now;

            if (next != 0xFF) {
                now = ((u8*)pl)[0xAC];
                if (now != next) {
                    Pl_anim_request(pl, next, 0, 1);
                    ((u8*)pl)[0x448] = 0xFF;
                } else if (*(s8*)((u8*)pl + 0xA7) == -1) {
                    Pl_anim_request(pl, now, 0, 1);
                    ((u8*)pl)[0x448] = 0xFF;
                }
            }
        }
        if (*(s8*)((u8*)pl + 0xA6) & 0x80) {
            Sound_call(0x90, 0, 0);
        }
        break;
    case 3:
        Pl00_shot_enable_on(pl);
        *(s32*)((u8*)pl + 8) = 1;
        ((u8*)pl)[0xBD] = 8;
        break;
    }
    Obj_mover_add(pl);
}

/* Asks for animation `anim` on the main track, from step `start`; Pl_update starts it
   after the action has run. Without `restart`, does nothing if it was already playing
   last frame. Changing between animations 1 and 0xC carries the cycle's phase over.

   xA4/xAC/xAD fall inside PL_WORK pad arrays -> byte-offset form.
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
        *(u8 *)((u8 *)pl + 0xAD) = 0xFF;
    } else if ((u8)anim == *(u8 *)((u8 *)pl + 0xAD)) {
        return;
    }
    /* case 0xC first: its body must fall through from the 2-leg beq dispatch */
    switch ((u8)anim) {
    case 0xC:
        if (*(u8 *)((u8 *)pl + 0xAD) == 1) {
            start = *(u8 *)((u8 *)pl + 0xA4) * 2 + 4;
            if (start >= 0x20) {
                start -= 0x20;
            }
        }
        break;
    case 1:
        if (*(u8 *)((u8 *)pl + 0xAD) == 0xC) {
            start = *(u8 *)((u8 *)pl + 0xA4) - 4;
            if (start < 0) {
                start += 0x20;
            }
            start >>= 1;
        }
        break;
    }
    *(u8 *)((u8 *)pl + 0xAC) = anim;
    *(u8 *)((u8 *)pl + 0xA4) = start;
}

void Obj_move_by_heading(PL_WORK *, s16, s16, s16);

/* Moves the player by forward, up and side amounts relative to the way the body faces,
 * which is the heading less the offset at 0x116: Obj_move_by_heading with that offset. */
void Pl_move_by_heading(PL_WORK *pl, s16 x, s16 y, s16 z) {
    pl->x56 -= pl->x116;
    Obj_move_by_heading(pl, x, y, z);
    pl->x56 += pl->x116;
}

/* Ramps the pitch speed (0x10C) by `accel` up to `limit`, upward while `up_key` is held and
 * downward otherwise, and adds it to the pitch (0x108), kept within -0x200..0x200. */
void Pl_aim_pitch_ramp(PL_WORK*, s32, s32, s32);

/* Aim mode's manual pitch: while the forward or back key is held, steps the pitch at
 * 0x108; Game_work+0x55 picks which of the two raises it. No key stops the motion. */
void Pl_aim_pitch_keys(PL_WORK* pl, s32 accel, s32 limit) {
    u16 forward = *(u16*)((u8*)pl + 0x124);
    u16 back = *(u16*)((u8*)pl + 0x126);

    if (pl->x11C & (forward | back)) {
        Pl_aim_pitch_ramp(pl, accel, limit, Game_work.x54[1] ? back : forward);
    } else {
        *(u16*)((u8*)pl + 0x10C) = 0;
    }
}

/* Sibling of Pl_turn_ramp (same file, already matched) - identical skeleton on
   x10C/x108 instead of xB4/x56, no return value, and a +-0x200 clamp instead of
   the & 0xFFF wrap.
   The two HImode locals are load-bearing (LESSONS 2026-07-11): `v` buys the
   otherwise unexplained `addiu $sp,-0x10` frame plus the `lh` + `move $v1,$v0`
   copy in each arm, and `w` is what turns the post-store re-read of x108 into
   `sll 16 / sra 16` on the value still in $v0 rather than a reload.
   x108/x10C are u16, so the accumulate loads are `lhu`; the compares are signed
   only because they run through `w`/`v`.
   `w = -0x200; pl->x108 = w;` (NOT `pl->x108 = -0x200;`) is required: assigning
   the constant straight to the u16 member folds it to 0xFE00 and emits
   `ori $v0,$zero,0xFE00`; routing it through the s16 local keeps it signed and
   gives the original's `addiu $v0,$zero,-0x200`.
   `-limit` written inline at both use sites keeps the `negu` AFTER the sll/sra. */
void Pl_aim_pitch_ramp(PL_WORK *pl, s32 accel, s32 limit, s32 up_key) {
    s16 v;
    s16 w;

    if (pl->x11C & up_key) {
        v = (s16)pl->x10C;
        if (v < 0) {
            pl->x10C = 0;
        } else {
            v += accel;
            pl->x10C = v;
            if (v > limit) {
                pl->x10C = limit;
            }
        }
        w = pl->x108 + pl->x10C;
        pl->x108 = w;
        if (w > 0x200) {
            pl->x108 = 0x200;
        }
    } else {
        v = (s16)pl->x10C;
        if (v > 0) {
            pl->x10C = 0;
        } else {
            v -= accel;
            pl->x10C = v;
            if (v < -limit) {
                pl->x10C = -limit;
            }
        }
        w = pl->x108 + pl->x10C;
        pl->x108 = w;
        if (w < -0x200) {
            w = -0x200;
            pl->x108 = w;
        }
    }
}

s32 Pl_turn_keys_value(PL_WORK* pl, s32 a1, s32 a2) __asm__("Pl_turn_keys");

/* Turns the player with the two turn keys: while exactly one is held, ramps the turn speed
 * (see Pl_turn_ramp) and returns 1 or 2; otherwise stops turning and returns 0.
 * Declared through an __asm__ label because other callers here use a void prototype. */
s32 Pl_turn_keys_value(PL_WORK* pl, s32 accel, s32 limit) {
    s32 keys = *(u16*)((u8*)pl + 0x128);
    s32 positive = *(u16*)((u8*)pl + 0x12A);
    s32 ret = 0;
    s32 held;

    keys |= positive;
    held = pl->x11C & keys;
    if (held && held != keys) {
        ret = Pl_turn_ramp(pl, accel, limit, positive);
    } else {
        *(u16*)((u8*)pl + 0xB4) = 0;
    }
    return ret;
}

/* Aim mode's turn: like Pl_turn_keys but the side keys turn too. A non-zero `animate`
   asks for the turning (0xD) or standing (0) animation.

   `pl->xB4 = k >> 16` IS A WRITE OF ZERO -- k is u16, so the promoted shift is
   identically 0 and cc1's combine pass folds it to `sh $zero,0xB4($s0)`.  The
   spelling is load-bearing: at life_analysis time the read of k sits AFTER the
   Pl_turn_ramp call, so the x11C pseudo gets calls_crossed=1 and is forced
   into a callee-saved reg ($s1).  That is what leaves $a1/$a2 free to carry
   accel/limit straight through to Pl_turn_ramp.  Written `pl->xB4 = 0;` the pseudo
   is block-local, grabs $a1, and cc1 spills the accel param into $t0: +1 insn,
   one fewer saved register, frame 0x20 instead of 0x28. */
s32 Pl_aim_turn_keys(PL_WORK *pl, s32 accel, s32 limit, s32 animate) {
    u16 k = pl->x11C;
    s32 ret = 0;

    if (!(k & (pl->x12A | pl->x12E)) != !(k & (pl->x128 | pl->x12C))) {
        ret = Pl_turn_ramp(pl, accel, limit, pl->x12A | pl->x12E);
        if (animate != 0) {
            Pl_anim_request(pl, 0xD, 0, 0);
        }
    } else {
        if (animate != 0) {
            Pl_anim_request(pl, 0, 0, 0);
        }
        pl->xB4 = k >> 16;
    }
    return ret;
}

/* Ramps the turn speed (0xB4) by `accel` up to `limit`, positive while `key` is held and
   negative otherwise, and turns the heading by it. Returns 1 or 2 for the direction.

   xB6 falls inside a PL_WORK pad array -> byte-offset form.
   The two per-arm `s16 v` HImode locals are load-bearing: they buy the otherwise
   unexplained `addiu $sp,-0x10` frame and the `lh` + `move $v1,$v0` copy in each
   arm (LESSONS 2026-07-11).  `ret` accumulated in a local (not direct returns)
   is what produces the trailing `move $v0,$a3`.  `-limit` written inline at both
   use sites (not hoisted to `limit = -limit;`) keeps the `negu` AFTER the sll/sra. */
s32 Pl_turn_ramp(PL_WORK *pl, s32 accel, s32 limit, s32 key) {
    s32 ret;

    if (pl->x11C & key) {
        s16 v = (s16)pl->xB4;
        ret = 1;
        if (v < 0) {
            pl->xB4 = 0;
        } else {
            v += accel;
            pl->xB4 = v;
            if (v > limit) {
                pl->xB4 = limit;
            }
            *(s16 *)((u8 *)pl + 0xB6) = accel;
        }
    } else {
        s16 v = (s16)pl->xB4;
        ret = 2;
        if (v > 0) {
            pl->xB4 = 0;
        } else {
            v -= accel;
            pl->xB4 = v;
            if (v < -limit) {
                pl->xB4 = -limit;
            }
            *(s16 *)((u8 *)pl + 0xB6) = -accel;
        }
    }
    pl->x56 = (pl->x56 + pl->xB4) & 0xFFF;
    return ret;
}

/* If the player is still alive (life 0 or more), makes the player immune to hits (sets
 * 0x449) and returns 1. Boss code calls it when the boss's life runs out, and lets the
 * boss die only if it returns 1; else the boss keeps 1 life. Other stage code calls it
 * before starting a scene. Pl_control_return lifts the immunity. */
s32 Pl_invincible_on(void) {
    if (*(s16*)&Player_work.life >= 0) {
        Player_work.x449 = 1;
        return 1;
    }
    return 0;
}
