#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
#include "stage_anim_32538.h"

/* Obj_anim_step without the matrices: advances the animation one frame and unpacks the
 * pose. Callers build the matrices themselves, e.g. with Obj_model_build_rot. */
void Obj_anim_step_pose(MODEL_OBJ *actor, s16 unused) {
    Frame_80032538 *frame = (Frame_80032538 *)actor->anim_step;
    s8 next;
    s32 count;
    void Obj_pose_unpack();

    count = actor->anim_frames_left - 1;
    actor->anim_frames_left = count;
    if ((count << 24) == 0) {
        next = frame->next;
        if (next < 0) {
            if (next == -1) {
                actor->anim_frames_left = frame->time;
            } else {
                frame = (Frame_80032538 *)actor->anim_steps + (next & 0x7F);
                actor->anim_step = frame;
                *(s32 *)&actor->anim_frame = *(s32 *)frame; /* pose, time and next at once */
            }
        } else {
            frame = ((Frame_80032538 *)actor->anim_step)++;
            *(s32 *)&actor->anim_frame = *(s32 *)&frame[1];
        }
    }
    Obj_pose_unpack(actor);
}

/* Builds the matrices and positions of the player's fifteen parts from the poses in the
 * scratchpad. The half word at +0x106 picks the track for the upper parts: 1, 2 and 3 all
 * take the body (parts 0 and 1) from the second track, with parts 2-4 (1), parts 5-7 (2)
 * or both groups (3). Any other value uses the main track. Parts 8-14 and the root offset
 * always come from the main track. */
