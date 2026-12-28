#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_effect_init.h"
#include "auto_draft.h"

/* Split from Code801000B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor10_talker_run and no later than Effect0F_init. */

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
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
    if (--effect->phase.bytes.life_timer == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFDFDFE0;
        effect->size += 8;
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
    s16 size = effect->size;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->size = size - 8;
        effect->sprite_color -= effect->color_step;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->act == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFF5F5F6;
        effect->size += effect->xC;
        effect->act--;
    }
}

/* Entry: runs the mode routine. */
void Small_obj0B_main(SMALL_OBJ_WORK *obj) {
    Small_obj0B_mode_tbl[obj->mode](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(SMALL_OBJ0B_WORK *actor) {
    s32 *face;

    actor->flags |= 6;
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    RotMatrixY(actor->quarter_turns << 0xA, actor->rotation);
    actor->color = 0x808080;
    actor->mode++;
    face = Model_face_get((s32)actor->model_data, 0x10000);
    PRIM = face;
    switch (actor->variant) {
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
void Small_obj0B_play(SMALL_OBJ0B_WORK *obj) {
    s32 cell;

    cell = Map_cell_get(&obj->x);
    if ((cell == Map_cell_get(Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        obj->shrink_timer = 0x18;
        obj->mode++;
    }
}

extern u8 Small_obj0B_face_v_step_tbl[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(SMALL_OBJ0B_WORK *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj->shrink_timer != 0) {
        obj->shrink_timer--;
        obj->rotation[0] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[2] = 0x1000;
        obj->rotation[3] = 0;
        obj->rotation[4] = 0x1000;
        *(s16 *)&obj->rotation[2] = (obj->shrink_timer << 0xC) / 24;
        RotMatrixY(obj->quarter_turns << 0xA, obj->rotation);
        for (i = 0; i < 4; i++) {
            face = obj->first_face + i * 0xC;
            face[1] += Small_obj0B_face_v_step_tbl[i][0];
            face[3] += Small_obj0B_face_v_step_tbl[i][1];
            face[5] += Small_obj0B_face_v_step_tbl[i][2];
            face[7] += Small_obj0B_face_v_step_tbl[i][3];
        }
    } else {
        obj->mode++;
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

extern u8 Small_obj0B_face_v_step_tbl[][4];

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

            face->u0 -= Small_obj0B_face_v_step_tbl[i][0];
            face->v0 -= Small_obj0B_face_v_step_tbl[i][1];
            face->u1 -= Small_obj0B_face_v_step_tbl[i][2];
            face->v1 -= Small_obj0B_face_v_step_tbl[i][3];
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
void Small_obj28_main(SMALL_OBJ28_WORK *bomb) {
    Small_obj28_mode_tbl[bomb->mode]();
    bomb->hit_word = 0;
}

#include "stage_area_sprite.h"
extern u8 Small_obj28_examine_box[];
extern AreaSpriteImage Small_obj28_image_tbl[];
extern AreaSpriteSize Small_obj28_size_tbl[];
void Small_obj_free();
void func_8007BAC8();

/* Sets up a sprite whose picture depends on the current area. */
extern u16 Game_stage_no;
void ScaleMatrix(void *, s32 *);
void Obj_model_set(s32, s32);
/* Init of small object 0x28. Variant 0 gets a model; the others a sprite whose picture is looked
 * up by stage number (freed if the stage has none) and whose size by variant. */
void Small_obj28_init(SMALL_OBJ28_WORK *obj) {
    s32 scale[4];
    u8 i;

    obj->flags |= 2;
    if (obj->variant == 0) {
        obj->flags |= 4;
        Obj_model_set((s32)obj, (s32)(&obj->variant));
        obj->rotation[0] = 0x1000;
        obj->rotation[2] = 0x1000;
        obj->rotation[4] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[3] = 0;
        obj->matrix_x = 0;
        obj->matrix_y = 0;
        obj->matrix_z = 0;
        scale[0] = scale[1] = scale[2] = 0x300;
        ScaleMatrix(obj->rotation, scale);
        func_8007BAC8(0x400, obj->rotation);
        obj->color = 0x808080;
    } else {
        for (i = 0; Small_obj28_image_tbl[i].area != *(s8 *)&Game_stage_no; i++) {
            if (Small_obj28_image_tbl[i].area < 0) {
                Small_obj_free(obj);
                return;
            }
        }
        obj->flags |= 0x28;
        ((SMALL_OBJ28_SPRITE_WORK *)obj)->sprite_u = Small_obj28_size_tbl[obj->variant].width;
        ((SMALL_OBJ28_SPRITE_WORK *)obj)->sprite_v = Small_obj28_size_tbl[obj->variant].height;
        *(s16 *)&obj->rotation[3] = Small_obj28_size_tbl[obj->variant].offsetY;
        ((s16 *)&obj->rotation[3])[1] = Small_obj28_size_tbl[obj->variant].offsetX;
        obj->rotation[0] = 0x808080;
        *(s16 *)&obj->rotation[1] = (u16)obj->x;
        ((s16 *)&obj->rotation[1])[1] = (u16)obj->y;
        *(s16 *)&obj->rotation[2] = (u16)obj->z;
        if (obj->variant != 3) {
            obj->sprite_texture = (((Small_obj28_image_tbl[i].clutY << 6) | (Small_obj28_image_tbl[i].clutX / 16)) << 16)
                | ((Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row);
        } else {
            obj->sprite_texture = (Small_obj28_image_tbl[i].page << 7) | (Small_obj28_image_tbl[i].column << 5) | Small_obj28_image_tbl[i].row | 0x3EC00000;
            ((u16 *)&obj->rotation[1])[1] -= *(u16 *)&obj->rotation[3];
        }
    }
    obj->examine_box = Small_obj28_examine_box;
    obj->hit_word = 0;
    ((SMALL_OBJ28_SPRITE_WORK *)obj)->unk_4C = 0;
    obj->mode++;
}

#include "stage_effect_pos.h"
void Small_obj28_anim_set(SMALL_OBJ28_SPRITE_WORK *arg0);
extern u8 *Player_examine_obj;
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Mode 1 of small object 0x28: goes to mode 2 when the player examines it. Keeps a hit sphere of radius 0x28 on
   it, at 0x38 for variant 0 and else at 0x1C; variants other than 0 and 3 also have byte 0x22 stepped by the
   frame counter. */
void Small_obj28_play(SMALL_OBJ28_WORK *actor) {
    EffectPos pos;

    if (Player_examine_obj == actor) {
        actor->mode++;
    }
    if (actor->variant == 0) {
        pos = *(EffectPos *)&actor->x;
    } else {
        pos.x = *(u16 *)&actor->rotation[1];
        pos.y = ((u16 *)&actor->rotation[1])[1];
        pos.z = *(u16 *)&actor->rotation[2];
        pos.pad = 0;
        if (actor->variant != 3) {
            Small_obj28_anim_set(actor);
        }
    }
    Hit_sphere_add(&pos, 0x28, 0, 0x8000, actor->id, &actor->hit_word, 0x4000000, 0, 0x80);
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
void Small_obj28_anim_set(SMALL_OBJ28_SPRITE_WORK *obj) {
    obj->sprite_u = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

/* Entry: runs the mode routine. */
void Eve_work0E_main(EVE_OBJ_WORK *obj) {
    Eve_work0E_mode_tbl[obj->mode](obj);
}

/* Clears the action, step and side bytes and goes to mode 1. Byte 0xA is the scroll offset and
   byte 0xB the direction. */
void Eve_work0E_init(EVE_OBJ_WORK *work) {
    work->act = 0;
    work->step = 0;
    work->xB = 0;
    work->mode++;
}

#include "stage_texture_scroll.h"
extern ScrollEntry Eve_work0E_scroll_tbl[];
extern u8 *Draw_buf_now;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* While the variant's story flag is set, redraws a scrolling texture: copies the 64-row strip at the
   table's place to the 64 rows above it, wrapped by the offset, and the same at half size. Byte 0xC: 1 skips
   the half size copy, 2 skips the full one. The offset then moves by the table's speed; byte 0xB picks the way. */
void Eve_work0E_play(EVE_OBJ_WORK *work) {
    ScrollRect rect;
    s32 variant = work->variant;
    s32 scroll = work->step;
    ScrollMovePrim *prim;

    if (Sce_flag_test(Eve_work0E_scroll_tbl[variant].flag) == 0) {
        return;
    }
    if ((s8)work->xC != 2) {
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
    if ((s8)work->xC != 1) {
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
    if (work->xB != 0) {
        work->step = (work->step + Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    } else {
        work->step = (work->step - Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    }
}

