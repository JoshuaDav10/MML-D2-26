#include "common.h"
#include "stage_effect_init.h"
#include "auto_draft.h"

/* Split from Code801000B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor10_talker_run and no later than Effect0F_init. */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;
s32  Sce_flag_test(s32 id);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern s32  Map_cell_get(void *);
extern u8   Player_pos[];

/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Mode 2: picks red, green or yellow by byte 0xC, then brightens while the size grows by 6 up to 0x20 or more;
 * then sets the size to 0 and stays. */
void Effect0F_grow_brighten(ColorFade *fade) {
    switch (fade->state) {
    case 0:
        fade->state = 1;
        switch (fade->kind) {
        case 0:
            fade->color = 0x2E000080;
            fade->step = 8;
            break;
        case 1:
            fade->color = 0x2E008000;
            fade->step = 0x800;
            break;
        case 2:
            fade->color = 0x2E008080;
            fade->step = 0x808;
            break;
        }
    case 1:
        if (fade->level >= 0x20) {
            fade->state = 2;
            fade->level = 0;
        } else {
            fade->level += 6;
            fade->color += fade->step;
        }
        break;
    case 2:
        break;
    }
}

/* Mode 3: each frame shrinks by 8 and takes the value at +0x26 off the colour; freed when the size is 0 or less. */
void Effect0F_shrink(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Entry: runs the mode routine. */
void Small_obj0B_main(u8 *obj) {
    Small_obj0B_mode_tbl[obj[0x8]](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(u8 *actor) {
    s32 *face;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    face = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = face;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *face = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *face = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *face = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *face = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

/* Full height: when the player is on the same map cell value as this object and story flag 0x7B1 is
   set, starts the 24 frames of shrinking (mode 2). */
void Small_obj0B_play(void *obj) {
    s32 cell;

    cell = Map_cell_get(obj + 0x38);
    if ((cell == Map_cell_get(Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(obj, s8 *, 0xB) = 0x18;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
}

extern u8 D_8010E168[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(u8 *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj[0xB] != 0) {
        obj[0xB]--;
        M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x1C) = 0;
        M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x24) = 0;
        M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
        M2C_FIELD(obj, s16 *, 0x20) = (obj[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(obj, s8 *, 0xC) << 0xA, obj + 0x18);
        for (i = 0; i < 4; i++) {
            face = M2C_FIELD(obj, u8 **, 0x44) + i * 0xC;
            face[1] += D_8010E168[i][0];
            face[3] += D_8010E168[i][1];
            face[5] += D_8010E168[i][2];
            face[7] += D_8010E168[i][3];
        }
    } else {
        obj[8]++;
    }
}

/* Shrunk away: once the player is on the same map cell value and story flag 0x7B1 is clear, goes
   to mode 4 to grow back. */
void Small_obj0B_hidden(ENEMY_WORK *obj) {
    if (Map_cell_get(obj->name) == Map_cell_get(Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            obj->routine++;
            obj->step = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_8010E168[][4];

/* Growing back: takes the Y scale from 0 up to 1 over 24 frames, moving the V texture coordinates
   back, then returns to mode 1. */
void Small_obj0B_grow(SinkEffect *obj) {
    s32 pad[4];
    s32 i;

    if (obj->count < 0x18) {
        obj->count++;
        obj->matrix[0] = 0x1000;
        obj->matrix[1] = 0;
        obj->matrix[2] = 0x1000;
        obj->matrix[3] = 0;
        obj->matrix[4] = 0x1000;
        *(s16 *)&obj->matrix[2] = (obj->count << 12) / 24;
        RotMatrixY(obj->dir << 10, obj->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *face = &obj->prims[i];

            face->u0 -= D_8010E168[i][0];
            face->v0 -= D_8010E168[i][1];
            face->u1 -= D_8010E168[i][2];
            face->v1 -= D_8010E168[i][3];
        }
    } else {
        obj->mode = 1;
    }
}

/* Does nothing. */
void Small_obj0B_mode5(EVE_WORK *work) {
}
/* Does nothing. */
void Small_obj0B_mode6(EVE_WORK *work) {
}
extern s32 (*Small_obj28_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj28_main(void *bomb) {
    Small_obj28_mode_tbl[M2C_FIELD(bomb, u8 *, 8)]();
    M2C_FIELD(bomb, s32 *, 0x48) = 0;
}

#include "stage_area_sprite.h"
extern u8 D_8010E184[];
extern AreaSpriteImage Small_obj28_image_tbl[];
extern AreaSpriteSize Small_obj28_size_tbl[];
M2C_UNK Small_obj_free();
M2C_UNK func_8007BAC8();

/* Sets up a sprite whose picture depends on the current area. */
extern u16 Game_stage_no;
void ScaleMatrix(void *, s32 *);
void Obj_model_set(s32, s32);
/* Init of small object 0x28. Variant 0 gets a model; the others a sprite whose picture is looked
 * up by stage number (freed if the stage has none) and whose size by variant. */
void Small_obj28_init(u8 *obj) {
    s32 scale[4];
    u8 i;

    obj[0] |= 2;
    if (obj[3] == 0) {
        obj[0] |= 4;
        Obj_model_set((s32)obj, (s32)(obj + 3));
        *(s32 *)(obj + 0x18) = 0x1000;
        *(s32 *)(obj + 0x20) = 0x1000;
        *(s32 *)(obj + 0x28) = 0x1000;
        *(s32 *)(obj + 0x1C) = 0;
        *(s32 *)(obj + 0x24) = 0;
        *(s32 *)(obj + 0x2C) = 0;
        *(s32 *)(obj + 0x30) = 0;
        *(s32 *)(obj + 0x34) = 0;
        scale[0] = scale[1] = scale[2] = 0x300;
        ScaleMatrix(obj + 0x18, scale);
        func_8007BAC8(0x400, obj + 0x18);
        *(s32 *)(obj + 0x40) = 0x808080;
    } else {
        for (i = 0; Small_obj28_image_tbl[i].area != *(s8 *)&Game_stage_no; i++) {
            if (Small_obj28_image_tbl[i].area < 0) {
                Small_obj_free(obj);
                return;
            }
        }
        obj[0] |= 0x28;
        obj[0x22] = Small_obj28_size_tbl[obj[3]].width;
        obj[0x23] = Small_obj28_size_tbl[obj[3]].height;
        *(s16 *)(obj + 0x24) = Small_obj28_size_tbl[obj[3]].offsetY;
        *(s16 *)(obj + 0x26) = Small_obj28_size_tbl[obj[3]].offsetX;
        *(s32 *)(obj + 0x18) = 0x808080;
        *(s16 *)(obj + 0x1C) = *(u16 *)(obj + 0x38);
        *(s16 *)(obj + 0x1E) = *(u16 *)(obj + 0x3A);
        *(s16 *)(obj + 0x20) = *(u16 *)(obj + 0x3C);
        if (obj[3] != 3) {
            *(s32 *)(obj + 0x14) = (((Small_obj28_image_tbl[i].clutY << 6) | (Small_obj28_image_tbl[i].clutX / 16)) << 16)
                | ((Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row);
        } else {
            *(s32 *)(obj + 0x14) = (Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row | 0x3EC00000;
            *(u16 *)(obj + 0x1E) -= *(u16 *)(obj + 0x24);
        }
    }
    *(u8 **)(obj + 0x10) = D_8010E184;
    *(s32 *)(obj + 0x48) = 0;
    *(s32 *)(obj + 0x4C) = 0;
    obj[8]++;
}

#include "stage_effect_pos.h"
void Small_obj28_anim_set(void *arg0);
extern u8 *Player_examine_obj;
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Mode 1 of small object 0x28: goes to mode 2 when the player examines it. Keeps a hit sphere of radius 0x28 on
   it, at 0x38 for variant 0 and else at 0x1C; variants other than 0 and 3 also have byte 0x22 stepped by the
   frame counter. */
void Small_obj28_play(u8 *actor) {
    EffectPos pos;

    if (Player_examine_obj == actor) {
        actor[8]++;
    }
    if (actor[3] == 0) {
        pos = *(EffectPos *)(actor + 0x38);
    } else {
        pos.x = *(u16 *)(actor + 0x1C);
        pos.y = *(u16 *)(actor + 0x1E);
        pos.z = *(u16 *)(actor + 0x20);
        pos.pad = 0;
        if (actor[3] != 3) {
            Small_obj28_anim_set(actor);
        }
    }
    Hit_sphere_add(&pos, 0x28, 0, 0x8000, actor[1], actor + 0x48, 0x4000000, 0, 0x80);
}

RODATA_FILE(01);
extern u8 Player_work[];
extern s32 Moji_flag;
void Sce_flag_on();
s32 Pl_control_take_try();
void Pl_control_return();
void Text_found_start();
void func_8007BE08();

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[5];
    u8 step, count;
    u8 padB[0xD];
    s32 matrix[8];
    s16 x, y, z;
} Actor_80108DA4;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA[2];
    s32 mode;
    u8 pad10[4];
    s16 x, y, z;
    u8 pad1A[0xA7 - 0x1A];
    s8 frame;
    u8 padA8[0x184 - 0xA8];
    s32 held;
    u8 pad188[0x448 - 0x188];
    u8 action;
} Player_80108DA4;

/* Picking up a story item: takes hold of the player, plays the raise and the message (variant 0
 * shows its model turning above the player), then sets the item's story flag, lets the player go
 * and frees the object. */
void Small_obj28_item_get(void *arg) {
    s32 scale[4];
    Actor_80108DA4 *actor = arg;
    Player_80108DA4 *player = (Player_80108DA4 *)&Player_work;
    extern s32 Small_obj28_message_tbl[];
    extern s32 Small_obj28_flag_tbl[];

    switch (actor->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->state = 3;
            player->step = 0;
            player->mode = 0;
            actor->step++;
        }
        break;
    case 1:
        player->action = 0x34;
        actor->count = 0;
        actor->step++;
        break;
    case 2:
        if (actor->count > 0x10) {
            actor->count = 0;
            actor->flags &= ~2;
            actor->step++;
        } else {
            actor->count++;
        }
        break;
    case 3:
        if (player->frame < 0) {
            ((void (*)(s32, s32, s32, s32))Text_found_start)(2, 0, Small_obj28_message_tbl[actor->kind], 0);
            if (actor->kind == 0) {
                actor->flags |= 2;
                actor->x = player->x;
                actor->y = player->y - 0xC8;
                actor->z = player->z;
            }
            actor->step++;
        }
        break;
    case 4:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            if (actor->kind == 0) {
                actor->matrix[0] = 0x1000;
                actor->matrix[1] = 0;
                actor->matrix[2] = 0x1000;
                actor->matrix[3] = 0;
                actor->matrix[4] = 0x1000;
                actor->matrix[5] = 0;
                actor->matrix[6] = 0;
                actor->matrix[7] = 0;
                scale[0] = scale[1] = scale[2] = 0x400;
                ((void (*)(void *, s32 *))ScaleMatrix)(actor->matrix, scale);
                ((void (*)(s32, void *))func_8007BE08)(0, actor->matrix);
                ((void (*)(s32, void *))RotMatrixY)(actor->count << 4, actor->matrix);
                ((void (*)(s32, void *))func_8007BAC8)(0, actor->matrix);
            }
            actor->count += 10;
        } else {
            if (actor->kind == 0) {
                player->action = 0x35;
                actor->step++;
            } else {
                actor->step = 10;
            }
            actor->flags &= ~2;
        }
        break;
    case 5:
        if (player->frame < 0) {
            actor->step = 10;
        }
        break;
    case 10:
        ((void (*)(s32))Sce_flag_on)(Small_obj28_flag_tbl[actor->kind]);
        ((void (*)(void *))Pl_control_return)(player);
        player->held = 0;
        player->flags |= 2;
        ((void (*)(void *))Small_obj_free)(actor);
        break;
    }
}

/* Sets byte 0x22 of the sprite from the frame counter, stepping through four values 0x20 apart. */
void Small_obj28_anim_set(void *obj) {
    M2C_FIELD(obj, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

/* Entry: runs the mode routine. */
void Eve_work0E_main(u8 *obj) {
    Eve_work0E_mode_tbl[obj[0x8]](obj);
}

/* Clears the action, step and side bytes and goes to mode 1. Byte 0xA is the scroll offset and
   byte 0xB the direction. */
void Eve_work0E_init(void *work) {
    M2C_FIELD(work, s8 *, 9) = 0;
    M2C_FIELD(work, s8 *, 0xA) = 0;
    M2C_FIELD(work, s8 *, 0xB) = 0;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

#include "stage_texture_scroll.h"
extern ScrollEntry Eve_work0E_scroll_tbl[];
extern u8 *Draw_buf_now;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* While the variant's story flag is set, redraws a scrolling texture: copies the 64-row strip at the
   table's place to the 64 rows above it, wrapped by the offset, and the same at half size. Byte 0xC: 1 skips
   the half size copy, 2 skips the full one. The offset then moves by the table's speed; byte 0xB picks the way. */
void Eve_work0E_play(u8 *work) {
    ScrollRect rect;
    s32 variant = work[3];
    s32 scroll = work[0xA];
    ScrollMovePrim *prim;

    if (Sce_flag_test(Eve_work0E_scroll_tbl[variant].flag) == 0) {
        return;
    }
    if (M2C_FIELD(work, s8 *, 0xC) != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = Eve_work0E_scroll_tbl[variant].bigX;
        rect.y = Eve_work0E_scroll_tbl[variant].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].bigX, Eve_work0E_scroll_tbl[variant].bigY - 0x40);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = Eve_work0E_scroll_tbl[variant].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].bigX, Eve_work0E_scroll_tbl[variant].bigY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    scroll >>= 1;
    if (M2C_FIELD(work, s8 *, 0xC) != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = Eve_work0E_scroll_tbl[variant].smallX;
        rect.y = Eve_work0E_scroll_tbl[variant].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].smallX, Eve_work0E_scroll_tbl[variant].smallY - 0x20);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = Eve_work0E_scroll_tbl[variant].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].smallX, Eve_work0E_scroll_tbl[variant].smallY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    if (work[0xB] != 0) {
        work[0xA] = (work[0xA] + Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    } else {
        work[0xA] = (work[0xA] - Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    }
}