void Pl_model_build(PLAYER_WORK *obj) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800325D4;
    typedef struct { s32 vx, vy, vz, pad; } Vec_800325D4;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800325D4;
    void Mtx_stack_init();
    void Mtx_stack_push();
    void Mtx_stack_pop();
    void Pl_part_build();
    void RotMatrix();
    void ApplyMatrix();
    extern SVec_800325D4 *Pl_joint_offsets;
    SVec_800325D4 *pose;
    SVec_800325D4 *offsets;
    SVec_800325D4 *body;
    SVec_800325D4 *left;
    SVec_800325D4 *right;
    SVec_800325D4 rot;
    Vec_800325D4 moved;

    Mtx_stack_init();
    ((Matrix_800325D4 *)0x1F8000C0)->t[0] = obj->x << *(u8 *)0x1F800074;
    ((Matrix_800325D4 *)0x1F8000C0)->t[1] = obj->y << *(u8 *)0x1F800074;
    ((Matrix_800325D4 *)0x1F8000C0)->t[2] = obj->z << *(u8 *)0x1F800074;
    rot.vx = 0;
    rot.vy = (u16)obj->heading - obj->yaw_offset;
    rot.vz = 0;
    RotMatrix(&rot, (Matrix_800325D4 *)0x1F8000C0);
    *(Matrix_800325D4 *)&obj->root_matrix = *(Matrix_800325D4 *)0x1F8000C0;
    pose = (SVec_800325D4 *)0x1F800120;
    offsets = Pl_joint_offsets;
    Mtx_stack_push((Matrix_800325D4 *)0x1F8000C0);
    Pl_part_build(obj, 0, &pose[1], &pose[0]);
    Pl_part_build(obj, 8, &pose[9], &offsets[8]);
    Mtx_stack_push((Matrix_800325D4 *)0x1F8000C0);
    Pl_part_build(obj, 9, &pose[10], &offsets[9]);
    Pl_part_build(obj, 10, &pose[11], &offsets[10]);
    Pl_part_build(obj, 11, &pose[12], &offsets[11]);
    Mtx_stack_pop((Matrix_800325D4 *)0x1F8000C0);
    Pl_part_build(obj, 12, &pose[13], &offsets[12]);
    Pl_part_build(obj, 13, &pose[14], &offsets[13]);
    Pl_part_build(obj, 14, &pose[15], &offsets[14]);
    Mtx_stack_pop((Matrix_800325D4 *)0x1F8000C0);

    switch (obj->anim2_parts) {
    case 0:
    default:
        body = (SVec_800325D4 *)0x1F800120;
        left = (SVec_800325D4 *)0x1F800120;
        right = (SVec_800325D4 *)0x1F800120;
        break;
    case 1:
        body = (SVec_800325D4 *)0x1F8001A0;
        left = (SVec_800325D4 *)0x1F8001A0;
        right = (SVec_800325D4 *)0x1F800120;
        break;
    case 2:
        body = (SVec_800325D4 *)0x1F8001A0;
        left = (SVec_800325D4 *)0x1F800120;
        right = (SVec_800325D4 *)0x1F8001A0;
        break;
    case 3:
        body = (SVec_800325D4 *)0x1F8001A0;
        left = (SVec_800325D4 *)0x1F8001A0;
        right = (SVec_800325D4 *)0x1F8001A0;
        break;
    }
    Pl_part_build(obj, 0, &body[1], &pose[0]);
    Mtx_stack_push((Matrix_800325D4 *)0x1F8000C0);
    rot = body[2];
    rot.vy += obj->turn_speed * 5;
    Pl_part_build(obj, 1, &rot, &offsets[1]);
    rot.vx = 0;
    rot.vy = -0x96;
    rot.vz = 0;
    ApplyMatrix((Matrix_800325D4 *)0x1F8000C0, &rot, &moved);
    obj->part_pos[15].x = ((Matrix_800325D4 *)0x1F8000C0)->t[0] + moved.vx;
    obj->part_pos[15].y = ((Matrix_800325D4 *)0x1F8000C0)->t[1] + moved.vy;
    obj->part_pos[15].z = ((Matrix_800325D4 *)0x1F8000C0)->t[2] + moved.vz;
    Mtx_stack_pop((Matrix_800325D4 *)0x1F8000C0);
    Mtx_stack_push((Matrix_800325D4 *)0x1F8000C0);
    Pl_part_build(obj, 2, &left[3], &offsets[2]);
    Pl_part_build(obj, 3, &left[4], &offsets[3]);
    Pl_part_build(obj, 4, &left[5], &offsets[4]);
    Mtx_stack_pop((Matrix_800325D4 *)0x1F8000C0);
    Mtx_stack_push((Matrix_800325D4 *)0x1F8000C0);
    Pl_part_build(obj, 5, &right[6], &offsets[5]);
    Pl_part_build(obj, 6, &right[7], &offsets[6]);
    Pl_part_build(obj, 7, &right[8], &offsets[7]);
    Mtx_stack_pop((Matrix_800325D4 *)0x1F8000C0);
}

/* Unpacks the current frames of the player's two animation tracks from 12-bit packed
 * triples into the two poses in the scratchpad. Joints that store only some angles get
 * zero for the rest. The first triple is the root's offset, not a rotation. */
