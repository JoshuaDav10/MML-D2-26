#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x88, an explosion. Variant 0xFF (byte 3) is an animated
   sprite with debris. Others set a growth speed by the low nibble and a model; bit
   0x20 adds a camera swing and two blasts; sound 0xA1 unless the variant was 0xFE.
   The distance to the player is computed and not used. */
void Effect88_init(EFFECT88_WORK *actor) {
    typedef struct { s16 speed, accel; } Motion_80047354;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_80047354;
    typedef struct { s16 x, y, z, pad; } Vec_80047354;
    typedef struct { u8 pad[0x14]; s16 pos[4]; u8 rest[0x100]; } Player_80047354;
    extern Player_80047354 Player_work;
    void Sound_call2();
    void Obj_model_set();
    extern u8 *Effect_alloc();
    void Camera_swing_set();
    void Debris_spawn();
    void Effect88_anim_init();
    s32 Vec_distance3();
    extern s32 Map_ground_height_get();
    s32 kind;
    u8 *motion;
    EFFECT80_WORK *blast;
    u8 *pos;

    if (actor->variant == 0xFF) {
        actor->flags = 3;
        actor->matrix[0] = 0x2C808080;
        actor->mode = 3;
        actor->matrix[1] = *(s32 *)&actor->pos_x;
        *(u16 *)&actor->matrix[2] = (u16)actor->pos_z;
        Effect88_anim_init(actor);
        Debris_spawn(&actor->pos_x, 3, 0x40404040, 1);
        return;
    }
    if (actor->variant == 0xFE) {
        actor->sound_on = 0;
        actor->variant = 0xC2;
    } else {
        actor->sound_on = 1;
    }
    actor->flags |= 2;
    motion = (Motion_80047354 *)(&actor->grow_speed);
    switch (actor->variant & 0xF) {
    case 0:
    case 3:
    default:
    {
        s32 color = 0x2808080;

        M2C_FIELD(motion, s16 *, 0) = 0x37;
        M2C_FIELD(motion, s16 *, 2) = -5;
        actor->color = color;
        break;
    }
    case 1:
    {
        s32 color = 0x2808080;

        M2C_FIELD(motion, s16 *, 0) = 0x37;
        M2C_FIELD(motion, s16 *, 2) = -5;
        actor->color = color;
        break;
    }
    case 2:
    {
        s32 color = 0x2808080;

        M2C_FIELD(motion, s16 *, 0) = 0x46;
        M2C_FIELD(motion, s16 *, 2) = -5;
        actor->color = color;
        break;
    }
    case 4:
    {
        s32 color = 0x2808080;

        M2C_FIELD(motion, s16 *, 0) = 0x8C;
        M2C_FIELD(motion, s16 *, 2) = -5;
        actor->color = color;
        break;
    }
    case 5:
    {
        s32 color = 0x2808080;

        M2C_FIELD(motion, s16 *, 0) = 0xAE;
        M2C_FIELD(motion, s16 *, 2) = -6;
        actor->color = color;
        break;
    }
    case 6:
    {
        s32 color = 0x2808080;

        M2C_FIELD(motion, s16 *, 0) = 0x118;
        M2C_FIELD(motion, s16 *, 2) = 0;
        actor->color = color;
        break;
    }
    }
    actor->step = 0;
    actor->size = 0;
    actor->matrix[0] = 0x1000;
    actor->matrix[1] = 0;
    actor->matrix[2] = 0x1000;
    actor->matrix[3] = 0;
    actor->matrix[4] = 0x1000;
    actor->matrix[5] = 0;
    actor->matrix[6] = 0;
    actor->matrix[7] = 0;
    ((Mat_80047354 *)(&actor->matrix[0]))->m[0][0] = ((Mat_80047354 *)(&actor->matrix[0]))->m[1][1] = ((Mat_80047354 *)(&actor->matrix[0]))->m[2][2] = 0;
    if (actor->variant & 0x80) {
        kind = 0;
        Obj_model_set(actor, &kind);
    } else if (actor->variant & 0x20) {
        kind = 2;
        Obj_model_set(actor, &kind);
        Camera_swing_set(0x1E);
        blast = Effect_alloc();
        if (blast != 0) {
            blast->flags = 5;
            blast->kind = 0x80;
            blast->variant = 5;
            *(Vec_80047354 *)&blast->pos_x = *(Vec_80047354 *)&actor->pos_x;
        }
        blast = Effect_alloc();
        if (blast != 0) {
            blast->flags = 5;
            blast->kind = 0x80;
            blast->variant = 6;
            *(Vec_80047354 *)&blast->pos_x = *(Vec_80047354 *)&actor->pos_x;
        }
    } else {
        switch (actor->variant & 0xF) {
        case 4:
            kind = 4;
            Obj_model_set(actor, &kind);
            break;
        case 5:
            kind = 5;
            Obj_model_set(actor, &kind);
            break;
        case 6:
            kind = 6;
            Obj_model_set(actor, &kind);
            break;
        default:
            if (Map_ground_height_get(&actor->pos_x) - actor->pos_y < 0x1E) {
                kind = 0;
                Obj_model_set(actor, &kind);
            } else {
                kind = 1;
                Obj_model_set(actor, &kind);
            }
            break;
        }
    }
    pos = &actor->pos_x;
    actor->xB = 0;
    actor->mode++;
    kind = Vec_distance3(pos, Player_work.pos);
    if ((s8)actor->sound_on != 0) {
        Sound_call2(0xA1, pos);
    }
}

