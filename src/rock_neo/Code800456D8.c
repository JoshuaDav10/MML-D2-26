#include "common.h"
#include "rock_neo/effect_kinds.h"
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
void Debris_init(EFFECT86_WORK *effect) {
    if (rand() & 1) {
        effect->flags = (u8) (effect->flags | 2);
    }
    Obj_model_set(effect, &effect->variant);
    effect->mode++;
    Sound_call2(0x9B, &effect->pos_x);
    Debris_tumble(effect);
    Debris_touch_try(effect);
}

/* Mode 1 of effect kind 0x86: moves the piece by its velocity and gravity, tumbles it and bounces it
   off the map. A floor hit halves its size (0x3E, called spin here) and its vertical speed; once that
   speed is under 2 the piece is laid flat and goes to mode 2. Ends with the player touch test. */
void Debris_bounce_move(EFFECT86_WORK *effect) {
    typedef struct { s16 x, y, z, pad; } Vec_80045750;
    typedef struct {
        u8 pad0[0x2C]; s16 velX, velY, velZ; s16 accX, accY, accZ; s16 posX, posY, posZ; s16 spin;
    } Actor_80045750;
    typedef struct { u8 pad[12]; } Shape_80045750;
    extern Shape_80045750 Debris_body_box_tbl[];
    void RotMatrixY();
    void Vec_map_reflect();
    extern s32 Vec_map_collide();
    EFFECT86_WORK *piece = (Actor_80045750 *)effect;
    Vec_80045750 next;
    Vec_80045750 prev;
    s32 hit;

    prev = *(Vec_80045750 *)&effect->pos_x;
    piece->speed_x += (s16)piece->accel_x;
    piece->pos_x += (s16)piece->speed_x;
    piece->speed_y += (s16)piece->accel_y;
    piece->pos_y += (s16)piece->speed_y;
    piece->speed_z += (s16)piece->accel_z;
    piece->pos_z += (s16)piece->speed_z;
    next = *(Vec_80045750 *)&effect->pos_x;
    Debris_tumble(effect);
    hit = Vec_map_collide(&next, &prev, 1, &Debris_body_box_tbl[effect->step]);
    if (hit != 0) {
        piece->pos_x = next.x;
        piece->pos_y = next.y;
        piece->pos_z = next.z;
        if (hit & 0x1000) {
            *(s16 *)&piece->size >>= 1;
            if (((s16)piece->speed_y >> 1) < 2) {
                effect->lie_timer = 1;
                effect->mode++;
                piece->speed_y = 0;
                effect->matrix[1] = effect->matrix[2] = effect->matrix[3] = effect->matrix[5] =
                    effect->matrix[6] = effect->matrix[7] = 0;
                effect->matrix[0] = effect->matrix[4] = effect->matrix[8] = (s16)piece->size;
                RotMatrixY((s16)effect->tumble_yaw, &effect->matrix[0]);
            }
            *(s16 *)&piece->speed_y >>= 1;
        }
        Vec_map_reflect(&effect->speed_x, hit);
    }
    Debris_touch_try(effect);
}

