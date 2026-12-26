#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Sets the effect's colours and size from the table entry for its kind. */
void func_80045274(u8 *actor) {
    typedef struct { s32 tpage; s32 color; u8 width, height, size, state; } Look_80045274;
    extern Look_80045274 D_80097DF0[];

    s32 kind;
    actor[0] |= 0x22;
    if (actor[3] >= 0x10) {
        *(u16 *)(actor + 0x24) = 0x40;
        kind = actor[3] -= 0x10;
    } else {
        kind = actor[3];
        *(u16 *)(actor + 0x24) = D_80097DF0[kind].size;
    }
    *(s32 *)(actor + 0x14) = D_80097DF0[kind].tpage;
    *(s32 *)(actor + 0x18) = D_80097DF0[kind].color;
    actor[0x22] = D_80097DF0[kind].width;
    actor[0x23] = D_80097DF0[kind].height;
    actor[0xA] = 0;
    actor[8] = D_80097DF0[kind].state;
}

/* Pulls the particle back along its velocity and shrinks it, or removes it. */
void func_80045338(u8 *actor) {
    void func_80031988();

    if (*(s32 *)(actor + 0x40) == 0xFFFF) {
        func_80031988(actor);
    } else {
        actor[0x22] = 0xA0;
        actor[0x23] = 0x40;
        actor[8]++;
        if (*(u16 *)(actor + 0x24) >= 0x40) {
            *(u16 *)(actor + 0x1C) -= *(s16 *)(actor + 0x30) / 256;
            *(u16 *)(actor + 0x1E) -= *(s16 *)(actor + 0x32) / 256;
            *(u16 *)(actor + 0x20) -= *(s16 *)(actor + 0x34) / 256;
        }
        *(u16 *)(actor + 0x24) >>= 1;
    }
}

s32 rand();
s32 rcos(s32);
s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80045400(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x26) = (s16) (rand() & 0x3F);
    M2C_FIELD(arg0, s8 *, 0xA) = 0x10;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    M2C_FIELD(arg0, s16 *, 0x30) = (s16) ((u32) -rsin(M2C_FIELD(arg0, s32 *, 0x40)) >> 9);
    M2C_FIELD(arg0, s16 *, 0x32) = (s16) ((rand() & 3) - 0x14);
    M2C_FIELD(arg0, s16 *, 0x34) = (s16) ((u32) -rcos(M2C_FIELD(arg0, s32 *, 0x40)) >> 9);
    M2C_FIELD(arg0, s16 *, 0x2C) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2A) = 5;
}

/* Moves a falling particle with fading colour until it hits something or expires. */
void func_8004548C(u8 *actor) {
    typedef struct { u16 x, y, z, pad; } Vec_8004548C;
    typedef struct {
        u8 pad0[0x14]; s32 tpage; s32 color; Vec_8004548C pos; u16 h24; u16 spin;
        Vec_8004548C accel; Vec_8004548C vel;
    } Actor_8004548C;
    extern s32 func_80049C54();
    Actor_8004548C *self = (Actor_8004548C *)actor;
    u8 count;

    if (func_80049C54(actor + 0x1C, actor + 0x1C, 0, actor[1]) == 0) {
        self->tpage = 0x3D48002E;
        self->color = 0x2E000000 | (actor[0xA] << 3) | (actor[0xA] << 11) | (actor[0xA] << 19);
        count = actor[0xA]--;
        if (count != 0) {
            self->vel.x += self->accel.x;
            self->pos.x += self->vel.x;
            self->vel.y += self->accel.y;
            self->pos.y += self->vel.y;
            self->vel.z += self->accel.z;
            self->pos.z += self->vel.z;
            self->spin += 8;
            return;
        }
    }
    actor[8]++;
}

