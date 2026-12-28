#include "common.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_SetRotMatrix
#define gte_SetRotMatrix(m)                                                    \
    __asm__ volatile("lw $12, 0(%0)\n"                                         \
                     "lw $13, 4(%0)\n"                                         \
                     "ctc2 $12, $0\n"                                          \
                     "ctc2 $13, $1\n"                                          \
                     "lw $12, 8(%0)\n"                                         \
                     "lw $13, 12(%0)\n"                                        \
                     "lw $14, 16(%0)\n"                                        \
                     "ctc2 $12, $2\n"                                          \
                     "ctc2 $13, $3\n"                                          \
                     "ctc2 $14, $4"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_SetTransMatrix
#define gte_SetTransMatrix(m)                                                  \
    __asm__ volatile("lw $12, 20(%0)\n"                                        \
                     "lw $13, 24(%0)\n"                                        \
                     "ctc2 $12, $5\n"                                          \
                     "lw $14, 28(%0)\n"                                        \
                     "ctc2 $13, $6\n"                                          \
                     "ctc2 $14, $7"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif

/* Once a frame, clears the target point of every shot that holds a homing slot, so the
   target has to send it again. Each point is projected first, but the results are not used. */
void Homing_points_clear(void) {
    extern u32 Homing_slots_used[];
    extern u8 *Homing_shot_tbl[];
    s32 screen[2];
    s32 depth[2];
    u32 mask;
    s32 i;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransMatrix(0x1F800008);
    mask = Homing_slots_used[0] & ~0xFF;
    if (mask != 0) {
        for (i = 0; i < 0x18; i++) {
            if (mask > 0x7FFFFFFF) {
                gte_ldv0(&((HOMING_SHOT *)Homing_shot_tbl[i])->target_point[0]);
                gte_rtps();
                *(s32 *)&((HOMING_SHOT *)Homing_shot_tbl[i])->target_point[0] = 0;
                *(s32 *)&((HOMING_SHOT *)Homing_shot_tbl[i])->target_point[2] = 0;
                gte_stszotz(depth);
                gte_stsxy(screen);
            }
            mask <<= 1;
        }
    }
}

/* Writes to `out` a view matrix from 0x96 above player `index`, facing along the heading plus the
   turn at +0x116 (plus half a turn), tilted by `pitch`. No caller has been found in the C. */
void *Pl_view_matrix(void *out, s32 index, s32 pitch) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800355F0;
    typedef struct { s32 vx, vy, vz, pad; } Vec_800355F0;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800355F0;
    typedef struct { u8 pad0[0x14]; s16 x, y, z; u8 pad1a[0x3C]; u16 yaw; u8 pad58[0xBE]; u16 turn; u8 pad118[0x4DC]; } Pl_800355F0;
    extern Pl_800355F0 Player_work[];
    void RotMatrixYXZ();
    void TransposeMatrix();
    void ApplyMatrixLV();
    SVec_800355F0 rot;
    Vec_800355F0 offset;
    Matrix_800355F0 turn;
    Matrix_800355F0 view;

    rot.vx = -pitch & 0xFFF;
    rot.vy = (Player_work[index].yaw + Player_work[index].turn + 0x800) & 0xFFF;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &turn);
    TransposeMatrix(&turn, &view);
    offset.vx = -Player_work[index].x;
    offset.vy = 0x96 - Player_work[index].y;
    offset.vz = -Player_work[index].z;
    ApplyMatrixLV(&view, &offset, view.t);
    *(Matrix_800355F0 *)out = view;
    return out;
}

/* Fires one player shot from one of the player's two weapons (first picks weapon and muzzle) and
   takes one round, except for 0x7FFF (unlimited) and weapons 4, 7, 12 and 13. An index of 0 or
   more is a hit list entry to home on, if a homing slot is free. */
void Pl_shot_fire(s32 ignored_a, s32 ignored_b, void *arg, s32 index, s32 first) {
    typedef struct { s16 count; s16 pad[3]; } Ammo_80035724;
    typedef struct {
        u8 pad0; u8 group; u8 pad2[0x54];
        u16 angle; u8 pad58[0x118];
        s8 weapons[2]; u8 pad172[0x256];
        u16 muzzle1[3]; u8 pad3CE[0x12];
        u16 muzzle2[3]; u8 pad3E6[0x114];
        Ammo_80035724 ammo[1];
    } Actor_80035724;
    typedef struct {
        u8 active; u8 pad1; u8 type; u8 flags; u8 pad4[8];
        u8 group; u8 slot; u8 padE[6];
        s16 pos[3]; s16 first;
        s32 fixed[3]; u8 pad28[0x3C];
        u16 angle;
    } Shot_80035724;
    typedef struct { s32 attr; s32 pad[2]; } Attr_80035724;
    typedef struct { u8 type; u8 pad[11]; } Weapon_80035724;
    extern Attr_80035724 Hit_list_attr[];
    extern Weapon_80035724 Weapon_shot_type_tbl[];
    Shot_80035724 *Pl_shot_alloc();
    s32 Homing_slot_alloc();
#define actor ((Actor_80035724 *)arg)
    Shot_80035724 *shot;
    s32 weapon;
    s32 slot;

    shot = Pl_shot_alloc();
    if (shot != 0) {
        shot->flags = 0;
        if (index >= 0) {
            slot = Homing_slot_alloc(shot, Hit_list_attr[index].attr & 0x7FFFFF);
            shot->slot = slot;
            if ((s8)slot >= 0) {
                shot->flags = 0x80;
            }
        }
        shot->active = 1;
        if (first != 0) {
            weapon = actor->weapons[0];
            shot->type = Weapon_shot_type_tbl[weapon].type;
            shot->pos[0] = actor->muzzle1[0];
            shot->pos[1] = actor->muzzle1[1];
            shot->pos[2] = actor->muzzle1[2];
            if (actor->ammo[weapon].count != 0x7FFF && weapon != 4 && weapon != 7 && (u32)(weapon - 0xC) >= 2) {
                actor->ammo[weapon].count--;
            }
        } else {
            weapon = actor->weapons[1];
            shot->type = Weapon_shot_type_tbl[weapon].type;
            shot->pos[0] = actor->muzzle2[0];
            shot->pos[1] = actor->muzzle2[1];
            shot->pos[2] = actor->muzzle2[2];
            if (actor->ammo[weapon].count != 0x7FFF && weapon != 4 && weapon != 7 && (u32)(weapon - 0xC) >= 2) {
                actor->ammo[weapon].count--;
            }
        }
        shot->first = first;
        shot->group = actor->group;
        shot->fixed[0] = shot->pos[0] << 16;
        shot->fixed[1] = shot->pos[1] << 16;
        shot->fixed[2] = shot->pos[2] << 16;
        shot->angle = actor->angle;
    }
#undef actor
}

