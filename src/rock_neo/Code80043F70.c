#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* First frame of a blast (effect kind 0x80): byte 3 picks the kind of ring, byte 0xD its row of start speed
   and slowing. Bit 0x20 of byte 3 makes the large one, with camera shake and two more blasts. Byte 3 = 0xFE
   asks for a silent blast. */
void Blast_init(EFFECT80_WORK *actor) {
    typedef struct { u16 w, h; } Size_80043F70;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_80043F70;
    typedef struct { s16 x, y, z, pad; } Vec_80043F70;
    extern Size_80043F70 Blast_speed_tbl[][4];
    extern u8 Blast_model_kind_tbl[];
    void Sound_call2();
    void Obj_model_set();
    extern u8 *Effect_alloc();
    void Camera_swing_set();
    extern s32 Map_ground_height_get();
    s32 kind;
    u8 flags;
    EFFECT_WORK *child;

    if (actor->variant == 0xFE) {
        actor->sound_on = 0;
        actor->variant = 0xC2;
    } else {
        actor->sound_on = 1;
    }
    if ((s8)actor->blast_attacks != 0) {
        actor->flags |= 0x82;
    } else {
        actor->flags |= 2;
    }
    kind = actor->variant & 0xF;
    actor->grow_speed = Blast_speed_tbl[kind][(s8)actor->blast_row].w;
    actor->grow_accel = Blast_speed_tbl[kind][(s8)actor->blast_row].h;
    actor->color = 0x2808080;
    actor->step = 0;
    actor->ring_size = 0;
    actor->matrix[0] = 0x1000;
    actor->matrix[1] = 0;
    actor->matrix[2] = 0x1000;
    actor->matrix[3] = 0;
    actor->matrix[4] = 0x1000;
    actor->matrix[5] = 0;
    actor->matrix[6] = 0;
    actor->matrix[7] = 0;
    ((Mat_80043F70 *)(&actor->matrix[0]))->m[0][0] = ((Mat_80043F70 *)(&actor->matrix[0]))->m[1][1] = ((Mat_80043F70 *)(&actor->matrix[0]))->m[2][2] = 0;
    flags = actor->variant;
    if (!(flags & 0x80)) {
        if (flags & 0x20) {
            Sound_call2(0xA4, &actor->pos_x);
            actor->sound_on = 0;
            kind = 2;
            Camera_swing_set(0x1E);
            child = Effect_alloc();
            if (child != 0) {
                child->flags = 5;
                child->kind = 0x80;
                child->variant = 5;
                *(Vec_80043F70 *)&((EFFECT80_WORK *)child)->pos_x = *(Vec_80043F70 *)&actor->pos_x;
            }
            child = Effect_alloc();
            if (child != 0) {
                child->flags = 0x45;
                child->kind = 0x80;
                child->variant = 6;
                *(Vec_80043F70 *)&((EFFECT80_WORK *)child)->pos_x = *(Vec_80043F70 *)&actor->pos_x;
            }
        } else {
            kind = flags & 0xF;
            if ((u32)kind > 6) goto ground;
            if ((u32)kind <= 3) {
            ground:
                if (Map_ground_height_get(&actor->pos_x) - actor->pos_y < 0x1E) {
                none:
                    kind = 0;
                } else {
                    kind = 1;
                }
            }
        }
    } else {
        goto none;
    }
    actor->kind = Blast_model_kind_tbl[(s8)actor->blast_attacks];
    Obj_model_set(actor, &kind);
    actor->kind = 0x80;
    actor->spin_count = 0;
    actor->mode++;
    if (actor->sound_on != 0) {
        Sound_call2(0xA1, &actor->pos_x);
    }
}

/* Each frame of a blast: runs the routine picked by byte 9, then adds a hit sphere of half the ring's size.
   Byte 0xE picks who can be hit; 2 adds no sphere. Ring kind 6 with byte 0xF set (and byte 0xE at 0) adds
   none either: it writes damage to the first player's hit word when the player is inside and on the ground. */