void Pl_pose_unpack(PLAYER_WORK *obj) {
    void Mem_copy_words();
    s8 main_index;
    s8 second_index;
    u32 main_table;
    u32 second_table;
    s16 *out;
    u32 *in;
    u16 *root;

    main_index = obj->anim_no;
    switch (main_index >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        main_table = MEM_PL_POSES;
        break;
    case 4:
    case 5:
        main_table = MEM_PL_POSES_RIGHT;
        if (obj->weapon_right_no != 0) {
            main_table = MEM_PL_POSES_RIGHT_ARMED;
        }
        main_index -= 0x40;
        break;
    case 6:
    case 7:
        main_table = MEM_PL_POSES_LEFT;
        if (obj->weapon_left_no != 0) {
            main_table = MEM_PL_POSES_LEFT_ARMED;
        }
        main_index -= 0x60;
        break;
    case 8:
    default:
        main_table = MEM_PL_POSES_80;
        main_index -= 0x80;
        break;
    }
    second_index = obj->anim2_no;
    switch (second_index >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        second_table = MEM_PL_POSES;
        break;
    case 4:
    case 5:
        second_table = MEM_PL_POSES_RIGHT;
        if (obj->weapon_right_no != 0) {
            second_table = MEM_PL_POSES_RIGHT_ARMED;
        }
        second_index -= 0x40;
        break;
    case 6:
    case 7:
        second_table = MEM_PL_POSES_LEFT;
        if (obj->weapon_left_no != 0) {
            second_table = MEM_PL_POSES_LEFT_ARMED;
        }
        second_index -= 0x60;
        break;
    case 8:
    default:
        second_table = MEM_PL_POSES_80;
        second_index -= 0x80;
        break;
    }
    Mem_copy_words(((u32 **)main_table)[main_index][*obj->anim_step], (u32 *)0x1F800164, 0x12);
    Mem_copy_words(((u32 **)second_table)[second_index][*obj->anim2_step], (u32 *)0x1F8001D0, 0xC);

    /* Main track: 16 angle triples, eight 12-bit values in every three words. */
    out = (s16 *)0x1F800120;
    in = (u32 *)0x1F800164;
    *out++ = *in & 0xFFF;
    *out++ = (*in & 0xFFF000) >> 12;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    out++;
    *out++ = (*in & 0xFFF0) >> 4;
    *out++ = (*in & 0x0FFF0000) >> 16;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    out++;
    *out++ = (*in & 0xFFF00) >> 8;
    *out++ = (*in & 0xFFF00000) >> 20;
    in++;
    *out++ = *in & 0xFFF;
    out++;
    *out++ = (*in & 0xFFF000) >> 12;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    *out++ = (*in & 0xFFF0) >> 4;
    out++;
    *out++ = (*in & 0x0FFF0000) >> 16;
    *out++ = 0;
    *out++ = 0;
    out++;
    *out++ = 0;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    *out++ = (*in & 0xFFF00) >> 8;
    out++;
    *out++ = (*in & 0xFFF00000) >> 20;
    in++;
    *out++ = *in & 0xFFF;
    *out++ = (*in & 0xFFF000) >> 12;
    out++;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    *out++ = 0;
    *out++ = 0;
    out++;
    *out++ = 0;
    *out++ = (*in & 0xFFF0) >> 4;
    *out++ = (*in & 0x0FFF0000) >> 16;
    out++;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    *out++ = (*in & 0xFFF00) >> 8;
    *out++ = (*in & 0xFFF00000) >> 20;
    in++;
    out++;
    *out++ = *in & 0xFFF;
    *out++ = (*in & 0xFFF000) >> 12;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    out++;
    *out++ = (*in & 0xFFF0) >> 4;
    *out++ = 0;
    *out++ = 0;
    out++;
    *out++ = (*in & 0x0FFF0000) >> 16;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    *out++ = (*in & 0xFFF00) >> 8;
    out++;
    *out++ = (*in & 0xFFF00000) >> 20;
    in++;
    *out++ = *in & 0xFFF;
    *out++ = (*in & 0xFFF000) >> 12;
    out++;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    *out++ = 0;
    *out++ = 0;
    out++;
    *out++ = (*in & 0xFFF0) >> 4;
    *out++ = (*in & 0x0FFF0000) >> 16;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    out++;

    /* Second track: 9 angle triples. */
    out = (s16 *)0x1F8001A0;
    in = (u32 *)0x1F8001D0;
    *out++ = *in & 0xFFF;
    *out++ = (*in & 0xFFF000) >> 12;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    out++;
    *out++ = (*in & 0xFFF0) >> 4;
    *out++ = (*in & 0x0FFF0000) >> 16;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    out++;
    *out++ = (*in & 0xFFF00) >> 8;
    *out++ = (*in & 0xFFF00000) >> 20;
    in++;
    *out++ = *in & 0xFFF;
    out++;
    *out++ = (*in & 0xFFF000) >> 12;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    *out++ = (*in & 0xFFF0) >> 4;
    out++;
    *out++ = (*in & 0x0FFF0000) >> 16;
    *out++ = 0;
    *out++ = 0;
    out++;
    *out++ = 0;
    *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
    in++;
    *out++ = (*in & 0xFFF00) >> 8;
    out++;
    *out++ = (*in & 0xFFF00000) >> 20;
    in++;
    *out++ = *in & 0xFFF;
    *out++ = (*in & 0xFFF000) >> 12;
    out++;
    *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
    in++;
    *out++ = 0;
    *out++ = 0;
    out++;
    *out++ = 0;
    *out++ = (*in & 0xFFF0) >> 4;
    *out++ = (*in & 0x0FFF0000) >> 16;
    out++;

    /* The root offset is signed: extend its 12 bits. */
    root = (u16 *)0x1F800120;
    root[0] = (root[0] << 20) >> 20;
    root[1] = (root[1] << 20) >> 20;
    root[2] = (root[2] << 20) >> 20;
}