/* Mode 1 of effect kind 0x88: runs the routine for byte 9 and adds a hit sphere
   of half the size. Variant bit 0x40 and variant 6 use other hit values. */
void Effect88_play(EFFECT88_WORK *effect) {
    extern void (*Effect88_act_tbl[])();
    extern u8 Effect88_hit_words[];
    void Hit_sphere_add();
    u8 flags;

    Effect88_act_tbl[effect->act](effect);
    flags = effect->variant;
    if (flags & 0x40) {
        Hit_sphere_add(&effect->pos_x, effect->size / 2, 0, 0xA000, effect->id, Effect88_hit_words, 0x10000008, 0, 0x80);
    } else if (flags == 6) {
        Hit_sphere_add(&effect->pos_x, effect->size / 2, 0, 0xC000, effect->id, Effect88_hit_words, 0x30000000, 0, 0x80);
    } else {
        Hit_sphere_add(&effect->pos_x, effect->size / 2, 0, 0xC000, effect->id, Effect88_hit_words, 0x10000008, 0, 0x80);
    }
}

/* Grows the explosion for one frame: the speed changes the size and the grey level
   fades as its variant says; when done it goes on to the next mode. The matrix is
   scaled to the size and turned about Y. */
void Effect88_act_grow(u8 *arg) {
    typedef struct { s16 speed, accel; } Motion_800477A0;
    typedef union { s32 word[8]; s16 half[16]; } Matrix_800477A0;
    typedef struct {
        u8 pad0[3], kind;
        u8 pad4[4], routine, pad9, faded, angle, padC;
        s8 slot;
        u8 padE[0xA];
        Matrix_800477A0 matrix;
        u8 pad38[6];
        s16 size;
        s32 color;
        Motion_800477A0 motion;
    } Ring_800477A0;
    void RotMatrixY();
    Ring_800477A0 *ring = (Ring_800477A0 *)arg;
    Motion_800477A0 *motion = &ring->motion;
    s32 light;

    switch (ring->kind & 0xF) {
    case 0:
    case 3:
    default:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            if (ring->size < 0x64) {
                ring->size = 0;
                ring->routine++;
            }
            motion->accel = 0;
            motion->speed = -0xA;
            if (ring->size > 0xFF) {
                light = 0x80;
            } else {
                light = ring->size - 0x64;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 1:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (ring->size < 0) {
            ring->size = 0;
            ring->routine++;
        }
        if (motion->speed <= 0 && ring->size < 0x100) {
            light = ring->size >> 1;
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 2:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            ring->size = 0;
            ring->routine++;
        }
        if (ring->size >= 0x10F) {
            ring->faded += 0xE;
            if (ring->faded <= 0x80) {
                light = 0x80 - ring->faded;
            } else {
                light = 0;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 4:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            if (ring->size < 0x64) {
                ring->size = 0;
                ring->routine++;
            }
            motion->accel = 0;
            motion->speed = -0x14;
            if (ring->size > 0x400) {
                light = 0x80;
            } else {
                light = ring->size >> 3;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 5:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed < 0x82) {
            ring->faded++;
        }
        if (ring->faded >= 8) {
            ring->routine++;
            ring->faded = 8;
        }
        light = (8 - ring->faded) * 16;
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 6:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (ring->size > 0x800) {
            ring->faded += 0xA;
            if (ring->faded <= 0x80) {
                light = 0x80 - ring->faded;
            } else {
                light = 0;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        if (light == 0) {
            ring->size = 0;
            ring->routine++;
        }
        break;
    }
    ring->matrix.word[0] = 0x1000;
    ring->matrix.word[1] = 0;
    ring->matrix.word[2] = 0x1000;
    ring->matrix.word[3] = 0;
    ring->matrix.word[4] = 0x1000;
    ring->matrix.word[5] = 0;
    ring->matrix.word[6] = 0;
    ring->matrix.word[7] = 0;
    ring->matrix.half[0] = ring->matrix.half[4] = ring->matrix.half[8] = ring->size;
    RotMatrixY(++ring->angle << 7, &ring->matrix);
}

