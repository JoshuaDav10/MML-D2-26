#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x85: takes texture, colour, texture cell (u, v), scale and the next mode from the table
 * row of its variant (byte 3). Variants 0x10 and up use row variant - 0x10 with scale 0x40; byte 3 is lowered.
 * Row 0 starts mode 1 and row 1 starts mode 5. */
void Effect85_init(u8 *effect) {
    typedef struct { s32 tpage; s32 color; u8 width, height, size, state; } Look_80045274;
    extern Look_80045274 D_80097DF0[];

    s32 row;
    effect[0] |= 0x22;
    if (effect[3] >= 0x10) {
        *(u16 *)(effect + 0x24) = 0x40;
        row = effect[3] -= 0x10;
    } else {
        row = effect[3];
        *(u16 *)(effect + 0x24) = D_80097DF0[row].size;
    }
    *(s32 *)(effect + 0x14) = D_80097DF0[row].tpage;
    *(s32 *)(effect + 0x18) = D_80097DF0[row].color;
    effect[0x22] = D_80097DF0[row].width;
    effect[0x23] = D_80097DF0[row].height;
    effect[0xA] = 0;
    effect[8] = D_80097DF0[row].state;
}

/* Mode 1 of effect kind 0x85: shows another texture cell, steps back along the velocity (only while the scale is
 * at least 0x40), halves the scale and goes to the next mode. Freed instead if word 0x40 is 0xFFFF. */
void Effect85_shrink(u8 *effect) {
    void Effect_free();

    if (*(s32 *)(effect + 0x40) == 0xFFFF) {
        Effect_free(effect);
    } else {
        effect[0x22] = 0xA0;
        effect[0x23] = 0x40;
        effect[8]++;
        if (*(u16 *)(effect + 0x24) >= 0x40) {
            *(u16 *)(effect + 0x1C) -= *(s16 *)(effect + 0x30) / 256;
            *(u16 *)(effect + 0x1E) -= *(s16 *)(effect + 0x32) / 256;
            *(u16 *)(effect + 0x20) -= *(s16 *)(effect + 0x34) / 256;
        }
        *(u16 *)(effect + 0x24) >>= 1;
    }
}

s32 rand();
s32 rcos(s32);
s32 rsin(s32);

/* Mode 2 of effect kind 0x85: starts a particle: 16 frames of life, velocity backwards from the heading at
 * 0x40 and upward, a pull of 5 a frame on Y, random spin. */
void Effect85_particle_start(void *effect) {
    M2C_FIELD(effect, s16 *, 0x26) = (s16) (rand() & 0x3F);
    M2C_FIELD(effect, s8 *, 0xA) = 0x10;
    M2C_FIELD(effect, u8 *, 8) = (u8) (M2C_FIELD(effect, u8 *, 8) + 1);
    M2C_FIELD(effect, s16 *, 0x30) = (s16) ((u32) -rsin(M2C_FIELD(effect, s32 *, 0x40)) >> 9);
    M2C_FIELD(effect, s16 *, 0x32) = (s16) ((rand() & 3) - 0x14);
    M2C_FIELD(effect, s16 *, 0x34) = (s16) ((u32) -rcos(M2C_FIELD(effect, s32 *, 0x40)) >> 9);
    M2C_FIELD(effect, s16 *, 0x2C) = 0;
    M2C_FIELD(effect, s16 *, 0x28) = 0;
    M2C_FIELD(effect, s16 *, 0x2A) = 5;
}

/* Mode 3 of effect kind 0x85: moves the particle and fades its colour. Goes to the next mode (free) when its
 * life runs out or Map_move_check returns non-zero (a map test). */
void Effect85_particle_move(u8 *effect) {
    typedef struct { u16 x, y, z, pad; } Vec_8004548C;
    typedef struct {
        u8 pad0[0x14]; s32 tpage; s32 color; Vec_8004548C pos; u16 h24; u16 spin;
        Vec_8004548C accel; Vec_8004548C vel;
    } Actor_8004548C;
    extern s32 Map_move_check();
    Actor_8004548C *particle = (Actor_8004548C *)effect;
    u8 life;

    if (Map_move_check(effect + 0x1C, effect + 0x1C, 0, effect[1]) == 0) {
        particle->tpage = 0x3D48002E;
        particle->color = 0x2E000000 | (effect[0xA] << 3) | (effect[0xA] << 11) | (effect[0xA] << 19);
        life = effect[0xA]--;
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
    effect[8]++;
}