void Blast_play(u8 *arg) {
    typedef struct { s16 x, y, z; } Pos_800441CC;
    typedef struct {
        u8 pad0, layer, pad2, kind;
        u8 pad4[5], routine, padA[3];
        s8 slot, state, burn;
        u8 pad10[0x28];
        Pos_800441CC pos;
        s16 size;
    } Ring_800441CC;
    typedef struct {
        u8 pad0[0x14];
        Pos_800441CC pos;
        u8 pad1A[0x5A];
        s8 safe;
        u8 pad75[0x113];
        u32 status;
        u8 pad18C[0x100];
    } Player_800441CC;
    extern void (*Blast_act_tbl[])();
    extern u8 Blast_attack_tbl[];
    extern u8 Blast_hit_words[];
    extern Player_800441CC Player_work;
    s32 Hit_sphere_add();
#define ring ((Ring_800441CC *)arg)
    s32 dx, dy; /* later the ring's radius and its square */
    s32 dz;
    u32 dist; /* squared distance from the ring to the player */
    s32 tint; /* the attack of the blast's row, then the strength of the burn */

    Blast_act_tbl[ring->routine](ring);
    tint = Blast_attack_tbl[ring->slot];
    switch (ring->state) {
    case 0:
        if (ring->kind & 0x40) {
            Hit_sphere_add(&ring->pos, ring->size / 2, 0, 0xA000, ring->layer, Blast_hit_words, tint | 0x10000000, 0, 0x80);
        } else if (ring->kind == 6) {
            if (ring->burn != 0) {
                dx = Player_work.pos.x - ring->pos.x;
                dy = Player_work.pos.y - ring->pos.y;
                dz = Player_work.pos.z - ring->pos.z;
                dist = dx * dx + dy * dy + dz * dz;
                dx = ring->size / 2;
                dy = dx * dx;
                if ((u32)dy >= dist) {
                    if (Player_work.safe == 0) {
                        Player_work.status |= 0x10000000;
                        switch (ring->burn) {
                        case 1:
                        default:
                            tint = 0x20;
                            break;
                        case 2:
                            tint = 0x30;
                            break;
                        case 3:
                            tint = 0x40;
                            break;
                        }
                        Player_work.status = (Player_work.status & 0xFF000000) | ((Player_work.status & 0xFFFFFF) + tint) | 0x1000000;
                    }
                }
            } else {
                Hit_sphere_add(&ring->pos, ring->size / 2, 0, 0xC000, ring->layer, Blast_hit_words, 0x31000000, 0, 0x80);
            }
        } else {
            Hit_sphere_add(&ring->pos, ring->size / 2, 0, 0xC000, ring->layer, Blast_hit_words, tint | 0x10000000, 0, 0x80);
        }
        break;
    case 1:
        Hit_sphere_add(&ring->pos, ring->size / 2, 0, 0x4000, ring->layer, Blast_hit_words, tint | 0x10000000, 0, 0x80);
        break;
    case 2:
        break;
    }
}
#undef ring

/* Grows one blast ring by its kind (low 4 bits of byte 3): speed changes by the slowing, the colour fades,
   and the matrix is scaled to the size and turned. A finished ring moves the effect to its next mode. */
void Blast_act_grow(u8 *arg) {
    typedef struct { s16 speed, accel; } Motion_8004441C;
    typedef struct { s16 limit, speed, far, pad; } Bounce_8004441C;
    typedef struct { s16 limit; u8 rate, pad[5]; } Fade_8004441C;
    typedef union { s32 word[8]; s16 half[16]; } Matrix_8004441C;
    typedef struct {
        u8 pad0[3], kind;
        u8 pad4[4], routine, pad9, faded, angle, padC;
        s8 slot;
        u8 padE[0xA];
        Matrix_8004441C matrix;
        u8 pad38[6];
        s16 size;
        s32 color;
        Motion_8004441C motion;
    } Ring_8004441C;
    extern Bounce_8004441C Blast_bounce_tbl[], Blast_shrink_tbl[];
    extern Fade_8004441C Blast_fade_tbl[];
    void RotMatrixY();
    Ring_8004441C *ring = (Ring_8004441C *)arg;
    Motion_8004441C *motion = &ring->motion;
    s32 light; /* also holds the size limit the brightness is measured from */

    switch (ring->kind & 0xF) {
    case 0:
    case 3:
    default:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            light = Blast_bounce_tbl[ring->slot].limit;
            if (ring->size < light) {
                ring->size = 0;
                ring->routine++;
                return;
            }
            motion->accel = 0;
            motion->speed = Blast_bounce_tbl[ring->slot].speed;
            if (ring->size <= Blast_bounce_tbl[ring->slot].far) {
                light = ((ring->size - light) << 7) / ring->size;
            } else {
                light = 0x80;
            }
        } else {
            light = 0x80;
        }
        if (light < 0) {
            light = 0;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 1:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (ring->size <= 0) {
            ring->size = 0;
            ring->routine++;
            return;
        }
        light = Blast_shrink_tbl[ring->slot].limit;
        if (motion->speed <= 0 && ring->size <= light) {
            light = 0x60 - ((light - ring->size) << 7) / light;
        } else {
            light = 0x80;
        }
        if (light > 0xFF) {
            light = 0xFF;
        }
        if (light < 0) {
            light = 0;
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
            return;
        }
        if (ring->size > Blast_fade_tbl[ring->slot].limit) {
            ring->faded += Blast_fade_tbl[ring->slot].rate;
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

