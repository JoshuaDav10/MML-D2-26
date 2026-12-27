#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Debris piece after a player has touched it: a narrow, tall shape that rises and shrinks a little each frame.
   Once it stops rising the next mode starts. */
void Debris_vanish_move(EFFECT86_WORK *arg) {
    typedef struct {
        u8 pad0[0x2E]; s16 velY; u8 pad30[4]; u16 accY; u8 pad36[4]; u16 posY; u8 pad3C[2]; u16 scale;
    } Actor_800459C0;
    extern u16 Debris_size_tbl[];
    void RotMatrixY();
    EFFECT86_WORK *actor = (Actor_800459C0 *)arg;

    arg->matrix[1] = arg->matrix[2] = arg->matrix[3] = arg->matrix[5] =
        arg->matrix[6] = arg->matrix[7] = 0;
    arg->matrix[0] = arg->matrix[8] = (s16)actor->size >> 1;
    arg->matrix[4] = actor->size;
    RotMatrixY(0x180, &arg->matrix[0]);
    actor->speed_y += actor->accel_y;
    actor->pos_y += (s16)actor->speed_y;
    actor->size -= Debris_size_tbl[arg->step] >> 3;
    if ((s16)actor->speed_y >= 0) {
        arg->mode++;
    }
}

M2C_UNK Sound_call2(M2C_UNK, s32);
M2C_UNK Effect_free(s32);

/* End of a touched debris piece: plays sound 0xCF at it and frees the effect. */
void Debris_vanish_end(s32 piece) {
    Sound_call2(0xCF, piece + 0x38);
    Effect_free(piece);
}

/* Turns a debris piece: advances the two angles at 0xC and 0xE by a step with a random part and rebuilds its
   matrix at 0x18, scaled by the size at 0x3E. */
void Debris_tumble(EFFECT86_WORK *actor) {
    typedef struct { u8 pad[0xC]; u16 c; u16 e; } A_80045AB4;
    typedef struct { s16 vx, vy, vz, pad; } SVec_80045AB4;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80045AB4;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_80045AB4;
    void RotMatrix();
    void ScaleMatrix();
    extern int rand();
    SVec_80045AB4 rot;
    Mat_80045AB4 matrix;
    Vec_80045AB4 scale;
    s32 r;
    s32 x, y;

    matrix = *(Mat_80045AB4 *)&actor->matrix[0];
    r = rand();
    x = actor->tumble_pitch + 0x80;
    rot.vx = actor->tumble_pitch = x + (r & 0x7F);
    y = actor->tumble_yaw + 0x40;
    rot.vy = actor->tumble_yaw = y + (r & 0x3F);
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = (s16)actor->size;
    ScaleMatrix(&matrix, &scale);
    *(Mat_80045AB4 *)&actor->matrix[0] = matrix;
}

/* Puts the piece in mode 5 (rise and vanish) when either player record is within the piece's reach:
   its radius plus 50 on x and z, and a taller range on y. */
