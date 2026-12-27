#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Obj_model_set(void *, void *);
M2C_UNK Debris_tumble(void *);
M2C_UNK Debris_touch_try(void *);
s32 rand();

/* Mode 0 of effect kind 0x86 (a thrown piece of debris): sets the bit of value 2 in byte 0 half the
   time, loads the model for its variant, goes to mode 1, plays sound 0x9B, turns it once and tests
   whether a player is touching it, which sends it to mode 5 instead. */
void Debris_init(void *effect) {
    if (rand() & 1) {
        M2C_FIELD(effect, u8 *, 0) = (u8) (M2C_FIELD(effect, u8 *, 0) | 2);
    }
    Obj_model_set(effect, effect + 3);
    M2C_FIELD(effect, u8 *, 8) = (u8) (M2C_FIELD(effect, u8 *, 8) + 1);
    Sound_call2(0x9B, effect + 0x38);
    Debris_tumble(effect);
    Debris_touch_try(effect);
}

/* Mode 1 of effect kind 0x86: moves the piece by its velocity and gravity, tumbles it and bounces it
   off the map. A floor hit halves its size (0x3E, called spin here) and its vertical speed; once that
   speed is under 2 the piece is laid flat and goes to mode 2. Ends with the player touch test. */
void Debris_bounce_move(u8 *effect) {
    typedef struct { s16 x, y, z, pad; } Vec_80045750;
    typedef struct {
        u8 pad0[0x2C]; s16 velX, velY, velZ; s16 accX, accY, accZ; s16 posX, posY, posZ; s16 spin;
    } Actor_80045750;
    typedef struct { u8 pad[12]; } Shape_80045750;
    extern Shape_80045750 Debris_body_box_tbl[];
    void RotMatrixY();
    void Vec_map_reflect();
    extern s32 Vec_map_collide();
    Actor_80045750 *piece = (Actor_80045750 *)effect;
    Vec_80045750 next;
    Vec_80045750 prev;
    s32 hit;

    prev = *(Vec_80045750 *)(effect + 0x38);
    piece->velX += piece->accX;
    piece->posX += piece->velX;
    piece->velY += piece->accY;
    piece->posY += piece->velY;
    piece->velZ += piece->accZ;
    piece->posZ += piece->velZ;
    next = *(Vec_80045750 *)(effect + 0x38);
    Debris_tumble(effect);
    hit = Vec_map_collide(&next, &prev, 1, &Debris_body_box_tbl[effect[0xA]]);
    if (hit != 0) {
        piece->posX = next.x;
        piece->posY = next.y;
        piece->posZ = next.z;
        if (hit & 0x1000) {
            piece->spin >>= 1;
            if ((piece->velY >> 1) < 2) {
                effect[0xB] = 1;
                effect[8]++;
                piece->velY = 0;
                *(s16 *)(effect + 0x1A) = *(s16 *)(effect + 0x1C) = *(s16 *)(effect + 0x1E) = *(s16 *)(effect + 0x22) =
                    *(s16 *)(effect + 0x24) = *(s16 *)(effect + 0x26) = 0;
                *(s16 *)(effect + 0x18) = *(s16 *)(effect + 0x20) = *(s16 *)(effect + 0x28) = piece->spin;
                RotMatrixY(*(s16 *)(effect + 0xC), effect + 0x18);
            }
            piece->velY >>= 1;
        }
        Vec_map_reflect(effect + 0x2C, hit);
    }
    Debris_touch_try(effect);
}

