#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x85: takes texture, colour, texture cell (u, v), scale and the next mode from the table
 * row of its variant (byte 3). Variants 0x10 and up use row variant - 0x10 with scale 0x40; byte 3 is lowered.
 * Row 0 starts mode 1 and row 1 starts mode 5. */
void Effect85_init(EFFECT_WORK *effect) {
    typedef struct { s32 tpage; s32 color; u8 width, height, size, state; } Look_80045274;
    extern Look_80045274 Effect85_look_tbl[];

    s32 row;
    effect->flags |= 0x22;
    if (effect->variant >= 0x10) {
        effect->sprite_size = 0x40;
        row = effect->variant -= 0x10;
    } else {
        row = effect->variant;
        effect->sprite_size = Effect85_look_tbl[row].size;
    }
    effect->sprite_texture = Effect85_look_tbl[row].tpage;
    effect->sprite_color = Effect85_look_tbl[row].color;
    effect->sprite_u = Effect85_look_tbl[row].width;
    effect->sprite_v = Effect85_look_tbl[row].height;
    effect->step = 0;
    effect->mode = Effect85_look_tbl[row].state;
}

/* Mode 1 of effect kind 0x85: shows another texture cell, steps back along the velocity (only while the scale is
 * at least 0x40), halves the scale and goes to the next mode. Freed instead if word 0x40 is 0xFFFF. */
void Effect85_shrink(EFFECT_WORK *effect) {
    void Effect_free();

    if (M2C_FIELD(effect, s32 *, 0x40) == 0xFFFF) {
        Effect_free(effect);
    } else {
        effect->sprite_u = 0xA0;
        effect->sprite_v = 0x40;
        effect->mode++;
        if ((u16)effect->sprite_size >= 0x40) {
            effect->x -= M2C_FIELD(effect, s16 *, 0x30) / 256;
            effect->y -= M2C_FIELD(effect, s16 *, 0x32) / 256;
            effect->z -= M2C_FIELD(effect, s16 *, 0x34) / 256;
        }
        *(u16 *)&effect->sprite_size >>= 1;
    }
}

s32 rand();
s32 rcos(s32);
s32 rsin(s32);

/* Mode 2 of effect kind 0x85: starts a particle: 16 frames of life, velocity backwards from the heading at
 * 0x40 and upward, a pull of 5 a frame on Y, random spin. */
void Effect85_particle_start(EFFECT_WORK *effect) {
    M2C_FIELD(effect, s16 *, 0x26) = (s16) (rand() & 0x3F);
    effect->step = 0x10;
    effect->mode++;
    M2C_FIELD(effect, s16 *, 0x30) = (s16) ((u32) -rsin(M2C_FIELD(effect, s32 *, 0x40)) >> 9);
    M2C_FIELD(effect, s16 *, 0x32) = (s16) ((rand() & 3) - 0x14);
    M2C_FIELD(effect, s16 *, 0x34) = (s16) ((u32) -rcos(M2C_FIELD(effect, s32 *, 0x40)) >> 9);
    M2C_FIELD(effect, s16 *, 0x2C) = 0;
    M2C_FIELD(effect, s16 *, 0x28) = 0;
    M2C_FIELD(effect, s16 *, 0x2A) = 5;
}

/* Mode 3 of effect kind 0x85: moves the particle and fades its colour. Goes to the next mode (free) when its
 * life runs out or Map_move_check returns non-zero (a map test). */
void Effect85_particle_move(EFFECT_WORK *effect) {
    typedef struct { u16 x, y, z, pad; } Vec_8004548C;
    typedef struct {
        u8 pad0[0x14]; s32 tpage; s32 color; Vec_8004548C pos; u16 h24; u16 spin;
        Vec_8004548C accel; Vec_8004548C vel;
    } Actor_8004548C;
    extern s32 Map_move_check();
    Actor_8004548C *particle = (Actor_8004548C *)effect;
    u8 life;

    if (Map_move_check(&effect->x, &effect->x, 0, effect->id) == 0) {
        particle->tpage = 0x3D48002E;
        particle->color = 0x2E000000 | (effect->step << 3) | (effect->step << 11) | (effect->step << 19);
        life = effect->step--;
        if (life != 0) {
            particle->vel.x += particle->accel.x;
            particle->pos.x += particle->vel.x;
            particle->vel.y += particle->accel.y;
            particle->pos.y += particle->vel.y;
            particle->vel.z += particle->accel.z;
            particle->pos.z += particle->vel.z;
            particle->spin += 8;
            return;
        }
    }
    effect->mode++;
}