void Debris_touch_try(EFFECT86_WORK *actor) {
    extern u16 Debris_reach_tbl[];
    extern u8 Player_work[];
    extern u8 Player_work2[];
    s32 radius;

    radius = Debris_reach_tbl[actor->step];
    if ((u32)(((PLAYER_WORK *)Player_work)->x - actor->pos_x + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(((PLAYER_WORK *)Player_work)->z - actor->pos_z + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(((PLAYER_WORK *)Player_work)->y - actor->pos_y + radius) <= radius * 2 + 0x96) {
        actor->mode = 5;
    }
    if ((u32)(((PLAYER_WORK *)Player_work2)->x - actor->pos_x + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(((PLAYER_WORK *)Player_work2)->z - actor->pos_z + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(((PLAYER_WORK *)Player_work2)->y - actor->pos_y + radius) <= radius * 2 + 0x96) {
        actor->mode = 5;
    }
}

/* Spawns up to 16 debris pieces (effect kind 0x86) at pos, evenly around a circle from a random angle.
   colors holds four chances out of 256 (high byte first) for the first four of five looks; the rest get the
   fifth. type (0..5) picks the row of the size table. */
void Debris_spawn(u8 *pos, u32 count, u32 colors, u32 type) {
    u8 *origin;
    u32 pieces;
    typedef struct { s16 x, y, z, pad; } Vec_80045CE8;
    extern u8 Debris_size_roll_tbl[][16];
    extern u16 Debris_size_tbl[];
    extern u16 Debris_angle_step_tbl[];
    extern s16 Debris_speed_tbl[];
    extern u16 Debris_rise_speed_tbl[];
    extern u8 Debris_look0[];
    extern u8 Debris_look1[];
    extern u8 Debris_look2[];
    extern u8 Debris_look3[];
    extern u8 Debris_look4[];
    extern u8 *Effect_alloc();
    extern int rand();
    extern int rcos();
    extern int rsin();
    EFFECT86_WORK *piece;
    u32 i;
    u32 angle;
    u32 step;
    u32 pick;
    u32 limit;
    u32 r;
    u32 shape;

    origin = pos;
    pieces = count;
    if (pieces >= 0x11) {
        pieces = 0x10;
    }
    if (type >= 6) {
        type = 5;
    }
    step = Debris_angle_step_tbl[pieces];
    angle = rand() & 0xFFF;
    for (i = 0; i < pieces; i++, angle += step) {
        piece = Effect_alloc();
        if (piece != 0) {
            piece->flags = 5;
            piece->variant = 0;
            piece->kind = 0x86;
            pick = rand() & 0xFF;
            limit = colors >> 24;
            if (pick < limit) {
                piece->look = Debris_look0;
                piece->act = 0;
            } else {
                limit += (u8)(colors >> 16);
                if (pick < limit) {
                    piece->look = Debris_look1;
                    piece->act = 1;
                } else {
                    limit += (u8)(colors >> 8);
                    if (pick < limit) {
                        piece->look = Debris_look2;
                        piece->act = 2;
                    } else {
                        limit += (u8)colors;
                        if (pick < limit) {
                            piece->look = Debris_look3;
                            piece->act = 3;
                        } else {
                            piece->variant = 1;
                            piece->look = Debris_look4;
                            piece->act = 4;
                        }
                    }
                }
            }
            *(Vec_80045CE8 *)&piece->pos_x = *(Vec_80045CE8 *)origin;
            r = rand();
            shape = Debris_size_roll_tbl[type][r & 0xF];
            piece->step = shape;
            piece->size = Debris_size_tbl[shape];
            piece->tumble_yaw = r & 0xFFF;
            piece->tumble_pitch = r >> 4;
            piece->speed_x = (u32)(rcos(angle) * (Debris_speed_tbl[shape] + (r & 3))) >> 12;
            piece->speed_y = Debris_rise_speed_tbl[shape] + (r & 3);
            piece->speed_z = (u32)(rsin(angle) * (Debris_speed_tbl[shape] + (r & 3))) >> 12;
            piece->accel_x = 0;
            piece->accel_z = 0;
            piece->accel_y = 5;
            switch (rand() & 3) {
            case 0:
                piece->color = 0x606060;
                break;
            case 1:
                piece->color = 0x8080;
                break;
            case 2:
                piece->color = 0x20;
                break;
            case 3:
                piece->color = 0x200000;
                break;
            }
        }
    }
}

/* Looks up the pool class of the object's id and returns it. No caller or table entry was found. */
s32 Obj_class_of_get(u8 *actor) {
    extern s32 Obj_class_from_id();
    s32 result = Obj_class_from_id(actor[1]);

    if (result == 0) {
        return result;
    }
    return result;
}

/* The same code as the function above; no caller or table entry was found. */
s32 Obj_class_of_get_copy(u8 *actor) {
    extern s32 Obj_class_from_id();
    s32 result = Obj_class_from_id(actor[1]);

    if (result == 0) {
        return result;
    }
    return result;
}

/* Effect kind 0x87, a pickup: byte 3 is 0 for money and non-zero for life. Runs the routine for its mode,
   refreshing the cycling colours first if nothing has this frame, and draws a 4-frame sparkle on a visible
   life pickup that has not been taken. */
void Pickup_main(EFFECT87_WORK *actor) {
    typedef struct { u16 uv0, uv1, uv2, uv3; } Frame_8004602C;
    typedef struct {
        u32 tag; u32 color; s32 xy0; u32 uv0; s32 xy1; u32 uv1; s32 xy2; u32 uv2; s32 xy3; u32 uv3;
    } Quad_8004602C;
    extern s32 Pickup_colors_frame;
    extern void (*Pickup_mode_tbl[])();
    extern Frame_8004602C Pickup_sparkle_uv_tbl[];
    extern u8 Pickup_sparkle_size_tbl[];
    extern Quad_8004602C *Sprite_queue_alloc();
    void Pickup_colors_set();
    Quad_8004602C *quad;
    u32 uv0, uv1, uv2, uv3;
    s32 xy;

    if (Pickup_colors_frame != *(u16 *)0x1F800002) {
        Pickup_colors_set();
    }
    Pickup_mode_tbl[actor->mode](actor);
    if (actor->variant != 0 && (actor->flags & 2) && actor->mode < 5) {
        if (++actor->act >= 4) {
            actor->act = 0;
        }
        uv0 = Pickup_sparkle_uv_tbl[actor->act].uv0;
        uv1 = Pickup_sparkle_uv_tbl[actor->act].uv1;
        uv2 = Pickup_sparkle_uv_tbl[actor->act].uv2;
        uv3 = Pickup_sparkle_uv_tbl[actor->act].uv3;
        quad = Sprite_queue_alloc();
        quad->color = 0x2C808080;
        quad->xy0 = *(s32 *)&actor->pos_x;
        xy = *(s32 *)&actor->pos_z;
        quad->uv0 = uv0 | 0x3D080000;
        quad->uv1 = uv1 | 0xE0000;
        quad->uv2 = uv2;
        quad->uv3 = uv3;
        quad->xy1 = xy;
        quad->xy2 = Pickup_sparkle_size_tbl[actor->step];
        quad->xy3 = 0;
    }
}

/* First frame of a pickup: shows it, sets its model, plays sound 0x9B, shapes its matrix and already
   tests whether the player is touching it. */
void Pickup_init(u8 *actor) {
    void Obj_model_set();
    void Pickup_life_turn();
    void Pickup_money_turn();
    void Pickup_take_try();

    actor[0] |= 2;
    Obj_model_set(actor, actor + 3);
    actor[8]++;
    Sound_call2(0x9B, (s32)(actor + 0x38));
    if (actor[3] != 0) {
        Pickup_life_turn(actor);
    } else {
        Pickup_money_turn(actor);
    }
    Pickup_take_try(actor);
    actor[0xB] = 0xFF;
}

#define actor ((Actor_8004622C *)arg)
/* A pickup in flight: applies gravity and bounces off whatever the map test hits. When a hit leaves it
   slow enough (after floor bit 0x1000, or once 0xB has counted 255 other hits down) it lies down, and the
   next mode starts with a 150-frame timer. */
void Pickup_bounce_move(EFFECT87_WORK *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_8004622C;
    typedef struct {
        u8 pad0[0x2C]; s16 velX, velY, velZ; s16 accX, accY, accZ; s16 posX, posY, posZ; s16 spin;
    } Actor_8004622C;
    typedef struct { u8 pad[12]; } Shape_8004622C;
    extern Shape_8004622C Pickup_body_box_tbl[][4];
    void RotMatrixY();
    void Vec_map_reflect();
    extern s32 Vec_map_collide();
    void Pickup_life_turn();
    void Pickup_money_turn();
    void Pickup_take_try();
    Vec_8004622C next;
    Vec_8004622C prev;
    s32 hit;

    prev = *(Vec_8004622C *)&arg->pos_x;
    actor->velX += actor->accX;
    actor->posX += actor->velX;
    actor->velY += actor->accY;
    actor->posY += actor->velY;
    actor->velZ += actor->accZ;
    actor->posZ += actor->velZ;
    next = *(Vec_8004622C *)&arg->pos_x;
    if (arg->variant != 0) {
        Pickup_life_turn(arg);
    } else {
        Pickup_money_turn(arg);
    }
    hit = Vec_map_collide(&next, &prev, 1, &Pickup_body_box_tbl[arg->variant][arg->step]);
    if (hit != 0) {
        actor->posX = next.x;
        actor->posY = next.y;
        actor->posZ = next.z;
        if ((hit & 0x1000) || --arg->timer == 0) {
            if ((actor->velY >> 1) < 2) {
                arg->timer = 0x96;
                arg->mode++;
                actor->velY = 0;
                arg->matrix[1] = arg->matrix[2] = arg->matrix[3] = arg->matrix[5] =
                    arg->matrix[6] = arg->matrix[7] = 0;
                arg->matrix[0] = arg->matrix[4] = arg->matrix[8] = actor->spin;
                RotMatrixY((s16)arg->tumble_yaw, &arg->matrix[0]);
            }
            actor->velY >>= 1;
        }
        Vec_map_reflect(&arg->speed_x, hit);
    }
    Pickup_take_try(arg);
}
#undef actor

/* A pickup lying still: falls while there is room below it, and tests for the player. When the timer ends
   the next mode (blinking) starts with 30 to 37 frames. */
void Pickup_rest(EFFECT87_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_80046438;
    typedef struct { s16 f[6]; } Shape_80046438;
    extern Shape_80046438 Pickup_body_box_tbl[][4];
    extern s32 Map_ground_height_box_get();
    s32 Vec_map_collide();
    void Pickup_take_try();
    extern int rand();
    void Pickup_money_turn();
    Vec_80046438 next;
    s32 floor;
    s32 temp; /* one scratch value: height above floor, posY, the compare, the hit result */

    if (--actor->timer == 0) {
        actor->mode++;
        actor->timer = (rand() & 7) + 0x1E;
    }
    floor = Map_ground_height_box_get(&actor->pos_x, &Pickup_body_box_tbl[actor->variant][actor->step], (s16)actor->speed_y, 0xFFFF);
    temp = Pickup_body_box_tbl[actor->variant][actor->step].f[5] + 1;
    next = *(Vec_80046438 *)&actor->pos_x;
    floor -= temp;
    temp = actor->pos_y;
    temp = temp < floor;
    if (temp) {
        actor->speed_y += actor->accel_y;
        actor->pos_y += actor->speed_y;
    }
    temp = Vec_map_collide(&actor->pos_x, &next, 1, &Pickup_body_box_tbl[actor->variant][actor->step]);
    Pickup_take_try(actor);
    if (actor->variant == 0) {
        Pickup_money_turn(actor);
    }
}

/* The same as the lying pickup, but it shows and hides every other frame. When the timer ends the next
   mode starts. */
void Pickup_blink(EFFECT87_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800465C8;
    typedef struct { s16 f[6]; } Shape_800465C8;
    extern Shape_800465C8 Pickup_body_box_tbl[][4];
    extern s32 Map_ground_height_box_get();
    s32 Vec_map_collide();
    void Pickup_take_try();
    void Pickup_money_turn();
    Vec_800465C8 next;
    s32 floor;
    s32 temp; /* one scratch value: height above floor, posY, the compare, the hit result */

    actor->flags ^= 2;
    if (--actor->timer == 0) {
        actor->mode++;
    }
    floor = Map_ground_height_box_get(&actor->pos_x, &Pickup_body_box_tbl[actor->variant][actor->step], (s16)actor->speed_y, 0xFFFF);
    temp = Pickup_body_box_tbl[actor->variant][actor->step].f[5] + 1;
    next = *(Vec_800465C8 *)&actor->pos_x;
    floor -= temp;
    temp = actor->pos_y;
    temp = temp < floor;
    if (temp) {
        actor->speed_y += actor->accel_y;
        actor->pos_y += actor->speed_y;
    }
    temp = Vec_map_collide(&actor->pos_x, &next, 1, &Pickup_body_box_tbl[actor->variant][actor->step]);
    Pickup_take_try(actor);
    if (actor->variant == 0) {
        Pickup_money_turn(actor);
    }
}