/* Builds one player part: moves the parent matrix in the scratchpad by `offset`, turns it
 * by `rot`, and stores the part's matrix and a position (7/8 the object's, 1/8 the
 * joint's). */
void Pl_part_build(PLAYER_WORK *obj, s32 index, void *rot, s16 *offset) {
    typedef struct { s32 vx, vy, vz, pad; } Vec_800331A0;
    typedef struct { s16 vx, vy, vz, pad; } SVec_800331A0;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800331A0;
    typedef struct { u8 pad0[0x3A8]; SVec_800331A0 pos[1]; } Obj_800331A0;
    void ApplyMatrix();
    void RotMatrix();
    void MulMatrix();
    void ScaleMatrix();
    extern s32 Pl_joint_scale;
    Vec_800331A0 moved;
    Vec_800331A0 scale;
    SVec_800331A0 unused;
    SVec_800331A0 local;
    Matrix_800331A0 turn;

    local.vx = offset[0] << *(u8 *)0x1F800074;
    local.vy = offset[1] << *(u8 *)0x1F800074;
    local.vz = offset[2] << *(u8 *)0x1F800074;
    ApplyMatrix((Matrix_800331A0 *)0x1F8000C0, &local, &moved);
    RotMatrix(rot, &turn);
    MulMatrix((Matrix_800331A0 *)0x1F8000C0, &turn);
    ((Matrix_800331A0 *)0x1F8000C0)->t[0] += moved.vx;
    ((Matrix_800331A0 *)0x1F8000C0)->t[1] += moved.vy;
    ((Matrix_800331A0 *)0x1F8000C0)->t[2] += moved.vz;
    local.vx = obj->x << *(u8 *)0x1F800074;
    local.vy = obj->y << *(u8 *)0x1F800074;
    local.vz = obj->z << *(u8 *)0x1F800074;
    ((Obj_800331A0 *)obj)->pos[index].vx = (((Matrix_800331A0 *)0x1F8000C0)->t[0] + local.vx * 7 + 4) >> 3;
    ((Obj_800331A0 *)obj)->pos[index].vy = (((Matrix_800331A0 *)0x1F8000C0)->t[1] + local.vy * 7 + 4) >> 3;
    ((Obj_800331A0 *)obj)->pos[index].vz = (((Matrix_800331A0 *)0x1F8000C0)->t[2] + local.vz * 7 + 4) >> 3;
    ((Matrix_800331A0 *)((u8 *)obj + 0x1C8))[index] = *(Matrix_800331A0 *)0x1F8000C0;
    scale.vx = Pl_joint_scale << *(u8 *)0x1F800074;
    scale.vy = Pl_joint_scale << *(u8 *)0x1F800074;
    scale.vz = Pl_joint_scale << *(u8 *)0x1F800074;
    ScaleMatrix(&((Matrix_800331A0 *)((u8 *)obj + 0x1C8))[index], &scale);
}

